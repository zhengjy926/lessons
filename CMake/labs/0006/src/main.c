#include <stdint.h>

/* 示意：STM32F4 风格外设地址（本实验不接真实硬件，仅演示交叉编译） */
#define GPIOA_ODR ((volatile uint32_t *)0x40020014u)  /* 端口 A 输出寄存器 */

volatile uint32_t g_ticks;   /* 会被清零进 .bss */

static void delay(volatile uint32_t n) {
    while (n--) {
        __asm volatile("nop");
    }
}

int main(void) {
    for (;;) {
        *GPIOA_ODR ^= 0x1u;   /* 翻转 PA0（示意点灯） */
        delay(100000u);
        g_ticks++;
    }
    /* 永不返回 */
}
