
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    RR_thread_scheduler.c                                                           **
 **  Description: The implementation of the Round Robin thread scheduler.                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This implementation is based on the Distributed Weighted Round-Robin scheduler paper --      **
 **                                                                                               **
 **   "Efficient and Scalable Multiprocessor Fair Scheduling Using Distributed Weighted           **
 **    Round-Robin", by Tong Li, Dan Baumberger and Scott Hahn.                                   **
 **    February 14-18, 2009, Raleigh, North Carolina, USA.                                        **
 **    Copyright (C) 2009 ACM 978-1-60558-397-6/09/02.                                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <system.h>
#include <schedulers/scheduling.h>
#include <schedulers/thread/RR_thread_scheduler.h>
#include <schedulers/thread/scheduler_dispatcher.h>
#include <timer.h>
#include <clone.h>
#include <types/cpumask.h>
#include <library/bitmap.h>
#include <atomic.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE CONFIG_MACHINE_CACHE_LINE_SIZE
#else
#	define CACHE_LINE sizeof(long)
#endif

/* Highest round number in the system. No need to lock-protect because even there can be brief
 * moments of inconsistency, it doesn't affect the correctness and the fairness properties of RR. */
static alignas(CACHE_LINE) thread_sched_rr_round_t __System_RR_Highest_Round__ = 0;
/* Reference to the RR runqueue with at the highest round */
static atomic_type_aligned(scheduler_runqueue_t*,CACHE_LINE) __System_RR_Highest_Round_RQ__;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	rr_thread_scheduler_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		rr_thread_scheduler_destructor	(void *const self);

static inline rr_thread_scheduler_t* rr_thread_scheduler_init
	(rr_thread_scheduler_t *const rr_thread_scheduler, const __oca_rr_thread_scheduler_construction_arguments_t* creation_arguments);

static status_t rr_thread_scheduler_timer_periodic_handler (thread_scheduler_t* scheduler, const timer_t* timer);
static status_t rr_thread_scheduler_dispatch_next_thread (thread_scheduler_t* scheduler);
static status_t rr_thread_scheduler_enqueue_thread (thread_scheduler_t* scheduler, thread_t* thread);

//static inline rr_thread_scheduler_runqueue_t* get_highest_round_runqueue (rr_thread_scheduler_t *const scheduler);
static bool perform_round_balancing (rr_thread_scheduler_t *const scheduler);
#define completed_active_round(runqueue)  (bitmap_test_is_cleared(&(runqueue)->active_roundqs_bitmap))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_scheduler_t _ThreadSchedulerClass_;

const thread_scheduler_t _RRThreadSchedulerClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "RR",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= rr_thread_scheduler_constructor,
			.destruct	= rr_thread_scheduler_destructor,
			.size			= sizeof(rr_thread_scheduler_t),
			.alignment	= alignof(rr_thread_scheduler_t),
			.base			= (type_descriptor_t*) &_ThreadSchedulerClass_,
			.Type			= &_RRThreadSchedulerClass_,
		},
	},
	.timer_periodic_handler	= rr_thread_scheduler_timer_periodic_handler,
	.dispatch_next_thread	= rr_thread_scheduler_dispatch_next_thread,
	.enqueue_thread			= rr_thread_scheduler_enqueue_thread,
};

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

const thread_scheduler_t *const __class_RRThreadScheduler = &_RRThreadSchedulerClass_;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : rr_thread_scheduler_init
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Initialize the Distributed Weighted Round-Robin (RR) thread scheduler subsystem.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @rr_thread_scheduler - The RR scheduler to initialize.
 * Return        : Return the initialized RR scheduler @scheduler or NULL in case of insufficient memory.
 ***********************************************************************************************************/

static inline rr_thread_scheduler_t*
rr_thread_scheduler_init (rr_thread_scheduler_t *const scheduler,
								  const __oca_rr_thread_scheduler_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("scheduler=%p,creation_arguments=%p", scheduler, creation_arguments);

	function_precondition ( scheduler != NULL );
	function_precondition ( creation_arguments != NULL );

	scheduler->active_roundq	= NULL;
	scheduler->expired_roundq	= NULL;
	scheduler->current_round	= 0;

#if 0
	thread_scheduler_t *const base_sched = __sched_to_thread_scheduler(scheduler);
	scheduler->config = * (scheduler_priority_runqueue_config_t *) base_sched->config;
#endif

	return scheduler;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : rr_thread_scheduler_timer_periodic_handler
 * Description   : Called by the periodic timer to execute the Round-Robin scheduler.
 **************************************************************************************************************/

static status_t
rr_thread_scheduler_timer_periodic_handler (thread_scheduler_t *const _scheduler, const timer_t *const timer)
{
	debug_printf_function_trace("scheduler=%p,timer=%p", _scheduler, timer);
	function_precondition ( _scheduler != NULL );
//	rr_thread_scheduler_t *const scheduler = __sched_to_rr_thread_scheduler(_scheduler);
	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : rr_thread_scheduler_dispatch_next_thread
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next runnable thread to be executed by following the Distributed Weighted Round
 *                 Robin (RR) scheduling algorithm and the attached runqueue's dequeuing algorithm.
 **************************************************************************************************************/

static status_t
rr_thread_scheduler_dispatch_next_thread (thread_scheduler_t *const _scheduler)
{
	debug_printf_function_trace("scheduler=%p", _scheduler);

	function_precondition ( _scheduler != NULL );

//	cpu_t *const cpu = _scheduler->cpu;
//	function_precondition ( cpu != NULL );

//	scheduler_runqueue_t *const runqueue = _scheduler->runqueue;
//	function_precondition ( runqueue != NULL );

	rr_thread_scheduler_t *const scheduler = __sched_to_rr_thread_scheduler(_scheduler);
	thread_t* next_thread = scheduler_runqueue_pick_next_thread(scheduler->active_roundq);

	/*
	 * Check whether the current CPU completed this round, i.e. the runqueue become completely emtpy
	 * (meaning	no work to be done in this round), in which case perform load balancing across all cpus
	 * in the system by trying to migrate threads on other cpu's runqueues over to this cpu's runqueue.
	 */
	if ( unlikely ( next_thread == NULL ) ) {

		assert ( scheduler_runqueue_is_empty(scheduler->active_roundq) );
#if 0
#ifdef CONFIG_GENERAL_DEBUG_MESSAGES
		debug_printf_trace("The attached CPU (name=‘%s’,idx=%lu) completed this round (%lu).",
			cpu_name(cpu), cpu_get_index(cpu), scheduler->current_round);
#endif /* CONFIG_GENERAL_DEBUG_MESSAGES */
#endif

		if ( perform_round_balancing(scheduler) == false ) {

			/* no balancing is possible (e.g. there are no ready threads in other CPU runqueues) so swap the
			 * active queue with the expired queue so that the old round-expired queue becomes the new
			 * round-active and the new round-expired becomes empty. */
			atomic_pointers_exchange(&scheduler->active_roundq, &scheduler->expired_roundq);

			next_thread = scheduler_runqueue_pick_next_thread(scheduler->active_roundq);

			if ( unlikely ( next_thread == NULL ) ) {
				assert ( scheduler_runqueue_is_empty(scheduler->active_roundq) );
				/* if the new round-active is empty, then either no runnable thread exists or all
				 * runnable threads in the system are already running; thus schedule the idle thread
				 * on the attached CPU and restart its round number. */
				scheduler->current_round = 0;
#ifdef CONFIG_GENERAL_DEBUG_MESSAGES
				debug_printf_trace("The thread scheduler ‘%s’ restarted to initial round (%lu).",
					thread_scheduler_name(scheduler), scheduler->current_round);
#endif /* CONFIG_GENERAL_DEBUG_MESSAGES */
			} else {
				scheduler_runqueue_enqueue_thread(scheduler->expired_roundq, next_thread);
				/* otherwise, increments the CPU's round by one, which advances all of its
				 * local threads to the next round, and updates the system's highest round
				 * counter if the new round is greater than the round of other CPUs. */
				scheduler->current_round++;
				assert ( scheduler->current_round > 0 );
				if ( scheduler->current_round > __System_RR_Highest_Round__ ) {
					__System_RR_Highest_Round__ = scheduler->current_round;
					assert ( __System_RR_Highest_Round__ > 0 );
					atomic_pointer_write(&__System_RR_Highest_Round_RQ__, scheduler->active_roundq);
				}
#ifdef CONFIG_GENERAL_DEBUG_MESSAGES
				debug_printf_trace("The thread scheduler ‘%s’ advanced to the next round (%lu).",
					thread_scheduler_name(scheduler), scheduler->current_round);
#endif /* CONFIG_GENERAL_DEBUG_MESSAGES */
			}
		}
	} else {
		/* before running the thread place it in the expired queue of its respective priority */
		scheduler_runqueue_enqueue_thread(scheduler->expired_roundq, next_thread);
	}

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : rr_thread_scheduler_enqueue_thread
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next runnable thread to be executed by following the Distributed Weighted Round
 *                 Robin (RR) scheduling algorithm and the attached runqueue's dequeuing algorithm.
 **************************************************************************************************************/

static status_t
rr_thread_scheduler_enqueue_thread (thread_scheduler_t *const _scheduler, thread_t* thread)
{
	debug_printf_function_trace("scheduler=%p,thread=%p", _scheduler, thread);

	function_precondition ( _scheduler != NULL );
	function_precondition ( thread != NULL );

	rr_thread_scheduler_t *const scheduler = __sched_to_rr_thread_scheduler(_scheduler);

	return scheduler_runqueue_enqueue_thread(scheduler->active_roundq, thread);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : perform_round_balancing
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Balance the load on the system by trying to migrate threads from other CPU's runqueues
 *                 over to this CPU's runqueue.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - This CPU's thread scheduler to perform the balance, i.e. to migrate threads
 *                              from other CPUs over to this scheduler's CPU.
 * Return        : true in case round balancing was performed successfully, false otherwise.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : This round balancing may affect the whole system (all CPUs).
 ***********************************************************************************************************/

static bool
perform_round_balancing (rr_thread_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );
	function_precondition ( typeid(scheduler) == __class_RRThreadScheduler );

	const thread_scheduler_t *const scheduler_obj = static_cast(thread_scheduler_t*,scheduler);
	const cpu_t *const this_cpu = scheduler_obj->cpu;

	cpu_t*	cpu;
	uidx_t	cpu_idx;

	return false;

	for_each_online_cpu (cpu, cpu_idx) {

		if ( unlikely ( cpu == this_cpu ) )
			continue;

		debug_printf_trace("checking cpu (name=‘%s’,idx=%lu) for threads migration options...",
			cpu_name(cpu), cpu->index);

		const rr_thread_scheduler_t *const cpu_scheduler =
			__sched_to_rr_thread_scheduler(cpu->schedulers[__sys_KERNEL_THREADSCHED_CLASS_RR]);

		/* handling only CPUs which are attached to RR thread scheduler */
		if ( cpu_scheduler == NULL ) {
			debug_printf_trace("cpu %lu is not attached to RR thread scheduler -> skipping.", cpu->index);
			continue;
		}

#if 0
		/* does that cpu have some work for us? */
		if ( bitmap_test_is_cleared(&cpu_runqueue->active_roundq->qs_bitmap) ) {
			debug_printf_trace("cpu %lu has no threads in its active runqueue -> skipping.", cpu->index);
			continue;
		}
#endif
	}

	return false;
}

static inline void
update_idle (rr_thread_scheduler_t* scheduler, thread_t* thread)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );
	function_precondition ( typeid(scheduler) == __class_RRThreadScheduler );
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : get_highest_round_runqueue
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return the runqueue at the highest round system-wide (all online cpus).
 ***********************************************************************************************************/

static inline scheduler_runqueue_t*
get_highest_round_runqueue (rr_thread_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	return atomic_pointer_read(&__System_RR_Highest_Round_RQ__);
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
 * Function Name : rr_thread_scheduler_constructor (rr_thread_scheduler::constructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the constructor function for the class rr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the rr_thread_scheduler class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed rr_thread_scheduler.
 *                 @parent - The parent of the constructed rr_thread_scheduler or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the rr_thread_scheduler.
 * Return        : A pointer to the newly initialized rr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed rr_thread_schedulers, therefore the memory for the rr_thread_scheduler
 *                 (@self) should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
rr_thread_scheduler_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	rr_thread_scheduler_t *const self_rr_thread_scheduler = self;

	const __oca_rr_thread_scheduler_construction_arguments_t *const creation_arguments =
		(__oca_rr_thread_scheduler_construction_arguments_t *) vargs;

	/* construction of the rr_thread_scheduler's part of the object */
	return rr_thread_scheduler_init (self_rr_thread_scheduler, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rr_thread_scheduler_destructor (rr_thread_scheduler::destructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the destructor function for the class rr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the rr_thread_scheduler class to be destroyed.
 * Return        : A pointer to a constructed rr_thread_scheduler (rr_thread_scheduler whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
rr_thread_scheduler_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	function_precondition ( static_cast(thread_scheduler_t*,self) != &_RRThreadSchedulerClass_ );
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
