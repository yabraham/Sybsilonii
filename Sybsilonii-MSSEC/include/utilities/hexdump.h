
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hexdump.h                                                                       **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
 ** _____________________________________________________________________________________________ **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_UTILITIES_PRINT_HEXDUMP_H__ )
#define __SYBSILONII_UTILITIES_PRINT_HEXDUMP_H__ __FILE__

#include <types.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum hexdump_address_type {
	hexdump_addrtype_Offset		= 1,
	hexdump_addrtype_Address,
	hexdump_addrtype_None
} hexdump_address_type_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __print_hexdump_to_console / print_hexdump_to_console
 * Description   : Format a memory buffer into a nice pritable hex and ASCII table and print it to console.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @buffer:          The data blob to dump to console.
 *                 @length:          The size in bytes of @buffer.
 *                 @prefix:          String to prepend each line of output with.
 *                 @address_type:    Controls whether the address of each line is that of an offset, address or none.
 *                 @bytes_per_line:  Number of bytes to print per line.
 *                 @bytes_per_group: Number of bytes to print a single unit (without spaces, e.g. 1, 2, 4, 8)
 *                 @ascii:           Whether or not to include ASCII after the hex output.
 *                 @ascii_sep:       String to put between the hexdump and the ASCII dump (in case @ascii is true).
 *                 @ascii_ch_spc:    Whether or not to put a single space between each character in ASCII output.
 *                 @suffix:          String to put at the end of each hexdump line (pass NULL to ignore).
 * Return        : None.
 ************************************************************************************************************************/

extern void
__print_hexdump_to_console (const void* buffer, size_t length, const char* prefix, hexdump_address_type_t address_type,
									 unsigned int bytes_per_line, unsigned int bytes_per_group,
									 bool ascii, const char* ascii_sep, bool ascii_ch_spc, const char* suffix);

static inline void
print_hexdump_to_console (const void* buffer, size_t length, const char* prefix, unsigned int bytes_per_line);

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __print_hexdump_to_string / print_hexdump_to_string
 * Description   : Format a memory buffer into a nice pritable hex and ASCII table and print it to @string.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @buffer:          The data blob to format to the string @out_string.
 *                 @length:          The size in bytes of @buffer.
 *                 @out_string:      The string buffer to hold the formatted output.
 *                 @string_max_size: The maximum size that is writable at @out_string.
 *                 @prefix:          String to prepend each line of output with.
 *                 @address_type:    Controls whether the address of each line is that of an offset, address or none.
 *                 @bytes_per_line:  Number of bytes to print per line.
 *                 @bytes_per_group: Number of bytes to print a single unit (without spaces, e.g. 1, 2, 4, 8)
 *                 @ascii:           Whether or not to include ASCII after the hex output.
 *                 @ascii_sep:       String to put between the hexdump and the ASCII dump (in case @ascii is true).
 *                 @ascii_ch_spc:    Whether or not to put a single space between each character in ASCII output.
 *                 @suffix:          String to put at the end of each hexdump line (pass NULL to ignore).
 * Return        : The total number of characters written into @out_string.
 ************************************************************************************************************************/

extern long
__print_hexdump_to_string (const void *const buffer, size_t length, char* out_string, size_t string_max_size,
									const char *const prefix, hexdump_address_type_t address_type,
									unsigned int bytes_per_line, unsigned int bytes_per_group,
									bool ascii, const char* ascii_sep, bool ascii_ch_spc, const char* suffix);

static inline long
print_hexdump_to_string (const void *const buffer, size_t length, char* out_string, size_t string_max_size,
								 const char *const prefix, hexdump_address_type_t address_type,
								 unsigned int bytes_per_line, unsigned int bytes_per_group, bool ascii);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
print_hexdump_to_console (const void* buffer, size_t length, const char* prefix, unsigned int bytes_per_line)
{
	__print_hexdump_to_console(buffer, length, prefix, hexdump_addrtype_Address,
										bytes_per_line, 1, true, "", false, "");
}

static inline void
printf_hexdump_to_console (const void* buffer, size_t length, unsigned int bytes_per_line, const char* prefix, ...)
{
	va_list va_args;
	char subject[64];

	va_start(va_args, prefix);
	vsnprintf(subject, sizeof(subject), prefix, va_args);
	va_end(va_args);

	__print_hexdump_to_console(buffer, length, subject, hexdump_addrtype_Address,
										bytes_per_line, 1, true, "", false, "");
}

static inline long
print_hexdump_to_string (const void *const buffer, size_t length, char* out_string, size_t string_max_size,
								 const char *const prefix, hexdump_address_type_t address_type,
								 unsigned int bytes_per_line, unsigned int bytes_per_group, bool ascii)
{
	return __print_hexdump_to_string(buffer, length, out_string, string_max_size, prefix, address_type,
												bytes_per_line, bytes_per_group, ascii, "", false, "");
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_PRINT_HEXDUMP_H__ */
