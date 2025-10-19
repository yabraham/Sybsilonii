
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler_priority_runqueue.c                                                   **
 **  Description: This is the implementation of a priority-ordered thread runqueue.               **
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <system.h>
#include <schedulers/runqueue/scheduler_prioritized_runqueue.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	scheduler_priority_runqueue_constructor	(void* self, status_t* status, va_list * vargs);
static void		scheduler_priority_runqueue_destructor		(void* self);

static scheduler_priority_runqueue_t*	scheduler_priority_runqueue_init (scheduler_priority_runqueue_t *const runqueue, status_t* status);

static status_t scheduler_priority_runq_enqueue_thread (scheduler_runqueue_t* runqueue, thread_t* thread);
static status_t scheduler_priority_runq_remove_thread (scheduler_runqueue_t* runqueue, thread_t* thread);
static thread_t* scheduler_priority_runq_pick_next_thread (scheduler_runqueue_t* runqueue);

static bool scheduler_priority_runq_runqueue_is_empty (const scheduler_runqueue_t* runqueue);

#if defined(DEBUG) && defined(FUNCTION_TRACE)
static inline void print_runqueue_bitmap (const void* bitmap, const char* varname);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _SchedulerRunqueueClass_;

const scheduler_runqueue_t _SchedulerPrioritizedRunqueueClass_ = {
	._baseclass_ = {
		.name				= "PrRQ",
		._baseclass_	= { /* override the derived superclass object's methods and member variables */
			.construct	= scheduler_priority_runqueue_constructor,
			.destruct	= scheduler_priority_runqueue_destructor,
			.size			= sizeof(scheduler_priority_runqueue_t),
			.base			= (type_descriptor_t*) &_SchedulerRunqueueClass_,
			.Type			= &_SchedulerPrioritizedRunqueueClass_,
		}, /* override the derived superclass object's methods and member variables */
	},
	.enqueue_thread	= scheduler_priority_runq_enqueue_thread,
	.remove_thread		= scheduler_priority_runq_remove_thread,
	.pick_next_thread	= scheduler_priority_runq_pick_next_thread,
	.is_empty			= scheduler_priority_runq_runqueue_is_empty,
};

const scheduler_runqueue_t *const __class_SchedulerPrioritizedRunqueue = &_SchedulerPrioritizedRunqueueClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : scheduler_priority_runqueue_init
 * Description   : Initialize a newly allocated scheduler_priority_runqueue and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new scheduler_priority_runqueue.
 ******************************************************************************************/

static scheduler_priority_runqueue_t*
scheduler_priority_runqueue_init (scheduler_priority_runqueue_t *const runqueue, status_t *const status)
{
	debug_printf_function_trace("runqueue=%p,status=%p", runqueue, status);

	function_precondition ( __object_is_scheduler_priority_runqueue(runqueue) );

	scheduler_runqueue_t *const schedrunq_base = __sched_to_runqueue(runqueue);
	function_precondition ( __object_is_scheduler_priority_runqueue(schedrunq_base) );

	const scheduler_priority_runqueue_config_t *const config = schedrunq_base->config;

	function_precondition ( config != NULL );
	function_precondition ( config->sprqc_nr_priorities > 0 );

	runqueue->config = *config;

	debug_printf_trace("Initializing the priority runqueue ‘%s’ with configuration (nr_priorities=%u,max_threads_hint=%u)... ",
							 scheduler_runqueue_name(runqueue), runqueue->config.sprqc_nr_priorities, runqueue->config.sprqc_max_threads_hint);

	const memory_allocator_t *const A = schedrunq_base->A;
	assert ( A != NULL );

	/* Allocate the runqueues.
	 */
	runqueue->threads_qs = A->allocate(A, sizeof(*runqueue->threads_qs) * runqueue->config.sprqc_nr_priorities);

	if ( unlikely ( runqueue->threads_qs == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	for ( unsigned int level = 0; level < runqueue->config.sprqc_nr_priorities; ++level )
		__scheduler_runqueue_threads_list_init(&runqueue->threads_qs[level]);

	/* Allocate the runqueue availability bitmap.
	 */
	dynamic_bitmap_t* dynbitmap = dynamic_bitmap_init(&runqueue->qs_bitmap, runqueue->config.sprqc_nr_priorities, A);

	if ( unlikely ( dynbitmap == NULL ) ) {
		A->free(A, runqueue->threads_qs), runqueue->threads_qs = NULL;
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	bitmap_clear_all_bits(&runqueue->qs_bitmap);

	return runqueue;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : scheduler_priority_runq_enqueue_thread
 * Description   : Add a thread to the priority runqueue to be scheduled for later execution.
 **************************************************************************************************************/

static status_t
scheduler_priority_runq_enqueue_thread (scheduler_runqueue_t* _runqueue, thread_t* thread)
{
	debug_printf_function_trace("runqueue=%p,thread=%p", _runqueue, thread);

	function_precondition ( __object_is_scheduler_priority_runqueue(_runqueue) );
	function_precondition ( __object_is_thread(thread) );

	scheduler_priority_runqueue_t *const priority_runqueue = __sched_to_priority_runqueue(_runqueue);
	const thread_priority_t priority = thread_get_priority(thread);

	debug_printf_trace("Queueing the %s thread ‘%s’ (TID: %lu) into the runqueue ‘%s’ (%p) priority level %u/%u... ",
							 thread_typename(thread), thread_name(thread), tid_value(thread_tid(thread)),
							 scheduler_runqueue_name(_runqueue), _runqueue, priority, priority_runqueue->config.sprqc_nr_priorities);

	assert ( priority >= 0 && priority < priority_runqueue->config.sprqc_nr_priorities );

	/* Add the thread to the ready queue associated with its @priority */
	__scheduler_runqueue_thread_add_to_list(&priority_runqueue->threads_qs[priority], thread);

	/* Mark the queue associated with @priority as populated. */
	bitmap_set_bit(&priority_runqueue->qs_bitmap, priority);

	debug_printf_trace("SUCCESS: Queued the thread %s ‘%s’ (TID: %lu) into the runqueue ‘%s’ (%p) priority level %u/%u.",
							 thread_typename(thread), thread_name(thread), tid_value(thread_tid(thread)),
							 scheduler_runqueue_name(_runqueue), _runqueue, priority, priority_runqueue->config.sprqc_nr_priorities);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : scheduler_priority_runq_remove_thread
 * Description   : Remove a thread from the priority runqueue stopping the thread until it is made runnable again.
 * Notes         : Only non-runnable (i.e. not currently executing) threads can be removed from the runqueue.
 *****************************************************************************************************************/

static status_t
scheduler_priority_runq_remove_thread (scheduler_runqueue_t* _runqueue, thread_t* thread)
{
	debug_printf_function_trace("runqueue=%p,thread=%p", _runqueue, thread);

	function_precondition ( __object_is_scheduler_priority_runqueue(_runqueue) );
	function_precondition ( __object_is_thread(thread) );

	scheduler_priority_runqueue_t *const priority_runqueue = __sched_to_priority_runqueue(_runqueue);
	function_precondition ( priority_runqueue->threads_qs != NULL );

	const thread_priority_t priority = thread_get_priority(thread);

	assert ( priority >= 0 && priority < priority_runqueue->config.sprqc_nr_priorities );

	__scheduler_runqueue_thread_remove_from_list(&priority_runqueue->threads_qs[priority], thread);

	if ( unlikely ( __scheduler_runqueue_threads_list_is_empty(&priority_runqueue->threads_qs[priority]) ) )
		/* No more threads at current priority, move to the next highest priority */
		bitmap_clear_bit(&priority_runqueue->qs_bitmap, priority);

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : scheduler_priority_runq_pick_next_thread
 * Description   : Select a thread from the runqueue to be the next thread to be dispatched to the CPU.
 **************************************************************************************************************/

static thread_t*
scheduler_priority_runq_pick_next_thread (scheduler_runqueue_t *const _runqueue)
{
	debug_printf_function_trace("runqueue=%p", _runqueue);

	function_precondition ( __object_is_scheduler_priority_runqueue(_runqueue) );

	scheduler_priority_runqueue_t *const priority_runqueue = __sched_to_priority_runqueue(_runqueue);
	function_precondition ( priority_runqueue->threads_qs != NULL );

	debug_printf_trace("Picking a thread to run from the scheduler runqueue ‘%s’ (%p) on CPU %u... ",
							 object_name(priority_runqueue), priority_runqueue, __sys_current_cpu_index);

	/* Search for a queue with the highest priority and that has at least one thread in it */
	unsigned long max_priority = bitmap_ffs(&priority_runqueue->qs_bitmap);
	thread_t* next_thread = NULL;

	/* Look for the highest priority thread ready to run. */
	while ( likely ( ! bitmap_test_bit_end(&priority_runqueue->qs_bitmap, max_priority) ) ) {

		assert ( max_priority < priority_runqueue->config.sprqc_nr_priorities );

		/* Remove a thread from the (highest priority) runqueue which will be dispatched to the CPU soon */
		next_thread = __scheduler_runqueue_thread_pop_from_list(&priority_runqueue->threads_qs[max_priority]);
		assert ( next_thread != NULL || __scheduler_runqueue_threads_list_is_empty(&priority_runqueue->threads_qs[max_priority]) );

		if ( likely ( next_thread != NULL ) )
			break;

		/* No more threads at current priority level, move to the next highest priority level. */
		bitmap_clear_bit(&priority_runqueue->qs_bitmap, max_priority);
		max_priority = bitmap_ffs(&priority_runqueue->qs_bitmap);
	}

	if ( unlikely ( next_thread == NULL ) ) {
		function_postcondition ( bitmap_test_cleared(&priority_runqueue->qs_bitmap) );
		debug_printf_trace("The scheduler runqueue ‘%s’ (%p) on CPU %u has no pending threads.",
								 object_name(priority_runqueue), priority_runqueue, __sys_current_cpu_index);
		return NULL;
	}

	function_postcondition ( __object_is_thread(next_thread) );

#if defined(DEBUG) && defined(FUNCTION_TRACE)
	print_runqueue_bitmap(&priority_runqueue->qs_bitmap, "priority_runqueue->qs_bitmap");
#endif

	debug_printf_trace("Picked the next %s thread ‘%s’ (%p) TID %lu priority level %lu.",
							 thread_typename(next_thread), thread_name(next_thread), next_thread,
							 tid_value(thread_tid(next_thread)), thread_get_priority(next_thread));

	return next_thread;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : scheduler_priority_runq_runqueue_is_empty
 * Description   : Tests whether or not the a priority queue is empty (no pending threads).
 **************************************************************************************************************/

static bool
scheduler_priority_runq_runqueue_is_empty (const scheduler_runqueue_t* _runqueue)
{
	debug_printf_function_trace("runqueue=%p", _runqueue);
	function_precondition ( __object_is_scheduler_priority_runqueue(_runqueue) );
	scheduler_priority_runqueue_t *const priority_runqueue = __sched_to_priority_runqueue(_runqueue);
	return bitmap_test_cleared(&priority_runqueue->qs_bitmap);
}

#if defined(DEBUG) && defined(FUNCTION_TRACE)
static inline void
print_runqueue_bitmap (const void* _bitmap, const char* varname)
{
#if 0
	const bitmap_t *const bitmap = static_cast(bitmap_t*, _bitmap);

	char buffer[256];

	snprintf(buffer, sizeof(buffer), "%20s (%lu bits | size %lu bytes): 0x",
		varname, bitmap->bitlen, bitmap_sizeof(bitmap));

	for_each_long_in_bitmap(bitmap, chunk) {
		char tmp[32];
		snprintf(tmp, sizeof(tmp), "%.*lx_", (int)(sizeof(long) * 2), chunk);
		strncat(buffer, tmp, sizeof(buffer));
	}
	buffer[strnlen(buffer, sizeof(buffer)) - 1] = '\0';

	debug_printf_trace("%s.", buffer);
#endif
}
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_priority_runqueue_constructor (scheduler_priority_runqueue::constructor)
 * Description   : This is the constructor function for the class scheduler_priority_runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the scheduler_priority_runqueue class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed scheduler_priority_runqueue.
 *                 @parent - The parent of the constructed scheduler_priority_runqueue or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the scheduler_priority_runqueue.
 * Return        : A pointer to the newly initialized scheduler_priority_runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed scheduler_priority_runqueues, therefore the memory for the
 *                 scheduler_priority_runqueue (@self) should have already been allocated before the
 *                 constructor is called!
 *******************************************************************************************************/

static void*
scheduler_priority_runqueue_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	scheduler_priority_runqueue_t *const self_scheduler_priority_runqueue = self;

	/* construction of the scheduler_priority_runqueue's part of the object */
	return scheduler_priority_runqueue_init (self_scheduler_priority_runqueue, status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_priority_runqueue_destructor (scheduler_priority_runqueue::destructor)
 * Description   : This is the destructor function for the class scheduler_priority_runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the scheduler_priority_runqueue class to be destroyed.
 * Return        : A pointer to a constructed scheduler_priority_runqueue (scheduler_priority_runqueue whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
scheduler_priority_runqueue_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
