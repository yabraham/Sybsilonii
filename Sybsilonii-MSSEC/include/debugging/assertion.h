
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    assertion.h                                                                     **
 **  Description: The run-time and compile-time assertion facilities.                             **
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

#if !defined ( __SYBSILONII_DEBUGGING_ASSERTION_H__ )
#define __SYBSILONII_DEBUGGING_ASSERTION_H__ __FILE__

#if defined(STANDALONE)
#	include <assert.h>
#	ifndef __assert__
#		define __assert__(expr)	assert(expr)
#	endif
#elif defined(DEBUG)
#	define assert(expr) __assert__(expr, #expr, __func__, __FILE__, __LINE__)
#	define assert_loop(loop,expr) loop { __assert__(expr, #expr, __func__, __FILE__, __LINE__); }
extern int __assert__ (int expr_result, const char* expr, const char* function, const char* filename, unsigned long line);
#else
#	define assert(expr)	{;}
#	define assert_loop(loop,expr)	{;}
#endif /* STANDALONE */

#define assert_error_descriptive(expr,retval,desc,...) 															\
	{	__assert_error_descriptive__(expr, #expr, desc, __func__, __FILE__, __LINE__, __VA_ARGS__);	\
		if ( unlikely ( !(expr) ) ) return retval;	}

#define assert_bug_descriptive(expr,retval,desc,...) 														\
	__assert_bug_descriptive__(expr, #expr, desc, __func__, __FILE__, __LINE__, __VA_ARGS__)

#define assert_warning_descriptive(expr,retval,desc,...) 														\
	__assert_warning_descriptive__(expr, #expr, desc, __func__, __FILE__, __LINE__, __VA_ARGS__)

#define print_warning_message(desc,...) 														\
	__print_warning_message__("", desc, __func__, __FILE__, __LINE__, __VA_ARGS__)

#define print_error_message(desc,...) 														\
	__print_error_message__("", desc, __func__, __FILE__, __LINE__, __VA_ARGS__)

#define print_bug_message(desc,...) 														\
	__print_bug_message__("", desc, __func__, __FILE__, __LINE__, __VA_ARGS__)

extern int __assert_error_descriptive__ (int expr_result, const char* expr, const char* desc_fmt,
													  const char* function, const char* filename, unsigned long line, ...);

extern int __assert_warning_descriptive__ (int expr_result, const char* expr, const char* desc_fmt,
														 const char* function, const char* filename, unsigned long line, ...);

extern int __assert_bug_descriptive__ (int expr_result, const char* expr, const char* desc_fmt,
													const char* function, const char* filename, unsigned long line, ...);

extern void
__print_warning_message__ (const char* expr, const char* desc_fmt,
									const char* function, const char* filename, unsigned long line, ...);

extern void
__print_error_message__ (const char* expr, const char* desc_fmt,
								 const char* function, const char* filename, unsigned long line, ...);

extern void
__print_bug_message__ (const char* expr, const char* desc_fmt,
							  const char* function, const char* filename, unsigned long line, ...);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DEBUGGING_ASSERTION_H__ */
