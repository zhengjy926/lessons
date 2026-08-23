/* 第 6 课实验：掉电一致性 —— 四个断电场景 */
#include "disk.h"
#include "mfs.h"
#include <stdio.h>
#include <string.h>

/* 打印文件末尾 4 字节（十六进制），看数据是否真的是"我们写进去的" */
static void show_tail(const char *name, uint32_t size)
{
    uint8_t b[4100] = {0};

    if (mfs_read_all(name, b, size) < 0) { printf("  (cannot read)\n"); return; }
    printf("  tail 4 bytes: %02x %02x %02x %02x\n",
           b[size - 4], b[size - 3], b[size - 2], b[size - 1]);
}

int main(void)
{
    uint8_t init[MFS_BLOCK_SIZE];   /* 先占满整整一块（4096B），追加正好落在块边界 */
    int i;

    for (i = 0; i < MFS_BLOCK_SIZE; i++) init[i] = (uint8_t)('0' + (i % 10));

    /* ===== 场景 A：坏顺序 + 断电 -> 文件被污染 ===== */
    printf("=== A: BAD order (metadata first) + power loss ===\n");
    disk_init();
    mfs_format();
    mfs_create("data.txt", init, sizeof init);
    disk_arm_crash(3);      /* 第 3 次写丢失 = 数据写丢失（inode 已更新） */
    mfs_append_bad("data.txt", (const uint8_t *)"ZZZZ", 4);
    mfs_check();
    mfs_list();
    show_tail("data.txt", 4100);
    printf("  -> expected ZZZZ (5a 5a 5a 5a), got 00 00 00 00: file claims 4100B but data lost\n");

    /* ===== 场景 B：好顺序 + 日志写前断电 ===== */
    printf("\n=== B: good order + power loss BEFORE journal ===\n");
    disk_init();
    mfs_format();
    mfs_create("data.txt", init, sizeof init);
    disk_arm_crash(3);      /* 第 3 次写丢失 = 日志写丢失（数据已写） */
    mfs_append_safe("data.txt", (const uint8_t *)"ZZZZ", 4);
    mfs_recover();
    mfs_list();
    mfs_dump_bitmap();
    show_tail("data.txt", 4096);
    printf("  -> file intact (old state), but 1 block leaked in bitmap\n");

    /* ===== 场景 C：好顺序 + 日志写后、inode 更新前断电 ===== */
    printf("\n=== C: good order + power loss AFTER journal, BEFORE inode ===\n");
    disk_init();
    mfs_format();
    mfs_create("data.txt", init, sizeof init);
    disk_arm_crash(4);      /* 第 4 次写丢失 = inode 更新丢失（日志已写） */
    mfs_append_safe("data.txt", (const uint8_t *)"ZZZZ", 4);
    mfs_recover();
    mfs_list();
    mfs_dump_bitmap();
    show_tail("data.txt", 4096);
    printf("  -> rollback: file stays old, block reclaimed -- ATOMIC\n");

    /* ===== 场景 D：好顺序 + 不断电 ===== */
    printf("\n=== D: good order + NO power loss ===\n");
    disk_init();
    mfs_format();
    mfs_create("data.txt", init, sizeof init);
    mfs_append_safe("data.txt", (const uint8_t *)"ZZZZ", 4);
    mfs_recover();
    mfs_list();
    mfs_dump_bitmap();
    show_tail("data.txt", 4100);
    printf("  -> append committed: tail is ZZZZ (5a 5a 5a 5a)\n");

    return 0;
}
