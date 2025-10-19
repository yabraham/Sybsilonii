
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_bitops_primitives.S                                                      **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>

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
 * Parameters:
 *  @reg_di - The destination variable.
 *  @reg_si - The source value.
 * Return:
 *  @reg_ax - The computed value (and, or, not, xor).
 *
 * ATOMICALLY {
 *   @reg_di <- @reg_di <AND|OR|NOT|XOR> @reg_si
 * }
 */

/*
 * __arch_x86_atomic_and_*
 * _________________________________________________________________________ ░░░▒▒▓█ */

/*
 * extern unsigned char __arch_x86_atomic_and_byte
 * 	(unsigned char* V, unsigned char X);
 */
	.globl __arch_x86_atomic_and_byte
	.type	__arch_x86_atomic_and_byte, @function
__arch_x86_atomic_and_byte:
#ifndef __x86_64__
	mov	%reg_si, %reg_ax
	lock andb %al, (%reg_di)
#else
	lock andb %sil, (%reg_di)
#endif
	ret
	.size __arch_x86_atomic_and_byte, . - __arch_x86_atomic_and_byte

/*
 * extern unsigned short __arch_x86_atomic_and_word
 * 	(unsigned short* V, unsigned short X);
 */
	.globl __arch_x86_atomic_and_word
	.type	__arch_x86_atomic_and_word, @function
__arch_x86_atomic_and_word:
	lock andw %si, (%reg_di)
	ret
	.size __arch_x86_atomic_and_word, . - __arch_x86_atomic_and_word

/*
 * extern unsigned int __arch_x86_atomic_and_doubleword
 * 	(unsigned int* V, unsigned int X);
 */
	.globl __arch_x86_atomic_and_doubleword
	.type	__arch_x86_atomic_and_doubleword, @function
__arch_x86_atomic_and_doubleword:
	lock andl %esi, (%reg_di)
	ret
	.size __arch_x86_atomic_and_doubleword, . - __arch_x86_atomic_and_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_and_quadword
 * 	(unsigned long* V, unsigned long long X);
 */
	.globl __arch_x86_atomic_and_quadword
	.type	__arch_x86_atomic_and_quadword, @function
__arch_x86_atomic_and_quadword:
	lock rex andq %rsi, (%reg_di)
	ret
	.size __arch_x86_atomic_and_quadword, . - __arch_x86_atomic_and_quadword
#endif /* __x86_64__ */

/*
 * __arch_x86_atomic_or_*
 * _________________________________________________________________________ ░░░▒▒▓█ */

/*
 * extern unsigned char __arch_x86_atomic_or_byte
 * 	(unsigned char* V, unsigned char x);
 */
	.globl __arch_x86_atomic_or_byte
	.type	__arch_x86_atomic_or_byte, @function
__arch_x86_atomic_or_byte:
#ifndef __x86_64__
	mov	%reg_si, %reg_ax
	lock orb %al, (%reg_di)
#else
	lock orb %sil, (%reg_di)
#endif
	ret
	.size __arch_x86_atomic_or_byte, . - __arch_x86_atomic_or_byte

/*
 * extern unsigned short __arch_x86_atomic_or_word
 * 	(unsigned short* V, unsigned short x);
 */
	.globl __arch_x86_atomic_or_word
	.type	__arch_x86_atomic_or_word, @function
__arch_x86_atomic_or_word:
	lock orw %si, (%reg_di)
	ret
	.size __arch_x86_atomic_or_word, . - __arch_x86_atomic_or_word

/*
 * extern unsigned int __arch_x86_atomic_or_doubleword
 * 	(unsigned int* V, unsigned int x);
 */
	.globl __arch_x86_atomic_or_doubleword
	.type	__arch_x86_atomic_or_doubleword, @function
__arch_x86_atomic_or_doubleword:
	lock orl %esi, (%reg_di)
	ret
	.size __arch_x86_atomic_or_doubleword, . - __arch_x86_atomic_or_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_or_quadword
 * 	(unsigned long long* V, unsigned long long x);
 */
	.globl __arch_x86_atomic_or_quadword
	.type	__arch_x86_atomic_or_quadword, @function
__arch_x86_atomic_or_quadword:
	lock rex orq %rsi, (%reg_di)
	ret
	.size __arch_x86_atomic_or_quadword, . - __arch_x86_atomic_or_quadword
#endif /* __x86_64__ */

/*
 * __arch_x86_atomic_not_*
 * _________________________________________________________________________ ░░░▒▒▓█ */

/*
 * extern unsigned char __arch_x86_atomic_not_byte
 * 	(unsigned char* V);
 */
	.globl __arch_x86_atomic_not_byte
	.type	__arch_x86_atomic_not_byte, @function
__arch_x86_atomic_not_byte:
	lock notb (%reg_di)
	ret
	.size __arch_x86_atomic_not_byte, . - __arch_x86_atomic_not_byte

/*
 * extern unsigned short __arch_x86_atomic_not_word
 * 	(unsigned short* V);
 */
	.globl __arch_x86_atomic_not_word
	.type	__arch_x86_atomic_not_word, @function
__arch_x86_atomic_not_word:
	lock notw (%reg_di)
	ret
	.size __arch_x86_atomic_not_word, . - __arch_x86_atomic_not_word

/*
 * extern unsigned int __arch_x86_atomic_not_doubleword
 * 	(unsigned int* V);
 */
	.globl __arch_x86_atomic_not_doubleword
	.type	__arch_x86_atomic_not_doubleword, @function
__arch_x86_atomic_not_doubleword:
	lock notl (%reg_di)
	ret
	.size __arch_x86_atomic_not_doubleword, . - __arch_x86_atomic_not_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_not_quadword
 * 	(unsigned long long* V);
 */
	.globl __arch_x86_atomic_not_quadword
	.type	__arch_x86_atomic_not_quadword, @function
__arch_x86_atomic_not_quadword:
	lock rex notq (%reg_di)
	ret
	.size __arch_x86_atomic_not_quadword, . - __arch_x86_atomic_not_quadword
#endif /* __x86_64__ */

/*
 * __arch_x86_atomic_xor_*
 * _________________________________________________________________________ ░░░▒▒▓█ */

/*
 * extern unsigned char __arch_x86_atomic_xor
 * 	(unsigned char* V, unsigned char x);
 */
	.globl __arch_x86_atomic_xor_byte
	.type	__arch_x86_atomic_xor_byte, @function
__arch_x86_atomic_xor_byte:
#ifndef __x86_64__
	mov	%reg_si, %reg_ax
	lock xorb %al, (%reg_di)
#else
	lock xorb %sil, (%reg_di)
#endif
	ret
	.size __arch_x86_atomic_xor_byte, . - __arch_x86_atomic_xor_byte

/*
 * extern unsigned short __arch_x86_atomic_xor_word
 * 	(unsigned short* V, unsigned short x);
 */
	.globl __arch_x86_atomic_xor_word
	.type	__arch_x86_atomic_xor_word, @function
__arch_x86_atomic_xor_word:
	lock xorw %si, (%reg_di)
	ret
	.size __arch_x86_atomic_xor_word, . - __arch_x86_atomic_xor_word

/*
 * extern unsigned int __arch_x86_atomic_xor_doubleword
 * 	(unsigned int* V, unsigned int x);
 */
	.globl __arch_x86_atomic_xor_doubleword
	.type	__arch_x86_atomic_xor_doubleword, @function
__arch_x86_atomic_xor_doubleword:
	lock xorl %esi, (%reg_di)
	ret
	.size __arch_x86_atomic_xor_doubleword, . - __arch_x86_atomic_xor_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_xor_quadword
 * 	(unsigned long long* V, unsigned long long x);
 */
	.globl __arch_x86_atomic_xor_quadword
	.type	__arch_x86_atomic_xor_quadword, @function
__arch_x86_atomic_xor_quadword:
	lock rex xorq %rsi, (%reg_di)
	ret
	.size __arch_x86_atomic_xor_quadword, . - __arch_x86_atomic_xor_quadword
#endif /* __x86_64__ */

/*
 * atomic_test_and_set_bit_word/doubleword/quadword
 * _________________________________________________________________________ ░░░▒▒▓█ */

/*
 * extern int __arch_x86_atomic_test_and_set_bit_word
 * 	(unsigned short* V, unsigned int bit);
 */
	.globl __arch_x86_atomic_test_and_set_bit_word
	.type	__arch_x86_atomic_test_and_set_bit_word, @function
__arch_x86_atomic_test_and_set_bit_word:
	xor	%reg_ax, %reg_ax
	lock bts %si, (%reg_di)
	setc	%al
	ret
	.size __arch_x86_atomic_test_and_set_bit_word, . - __arch_x86_atomic_test_and_set_bit_word

/*
 * extern int __arch_x86_atomic_test_and_set_bit_doubleword
 * 	(unsigned int* V, unsigned int bit);
 */
	.globl __arch_x86_atomic_test_and_set_bit_doubleword
	.type	__arch_x86_atomic_test_and_set_bit_doubleword, @function
__arch_x86_atomic_test_and_set_bit_doubleword:
	xor	%reg_ax, %reg_ax
	lock bts %esi, (%reg_di)
	setc	%al
	ret
	.size __arch_x86_atomic_test_and_set_bit_doubleword, . - __arch_x86_atomic_test_and_set_bit_doubleword

#ifdef __x86_64__
/*
 * extern int __arch_x86_atomic_test_and_set_bit_quadword
 * 	(unsigned long long* V, unsigned int bit);
 */
	.globl __arch_x86_atomic_test_and_set_bit_quadword
	.type	__arch_x86_atomic_test_and_set_bit_quadword, @function
__arch_x86_atomic_test_and_set_bit_quadword:
	xor	%reg_ax, %reg_ax
	lock rex bts %rsi, (%reg_di)
	setc	%al
	ret
	.size __arch_x86_atomic_test_and_set_bit_quadword, . - __arch_x86_atomic_test_and_set_bit_quadword
#endif /* __x86_64__ */

/*
 * atomic_test_and_clear_bit_word/doubleword/quadword
 * _________________________________________________________________________ ░░░▒▒▓█ */

/*
 * extern int __arch_x86_atomic_test_and_clear_bit_word
 * 	(unsigned short* V, unsigned int bit);
 */
	.globl __arch_x86_atomic_test_and_clear_bit_word
	.type	__arch_x86_atomic_test_and_clear_bit_word, @function
__arch_x86_atomic_test_and_clear_bit_word:
	xor	%reg_ax, %reg_ax
	lock btr %si, (%reg_di)
	setc	%al
	ret
	.size __arch_x86_atomic_test_and_clear_bit_word, . - __arch_x86_atomic_test_and_clear_bit_word

/*
 * extern int __arch_x86_atomic_test_and_clear_bit_doubleword
 * 	(unsigned int* V, unsigned int bit);
 */
	.globl __arch_x86_atomic_test_and_clear_bit_doubleword
	.type	__arch_x86_atomic_test_and_clear_bit_doubleword, @function
__arch_x86_atomic_test_and_clear_bit_doubleword:
	xor	%reg_ax, %reg_ax
	lock btr %esi, (%reg_di)
	setc	%al
	ret
	.size __arch_x86_atomic_test_and_clear_bit_doubleword, . - __arch_x86_atomic_test_and_clear_bit_doubleword

#ifdef __x86_64__
/*
 * extern int __arch_x86_atomic_test_and_clear_bit_quadword
 * 	(unsigned long long* V, unsigned int bit);
 */
	.globl __arch_x86_atomic_test_and_clear_bit_quadword
	.type	__arch_x86_atomic_test_and_clear_bit_quadword, @function
__arch_x86_atomic_test_and_clear_bit_quadword:
	xor	%reg_ax, %reg_ax
	lock rex btr %rsi, (%reg_di)
	setc	%al
	ret
	.size __arch_x86_atomic_test_and_clear_bit_quadword, . - __arch_x86_atomic_test_and_clear_bit_quadword
#endif /* __x86_64__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
