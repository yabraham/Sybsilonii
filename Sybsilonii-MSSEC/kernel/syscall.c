
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/syscall.c                                                                **
 **  Description: Kernel system call management.                                                  **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/thread.h>
#include <classes/threads/thread_classes.h>
#include <syscall.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <kernel/kernel_address_space.h>
#include <time/timer_handling.h>
#include <kernel.h>
#include <syslogger.h>
#include <debugging.h>
#include <utilities/function_macros.h>
#include <boot/boot_print.h>

/* -------------------------------------------------------------------------------------------------- */

#define BOOT_PRINTF_PREFIX_syscall					"Syscall"
#define BOOT_PRINTF_PREFIX_CONTINUATION_syscall	"       "

#define SYSCALL_GENERAL_ERROR_MESSAGE																										\
			\
	 SYSLOG_PRF_PREFIX(kernel) "(tid:%lu,%s:%s) "__CONSOLE_ANSI_SEQ_ERROR "(!) ERROR:" __CONSOLE_ANSI_SEQ_RESET		\
		" Failed to invoke the %s call function " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u" __CONSOLE_ANSI_SEQ_RESET			\
		" on CPU #%u (%s): " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET ". "

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_invoke_syscall_handler
 * Description   : Execute the system call associated with the syscall descriptor @syscall.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @function  - The system call function (service number).
 *                 @argument1 - The 1st argument passed with the syscall (hopefully in a register)
 *                 @argument2 - The 2nd argument passed with the syscall (hopefully in a register)
 *                 @argument3 - The 3rd argument passed with the syscall (hopefully in a register)
 *                 @thread    - The userland thread invoking the system call.
 *                 @arguments - The rest of arguments to the system call passed by the caller thread.
 *                 @output    - The result of the system call.
 * Return        : Status (SUCCESS if anything went well, otherwise __sys_Status_ERROR_xxxx)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : 1. @arguments and @output parameters may point to userland (swappable) memory.
 *                 2. @arguments may point to read-only memory.
 *******************************************************************************************************/

extern status_t
__syscall_invoke_syscall_handler (long syscall_function, thread_t* thread, const void* ctx, void* arguments)
{
	debug_printf_function_trace("syscall=%ld,thread=%p,ctx=%p,arguments=%p", syscall_function, thread, ctx, arguments);

	function_precondition ( thread != NULL );
	function_precondition ( ctx != NULL );
	function_precondition ( arguments != NULL );
	function_precondition ( IS_VALID_THREAD_OBJECT(thread) );
	function_precondition ( thread->syscalls_table != NULL );

	const cpu_t *const cpu = __sys_current_cpu;

	/* Validate that the passed system call function is indeed valid (recognized) by the thread. */
	if ( unlikely ( !__syscall_verify_is_valid_syscall(syscall_function, thread->syscalls_table) ) ) {
		syslog_printf_error(SYSCALL_GENERAL_ERROR_MESSAGE __CONSOLE_ENDL,
								  thread_tid(thread), thread_typename(thread), thread_name(thread), thread_typename(thread),
								  syscall_function, cpu_index(cpu), cpu_name(cpu),
								  _error_description(__sys_Status_ERROR_Invalid_Syscall_Function));
		return __sys_Status_ERROR_Invalid_Syscall_Function;
	}

	assert ( syscall_function >= 0 );
	assert ( syscall_function < thread->syscalls_table->sct_nr_syscalls );

	const __syscall_table_t *const syscalls_table = thread->syscalls_table;
	/* Grab the system call vector specified by @syscall_function. */
	const __syscall_descriptor_t *const syscall = &syscalls_table->sct_syscalls[syscall_function];

	/* Validate that the arguments and other information passed along with the system call are sufficient, valid (e.g. accessible)
	 * and do not compromise the integrity of the kernel. */
	status_t status = __syscall_validate_system_call(syscalls_table, syscall, thread, ctx, arguments);

	if ( unlikely ( status != SUCCESS ) ) {
		syslog_printf_error(SYSCALL_GENERAL_ERROR_MESSAGE __CONSOLE_ENDL,
								  thread_tid(thread), thread_typename(thread), thread_name(thread), thread_typename(thread),
								  syscall_function, cpu_index(cpu), cpu_name(cpu), _error_description(status));
		return status;
	}

	/* Sanitize the arguments and other information passed along with the system call. */
	status = __syscall_sanitize_system_call(syscalls_table, syscall, thread, ctx, arguments);

	if ( unlikely ( status != SUCCESS ) ) {
		syslog_printf_error(SYSCALL_GENERAL_ERROR_MESSAGE __CONSOLE_ENDL,
								  thread_tid(thread), thread_typename(thread), thread_name(thread), thread_typename(thread),
								  syscall_function, cpu_index(cpu), cpu_name(cpu), _error_description(status));
		return status;
	}

#ifdef DEBUG
	syslog_printf_debug("System call function %u (‘%s’) was invoked by thread ‘%s’ (tid: %lu) on CPU #%u (%s). " __CONSOLE_ENDL,
							  syscall->scd_fn_code, syscall->scd_name, thread_name(thread), thread_tid(thread), cpu_index(cpu), cpu_name(cpu));
#endif /* DEBUG */

	function_precondition ( syscall->scd_function != NULL );

	/* Execute the system call implementing function - @output <- function(@syscall, @arguments) on behalf of @thread. */
	status = (* syscall->scd_function) (syscall, thread, ctx, arguments);

	if ( unlikely ( status != SUCCESS ) ) {
		if ( _status_is_warning(status) )
			syslog_printf_warning("System call function %u invoked by thread ‘%s’ (tid: %lu) on CPU #%u (%s) returned a warning: %s " __CONSOLE_ENDL,
										 syscall_function, thread_name(thread), thread_tid(thread), cpu_index(cpu), cpu_name(cpu), _status_description(status));
		else /* _status_is_error(status) */
			syslog_printf_error("System call function %u invoked by thread ‘%s’ (tid: %lu) on CPU #%u (%s) returned an error: %s " __CONSOLE_ENDL,
									  syscall_function, thread_name(thread), thread_tid(thread), cpu_index(cpu), cpu_name(cpu), _status_description(status));
	} else {
#ifdef DEBUG
		syslog_printf_debug("System call function %u (‘%s’) invoked by thread ‘%s’ (tid: %lu) %scompleted%s on CPU #%u (%s)%s%s. " __CONSOLE_ENDL,
								  syscall->scd_function, syscall->scd_name, thread_name(thread), thread_tid(thread),
								  (status == SUCCESS || _status_is_warning(status)) ? ""					: "could not be ",
								  (status == SUCCESS || _status_is_warning(status)) ? " successfully" : "",
								  cpu_index(cpu), cpu_name(cpu),
								  (status == SUCCESS) ? "" : (_status_is_warning(status) ? " with a warning: " : " because of an error: "),
								  (status == SUCCESS) ? "" : _status_description(status));
#endif /* DEBUG */
	}

	return status;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_validate_system_call
 * Description   : Validate the arguments and other information passed along with the system call.
 * Return        : TRUE in case the given syscall was validated successfully and the syscall request
 *                 can proceed, otherwise FALSE in which case the system call should be aborted.
 *******************************************************************************************************/

extern status_t
__syscall_validate_system_call (const __syscall_table_t* syscalls_table, const __syscall_descriptor_t* syscall,
										  const thread_t* thread, const void* ctx, const void* arguments)
{
	debug_printf_function_trace("syscalls_table=%p,syscall=%p,thread=%p,ctx=%p,arguments=%p", syscalls_table, syscall, thread, ctx, arguments);

	function_precondition ( syscalls_table != NULL );
	function_precondition ( syscalls_table->sct_nr_syscalls > 0 );
	function_precondition ( thread != NULL );
	function_precondition ( syscall != NULL );
	function_precondition ( syscall->scd_function != NULL );

//	const long function = syscall->scd_fn_code;

	status_t status = __sys_Status_ERROR_System_Call;

	if ( unlikely ( syscall->scd_nr_arguments > 0 && arguments == NULL ) )
		return __sys_Status_ERROR_Invalid_Syscall_Parameters;

	if ( syscall->scd_fn_validate != NULL )
		if ( (status = syscall->scd_fn_validate(syscall, thread, ctx, arguments)) != SUCCESS )
			return status;

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_sanitize_system_call
 * Description   : Santizie the arguments and other information passed along with the system call from
 *                 userland to the kernel in order to prevent kernel compromise and security breaches.
 * Return        : TRUE in case the given syscall was successfully sanitized and the syscall request
 *                 can proceed, otherwise FALSE in which case the system call should be aborted.
 *******************************************************************************************************/

extern status_t
__syscall_sanitize_system_call (const __syscall_table_t* syscalls_table, const __syscall_descriptor_t* syscall,
										  thread_t* thread, const void* ctx, void* arguments)
{
	debug_printf_function_trace("syscalls_table=%p,syscall=%p,thread=%p,ctx=%p,arguments=%p", syscalls_table, syscall, thread, ctx, arguments);

	function_precondition ( syscalls_table != NULL );
	function_precondition ( syscalls_table->sct_nr_syscalls > 0 );
	function_precondition ( syscall != NULL );
	function_precondition ( thread != NULL );
	function_precondition ( syscall->scd_function != NULL );

//	const long function = syscall->scd_fn_code;

	status_t status = __sys_Status_ERROR_System_Call;

	if ( syscall->scd_fn_sanitize != NULL )
		if ( (status = syscall->scd_fn_sanitize(syscall, thread, ctx, arguments)) != SUCCESS )
			return status;

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __asm_syscall_starting_system_call
 * Description   : Called by architecture-specific system call code on the beginning of a system call
 *                 and after entering kernel space.
 *******************************************************************************************************/

extern void
__asm_syscall_starting_system_call (cpu_t* cpu)
{
	function_precondition ( __sys_current_thread != NULL );
	__sys_current_thread->active_address_space = __sys_kernel_addrspace;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __asm_syscall_ending_system_call
 * Description   : Called by architecture-specific system call code before finishing servicing the
 *                 system call and just before returning to userland.
 *******************************************************************************************************/

extern void
__asm_syscall_ending_system_call (cpu_t* cpu)
{
	function_precondition ( __sys_current_thread != NULL );
	__sys_current_thread->active_address_space = __mm_to_addrspace(__sys_current_thread->address_space);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
