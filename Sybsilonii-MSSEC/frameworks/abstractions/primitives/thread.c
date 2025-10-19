
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    thread.c                                                                        **
 **  Description: Abstracted primitives dealing with threads.                                     **
 ** _____________________________________________________________________________________________ **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <system_configuration.h>
#include <context-switch.h>
#include <machine/execution_contexts.h>
#include <thread.h>
#include <syslogger.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

#ifndef __arch_begin_thread_execute
#	define __arch_begin_thread_execute(_thread)	{;}
#endif /* !__arch_begin_thread_execute */

#ifndef __arch_finish_thread_execute
#	define __arch_finish_thread_execute(_thread)	{;}
#endif /* !__arch_finish_thread_execute */

#ifndef PLATFORM
#	define	__platform_begin_thread_execute(thread)	{;}
#	define	__platform_finish_thread_execute(thread)	{;}
#endif /* !PLATFORM */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __execute_thread
 * Description   : Perform context switch to a given thread but discarding the active context.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @thread)
 *******************************************************************************************************/

extern asmlinkage void
__execute_thread (thread_t *const restrict thread) __asmlinkage
{
	debug_printf_function_trace("thread=%p", thread);

	function_precondition ( thread != NULL );
	function_precondition ( IS_VALID_THREAD_OBJECT(thread) );

#ifdef DEBUG
	syslog_printf_debug(__CTX_SWITCH_PREFIX " Executing the thread ‘%s’ @ %p on CPU %u... " __CONSOLE_ENDL,
		thread_name(thread), thread, __sys_current_cpu_index);
#endif /* DEBUG */

	__arch_begin_thread_execute(thread);
	__platform_begin_thread_execute(thread);

	__sys_assign_current_thread(thread);

	__percpu_system_running_state_t *const pcpu_state = &mm_percpu(__sys_percpu_system_running_state);
	assert ( pcpu_state != NULL );

	assert ( upcast(thread_t,__class_Thread,thread) != NULL );
	assert ( ((thread->type == __sys_thread_type_USER || thread->type == __sys_thread_type_DRIVER) && thread->syscalls_stack != 0)
				|| (thread->type != __sys_thread_type_USER && thread->type != __sys_thread_type_DRIVER) );

	pcpu_state->pcpu_systate_syscall_stack = (ulong) thread->syscalls_stack;	/* might be NULL for non-userland and non-drivers threads */

	address_space_t *const thread_addrspace = thread->active_address_space;

	function_precondition ( thread_addrspace != NULL );

	__address_space_switch_to(thread_addrspace);

	__arch_finish_thread_execute(thread);
	__platform_finish_thread_execute(thread);

	/* On return - restore the machine registers and pass control to @thread. */
}

/* _______________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : __address_space_switch_to
 * Description   : Switch to the new address space @addrspace without saving the information of
 *                 the active address space before as it is done by address_space_switch
 * Notes         : Return status object on error (SUCCESS if successful).
 **************************************************************************************************/

extern asmlinkage address_space_t *
__address_space_switch_to (address_space_t* addrspace) __asmlinkage
{
	debug_printf_function_trace("addrspace=%p", addrspace);

	function_precondition ( addrspace != NULL );

	function_precondition ( __ooc_check_upcast(__class_ProgramAddressSpace, addrspace) || __ooc_check_upcast(__class_KernelAddressSpace, addrspace) );

	__arch_begin_program_addrspace_switch_to(addrspace);
	__platform_begin_program_addrspace_switch_to(addrspace);

#ifdef DEBUG
	syslog_printf_debug(__CTX_SWITCH_PREFIX " Switching the address space on CPU %lu to ‘%s’ (%p) type ‘%s’ (%p)... " __CONSOLE_ENDL,
			__sys_current_cpu_index, mm_addrspace_name(addrspace), addrspace, mm_addrspace_typename(addrspace), mm_addrspace_type(addrspace));
#endif /* DEBUG */

	__arch_switch_to_address_space(addrspace);

	__arch_finish_program_addrspace_switch_to(addrspace);
	__platform_finish_program_addrspace_switch_to(addrspace);

	return addrspace;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
