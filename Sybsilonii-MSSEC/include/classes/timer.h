
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer.h                                                                         **
 **  Description: This is the abstract base class of all other timer classes.                     **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_TIMER_H__ )
#define __SYBSILONII_HAL_CLASSES_TIMER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <classes/device.h>
#include <time/timerqueue.h>
#include <assertion.h>

/* ------------------------------------------------------------------------------------------------- */

#ifndef __mm_timer_class_Alignment
#	ifndef __cacheline_aligned
#		error Either define the CPU object class alignment (__mm_timer_class_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	else	/* CACHE_LINE_SIZE */
#		define __mm_timer_class_Alignment	__cacheline_aligned
#	endif /* !CACHE_LINE_SIZE */
#endif /* __mm_timer_class_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct timer timer_t;

typedef enum {
	Timer_Config_Periodic	= 1,
	Timer_Config_One_Shot,
	timer_Config_Counting,
} timer_interval_config_t;

typedef struct timer {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t __mm_timer_class_Alignment _baseclass_;		/* timer : device (timer is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	unsigned long long															tmr_tick_interval;	/* The timer time interval between successive ticks. */
	__define_static_percpu_variable(volatile unsigned long long)	tmr_tick_count;		/* The total number of ticks passed since timer was first established. */

	timer_queue_t				*	tmr_queue_;
	timer_interval_config_t		tmr_interval_config;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	status_t		(*const start_timer)				(timer_t* timer);
	status_t		(*const stop_timer)				(timer_t* timer);
	status_t		(*const set_tick_frequency)	(timer_t* timer, frequency_t frequency);
	status_t		(*const program_timeout)		(timer_t* timer, timeout_t timeout);

} timer_t;

#define __hal_to_timer(_obj) 		(upcast(timer_t,__class_Timer,(_obj)))
#define __object_is_timer(_obj)	(dynamic_cast(object_t,__class_Timer,(_obj)) != NULL)

typedef struct __oca_timer_construction_arguments {
	__oca_device_construction_arguments_t	dca;	/* device constructor's arguments */
} __oca_timer_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const timer_t *const __class_Timer;
/* ------------------------------------------------------------------------------------------------- */

__declare_static_percpu_type(timer_t*) percpu_timer_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline timer_t* timer_allocate
	(const void *const timer_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline timer_t* timer_initialize
	(void *const timer, const_string name, const void *const timer_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* timer_type_of  (const void *const timer);
static inline const_string timer_name (const void *const timer);
static inline const reference_counter_t* timer_refcounter (const void *const timer);
static inline const object* timer_parent (const void *const timer);
static inline void* timer_context_pointer (const void *const timer);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new timer object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new timer object.
 * Return        : The newly created timer object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline timer_t*
timer_allocate (const void *const timer_class, const_string name, const memory_allocator_t *const A,
					 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("timer_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		timer_class, name, A, status, parent, cookie);

	function_precondition ( timer_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_timer_construction_arguments_t tca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (timer_class, A, status, &tca);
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
timer_initialize (void *const timer, const_string name, const void *const timer_class,
						status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("timer=%p,name=%p,timer_class=%p,status=%p,parent=%p,cookie=%p",
		timer, name, timer_class, status, parent, cookie);

	function_precondition ( timer != NULL );
	function_precondition ( timer_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Timer, timer_class) );

	__oca_timer_construction_arguments_t tca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (timer, timer_class, status, &tca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a timer object and release all associated timers back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer - The timer object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
timer_delete (void *const timer)
{
	debug_printf_function_trace("timer=%p", timer);
	object_delete(timer);
}

static inline const object*
timer_type_of (const void *const timer)
{
	return object_type_of(timer);
}

static inline const_string
timer_name (const void *const timer)
{
	return object_name(timer);
}

static inline const reference_counter_t*
timer_refcounter (const void *const timer)
{
	return object_reference_counter(timer);
}

static inline const object*
timer_parent (const void *const timer)
{
	return object_parent(timer);
}

static inline void*
timer_context_pointer (const void *const timer)
{
	return object_context_pointer(timer);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_TIMER_H__ */
