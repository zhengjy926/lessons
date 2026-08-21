/* STM32F407 启动文件（风格与 ST 官方 startup_stm32f407xx.s 一致）
   职责：使能 FPU → 设栈 → 拷 .data → 清 .bss → 调 SystemInit → 跳 main */

    .syntax unified
    .cpu cortex-m4
    .thumb

/* ===== 向量表：16 个系统异常 + 82 个外设中断 ===== */
.section .isr_vector, "a", %progbits
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    .rept 82                       /* 外设 IRQ：全部先指向 Default_Handler */
    .word Default_Handler
    .endr
    .size isr_vector, .-isr_vector

/* ===== Reset_Handler：C 世界的入口 ===== */
.section .text
.thumb_func
.global Reset_Handler
Reset_Handler:
    /* 1. 使能 FPU（Cortex-M4F）：CPACR 的 CP10/CP11 特权全权限 */
    ldr r0, =0xE000ED88
    ldr r1, [r0]
    orr r1, r1, #(0xF << 20)
    str r1, [r0]
    dsb
    isb
    /* 2. 设置栈指针（_estack = RAM 末尾） */
    ldr r0, =_estack
    mov sp, r0
    /* 3. 拷贝 .data 初始值：Flash(__data_load) → RAM(__data_start..__data_end) */
    ldr r0, =__data_load
    ldr r1, =__data_start
    ldr r2, =__data_end
copy_loop:
    cmp r1, r2
    bhs copy_done
    ldr r3, [r0], #4
    str r3, [r1], #4
    b copy_loop
copy_done:
    /* 4. 清零 .bss */
    ldr r0, =__bss_start
    ldr r1, =__bss_end
    movs r2, #0
zero_loop:
    cmp r0, r1
    bhs zero_done
    str r2, [r0], #4
    b zero_loop
zero_done:
    /* 5. 系统初始化（时钟/Flash 配置），再跳 C 的 main */
    bl SystemInit
    bl main
    b .                            /* main 不该返回 */

/* ===== 异常/中断处理函数（弱符号，先都死循环；你用到的可重定义） ===== */
.thumb_func
.global Default_Handler
.weak Default_Handler
Default_Handler:
    b .

.macro weak_handler name
.thumb_func
.global \name
.weak \name
\name:
    b .
.endm

weak_handler NMI_Handler
weak_handler HardFault_Handler
weak_handler MemManage_Handler
weak_handler BusFault_Handler
weak_handler UsageFault_Handler
weak_handler SVC_Handler
weak_handler DebugMon_Handler
weak_handler PendSV_Handler
weak_handler SysTick_Handler

    .size Default_Handler, .-Default_Handler
