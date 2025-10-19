
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hal/classes/thread.c                                                            **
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

/* --------------------------------------------------------------------------------------------------- */

#include <thread.h>
#include <context-switch.h>
#include <architecture/machine/thread/thread_init.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	thread_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		thread_destructor		(void *const self);

static thread_t* thread_init
	(thread_t* thread, status_t* status, const __oca_thread_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const thread_t _ThreadClass_ = {
	._baseclass_ = {
		.name				= "thread",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= thread_constructor,
			.destruct	= thread_destructor,
			.size			= sizeof(thread_t),
			.alignment	= alignof(thread_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_ThreadClass_,
		},
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const thread_t *const __class_Thread = &_ThreadClass_;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_init
 * Description   : Initialize a newly allocated thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The instance of the thread class to be initialized.
 * Return        : A pointer to the initialized thread @thread or NULL on error (out-of-memory).
 *******************************************************************************************************/

static thread_t*
thread_init (thread_t *const thread, status_t *const status, const __oca_thread_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("thread=%p,status=%p,creation_arguments=%p", thread, status, creation_arguments);

	const thread_entry_function_t		function		= creation_arguments->function;
	void *const								context		= creation_arguments->context;
	const address_space_t *const		addrspace	= creation_arguments->addrspace;
	const machine_stack_descriptor_t	stack_desc	= creation_arguments->stack_descriptor;
	const thread_priority_t				priority		= creation_arguments->priority;

	debug_printf_trace("thread=%p,function=%p,context=%p,addrspace=%p,stack_ptr=%p,stack_size=%zu,priority=%u",
							 thread, function, context, addrspace, stack_desc.stack_pointer, stack_desc.stack_size, priority);

	function_precondition ( thread != NULL );
	function_precondition ( __ooc_is_object(thread) );
	function_precondition ( stack_desc.stack_pointer != NULL );
	function_precondition ( stack_desc.stack_size > 0 );
	function_precondition ( addrspace != NULL );
	function_precondition ( function != NULL );

	__arch_preinit_thread(thread);

	thread->tid		  = creation_arguments->tid;
	thread->priority = priority;
	thread->state	  = Thread_State_Suspended;

	thread->entry_function	 = function;
	thread->context_argument = context;

	thread->address_space		  = __mm_to_program_addrspace(addrspace);
	thread->active_address_space = __mm_to_addrspace(thread->address_space);
	thread->execution_context	  = NULL;

	debug_printf_trace("thread@%p(‘%s’): thread->entry_function=%p,thread->context_argument=%p.",
							 thread, thread_name(thread), thread->entry_function, thread->context_argument);

	thread->syscalls_table = NULL;	/* initialized by userland and driver threads */
	thread->syscalls_stack = NULL;	/* initialized by userland and driver threads */

	thread->stack_descriptor = stack_desc;
	/* Runtime stack setup -> This should be properly (re)initialized by the architecture-specific
	 * code function __arch_postinit_thread below. */
	thread->stackpointer	= NULL;	/* checked against != NULL by the postcondition */
	thread->stack_size	= stack_desc.stack_size;

#if 0
	/* Scheduling context depends on the specific scheduler
 	 * this thread will be attached to so this is deferred. */
	thread->scheduling_context = NULL;
#else
	thread->scheduling_context = kmemallocate(sizeof(*thread->scheduling_context));
	if ( unlikely ( thread->scheduling_context == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
#endif

	assert ( thread->scheduling_context != NULL );

	__sched_ctx_allocated_time_quantom(thread->scheduling_context) = 0;
	__sched_ctx_current_time_quantom(thread->scheduling_context) = 0;

	static_cpumask_init(&thread->cpu_affinity_cpumask);
	static_cpumask_init(&thread->cpu_allowed_cpumask);

	/* Forbid thread assignment to any cpu before initialization is completed;
	 * thread will assigned to cpu set in later stage. */
	cpumask_clear_all_idxs(&thread->cpu_affinity_cpumask);
	/* TODO: Uncomment these two lines: */
#if 0
	if ( parameters != NULL )
		cpumask_copy(&thread->cpu_affinity_cpumask, &parameters->cpu_affinity);
#endif
	cpumask_clear_all_idxs(&thread->cpu_allowed_cpumask);

	list_init(&thread->childrens);
	list_init(&thread->siblings);

	atomic_counter_init(&thread->preemption_disabled_counter, 0);

	thread->wait_chain_routine_address = (unsigned long) &thread_init;

	thread->exit_status = 0;

#ifdef CONFIG_COLLECT_SCHEDULING_STATISTICS
	memset(&thread->statistics, 0, sizeof(thread->statistics));
#endif /* CONFIG_COLLECT_SCHEDULING_STATISTICS */

	thread->state = Thread_State_Ready;

	__arch_postinit_thread(thread);

	debug_printf_trace("thread@%p(‘%s’): thread->stackpointer=%p,thread->stack_size=%zu.",
							 thread, thread_name(thread), thread->stackpointer, thread->stack_size);

	function_postcondition ( thread->address_space != NULL );
	function_postcondition ( thread->entry_function != NULL );
	function_postcondition ( thread->stackpointer != NULL );
	function_postcondition ( thread->stack_size > 0 );

	return thread;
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
 * Function Name : thread_constructor (thread::constructor)
 * Description   : This is the constructor function for the class thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the thread class to be initialized (constructed).
 *                 @name   - The name to give to the constructed thread.
 *                 @parent - The parent of the constructed thread or NULL if no parent.
 *                 @context  - Any parameter (usually a pointer) that is meaningful to the thread.
 * Return        : A pointer to the newly initialized thread.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed threads, therefore the memory for the thread (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
thread_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	thread_t *const self_thread = self;

	const __oca_thread_construction_arguments_t *const creation_arguments =
		(__oca_thread_construction_arguments_t *) vargs;

	/* construction of the thread's part of the object */
	return thread_init (self_thread, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_destructor (thread::destructor)
 * Description   : This is the destructor function for the class thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the thread class to be destroyed.
 * Return        : A pointer to a constructed thread (thread whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
thread_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	debug_printf_trace("deleted the thread object @ %p successfully.", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
