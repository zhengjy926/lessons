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

/* ---- 超级块：16 字节结构也要补成整块再写 ---- */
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

/* ---- inode 表（缓存在内存里） ---- */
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

/* 分配一个空闲 inode，返回 inode 号；失败返回 -1 */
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

/* 分配 nblocks 个【任意】空闲块：不再要求连续！ */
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
        for (i = 0; i < got; i++) clear_used((int)out[i]);   /* 回滚 */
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

/* 按 inode 的块列表读出数据（最多 want 字节，绝不越过调用方的缓冲区） */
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

/* ---- 文件系统 API ---- */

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

    /* 记账：块 0,1,2,3（超级块/位图/根目录/inode 表）都算已用 */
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

/* 创建文件：拿 inode -> 分配任意空闲块 -> 写数据 -> 目录项登记 inode 号 */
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
        g_itab[ino].in_use = 0;   /* 回滚 inode */
        itab_save();
        printf("mfs_create: no free blocks for %u blocks\n", nblocks);
        return -1;
    }
    write_inode_data(&in, data);

    in.in_use = 1;              /* 关键：inode 要标记为有效，否则下次又被当作空闲 */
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

/* 读取文件：目录项 -> inode -> 数据块列表 */
int mfs_read(const char *name, uint8_t *out, uint32_t size)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    struct mfs_inode in;
    int i, idx = -1;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) { idx = i; break; }
    }
    if (idx < 0) {
        printf("mfs_read: no such file '%s'\n", name);
        return -1;
    }

    itab_load();
    in = g_itab[root[idx].inode];
    if (size > in.size) size = in.size;
    read_inode_data(&in, out, size);
    return (int)size;
}

/* 删除文件：释放数据块 + 释放 inode + 清目录项 */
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
    free_blocks(in.blocks, in.nblocks);        /* 释放数据块 */
    memset(&g_itab[ino], 0, sizeof g_itab[0]); /* 释放 inode */
    itab_save();

    memset(&root[idx], 0, sizeof root[idx]);   /* 清目录项 */
    dir_write(root);

    printf("mfs_delete: '%s' freed inode %u and %u block(s)\n",
           name, ino, in.nblocks);
    return 0;
}

/* 列出根目录（带 inode 号和块列表） */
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
