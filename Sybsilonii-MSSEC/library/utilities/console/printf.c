
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    printf.c                                                                        **
 **  Description: String manipulation and formatting (e.g. strncpy, strncat) functions for boot.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2001-2004 Jakub Jermar
 * Copyright © 2006 Josef Cejka
 * Copyright © 2009 Martin Decky
 * Copyright © 2017-2026 Yaniv Abraham-Rabinovitch
 *
 * Modified by Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * - Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 * - Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 * - The name of the author may not be used to endorse or promote products
 *   derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR “AS IS” AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <printf.h>
#include <string.h>
#include <stdarg.h>
#include <cache.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <library/bitmap.h>
#include <debug/debug_trace_print.h>
#include <utilities/humanize_number.h>
#include <utilities/bitsop_doz_max_min.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern int vsnprintf (char *buffer, size_t size, const char *fmt, va_list ap);
extern int snprintf (char* buffer, size_t size, const char *fmt, ...);
extern int vprintf (const char *fmt, va_list ap);
extern int printf (const char *fmt, ...);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static char alignas(__sys_PAGE_SIZE) prbuffer[__sys_PAGE_SIZE];

extern int
vprintf (const char *fmt, va_list ap)
{
	int retval = vsnprintf(prbuffer, sizeof(prbuffer), fmt, ap);
	puts(prbuffer);
	return retval;
}

extern int
printf (const char *fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int retval = vprintf(fmt, args);
	va_end(args);

	return retval;
}

extern int
vprintf_strreplace (const char *fmt, const char* haystack, const char* needle, va_list ap)
{
	int retval = vsnprintf(prbuffer, sizeof(prbuffer), fmt, ap);
	strnreplace(prbuffer, sizeof(prbuffer), haystack, needle);
	puts(prbuffer);
	return retval;
}

extern int
printf_strreplace (const char *fmt, const char* haystack, const char* needle, ...)
{
	va_list args;

	va_start(args, needle);
	int retval = vprintf_strreplace(fmt, haystack, needle, args);
	va_end(args);

	return retval;
}

#if 0
extern int
putc (const char ch)
{
	char prbuffer[1];

	printf_buffer_t data = {
		.buffer	= prbuffer,
		.length	= 0,
		.size		= sizeof(prbuffer),
	};

	return printf_putchar(ch, &data);
}
#endif

extern int
fprintf (int channel, const char *fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int retval = vprintf(fmt, args);
	va_end(args);

	return retval;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
