#ifndef MFS_H
#define MFS_H

#include <stdint.h>

/* 第 2 课：给磁盘上户口 + 记账
 * - 超级块（superblock）：整盘的身份信息（户口本）
 * - 位图（bitmap）     ：记录每块是否被占用（记账本） */

#define MFS_BLOCK_SIZE  4096
#define MFS_BLOCK_COUNT 256
#define MFS_DISK_SIZE   (MFS_BLOCK_SIZE * MFS_BLOCK_COUNT)

/* 磁盘布局约定：
 *   块 0        : 超级块（户口本）
 *   块 1        : 位图（记账本：256 块 -> 32 字节，占 1 块）
 *   块 2 .. 255 : 数据区（之后放文件内容） */
#define MFS_SUPER_BLOCK  0
#define MFS_BITMAP_BLOCK 1
#define MFS_DATA_START   2

/* 魔数：用来识别"这是一块格式化过的 mfs 磁盘"（"MFS\0"） */
#define MFS_MAGIC 0x4D465300u

/* 位图大小（字节）：256 块 -> 32 字节 */
#define MFS_BITMAP_BYTES ((MFS_BLOCK_COUNT + 7) / 8)

/* 超级块结构（存在块 0 的开头） */
struct mfs_superblock {
    uint32_t magic;        /* 魔数：识别 mfs 磁盘 */
    uint32_t block_count;  /* 总块数 */
    uint32_t bitmap_block; /* 位图所在块 */
    uint32_t data_start;   /* 数据区起始块 */
};

int  mfs_format(void);      /* 格式化：写超级块 + 清空位图 */
int  mfs_check(void);       /* 检查：魔数对不对（是不是 mfs 盘） */
int  mfs_alloc_block(void); /* 分配一块，返回块号；失败返回 -1 */
void mfs_free_block(int blk); /* 释放一块 */
void mfs_dump_bitmap(void);   /* 打印位图（前 32 块） */

#endif
