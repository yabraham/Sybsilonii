
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    time/timerqueue.h                                                               **
 **  Description: This is the timer queue; an embedding container holding all subscribed timers.  **
 ** _____________________________________________________________________________________________ **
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
#if !defined ( __SYBSILONII_TIMER_QUEUE_H__ )
#define __SYBSILONII_TIMER_QUEUE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <types/time.h>
#include <memory_allocator.h>
#include <memory-management/mm_objects_cache.h>
#include <time/timer_expiration.h>
#include <library/list.h>
#include <library/bitmap.h>
#include <synchronization/spinlock.h>
#include <cache.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct timer timer_t;
typedef struct kernel_thread kernel_thread_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct timer_queue timer_queue_t;
typedef struct __timer_queues_base 					 __timer_queues_base_t;
typedef struct __timers_expiration_queue 			 __timers_expiration_queue_t;
typedef struct __timer_expiration_entry			 __timer_expiration_entry_t;
typedef struct __timers_expiration_chained_block __timers_expiration_chained_block_t;

typedef struct __timer_queue_1024nsec_queues __timer_queue_1024nsec_queues_t;
typedef struct __timer_queue_1024usec_queues __timer_queue_1024usec_queues_t;
typedef struct __timer_queue_1024msec_queues __timer_queue_1024msec_queues_t;
typedef struct __timer_queue_64sec_queues		__timer_queue_64sec_queues_t;
typedef struct __timer_queue_64min_queues		__timer_queue_64min_queues_t;
typedef struct __timer_queue_32hour_queues 	__timer_queue_32hour_queues_t;
typedef struct __timer_queue_days_queues 		__timer_queue_days_queues_t;

typedef __timer_expiration_entry_t* timer_handle_t;

typedef struct __timer_expiration_entry {
	timer_expiration_t alignas(long)				timer_expiration;
	__timer_queues_base_t						*	tmoutx_tmqbase;
	__timers_expiration_queue_t				*	tmoutx_tmoutq;
	list_entry_t(__timer_expiration_entry)		list_entry;
	struct 												{ unsigned char queue; unsigned short slot; };
} __timer_expiration_entry_t;

typedef struct __timers_expiration_queue {
	list_head_t(__timer_expiration_entry)	timers_list;
	spinlock_t										lock;
} __timers_expiration_queue_t;

#define __timer_expiration_list_for_each(_tmxe_list, _tmxe_entry)			\
	list_foreach(_tmxe_entry, &(_tmxe_list)->timers_list, list_entry)

#define __timer_expiration_list_for_each_safe(_tmxe_list, _tmxe_entry, _tmxe_next)			\
	list_foreach_safe(_tmxe_entry, &(_tmxe_list)->timers_list, list_entry, _tmxe_next)

typedef struct __timer_queue_1024nsec_queues {
	__timers_expiration_queue_t	nanosecond_timers				[1024];		/* 1024 nanoseconds */
	declare_static_bitmap			(scheduled_timers_bitmap, 	 1024);
} __timer_queue_1024nsec_queues_t;

typedef struct __timer_queue_1024usec_queues {
	__timers_expiration_queue_t	microsecond_timers			[1024];		/* 1024 microseconds */
	declare_static_bitmap			(scheduled_timers_bitmap, 	 1024);
	unsigned long long				last_microsecond_tick;
} __timer_queue_1024usec_queues_t;

typedef struct __timer_queue_1024msec_queues {
	__timers_expiration_queue_t	millisecond_timers			[1024];		/* 1024 milliseconds */
	declare_static_bitmap			(scheduled_timers_bitmap,	 1024);
	unsigned long long				last_millisecond_tick;
} __timer_queue_1024msec_queues_t;

typedef struct __timer_queue_64sec_queues {
	__timers_expiration_queue_t	second_timers					[64];			/* 64 seconds */
	declare_static_bitmap			(scheduled_timers_bitmap,	 64);
	unsigned long long				last_second_tick;
} __timer_queue_64sec_queues_t;

typedef struct __timer_queue_64min_queues {
	__timers_expiration_queue_t	minute_timers					[64];			/* 64 minutes */
	declare_static_bitmap			(scheduled_timers_bitmap,	 64);
	unsigned long long				last_minute_tick;
} __timer_queue_64min_queues_t;

typedef struct __timer_queue_32hour_queues {
	__timers_expiration_queue_t	hour_timers						[32];			/* 32 hours */
	declare_static_bitmap			(scheduled_timers_bitmap,	 32);
	unsigned long long				last_hour_tick;
} __timer_queue_32hour_queues_t;

typedef struct __timer_queue_days_queues {
	__timers_expiration_queue_t	day_timers						[400];
	declare_static_bitmap			(scheduled_timers_bitmap,	 400);
	unsigned long long				last_day_tick;
} __timer_queue_days_queues_t;

_Static_assert (array_capacity(((__timer_queue_1024nsec_queues_t*)0)->nanosecond_timers) == 1024, "Invalid nanoseconds queue size");
_Static_assert (array_capacity(((__timer_queue_1024usec_queues_t*)0)->microsecond_timers) == 1024, "Invalid microseconds queue size");
_Static_assert (array_capacity(((__timer_queue_1024msec_queues_t*)0)->millisecond_timers) == 1024, "Invalid milliseconds queue size");
_Static_assert (array_capacity(((__timer_queue_64sec_queues_t*)0)->second_timers) == 64, "Invalid seconds queue size");
_Static_assert (array_capacity(((__timer_queue_64min_queues_t*)0)->minute_timers) == 64, "Invalid minutes queue size");
_Static_assert (array_capacity(((__timer_queue_32hour_queues_t*)0)->hour_timers) == 32, "Invalid hours queue size");

typedef status_t (*__timer_queue_expiration_function_t) (__timers_expiration_queue_t* timer, void* cookie);

typedef struct __timer_queue_expiration_action {
	kernel_thread_t	*	tqxa_processor_thread;			/* Schedule a thread to process the expiration timers queue */
} __timer_queue_expiration_action_t;

#define __TMQ_DEFAULT_EXPIRATION_ACTION	\
	(__timer_queue_expiration_action_t) { .tqxa_processor_thread = mm_percpu(__kthread_percpu_Timer_processors), }

typedef struct __timer_queue_configuration {
	__timer_queue_expiration_action_t	tmqcfg_expiration_action;
} __timer_queue_configuration_t;

#define __TMQ_DEFAULT_CONFIGURATION													\
	(__timer_queue_configuration_t) {												\
		.tmqcfg_expiration_action = __TMQ_DEFAULT_EXPIRATION_ACTION,		\
	}

/* Hierarchy of timer to specify a timer of 1ns granularity up to 1 year into the future.
 */
typedef struct __timer_queues_base {

	__timer_queue_1024nsec_queues_t	tmqbase_1024nsec_queues;
	__timer_queue_1024usec_queues_t	tmqbase_1024usec_queues;
	__timer_queue_1024msec_queues_t	tmqbase_1024msec_queues;

	__timer_queue_64sec_queues_t		tmqbase_64sec_queues;
	__timer_queue_64min_queues_t		tmqbase_64min_queues;
	__timer_queue_32hour_queues_t		tmqbase_32hour_queues;

	__timer_queue_days_queues_t		tmqbase_day_queues;

	__timers_expiration_queue_t	* 	tmqbase_expired_timers;
	timer_queue_t						*	tmqbase_timerqueue;

	timeout_t	tmqbase_earliest_timeout;

} __timer_queues_base_t;

/*
 * struct timer_queue_t - the timer queue.
 * -------------------------------------------------------------------------------------------------
 * @driver: The driver that controls this resource.
 * @bus: The bus this resource belongs to.
 * @suspend: A method that puts the resource into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the resource into a normal mode.
 */

typedef struct timer_queue {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __cacheline_aligned _baseclass_;		/* timer_queue : object (timer_queue is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	const memory_allocator_t	*	memory_allocator;
	objects_pool_cache_t			*	timers_pool;

	__timer_queues_base_t 			tmq_timerbase;

	__timers_expiration_queue_t	tmq_expired_timers;
	__timers_expiration_queue_t	tmq_reclaim_timers;

	kernel_thread_t	*  tmq_timers_processing_thread;

	__timer_queue_configuration_t	tmq_config;

} timer_queue_t;

#define __hal_to_timer_queue(_obj)	(upcast(timer_queue_t,__class_TimerQueue,(_obj)) != NULL)
#define __hal_is_timer_queue(_obj)	(dynamic_cast(timer_queue_t,__class_TimerQueue,(_obj)) != NULL)

typedef struct __oca_timer_queue_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	  const __timer_queue_configuration_t	*	timer_config;
} __oca_timer_queue_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object_t *const __class_TimerQueue;
/* ------------------------------------------------------------------------------------------------- */

typedef enum {
	Timerqueue_Status_SUCCESS_None_Scheduled							= 1,
	Timerqueue_Status_SUCCESS_No_Microsecond_Timer_Scheduled,
	Timerqueue_Status_SUCCESS_No_Millisecond_Timer_Scheduled,
	Timerqueue_Status_SUCCESS_No_Second_Timer_Scheduled,
	Timerqueue_Status_SUCCESS_No_Minute_Timer_Scheduled,
	Timerqueue_Status_SUCCESS_No_Hour_Timer_Scheduled,
	Timerqueue_Status_SUCCESS_No_Day_Timer_Scheduled,
} timer_queue_status_code_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline timer_queue_t* timer_queue_allocate
	(const_string name, const __timer_queue_configuration_t* config OPTIONAL, const memory_allocator_t* A,
	 status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline timer_t* timer_queue_initialize
	(void *const timer, const_string name, const __timer_queue_configuration_t* config OPTIONAL,
	 status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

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

extern status_t timer_queue_add_timer (timer_queue_t* queue, const timer_expiration_t* timer, timer_handle_t *OUT out_handle);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_dequeue_expired_timer
 * Description   : Dequeue an (expired) timer from the expired timers queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue - The timer queue from which to dequeue an expired timer.
 *               : @out_timer - The timer that had been dequeued.
 * -----------------------------------------------------------------------------------------------------
 * Return        : @out_timer or NULL in case of an error.
 *******************************************************************************************************/

extern timer_expiration_t * timer_queue_dequeue_expired_timer (timer_queue_t* timer_q, timer_expiration_t *INOUT out_timer);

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

extern status_t timer_queue_cancel_timer (timer_handle_t INOUT timer);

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

extern status_t timer_queue_modify_timer_timeout (timer_handle_t INOUT timer, timeout_t new_timeout);

//extern status_t timer_queue_suspend_timer (timer_handle_t *INOUT timer);
//extern status_t timer_queue_start_timer (timer_handle_t *INOUT timer);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_delete_timer / timer_queue_remove_timer
 * Description   : Remove a timer previously added by `timer_queue_add_timer' and delete it.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue - The timer queue that the @timer should be added to.
 *               : @timer - The timer to be added.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful addition, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

static inline status_t timer_queue_delete_timer (timer_handle_t timer) { return timer_queue_cancel_timer(timer); }
static inline status_t timer_queue_remove_timer (timer_handle_t timer) { return timer_queue_cancel_timer(timer); }

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_queue_process_timers
 * Description   : Process the timer queue for timeout occuring during time duration [@stime,@etime].
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue                  - The timers queue to process.
 *                 [@start_time,@end_time] - The time duration which determines whether or not timers
 *                                           in @queue are to be expired and which.
 * Return        : Status (SUCCESS for successful processing, otherwise __sys_Status_ERROR_xxxx).
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Should be called (either directly or indirectly) by the timer interrupt handler.
 *******************************************************************************************************/

extern status_t timer_queue_process_timers (timer_queue_t* queue, timeout_t start_timeout, timeout_t end_timeout, time_t now);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new timer object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new timer object.
 * Return        : The newly created timer object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline timer_queue_t*
timer_queue_allocate (const_string name, const __timer_queue_configuration_t *const config OPTIONAL,
							 const memory_allocator_t *const A, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,config=%p,A=%p,status=%p,parent=%p,cookie=%p",
		name, config, A, status, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_timer_queue_construction_arguments_t tqca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.timer_config = config,
	};

	return new (__class_TimerQueue, A, status, &tqca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a timer object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new timer object.
 * Return        : The newly created timer object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline timer_t*
timer_queue_initialize (void *const timer, const_string name, const __timer_queue_configuration_t *const config OPTIONAL,
								status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("timer=%p,name=%p,config=%p,status=%p,parent=%p,cookie=%p",
		timer, name, config, status, parent, cookie);

	function_precondition ( timer != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_timer_queue_construction_arguments_t tqca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.timer_config = config,
	};

	return init (timer, __class_TimerQueue, status, &tqca);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TIMER_QUEUE_H__ */
