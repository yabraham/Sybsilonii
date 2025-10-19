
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_UTILITIES_BITSOP_FFS_FLS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_UTILITIES_BITSOP_FFS_FLS_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ffs (Find First Set)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is set (1).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the first bit is to be returned.
 * Return        : The number that designates the first bit that is set in @x.
 *******************************************************************************************************/

#define __ARCH_HAS_FFS_INSTRUCTIONS__

#define __arch_ffs		__arch_x86_ffs
#define __arch_ffs_l		__arch_x86_ffsl
#define __arch_ffs_ll	__arch_x86_ffsll

static inline unsigned int
__arch_x86_ffs (unsigned int x)
{
	if ( x == 0 ) return sizeof(x) * BITS_IN_BYTE;
	return __arch_x86_scan_bit_forward(&x, sizeof(x));
}

static inline unsigned long
__arch_x86_ffsl (unsigned long x)
{
	if ( x == 0 ) return sizeof(x) * BITS_IN_BYTE;
	return __arch_x86_scan_bit_forward(&x, sizeof(x));
}

static inline unsigned long long
__arch_x86_ffsll (unsigned long long x)
{
	if ( x == 0 ) return sizeof(x) * BITS_IN_BYTE;
	return __arch_x86_scan_bit_forward(&x, sizeof(x));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : fls (Find Last Set)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is set (1).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the last bit is to be returned.
 * Return        : The number that designates the last bit that is set in @x.
 *******************************************************************************************************/

#define __ARCH_HAS_FLS_INSTRUCTIONS__

#define __arch_fls		__arch_x86_fls
#define __arch_fls_l		__arch_x86_flsl
#define __arch_fls_ll	__arch_x86_flsll

static inline int
__arch_x86_fls (unsigned int x)
{
	if ( x == 0 ) return sizeof(x) * BITS_IN_BYTE;
	return __arch_x86_scan_bit_backward(&x, sizeof(x));
}

static inline int
__arch_x86_flsl (unsigned long x)
{
	if ( x == 0 ) return sizeof(x) * BITS_IN_BYTE;
	return __arch_x86_scan_bit_backward(&x, sizeof(x));
}

static inline int
__arch_x86_flsll (unsigned long long x)
{
	if ( x == 0 ) return sizeof(x) * BITS_IN_BYTE;
	return __arch_x86_scan_bit_backward(&x, sizeof(x));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_ARCHITECTURE_X86_UTILITIES_BITSOP_FFS_FLS_H__ */
