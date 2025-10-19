
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt_handling.h                                                            **
 **  Description: This file contains defintions and macros related to x86 interrupt mechanism.    **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_INTERRUPT_HANDLING_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_INTERRUPT_HANDLING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#ifndef __ASSEMBLY__
#include <classes/interrupt.h>
#include <architecture/machine/interrupts/interrupt.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/cpu.h>
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	include <architecture/multiprocessor/mps.h>
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */
#endif /* __ASSEMBLY__ */

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef enum {
	__x86_Interrupt_HANDLED_Successfully = __intret_Interrupt_HANDLED_Successfully,
} __x86_interrupt_return_t;

typedef enum __arch_x86_interrupt_type {

	__arch_x86_INT_Level_Sensitive			= 1,	/* Level sensitive interrupt trigger mode */
	__arch_x86_INT_Edge_Triggered				= 2,	/* Edge-triggerred interrupt mode */
	__arch_x86_INT_Interrupt_Types_NR		= __arch_x86_INT_Edge_Triggered,

} __arch_x86_interrupt_type_t;

typedef struct __arch_x86_interrupt_context {

	unsigned long											vector;
	__arch_x86_interrupt_type_t						type;
	__arch_x86_cpu_t									*	cpu;
	__arch_x86_interrupt_execution_context_t		interrupt_context;

} __arch_x86_interrupt_context_t;

typedef __x86_interrupt_return_t (*__arch_x86_interrupt_handler_t) (__arch_x86_interrupt_context_t*);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

extern asmlinkage leafcall void __arch_x86_enable_interrupts (void) __asmlinkage __leafcall;
extern asmlinkage leafcall void __arch_x86_disable_interrupts (void) __asmlinkage __leafcall;

extern leafcall void __arch_x86_disable_interrupts_save_state (unsigned long* stat) __leafcall;
extern leafcall void __arch_x86_restore_interrupts_saved_state (const unsigned long* stat) __leafcall;

#endif /* __ASSEMBLY__ */

#define __arch_enable_interrupts		__arch_x86_enable_interrupts
#define __arch_disable_interrupts	__arch_x86_disable_interrupts

#define __arch_disable_interrupts_save_state(_state)	__arch_x86_disable_interrupts_save_state(_state)
#define __arch_restore_interrupts_saved_state(_state)	__arch_x86_restore_interrupts_saved_state(_state)

#endif /* !__ASSEMBLY__ */

#ifdef __x86_64__
#	define __x86_INTRCTX_OFFSET_vector			0
#	define __x86_INTRCTX_OFFSET_type				(__x86_INTRCTX_OFFSET_vector			+ 8)
#	define __x86_INTRCTX_OFFSET_cpu				(__x86_INTRCTX_OFFSET_type				+ 8)
#	define __x86_INTRCTX_OFFSET_interrupt_ctx	(__x86_INTRCTX_OFFSET_cpu				+ 8)
#	define __x86_INTRCTX_size						(__x86_INTRCTX_OFFSET_interrupt_ctx	+ __x86_INTR_CTXFRM_size)
#else
#	define __x86_INTRCTX_OFFSET_vector			0
#	define __x86_INTRCTX_OFFSET_type				(__x86_INTRCTX_OFFSET_vector			+ 4)
#	define __x86_INTRCTX_OFFSET_cpu				(__x86_INTRCTX_OFFSET_type				+ 4)
#	define __x86_INTRCTX_OFFSET_interrupt_ctx	(__x86_INTRCTX_OFFSET_cpu				+ 4)
#	define __x86_INTRCTX_size						(__x86_INTRCTX_OFFSET_interrupt_ctx	+ __x86_INTR_CTXFRM_size)
#endif /* __x86_64__ */

#ifndef __ASSEMBLY__
_Static_assert_struct_layout(__arch_x86_interrupt_context_t, vector, 				__x86_INTRCTX_OFFSET_vector);
_Static_assert_struct_layout(__arch_x86_interrupt_context_t, type, 					__x86_INTRCTX_OFFSET_type);
_Static_assert_struct_layout(__arch_x86_interrupt_context_t, cpu, 					__x86_INTRCTX_OFFSET_cpu);
_Static_assert_struct_layout(__arch_x86_interrupt_context_t, interrupt_context, 	__x86_INTRCTX_OFFSET_interrupt_ctx);
_Static_assert_struct_sizeof(__arch_x86_interrupt_context_t, 							__x86_INTRCTX_size);
#	ifdef __platform_setup_kernel_interrupts_handling
#		define __arch_x86_setup_kernel_external_interrupts_handling __platform_setup_kernel_interrupts_handling
#	else
extern void __arch_x86_setup_kernel_external_interrupts_handling (__arch_x86_cpu_t* x86cpu);
#	endif
#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__
#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_INTERRUPT_HANDLING_H__ */
