#include "mfs.h"
#include "disk.h"
#include <stdio.h>
#include <string.h>

/* ---- 位图 ---- */
static uint8_t g_bitmap[MFS_BLOCK_SIZE];

static void bitmap_load(void) { disk_read(MFS_BITMAP_BLOCK, g_bitmap); }
static void bitmap_save(void) { disk_write(MFS_BITMAP_BLOCK, g_bitmap); }
static int  is_used(int blk)   { return (g_bitmap[blk / 8] & (uint8_t)(1u << (blk % 8))) != 0; }
static void set_used(int blk)  { g_bitmap[blk / 8] |= (uint8_t)(1u << (blk % 8)); }
static void clear_used(int blk){ g_bitmap[blk / 8] &= (uint8_t)~(1u << (blk % 8)); }

/* ---- 超级块 ---- */
static void sb_write(const struct mfs_superblock *sb)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    memset(buf, 0, sizeof buf);
    memcpy(buf, sb, sizeof *sb);
    disk_write(MFS_SUPER_BLOCK, buf);
}

static void sb_read(struct mfs_superblock *sb)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    disk_read(MFS_SUPER_BLOCK, buf);
    memcpy(sb, buf, sizeof *sb);
}

/* ---- 根目录 ---- */
static void dir_read(struct mfs_dirent *root)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    disk_read(MFS_ROOT_BLOCK, buf);
    memcpy(root, buf, sizeof(struct mfs_dirent) * MFS_MAX_FILES);
}

static void dir_write(const struct mfs_dirent *root)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    memset(buf, 0, sizeof buf);
    memcpy(buf, root, sizeof(struct mfs_dirent) * MFS_MAX_FILES);
    disk_write(MFS_ROOT_BLOCK, buf);
}

/* ---- inode 表 ---- */
static struct mfs_inode g_itab[MFS_MAX_INODES];

static void itab_load(void)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    disk_read(MFS_INODE_BLOCK, buf);
    memcpy(g_itab, buf, sizeof(struct mfs_inode) * MFS_MAX_INODES);
}

static void itab_save(void)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    memset(buf, 0, sizeof buf);
    memcpy(buf, g_itab, sizeof(struct mfs_inode) * MFS_MAX_INODES);
    disk_write(MFS_INODE_BLOCK, buf);
}

static int inode_alloc(void)
{
    int i;

    itab_load();
    for (i = 0; i < MFS_MAX_INODES; i++) {
        if (!g_itab[i].in_use) {
            memset(&g_itab[i], 0, sizeof g_itab[i]);
            g_itab[i].in_use = 1;
            itab_save();
            return i;
        }
    }
    return -1;
}

/* 分配 nblocks 个【任意】空闲块 */
static int alloc_blocks(uint32_t nblocks, uint32_t *out)
{
    int blk, got = 0, i;

    bitmap_load();
    for (blk = MFS_DATA_START; blk < MFS_BLOCK_COUNT && got < (int)nblocks; blk++) {
        if (!is_used(blk)) {
            set_used(blk);
            out[got++] = (uint32_t)blk;
        }
    }
    if (got < (int)nblocks) {
        for (i = 0; i < got; i++) clear_used((int)out[i]);
        bitmap_save();
        return -1;
    }
    bitmap_save();
    return 0;
}

static void free_blocks(const uint32_t *blocks, uint32_t nblocks)
{
    uint32_t i;

    bitmap_load();
    for (i = 0; i < nblocks; i++) clear_used((int)blocks[i]);
    bitmap_save();
}

/* 按 inode 的块列表写入数据（最后一块补零） */
static void write_inode_data(const struct mfs_inode *in, const uint8_t *data)
{
    uint8_t buf[MFS_BLOCK_SIZE];
    uint32_t i, offset, len;

    for (i = 0; i < in->nblocks; i++) {
        offset = i * MFS_BLOCK_SIZE;
        len = (in->size - offset < MFS_BLOCK_SIZE) ? (in->size - offset) : MFS_BLOCK_SIZE;
        memset(buf, 0, sizeof buf);
        memcpy(buf, data + offset, len);
        disk_write((int)in->blocks[i], buf);
    }
}

/* ---- 基础 API ---- */

int mfs_format(void)
{
    struct mfs_superblock sb;
    uint8_t buf[MFS_BLOCK_SIZE];
    int i;

    disk_erase_all();

    memset(&sb, 0, sizeof sb);
    sb.magic        = MFS_MAGIC;
    sb.block_count  = MFS_BLOCK_COUNT;
    sb.bitmap_block = MFS_BITMAP_BLOCK;
    sb.inode_block  = MFS_INODE_BLOCK;
    sb.data_start   = MFS_DATA_START;

    memset(buf, 0, sizeof buf);
    memcpy(buf, &sb, sizeof sb);
    disk_write(MFS_SUPER_BLOCK, buf);

    memset(g_bitmap, 0, sizeof g_bitmap);
    for (i = 0; i < MFS_DATA_START; i++) {
        g_bitmap[i / 8] |= (uint8_t)(1u << (i % 8));
    }
    bitmap_save();

    return 0;
}

int mfs_check(void)
{
    struct mfs_superblock sb;

    sb_read(&sb);
    if (sb.magic != MFS_MAGIC) {
        printf("mfs_check: bad magic 0x%08x (not an mfs disk?)\n", sb.magic);
        return -1;
    }
    printf("mfs_check: ok (magic 0x%08x, %u blocks, data starts at %u)\n",
           sb.magic, sb.block_count, sb.data_start);
    return 0;
}

int mfs_create(const char *name, const uint8_t *data, uint32_t size)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    struct mfs_inode in;
    uint32_t nblocks;
    int i, slot = -1, ino;

    if (name == NULL || strlen(name) >= MFS_NAME_MAX) {
        printf("mfs_create: bad name\n");
        return -1;
    }
    nblocks = (size + MFS_BLOCK_SIZE - 1) / MFS_BLOCK_SIZE;
    if (size == 0 || nblocks > MFS_MAX_FILE_BLOCKS) {
        printf("mfs_create: size %u too big (max %d blocks)\n",
               size, MFS_MAX_FILE_BLOCKS);
        return -1;
    }

    dir_read(root);

    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) {
            printf("mfs_create: file '%s' already exists\n", name);
            return -1;
        }
        if (!root[i].in_use && slot < 0) slot = i;
    }
    if (slot < 0) {
        printf("mfs_create: root directory is full\n");
        return -1;
    }

    ino = inode_alloc();
    if (ino < 0) {
        printf("mfs_create: no free inode\n");
        return -1;
    }

    memset(&in, 0, sizeof in);
    in.size   = size;
    in.nblocks = nblocks;
    if (alloc_blocks(nblocks, in.blocks) < 0) {
        itab_load();
        g_itab[ino].in_use = 0;
        itab_save();
        printf("mfs_create: no free blocks for %u blocks\n", nblocks);
        return -1;
    }
    write_inode_data(&in, data);

    in.in_use = 1;
    itab_load();
    g_itab[ino] = in;
    itab_save();

    memset(&root[slot], 0, sizeof root[slot]);
    strncpy(root[slot].name, name, MFS_NAME_MAX - 1);
    root[slot].inode  = (uint32_t)ino;
    root[slot].in_use = 1;
    dir_write(root);

    printf("mfs_create: '%s' inode %d, blocks", name, ino);
    for (i = 0; i < (int)in.nblocks; i++) printf(" %u", in.blocks[i]);
    printf(" (%u bytes)\n", size);
    return 0;
}

int mfs_delete(const char *name)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    struct mfs_inode in;
    uint32_t ino;
    int i, idx = -1;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) { idx = i; break; }
    }
    if (idx < 0) {
        printf("mfs_delete: no such file '%s'\n", name);
        return -1;
    }

    ino = root[idx].inode;
    itab_load();
    in = g_itab[ino];
    free_blocks(in.blocks, in.nblocks);
    memset(&g_itab[ino], 0, sizeof g_itab[0]);
    itab_save();

    memset(&root[idx], 0, sizeof root[idx]);
    dir_write(root);

    printf("mfs_delete: '%s' freed inode %u and %u block(s)\n",
           name, ino, in.nblocks);
    return 0;
}

void mfs_list(void)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    struct mfs_inode in;
    int i, j;

    itab_load();
    dir_read(root);
    printf("root directory:\n");
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (!root[i].in_use) continue;
        in = g_itab[root[i].inode];
        printf("  %-12s inode %2u  %6u bytes  blocks",
               root[i].name, root[i].inode, in.size);
        for (j = 0; j < (int)in.nblocks; j++) printf(" %u", in.blocks[j]);
        printf("\n");
    }
}

/* ---- 文件 API（第 5 课） ---- */

/* 文件描述符表：运行时状态，不落盘（和真实 OS 一样） */
static struct mfs_fd g_fds[MFS_MAX_FDS];

/* 取某个 fd 对应的 inode（从磁盘读最新的） */
static struct mfs_inode fd_inode(int fd)
{
    struct mfs_inode in;

    itab_load();
    in = g_itab[g_fds[fd].inode];
    return in;
}

int mfs_open(const char *name, uint32_t flags)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    int i, idx = -1, fd = -1;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) { idx = i; break; }
    }
    if (idx < 0) {
        printf("mfs_open: no such file '%s'\n", name);
        return -1;
    }

    for (i = 0; i < MFS_MAX_FDS; i++) {
        if (!g_fds[i].in_use) { fd = i; break; }
    }
    if (fd < 0) {
        printf("mfs_open: no free fd\n");
        return -1;
    }

    g_fds[fd].in_use = 1;
    g_fds[fd].flags  = (uint8_t)flags;
    g_fds[fd].inode  = root[idx].inode;
    g_fds[fd].offset = 0;          /* 每次打开都从文件头开始 */
    printf("mfs_open: '%s' -> fd %d (inode %u)\n", name, fd, root[idx].inode);
    return fd;
}

int mfs_close(int fd)
{
    if (fd < 0 || fd >= MFS_MAX_FDS || !g_fds[fd].in_use) {
        printf("mfs_close: bad fd %d\n", fd);
        return -1;
    }
    printf("mfs_close: fd %d closed\n", fd);
    g_fds[fd].in_use = 0;          /* 归还借阅卡 */
    return 0;
}

/* 从当前 offset 读 n 字节；读完 offset 前进 */
int mfs_read(int fd, uint8_t *buf, uint32_t n)
{
    struct mfs_inode in;
    uint8_t blkbuf[MFS_BLOCK_SIZE];
    uint32_t got = 0;

    if (fd < 0 || fd >= MFS_MAX_FDS || !g_fds[fd].in_use) {
        printf("mfs_read: bad fd %d\n", fd);
        return -1;
    }
    if ((g_fds[fd].flags & MFS_O_READ) == 0) {
        printf("mfs_read: fd %d not opened for read\n", fd);
        return -1;
    }

    in = fd_inode(fd);

    if (g_fds[fd].offset >= in.size) return 0;   /* 已经在文件尾 */
    if (n > in.size - g_fds[fd].offset) n = in.size - g_fds[fd].offset;

    while (got < n) {
        uint32_t pos = g_fds[fd].offset + got;
        uint32_t blk_idx = pos / MFS_BLOCK_SIZE;
        uint32_t in_block = pos % MFS_BLOCK_SIZE;
        uint32_t avail = MFS_BLOCK_SIZE - in_block;
        uint32_t want = n - got;
        uint32_t len = (want < avail) ? want : avail;

        disk_read((int)in.blocks[blk_idx], blkbuf);
        memcpy(buf + got, blkbuf + in_block, len);
        got += len;
    }

    g_fds[fd].offset += got;   /* 关键：读完，offset 前进 */
    return (int)got;
}

/* 从当前 offset 写 n 字节；块不够就分配新块；文件可能变长 */
int mfs_write(int fd, const uint8_t *buf, uint32_t n)
{
    struct mfs_inode in;
    uint8_t blkbuf[MFS_BLOCK_SIZE];
    uint32_t pos, written = 0;

    if (fd < 0 || fd >= MFS_MAX_FDS || !g_fds[fd].in_use) {
        printf("mfs_write: bad fd %d\n", fd);
        return -1;
    }
    if ((g_fds[fd].flags & MFS_O_WRITE) == 0) {
        printf("mfs_write: fd %d not opened for write\n", fd);
        return -1;
    }

    itab_load();
    in = g_itab[g_fds[fd].inode];

    while (written < n) {
        pos = g_fds[fd].offset + written;

        /* 需要新块：当前块数不够，就分配一块并追加到块列表 */
        if (in.nblocks == 0 || pos / MFS_BLOCK_SIZE >= in.nblocks) {
            if (in.nblocks >= MFS_MAX_FILE_BLOCKS) {
                printf("mfs_write: file too big\n");
                break;
            }
            if (alloc_blocks(1, &in.blocks[in.nblocks]) < 0) {
                printf("mfs_write: no free blocks\n");
                break;
            }
            in.nblocks++;
        }

        {
            uint32_t blk_idx = pos / MFS_BLOCK_SIZE;
            uint32_t in_block = pos % MFS_BLOCK_SIZE;
            uint32_t avail = MFS_BLOCK_SIZE - in_block;
            uint32_t want = n - written;
            uint32_t len = (want < avail) ? want : avail;

            disk_read((int)in.blocks[blk_idx], blkbuf);   /* 读-改-写 */
            memcpy(blkbuf + in_block, buf + written, len);
            disk_write((int)in.blocks[blk_idx], blkbuf);

            written += len;
            if (pos + len > in.size) in.size = pos + len;  /* 文件变长 */
        }
    }

    g_itab[g_fds[fd].inode] = in;
    itab_save();
    g_fds[fd].offset += written;
    return (int)written;
}

/* 移动 offset（随机访问） */
int mfs_lseek(int fd, int32_t off, int whence)
{
    struct mfs_inode in;
    int64_t new_off;

    if (fd < 0 || fd >= MFS_MAX_FDS || !g_fds[fd].in_use) {
        printf("mfs_lseek: bad fd %d\n", fd);
        return -1;
    }
    in = fd_inode(fd);

    switch (whence) {
    case MFS_SEEK_SET: new_off = off; break;
    case MFS_SEEK_CUR: new_off = (int64_t)g_fds[fd].offset + off; break;
    case MFS_SEEK_END: new_off = (int64_t)in.size + off; break;
    default:           printf("mfs_lseek: bad whence\n"); return -1;
    }
    if (new_off < 0) {
        printf("mfs_lseek: negative offset\n");
        return -1;
    }

    g_fds[fd].offset = (uint32_t)new_off;
    printf("mfs_lseek: fd %d -> offset %u\n", fd, g_fds[fd].offset);
    return (int)g_fds[fd].offset;
}
