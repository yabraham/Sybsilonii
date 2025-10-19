
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dispatcher.h                                                                    **
 **  Description: This is the header of thread dispatcher which assigns a thread to be executed.  **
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
#if !defined ( __SYBSILONII_SCHEDULER_DISPATCHER_H__ )
#define __SYBSILONII_SCHEDULER_DISPATCHER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <classes/thread.h>
#include <architecture/dispatcher.h>

/* --------------------------------------------------------------------------------------------------- */

static inline status_t __scheduler_dispatch_thread (thread_scheduler_t* scheduler, thread_t* thread);

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : scheduler_thread_dispatch
 * Description   : Dispatch (send to the processor for execution) a thread.
 **********************************************************************************************/

static inline status_t
scheduler_dispatch_thread (void* _scheduler, void* _thread)
{
	thread_scheduler_t *const scheduler = dynamic_cast(thread_scheduler_t,__class_ThreadScheduler,_scheduler);
	thread_t *const thread = dynamic_cast(thread_t,__class_Thread,_thread);

	return __scheduler_dispatch_thread(scheduler, thread);
}

static inline status_t
__scheduler_dispatch_thread (thread_scheduler_t* scheduler, thread_t* thread)
{
	debug_printf_function_trace("scheduler=%p,thread=%p", scheduler, thread);

	function_precondition ( scheduler != NULL );
	function_precondition ( thread != NULL );

	cpu_set_switchto_thread(scheduler->cpu, thread);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULER_DISPATCHER_H__ */
