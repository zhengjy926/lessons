#include "mfs.h"
#include "disk.h"
#include <stdio.h>
#include <string.h>

/* 位图缓存在内存里，改完写回磁盘。
 * 注意：磁盘按整块读写，所以位图也用一整块大小的缓冲区（只用前 32 字节）。 */
static uint8_t g_bitmap[MFS_BLOCK_SIZE];

/* ---- 超级块：结构只有 16 字节，但要写一整块（4096B），多出来的必须清零 ----
 * 这就是第 1 课"块粒度"的后果：没有"写半块"这回事。 */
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

static void bitmap_load(void)
{
    disk_read(MFS_BITMAP_BLOCK, g_bitmap);
}

static void bitmap_save(void)
{
    disk_write(MFS_BITMAP_BLOCK, g_bitmap);
}

/* 格式化：把一张空白磁盘变成"mfs 盘" */
int mfs_format(void)
{
    struct mfs_superblock sb;
    int i;

    /* 1. 整盘清零（出厂状态） */
    disk_erase_all();

    /* 2. 填好户口本（超级块）并写入块 0 */
    memset(&sb, 0, sizeof sb);
    sb.magic        = MFS_MAGIC;
    sb.block_count  = MFS_BLOCK_COUNT;
    sb.bitmap_block = MFS_BITMAP_BLOCK;
    sb.data_start   = MFS_DATA_START;
    sb_write(&sb);

    /* 3. 清空记账本（全 0 = 全部空闲） */
    memset(g_bitmap, 0, sizeof g_bitmap);

    /* 4. 元数据块（0、1）已经用了，在记账本里标记为已用 */
    for (i = 0; i < MFS_DATA_START; i++) {
        g_bitmap[i / 8] |= (uint8_t)(1u << (i % 8));
    }
    bitmap_save();

    return 0;
}

/* 检查：读超级块，看魔数对不对 */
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

/* 分配一块：在记账本里找第一个空闲块，标记为已用 */
int mfs_alloc_block(void)
{
    int blk;

    bitmap_load();

    for (blk = MFS_DATA_START; blk < MFS_BLOCK_COUNT; blk++) {
        if ((g_bitmap[blk / 8] & (uint8_t)(1u << (blk % 8))) == 0) {
            g_bitmap[blk / 8] |= (uint8_t)(1u << (blk % 8));
            bitmap_save();
            return blk;
        }
    }

    return -1;   /* 没有空闲块了 */
}

/* 释放一块：在记账本里把它标回空闲 */
void mfs_free_block(int blk)
{
    if (blk < MFS_DATA_START || blk >= MFS_BLOCK_COUNT) {
        printf("mfs_free_block: block %d out of data range\n", blk);
        return;
    }
    bitmap_load();
    g_bitmap[blk / 8] &= (uint8_t)~(1u << (blk % 8));
    bitmap_save();
}

/* 打印位图前 32 块：1 = 已用，0 = 空闲 */
void mfs_dump_bitmap(void)
{
    int blk;

    bitmap_load();
    printf("bitmap (blocks 0..31): ");
    for (blk = 0; blk < 32; blk++) {
        int used = (g_bitmap[blk / 8] & (uint8_t)(1u << (blk % 8))) != 0;
        putchar(used ? '1' : '0');
    }
    putchar('\n');
}
