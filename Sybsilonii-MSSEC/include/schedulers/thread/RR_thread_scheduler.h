
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    rr_thread_scheduler.h                                                           **
 **  Description: This is the header of the Distributed Weighted Round-Robin (RR) scheduler.      **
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
#if !defined ( __SYBSILONII_SCHEDULERS_THREAD_RR_THREAD_SCHEDULER_H__ )
#define __SYBSILONII_SCHEDULERS_THREAD_RR_THREAD_SCHEDULER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <schedulers/thread/thread_scheduler_class.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <timer.h>
#include <classes/cpu.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct rr_thread_scheduler rr_thread_scheduler_t;

typedef unsigned long thread_sched_rr_timequantum_t;
typedef unsigned long thread_sched_rr_round_t;

/*
 * rr_thread_scheduler - The RR thread scheduler.
 * --------------------------------------------------------------------------
 */
typedef struct rr_thread_scheduler {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const thread_scheduler_t _baseclass_;		/* rr_thread_scheduler : thread_scheduler (rr_thread_scheduler is a thread_scheduler) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	scheduler_runqueue_t		*	active_roundq;				/* reference to the actual active round queue */
	scheduler_runqueue_t		*	expired_roundq;			/* reference to the actual expired round queue */

	thread_sched_rr_round_t		current_round;				/* current round for this runqueue (i.e. this CPU) */

} rr_thread_scheduler_t;

#define __sched_to_rr_thread_scheduler(_sched)	upcast(rr_thread_scheduler_t,__class_RRThreadScheduler,(_sched))
#define __object_is_rr_thread_scheduler(_obj)	(dynamic_cast(dwrr_thread_scheduler_t,__class_RRThreadScheduler,(_obj)) != NULL)

typedef struct __oca_rr_thread_scheduler_construction_arguments {
	__oca_thread_scheduler_construction_arguments_t	tsca;
} __oca_rr_thread_scheduler_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const thread_scheduler_t *const RR_Thread_Scheduler;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline rr_thread_scheduler_t* rr_thread_scheduler_allocate
	(const_string name, const memory_allocator_t *const A, status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline rr_thread_scheduler_t* rr_thread_scheduler_initialize
	(rr_thread_scheduler_t* scheduler, status_t* status OPTIONAL, const_string name, void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rr_thread_scheduler_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new RR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created rr_thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline rr_thread_scheduler_t *
rr_thread_scheduler_allocate (const_string name, const memory_allocator_t *const A, status_t* status OPTIONAL,
										void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,allocator=%p,status=%p,parent=%p,cookie=%p", name, A, status, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_rr_thread_scheduler_construction_arguments_t rr_tsca = {
		.tsca = {
			.sca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	return new (RR_Thread_Scheduler, A, status, &rr_tsca);

}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rr_thread_scheduler_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created rr_thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline rr_thread_scheduler_t *
rr_thread_scheduler_initialize (rr_thread_scheduler_t* scheduler, status_t* status OPTIONAL, const_string name,
										  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("scheduler=%p,status=%p,name=%p,parent=%p,cookie=%p", scheduler, status, name, parent, cookie);

	function_precondition ( scheduler != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_rr_thread_scheduler_construction_arguments_t rr_tsca = {
		.tsca = {
			.sca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	return init (scheduler, RR_Thread_Scheduler, status, &rr_tsca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rr_thread_scheduler_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a RR thread scheduler releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @rr_scheduler - The RR thread scheduler object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
rr_thread_scheduler_delete (rr_thread_scheduler_t *const rr_scheduler)
{
	debug_printf_function_trace("rr_scheduler=%p", rr_scheduler);
	thread_scheduler_delete(rr_scheduler);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rr_thread_scheduler_flush.
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all threads from the given RR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The rr_thread_scheduler whose members are to be completely removed.
 * Return        : None.
 *******************************************************************************************************/

extern void rr_thread_scheduler_flush (rr_thread_scheduler_t* rr_scheduler);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rr_thread_scheduler_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given RR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @rr_scheduler - The rr_thread_scheduler object to return the name of.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given rr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed).
 *******************************************************************************************************/

extern const_string rr_thread_scheduler_name (const rr_thread_scheduler_t* rr_scheduler);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULERS_THREAD_RR_THREAD_SCHEDULER_H__ */
