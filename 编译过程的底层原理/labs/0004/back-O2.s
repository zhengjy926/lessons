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
	add	r0, r1
	ldr.w	r12, [sp]
	add	r0, r2
	add	r0, r3
	add	r0, r12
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
	movs	r1, #10
	add.w	r0, r1, r0, lsl #2
	bx	lr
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
	mov	r2, r0
	cmp	r0, #0
	mov	r0, r1
	beq	.LBB2_7
@ %bb.1:
	ands	r3, r2, #3
	beq	.LBB2_4
@ %bb.2:
	subs	r1, r2, #1
	cmp	r3, #1
	mul	r0, r2, r0
	beq	.LBB2_5
@ %bb.3:
	muls	r0, r1, r0
	sub.w	r12, r2, #2
	cmp	r3, #2
	itte	ne
	subne	r1, r2, #3
	mulne	r0, r0, r12
	moveq	r1, r12
	b	.LBB2_5
.LBB2_4:
	mov	r1, r2
.LBB2_5:
	cmp	r2, #4
	it	lo
	bxlo	lr
	.p2align	2
.LBB2_6:                                @ =>This Inner Loop Header: Depth=1
	subs	r2, r1, #1
	muls	r0, r1, r0
	subs	r3, r1, #2
	muls	r0, r2, r0
	subs	r2, r1, #3
	muls	r0, r3, r0
	subs	r1, #4
	mul	r0, r2, r0
	bne	.LBB2_6
.LBB2_7:
	bx	lr
.Lfunc_end2:
	.size	fact_tail, .Lfunc_end2-fact_tail
	.cantunwind
	.fnend
                                        @ -- End function
	.ident	"clang version 22.1.0 (https://github.com/llvm/llvm-project 4434dabb69916856b824f68a64b029c67175e532)"
	.section	".note.GNU-stack","",%progbits
	.addrsig
	.eabi_attribute	30, 1	@ Tag_ABI_optimization_goals
