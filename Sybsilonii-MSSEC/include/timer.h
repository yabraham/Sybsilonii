
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer.h                                                                         **
 **  Description: Master include file for all timer related symbols and tasks.                    **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_TIMER_H__ )
#define __SYBSILONII_TIMER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <types/time.h>
#include <types/timeout.h>
#include <classes/timer.h>
#include <time/timerqueue.h>
#include <time/timer_expiration.h>
#include <time/timer_handling.h>

/* --------------------------------------------------------------------------------------------------- */

#define BOOT_PRINTF_PREFIX_timer						"Timer"
#define BOOT_PRINTF_PREFIX_CONTINUATION_timer	"     "

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : timer_program_timeout_at
 * Description   : Program (i.e. arm) a timer to trigger event (interrupt) at specific @timeout.
 ***********************************************************************************************************/

static inline status_t timer_program_timeout (timer_t* timer, timeout_t timeout);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : timer_start / timer_stop
 * Description   : Start / stop the given @timer after it was properly initialized.
 ********************************************************************************************************/

static inline status_t timer_start (timer_t* timer);
static inline status_t timer_stop (timer_t* timer);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : timer_set_frequency
 * Description   : Change the current frequency rating of a given timer @timer to the frequency @frequency.
 ***********************************************************************************************************/

static inline status_t timer_set_frequency (timer_t* timer, frequency_t frequency);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
timer_program_timeout (timer_t* timer, timeout_t timeout)
{
	function_precondition ( timer != NULL );
	function_precondition ( timer->program_timeout != NULL );

	return timer->program_timeout(timer, timeout);
}

static inline status_t
timer_start (timer_t* timer)
{
	function_precondition ( timer != NULL );
	function_precondition ( timer->start_timer != NULL );

	return timer->start_timer(timer);
}

static inline status_t
timer_stop (timer_t* timer)
{
	function_precondition ( timer != NULL );
	function_precondition ( timer->stop_timer != NULL );

	return timer->stop_timer(timer);
}

static inline status_t
timer_set_frequency (timer_t* timer, frequency_t frequency)
{
	function_precondition ( timer != NULL );
	function_precondition ( timer->set_tick_frequency != NULL );

	return timer->set_tick_frequency(timer, frequency);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TIMER_H__ */
