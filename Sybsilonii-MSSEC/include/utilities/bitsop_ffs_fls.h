
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_ffs_fls.h                                                                **
 **  Description: Define bit ffs and fls machine primitives for returning the first bit that      **
 **               is set, or in other words one (ffs) and the last (fls) such bit coded in a way  **
 **               to allow more efficient implementation by the underlying architecture and       **
 **               compiler.                                                                       **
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

#if !defined ( __SYBSILONII_UTILITIES_BITSOP_FFS_FLS_H__ )
#define __SYBSILONII_UTILITIES_BITSOP_FFS_FLS_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>
#include <utilities/bitsop_clz_ctz.h>
#include <architecture/utilities/bitsop_ffs_fls.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ffs (Find First Set)
 * Description   : Find the first bit that is set (1).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the first bit is to be returned.
 * Return        : The number that designates the first bit that is set in @x (1-based), zero in case
 *                 there is no set bit in @x.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_FFS_INSTRUCTIONS__
#	define ffsi		__arch_ffs
#	define ffsl		__arch_ffs_l
#	define ffsll	__arch_ffs_ll
#elif defined(__COMPILER_HAS_BUILTIN_FFS_FUNCTIONS__)
#	define ffsi		__compiler_builtin_ffs
#	define ffsl		__compiler_builtin_ffs_l
#	define ffsll	__compiler_builtin_ffs_ll
#else

static inline unsigned int
ffsi (register unsigned int x)
{
	register unsigned int n = 0;

	while ( x ) {
		if ( x & 1 ) break;
		x >>= 1;
		n++;
	}

	return n;
}

static inline unsigned long
ffsl (unsigned long x)
{
	register unsigned long n = 0;

	while ( x ) {
		if ( x & 1 ) break;
		x >>= 1;
		n++;
	}

	return n;
}

static inline unsigned long long
ffsll (register unsigned long long x)
{
	register unsigned long long n = 0;

	while ( x ) {
		if ( x & 1 ) break;
		x >>= 1;
		n++;
	}

	return n;
}

#endif /* __ARCH_HAS_FFS_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_FFS_FUNCTIONS__ */

#define ffs(x) \
	_Generic((x), 																														\
		char			: ffsi(x),		signed char 			: ffsi(x),		unsigned char			: ffsi(x),		\
		short			: ffsi(x),		unsigned short			: ffsi(x),														\
		int			: ffsi(x),		unsigned int			: ffsi(x),														\
		long			: ffsl(x),		unsigned long			: ffsl(x),														\
		long long	: ffsll(x),		unsigned long long	: ffsll(x)														\
	)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ffs_mask (Find First Set as a bitmask)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is set (1) in a bitmask and return the result as a bitmask.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bitmask of which the first bit is to be returned.
 * Return        : A bitmask with the first bit set in @x as the only bit set.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_FFS_MASK_INSTRUCTIONS__
#	define ffs		__arch_ffs_mask
#	define ffsl		__arch_ffs_mask_l
#	define ffsll	__arch_ffs_mask_ll
#elif defined(__COMPILER_HAS_BUILTIN_FFS_MASK_FUNCTIONS__)
#	define ffs		__compiler_builtin_ffs_mask
#	define ffsl		__compiler_builtin_ffs_mask_l
#	define ffsll	__compiler_builtin_ffs_mask_ll
#else

static inline unsigned int
ffs_mask (register unsigned int mask)
{
	return ((mask - 1) & mask) ^ mask;
}

static inline unsigned long
ffs_l_mask (register unsigned long mask)
{
	return ((mask - 1) & mask) ^ mask;
}

static inline unsigned long
ffs_ll_mask (register unsigned long long mask)
{
	return ((mask - 1) & mask) ^ mask;
}

#endif /* __ARCH_HAS_FFS_MASK_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_FFS_MASK_FUNCTIONS__ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : fls (Find Last Set)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is set (1).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the last bit is to be returned.
 * Return        : The number that designates the last bit that is set in @x (0-based), number of bits
 *                 of the type of @x  in case there is no set bit in @x.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_FLS_INSTRUCTIONS__
#	define flsi		__arch_fls
#	define flsl		__arch_fls_l
#	define flsll	__arch_fls_ll
#elif defined(__COMPILER_HAS_BUILTIN_FLS_FUNCTIONS__)
#	define fls		__compiler_builtin_fls
#	define flsl		__compiler_builtin_fls_l
#	define flsll	__compiler_builtin_fls_ll
#else
static inline int flsi (register unsigned int x)
{
	return ( x ) ? sizeof(x) * BITS_IN_BYTE - clz(x) - 1 : sizeof(x) * BITS_IN_BYTE;
}
static inline int flsl (register unsigned long x)
{
	return ( x ) ? sizeof(x) * BITS_IN_BYTE - clzl(x) - 1 : sizeof(x) * BITS_IN_BYTE;
}
static inline int flsll (register unsigned long long x)
{
	return ( x ) ? sizeof(x) * BITS_IN_BYTE - clzll(x) - 1 : sizeof(x) * BITS_IN_BYTE;
}
#endif /* __ARCH_HAS_FLS_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_FLS_FUNCTIONS__ */

#define fls(x) \
	_Generic((x), 																														\
		char			: flsi(x),		signed char 			: flsi(x),		unsigned char			: flsi(x),		\
		short			: flsi(x),		unsigned short			: flsi(x),														\
		int			: flsi(x),		unsigned int			: flsi(x),														\
		long			: flsl(x),		unsigned long			: flsl(x),														\
		long long	: flsll(x),		unsigned long long	: flsll(x)														\
	)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITSOP_FFS_FLS_H__ */
