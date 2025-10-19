
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    wchar.h                                                                         **
 **  Description: This header file pulls the target system's wchar.h file.                        **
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

#if !defined ( __SYBSILONII_SYSTEM_TYPES_WCHAR_H__ )
#define __SYBSILONII_SYSTEM_TYPES_WCHAR_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <types/size.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef int wchar_t;

/* Copy at most @len wide-characters from @src to @dest.  */
extern wchar_t* wcsncpy (wchar_t* dest, const wchar_t* src, size_t len);
/* Append at most @len wide-characters from @src to @dest. */
extern wchar_t* wcsncat (wchar_t* dest, const wchar_t* src, size_t len);
/* Compare two wide-character strings mostly @len in length. */
extern int wcsncmp (const wchar_t* wcs1, const wchar_t* wcs2, size_t len);
/* Compare two wide-character strings mostly @len in length ignoring case. */
extern int wcsncasecmp (const wchar_t* wcs1, const wchar_t* wcs2, size_t len);
/* Duplicate @wstr by allocate a new wide-character string buffer and copy @wstr into it. */
extern wchar_t* wcsdup (const wchar_t* wcs);
/* Release the memory of @wcs previously allocated by wcsdup(). */
extern wchar_t* wcsfree (const wchar_t* wcs);
/* Find the first occurence of the wide character @wc in wide string @wcs. */
extern wchar_t wcschr(const wchar_t* wcs, wchar_t wc);
/* Find the last occurence of the wide character @wc in the wide string @wcs. */
extern wchar_t wcsrchr(const wchar_t* wcs, wchar_t wc);

#ifndef WCHAR_MIN
#	define WCHAR_MIN ((wchar_t)0)
#endif

#ifndef WCHAR_MAX
#	define WCHAR_MAX ((wchar_t)-1)
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_TYPES_WCHAR_H__ */
