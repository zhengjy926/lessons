/* 最小 Cortex-M4 启动代码：向量表 + Reset_Handler
   职责：初始化栈 → 拷贝 .data 初始值 → 清零 .bss → 跳 main */

    .syntax unified
    .cpu cortex-m4
    .thumb

/* 向量表：第一个 word 是初始栈顶，第二个是 Reset，其余 14 个异常向量 */
.section .isr_vector, "a"
    .word _estack
    .word Reset_Handler
    .rept 14
    .word Default_Handler
    .endr
    .size isr_vector, .-isr_vector

.section .text
.thumb_func
.global Reset_Handler
Reset_Handler:
    /* 1. 设置栈指针 */
    ldr r0, =_estack
    mov sp, r0
    /* 2. 拷贝 .data 初始值：从 Flash(__data_load) 拷到 RAM(__data_start..__data_end) */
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
    /* 3. 清零 .bss：__bss_start..__bss_end */
    ldr r0, =__bss_start
    ldr r1, =__bss_end
    movs r2, #0
zero_loop:
    cmp r0, r1
    bhs zero_done
    str r2, [r0], #4
    b zero_loop
zero_done:
    /* 4. 跳进 C 世界 */
    bl main
    b .                    /* main 不该返回；若返回则死循环 */

.thumb_func
.global Default_Handler
Default_Handler:
    b .
    .size Default_Handler, .-Default_Handler
