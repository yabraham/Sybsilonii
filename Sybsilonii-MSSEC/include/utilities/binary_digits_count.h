
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    binary_digits_count.h                                                           **
 **  Description: Count the number of bits with a specified property (e.g. one) in a word.        **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_UTILITIES_BINARY_DIGITS_COUNT_H__ )
#define __SYBSILONII_UTILITIES_BINARY_DIGITS_COUNT_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : count_one_digits
 * Description   : Return the number of ones (1s) bits in a bit package.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The word to count the number of one bits.
 * -----------------------------------------------------------------------------------------------------
 * Return        : The number of ones / zeros bits in the given bit package.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_COUNT_1S_INSTRUCTIONS__
#	define count_one_digits_i	__arch_count_one_digits
#	define count_one_digits_l	__arch_count_one_digits_l
#	define count_one_digits_ll	__arch_count_one_digits_ll
#elif defined(__COMPILER_HAS_BUILTIN_COUNT_1S_FUNCTIONS__)
#	define count_one_digits_i	__compiler_builtin_count_one_digits
#	define count_one_digits_l	__compiler_builtin_count_one_digits_l
#	define count_one_digits_ll	__compiler_builtin_count_one_digits_ll
#else
static inline unsigned char
count_one_digits_i (register unsigned int x)
{
	register unsigned char n = 0;

	while ( x ) {
		n++;
		x &= (x - 1);
	}

	return n;
}
static inline unsigned char
count_one_digits_l (register unsigned long x)
{
	register unsigned char n = 0;

	while ( x ) {
		n++;
		x &= (x - 1);
	}

	return n;
}
static inline unsigned char
count_one_digits_ll (register unsigned long long x)
{
	register unsigned char n = 0;

	while ( x ) {
		n++;
		x &= (x - 1);
	}

	return n;
}
#endif /* __ARCH_HAS_COUNT_1S_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_COUNT_1S_FUNCTIONS__ */

#define count_one_digits(x) \
	_Generic((x), 																														\
		char			: count_one_digits_i(x),		signed char 			: count_one_digits_i(x),	unsigned char	: count_one_digits_i(x),	\
		short			: count_one_digits_i(x),		unsigned short			: count_one_digits_i(x),															\
		int			: count_one_digits_i(x),		unsigned int			: count_one_digits_i(x),															\
		long			: count_one_digits_l(x),		unsigned long			: count_one_digits_l(x),															\
		long long	: count_one_digits_ll(x),		unsigned long long	: count_one_digits_ll(x),															\
		bool			: count_one_digits_i(x)																																	\
	)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : count_zero_digits
 * Description   : Return the number of zeros (0s) bits in a bit package.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The word to count the number of zero bits.
 * -----------------------------------------------------------------------------------------------------
 * Return        : The number of zeros bits in the given bit package.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_COUNT_0S_INSTRUCTIONS__
#	define count_zero_digits_i		__arch_count_zero_digits
#	define count_zero_digits_l		__arch_count_zero_digits_l
#	define count_zero_digits_ll	__arch_count_zero_digits_ll
#elif defined(__COMPILER_HAS_BUILTIN_COUNT_0S_FUNCTIONS__)
#	define count_zero_digits_i		__compiler_builtin_count_zero_digits
#	define count_zero_digits_l		__compiler_builtin_count_zero_digits_l
#	define count_zero_digits_ll	__compiler_builtin_count_zero_digits_ll
#else
static inline unsigned char
count_zero_digits_i (register unsigned int x)
{
	register unsigned char n = 0;

	x = ~x;

	while ( x ) {
		n++;
		x &= (x - 1);
	}

	return n;
}
static inline unsigned char
count_zero_digits_l (register unsigned long x)
{
	register unsigned char n = 0;

	x = ~x;

	while ( x ) {
		n++;
		x &= (x - 1);
	}

	return n;
}
static inline unsigned char
count_zero_digits_ll (register unsigned long long x)
{
	register unsigned char n = 0;

	x = ~x;

	while ( x ) {
		n++;
		x &= (x - 1);
	}

	return n;
}
#endif /* __ARCH_HAS_COUNT_0S_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_COUNT_0S_FUNCTIONS__ */

#define count_zero_digits(x) \
	_Generic((x), 																														\
		char			: count_zero_digits_i(x),		signed char 			: count_zero_digits_i(x),	unsigned char	: count_zero_digits_i(x),	\
		short			: count_zero_digits_i(x),		unsigned short			: count_zero_digits_i(x),															\
		int			: count_zero_digits_i(x),		unsigned int			: count_zero_digits_i(x),															\
		long			: count_zero_digits_l(x),		unsigned long			: count_zero_digits_l(x),															\
		long long	: count_zero_digits_ll(x),		unsigned long long	: count_zero_digits_ll(x),															\
		bool			: count_zero_digits_i(x)																																\
	)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_BINARY_DIGITS_COUNT_H__ */
