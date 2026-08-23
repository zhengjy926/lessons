#include "mfs.h"
#include "disk.h"
#include <stdio.h>
#include <string.h>

/* ---- 位图：缓存在内存里，改完写回磁盘 ---- */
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

/* ---- 根目录：24 个目录项（672 字节）也要补成整块再读写 ---- */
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

/* 把 data[offset..offset+len) 写入第 blk 块：只写整块，多余的字节补零 */
static void write_block_partial(int blk, const uint8_t *data,
                                uint32_t offset, uint32_t len)
{
    uint8_t buf[MFS_BLOCK_SIZE];

    memset(buf, 0, sizeof buf);
    memcpy(buf, data + offset, len);
    disk_write(blk, buf);
}

/* 连续分配：找 nblocks 个连在一起的空闲块 */
static int alloc_contiguous(uint32_t nblocks)
{
    int blk, i;

    bitmap_load();
    for (blk = MFS_DATA_START; blk + (int)nblocks <= MFS_BLOCK_COUNT; blk++) {
        int free_run = 1;
        for (i = 0; i < (int)nblocks; i++) {
            if (is_used(blk + i)) { free_run = 0; break; }
        }
        if (free_run) {
            for (i = 0; i < (int)nblocks; i++) set_used(blk + i);
            bitmap_save();
            return blk;
        }
    }
    return -1;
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
    sb.data_start   = MFS_DATA_START;

    memset(buf, 0, sizeof buf);
    memcpy(buf, &sb, sizeof sb);
    disk_write(MFS_SUPER_BLOCK, buf);

    /* 记账：块 0,1,2（超级块/位图/根目录）都算已用 */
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

/* 创建文件：登记目录项 + 连续分配块 + 写入数据 */
int mfs_create(const char *name, const uint8_t *data, uint32_t size)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    uint32_t nblocks;
    int i, slot = -1, blk;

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

    /* 检查重名，并找一个空目录项 */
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

    /* 分配连续块并写入数据 */
    blk = alloc_contiguous(nblocks);
    if (blk < 0) {
        printf("mfs_create: no contiguous space for %u blocks\n", nblocks);
        return -1;
    }
    for (i = 0; i < (int)nblocks; i++) {
        uint32_t offset = (uint32_t)i * MFS_BLOCK_SIZE;
        uint32_t len = (size - offset < MFS_BLOCK_SIZE) ? (size - offset) : MFS_BLOCK_SIZE;
        write_block_partial(blk + i, data, offset, len);
    }

    /* 登记目录项 */
    memset(&root[slot], 0, sizeof root[slot]);
    strncpy(root[slot].name, name, MFS_NAME_MAX - 1);
    root[slot].first_block = (uint32_t)blk;
    root[slot].size        = size;
    root[slot].in_use      = 1;
    dir_write(root);

    printf("mfs_create: '%s' -> blocks %d..%d (%u bytes)\n",
           name, blk, blk + (int)nblocks - 1, size);
    return 0;
}

/* 读取文件内容：从目录项找到起始块，按块读出 */
int mfs_read(const char *name, uint8_t *out, uint32_t size)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    uint8_t blkbuf[MFS_BLOCK_SIZE];
    uint32_t nblocks;
    int i, idx = -1;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) { idx = i; break; }
    }
    if (idx < 0) {
        printf("mfs_read: no such file '%s'\n", name);
        return -1;
    }
    if (size > root[idx].size) size = root[idx].size;

    nblocks = (root[idx].size + MFS_BLOCK_SIZE - 1) / MFS_BLOCK_SIZE;
    for (i = 0; i < (int)nblocks; i++) {
        uint32_t offset = (uint32_t)i * MFS_BLOCK_SIZE;
        uint32_t len = (root[idx].size - offset < MFS_BLOCK_SIZE)
                     ? (root[idx].size - offset) : MFS_BLOCK_SIZE;
        disk_read(root[idx].first_block + i, blkbuf);
        memcpy(out + offset, blkbuf, len);
    }
    return (int)size;
}

/* 删除文件：释放数据块 + 清掉目录项 */
int mfs_delete(const char *name)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    uint32_t nblocks;
    int i, idx = -1;

    dir_read(root);
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use && strcmp(root[i].name, name) == 0) { idx = i; break; }
    }
    if (idx < 0) {
        printf("mfs_delete: no such file '%s'\n", name);
        return -1;
    }

    nblocks = (root[idx].size + MFS_BLOCK_SIZE - 1) / MFS_BLOCK_SIZE;
    bitmap_load();
    for (i = 0; i < (int)nblocks; i++) clear_used(root[idx].first_block + i);
    bitmap_save();

    memset(&root[idx], 0, sizeof root[idx]);
    dir_write(root);

    printf("mfs_delete: '%s' freed %u block(s)\n", name, nblocks);
    return 0;
}

/* 列出根目录 */
void mfs_list(void)
{
    struct mfs_dirent root[MFS_MAX_FILES];
    int i;

    dir_read(root);
    printf("root directory:\n");
    for (i = 0; i < MFS_MAX_FILES; i++) {
        if (root[i].in_use) {
            printf("  %-15s  %6u bytes  first block %u\n",
                   root[i].name, root[i].size, root[i].first_block);
        }
    }
}
