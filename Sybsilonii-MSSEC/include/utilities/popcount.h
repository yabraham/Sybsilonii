
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bits_n_bytes_arithmetic.h                                                       **
 **  Description: Count the number of precision bits set on any signed or unsigned integer.       **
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

#if !defined ( __SYBSILONII_UTILITIES_POPCOUNT_H__ )
#define __SYBSILONII_UTILITIES_POPCOUNT_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>
#include <utilities/binary_digits_count.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __popcount
 * -----------------------------------------------------------------------------------------------------
 * Description   : Count the number of precision bits set on any signed or unsigned integer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The number whose precision bits are to be counted.
 * Return        : The number of precision bits in @x.
 *******************************************************************************************************/

static inline size_t __popcount_u (unsigned long num)
{
	size_t precision = 0;

	while ( num ) {
		if (num & 1) precision++;
		num >>= 1;
	}

	return precision;
}

static inline size_t __popcount_s (signed long num)
{
	size_t precision = 0;

	while ( num != -1 ) {
		if (num & 1) precision++;
		num >>= 1;
	}

	return precision;
}

#define __popcount(num)														\
	_Generic(num,																\
				unsigned char			: __popcount_u(num),				\
				unsigned short			: __popcount_u(num),				\
				unsigned int 			: __popcount_u(num),				\
				unsigned long			: __popcount_u(num),				\
				unsigned long long	: __popcount_u(num),				\
				signed char				: __popcount_s(num),				\
				signed short			: __popcount_s(num),				\
				signed int				: __popcount_s(num),				\
				signed long				: __popcount_s(sum),				\
				signed long long		: __popcount_s(num),				\
				bool						: __popcount_u(num))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_POPCOUNT_H__ */
