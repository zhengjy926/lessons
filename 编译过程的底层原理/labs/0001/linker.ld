/* labs/0001/linker.ld — 最小 Cortex-M 链接脚本（仅教学演示用）
   MEMORY：声明两块内存区，FLASH 放代码、RAM 放数据
   SECTIONS：决定每个 section 落到哪块内存
   第 1 课只要"能链接出 .elf 并观察它"，真实工程的启动/向量表/数据搬移后续课程再补
*/
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

SECTIONS
{
  .text : { *(.text*) } > FLASH
  .data : { *(.data*) } > RAM
  .bss  : { *(.bss*)  } > RAM
}
