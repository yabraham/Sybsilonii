
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    syscall_handling.h                                                              **
 **  Description: This file contains defintions and macros related to x86 system call mechanism.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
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
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_SYSCALL_HANDLING_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_SYSCALL_HANDLING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#ifndef __ASSEMBLY__
#include <classes/interrupt.h>
#include <architecture/machine/syscalls.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/cpu.h>
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#include <architecture/multiprocessor/mps.h>
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */
#endif /* __ASSEMBLY__ */

/* --------------------------------------------------------------------------------------------------- */

#ifndef __ASSEMBLY__

/*
 * struct __arch_x86_syscall - The abstraction for an syscall in the x86 environment.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_syscall {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object_t _baseclass_;		/* __arch_x86_syscall : syscall (__arch_x86_syscall is an syscall object) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_syscall_t;

typedef __arch_x86_syscall_t arch_syscall_t;

typedef struct __arch_x86_syscall_context {

	union {
		__arch_x86_SYSCALL_execution_context_t		syscall_processor_context;
		__arch_x86_SYSENTER_execution_context_t	sysenter_processor_context;
	};

} __arch_x86_syscall_context_t;

typedef __x86_syscall_return_t (*__arch_x86_syscall_handler_t) (__arch_x86_syscall_context_t*);

#endif /* !__ASSEMBLY__ */

#ifdef __x86_64__
#	define __x86_SYSCALLCTX_OFFSET_syscall_processor_context		0
#	define __x86_SYSCALLCTX_OFFSET_sysenter_processor_context	0
#	define __x86_SYSCALLCTX_size											(__x86_SYSCALLCTX_OFFSET_syscall_processor_context + __x86_SYSCALL_CTXFRM_size)
#else /* __i386__ */
#	define __x86_SYSCALLCTX_OFFSET_syscall_processor_context		0
#	define __x86_SYSCALLCTX_OFFSET_sysenter_processor_context	0
#	define __x86_SYSCALLCTX_size											(__x86_SYSCALLCTX_OFFSET_sysenter_processor_context + __x86_SYSENTER_CTXFRM_size)
#endif /* __x86_64__ */

#ifndef __ASSEMBLY__

_Static_assert_struct_layout(__arch_x86_syscall_context_t, syscall_processor_context,	__x86_SYSCALLCTX_OFFSET_syscall_processor_context);
_Static_assert_struct_layout(__arch_x86_syscall_context_t, sysenter_processor_context,	__x86_SYSCALLCTX_OFFSET_sysenter_processor_context);
_Static_assert_struct_sizeof(__arch_x86_syscall_context_t,										__x86_SYSCALLCTX_size);

#	ifdef __platform_setup_kernel_syscall_handling
#		define __arch_x86_setup_kernel_syscall_handling __platform_setup_kernel_syscall_handling
#	else
extern void __arch_x86_setup_kernel_syscall_handling (__arch_x86_cpu_t* x86cpu);
#	endif

extern void __arch_x86_kernel_SYSCALL_prologue_handler (void);
extern void __arch_x86_kernel_SYSCALL_epilogue_handler (void);

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_SYSCALL_HANDLING_H__ */
