/* labs/0001/main.c
   第 1 课 · 编译之旅总览 —— 用来拆解一次完整编译的示例文件
   目标：Cortex-M4 (Thumb-2)，用 clang 交叉编译，产出真 ELF
*/
#include <stdint.h>

#define SENSOR_SCALE 3

volatile uint32_t g_counter;   /* 全局变量：进 .bss */
static uint32_t s_temp;        /* 静态变量：进 .bss */

/* 纯计算函数：没有外部副作用 */
uint32_t compute(uint32_t raw)
{
    return raw * SENSOR_SCALE + 1;
}

uint32_t process_sample(uint32_t v)
{
    uint32_t r = compute(v);
    s_temp = r;
    return r;
}

int main(void)
{
    g_counter = process_sample(7);
    return (int)g_counter;
}
