/* 最小 STM32 风格链接脚本：代码放 Flash(0x08000000)，数据放 RAM(0x20000000) */
ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 128K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);   /* 栈顶 = RAM 末尾 */

SECTIONS
{
  /* 向量表必须从 Flash 起始处开始 */
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  .text :
  {
    *(.text*)
    *(.rodata*)
  } > FLASH

  /* 已初始化数据：运行时在 RAM，初始值存 Flash（AT>FLASH） */
  .data :
  {
    __data_start = .;
    *(.data*)
    __data_end = .;
  } > RAM AT> FLASH
  __data_load = LOADADDR(.data);   /* 初始值在 Flash 里的地址（启动代码要拷贝） */

  /* 零初始化数据 */
  .bss :
  {
    __bss_start = .;
    *(.bss*)
    *(COMMON)
    __bss_end = .;
  } > RAM
}
