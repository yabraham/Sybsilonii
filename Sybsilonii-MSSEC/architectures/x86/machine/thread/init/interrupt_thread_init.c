
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : interrupt_thread_init.c                                                        **
 **  Description : Interrupt thread x86-specific initialization macros and supporting functions.  **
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <thread.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cpuid.h>
#include <architecture/machine/cpu/cpu_init.h>
#include <architecture/machine/descriptors.h>
#include <architecture/kernel/segments.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/kernel/address_space.h>
#include <architecture/kernel/tables.h>
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	include <architecture/multiprocessor/smp.h>
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */
#include <architecture/cpu_vendors.h>
#include <architecture/init/timers_init.h>
#include <machine/execution_contexts/interrupt_execution_context.h>
#include <memory-management/mm_percpu_memory.h>
#include <kernel/objects.h>
#include <locale/symbols.h>

/* --------------------------------------------------------------------------------------------------- */

#define DEFAULT_INTERRUPT_THREAD_FLAGS	(__arch_x86_FLAGS_AC)
#define interrupt_thread_init_subject_fmt(_cpu_idx, ...) "cpu%u", (_cpu_idx), __VA_ARGS__

static void init_interrupt_thread_execution_context (interrupt_thread_t* intr_thread);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_init_interrupt_thread
 * Description   : Perform x86-specific interrupt thread initialization on thread object @thread.
 ********************************************************************************************************/

extern status_t
__arch_x86_init_interrupt_thread (interrupt_thread_t *const intr_thread)
{
	debug_printf_function_trace("intr_thread=%p", intr_thread);
	function_precondition ( intr_thread != NULL );
	init_interrupt_thread_execution_context(intr_thread);
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : init_interrupt_thread_execution_context
 * Description   : Perform x86-specific interrupt thread initialization on thread object @thread.
 ********************************************************************************************************/

static void
init_interrupt_thread_execution_context (interrupt_thread_t *const intr_thread)
{
	debug_printf_function_trace("intr_thread=%p", intr_thread);

	function_precondition ( intr_thread != NULL );

	extern asmlinkage void __arch_x86_interrupt_thread_entry (void) __asmlinkage;
	extern asmlinkage void __arch_x86_interrupt_thread_exit (void) __asmlinkage;

	thread_t *const thread = upcast(thread_t,__class_Thread,intr_thread);

	thread->stackpointer = (char *) thread->stack_descriptor.stack_pointer + thread->stack_descriptor.stack_size;	/* stacks grows downwards. */

	unsigned long* stackframe = (unsigned long *) thread->stackpointer;

	function_precondition ( thread->stackpointer != NULL );
	function_precondition ( thread->execution_context != NULL );

	debug_printf_trace("the initial stackframe pointer of interrupt thread ‘%s’ (%p) is %p.",
							 thread_name(intr_thread), intr_thread, stackframe);

	/*
	 * Set up the inital stackframe of the new thread.
	 *
	 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	 * !!! NOTICE: The order of which the stackframe is assembled (i.e. the order of assignment statements)                           !!!
	 * !!!         is highly dependent on the assembly functions ‘__arch_x86_interrupt_thread_entry’ and ‘__arch_x86_context_switch’. !!!
	 * !!!         _ANY_ mismatch will break the execution flow.                                                                      !!!
	 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	 */

	interrupt_thread_execution_context_t *const execution_context = thread->execution_context;
	assert ( execution_context != NULL );

	/* install the thread's exit function (return address -> RA) */
	* --stackframe = (unsigned long) __arch_x86_interrupt_thread_exit;

	thread->stackpointer = stackframe;

	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.ip = (unsigned long) __arch_x86_interrupt_thread_entry;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.si = (unsigned long) execution_context;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.sp = (unsigned long) thread->stackpointer;	/* stackframe(-1)=RA */
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.bx = (unsigned long) thread->entry_function;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.di = (unsigned long) thread->context_argument;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.flags = __arch_x86_FLAGS_IF;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.cs = __KERNEL_CS;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.ss = __KERNEL_SS;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.fs = (unsigned long) __sys_current_cpu; /* %fs: Current CPU pointer */
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.gs = (unsigned long) __sys_current_thread; /* %gs: Current thread pointer */

	/* Enable the features: Protection Enable, Paging, Write-Protect, Numeric Error, Monitor Coprocessor, Alignment Mask */
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.cr0 =
		__arch_x86_CR0_PE | __arch_x86_CR0_PG | __arch_x86_CR0_WP | __arch_x86_CR0_NE	| __arch_x86_CR0_MP | __arch_x86_CR0_AM;
	/* Enable the features: Physical Address Extension (PAE), Operating System Support for FXSAVE and FXRSTOR instructions (OSFXSR),
	 *                      Operating System Support for Unmasked SIMD Floating-Point Exceptions (OSXMMEXCPT),
	 *                      Page Size Extensions (PSE) - 4-MByte pages, Machine-Check Enable (MCE), Page Global Enable (PGE)
	 *                      PCID-Enable Bit (PCIDE) and User-Mode Instruction Prevention (UMIP). */
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.cr4 =
		__arch_x86_CR4_PAE | __arch_x86_CR4_OSFXSR | __arch_x86_CR4_OSXMMEXCPT | __arch_x86_CR4_PSE | __arch_x86_CR4_DE \
			| __arch_x86_CR4_MCE | __arch_x86_CR4_PGE | __arch_x86_CR4_PCIDE | __arch_x86_CR4_UMIP | __arch_x86_CR4_FSGSBASE;

	/* Writes to CR8 are reflected into the APIC Task Priority Register (TPR) which interacts
	 * with the local APIC by temporarily blocking specific (low-priority) interrupts from
	 * interrupting a high-priority task. */
	unsigned long priority = __timer_priority_mask(~thread->priority) >> __arch_x86_CR8_TPL_SHIFT;
	* (unsigned long *) &execution_context->ixc_architecture_ctx.iec_machine_ctx.cr8 = __arch_x86_CR8_TPL(priority);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
