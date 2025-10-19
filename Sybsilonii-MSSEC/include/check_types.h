
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    check_types.h                                                                   **
 **  Description: Header file for static assertion of data types' traits.                         **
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

#if !defined ( __SYBSILONII_CHECK_TYPES_H__ )
#define __SYBSILONII_CHECK_TYPES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <architecture.h>
#include <types/byte.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__ARCH_64BIT__) && ARCHITECTURE_DATAPATH_LEN == 64
#	define __ARCH_64BIT__
#elif !defined(__ARCH_32BIT__) && ARCHITECTURE_DATAPATH_LEN == 32
#	define __ARCH_32BIT__
#else
#	if !defined(__ARCH_32BIT__) && !defined(__ARCH_64BIT__)
#		error Please define the architecture ARCHITECTURE_DATAPATH_LEN value.
#	endif
#endif

#ifndef __ARCH_HAS_NO_BITLEN_CHECK_TYPES__
_Static_assert((sizeof(uint8_t) * BITS_IN_BYTE)		== 8,		"The bit length of uint8_t must be exactly 8 bits.");
_Static_assert((sizeof(int8_t) * BITS_IN_BYTE) 		== 8,		"The bit length of int8_t must be exactly 8 bits.");
_Static_assert((sizeof(uint16_t) * BITS_IN_BYTE) 	== 16,	"The bit length of uint16_t must be exactly 16 bits.");
_Static_assert((sizeof(int16_t) * BITS_IN_BYTE)		== 16,	"The bit length of int16_t must be exactly 16 bits.");
_Static_assert((sizeof(uint32_t) * BITS_IN_BYTE)	== 32,	"The bit length of uint32_t must be exactly 32 bits.");
_Static_assert((sizeof(int32_t) * BITS_IN_BYTE)		== 32,	"The bit length of int32_t must be exactly 32 bits.");
_Static_assert((sizeof(uint64_t) * BITS_IN_BYTE)	== 64,	"The bit length of uint64_t must be exactly 64 bits.");
_Static_assert((sizeof(int64_t) * BITS_IN_BYTE)		== 64,	"The bit length of int64_t must be exactly 64 bits.");
#endif /* __ARCH_HAS_NO_BITLEN_CHECK_TYPES__ */

_Static_assert(_Alignof(char)				== 1, "The alignment of char must be 1");
_Static_assert(_Alignof(signed char)	== 1, "The alignment of signed char must be 1");
_Static_assert(_Alignof(unsigned char)	== 1, "The alignment of unsigned char must be 1");
_Static_assert(_Alignof(uint8_t)			== 1, "The alignment of uint8_t must be 1");
_Static_assert(_Alignof(int8_t)			== 1, "The alignment of int8_t must be 1");

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_CHECK_TYPES_H__ */
