#ifndef MFS_H
#define MFS_H

#include <stdint.h>

/* 第 5 课：文件 API —— open/read/write/lseek/close + 偏移 */

#define MFS_BLOCK_SIZE  4096
#define MFS_BLOCK_COUNT 256
#define MFS_DISK_SIZE   (MFS_BLOCK_SIZE * MFS_BLOCK_COUNT)

/* 磁盘布局（v5，沿用 v4）：
 *   块 0 : 超级块
 *   块 1 : 位图
 *   块 2 : 根目录（name -> inode 号）
 *   块 3 : inode 表
 *   块 4..255 : 数据区 */
#define MFS_SUPER_BLOCK  0
#define MFS_BITMAP_BLOCK 1
#define MFS_ROOT_BLOCK   2
#define MFS_INODE_BLOCK  3
#define MFS_DATA_START   4

#define MFS_MAGIC 0x4D465300u

#define MFS_BITMAP_BYTES ((MFS_BLOCK_COUNT + 7) / 8)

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

struct mfs_dirent {
    char     name[MFS_NAME_MAX];
    uint32_t inode;
    uint8_t  in_use;
    uint8_t  reserved[3];
};

struct mfs_inode {
    uint32_t size;
    uint32_t nblocks;
    uint32_t blocks[MFS_MAX_FILE_BLOCKS];
    uint8_t  in_use;
    uint8_t  reserved[3];
};

/* ---- 文件 API（第 5 课新增） ---- */

/* open 标志 */
#define MFS_O_READ  1
#define MFS_O_WRITE 2

/* lseek 的 whence */
#define MFS_SEEK_SET 0
#define MFS_SEEK_CUR 1
#define MFS_SEEK_END 2

#define MFS_MAX_FDS 8

/* 文件描述符：一次打开 = inode（哪个文件）+ offset（读到/写到哪）+ flags */
struct mfs_fd {
    uint8_t  in_use;
    uint8_t  flags;
    uint32_t inode;   /* inode 号 */
    uint32_t offset;  /* 当前读写位置（字节） */
};

int  mfs_format(void);
int  mfs_check(void);
int  mfs_create(const char *name, const uint8_t *data, uint32_t size);
int  mfs_delete(const char *name);
void mfs_list(void);

int  mfs_open(const char *name, uint32_t flags);   /* 打开，返回 fd */
int  mfs_close(int fd);                            /* 关闭 */
int  mfs_read(int fd, uint8_t *buf, uint32_t n);   /* 从 offset 读 n 字节 */
int  mfs_write(int fd, const uint8_t *buf, uint32_t n); /* 从 offset 写 n 字节 */
int  mfs_lseek(int fd, int32_t off, int whence);   /* 移动 offset */

#endif
