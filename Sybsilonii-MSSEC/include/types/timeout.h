
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    types/timeout.h                                                                 **
 **  Description: Types defining timeouts and for handling and manipulating timeouts values.      **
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

#if !defined ( __SYBSILONII_TYPES_TIMEOUT_H__ )
#define __SYBSILONII_TYPES_TIMEOUT_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <types/time.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef unsigned long long timeout_value_t;

typedef struct timeout_specifier {

	/*
	 * DDDD HH:MM:SS.mmmm_uuuu_nnnn
	 *  |   |  |  |  |    |    |
	 *  |   |  |  |  |    |    \__> @nanoseconds  [0, 999]
	 *  |   |  |  |  |    \_______> @microseconds [0, 999]
	 *  |   |  |  |  \____________> @milliseconds [0, 999]
	 *  |   |  |  \_______________> @seconds      [0,  59]
	 *  |   |  \__________________> @minutes      [0,  59]
	 *  |   \_____________________> @hours        [0,  23]
	 *  \_________________________> @days         [0, ...]
	 */
	timeout_value_t nanoseconds	: 10;	/* @nanoseconds:  [0 ... 999]     : 1000ns in 1us */
	timeout_value_t microseconds	: 10;	/* @microseconds: [0 ... 999]     : 1000us in 1ms */
	timeout_value_t milliseconds	: 10;	/*	@milliseconds: [0 ... 999]     : 1000ms in 1sec */
	timeout_value_t seconds			:  6;	/*	@seconds:      [0 ...  59]     : 60 seconds in 1 minute */
	timeout_value_t minutes			:  6;	/*	@minutes:      [0 ...  59]     : 60 minutes in 1 hour */
	timeout_value_t hours			:  5;	/*	@hours:        [0 ...  23]     : 24 hours in 1 day */
	timeout_value_t days				: 17;	/* @days:         [0 ... 131,071] : up to 131,071 days into the future */

} timeout_specifier_t;

_Static_assert(sizeof(timeout_specifier_t) == sizeof(long long),
					"ERROR: Expected the timeout_specifier_t to be contained within a single unsigned long long");

#define __timeout_specifier_nanoseconds(_tmospec)	((_tmospec).nanoseconds)
#define __timeout_specifier_microseconds(_tmospec)	((_tmospec).microseconds)
#define __timeout_specifier_milliseconds(_tmospec)	((_tmospec).milliseconds)
#define __timeout_specifier_seconds(_tmospec)		((_tmospec).seconds)
#define __timeout_specifier_minutes(_tmospec)		((_tmospec).minutes)
#define __timeout_specifier_hours(_tmospec)			((_tmospec).hours)
#define __timeout_specifier_days(_tmospec)			((_tmospec).days)

typedef union timeout {

	timeout_specifier_t	timespec;	/* The natural (conventional) time representation. Not used often. */
	/*
	 * Bit mapping of the @timeout field below:
	 *
	 * DDDDDDDD:DDDDDDDD:DHHHHHMM:MMMMSSSS:SSmmmmmm:mmmmuuuu:uuuuuunn:nnnnnnnn
    * \_________________/\___/\_____/\_____/\_________/\_________/\_________/
	 *          ^           ^     ^      ^        ^          ^           ^
	 *          |           |     |      |        |          |           |
	 *          |           |     |      |        |          |           \__> @nanoseconds  10bit [0, 1023]    bits [ 0.. 9]
	 *          |           |     |      |        |          \______________> @microseconds 10bit [0, 1023]    bits [10..19]
	 *          |           |     |      |        \_________________________> @milliseconds 10bit [0, 1023]    bits [20..29]
	 *          |           |     |      \__________________________________> @seconds       6bit [0,   63]    bits [30..35]
	 *          |           |     \_________________________________________> @minutes       6bit [0,   63]    bits [36..41]
	 *          |           \_______________________________________________> @hours         5bit [0,   31]    bits [42..46]
	 *          \___________________________________________________________> @days         17bit [0, 131,071] bits [47..63]
	 */
	timeout_value_t		timeout;		/* Binary format representation as described above */

} timeout_t;

#define __timeout_nanoseconds_shift		0
#define __timeout_microseconds_shift	(__timeout_nanoseconds_shift	+ 10)
#define __timeout_milliseconds_shift	(__timeout_microseconds_shift + 10)
#define __timeout_seconds_shift			(__timeout_milliseconds_shift + 10)
#define __timeout_minutes_shift			(__timeout_seconds_shift 		+ 6)
#define __timeout_hours_shift				(__timeout_minutes_shift 		+ 6)
#define __timeout_days_shift				(__timeout_hours_shift	 		+ 5)

#define __time_to_bin_nanoseconds(_time)	((__time_value(_time) >> __timeout_nanoseconds_shift)
#define __time_to_bin_microseconds(_time)	((__time_value(_time)) >> __timeout_microseconds_shift)
#define __time_to_bin_milliseconds(_time)	((__time_value(_time)) >> __timeout_milliseconds_shift)
#define __time_to_bin_seconds(_time)		((__time_value(_time)) >> __timeout_seconds_shift)
#define __time_to_bin_minutes(_time)		((__time_value(_time)) >> __timeout_minutes_shift)
#define __time_to_bin_hours(_time)			((__time_value(_time)) >> __timeout_hours_shift)
#define __time_to_bin_days(_time)			((__time_value(_time)) >> __timeout_days_shift)

#define __TIMEOUT_INIT(_time)	((timeout_t) { .timeout = (_time) })
static inline timeout_t* timeout_init (timeout_t *const tmout, const timeout_value_t time);

#define timeout_reset(_timeout) 									((timeout_t) ((_timeout)->timeout = 0))
#define timeout_add_timeouts(_timeout1,_timeout2)			((timeout_t) { .timeout = (_timeout1)->timeout + (_timeout2)->timeout })
#define timeout_subtract_timeouts(_timeout1,_timeout2)	((timeout_t) { .timeout = (_timeout1)->timeout - (_timeout2)->timeout })

#define timeout_to_time(_timeout)	((time_t) { .time = (_timeout)->timeout })
#define time_to_timeout(_time)		((timeout_t) { .timeout = (_time)->time })

#define _timeout_format_MICROSECOND_SEPARATOR	_time_format_MICROSECOND_SEPARATOR
#define _timeout_format_NANOSECOND_SEPARATOR		_time_format_NANOSECOND_SEPARATOR

#define __timeout_format_SHORT_TIME_STRING_FORMAT			__time_format_SHORT_TIME_STRING_FORMAT
#define __timeout_format_SHORT_TIME_STRING_FORMAT_WDAYS	__time_format_SHORT_TIME_STRING_FORMAT_WDAYS

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline timeout_specifier_t* __timeout_specifier_init
	(timeout_specifier_t* tmospec, unsigned int tmo_days, unsigned int tmo_hours, unsigned int tmo_mins,
	 unsigned int tmo_secs, unsigned int tmo_msecs, unsigned int tmo_usecs, unsigned int tmo_nsecs);

static inline timeout_t* __timeout_init_from_specifier (timeout_t* tmout, const timeout_specifier_t* tmospec);
static inline timeout_t* __timeout_init_from_nanoseconds (timeout_t* tmout, unsigned long long ns);
static inline timeout_t* __timeout_init_from_microseconds (timeout_t* tmout, unsigned long long us);
static inline timeout_t* __timeout_init_from_milliseconds (timeout_t* tmout, unsigned long long ms);
static inline timeout_t* __timeout_init_from_seconds (timeout_t* tmout, unsigned long long seconds);
static inline timeout_t* __timeout_init_from_minutes (timeout_t* tmout, unsigned long long minutes);
static inline timeout_t* __timeout_init_from_hours (timeout_t* tmout, unsigned long long hours);
static inline timeout_t* __timeout_init_from_days (timeout_t* tmout, unsigned long long days);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timeout_disassemble_into_components
 * -----------------------------------------------------------------------------------------------------
 * Description   : Takes a time out value (timeout_t) and breaks it into its all granularity intervals:
 *                 Days, hours, minutes, seconds, milliseconds, microseconds, and finally nanoseconds.
 *******************************************************************************************************/

static inline void
__timeout_disassemble_into_components (const timeout_t *const tmout,
												   unsigned long* out_tmo_nanoseconds, unsigned long* out_tmo_microseconds,
												   unsigned long* out_tmo_milliseconds, unsigned long* out_tmo_seconds,
												   unsigned long* out_tmo_minutes, unsigned long* out_tmo_hours, unsigned long* out_tmo_days);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timeout_format_to_string
 * Description   : Convert a given time out value (timeout_t) into a C characters string.
 * Parameters    : The usual snprintf parameters (@string - output buffer and @size - maximum size)
 *******************************************************************************************************/

extern char* __timeout_format_to_string (timeout_t tmout, char* string, size_t size);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timeout_specifier_format_to_string
 * Description   : Convert a given time out specifier (timeout_specifier_t) into a C characters string.
 * Parameters    : The usual snprintf parameters (@string - output buffer and @size - maximum size)
 *******************************************************************************************************/

extern char* __timeout_specifier_format_to_string (timeout_specifier_t tmoutspec, char* string, size_t size);

#define __timeout_nanoseconds_mask	((1ull << 10) - 1)
#define __timeout_microseconds_mask	(((1ull << 10) - 1) << 10)
#define __timeout_milliseconds_mask	(((1ull << 10) - 1) << 20)
#define __timeout_seconds_mask		(((1ull << 6) - 1) << 30)
#define __timeout_minutes_mask		(((1ull << 6) - 1) << 36)
#define __timeout_hours_mask			(((1ull << 5) - 1) << 42)
#define __timeout_days_mask			(~((1ull << 47) - 1))

#define __timeout_from_nanoseconds(_ns)	 (   (_ns) & ((1ull << 10) - 1))
#define __timeout_from_microseconds(_us)	((   (_us) & ((1ull << 10) - 1)) << 10)
#define __timeout_from_milliseconds(_ms)	((   (_ms) & ((1ull << 10) - 1)) << 20)
#define __timeout_from_seconds(_secs)		(( (_secs) & ((1ull <<  6) - 1)) << 30)
#define __timeout_from_minutes(_mins)		(( (_mins) & ((1ull <<  6) - 1)) << 36)
#define __timeout_from_hours(_hours)		(((_hours) & ((1ull <<  5) - 1)) << 42)
#define __timeout_from_days(_days)			(( (_days) & ((1ull << 17) - 1)) << 47)

#define __timeout_value(_tmo)						((_tmo)->timeout)
#define __timeout_extract_nanoseconds(_tmo)	( (_tmo)->timeout        & ((1ull << 10) - 1))
#define __timeout_extract_microseconds(_tmo)	(((_tmo)->timeout >> 10) & ((1ull << 10) - 1))
#define __timeout_extract_milliseconds(_tmo)	(((_tmo)->timeout >> 20) & ((1ull << 10) - 1))
#define __timeout_extract_seconds(_tmo)		(((_tmo)->timeout >> 30) & ((1ull <<  6) - 1))
#define __timeout_extract_minutes(_tmo)		(((_tmo)->timeout >> 36) & ((1ull <<  6) - 1))
#define __timeout_extract_hours(_tmo)			(((_tmo)->timeout >> 42) & ((1ull <<  5) - 1))
#define __timeout_extract_days(_tmo)			(((_tmo)->timeout >> 47) & ((1ull << 17) - 1))

#define __timeout_masking_whole_nanosecond(_tmo)	(0)
#define __timeout_masking_whole_microsecond(_tmo)	((_tmo)->timeout & ((1ull << 10) - 1))
#define __timeout_masking_whole_millisecond(_tmo)	((_tmo)->timeout & ((1ull << 20) - 1))
#define __timeout_masking_whole_second(_tmo)			((_tmo)->timeout & ((1ull << 30) - 1))
#define __timeout_masking_whole_minute(_tmo)			((_tmo)->timeout & ((1ull << 36) - 1))
#define __timeout_masking_whole_hour(_tmo)			((_tmo)->timeout & ((1ull << 42) - 1))
#define __timeout_masking_whole_day(_tmo)				((_tmo)->timeout & ((1ull << 47) - 1))

#define __timeout_mask_off_up_to_nanoseconds(_tmo)		((_tmo)->timeout & (((1ull << 57) - 1) << 10))
#define __timeout_mask_off_up_to_microseconds(_tmo)	((_tmo)->timeout & (((1ull << 57) - 1) << 20))
#define __timeout_mask_off_up_to_milliseconds(_tmo)	((_tmo)->timeout & (((1ull << 57) - 1) << 30))
#define __timeout_mask_off_up_to_seconds(_tmo)			((_tmo)->timeout & (((1ull << 57) - 1) << 36))
#define __timeout_mask_off_up_to_minutes(_tmo)			((_tmo)->timeout & (((1ull << 57) - 1) << 42))
#define __timeout_mask_off_up_to_hours(_tmo)				((_tmo)->timeout & (((1ull << 57) - 1) << 47))

#define __timeout_convert_to_nanoseconds(_tmout)											\
	(__timeout_extract_nanoseconds(_tmout)													+	\
	 Time_Microseconds_to_Nanoseconds(__timeout_extract_microseconds(_tmout))	+	\
	 Time_Milliseconds_to_Nanoseconds(__timeout_extract_milliseconds(_tmout))	+	\
	 Time_Seconds_to_Nanoseconds(__timeout_extract_seconds(_tmout))				+	\
	 Time_Minutes_to_Nanoseconds(__timeout_extract_minutes(_tmout))				+	\
	 Time_Hours_to_Nanoseconds(__timeout_extract_hours(_tmout))						+	\
	 Time_Days_to_Nanoseconds(__timeout_extract_days(_tmout)))

#define __timeout_specifier_to_nanoseconds(_tmospec)												\
	(__timeout_specifier_nanoseconds(_tmospec)													+	\
	 Time_Microseconds_to_Nanoseconds(__timeout_specifier_microseconds(_tmospec))		+	\
	 Time_Milliseconds_to_Nanoseconds(__timeout_specifier_milliseconds(_tmospec))		+	\
	 Time_Seconds_to_Nanoseconds(__timeout_specifier_seconds(_tmospec))					+	\
	 Time_Minutes_to_Nanoseconds(__timeout_specifier_minutes(_tmospec))					+	\
	 Time_Hours_to_Nanoseconds(__timeout_specifier_hours(_tmospec))						+	\
	 Time_Days_to_Nanoseconds(__timeout_specifier_days(_tmospec)))

#define __timeout_specifier_to_microseconds(_tmospec)												\
	(Time_Nanoseconds_to_Microseconds(__timeout_specifier_nanoseconds(_tmospec))		+	\
	 __timeout_specifier_microseconds(_tmospec)													+	\
	 Time_Milliseconds_to_Microseconds(__timeout_specifier_milliseconds(_tmospec))	+	\
	 Time_Seconds_to_Microseconds(__timeout_specifier_seconds(_tmospec))					+	\
	 Time_Minutes_to_Microseconds(__timeout_specifier_minutes(_tmospec))					+	\
	 Time_Hours_to_Microseconds(__timeout_specifier_hours(_tmospec))						+	\
	 Time_Days_to_Microseconds(__timeout_specifier_days(_tmospec)))

#define __timeout_specifier_to_milliseconds(_tmospec)												\
	(Time_Nanoseconds_to_Milliseconds(__timeout_specifier_nanoseconds(_tmospec))		+	\
	 Time_Microseconds_to_Milliseconds(__timeout_specifier_microseconds(_tmospec))	+	\
	 __timeout_specifier_milliseconds(_tmospec)													+	\
	 Time_Seconds_to_Milliseconds(__timeout_specifier_seconds(_tmospec))					+	\
	 Time_Minutes_to_Milliseconds(__timeout_specifier_minutes(_tmospec))					+	\
	 Time_Hours_to_Milliseconds(__timeout_specifier_hours(_tmospec))						+	\
	 Time_Days_to_Milliseconds(__timeout_specifier_days(_tmospec)))

#define __timeout_specifier_to_seconds(_tmospec)													\
	(Time_Nanoseconds_to_Seconds(__timeout_specifier_nanoseconds(_tmospec))				+	\
	 Time_Microseconds_to_Seconds(__timeout_specifier_microseconds(_tmospec))			+	\
	 Time_Milliseconds_to_Seconds(__timeout_specifier_milliseconds(_tmospec))			+	\
	 __timeout_specifier_seconds(_tmospec)															+	\
	 Time_Minutes_to_Seconds(__timeout_specifier_minutes(_tmospec))						+	\
	 Time_Hours_to_Seconds(__timeout_specifier_hours(_tmospec))								+	\
	 Time_Days_to_Seconds(__timeout_specifier_days(_tmospec)))

#define __timeout_specifier_to_minutes(_tmospec)													\
	(Time_Nanoseconds_to_Minutes(__timeout_specifier_nanoseconds(_tmospec))				+	\
	 Time_Microseconds_to_Minutes(__timeout_specifier_microseconds(_tmospec))			+	\
	 Time_Milliseconds_to_Minutes(__timeout_specifier_milliseconds(_tmospec))			+	\
	 Time_Seconds_to_Minutes(__timeout_specifier_seconds(_tmospec))						+	\
	 __timeout_specifier_minutes(_tmospec) 		s												+	\
	 Time_Hours_to_Minutes(__timeout_specifier_hours(_tmospec))								+	\
	 Time_Days_to_Minutes(__timeout_specifier_days(_tmospec)))

#define __timeout_specifier_to_hours(_tmospec)														\
	(Time_Nanoseconds_to_Hours(__timeout_specifier_nanoseconds(_tmospec))				+	\
	 Time_Microseconds_to_Hours(__timeout_specifier_microseconds(_tmospec))				+	\
	 Time_Milliseconds_to_Hours(__timeout_specifier_milliseconds(_tmospec))				+	\
	 Time_Seconds_to_Hours(__timeout_specifier_seconds(_tmospec))							+	\
	 Time_Minutes_to_Hours(__timeout_specifier_minutes(_tmospec))							+	\
	 __timeout_specifier_hours(_tmospec) 															+	\
	 Time_Days_to_Hours(__timeout_specifier_days(_tmospec)))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timeout_is_after / timeout_is_after_or_equal
 * -----------------------------------------------------------------------------------------------------
 * Description   : Tests two given time values (@time1 and @time2) and return true if @time1 occurs
 *                 after or at the same time of @time2 (in case of time_after_or_equal).
 *******************************************************************************************************/

static inline bool timeout_is_after (const timeout_t* tmout1, const timeout_t* tmout2);
static inline bool timeout_is_after_or_equal (const timeout_t* tmout1, const timeout_t* tmout2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timeout_is_before / timeout_is_before_or_equal
 * -----------------------------------------------------------------------------------------------------
 * Description   : Tests two given time values (@time1 and @time2) and return true if @time1 occurs
 *                 before or at the same time of @time2 (in case of timeout_is_before_or_equal).
 *******************************************************************************************************/

static inline bool timeout_is_before (const timeout_t* tmout1, const timeout_t* tmout2);
static inline bool timeout_is_before_or_equal (const timeout_t* tmout1, const timeout_t* tmout2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timeout_is_equal
 * -----------------------------------------------------------------------------------------------------
 * Description   : Tests two given time values (@time1 and @time2) and return true if @time1 occurs
 *                 at the same time of @time2.
 *******************************************************************************************************/

static inline bool timeout_is_equal (const timeout_t* tmout1, const timeout_t* tmout2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timeout_difference
 * -----------------------------------------------------------------------------------------------------
 * Description   : Returns the time interval between two time occurences @time1 and @time2.
 *******************************************************************************************************/

static inline long long timeout_difference (const timeout_t* tmout1, const timeout_t* tmout2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timeout_difference_wrap
 * -----------------------------------------------------------------------------------------------------
 * Description   : Returns the time interval between two time occurences @time1 and @time2, handling any
 *                 wrap-around condition.
 *******************************************************************************************************/

static inline time_t timeout_difference_wrap (const timeout_t* tmout1, const timeout_t* tmout2);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bool timeout_is_after (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return tmout1->timeout > tmout2->timeout;
}

static inline bool timeout_is_after_or_equal (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return tmout1->timeout >= tmout2->timeout;
}

static inline bool timeout_is_before (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return tmout1->timeout < tmout2->timeout;
}

static inline bool timeout_is_before_or_equal (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return tmout1->timeout <= tmout2->timeout;
}

static inline bool timeout_is_equal (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return tmout1->timeout == tmout2->timeout;
}

static inline long long timeout_difference (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return __timeout_convert_to_nanoseconds(tmout1) - __timeout_convert_to_nanoseconds(tmout2);
}

static inline time_t timeout_difference_wrap (const timeout_t *const tmout1, const timeout_t *const tmout2)
{
	function_precondition ( tmout1 != NULL );
	function_precondition ( tmout2 != NULL );
	return timeout_is_after_or_equal(tmout1, tmout2)
		? (time_t) { .time = __timeout_convert_to_nanoseconds(tmout1) - __timeout_convert_to_nanoseconds(tmout2) }
		: (time_t) { .time = ~0ull - (__timeout_convert_to_nanoseconds(tmout2) - __timeout_convert_to_nanoseconds(tmout1) - 1ull) };
}


static inline timeout_t*
timeout_init (timeout_t *const tmout, const timeout_value_t time)
{
	function_precondition ( tmout != NULL );
	tmout->timeout = time;
	return tmout;
}

static inline timeout_t*
__timeout_init_specific (timeout_t *const tmout, unsigned int tmospec_nsecs, unsigned int tmospec_usecs, unsigned int tmospec_msecs,
								 unsigned int tmospec_seconds, unsigned int tmospec_minutes, unsigned int tmospec_hours, unsigned int tmospec_days)
{
	function_precondition ( tmout != NULL );

	tmout->timeout = (unsigned long long)
								  tmospec_nsecs
								+ tmospec_usecs	* Time_nsecs_in_1us
								+ tmospec_msecs	* Time_nsecs_in_1ms
								+ tmospec_seconds * Time_nsecs_in_1sec
								+ tmospec_minutes * Time_nsecs_in_1min
								+ tmospec_hours	* Time_nsecs_in_1hour
								+ tmospec_days		* Time_nsecs_in_1day;

	return tmout;
}

static inline timeout_specifier_t*
__timeout_specifier_init (timeout_specifier_t *const tmospec, unsigned int tmo_days, unsigned int tmo_hours, unsigned int tmo_mins,
								  unsigned int tmo_secs, unsigned int tmo_msecs, unsigned int tmo_usecs, unsigned int tmo_nsecs)
{
	function_precondition ( tmospec != NULL );

	unsigned long long accum = tmo_nsecs;
	unsigned long long wholes = accum / 1000;

	tmo_nsecs = accum % 1000;

	accum = tmo_usecs + wholes;
	wholes = accum / 1000;
	tmo_usecs = accum % 1000;

	accum = tmo_msecs + wholes;
	wholes = accum / 1000;
	tmo_msecs = accum % 1000;

	accum = tmo_secs + wholes;
	wholes = accum / 60;
	tmo_secs = accum % 60;

	accum = tmo_mins + wholes;
	wholes = accum / 60;
	tmo_mins = accum % 60;

	accum = tmo_hours + wholes;
	wholes = accum / 24;
	tmo_hours = accum % 24;

	tmo_days = tmo_days + wholes;

	const timeout_specifier_t timespec = {
		.nanoseconds	= tmo_nsecs,
		.microseconds	= tmo_usecs,
		.milliseconds	= tmo_msecs,
		.seconds			= tmo_secs,
		.minutes			= tmo_mins,
		.hours			= tmo_hours,
		.days				= tmo_days,
	};

	*tmospec = timespec;

	return tmospec;
}

static inline timeout_t*
__timeout_init_from_specifier (timeout_t *const tmout, const timeout_specifier_t *const tmospec)
{
	function_precondition ( tmout != NULL );
	function_precondition ( tmospec != NULL );

	const timeout_specifier_t spec = *tmospec;

	const unsigned int tmospec_days				= __timeout_specifier_days(spec);
	const unsigned int tmospec_hours				= __timeout_specifier_hours(spec);
	const unsigned int tmospec_minutes			= __timeout_specifier_minutes(spec);
	const unsigned int tmospec_seconds			= __timeout_specifier_seconds(spec);
	const unsigned int tmospec_milliseconds	= __timeout_specifier_milliseconds(spec);
	const unsigned int tmospec_microseconds	= __timeout_specifier_microseconds(spec);
	const unsigned int tmospec_nanoseconds		= __timeout_specifier_nanoseconds(spec);

	if ( tmospec_hours >= 24 )				return NULL;
	if ( tmospec_minutes >= 60 )			return NULL;
	if ( tmospec_seconds >= 60 )			return NULL;
	if ( tmospec_milliseconds >= 1000 )	return NULL;
	if ( tmospec_microseconds >= 1000 )	return NULL;
	if ( tmospec_nanoseconds >= 1000 )	return NULL;

	return __timeout_init_specific(tmout, tmospec_nanoseconds, tmospec_microseconds, tmospec_milliseconds,
											 tmospec_seconds, tmospec_minutes, tmospec_hours, tmospec_days);
}

static inline void
__timeout_disassemble_into_components (const timeout_t *const tmout,
												   unsigned long *const out_tmo_nanoseconds,
												   unsigned long *const out_tmo_microseconds,
												   unsigned long *const out_tmo_milliseconds,
												   unsigned long *const out_tmo_seconds,
												   unsigned long *const out_tmo_minutes,
												   unsigned long *const out_tmo_hours,
												   unsigned long *const out_tmo_days)
{
	function_precondition ( tmout != NULL );
	function_precondition ( out_tmo_nanoseconds != NULL );
	function_precondition ( out_tmo_microseconds != NULL );
	function_precondition ( out_tmo_milliseconds != NULL );
	function_precondition ( out_tmo_seconds != NULL );
	function_precondition ( out_tmo_minutes != NULL );
	function_precondition ( out_tmo_hours != NULL );
	function_precondition ( out_tmo_days != NULL );

	const unsigned long long nanoseconds = tmout->timeout;

	*out_tmo_nanoseconds  =  nanoseconds % 1000;
	*out_tmo_microseconds = (nanoseconds / 1000) % 1000;
	*out_tmo_milliseconds = (nanoseconds / 1000 / 1000) % 1000;
	*out_tmo_seconds		 = (nanoseconds / 1000 / 1000 / 1000) % 60;
	*out_tmo_minutes		 = (nanoseconds / 1000 / 1000 / 1000 / 60) % 60;
	*out_tmo_hours			 = (nanoseconds / 1000 / 1000 / 1000 / 60 / 60) % 24;
	*out_tmo_days			 =  nanoseconds / 1000 / 1000 / 1000 / 60 / 60 / 24;

	function_postcondition ( *out_tmo_nanoseconds < 1000 );
	function_postcondition ( *out_tmo_microseconds < 1000 );
	function_postcondition ( *out_tmo_milliseconds < 1000 );
	function_postcondition ( *out_tmo_seconds < 60 );
	function_postcondition ( *out_tmo_minutes < 60 );
	function_postcondition ( *out_tmo_hours < 24 );

#if 0
#ifdef DEBUG
	function_postcondition ( nanoseconds == *out_tmo_nanoseconds
															+ *out_tmo_microseconds	* Time_nsecs_in_1us
															+ *out_tmo_milliseconds	* Time_nsecs_in_1ms
															+ *out_tmo_seconds	* Time_nsecs_in_1sec
															+ *out_tmo_minutes	* Time_nsecs_in_1min
															+ *out_tmo_hours 	* Time_nsecs_in_1hour
															+ *out_tmo_days	* Time_nsecs_in_1day );
#endif /* DEBUG */
#endif
}

static inline timeout_t*
__timeout_init_from_nanoseconds (timeout_t *const tmout, unsigned long long ns)
{
	function_precondition ( tmout != NULL );

	const unsigned int tmo_days = Time_Nanoseconds_to_Days(ns);
	ns -= Time_Days_to_Nanoseconds(tmo_days);

	const unsigned int tmo_hours = Time_Nanoseconds_to_Hours(ns);
	ns -= Time_Hours_to_Nanoseconds(tmo_hours);

	const unsigned int tmo_minutes = Time_Nanoseconds_to_Minutes(ns);
	ns -= Time_Minutes_to_Nanoseconds(tmo_minutes);

	const unsigned int tmo_seconds = Time_Nanoseconds_to_Seconds(ns);
	ns -= Time_Seconds_to_Nanoseconds(tmo_seconds);

	const unsigned int tmo_milliseconds = Time_Nanoseconds_to_Milliseconds(ns);
	ns -= Time_Milliseconds_to_Nanoseconds(tmo_milliseconds);

	const unsigned int tmo_microseconds = Time_Nanoseconds_to_Microseconds(ns);
	ns -= Time_Microseconds_to_Nanoseconds(tmo_microseconds);

	assert ( tmo_hours < 32 );
	assert ( tmo_minutes < 64 );
	assert ( tmo_seconds < 64 );
	assert ( tmo_milliseconds < 1024 );
	assert ( tmo_microseconds < 1024 );
	assert ( ns < 1024 );

	return __timeout_init_specific(tmout, ns, tmo_microseconds, tmo_milliseconds,
											 tmo_seconds, tmo_minutes, tmo_hours, tmo_days);
}

static inline timeout_t*
__timeout_init_from_microseconds (timeout_t *const tmout, unsigned long long us)
{
	function_precondition ( tmout != NULL );

	const unsigned int tmo_days = Time_Microseconds_to_Days(us);
	us -= Time_Days_to_Microseconds(tmo_days);

	const unsigned int tmo_hours = Time_Microseconds_to_Hours(us);
	us -= Time_Hours_to_Microseconds(tmo_hours);

	const unsigned int tmo_minutes = Time_Microseconds_to_Minutes(us);
	us -= Time_Minutes_to_Microseconds(tmo_minutes);

	const unsigned int tmo_seconds = Time_Microseconds_to_Seconds(us);
	us -= Time_Seconds_to_Microseconds(tmo_seconds);

	const unsigned int tmo_milliseconds = Time_Microseconds_to_Milliseconds(us);
	us -= Time_Milliseconds_to_Microseconds(tmo_milliseconds);

	assert ( tmo_hours < 32 );
	assert ( tmo_minutes < 64 );
	assert ( tmo_seconds < 64 );
	assert ( tmo_milliseconds < 1024 );
	assert ( us < 1024 );

	return __timeout_init_specific(tmout, 0, us, tmo_milliseconds, tmo_seconds, tmo_minutes, tmo_hours, tmo_days);
}

static inline timeout_t*
__timeout_init_from_milliseconds (timeout_t *const tmout, unsigned long long ms)
{
	function_precondition ( tmout != NULL );

	const unsigned int tmo_days = Time_Milliseconds_to_Days(ms);
	ms -= Time_Days_to_Milliseconds(tmo_days);

	const unsigned int tmo_hours = Time_Milliseconds_to_Hours(ms);
	ms -= Time_Hours_to_Milliseconds(tmo_hours);

	const unsigned int tmo_minutes = Time_Milliseconds_to_Minutes(ms);
	ms -= Time_Minutes_to_Milliseconds(tmo_minutes);

	const unsigned int tmo_seconds = Time_Milliseconds_to_Seconds(ms);
	ms -= Time_Seconds_to_Milliseconds(tmo_seconds);

	assert ( tmo_hours < 32 );
	assert ( tmo_minutes < 64 );
	assert ( tmo_seconds < 64 );
	assert ( ms < 1024 );

	return __timeout_init_specific(tmout, 0, 0, ms, tmo_seconds, tmo_minutes, tmo_hours, tmo_days);
}

static inline timeout_t*
__timeout_init_from_seconds (timeout_t *const tmout, unsigned long long seconds)
{
	function_precondition ( tmout != NULL );

	const unsigned int tmo_days = Time_Seconds_to_Days(seconds);
	seconds -= Time_Days_to_Seconds(tmo_days);

	const unsigned int tmo_hours = Time_Seconds_to_Hours(seconds);
	seconds -= Time_Hours_to_Seconds(tmo_hours);

	const unsigned int tmo_minutes = Time_Seconds_to_Minutes(seconds);
	seconds -= Time_Minutes_to_Seconds(tmo_minutes);

	assert ( tmo_hours < 32 );
	assert ( tmo_minutes < 64 );
	assert ( seconds < 64 );

	return __timeout_init_specific(tmout, 0, 0, 0, seconds, tmo_minutes, tmo_hours, tmo_days);
}

static inline timeout_t*
__timeout_init_from_minutes (timeout_t *const tmout, unsigned long long minutes)
{
	function_precondition ( tmout != NULL );

	const unsigned int tmo_days = Time_Minutes_to_Days(minutes);
	minutes -= Time_Days_to_Minutes(tmo_days);

	const unsigned int tmo_hours = Time_Minutes_to_Hours(minutes);
	minutes -= Time_Hours_to_Minutes(tmo_hours);

	assert ( tmo_hours < 32 );
	assert ( minutes < 64 );

	return __timeout_init_specific(tmout, 0, 0, 0, 0, minutes, tmo_hours, tmo_days);
}

static inline timeout_t*
__timeout_init_from_hours (timeout_t *const tmout, unsigned long long hours)
{
	function_precondition ( tmout != NULL );

	const unsigned int tmo_days = Time_Hours_to_Days(hours);
	hours -= Time_Days_to_Hours(tmo_days);

	assert ( tmo_days < 32 );

	return __timeout_init_specific(tmout, 0, 0, 0, 0, 0, hours, tmo_days);
}

static inline timeout_t*
__timeout_init_from_days (timeout_t *const tmout, unsigned long long days)
{
	function_precondition ( tmout != NULL );
	return __timeout_init_specific(tmout, 0, 0, 0, 0, 0, 0, days);
}

#endif /* !__ASSEMBLY__ */

#define Timeout_1ns		1ull								/* 1 nanosecond */
#define Timeout_1us		(Time_nsec_1ns * 1'000)		/* 1 microsecond */
#define Timeout_1ms		(Time_nsec_1us * 1'000)		/* 1 millisecond */
#define Timeout_1sec		(Time_nsec_1ms * 1'000)		/* 1 second */

#define Timeout_10ns		(Time_nsec_1ns * 10)			/* 10 nanoseconds */
#define Timeout_100ns	(Time_nsec_1ns * 100)		/* 100 nanoseconds */
#define Timeout_1000ns	Time_nsec_1us					/* 1000 nanoseconds = 1 microsecond */

#define Timeout_10us		(Time_nsec_1us * 10)			/* 10 microseconds */
#define Timeout_100us	(Time_nsec_1us * 100)		/* 100 microseconds */
#define Timeout_1000us	Time_usec_1ms					/* 1000 microseconds  = 1 millisecond */

#define Timeout_10ms		(Time_nsec_1ms * 10)			/* 10 milliseconds */
#define Timeout_100ms	(Time_nsec_1ms * 100)		/* 100 milliseconds */
#define Timeout_1000ms	Time_msec_1sec					/* 1000 milliseconds  = 1 second */

#define Timeout_Nanoseconds_to_Microseconds(_nanosecs)	((_nanosecs) / 1'000ull)			/* 1,000 ns in 1 us */
#define Timeout_Nanoseconds_to_Milliseconds(_nanosecs)	((_nanosecs) / 1'000'000ull)		/* 1,000,000 ns in 1ms */
#define Timeout_Nanoseconds_to_Seconds(_nanosecs)			((_nanosecs) / 1'000'000'000ull)	/* 1,000,000,000 ns in 1s */

#define Timeout_Microseconds_to_Nanoseconds(_microsecs)	((_microsecs) * 1'000ull)			/* 1,000 ns in 1 us */
#define Timeout_Microseconds_to_Milliseconds(_microsecs)	((_microsecs) / 1'000ull)			/* 1,000 us in 1 ms */
#define Timeout_Microseconds_to_Seconds(_microsecs)		((_microsecs) / 1'000'000ull)		/* 1,000,000 us in 1 s */
#define Timeout_Microseconds_to_Minutes(_millisecs)		((_microsecs) / (60 * 1'000'000ull))				/* 60,000,000 us in 1 minute */
#define Timeout_Microseconds_to_Hours(_millisecs)			((_microsecs) / (60 * 60 * 1'000'000ull))			/* 3,600,000,000 us in 1 hour */
#define Timeout_Microseconds_to_Days(_millisecs)			((_microsecs) / (24 * 60 * 60 * 1'000'000ull))	/* 86,400,000,000 us in 1 day */

#define Timeout_Milliseconds_to_Nanoseconds(_millisecs)	((_millisecs) * 1'000'000ull)						/* 1ms is 1,000,000ns */
#define Timeout_Milliseconds_to_Microseconds(_millisecs)	((_millisecs) * 1'000ull)							/* 1ms is 1,000us */
#define Timeout_Milliseconds_to_Seconds(_millisecs)		((_millisecs) / 1'000ull)							/* 1,000 ms in 1s */
#define Timeout_Milliseconds_to_Minutes(_millisecs)		((_millisecs) / (60 * 1'000ull))					/* 60,000 ms in 1 minute */
#define Timeout_Milliseconds_to_Hours(_millisecs)			((_millisecs) / (60 * 60 * 1'000ull))			/* 3,600,000 ms in 1 hour */
#define Timeout_Milliseconds_to_Days(_millisecs)			((_millisecs) / (24 * 60 * 60 * 1'000ull))		/* 86,400,000 ms in 1 day */

#define Timeout_Seconds_to_Nanoseconds(_secs)	((_secs) * 1'000'000'000ull)			/* 1s is 1,000,000,000 ns */
#define Timeout_Seconds_to_Microseconds(_secs)	((_secs) * 1'000'000ull)				/* 1s is 1,000,000 us */
#define Timeout_Seconds_to_Milliseconds(_secs)	((_secs) * 1'000ull)					/* 1s is 1000ms */
#define Timeout_Seconds_to_Minutes(_secs)			((_secs) / 60ull)						/* 60s in 1 minute */
#define Timeout_Seconds_to_Hours(_secs)			((_secs) / (60 * 60ull))			/* 3,600s in 1 hour */
#define Timeout_Seconds_to_Days(_secs)				((_secs) / (24 * 60 * 60ull))		/* 86,400s in 1 day */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TYPES_TIMEOUT_H__ */
