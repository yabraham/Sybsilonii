
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    compare_exchange.S                                                              **
 **  Description: Implementation of common C strings manipulation and utility routines for which  **
 **               instructions exist in the x86-64 machine instruction set.                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY YANIV ABRAHAM AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <assembler.h>
#include <assembly/assembly_macros.h>
#include <architecture/check_arch.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <types/boolean.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * ___________________________________________________________________________________________________
 * CMPXCHG compares the value in the AL, AX, EAX, or RAX register with the first operand (destination
 * operand). If the two values are equal, the second operand (source operand) is loaded into the
 * destination operand. Otherwise, the destination operand is loaded into the AL, AX, EAX or RAX
 * register. RAX register is available only in 64-bit mode.
 */

/*
 * Parameters:
 *  @reg_di - the destination variable.
 *  @reg_si - the expected value.
 *  @reg_dx - the desired value.
 * Return:
 *  @reg_ax - True (1) on success, otherwise false (0).
 *
 * {
 *   if ( %al == (%reg_di) ) then
 *      ZF <- 1
 *      (%reg_di) <- %dl
 *    else
 *      ZF <- 0
 *      %al <- (%reg_di)
 * }
 */

/*
 * extern bool __arch_x86_compare_exchange_byte
 *		(unsigned char* V, const unsigned char expected, const unsigned char desired);
 */
	.global __arch_x86_compare_exchange_byte
	.type	__arch_x86_compare_exchange_byte, @function
__arch_x86_compare_exchange_byte:
	xor	%reg_cx, %reg_cx
#ifndef __x86_64__
	mov	%reg_si, %reg_ax
#else
	movb	%sil, %al
#endif
	cmpxchgb	%dl, (%reg_di)
	setnz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_compare_exchange_byte, . - __arch_x86_compare_exchange_byte

/*
 * extern bool __arch_x86_compare_exchange_word
 *		(unsigned short* V, const unsigned short expected, const unsigned short desired);
 */
	.global __arch_x86_compare_exchange_word
	.type	__arch_x86_compare_exchange_word, @function
__arch_x86_compare_exchange_word:
	xor	%reg_cx, %reg_cx
	movw	%si, %ax
	cmpxchgw	%dx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_compare_exchange_word, . - __arch_x86_compare_exchange_word

/*
 * extern bool __arch_x86_compare_exchange_doubleword
 *		(unsigned int* V, const unsigned int expected, const unsigned int desired);
 */
	.global __arch_x86_compare_exchange_doubleword
	.type	__arch_x86_compare_exchange_doubleword, @function
__arch_x86_compare_exchange_doubleword:
	xor	%reg_cx, %reg_cx
	movl	%esi, %eax
	cmpxchgl	%edx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_compare_exchange_doubleword, . - __arch_x86_compare_exchange_doubleword

#ifdef __x86_64__
/*
 * extern bool __arch_x86_compare_exchange_quadword
 *		(unsigned long long* V, const unsigned long long expected, const unsigned long long desired);
 */
	.global __arch_x86_compare_exchange_quadword
	.type	__arch_x86_compare_exchange_quadword, @function
__arch_x86_compare_exchange_quadword:
	xor	%reg_cx, %reg_cx
	movq	%rsi, %rax
	rex cmpxchgq %rdx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_compare_exchange_quadword, . - __arch_x86_compare_exchange_quadword
#endif /* __x86_64__ */

/*
 * ___________________________________________________________________________________________________
 * CMPXCHG8B/16B compares the 64-bit value in EDX:EAX (or 128-bit value in RDX:RAX if operand size
 * is 128 bits) with the operand (destination operand). If the values are equal, the 64-bit value in
 * ECX:EBX (or 128-bit value in RCX:RBX) is stored in the destination operand. Otherwise, the value
 * in the destination operand is loaded into EDX:EAX (or RDX:RAX). The destination operand is an 8-byte
 * memory location (or 16-byte memory location if operand size is 128 bits). For the EDX:EAX and ECX:EBX
 * register pairs, EDX and ECX contain the high-order 32 bits and EAX and EBX contain the low-order 32
 * bits of a 64-bit value. For the RDX:RAX and RCX:RBX register pairs, RDX and RCX contain the highorder
 * 64 bits and RAX and RBX contain the low-order 64bits of a 128-bit value.
 */

/*
 * Parameters:
 *  @reg_di - the destination variable.
 *  @reg_si - the expected value.
 *  @reg_dx - the desired value.
 * Return:
 *  @reg_ax - True (1) on success, otherwise false (0).
 *
 * {
 *   if ( %reg_dx:%reg_ax == (%reg_di) ) then
 *      ZF <- 1
 *      (%reg_di) <- %reg_cx:%reg_bx
 *    else
 *      ZF <- 0
 *      %reg_dx:%reg_ax <- (%reg_di)
 * }
 */

/*
 * extern bool __arch_x86_compare_exchange_8bytes
 *		(unsigned char* V, const unsigned char expected[8], const unsigned char desired[8]);
 */
	.global __arch_x86_compare_exchange_8bytes
	.type	__arch_x86_compare_exchange_8bytes, @function
__arch_x86_compare_exchange_8bytes:
	movl	(%reg_dx), %ecx
	add	$4, %reg_dx
	movl	(%reg_dx), %ebx
	movl	(%reg_si), %edx
	add	$4, %reg_si
	movl	(%reg_si), %eax
	cmpxchg8b	(%reg_di)
	jz		1f
	mov	$false, %reg_ax
	jmp	2f
1:
	mov $true, %reg_ax
2:
	ret
	.size __arch_x86_compare_exchange_8bytes, . - __arch_x86_compare_exchange_8bytes

#ifdef __x86_64__
/*
 * extern bool __arch_x86_compare_exchange_16bytes
 *		(unsigned char* V, const unsigned char expected[16], const unsigned char desired[16]);
 */
	.global __arch_x86_compare_exchange_16bytes
	.type	__arch_x86_compare_exchange_16bytes, @function
__arch_x86_compare_exchange_16bytes:
	movq	(%rdx), %rcx
	addq	$4, %rdx
	movq	(%rdx), %rbx
	movq	(%rsi), %rdx
	addq	$4, %rsi
	movq	(%rsi), %rax
	cmpxchg16b	(%rdi)
	jz		1f
	mov	$false, %reg_ax
	jmp	2f
1:
	mov	$true, %reg_ax
2:
	ret
	.size __arch_x86_compare_exchange_16bytes, . - __arch_x86_compare_exchange_16bytes
#endif /* __x86_64__ */

/*
 * extern bool __arch_x86_pointer_compare_exchange
 *		(void* V, const void *restrict expected, const void *restrict desired);
 */
	.global __arch_x86_pointer_compare_exchange
	.type	__arch_x86_pointer_compare_exchange, @function
__arch_x86_pointer_compare_exchange:
	xor	%reg_cx, %reg_cx
	mov	%reg_si, %reg_ax
	cmpxchg	%reg_dx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_pointer_compare_exchange, . - __arch_x86_pointer_compare_exchange

/*
 * extern void __arch_x86_exchange_byte
 *		(unsigned char* V, const unsigned char expected, const unsigned char desired);
 */
	.global __arch_x86_exchange_byte
	.type	__arch_x86_exchange_byte, @function
__arch_x86_exchange_byte:
	xor	%reg_cx, %reg_cx
#ifndef __x86_64__
	mov	%reg_si, %reg_ax
#else
	movb	%sil, %al
#endif
	xchgb	%dl, (%reg_di)
	setnz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_exchange_byte, . - __arch_x86_exchange_byte

/*
 * extern cwvoidbool __arch_x86_exchange_word
 *		(unsigned short* V, const unsigned short expected, const unsigned short desired);
 */
	.global __arch_x86_exchange_word
	.type	__arch_x86_exchange_word, @function
__arch_x86_exchange_word:
	xor	%reg_cx, %reg_cx
	movw	%si, %ax
	xchgw	%dx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_exchange_word, . - __arch_x86_exchange_word

/*
 * extern void __arch_x86_exchange_doubleword
 *		(unsigned int* V, const unsigned int expected, const unsigned int desired);
 */
	.global __arch_x86_exchange_doubleword
	.type	__arch_x86_exchange_doubleword, @function
__arch_x86_exchange_doubleword:
	xor	%reg_cx, %reg_cx
	movl	%esi, %eax
	xchgl	%edx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_exchange_doubleword, . - __arch_x86_exchange_doubleword

#ifdef __x86_64__
/*
 * extern void __arch_x86_exchange_quadword
 *		(unsigned long long* V, const unsigned long long expected, const unsigned long long desired);
 */
	.global __arch_x86_exchange_quadword
	.type	__arch_x86_exchange_quadword, @function
__arch_x86_exchange_quadword:
	xor	%reg_cx, %reg_cx
	movq	%rsi, %rax
	rex xchgq %rdx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_exchange_quadword, . - __arch_x86_exchange_quadword
#endif /* __x86_64__ */

/*
 * ___________________________________________________________________________________________________
 * CMPXCHG8B/16B compares the 64-bit value in EDX:EAX (or 128-bit value in RDX:RAX if operand size
 * is 128 bits) with the operand (destination operand). If the values are equal, the 64-bit value in
 * ECX:EBX (or 128-bit value in RCX:RBX) is stored in the destination operand. Otherwise, the value
 * in the destination operand is loaded into EDX:EAX (or RDX:RAX). The destination operand is an 8-byte
 * memory location (or 16-byte memory location if operand size is 128 bits). For the EDX:EAX and ECX:EBX
 * register pairs, EDX and ECX contain the high-order 32 bits and EAX and EBX contain the low-order 32
 * bits of a 64-bit value. For the RDX:RAX and RCX:RBX register pairs, RDX and RCX contain the highorder
 * 64 bits and RAX and RBX contain the low-order 64bits of a 128-bit value.
 */

/*
 * Parameters:
 *  @reg_di - the destination variable.
 *  @reg_si - the expected value.
 *  @reg_dx - the desired value.
 * Return:
 *  @reg_ax - True (1) on success, otherwise false (0).
 *
 * {
 *   if ( %reg_dx:%reg_ax == (%reg_di) ) then
 *      ZF <- 1
 *      (%reg_di) <- %reg_cx:%reg_bx
 *    else
 *      ZF <- 0
 *      %reg_dx:%reg_ax <- (%reg_di)
 * }
 */

/*
 * extern void __arch_x86_pointer_exchange
 *		(void* V, const void *restrict expected, const void *restrict desired);
 */
	.global __arch_x86_pointer_exchange
	.type	__arch_x86_pointer_exchange, @function
__arch_x86_pointer_exchange:
	xor	%reg_cx, %reg_cx
	mov	%reg_si, %reg_ax
	xchg %reg_dx, (%reg_di)
	setz	%cl
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_exchange_quadword, . - __arch_x86_exchange_quadword

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
