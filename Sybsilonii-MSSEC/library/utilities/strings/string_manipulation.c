
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string_manipulation.c                                                           **
 **  Description: Utility functions for converting between strings and integers.                  **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <string.h>
#include <ctype.h>
#include <assertion.h>

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name      : match_string
 * Description        : Search a character string table for a matching string.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters         : @table        - The table of character strings to search.
 *                    : @table_size   - The number of strings in the table @table.
 *                    : @str_to_match - The string to look for.
 * ---------------------------------------------------------------------------------------------------------
 * Return             : The pointer to the table's string found or NULL if no match was found.
 ***********************************************************************************************************/

extern const char*
match_string (const char *const * table, size_t tab_size, const char* str_to_match)
{
#if 0
	for ( size_t index = 0; index < tab_size; ++index ) {
		const char *const s = table[index];
		if ( s == NULL ) break;
		if ( strcmp(s, str_to_match) == 0 ) return s;
	}
#endif
	return NULL;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : strip_string_consecutive_whitespaces
 * Description   : Remove all more than one consecutive whitespace in a string.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @string - The string to strip consecutive whitespaces of.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : The pointer to the string manipulated (@string).
 ***********************************************************************************************************/

extern char*
strip_string_consecutive_whitespaces (char *const string)
{
	unsigned int str_len = strnlen(string, 255);
	char* str_i = string;

	while ( str_len-- > 1 && *str_i != '\0' && *(str_i + 1) != '\0' ) {

		char *const strp = str_i + 1;

		while ( str_len-- > 1 && isspace(*str_i) && isspace(*(str_i + 1)) && *str_i != '\0' )
			str_i++;

		memmove(strp, str_i + 1, str_i - string - 1);
		str_i++;
	}

	return string;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : strip_leading_space
 *******************************************************************************************************/

#if !defined(__ARCH_HAS_STRIP_LEADING_SPACE_SUPPORT__) && !defined(__COMPILER_HAS_BUILTIN_STRIP_LEADING_SPACE_FUNCTION__)
extern char* strip_leading_space (char* string, size_t maxlen)
{
	function_precondition ( string != NULL );
	function_precondition ( maxlen > 0 );

	size_t idx = 0;

	while ( idx++ < maxlen && isspace(*string) )
		string++;

	return string;
}
#endif /* !__ARCH_HAS_STRIP_LEADING_SPACE_SUPPORT__ && !__COMPILER_HAS_BUILTIN_STRIP_LEADING_SPACE_FUNCTION__ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : strip_trailing_space
 *******************************************************************************************************/

#if !defined(__ARCH_HAS_STRIP_TRAILING_SPACE_SUPPORT__) && !defined(__COMPILER_HAS_BUILTIN_STRIP_TRAILING_SPACE_FUNCTION__)
extern char* strip_trailing_space (char* string, size_t maxlen)
{
	function_precondition ( string != NULL );
	function_precondition ( maxlen > 0 );

	size_t str_len = strnlen(string, maxlen);

	while ( str_len > 0 && isspace(*(string + (str_len - 1))) )
		str_len--;

	string[str_len] = '\0';

	return string;
}
#endif /* !__ARCH_HAS_STRIP_TRAILING_SPACE_SUPPORT__ && !__COMPILER_HAS_BUILTIN_STRIP_TRAILING_SPACE_FUNCTION__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
