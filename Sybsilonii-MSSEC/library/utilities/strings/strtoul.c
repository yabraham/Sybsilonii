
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

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function name : strtoul
 * Description   : Convert a @string to an unsigned long integer of @base.
 * Notes         : If endptr is not NULL, strtoul() stores the address of the first invalid character in *endptr.
 *********************************************************************************************************************/

#ifdef __ARCH_HAS_STRTOUL_SUPPORT__
#  define strtoul __arch_strtoul
#elif defined(__COMPILER_HAS_BUILTIN_STRTOUL_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRTOUL__)
#	define strtoul __compiler_builtin_strtoul
#else
#	undef __COMPILER_HAS_BUILTIN_STRTOUL_FUNCTION__
extern unsigned long
strtoul (const char* string, char** endptr, unsigned int base)
{
	unsigned int converted = 0;
	unsigned int index;

	const char *const string_start = string;

	unsigned int return_value = 0;
	int sign = 0, error = 0;

	/*
	* Save the value of the pointer to the buffer's first
	* character, save the current errno value, and then
	* skip over any white space in the buffer:
	*/
	while ( isspace (*string) )
		++string;

	/*
	* The buffer may contain an optional plus or minus sign.
	* If it does, then skip over it but remember what is was:
	*/
	if ( *string == '-' ) {
		sign = 1;
		++string;
	} else if ( *string == '+' ) {
		++string;
		sign = 0;
	}

	/*
	* If the input parameter base is zero, then we need to
	* determine if it is octal, decimal, or hexadecimal:
	*/
	if ( base == 0 ) {
		if ( *string == '0' ) {
			if ( *++string == 'x' || *string == 'X' ) {
				base = 16;
				++string;
			} else {
				base = 8;
			}
		} else {
			base = 10;
		}
	} else if ( base < 2 || base > 36 ) {
		/*
		* The specified base parameter is not in the domain of
		* this function:
		*/
		goto done;
	}

	/*
	* For octal and hexadecimal bases, skip over the leading
	* 0 or 0x, if they are present.
	*/
	if ( base == 8 && *string == '0' )
		string++;

	if ( base == 16 && *string == '0' && (*++string == 'x' || *string == 'X') )
		string++;

	/*
	* Main loop: convert the string to an unsigned long:
	*/
	while ( *string ) {
		if ( isdigit (*string) ) {
			index = (unsigned int) ((unsigned char) *string - '0');
		} else {
			index = (unsigned int) toupper(*string);
			if (isupper (index))
				index = index - 'A' + 10;
			else
				goto done;
		}

		if ( index >= base )
			goto done;

		/*
		* Check to see if value is out of range:
		*/

		if ( return_value > ((((unsigned int)(~0u)) - (unsigned int) index) / (unsigned int) base) ) {
			error = 1;
			return_value = 0;	/* reset */
		} else {
			return_value *= base;
			return_value += index;
			converted = 1;
		}

		++string;
	}

done:
	/*
	* If appropriate, update the caller's pointer to the next
	* unconverted character in the buffer.
	*/
	if ( endptr ) {
		if ( converted == 0 && return_value == 0 && string != NULL )
			*endptr = (char *) string_start;
		else
			*endptr = (char *) string;
	}

	if ( error )
		return_value = ~0u;

	/*
	* If a minus sign was present, then "the conversion is negated":
	*/
	if ( sign )
		return_value = (~0u - return_value) + 1;

	return return_value;
}
#endif /* __ARCH_HAS_STRTOUL_SUPPORT__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
