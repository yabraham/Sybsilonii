
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_load_store_primitives.S                                                  **
 **  Description: Implementation of common C strings manipulation and utility routines for which  **
 **               instructions exist in the x86-64 machine instruction set.                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  According to Intel 64 and IA-32 Architectures Software Developer's Manual, Volume 3 (`System **
 **  Programming Guide') section 8.1.1 - `Guaranteed Atomic Operations', the Intel 486 processor  **
 **  (and newer processors since) guarantees that the following basic memory operations will      **
 **  always be carried out atomically:                                                            **
 **                                                                                               **
 **   1) Reading or writing a byte.                                                               **
 **   2) Reading or writing a word aligned on a 16-bit boundary.                                  **
 **   3) Reading or writing a doubleword aligned on a 32-bit boundary.                            **
 **   4) The Pentium processor (and newer processors since) guarantees also that reading or       **
 **      writing a quadword aligned on a 64-bit boundary will always be carried out atomically.   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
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
 * extern unsigned char __arch_x86_atomic_load_byte
 * 	(const unsigned char *restrict V, unsigned char *restrict value);
 */
	.globl __arch_x86_atomic_load_byte
	.type	__arch_x86_atomic_load_byte, @function
__arch_x86_atomic_load_byte:
	mov (%reg_di), %al
	mov %al, (%reg_si)
	ret
	.size __arch_x86_atomic_load_byte, . - __arch_x86_atomic_load_byte

/*
 * extern unsigned short __arch_x86_atomic_load_word
 * 	(const unsigned short *restrict V, unsigned short *restrict value);
 */
	.globl __arch_x86_atomic_load_word
	.type	__arch_x86_atomic_load_word, @function
__arch_x86_atomic_load_word:
	mov (%reg_di), %ax
	mov %ax, (%reg_si)
	ret
	.size __arch_x86_atomic_load_word, . - __arch_x86_atomic_load_word

/*
 * extern unsigned int __arch_x86_atomic_load_doubleword
 * 	(const unsigned int *restrict V, unsigned int *restrict value);
 */
	.globl __arch_x86_atomic_load_doubleword
	.type	__arch_x86_atomic_load_doubleword, @function
__arch_x86_atomic_load_doubleword:
	mov (%reg_di), %eax
	mov %eax, (%reg_si)
	ret
	.size __arch_x86_atomic_load_doubleword, . - __arch_x86_atomic_load_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_load_quadword
 * 	(const unsigned long long *restrict V, unsigned long long *restrict value);
 */
	.globl __arch_x86_atomic_load_quadword
	.type	__arch_x86_atomic_load_quadword, @function
__arch_x86_atomic_load_quadword:
	mov (%reg_di), %rax
	mov %rax, (%reg_si)
	ret
	.size __arch_x86_atomic_load_quadword, . - __arch_x86_atomic_load_quadword
#endif /* __x86_64__ */

/*
 * extern void __arch_x86_atomic_store_byte
 * 	(unsigned char *restrict V, unsigned char value);
 */
	.globl __arch_x86_atomic_store_byte
	.type	__arch_x86_atomic_store_byte, @function
__arch_x86_atomic_store_byte:
#ifndef __x86_64__
	mov %reg_si, %reg_ax
	movb %al, (%reg_di)
#else
	movb %sil, (%reg_di)
#endif
	ret
	.size __arch_x86_atomic_store_byte, . - __arch_x86_atomic_store_byte

/* extern void __arch_x86_atomic_store_word
 * 	(unsigned short *restrict V, unsigned short value);
 */
	.globl __arch_x86_atomic_store_word
	.type	__arch_x86_atomic_store_word, @function
__arch_x86_atomic_store_word:
	movw %si, (%reg_di)
	ret
	.size __arch_x86_atomic_store_word, . - __arch_x86_atomic_store_word

/*
 * extern void __arch_x86_atomic_store_doubleword
 * 	(unsigned int *restrict V, unsigned int value);
 */
	.globl __arch_x86_atomic_store_doubleword
	.type	__arch_x86_atomic_store_doubleword, @function
__arch_x86_atomic_store_doubleword:
	movl %esi, (%reg_di)
	ret
	.size __arch_x86_atomic_store_doubleword, . - __arch_x86_atomic_store_doubleword

#ifdef __x86_64__
/*
 * extern void __arch_x86_atomic_store_quadword
 * 	(unsigned long long *restrict V, unsigned long long value);
 */
	.globl __arch_x86_atomic_store_quadword
	.type	__arch_x86_atomic_store_quadword, @function
__arch_x86_atomic_store_quadword:
	movq %rsi, (%reg_di)
	ret
	.size __arch_x86_atomic_store_quadword, . - __arch_x86_atomic_store_quadword
#endif /* __x86_64__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
