
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bits_n_bytes_arithmetic.h                                                       **
 **  Description: Manipulating bits and bytes in an efficient manner, coded in a way to allow     **
 **               even more efficient implementation of the assembler.                            **
 **  ___________________________________________________________________________________________  **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_UTILITIES_BITS_N_BYTES_ARITHMETICS_H__ )
#define __SYBSILONII_UTILITIES_BITS_N_BYTES_ARITHMETICS_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>
#include <utilities/binary_digits_count.h>
#include <utilities/round_up_down.h>
#include <utilities/bits_n_bytes_reordering.h>
#include <utilities/bitsop_doz_max_min.h>
#include <utilities/bitsop_clz_ctz.h>
#include <utilities/bitsop_ffs_fls.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __SET_BIT(var,bit)		((var) |= (1 << (bit)))
#define __CLEAR_BIT(var,bit)	((var) &= (~(1 << (bit))))
#define __BITMASK(from_bit,to_bit)	(((1ULL << (((to_bit) - (from_bit)) + 1)) - 1) << (from_bit))

#define __mk_2uint8_uint16(_lsbyte, _msbyte)						\
	(((uint16_t)((_lsbyte) & 0xff)) | (((uint16_t)((_msbyte) & 0xff)) << 8))

#define __mk_4uint8_uint32(_lsbyte, _byte1, _byte2,	_msbyte)	\
	(((uint32_t)__mk_2uint8_uint16((_lsbyte), (_byte1))) | (((uint32_t)__mk_2uint8_uint16((_byte2), (_msbyte))) << 16))

#define __mk_8uint8_uint64(_lsbyte, _byte1, _byte2,	_byte3, _byte4, _byte5, _byte6, _msbyte)	\
	(((uint64_t)__mk_4uint8_uint32((_lsbyte), (_byte1), (_byte2), (_byte3))) | 									\
		(((uint64_t)__mk_4uint8_uint32((_byte4), (_byte5), (_byte6), (_msbyte))) << 32))

#define __mk_2uint16_uint32(_lsword, _msword)				\
	(((uint32_t)((_lsword) & 0xffff)) | (((uint32_t)((_msword) & 0xffff)) << 16))

#define __mk_4uint16_uint64(_lsword, _word1, _word2, _msword)	\
	(((uint64_t)__mk_2uint16_uint32((_lsword), (_word1))) | ((uint64_t)__mk_2uint16_uint32((_word2), (_msword))) << 32))

#define __mk_2uint8v_uint16(_vector)	__mk_2uint8_uint16((_vector[0]), (_vector[1]))
#define __mk_4uint8v_uint32(_vector)	__mk_4uint8_uint32((_vector[0]), (_vector[1]), (_vector[2]), (_vector[3]))
#define __mk_8uint8v_uint64(_vector)	\
	__mk_8uint8_uint64((_vector[0]), (_vector[1]), (_vector[2]), (_vector[3]), (_vector[4]), (_vector[5]), (_vector[6]), (_vector[7]))

#define __mk_2uint16v_uint32(_vector)	__mk_2uint16_uint32((_vector[0]), (_vector[1]))
#define __mk_4uint16v_uint64(_vector)	__mk_4uint16_uint64((_vector[0]), (_vector[1]), (_vector[2]), (_vector[3]))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITS_N_BYTES_ARITHMETICS_H__ */
