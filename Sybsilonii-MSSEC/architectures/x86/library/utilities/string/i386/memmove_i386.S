
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memmove_32.S                                                                    **
 **  Description: Implementation of C memmove() for non-overlapping memory copy.                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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
#include <system/configuration.h>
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

	.p2align 4,,15
	.globl __arch_x86_memmove
	.type	__arch_x86_memmove, @function
__arch_x86_memmove:
/*
 * Parameters:
 *  @reg_di = dst : the destination memory pointer.
 *  @reg_si = src : the source memory pointer.
 *  @reg_dx = n   : the number of bytes to move.
 */
	push %ebp
	push %edi
	push %esi
	push %ebx
	mov 20(%esp), %ebp
	mov 28(%esp), %ecx
	mov 24(%esp), %esi
	mov %ebp, %edi

	cmp $16, %ecx
	jb	1f
	cmp %edi, %esi
	jb	2f
	cmp $680, %ecx
	jb 3f
	mov %esi, %ebx
	xor %edi, %ebx
	and $0xff, %ebx
	jz 4f
3:
	sub $16, %ecx
3:
	sub $16, %ecx
	mov 0*4(%esi), %ebx
	mov 1*4(%esi), %eax
	mov %ebx, 0*4(%edi)
	mov %eax, 1*4(%edi)
	mov 2*4(%esi), %ebx
	mov 3*4(%esi), %eax
	mov %ebx, 2*4(%edi)
	mov %eax, 3*4(%edi)
	lea 0x10(%esi), %esi
	lea 0x10(%edi), %edi
	jae 3b
	add $16, %ecx
	jmp 1f
	.p2align 4
4:
	mov -4(%esi, %ecx), %ebx
	lea -4(%edi, %ecx), %eax
	shr $2, %ecx
	rep movsl
	mov %ebx, (%eax)
	jmp 11f
	.p2align 4
6:
	mov (%esi), %ebx
	mov %edi, %eax
	lea -4(%esi, %ecx), %esi
	lea -4(%edi, %ecx), %edi
	shr $2, %ecx
	std
	rep movsl
	mov %ebx,(%eax)
	cld
	jmp 11f
	.p2align 4
2:
	cmp  $680, %ecx
	jb 5f
	mov %esi, %ebx
	xor %edi, %ebx
	and $0xff, %ebx
	jz 6b
5:
	add %ecx, %esi
	add %ecx, %edi
	sub $16, %ecx
7:
	sub $16, %ecx
	mov -1*4(%esi), %ebx
	mov -2*4(%esi), %eax
	mov  %ebx, -1*4(%edi)
	mov  %eax, -2*4(%edi)
	mov -3*4(%esi), %ebx
	mov -4*4(%esi), %eax
	mov  %ebx, -3*4(%edi)
	mov  %eax, -4*4(%edi)
	lea  -0x10(%esi), %esi
	lea  -0x10(%edi), %edi
	jae 7b
	add $16, %ecx
	sub %ecx, %esi
	sub %ecx, %edi
	.p2align 4
1:
	cmp $8, %ecx
	jb 8f
	mov 0*4(%esi), %ebx
	mov 1*4(%esi), %eax
	mov -2*4(%esi, %ecx), %edx
	mov -1*4(%esi, %ecx), %esi
	mov  %ebx, 0*4(%edi)
	mov  %eax, 1*4(%edi)
	mov  %edx, -2*4(%edi, %ecx)
	mov  %esi, -1*4(%edi, %ecx)
	jmp 11f
	.p2align 4
8:
	cmp $4, %ecx
	jb 9f
	mov 0*4(%esi), %ebx
	mov -1*4(%esi, %ecx), %eax
	mov  %ebx, 0*4(%edi)
	mov  %eax, -1*4(%edi, %ecx)
	jmp 11f
	.p2align 4
9:
	cmp $2, %ecx
	jb 10f
	movw 0*2(%esi), %dx
	movw -1*2(%esi, %ecx), %bx
	movw %dx, 0*2(%edi)
	movw %bx, -1*2(%edi, %ecx)
	jmp 11f
	.p2align 4
10:
	cmp $1, %ecx
	jb 11f
	movb (%esi), %cl
	movb %cl, (%edi)
	.p2align 4
11:
	popl	%ebx
	mov	%ebp, %eax
	popl	%esi
	popl	%edi
	popl	%ebp
	ret
	.size __arch_x86_memmove, . - __arch_x86_memmove
