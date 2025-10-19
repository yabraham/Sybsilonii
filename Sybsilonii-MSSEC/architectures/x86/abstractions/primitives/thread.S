
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    thread.S                                                                        **
 **  Description: Support functions for implementing thread primitives on i386/x86-64 platforms.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** The following features are part of the architectural state of logical processors within Intel **
 ** 64 or IA-32 architecture:                                                                     **
 **                                                                                               **
 **  • Duplicated for each logical processor.                                                     **
 **  • Shared by logical processors in a physical processor.                                      **
 **  • Shared or duplicated, depending on the implementation.                                     **
 **                                                                                               **
 ** The following features are duplicated for each logical processor:                             **
 **  • General purpose registers (EAX, EBX, ECX, EDX, ESI, EDI, ESP, and EBP)                     **
 **  • Segment registers (CS, DS, SS, ES, FS, and GS)                                             **
 **  • EFLAGS and EIP registers. Note that the CS and EIP/RIP registers for each logical          **
 **    processor point to the instruction stream for the thread being executed by the logical     **
 **    processor.                                                                                 **
 **  • x87 FPU registers (ST0 through ST7, status word, control word, tag word, data operand poi- **
 **    -nter, and instruction pointer).                                                           **
 ** • MMX registers (MM0 through MM7)                                                             **
 ** • XMM registers (XMM0 through XMM7) and the MXCSR register                                    **
 ** • Control registers and system table pointer registers (GDTR, LDTR, IDTR, task register)      **
 ** • Debug registers (DR0, DR1, DR2, DR3, DR6, DR7) and the debug control MSRs                   **
 ** • Machine check global status (IA32_MCG_STATUS) and machine check capability (IA32_MCG_CAP)   **
 **   MSRs.                                                                                       **
 ** • Thermal clock modulation and ACPI Power management control MSRs.                            **
 ** • Time stamp counter MSRs.                                                                    **
 ** • Most of the other MSR registers, including the page attribute table (PAT) with some         **
 **   exceptions.                                                                                 **
 ** • Local APIC registers.                                                                       **
 ** • Additional general purpose registers (R8-R15), XMM registers (XMM8-XMM15), control regist-  **
 **   -er, IA32_EFER (x86-64bit processors.)                                                      **
 **                                                                                               **
 ** The following features are shared by logical processors:                                      **
 ** • Memory type range registers (MTRRs)                                                         **
 **                                                                                               **
 ** Whether the following features are shared or duplicated is implementation-specific:           **
 ** • IA32_MISC_ENABLE MSR (MSR address 1A0H)                                                     **
 ** • Machine check architecture (MCA) MSRs (except for the IA32_MCG_STATUS and IA32_MCG_CAP      **
 **   MSRs)                                                                                       **
 ** • Performance monitoring control and counter MSRs.                                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/segment.h>
#include <architecture/machine/assembly.h>
#include <machine/execution_contexts.h>
#include <machine/stack.h>

/* ---------------------------------------------------------------------------------------------------- */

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
 * extern void __arch_x86_execute_thread (thread_t* thread, machine_execution_context_t* thread_ctx);
 */
	.globl __arch_x86_execute_thread
	.type	__arch_x86_execute_thread, @function
	.align CACHE_LINE_SIZE
__arch_x86_execute_thread:
	/* _______________________________________________________________________________________________
	 * NOTICE: The stack frame and the execution context was already set up by one of the
	 * thread init functions - __arch_x86_init_*_thread_execution_context().
	 * Here the code just save needed state and swap the active stack for the thread. */
/*
 * Parameters:
 *  %{e|r}di: @thread:     Pointer to the thread to execute.
 *  %{e|r}si: @thread_ctx: Pointer to the execution context of the thread to execute.
 */
	cli
	mov	__x86_CTXFRM_OFFSET_sp(%reg_si), %reg_sp
	/* The thread entry point @entry_function (%reg_ax) and its sole parameter (%reg_di) have been set up by the
	 * function ‘__arch_x86_init_kernel|system|driver|userland_thread_execution_context’ when the thread was created.
	 * (See ‘architectures/x86/include/architecture/machine/execution_contexts.h’ for the format of the IRET frame.) */
	/* Set up an IRET frame on the stack for the thread. */
	push	__x86_CTXFRM_OFFSET_ss(%reg_si)
	push	__x86_CTXFRM_OFFSET_sp(%reg_si)
	push	__x86_CTXFRM_OFFSET_flags(%reg_si)
	orl	$__arch_x86_FLAGS_IF, (%reg_sp)	/* enforce interrupts enabled for non-kernel modes in [E|R]FLAGS */
	push	__x86_CTXFRM_OFFSET_cs(%reg_si)
	push	__x86_CTXFRM_OFFSET_ip(%reg_si)
	push	%reg_si
	/* The generic architecture-independent context switching. */
	/* __execute_thread() expects its parameters [%reg_di] as [@switchto_thread].
	 * so these registers should not be modified (or properly restored from stack before the call.) */
	call	__execute_thread
	pop	%reg_dx
	/* Set up the initial registers state on the initial stackframe of @thread,
	 * by function ‘__arch_x86_init_kernel/system/driver/userland_thread_execution_context’ when the thread was created. */
	__arch_x86_asm_restore_state_on_context_switch_macro(%reg_dx)
	/* Note: %reg_dx is no longer pointing at @switchto_thread_ctx (machine execution context of the new thread. */
	/* Switch to the new thread and finish interrupt processing (return from interrupt) */
	iret /* pass control to the new thread */
	.size __arch_x86_execute_thread, . - __arch_x86_execute_thread

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
