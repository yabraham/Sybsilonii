
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bits_n_bytes_reverse.h                                                          **
 **  Description: Reversing the bits and bytes in an efficient manner, coded in a way to allow    **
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
#if !defined ( __SYBSILONII_UTILITIES_BITS_N_BYTES_REORDERING_H__ )
#define __SYBSILONII_UTILITIES_BITS_N_BYTES_REORDERING_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>

#if !defined(__ARCH_64BIT__) && !defined(__ARCH_32BIT__)
#	error Neither __ARCH_32BIT__ nor __ARCH_64BIT__ is defined!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitrev
 * Description   : Return a number with its bits reversed.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The number whose bits are to be reversed.
 * Return        : The number @x with its bits reversed.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : None.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_BITREV_INSTRUCTIONS__
#	define bitrev8bit		__arch_bitrev_8bit
#	define bitrev16bit	__arch_bitrev_16bit
#	define bitrev32bit	__arch_bitrev_32bit
#	define bitrev64bit	__arch_bitrev_32bit
#elif defined(__COMPILER_HAS_BUILTIN_BITREV_FUNCTIONS__)
#	define bitrev8bit		__compiler_builtin_bitrev_8bit
#	define bitrev16bit	__compiler_builtin_bitrev_16bit
#	define bitrev32bit	__compiler_builtin_bitrev_32bit
#	define bitrev64bit	__compiler_builtin_bitrev_64bit
#else
static inline uint8_t
bitrev8bit (uint8_t byte)
{
	extern const uint8_t octet_bits_reversal_table[256];
	return octet_bits_reversal_table[byte];
}
static inline uint16_t
bitrev16bit (uint16_t x)
{
	extern const uint8_t octet_bits_reversal_table[256];
	return 		((uint16_t)octet_bits_reversal_table[x & 0xff] << 8)
				|	 (uint16_t)octet_bits_reversal_table[x >> 8];
}
static inline uint32_t
bitrev32bit (uint32_t x)
{
	extern const uint8_t octet_bits_reversal_table[256];
	return		((uint32_t)octet_bits_reversal_table[x & 0xff] << 24)
				|	((uint32_t)octet_bits_reversal_table[(x >> 8) & 0xff] << 16)
				|	((uint32_t)octet_bits_reversal_table[(x >> 16) & 0xff] << 8)
				|	 (uint32_t)octet_bits_reversal_table[(x >> 24) & 0xff];
}
static inline uint64_t
bitrev64bit (uint64_t x)
{
	extern const uint8_t octet_bits_reversal_table[256];
	return		((uint64_t)octet_bits_reversal_table[x & 0xff] << 56)
				|	((uint64_t)octet_bits_reversal_table[(x >> 8) & 0xff] << 48)
				|	((uint64_t)octet_bits_reversal_table[(x >> 16) & 0xff] << 40)
				|	((uint64_t)octet_bits_reversal_table[(x >> 24) & 0xff] << 32)
				|	((uint64_t)octet_bits_reversal_table[(x >> 32) & 0xff] << 24)
				|	((uint64_t)octet_bits_reversal_table[(x >> 40) & 0xff] << 16)
				|	((uint64_t)octet_bits_reversal_table[(x >> 48) & 0xff] << 8)
				|	 (uint64_t)octet_bits_reversal_table[(x >> 56) & 0xff];
}
#endif /* __ARCH_HAS_BITREV_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_BITREV_FUNCTIONS__ */

#ifndef bitrevl
#	ifdef __ARCH_64BIT__
#		define bitrevl bitrev64bit
#	else
#		define bitrevl bitrev32bit
#	endif
#endif

#ifndef bitrevll
#define bitrevll bitrev64bit
#endif

#define bitrev(x) \
	_Generic((x), 																			\
		int8_t		: bitrev8bit(x),		uint8_t		: bitrev8bit(x),		\
		int16_t		: bitrev16bit(x),		uint16_t		: bitrev16bit(x),		\
		int32_t 		: bitrev32bit(x),		uint32_t 	: bitrev32bit(x),		\
		int64_t		: bitrev64bit(x),		uint64_t		: bitrev64bit(x),		\
		bool			: bitrev8bit(x),													\
		default		: bitrevl(x)														\
	)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bswap
 * Description   : Return a number with its bytes swapped (msb shifted to lsb and vice versa).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The number whose bytes are to be swapped.
 * Return        : The number @x with its bytes swapped (msb turns into the lsb and vica versa).
 * -----------------------------------------------------------------------------------------------------
 * Notes         : None.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_BSWAP_INSTRUCTIONS__
#	define bswap16bit	__arch_bswap_16bit
#	define bswap32bit	__arch_bswap_32bit
#	define bswap64bit	__arch_bswap_64bit
#elif defined(__COMPILER_HAS_BUILTIN_BSWAP_FUNCTIONS__)
#	define bswap16bit	__compiler_builtin_bswap_16bit
#	define bswap32bit	__compiler_builtin_bswap_32bit
#	define bswap64bit	__compiler_builtin_bswap_64bit
#else
static inline uint16_t
bswap16bit (uint16_t x)
{
	return ((x & 0xff) << 8) | ((x >> 8) & 0xff);
}
static inline uint32_t
bswap32bit (uint32_t x)
{
	return ((x & 0xff) << 24) | ((x << 8) & 0xff0000) | ((x >> 24) & 0xff) | ((x >> 8) & 0xff00);
}
static inline uint64_t
bswap64bit (uint64_t x)
{
	return ((x & 0xff) << 56) | ((x >> 56) & 0xff) | ((x >> 40) & 0xff00) | ((x >> 24) & 0xff0000)
					| ((x >> 8) & 0xff000000) | ((x << 8) & 0xff00000000) | ((x << 24) & 0xff0000000000)
					| ((x << 40) & 0xff000000000000);
}
#endif /* __ARCH_HAS_BSWAP_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_BSWAP_FUNCTIONS__ */

#ifndef bswapl
#	ifdef __ARCH_64BIT__
#		define bswapl bswap64bit
#	else
#		define bswapl bswap32bit
#	endif
#endif

#ifndef bswapll
#define bswapll bswap64bit
#endif

#define bswap(x) \
	_Generic((x), 																		\
		int16_t		: bswap16bit(x),	uint16_t		: bswap16bit(x),		\
		int32_t 		: bswap32bit(x),	uint32_t 	: bswap32bit(x),		\
		int64_t		: bswap64bit(x),	uint64_t		: bswap64bit(x),		\
		default		: bswapl(x)														\
	)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitstrshl / bitstrlshr / bitstrashr
 * Description   : Return a bit string @x shifted left / right logically by @n bit positions.
 *                 bitstrashr() shift the bit string @x right arithmetically by @n bit positions.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit string (i.e. array) to be shifted.
 *                 @n - The number of bit positions to shift.
 *                 @len - The number of bytes of the bit string pointed to be @x.
 * Return        : The number @x shifted left / right by @n bit positions.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : None.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_BIT_STRING_SHL_INSTRUCTIONS__
#	define bitstrlshl8bit	__arch_bitstrshl_8bit
#	define bitstrlshl16bit	__arch_bitstrshl_16bit
#	define bitstrlshl32bit	__arch_bitstrshl_32bit
#	define bitstrlshl64bit	__arch_bitstrshl_64bit
#	define bitstrashl8bit	__arch_bitstrshl_8bit
#	define bitstrashl16bit	__arch_bitstrshl_16bit
#	define bitstrashl32bit	__arch_bitstrshl_32bit
#	define bitstrashl64bit	__arch_bitstrshl_64bit
#define bitstrlshl(x, n, len) \
	_Generic((*(x)), 																			\
		int8_t	: __arch_bitstrshl_8bit((x), (n), (len)),		uint8_t		: __arch_bitstrshl_8bit((x), (n), (len)),		\
		int16_t	: __arch_bitstrshl_16bit((x), (n), (len)),	uint16_t		: __arch_bitstrshl_16bit((x), (n), (len)),	\
		int32_t	: __arch_bitstrshl_32bit((x), (n), (len)),	uint32_t		: __arch_bitstrshl_32bit((x), (n), (len)),	\
		int64_t	: __arch_bitstrshl_64bit((x), (n), (len)),	uint64_t		: __arch_bitstrshl_64bit((x), (n), (len)),	\
		bool		: __arch_bitstrshl_8bit((x), (n), (len)),																					\
	)
#define bitstrashl bitstrlshl
#elif defined(__COMPILER_HAS_BUILTIN_BIT_STRING_SHL_FUNCTIONS__)
#	define bitstrlshl8bit	__compiler_builtin_bitstrshl_8bit
#	define bitstrlshl16bit	__compiler_builtin_bitstrshl_16bit
#	define bitstrlshl32bit	__compiler_builtin_bitstrshl_32bit
#	define bitstrlshl64bit	__compiler_builtin_bitstrshl_64bit
#	define bitstrashl8bit	__compiler_builtin_bitstrshl_8bit
#	define bitstrashl16bit	__compiler_builtin_bitstrshl_16bit
#	define bitstrashl32bit	__compiler_builtin_bitstrshl_32bit
#	define bitstrashl64bit	__compiler_builtin_bitstrshl_64bit
#define bitstrlshl(x, n, len) \
	_Generic((*(x)), 																			\
		int8_t	: __compiler_builtin_bitstrshl_8bit((x), (n), (len)),		uint8_t	: __compiler_builtin_bitstrshl_8bit((x), (n), (len)),		\
		int16_t	: __compiler_builtin_bitstrshl_16bit((x), (n), (len)),	uint16_t	: __compiler_builtin_bitstrshl_16bit((x), (n), (len)),	\
		int32_t	: __compiler_builtin_bitstrshl_32bit((x), (n), (len)),	uint32_t	: __compiler_builtin_bitstrshl_32bit((x), (n), (len)),	\
		int64_t	: __compiler_builtin_bitstrshl_64bit((x), (n), (len)),	uint64_t	: __compiler_builtin_bitstrshl_64bit((x), (n), (len)),	\
		bool		: __compiler_builtin_bitstrshl_8bit((x), (n), (len))																								\
	)
#define bitstrashl bitstrlshl
#else
static inline void
bitstrlshl (unsigned long *const v, const unsigned int n, const size_t len)
{
	function_precondition ( v != NULL );
	function_precondition ( len > 0 );

	if ( unlikely ( n == 0 ) )
		return;

	const unsigned int first_idx = n / (sizeof(*v) * BITS_IN_BYTE);

	if ( first_idx >= len ) {
		for ( register unsigned int i = 0; i < len; ++i )
			v[i] = 0;
		return;
	}

	for ( register unsigned int i = 0; i < len - first_idx; ++i )
		v[i] = v[first_idx + i];
	for ( register unsigned int i = len - first_idx; i < len; ++i )
		v[i] = 0;

	const unsigned int offset = n % (sizeof(*v) * BITS_IN_BYTE);

	if ( offset > 0 ) {
		v[0] <<= offset;
		register const unsigned int shift_n = sizeof(*v) * BITS_IN_BYTE - offset;
		for ( register unsigned int i = 1; i < len; ++i ) {
			v[i - 1] |= v[i] >> shift_n;
			v[i] <<= offset;
		}
	}
}
#define bitstrashl bitstrlshl
#endif /* __ARCH_HAS_BIT_STRING_SHL_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_BIT_STRING_SHL_FUNCTIONS__ */

/*
 * Logical right shift
 */

#ifdef __ARCH_HAS_BIT_STRING_SHR_L_INSTRUCTIONS__
#	define bitstrlshr8bit	__arch_bitstrshr_l_8bit
#	define bitstrlshr16bit	__arch_bitstrshr_l_16bit
#	define bitstrlshr32bit	__arch_bitstrshr_l_32bit
#	define bitstrlshr64bit	__arch_bitstrshr_l_64bit
#define bitstrlshr(x, n, len) \
	_Generic((*(x)), 																			\
		int8_t	: __arch_bitstrshr_l_8bit((x), (n), (len)),	uint8_t	: __arch_bitstrshr_l_8bit((x), (n), (len)),	\
		int16_t	: __arch_bitstrshr_l_16bit((x), (n), (len)),	uint16_t	: __arch_bitstrshr_l_16bit((x), (n), (len)),	\
		int32_t	: __arch_bitstrshr_l_32bit((x), (n), (len)),	uint32_t	: __arch_bitstrshr_l_32bit((x), (n), (len)),	\
		int64_t	: __arch_bitstrshr_l_64bit((x), (n), (len)),	uint64_t	: __arch_bitstrshr_l_64bit((x), (n), (len)),	\
		bool		: __arch_bitstrshr_l_8bit((x), (n), (len))																			\
	)
#elif defined(__COMPILER_HAS_BUILTIN_BIT_STRING_SHR_L_FUNCTIONS__)
#	define bitstrlshr8bit	__compiler_builtin_bitstrshr_l_8bit
#	define bitstrlshr16bit	__compiler_builtin_bitstrshr_l_16bit
#	define bitstrlshr32bit	__compiler_builtin_bitstrshr_l_32bit
#	define bitstrlshr64bit	__compiler_builtin_bitstrshr_l_64bit
#define bitstrlshr(x, n, len) \
	_Generic((*(x)), 																			\
		int8_t	: __compiler_builtin_bitstrshr_l_8bit((x), (n), (len)),	uint8_t	: __compiler_builtin_bitstrshr_l_8bit((x), (n), (len)),	\
		int16_t	: __compiler_builtin_bitstrshr_l_16bit((x), (n), (len)),	uint16_t	: __compiler_builtin_bitstrshr_l_16bit((x), (n), (len)),	\
		int32_t	: __compiler_builtin_bitstrshr_l_32bit((x), (n), (len)),	uint32_t	: __compiler_builtin_bitstrshr_l_32bit((x), (n), (len)),	\
		int64_t	: __compiler_builtin_bitstrshr_l_64bit((x), (n), (len)),	uint64_t	: __compiler_builtin_bitstrshr_l_64bit((x), (n), (len)),	\
		bool		: __compiler_builtin_bitstrshr_l_8bit((x), (n), (len))																							\
	)
#else
static inline void
bitstrlshr (unsigned long *const v, const unsigned int n, const size_t len)
{
	function_precondition ( v != NULL );
	function_precondition ( len > 0 );

	if ( unlikely ( n == 0 ) )
		return;

	const unsigned int first_idx = n / (sizeof(*v) * BITS_IN_BYTE);

	if ( first_idx >= len ) {
		for ( register unsigned int i = 0; i < len; ++i )
			v[i] = 0;
		return;
	}

	for ( register unsigned int i = 1; i <= len - first_idx; ++i )
		v[len - i] = v[len - i - first_idx];
	for ( register unsigned int i = 0; i < first_idx; ++i )
		v[i] = 0;

	const unsigned int offset = n % (sizeof(*v) * BITS_IN_BYTE);

	if ( offset > 0 ) {
		v[len - 1] >>= offset;
		register const unsigned int shift_n = sizeof(*v) * BITS_IN_BYTE - offset;
		for ( register unsigned int i = len - 1; i > 0; --i ) {
			v[i] |= v[i - 1] << shift_n;
			v[i - 1] >>= offset;
		}
	}
}
#endif /* __ARCH_HAS_BIT_STRING_SHR_L_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_BIT_STRING_SHR_L_FUNCTIONS__ */

/*
 * Arithmetic right shift
 */

#ifdef __ARCH_HAS_BIT_STRING_SHR_A_INSTRUCTIONS__
#	define bitstrashr_8bit	__arch_bitstrshr_a_8bit
#	define bitstrashr_16bit	__arch_bitstrshr_a_16bit
#	define bitstrashr_32bit	__arch_bitstrshr_a_32bit
#	define bitstrashr_64bit	__arch_bitstrshr_a_64bit
#define bitstrashr(x, n, len) \
	_Generic((*(x)), 																			\
		int8_t	: __arch_bitstrshr_a_8bit((x), (n), (len)),	uint8_t	: __arch_bitstrshr_a_8bit((x), (n), (len)),	\
		int16_t	: __arch_bitstrshr_a_16bit((x), (n), (len)),	uint16_t	: __arch_bitstrshr_a_16bit((x), (n), (len)),	\
		int32_t	: __arch_bitstrshr_a_32bit((x), (n), (len)),	uint32_t	: __arch_bitstrshr_a_32bit((x), (n), (len)),	\
		int64_t	: __arch_bitstrshr_a_64bit((x), (n), (len)),	uint64_t	: __arch_bitstrshr_a_64bit((x), (n), (len)),	\
		bool		:  __arch_bitstrshr_a_8bit((x), (n), (len))	 																		\
	)
#elif defined(__COMPILER_HAS_BUILTIN_BIT_STRING_SHR_A_FUNCTIONS__)
#	define bitstrashr8bit	__compiler_builtin_bitstrshr_a_8bit
#	define bitstrashr16bit	__compiler_builtin_bitstrshr_a_16bit
#	define bitstrashr32bit	__compiler_builtin_bitstrshr_a_32bit
#	define bitstrashr64bit	__compiler_builtin_bitstrshr_a_64bit
#define bitstrashr(x, n, len) \
	_Generic((*(x)), 																			\
		int8_t	: __compiler_builtin_bitstrshr_a_8bit((x), (n), (len)),	uint8_t	: __compiler_builtin_bitstrshr_a_8bit((x), (n), (len)),	\
		int16_t	: __compiler_builtin_bitstrshr_a_16bit((x), (n), (len)),	uint16_t	: __compiler_builtin_bitstrshr_a_16bit((x), (n), (len)),	\
		int32_t	: __compiler_builtin_bitstrshr_a_32bit((x), (n), (len)),	uint32_t	: __compiler_builtin_bitstrshr_a_32bit((x), (n), (len)),	\
		int64_t	: __compiler_builtin_bitstrshr_a_64bit((x), (n), (len)),	uint64_t	: __compiler_builtin_bitstrshr_a_64bit((x), (n), (len)),	\
		bool		: __compiler_builtin_bitstrshr_a_8bit((x), (n), (len))																							\
	)
#else
static inline void
bitstrashr (signed long *const v, const unsigned int n, const size_t len)
{
	function_precondition ( v != NULL );
	function_precondition ( len > 0 );

	if ( unlikely ( n == 0 ) )
		return;

	const unsigned int first_idx = n / (sizeof(*v) * BITS_IN_BYTE);

	if ( first_idx >= len ) {
		for ( register unsigned int i = 0; i < len; ++i )
			v[i] = ~0UL;
		return;
	}

	for ( register unsigned int i = 1; i <= len - first_idx; ++i )
		v[len - i] = v[len - i - first_idx];
	for ( register unsigned int i = 0; i < first_idx; ++i )
		v[i] = 0;

	const unsigned int offset = n % (sizeof(*v) * BITS_IN_BYTE);

	if ( offset > 0 ) {
		v[len - 1] >>= offset;
		register const unsigned int shift_n = sizeof(*v) * BITS_IN_BYTE - offset;
		for ( register unsigned int i = len - 1; i > 0; --i ) {
			v[i] |= v[i - 1] << shift_n;
			v[i - 1] >>= offset;
		}
	}
}
#endif /* __ARCH_HAS_BIT_STRING_SHR_A_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_BIT_STRING_SHR_A_FUNCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITS_N_BYTES_REORDERING_H__ */
