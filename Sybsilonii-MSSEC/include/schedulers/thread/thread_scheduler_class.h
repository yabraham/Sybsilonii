
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    thread_scheduler.h                                                              **
 **  Description: This is the abstract base class of the thread scheduler classes.                **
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
#if !defined ( __SYBSILONII_SCHEDULERS_THREAD_SCHEDULER_H__ )
#define __SYBSILONII_SCHEDULERS_THREAD_SCHEDULER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <runtime-type-system.h>
#include <timer.h>
#include <classes/cpu.h>
#include <classes/thread.h>
#include <schedulers/scheduler_class.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <context-switch.h>
#include <syslogger.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct thread_scheduler thread_scheduler_t;

/* per-thread information used by the thread scheduler. */
typedef struct thread_scheduler_context thread_scheduler_context_t;

/* The basic round-robin time quantum type */
typedef unsigned long rr_quantum_t;

typedef enum {
	Schedthread_Status_X_AlreadyAttachedRunqueue		= 1,
	Schedthread_Status_X_AlreadyAttachedCPU			= 2,
} thread_scheduler_status_code_t;

typedef struct thread_scheduler_context {
	time_quantum_t		tsctx_current_time_quantum;		/* The current time quantum (the time passed since begin running.) */
	time_quantum_t		tsctx_allocated_time_quantum;		/* The total alloted time quantum (i.e. time limit) for the thread before it is forced preemption. */
} thread_scheduler_context_t;

#define __sched_ctx_allocated_time_quantom(_tsctx)	(((thread_scheduler_context_t *) (_tsctx))->tsctx_allocated_time_quantum)
#define __sched_ctx_current_time_quantom(_tsctx)	(((thread_scheduler_context_t *) (_tsctx))->tsctx_current_time_quantum)

typedef struct thread_scheduler {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const scheduler_t _baseclass_;	/* thread_scheduler : scheduler (thread_scheduler is a scheduler) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;			/* the allocator for the scheduler metadata */
	const void						*	config;	/* runqueue-specific configuration base */
	cpu_t								*	cpu;		/* the cpu this scheduler is attached to */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

	/* The timer calls this handler to accomplish the periodic scheduling tasks and thread preemption. */
	status_t	(*const timer_periodic_handler) (thread_scheduler_t* scheduler, const timer_t* timer);

	/* enqueue a thread to the scheduler's runqueue. */
	status_t	(*const enqueue_thread)	(thread_scheduler_t* scheduler, thread_t* thread);
	/* remove a thread from the runqueue. This typically happens when a thread is selected to run,
	 * because running threads are not on the runqueue. */
	status_t	(*const remove_thread) (thread_scheduler_t* scheduler, thread_t* thread);

	/* pick the next thread to be dispatched to the attached cpu. */
	status_t	(*const dispatch_next_thread) (thread_scheduler_t* scheduler);
	/* dequeue the next thread ready to be executed next. */
	thread_t*	(*const pick_next_thread) (thread_scheduler_t* scheduler);

} thread_scheduler_t;

#define __sched_to_thread_scheduler(_sched)	upcast(thread_scheduler_t,__class_ThreadScheduler,(_sched))
#define __object_is_thread_scheduler(_obj)	(dynamic_cast(object_t,__class_ThreadScheduler,(_obj)) != NULL)

typedef struct __oca_thread_scheduler_construction_arguments {
	__oca_scheduler_construction_arguments_t		sca;
	const memory_allocator_t						*	memory_allocator;
	const void											*	configuration;
} __oca_thread_scheduler_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const thread_scheduler_t *const __class_ThreadScheduler;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

typedef struct thread_scheduler_config {
	const void	*	schedconf_thread_scheduler_class;
} thread_scheduler_config_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline thread_scheduler_t* thread_scheduler_allocate
	(const void* type, const_string name, const void* config, const memory_allocator_t* A, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline thread_scheduler_t* thread_scheduler_initialize
	(thread_scheduler_t* scheduler, const void* type, const_string name, const void* config, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void thread_scheduler_delete (void *const scheduler);

static inline status_t	thread_scheduler_run_timer_handler (void* scheduler, const timer_t* timer);
static inline status_t	thread_scheduler_dispatch_next_thread (void* scheduler);
static inline thread_t*	thread_scheduler_pick_next_thread (void* scheduler);
static inline status_t	thread_scheduler_enqueue_thread (void* scheduler, void* thread);
static inline status_t	thread_scheduler_remove_thread (void* scheduler, void* thread);

#define scheduler_enqueue_thread(_thread)	thread_scheduler_enqueue_thread(upcast(thread_t,__class_Thread,(_thread))->scheduler, (_thread))
#define scheduler_dequeue_thread(_thread)	thread_scheduler_remove_thread(upcast(thread_t,__class_Thread,(_thread))->scheduler, (_thread))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t	__thread_scheduler_run_timer_handler (thread_scheduler_t* scheduler, const timer_t* timer);
static inline status_t	__thread_scheduler_dispatch_next_thread (thread_scheduler_t* scheduler);
static inline thread_t*	__thread_scheduler_pick_next_thread (thread_scheduler_t* scheduler);
static inline status_t	__thread_scheduler_enqueue_thread (thread_scheduler_t* scheduler, void* thread);
static inline status_t	__thread_scheduler_remove_thread (thread_scheduler_t* scheduler, void* thread);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_scheduler_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new @class thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *               : @type - The class of the requested thread scheduler.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline thread_scheduler_t*
thread_scheduler_allocate (const void *const type, const_string name, const void *const config, const memory_allocator_t *const A,
									void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("type=%p,name=%p,config=%p,allocator=%p,parent=%p,cookie=%p", type, name, config, A, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_thread_scheduler_construction_arguments_t tsca = {
		.sca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.configuration = config,
		},
		.memory_allocator = A,
		.configuration = config,
	};

	return new (type, A, &status, &tsca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_scheduler_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *               : @type - The class of the requested thread scheduler.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline thread_scheduler_t*
thread_scheduler_initialize (thread_scheduler_t* scheduler, const void* const type, const_string name, const void *const config,
									  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("scheduler=%p,type=%p,name=%p,parent=%p,cookie=%p", scheduler, type, name, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( scheduler != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_thread_scheduler_construction_arguments_t tsca = {
		.sca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.configuration = config,
		},
		.memory_allocator = memory_allocator_of(scheduler),
		.configuration = config,
	};

	return init (scheduler, type, &status, &tsca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_scheduler_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a DWRR thread scheduler releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The DWRR thread scheduler object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
thread_scheduler_delete (void *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	object_delete(scheduler);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __thread_scheduler_run_timer_handler
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next runnable thread to be executed by following the underlying scheduling algorithm
 *                 and the attached runqueue's dequeuing algorithm.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to use to dispatch a thread.
 *****************************************************************************************************************/

static inline status_t
__thread_scheduler_run_timer_handler (thread_scheduler_t *const scheduler, const timer_t *const timer)
{
	debug_printf_function_trace("scheduler=%p,timer=%p", scheduler, timer);

	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( scheduler->timer_periodic_handler != NULL );
	function_precondition ( __object_is_timer(timer) );

	return scheduler->timer_periodic_handler(scheduler, timer);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __thread_scheduler_dispatch_next_thread
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next runnable thread to be executed by following the underlying scheduling algorithm
 *                 and the attached runqueue's dequeuing algorithm.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to use to dispatch a thread.
 *****************************************************************************************************************/

static inline status_t
__thread_scheduler_dispatch_next_thread (thread_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( scheduler->dispatch_next_thread != NULL );

	return scheduler->dispatch_next_thread(scheduler);
}

static inline thread_t*
__thread_scheduler_pick_next_thread (thread_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( scheduler->pick_next_thread != NULL );

	return scheduler->pick_next_thread(scheduler);
}

static inline status_t
__thread_scheduler_enqueue_thread (thread_scheduler_t *const scheduler, void* thread)
{
	debug_printf_function_trace("scheduler=%p,thread=%p", scheduler, thread);

	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( scheduler->enqueue_thread != NULL );
	function_precondition ( __object_is_thread(thread) );

	return scheduler->enqueue_thread(scheduler, thread);
}

static inline status_t
__thread_scheduler_remove_thread (thread_scheduler_t *const scheduler, void* thread)
{
	debug_printf_function_trace("scheduler=%p,thread=%p", scheduler, thread);

	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( scheduler->remove_thread != NULL );
	function_precondition ( __object_is_thread(thread) );

	return scheduler->remove_thread(scheduler, thread);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
thread_scheduler_run_timer_handler (void* _scheduler, const timer_t* timer)
{
	function_precondition ( __object_is_thread_scheduler(_scheduler) );
	function_precondition ( __object_is_timer(timer) );

	thread_scheduler_t *const scheduler = upcast(thread_scheduler_t,__class_ThreadScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __thread_scheduler_run_timer_handler(scheduler, timer);
}

static inline status_t
thread_scheduler_dispatch_next_thread (void* _scheduler)
{
	function_precondition ( __object_is_thread_scheduler(_scheduler) );

	thread_scheduler_t *const scheduler = upcast(thread_scheduler_t,__class_ThreadScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __thread_scheduler_dispatch_next_thread(scheduler);
}

static inline thread_t*
thread_scheduler_pick_next_thread (void* _scheduler)
{
	function_precondition ( __object_is_thread_scheduler(_scheduler) );

	thread_scheduler_t *const scheduler = upcast(thread_scheduler_t,__class_ThreadScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __thread_scheduler_pick_next_thread(scheduler);
}

static inline status_t
thread_scheduler_enqueue_thread (void* _scheduler, void* thread)
{
	function_precondition ( __object_is_thread_scheduler(_scheduler) );
	function_precondition ( __object_is_thread(thread) );

	thread_scheduler_t *const scheduler = upcast(thread_scheduler_t,__class_ThreadScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __thread_scheduler_enqueue_thread(scheduler, thread);
}

static inline status_t
thread_scheduler_remove_thread (void* _scheduler, void* thread)
{
	function_precondition ( __object_is_thread_scheduler(_scheduler) );
	function_precondition ( __object_is_thread(thread) );

	thread_scheduler_t *const scheduler = upcast(thread_scheduler_t,__class_ThreadScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __thread_scheduler_remove_thread(scheduler, thread);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const void*
thread_scheduler_type (const void *const thread_scheduler)
{
	return object_type_of(thread_scheduler);
}

static inline const void*
thread_scheduler_typename (const void *const thread_scheduler)
{
	return object_name(object_type_of(thread_scheduler));
}

static inline const_string
thread_scheduler_name (const void *const thread_scheduler)
{
	return object_name(thread_scheduler);
}

static inline const reference_counter_t*
thread_scheduler_refcounter (const void *const thread_scheduler)
{
	return object_reference_counter(thread_scheduler);
}

static inline const void*
thread_scheduler_parent (const void *const thread_scheduler)
{
	return object_parent(thread_scheduler);
}

static inline void*
thread_scheduler_context_pointer (const void *const thread_scheduler)
{
	return object_context_pointer(thread_scheduler);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULERS_THREAD_SCHEDULER_H__ */
