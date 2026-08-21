/* labs/0006/stm32_min.ld — STM32 风格最小链接脚本（教学用）
   真实 STM32 工程的 .ld 由 CubeMX 生成，结构与此类似但更完整。 */
ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K   /* 片内 Flash */
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K   /* 片内 SRAM */
}

/* 栈顶 = RAM 最高地址，供向量表第 1 项引用 */
__initial_sp = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
  /* 向量表必须放在 Flash 最开头（0x08000000），且不能被 --gc-sections 丢掉 */
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  /* 代码 */
  .text :
  {
    *(.text*)        /* 所有 .o 的 .text/.text.* 都合并到这里 */
    *(.rodata*)
  } > FLASH

  /* 未初始化数据（运行时清零） */
  .bss :
  {
    *(.bss*)
  } > RAM
}
