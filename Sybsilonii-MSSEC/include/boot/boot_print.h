
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    boot_print.h                                                                    **
 **  Description: printf-style formatted output functions for kernel printouts during boot.       **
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

#if !defined ( __SYBSILONII_BOOT_PRINT_H__ )
#define __SYBSILONII_BOOT_PRINT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <stdarg.h>
#include <printf.h>
#include <system.h>
#include <syslogger.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <utilities/function_macros.h>
#include <boot/bootlog_levels.h>
#include <console.h>
#include <types/cpumask.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

#define BOOT_PRF_PREFIX(sys) 																														\
	__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_GREEN "[" __CONSOLE_ANSI_SEQ_BOOT_HEADER										\
	BOOT_PRINTF_PREFIX_ ## sys __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_GREEN "]" __CONSOLE_ANSI_SEQ_RESET " "

#define BOOT_PRF_PREFIX_CONT(sys) 															\
	__CONSOLE_ANSI_SEQ_RESET " " BOOT_PRINTF_PREFIX_CONTINUATION_ ## sys "  "

#ifdef BOOT_PRINTF_PREFIX_THIS_MODULE
#	define BOOT_PRINTF_PREFIX_current BOOT_PRINTF_PREFIX_THIS_MODULE
#	define BOOT_PRINTF_PREFIX_THIS_MODULE BOOT_PRINTF_PREFIX_THIS_MODULE(current)
#endif

#define BOOT_PRF_CONT	" : "

#define BOOT_PRINTOUT_BLOCK_SEPARATOR	__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL

/*
 * ____________________________________________________________________________
 *  Format template
 */

#ifdef DEBUG_BOOT_PRINT_CALLSITE
#	define BOOT_PRINTF_CALLSITE_FORMAT(_sys, _spc)	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED	\
																	"Callsite: " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Function ‘%s’ in file ‘%s’:%u)"			\
																	__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL
#	define BOOT_PRINTF_CALLSITE_ARGS(_status)		, _error_function_name((_status)), _error_source_filename((_status)),						\
																_error_source_line((_status))
#else
#	define BOOT_PRINTF_CALLSITE_FORMAT(_sys, _spc)
#	define BOOT_PRINTF_CALLSITE_ARGS(_status)
#endif /* DEBUG */

#define BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, _level, _prefix, _spc, _msg, _sys, ...)																		\
	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_BOOT_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL	\
	BOOT_PRF_PREFIX(_sys) _spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "														\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: "													\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRINTF_CALLSITE_FORMAT(_sys, _spc),							\
	__VA_ARGS__, _error_description((_status)), _error_code_name((_status)) BOOT_PRINTF_CALLSITE_ARGS((_status))

#define BOOT_PRINTF_STATUS_FORMAT0_SUBSYS(_status, _level, _prefix, _spc, _msg, _sys)	\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, _level, _prefix, _spc, _msg, _sys, )

#define BOOT_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, _level, _prefix, _spc, _msg, _note, _sys, ...)									\
	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_BOOT_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET	\
	_note __CONSOLE_ENDL BOOT_PRF_PREFIX(_sys) _spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "		\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: " 								\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)"__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRINTF_CALLSITE_FORMAT(_sys, _spc),		\
	__VA_ARGS__, _error_description((_status)), _error_code_name((_status)) BOOT_PRINTF_CALLSITE_ARGS((_status))

#define BOOT_PRINTF_STATUS_FORMAT0_SUBSYS_NOTE(_status, _level, _prefix, _spc, _msg, _note, _sys)	\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, _level, _prefix, _spc, _msg, _note, )

#define BOOT_PRINTF_STATUS_FORMAT(_status, _level, _prefix, _spc, _msg, ...)																\
	__CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_BOOT_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL		\
	_spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "															\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: " 							\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRINTF_CALLSITE_FORMAT(_sys, _spc),	\
	_error_description((_status)), _error_code_name((_status)) BOOT_PRINTF_CALLSITE_ARGS((_status))

#define BOOT_PRINTF_STATUS_FORMAT0(_status, _level, _prefix, _spc, _msg)	\
	BOOT_PRINTF_STATUS_FORMAT(_status, _level, _prefix, _spc, _msg, )

#define BOOT_PRINTF_STATUS_FORMAT_NOTE(_status, _level, _prefix, _spc, _msg, _note, ...)												\
	__CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_BOOT_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET							\
	_note __CONSOLE_ENDL _spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "								\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: " 							\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRINTF_CALLSITE_FORMAT(_sys, _spc),	\
	__VA_ARGS__, _error_description((_status)), _error_code_name((_status)) BOOT_PRINTF_CALLSITE_ARGS((_status))

/*
 * ____________________________________________________________________________
 *  Error format
 */

#define BOOT_PRINTF_ERROR_FORMAT_SUBSYS(_msg, _sys, ...)																														\
	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED "(!) ERROR: " __CONSOLE_ANSI_SEQ_BOOT_ERROR _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#define BOOT_PRINTF_ERROR_FORMAT(_msg, ...)																										\
	__CONSOLE_ANSI_SEQ_C_BRRED "(!) ERROR: " __CONSOLE_ANSI_SEQ_BOOT_ERROR _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#define BOOT_PRINTF_ERROR_STATUS_FORMAT_SUBSYS(_status, _msg, _sys, ...)												\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, ERROR, "(!) ERROR: ", "           ", _msg, _sys, __VA_ARGS__)

#define BOOT_PRINTF_ERROR_STATUS_FORMAT0_SUBSYS(_status, _msg, _sys)											\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, ERROR, "(!) ERROR: ", "           ", _msg, _sys, )

#define BOOT_PRINTF_ERROR_STATUS_FORMAT(_status, _msg, ...)													\
	BOOT_PRINTF_STATUS_FORMAT(_status, ERROR, "(!) ERROR: ", "           ", _msg, __VA_ARGS__)

#define BOOT_PRINTF_ERROR_STATUS_FORMAT0(_status, _msg)										\
	BOOT_PRINTF_STATUS_FORMAT0(_status, ERROR, "(!) ERROR: ", "           ", _msg)

#define BOOT_PRINTF_ERROR_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, _note, _sys, ...)												\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, ERROR, "(!) ERROR: ", "           ", _msg, _note, _sys, __VA_ARGS__)

#define BOOT_PRINTF_ERROR_STATUS_FORMAT_NOTE(_status, _msg, _note, ...)													\
	BOOT_PRINTF_STATUS_FORMAT_NOTE(_status, ERROR, "(!) ERROR: ", "           ", _msg, _note, __VA_ARGS__)

/*
 * ____________________________________________________________________________
 *  Warning format
 */

#define BOOT_PRINTF_WARNING_FORMAT_SUBSYS(_msg, _sys, ...)																													\
	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED "WARNING: " __CONSOLE_ANSI_SEQ_BOOT_WARNING _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#define BOOT_PRINTF_WARNING_FORMAT0_SUBSYS(_msg, _sys)	\
	BOOT_PRINTF_WARNING_FORMAT_SUBSYS(_msg, _sys, )

#define BOOT_PRINTF_WARNING_FORMAT(_msg, ...)																														\
	__CONSOLE_ANSI_SEQ_C_BRRED "WARNING: " __CONSOLE_ANSI_SEQ_BOOT_WARNING _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL, __VA_ARGS__		\

#define BOOT_PRINTF_WARNING_FORMAT0(_msg)		\
	BOOT_PRINTF_WARNING_FORMAT(_msg, )

#define BOOT_PRINTF_WARNING_STATUS_FORMAT_SUBSYS(_status, _msg, _sys, ...)												\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, WARNING, "WARNING: ", "         ", _msg, _sys, __VA_ARGS__)

#define BOOT_PRINTF_WARNING_STATUS_FORMAT0_SUBSYS(_status, _msg, _sys)									\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, WARNING, "WARNING: ", "         ", _msg, _sys, )

#define BOOT_PRINTF_WARNING_STATUS_FORMAT(_status, _msg, ...)												\
	BOOT_PRINTF_STATUS_FORMAT(_status, WARNING, "WARNING: ", "         ", _msg, __VA_ARGS__)

#define BOOT_PRINTF_WARNING_STATUS_FORMAT0(_status, _msg)													\
	BOOT_PRINTF_STATUS_FORMAT(_status, WARNING, "WARNING: ", "         ", _msg, )

#define BOOT_PRINTF_WARNING_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, _note, _sys, ...)												\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, WARNING, "WARNING: ", "         ", _msg, _note, _sys, __VA_ARGS__)

#define BOOT_PRINTF_WARNING_STATUS_FORMAT_NOTE(_status, _msg, _note, ...)												\
	BOOT_PRINTF_STATUS_FORMAT_NOTE(_status, WARNING, "WARNING: ", "         ", _msg, _note, __VA_ARGS__)

/*
 * ____________________________________________________________________________
 *  Critical format
 */

#define BOOT_PRINTF_CRITICAL_FORMAT_SUBSYS(_msg, _sys, ...)																															\
	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED "(!!!) CRITICAL " __CONSOLE_ANSI_SEQ_BOOT_CRITICAL _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#define BOOT_PRINTF_CRITICAL_FORMAT(_msg, ...)																												\
	__CONSOLE_ANSI_SEQ_C_BRRED "(!!!) CRITICAL " __CONSOLE_ANSI_SEQ_BOOT_CRITICAL _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#define BOOT_PRINTF_CRITICAL_STATUS_FORMAT_SUBSYS(_status, _msg, _sys, ...)																\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, _sys, __VA_ARGS__)

#define BOOT_PRINTF_CRITICAL_STATUS_FORMAT(_status, _msg, ...)																\
	BOOT_PRINTF_STATUS_FORMAT(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, __VA_ARGS__)

#define BOOT_PRINTF_CRITICAL_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, _note, _sys, ...)																\
	BOOT_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, _note, _sys, __VA_ARGS__)

#define BOOT_PRINTF_CRITICAL_STATUS_FORMAT_NOTE(_status, _msg, _note, ...)																\
	BOOT_PRINTF_STATUS_FORMAT_NOTE(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, _note, __VA_ARGS__)

/*
 * ____________________________________________________________________________
 *  Info format
 */

#define BOOT_PRINTF_INFO_FORMAT_SUBSYS(_msg, _sys, ...)																											\
	BOOT_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRBLUE "(i) " __CONSOLE_ANSI_SEQ_BOOT_INFO _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#define BOOT_PRINTF_INFO_FORMAT(_msg, ...)																								\
	__CONSOLE_ANSI_SEQ_C_BRBLUE "(i) " __CONSOLE_ANSI_SEQ_BOOT_INFO _msg __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,	\
	__VA_ARGS__

#ifndef __ASSEMBLY__

static inline int boot_vprintf (int level, const char* fmt, va_list args);
static inline int boot_printf (int level, const char* fmt, ...);
static inline int boot_puts (int level, const char* text);
static inline int boot_putc (int level, char ch);

static inline int boot_printf_normal (const char* fmt, ...);
static inline int boot_printf_warning (const char* fmt, ...);
static inline int boot_printf_error (const char* fmt, ...);
static inline int boot_printf_critical (const char* fmt, ...);
static inline int boot_printf_verbose (const char* fmt, ...);
static inline int boot_printf_debug (const char* fmt, ...);

static inline int boot_vprintf_normal (const char* fmt, va_list args);
static inline int boot_vprintf_warning (const char* fmt, va_list args);
static inline int boot_vprintf_error (const char* fmt, va_list args);
static inline int boot_vprintf_critical (const char* fmt, va_list args);
static inline int boot_vprintf_verbose (const char* fmt, va_list args);
static inline int boot_vprintf_debug (const char* fmt, va_list args);

static inline int boot_puts_normal (const char* text);
static inline int boot_puts_warning (const char* text);
static inline int boot_puts_error (const char* text);
static inline int boot_puts_critical (const char* text);
static inline int boot_puts_verbose (const char* text);
static inline int boot_puts_debug (const char* text);

static inline void boot_print_activating_system_processors (int level, const char* prefix);
static inline void boot_print_initializing_system_processors (int level, const char* prefix);
static inline void boot_print_system_processors_activated (int level, const char* prefix);

static inline int boot_vprintf (int level, const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, level, fmt, args);
}

static inline int boot_printf (int level, const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(level, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_puts (int level, const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, level, text);
}

static inline int boot_putc (int level, char ch)
{
	return syslog_putc(__sys_system_resources.system_logger, level, ch);
}

static inline int boot_printf_normal (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_NORMAL, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_printf_warning (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_NORMAL, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_printf_error (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_ERROR, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_printf_critical (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_CRITICAL, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_printf_info (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_INFO, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_printf_verbose (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_VERBOSE, fmt, args);
	va_end(args);

	return result;
}

static inline int boot_printf_debug (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = boot_vprintf(BOOTLOG_LEVEL_DEBUG, fmt, args);
	debug_printf_vargs(fmt, args);
	va_end(args);

	return result;
}

static inline int boot_vprintf_normal (const char* fmt, va_list args)
{
	return boot_vprintf(BOOTLOG_LEVEL_NORMAL, fmt, args);
}

static inline int boot_vprintf_warning (const char* fmt, va_list args)
{
	return boot_vprintf(BOOTLOG_LEVEL_WARNING, fmt, args);
}

static inline int boot_vprintf_error (const char* fmt, va_list args)
{
	return boot_vprintf(BOOTLOG_LEVEL_ERROR, fmt, args);
}

static inline int boot_vprintf_critical (const char* fmt, va_list args)
{
	return boot_vprintf(BOOTLOG_LEVEL_CRITICAL, fmt, args);
}

static inline int boot_vprintf_verbose (const char* fmt, va_list args)
{
	return boot_vprintf(BOOTLOG_LEVEL_VERBOSE, fmt, args);
}

static inline int boot_vprintf_debug (const char* fmt, va_list args)
{
	return boot_vprintf(BOOTLOG_LEVEL_DEBUG, fmt, args);
}

static inline int boot_puts_normal (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_NORMAL, text);
}

static inline int boot_puts_warning (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_WARNING, text);
}

static inline int boot_puts_error (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_ERROR, text);
}

static inline int boot_puts_critical (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_WARNING, text);
}

static inline int boot_puts_info (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_INFO, text);
}

static inline int boot_puts_verbose (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_VERBOSE, text);
}

static inline int boot_puts_debug (const char *const text)
{
	return boot_puts(BOOTLOG_LEVEL_DEBUG, text);
}

static inline void
boot_print_activating_system_processors (int level, const char *const prefix)
{
	boot_printf(level, "%s" __CONSOLE_ANSI_SEQ_C_BRYELLOW "Booting and activating the host system processors -- " __CONSOLE_ENDL
		__CONSOLE_ANSI_SEQ_RESET, prefix);
}

static inline void
boot_print_system_processors_activated (int level, const char *const prefix)
{
	unsigned int cpu_idx;

	boot_printf(level, "%s" __CONSOLE_ANSI_SEQ_C_BRWHITE "Activated a total of %'u host system processors - cpu_idxs=[",
		prefix, __sys_system_parameters.nr_lCPUs);

	for_each_cpu_index_in_mask (cpu_idx, *__sys_processors_mask) {
		const unsigned int last_cpu_idx = cpumask_ffz_from_idx(__sys_processors_mask, cpu_idx) - 1;
		if ( last_cpu_idx > cpu_idx ) {
			if ( last_cpu_idx < __sys_system_parameters.nr_lCPUs - 1 )
				boot_printf(level, "%u-%u, ", cpu_idx, last_cpu_idx);
			else
				boot_printf(level, "%u-%u", cpu_idx, last_cpu_idx);
			cpu_idx = last_cpu_idx;
		} else {
			if ( last_cpu_idx < __sys_system_parameters.nr_lCPUs - 1 )
				boot_printf(level, "%u, ", cpu_idx);
			else
				boot_printf(level, "%u", cpu_idx);
		}
	}

	boot_printf(level, "]." __CONSOLE_ENDL __CONSOLE_ANSI_SEQ_RESET);
}

static inline void
boot_print_initializing_system_processors (int level, const char *const prefix)
{
	boot_printf(level, "%s" __CONSOLE_ANSI_SEQ_C_BRYELLOW "Initializing and configuring the host processor%s -- " __CONSOLE_ENDL
					__CONSOLE_ANSI_SEQ_RESET, prefix, (__sys_system_parameters.nr_lCPUs > 1) ? "s" : "");
}

static inline void
boot_print_system_processors_initialized (int level, const char *const prefix)
{
	unsigned int cpu_idx;

	boot_printf(level, "%s" __CONSOLE_ANSI_SEQ_C_BRWHITE "Initialization of the host processor%s - cpu_idx%s=[" __CONSOLE_ANSI_SEQ_RESET,
		prefix,
		__sys_system_parameters.nr_lCPUs > 1 ? "s" : "", __sys_system_parameters.nr_lCPUs > 1 ? "s" : "",
		__sys_system_parameters.nr_lCPUs);

	for_each_cpu_index_in_mask (cpu_idx, *__sys_online_processors_mask) {
		const unsigned int last_cpu_idx = cpumask_ffz_from_idx(__sys_online_processors_mask, cpu_idx) - 1;
		if ( last_cpu_idx > cpu_idx ) {
			if ( last_cpu_idx < __sys_system_parameters.nr_lCPUs - 1 )
				boot_printf(level, __CONSOLE_ANSI_SEQ_C_BRWHITE "%u-%u, " __CONSOLE_ANSI_SEQ_RESET, cpu_idx, last_cpu_idx);
			else
				boot_printf(level, __CONSOLE_ANSI_SEQ_C_BRWHITE "%u-%u" __CONSOLE_ANSI_SEQ_RESET, cpu_idx, last_cpu_idx);
			cpu_idx = last_cpu_idx;
		} else {
			if ( last_cpu_idx < __sys_system_parameters.nr_lCPUs - 1 )
				boot_printf(level, __CONSOLE_ANSI_SEQ_C_BRWHITE "%u, " __CONSOLE_ANSI_SEQ_RESET, cpu_idx);
			else
				boot_printf(level, __CONSOLE_ANSI_SEQ_C_BRWHITE "%u" __CONSOLE_ANSI_SEQ_RESET, cpu_idx);
		}
	}

	boot_printf(level, __CONSOLE_ANSI_SEQ_C_BRWHITE "] - Completed successfully." __CONSOLE_ENDL __CONSOLE_ANSI_SEQ_RESET);
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BOOT_PRINT_H__ */
