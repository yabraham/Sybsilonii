
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    frequency.h                                                                     **
 **  Description: Definition of the frequency_t data type for representing frequency ratings.     **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYS_TYPES_FREQUENCY_H__ )
#define __SYBSILONII_SYS_TYPES_FREQUENCY_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <debugging/function_invariants.h>

/* ---------------------------------------------------------------------------------------------------- */

#ifndef __ASSEMBLY__
typedef unsigned long long int frequency_t;
#endif /* __ASSEMBLY__ */

#define __str_Hz_SUFFIX "Hz"
#define __str_KHz_SUFFIX "K" __str_Hz_SUFFIX
#define __str_MHz_SUFFIX "M" __str_Hz_SUFFIX
#define __str_GHz_SUFFIX "G" __str_Hz_SUFFIX
#define __str_THz_SUFFIX "T" __str_Hz_SUFFIX
#define __str_PHz_SUFFIX "P" __str_Hz_SUFFIX
#define __str_EHz_SUFFIX "E" __str_Hz_SUFFIX

/*
 * International System of Units (SI) suffix
 * ------------------------------------------------------------------------------
 */
#define Frequency_KHz				(* Frequency_1KHz)		/* e.g. 3KHz -> 3 Frequency_KHz */
#define Frequency_1KHz				1'000ull
#define Frequency_2KHz				    (2 * Frequency_1KHz)
#define Frequency_4KHz				    (4 * Frequency_1KHz)
#define Frequency_8KHz				    (8 * Frequency_1KHz)
#define Frequency_16KHz				   (16 * Frequency_1KHz)
#define Frequency_32KHz				   (32 * Frequency_1KHz)
#define Frequency_64KHz				   (64 * Frequency_1KHz)
#define Frequency_128KHz			  (128 * Frequency_1KHz)
#define Frequency_256KHz			  (256 * Frequency_1KHz)
#define Frequency_512KHz			  (512 * Frequency_1KHz)
#define Frequency_1000KHz			(1'000 * Frequency_1KHz)
#define Frequency_2000KHz			(2'000 * Frequency_1KHz)
#define Frequency_4000KHz			(4'000 * Frequency_1KHz)
#define Frequency_8000KHz			(8'000 * Frequency_1KHz)
#define Frequency_MHz				(* Frequency_1MHz)		/* e.g. 8MHz -> 8 Frequency_MHz */
#define Frequency_1MHz				Frequency_1000KHz
#define Frequency_2MHz				Frequency_2000KHz
#define Frequency_4MHz				Frequency_4000KHz
#define Frequency_8MHz				Frequency_8000KHz
#define Frequency_10MHz				   (10 * Frequency_1MHz)
#define Frequency_100MHz			  (100 * Frequency_1MHz)
#define Frequency_1000MHz			(1'000 * Frequency_1MHz)
#define Frequency_GHz				(* Frequency_1GHz)		/* e.g. 12GHz -> 12 Frequency_GHz */
#define Frequency_1GHz				Frequency_1000MHz
#define Frequency_10GHz				   (10 * Frequency_1GHz)
#define Frequency_100GHz			  (100 * Frequency_1GHz)
#define Frequency_1000GHz			(1'000 * Frequency_1GHz)
#define Frequency_THz				(* Frequency_1THz)		/* e.g. 2THz -> 2 Frequency_THz */
#define Frequency_1THz				Frequency_1000GHz
#define Frequency_10THz				   (10 * Frequency_1THz)
#define Frequency_100THz			  (100 * Frequency_1THz)
#define Frequency_1000THz			(1'000 * Frequency_1THz)
#define Frequency_PHz				(* Frequency_1PHz)		/* e.g. 15PHz -> 15 Frequency_PHz */
#define Frequency_1PHz				Frequency_1000THz
#define Frequency_10PHz				   (10 * Frequency_1PHz)
#define Frequency_100PHz			  (100 * Frequency_1PHz)
#define Frequency_1000PHz			(1'000 * Frequency_1PHz)
#define Frequency_EHz				(* Frequency_1EHz)		/* e.g. 10EHz -> 10 Frequency_EHz */
#define Frequency_1EHz				Frequency_1000PHz
#define Frequency_10EHz				   (10 * Frequency_1EHz)
#define Frequency_100EHz			  (100 * Frequency_1EHz)
#define Frequency_1000EHz			(1'000 * Frequency_1EHz)

/* Suffixes */
#define Hz	(* 1)
#define KHz	Frequency_KHz
#define MHz	Frequency_MHz
#define GHz	Frequency_GHz
#define THz	Frequency_THz
#define PHz	Frequency_PHz
#define EHz	Frequency_EHz

#ifndef __ASSEMBLY__

static inline frequency_t __printable_frequency (frequency_t frequency, frequency_t* reminder, const char** suffix);
static inline const char* __printable_frequency_suffix (frequency_t frequency);
static inline const char* __printable_frequency_format (frequency_t frequency);
static inline const char* __snprintf_frequency (frequency_t frequency, char *const buffer, size_t buffer_len, bool sep);
static inline const char* __snprintf_frequency_with_suffix (frequency_t frequency, char *const buffer, size_t buffer_len, bool sep);

static inline frequency_t __printable_frequency_KHz (frequency_t frequency, frequency_t* reminder_Hz);
static inline frequency_t __printable_frequency_MHz (frequency_t frequency, frequency_t* reminder_KHz);
static inline frequency_t __printable_frequency_GHz (frequency_t frequency, frequency_t* reminder_MHz);
static inline frequency_t __printable_frequency_THz (frequency_t frequency, frequency_t* reminder_GHz);

static inline frequency_t __printable_frequency_KHz_above (frequency_t frequency, frequency_t* reminder_Hz);
static inline frequency_t __printable_frequency_MHz_above (frequency_t frequency, frequency_t* reminder_KHz);
static inline frequency_t __printable_frequency_GHz_above (frequency_t frequency, frequency_t* reminder_MHz);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline frequency_t __printable_frequency_KHz (frequency_t frequency, frequency_t* reminder_Hz)
{
	if ( *reminder_Hz )
		*reminder_Hz = frequency % Frequency_1KHz;
	return frequency / Frequency_1KHz;
}

static inline frequency_t __printable_frequency_MHz (frequency_t frequency, frequency_t* reminder_KHz)
{
	if ( *reminder_KHz )
		*reminder_KHz = frequency % Frequency_1MHz;
	return frequency / Frequency_1MHz;
}

static inline frequency_t __printable_frequency_GHz (frequency_t frequency, frequency_t* reminder_MHz)
{
	if ( *reminder_MHz )
		*reminder_MHz = frequency % Frequency_1GHz;
	return frequency / Frequency_1GHz;
}

static inline frequency_t __printable_frequency_THz (frequency_t frequency, frequency_t* reminder_GHz)
{
	if ( *reminder_GHz )
		*reminder_GHz = frequency % Frequency_1THz;
	return frequency / Frequency_1THz;
}

static inline frequency_t __printable_frequency_KHz_above (frequency_t frequency, frequency_t* reminder_Hz)
{
	return frequency >= Frequency_1MHz ? __printable_frequency_MHz_above(frequency, reminder_Hz)
				: __printable_frequency_KHz(frequency, reminder_Hz);
}

static inline frequency_t __printable_frequency_MHz_above (frequency_t frequency, frequency_t* reminder_KHz)
{
	return frequency >= Frequency_1GHz ? __printable_frequency_GHz_above(frequency, reminder_KHz)
				: __printable_frequency_MHz(frequency, reminder_KHz);
}

static inline frequency_t __printable_frequency_GHz_above (frequency_t frequency, frequency_t* reminder_MHz)
{
	return frequency >= Frequency_1THz ? __printable_frequency_THz(frequency, reminder_MHz)
				: __printable_frequency_GHz(frequency, reminder_MHz);
}

static inline frequency_t __printable_frequency (frequency_t frequency, frequency_t* reminder, const char** suffix)
{
	if ( frequency / Frequency_1GHz <= 0)  {
		if ( frequency / Frequency_1MHz <= 0 ) {
			if ( frequency / Frequency_1KHz <= 0 ) {
				if ( suffix ) *suffix = __str_Hz_SUFFIX;
				return frequency;
			} else {
				if ( suffix ) *suffix = __str_KHz_SUFFIX;
				return frequency / Frequency_1KHz;
			}
		} else {
			if ( suffix )
				*suffix = __str_MHz_SUFFIX;
			if ( reminder )
				*reminder = (frequency % Frequency_1MHz) / (Frequency_1MHz / 10);
			return frequency / Frequency_1MHz;
		}
	}

	if ( reminder )
		*reminder = (frequency % Frequency_1GHz) / (Frequency_1GHz / 10);

	if ( suffix )
		*suffix = __str_GHz_SUFFIX;

	return frequency / Frequency_1GHz;
}

static inline const char* __printable_frequency_suffix (frequency_t frequency)
{
	if ( frequency / Frequency_1GHz <= 0 ) {
		if ( frequency / Frequency_1MHz <= 0 ) {
			if ( frequency / Frequency_1KHz <= 0 )
				return __str_Hz_SUFFIX;
			else
				return __str_KHz_SUFFIX;
		} else {
				return __str_MHz_SUFFIX;
		}
	}
	return __str_GHz_SUFFIX;
}

static inline const char* __printable_frequency_format (frequency_t frequency)
{
	frequency_t freq_reminder = 0;
	frequency = __printable_frequency(frequency, &freq_reminder, NULL);
	return (freq_reminder > 0) ? "%'llu.%llu" : " %'llu";
}

static inline const char* __snprintf_frequency (frequency_t frequency, char *const buffer, size_t buffer_len, bool sep)
{
	function_precondition ( buffer != NULL );
	function_precondition ( buffer_len > 0 );

	extern int snprintf (char *str, size_t size, const char *fmt, ...);

	frequency_t freq_reminder = 0;
	frequency = __printable_frequency(frequency, &freq_reminder, NULL);

	if (sep)
		return (freq_reminder > 0) ?
						(snprintf(buffer, buffer_len, "%'llu.%llu", frequency, freq_reminder), buffer)
					:	(snprintf(buffer, buffer_len, "%'llu", frequency), buffer);

	return (freq_reminder > 0) ?
						(snprintf(buffer, buffer_len, "%llu.%llu", frequency, freq_reminder), buffer)
					:	(snprintf(buffer, buffer_len, "%llu", frequency), buffer);
}

static inline const char* __snprintf_frequency_with_suffix (frequency_t frequency, char *const buffer, size_t buffer_len, bool sep)
{
	function_precondition ( buffer != NULL );
	function_precondition ( buffer_len > 0 );

	extern int snprintf (char *str, size_t size, const char *fmt, ...);

	const char *const freq_suffix = __printable_frequency_suffix(frequency);

	frequency_t freq_reminder = 0;
	frequency = __printable_frequency(frequency, &freq_reminder, NULL);

	if (sep)
		return (freq_reminder > 0) ?
						(snprintf(buffer, buffer_len, "%'llu.%llu%s", frequency, freq_reminder, freq_suffix), buffer)
					:	(snprintf(buffer, buffer_len, "%'llu%s", frequency, freq_suffix), buffer);

	return (freq_reminder > 0) ?
						(snprintf(buffer, buffer_len, "%llu.%llu%s", frequency, freq_reminder, freq_suffix), buffer)
					:	(snprintf(buffer, buffer_len, "%llu%s", frequency, freq_suffix), buffer);
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_TYPES_FREQUENCY_H__ */
