
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string_integer_conversion.h                                                     **
 **  Description: Utility functions for converting between strings and integers.                  **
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

#if !defined ( __SYBSILONII_UTILITIES_STRING_INTEGER_CONVERSION_H__ )
#define __SYBSILONII_UTILITIES_STRING_INTEGER_CONVERSION_H__ __FILE__

#include <types.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* Convert character strings into integers */
/* --------------------------------------------------------------------------------------------------- */

static inline int string_to_int (const char* str, unsigned char base);
/*
static inline unsigned int string_to_uint (const char* str, unsigned char base, unsigned int* result);
static inline long string_to_long (const char* str, unsigned char base, long* result);
static inline unsigned long string_to_ulong (const char* str, unsigned char base, unsigned long* result);
static inline long long string_to_longlong (const char* str, unsigned char base, long long* result);
static inline unsigned long long string_to_ulonglong (const char* str, unsigned char base, unsigned long long* result);

#define strtoi		string_to_int
#define strtoui	string_to_uint
#define strtol		string_to_long
#define strtoul	string_to_ulong
#define strtoll	string_to_longlong
#define strtoull	string_to_ulonglong
*/

extern const char* string_parse_integer_format (const char* str, unsigned char* base, bool* neg);
extern long string_parse_integer (const char* str, unsigned char base, long *const resultp);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name      : string_to_int / _uint / _long / _ulong / _longlong / _ulonglong
 * ---------------------------------------------------------------------------------------------------------
 * Description        : Convert the initial part of a character string to an integer according to a given
 *                      number base.
 * ---------------------------------------------------------------------------------------------------------
 * Input              : @str  - The reference (pointer) to the character string to convert.
 *                    : @base - The number base, must be [2,36] or the special value 0.
 * Output             : The result of the conversion, unless the value would underflow or overflow.
 ***********************************************************************************************************/

static inline int
string_to_int (const char* str, unsigned char base)
{
	assert ( str != NULL );
	return string_parse_integer(str, base, NULL);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_STRING_INTEGER_CONVERSION_H__ */
