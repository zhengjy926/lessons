/* labs/0006/startup.s — 最小 Cortex-M4 启动文件（教学用）
   真实工程由 STM32CubeMX 生成更完整的版本，这里只保留核心：
   - 向量表 __isr_vector：Flash 最开头，第 1 项是初始 SP，第 2 项是复位入口
   - Reset_Handler：复位后第一条代码，这里直接跳 main
   （真实启动文件还会：把 .data 从 Flash 拷到 RAM、.bss 清零、调 SystemInit） */
    .syntax unified
    .thumb

    .section .isr_vector, "a", %progbits
    .globl  __isr_vector
    .type   __isr_vector, %object
__isr_vector:
    .word   __initial_sp        /* 0x00: 初始栈指针（由链接脚本提供） */
    .word   Reset_Handler       /* 0x04: 复位后第一条指令地址 */

    .section .text
    .globl  Reset_Handler
    .thumb_func
    .type   Reset_Handler, %function
Reset_Handler:
    bl      main
1:  b       1b                  /* 若 main 返回，死循环 */

    .end
