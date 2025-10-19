
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/syscall/syscall_exit.S                                                  **
 **  Description: The (assembly) exit point for the system call mechanism.                        **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/system.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/assembly.h>
#include <architecture/machine/cpu.h>
#include <context-switch.h>

/* ---------------------------------------------------------------------------------------------------- */

	.extern __sys_Scheduling_return_next_thread

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System call exit implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .text, "ax", @progbits

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_syscall_return_processing
 * Description   : Post system call processing.
 *******************************************************************************************************/

/*
 * extern void __arch_x86_syscall_return_processing (void)
 */
	.globl __arch_x86_syscall_return_processing
	.type __arch_x86_syscall_return_processing, @function
	.align 8
__arch_x86_syscall_return_processing:
	/* Assuming reg_gs has been set up in the interrupt entry by the 'swapgs' instruction. */
	/* Query the scheduler for any pending rescheduling... */
1:	sub	$__CTXSWT_PARAMS_BLK_size, %reg_sp	/* allocate on-stack memory for the output of `__sys_Scheduling_return_next_thread' */
	/* __sys_Scheduling_return_next_thread (cpu_t* cpu, __context_switch_parameters_block_t* out_ctx) */
	__arch_x86_asm_return_current_cpu_macro(%reg_di)
	mov	%reg_sp, %reg_si
	/* %{e|r}di = @cpu (input)
	 * %{e|r}si = @out_ctx (output) */
	call	__sys_Scheduling_return_next_thread
	test	%reg_ax, %reg_ax
	jz		1f
	/* ... Scheduling is pending so need to switch to the thread that the scheduler has picked. */
/*
 * Parameters for calling __arch_x86_context_switch() below (__CTXSWT_PARAMS_BLK_*):
 *  %{e|r}di: @new_thread:        Pointer to the new thread to switch to.
 *  %{e|r}si: @active_thread:     Pointer to the active thread to switch away from (usually `__sys_current_thread').
 *  %{e|r}dx: @new_thread_ctx:    Pointer to the machine execution context of the new thread.
 *  %{e|r}cx: @active_thread_ctx: Pointer to the machine execution context of the active thread.
 */
	mov	__CTXSWT_PARAMS_BLK_OFFSET_switchto_thread(%reg_sp),		%reg_di
	mov	__CTXSWT_PARAMS_BLK_OFFSET_active_thread(%reg_sp),			%reg_si
	mov	__CTXSWT_PARAMS_BLK_OFFSET_switchto_thread_ctx(%reg_sp),	%reg_dx
	mov	__CTXSWT_PARAMS_BLK_OFFSET_active_thread_ctx(%reg_sp),	%reg_cx
	/*
	 * PERFORM THE SWITCH: */
	jmp	__arch_x86_context_switch_from_interrupt /* (%reg_di, %reg_si, %reg_dx, %reg_cx) */
	/*
	 * ... No rescheduling is pending so just SYSRET back to the thread
	 * (return to the syscall entry code that will issue the ‘SYSRET’ instruction. */
1:	add	$__CTXSWT_PARAMS_BLK_size, %reg_sp	/* free the on-stack memory of `__sys_Scheduling_return_next_thread' */
	ret
	.size __arch_x86_syscall_return_processing, . - __arch_x86_syscall_return_processing

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
