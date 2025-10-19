
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    context-switch.c                                                                **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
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
#include <architecture/primitives/context_switch.h>
#include <thread.h>
#include <syslogger.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

#ifndef __arch_begin_context_switch
#	define __arch_begin_context_switch(_new_thread, _old_thread)
#endif /* !__arch_begin_context_switch */

#ifndef __arch_finish_context_switch
#	define __arch_finish_context_switch(_new_thread, _old_thread)
#endif /* !__arch_finish_context_switch */

#ifndef PLATFORM
#	define	__platform_begin_context_switch(new_thread, old_thread)
#	define	__platform_finish_context_switch(new_thread, old_thread)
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
 * Function Name : __context_switch
 * Description   : Perform context switch from one thread to another, switching between the address
 *                 spaces and the machine states (mostly processor registers).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @old_thread - The old thread to switch from.
 *                 @new_thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @new_thread) UNLESS @new_thread==@old_thread.
 *******************************************************************************************************/

extern asmlinkage void
__context_switch (thread_t *const restrict new_thread, thread_t *const restrict active_thread) __asmlinkage
{
	debug_printf_function_trace("new_thread=%p,active_thread=%p", new_thread, active_thread);

	function_precondition ( new_thread != NULL );
	function_precondition ( active_thread != NULL );

	/* Context switching is expensive! Do not call me irresponsibly... */
	function_precondition ( new_thread != active_thread );

	function_precondition ( IS_VALID_THREAD_OBJECT(new_thread) );
	function_precondition ( IS_VALID_THREAD_OBJECT(active_thread) );

#ifdef DEBUG
	syslog_printf_debug(__CTX_SWITCH_PREFIX " Switching the execution context on CPU %lu to %s thread ‘%s’ @ %p (from %s thread ‘%s’ @ %p)... " __CONSOLE_ENDL,
		__sys_current_cpu_index,
		thread_typename(new_thread), thread_name(new_thread), new_thread,
		thread_typename(active_thread), thread_name(active_thread), active_thread);
#endif /* DEBUG */

	__arch_begin_context_switch(new_thread, active_thread);
	__platform_begin_context_switch(new_thread, active_thread);

	__arch_save_stackpointer(active_thread);
	__sys_assign_current_thread(new_thread);

	assert ( upcast(thread_t,__class_Thread,new_thread) != NULL );
	assert ( ((new_thread->type == __sys_thread_type_USER || new_thread->type == __sys_thread_type_DRIVER) && new_thread->syscalls_stack != 0)
				|| (new_thread->type != __sys_thread_type_USER && new_thread->type != __sys_thread_type_DRIVER) );

	assert ( __sys_current_thread != NULL );
	assert ( __sys_current_thread == new_thread );

	address_space_t *const new_thread_addrspace = new_thread->active_address_space;
	address_space_t *const active_thread_addrspace = active_thread->active_address_space;

	function_precondition ( new_thread_addrspace != NULL );

	__address_space_switch(new_thread_addrspace, active_thread_addrspace);

	__arch_finish_context_switch(new_thread, active_thread);
	__platform_finish_context_switch(new_thread, active_thread);

	/* commit any pending operations before transferring control. */
//	memory_barrier_full;

	/* On return - restore the machine registers and pass control to @new_thread. */
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __address_space_switch
 * Description   : Switch to the new address space @new_addrspace from @active_addrspace.
 * Notes         : Return status object on error (SUCCESS if successful).
 ******************************************************************************************/

extern asmlinkage address_space_t *
__address_space_switch (address_space_t *const restrict new_addrspace, address_space_t *const restrict active_addrspace) __asmlinkage
{
	debug_printf_function_trace("new_addrspace=%p,active_addrspace=%p", new_addrspace, active_addrspace);

	function_precondition ( new_addrspace != NULL );

	function_precondition ( __ooc_check_upcast(__class_ProgramAddressSpace, new_addrspace) || __ooc_check_upcast(__class_KernelAddressSpace, new_addrspace) );
	function_precondition ( (active_addrspace != NULL && (__ooc_check_upcast(__class_ProgramAddressSpace, active_addrspace) || __ooc_check_upcast(__class_KernelAddressSpace, active_addrspace))) || active_addrspace == NULL );

	__arch_begin_program_addrspace_switch(new_addrspace, active_addrspace);
	__platform_begin_program_addrspace_switch(new_addrspace, active_addrspace);

	if ( unlikely ( new_addrspace == active_addrspace ) ) {
#ifdef DEBUG
		syslog_printf_debug(__CTX_SWITCH_PREFIX " The new and old address spaces are the same (‘%s’ @ %p) -> skipping address space switch." __CONSOLE_ENDL,
			mm_addrspace_name(active_addrspace), active_addrspace);
#endif /* DEBUG */
		return new_addrspace;
	}

#ifdef DEBUG
	if ( active_addrspace ) {
		syslog_printf_debug(__CTX_SWITCH_PREFIX " Switching the address space on CPU %lu to ‘%s’ (%p) type ‘%s’ (%p) from the address space ‘%s’ (%p) type ‘%s’ (%p)... " __CONSOLE_ENDL,
			__sys_current_cpu_index, mm_addrspace_name(new_addrspace), new_addrspace, mm_addrspace_typename(new_addrspace), mm_addrspace_type(new_addrspace),
			mm_addrspace_name(active_addrspace), active_addrspace, mm_addrspace_typename(active_addrspace), mm_addrspace_type(active_addrspace));
	} else {
		syslog_printf_debug(__CTX_SWITCH_PREFIX " Switching the address space on CPU %lu to ‘%s’ (%p) type ‘%s’ (%p)... " __CONSOLE_ENDL,
			__sys_current_cpu_index, mm_addrspace_name(new_addrspace), new_addrspace, mm_addrspace_typename(new_addrspace), mm_addrspace_type(new_addrspace));
	}
#endif /* DEBUG */

	__arch_switch_to_address_space(new_addrspace);

	__arch_finish_program_addrspace_switch(new_addrspace, active_addrspace);
	__platform_finish_program_addrspace_switch(new_addrspace, active_addrspace);

	return new_addrspace;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
