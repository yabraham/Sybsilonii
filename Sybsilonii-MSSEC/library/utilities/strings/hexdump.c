


/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hexdump.c                                                                       **
 **  Description: Print the traditional hex dump of a given memory area.                          **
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

#include <types.h>
#include <string.h>
#include <printf.h>
#include <ctype.h>
#include <utilities/hexdump.h>
#include <utilities/bitsop_doz_max_min.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : print_hexdump_to_console
 * Description   : Format a memory buffer into a nice pritable hex and ASCII table and print it to console.
 **************************************************************************************************************/

extern void
__print_hexdump_to_console (const void *const buffer, size_t length, const char *const prefix, hexdump_address_type_t address_type,
									 unsigned int bytes_per_line, unsigned int bytes_per_group,
									 bool ascii, const char* ascii_sep, bool ascii_ch_spc, const char* suffix)
{
	if ( unlikely ( length == 0 ) )
		return;

	function_precondition ( buffer != NULL );
	function_precondition ( bytes_per_line > 0 );
	function_precondition ( bytes_per_group > 0 );

	if ( bytes_per_line < bytes_per_group )
		bytes_per_line = bytes_per_group;

	const unsigned char* buffer_bytes = buffer;
	unsigned int i, j;

	while ( length > 0 ) {

		puts(prefix);

		switch ( address_type ) {

		case hexdump_addrtype_Offset:
			printf("%08lxh: ", buffer_bytes - (unsigned char *) buffer);
			break;

		case hexdump_addrtype_Address:
			printf("%p: ", buffer_bytes);
			break;

		case hexdump_addrtype_None:
		default:
			break;
		}

		unsigned int padding = 0;

		/* Print @buffer byte-by-byte to avoid any alignment issues. */
		for ( i = j = 0; i < bytes_per_line; i += bytes_per_group ) {
			for ( j = 0; j < bytes_per_group && (i + j) < length; ++j )
				printf("%2.2x", buffer_bytes[i + j]);
			puts(" ");
			if ( (i + j) >= length )
				break;
		}

		if ( bytes_per_line > length ) {
			padding = bytes_per_line * 2 + (bytes_per_line / bytes_per_group);
			padding -= (i + j) * 2 + (i / bytes_per_group);
		}

		if ( ascii ) {

			if ( ascii_sep != NULL )
				printf("%*c%s", padding, ' ', ascii_sep);
			else
				printf("%*s", padding + 1, "| ");

			/* Print @buffer byte-by-byte to avoid any alignment issues. */
			for ( i = j = 0; i < bytes_per_line; i += bytes_per_group ) {
				for ( j = 0; j < bytes_per_group && (i + j) < length; ++j )
					printf("%c", isprint(buffer_bytes[i + j]) ? buffer_bytes[i + j] : '.');
				if ( ascii_ch_spc )
					puts(" ");
				if ( (i + j) >= length )
					break;
			}

			if ( bytes_per_line > length ) {
				padding = bytes_per_line + bytes_per_line / bytes_per_group;
				padding -= (i + j) + (i / bytes_per_group);
			}
		}

		printf("%*s" __CONSOLE_ENDL, padding, (suffix == NULL) ? "" : suffix);

		buffer_bytes += bytes_per_line;
		length -= min(bytes_per_line, length);
	}
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : print_hexdump_to_console
 * Description   : Format a memory buffer into a nice pritable hex and ASCII table and print it to @string.
 **************************************************************************************************************/

extern long
__print_hexdump_to_string (const void *const buffer, size_t length, char *const out_string, size_t max_size,
									const char *const prefix, hexdump_address_type_t address_type, unsigned int bytes_per_line,
									unsigned int bytes_per_group, bool ascii, const char* ascii_sep, bool ascii_ch_spc, const char* suffix)
{
	if ( unlikely ( length == 0 ) )
		return 0;

	function_precondition ( buffer != NULL );
	function_precondition ( out_string != NULL );
	function_precondition ( max_size > 0 );
	function_precondition ( bytes_per_line > 0 );
	function_precondition ( bytes_per_group > 0 );

	if ( bytes_per_line < bytes_per_group )
		bytes_per_line = bytes_per_group;

	char* string = out_string;
	const unsigned char* buffer_bytes = buffer;
	const unsigned int prefix_len = strnlen(prefix, max_size);
	unsigned int i, j, n;

	string[max_size - 1] = '\0';

	while ( length > 0 && max_size > 0 ) {

		strncpy(string, prefix, max_size);

		n = min(prefix_len, max_size);
		max_size -= n;
		string += n;

		if ( max_size == 0 )
			break;

		n = 0;

		switch ( address_type ) {

		case hexdump_addrtype_Offset:
			n = snprintf(string, max_size, "%08lxh: ", buffer_bytes - (unsigned char *) buffer);
			break;

		case hexdump_addrtype_Address:
			n = snprintf(string, max_size, "%p: ", buffer_bytes);
			break;

		case hexdump_addrtype_None:
		default:
			break;
		}

		n = min(n, max_size);
		max_size -= n;
		string += n;

		if ( max_size == 0 )
			break;

		unsigned int padding = 0;

		/* Print @buffer byte-by-byte to avoid any alignment issues. */
		for ( i = j = 0; i < bytes_per_line && max_size > 0; i += bytes_per_group ) {
			for ( j = 0; j < bytes_per_group && (i + j) < length && max_size > 0; ++j ) {
				n = snprintf(string, max_size, "%2.2x", buffer_bytes[i + j]);
				n = min(n, max_size);
				max_size -= n;
				string += n;
			}

			if ( max_size == 0 )
				break;

			*string = '\0';
			strncat(string, " ", max_size);

			n = min(1, max_size);
			max_size -= n;
			string += n;

			if ( (i + j) >= length )
				break;
		}

		if ( max_size == 0 )
			break;

		if ( bytes_per_line > length ) {
			padding = bytes_per_line * 2 + (bytes_per_line / bytes_per_group);
			padding -= (i + j) * 2 + (i / bytes_per_group);
		}

		if ( ascii ) {

			if ( ascii_sep != NULL )
				n = snprintf(string, max_size, "%*c%s", padding, ' ', ascii_sep);
			else
				n = snprintf(string, max_size, "%*s", padding + 1, "| ");

			n = min(n, max_size);
			max_size -= n;
			string += n;

			if ( max_size == 0 )
				break;

			/* Print @buffer byte-by-byte to avoid any alignment issues. */
			for ( i = j = 0; i < bytes_per_line && max_size > 0; i += bytes_per_group ) {
				for ( j = 0; j < bytes_per_group && (i + j) < length && max_size > 0; ++j ) {
					n = snprintf(string, max_size, "%c", isprint(buffer_bytes[i + j]) ? buffer_bytes[i + j] : '.');
					n = min(n, max_size);
					max_size -= n;
					string += n;
				}

				if ( max_size == 0 )
					break;

				*string = '\0';

				if ( ascii_ch_spc )
					strncat(string, " ", max_size);

				n = min(1, max_size);
				max_size -= n;
				string += n;

				if ( (i + j) >= length )
					break;
			}

			if ( bytes_per_line > length ) {
				padding = bytes_per_line + bytes_per_line / bytes_per_group;
				padding -= (i + j) + (i / bytes_per_group);
			}
		}

		if ( max_size == 0 )
			break;

		n = snprintf(string, max_size, "%*s" __CONSOLE_ENDL, padding, (suffix == NULL) ? "" : suffix);
		n = min(n, max_size);
		max_size -= n;
		string += n;

		buffer_bytes += bytes_per_line;
		length -= min(bytes_per_line, length);
	}

	*string = '\0';

	return string - out_string;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
