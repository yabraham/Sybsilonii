
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    time/timer_expiration.h                                                         **
 **  Description: Time expiration is the actual representation of a timeout action to be taken w- **
 **               -henever a timeout event occurs: It encasulates the timeout with a callback and **
 **               an associated context parameter defined by the user of the timer.               **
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
#if !defined ( __SYBSILONII_TIMER_EXPIRATION_H__ )
#define __SYBSILONII_TIMER_EXPIRATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <types/time.h>
#include <types/timeout.h>
#include <compiler.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct timer_expiration timer_expiration_t;
typedef status_t (* timer_expiration_callback_t) (const timeout_t* timeout, void* argument);

typedef struct timer_expiration_attributes {
	unsigned long	interval_usec;		/* Periodic timer if non-0: Automatically requeue the timer (auto-rearm) after expiration.
												 * The interval in microseconds for periodic timers (up to 3 days, 2 hours, 56 minutes,
												 	15 seconds and 455 milliseconds in advance). */
} timer_expiration_attributes_t;
/*
 * struct timer_expiration_t - Timer expiration event descriptor.
 * -------------------------------------------------------------------------------------------------
 * @tmoutx_expiration: The timeout associated with the timer.
 * @tmoutx_function  : The callback to invoke on timeout expiration.
 * @tmoutx_argument  : The caller-defined parameter to pass to @tmoutx_function on call.
 * @tmoutx_attributes: Flags associated with the timer that affects its behaviour (see `timer_expiration_attributes_t' above.)
 */

typedef struct timer_expiration {
	timeout_t								tmoutx_expiration;		/* the time (DD HH:MM:SS.ms'us"ns) when to expire. */
	timer_expiration_callback_t		tmoutx_function;			/* the callback function */
	void									*	tmoutx_argument;			/* the argument to pass to the callback @function(@argument) */
	timer_expiration_attributes_t		tmoutx_attributes;		/* set of flags (see above) dictating how to treat the timer. */
} timer_expiration_t;

#define __timer_expiration_timeout(_tmx)		((_tmx)->tmoutx_expiration)
#define __timer_expiration_function(_tmx)		((_tmx)->tmoutx_function)
#define __timer_expiration_argument(_tmx)		((_tmx)->tmoutx_argument)
#define __timer_expiration_attributes(_tmx)	((_tmx)->tmoutx_attributes)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t timer_expiration_init
	(timer_expiration_t* timer, const timeout_t timeout, timer_expiration_attributes_t attributes, const timer_expiration_callback_t function, void* argument);

#define __TMOUTX_ONESHOT_TIMER	0

#define __TMOUTX_PERIODIC_DEFAULT_ATTRIBUTES(_period)	\
	(timer_expiration_attributes_t) {								\
		.interval_usec = _period,										\
	}

#define __TMOUTX_DEFAULT_ATTRIBUTES	__TMOUTX_PERIODIC_DEFAULT_ATTRIBUTES(__TMOUTX_ONESHOT_TIMER)

static inline int timer_expiration_is_after (const timer_expiration_t* timer1, const timer_expiration_t* timer2);
static inline int timer_expiration_is_after_or_equal (const timer_expiration_t* timer1, const timer_expiration_t* timer2);
static inline int timer_expiration_is_before (const timer_expiration_t* timer1, const timer_expiration_t* timer2);
static inline int timer_expiration_is_before_or_equal (const timer_expiration_t* timer1, const timer_expiration_t* timer2);

static inline long long timer_expiration_difference (const timer_expiration_t* timer1, const timer_expiration_t* timer2);
/* Function `timer_expiration_time_until_timeout' is defined in `include/system.h'
 static inline long long timer_expiration_time_until_timeout (const timer_expiration_t* timer) */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : FUNCTION_NAME
 * Description   : DESCRIPTION OF FUNCTION_NAME AND ITS PURPOSE
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCRIPTION OF OUTPUT
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ADD YOUR NOTES HERE
 *******************************************************************************************************/

static inline status_t
timer_expiration_init (timer_expiration_t* timer, const timeout_t timeout, const timer_expiration_attributes_t attributes,
							  const timer_expiration_callback_t function, void* argument)
{
	debug_printf_function_trace("timer=%p,timeout=%p,attributes=0x%lx,function=%p,argument=%p", timer, timeout, attributes, function, argument);

	function_precondition ( timer != NULL );
	function_precondition ( function != NULL );

	if ( __timeout_value(&timeout) == 0 ) {
		debug_printf_trace("The timer expiration at %p has invalid timeout specification (all zero).", timeout);
   	define_function_success(Status_Code_ERROR_Invalid_Argument, "The timer expiration is invalid");
   	return function_success_reference(Status_Code_ERROR_Invalid_Argument);
	}

	timer->tmoutx_expiration = timeout;
	timer->tmoutx_function	 = function;
	timer->tmoutx_argument	 = argument;
	timer->tmoutx_attributes = attributes;

	return SUCCESS;
}

static inline int
timer_expiration_is_after (const timer_expiration_t* timer1, const timer_expiration_t* timer2)
{
	return timeout_is_after(&timer1->tmoutx_expiration, &timer2->tmoutx_expiration);
}

static inline int
timer_expiration_is_after_or_equal (const timer_expiration_t* timer1, const timer_expiration_t* timer2)
{
	return timeout_is_after_or_equal(&timer1->tmoutx_expiration, &timer2->tmoutx_expiration);
}

static inline int
timer_expiration_is_before (const timer_expiration_t* timer1, const timer_expiration_t* timer2)
{
	return timeout_is_before(&timer1->tmoutx_expiration, &timer2->tmoutx_expiration);
}

static inline int
timer_expiration_is_before_or_equal (const timer_expiration_t* timer1, const timer_expiration_t* timer2)
{
	return timeout_is_before_or_equal(&timer1->tmoutx_expiration, &timer2->tmoutx_expiration);
}

static inline long long timer_expiration_difference (const timer_expiration_t* timer1, const timer_expiration_t* timer2)
{
	return timeout_difference(&timer1->tmoutx_expiration, &timer2->tmoutx_expiration);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TIMER_EXPIRATION_H__ */
