
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    thread.h                                                                        **
 **  Description: This is the abstract base class for threads also known as light-weight process  **
 **               (LWP).                                                                          **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_THREAD_H__ )
#define __SYBSILONII_THREAD_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <classes/thread.h>
#include <context-switch.h>
#include <kernel/scheduler.h>
#include <classes/threads/thread_classes.h>
#include <schedulers/thread/thread_scheduler_class.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>

/* ---------------------------------------------------------------------------------------------------- */

/* Run the thread @_thread (dispatch it over to the CPU) immediately bypassing the scheduler queue.
 * NOTE: Using this macro is discouraged. Use this macro only when avoiding scheduling latency is
 *       critical or when thread scheduling services is not yet available.
 */
static inline void __thread_execute (void* thread)
{
	thread_t *const ____THREAD = upcast(thread_t,__class_Thread,thread);
	assert ( ____THREAD != NULL );
	assert ( ____THREAD->execution_context != NULL );
	__sys_assign_current_thread (____THREAD);
	__arch_execute_thread(____THREAD, ____THREAD->execution_context);
}

static inline status_t __sys_yield_current_thread (void)
{
#ifdef __ARCH_HAS_CURRENT_THREAD_YIELD_SUPPORT__
	return __arch_yield_current_thread();
#else	/* !__ARCH_HAS_CURRENT_THREAD_YIELD_SUPPORT__ */
	/* Run the system scheduler to select a thread to execute or continue to run the current thread. */
	thread_scheduler_t* scheduler;
	for_each_thread_scheduler_class (__sys_current_cpu, scheduler)
		if ( thread_scheduler_dispatch_next_thread(scheduler) == SUCCESS ) break;
#endif /* __ARCH_HAS_CURRENT_THREAD_YIELD_SUPPORT__ */
	return SUCCESS;
}

static inline void thread_context_switch (const __context_switch_program_t* ctx_prog, thread_t *restrict new_thread,
														__sys_thread_type_t active_thread_type);

static inline void thread_prepare_context_switch (thread_t *restrict active_thread, thread_t *restrict new_thread,
																  const __execution_context_caller_frame_context_t* caller_ctx);

static inline status_t thread_run (thread_handle_t thread);
static inline status_t thread_suspend (thread_handle_t thread);
static inline status_t thread_resume (thread_handle_t thread);
static inline status_t thread_terminate (thread_handle_t thread);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_context_switch
 * Description   : Perform context switch from one thread to another.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @old_thread - The old thread to switch from.
 *                 @new_thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @new_thread) UNLESS @new_thread==@old_thread.
 *******************************************************************************************************/

static inline void
thread_context_switch (const __context_switch_program_t* ctx_prog,
							  thread_t *restrict const new_thread, const __sys_thread_type_t active_thread_type)
{
	function_precondition ( ctx_prog != NULL );
	function_precondition ( ctx_prog->switch_context != NULL );
	function_precondition ( new_thread != NULL );
		;
	ctx_prog->switch_context(ctx_prog, new_thread, active_thread_type);
}

static inline void
thread_prepare_context_switch (thread_t *restrict active_thread, thread_t *restrict new_thread,
										 const __execution_context_caller_frame_context_t *const caller_ctx)
{
	function_precondition ( active_thread != NULL );
	function_precondition ( active_thread->prepare_context_switch != NULL );
	function_precondition ( new_thread != NULL );
	function_precondition ( caller_ctx != NULL );
		;
	active_thread->prepare_context_switch(active_thread, new_thread, caller_ctx);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

/*******************************************************************************************************
 * Function Name : thread_run
 * -----------------------------------------------------------------------------------------------------
 * Description   : Execute the given thread previously created by *_thread_allocate.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to execute.
 *                 @cpu    - The CPU on which to execute the given thread @thread.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static inline status_t
thread_run (thread_handle_t _thread)
{
	debug_printf_function_trace("thread=%p", _thread);

	function_precondition ( __object_is_thread(_thread) );
	function_precondition ( __object_is_cpu(__sys_current_cpu) );

	thread_t* thread = static_cast(thread_t*,_thread);

	/* Enqueue the new driver thread to the CPU runqueue. */
	return thread_scheduler_enqueue_thread(thread->scheduler, thread);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_terminate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Forcibly terminate the execution of a running thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to terminate.
 * Return        : None.
 *******************************************************************************************************/

static inline status_t
thread_terminate (thread_handle_t _thread)
{
	debug_printf_function_trace("thread=%p", _thread);

	function_precondition ( _thread != NULL );
	function_precondition ( static_cast(thread_t*,_thread) != __class_Thread );
	function_precondition ( upcast(thread_t,__class_Thread,_thread)->terminate_thread != NULL );

	debug_printf_trace("Terminating executing of thread ‘%s’ tid %lu... ", object_name(_thread), tidof(_thread));

	const thread_t *const thread = upcast(thread_t,__class_Thread,_thread);

	return thread->terminate_thread(_thread);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_suspend
 * -----------------------------------------------------------------------------------------------------
 * Description   : Suspend a running thread and put it in the waiting queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to suspend.
 * Return        : None.
 *******************************************************************************************************/

static inline status_t
thread_suspend (thread_handle_t _thread)
{
	debug_printf_function_trace("thread=%p", _thread);

	function_precondition ( _thread != NULL );
	function_precondition ( static_cast(thread_t*,_thread) != __class_Thread );
	function_precondition ( upcast(thread_t,__class_Thread,_thread)->suspend_thread != NULL );

	debug_printf_trace("Suspending executing of thread ‘%s’ tid %lu... ", object_name(_thread), tidof(_thread));

	const thread_t *const thread = upcast(thread_t,__class_Thread,_thread);

	return thread->suspend_thread(_thread);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_resume
 * -----------------------------------------------------------------------------------------------------
 * Description   : Resume execution of a previosuly suspended thread and put it back in the runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to resume execution of.
 * Return        : None.
 *******************************************************************************************************/

static inline status_t
thread_resume (thread_handle_t _thread)
{
	debug_printf_function_trace("thread=%p", _thread);

	function_precondition ( _thread != NULL );
	function_precondition ( static_cast(thread_t*,_thread) != __class_Thread );
	function_precondition ( upcast(thread_t,__class_Thread,_thread)->resume_thread != NULL );

	debug_printf_trace("Resuming execution of thread ‘%s’ tid %lu... ", object_name(_thread), tidof(_thread));

	const thread_t *const thread = upcast(thread_t,__class_Thread,_thread);

	return thread->resume_thread(_thread);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_THREAD_H__ */
