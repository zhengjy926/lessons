#ifndef MFS_DISK_H
#define MFS_DISK_H

#include <stdint.h>

/* mfs 的"硬盘"：一块模拟的存储设备。
 * 真实世界里它是一张 SD 卡 / 一片 SPI Flash；
 * 我们先用一块内存来扮演它，方便在 PC 上跑。 */

#define MFS_BLOCK_SIZE  4096                              /* 一块 = 4KB */
#define MFS_BLOCK_COUNT 256                               /* 共 256 块 */
#define MFS_DISK_SIZE   (MFS_BLOCK_SIZE * MFS_BLOCK_COUNT) /* = 1MB */

/* 磁盘只认"块号"，不认文件。
 * 块号合法范围：0 .. MFS_BLOCK_COUNT-1 */
void disk_init(void);                       /* 开机：整盘清零 */
void disk_erase_all(void);                  /* 出厂状态：全部清 0 */
void disk_read(int blk, uint8_t *buf);      /* 读出第 blk 块(4096B)到 buf */
void disk_write(int blk, const uint8_t *buf); /* 把 buf 写进第 blk 块 */

/* 第 6 课：掉电模拟。disk_arm_crash(n)：第 n 次 disk_write 会"断电丢失"。
 * 断电后 disk_power_off() 返回 1，调用方应立即中止当前操作。 */
void disk_arm_crash(int write_number);
int  disk_power_off(void);

#endif
