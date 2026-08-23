#ifndef MFS_H
#define MFS_H

#include <stdint.h>

/* 第 6 课：掉电一致性 —— 日志（journal）+ 回滚 */

#define MFS_BLOCK_SIZE  4096
#define MFS_BLOCK_COUNT 256
#define MFS_DISK_SIZE   (MFS_BLOCK_SIZE * MFS_BLOCK_COUNT)

/* 磁盘布局（v6）：
 *   块 0 : 超级块
 *   块 1 : 位图
 *   块 2 : 根目录
 *   块 3 : inode 表
 *   块 4 : 日志（journal，1 个事务槽）   <-- 新增
 *   块 5..255 : 数据区 */
#define MFS_SUPER_BLOCK   0
#define MFS_BITMAP_BLOCK  1
#define MFS_ROOT_BLOCK    2
#define MFS_INODE_BLOCK   3
#define MFS_JOURNAL_BLOCK 4
#define MFS_DATA_START    5

#define MFS_MAGIC 0x4D465300u

/* 日志魔数：block 4 里 magic == MFS_JOURNAL_MAGIC 说明有"未完成事务" */
#define MFS_JOURNAL_MAGIC 0x4A4F524Eu   /* "JORN" */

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

/* 日志记录：描述"一个正在进行的追加操作"的意图 */
struct mfs_journal {
    uint32_t magic;                /* = MFS_JOURNAL_MAGIC 表示有效 */
    uint32_t inode;                /* 要改的 inode */
    uint32_t old_size;             /* 旧大小 */
    uint32_t old_nblocks;          /* 旧块数 */
    uint32_t new_nblocks;          /* 新块数（= 旧+1） */
    uint32_t new_blocks[MFS_MAX_FILE_BLOCKS]; /* 本次新分配的块 */
};

/* ---- 基础 API（沿用前几课） ---- */
int  mfs_format(void);
int  mfs_check(void);
int  mfs_create(const char *name, const uint8_t *data, uint32_t size);
int  mfs_delete(const char *name);
void mfs_list(void);
void mfs_dump_bitmap(void);

/* ---- 文件 API（沿用第 5 课） ---- */
#define MFS_O_READ   1
#define MFS_O_WRITE  2
#define MFS_SEEK_SET 0
#define MFS_SEEK_CUR 1
#define MFS_SEEK_END 2
#define MFS_MAX_FDS  8

struct mfs_fd {
    uint8_t  in_use;
    uint8_t  flags;
    uint32_t inode;
    uint32_t offset;
};

int  mfs_open(const char *name, uint32_t flags);
int  mfs_close(int fd);
int  mfs_read(int fd, uint8_t *buf, uint32_t n);
int  mfs_write(int fd, const uint8_t *buf, uint32_t n);
int  mfs_lseek(int fd, int32_t off, int whence);

/* ---- 第 6 课新增 ---- */
int mfs_append_bad(const char *name, const uint8_t *data, uint32_t len);   /* 坏顺序：会崩 */
int mfs_append_safe(const char *name, const uint8_t *data, uint32_t len);  /* 日志保护 */
int mfs_recover(void);        /* 挂载时：发现未完成事务就回滚 */
int mfs_read_all(const char *name, uint8_t *out, uint32_t max);            /* demo 用 */

#endif
