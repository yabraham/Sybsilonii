
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timerbase/timer_handling.c                                                      **
 **  Description: This code is the common kernel timer handling.                                  **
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

#include <types.h>
#include <time.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <kernel/timer.h>
#include <kernel/objects.h>
#include <schedulers/thread_schedulers.h>
#include <time/timer_handling.h>
#include <syslogger.h>
#include <utilities/function_macros.h>
#include <boot/boot_print.h>

/* __________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_add_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a timer expiration to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @out_timer    - Timeout handler for further handling and monitoring.
 *               : @timeout_spec - The timeout specifier (or- when to expire).
 *               : @function     - The function to be called when the timer expires.
 *               : @cookie       - The argument to the callback above as @function(@cookie).
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

extern status_t
__timer_add_timer (timer_handle_t *const out_timer, const timeout_specifier_t *const timeout_spec, const timer_expiration_attributes_t attributes,
						 const timer_expiration_callback_t function, void* cookie OPTIONAL)
{
	debug_printf_function_trace("out_timer=%p,timeout_spec=%p,attributes=0x%lx,function=%p,cookie=%p",
		out_timer, timeout_spec, attributes, function, cookie);

	function_precondition ( out_timer != NULL );
	function_precondition ( timeout_spec != NULL );
	function_precondition ( function != NULL );

	timeout_t tmout;
	status_t status = __sys_Status_ERROR_General_Fault;

	debugv_printf_trace("Converting the timeout specifier at %p to timer expiration... ", timeout_spec);

	if ( __timeout_init_from_specifier(&tmout, timeout_spec) == NULL ) {
		debug_printf_trace("ERROR: The timeout specification %p has invalid timeout specification.", timeout_spec);
   	define_function_error(Status_Code_ERROR_Invalid_Argument, "The timeout specification is invalid");
	   return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	debugv_printf_trace("Initializing the timeout specification of %p... ", timeout_spec);

	timer_expiration_t expiration;

	if ( (status = timer_expiration_init(&expiration, tmout, attributes, function, cookie)) != SUCCESS ) {
		debug_printf_trace("ERROR: The timeout specification %p could not be initialized.", timeout_spec);
		return status;
	}

	timer_queue_t *const timer_queue = __mm_percpu(__sys_percpu_Timer_queues, __sys_current_cpu_index);

	debug_printf_trace("Adding timer expiration (expiration=0x%lx,function=%p,argument=%p) to the system timers queue %p... ",
		expiration.tmoutx_expiration, expiration.tmoutx_function, expiration.tmoutx_argument, timer_queue);

	if ( unlikely ( (status = timer_queue_add_timer(timer_queue, &expiration, out_timer)) != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not add a new timer into the system timers queue %p -- %s",
								  mm_percpu(__sys_percpu_Timer_queues), _error_description(status));
		return status;
	}

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_cancel_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove a timer from the kernel timer queues, effectively cancelling the timer, _BUT_
 *                 only if the given timer has not yet been expired.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer - The timer handle of the timer to cancel.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The given timer will be canceled _only_ if it has not been expired yet.
 *******************************************************************************************************/

extern status_t
__timer_cancel_timer (timer_handle_t timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	return timer_queue_cancel_timer(timer);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_modify_timer_timeout
 * Description   : Modify the timeout of a given @timer that is in the timer @queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer       - The handle to the timer to modify.
 *               : @new_timeout - The new timeout to assign to @timer.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful amendment, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

extern status_t
__timer_modify_timer_timeout (timer_handle_t timer, timeout_t new_timeout)
{
	debug_printf_function_trace("timer=%p,new_timeout=%llx", timer, new_timeout);
	return timer_queue_modify_timer_timeout(timer, new_timeout);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_add_oneshot_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a oneshot timer expiration to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @out_handle   - The handle to the new timer.
 *               : @timeout_spec - The timeout of @timer, i.e. when the timer should expire.
 *               : @function     - The function to call when @timer is expired.
 *               : @cookie       - A pointer argument to pass to @function when it is called.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

extern status_t
__timer_add_oneshot_timer (timer_handle_t* out_handle, const timeout_specifier_t *const timeout,
									const timer_expiration_callback_t function, void* cookie OPTIONAL)
{
	debug_printf_function_trace("out_handle=%p,timeout=%p,function=%p,cookie=%p", out_handle, timeout, function, cookie);

	function_precondition ( out_handle != NULL );
	function_precondition ( timeout != NULL );
	function_precondition ( function != NULL );

	timer_expiration_attributes_t attribs = __TMOUTX_DEFAULT_ATTRIBUTES;
	attribs.interval_usec = 0;

	return __timer_add_timer(out_handle, timeout, attribs, function, cookie);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __timer_add_periodic_timer
 * -----------------------------------------------------------------------------------------------------------------
 * Description   : Add a periodic (aka interval) timer to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------------------
 * Parameters    : @out_handle    - The handle to the new timer.
 *               : @start_spec    - (OPTIONAL) The start of when @timer should expire.
 *                                  if NULL then now, i.e. the expiration will be @interval_usec from when the
 *                                  call is made.
 *               : @interval_usec - The interval of @timer, i.e. when the timer should expire after @start_spec.
 *               : @function      - The function to call when @timer is expired.
 *               : @cookie        - A pointer argument to pass to @function when it is called.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************************/


extern status_t
__timer_add_periodic_timer (timer_handle_t* out_handle, const timeout_specifier_t* start, unsigned long long interval_usec,
									 const timer_expiration_callback_t function, void* cookie OPTIONAL)
{
	debug_printf_function_trace("out_handle=%p,start=%p,interval_usec=%llu,function=%p,cookie=%p", out_handle, start, interval_usec, function, cookie);

	function_precondition ( out_handle != NULL );
	function_precondition ( interval_usec > 0 );
	function_precondition ( function != NULL );

	timeout_specifier_t now_spec;
	timer_expiration_attributes_t attribs = __TMOUTX_DEFAULT_ATTRIBUTES;
	attribs.interval_usec = interval_usec;

	if ( attribs.interval_usec != interval_usec )
		return __sys_Status_ERROR_Overflow;

	if ( start == NULL ) {
		const time_t now = __TIME_INIT(READ_FORCED(__sys_current_cpu->nr_clk_ticks));
		start = __timeout_specifier_init(&now_spec, 0, 0, 0, 0, 0, 0, Time_to_Nanoseconds(now));
	}

	return __timer_add_timer(out_handle, start, attribs, function, cookie);
}

 /* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
