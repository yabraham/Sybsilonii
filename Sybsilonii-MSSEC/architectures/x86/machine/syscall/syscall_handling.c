
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/interrupts/interrupt_handlers.c                                         **
 **  Description: This code is the kernel's IRQ handlers (aka ISRs).                              **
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

#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/syscalls.h>
#include <architecture/kernel/tables.h>
#include <kernel/timer.h>
#include <syscall.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>
#include <syslogger.h>
#include <string.h>
#include <ctype.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

extern const phys_addr_t __sys_kernel_page_tables_physaddr;
extern address_space_t *const __sys_kernel_addrspace;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                         _                                                   //
 //  |  System call enter points implementation  |                                                  //
 //  V                                           V                                                  //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __arch_x86_kernel_SYSCALL_handler
 * Description   : This is the entry point for the x86-64 native fast system call from userspace (privilege ring 3)
 *                 to kernel space (privilege ring 0) triggered by the SYSCALL instruction.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @function  - The system call function number (i.e. the syscall vector)
 *                 @ctx       - The machine SYSCALL instruction context (registers state of the syscall)
 *                 @vargs     - Pointer to the rest of the arguments (if any) pushed on the stack by the caller.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : 1. In case more than two arguments are passed, the rest are pushed into the runtime stack.
 *                 2. Return to usermode is done by the SYSRET or IRET instruction.
 *******************************************************************************************************************/

extern asmlinkage __x86_syscall_return_t
__arch_x86_kernel_SYSCALL_handler (register long function, register __arch_x86_SYSCALL_execution_context_t *const ctx,
											  register void *const vargs) __asmlinkage
{
	debug_printf_function_trace("function=%d,ctx=%p,vargs=%p", function, ctx, vargs);

	function_precondition ( ctx != NULL );
	function_precondition ( vargs != NULL );
	function_precondition ( __object_is_cpu(__sys_current_cpu) );
	function_precondition ( __object_is_thread(__sys_current_thread) );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) != 0 );

#if defined FUNCTION_TRACE && defined DEBUG_VERBOSE
	const __arch_x86_function_call_context_t *const fnctx = vargs;
#endif	/* FUNCTION_TRACE && DEBUG_VERBOSE */

	syslog_printf_debug("x86 System call (SYSCALL) with parameters (fno=%d,arg1=0x%lx,arg2=0x%lx,arg3=0x%lx,ctx=%p,vargs=%p) trapped on CPU #%u (%s) thread ‘%s’ (%p). " __CONSOLE_ENDL,
		function, ctx->sxc_a0, ctx->sxc_a1, ctx->sxc_a2, ctx, vargs,
		__sys_current_cpu_index, __sys_current_cpu_name, __sys_current_thread_name, __sys_current_thread);

#if defined FUNCTION_TRACE && defined DEBUG_VERBOSE
	debugv_printf_trace("  ctx.re_ip     = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_reg_ip);
	debugv_printf_trace("  ctx.reg_flags = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_reg_flags);
	debugv_printf_trace("  ctx.reg_cr3   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_reg_cr3);
	debugv_printf_trace("  ctx.fno       = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_function);
	debugv_printf_trace("  ctx.arg_1st   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_a0);
	debugv_printf_trace("  ctx.arg_2nd   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_a1);
	debugv_printf_trace("  ctx.arg_3rd   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_a2);
	debugv_printf_trace("  ctx.arg_4th   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_a3);
	debugv_printf_trace("  ctx.arg_5th   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), ctx->sxc_a4);
	debugv_printf_trace("vargs.arg_1st   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), fnctx->a0);
	debugv_printf_trace("vargs.arg_2nd   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), fnctx->a1);
	debugv_printf_trace("vargs.arg_3rd   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), fnctx->a2);
	debugv_printf_trace("vargs.arg_4th   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), fnctx->a3);
	debugv_printf_trace("vargs.arg_5th   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), fnctx->a4);
	debugv_printf_trace("vargs.arg_6th   = 0x%*.*lx.", 2 * sizeof(long), 2 * sizeof(long), fnctx->a5);
#endif	/* FUNCTION_TRACE && DEBUG_VERBOSE */

	/* __________________________________________________________________________________________________________________
	 *  Execute the generic system callback function -
	 *   @output <- __syscall_invoke_syscall_handler(@function, @arguments) on behalf of @thread.
	 */
	status_t status = __syscall_invoke_syscall_handler (function, __sys_current_thread, ctx, vargs);

	function_postcondition ( __object_is_cpu(__sys_current_cpu) );
	function_postcondition ( __object_is_thread(__sys_current_thread) );
	function_postcondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) != 0 );

	const __x86_syscall_return_t ret_status =
		likely ( status == SUCCESS ) ? __x86_syscall_status_success
				: _status_is_warning(status) ? __x86_syscall_status_warning : __x86_syscall_status_error;

	return ret_status;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __arch_x86_kernel_SYSENTER_handler
 * Description   : This is the entry point for the x86-64 native fast system call from userspace (privilege ring 3)
 *                 to kernel space (privilege ring 0) triggered by the SYSENTER instruction.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @function  - The system call function number (i.e. the syscall vector)
 *                 @argument1 - The 1st argument to the system call function (depending on the function)
 *                 @argument2 - The 2nd argument to the system call function (depending on the function)
 *                 @argument3 - The 3rd argument to the system call function (depending on the function)
 *                 @ctx       - The machine SYSENTER instruction context (registers state of the syscall)
 *                 @vargs     - Pointer to the rest of the arguments (if any) pushed on the stack by the caller.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : 1. In case more than two arguments are passed, the rest are pushed into the runtime stack.
 *                 2. Return to usermode is done by the SYSEXIT or IRET instruction.
 *******************************************************************************************************************/

extern asmlinkage __x86_syscall_return_t
__arch_x86_kernel_SYSENTER_handler (register long function, register __arch_x86_SYSENTER_execution_context_t *const ctx,
												register void *const vargs) __asmlinkage

{
	debug_printf_function_trace("function=%d,ctx=%p,vargs=%p", function, ctx, vargs);

	function_precondition ( ctx != NULL );
	function_precondition ( vargs != NULL );
	function_precondition ( __object_is_cpu(__sys_current_cpu) );
	function_precondition ( __object_is_thread(__sys_current_thread) );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) != 0 );

#ifdef DEBUG
	function_precondition ( __sys_current_cpu != NULL );
	function_precondition ( __sys_current_thread != NULL );
	syslog_printf_debug("x86 System call (SYSENTER) with parameters (fno=%d,ctx=%p) trapped on CPU #%u (%s) thread ‘%s’ (%p). " __CONSOLE_ENDL,
		function, ctx, cpu_index(__sys_current_cpu), cpu_name(__sys_current_cpu), thread_name(__sys_current_thread), __sys_current_thread);
#endif /* DEBUG */

	function_postcondition ( __object_is_cpu(__sys_current_cpu) );
	function_postcondition ( __object_is_thread(__sys_current_thread) );
	function_postcondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) != 0 );

	/* __________________________________________________________________________________________________________________
	 *  Execute the generic system callback function -
	 *   @output <- __syscall_invoke_syscall_handler(@function, @arguments) on behalf of @thread.
	 */
	status_t status = __syscall_invoke_syscall_handler (function, __sys_current_thread, ctx, vargs);

	const __x86_syscall_return_t ret_status =
		likely ( status == SUCCESS ) ? __x86_syscall_status_success
				: _status_is_warning(status) ? __x86_syscall_status_warning : __x86_syscall_status_error;

	return ret_status;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
