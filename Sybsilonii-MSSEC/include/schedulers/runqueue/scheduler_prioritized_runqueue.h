
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler_priority_runqueue.h                                                   **
 **  Description: This is the header of the priority-ordered threads runqueue.                    **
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
#if !defined ( __SYBSILONII_THREAD_SCHEDULER_PRIORITY_RUNQUEUE_H__ )
#define __SYBSILONII_THREAD_SCHEDULER_PRIORITY_RUNQUEUE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct scheduler_priority_runqueue scheduler_priority_runqueue_t;
typedef struct runqueue runqueue_t;

typedef enum {
	Runqueue_Priority_Top		= 0,
	Runqueue_Priority_Medium	= CONFIG_THREAD_SCHEDULER_NR_PRIORITIES / 2,
	Runqueue_Priority_Lowest	= CONFIG_THREAD_SCHEDULER_NR_PRIORITIES - 1,
} scheduler_priority_runqueue_priority_t;

typedef struct scheduler_priority_runqueue_config {
	unsigned long	sprqc_max_threads_hint;
	unsigned int	sprqc_nr_priorities;
} scheduler_priority_runqueue_config_t;

typedef struct scheduler_priority_runqueue {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const scheduler_runqueue_t _baseclass_;	/* scheduler_priority_runqueue : scheduler_priority_runqueue_t
                                             	(scheduler_priority_runqueue is a scheduler_priority_runqueue) */
	/* member variables
	 * ------------------------------------------------------------------------------------- */

	scheduler_priority_runqueue_config_t	config;	/* the configuration base */

	__scheduler_runqueue_threads_list_t	*	threads_qs;	/* Queue of ready-to-run threads per priority level */
	dynamic_bitmap_t								qs_bitmap;	/* designate empty/used active queues*/

} scheduler_priority_runqueue_t;

#define __sched_to_priority_runqueue(_queue)				upcast(scheduler_priority_runqueue_t,__class_SchedulerPrioritizedRunqueue,(_queue))
#define __object_is_scheduler_priority_runqueue(_obj)	(dynamic_cast(scheduler_priority_runqueue_t,__class_SchedulerPrioritizedRunqueue,(_obj)) != NULL)

typedef struct __oca_scheduler_priority_runqueue_construction_arguments {
	__oca_scheduler_runqueue_construction_arguments_t	srca;
} __oca_scheduler_priority_runqueue_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const scheduler_runqueue_t *const Scheduler_Prioritized_Runqueue;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline scheduler_priority_runqueue_t* priority_runqueue_allocate
	(const_string name, const memory_allocator_t* A, const scheduler_priority_runqueue_config_t* config, status_t* status OPTIONAL,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline scheduler_priority_runqueue_t* priority_runqueue_initialize
	(scheduler_priority_runqueue_t* scheduler, const_string name, const scheduler_priority_runqueue_config_t* config, const memory_allocator_t* A,
	 status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline status_t priority_runqueue_enqueue_thread (scheduler_priority_runqueue_t* runqueue, thread_t* thread);
static inline status_t priority_runqueue_remove_thread (scheduler_priority_runqueue_t* runqueue, thread_t* thread);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_runqueue_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new priority-based runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created priority_runqueue object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline scheduler_priority_runqueue_t*
priority_runqueue_allocate (const_string name, const memory_allocator_t *const A, const scheduler_priority_runqueue_config_t* config,
									 status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,allocator=%p,config=%p,status=%p,parent=%p,cookie=%p",
										 name, A, config, status, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( config != NULL );

	__oca_scheduler_priority_runqueue_construction_arguments_t sprca = {
		.srca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
			.configuration = config,
		},
	};

	return new (Scheduler_Prioritized_Runqueue, A, status, &sprca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_runqueue_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated priority-based runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dwrr_thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline scheduler_priority_runqueue_t*
priority_runqueue_initialize (scheduler_priority_runqueue_t* runqueue, const_string name, const scheduler_priority_runqueue_config_t* config,
										const memory_allocator_t *const A, status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("runqueue=%p,name=%p,config=%p,A=%p,status=%p,parent=%p,cookie=%p",
										 runqueue, name, config, A, status, parent, cookie);

	function_precondition ( runqueue != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );
	function_precondition ( config != NULL );

	__oca_scheduler_priority_runqueue_construction_arguments_t sprca = {
		.srca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
			.configuration = config,
		},
	};

	return init (runqueue, Scheduler_Prioritized_Runqueue, status, &sprca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_runqueue_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a priority runqueue releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @dwrr_scheduler - The priority runqueue object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
priority_runqueue_delete (scheduler_priority_runqueue_t *const runqueue)
{
	debug_printf_function_trace("runqueue=%p", runqueue);
	object_delete (runqueue);
}

static inline status_t
priority_runqueue_enqueue_thread (scheduler_priority_runqueue_t* _runqueue, thread_t* thread)
{
	debug_printf_function_trace("runqueue=%p,thread=%p", _runqueue, thread);

	function_precondition ( _runqueue != NULL );
	function_precondition ( thread != NULL );

	scheduler_runqueue_t *const runqueue = static_cast(scheduler_runqueue_t*, _runqueue);
	function_precondition ( runqueue->enqueue_thread != NULL );

	return runqueue->enqueue_thread(runqueue, thread);
}

static inline status_t
priority_runqueue_remove_thread (scheduler_priority_runqueue_t* _runqueue, thread_t* thread)
{
	debug_printf_function_trace("runqueue=%p,thread=%p", _runqueue, thread);

	function_precondition ( _runqueue != NULL );
	function_precondition ( thread != NULL );

	scheduler_runqueue_t *const runqueue = static_cast(scheduler_runqueue_t*, _runqueue);
	function_precondition ( runqueue->remove_thread != NULL );

	return runqueue->remove_thread(runqueue, thread);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const void*
priority_runqueue_type_of (const void *const scheduler_priority_runqueue)
{
	return object_type_of(scheduler_priority_runqueue);
}

static inline const_string
priority_runqueue_name (const void *const scheduler_priority_runqueue)
{
	return object_name(scheduler_priority_runqueue);
}

static inline const reference_counter_t*
priority_runqueue_refcounter (const void *const scheduler_priority_runqueue)
{
	return object_reference_counter(scheduler_priority_runqueue);
}

static inline const void*
priority_runqueue_parent (const void *const scheduler_priority_runqueue)
{
	return object_parent(scheduler_priority_runqueue);
}

static inline void*
priority_runqueue_context_pointer (const void *const scheduler_priority_runqueue)
{
	return object_context_pointer(scheduler_priority_runqueue);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_THREAD_SCHEDULER_PRIORITY_RUNQUEUE_H__ */
