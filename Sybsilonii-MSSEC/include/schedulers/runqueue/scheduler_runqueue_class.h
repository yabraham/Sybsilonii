
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler_runqeueue.h                                                           **
 **  Description: This is the abstract base class of the thread scheduler's runqueue.             **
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
#if !defined ( __SYBSILONII_THREAD_SCHEDULER_RUNQUEUE_H__ )
#define __SYBSILONII_THREAD_SCHEDULER_RUNQUEUE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <classes/thread.h>
#include <library/list.h>
#include <library/containers/map.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct scheduler_runqueue scheduler_runqueue_t;
typedef struct runqueue runqueue_t;

typedef enum {
	Schedrunq_Status_Code_OK							= Status_Code_OK,
	Schedrunq_Status_X_AlreadyAttachedCPU			= 1,
	Schedrunq_Status_X_AlreadyAttachedScheduler	= 2,
} scheduler_runq_status_code_t;

typedef struct __scheduler_runqueue_threads_list {
	list_head_t(thread)	srtl_threads;
	unsigned int			srtl_nr_threads;
} __scheduler_runqueue_threads_list_t;

static inline void __scheduler_runqueue_threads_list_init (__scheduler_runqueue_threads_list_t* threads_list);

static inline thread_t* __scheduler_runqueue_threads_list_head (const __scheduler_runqueue_threads_list_t* threads_list);
static inline thread_t* __scheduler_runqueue_threads_list_head (const __scheduler_runqueue_threads_list_t* threads_list);

static inline void __scheduler_runqueue_thread_add_to_list (__scheduler_runqueue_threads_list_t* threads_list, thread_t* thread);
static inline void __scheduler_runqueue_thread_insert_to_list (__scheduler_runqueue_threads_list_t* list, thread_t* thread);
static inline void __scheduler_runqueue_thread_remove_from_list (__scheduler_runqueue_threads_list_t* threads_list, thread_t* thread);
static inline thread_t* __scheduler_runqueue_thread_pop_from_list (__scheduler_runqueue_threads_list_t* threads_list);

static inline bool __scheduler_runqueue_threads_list_is_empty (const __scheduler_runqueue_threads_list_t* threads_list);

typedef struct scheduler_runqueue {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* scheduler_runqueue_t : object (scheduler_runqueue_t is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;				/* the allocator for the scheduler runqueue */
	const void						*	config;		/* runqueue-specific configuration base */

	thread_scheduler_t	*	scheduler;	/* the scheduler managing this runqueue */

#ifdef CONFIG_COLLECT_SCHEDULING_STATISTICS
	unsigned long long		scheduling_counter;			/* the number of times threads on this runqueue where scheduled */
	unsigned long long		waiting_delay;					/* the average delay waiting in this runqueue */
	unsigned long long		last_enqueue_timestamp;		/* the last time a thread enqueued on this runqueue */
	unsigned long long		last_dispatch_timestamp;	/* the last time a thread on this runqueue was dispatched to a CPU */
#endif /* CONFIG_COLLECT_SCHEDULING_STATISTICS */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

	/* add a thread to the runqeueue */
	status_t		(*const enqueue_thread)		(scheduler_runqueue_t* runqueue, thread_t* thread);
	/* remove a thread from the runqueue. This typically happens when a thread is selected to run,
	 * because running threads are not on the runqueue. */
	status_t		(*const remove_thread)		(scheduler_runqueue_t* runqueue, thread_t* thread);
	/* pick the next thread to be dispatched to the CPU according to the specific runqueue algorithm. */
	thread_t*	(*const pick_next_thread)		(scheduler_runqueue_t* runqueue);

	bool	 		(*const is_empty)				(const scheduler_runqueue_t* runqueue);

} scheduler_runqueue_t;

#define __sched_to_runqueue(_runqueue)			upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,(_runqueue))
#define __object_is_scheduler_runqueue(_obj)	(dynamic_cast(object_t,__class_SchedulerRunqueue,(_obj)) != NULL)

typedef struct __oca_scheduler_runqueue_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	const memory_allocator_t					*	memory_allocator;
	const void										*	configuration;
} __oca_scheduler_runqueue_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const object *const __class_SchedulerRunqueue;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

typedef struct scheduler_runqueue_config {
	const void	*	schedconf_runqueue_class;
} scheduler_runqueue_config_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline scheduler_runqueue_t* scheduler_runqueue_allocate
	(const void *const type, const_string name, const void* config, const memory_allocator_t* A,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline scheduler_runqueue_t* scheduler_runqueue_initialize
	(scheduler_runqueue_t* runqueue, const void* type, const_string name, const void* config, const memory_allocator_t* A,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void scheduler_runqueue_delete (void* runqueue);

static inline status_t scheduler_runqueue_enqueue_thread (void* runqueue, void* thread);
static inline status_t scheduler_runqueue_remove_thread (void* runqueue, void* thread);
static inline void* scheduler_runqueue_pick_next_thread (void* runqueue);

static inline bool scheduler_runqueue_is_empty (const void* runqueue);

#ifdef CONFIG_COLLECT_SCHEDULING_STATISTICS
static inline void scheduler_runqueue_get_scheduling_counter (const void* runqueue);
static inline void scheduler_runqueue_get_waiting_delay (const void* runqueue);
static inline void scheduler_runqueue_get_last_enqueue_time (const void* runqueue);
static inline void scheduler_runqueue_get_last_dispatch_time (const void* runqueue);
#endif /* CONFIG_COLLECT_SCHEDULING_STATISTICS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //           _                                                             _     ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Runqueue threads list function definitions (public) ░░░▒▒▓█  |                      //
 //  V                                                                       V    ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__scheduler_runqueue_threads_list_init (__scheduler_runqueue_threads_list_t *const list)
{
	function_precondition ( list != NULL );
	list_init(&list->srtl_threads);
	list->srtl_nr_threads = 0;
}

static inline thread_t*
__scheduler_runqueue_threads_list_head (const __scheduler_runqueue_threads_list_t *const list)
{
	function_precondition ( list != NULL );
	return list_first(&list->srtl_threads);
}

static inline thread_t*
__scheduler_runqueue_threads_list_tail (const __scheduler_runqueue_threads_list_t *const list)
{
	function_precondition ( list != NULL );
	return list_last(&list->srtl_threads);
}

static inline void
__scheduler_runqueue_thread_add_to_list (__scheduler_runqueue_threads_list_t *const list, thread_t* thread)
{
	function_precondition ( list != NULL );
	function_precondition ( thread != NULL );
	list_append(&list->srtl_threads, thread, schedrunq_thread_entry);
	list->srtl_nr_threads++;
}

static inline void
__scheduler_runqueue_thread_insert_to_list (__scheduler_runqueue_threads_list_t *const list, thread_t* thread)
{
	function_precondition ( list != NULL );
	function_precondition ( thread != NULL );
	list_insert(&list->srtl_threads, thread, schedrunq_thread_entry);
	list->srtl_nr_threads++;
}

static inline void
__scheduler_runqueue_thread_remove_from_list (__scheduler_runqueue_threads_list_t *const list, thread_t* thread)
{
	function_precondition ( list != NULL );
	function_precondition ( thread != NULL );
	list->srtl_nr_threads--;
	list_remove(&list->srtl_threads, thread, schedrunq_thread_entry);
}

static inline thread_t*
__scheduler_runqueue_thread_pop_from_list (__scheduler_runqueue_threads_list_t *const list)
{
	function_precondition ( list != NULL );
	thread_t* head = list_first(&list->srtl_threads);
	if ( head == NULL ) return NULL;
	list->srtl_nr_threads--;
	list_remove(&list->srtl_threads, head, schedrunq_thread_entry);
	return head;
}

static inline bool
__scheduler_runqueue_threads_list_is_empty (const __scheduler_runqueue_threads_list_t *const list)
{
	function_precondition ( list != NULL );
	return list_is_empty(&list->srtl_threads);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t __scheduler_runqueue_enqueue_thread (scheduler_runqueue_t* runqueue, thread_t* thread);
static inline status_t __scheduler_runqueue_remove_thread (scheduler_runqueue_t* runqueue, thread_t* thread);
static inline thread_t* __scheduler_runqueue_pick_next_thread (scheduler_runqueue_t* runqueue);

static inline bool __scheduler_runqueue_is_empty (const scheduler_runqueue_t* runqueue);

#ifdef CONFIG_COLLECT_SCHEDULING_STATISTICS
static inline void __scheduler_runqueue_get_scheduling_counter (const scheduler_runqueue_t* runqueue);
static inline void __scheduler_runqueue_get_waiting_delay (const scheduler_runqueue_t* runqueue);
static inline void __scheduler_runqueue_get_last_enqueue_time (const scheduler_runqueue_t* runqueue);
static inline void scheduler_runqueue_get_last_dispatch_time (const scheduler_runqueue_t* runqueue);
#endif /* CONFIG_COLLECT_SCHEDULING_STATISTICS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_runqueue_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new priority-based runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created runqueue object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline scheduler_runqueue_t*
scheduler_runqueue_allocate (const void *const type, const_string name, const void* config, const memory_allocator_t *const A,
									  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("type=%p,name=%p,config=%p,allocator=%p,parent=%p,cookie=%p",
										 type, name, config, A, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_scheduler_runqueue_construction_arguments_t srca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.memory_allocator = A,
		.configuration = config,
	};

	return new (type, A, &status, &srca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_runqueue_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated priority-based runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dwrr_thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline scheduler_runqueue_t*
scheduler_runqueue_initialize (scheduler_runqueue_t* runqueue, const void *const type, const_string name, const void* config,
										 const memory_allocator_t *const A, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("runqueue=%p,type=%p,name=%p,config=%p,A=%p,parent=%p,cookie=%p",
										 runqueue, type, name, config, A, parent, cookie);

	function_precondition ( runqueue != NULL );
	function_precondition ( type != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_scheduler_runqueue_construction_arguments_t srca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.memory_allocator = A,
		.configuration = config,
	};

	return init (runqueue, type, &status, &srca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_runqueue_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a priority runqueue releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @dwrr_scheduler - The priority runqueue object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
scheduler_runqueue_delete (void *const runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);
	object_delete (runqueue);
}

static inline status_t
scheduler_runqueue_enqueue_thread (void* _runqueue, void* _thread)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );
	function_precondition ( __object_is_thread(_thread) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	thread_t *const thread = upcast(thread_t,__class_Thread,_thread);

	function_precondition ( runqueue != NULL );
	function_precondition ( thread != NULL );

	return __scheduler_runqueue_enqueue_thread(runqueue, thread);
}

static inline status_t
scheduler_runqueue_remove_thread (void* _runqueue, void* _thread)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );
	function_precondition ( __object_is_thread(_thread) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	thread_t *const thread = upcast(thread_t,__class_Thread,_thread);

	function_precondition ( runqueue != NULL );
	function_precondition ( thread != NULL );

	return __scheduler_runqueue_remove_thread(runqueue, thread);
}

static inline void*
scheduler_runqueue_pick_next_thread (void* _runqueue)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	function_precondition ( runqueue != NULL );

	return __scheduler_runqueue_pick_next_thread(runqueue);
}

static inline bool
scheduler_runqueue_is_empty (const void* _runqueue)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	function_precondition ( runqueue != NULL );

	return __scheduler_runqueue_is_empty(runqueue);
}

#ifdef CONFIG_COLLECT_SCHEDULING_STATISTICS
static inline void
scheduler_runqueue_get_scheduling_counter (const void* _runqueue)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	function_precondition ( runqueue != NULL );

	return __scheduler_runqueue_get_scheduling_counter(runqueue);
}

static inline void
scheduler_runqueue_get_waiting_delay (const void* _runqueue)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	function_precondition ( runqueue != NULL );

	return __scheduler_runqueue_get_waiting_delay(runqueue);
}

static inline void
scheduler_runqueue_get_last_enqueue_time (const void* _runqueue)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	function_precondition ( runqueue != NULL );

	return __scheduler_runqueue_get_last_enqueue_time(runqueue);
}

static inline void
scheduler_runqueue_get_last_dispatch_time (const void* _runqueue)
{
	function_precondition ( __object_is_scheduler_runqueue(_runqueue) );

	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);
	function_precondition ( runqueue != NULL );

	return __scheduler_runqueue_get_last_dispatch_time(runqueue);
}
#endif /* CONFIG_COLLECT_SCHEDULING_STATISTICS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
__scheduler_runqueue_enqueue_thread (scheduler_runqueue_t* runqueue, thread_t* thread)
{
	debug_printf_function_trace("runqueue=%p,thread=%p", runqueue, thread);

	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	function_precondition ( __object_is_thread(thread) );
	function_precondition ( runqueue->enqueue_thread != NULL );

	return runqueue->enqueue_thread(runqueue, thread);
}

static inline status_t
__scheduler_runqueue_remove_thread (scheduler_runqueue_t* runqueue, thread_t* thread)
{
	debug_printf_function_trace("runqueue=%p,thread=%p", runqueue, thread);

	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	function_precondition ( __object_is_thread(thread) );
	function_precondition ( runqueue->remove_thread != NULL );

	return runqueue->remove_thread(runqueue, thread);
}

static inline thread_t*
__scheduler_runqueue_pick_next_thread (scheduler_runqueue_t* runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);

	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	function_precondition ( runqueue->pick_next_thread != NULL );

	return runqueue->pick_next_thread(runqueue);
}

static inline bool
__scheduler_runqueue_is_empty (const scheduler_runqueue_t *const runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);

	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	function_precondition ( runqueue->is_empty != NULL );

	return runqueue->is_empty(runqueue);
}

#ifdef CONFIG_COLLECT_SCHEDULING_STATISTICS

static inline unsigned long long
__scheduler_runqueue_get_scheduling_counter (const scheduler_runqueue_t* runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);
	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	return runqueue->scheduling_counter;
}

static inline unsigned long long
__scheduler_runqueue_get_waiting_delay (const scheduler_runqueue_t* runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);
	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	return runqueue->waiting_delay;
}

static inline unsigned long long
__scheduler_runqueue_get_last_enqueue_time (const scheduler_runqueue_t* runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);
	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	return runqueue->last_enqueue_timestamp;
}

static inline unsigned long long
__scheduler_runqueue_get_last_dispatch_time (const scheduler_runqueue_t* runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);
	function_precondition ( __object_is_scheduler_runqueue(runqueue) );
	return runqueue->last_dispatch_timestamp;
}

#endif /* CONFIG_COLLECT_SCHEDULING_STATISTICS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const void*
scheduler_runqueue_type_of (const void *const scheduler_runqueue)
{
	return object_type_of(scheduler_runqueue);
}

static inline const_string
scheduler_runqueue_name (const void *const scheduler_runqueue)
{
	return object_name(scheduler_runqueue);
}

static inline const reference_counter_t*
scheduler_runqueue_refcounter (const void *const scheduler_runqueue)
{
	return object_reference_counter(scheduler_runqueue);
}

static inline const void*
scheduler_runqueue_parent (const void *const scheduler_runqueue)
{
	return object_parent(scheduler_runqueue);
}

static inline void*
scheduler_runqueue_context_pointer (const void *const scheduler_runqueue)
{
	return object_context_pointer(scheduler_runqueue);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_THREAD_SCHEDULER_RUNQUEUE_H__ */
