
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_increment_decrement_primitives.S                                         **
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
 *  @reg_di - the destination variable to increment.
 * Return:
 *  @reg_ax - the older value of the variable.
 *
 * ATOMICALLY {
 *   (%reg_ax) <- (%reg_di)
 *   (%reg_di) <- 1
 *   (%reg_di) <- (%reg_di) + 1
 * }
 */

/*
 * extern unsigned char __arch_x86_atomic_increment_byte (unsigned char* V);
 */
	.globl __arch_x86_atomic_increment_byte
	.type	__arch_x86_atomic_increment_byte, @function
__arch_x86_atomic_increment_byte:
	mov	$1, %al
	lock	xadd %al, (%reg_di)
	ret
	.size __arch_x86_atomic_increment_byte, . - __arch_x86_atomic_increment_byte

/*
 * extern unsigned short __arch_x86_atomic_increment_word (unsigned short* V);
 */
	.globl __arch_x86_atomic_increment_word
	.type	__arch_x86_atomic_increment_word, @function
__arch_x86_atomic_increment_word:
	mov	$1, %ax
	lock	xadd %ax, (%reg_di)
	ret
	.size __arch_x86_atomic_increment_word, . - __arch_x86_atomic_increment_word
/*
 * extern unsigned int __arch_x86_atomic_increment_doubleword (unsigned int* V);
 */
	.globl __arch_x86_atomic_increment_doubleword
	.type	__arch_x86_atomic_increment_doubleword, @function
__arch_x86_atomic_increment_doubleword:
	mov	$1, %eax
	lock	xadd %eax, (%reg_di)
	ret
	.size __arch_x86_atomic_increment_doubleword, . - __arch_x86_atomic_increment_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_increment_quadword (unsigned long long* V);
 */
	.globl __arch_x86_atomic_increment_quadword
	.type	__arch_x86_atomic_increment_quadword, @function
__arch_x86_atomic_increment_quadword:
	mov	$1, %rax
	lock	xadd %rax, (%reg_di)
	ret
	.size __arch_x86_atomic_increment_quadword, . - __arch_x86_atomic_increment_quadword
#endif /* __x86_64__ */

/*
 * Parameters:
 *  @reg_di - the destination variable to decrement.
 * Return:
 *  @reg_ax - the older value of the variable.
 *
 * ATOMICALLY {
 *   (%reg_ax) <- (%reg_di)
 *   (%reg_di) <- -1
 *   (%reg_di) <- (%reg_di) - 1
 * }
 */

/*
 * extern unsigned char __arch_x86_atomic_decrement_byte (unsigned char* V);
 */
	.globl __arch_x86_atomic_decrement_byte
	.type	__arch_x86_atomic_decrement_byte, @function
__arch_x86_atomic_decrement_byte:
	mov	$-1, %al
	lock	xadd %al, (%reg_di)
	ret
	.size __arch_x86_atomic_decrement_byte, . - __arch_x86_atomic_decrement_byte

/*
 * extern unsigned short __arch_x86_atomic_decrement_word (unsigned short* V);
 */
	.globl __arch_x86_atomic_decrement_word
	.type	__arch_x86_atomic_decrement_word, @function
__arch_x86_atomic_decrement_word:
	mov	$-1, %ax
	lock	xadd %ax, (%reg_di)
	ret
	.size __arch_x86_atomic_decrement_word, . - __arch_x86_atomic_decrement_word

/*
 * extern unsigned int __arch_x86_atomic_decrement_doubleword (unsigned int* V);
 */
	.globl __arch_x86_atomic_decrement_doubleword
	.type	__arch_x86_atomic_decrement_doubleword, @function
__arch_x86_atomic_decrement_doubleword:
	mov	$-1, %eax
	lock	xadd %eax, (%reg_di)
	ret
	.size __arch_x86_atomic_decrement_doubleword, . - __arch_x86_atomic_decrement_doubleword

#ifdef __x86_64__
/*
 * extern unsigned long long __arch_x86_atomic_decrement_quadword (unsigned long long* V);
 */
	.globl __arch_x86_atomic_decrement_quadword
	.type	__arch_x86_atomic_decrement_quadword, @function
__arch_x86_atomic_decrement_quadword:
	mov	$-1, %rax
	lock	xadd %rax, (%reg_di)
	ret
	.size __arch_x86_atomic_decrement_quadword, . - __arch_x86_atomic_decrement_quadword
#endif /* __x86_64__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
