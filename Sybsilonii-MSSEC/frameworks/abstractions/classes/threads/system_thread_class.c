
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hal/classes/threads/system_thread.c                                             **
 **  Description: This is the implementation of the thread class's methods (the constructor       **
 **               and destructor, etc.)                                                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <thread.h>
#include <context-switch.h>
#include <architecture/thread.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/address_spaces/program/system_address_space.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	system_thread_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		system_thread_destructor	(void *const self);

static system_thread_t* system_thread_init
	(system_thread_t *const system_thread, const __oca_system_thread_construction_arguments_t *const creation_arguments);

static status_t execute_system_thread		(thread_t *const thread);
static status_t suspend_system_thread		(thread_t *const thread);
static status_t resume_system_thread		(thread_t *const thread);
static status_t terminate_system_thread	(thread_t *const thread);

static void switch_system_thread_context (const __context_switch_program_t* ctx_prog, thread_t* new_thread, __sys_thread_type_t old_thread_type);
static void prepare_system_thread_context_switch (thread_t *const restrict active_thread, thread_t *const restrict new_thread,
																  const __execution_context_caller_frame_context_t* caller_ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_t _ThreadClass_;

const system_thread_t _SystemThreadClass_ = {
	._baseclass_ = {
		._baseclass_ = {
			.name				= "system_thread",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= system_thread_constructor,
				.destruct	= system_thread_destructor,
				.size			= sizeof(system_thread_t),
				.alignment	= alignof(system_thread_t),
				.base			= (type_descriptor_t *) &_ThreadClass_,
				.Type			= &_SystemThreadClass_,
			},
		},
		.type							= __sys_thread_type_SYSTEM,
		.switch_context			= switch_system_thread_context,
		.prepare_context_switch	= prepare_system_thread_context_switch,
		.execute_thread			= execute_system_thread,
		.terminate_thread			= terminate_system_thread,
		.suspend_thread			= suspend_system_thread,
		.resume_thread				= resume_system_thread,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const system_thread_t *const __class_SystemThread = &_SystemThreadClass_;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : system_thread_init
 * Description   : Initialize a newly allocated system_thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @system_thread - The instance of the system_thread class to be initialized.
 * Return        : A pointer to the initialized system_thread @system_thread
 *                 or NULL on error (out-of-memory).
 *******************************************************************************************************/

static system_thread_t *
system_thread_init (system_thread_t *const system_thread, const __oca_system_thread_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("system_thread=%p,creation_arguments=%p", system_thread, creation_arguments);

	function_precondition ( system_thread != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( __ooc_is_object(system_thread) );

	status_t status = __sys_Status_ERROR_General_Fault;
	thread_t *const thread = upcast(thread_t,__class_Thread,system_thread);

	thread->type = __sys_thread_type_SYSTEM;

	memset(&system_thread->execution_context, 0, sizeof(system_thread->execution_context));

	if ( unlikely ( (status = __arch_init_system_thread(system_thread)) != SUCCESS ) )
		return _MkError(status);

	thread->execution_context = &system_thread->execution_context;

	__arch_init_system_thread_execution_context(system_thread);

	return system_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : execute_system_thread
 * Description   : Execute a system thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The system thread to execute.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
execute_system_thread (thread_t *const thread)
{
	debug_printf_function_trace("thread=%p", thread);
	function_precondition ( thread != NULL );
	context_switch(thread, __sys_current_thread);
	return thread->exit_status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : suspend_system_thread
 * Description   : Suspend (temporarily stop) a system thread execution.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @system_thread - the system thread to suspend.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
suspend_system_thread (thread_t *const system_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resume_system_thread
 * Description   : Resume the execution of a system thread that was previously suspended.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @system_thread - The system thread to resume.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
resume_system_thread (thread_t *const system_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : terminate_system_thread
 * Description   : Terminate a running or suspended system thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @system_thread - The system thread to terminate.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
terminate_system_thread (thread_t *const system_thread)
{
	return 0;
}


/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : switch_system_thread_context
 * Description   : Perform context switch from a system thread to different thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @old_thread - The old thread to switch from.
 *                 @new_thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @new_thread).
 *******************************************************************************************************/

static void
switch_system_thread_context (const __context_switch_program_t *const ctx_prog, thread_t* new_thread, __sys_thread_type_t old_thread_type)
{
	debug_printf_function_trace("ctx_prog=%p,new_thread=%p,old_thread_type=%d", ctx_prog, new_thread, old_thread_type);

	function_precondition ( ctx_prog != NULL );
	function_precondition ( new_thread != NULL );

	const system_execution_context_t *const sxc = (system_execution_context_t*) ctx_prog->execution_context;

	restore_system_execution_context(sxc);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : prepare_system_thread_context_switch
 * Description   : Prepare the system thread to a context switch to a different thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @active_thread - The currently active (system) thread switching from.
 *                 @new_thread    - Then new thread switching to.
 *******************************************************************************************************/

static void
prepare_system_thread_context_switch (thread_t *const restrict active_thread, thread_t *const restrict new_thread,
												  const __execution_context_caller_frame_context_t* caller_ctx)
{
	debug_printf_function_trace("active_thread=%p,new_thread=%p,caller_ctx=%p", active_thread, new_thread, caller_ctx);

	function_precondition ( active_thread != NULL );
	function_precondition ( new_thread != NULL ); /* should have already been verified by thread_context_switch() */
	function_precondition ( active_thread != new_thread ); /* should have already been verified by thread_context_switch() */
	function_precondition ( active_thread->execution_context != NULL );
	function_precondition ( new_thread->execution_context != NULL );
	function_precondition ( typeid(active_thread) == __class_SystemThread );
	function_precondition ( caller_ctx != NULL );

	function_precondition ( IS_VALID_THREAD_OBJECT(active_thread) );
	function_precondition ( IS_VALID_THREAD_OBJECT(new_thread) );

	debug_printf_trace(__CTX_SWITCH_PREFIX " Preparing the system thread ‘%s’ (%p) to context switch to %s ‘%s’ (%p)... ",
		thread_name(active_thread), active_thread, thread_typename(new_thread), thread_name(new_thread), new_thread);

	((system_execution_context_t *) active_thread->execution_context)->sxc_caller_ctx = *caller_ctx;
	save_system_execution_context(active_thread->execution_context);

	cache_prefetch_explicit_read(new_thread->execution_context, sizeof(system_execution_context_t));
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : system_thread_constructor (system_thread::constructor)
 * Description   : This is the constructor function for the class system_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the thread class to be initialized (constructed).
 *                 @name   - The name to give to the constructed thread.
 *                 @parent - The parent of the constructed thread or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the thread.
 * Return        : A pointer to the newly initialized thread.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed threads, therefore the memory for the thread (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
system_thread_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	system_thread_t *const self_thread = self;

	const __oca_system_thread_construction_arguments_t *const creation_arguments =
		(__oca_system_thread_construction_arguments_t *) vargs;

	/* construction of the thread's part of the object */
	system_thread_t *const thread = system_thread_init (self_thread, creation_arguments);

	if ( unlikely ( _isError(thread) ) && status != NULL )
		*status = _status_of_Error(thread);

	return thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : system_thread_destructor (system_thread::destructor)
 * Description   : This is the destructor function for the class system_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the thread class to be destroyed.
 * Return        : A pointer to a constructed thread (thread whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
system_thread_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	debug_printf_trace("deleted the system thread object @ %p successfully.", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
