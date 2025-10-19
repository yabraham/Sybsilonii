	.file	"call_asm_ffi_funcs.c"
	.section	.rodata
	.align 2
.LC0:
	.string	"number is %lu.\n"
	.align 2
.LC1:
	.string	"%lu * %lu = %lu.\n"
	.align 2
.LC2:
	.string	"%lu / 2 = %lu.\n"
	.align 2
.LC3:
	.string	"%lu / 13 = %lu.\n"
	.align 2
.LC4:
	.string	"%lu / %lu = is %lu.\n"
	.section	".text"
	.align 2
	.globl main
	.type	main, @function
main:
	stwu 1,-32(1)
	mflr 0
	stw 0,36(1)
	stw 30,24(1)
	stw 31,28(1)
	mr 31,1
	li 9,96
	stw 9,8(31)
	li 9,7
	stw 9,12(31)
	lis 9,stdout@ha
	lwz 30,stdout@l(9)

/* --- call to subroutine `return_the_number_3' was inlined ---
 * --- ("bl return_the_number_3" in file "asm_powerpc_inline_funcs.S") --- */
	li 9,13
	mr 3,9
/* --- end of inlined subroutine call to return_the_number_3() --- */

	mr 9,3
	mr 3,30
	lis 10,.LC0@ha
	la 4,.LC0@l(10)
	mr 5,9
	crxor 6,6,6
	bl fprintf
	lis 9,stdout@ha
	lwz 30,stdout@l(9)
	lwz 3,8(31)

/* --- call to subroutine `asm_inline_number_square' was inlined ---
 * --- ("bl asm_inline_number_square" in file "asm_powerpc_inline_funcs.S") --- */
	lwz 10,8(31)
	lwz 9,8(31)
	mullw 9,10,9
	mr 3,9
/* --- end of inlined subroutine call to asm_inline_number_square() --- */

	mr 9,3
	mr 3,30
	lis 10,.LC1@ha
	la 4,.LC1@l(10)
	lwz 5,8(31)
	lwz 6,8(31)
	mr 7,9
	crxor 6,6,6
	bl fprintf
	lis 9,stdout@ha
	lwz 30,stdout@l(9)
	lwz 3,8(31)

/* --- call to subroutine `number_div_by_two' was inlined ---
 * --- ("bl number_div_by_two" in file "asm_powerpc_inline_funcs.S") --- */
	stw 3,8(31)
	lwz 9,8(31)
	srwi 9,9,1
	mr 3,9
/* --- end of inlined subroutine call to number_div_by_two() --- */

	mr 9,3
	mr 3,30
	lis 10,.LC2@ha
	la 4,.LC2@l(10)
	lwz 5,8(31)
	mr 6,9
	crxor 6,6,6
	bl fprintf
	lis 9,stdout@ha
	lwz 30,stdout@l(9)
	lwz 3,8(31)

/* --- call to subroutine `number_div_by_13' was inlined ---
 * --- ("bl number_div_by_13" in file "asm_powerpc_inline_funcs.S") --- */
	lis 9,0x4ec4
	ori 9,9,60495
	mulhwu 9,10,9
	srwi 9,9,2
	mr 3,9
/* --- end of inlined subroutine call to number_div_by_13() --- */

	mr 9,3
	mr 3,30
	lis 10,.LC3@ha
	la 4,.LC3@l(10)
	lwz 5,8(31)
	mr 6,9
	crxor 6,6,6
	bl fprintf
	lis 9,stdout@ha
	lwz 30,stdout@l(9)
	lwz 3,8(31)
	lwz 4,12(31)

/* --- call to subroutine `number_div_by' was inlined ---
 * --- ("bl number_div_by" in file "asm_powerpc_inline_funcs.S") --- */
	lwz 10,8(31)
	lwz 9,12(31)
	divwu 9,10,9
	mr 3,9
/* --- end of inlined subroutine call to number_div_by() --- */

	mr 9,3
	mr 3,30
	lis 10,.LC4@ha
	la 4,.LC4@l(10)
	lwz 5,8(31)
	lwz 6,12(31)
	mr 7,9
	crxor 6,6,6
	bl fprintf
	li 9,0
	mr 3,9
	addi 11,31,32
	lwz 0,4(11)
	mtlr 0
	lwz 30,-8(11)
	lwz 31,-4(11)
	mr 1,11
	blr
	.size	main,.-main
	.ident	"GCC: (GNU) 4.8.1"
	.section	.note.GNU-stack,"",@progbits
