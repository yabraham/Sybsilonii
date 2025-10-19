
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    DWRR_thread_scheduler.c                                                         **
 **  Description: The implementation of the Distributed Weighted Round-Robin thread scheduler.    **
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
#include <schedulers/thread/DWRR_thread_scheduler.h>
#include <schedulers/thread/scheduler_dispatcher.h>
#include <types/cpumask.h>
#include <library/bitmap.h>
#include <timer.h>
#include <atomic.h>
#include <clone.h>
#include <classes/threads/thread_classes.h>
#include <kernel/thread.h>
#include <utilities/compare_exchange.h>
#include <kernel/scheduler.h>
#include <schedulers/scheduling.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE CONFIG_MACHINE_CACHE_LINE_SIZE
#else
#	define CACHE_LINE sizeof(long)
#endif

/* Highest round number in the system. No need to lock-protect because even there can be brief
 * moments of inconsistency, it doesn't affect the correctness and the fairness properties of DWRR. */
static alignas(CACHE_LINE) dwrr_round_t __System_DWRR_Highest_Round__ = 0;
/* Reference to the DWRR runqueue with at the highest round */
static atomic_type_aligned(scheduler_runqueue_t*,CACHE_LINE) __System_DWRR_Highest_Round_RQ__;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	dwrr_thread_scheduler_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		dwrr_thread_scheduler_destructor		(void *const self);

static dwrr_thread_scheduler_t* dwrr_thread_scheduler_init
	(dwrr_thread_scheduler_t *const dwrr_thread_scheduler, const __oca_dwrr_thread_scheduler_construction_arguments_t* creation_arguments);

static status_t dwrr_thread_scheduler_timer_periodic_handler (thread_scheduler_t* _scheduler, const timer_t* timer);
static status_t dwrr_thread_scheduler_dispatch_next_thread (thread_scheduler_t* scheduler);
static status_t dwrr_thread_scheduler_enqueue_thread (thread_scheduler_t* scheduler, thread_t* thread);
static status_t dwrr_thread_scheduler_remove_thread (thread_scheduler_t* scheduler, thread_t* thread);

//static inline dwrr_thread_scheduler_runqueue_t* get_highest_round_runqueue (dwrr_thread_scheduler_t *const scheduler);
static bool perform_round_balancing (dwrr_thread_scheduler_t* scheduler);

#define completed_active_round(runqueue)  (bitmap_test_is_cleared(&(runqueue)->active_roundqs_bitmap))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_scheduler_t _ThreadSchedulerClass_;

const thread_scheduler_t _DWRRThreadSchedulerClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "DWRR",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= dwrr_thread_scheduler_constructor,
			.destruct	= dwrr_thread_scheduler_destructor,
			.size			= sizeof(dwrr_thread_scheduler_t),
			.alignment	= alignof(dwrr_thread_scheduler_t),
			.base			= (type_descriptor_t*) &_ThreadSchedulerClass_,
			.Type			= &_DWRRThreadSchedulerClass_,
		},
	},
	.timer_periodic_handler	= dwrr_thread_scheduler_timer_periodic_handler,
	.dispatch_next_thread	= dwrr_thread_scheduler_dispatch_next_thread,
	.enqueue_thread			= dwrr_thread_scheduler_enqueue_thread,
	.remove_thread				= dwrr_thread_scheduler_remove_thread,
};

const thread_scheduler_t *const __class_DWRRThreadScheduler = &_DWRRThreadSchedulerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : dwrr_thread_scheduler_init
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Initialize the Distributed Weighted Round-Robin (DWRR) thread scheduler subsystem.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @dwrr_thread_scheduler - The DWRR scheduler to initialize.
 * Return        : Return the initialized DWRR scheduler @scheduler or NULL in case of insufficient memory.
 ***********************************************************************************************************/

static dwrr_thread_scheduler_t*
dwrr_thread_scheduler_init (dwrr_thread_scheduler_t *const scheduler,
									 const __oca_dwrr_thread_scheduler_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("scheduler=%p,creation_arguments=%p", scheduler, creation_arguments);

	function_precondition ( scheduler != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( __sched_to_thread_scheduler(scheduler)->config != NULL );

	const dwrr_thread_scheduler_config_t *const config = __sched_to_thread_scheduler(scheduler)->config;

	/* Allocate an expired runqueue the same type of that already attached to the scheduler. */
	scheduler->active_roundq =
		scheduler_runqueue_allocate(config->dwrrcfg_runqueue_class, "active_threads_runqueue", config->dwrrcfg_runqueue_conf,
											 __sys_kmem, /*parent object*/ scheduler, /*cookie*/ NULL );

	if ( unlikely ( scheduler->active_roundq == NULL ) ) {
   	define_function_error(Status_Code_ERROR_Out_Of_Memory,
									 "The DWRR thread scheduler could not allocate the active threads queue due to insufficient memory");
   	return _MkError(function_error_reference(Status_Code_ERROR_Out_Of_Memory));
	}

	scheduler->expired_roundq =
		scheduler_runqueue_allocate(config->dwrrcfg_runqueue_class, "expired_threads_runqueue", config->dwrrcfg_runqueue_conf,
											 __sys_kmem, /*parent object*/ scheduler, /*cookie*/ NULL );

	if ( unlikely ( scheduler->expired_roundq == NULL ) ) {
		delete(scheduler->active_roundq), scheduler->active_roundq = NULL;
   	define_function_error(Status_Code_ERROR_Out_Of_Memory,
									 "The DWRR thread scheduler could not allocate the expired threads queue due to insufficient memory");
   	return _MkError(function_error_reference(Status_Code_ERROR_Out_Of_Memory));
	}

	scheduler->config = *config;
	scheduler->current_round = 0;

	return scheduler;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : dwrr_thread_scheduler_timer_periodic_handler
 * Description   : Called by the periodic timer to execute the Distributed Weighted Round-Robin scheduler.
 **************************************************************************************************************/

static status_t
dwrr_thread_scheduler_timer_periodic_handler (thread_scheduler_t *const _scheduler, const timer_t* const timer)
{
	debug_printf_function_trace("scheduler=%p,timer=%p", _scheduler, timer);
	function_precondition ( _scheduler != NULL );
	return dwrr_thread_scheduler_dispatch_next_thread(_scheduler);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : dwrr_thread_scheduler_dispatch_next_thread
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next runnable thread to be executed by following the Distributed Weighted Round
 *                 Robin (DWRR) scheduling algorithm and the attached runqueue's dequeuing algorithm.
 **************************************************************************************************************/

static status_t
dwrr_thread_scheduler_dispatch_next_thread (thread_scheduler_t* _scheduler)
{
	debug_printf_function_trace("scheduler=%p", _scheduler);

	function_precondition ( _scheduler != NULL );

	[[maybe_unused]] cpu_t *const cpu = _scheduler->cpu;
	function_precondition ( cpu != NULL );

	unsigned long saved_state = 0;

	__cpu_disable_interrupts_save_state(&saved_state);

	dwrr_thread_scheduler_t *const scheduler = __sched_to_dwrr_thread_scheduler(_scheduler);
	thread_t* next_thread = scheduler_runqueue_pick_next_thread(scheduler->active_roundq);

	assert ( (next_thread != NULL && IS_VALID_THREAD_OBJECT(next_thread)) || next_thread == NULL );

	debug_printf_trace("The next thread in the runqueue ‘%s’ (%p) is %s%s%s (%p).",
		scheduler_runqueue_name(scheduler->active_roundq), scheduler->active_roundq,
		(next_thread != NULL) ? "‘" : "", (next_thread != NULL) ? thread_name(next_thread) : "[NONE]", (next_thread != NULL) ? "’" : "",
		(next_thread != NULL) ? next_thread : NULL);

	/*
	 * Check whether the current CPU completed this round, i.e. the runqueue become completely emtpy
	 * (meaning	no work to be done in this round), in which case perform load balancing across all cpus
	 * in the system by trying to migrate threads on other cpu's runqueues over to this cpu's runqueue.
	 */
	if ( unlikely ( next_thread == NULL ) ) {

		debug_printf_trace("The thread scheduler's attached CPU #%u ‘%s’ completed this round (%lu).",
								  cpu_index(cpu), cpu_name(cpu), scheduler->current_round);

		if ( perform_round_balancing(scheduler) == false ) {

			/* No balancing is possible (e.g. there are no ready threads in other CPU runqueues) so swap the
			 * active queue with the expired queue so that the old round-expired queue becomes the new
			 * round-active and the new round-expired becomes empty.
			 */
			pointers_exchange(&scheduler->active_roundq, &scheduler->expired_roundq);

			next_thread = scheduler_runqueue_pick_next_thread(scheduler->active_roundq);

			if ( unlikely ( next_thread == NULL ) ) {
				assert ( scheduler_runqueue_is_empty(scheduler->active_roundq) );
				/* If the new round-active is empty, then either no runnable thread exists or all
				 * runnable threads in the system are already running; thus schedule the idle thread
				 * on the attached CPU and restart its round number. */
				scheduler->current_round = 0;
				debug_printf_trace("The thread scheduler ‘%s’ restarted to initial round (%lu).",
										 thread_scheduler_name(scheduler), scheduler->current_round);
			} else {
				/* Otherwise, increments the CPU's round by one, which advances all of its
				 * local threads to the next round, and updates the system's highest round
				 * counter if the new round is greater than the round of other CPUs. */
				scheduler->current_round++;
				assert ( scheduler->current_round > 0 );
				if ( scheduler->current_round > __System_DWRR_Highest_Round__ ) {
					__System_DWRR_Highest_Round__ = scheduler->current_round;
					assert ( __System_DWRR_Highest_Round__ > 0 );
					atomic_pointer_write(&__System_DWRR_Highest_Round_RQ__, scheduler->active_roundq);
				}
				debug_printf_trace("The thread scheduler ‘%s’ advanced to the next round (%lu).",
										 thread_scheduler_name(scheduler), scheduler->current_round);
			}
		}

		if ( unlikely ( next_thread == NULL ) )
			return NULL;
	}

	assert ( next_thread != NULL );

	debug_printf_trace("The thread to be dispatched next to the CPU is ‘%s’ (%p).",
							 thread_name(next_thread), next_thread);

	/* Before running the thread place it in the expired queue of its respective priority */
	scheduler_runqueue_enqueue_thread(scheduler->expired_roundq, next_thread);

	__cpu_restore_interrupts_saved_state(&saved_state);

	return scheduler_dispatch_thread(scheduler, next_thread);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : dwrr_thread_scheduler_enqueue_thread
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next runnable thread to be executed by following the Distributed Weighted Round
 *                 Robin (DWRR) scheduling algorithm and the attached runqueue's dequeuing algorithm.
 **************************************************************************************************************/

static status_t
dwrr_thread_scheduler_enqueue_thread (thread_scheduler_t* _scheduler, thread_t* thread)
{
	debug_printf_function_trace("scheduler=%p,thread=%p", _scheduler, thread);

	function_precondition ( _scheduler != NULL );
	function_precondition ( thread != NULL );

	dwrr_thread_scheduler_t *const scheduler = __sched_to_dwrr_thread_scheduler(_scheduler);

	return scheduler_runqueue_enqueue_thread(scheduler->active_roundq, thread);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : dwrr_thread_scheduler_remove_thread
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Remove a specific thread from the runqueue, bypassing the dequeue's algorithm.
 **************************************************************************************************************/

static status_t
dwrr_thread_scheduler_remove_thread (thread_scheduler_t* _scheduler, thread_t* thread)
{
	debug_printf_function_trace("scheduler=%p,thread=%p", _scheduler, thread);

	function_precondition ( _scheduler != NULL );
	function_precondition ( thread != NULL );

	dwrr_thread_scheduler_t *const scheduler = __sched_to_dwrr_thread_scheduler(_scheduler);

	scheduler_runqueue_remove_thread(scheduler->active_roundq, thread);
	/* TODO: Remove this line: */
	scheduler_runqueue_remove_thread(scheduler->expired_roundq, thread);

	return SUCCESS;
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
perform_round_balancing (dwrr_thread_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );
	function_precondition ( typeid(scheduler) == __class_DWRRThreadScheduler );

	const thread_scheduler_t *const scheduler_obj = static_cast(thread_scheduler_t*,scheduler);
	const cpu_t *const this_cpu = scheduler_obj->cpu;

	cpu_t*	cpu;
	uidx_t	cpu_idx;

	return false;

	for_each_online_cpu (cpu, cpu_idx) {

		if ( unlikely ( cpu == this_cpu ) )
			continue;

		debug_printf_trace("checking cpu (name=‘%s’,idx=%lu) for threads migration options...", cpu_name(cpu), cpu->index);

		const dwrr_thread_scheduler_t *const cpu_scheduler =
			__sched_to_dwrr_thread_scheduler(cpu->schedulers[__sys_KERNEL_THREADSCHED_CLASS_DWRR]);

		/* Handling only CPUs which are attached to DWRR thread scheduler */
		if ( cpu_scheduler == NULL ) {
			debug_printf_trace("cpu %lu is not attached to DWRR thread scheduler -> skipping.", cpu->index);
			continue;
		}

#if 0
		/* Does that cpu have some work for us? */
		if ( bitmap_test_is_cleared(&cpu_runqueue->active_roundq->qs_bitmap) ) {
			debug_printf_trace("cpu %lu has no threads in its active runqueue -> skipping.", cpu->index);
			continue;
		}
#endif
	}

	return false;
}

static inline void
update_idle (dwrr_thread_scheduler_t* scheduler, thread_t* thread)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );
	function_precondition ( typeid(scheduler) == __class_DWRRThreadScheduler );
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : get_highest_round_runqueue
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return the runqueue at the highest round system-wide (all online cpus).
 ***********************************************************************************************************/

static inline scheduler_runqueue_t*
get_highest_round_runqueue (dwrr_thread_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	return atomic_pointer_read(&__System_DWRR_Highest_Round_RQ__);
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
 * Function Name : dwrr_thread_scheduler_constructor (dwrr_thread_scheduler::constructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the constructor function for the class dwrr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the dwrr_thread_scheduler class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed dwrr_thread_scheduler.
 *                 @parent - The parent of the constructed dwrr_thread_scheduler or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the dwrr_thread_scheduler.
 * Return        : A pointer to the newly initialized dwrr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed dwrr_thread_schedulers, therefore the memory for the dwrr_thread_scheduler
 *                 (@self) should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
dwrr_thread_scheduler_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	dwrr_thread_scheduler_t *const self_dwrr_thread_scheduler = self;

	const __oca_dwrr_thread_scheduler_construction_arguments_t *const creation_arguments =
		(__oca_dwrr_thread_scheduler_construction_arguments_t *) vargs;

	/* construction of the dwrr_thread_scheduler's part of the object */
	return dwrr_thread_scheduler_init (self_dwrr_thread_scheduler, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dwrr_thread_scheduler_destructor (dwrr_thread_scheduler::destructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the destructor function for the class dwrr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the dwrr_thread_scheduler class to be destroyed.
 * Return        : A pointer to a constructed dwrr_thread_scheduler (dwrr_thread_scheduler whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
dwrr_thread_scheduler_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	function_precondition ( static_cast(thread_scheduler_t*,self) != &_DWRRThreadSchedulerClass_ );
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
