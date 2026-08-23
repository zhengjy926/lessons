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

static void free_block(int blk)
{
    bitmap_load();
    clear_used(blk);
    bitmap_save();
}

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

/* 把 data[offset..offset+len) 写入第 blk 块：只写整块，多余的字节补零 */
static void write_block_partial(int blk, const uint8_t *data,
                                uint32_t offset, uint32_t len)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    memset(buf, 0, sizeof buf);
    memcpy(buf, data + offset, len);
    disk_write(blk, buf);
}

/* 按 inode 的块列表读出数据（最多 want 字节） */
static void read_inode_data(const struct mfs_inode *in, uint8_t *out, uint32_t want)
{
    uint8_t buf[MFS_BLOCK_SIZE];
    uint32_t i, offset, len, remaining = want;

    for (i = 0; i < in->nblocks && remaining > 0; i++) {
        offset = i * MFS_BLOCK_SIZE;
        len = (in->size - offset < MFS_BLOCK_SIZE) ? (in->size - offset) : MFS_BLOCK_SIZE;
        if (len > remaining) len = remaining;
        disk_read((int)in->blocks[i], buf);
        memcpy(out + offset, buf, len);
        remaining -= len;
    }
}

/* 按 inode 的块列表写入数据（第 3 课风格，创建文件用） */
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

/* ---- 日志（第 6 课） ---- */
static void journal_write(const struct mfs_journal *j)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    memset(buf, 0, sizeof buf);
    memcpy(buf, j, sizeof *j);
    disk_write(MFS_JOURNAL_BLOCK, buf);
}

static void journal_read(struct mfs_journal *j)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    disk_read(MFS_JOURNAL_BLOCK, buf);
    memcpy(j, buf, sizeof *j);
}

/* 按名字找 inode 号 */
static int name_to_inode(const char *name)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    int i;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) return (int)root[i].inode;
    }
    return -1;
}

/* 断电后返回 1：操作应立即中止，把磁盘留在"已写到的位置" */
static int crashed(void)
{
    return disk_power_off();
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
    for (i = 0; i < MFS_DATA_START; i++) {   /* 0,1,2,3,4 都算已用（含日志块） */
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
    in.size    = size;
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

void mfs_dump_bitmap(void)
{
    int blk;

    bitmap_load();
    printf("bitmap (blocks 0..15): ");
    for (blk = 0; blk < 16; blk++) {
        putchar(is_used(blk) ? '1' : '0');
    }
    putchar('\n');
}

/* ---- 文件 API（沿用第 5 课） ---- */
static struct mfs_fd g_fds[MFS_MAX_FDS];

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
    g_fds[fd].offset = 0;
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
    g_fds[fd].in_use = 0;
    return 0;
}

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

    if (g_fds[fd].offset >= in.size) return 0;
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

    g_fds[fd].offset += got;
    return (int)got;
}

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

            disk_read((int)in.blocks[blk_idx], blkbuf);
            memcpy(blkbuf + in_block, buf + written, len);
            disk_write((int)in.blocks[blk_idx], blkbuf);

            written += len;
            if (pos + len > in.size) in.size = pos + len;
        }
    }

    g_itab[g_fds[fd].inode] = in;
    itab_save();
    g_fds[fd].offset += written;
    return (int)written;
}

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

/* ---- 第 6 课：掉电一致性 ---- */

/* 坏顺序：先改元数据（inode），再写数据。
 * 断电在两者之间 -> inode 已指向新块、大小已变大，但数据没写进去 -> 文件损坏。 */
int mfs_append_bad(const char *name, const uint8_t *data, uint32_t len)
{
    struct mfs_inode in;
    uint32_t nb;
    int ino = name_to_inode(name);

    if (ino < 0) { printf("mfs_append_bad: no such file '%s'\n", name); return -1; }
    if (len > MFS_BLOCK_SIZE) { printf("mfs_append_bad: only supports <= 1 block\n"); return -1; }

    itab_load();
    in = g_itab[ino];
    if (in.nblocks >= MFS_MAX_FILE_BLOCKS) { printf("mfs_append_bad: file too big\n"); return -1; }

    /* ① 分配新块（写位图 = write #1） */
    if (alloc_blocks(1, &nb) < 0) { printf("mfs_append_bad: no free block\n"); return -1; }
    if (crashed()) return -1;   /* 崩在写位图之后 */

    /* ② 坏顺序：先更新 inode（write #2）—— 断电可能正好在之后 */
    in.nblocks++;
    in.blocks[in.nblocks - 1] = nb;
    in.size += len;
    g_itab[ino] = in;          /* 改完必须写回缓存再落盘！ */
    itab_save();
    if (crashed()) return -1;  /* 崩在写 inode 之后 */

    /* ③ 再写数据（write #3）—— 如果在这里断电，数据丢了，inode 却已更新 */
    write_block_partial((int)nb, data, 0, len);
    if (crashed()) return -1;  /* 崩在写数据之后 */

    printf("mfs_append_bad: '%s' appended (size=%u, new block %u)\n", name, in.size, nb);
    return 0;
}

/* 好顺序（日志保护）：
 *   ① 分配新块 + 先写数据（数据块没人引用，断电也不影响一致性）
 *   ② 把"意图"写进日志（write-ahead：日志先落盘）
 *   ③ 再改 inode
 *   ④ 清日志（事务提交）
 * 断电后 mfs_recover() 发现日志没清干净，就回滚。 */
int mfs_append_safe(const char *name, const uint8_t *data, uint32_t len)
{
    struct mfs_inode in;
    struct mfs_journal j;
    uint32_t nb;
    int ino = name_to_inode(name);

    if (ino < 0) { printf("mfs_append_safe: no such file '%s'\n", name); return -1; }
    if (len > MFS_BLOCK_SIZE) { printf("mfs_append_safe: only supports <= 1 block\n"); return -1; }

    itab_load();
    in = g_itab[ino];
    if (in.nblocks >= MFS_MAX_FILE_BLOCKS) { printf("mfs_append_safe: file too big\n"); return -1; }

    /* ① 分配新块 + 先写数据（write #1 位图、#2 数据） */
    if (alloc_blocks(1, &nb) < 0) { printf("mfs_append_safe: no free block\n"); return -1; }
    write_block_partial((int)nb, data, 0, len);
    if (crashed()) return -1;   /* 崩在写数据之后：文件无恙，只可能漏一块 */

    /* ② 写意图到日志（write #3）—— 日志先于元数据落盘 */
    memset(&j, 0, sizeof j);
    j.magic        = MFS_JOURNAL_MAGIC;
    j.inode        = (uint32_t)ino;
    j.old_size     = in.size;
    j.old_nblocks  = in.nblocks;
    j.new_nblocks  = in.nblocks + 1;
    j.new_blocks[0] = nb;
    journal_write(&j);
    if (crashed()) return -1;   /* 崩在写日志之后：日志还没落盘，无法回滚，只漏一块 */

    /* ③ 改元数据（write #4） */
    in.nblocks++;
    in.blocks[in.nblocks - 1] = nb;
    in.size += len;
    g_itab[ino] = in;          /* 改完必须写回缓存再落盘！ */
    itab_save();
    if (crashed()) return -1;   /* 崩在写 inode 之后：日志在，可回滚 */

    /* ④ 清日志（write #5）—— 事务完成 */
    memset(&j, 0, sizeof j);
    journal_write(&j);

    printf("mfs_append_safe: '%s' appended (size=%u, new block %u)\n", name, in.size, nb);
    return 0;
}

/* 挂载时调用：如果日志里有未完成事务，回滚到旧状态（undo） */
int mfs_recover(void)
{
    struct mfs_journal j;
    struct mfs_inode in;
    uint32_t i;

    journal_read(&j);
    if (j.magic != MFS_JOURNAL_MAGIC) {
        printf("mfs_recover: journal empty, filesystem consistent\n");
        return 0;
    }

    printf("mfs_recover: found unfinished transaction (inode %u), rolling back\n",
           j.inode);

    itab_load();
    in = g_itab[j.inode];

    /* 释放本次新分配的块（以日志记录为准） */
    for (i = 0; i < j.new_nblocks - j.old_nblocks; i++) {
        free_block((int)j.new_blocks[i]);
    }

    /* 恢复 inode 到旧状态（块列表尾部可能残留新块号，但 nblocks 已回退，读不到） */
    in.size    = j.old_size;
    in.nblocks = j.old_nblocks;
    g_itab[j.inode] = in;      /* 改完必须写回缓存再落盘！ */
    itab_save();

    /* 清日志 */
    memset(&j, 0, sizeof j);
    journal_write(&j);

    printf("mfs_recover: rollback done (size=%u, nblocks=%u)\n", in.size, in.nblocks);
    return 0;
}

/* 简单读整文件（demo 用，不打印） */
int mfs_read_all(const char *name, uint8_t *out, uint32_t max)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    struct mfs_inode in;
    int i, idx = -1;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) { idx = i; break; }
    }
    if (idx < 0) {
        printf("mfs_read_all: no such file '%s'\n", name);
        return -1;
    }

    itab_load();
    in = g_itab[root[idx].inode];
    if (max > in.size) max = in.size;
    read_inode_data(&in, out, max);
    return (int)max;
}
