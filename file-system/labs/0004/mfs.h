#ifndef MFS_H
#define MFS_H

#include <stdint.h>

/* 第 4 课：inode 重构 —— 把"名字"和"数据块列表"分开 */

#define MFS_BLOCK_SIZE  4096
#define MFS_BLOCK_COUNT 256
#define MFS_DISK_SIZE   (MFS_BLOCK_SIZE * MFS_BLOCK_COUNT)

/* 磁盘布局（v4）：
 *   块 0 : 超级块
 *   块 1 : 位图
 *   块 2 : 根目录（name -> inode 号）
 *   块 3 : inode 表（24 个 inode）
 *   块 4..255 : 数据区 */
#define MFS_SUPER_BLOCK  0
#define MFS_BITMAP_BLOCK 1
#define MFS_ROOT_BLOCK   2
#define MFS_INODE_BLOCK  3
#define MFS_DATA_START   4

#define MFS_MAGIC 0x4D465300u

#define MFS_BITMAP_BYTES ((MFS_BLOCK_COUNT + 7) / 8)

/* 限制 */
#define MFS_NAME_MAX        16
#define MFS_MAX_FILES       24
#define MFS_MAX_INODES      24
#define MFS_MAX_FILE_BLOCKS  8

struct mfs_superblock {
    uint32_t magic;
    uint32_t block_count;
    uint32_t bitmap_block;
    uint32_t inode_block;
    uint32_t data_start;
};

/* 目录项：变瘦了 —— 只留"名字 -> inode 号" */
struct mfs_dirent {
    char     name[MFS_NAME_MAX]; /* 文件名 */
    uint32_t inode;              /* inode 号（不再是 first_block） */
    uint8_t  in_use;             /* 1 = 条目有效 */
    uint8_t  reserved[3];
};

/* inode：文件的"身份证" —— 大小 + 数据块列表 */
struct mfs_inode {
    uint32_t size;                      /* 文件大小（字节） */
    uint32_t nblocks;                   /* 用了多少块 */
    uint32_t blocks[MFS_MAX_FILE_BLOCKS]; /* 数据块列表（直接索引） */
    uint8_t  in_use;                    /* 1 = 该 inode 有效 */
    uint8_t  reserved[3];
};

int  mfs_format(void);
int  mfs_check(void);
int  mfs_create(const char *name, const uint8_t *data, uint32_t size);
int  mfs_read(const char *name, uint8_t *out, uint32_t size);
int  mfs_delete(const char *name);
void mfs_list(void);

#endif
