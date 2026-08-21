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
	.file	"back.c"
	.text
	.globl	add5                            @ -- Begin function add5
	.p2align	2
	.type	add5,%function
	.code	16
	.thumb_func
add5:                                   @ @add5
	.fnstart
@ %bb.0:
	.pad	#16
	sub	sp, #16
	ldr.w	r12, [sp, #16]
	str	r0, [sp, #12]
	str	r1, [sp, #8]
	str	r2, [sp, #4]
	str	r3, [sp]
	ldr	r0, [sp, #12]
	ldr	r1, [sp, #8]
	add	r0, r1
	ldr	r1, [sp, #4]
	add	r0, r1
	ldr	r1, [sp]
	add	r0, r1
	ldr	r1, [sp, #16]
	add	r0, r1
	add	sp, #16
	bx	lr
.Lfunc_end0:
	.size	add5, .Lfunc_end0-add5
	.cantunwind
	.fnend
                                        @ -- End function
	.globl	caller                          @ -- Begin function caller
	.p2align	2
	.type	caller,%function
	.code	16
	.thumb_func
caller:                                 @ @caller
	.fnstart
@ %bb.0:
	.save	{r7, lr}
	push	{r7, lr}
	.pad	#16
	sub	sp, #16
	str	r0, [sp, #12]
	ldr	r0, [sp, #12]
	lsls	r0, r0, #1
	str	r0, [sp, #8]
	ldr	r0, [sp, #8]
	mov	r2, sp
	movs	r1, #4
	str	r1, [r2]
	movs	r1, #1
	movs	r2, #2
	movs	r3, #3
	bl	add5
	ldr	r1, [sp, #8]
	add	r0, r1
	add	sp, #16
	pop	{r7, pc}
.Lfunc_end1:
	.size	caller, .Lfunc_end1-caller
	.cantunwind
	.fnend
                                        @ -- End function
	.globl	fact_tail                       @ -- Begin function fact_tail
	.p2align	2
	.type	fact_tail,%function
	.code	16
	.thumb_func
fact_tail:                              @ @fact_tail
	.fnstart
@ %bb.0:
	.save	{r7, lr}
	push	{r7, lr}
	.pad	#16
	sub	sp, #16
	str	r0, [sp, #8]
	str	r1, [sp, #4]
	ldr	r0, [sp, #8]
	cbnz	r0, .LBB2_2
	b	.LBB2_1
.LBB2_1:
	ldr	r0, [sp, #4]
	str	r0, [sp, #12]
	b	.LBB2_3
.LBB2_2:
	ldr	r2, [sp, #8]
	subs	r0, r2, #1
	ldr	r1, [sp, #4]
	muls	r1, r2, r1
	bl	fact_tail
	str	r0, [sp, #12]
	b	.LBB2_3
.LBB2_3:
	ldr	r0, [sp, #12]
	add	sp, #16
	pop	{r7, pc}
.Lfunc_end2:
	.size	fact_tail, .Lfunc_end2-fact_tail
	.cantunwind
	.fnend
                                        @ -- End function
	.ident	"clang version 22.1.0 (https://github.com/llvm/llvm-project 4434dabb69916856b824f68a64b029c67175e532)"
	.section	".note.GNU-stack","",%progbits
	.addrsig
	.addrsig_sym add5
	.addrsig_sym fact_tail
	.eabi_attribute	30, 6	@ Tag_ABI_optimization_goals
