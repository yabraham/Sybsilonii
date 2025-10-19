
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timerbase/timerqueue.c                                                          **
 **  Description: The kernel timer queue holds the list for pending timers.                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The timers queue is a data structure used to efficiently manage and schedule multiple timer  **
 **  events. Each timer in the queue is associated with a specific expiration time and a callback **
 **  function to be executed when the timer expires (‘fires’).                                    **
 **  The queue is implemented as a hierarchical priority queues, where timers are ordered by the- **
 **  -ir expiration times and given a slot accordingly. This allows the system to quickly identi- **
 **  -fy the next timer to trigger, minimizing overhead and ensuring timely execution.            **
 **  When a new timer is added, it's inserted into the queue in the correct slot based on its ex- **
 **  -piration time, and when that timer expires, it's removed and its callback is executed.      **
 **                                                                                               **
 **  Efficient timer queue management is crucial. Embedded devices, and network stacks, where pr- **
 **  -ecise timing and low latency are essential. The implementation uses hierarchical timing qu- **
 **  -eues to optimize performance, especially when dealing with a large number of timers. These  **
 **  structures reduce the complexity of insertion and expiration checks, allowing the system to  **
 **  scale better. Additionally, the timer queues support operations like cancellation, reschedu- **
 **  -ling, and periodic timers, making them versatile tools for managing time-based events.      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

/* __________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <types/time.h>
#include <types/timeout.h>
#include <time/timerqueue.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <library/containers/queue.h>
#include <schedulers/thread/thread_scheduler_class.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <machine/interrupt_handling.h>
#include <kernel/timer.h>
#include <syslogger.h>
#include <utilities/function_macros.h>
#include <boot/boot_print.h>
#include "include/timerbase.h"

/* __________________________________________________________________________________________ ░░░▒▒▓█ */

#define __timeout_nanoseconds_bit		0
#define __timeout_nanoseconds_bitlen	10
#define __timeout_switch_case_NANOSECONDS			\
			     __timeout_nanoseconds_bit:			\
			case __timeout_nanoseconds_bit + 1:		\
			case __timeout_nanoseconds_bit + 2:		\
			case __timeout_nanoseconds_bit + 3:		\
			case __timeout_nanoseconds_bit + 4:		\
			case __timeout_nanoseconds_bit + 5:		\
			case __timeout_nanoseconds_bit + 6:		\
			case __timeout_nanoseconds_bit + 7:		\
			case __timeout_nanoseconds_bit + 8:		\
			case __timeout_nanoseconds_bit + 9

#define __timeout_microseconds_bit		(__timeout_nanoseconds_bit + __timeout_nanoseconds_bitlen)
#define __timeout_microseconds_bitlen	10
#define __timeout_switch_case_MICROSECONDS			\
			     __timeout_microseconds_bit:				\
			case __timeout_microseconds_bit + 1:		\
			case __timeout_microseconds_bit + 2:		\
			case __timeout_microseconds_bit + 3:		\
			case __timeout_microseconds_bit + 4:		\
			case __timeout_microseconds_bit + 5:		\
			case __timeout_microseconds_bit + 6:		\
			case __timeout_microseconds_bit + 7:		\
			case __timeout_microseconds_bit + 8:		\
			case __timeout_microseconds_bit + 9

#define __timeout_milliseconds_bit		(__timeout_microseconds_bit + __timeout_microseconds_bitlen)
#define __timeout_milliseconds_bitlen	10
#define __timeout_switch_case_MILLISECONDS			\
			     __timeout_milliseconds_bit:				\
			case __timeout_milliseconds_bit + 1:		\
			case __timeout_milliseconds_bit + 2:		\
			case __timeout_milliseconds_bit + 3:		\
			case __timeout_milliseconds_bit + 4:		\
			case __timeout_milliseconds_bit + 5:		\
			case __timeout_milliseconds_bit + 6:		\
			case __timeout_milliseconds_bit + 7:		\
			case __timeout_milliseconds_bit + 8:		\
			case __timeout_milliseconds_bit + 9

#define __timeout_seconds_bit				(__timeout_milliseconds_bit + __timeout_milliseconds_bitlen)
#define __timeout_seconds_bitlen			6
#define __timeout_switch_case_SECONDS			\
			     __timeout_seconds_bit:			\
			case __timeout_seconds_bit + 1:		\
			case __timeout_seconds_bit + 2:		\
			case __timeout_seconds_bit + 3:		\
			case __timeout_seconds_bit + 4:		\
			case __timeout_seconds_bit + 5

#define __timeout_minutes_bit				(__timeout_seconds_bit + __timeout_seconds_bitlen)
#define __timeout_minutes_bitlen			6
#define __timeout_switch_case_MINUTES			\
			     __timeout_minutes_bit:			\
			case __timeout_minutes_bit + 1:		\
			case __timeout_minutes_bit + 2:		\
			case __timeout_minutes_bit + 3:		\
			case __timeout_minutes_bit + 4:		\
			case __timeout_minutes_bit + 5

#define __timeout_hours_bit				(__timeout_minutes_bit + __timeout_minutes_bitlen)
#define __timeout_hours_bitlen			5
#define __timeout_switch_case_HOURS				\
			     __timeout_hours_bit:				\
			case __timeout_hours_bit + 1:			\
			case __timeout_hours_bit + 2:			\
			case __timeout_hours_bit + 3:			\
			case __timeout_hours_bit + 4

#define __timeout_days_bit		(__timeout_hours_bit + __timeout_hours_bitlen)
#define __timeout_days_bitlen	17

_Static_assert (array_capacity(((__timer_queue_1024nsec_queues_t*)0)->nanosecond_timers) == 1024, "Invalid nanoseconds queue size");
_Static_assert (array_capacity(((__timer_queue_1024usec_queues_t*)0)->microsecond_timers) == 1024, "Invalid microseconds queue size");
_Static_assert (array_capacity(((__timer_queue_1024msec_queues_t*)0)->millisecond_timers) == 1024, "Invalid milliseconds queue size");
_Static_assert (array_capacity(((__timer_queue_64sec_queues_t*)0)->second_timers) == 64, "Invalid seconds queue size");
_Static_assert (array_capacity(((__timer_queue_64min_queues_t*)0)->minute_timers) == 64, "Invalid minutes queue size");
_Static_assert (array_capacity(((__timer_queue_32hour_queues_t*)0)->hour_timers) == 32, "Invalid hours queue size");

#define __TMXQ_NSECS_QLEN	 array_capacity(tmqbase->tmqbase_1024nsec_queues.nanosecond_timers)
#define __TMXQ_USECS_QLEN	(array_capacity(tmqbase->tmqbase_1024usec_queues.microsecond_timers) * __TMQ_NSECS_QLEN)
#define __TMXQ_MSECS_QLEN	(array_capacity(tmqbase->tmqbase_1024msec_queues.millisecond_timers) * __TMQ_USECS_QLEN)
#define __TMXQ_SECS_QLEN	(array_capacity(tmqbase->tmqbase_64sec_queues.second_timers)			* __TMQ_MSECS_QLEN)
#define __TMXQ_MINS_QLEN	(array_capacity(tmqbase->tmqbase_64min_queues.minute_timers)			* __TMQ_SECS_QLEN)
#define __TMXQ_HRS_QLEN		(array_capacity(tmqbase->tmqbase_32hour_queues.hour_timers)				* __TMQ_MINS_QLEN)

/* Special timeout value indicating that the associated
 * timer is about to be removed from the list. */
#define __TMXQ_CANCELED_TIMER	0

#define __tmxq_lock(_xQ, _saved_intr_state)	\
	spinlock_lock(&(_xQ)->lock);												\
	__sys_disable_interrupts_save_state(&(_saved_intr_state))

#define __tmxq_unlock(_xQ, _saved_intr_state)	\
	__sys_restore_interrupts_saved_state(&(_saved_intr_state));		\
	spinlock_unlock(&(_xQ)->lock);

#define __TMXQLOCK(xQ, saved_intr_state)		__tmxq_lock(xQ, saved_intr_state)
#define __TMXQUNLOCK(xQ, saved_intr_state)	__tmxq_unlock(xQ, saved_intr_state)

#define __TMXOUT_BINARY_FORMAT	"%u_%2.2u:%2.2u:%2.2u.%4.4u.%4.4u.%4.4u"

enum {
	__tmq_nanosecond_queue = 1,
	__tmq_microsecond_queue,
	__tmq_millisecond_queue,
	__tmq_second_queue,
	__tmq_minute_queue,
	__tmq_hour_queue,
	__tmq_day_queue
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

enum {
	__timer_queue_Status_ERROR_Invalid_Argument_Zero_Timeout			= 1,
	__timer_queue_Status_ERROR_Invalid_Argument_Timeout_Too_Large,
	__timer_queue_Status_ERROR_Invalid_Argument_Full_Capacity,
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	timer_queue_constructor	(void* self, status_t* status, va_list * vargs);
static void		timer_queue_destructor	(void* self);

static timer_queue_t* timer_queue_init (timer_queue_t* timer, status_t* out_status, const __oca_timer_queue_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static __timer_queues_base_t* timer_queue_init_queues_base (__timer_queues_base_t* tmqbase, timer_queue_t* timer_q, status_t* out_status, const __timer_queue_configuration_t* config);
static void timer_queue_deinit_queues_base (__timer_queues_base_t* tmqbase, timer_queue_t* timer_queue);

static status_t timerbase_process_timers (__timer_queues_base_t* tmqbase, timeout_t start_timeout, timeout_t end_timeout, time_t now);
static __timer_expiration_entry_t* __add_timer_entry (__timers_expiration_queue_t* xQ, __timer_expiration_entry_t* timer, __timer_queues_base_t* qbase);
static __timer_expiration_entry_t* __remove_timer_entry (__timer_expiration_entry_t* timer);

static status_t add_timer_to_timerbase (__timer_expiration_entry_t* timer, __timer_queues_base_t* tmqbase);
static __timer_expiration_entry_t* dequeue_timer_entry (__timers_expiration_queue_t* xQ, __timer_queues_base_t* tmqbase);
static __timer_expiration_entry_t * __dequeue_timer_entry_lock (__timers_expiration_queue_t* xQ);

static unsigned long process_nanoseconds_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);
static unsigned long process_microseconds_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);
static unsigned long process_milliseconds_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);
static unsigned long process_seconds_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);
static unsigned long process_minutes_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);
static unsigned long process_hours_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);
static unsigned long process_days_timer_queue (__timer_queues_base_t* timer_q, unsigned int start_at, unsigned int end_at, const timeout_t now);

static __timer_expiration_entry_t* allocate_timer_entry (timer_queue_t* timer_queue);

static timeout_t lookup_earliest_timer_expiration (const __timer_queues_base_t* timer_q);

static void process_expired_timers (__timers_expiration_queue_t* tmx_queue, timer_queue_t* timer_q, time_t now);
static inline status_t schedule_execution_of_timer_handler (const timer_expiration_t* timer);

#if defined(DEBUG)
static void debug_printf_trace_TIMEOUT (const __timer_expiration_entry_t* timer, const void* queue, const char* res);
static void debug_printf_trace_CASCADE (const __timer_expiration_entry_t* timer, unsigned long from_time, unsigned long to_time,
													 const void* from_queue, const void* to_queue, const char* from, const char* to);
#else /* !DEBUG */
#	define debug_printf_trace_TIMEOUT(timer, ...)
#	define debug_printf_trace_CASCADE(timer, ...)
#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object_t _TimerQueueClass_ = {
	.name				= "timer_queue",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= timer_queue_constructor,
		.destruct	= timer_queue_destructor,
		.size			= sizeof(timer_queue_t),
		.alignment	= alignof(timer_queue_t),
		.base			= (type_descriptor_t *) &_Object_Type_,
		.Type			= &_TimerQueueClass_,
	},
};

const object_t *const __class_TimerQueue = &_TimerQueueClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_add_timer
 * Description   : Add a timer to a given timer queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue - The timer queue that the @timer should be added to.
 *               : @timer - The timer to be added.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful addition, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

extern status_t
timer_queue_add_timer (timer_queue_t *const timer_queue, const timer_expiration_t *const timer, timer_handle_t *const out_handle)
{
	debug_printf_function_trace("timer_queue=%p,timer=%p,out_handle=%p", timer_queue, timer, out_handle);

	function_precondition ( timer_queue != NULL );
	function_precondition ( timer != NULL );
	function_precondition ( out_handle != NULL );

	if ( unlikely ( timer->tmoutx_expiration.timeout == 0 ) ) {
		define_function_error(__timer_queue_Status_ERROR_Invalid_Argument_Zero_Timeout, "Invalid argument (timeout of zero is not valid)");
		return function_error_reference(__timer_queue_Status_ERROR_Invalid_Argument_Zero_Timeout);
	}

	if ( unlikely ( __timeout_extract_days(&timer->tmoutx_expiration) >= array_capacity(timer_queue->tmq_timerbase.tmqbase_day_queues.day_timers) ) ) {
		define_function_error(__timer_queue_Status_ERROR_Invalid_Argument_Timeout_Too_Large, "Invalid argument (timeout too far in the future)");
		return function_error_reference(__timer_queue_Status_ERROR_Invalid_Argument_Timeout_Too_Large);
	}

	/* Allocate a timer.
	 */

	__timer_queues_base_t *const tmqbase = &timer_queue->tmq_timerbase;
	__timer_expiration_entry_t *const tmout = allocate_timer_entry(timer_queue);

	if ( unlikely ( tmout == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	tmout->timer_expiration = * timer;

	/* Add @timer to the timerbase of timer queue @timer_queue and create a timer handle for it. */
	status_t status = add_timer_to_timerbase(tmout, tmqbase);

	*out_handle = tmout;

#ifdef FUNCTION_TRACE
	char timeout_string[48];
	if ( status == SUCCESS )
		debug_printf_trace("The timer %p (%s, binary " __TMXOUT_BINARY_FORMAT ") has been added to the timers queue ‘%s’ (%p) successfully.",
								 tmout, __timeout_format_to_string(__timer_expiration_timeout(timer), timeout_string, sizeof(timeout_string)),
								 __timeout_extract_days(&__timer_expiration_timeout(timer)),
								 __timeout_extract_hours(&__timer_expiration_timeout(timer)), __timeout_extract_minutes(&__timer_expiration_timeout(timer)),
								 __timeout_extract_seconds(&__timer_expiration_timeout(timer)), __timeout_extract_milliseconds(&__timer_expiration_timeout(timer)),
								 __timeout_extract_microseconds(&__timer_expiration_timeout(timer)), __timeout_extract_nanoseconds(&__timer_expiration_timeout(timer)),
								 object_name(timer_queue), timer_queue);
	else
		debug_printf_trace("ERROR: Failed to add the timer %p (%s, binary " __TMXOUT_BINARY_FORMAT ") into the timers queue ‘%s’ (%p) -- %s.",
								 tmout, __timeout_format_to_string(__timer_expiration_timeout(timer), timeout_string, sizeof(timeout_string)),
								 __timeout_extract_days(&__timer_expiration_timeout(timer)),
								 __timeout_extract_hours(&__timer_expiration_timeout(timer)), __timeout_extract_minutes(&__timer_expiration_timeout(timer)),
								 __timeout_extract_seconds(&__timer_expiration_timeout(timer)), __timeout_extract_milliseconds(&__timer_expiration_timeout(timer)),
								 __timeout_extract_microseconds(&__timer_expiration_timeout(timer)), __timeout_extract_nanoseconds(&__timer_expiration_timeout(timer)),
								 object_name(timer_queue), timer_queue, _error_description(status));
#endif /* FUNCTION_TRACE */

	debug_printf_trace("The earliest timeout in the timerqueue ‘%s’ (%p) is %s (binary " __TMXOUT_BINARY_FORMAT ").",
							 object_name(timer_queue), timer_queue,
							 __timeout_format_to_string(tmqbase->tmqbase_earliest_timeout, timeout_string, sizeof(timeout_string)),
							 __timeout_extract_days(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_hours(&tmqbase->tmqbase_earliest_timeout), __timeout_extract_minutes(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_seconds(&tmqbase->tmqbase_earliest_timeout), __timeout_extract_milliseconds(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_microseconds(&tmqbase->tmqbase_earliest_timeout), __timeout_extract_nanoseconds(&tmqbase->tmqbase_earliest_timeout));

	function_postcondition ( out_handle != NULL );

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_cancel_timer
 * Description   : Remove a timer from a given timer queue not before waiting for it to complete if
 *                 the given timer is currently running.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue - The timer queue that the @timer should be added to.
 *               : @timer - The timer to be added.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful addition, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

extern status_t
timer_queue_cancel_timer (timer_handle_t timer_handle)
{
	debug_printf_function_trace("timer_handle=%p", timer_handle);

	if ( unlikely ( timer_handle == NULL || timer_handle->tmoutx_tmqbase == NULL || timer_handle->tmoutx_tmoutq == NULL ) ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (timer handle is invalid)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	function_precondition ( timer_handle != NULL );
	function_precondition ( timer_handle->tmoutx_tmqbase != NULL );
	function_precondition ( timer_handle->tmoutx_tmoutq != NULL );

	__timer_expiration_entry_t *const timer = __remove_timer_entry(timer_handle);

	return likely ( timer != NULL ) ? SUCCESS : __sys_Status_ERROR_Invalid_Argument;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_modify_timer_timeout
 * Description   : Modify the timeout of a given @timer that is in the timer @queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue - The timer queue that the @timer should be added to.
 *               : @timer - The timer to be amended.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful addition, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

extern status_t
timer_queue_modify_timer_timeout (timer_handle_t timer_handle, const timeout_t new_timeout)
{
	debug_printf_function_trace("timer_handle=%p,new_timeout=0x%llx", timer_handle, new_timeout);

	function_precondition ( timer_handle != NULL );
	function_precondition ( timer_handle->tmoutx_tmqbase != NULL );
	function_precondition ( timer_handle->tmoutx_tmoutq != NULL );

	if ( timeout_is_equal(&__timer_expiration_timeout(&timer_handle->timer_expiration), &new_timeout ) )
		return SUCCESS;

	__timer_queues_base_t *const tmqbase = timer_handle->tmoutx_tmqbase;

	/* Remove the timer from the timerbase. */
	__timer_expiration_entry_t *const timer = __remove_timer_entry(timer_handle);

	if ( timer == NULL )
		return __sys_Status_ERROR_Invalid_Argument;

	timer->timer_expiration.tmoutx_expiration = new_timeout;

	/* Add @timer to the timerbase of timer queue @timer_queue and create a timer handle for it. */
	status_t status = add_timer_to_timerbase(timer, tmqbase);

#ifdef FUNCTION_TRACE
	char timeout_string[48];
	if ( status == SUCCESS )
		debug_printf_trace("The timer %p in timers queue ‘%s’ (%p) has been modified to %s successfully. Next earliest timeout is %s.",
								 timer_handle, object_name(tmqbase->tmqbase_timerqueue), tmqbase->tmqbase_timerqueue,
								 __timeout_format_to_string(new_timeout, timeout_string, sizeof(timeout_string)),
								 __timeout_format_to_string(tmqbase->tmqbase_earliest_timeout, timeout_string, sizeof(timeout_string)));
	else
		debug_printf_trace("ERROR: Failed to modify the timer %p (%s) in timers queue ‘%s’ (%p) -- %s",
								 timer_handle, object_name(tmqbase->tmqbase_timerqueue), tmqbase->tmqbase_timerqueue,
								 __timeout_format_to_string(__timer_expiration_timeout(&timer_handle->timer_expiration), timeout_string, sizeof(timeout_string)),
								 __timeout_format_to_string(tmqbase->tmqbase_earliest_timeout, timeout_string, sizeof(timeout_string)),
								 _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_dequeue_expired_timer
 * Description   : Dequeue an (expired) timer from the expired timers queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue     - The timer queue from which to dequeue an expired timer.
 *               : @out_timer - The timer that had been dequeued.
 * -----------------------------------------------------------------------------------------------------
 * Return        : @out_timer or NULL in case of an error.
 *******************************************************************************************************/

extern timer_expiration_t *
timer_queue_dequeue_expired_timer (timer_queue_t *const timer_queue, timer_expiration_t* out_timer)
{
	debug_printf_function_trace("timer_queue=%p,out_timer=%p", timer_queue, out_timer);

	function_precondition ( timer_queue != NULL );
	function_precondition ( out_timer != NULL );

	__timer_expiration_entry_t *tmx = __dequeue_timer_entry_lock(&timer_queue->tmq_expired_timers);

	return ( tmx != NULL ) ? (*out_timer = tmx->timer_expiration, out_timer) : NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_process_timers
 * Description   : Process the timers queue @queue cascading timers as time progresses and executing
 *                 the expiration descriptors for expired timers.
 * Return        : Status (SUCCESS for successful processing, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

extern status_t
timer_queue_process_timers (timer_queue_t *const timer_queue, const timeout_t start_timeout, const timeout_t end_timeout, const time_t now)
{
	debug_printf_function_trace("timer_queue=%p,start_time=%'llu,end_timer=%'llu,now=%'llu", timer_queue, start_timeout, end_timeout, now);

	function_precondition ( timer_queue != NULL );
	function_precondition ( timeout_is_before_or_equal(&start_timeout, &end_timeout) );

	__timer_queues_base_t *const tmqbase = &timer_queue->tmq_timerbase;

	return timerbase_process_timers(tmqbase, start_timeout, end_timeout, now);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timerbase_process_timers
 * Description   : Process the timerbase @tmqbase cascading timers as time progresses and executing
 *                 the expiration descriptors for expired timers.
 * Return        : Status (SUCCESS for successful processing, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

static status_t
timerbase_process_timers (__timer_queues_base_t *const tmqbase, const timeout_t start_timeout, const timeout_t end_timeout, const time_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_time=%'llu,end_timer=%'llu,now=%'llu", tmqbase, start_timeout, end_timeout, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( timeout_is_before_or_equal(&start_timeout, &end_timeout) );

	timer_queue_t *const timer_queue = tmqbase->tmqbase_timerqueue;

	const timeout_t timerbase_earliest_timeout = __TIMEOUT_INIT(atomic_read(&tmqbase->tmqbase_earliest_timeout.timeout));

#ifdef DEBUG
	[[maybe_unused]] char timeout_string[48];
	debugv_printf_trace("The earliest timeout in timerqueue ‘%s’ (%p) is %s (binary " __TMXOUT_BINARY_FORMAT ").",
							  object_name(timer_queue), timer_queue,
							  __timeout_format_to_string(timerbase_earliest_timeout, timeout_string, sizeof(timeout_string)),
							  __timeout_extract_days(&timerbase_earliest_timeout),
							  __timeout_extract_hours(&timerbase_earliest_timeout), __timeout_extract_minutes(&timerbase_earliest_timeout),
							  __timeout_extract_seconds(&timerbase_earliest_timeout),
							  __timeout_extract_milliseconds(&timerbase_earliest_timeout), __timeout_extract_microseconds(&timerbase_earliest_timeout),
							  __timeout_extract_nanoseconds(&timerbase_earliest_timeout));
#endif /* DEBUG */

	/* Optimize the usual case when there are no timers that have been expired (timed out)
	 * between the given time interval [start_timeout, end_timeout] we were asked to handle.
	 * So, in that case, just bail out.
	 */
	if ( timeout_is_after(&timerbase_earliest_timeout, &end_timeout) )
		return SUCCESS;

#ifdef DEBUG
	[[maybe_unused]] char timeout_start_string[48], timeout_end_string[48];
	debug_printf_trace("Processing timeouts from %s to %s (binary " __TMXOUT_BINARY_FORMAT " to " __TMXOUT_BINARY_FORMAT ")... ",
							 __timeout_format_to_string(start_timeout, timeout_start_string, sizeof(timeout_start_string)),
							 __timeout_format_to_string(end_timeout, timeout_end_string, sizeof(timeout_end_string)),
							 __timeout_extract_days(&start_timeout),
							 __timeout_extract_hours(&start_timeout), __timeout_extract_minutes(&start_timeout), __timeout_extract_seconds(&start_timeout),
							 __timeout_extract_milliseconds(&start_timeout), __timeout_extract_microseconds(&start_timeout), __timeout_extract_nanoseconds(&start_timeout),
							 __timeout_extract_days(&end_timeout),
							 __timeout_extract_hours(&end_timeout), __timeout_extract_minutes(&end_timeout), __timeout_extract_seconds(&end_timeout),
							 __timeout_extract_milliseconds(&end_timeout), __timeout_extract_microseconds(&end_timeout), __timeout_extract_nanoseconds(&end_timeout));
#endif /* DEBUG */

	status_t status = __sys_Status_ERROR_General_Fault;

	unsigned long saved_intr_state = 0;
	__sys_disable_interrupts_save_state(&saved_intr_state);

	/* _______________________________________________________________________________________________________________
	 * Process the timerbase @tmq_timerbase of the timer queue @timer_queue.
	 */

	unsigned long nr_timers_processed = 0; do {

		/* _________________________________________________________________________________________________
		 * Scan the timer queues for any expired timers (timeouts) and add them into another
		 * queue of expired timers (@timer_queue->tmq_expired_timers) which require immediate execution.
		 */

		const unsigned long tmo_s_nanoseconds = __timeout_extract_nanoseconds(&start_timeout);
		const unsigned long tmo_e_nanoseconds = __timeout_extract_nanoseconds(&end_timeout);

		nr_timers_processed += process_nanoseconds_timer_queue(tmqbase, tmo_s_nanoseconds, tmo_e_nanoseconds, start_timeout);

		/* Check whether the (binary) microsecond hand has moved since the last processing.
		 * If it hasn't then there is no point in proceeding further in checking for later timeout. */
		if ( tmqbase->tmqbase_1024usec_queues.last_microsecond_tick >= __time_to_bin_microseconds(now) )
			break;

		const unsigned long tmo_e_microseconds = __timeout_extract_microseconds(&end_timeout);
		const unsigned long tmo_s_microseconds = __timeout_extract_microseconds(&start_timeout);

		nr_timers_processed += process_microseconds_timer_queue(tmqbase, tmo_s_microseconds, tmo_e_microseconds, start_timeout);
		tmqbase->tmqbase_1024usec_queues.last_microsecond_tick = __time_to_bin_microseconds(now);

		/* Check whether the (binary) millisecond hand has moved since the last processing.
		 * If it hasn't then there is no point in proceeding further in checking for later timeout. */
		if ( tmqbase->tmqbase_1024msec_queues.last_millisecond_tick >= __time_to_bin_milliseconds(now) )
			break;

		const unsigned long tmo_e_milliseconds = __timeout_extract_milliseconds(&end_timeout);
		const unsigned long tmo_s_milliseconds = __timeout_extract_milliseconds(&start_timeout);

		nr_timers_processed += process_milliseconds_timer_queue(tmqbase, tmo_s_milliseconds, tmo_e_milliseconds, start_timeout);
		tmqbase->tmqbase_1024msec_queues.last_millisecond_tick = __time_to_bin_milliseconds(now);

		/* Check whether the (binary) second hand has moved since the last processing.
		 * If it hasn't then there is no point in proceeding further in checking for later timeout. */
		if ( tmqbase->tmqbase_64sec_queues.last_second_tick >= __time_to_bin_seconds(now) )
			break;

		const unsigned long tmo_e_seconds = __timeout_extract_seconds(&end_timeout);
		const unsigned long tmo_s_seconds = __timeout_extract_seconds(&start_timeout);

		nr_timers_processed += process_seconds_timer_queue(tmqbase, tmo_s_seconds, tmo_e_seconds, start_timeout);
		tmqbase->tmqbase_64sec_queues.last_second_tick = __time_to_bin_seconds(now);

		/* Check whether the (binary) minute hand has moved since the last processing.
		 * If it hasn't then there is no point in proceeding further in checking for later timeout. */
		if ( tmqbase->tmqbase_64min_queues.last_minute_tick >= __time_to_bin_minutes(now) )
			break;

		const unsigned long tmo_e_minutes = __timeout_extract_minutes(&end_timeout);
		const unsigned long tmo_s_minutes = __timeout_extract_minutes(&start_timeout);

		nr_timers_processed += process_minutes_timer_queue(tmqbase, tmo_s_minutes, tmo_e_minutes, start_timeout);
		tmqbase->tmqbase_64min_queues.last_minute_tick = __time_to_bin_minutes(now);

		/* Check whether the (binary) hour hand has moved since the last processing.
		 * If it hasn't then there is no point in proceeding further in checking for later timeout. */
		if ( tmqbase->tmqbase_32hour_queues.last_hour_tick >= __time_to_bin_hours(now) )
			break;

		const unsigned long tmo_e_hours = __timeout_extract_hours(&end_timeout);
		const unsigned long tmo_s_hours = __timeout_extract_hours(&start_timeout);

		nr_timers_processed += process_hours_timer_queue(tmqbase, tmo_s_hours, tmo_e_hours, start_timeout);
		tmqbase->tmqbase_32hour_queues.last_hour_tick = __time_to_bin_hours(now);

		/* Check whether the (binary) day hand has moved since the last processing.
		 * If it hasn't then there is no point in proceeding further in checking for later timeout. */
		if ( tmqbase->tmqbase_day_queues.last_day_tick >= __time_to_bin_days(now) )
			break;

		const unsigned long tmo_e_days = __timeout_extract_days(&end_timeout);
		const unsigned long tmo_s_days = __timeout_extract_days(&start_timeout);

		nr_timers_processed += process_days_timer_queue(tmqbase, tmo_s_days, tmo_e_days, start_timeout);
		tmqbase->tmqbase_day_queues.last_day_tick = __time_to_bin_days(now);

		status = SUCCESS;

	} while ( 0 );

	__sys_restore_interrupts_saved_state(&saved_intr_state);

	/* ______________________________________________________________________________
	 * Postprocessing...
	 */

	timeout_t earliest_timeout = lookup_earliest_timer_expiration(tmqbase);
	atomic_write(&tmqbase->tmqbase_earliest_timeout.timeout, earliest_timeout.timeout);

	/* If any timer has been expired during the previous scanning above then it would have
	 * been pushed into the expired timers queue, in that case process the queue.
	 */
	process_expired_timers(tmqbase->tmqbase_expired_timers, timer_queue, now);

#ifdef DEBUG
	debug_printf_trace("Timers processing of timers queue ‘%s’ (%p) COMPLETED: Processed a total of %lu timers. The next earliest timeout is %s (binary " __TMXOUT_BINARY_FORMAT ").",
							 object_name(timer_queue), timer_queue, nr_timers_processed,
							 __timeout_format_to_string(tmqbase->tmqbase_earliest_timeout, timeout_string, sizeof(timeout_string)),
							 __timeout_extract_days(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_hours(&tmqbase->tmqbase_earliest_timeout), __timeout_extract_minutes(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_seconds(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_milliseconds(&tmqbase->tmqbase_earliest_timeout), __timeout_extract_microseconds(&tmqbase->tmqbase_earliest_timeout),
							 __timeout_extract_nanoseconds(&tmqbase->tmqbase_earliest_timeout));
#endif /* DEBUG */

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_timer_to_timerbase
 * Description   : Add a timer to a given timer queue base.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer   - The timer to be added.
 *               : @tmqbase - The timer queue base that the @timer should be added to.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful addition, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

static status_t
add_timer_to_timerbase (__timer_expiration_entry_t *const timer, __timer_queues_base_t *const tmqbase)
{
	debug_printf_function_trace("timer=%p,tmqbase=%p", timer, tmqbase);

	function_precondition ( tmqbase != NULL );
	function_precondition ( timer != NULL );

	__timer_expiration_entry_t* tmxe = NULL;
	__timers_expiration_queue_t* tmxq = NULL;

	timeout_t timer_timeout = timer->timer_expiration.tmoutx_expiration;

	/* ____________________________________________________________________________________________________________________
	 * Parse the timer and decompose it into its time hierarchical subcomponents (ns, us, ms, sec, min, hour, days):
	 */

	ON_FUNCTION_TRACE (char timeout_string[48]);
	ON_FUNCTION_TRACE (const char* pushed_timerq_name = NULL);

	do {

		if ( __timeout_mask_off_up_to_nanoseconds(&timer_timeout) == 0 ) {

			/* Place the timer at the nanosecond-resolution queue. */
			const unsigned long nanoseconds = __timeout_extract_nanoseconds(&timer_timeout);

			assert ( nanoseconds < array_capacity(tmqbase->tmqbase_1024nsec_queues.nanosecond_timers) );
			assert ( nanoseconds < bitmap_numofbits(&tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap) );

			tmxq = &tmqbase->tmqbase_1024nsec_queues.nanosecond_timers[nanoseconds];

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap, nanoseconds);

			tmxe->queue = __tmq_nanosecond_queue;
			tmxe->slot = nanoseconds;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap, nanoseconds) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_1024nsec_queues.nanosecond_timers[nanoseconds].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "nanoseconds");

		} else if ( __timeout_mask_off_up_to_microseconds(&timer_timeout) == 0 ) {

			/* Place the timer initially at the microsecond-resolution queue. */
			const unsigned long microseconds = __timeout_extract_microseconds(&timer_timeout);
			const unsigned long last_microsecond_tick =
					atomic_read(&tmqbase->tmqbase_1024usec_queues.last_microsecond_tick)
				& (array_capacity(tmqbase->tmqbase_1024usec_queues.microsecond_timers) - 1);

			if ( microseconds == last_microsecond_tick ) {
				__timeout_value(&timer_timeout) = __timeout_masking_whole_microsecond(&timer_timeout);
				assert ( __timeout_mask_off_up_to_nanoseconds(&timer_timeout) == 0 );
				continue;
			}

			assert ( microseconds < array_capacity(tmqbase->tmqbase_1024usec_queues.microsecond_timers) );
			assert ( microseconds < bitmap_numofbits(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap) );

			if ( likely ( microseconds > last_microsecond_tick ) )
				tmxq = &tmqbase->tmqbase_1024usec_queues.microsecond_timers[microseconds];
			else	/* microseconds < last_microsecond_tick: behind schedule -> to be processed immediately */
				tmxq = tmqbase->tmqbase_expired_timers;

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap, microseconds);

			tmxe->queue = __tmq_microsecond_queue;
			tmxe->slot = microseconds;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap, microseconds) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_1024usec_queues.microsecond_timers[microseconds].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "microseconds");

		} else if ( __timeout_mask_off_up_to_milliseconds(&timer_timeout) == 0 ) {

			/* Place the timer initially at the millisecond-resolution queue. */
			const unsigned long milliseconds = __timeout_extract_milliseconds(&timer_timeout);
			const unsigned long last_millisecond_tick =
					atomic_read(&tmqbase->tmqbase_1024msec_queues.last_millisecond_tick)
				& (array_capacity(tmqbase->tmqbase_1024msec_queues.millisecond_timers) - 1);

			if ( milliseconds == last_millisecond_tick ) {
				__timeout_value(&timer_timeout) = __timeout_masking_whole_millisecond(&timer_timeout);
				assert ( __timeout_mask_off_up_to_microseconds(&timer_timeout) == 0 );
				continue;
			}

			assert ( milliseconds < array_capacity(tmqbase->tmqbase_1024msec_queues.millisecond_timers) );
			assert ( milliseconds < bitmap_numofbits(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap) );

			if ( likely ( milliseconds > last_millisecond_tick ) )
				tmxq = &tmqbase->tmqbase_1024msec_queues.millisecond_timers[milliseconds];
			else	/* milliseconds < last_millisecond_tick: behind schedule -> to be processed immediately */
				tmxq = tmqbase->tmqbase_expired_timers;

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap, milliseconds);

			tmxe->queue = __tmq_millisecond_queue;
			tmxe->slot = milliseconds;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap, milliseconds) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_1024msec_queues.millisecond_timers[milliseconds].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "milliseconds");

		} else if ( __timeout_mask_off_up_to_seconds(&timer_timeout) == 0 ) {

			/* Place the timer initially at the second-resolution queue. */
			const unsigned long seconds = __timeout_extract_seconds(&timer_timeout);
			const unsigned long last_second_tick =
					atomic_read(&tmqbase->tmqbase_64sec_queues.last_second_tick)
				& (array_capacity(tmqbase->tmqbase_64sec_queues.second_timers) - 1);

			if ( seconds == last_second_tick ) {
				__timeout_value(&timer_timeout) = __timeout_masking_whole_second(&timer_timeout);
				assert ( __timeout_mask_off_up_to_milliseconds(&timer_timeout) == 0 );
				continue;
			}

			assert ( seconds < array_capacity(tmqbase->tmqbase_64sec_queues.second_timers) );
			assert ( seconds < bitmap_numofbits(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap) );

			if ( likely ( seconds > last_second_tick ) )
				tmxq = &tmqbase->tmqbase_64sec_queues.second_timers[seconds];
			else	/* seconds < last_second_tick: behind schedule -> to be processed immediately */
				tmxq = tmqbase->tmqbase_expired_timers;

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap, seconds);

			tmxe->queue = __tmq_second_queue;
			tmxe->slot = seconds;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap, seconds) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_64sec_queues.second_timers[seconds].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "seconds");

		} else if ( __timeout_mask_off_up_to_minutes(&timer_timeout) == 0 ) {

			/* Place the timer initially at the minute-resolution queue. */
			const unsigned long minutes = __timeout_extract_minutes(&timer_timeout);
			const unsigned long last_minute_tick =
				tmqbase->tmqbase_64min_queues.last_minute_tick & (array_capacity(tmqbase->tmqbase_64min_queues.minute_timers) - 1);

			if ( minutes == last_minute_tick ) {
				__timeout_value(&timer_timeout) = __timeout_masking_whole_minute(&timer_timeout);
				assert ( __timeout_mask_off_up_to_seconds(&timer_timeout) == 0 );
				continue;
			}

			assert ( minutes < array_capacity(tmqbase->tmqbase_64min_queues.minute_timers) );
			assert ( minutes < bitmap_numofbits(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap) );

			if ( likely ( minutes > last_minute_tick ) )
				tmxq = &tmqbase->tmqbase_64min_queues.minute_timers[minutes];
			else	/* minutes < last_minute_tick: behind schedule -> to be processed immediately */
				tmxq = tmqbase->tmqbase_expired_timers;

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap, minutes);

			tmxe->queue = __tmq_minute_queue;
			tmxe->slot = minutes;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap, minutes) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_64min_queues.minute_timers[minutes].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "minutes");

		} else if ( __timeout_mask_off_up_to_hours(&timer_timeout) == 0 ) {

			/* Place the timer initially at the hour-resolution queue. */
			const unsigned long hours = __timeout_extract_hours(&timer_timeout);
			const unsigned long last_hour_tick =
					atomic_read(&tmqbase->tmqbase_32hour_queues.last_hour_tick)
				& (array_capacity(tmqbase->tmqbase_32hour_queues.hour_timers) - 1);

			if ( hours == last_hour_tick ) {
				__timeout_value(&timer_timeout) = __timeout_masking_whole_hour(&timer_timeout);
				assert ( __timeout_mask_off_up_to_minutes(&timer_timeout) == 0 );
				continue;
			}

			assert ( hours < array_capacity(tmqbase->tmqbase_32hour_queues.hour_timers) );
			assert ( hours < bitmap_numofbits(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap) );

			if ( likely ( hours > last_hour_tick ) )
				tmxq = &tmqbase->tmqbase_32hour_queues.hour_timers[hours];
			else	/* hours < last_hour_tick: behind schedule -> to be processed immediately */
				tmxq = tmqbase->tmqbase_expired_timers;

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap, hours);

			tmxe->queue = __tmq_hour_queue;
			tmxe->slot = hours;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap, hours) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_32hour_queues.hour_timers[hours].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "hours");

		} else /* ( days > 0 ) */ {

			/* Place the timer initially at the day-resolution queue. */
			const unsigned int days = __timeout_extract_days(&timer->timer_expiration.tmoutx_expiration);
			const unsigned int last_day_tick =
					atomic_read(&tmqbase->tmqbase_day_queues.last_day_tick)
				& (array_capacity(tmqbase->tmqbase_day_queues.day_timers) - 1);

			if ( days == last_day_tick ) {
				__timeout_value(&timer_timeout) = __timeout_masking_whole_day(&timer_timeout);
				assert ( __timeout_mask_off_up_to_hours(&timer_timeout) == 0 );
				continue;
			}

			assert ( days > 0 );
			assert ( days < array_capacity(tmqbase->tmqbase_day_queues.day_timers) );
			assert ( days < bitmap_numofbits(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap) );

			if ( likely ( days > last_day_tick ) )
				tmxq = &tmqbase->tmqbase_day_queues.day_timers[days];
			else	/* days < last_day_tick: behind schedule -> to be processed immediately */
				tmxq = tmqbase->tmqbase_expired_timers;

			if ( likely ( (tmxe = __add_timer_entry(tmxq, timer, tmqbase)) != NULL ) )
				bitmap_atomic_set_bit(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap, days);

			tmxe->queue = __tmq_day_queue;
			tmxe->slot = days;

			function_postcondition ( bitmap_test_bit_set(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap, days) );
			function_postcondition ( !list_is_empty(&tmqbase->tmqbase_day_queues.day_timers[days].timers_list) );

			ON_FUNCTION_TRACE (pushed_timerq_name = "days");
		}

		break;

	} while (1);

	if ( unlikely ( tmxe == NULL ) )
		return __sys_Status_ERROR_General_Fault;

#ifdef DEBUG
	if ( tmxq != tmqbase->tmqbase_expired_timers ) {
		debug_printf_trace("The timer %p (%s, binary " __TMXOUT_BINARY_FORMAT ") was placed initially at the %s queue %p slot %u of timers queue ‘%s’ (%p).",
								 timer, __timeout_format_to_string(timer->timer_expiration.tmoutx_expiration, timeout_string, sizeof(timeout_string)),
								 __timeout_extract_days(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_hours(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_minutes(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_seconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_milliseconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_microseconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_nanoseconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 pushed_timerq_name, tmxq, tmxe->slot, object_name(tmqbase->tmqbase_timerqueue), tmqbase->tmqbase_timerqueue);
	} else {
		debug_printf_trace("The timer %p (%s, binary " __TMXOUT_BINARY_FORMAT ") is behing schedule -> moved to expirations queue %p of timers queue ‘%s’ (%p).",
								 timer, __timeout_format_to_string(timer->timer_expiration.tmoutx_expiration, timeout_string, sizeof(timeout_string)),
								 __timeout_extract_days(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_hours(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_minutes(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_seconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_milliseconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_microseconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 __timeout_extract_nanoseconds(&__timer_expiration_timeout(&timer->timer_expiration)),
								 tmxq, object_name(tmqbase->tmqbase_timerqueue), tmqbase->tmqbase_timerqueue);
	}
#endif /* DEBUG */

	/* ______________________________________________________________________________
	 * Postprocessing...
	 */

	assert ( tmxq != NULL );
	assert ( tmxe != NULL );

	assert ( __timer_expiration_timeout(&tmxe->timer_expiration).timeout != __TMXQ_CANCELED_TIMER );

	/* Update the earliest timeout indicator.
	 */
	timeout_t timerq_earliest_timeout = __TIMEOUT_INIT(~0ull); do {

		timerq_earliest_timeout = __TIMEOUT_INIT(atomic_read(&tmqbase->tmqbase_earliest_timeout.timeout));

		if ( timeout_is_before(&timer_timeout, &timerq_earliest_timeout) )
			atomic_compare_exchange(&tmqbase->tmqbase_earliest_timeout.timeout, timerq_earliest_timeout.timeout, timer_timeout.timeout);

		timerq_earliest_timeout = __TIMEOUT_INIT(atomic_read(&tmqbase->tmqbase_earliest_timeout.timeout));

	} while ( timeout_is_before(&timer_timeout, &timerq_earliest_timeout) );

	function_postcondition ( timer->tmoutx_tmqbase == tmqbase );
	function_postcondition ( timer->tmoutx_tmoutq == tmxq );

	return SUCCESS;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __add_timer_entry
 * Description   : Add a timer to the given @timer_queue.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : Q     - The timer queue to add the timer entry to.
 *               : timer - The timer to add to the timer queue @Q.
 * Return        : The timer expiration entry.
 *                 (In other words, the copy is by value and _not_ by reference.)
 *********************************************************************************************************/

static __timer_expiration_entry_t*
__add_timer_entry (__timers_expiration_queue_t *const xQ, __timer_expiration_entry_t *const timer, __timer_queues_base_t *const tmqbase)
{
	debug_printf_function_trace("xQ=%p,timer=%p,tmqbase=%p", xQ, timer, tmqbase);

	function_precondition ( xQ != NULL );
	function_precondition ( timer != NULL );
	function_precondition ( tmqbase != NULL );

	unsigned long saved_intr_state = 0;

	timer->tmoutx_tmqbase = tmqbase;
	timer->tmoutx_tmoutq = xQ;

	if ( atomic_read(&__sys_current_cpu->interrupt_in_progress) ) list_append(&xQ->timers_list, timer, list_entry);
	else __list_append_lock(&xQ->timers_list, timer, list_entry, __TMXQLOCK(xQ, saved_intr_state), __TMXQUNLOCK(xQ, saved_intr_state));

	return timer;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __Remove_timer_entry
 * Description   : Remove a timer from the given @timer_queue.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : xQ    - The timer queue to remove the timer entry from.
 *               : timer - The timer to remove.
 *********************************************************************************************************/

static __timer_expiration_entry_t*
__remove_timer_entry (__timer_expiration_entry_t *const timer)
{
	debug_printf_function_trace("timer=%p", timer);

	function_precondition ( timer != NULL );
	function_precondition ( timer->tmoutx_tmqbase != NULL );
	function_precondition ( timer->tmoutx_tmoutq != NULL );

	function_precondition ( 	timer->queue == __tmq_nanosecond_queue || timer->queue == __tmq_microsecond_queue || timer->queue == __tmq_millisecond_queue
									|| timer->queue == __tmq_second_queue || timer->queue == __tmq_minute_queue || timer->queue == __tmq_hour_queue || timer->queue == __tmq_day_queue );
	function_precondition ( 	(timer->queue == __tmq_nanosecond_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_1024nsec_queues.nanosecond_timers))
									|| (timer->queue == __tmq_microsecond_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_1024usec_queues.microsecond_timers))
									|| (timer->queue == __tmq_millisecond_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_1024msec_queues.millisecond_timers))
									|| (timer->queue == __tmq_second_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_64sec_queues.second_timers))
									|| (timer->queue == __tmq_minute_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_64min_queues.minute_timers))
									|| (timer->queue == __tmq_hour_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_32hour_queues.hour_timers))
									|| (timer->queue == __tmq_day_queue && timer->slot < array_capacity(timer->tmoutx_tmqbase->tmqbase_day_queues.day_timers)) );

	atomic_write(&__timer_expiration_timeout(&timer->timer_expiration).timeout, __TMXQ_CANCELED_TIMER);

	unsigned long saved_intr_state = 0;

	__timers_expiration_queue_t *const xQ = timer->tmoutx_tmoutq;
	__timer_queues_base_t *const tmoutx_tmqbase = timer->tmoutx_tmqbase;

	switch ( timer->queue ) {
	case __tmq_nanosecond_queue:	bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap, timer->slot); break;
	case __tmq_microsecond_queue:	bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap, timer->slot); break;
	case __tmq_millisecond_queue:	bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap, timer->slot); break;
	case __tmq_second_queue:		bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap, timer->slot); break;
	case __tmq_minute_queue:		bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap, timer->slot); break;
	case __tmq_hour_queue:			bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap, timer->slot); break;
	case __tmq_day_queue:			bitmap_atomic_clear_bit(&tmoutx_tmqbase->tmqbase_day_queues.scheduled_timers_bitmap, timer->slot); break;
	default:								return NULL;
	}

	if ( atomic_read(&__sys_current_cpu->interrupt_in_progress) ) list_remove(&xQ->timers_list, timer, list_entry);
	else __list_remove_lock(&xQ->timers_list, timer, list_entry, __TMXQLOCK(xQ, saved_intr_state), __TMXQUNLOCK(xQ, saved_intr_state));

	return timer;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : dequeue_timer_entry
 * Description   : Remove a timer from the head of the given @timer_queue.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : Q       - The timer queue from which to dequeue a timer.
 *                 out_tmx - A pointer to the timer expiration entry to receive a copy of the expired
 *                           timer entry that was just dequeued.
 * Return        : The timer expiration entry (please see ‘Notes’ below).
 * -------------------------------------------------------------------------------------------------------
 * Notes         : Due to the way the timer queue is designed (i.e. timers are embedded within the queue)
 *                 and the because the queue tries to recycle dequeued timers whenever a new timer is to
 *                 be added, there is a potential risk in using a timer expiration entry that has since
 *                 been recycled and so the timer expiration entry that is dequeued is also returned as
 *                 a copy of the original entry - @out_tmx. This expired timer copy is then queued to a
 *                 queue of expired timers.
 *********************************************************************************************************/

static __timer_expiration_entry_t *
dequeue_timer_entry (__timers_expiration_queue_t *const xQ, __timer_queues_base_t *const tmqbase)
{
	debug_printf_function_trace("xQ=%p,tmqbase=%p", xQ, tmqbase);

	function_precondition ( xQ != NULL );
	function_precondition ( tmqbase != NULL );
//	function_precondition ( atomic_read(&__sys_current_cpu->interrupt_in_progress) );

	if ( unlikely ( list_is_empty(&xQ->timers_list) ) )
		return NULL;	/* the queue @xQ is completely empty. */

	/* Dequeue the timer @timer_entry from the expiration queue @xQ. */
	__timer_expiration_entry_t *const timer_entry = list_first(&xQ->timers_list);
	list_remove(&xQ->timers_list, timer_entry, list_entry);

	return timer_entry;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __dequeue_timer_entry_lock
 * Description   : Remove a timer from the given @timer_queue exactly like ‘dequeue_timer_entry’ function
 *                 but locks the queue to protect against concurrent access by multiple kernel threads.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : xQ - The timer queue from which to dequeue a timer.
 * Return        : The timer expiration entry (please see ‘Notes’ of ‘dequeue_timer_entry’ above).
 * -------------------------------------------------------------------------------------------------------
 * Notes         : Not used in interrupt context, but only by kernel threads where a number of them can
 *                 request concurrently to pin timers.
 *********************************************************************************************************/

static __timer_expiration_entry_t *
__dequeue_timer_entry_lock (__timers_expiration_queue_t *const xQ)
{
	debug_printf_function_trace("xQ=%p", xQ);

	function_precondition ( xQ != NULL );
	function_precondition ( !atomic_read(&__sys_current_cpu->interrupt_in_progress) );

	__timer_expiration_entry_t* timer_entry = NULL;
	unsigned long saved_intr_state = 0;

	__tmxq_lock(xQ, saved_intr_state);

	if ( ! list_is_empty(&xQ->timers_list) ) {
		/* Dequeue the timer @te from the expiration queue @xQ. */
		timer_entry = list_first(&xQ->timers_list);
		list_remove(&xQ->timers_list, timer_entry, list_entry);
	}

	__tmxq_unlock(xQ, saved_intr_state);

	return timer_entry;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                 _         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Timer queue processing functions implementation ░░░▒▒▓█  |                          //
 //  V          (private)                                                V        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************************
 * Function Name : process_nanoseconds_timer_queue
 * Description   : Process the timers in a nanoseconds timer queue and schedule calls to their timeout callback functions.
 * -----------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the nanosecond-resolution queues will be processed.
 *                 start_at - The nanosecond at which to start look up for time expirations.
 *                 end_at   - The nanosecond at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Microsecond_Timer_Scheduled - No timer expired at this resolution.
 *************************************************************************************************************************************/

static unsigned long
process_nanoseconds_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_1024nsec_queues.nanosecond_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_1024nsec_queues.nanosecond_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;

	debug_printf_trace("Processing the nanoseconds timer expiration events in the timer queue %p... ", tmq_nanoseconds);

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long nanoseconds;

	__timer_expiration_entry_t* timer_entry = NULL;

	/* [ DDDD HH:MM:SS.mmmm_uuuu_{nnnn} ... DDDD HH:MM:SS.mmmm_uuuu_{nnnn} ]
	 *            @start_at <-----/                                    \-----> @end_at */
	for ( nanoseconds = bitmap_ffs_in_range(&tmq_nanoseconds->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && nanoseconds < bitmap_numofbits(&tmq_nanoseconds->scheduled_timers_bitmap);	/* any timers pending at [@at,@end_at]? */
			nanoseconds = bitmap_ffs_in_range(&tmq_nanoseconds->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u nanoseconds timer queue %p slot %u... ", nanoseconds + 1, tmq_nanoseconds, nanoseconds);

		assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );
		assert ( nanoseconds < bitmap_numofbits(&tmq_nanoseconds->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

		while ( (timer_entry = dequeue_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], tmqbase)) != NULL ) {

			debug_printf_trace_TIMEOUT(timer_entry, &tmq_nanoseconds->nanosecond_timers[nanoseconds], "nanoseconds");

			if ( __timeout_value(&timer_entry->timer_expiration.tmoutx_expiration) != __TMXQ_CANCELED_TIMER ) {
				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;
			}

		} /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap, nanoseconds) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_1024nsec_queues.nanosecond_timers[nanoseconds].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* ___________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************************
 * Function Name : process_microseconds_timer_queue
 * Description   : Process the timers in a microseconds timer queue and either schedule calls to their timeout callback functions
 *                 or cascade them to an nanoseconds queue for future processing by the ‘process_nanoseconds_timer_queue’ function.
 * -----------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the microsecond-resolution queues will be processed.
 *                 start_at - The microsecond at which to start look up for time expirations.
 *                 end_at   - The microsecond at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Microsecond_Timer_Scheduled - No timer expired at this resolution.
 *************************************************************************************************************************************/

static unsigned long
process_microseconds_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_1024usec_queues.microsecond_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_1024usec_queues.microsecond_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_1024usec_queues_t *const tmq_microseconds = &tmqbase->tmqbase_1024usec_queues;

	debug_printf_trace("Processing the microseconds timer expiration events in the timer queue %p... ", tmq_microseconds);

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long microseconds;

	__timer_expiration_entry_t* timer_entry = NULL;

	/* [ DDDD HH:MM:SS.mmmm_{uuuu}_nnnn ... DDDD HH:MM:SS.mmmm_{uuuu}_nnnn ]
	 *        @start_at <-----/                                   \-----> @end_at */

	for ( microseconds = bitmap_ffs_in_range(&tmq_microseconds->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && microseconds < bitmap_numofbits(&tmq_microseconds->scheduled_timers_bitmap);	/* any timers pending at [@at,@end_at]? */
			microseconds = bitmap_ffs_in_range(&tmq_microseconds->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u microseconds timer queue %p slot %u... ", microseconds + 1, tmq_microseconds, microseconds);

		assert ( microseconds < array_capacity(tmq_microseconds->microsecond_timers) );
		assert ( microseconds < bitmap_numofbits(&tmq_microseconds->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_microseconds->scheduled_timers_bitmap, microseconds);

		while ( (timer_entry = dequeue_timer_entry(&tmq_microseconds->microsecond_timers[microseconds], tmqbase)) != NULL ) {

			const timer_expiration_t *const timer = &timer_entry->timer_expiration;

			if ( __timeout_value(&timer->tmoutx_expiration) == __TMXQ_CANCELED_TIMER )
				continue;

			if ( timeout_is_after_or_equal(&now, &timer->tmoutx_expiration) ||			/* are we behind schedule? */
				  __timeout_masking_whole_microsecond(&timer->tmoutx_expiration) == 0 )	/* precisely on the microsecond (DDDD HH:MM:SS.mmmmm_uuuu_0000) ? */
			{
				debug_printf_trace_TIMEOUT(timer_entry, &tmq_microseconds->microsecond_timers[microseconds], "microseconds");

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				continue;
			}

			/* DDDD HH:MM:SS.mmmm_[uuuu]_nnnn */
			__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;
			const unsigned int nanoseconds = __timeout_extract_nanoseconds(&timer->tmoutx_expiration);
			assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );

			debug_printf_trace_CASCADE(timer_entry, microseconds, nanoseconds, &tmq_microseconds->microsecond_timers[microseconds],
												&tmq_nanoseconds->nanosecond_timers[nanoseconds], "microseconds", "nanoseconds");

			__add_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], timer_entry, tmqbase);
			bitmap_atomic_set_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

		} /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap, microseconds) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_1024usec_queues.microsecond_timers[microseconds].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* _____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function Name : process_milliseconds_timer_queue
 * Description   : Process the timers in a milliseconds timer queue and either schedule calls to their timeout callback functions
 *                 or cascade them to an microseconds queue for future processing by the ‘process_microseconds_timer_queue’ function.
 * -------------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the microsecond-resolution queues will be processed.
 *                 start_at - The microsecond at which to start look up for time expirations.
 *                 end_at   - The microsecond at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Millisecond_Timer_Scheduled - No timer expired at this resolution.
 ***************************************************************************************************************************************/

static unsigned long
process_milliseconds_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_1024msec_queues.millisecond_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_1024msec_queues.millisecond_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_1024msec_queues_t *const tmq_milliseconds = &tmqbase->tmqbase_1024msec_queues;

	debug_printf_trace("Processing the milliseconds timer expiration events in the timer queue %p... ", tmq_milliseconds);

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long milliseconds;

	__timer_expiration_entry_t* timer_entry = NULL;

	/* [ DDDD HH:MM:SS.{mmmm}_uuuu_nnnn ... DDDD HH:MM:SS.{mmmm}_uuuu_nnnn ] */
	/*    @start_at <-----/                                  \-----> @end_at */
	for ( milliseconds = bitmap_ffs_in_range(&tmq_milliseconds->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && milliseconds < bitmap_numofbits(&tmq_milliseconds->scheduled_timers_bitmap); /* any timers pending at [@at,@end_at]? */
			milliseconds = bitmap_ffs_in_range(&tmq_milliseconds->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u milliseconds timer queue %p slot %u... ", milliseconds + 1,  tmq_milliseconds, milliseconds);

		assert ( milliseconds < array_capacity(tmq_milliseconds->millisecond_timers) );
		assert ( milliseconds < bitmap_numofbits(&tmq_milliseconds->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_milliseconds->scheduled_timers_bitmap, milliseconds);

		while ( (timer_entry = dequeue_timer_entry(&tmq_milliseconds->millisecond_timers[milliseconds], tmqbase)) != NULL ) {

			const timer_expiration_t *const timer = &timer_entry->timer_expiration;
			ON_DEBUG (const timeout_value_t timeout = __timeout_masking_whole_millisecond(&timer->tmoutx_expiration));

			if ( __timeout_value(&timer->tmoutx_expiration) == __TMXQ_CANCELED_TIMER )
				continue;

			if ( timeout_is_after_or_equal(&now, &timer->tmoutx_expiration) ) {	/* are we behind schedule? */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_milliseconds->millisecond_timers[milliseconds], "milliseconds");

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				continue;
			}

			switch ( flsll(__timeout_masking_whole_millisecond(&timer->tmoutx_expiration)) ) {

			case __timeout_switch_case_NANOSECONDS: { /* DDDD HH:MM:SS.[mmmm]_0000_nnnn */

				assert ( (timeout & __timeout_microseconds_mask) == 0 );

				__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;
				const unsigned int nanoseconds = __timeout_extract_nanoseconds(&timer->tmoutx_expiration);
				assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, milliseconds, nanoseconds, &tmq_milliseconds->millisecond_timers[milliseconds],
													&tmq_nanoseconds->nanosecond_timers[nanoseconds], "milliseconds", "nanoseconds");

				__add_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

				break;
			}

			case __timeout_switch_case_MICROSECONDS: { /* DDDD HH:MM:SS.[mmmm]_uuuu_nnnn */

				__timer_queue_1024usec_queues_t *const tmq_microseconds = &tmqbase->tmqbase_1024usec_queues;
				const unsigned int microseconds = __timeout_extract_microseconds(&timer->tmoutx_expiration);

				assert ( microseconds < array_capacity(tmq_microseconds->microsecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, milliseconds, microseconds, &tmq_milliseconds->millisecond_timers[milliseconds],
													&tmq_microseconds->microsecond_timers[microseconds], "milliseconds", "microseconds");

				__add_timer_entry(&tmq_microseconds->microsecond_timers[microseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_microseconds->scheduled_timers_bitmap, microseconds);

				break;
			}

			default: { /* precisely on the millisecond (DDDD HH:MM:SS.mmmmm_0000_0000) */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_milliseconds->millisecond_timers[milliseconds], "milliseconds");

				assert ( __timeout_masking_whole_millisecond(&timer->tmoutx_expiration) == 0 );

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				break;
			}

		} /* switch */ } /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap, milliseconds) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_1024msec_queues.millisecond_timers[milliseconds].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function Name : process_seconds_timer_queue
 * Description   : Process the timers in a seconds timer queue and either schedule calls to their timeout callback functions
 *                 or cascade them to an milliseconds queue for future processing by the ‘process_milliseconds_timer_queue’ function.
 * -------------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the second-resolution queues will be processed.
 *                 start_at - The second at which to start look up for time expirations.
 *                 end_at   - The second at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Second_Timer_Scheduled - No timer expired at this resolution.
 ***************************************************************************************************************************************/

static unsigned long
process_seconds_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_64sec_queues.second_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_64sec_queues.second_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_64sec_queues_t *const tmq_seconds = &tmqbase->tmqbase_64sec_queues;

	debug_printf_trace("Processing the seconds timer expiration events in the timer queue %p... ", tmq_seconds);

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long seconds;

	__timer_expiration_entry_t* timer_entry = NULL;

	/* [ DDDD HH:MM:{SS}.mmmm_uuuu_nnnn ... DDDD HH:MM:{SS}.mmmm_uuuu_nnnn ] */
	/*                \---> @start_at                    \-----> @end_at */
	for ( seconds = bitmap_ffs_in_range(&tmq_seconds->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && seconds < bitmap_numofbits(&tmq_seconds->scheduled_timers_bitmap);	/* any timers pending at [@at,@end_at]? */
			seconds = bitmap_ffs_in_range(&tmq_seconds->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u seconds timer queue %p slot %u... ", seconds + 1, tmq_seconds, seconds);

		assert ( seconds < array_capacity(tmq_seconds->second_timers) );
		assert ( seconds < bitmap_numofbits(&tmq_seconds->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_seconds->scheduled_timers_bitmap, seconds);

		while ( (timer_entry = dequeue_timer_entry(&tmq_seconds->second_timers[seconds], tmqbase)) != NULL ) {

			const timer_expiration_t *const timer = &timer_entry->timer_expiration;
			ON_DEBUG (const timeout_value_t timeout = __timeout_masking_whole_second(&timer->tmoutx_expiration));

			if ( __timeout_value(&timer->tmoutx_expiration) == __TMXQ_CANCELED_TIMER )
				continue;

			if ( timeout_is_after_or_equal(&now, &timer->tmoutx_expiration) ) {	/* are we behind schedule? */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_seconds->second_timers[seconds], "seconds");

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				continue;
			}

			switch ( flsll(__timeout_masking_whole_second(&timer->tmoutx_expiration)) ) {

			case __timeout_switch_case_NANOSECONDS: { /* DDDD HH:MM:[SS].0000_0000_nnnn */

				assert ( (timeout & (__timeout_microseconds_mask | __timeout_milliseconds_mask)) == 0 );

				__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;
				const unsigned int nanoseconds = __timeout_extract_nanoseconds(&timer->tmoutx_expiration);
				assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, seconds, nanoseconds, &tmq_seconds->second_timers[seconds],
													&tmq_nanoseconds->nanosecond_timers[nanoseconds], "seconds", "nanoseconds");

				__add_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

				break;
			}

			case __timeout_switch_case_MICROSECONDS: { /* DDDD HH:MM:[SS].0000_uuuu_nnnn */

				assert ( (timeout & __timeout_milliseconds_mask) == 0 );

				__timer_queue_1024usec_queues_t *const tmq_microseconds = &tmqbase->tmqbase_1024usec_queues;
				const unsigned int microseconds = __timeout_extract_microseconds(&timer->tmoutx_expiration);
				assert ( microseconds < array_capacity(tmq_microseconds->microsecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, seconds, microseconds, &tmq_seconds->second_timers[seconds],
													&tmq_microseconds->microsecond_timers[microseconds], "seconds", "microseconds");

				__add_timer_entry(&tmq_microseconds->microsecond_timers[microseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_microseconds->scheduled_timers_bitmap, microseconds);

				break;
			}

			case __timeout_switch_case_MILLISECONDS: { /* DDDD HH:MM:[SS].mmmm_uuuu_nnnn */

				__timer_queue_1024msec_queues_t *const tmq_milliseconds = &tmqbase->tmqbase_1024msec_queues;
				const unsigned int milliseconds = __timeout_extract_milliseconds(&timer->tmoutx_expiration);
				assert ( milliseconds < array_capacity(tmq_milliseconds->millisecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, seconds, milliseconds, &tmq_seconds->second_timers[seconds],
													&tmq_milliseconds->millisecond_timers[milliseconds], "seconds", "milliseconds");

				__add_timer_entry(&tmq_milliseconds->millisecond_timers[milliseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_milliseconds->scheduled_timers_bitmap, milliseconds);

				break;
			}

			default: { /* precisely on the second (DDDD HH:MM:SS.0000_0000_0000) */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_seconds->second_timers[seconds], "seconds");

				assert ( __timeout_masking_whole_second(&timer->tmoutx_expiration) == 0 );

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				break;
			}

		} /* switch */ } /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap, seconds) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_64sec_queues.second_timers[seconds].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************************
 * Function Name : process_minutes_timer_queue
 * Description   : Process the timers in a minutes timer queue and either schedule calls to their timeout callback functions
 *                 or cascade them to an seconds queue for future processing by the ‘process_seconds_timer_queue’ function.
 * ---------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the minute-resolution queues will be processed.
 *                 start_at - The minute at which to start look up for time expirations.
 *                 end_at   - The minute at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Minute_Timer_Scheduled - No timer expired at this resolution.
 *****************************************************************************************************************************/

static unsigned long
process_minutes_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_64min_queues.minute_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_64min_queues.minute_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_64min_queues_t *const tmq_minutes = &tmqbase->tmqbase_64min_queues;

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long minutes;

	__timer_expiration_entry_t* timer_entry = NULL;

	debug_printf_trace("Processing the minutes timer expiration events in the timer queue %p... ", tmq_minutes);

	/* [ DDDD HH:{MM}:SS.mmmm_uuuu_nnnn ... DDDD HH:{MM}:SS.mmmm_uuuu_nnnn ] */
	/*             \---> @start_at                    \-----> @end_at */
	for ( minutes = bitmap_ffs_in_range(&tmq_minutes->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && minutes < bitmap_numofbits(&tmq_minutes->scheduled_timers_bitmap);	/* any timers pending in [@at,@end_at]? */
			minutes = bitmap_ffs_in_range(&tmq_minutes->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u minutes timer queue %p slot %u... ", minutes + 1, tmq_minutes, minutes);

		assert ( minutes < array_capacity(tmq_minutes->minute_timers) );
		assert ( minutes < bitmap_numofbits(&tmq_minutes->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_minutes->scheduled_timers_bitmap, minutes);

		while ( (timer_entry = dequeue_timer_entry(&tmq_minutes->minute_timers[minutes], tmqbase)) != NULL ) {

			const timer_expiration_t *const timer = &timer_entry->timer_expiration;
			ON_DEBUG (const timeout_value_t timeout = __timeout_masking_whole_minute(&timer->tmoutx_expiration));

			if ( __timeout_value(&timer->tmoutx_expiration) == __TMXQ_CANCELED_TIMER )
				continue;

			if ( timeout_is_after_or_equal(&now, &timer->tmoutx_expiration) ) {	/* are we behind schedule? */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_minutes->minute_timers[minutes], "minutes");

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				continue;
			}

			switch ( flsll(__timeout_masking_whole_minute(&timer->tmoutx_expiration)) ) {

			case __timeout_switch_case_NANOSECONDS: { /* DDDD HH:[MM]:00.0000_0000_nnnn */

				assert ( (timeout & (__timeout_microseconds_mask | __timeout_milliseconds_mask | __timeout_seconds_mask)) == 0 );

				__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;
				const unsigned int nanoseconds = __timeout_extract_nanoseconds(&timer->tmoutx_expiration);
				assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, minutes, nanoseconds, &tmq_minutes->minute_timers[minutes],
													&tmq_nanoseconds->nanosecond_timers[nanoseconds], "minutes", "nanoseconds");

				__add_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

				break;
			}

			case __timeout_switch_case_MICROSECONDS: { /* DDDD HH:[MM]:00.0000_uuuu_nnnn */

				assert ( (timeout & (__timeout_milliseconds_mask | __timeout_seconds_mask)) == 0 );

				__timer_queue_1024usec_queues_t *const tmq_microseconds = &tmqbase->tmqbase_1024usec_queues;
				const unsigned int microseconds = __timeout_extract_microseconds(&timer->tmoutx_expiration);
				assert ( microseconds < array_capacity(tmq_microseconds->microsecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, minutes, microseconds, &tmq_minutes->minute_timers[minutes],
													&tmq_microseconds->microsecond_timers[microseconds], "minutes", "microseconds");

				__add_timer_entry(&tmq_microseconds->microsecond_timers[microseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_microseconds->scheduled_timers_bitmap, microseconds);

				break;
			}

			case __timeout_switch_case_MILLISECONDS: { /* DDDD HH:[MM]:00.mmmm_uuuu_nnnn */

				assert ( (timeout & __timeout_seconds_mask) == 0 );

				__timer_queue_1024msec_queues_t *const tmq_milliseconds = &tmqbase->tmqbase_1024msec_queues;
				const unsigned int milliseconds = __timeout_extract_milliseconds(&timer->tmoutx_expiration);
				assert ( milliseconds < array_capacity(tmq_milliseconds->millisecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, minutes, milliseconds, &tmq_minutes->minute_timers[minutes],
													&tmq_milliseconds->millisecond_timers[milliseconds], "minutes", "milliseconds");

				__add_timer_entry(&tmq_milliseconds->millisecond_timers[milliseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_milliseconds->scheduled_timers_bitmap, milliseconds);

				break;
			}

			case __timeout_switch_case_SECONDS: { /* DDDD HH:[MM]:SS.mmmmm_uuuu_nnnn */

				__timer_queue_64sec_queues_t *const tmq_seconds = &tmqbase->tmqbase_64sec_queues;
				const unsigned int seconds = __timeout_extract_seconds(&timer->tmoutx_expiration);
				assert ( seconds < array_capacity(tmq_seconds->second_timers) );

				debug_printf_trace_CASCADE(timer_entry, minutes, seconds, &tmq_minutes->minute_timers[minutes],
													&tmq_seconds->second_timers[seconds], "minutes", "seconds");

				__add_timer_entry(&tmq_seconds->second_timers[seconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_seconds->scheduled_timers_bitmap, seconds);

				break;
			}

			default: { /* precisely on the minute (DDDD HH:MM:00.0000_0000_0000) */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_minutes->minute_timers[minutes], "minutes");

				assert ( __timeout_masking_whole_minute(&timer->tmoutx_expiration) == 0 );

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				break;
			}

		} /* switch */ } /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap, minutes) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_64min_queues.minute_timers[minutes].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************************
 * Function Name : process_hours_timer_queue
 * Description   : Process the timers in an hours timer queue and either schedule calls to their timeout callback functions
 *                 or cascade them to an minutes queue for future processing by the ‘process_minutes_timer_queue’ function.
 * ---------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the hour-resolution queues will be processed.
 *                 start_at - The hour at which to start look up for time expirations.
 *                 end_at   - The hour at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Hour_Timer_Scheduled - No timer expired at this resolution.
 *****************************************************************************************************************************/

static unsigned long
process_hours_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_32hour_queues.hour_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_32hour_queues.hour_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_32hour_queues_t *const tmq_hours = &tmqbase->tmqbase_32hour_queues;

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long hours;

	__timer_expiration_entry_t* timer_entry = NULL;

	debug_printf_trace("Processing the hours timer expiration events in the timer queue %p... ", tmq_hours);

	/* [ DDDD {HH}:MM:SS.mmmm_uuuu_nnnn ... DDDD {HH}:MM:SS.mmmm_uuuu_nnnn ] */
	/*          \---> @start_at                    \-----> @end_at */
	for ( hours = bitmap_ffs_in_range(&tmq_hours->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && hours < bitmap_numofbits(&tmq_hours->scheduled_timers_bitmap);	/* any timers pending in [@at,@end_at]? */
			hours = bitmap_ffs_in_range(&tmq_hours->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u hours timer queue %p slot %u... ", hours + 1, tmq_hours, hours);

		assert ( hours < array_capacity(tmq_hours->hour_timers) );
		assert ( hours < bitmap_numofbits(&tmq_hours->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_hours->scheduled_timers_bitmap, hours);

		while ( (timer_entry = dequeue_timer_entry(&tmq_hours->hour_timers[hours], tmqbase)) != NULL ) {

			const timer_expiration_t *const timer = &timer_entry->timer_expiration;
			ON_DEBUG (const timeout_value_t timeout = __timeout_masking_whole_hour(&timer->tmoutx_expiration));

			if ( __timeout_value(&timer->tmoutx_expiration) == __TMXQ_CANCELED_TIMER )
				continue;

			if ( timeout_is_after_or_equal(&now, &timer->tmoutx_expiration) ) {	/* are we behind schedule? */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_hours->hour_timers[hours], "hours");

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				continue;
			}

			switch ( flsll(__timeout_masking_whole_hour(&timer->tmoutx_expiration)) ) {

			case __timeout_switch_case_NANOSECONDS: { /* DDDD [HH]:00:00.0000_0000_nnnn */

				assert ( (timeout & (__timeout_microseconds_mask | __timeout_milliseconds_mask | __timeout_seconds_mask
										| __timeout_minutes_mask)) == 0 );

				__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;
				const unsigned int nanoseconds = __timeout_extract_nanoseconds(&timer->tmoutx_expiration);
				assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, hours, nanoseconds, &tmq_hours->hour_timers[hours],
													&tmq_nanoseconds->nanosecond_timers[nanoseconds], "hours", "nanoseconds");

				__add_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

				break;
			}

			case __timeout_switch_case_MICROSECONDS: { /* DDDD [HH]:00:00.0000_uuuu_nnnn */

				assert ( (timeout & (__timeout_milliseconds_mask | __timeout_seconds_mask | __timeout_minutes_mask)) == 0 );

				__timer_queue_1024usec_queues_t *const tmq_microseconds = &tmqbase->tmqbase_1024usec_queues;
				const unsigned int microseconds = __timeout_extract_microseconds(&timer->tmoutx_expiration);
				assert ( microseconds < array_capacity(tmq_microseconds->microsecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, hours, microseconds, &tmq_hours->hour_timers[hours],
													&tmq_microseconds->microsecond_timers[microseconds], "hours", "microseconds");

				__add_timer_entry(&tmq_microseconds->microsecond_timers[microseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_microseconds->scheduled_timers_bitmap, microseconds);

				break;
			}

			case __timeout_switch_case_MILLISECONDS: { /* DDDD [HH]:00:00.mmmm_uuuu_nnnn */

				assert ( (timeout & (__timeout_seconds_mask | __timeout_minutes_mask)) == 0 );

				__timer_queue_1024msec_queues_t *const tmq_milliseconds = &tmqbase->tmqbase_1024msec_queues;
				const unsigned int milliseconds = __timeout_extract_milliseconds(&timer->tmoutx_expiration);
				assert ( milliseconds < array_capacity(tmq_milliseconds->millisecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, hours, milliseconds, &tmq_hours->hour_timers[hours],
													&tmq_milliseconds->millisecond_timers[milliseconds], "hours", "milliseconds");

				__add_timer_entry(&tmq_milliseconds->millisecond_timers[milliseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_milliseconds->scheduled_timers_bitmap, milliseconds);

				break;
			}

			case __timeout_switch_case_SECONDS: { /* DDDD [HH]:00:SS.mmmmm_uuuu_nnnn */

				assert ( (timeout & __timeout_minutes_mask) == 0 );

				__timer_queue_64sec_queues_t *const tmq_seconds = &tmqbase->tmqbase_64sec_queues;
				const unsigned int seconds = __timeout_extract_seconds(&timer->tmoutx_expiration);
				assert ( seconds < array_capacity(tmq_seconds->second_timers) );

				debug_printf_trace_CASCADE(timer_entry, hours, seconds, &tmq_hours->hour_timers[hours],
													&tmq_seconds->second_timers[seconds], "hours", "seconds");

				__add_timer_entry(&tmq_seconds->second_timers[seconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_seconds->scheduled_timers_bitmap, seconds);

				break;
			}

			case __timeout_switch_case_MINUTES: { /* DDDD [HH]:MM:SS.mmmmm_uuuu_nnnn */

				__timer_queue_64min_queues_t *const tmq_minutes = &tmqbase->tmqbase_64min_queues;
				const unsigned int minutes = __timeout_extract_minutes(&timer->tmoutx_expiration);
				assert ( minutes < array_capacity(tmq_minutes->minute_timers) );

				debug_printf_trace_CASCADE(timer_entry, hours, minutes, &tmq_hours->hour_timers[hours],
													&tmq_minutes->minute_timers[minutes], "hours", "minutes");

				__add_timer_entry(&tmq_minutes->minute_timers[minutes], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_minutes->scheduled_timers_bitmap, minutes);

				break;
			}

			default: { /* precisely on the hour (DDDD HH:00:00.0000_0000_0000) */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_hours->hour_timers[hours], "hours");

				assert ( __timeout_masking_whole_hour(&timer->tmoutx_expiration) == 0 );

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				break;
			}

		} /* switch */ } /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap, hours) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_32hour_queues.hour_timers[hours].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* __________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************************
 * Function Name : process_days_timer_queue
 * Description   : Process the timers in days timer queue and either schedule calls to their timeout call functions
 *                 or cascade them to an hours queue for future processing by the ‘process_hours_timer_queue’ function.
 * --------------------------------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase  - The timer queues of which the day-resolution queues will be processed.
 *                 start_at - The day at which to start look up for time expirations.
 *                 end_at   - The day at which to stop look up for time expirations.
 * Return        : Status : SUCCESS - At least one timer expiration was handled,
 *                          Timer_Queue_Status_SUCCESS_No_Day_Timer_Scheduled - No timer expired at this resolution.
 ****************************************************************************************************************************/

static unsigned long
process_days_timer_queue (__timer_queues_base_t *const tmqbase, const unsigned int start_at, const unsigned int end_at, const timeout_t now)
{
	debug_printf_function_trace("tmqbase=%p,start_at=%u,end_at=%u,now=%'llu", tmqbase, start_at, end_at, now);

	function_precondition ( tmqbase != NULL );
	function_precondition ( start_at < array_capacity(tmqbase->tmqbase_day_queues.day_timers) );
	function_precondition ( end_at < array_capacity(tmqbase->tmqbase_day_queues.day_timers) );
	function_precondition ( end_at >= start_at );

	__timer_queue_days_queues_t *const tmq_days = &tmqbase->tmqbase_day_queues;

	unsigned int at = start_at;
	unsigned long nr_processed_timers = 0;
	unsigned long days;

	__timer_expiration_entry_t* timer_entry = NULL;

	debug_printf_trace("Processing the days timer expiration events in the timer queue %p... ", tmq_days);

	/* [ {DDDD} HH:MM:SS.mmmm_uuuu_nnnn ... {DDDD} HH:MM:SS.mmmm_uuuu_nnnn ] */
	/*      \---> @start_at                    \-----> @end_at */
	for ( days = bitmap_ffs_in_range(&tmq_days->scheduled_timers_bitmap, at, end_at);
			at++ <= end_at && days < bitmap_numofbits(&tmq_days->scheduled_timers_bitmap);	/* any timers pending in [@at,@end_at]? */
			days = bitmap_ffs_in_range(&tmq_days->scheduled_timers_bitmap, at, end_at) )
	{
		debugv_printf_trace("Processing timer expiration events in the %u days timer queue %p slot %u... ", days + 1, tmq_days, days);

		assert ( days < array_capacity(tmq_days->day_timers) );
		assert ( days < bitmap_numofbits(&tmq_days->scheduled_timers_bitmap) );

		bitmap_atomic_clear_bit(&tmq_days->scheduled_timers_bitmap, days);

		while ( (timer_entry = dequeue_timer_entry(&tmq_days->day_timers[days], tmqbase)) != NULL ) {

			const timer_expiration_t *const timer = &timer_entry->timer_expiration;
			ON_DEBUG (const timeout_value_t timeout = __timeout_masking_whole_day(&timer->tmoutx_expiration));

			if ( __timeout_value(&timer->tmoutx_expiration) == __TMXQ_CANCELED_TIMER )
				continue;

			if ( timeout_is_after_or_equal(&now, &timer->tmoutx_expiration) ) {	/* are we behind schedule? */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_days->day_timers[days], "days");

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				continue;
			}

			switch ( flsll(__timeout_masking_whole_day(&timer->tmoutx_expiration)) ) {

			case __timeout_switch_case_NANOSECONDS: { /* [DDDD] 00:00:00.0000_0000_nnnn */

				assert ( (timeout & (__timeout_microseconds_mask | __timeout_milliseconds_mask | __timeout_seconds_mask
										| __timeout_minutes_mask | __timeout_hours_mask)) == 0 );

				__timer_queue_1024nsec_queues_t *const tmq_nanoseconds = &tmqbase->tmqbase_1024nsec_queues;
				const unsigned int nanoseconds = __timeout_extract_nanoseconds(&timer->tmoutx_expiration);
				assert ( nanoseconds < array_capacity(tmq_nanoseconds->nanosecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, days, nanoseconds, &tmq_days->day_timers[days],
													&tmq_nanoseconds->nanosecond_timers[nanoseconds], "days", "nanoseconds");

				__add_timer_entry(&tmq_nanoseconds->nanosecond_timers[nanoseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_nanoseconds->scheduled_timers_bitmap, nanoseconds);

				break;
			}

			case __timeout_switch_case_MICROSECONDS: { /* [DDDD] 00:00:00.0000_uuuu_nnnn */

				assert ( (timeout & (__timeout_milliseconds_mask | __timeout_seconds_mask | __timeout_minutes_mask
										| __timeout_hours_mask)) == 0 );

				__timer_queue_1024usec_queues_t *const tmq_microseconds = &tmqbase->tmqbase_1024usec_queues;
				const unsigned int microseconds = __timeout_extract_microseconds(&timer->tmoutx_expiration);
				assert ( microseconds < array_capacity(tmq_microseconds->microsecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, days, microseconds, &tmq_days->day_timers[days],
													&tmq_microseconds->microsecond_timers[microseconds], "days", "microseconds");

				__add_timer_entry(&tmq_microseconds->microsecond_timers[microseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_microseconds->scheduled_timers_bitmap, microseconds);

				break;
			}

			case __timeout_switch_case_MILLISECONDS: { /* [DDDD] 00:00:00.mmmm_uuuu_nnnn */

				assert ( (timeout & (__timeout_seconds_mask | __timeout_minutes_mask | __timeout_hours_mask)) == 0 );

				__timer_queue_1024msec_queues_t *const tmq_milliseconds = &tmqbase->tmqbase_1024msec_queues;
				const unsigned int milliseconds = __timeout_extract_milliseconds(&timer->tmoutx_expiration);
				assert ( milliseconds < array_capacity(tmq_milliseconds->millisecond_timers) );

				debug_printf_trace_CASCADE(timer_entry, days, milliseconds, &tmq_days->day_timers[days],
													&tmq_milliseconds->millisecond_timers[milliseconds], "days", "milliseconds");

				__add_timer_entry(&tmq_milliseconds->millisecond_timers[milliseconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_milliseconds->scheduled_timers_bitmap, milliseconds);

				break;
			}

			case __timeout_switch_case_SECONDS: { /* [DDDD] 00:00:SS.mmmmm_uuuu_nnnn */

				assert ( (timeout & (__timeout_minutes_mask | __timeout_hours_mask)) == 0 );

				__timer_queue_64sec_queues_t *const tmq_seconds = &tmqbase->tmqbase_64sec_queues;
				const unsigned int seconds = __timeout_extract_seconds(&timer->tmoutx_expiration);
				assert ( seconds < array_capacity(tmq_seconds->second_timers) );

				debug_printf_trace_CASCADE(timer_entry, days, seconds, &tmq_days->day_timers[days],
													&tmq_seconds->second_timers[seconds], "days", "seconds");

				__add_timer_entry(&tmq_seconds->second_timers[seconds], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_seconds->scheduled_timers_bitmap, seconds);

				break;
			}

			case __timeout_switch_case_MINUTES: { /* [DDDD] 00:MM:SS.mmmm_uuuu_nnnn */

				assert ( (timeout & __timeout_hours_mask) == 0 );

				__timer_queue_64min_queues_t *const tmq_minutes = &tmqbase->tmqbase_64min_queues;
				const unsigned int minutes = __timeout_extract_minutes(&timer->tmoutx_expiration);
				assert ( minutes < array_capacity(tmq_minutes->minute_timers) );

				debug_printf_trace_CASCADE(timer_entry, days, minutes,
													&tmq_days->day_timers[days], &tmq_minutes->minute_timers[minutes], "days", "minutes");

				__add_timer_entry(&tmq_minutes->minute_timers[minutes], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_minutes->scheduled_timers_bitmap, minutes);

				break;
			}

			case __timeout_switch_case_HOURS: { /* [DDDD] HH:MM:SS.mmmm_uuuu_nnnn */

				__timer_queue_32hour_queues_t *const tmq_hours = &tmqbase->tmqbase_32hour_queues;
				const unsigned int hours = __timeout_extract_hours(&timer->tmoutx_expiration);
				assert ( hours < array_capacity(tmq_hours->hour_timers) );

				debug_printf_trace_CASCADE(timer_entry, days, hours,
													&tmq_days->day_timers[days], &tmq_hours->hour_timers[hours], "days", "hours");

				__add_timer_entry(&tmq_hours->hour_timers[hours], timer_entry, tmqbase);
				bitmap_atomic_set_bit(&tmq_hours->scheduled_timers_bitmap, hours);

				break;
			}

			default:	{ /* precisely on the day (DDDD 00:00:00.0000_0000_0000) */

				debug_printf_trace_TIMEOUT(timer_entry, &tmq_days->day_timers[days], "days");

				assert ( __timeout_masking_whole_day(&timer->tmoutx_expiration) == 0 );

				/* Add this timer to the list of expired timers to be processed as soon as possible. */
				__add_timer_entry(tmqbase->tmqbase_expired_timers, timer_entry, tmqbase);
				nr_processed_timers++;

				break;
			}

		} /* switch */ } /* while */

		function_postcondition ( bitmap_test_bit_cleared(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap, days) );
		function_postcondition ( list_is_empty(&tmqbase->tmqbase_day_queues.day_timers[days].timers_list) );

	} /* for */

	return nr_processed_timers;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : process_expired_timers
 * Description   : Process the expired timers collected earlier by the timeouts processor functions
 *                 ‘process_XXXX_timer_queue’ below by scheduling and calling the timeout callbacks.
 * Parameters    : queue - The timeouts queue.
 *******************************************************************************************************/

static void
process_expired_timers (__timers_expiration_queue_t *const tmoutx_queue, timer_queue_t *const timer_queue, const time_t now)
{
	debug_printf_function_trace("tmoutx_queue=%p,timer_queue=%p,now=%'llu", tmoutx_queue, timer_queue, now);

	function_precondition ( tmoutx_queue != NULL );
	function_precondition ( timer_queue != NULL );

	if ( unlikely ( list_is_empty(&tmoutx_queue->timers_list) ) )
		return;

	/* _________________________________________________________________________________
	 * Scan the expired timers queue and execute their associated timer handlers.
	 */

	__timer_expiration_entry_t* timer_entry = NULL, * timer_save = NULL;

	/* ______________________________________________________________________________________________________________
	 * Empty all expired timers queue (dequeue all of them) except of the periodic ones.
	 * Enqueue all periodic timers back into the timers queue of @timer_queue.
	 */
	__timer_expiration_list_for_each_safe (tmoutx_queue, timer_entry, timer_save) {

		list_remove(&tmoutx_queue->timers_list, timer_entry, list_entry);

#ifdef DEBUG
		ON_FUNCTION_TRACE (char timeout_string[48]);
		debugv_printf_trace("Timer %p (%s) has timed out -> Moving the timer to the expired timers list of timerqueue ‘%s’ (%p).",
								  timer_entry, __timeout_format_to_string(timer_entry->timer_expiration.tmoutx_expiration, timeout_string, sizeof(timeout_string)),
								  object_name(timer_queue), timer_queue);
#endif /* DEBUG */

		if ( timer_entry->timer_expiration.tmoutx_attributes.interval_usec > 0 ) {

			/* Requeue the timer if it is desginated as a periodic interval timer (automatically rearming timer)...
			 */

			assert ( __timer_expiration_timeout(&timer_entry->timer_expiration).timeout != __TMXQ_CANCELED_TIMER );

			const unsigned long long interval = Timeout_Microseconds_to_Nanoseconds(timer_entry->timer_expiration.tmoutx_attributes.interval_usec);
			timer_entry->timer_expiration.tmoutx_expiration = timeout_add_timeouts(&__TIMEOUT_INIT(__time_value(now)), &__TIMEOUT_INIT(interval));

			add_timer_to_timerbase(timer_entry, &timer_queue->tmq_timerbase);

		} else {
			/* ... otherwise, push the timer to the reclaim list so that
			 * it can be recycled or its memory to be released back to the system. */
			list_append(&timer_queue->tmq_reclaim_timers.timers_list, timer_entry, list_entry);
		}

	} /* foreach */

//	scheduler_enqueue_thread(timer_queue->tmq_timers_processing_thread);

	/* Signal the scheduler that some timers have expired and needs to be run.
	 * This should be at the very first opportunity after ISR finishes. */
	atomic_write(&__sys_current_cpu->process_expired_timers, true);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : lookup_earliest_timer_expiration
 * Description   : Search for the earliest timer that is about to expire in the timers queue @timer_q.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : tmqbase - The timer queue base to search.
 * Return        : The earliest timer expiration found or NULL if the queue has no timers.
 *******************************************************************************************************/

static timeout_t
lookup_earliest_timer_expiration (const __timer_queues_base_t* tmqbase)
{
	debug_printf_function_trace("tmqbase=%p", tmqbase);

	function_precondition ( tmqbase != NULL );

	__timer_expiration_entry_t* timer_entry = NULL;
	timeout_t timeout = __TIMEOUT_INIT(~0ull);

	unsigned long long earliest_bit = bitmap_ffs(&tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap);

	if ( earliest_bit < bitmap_numofbits(&tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_1024nsec_queues.nanosecond_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_1024nsec_queues.nanosecond_timers[earliest_bit].timers_list);

	} else if ( (earliest_bit = bitmap_ffs(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap)) < bitmap_numofbits(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_1024usec_queues.microsecond_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_1024usec_queues.microsecond_timers[earliest_bit].timers_list);

	} else if ( (earliest_bit = bitmap_ffs(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap)) < bitmap_numofbits(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_1024msec_queues.millisecond_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_1024msec_queues.millisecond_timers[earliest_bit].timers_list);

	} else if ( (earliest_bit = bitmap_ffs(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap)) < bitmap_numofbits(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_64sec_queues.second_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_64sec_queues.second_timers[earliest_bit].timers_list);

	} else if ( (earliest_bit = bitmap_ffs(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap)) < bitmap_numofbits(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_64min_queues.minute_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_64min_queues.minute_timers[earliest_bit].timers_list);

	} else if ( (earliest_bit = bitmap_ffs(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap)) < bitmap_numofbits(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_32hour_queues.hour_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_32hour_queues.hour_timers[earliest_bit].timers_list);

	} else if ( (earliest_bit = bitmap_ffs(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap)) < bitmap_numofbits(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap) ) {

		assert ( !list_is_empty(&tmqbase->tmqbase_day_queues.day_timers[earliest_bit].timers_list) );
		timer_entry = list_first(&tmqbase->tmqbase_day_queues.day_timers[earliest_bit].timers_list);

	}

	if ( timer_entry != NULL )
		timeout = __timer_expiration_timeout(&timer_entry->timer_expiration);

#ifdef DEBUG
	ON_FUNCTION_TRACE (char timeout_string[48]);
	if ( __timeout_value(&timeout) != ~0ull ) {
		debug_printf_trace("The next earliest timer in queue ‘%s’ (%p) is %p (timeout %s binary " __TMXOUT_BINARY_FORMAT ").",
								 object_name(tmqbase->tmqbase_timerqueue), tmqbase->tmqbase_timerqueue,
								 timer_entry, __timeout_format_to_string(timeout, timeout_string, sizeof(timeout_string)),
								 __timeout_extract_days(&timeout), __timeout_extract_hours(&timeout), __timeout_extract_minutes(&timeout),
								 __timeout_extract_seconds(&timeout), __timeout_extract_milliseconds(&timeout), __timeout_extract_microseconds(&timeout),
								 __timeout_extract_nanoseconds(&timeout));
	} else {
		debug_printf_trace("The next earliest timer in queue ‘%s’ (%p) set to infinity (no timers are pending).",
								 object_name(tmqbase->tmqbase_timerqueue), tmqbase->tmqbase_timerqueue);
	}
#endif /* DEBUG */

	return timeout;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : schedule_execution_of_timer_handler
 * Description   : Schedule a call to the timer handler function
 * Parameters    : timer - The timer expiration information associated with the call.
 *******************************************************************************************************/

static inline status_t
schedule_execution_of_timer_handler (const timer_expiration_t *const timer)
{
	debug_printf_function_trace("timer=%p", timer);

	function_precondition ( timer != NULL );
	function_precondition ( timer->tmoutx_function != NULL );
	function_precondition ( __timer_expiration_timeout(timer).timeout > 0 );

	return timer->tmoutx_function (&timer->tmoutx_expiration, timer->tmoutx_argument);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Memory management functions implementation ░░░▒▒▓█  |                               //
 //  V          (private)                                           V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_init
 * Description   : Initialize an allocated timer queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : Q          - The timer queue to initialize.
 *                 out_status - Initialization status.
 * Return        : The initialized timer queue.
 *******************************************************************************************************/

static timer_queue_t *
timer_queue_init (timer_queue_t* timer_queue, status_t* out_status, const __oca_timer_queue_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("timer_queue=%p,out_status=%p,creation_arguments=%p", timer_queue, out_status, creation_arguments);

	function_precondition ( timer_queue != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( creation_arguments->timer_config != NULL );

	debug_printf_trace("timer_queue=%p,config=%p", timer_queue, creation_arguments->timer_config);

	const __timer_queue_configuration_t *const config = creation_arguments->timer_config;
	const memory_allocator_t* memory_allocator = memory_allocator_of(timer_queue);

	if ( memory_allocator == NULL )
		memory_allocator = __sys_kmem;

	timer_queue->memory_allocator = memory_allocator;
	timer_queue->timers_pool = NULL;

	if ( config != NULL ) timer_queue->tmq_config = *config;
	else						 timer_queue->tmq_config = __TMQ_DEFAULT_CONFIGURATION;

	list_init(&timer_queue->tmq_expired_timers.timers_list);
	list_init(&timer_queue->tmq_reclaim_timers.timers_list);

	timer_queue->tmq_timers_processing_thread = config->tmqcfg_expiration_action.tqxa_processor_thread;

	__timer_queues_base_t* tmqbase = timer_queue_init_queues_base(&timer_queue->tmq_timerbase, timer_queue, out_status, config);

	if ( unlikely ( tmqbase == NULL ) ) {
		*out_status = __sys_Status_ERROR_Out_Of_Memory;
		return NULL;
	}

	function_postcondition ( __mm_is_memory_allocator(timer_queue->memory_allocator) );
	function_postcondition ( tmqbase->tmqbase_earliest_timeout.timeout == ~0ull );
	function_postcondition ( __object_is_thread(timer_queue->tmq_timers_processing_thread) );

	debug_printf_trace("SUCCESS: Successfully allocated the timer queues at %p with configuration at %p.", timer_queue, config);

	return timer_queue;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_init_queues_base
 * Description   : Initialize an allocated timer queues base.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : Q          - The timer queues base to initialize.
 *                 out_status - Initialization status.
 * Return        : The initialized timer queues base.
 *******************************************************************************************************/

static __timer_queues_base_t *
timer_queue_init_queues_base (__timer_queues_base_t* tmqbase, timer_queue_t* timer_queue, status_t* out_status, const __timer_queue_configuration_t *const config)
{
	debug_printf_function_trace("tmqbase=%p,timer_queue=%p,out_status=%p,config=%p", tmqbase, timer_queue, out_status, config);

	function_precondition ( timer_queue != NULL );
	function_precondition ( tmqbase != NULL );
	function_precondition ( out_status != NULL );
	function_precondition ( config != NULL );
	function_precondition ( timer_queue->memory_allocator != NULL );

	timeout_init(&tmqbase->tmqbase_earliest_timeout, ~0ull);

	tmqbase->tmqbase_expired_timers = &timer_queue->tmq_expired_timers;

	memset(&tmqbase->tmqbase_1024nsec_queues.nanosecond_timers, (int)(long) NULL, sizeof(tmqbase->tmqbase_1024nsec_queues.nanosecond_timers));
	memset(&tmqbase->tmqbase_1024usec_queues.microsecond_timers, (int)(long) NULL, sizeof(tmqbase->tmqbase_1024usec_queues.microsecond_timers));
	memset(&tmqbase->tmqbase_1024msec_queues.millisecond_timers, (int)(long) NULL, sizeof(tmqbase->tmqbase_1024msec_queues.millisecond_timers));
	memset(&tmqbase->tmqbase_64sec_queues.second_timers, (int)(long)NULL, sizeof(tmqbase->tmqbase_64sec_queues.second_timers));
	memset(&tmqbase->tmqbase_64min_queues.minute_timers, (int)(long) NULL, sizeof(tmqbase->tmqbase_64min_queues.minute_timers));
	memset(&tmqbase->tmqbase_32hour_queues.hour_timers, (int)(long) NULL, sizeof(tmqbase->tmqbase_32hour_queues.hour_timers));
	memset(&tmqbase->tmqbase_day_queues.day_timers, (int)(long) NULL, sizeof(tmqbase->tmqbase_day_queues.day_timers));

#define INIT_TIMER_QUEUE(_timerq)	\
	for ( unsigned int idx = 0; idx < ARRAY_SIZE(_timerq); ++idx ) {		\
		list_init(&_timerq[idx].timers_list);										\
		spinlock_initialize(&_timerq[idx].lock);									\
	}

	INIT_TIMER_QUEUE(tmqbase->tmqbase_1024nsec_queues.nanosecond_timers);
	INIT_TIMER_QUEUE(tmqbase->tmqbase_1024usec_queues.microsecond_timers);
	INIT_TIMER_QUEUE(tmqbase->tmqbase_1024msec_queues.millisecond_timers);
	INIT_TIMER_QUEUE(tmqbase->tmqbase_64sec_queues.second_timers);
	INIT_TIMER_QUEUE(tmqbase->tmqbase_64min_queues.minute_timers);
	INIT_TIMER_QUEUE(tmqbase->tmqbase_32hour_queues.hour_timers);
	INIT_TIMER_QUEUE(tmqbase->tmqbase_day_queues.day_timers);

#undef INIT_TIMER_QUEUE

	static_bitmap_init(&tmqbase->tmqbase_1024nsec_queues.scheduled_timers_bitmap);
	static_bitmap_init(&tmqbase->tmqbase_1024usec_queues.scheduled_timers_bitmap);
	static_bitmap_init(&tmqbase->tmqbase_1024msec_queues.scheduled_timers_bitmap);
	static_bitmap_init(&tmqbase->tmqbase_64sec_queues.scheduled_timers_bitmap);
	static_bitmap_init(&tmqbase->tmqbase_64min_queues.scheduled_timers_bitmap);
	static_bitmap_init(&tmqbase->tmqbase_32hour_queues.scheduled_timers_bitmap);
	static_bitmap_init(&tmqbase->tmqbase_day_queues.scheduled_timers_bitmap);

	tmqbase->tmqbase_1024usec_queues.last_microsecond_tick = 0;
	tmqbase->tmqbase_1024msec_queues.last_millisecond_tick = 0;
	tmqbase->tmqbase_64sec_queues.last_second_tick = 0;
	tmqbase->tmqbase_64min_queues.last_minute_tick = 0;
	tmqbase->tmqbase_32hour_queues.last_hour_tick = 0;
	tmqbase->tmqbase_day_queues.last_day_tick = 0;

	tmqbase->tmqbase_timerqueue = timer_queue;

	return tmqbase;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_deinit_queues_base
 * Description   : Initialize an allocated timer queues base.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : Q          - The timer queues base to initialize.
 *                 out_status - Initialization status.
 * Return        : The initialized timer queues base.
 *******************************************************************************************************/

static void
timer_queue_deinit_queues_base (__timer_queues_base_t* tmqbase, timer_queue_t* timer_queue)
{
	debug_printf_function_trace("tmqbase=%p,timer_queue=%p", tmqbase, timer_queue);
	function_precondition ( tmqbase != NULL );
	function_precondition ( timer_queue != NULL );
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_timer_entry
 * Description   : Allocate a timer expiration entry using several methods in order to satisfy the
 *                 request for a timer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : xQ - The timer queue from which to allocate a timer.
 * Return        : A timer entry in case of success or NULL in case memory allocation failed.
 *******************************************************************************************************/

static __timer_expiration_entry_t*
allocate_timer_entry (timer_queue_t* timer_queue)
{
	debug_printf_function_trace("timer_queue=%p", timer_queue);

	function_precondition ( timer_queue != NULL );
	function_precondition ( timer_queue->memory_allocator != NULL );

	debug_printf_trace("Allocating a timer for the timers queue ‘%s’ (%p) on CPU %u...",
							 object_name(timer_queue), timer_queue, __sys_current_cpu_index);

	/* First, try to recycle a timer that has already been expired
	 * but has not yet been released back to the system.
	 */

	__timer_expiration_entry_t* tme = __dequeue_timer_entry_lock(&timer_queue->tmq_reclaim_timers);

	if ( tme != NULL ) {
		debug_printf_trace("SUCCESS: A timer %p was recycled from timers queue ‘%s’ (%p) on CPU %u.",
								 tme, object_name(timer_queue), timer_queue, __sys_current_cpu_index);
		return tme;
	}

	/* Next, allocate a timer from the timers pool attached to the timerqueue (if any).
	 */

	if ( timer_queue->timers_pool != NULL )
		if ( (tme = objects_pool_cache_allocate(timer_queue->timers_pool)) != NULL ) {
			debug_printf_trace("SUCCESS: A timer %p was allocated from the timers pools cache ‘%s’ (%p) of timers queue ‘%s’ (%p) on CPU %u.",
									 tme, object_name(timer_queue->timers_pool), timer_queue->timers_pool,
									 object_name(timer_queue), timer_queue, __sys_current_cpu_index);
			return tme;
		}

	/* Lastly, allocate memory for a new timer, calling
	 * for the timerqueue's memory allocator.
	 */
	tme = timer_queue->memory_allocator->allocate(timer_queue->memory_allocator, sizeof(__timer_expiration_entry_t));

	if ( tme != NULL ) {
		debug_printf_trace("SUCCESS: A new timer %p was allocated by the memory allocator ‘%s’ (%p) on CPU %u.",
								 tme, memory_allocator_name(timer_queue->memory_allocator), timer_queue->memory_allocator,
								 __sys_current_cpu_index);
	} else {
		debug_printf_trace("ERROR: Could not allocate a timer for the timers queue ‘%s’ (%p) on CPU %u -- Out of memory.",
								 object_name(timer_queue), timer_queue, __sys_current_cpu_index);
	}

	return tme;
}

#if defined(DEBUG)
static void
debug_printf_trace_TIMEOUT (const __timer_expiration_entry_t *const timer, const void *const queue, const char *const res)
{
	function_precondition ( timer != NULL );
	function_precondition ( queue != NULL );
	function_precondition ( res != NULL );

	ON_FUNCTION_TRACE (char timeout_string[48]);
	debug_printf_trace("Running the %p timer in the %s timers queue %p scheduled to trigger at %s... ",
							 timer, res, queue,
							 __timeout_format_to_string(timer->timer_expiration.tmoutx_expiration, timeout_string, sizeof(timeout_string)));
}

static void
debug_printf_trace_CASCADE (const __timer_expiration_entry_t *const timer, const unsigned long from_time, const unsigned long to_time,
									 const void *const from_queue, const void *const to_queue, const char *const from, const char* to)
{
	function_precondition ( timer != NULL );
	function_precondition ( from_queue != NULL );
	function_precondition ( to_queue != NULL );
	function_precondition ( from != NULL );
	function_precondition ( to != NULL );

	ON_FUNCTION_TRACE (char timeout_string[48]);
	debug_printf_trace("Shifting the timer %p from the %s timers queue %p at slot %lu scheduled to trigger at %s to the %s queue %p at slot %lu... ",
							 timer, from, from_queue, from_time,
							 __timeout_format_to_string(timer->timer_expiration.tmoutx_expiration, timeout_string, sizeof(timeout_string)),
							 to, to_queue, to_time);
}
#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_constructor (timer_queue::constructor)
 * Description   : This is the constructor function for the timer class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class timer to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed timer.
 *                 @parent - The parent of the constructed timer or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the timer.
 * Return        : A pointer to the newly initialized timer.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated timer and make it a
 *                 constructed timer, therefore the timer for the timer (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
timer_queue_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	timer_queue_t *const self_timer_queue = self;

	const __oca_timer_queue_construction_arguments_t *const creation_arguments =
		(__oca_timer_queue_construction_arguments_t *) vargs;

	/* construction of the timer's part of the object */
	return timer_queue_init (self_timer_queue, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_destructor (timer_queue::destructor)
 * Description   : This is the destructor function for the class timer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the timer class to be destroyed.
 * Return        : A pointer to a constructed timer (timer whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any timer allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
timer_queue_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	timer_queue_t *const self_timer_queue = self;

	timer_queue_deinit_queues_base(&self_timer_queue->tmq_timerbase, self_timer_queue);
}

 /* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
