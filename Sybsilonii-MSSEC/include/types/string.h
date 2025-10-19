
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.h                                                                        **
 **  Description: The String data type defintion.                                                 **
 **  ___________________________________________________________________________________________  **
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

#if !defined ( __SYBSILONII_SYSTEM_TYPES_STRING_H__ )
#define __SYBSILONII_SYSTEM_TYPES_STRING_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <compiler/stdkeywords.h>
#include <types/wchar.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct string {
	char alignas(long)	*	string;		/* keep this the first element so casting to char* is possible */
   unsigned int 				length;
} string_t;

typedef struct const_string {
	const char alignas(long)	*	string;	/* keep this the first element so casting to const char* is possible */
   unsigned int 						length;
} const_string_t;

#define string_init(value)									{ .string = (value), }
#define string_pointer(str)								((str).string)
#define string_get(str)										((str).string)
#define string_set(str,value)								((str).string = (value))
#define string_is_valid(str)								((str).string != NULL)
#define strings_are_same(string1,string2)				((string1).string == (string2).string)
#define strings_are_different(string1,string2)		((string1).string != (string2).string)

typedef struct unicode_string {
	wchar_t alignas(long)	*	string;		/* keep this the first element so casting to char* is possible */
   unsigned int 					length;
} unicode_string_t;

typedef struct const_unicode_string {
	const wchar_t alignas(long)	*	string;	/* keep this the first element so casting to const char* is possible */
   unsigned int 							length;
} const_unicode_string_t;

#define unicode_string_init(value)									{ .string = (value), }
#define unicode_string_pointer(str)									((str).string)
#define unicode_string_get(str)										((str).string)
#define unicode_string_set(str,value)								((str).string = (value))
#define unicode_string_is_valid(str)								((str).string != NULL)
#define unicode_strings_are_same(string1,string2)				((string1).string == (string2).string)
#define unicode_strings_are_different(string1,string2)		((string1).string != (string2).string)

/* convert from integer to comma separated number ASCII representation of the integer */
extern char* ullongtoats (unsigned long long num, char* out_buffer, unsigned int out_buffer_size);
static inline char* ulongtoats (unsigned long num, char* out_buffer, unsigned int out_buffer_size) { return ullongtoats(num, out_buffer, out_buffer_size); }
static inline char* uint32toats (uint32_t num, char* out_buffer, unsigned int out_buffer_size) { return ulongtoats(num, out_buffer, out_buffer_size); }
static inline char* uint64toats (uint64_t num, char* out_buffer, unsigned int out_buffer_size) { return ullongtoats(num, out_buffer, out_buffer_size); }

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_TYPES_STRING_H__ */
