/* ============================================================
   stm32f4xx.h —— 精简版 CMSIS 风格设备头文件（STM32F407）
   说明：真实工程用 ST 官方完整版（同样结构、多几百倍内容）。
   本文件只保留本实验用到的外设（GPIO / RCC / FLASH），
   但【寄存器地址与结构体布局与 STM32F4 参考手册完全一致】。
   ============================================================ */
#ifndef STM32F4XX_H
#define STM32F4XX_H

#include <stdint.h>

/* ============ 外设寄存器结构体（CMSIS 风格：结构体映射寄存器块） ============ */

/* GPIO：GPIOA..GPIOK 通用 */
typedef struct {
    volatile uint32_t MODER;   /* 0x00 模式 */
    volatile uint32_t OTYPER;  /* 0x04 输出类型 */
    volatile uint32_t OSPEEDR; /* 0x08 输出速度 */
    volatile uint32_t PUPDR;   /* 0x0C 上拉/下拉 */
    volatile uint32_t IDR;     /* 0x10 输入数据 */
    volatile uint32_t ODR;     /* 0x14 输出数据 */
    volatile uint32_t BSRR;    /* 0x18 置位/复位 */
    volatile uint32_t LCKR;    /* 0x1C 锁定 */
    volatile uint32_t AFR[2];  /* 0x20 复用功能 */
} GPIO_TypeDef;

/* RCC：复位与时钟控制（F4 系列布局，注意 AHB1ENR 在 0x30，不是 0x20！） */
typedef struct {
    volatile uint32_t CR;        /* 0x00 时钟控制 */
    volatile uint32_t PLLCFGR;   /* 0x04 PLL 配置 */
    volatile uint32_t CFGR;      /* 0x08 时钟配置 */
    volatile uint32_t CIR;       /* 0x0C 时钟中断 */
    volatile uint32_t AHB1RSTR;  /* 0x10 AHB1 复位 */
    volatile uint32_t AHB2RSTR;  /* 0x14 */
    volatile uint32_t AHB3RSTR;  /* 0x18 */
    volatile uint32_t RESERVED0; /* 0x1C */
    volatile uint32_t APB1RSTR;  /* 0x20 */
    volatile uint32_t APB2RSTR;  /* 0x24 */
    volatile uint32_t RESERVED1; /* 0x28 */
    volatile uint32_t RESERVED2; /* 0x2C */
    volatile uint32_t AHB1ENR;   /* 0x30 AHB1 时钟使能 */
    volatile uint32_t AHB2ENR;   /* 0x34 */
    volatile uint32_t AHB3ENR;   /* 0x38 */
    volatile uint32_t RESERVED3; /* 0x3C */
    volatile uint32_t APB1ENR;   /* 0x40 */
    volatile uint32_t APB2ENR;   /* 0x44 */
} RCC_TypeDef;

/* FLASH：Flash 接口控制 */
typedef struct {
    volatile uint32_t ACR;     /* 0x00 访问控制（等待周期/缓存） */
    volatile uint32_t KEYR;    /* 0x04 */
    volatile uint32_t OPTKEYR; /* 0x08 */
    volatile uint32_t SR;      /* 0x0C */
    volatile uint32_t CR;      /* 0x10 */
    volatile uint32_t OPTCR;   /* 0x14 */
} FLASH_TypeDef;

/* ============ 外设基址（与 STM32F4 参考手册存储器映射一致） ============ */
#define PERIPH_BASE       (0x40000000u)
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000u)   /* 0x40020000 */

#define GPIOA_BASE   (AHB1PERIPH_BASE + 0x0000u)        /* 0x40020000 */
#define GPIOB_BASE   (AHB1PERIPH_BASE + 0x0400u)        /* 0x40020400 */
#define RCC_BASE     (AHB1PERIPH_BASE + 0x3800u)        /* 0x40023800 */
#define FLASH_R_BASE (AHB1PERIPH_BASE + 0x3C00u)        /* 0x40023C00 */

#define GPIOA   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef *)GPIOB_BASE)
#define RCC     ((RCC_TypeDef *)RCC_BASE)
#define FLASH   ((FLASH_TypeDef *)FLASH_R_BASE)

/* ============ 常用位定义（CMSIS 风格：_P<位> 后缀） ============ */
#define RCC_AHB1ENR_GPIOAEN  (1u << 0)   /* GPIOA 时钟使能位 */
#define FLASH_ACR_LATENCY_5WS (5u << 0)  /* 5 个等待周期 */
#define FLASH_ACR_PRFTEN      (1u << 8)  /* 预取使能 */
#define FLASH_ACR_ICEN        (1u << 9)  /* 指令缓存 */
#define FLASH_ACR_DCEN        (1u << 10) /* 数据缓存 */

#endif /* STM32F4XX_H */
