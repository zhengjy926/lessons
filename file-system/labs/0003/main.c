/* 第 3 课实验：让磁盘存下第一个文件 */
#include "disk.h"
#include "mfs.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t buf[128];
    const char *hello = "Hello, filesystem! -- mfs lesson 3";
    const char *cfg   = "servo_speed=120\nduty=45\n";

    disk_init();
    mfs_format();
    mfs_check();

    printf("--- create files ---\n");
    mfs_create("hello.txt", (const uint8_t *)hello, (uint32_t)strlen(hello));
    mfs_create("motor.cfg", (const uint8_t *)cfg, (uint32_t)strlen(cfg));
    mfs_list();

    printf("--- read hello.txt back ---\n");
    memset(buf, 0, sizeof buf);
    mfs_read("hello.txt", buf, sizeof buf);
    printf("read back: %s\n", buf);

    printf("--- duplicate name should fail ---\n");
    mfs_create("hello.txt", (const uint8_t *)hello, (uint32_t)strlen(hello));

    printf("--- delete motor.cfg ---\n");
    mfs_delete("motor.cfg");
    mfs_list();

    printf("--- read deleted file should fail ---\n");
    mfs_read("motor.cfg", buf, sizeof buf);

    return 0;
}
