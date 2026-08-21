/* main.c —— STM32F407 点灯（寄存器级，CMSIS 结构体访问）
   这次不再写裸地址常量，而是用结构体指针访问外设（第 9 课核心）。 */
#include "stm32f4xx.h"

static void delay(volatile uint32_t n) {
    while (n--) {
        __asm volatile("nop");
    }
}

int main(void) {
    /* 1. 使能 GPIOA 时钟（RCC->AHB1ENR bit0） */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* 2. 配置 PA0 为通用输出：MODER bits[1:0] = 01 */
    GPIOA->MODER &= ~(3u << (0 * 2));
    GPIOA->MODER |=  (1u << (0 * 2));

    /* 3. 循环翻转 PA0 */
    for (;;) {
        GPIOA->ODR ^= (1u << 0);
        delay(100000u);
    }
}
