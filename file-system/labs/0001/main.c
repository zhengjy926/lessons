/* 第 1 课实验：认识"块" —— 我们写下的第一段文件系统代码 */
#include "disk.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t buf[MFS_BLOCK_SIZE];
    uint8_t back[MFS_BLOCK_SIZE];

    disk_init();   /* 开机：整盘清零 */

    /* 1. 往第 3 块写入一段数据（注意：一写就是整块 4096B） */
    memset(buf, 0, sizeof buf);
    strcpy((char *)buf, "Hello, block 3! -- mfs lesson 1");
    disk_write(3, buf);

    /* 2. 读回来，验证写入 */
    memset(back, 0, sizeof back);
    disk_read(3, back);
    printf("Block 3 read back: %s\n", back);

    /* 3. 换一块没写过的地方读，应该是全 0（出厂状态） */
    disk_read(10, back);
    printf("Block 10 (never written): first byte = %d\n", back[0]);

    /* 4. 故意越界：看看块设备层怎么拦住你 */
    disk_write(999, buf);   /* 999 超出 0..255 */
    disk_read(-1, back);

    /* 5. 感受"块"的粒度 */
    printf("block = %d bytes, %d blocks, disk = %d bytes (%.2f MB)\n",
           MFS_BLOCK_SIZE, MFS_BLOCK_COUNT, MFS_DISK_SIZE,
           (double)MFS_DISK_SIZE / (1024.0 * 1024.0));

    return 0;
}
