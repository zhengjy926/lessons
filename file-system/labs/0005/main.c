/* 第 5 课实验：文件 API —— open/read/write/lseek/close */
#include "disk.h"
#include "mfs.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t buf[64];
    uint8_t big[5000];
    int fd, fd2, n, i;

    /* 5000 字节的"大块数据"（超过 1 块，会触发跨块追加） */
    for (i = 0; i < 5000; i++) big[i] = (uint8_t)('a' + (i % 26));

    disk_init();
    mfs_format();
    mfs_create("hello.txt",
               (const uint8_t *)"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ",
               (uint32_t)strlen("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"));

    printf("=== open + sequential read ===\n");
    fd = mfs_open("hello.txt", MFS_O_READ);
    memset(buf, 0, sizeof buf); n = mfs_read(fd, buf, 10);
    printf("read1(%d): %s\n", n, buf);
    memset(buf, 0, sizeof buf); n = mfs_read(fd, buf, 10);
    printf("read2(%d): %s\n", n, buf);

    printf("=== lseek back to 0 ===\n");
    mfs_lseek(fd, 0, MFS_SEEK_SET);
    memset(buf, 0, sizeof buf); n = mfs_read(fd, buf, 5);
    printf("read3(%d): %s\n", n, buf);

    printf("=== two fds, independent offsets ===\n");
    fd2 = mfs_open("hello.txt", MFS_O_READ);
    mfs_lseek(fd, 4, MFS_SEEK_SET);
    mfs_lseek(fd2, 20, MFS_SEEK_SET);
    memset(buf, 0, sizeof buf); mfs_read(fd, buf, 4);
    printf("fd %d offset 4 : %s\n", fd, buf);
    memset(buf, 0, sizeof buf); mfs_read(fd2, buf, 4);
    printf("fd %d offset 20: %s\n", fd2, buf);
    mfs_close(fd);
    mfs_close(fd2);

    printf("=== write: append small tail ===\n");
    fd = mfs_open("hello.txt", MFS_O_WRITE | MFS_O_READ);
    mfs_lseek(fd, 0, MFS_SEEK_END);
    n = mfs_write(fd, (const uint8_t *)"-tail", 5);
    printf("appended %d bytes\n", n);
    mfs_lseek(fd, 0, MFS_SEEK_SET);
    memset(buf, 0, sizeof buf);
    mfs_read(fd, buf, 45);
    printf("whole file now: %s\n", buf);
    mfs_close(fd);

    printf("=== write: big append crossing a block boundary ===\n");
    fd = mfs_open("hello.txt", MFS_O_WRITE | MFS_O_READ);
    mfs_lseek(fd, 0, MFS_SEEK_END);
    n = mfs_write(fd, big, sizeof big);
    printf("appended %d bytes -> file now spans 2 blocks\n", n);
    mfs_lseek(fd, -10, MFS_SEEK_END);
    memset(buf, 0, sizeof buf);
    mfs_read(fd, buf, 10);
    printf("last 10 bytes: %s\n", buf);
    mfs_close(fd);

    mfs_list();
    return 0;
}
