#include "disk.h"
#include <stdio.h>
#include <string.h>

/* 我们模拟的"硬盘"：
 * 真实世界是一张 SD 卡 / 一片 SPI Flash；
 * 现在它只是一块内存。上层完全不关心这一点。 */
static uint8_t g_disk[MFS_DISK_SIZE];

void disk_init(void)
{
    disk_erase_all();
}

void disk_erase_all(void)
{
    memset(g_disk, 0, sizeof g_disk);   /* 出厂状态：全 0 */
}

void disk_read(int blk, uint8_t *buf)
{
    if (blk < 0 || blk >= MFS_BLOCK_COUNT || buf == NULL) {
        printf("disk_read : out of range block %d (valid 0..%d)\n",
               blk, MFS_BLOCK_COUNT - 1);
        return;
    }
    memcpy(buf, g_disk + (size_t)blk * MFS_BLOCK_SIZE, MFS_BLOCK_SIZE);
}

void disk_write(int blk, const uint8_t *buf)
{
    if (blk < 0 || blk >= MFS_BLOCK_COUNT || buf == NULL) {
        printf("disk_write: out of range block %d (valid 0..%d)\n",
               blk, MFS_BLOCK_COUNT - 1);
        return;
    }
    memcpy(g_disk + (size_t)blk * MFS_BLOCK_SIZE, buf, MFS_BLOCK_SIZE);
}
