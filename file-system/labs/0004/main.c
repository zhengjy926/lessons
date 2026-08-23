/* 第 4 课实验：inode 重构 —— 文件可以"散着放"了 */
#include "disk.h"
#include "mfs.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t buf[64];
    uint8_t big[6000];
    int i;

    /* 造一个 6000 字节的内容（> 1 块，需要 2 块） */
    for (i = 0; i < 6000; i++) {
        big[i] = (uint8_t)('A' + (i % 26));
    }

    disk_init();
    mfs_format();
    mfs_check();

    printf("--- create A, B, C (each 1 block) ---\n");
    mfs_create("a.txt", (const uint8_t *)"file A content",
               (uint32_t)strlen("file A content"));
    mfs_create("b.txt", (const uint8_t *)"file B content",
               (uint32_t)strlen("file B content"));
    mfs_create("c.txt", (const uint8_t *)"file C content",
               (uint32_t)strlen("file C content"));
    mfs_list();

    printf("--- delete b.txt -> leaves a hole at block 5 ---\n");
    mfs_delete("b.txt");
    mfs_list();

    printf("--- create big.txt (6000 B = 2 blocks) ---\n");
    mfs_create("big.txt", big, sizeof big);
    mfs_list();

    printf("--- read big.txt back ---\n");
    memset(buf, 0, sizeof buf);
    mfs_read("big.txt", buf, 32);
    printf("first 32 bytes: %s\n", buf);

    return 0;
}
