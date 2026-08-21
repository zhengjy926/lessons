	.syntax	unified
	.eabi_attribute	67, "2.09"	@ Tag_conformance
	.cpu	cortex-m4
	.eabi_attribute	6, 13	@ Tag_CPU_arch
	.eabi_attribute	7, 77	@ Tag_CPU_arch_profile
	.eabi_attribute	8, 0	@ Tag_ARM_ISA_use
	.eabi_attribute	9, 2	@ Tag_THUMB_ISA_use
	.fpu	fpv4-sp-d16
	.eabi_attribute	27, 1	@ Tag_ABI_HardFP_use
	.eabi_attribute	36, 1	@ Tag_FP_HP_extension
	.eabi_attribute	34, 1	@ Tag_CPU_unaligned_access
	.eabi_attribute	17, 1	@ Tag_ABI_PCS_GOT_use
	.eabi_attribute	20, 1	@ Tag_ABI_FP_denormal
	.eabi_attribute	21, 0	@ Tag_ABI_FP_exceptions
	.eabi_attribute	23, 3	@ Tag_ABI_FP_number_model
	.eabi_attribute	24, 1	@ Tag_ABI_align_needed
	.eabi_attribute	25, 1	@ Tag_ABI_align_preserved
	.eabi_attribute	38, 1	@ Tag_ABI_FP_16bit_format
	.eabi_attribute	18, 4	@ Tag_ABI_PCS_wchar_t
	.eabi_attribute	26, 2	@ Tag_ABI_enum_size
	.eabi_attribute	14, 0	@ Tag_ABI_PCS_R9_use
	.file	"main.c"
	.text
	.globl	compute                         @ -- Begin function compute
	.p2align	2
	.type	compute,%function
	.code	16
	.thumb_func
compute:                                @ @compute
	.fnstart
@ %bb.0:
	.pad	#4
	sub	sp, #4
	str	r0, [sp]
	ldr	r0, [sp]
	add.w	r0, r0, r0, lsl #1
	adds	r0, #1
	add	sp, #4
	bx	lr
.Lfunc_end0:
	.size	compute, .Lfunc_end0-compute
	.cantunwind
	.fnend
                                        @ -- End function
	.globl	process_sample                  @ -- Begin function process_sample
	.p2align	2
	.type	process_sample,%function
	.code	16
	.thumb_func
process_sample:                         @ @process_sample
	.fnstart
@ %bb.0:
	.save	{r7, lr}
	push	{r7, lr}
	.pad	#8
	sub	sp, #8
	str	r0, [sp, #4]
	ldr	r0, [sp, #4]
	bl	compute
	str	r0, [sp]
	ldr	r0, [sp]
	movw	r1, :lower16:s_temp
	movt	r1, :upper16:s_temp
	str	r0, [r1]
	ldr	r0, [sp]
	add	sp, #8
	pop	{r7, pc}
.Lfunc_end1:
	.size	process_sample, .Lfunc_end1-process_sample
	.cantunwind
	.fnend
                                        @ -- End function
	.globl	main                            @ -- Begin function main
	.p2align	2
	.type	main,%function
	.code	16
	.thumb_func
main:                                   @ @main
	.fnstart
@ %bb.0:
	.save	{r7, lr}
	push	{r7, lr}
	.pad	#8
	sub	sp, #8
	movs	r0, #0
	str	r0, [sp, #4]
	movs	r0, #7
	bl	process_sample
	mov	r1, r0
	movw	r0, :lower16:g_counter
	movt	r0, :upper16:g_counter
	str	r1, [r0]
	ldr	r0, [r0]
	add	sp, #8
	pop	{r7, pc}
.Lfunc_end2:
	.size	main, .Lfunc_end2-main
	.cantunwind
	.fnend
                                        @ -- End function
	.type	s_temp,%object                  @ @s_temp
	.local	s_temp
	.comm	s_temp,4,4
	.type	g_counter,%object               @ @g_counter
	.bss
	.globl	g_counter
	.p2align	2, 0x0
g_counter:
	.long	0                               @ 0x0
	.size	g_counter, 4

	.ident	"clang version 22.1.0 (https://github.com/llvm/llvm-project 4434dabb69916856b824f68a64b029c67175e532)"
	.section	".note.GNU-stack","",%progbits
	.addrsig
	.addrsig_sym compute
	.addrsig_sym process_sample
	.addrsig_sym s_temp
	.addrsig_sym g_counter
	.eabi_attribute	30, 6	@ Tag_ABI_optimization_goals
