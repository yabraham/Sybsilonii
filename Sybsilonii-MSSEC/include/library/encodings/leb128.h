
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    leb128.h                                                                        **
 **  Description: Header file for the Little-Endian Byte (LEB) base-128 number.                   **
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

#if !defined ( __SYBSILONII_SYS_LEB128_H__ )
#define __SYBSILONII_SYS_LEB128_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <string.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef union signed_leb128 {
	int64_t value;
} signed_leb128_t;

typedef union unsigned_leb128 {
	uint64_t value;
} unsigned_leb128_t;


static inline int64_t signed_leb128_decode (const void* _sleb128, unsigned int* out_size);
static inline uint64_t unsigned_leb128_decode (const void* _uleb128, unsigned int* out_size);

static inline signed_leb128_t* signed_leb128_encode
	(int64_t value, signed_leb128_t* out_sleb128, unsigned int max_size, unsigned int* out_size);

static inline unsigned_leb128_t* unsigned_leb128_encode
	(uint64_t value, unsigned_leb128_t* out_uleb128, unsigned int max_size, unsigned int* out_size);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : unsigned_leb128_decode
 * Description   : Decode an unsigned Little-Endian Base-128 (LEB128) number representation into an unsigned integer.
 * Notes         : The algorithm is based on the pseudocode described in the DWARF5 std. Appendix C figure C.3
 **********************************************************************************************************************/

static inline uint64_t unsigned_leb128_decode (const void *const _uleb128, unsigned int *const out_size)
{
	debug_printf_function_trace("uleb128=%p,out_size=%p", _uleb128, out_size);

	function_precondition ( _uleb128 != NULL );

	uint64_t value = 0;
	uint8_t byte;
	int shift = 0;

	const unsigned_leb128_t *const uleb128 = _uleb128;
	const uint8_t* src = (uint8_t *) &uleb128->value;

	do {
		byte = *src++;
		value |= ((byte & 0x7f) << shift);
		shift += 7;
	} while ( (byte & 0x80) != 0 );

	if ( out_size != NULL )
		*out_size = src - (uint8_t *) &uleb128->value;

	return value;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : signed_leb128_decode
 * Description   : Decode a signed Little-Endian Base-128 (LEB128) number representation into a signed integer.
 * Notes         : The algorithm is based on the pseudocode described in the DWARF5 std. Appendix C figure C.4
 ****************************************************************************************************************/

static inline int64_t signed_leb128_decode (const void *const _sleb128, unsigned int *const out_size)
{
	debug_printf_function_trace("sleb128=%p,out_size=%p", _sleb128, out_size);

	function_precondition ( _sleb128 != NULL );

	int64_t value = 0;
	uint8_t byte;
	int shift = 0;

	const signed_leb128_t *const sleb128 = _sleb128;
	const int8_t* src = (int8_t *) &sleb128->value;

	do {
		byte = *src++;
		value |= (byte & 0x7f) << shift;
		shift += 7;
	} while ( (byte & 0x80) != 0 );

	if ( shift < 64 && (byte & 0x40) != 0 )
		value |= (~0U << shift);

	if ( out_size != NULL )
		*out_size = src - (int8_t *) &sleb128->value;

	return value;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : unsigned_leb128_encode
 * Description   : Encode an unsigned integer into an unsigned Little-Endian Base-128 (LEB128) number representation.
 * Notes         : The algorithm is based on the pseudocode described in the DWARF5 std. Appendix C figure C.1
 *********************************************************************************************************************/

static inline unsigned_leb128_t* unsigned_leb128_encode (uint64_t value, unsigned_leb128_t *const out_uleb128,
																			unsigned int max_size, unsigned int* out_size)
{
	debug_printf_function_trace("value=%lu,out_uleb128=%p,max_size=%u,out_size=%p", value, out_uleb128, max_size, out_size);

	function_precondition ( out_uleb128 != NULL );
	function_precondition ( max_size > 0 );

	unsigned int i = 0;
	uint8_t* p = (uint8_t *) out_uleb128;

	while ( i++ < max_size ) {
		*p = value & 0x7f;
		value >>= 7;
		if ( value != 0 )
			*p |= 0x80;
		p++;
		if ( value == 0 )
			break;
	}

	if ( i >= max_size + 1 )
		return NULL;

	if ( out_size != NULL )
		*out_size = p - (uint8_t *) out_uleb128;

	return out_uleb128;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : signed_leb128_encode
 * Description   : Encode a signed integer into a signed Little-Endian Base-128 (LEB128) number representation.
 * Notes         : The algorithm is based on the pseudocode described in the DWARF5 std. Appendix C figure C.2
 *****************************************************************************************************************/

static inline signed_leb128_t* signed_leb128_encode (int64_t value, signed_leb128_t *const out_sleb128,
																	  unsigned int max_size, unsigned int* out_size)
{
	debug_printf_function_trace("value=%ld,out_sleb128=%p,max_size=%u,out_size=%p", value, out_sleb128, max_size, out_size);

	function_precondition ( out_sleb128 != NULL );
	function_precondition ( max_size > 0 );

	unsigned int i = 0;
	uint8_t* p = (uint8_t *) out_sleb128;

	while ( i++ < max_size ) {
		*p = value & 0x7f;
		value >>= 7;	/* arithmetic shift */
		if ((value == 0 && (*p & 0x40) == 0) || (value == -1 && (*p & 0x40) != 0)) {
			p++;
			break;
		}
		*p++ |= 0x80;
	}

	if ( i >= max_size + 1 )
		return NULL;

	if ( out_size != NULL )
		*out_size = p - (uint8_t *) out_sleb128;

	return out_sleb128;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_LEB128_H__ */
