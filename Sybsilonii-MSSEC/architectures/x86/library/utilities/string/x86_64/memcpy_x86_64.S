
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memcpy.S                                                                        **
 **  Description: Implementation of common C memory manipulation and utility routines for which   **
 **               instructions exist in the x86-64 machine instruction set.                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  this code follows the intel 64 and ia-32 64 "architectures software developer's manual":     **
 **    volumes 2a, 2b, 2c & 2d: instruction set reference.                                        **
 **    volumes 3a, 3b, 3c & 3d: system programming guide.                                         **
 **                                                                                               **
 **  the "intel 64 and ia-32 architectures software developer's manual", volume 1, describes the  **
 **  basic architecture and programming environment of intel 64 and ia-32 processors.             **
 **  the "intel and ia-32 architectures software developer's manual", volumes 2a, 2b, 2c & 2d,    **
 **  describe the instruction set of the processor and the opcode structure.  these volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  the "intel 64 and ia-32 architectures software developer's manual", volumes 3a, 3b, 3c & 3d, **
 **  describe the operating-system support environment of intel 64 and ia-32 processors. these    **
 **  volumes target operating-system and bios designers.                                          **
 **                                                                                               **
 **  any error and mistake in this code not mentioned in the official errata is mine alone (but   **
 **  see license agreement.)                                                                      **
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
#include <architecture/machine/machine_registers.h>
#include <architecture/string.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_MEMCPY_SUPPORT__

/*
 * Parameters:
 *  @reg_di : the destination string pointer.
 *  @reg_si : the source string pointer.
 *  @reg_dx : size in bytes of block to copy.
 */

#ifdef __x86_64__
#	define movs movsq
#else
#	define movs movsl
#endif

/*
 * extern void* __arch_x86_memcpy
 * 	(void* dst, const void* src, size_t n);
 */
	.globl __arch_x86_memcpy
	.type	__arch_x86_memcpy, @function
__arch_x86_memcpy:
	mov	%reg_di, %reg_ax
	mov	%reg_dx, %reg_cx
	shr	$3, %reg_cx
	and	$7, %reg_dx
	rep	movs
	mov	%reg_dx, %reg_cx
	rep	movsb
	ret
	.size __arch_x86_memcpy, . - __arch_x86_memcpy

/*
 * memcpy_fast() - enhanced fast string memcpy. This is faster and
 * simpler than memcpy. Use memcpy_fast() when possible.
 * extern void* __arch_x86_memcpy_fast
 * 	(void* dst, const void* src, size_t n);
 */

	.globl __arch_x86_memcpy_fast
	.type	__arch_x86_memcpy_fast, @function
__arch_x86_memcpy_fast:
	mov %reg_di, %reg_ax
	mov %reg_dx, %reg_cx
	rep movsb
	ret
	.size __arch_x86_memcpy_fast, . - __arch_x86_memcpy_fast

	.globl memcpy_orig
memcpy_orig:
	mov %reg_di, %reg_ax

	cmp $0x20, %reg_dx
	jb .Lhandle_tail

	/*
	 * We check whether memory false dependence could occur,
	 * then jump to corresponding copy mode.
	 */
	cmp  %dil, %sil
	jl .Lcopy_backward
	subq $0x20, %reg_dx
.Lcopy_forward_loop:
	subq $0x20,	%reg_dx

	/*
	 * Move in blocks of 4x8 bytes:
	 */
	mov 0*8(%reg_si),	%r8
	mov 1*8(%reg_si),	%r9
	mov 2*8(%reg_si),	%r10
	mov 3*8(%reg_si),	%r11
	lea 4*8(%reg_si),	%reg_si

	mov %r8, 0*8(%reg_di)
	mov %r9, 1*8(%reg_di)
	mov %r10, 2*8(%reg_di)
	mov %r11, 3*8(%reg_di)
	lea 4*8(%reg_di), %reg_di
	jae .Lcopy_forward_loop
	addl $0x20,	%edx
	jmp  .Lhandle_tail

.Lcopy_backward:
	/*
	 * Calculate copy position to tail.
	 */
	add %reg_dx, %reg_si
	add %reg_dx, %reg_di
	sub $0x20,	%reg_dx
	/*
	 * At most 3 ALU operations in one cycle,
	 * so append NOPS in the same 16 bytes trunk.
	 */
	.p2align 4
.Lcopy_backward_loop:
	sub $0x20,	%reg_dx
	mov -1*8(%reg_si),	%r8
	mov -2*8(%reg_si),	%r9
	mov -3*8(%reg_si),	%r10
	mov -4*8(%reg_si),	%r11
	leaq -4*8(%reg_si),	%reg_si
	movq %r8,		-1*8(%reg_di)
	movq %r9,		-2*8(%reg_di)
	movq %r10,		-3*8(%reg_di)
	movq %r11,		-4*8(%reg_di)
	leaq -4*8(%reg_di),	%reg_di
	jae  .Lcopy_backward_loop

	/*
	 * Calculate copy position to head.
	 */
	addl $0x20,	%edx
	subq %reg_dx,	%reg_si
	subq %reg_dx,	%reg_di
.Lhandle_tail:
	cmpl $16,	%edx
	jb   .Lless_16bytes

	/*
	 * Move data from 16 bytes to 31 bytes.
	 */
	movq 0*8(%reg_si), %r8
	movq 1*8(%reg_si),	%r9
	movq -2*8(%reg_si, %reg_dx),	%r10
	movq -1*8(%reg_si, %reg_dx),	%r11
	movq %r8,	0*8(%reg_di)
	movq %r9,	1*8(%reg_di)
	movq %r10,	-2*8(%reg_di, %reg_dx)
	movq %r11,	-1*8(%reg_di, %reg_dx)
	retq
	.p2align 4
.Lless_16bytes:
	cmpl $8,	%edx
	jb   .Lless_8bytes
	/*
	 * Move data from 8 bytes to 15 bytes.
	 */
	movq 0*8(%reg_si),	%r8
	movq -1*8(%reg_si, %reg_dx),	%r9
	movq %r8,	0*8(%reg_di)
	movq %r9,	-1*8(%reg_di, %reg_dx)
	retq
	.p2align 4
.Lless_8bytes:
	cmpl $4,	%edx
	jb   .Lless_3bytes

	/*
	 * Move data from 4 bytes to 7 bytes.
	 */
	movl (%reg_si), %ecx
	movl -4(%reg_si, %reg_dx), %r8d
	movl %ecx, (%reg_di)
	movl %r8d, -4(%reg_di, %reg_dx)
	retq
	.p2align 4
.Lless_3bytes:
	subl $1, %edx
	jb .Lend
	/*
	 * Move data from 1 bytes to 3 bytes.
	 */
	movzbl (%reg_si), %ecx
	jz .Lstore_1byte
	movzbq 1(%reg_si), %r8
	movzbq (%reg_si, %reg_dx), %r9
	movb %r8b, 1(%reg_di)
	movb %r9b, (%reg_di, %reg_dx)
.Lstore_1byte:
	movb %cl, (%reg_di)

.Lend:
	retq
	.size memcpy_orig, . - memcpy_orig

#endif /* __ARCH_HAS_MEMCPY_SUPPORT__ */
