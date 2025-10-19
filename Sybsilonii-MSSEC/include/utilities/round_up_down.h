
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    round_up_down.h                                                                 **
 **  Description: Macros to round up and down a given integer number.                             **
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

#if !defined ( __SYBSILONII_UTILITIES_ROUND_UP_DOWN_H__ )
#define __SYBSILONII_UTILITIES_ROUND_UP_DOWN_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __round_mask(x,y)		((unsigned int)((y) - 1))
#define __round_mask_l(x,y)	((unsigned long)((y) - 1UL))
#define __round_mask_ll(x,y)	((unsigned long long)((y) - 1ULL))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : round_up
 * -----------------------------------------------------------------------------------------------------
 * Description   : Round up a number to the nearest number
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The number to round up.
 *                 @y - The number to round up nearest to.
 * Return        : The number @x that rounded up nearest to @y.
 *******************************************************************************************************/

#define round_up_macro(x,y)		((((x) - 1) | __round_mask(x,y)) + 1)
#define round_up_l_macro(x,y)		((((x) - 1UL) | __round_mask_l(x,y)) + 1UL)
#define round_up_ll_macro(x,y)	((((x) - 1ULL) | __round_mask_ll(x,y)) + 1ULL)

#ifdef __ARCH_HAS_ROUND_UP_INSTRUCTIONS__
#	define __round_up		__arch_round_up
#	define __round_up_l	__arch_round_up_l
#	define __round_up_ll	__arch_round_up_ll
#elif defined(__COMPILER_HAS_BUILTIN_ROUND_UP_FUNCTIONS__)
#	define __round_up		__compiler_builtin_round_up
#	define __round_up_l	__compiler_builtin_round_up_l
#	define __round_up_ll	__compiler_builtin_round_up_ll
#else
static inline unsigned int __round_up (unsigned int x, unsigned int y)
	{ return round_up_macro(x,y); }
static inline unsigned long __round_up_l (unsigned long x, unsigned long y)
	{ return round_up_l_macro(x,y); }
static inline unsigned long long __round_up_ll (unsigned long long x, unsigned long long y)
	{ return round_up_ll_macro(x,y); }
#endif /* __ARCH_HAS_ROUND_UP_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_ROUND_UP_FUNCTIONS__ */

#define round_up __round_up_l

#define round_size_up(size,align)	round_up((size),(align))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : round_down
 * -----------------------------------------------------------------------------------------------------
 * Description   : Round down a number to the nearest number
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The number to round down.
 *                 @y - The number to round down nearest to.
 * Return        : The number @x that rounded down nearest to @y.
 *******************************************************************************************************/

#define round_down_macro(x,y)		(((x) & ~__round_mask(x,y)))
#define round_down_l_macro(x,y)	(((x) & ~__round_mask_l(x,y)))
#define round_down_ll_macro(x,y)	(((x) & ~__round_mask_ll(x,y)))

#ifdef __ARCH_HAS_ROUND_DOWN_INSTRUCTIONS__
#	define __round_down		__arch_round_down
#	define __round_down_l	__arch_round_down_l
#	define __round_down_ll	__arch_round_down_ll
#elif defined(__COMPILER_HAS_BUILTIN_ROUND_DOWN_FUNCTIONS__)
#	define __round_down		__compiler_builtin_round_down
#	define __round_down_l	__compiler_builtin_round_down_l
#	define __round_down_ll	__compiler_builtin_round_down_ll
#else
static inline unsigned int __round_down (unsigned int x, unsigned int y)
	{ return round_down_macro(x,y); }
static inline unsigned long __round_down_l (unsigned long x, unsigned long y)
	{ return round_down_l_macro(x,y); }
static inline unsigned long long __round_down_ll (unsigned long long x, unsigned long long y)
	{ return round_down_ll_macro(x,y); }
#endif /* __ARCH_HAS_ROUND_DOWN_INSTRUCTIONS__ */

#define round_down __round_down_l

#define divide_round_up(n,d)		(((n) + ((d) - 1)) / (d))
#define divide_round_down(n,d)	((n) / (d))

#define round_size_down(size,align)	round_down((size),(align))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_ROUND_UP_DOWN_H__ */
