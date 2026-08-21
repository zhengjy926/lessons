/* STM32F407VGTx 链接脚本
   FLASH: 1MB @ 0x08000000
   SRAM : 112KB @ 0x20000000
   （与 ST 官方 STM32F407VGTx_FLASH.ld 布局一致） */
ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 1024K
  SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 112K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  .text :
  {
    *(.text*)
    *(.rodata*)
    *(.glue_7)
    *(.glue_7t)
  } > FLASH

  .data :
  {
    __data_start = .;
    *(.data*)
    __data_end = .;
  } > SRAM AT> FLASH
  __data_load = LOADADDR(.data);

  .bss :
  {
    __bss_start = .;
    *(.bss*)
    *(COMMON)
    __bss_end = .;
  } > SRAM
}
