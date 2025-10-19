
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.c                                                                        **
 **  Description: Memory manipulation (e.g. memcpy, memmove) functions for boot time init.        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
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
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include "../include/string.h"

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : strncmp
 *******************************************************************************************************/

extern int
strncmp (const char* str1, const char* str2, size_t len)
{
	while ( len-- > 0 && *str1 != '\0' && *str2 != '\0' ) {
		if ( *str1 != *str2 )
			return *str1 - *str2;
		str1++;
		str2++;
	}
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : strncpy
 * Notes         : Destination string (2nd paramter) must point to an allocated memory of at least n
 *                 bytes in size (in other words, memory is not allocated to hold the destination.)
 *******************************************************************************************************/

extern char*
strncpy (char* dest, const char* src, size_t len)
{
	char *const desthk = dest;

	while ( len-- > 0 && (*dest++ = *src++) != '\0' );
	dest[len] = '\0';

	return desthk;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : strnlen
 *******************************************************************************************************/

extern size_t
strnlen (const char* str, size_t len)
{
	const char *const pstr = str;
	while ( *str++ != '\0' && len-- > 0 );
	return str - pstr - 1;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : memmove
 * Notes         : The memory areas can overlap.
 *******************************************************************************************************/

extern void*
memmove (void* target, const void* src, size_t size)
{
	if ( unlikely ( target == src) )
		return target;

	unsigned char* target_byte = target;
	const unsigned char* src_byte = src;

	if ( src < target ) {
		while ( size-- > 0 )
			*target_byte++ = *src_byte++;
	} else {
		target_byte += size - 1;
		src_byte += size - 1;
		while ( size-- > 0 )
			*target_byte-- = *src_byte--;
	}

	return target;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : memcpy
 * Notes         : Unlike memmove the memory areas must NOT overlap.
 *******************************************************************************************************/

extern void*
memcpy (void* target, const void* src, size_t size)
{
	unsigned char* target_byte = (unsigned char*) target;
	const unsigned char* src_byte = (unsigned char *) src;

	while (size-- != 0)
		*target_byte++ = *src_byte++;

	return target;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : memset
 *******************************************************************************************************/

extern void*
memset (void* target, unsigned char value, size_t size)
{
	unsigned char* target_byte = (unsigned char*) target;

	while ( size-- > 0)
		*target_byte++ = value;

	return target;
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
