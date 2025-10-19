/*
 * Normally compiler builtins are used, but sometimes the compiler calls out
 * of line code. Based on asm-i386/string.h.
 *
 * This assembly file is re-written from memmove_64.c file.
 *	- Copyright 2011 Fenghua Yu <fenghua.yu@intel.com>
 */

#include <assembler.h>
#include <system/configuration.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/string.h>

#ifdef __ARCH_HAS_MEMMOVE_SUPPORT__

/*
 * extern void* __arch_x86_memmove
 * 	(void* dst, const void* src, size_t n);
 */
	.align CONFIG_SYSTEM_FUNCTION_CALL_ALIGNMENT
	.globl __arch_x86_memmove
	.type	__arch_x86_memmove, @function
__arch_x86_memmove:
/*
 * Parameters:
 *  @reg_di = dst : the destination memory pointer.
 *  @reg_si = src : the source memory pointer.
 *  @reg_dx = n   : the number of bytes to move.
 */

	/* Handle more 32 bytes in loop */
	mov %reg_di, %reg_ax
	cmp $32, %reg_dx
	jb	1f

	/* Decide forward/backward copy mode */
	cmp %reg_di, %reg_si
	jge .Lmemmove_begin_forward
	mov %reg_si, %r8
	add %reg_dx, %r8
	cmp %reg_di, %r8
	jg 2f

.Lmemmove_begin_forward:
	/*
	 * movsq instruction have many startup latency
	 * so we handle small size by general register.
	 */
	cmp  $680, %reg_dx
	jb	3f
	/*
	 * movsq instruction is only good for aligned case.
	 */

	cmpb %dil, %sil
	je 4f
3:
	sub $32, %reg_dx
	/*
	 * We gobble 32 bytes forward in each loop.
	 */
5:
	sub $32, %reg_dx
	movq 0*8(%reg_si), %r11
	movq 1*8(%reg_si), %r10
	movq 2*8(%reg_si), %r9
	movq 3*8(%reg_si), %r8
	leaq 4*8(%reg_si), %reg_si

	movq %r11, 0*8(%reg_di)
	movq %r10, 1*8(%reg_di)
	movq %r9, 2*8(%reg_di)
	movq %r8, 3*8(%reg_di)
	leaq 4*8(%reg_di), %reg_di
	jae 5b
	addq $32, %reg_dx
	jmp 1f
	/*
	 * Handle data forward by movsq.
	 */
	.p2align 4
4:
	movq %reg_dx, %rcx
	movq -8(%reg_si, %reg_dx), %r11
	lea -8(%reg_di, %reg_dx), %r10
	shrq $3, %rcx
	rep movsq
	movq %r11, (%r10)
	jmp 13f
.Lmemmove_end_forward:

	/*
	 * Handle data backward by movsq.
	 */
	.p2align 4
7:
	movq %reg_dx, %rcx
	movq (%reg_si), %r11
	movq %reg_di, %r10
	leaq -8(%reg_si, %reg_dx), %reg_si
	leaq -8(%reg_di, %reg_dx), %reg_di
	shrq $3, %rcx
	std
	rep movsq
	cld
	movq %r11, (%r10)
	jmp 13f

	/*
	 * Start to prepare for backward copy.
	 */
	.p2align 4
2:
	cmp $680, %reg_dx
	jb 6f
	cmp %dil, %sil
	je 7b
6:
	/*
	 * Calculate copy position to tail.
	 */
	addq %reg_dx, %reg_si
	addq %reg_dx, %reg_di
	subq $32, %reg_dx
	/*
	 * We gobble 32 bytes backward in each loop.
	 */
8:
	subq $32, %reg_dx
	movq -1*8(%reg_si), %r11
	movq -2*8(%reg_si), %r10
	movq -3*8(%reg_si), %r9
	movq -4*8(%reg_si), %r8
	leaq -4*8(%reg_si), %reg_si

	movq %r11, -1*8(%reg_di)
	movq %r10, -2*8(%reg_di)
	movq %r9, -3*8(%reg_di)
	movq %r8, -4*8(%reg_di)
	leaq -4*8(%reg_di), %reg_di
	jae 8b
	/*
	 * Calculate copy position to head.
	 */
	addq $32, %reg_dx
	subq %reg_dx, %reg_si
	subq %reg_dx, %reg_di
1:
	cmpq $16, %reg_dx
	jb 9f
	/*
	 * Move data from 16 bytes to 31 bytes.
	 */
	movq 0*8(%reg_si), %r11
	movq 1*8(%reg_si), %r10
	movq -2*8(%reg_si, %reg_dx), %r9
	movq -1*8(%reg_si, %reg_dx), %r8
	movq %r11, 0*8(%reg_di)
	movq %r10, 1*8(%reg_di)
	movq %r9, -2*8(%reg_di, %reg_dx)
	movq %r8, -1*8(%reg_di, %reg_dx)
	jmp 13f
	.p2align 4
9:
	cmpq $8, %reg_dx
	jb 10f
	/*
	 * Move data from 8 bytes to 15 bytes.
	 */
	movq 0*8(%reg_si), %r11
	movq -1*8(%reg_si, %reg_dx), %r10
	movq %r11, 0*8(%reg_di)
	movq %r10, -1*8(%reg_di, %reg_dx)
	jmp 13f
10:
	cmpq $4, %reg_dx
	jb 11f
	/*
	 * Move data from 4 bytes to 7 bytes.
	 */
	movl (%reg_si), %r11d
	movl -4(%reg_si, %reg_dx), %r10d
	movl %r11d, (%reg_di)
	movl %r10d, -4(%reg_di, %reg_dx)
	jmp 13f
11:
	cmp $2, %reg_dx
	jb 12f
	/*
	 * Move data from 2 bytes to 3 bytes.
	 */
	movw (%reg_si), %r11w
	movw -2(%reg_si, %reg_dx), %r10w
	movw %r11w, (%reg_di)
	movw %r10w, -2(%reg_di, %reg_dx)
	jmp 13f
12:
	cmp $1, %reg_dx
	jb 13f
	/*
	 * Move data for 1 byte.
	 */
	movb (%reg_si), %r11b
	movb %r11b, (%reg_di)
13:
	ret
	.size __arch_x86_memmove, . - __arch_x86_memmove

#endif /* __ARCH_HAS_MEMMOVE_SUPPORT__ */
