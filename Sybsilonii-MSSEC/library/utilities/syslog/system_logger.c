
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system_logger.c                                                                 **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <printf.h>
#include <syslogger.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

extern int
syslog_vprintf (const system_logger_t* logger, int level, const char *const fmt, va_list args)
{
	function_precondition ( logger != NULL );
	function_precondition ( fmt != NULL );

	if ( level > logger->log_level )
		return -1;

	return vprintf(fmt, args);
}

extern int
syslog_printf (const system_logger_t* logger, int level, const char *const fmt, ...)
{
	function_precondition ( logger != NULL );
	function_precondition ( fmt != NULL );

	if ( level > logger->log_level )
		return -1;

	va_list args;

	va_start(args, fmt);
	int retval = syslog_vprintf(logger, level, fmt, args);
	va_end(args);

	return retval;
}

extern int
syslog_vprintf_strreplace (const system_logger_t* logger, int level, const char* fmt,
									const char* haystack, const char* needle, va_list ap)
{
	function_precondition ( logger != NULL );
	function_precondition ( fmt != NULL );

	if ( level > logger->log_level )
		return -1;

	return vprintf_strreplace(fmt, haystack, needle, ap);
}

extern int
syslog_printf_strreplace (const system_logger_t* logger, int level, const char* fmt,
								  const char* haystack, const char* needle, ...)
{
	function_precondition ( logger != NULL );
	function_precondition ( fmt != NULL );

	if ( level > logger->log_level )
		return -1;

	va_list args;

	va_start(args, needle);
	int retval = syslog_vprintf_strreplace(logger, level, fmt, haystack, needle, args);
	va_end(args);

	return retval;
}

extern int
syslog_puts (const system_logger_t* logger, int level, const char *const text)
{
	function_precondition ( logger != NULL );
	function_precondition ( text != NULL );

	if ( level > logger->log_level )
		return -1;

	return puts(text);
}

extern int
syslog_putc (const system_logger_t* logger, int level, char ch)
{
	function_precondition ( logger != NULL );

	if ( level > logger->log_level )
		return -1;

	return putc(ch);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
