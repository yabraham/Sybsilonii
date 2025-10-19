
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    debug_trace_print.h                                                             **
 **  Description: Debugging tracing print functions and macros.                                   **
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

#if !defined ( __SYBSILONII_SYS_DEBUG_TRACE_PRINT_H__ )
#define __SYBSILONII_SYS_DEBUG_TRACE_PRINT_H__ __FILE__

#include <printf.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_FUNCTION_TRACE_LOG_TAG
#	define __FUNCTION_TRACE_LOG_TAG CONFIG_FUNCTION_TRACE_LOG_TAG
#else
#	define __FUNCTION_TRACE_LOG_TAG	"[TRACE] "
#endif /* CONFIG_FUNCTION_TRACE_LOG_TAG */

#if defined(CONFIG_ENABLE_FUNCTION_TRACES)

#	define debug_printf_function_trace0()							kernel_print
#	define debug_printf_function_output_trace0()					kernel_print
#	define debug_printf_function_trace(format, ...)				kernel_print
#	define debug_printf_function_output_trace(format, ...)	kernel_print
#	define debug_printf_trace(format, ...) 						kernel_print
#	define debug_printf_trace0(msg)									kernel_print
#	define debug_printf_trace_if(cond,statement)					if ( cond ) { statement; }
#	define debug_puts_trace(msg) 										kernel_puts

#elif defined(FUNCTION_TRACE)

#	ifdef STANDALONE
#		include <stdlib.h>
#		include <stdio.h>
#	else
extern int printf(const char *format, ...);
#	endif

#	define debug_printf_function_trace0() \
		printf(__FUNCTION_TRACE_LOG_TAG "Function ‘%s’ called defined in file ‘%s’ line %u." __CONSOLE_ENDL, __func__, __FILE__, __LINE__)

#	define debug_printf_function_output_trace0(output_format, ...) \
		printf("%s(void)=[" output_format "]." __CONSOLE_ENDL, __func__, __VA_ARGS__)

#	define debug_printf_function_trace(format, ...) \
		printf(__FUNCTION_TRACE_LOG_TAG "Function ‘%s’ called with arguments (" format ") defined in file ‘%s’ line %u." __CONSOLE_ENDL, __func__, __VA_ARGS__, __FILE__,  __LINE__)

#	define debug_printf_function_output_trace(format, output_format, ...) \
		printf("%s(" format ")=[" output_format "]." __CONSOLE_ENDL, __func__, __VA_ARGS__)

#	define debug_printf_vargs(format, vargs)	\
		printf("%s: ", __func__);					\
		vprintf(format, vargs);						\
		printf(__CONSOLE_ENDL);

#	define debug_printf_trace(format, ...) 						\
		printf("%s: " format __CONSOLE_ENDL, __func__, __VA_ARGS__)

#	define debug_printf_trace0(msg) \
		printf("%s: %s" __CONSOLE_ENDL, __func__, msg)

#	define debug_printf(format, ...) \
		printf(format, __VA_ARGS__)

#	define debug_printf_trace_if(cond,statement)	if ( cond ) { statement; }

#	define debug_puts_trace(msg) debug_printf_trace0(msg)

#else

#	define debug_printf_function_trace0()												{;}
#	define debug_printf_function_output_trace0(output_format, ...)				{;}
#	define debug_printf_function_trace(format, ...)									{;}
#	define debug_printf_function_output_trace(format, output_format, ...)	{;}
#	define debug_printf_vargs(format, vargs)											{;}
#	define debug_printf_trace(format, ...)												{;}
#	define debug_printf_trace0(msg)														{;}
#	define debug_printf(format, ...)														{;}
#	define debug_printf_trace_if(cond, statement)									{;}
#	define debug_puts_trace(msg)															{;}

#endif /* CONFIG_ENABLE_FUNCTION_TRACES */

#ifdef DEBUG_VERBOSE

#	define debugv_printf_function_trace0			debug_printf_function_trace0
#	define debugv_printf_function_output_trace0	debug_printf_function_output_trace0
#	define debugv_printf_function_trace				debug_printf_function_trace
#	define debugv_printf_function_output_trace	debug_printf_function_output_trace
#	define debugv_printf_trace							debug_printf_trace
#	define debugv_printf_trace0						debug_printf_trace0
#	define debugv_printf									debug_printf
#	define debugv_puts_trace							debug_puts_trace

#else

#	define debugv_printf_function_trace0()							{;}
#	define debugv_printf_function_output_trace0()				{;}
#	define debugv_printf_function_trace(format, ...)			{;}
#	define debugv_printf_function_output_trace(format, ...)	{;}
#	define debugv_printf_trace(format, ...)						{;}
#	define debugv_printf_trace0(msg)									{;}
#	define debugv_printf(format, ...)								{;}
#	define debugv_puts_trace(_str)									{;}

#endif /* DEBUG_VERBOSE */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_DEBUG_TRACE_PRINT_H__ */
