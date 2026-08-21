/* main.c —— 用 HAL API 点灯（不再直接碰寄存器，全部走 HAL 封装） */
#include "stm32f4xx_hal.h"

int main(void) {
    HAL_Init();                       /* HAL 初始化 */

    /* 使能 GPIOA 时钟（HAL 宏，内部写 RCC->AHB1ENR） */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* 用 HAL 结构体配置 PA0 为推挽输出 */
    GPIO_InitTypeDef GPIO_Init = {0};
    GPIO_Init.Pin   = GPIO_PIN_0;
    GPIO_Init.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_Init.Pull  = GPIO_NOPULL;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_Init);

    for (;;) {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0);   /* 翻转 PA0 */
        HAL_Delay(100);
    }
}
