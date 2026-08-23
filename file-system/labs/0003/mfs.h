#ifndef MFS_H
#define MFS_H

#include <stdint.h>

/* 第 3 课：目录 + 第一个文件 —— 用名字找数据 */

#define MFS_BLOCK_SIZE  4096
#define MFS_BLOCK_COUNT 256
#define MFS_DISK_SIZE   (MFS_BLOCK_SIZE * MFS_BLOCK_COUNT)

/* 磁盘布局（v3）：
 *   块 0 : 超级块
 *   块 1 : 位图
 *   块 2 : 根目录
 *   块 3..255 : 数据区 */
#define MFS_SUPER_BLOCK  0
#define MFS_BITMAP_BLOCK 1
#define MFS_ROOT_BLOCK   2
#define MFS_DATA_START   3

#define MFS_MAGIC 0x4D465300u

#define MFS_BITMAP_BYTES ((MFS_BLOCK_COUNT + 7) / 8)

/* 文件名 / 文件数 / 单文件大小的限制 */
#define MFS_NAME_MAX        16   /* 文件名最长 15 字符 + '\0' */
#define MFS_MAX_FILES       24   /* 根目录最多 24 个文件 */
#define MFS_MAX_FILE_BLOCKS  4   /* 每个文件最多 4 块（连续分配，第 4 课会改） */

struct mfs_superblock {
    uint32_t magic;
    uint32_t block_count;
    uint32_t bitmap_block;
    uint32_t data_start;
};

/* 目录项：一行 = "名字 -> 数据从哪块开始 + 多大" */
struct mfs_dirent {
    char     name[MFS_NAME_MAX]; /* 文件名 */
    uint32_t first_block;        /* 数据起始块 */
    uint32_t size;               /* 文件大小（字节） */
    uint8_t  in_use;             /* 1 = 条目有效 */
    uint8_t  reserved[3];
};

int  mfs_format(void);
int  mfs_check(void);
int  mfs_create(const char *name, const uint8_t *data, uint32_t size);
int  mfs_read(const char *name, uint8_t *out, uint32_t size);
int  mfs_delete(const char *name);
void mfs_list(void);

#endif
