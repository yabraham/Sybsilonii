
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.c                                                                        **
 **  Description: Memory manipulation (e.g. memcpy, memmove) functions for boot time init.        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 "Architectures Software Developer's Manual":     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The "Intel 64 and IA-32 Architectures Software Developer's Manual", Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The "Intel and IA-32 Architectures Software Developer's Manual", Volumes 2A, 2B, 2C & 2D,    **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The "Intel 64 and IA-32 Architectures Software Developer's Manual", Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include <utilities/bitsop_ffs_fls.h>
#include <utilities/bitsop_doz_max_min.h>
#include <utilities/function_macros.h>
#include <debugging.h>
#include <debug/debug_trace_print.h>
#include <memory_allocator.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : strnreplace
 * Description   : Remove all more than one consecutive whitespace in a string.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @string - The string to strip consecutive whitespaces of.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : The pointer to the string manipulated (@string).
 ***********************************************************************************************************/

#if !defined(__ARCH_HAS_STRNREPLACE_SUPPORT__) && !defined(__COMPILER_HAS_BUILTIN_STRNREPLACE_FUNCTION__)
static inline void strnreplace_forwards (char* string, size_t size, const char *const haystack, const char *const needle,
													  size_t strlen_string, const size_t strlen_haystack, const size_t strlen_needle);
static inline void strnreplace_backwards (char* string, size_t size, const char *const haystack, const char *const needle,
														size_t strlen_string, size_t strlen_haystack, size_t strlen_needle);

extern char *
strnreplace (char* string, const size_t size, const char *const haystack, const char *const needle)
{
	debugv_printf_function_trace("string=%p,size=%zu,haystack=%p,needle=%p", string, size, haystack, needle);

	function_precondition ( string != NULL );
	function_precondition ( size > 0 );
	function_precondition ( haystack != NULL );
	function_precondition ( needle != NULL );

	const size_t strlen_string = strnlen(string, size);
	const size_t strlen_haystack = strnlen(haystack, 255);
	const size_t strlen_needle = strnlen(needle, 255);

	if ( strlen_string == 0 || strlen_haystack == 0 || strlen_needle == 0 )
		return string;

	if ( strlen_haystack < strlen_needle )
		strnreplace_backwards(string, size, haystack, needle, strlen_string, strlen_haystack, strlen_needle);
	else
		strnreplace_forwards(string, size, haystack, needle, strlen_string, strlen_haystack, strlen_needle);

	return string;
}

static inline void
strnreplace_forwards (char* string, size_t size, const char *const haystack, const char *const needle,
							 size_t strlen_string, const size_t strlen_haystack, const size_t strlen_needle)
{
	debugv_printf_function_trace("string=%p,size=%zu,haystack=%p,needle=%p,strlen_string=%zu,strlen_haystack=%zu,strlen_needle=%zu",
		string, size, haystack, needle, strlen_string, strlen_haystack, strlen_needle);

	function_precondition ( string != NULL );
	function_precondition ( size > 0 );
	function_precondition ( haystack != NULL );
	function_precondition ( needle != NULL );
	function_precondition ( strlen_string > 0 );
	function_precondition ( strlen_haystack >= strlen_needle );

	char *const string_end = &string[strlen_string];

	char* next_string =
		string = strnstr(string, haystack, size);

	while ( string != NULL && size > 0 ) {

		memcpy(string, needle, strlen_needle);

		string += strlen_needle;
		if ( size <= strlen_needle )
			break;
		size -= strlen_needle;

		const char *const last_string = next_string + strlen_haystack;
		next_string = strnstr(last_string, haystack, size);

		if ( next_string != NULL ) {
			const size_t diff = next_string - last_string;

			if ( size <= diff )
				break;
			size -= min(size, diff);

			memcpy(string, last_string, diff);
			string += diff;
		} else {
			const size_t diff = string_end - last_string + 1;
			if ( size <= diff )
				break;
			size -= diff;
			memcpy(string, last_string, string_end - last_string + 1);
			break;
		}
	}
}

static inline void
strnreplace_backwards (char* string, size_t size, const char *const haystack, const char *const needle,
							  const size_t strlen_string, const size_t strlen_haystack, const size_t strlen_needle)
{
	debugv_printf_function_trace("string=%p,size=%zu,haystack=%p,needle=%p,strlen_string=%zu,strlen_haystack=%zu,strlen_needle=%zu",
		string, size, haystack, needle, strlen_string, strlen_haystack, strlen_needle);

	function_precondition ( string != NULL );
	function_precondition ( size > 0 );
	function_precondition ( haystack != NULL );
	function_precondition ( needle != NULL );
	function_precondition ( strlen_haystack > 0 );
	function_precondition ( strlen_needle > strlen_haystack );

	char *const string_original = string;
	const size_t len_diff = strlen_needle - strlen_haystack;
	size_t start_offset = 0;

	while ( (string = strnstr(string, haystack, size)) != NULL ) {
		string += strlen_haystack;
		start_offset += len_diff;
	}

	if ( strlen_string - 1 + start_offset >= size )
		return;

	char* string_out = &string_original[strlen_string - 1 + start_offset];

	string = &string_original[strlen_string - 1];
	string_out[1] = '\0';

	while ( string >= string_original ) {

		const char* haystack_scan = &haystack[strlen_haystack - 1];
		const char* string_scan = string;

		size_t nlen = strlen_haystack;
		if ( size <= nlen )
			break;

		while ( string_scan >= string_original && *string_scan == *haystack_scan && nlen > 0 ) {
			string_scan--;
			haystack_scan--;
			nlen--;
		}

		assert ( size >= nlen );
		size -= nlen;

		if ( nlen == 0 ) {

			string_out -= strlen_needle - 1;

			if ( string_out < string_original )
				break;

			memcpy(string_out, needle, strlen_needle);
			string = (char *) string_scan;

			if ( --string_out < string_original )
				break;
		}

		*string_out-- = *string--;
	}
}
#endif /* !__ARCH_HAS_STRNREPLACE_SUPPORT__ && !__COMPILER_HAS_BUILTIN_STRNREPLACE_FUNCTION__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
