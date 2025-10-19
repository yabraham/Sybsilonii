
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string_integer_conversion.c                                                     **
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

#include <types.h>
#include <utilities/ctype.h>
#include <utilities/string_integer_conversion.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name      : string_parse_integer_format
 * Description        : Parse a character string representing a number and decode its base and whether it
 *                      is a negative.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters         : @str  - The reference (pointer) to the character string to convert.
 *                    : @base - The number base, must be [2,36] or the special value 0.
 * Return             : The result of the conversion, unless the value would underflow or overflow.
 ***********************************************************************************************************/

extern const char*
string_parse_integer_format (register const char* str, unsigned char* base, bool* neg)
{
	assert ( str != NULL );

	while ( isspace(*str) ) str++;

	if ( str[0] == '-' ) {
		if ( neg != NULL )
			*neg = true;
		str++;
	} else if ( str[0] == '+' ) {
		if ( neg != NULL )
			*neg = false;
		str++;
	}

	if ( str[0] == '0' ) {
		if ( str[1] == 'x' || str[1] == 'X' ) {					/* prefix hexadecimal notation */
			if ( base != NULL && *base != 0 && *base < 10 )
				return NULL;
			if ( isxdigit(str[2]) ) {
				if ( base != NULL && *base == 0 ) *base = 16;
				return &str[2];
			}
		} else if ( isdigit(str[1]) ) {
			if ( base != NULL && *base == 0 ) *base = 8;
			return &str[1];
		}
	} else if ( isdigit(str[0]) ) {
		if ( base != NULL && *base == 0 ) *base = 10;
		return str;
	} /* else if ( isxdigit(str[0]) ) {
		register const char* p = str;
		while ( isxdigit(*p) ) p++;
		if ( *p == 'h' || *p == 'H' ) {							// postfix hexadecimal notation
			if ( base != NULL && *base == 0 ) *base = 16;
			return str;
		}
	}*/

	return NULL;
}

extern long
string_parse_integer (const char *const str, unsigned char base, long *const resultp)
{
	assert ( str != NULL );

	bool neg = false;
	register const char *s = string_parse_integer_format(str, &base, &neg);

	if ( s == NULL )
		return 0;

	unsigned long result = 0;

	while ( *s != '\0' ) {

		unsigned int val = 0;

		if ( isdigit(*s) ) {
			val = *s - '0';
			if ( val >= base )
				break;
		} else if ( base >= 10 && isxdigit(*s) ) {
			val = *s - 'a' + 10;
			if ( val >= base )
				break;
		} else if ( (*s == ',' && base == 10 ) || ((*s == '_' || *s == ':' ) && base > 10) ) {
			s++;
			continue;
		} else
			break;

		result = result * base + val;
		s++;
	}

	if ( neg )
		result *= -1;

	if ( resultp )
		*resultp = result;

	return result;
}

/**************************************************************************************************
 * Function Name : ullongtoats
 * Description   : This function takes an unsigned long integer and returns the string
 *                 representation of its numerical value with thousand separators
 *                 (integer to ASCII with thousand separators).
 * Parameters    : 1. num - Long unsigned integer to be converted.
 *                 2. out_buffer - String buffer where the converted number
 *                    will be stored.
 *                 3. out_buffer_size - Output buffer size.
 * Return        : Formatted string given as an argument (out_buffer).
 * Error path handling : Returns NULL on error
 * Logic         :
 * Notes         : None
 **************************************************************************************************/

extern char*
ullongtoats (unsigned long long num, char* out_buffer, unsigned int out_buffer_size)
{
	char buffer[128];

	unsigned int i, j;
	unsigned int str_len = 0;

	if ( out_buffer == NULL || out_buffer_size <= 1 )
		return NULL;

	if ( num <= 0 ) {
		out_buffer[0] = '0';
		out_buffer[1] = '\0';	/* Termination NULL */
		return out_buffer;
	}

	out_buffer[0] = '\0';		/* Termination NULL */

	i = j = 0;
	while ( num > 0 && i < (sizeof(buffer) - 1) ) {

		buffer[i++] = num % 10 + '0';		/* Assume consecutive numbers characters set (such as ASCII) */

		num /= 10;
		j++;

		if ( num > 0 ) {
			if ( j % 3 == 0 )
				buffer[i++] = ',';
		}
	}

	buffer[i] = '\0';		/* Termination NULL */
	str_len	 = i;

	/* reverse the string in buffer[] */
	for ( i = 0, j = str_len; i < (out_buffer_size - 1) && j > 0; ++i, --j )
		out_buffer[i] = buffer[j - 1];
	out_buffer[i] = '\0';	/* Termination NULL */

	return out_buffer;
}

extern unsigned int
number_of_dec_digits (unsigned long number)
{
	unsigned int n_digits = 0;
	for ( unsigned long num = number; num > 0; num /= 10 ) ++n_digits;
	for ( unsigned long num = number / 1000; num > 0; num /= 1000 ) ++n_digits;
	return n_digits;
}

extern unsigned int
number_of_hex_digits (unsigned long number)
{
	unsigned int n_digits = 0;
	for ( unsigned long num = number; num > 0; num >>= 4 ) ++n_digits;
#if 0
	/* for including hex groupings */
	for ( unsigned long num = number >> 16; num > 0; num >>= 16 ) ++n_digits;
#endif
	return n_digits;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
