
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    syslogger.h                                                                     **
 **  Description: Header file for the kernel logger subsystem.                                    **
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

#if !defined ( __SYBSILONII_SYSTEM_LOGGER_H__ )
#define __SYBSILONII_SYSTEM_LOGGER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <stdarg.h>
#include <system.h>
#include <system/resources.h>
#include <console.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define SYSLOG_LEVEL_SILENT		0
#define SYSLOG_LEVEL_CRITICAL		1
#define SYSLOG_LEVEL_QUIET			2
#define SYSLOG_LEVEL_ERROR			3
#define SYSLOG_LEVEL_WARNING		4
#define SYSLOG_LEVEL_NORMAL		5
#define SYSLOG_LEVEL_VERBOSE		6
#define SYSLOG_LEVEL_INFO			7
#define SYSLOG_LEVEL_DEBUG			8
#define SYSLOG_LEVEL_TRACE			9

#define __sys_loglevel	(__sys_system_resources.system_logger->log_level)

typedef struct system_logger {
	int	log_level;
} system_logger_t;

extern int syslog_vprintf (const system_logger_t* logger, int log_level, const char* fmt, va_list ap);
extern int syslog_printf (const system_logger_t* logger, int log_level, const char* fmt, ...);
extern int syslog_vprintf_strreplace (const system_logger_t* logger, int log_level, const char* fmt, const char* haystack, const char* needle, va_list ap);
extern int syslog_printf_strreplace (const system_logger_t* logger, int log_level, const char* fmt, const char* haystack, const char* needle, ...);
extern int syslog_puts (const system_logger_t* logger, int log_level, const char* text);
extern int syslog_putc (const system_logger_t* logger, int log_level, char ch);

static inline int syslog_printf_normal (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_NORMAL, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_warning (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_NORMAL, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_error (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_ERROR, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_critical (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_CRITICAL, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_info (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_INFO, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_verbose (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_VERBOSE, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_debug (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_DEBUG, fmt, args);
//	debug_printf_vargs_prefix("[syslog_trace_debug]: ", fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_printf_exception (const char *const fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int result = syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_ERROR, fmt, args);
	va_end(args);

	return result;
}

static inline int syslog_vprintf_normal (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_NORMAL, fmt, args);
}

static inline int syslog_vprintf_warning (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_WARNING, fmt, args);
}

static inline int syslog_vprintf_error (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_ERROR, fmt, args);
}

static inline int syslog_vprintf_critical (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_CRITICAL, fmt, args);
}

static inline int syslog_vprintf_verbose (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_VERBOSE, fmt, args);
}

static inline int syslog_vprintf_debug (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_DEBUG, fmt, args);
}

static inline int syslog_vprintf_exception (const char* fmt, va_list args)
{
	return syslog_vprintf(__sys_system_resources.system_logger, SYSLOG_LEVEL_ERROR, fmt, args);
}

static inline int syslog_puts_normal (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_NORMAL, text);
}

static inline int syslog_puts_warning (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_WARNING, text);
}

static inline int syslog_puts_error (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_ERROR, text);
}

static inline int syslog_puts_critical (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_WARNING, text);
}

static inline int syslog_puts_info (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_INFO, text);
}

static inline int syslog_puts_verbose (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_VERBOSE, text);
}

static inline int syslog_puts_debug (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_DEBUG, text);
}

static inline int syslog_puts_exception (const char *const text)
{
	return syslog_puts(__sys_system_resources.system_logger, SYSLOG_LEVEL_ERROR, text);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_LOGGER_H__ */
