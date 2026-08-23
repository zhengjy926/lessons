#include "disk.h"
#include <stdio.h>
#include <string.h>

/* 我们模拟的"硬盘"：
 * 真实世界是一张 SD 卡 / 一片 SPI Flash；
 * 现在它只是一块内存。上层完全不关心这一点。 */
static uint8_t g_disk[MFS_DISK_SIZE];

/* ---- 掉电模拟（第 6 课） ---- */
static int g_crash_at = -1;   /* 第几次写会丢失（-1 = 不丢） */
static int g_writes   =  0;
static int g_power_off = 0;   /* 1 = 已经断电，操作应立即中止 */

void disk_arm_crash(int write_number)
{
    g_crash_at = write_number;
    g_writes = 0;
    g_power_off = 0;
}

int disk_power_off(void)
{
    return g_power_off;
}

void disk_init(void)
{
    disk_erase_all();
    g_crash_at = -1;   /* 开机后不再模拟断电 */
    g_writes = 0;
    g_power_off = 0;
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

    g_writes++;
    if (g_writes == g_crash_at) {
        printf("[POWER LOSS] write #%d to block %d LOST!\n", g_writes, blk);
        g_power_off = 1;   /* 断电：本次写入没落盘，且操作必须立即中止 */
        return;
    }

    memcpy(g_disk + (size_t)blk * MFS_BLOCK_SIZE, buf, MFS_BLOCK_SIZE);
}
