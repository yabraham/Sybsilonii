
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    time.h                                                                          **
 **  Description: Types for the definition of time and for comparison and manipulation of time.   **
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

#if !defined ( __SYBSILONII_TYPES_TIME_H__ )
#define __SYBSILONII_TYPES_TIME_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <debugging/function_invariants.h>
#include <debug/debug_conditional.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

typedef unsigned long long cycles_counter_t;
typedef unsigned long long time_value_t;
typedef unsigned long long time_quantum_t;

typedef struct time {
	time_value_t time;
} time_t;

#endif /* __ASSEMBLY__ */

#define __TIME_INIT(_time)	((time_t) { .time = (_time) })
static inline time_t* time_init (time_t *const tm, const time_value_t time);

/* for use when it is useful to make clear what the time unit is. */
#define nSec
#define uSec
#define mSec
#define Sec

#define __time_value(_time)	((_time).time)

#ifdef _time_format_CONSOLE_STRICT_ASCII
#	define _time_format_MICROSECOND_SEPARATOR	"'"
#	define _time_format_NANOSECOND_SEPARATOR	"\""
#else /* !_time_format_CONSOLE_STRICT_ASCII */
#	define _time_format_MICROSECOND_SEPARATOR	"‘"
#	define _time_format_NANOSECOND_SEPARATOR	"“"
#endif /* _time_format_CONSOLE_STRICT_ASCII */

#define __time_format_SHORT_TIME_STRING_FORMAT			"%2.2u:%2.2u:%2.2u.%3.3u" _time_format_MICROSECOND_SEPARATOR "%3.3u" _time_format_NANOSECOND_SEPARATOR "%3.3u"
#define __time_format_SHORT_TIME_STRING_FORMAT_WDAYS	"%ud_%2.2u:%2.2u:%2.2u.%3.3u" _time_format_MICROSECOND_SEPARATOR "%3.3u" _time_format_NANOSECOND_SEPARATOR "%3.3u"

/* nanoseconds to microseconds / milliseconds / seconds */
#define Time_nsec_1ns		1ull								/* 1 nanosecond */
#define Time_nsec_1us		(Time_nsec_1ns * 1'000)		/* 1 microsecond */
#define Time_nsec_1ms		(Time_nsec_1us * 1'000)		/* 1 millisecond */
#define Time_nsec_1sec		(Time_nsec_1ms * 1'000)		/* 1 second */

/* microseconds to milliseconds / seconds */
#define Time_usec_1us		1ull								/* 1 microsecond */
#define Time_usec_1ms		(Time_usec_1us * 1'000)		/* 1 millisecond */
#define Time_usec_1sec		(Time_usec_1ms * 1'000)		/* 1 second */

/* milliseconds to seconds */
#define Time_msec_1ms		1ull								/* 1 millisecond */
#define Time_msec_1sec		(Time_msec_1ms * 1'000)		/* 1 second */

#define Time_nsec_10ns		(Time_nsec_1ns * 10)			/* 10 nanoseconds */
#define Time_nsec_100ns		(Time_nsec_1ns * 100)		/* 100 nanoseconds */
#define Time_nsec_1000ns	Time_nsec_1us					/* 1000 nanoseconds = 1 microsecond */

#define Time_usec_10us		(Time_nsec_1us * 10)			/* 10 microseconds */
#define Time_usec_100us		(Time_nsec_1us * 100)		/* 100 microseconds */
#define Time_usec_1000us	Time_usec_1ms					/* 1000 microseconds = 1 millisecond */

#define Time_msec_10ms		(Time_nsec_1ms * 10)			/* 10 milliseconds */
#define Time_msec_100ms		(Time_nsec_1ms * 100)		/* 100 milliseconds */
#define Time_msec_1000ms	Time_msec_1sec					/* 1000 milliseconds  = 1 second */

/* nanoseconds to one microsecond */
#define Time_nsecs_in_1us		Time_nsec_1us		/* 1 microsecond = 1,000 nanoseconds */

/* nanoseconds / microseconds to one millisecond */
#define Time_nsecs_in_1ms		Time_nsec_1ms		/* 1 millisecond = 1,000,000 nanoseconds */
#define Time_usecs_in_1ms		Time_usec_1us		/* 1 millisecond = 1,000 microseconds */

/* nanoseconds / microseconds / milliseconds to one second */
#define Time_nsecs_in_1sec		Time_nsec_1sec		/* 1 second = 1,000,000,000 nanoseconds */
#define Time_usecs_in_1sec		Time_usec_1sec		/* 1 second = 1,000,000 microseconds */
#define Time_msecs_in_1sec		Time_msec_1sec		/* 1 second = 1000 milliseconds */

/* nanoseconds / microseconds / milliseconds / seconds to one minute */
#define Time_secs_in_1min		60									/* 1 minute = 60 seconds */
#define Time_nsecs_in_1min		(Time_nsec_1sec * 60)		/* 1 minute = 60,000,000,000 nanoseconds */
#define Time_usecs_in_1min		(Time_usec_1sec * 60)		/* 1 minute = 60,000,000 microseconds */
#define Time_msecs_in_1min		(Time_msec_1sec * 60)		/* 1 minute = 60,000 milliseconds */

/* nanoseconds / microseconds / milliseconds / seconds /minutes to one hour */
#define Time_mins_in_1hour		60															/* 1 hour = 60 minutes */
#define Time_secs_in_1hour		(Time_mins_in_1hour	* Time_secs_in_1min)		/* 1 hour = 3600 seconds */
#define Time_msecs_in_1hour	(Time_secs_in_1hour	* Time_msecs_in_1sec)	/* 1 hour = 3,600,000 milliseconds */
#define Time_usecs_in_1hour	(Time_msecs_in_1hour	* Time_usecs_in_1ms)		/* 1 hour = 3,600,000,000 microseconds */
#define Time_nsecs_in_1hour	(Time_usecs_in_1hour	* Time_nsecs_in_1us)		/* 1 hour = 3,600,000,000,000 nanoseconds */

/* nanoseconds / microseconds / milliseconds / seconds / minutes / hours to one day */
#define Time_hours_in_1day		24													/* 1 day = 24 hours */
#define Time_mins_in_1day		(Time_hours_in_1day	* Time_mins_in_1hour)	/* 1 day = 1,440 minutes */
#define Time_secs_in_1day		(Time_mins_in_1day	* Time_secs_in_1min)		/* 1 day = 86,400 seconds */
#define Time_msecs_in_1day		(Time_secs_in_1day	* Time_msec_1sec)			/* 1 day = 86,400,000 milliseconds */
#define Time_usecs_in_1day		(Time_msecs_in_1day	* Time_usec_1ms)			/* 1 day = 86,400,000,000 microseconds */
#define Time_nsecs_in_1day		(Time_usecs_in_1day	* Time_nsec_1us)			/* 1 day = 86,400,000,000,000 nanoseconds */

/* milliseconds / seconds / minutes / hours to one week */
#define Time_days_in_1week		7															/* 1 week = 7 days */
#define Time_hours_in_1week	(Time_days_in_1week	* Time_hours_in_1day)	/* 1 week = 168 hours */
#define Time_mins_in_1week		(Time_hours_in_1week	* Time_mins_in_1hour)	/* 1 week = 10,080 minutes */
#define Time_secs_in_1week		(Time_mins_in_1week	* Time_secs_in_1min)		/* 1 week = 604,800 seconds */
#define Time_msec_in_1week		(Time_secs_in_1week	* Time_msec_1sec)			/* 1 week = 604,800,000 milliseconds */

#define Time_Nanoseconds_to_Microseconds(_nanosecs)	((_nanosecs) / 1'000)			/* 1,000 ns in 1 us */
#define Time_Nanoseconds_to_Milliseconds(_nanosecs)	((_nanosecs) / 1'000'000)		/* 1,000,000 ns in 1ms */
#define Time_Nanoseconds_to_Seconds(_nanosecs)			((_nanosecs) / 1'000'000'000)	/* 1,000,000,000 ns in 1s */
#define Time_Nanoseconds_to_Minutes(_nanosecs)			((_nanosecs) / 1'000'000'000 / 60)	/* 60,000,000,000 ns in 1 minute */
#define Time_Nanoseconds_to_Hours(_nanosecs)				((_nanosecs) / 1'000'000'000 / 60 / 60)	/* 3,600,000,000,000 ns in 1 hour */
#define Time_Nanoseconds_to_Days(_nanosecs)				((_nanosecs) / 1'000'000'000 / 60 / 60 / 24)	/* 86,400,000,000,000 ns in 1 day */

#define Time_Microseconds_to_Nanoseconds(_microsecs)	((_microsecs) * 1'000)		/* 1,000 ns in 1 us */
#define Time_Microseconds_to_Milliseconds(_microsecs)	((_microsecs) / 1'000)		/* 1,000 us in 1 ms */
#define Time_Microseconds_to_Seconds(_microsecs)		((_microsecs) / 1'000'000)	/* 1,000,000 us in 1s */
#define Time_Microseconds_to_Minutes(_microsecs)		((_microsecs) / 1'000'000 / 60)	/* 60,000,000 us in 1 minute */
#define Time_Microseconds_to_Hours(_microsecs)			((_microsecs) / 1'000'000 / 60 / 60)	/* 3,600,000,000 us in 1 hour */
#define Time_Microseconds_to_Days(_microsecs)			((_microsecs) / 1'000'000 / 60 / 60 / 24)	/* 86,400,000,000 us in 1 day */

#define Time_Milliseconds_to_Nanoseconds(_millisecs)	((_millisecs) * 1'000'000)	/* 1,000,000 ns in 1 ms */
#define Time_Milliseconds_to_Microseconds(_millisecs)	((_millisecs) * 1'000)		/* 1,000 us in 1 ms */
#define Time_Milliseconds_to_Seconds(_millisecs)		((_millisecs) / 1'000)		/* 1,000 ms in 1s */
#define Time_Milliseconds_to_Seconds(_millisecs)		((_millisecs) / 1'000)		/* 1,000 ms in 1s */
#define Time_Milliseconds_to_Minutes(_millisecs)		((_millisecs) / 1'000 / 60)	/* 60,000 ms in 1 minute */
#define Time_Milliseconds_to_Hours(_millisecs)			((_millisecs) / 1'000 / 60 / 60)	/* 3,600,000 ms in 1 hour */
#define Time_Milliseconds_to_Days(_millisecs)			((_millisecs) / 1'000 / 60 / 60 / 24)	/* 86,400,000 ms in 1 day */

#define Time_Seconds_to_Nanoseconds(_secs)	((_secs) * 1'000'000'000ull)		/* 1s is 1,000,000,000 ns */
#define Time_Seconds_to_Microseconds(_secs)	((_secs) * 1'000'000ull)			/* 1s is 1,000,000 us */
#define Time_Seconds_to_Milliseconds(_secs)	((_secs) * 1'000ull)				/* 1s is 1000ms */
#define Time_Seconds_to_Minutes(_secs)			((_secs) / 60)						/* 1s is 1000ms */
#define Time_Seconds_to_Hours(_secs)			((_secs) / 60 / 60)				/* 3600s is 1 hours */
#define Time_Seconds_to_Days(_secs)				((_secs) / 60 / 60 / 24)		/* 86,400s is 1 day */

#define Time_Minutes_to_Nanoseconds(_mins)	((_mins) * 1'000'000'000ull * 60)	/* 1 minute is 60,000,000,000 ns */
#define Time_Minutes_to_Microseconds(_mins)	((_mins) * 1'000'000ull * 60)		/* 1 minute is 60,000,000 us */
#define Time_Minutes_to_Milliseconds(_mins)	((_mins) * 1'000ull * 60)			/* 1 minute is 6,000 ms */
#define Time_Minutes_to_Seconds(_mins)			((_mins) * 60)							/* 1 minute is 60 seconds */
#define Time_Minutes_to_Hours(_mins)			((_mins) / 60)							/* 60 minutes is 1 our */
#define Time_Minutes_to_Days(_mins)				((_mins) / 60 / 24)					/* 1,440 minutes is 1 day */

#define Time_Hours_to_Nanoseconds(_hours)		((_hours) * 1'000'000'000ull * 60 * 60)	/* 1 hour is 3,600,000,000,000 ns */
#define Time_Hours_to_Microseconds(_hours)	((_hours) * 1'000'000ull * 60 * 60)		/* 1 hour is 3,600,000,000 us */
#define Time_Hours_to_Milliseconds(_hours)	((_hours) * 1'000ull * 60 * 60)			/* 1 hour is 3,600,000 ms */
#define Time_Hours_to_Seconds(_hours)			((_hours) * 60 * 60)							/* 1 hour is 3,600 seconds */
#define Time_Hours_to_Minutes(_hours)			((_hours) * 60)								/* 1 hour is 60 minutes */
#define Time_Hours_to_Days(_hours)				((_hours) / 24)								/* 24 hours is 1 day */

#define Time_Days_to_Nanoseconds(_days)		((_days) * 1'000'000'000ull * 60 * 60 * 24)	/* 1 day is 86,400,000,000,000 ns */
#define Time_Days_to_Microseconds(_days)		((_days) * 1'000'000ull * 60 * 60 * 24)		/* 1 day is 86,400,000,000 us */
#define Time_Days_to_Milliseconds(_days)		((_days) * 1'000ull * 60 * 60 * 24)			/* 1 day is 8,640,0000 ms */
#define Time_Days_to_Seconds(_days)				((_days) * 60 * 60 * 24)						/* 1 day is 86,400 seconds */
#define Time_Days_to_Minutes(_days)				((_days) * 60 * 24)								/* 1 day is 1,440 minutes */
#define Time_Days_to_Hours(_days)				((_days) * 24)										/* 1 day is 24 hours */

#define Time_to_Nanoseconds(_time)		((_time).time)
#define Time_to_Microseconds(_time)		Time_Nanoseconds_to_Microseconds((_time).time)
#define Time_to_Milliseconds(_time)		Time_Nanoseconds_to_Milliseconds((_time).time)
#define Time_to_Seconds(_time)			Time_Nanoseconds_to_Seconds((_time).time)
#define Time_to_Minutes(_time)			Time_Nanoseconds_to_Minutes((_time).time)
#define Time_to_Hours(_time)				Time_Nanoseconds_to_Hours((_time).time)
#define Time_to_Days(_time)				Time_Nanoseconds_to_Days((_time).time)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_init
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize the time object @tm preloaded with @time.
 *******************************************************************************************************/

static inline time_t*
time_init (time_t *const tm, const time_value_t time)
{
	function_precondition ( tm != NULL );
	tm->time = time;
	return tm;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_add / time_subtract
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add @addend to @time or substract the @minuend from @time.
 *******************************************************************************************************/

static inline time_value_t time_add (time_t* time, time_t addend);
static inline time_value_t time_substract (time_t* time, time_t subtrahend);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_add_value / time_subtract_value
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add @addend to @time or substract the @minuend from @time.
 *******************************************************************************************************/

static inline time_value_t time_add_value (time_t* time, unsigned long long addend);
static inline time_value_t time_substract_value (time_t* time, unsigned long long subtrahend);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_is_after / time_is_after_or_equal
 * -----------------------------------------------------------------------------------------------------
 * Description   : Tests two given time values (@time1 and @time2) and return true if @time1 occurs
 *                 after or at the same time of @time2 (in case of time_after_or_equal).
 *******************************************************************************************************/

static inline bool time_is_after (const time_t time1, const time_t time2);
static inline bool time_is_after_or_equal (const time_t time1, const time_t time2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_is_before / time_is_before_or_equal
 * -----------------------------------------------------------------------------------------------------
 * Description   : Tests two given time values (@time1 and @time2) and return true if @time1 occurs
 *                 before or at the same time of @time2 (in case of time_before_or_equal).
 *******************************************************************************************************/

static inline bool time_is_before (const time_t time1, const time_t time2);
static inline bool time_is_before_or_equal (const time_t time1, const time_t time2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_is_equal
 * -----------------------------------------------------------------------------------------------------
 * Description   : Tests two given time values (@time1 and @time2) and return true if @time1 occurs
 *                 at the same time of @time2.
 *******************************************************************************************************/

static inline bool time_is_equal (const time_t time1, const time_t time2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_difference
 * -----------------------------------------------------------------------------------------------------
 * Description   : Returns the time interval between two time occurences @time1 and @time2.
 *******************************************************************************************************/

static inline long long time_difference (const time_t time1, const time_t time2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : time_difference_wrap
 * -----------------------------------------------------------------------------------------------------
 * Description   : Returns the time interval between two time occurences @time1 and @time2, handling any
 *                 wrap-around condition.
 *******************************************************************************************************/

static inline time_t time_difference_wrap (const time_t time1, const time_t time2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : arch_read_cycles_counter
 * -----------------------------------------------------------------------------------------------------
 * Description   : Returns the current cycle counter of the CPU.
 *******************************************************************************************************/

#if 0
static inline cycles_counter_t read_cpu_cycles_counter (void);
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cycle_counter_difference
 * -----------------------------------------------------------------------------------------------------
 * Description   : Returns the number of cycles between two cycle counters @cycle1 and @cycle2), handling
 *                 any wrap-around condition.
 *******************************************************************************************************/

#if 0
static inline cycles_counter_t cpu_cycles_counter_difference (const cycles_counter_t cycle1, const cycles_counter_t cycle2);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////


static inline time_value_t
time_add (time_t *const time, const time_t addend)
{
	function_precondition ( time != NULL );

	[[maybe_unused]] const time_value_t oldtime = time->time;
	time->time += addend.time;

	function_postcondition ( time->time >= oldtime );

	return time->time;
}

static inline time_value_t
time_add_value (time_t *const time, const unsigned long long addend)
{
	function_precondition ( time != NULL );

	[[maybe_unused]] const time_value_t oldtime = time->time;
	time->time += addend;

	function_postcondition ( time->time >= oldtime );

	return time->time;
}

static inline time_value_t
time_substract (time_t *const time, const time_t subtrahend)
{
	function_precondition ( time != NULL );

	[[maybe_unused]] const time_value_t oldtime = time->time;
	time->time -= subtrahend.time;

	function_postcondition ( time->time <= oldtime );

	return time->time;
}

static inline time_value_t
time_substract_value (time_t *const time, const unsigned long long subtrahend)
{
	function_precondition ( time != NULL );

	[[maybe_unused]] const time_value_t oldtime = time->time;
	time->time -= subtrahend;

	function_postcondition ( time->time <= oldtime );

	return time->time;
}

static inline bool time_is_after (const time_t time1, const time_t time2)
{
	return time1.time > time2.time;
}

static inline bool time_is_after_or_equal (const time_t time1, const time_t time2)
{
	return time1.time >= time2.time;
}

static inline bool time_is_before (const time_t time1, const time_t time2)
{
	return time1.time < time2.time;
}

static inline bool time_is_before_or_equal (const time_t time1, const time_t time2)
{
	return time1.time <= time2.time;
}

static inline bool time_is_equal (const time_t time1, const time_t time2)
{
	return time1.time == time2.time;
}

static inline long long time_difference (const time_t time1, const time_t time2)
{
	return time1.time - time2.time;
}

static inline time_t time_difference_wrap (const time_t time1, const time_t time2)
{
	return time_is_after_or_equal(time1, time2)
			? (time_t) { .time = (time1.time - time2.time) }
			: (time_t) { .time = (~0ull - (time2.time - time1.time - 1)) };
}

#if 0
static inline cycles_counter_t
read_cpu_cycles_counter (void)
{
	return __arch_read_cpu_cycles_counter();
}

static inline cycles_counter_t
cpu_cycles_counter_difference (const cycles_counter_t cycle1, const cycles_counter_t cycle2)
{
	return cycle1 >= cycle2 ? (cycle1 - cycle2) : (~0ull - (cycle2 - cycle1 - 1));
}
#endif

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TYPES_TIME_H__ */

