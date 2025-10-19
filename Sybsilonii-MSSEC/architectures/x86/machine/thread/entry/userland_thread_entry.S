
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    userland_thread_entry.S                                                         **
 **  Description: Thread entry point for userland threads on x86 and x86_64 architectures.        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/boot/mmu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/thread.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/msr.h>
#include <architecture/machine/assembly.h>
#include <architecture/kernel/segments.h>
#include <utilities/alignment.h>

	.section .text, "ax", @progbits

	/*
	 * extern asmlinkage void __arch_x86_userland_thread_entry (void) __asmlinkage;
	 * (Set up an architecture-dependent execution environment for a new userland thread.)
	 * NOTICE: This assembly code should match the exact layout set up by ‘__arch_x86_init_userland_thread_execution_context’.
	 */
#if 0
	.globl __arch_x86_userland_thread_entry
__arch_x86_userland_thread_entry:
	/* Set up the initial machine registers for the thread according to the execution
	 * context set up by function ‘__arch_x86_init_userland_thread’ when the thread was created.
	 * (See ‘architectures/x86/include/architecture/machine/execution_contexts.h’ for the format of the IRET frame.) */
	sub	$(__x86_NR_GPRS * __x86_GPR_SIZE), %reg_sp
	__arch_x86_asm_pop_GPRs_macro
	movw	$__USERLAND_CS, __x86_CTXFRM_OFFSET_cs(%reg_dx)
	movw	$__USERLAND_SS, __x86_CTXFRM_OFFSET_ss(%reg_dx)
	/* Enforce interrupts enabled for non-kernel modes in [E|R]FLAGS */
	orl	$__arch_x86_FLAGS_IF, __x86_CTXFRM_OFFSET_flags(%reg_dx)
	/* Set up an IRET frame on the stack for passing control to the user thread. */
	push	__x86_CTXFRM_OFFSET_ss(%reg_dx)
	push	__x86_CTXFRM_OFFSET_sp(%reg_dx)
	push	__x86_CTXFRM_OFFSET_flags(%reg_dx)
	push	__x86_CTXFRM_OFFSET_cs(%reg_dx)
	push	__x86_CTXFRM_OFFSET_bx(%reg_dx)				/* the entry point in userspace (@thread->entry_function) */
	mov	__x86_CTXFRM_OFFSET_di(%reg_dx), %reg_di	/* the argument to the entry function (@thread->context_argument) */
	xor	%reg_dx, %reg_dx
	iret
2:	ud2
	.size __arch_x86_userland_thread_entry, . - __arch_x86_userland_thread_entry
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
