
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    printf.h                                                                        **
 **  Description: printf-style formatted output functions for kernel printouts.                   **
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

#if !defined ( __SYBSILONII_PRINTF_H__ )
#define __SYBSILONII_PRINTF_H__ __FILE__

#include <types.h>
#include <stdarg.h>
#include <console.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern int vsnprintf (char *str, size_t size, const char *fmt, va_list ap);
extern int snprintf (char *str, size_t size, const char *fmt, ...);
extern int vprintf (const char *fmt, va_list ap);
extern int printf (const char *fmt, ...);
extern int vprintf_strreplace (const char *fmt, const char* haystack, const char* needle, va_list ap);
extern int printf_strreplace (const char *fmt, const char* haystack, const char* needle, ...);
extern int puts (const char* str);
extern int putc (char ch);

#if !defined(DEBUG) && !defined(DEBUG_VERBOSE) && !defined(DEBUG_DIAGNOSTICS)
#	define ndbg_printf(fmt, ...)	printf(fmt, VA_ARGS)
#else
#	define ndbg_printf(fmt, ...)
#endif /* DEBUG */

#define __SYSINTR_HANDLER_PREFIX	"(sysirq)"
#define __HWINTR_HANDLER_PREFIX	"(hwirq)"
#define __SWINTR_HANDLER_PREFIX	"(swirq)"
#define __CTX_SWITCH_PREFIX		"(ctxswt)"

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_PRINTF_H__ */
