
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: humanize_number.c                                                                  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright (C) 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * Copyright © 1997, 1998, 1999, 2002, 2007, 2008 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation
 * by Luke Mewburn.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE NETBSD FOUNDATION, INC. AND CONTRIBUTORS
 * “AS IS” AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <types.h>
#include <string.h>
#include <utilities/humanize_number.h>
#include <utilities/function_macros.h>
#include <utilities/ilog2.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

extern char*
snprintf_humanize_number (char *const buffer, size_t len, unsigned long number, const char *const sep)
{
	size_t n = number;
	char *const pend = buffer + len - 1;
	char* p = pend;
	unsigned int i = 0;

	*p = '\0';
	i = 0;

	while ( p > buffer ) {
		*--p = (n % 10) + '0';
		++i;
		if ( i % 3 == 0 )
			*--p = *sep;
		n /= 10;
		if ( n == 0 )
			break;
	}

	if ( *p == *sep )
		p++;

	assert ( pend >= p );

	for ( i = 0; i < (unsigned int)(pend - p); ++i )
		buffer[i] = p[i];

	buffer[pend - p] = '\0';

	return buffer;
}

/*
 * snprintf() `bytes' into `buffer', reformatting it so that the number, plus a possible
 * `x' + suffix extension) fits into len bytes (including the terminating NUL).
 * Returns the number of bytes stored in buffer, or -1 if there was a problem.
 * E.g, given a len of 9 and a suffix of `B':
 *
 *	number     result
 *	-----      -----------
 *	99999       `99,999 B'
 *	100000         `97 kB'
 *	66715648   `65,152 kB'
 *	252215296     `240 MB'
 */

extern char*
snprintf_humanize_size (char *const buffer, const size_t len, xsize_t size, const char *const suffix,
								const unsigned int divisor, const char* sep)
{
	assert ( buffer != NULL );
	assert ( suffix != NULL );
	assert ( len > 0 );
	assert ( divisor != 0 );

	/* prefixes are: (none), kilo, Mega, Giga, Tera, Peta, Exa */
	const char *const prefixes = (divisor == 1024) ? " KMGTPE" : " kMGTPE";
	size_t i, j, ns = 0;

	buffer[0] = '\0';

	size_t suffixlen = strnlen(suffix, 100) + (divisor == 1024);

	/* check if enough room for `x ' + prefix + suffix + `\0' */
	if ( len < 4 + suffixlen )
		return NULL;

	if ( sep != NULL )
		for ( j = size; j >= divisor; j /= divisor )
			ns++;

	size_t umax = 1;
	for ( i = 0; i < len - 2 - suffixlen - ns; ++i )
		if ( (umax *= 10) > size )
			break;

	for ( i = 0; size >= umax && prefixes[i + 1]; ++i )
		size /= divisor;

	if ( sep != NULL )
		snprintf_humanize_number(buffer, len, size, sep);
	else
		snprintf(buffer, len, "%zu", size);

	char suffixbuf[32];

	snprintf(suffixbuf, sizeof(suffixbuf), "%s%c%s%s",
		i == 0 ? "" : " ",
		prefixes[i],
		i > 0 && divisor == 1024 ? "i" : "",
		suffix);
	strncat(buffer, suffixbuf, len - strnlen(buffer, len));

	return buffer;
}

extern char*
snprintf_humanize_size_short (char *const buffer, const size_t len, xsize_t size, const char *const suffix,
										unsigned int divisor, const char* sep)
{
	const char* prefix = "";
	bool short_notation = false;

	if ( is_power_of_2(divisor) ) {
		if ( size >= Size_1KiB && size < Size_1MiB ) { /* [1,024..1,048,576) */
			size /= Size_1KiB;
			prefix = " Ki";
		} else if ( size >= Size_1MiB && size < Size_1GiB ) { /* [1,048,576..1,073,741,824) */
			size /= Size_1MiB;
			prefix = " Mi";
		} else if ( size >= Size_1GiB && size < Size_1TiB ) { /* [1,073,741,824..1,099,511,627,776) */
			size /= Size_1GiB;
			prefix = " Gi";
		} else if ( size >= Size_1TiB && size < Size_1PiB ) { /* [1,099,511,627,776..1,125,899,906,842,624) */
			size /= Size_1TiB;
			prefix = " Ti";
		} else if ( size >= Size_1PiB && size < Size_1EiB ) { /* [1,125,899,906,842,624..1,152,921,504,606,846,976) */
			size /= Size_1PiB;
			prefix = " Pi";
		}
		short_notation = true;
	} else if ( (divisor % 10) == 0 ) {
		if ( size >= Size_1KB && size < Size_1MB ) { /* [1,000..1,000,000) */
			size /= Size_1KB;
			prefix = " k";
		} else if ( size >= Size_1MB && size < Size_1GB ) { /* [1,000,000..1,000,000,000) */
			size /= Size_1MB;
			prefix = " M";
		} else if ( size >= Size_1GB && size < Size_1TB ) { /* [1,000,000,000..1,000,000,000,000) */
			size /= Size_1GB;
			prefix = " G";
		} else if ( size >= Size_1TB && size < Size_1PB ) { /* [1,000,000,000,000..1,000,000,000,000,000) */
			size /= Size_1TB;
			prefix = " T";
		} else if ( size >= Size_1PB && size < Size_1EB ) { /* [1,000,000,000,000,000..1,000,000,000,000,000,000) */
			size /= Size_1PB;
			prefix = " P";
		}
		short_notation = true;
	}

	if ( short_notation ) {
		do {
			char *s = snprintf_humanize_number(buffer, len, size, sep);
			if (unlikely(!s)) break;

			s = strncat(buffer, prefix, len);
			if (unlikely(!s)) break;

			s = strncat(buffer, suffix, len);
			if (unlikely(!s)) break;

			return buffer;

		} while (0);
	}

	return snprintf_humanize_size(buffer, len, size, suffix, 1024, sep);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
