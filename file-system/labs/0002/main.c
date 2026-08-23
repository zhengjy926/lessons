/* 第 2 课实验：给磁盘上户口 + 记账 */
#include "disk.h"
#include "mfs.h"
#include <stdio.h>

int main(void)
{
    int a, b, c;

    disk_init();            /* 开机：整盘清零 */
    mfs_format();           /* 格式化：写户口本（超级块）+ 记账本（位图） */
    mfs_check();            /* 检查：是不是 mfs 盘 */

    printf("--- after format ---\n");
    mfs_dump_bitmap();      /* 块 0,1 应为已用，其余空闲 */

    printf("--- allocate 3 blocks ---\n");
    a = mfs_alloc_block();
    b = mfs_alloc_block();
    c = mfs_alloc_block();
    printf("allocated: %d %d %d\n", a, b, c);
    mfs_dump_bitmap();

    printf("--- free block %d ---\n", b);
    mfs_free_block(b);
    mfs_dump_bitmap();

    printf("--- format again: everything back to empty ---\n");
    mfs_format();
    mfs_dump_bitmap();

    return 0;
}
