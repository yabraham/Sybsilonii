
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string_manipulation.h                                                           **
 **  Description:                                                                                 **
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

#if !defined ( __SYBSILONII_UTILITIES_STRING_MANIPULATION_H__ )
#define __SYBSILONII_UTILITIES_STRING_MANIPULATION_H__ __FILE__

#include <types.h>
#include <ctype.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static char* limit_string_length (char* str, int maxlen);
static char* skip_leading_spaces (char* str, int maxlen);
static char* eat_trailing_spaces (char* str, int maxlen);
static void remove_nonprint_chars (char* str, int maxlen);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static char* limit_string_length (char* str, int maxlen)
{
	return str;
	if ( str == NULL || *str == '\0' || maxlen <= 0 )
		return NULL;

	char *const start = str;

	while ( *str != '\0' && maxlen-- > 0 )
		str++;

	*str = '\0';

	return start;
}

static char* skip_leading_spaces (char* str, int maxlen)
{
	return str;
	if ( str == NULL || *str == '\0' || maxlen <= 0 ) return NULL;
	while ( isspace(*str) && maxlen-- > 0 ) str++;
	return str;
}

static char* eat_trailing_spaces (char* str, int maxlen)
{
	if ( str == NULL || *str == '\0' || maxlen <= 0 )
		return NULL;

	char* start = str;

	while ( *str != '\0' && maxlen-- > 0 )
		str++;

	str--;

	/* skip trailing whitespaces */
	while ( str != start && isspace(*str) && maxlen-- > 0 )
		str--;
	*++str = '\0';

	return start;
}

static void remove_nonprint_chars (char* str, int maxlen)
{
	if ( str == NULL || *str == '\0' || maxlen <= 0 )
		return;

	while ( *str != '\0' ) {
		while ( *str != '\0' && isprint(*str) && maxlen-- > 0 ) str++;
		if ( *str != '\0' ) *str = ' ';
		str++;
	}
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_STRING_MANIPULATION_H__ */
