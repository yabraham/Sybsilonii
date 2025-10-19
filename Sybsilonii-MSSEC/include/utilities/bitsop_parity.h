
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_parity.h                                                                 **
 **  Description: Defining bit parity machine primitives for returning the number of 1-bits in a  **
 **               number / bit-pattern modulo 2 coded in a way to allow more efficient            **
 **               implementation by the underlying architecture and compiler.                     **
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

#if !defined ( __SYBSILONII_UTILITIES_BITSOP_PARITY_H__ )
#define __SYBSILONII_UTILITIES_BITSOP_PARITY_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitparity
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of 1-bits in a number modulo 2.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which parity to return.
 * Return        : The parity - number of 1-bits modulo 2.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_BITPARITY_INSTRUCTIONS__
#	define __bitparity	__arch_bitparity
#	define __bitparityl	__arch_bitparity_l
#	define __bitparityll	__arch_bitparity_ll
#elif defined(__COMPILER_HAS_BUILTIN_BITPARITY_FUNCTIONS__)
#	define __bitparity	__compiler_builtin_bitparity
#	define __bitparityl	__compiler_builtin_bitparity_l
#	define __bitparityll	__compiler_builtin_bitparity_ll
#else
static inline int
__bitparity (register unsigned int x)
{
	/* TODO: Write an implementation! */
	return 0;
}
static inline int
__bitparityl (register unsigned long x)
{
	/* TODO: Write an implementation! */
	return 0;
}
static inline int
__bitparityll (register unsigned long long x)
{
	/* TODO: Write an implementation! */
	return 0;
}
#endif /* __ARCH_HAS_PARITY_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_PARITY_FUNCTIONS__ */

#define bitparity(x) \
	_Generic((x), 																							\
		char			: __bitparity(x),		unsigned char			: __bitparity(x),			\
		short			: __bitparity(x),		unsigned short			: __bitparity(x),			\
		int	 		: __bitparity(x),		unsigned int 			: __bitparity(x),			\
		long	 		: __bitparityl(x),	unsigned long 			: __bitparityl(x),		\
		long long	: __bitparityll(x),	unsigned long long	: __bitparityll(x),		\
		bool			: __bitparity(x),																	\
		default		: __bitparityl(x)																	\
	)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITSOP_PARITY_H__ */
