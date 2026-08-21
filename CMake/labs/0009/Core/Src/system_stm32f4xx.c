/* system_stm32f4xx.c —— 系统初始化
   真实工程在这里配置时钟树（PLL、AHB/APB 分频），把系统时钟从
   默认 HSI(16MHz) 提到 168MHz。本示例仅做"示意"：
   设置 Flash 预取/缓存与等待周期（168MHz 时需 5 个等待周期）。 */
#include "stm32f4xx.h"

void SystemInit(void) {
    FLASH->ACR = FLASH_ACR_LATENCY_5WS | FLASH_ACR_ICEN |
                 FLASH_ACR_DCEN | FLASH_ACR_PRFTEN;
}
