
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    library/encodings/base64encoder.c                                               **
 **  Description: Implementation of the RFC1314 Base64 encoder and decoder algorithms.            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*
 * Base64 encoding/decoding (RFC1341)
 * Copyright © 2005, Jouni Malinen <jkmaline@cc.hut.fi>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * Alternatively, this software may be distributed under the terms of BSD
 * license.
 *
 * See README and COPYING for more details.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <string.h>
#include <library/encodings/base64encoder.h>
#include <memory_allocator.h>
#include <debugging.h>

static const unsigned char base64table[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

/*
 * base64encode - Base64 encode
 * @src: Data to be encoded
 * @len: Length of the data to be encoded
 * @out_len: Pointer to output length variable, or %NULL if not used
 * Returns: Allocated buffer of out_len bytes of encoded data,
 * or %NULL on failure
 *
 * Caller is responsible for freeing the returned buffer. Returned buffer is
 * nul terminated to make it easier to use as a C string. The nul terminator is
 * not included in out_len.
 */
unsigned char*
base64encode (const unsigned char* src, size_t len, size_t* out_len)
{
	assert ( src != NULL );
	assert ( len > 0 );

	assert ( !__check_for_multiplication_overflow(len, 4) );

	size_t olen = len * 4 / 3 + 4; /* 3-byte blocks to 4-byte */
	olen += olen / 72; /* line feeds */
	olen += 1; /* nul termination */

	unsigned char *const out = kmemallocate(olen);

	if ( unlikely ( out == NULL) )
		return NULL;

	register unsigned char* pos = out;
	register const unsigned char* end = src + len;
	register const unsigned char* in = src;

	size_t line_len = 0;

	while (end - in >= 3) {
		*pos++ = base64table[in[0] >> 2];
		*pos++ = base64table[((in[0] & 0x03) << 4) | (in[1] >> 4)];
		*pos++ = base64table[((in[1] & 0x0f) << 2) | (in[2] >> 6)];
		*pos++ = base64table[in[2] & 0x3f];
		in += 3;
		line_len += 4;
		if (line_len >= 72) {
			*pos++ = '\n';
			line_len = 0;
		}
	}

	if (end - in) {
		*pos++ = base64table[in[0] >> 2];
		if (end - in == 1) {
			*pos++ = base64table[(in[0] & 0x03) << 4];
			*pos++ = '=';
		} else {
			*pos++ = base64table[((in[0] & 0x03) << 4) | (in[1] >> 4)];
			*pos++ = base64table[(in[1] & 0x0f) << 2];
		}
		*pos++ = '=';
		line_len += 4;
	}

	if (line_len)
		*pos++ = '\n';

	*pos = '\0';
	if (out_len)
		*out_len = pos - out;

	return out;
}


/*
 * base64decode - Base64 decode
 * @src: Data to be decoded
 * @len: Length of the data to be decoded
 * @out_len: Pointer to output length variable
 * Returns: Allocated buffer of out_len bytes of decoded data,
 * or %NULL on failure
 *
 * Caller is responsible for freeing the returned buffer.
 */
unsigned char*
base64decode (const unsigned char* src, size_t len, size_t* out_len)
{
	assert ( src != NULL && len > 0 );
	assert ( out_len != NULL );

	unsigned char dtable[256];

	memset(dtable, 0x80, 256);
	for ( register size_t i = 0; i < sizeof(base64table); ++i )
		dtable[base64table[i]] = i;
	dtable['='] = 0;

	size_t count = 0;
	for ( register size_t i = 0; i < len; ++i ) {
		if (dtable[src[i]] != 0x80) {
			count++;
			assert ( count > 0 );
		}
	}

	if (count % 4)
		return NULL;

	unsigned char *const out = kmemallocate(count);

	if ( out == NULL )
		return NULL;

	register unsigned char* pos = out;
	unsigned char in[4], block[4], tmp;

	count = 0;
	for ( register size_t i = 0; i < len; ++i ) {
		tmp = dtable[src[i]];
		if (tmp == 0x80)
			continue;

		in[count] = src[i];
		block[count] = tmp;
		count++;
		if (count == 4) {
			*pos++ = (block[0] << 2) | (block[1] >> 4);
			*pos++ = (block[1] << 4) | (block[2] >> 2);
			*pos++ = (block[2] << 6) | block[3];
			count = 0;
		}
	}

	if (pos > out) {
		if (in[2] == '=')
			pos -= 2;
		else if (in[3] == '=')
			pos--;
	}

	*out_len = pos - out;

	return out;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
