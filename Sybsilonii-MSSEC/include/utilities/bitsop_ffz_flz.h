
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_ffz_flz.h                                                                **
 **  Description: Defining bit ffz and flz machine primitives for returning the first bit that    **
 **               is cleared, or in other words zero (ffz) and the last such bit (flz) coded in   **
 **               a way to allow more efficient implementation by the underlying architecture     **
 **               and compiler.                                                                   **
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

#if !defined ( __SYBSILONII_UTILITIES_BITSOP_FFZ_FLZ_H__ )
#define __SYBSILONII_UTILITIES_BITSOP_FFZ_FLZ_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>
#include <architecture/utilities/bitsop_ffz_flz.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ffz (Find First Zero)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is cleared (0).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the first bit is to be returned.
 * Return        : The number that designates the first bit that is cleared in @x (1-based), zero in
 *                 case there is no cleared bit in @x.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_FFZ_INSTRUCTIONS__
#	define ffz		__arch_ffz
#	define ffzl		__arch_ffz_l
#	define ffzll	__arch_ffz_ll
#elif defined(__COMPILER_HAS_BUILTIN_FFZ_FUNCTIONS__)
#	define ffz		__compiler_builtin_ffz
#	define ffzl		__compiler_builtin_ffz_l
#	define ffzll	__compiler_builtin_ffz_ll
#else
static inline unsigned int ffz (unsigned int x) { return ffs(~x); }
static inline unsigned long ffzl (unsigned long x) { return ffsl(~x); }
static inline unsigned long long ffzll (unsigned long long x) { return ffsll(~x); }
#endif /* __ARCH_HAS_FFZ_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_FFZ_FUNCTIONS__ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : flz (Find Last Zero)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is cleared (0).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the last bit is to be returned.
 * Return        : The number that designates the last bit that is cleared in @x (1-based), zero in
 *                 case there is no cleared bit in @x.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_FLZ_INSTRUCTIONS__
#	define flz		__arch_flz
#	define flzl		__arch_flz_l
#	define flzll	__arch_flz_ll
#elif defined(__COMPILER_HAS_BUILTIN_FLZ_FUNCTIONS__)
#	define flz		__compiler_builtin_flz
#	define flzl		__compiler_builtin_flz_l
#	define flzll	__compiler_builtin_flz_ll
#else
static inline int flz (register unsigned int x)
{
	return (~x) ? sizeof(x) * BITS_IN_BYTE - clz(~x) - 1 : sizeof(x) * BITS_IN_BYTE;
}
static inline int flzl (register unsigned long x)
{
	return (~x) ? sizeof(x) * BITS_IN_BYTE - clzl(~x) - 1 : sizeof(x) * BITS_IN_BYTE;
}
static inline int flzll (register unsigned long long x)
{
	return (~x) ? sizeof(x) * BITS_IN_BYTE - clzll(~x) - 1 : sizeof(x) * BITS_IN_BYTE;
}
#endif /* __ARCH_HAS_FLZ_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_FLZ_FUNCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITSOP_FFZ_FLZ_H__ */
