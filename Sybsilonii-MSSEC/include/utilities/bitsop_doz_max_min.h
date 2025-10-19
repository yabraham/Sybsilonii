
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_doz_max_min.h                                                            **
 **  Description: Perform positive difference (difference or zero), maximum of two values and     **
 **               the minimum of two values implemented in a branch-free way if the underlying    **
 **               allows this (either directly by supporting instructions or by combination of    **
 **               machine instructions.)                                                          **
 **                                                                                               **
 **   Most of the code, algorithms and ideas were taken from the 1st edition of the book          **
 **    "Hacks Delight" by Henry S. Warren, 2008. Addison Wesley ISBN 978-0-201-91465-8.           **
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

/* _____________________________________________________________________________________________
 *
 *                            --- NOTICE --- NOTICE --- NOTICE ---
 *
 * If your compiler refuses to inline the functions implemented here (you can inspect its
 * assembler output -- e.g. with GCC using the -S flag) you'll be better off copy-paste the
 * necessary functions you need directly into your code to avoid the function call overhead
 * which -- in the case of the functions here -- takes a considerable percentage of the
 * execution time (you can see this using a performance profiler such as the GNU gprofiler).
 * This is because the funtions here implemented mostly (if not fully) with bit-wise (OR, AND,
 * XOR, etc.) instructions which virtually on all machines are the fastest machine instructions
 * available in the CPU's ALU.
 * There is a function for each word length (byte, 16bit word, 32bit word and 64bit word)
 * because of performance consideration (some machines perform better on some length than
 * other lengths).
 * _____________________________________________________________________________________________
 */

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_UTILITIES_DOZ_MAX_MIN_H__ )
#define __SYBSILONII_UTILITIES_DOZ_MAX_MIN_H__ __FILE__

#include <compiler/optimizations.h>
#include <types.h>

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : doz / dozul / dozl / dozull / dozll
 * Description   : The difference of two integer values or zero if the result is negative.
 * -----------------------------------------------------------------------------------------------------
 * Input         : The two unsigned / signed integers to differentiate.
 * Output        : The integer value that is the difference of the two integers or zero if the
 *                 result is negative.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : On a RISC machine this algorithm might be implemented in two machine
 *                 instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                 For even faster implementation code the algorithm in Assembler using the
 *                 RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_DOZ_INSTRUCTIONS__
#	define dozi		__arch_doz_i
#	define dozui	__arch_doz_ui
#	define dozl		__arch_doz_l
#	define dozul	__arch_doz_ul
#	define dozll	__arch_doz_ll
#	define dozull	__arch_doz_ull
#elif defined(__COMPILER_HAS_BUILTIN_DOZ_FUNCTIONS__)
#	define dozi		__compiler_builtin_doz_i
#	define dozui	__compiler_builtin_doz_ui
#	define dozl		__compiler_builtin_doz_l
#	define dozul	__compiler_builtin_doz_ul
#	define dozll	__compiler_builtin_doz_ll
#	define dozull	__compiler_builtin_doz_ull
#else
static inline signed long
dozl (register signed long x, register signed long y)
{
	return x >= y ? x - y : 0;
}
static inline unsigned long
dozul (register unsigned long x, register unsigned long y)
{
	return x >= y ? x - y : 0;
}
static inline signed long long
dozll (register signed long long x, register signed long long y)
{
	return x >= y ? x - y : 0;
}
static inline unsigned long long
dozull (register unsigned long long x, register unsigned long long y)
{
	return x >= y ? x - y : 0;
}
static inline signed int
dozi (register signed int x, register signed int y)
{
	return dozl(x,y);
}
static inline unsigned int
dozui (register unsigned int x, register unsigned int y)
{
	return dozul(x,y);
}
#endif /* __ARCH_HAS_DOZ_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_DOZ_FUNCTIONS__ */

#if 0
#define doz(x,y) \
	_Generic((x), 																						\
		signed char			: dozi(x,y),		unsigned char			: dozui(x,y),		\
		signed short		: dozi(x,y),		unsigned short			: dozui(x,y),		\
		signed int			: dozi(x,y),		unsigned int			: dozui(x,y),		\
		signed long			: dozl(x,y),		unsigned long			: dozul(x,y),		\
		signed long long	: dozll(x,y),		unsigned long long	: dozull(x,y),		\
		default				: dozl(x,y)																\
	)
#else
#define doz(x,y) (((x) >= (y)) ? (x) - (y) : 0)
#endif

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : max / maxul / maxl / maxull / maxll
 * Description   : The maximum of two values.
 * -----------------------------------------------------------------------------------------------------
 * Input         : The two unsigned / signed integers to compare.
 * Output        : The integer value that is the maximum of the two integer values.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : On a RISC machine this algorithm might be implemented in 18 machine
 *                 instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                 For even faster implementation code the algorithm in Assembler using the
 *                 RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_MAX_INSTRUCTIONS__
#	define maxi		__arch_max_i
#	define maxui	__arch_max_ui
#	define maxl		__arch_max_l
#	define maxul	__arch_max_ul
#	define maxll	__arch_max_ll
#	define maxull	__arch_max_ull
#elif defined(__COMPILER_HAS_BUILTIN_MAX_FUNCTIONS__)
#	define max		__compiler_builtin_max_i
#	define maxu		__compiler_builtin_max_ui
#	define maxl		__compiler_builtin_max_l
#	define maxul	__compiler_builtin_max_ul
#	define maxll	__compiler_builtin_max_ll
#	define maxull	__compiler_builtin_max_ull
#else
static inline signed long
maxl (register signed long x, register signed long y)
{
	return x > y ? x : y;
}
static inline unsigned long
maxul (register unsigned long x, register unsigned long y)
{
	return x > y ? x : y;
}
static inline signed long long
maxll (register signed long long x, register signed long long y)
{
	return x > y ? x : y;
}
static inline unsigned long long
maxull (register unsigned long long x, register unsigned long long y)
{
	return x > y ? x : y;
}
static inline signed int
maxi (register signed int x, register signed int y)
{
	return maxl(x,y);
}
static inline unsigned int
maxui (register unsigned int x, register unsigned int y)
{
	return maxul(x,y);
}
#endif /* __ARCH_HAS_MAX_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_MAX_FUNCTIONS__ */

#if 0
#define max(x,y) \
	_Generic((x), 																						\
		signed char			: maxi(x,y),		unsigned char			: maxui(x,y),		\
		signed short		: maxi(x,y),		unsigned short			: maxui(x,y),		\
		signed int			: maxi(x,y),		unsigned int			: maxui(x,y),		\
		signed long			: maxl(x,y),		unsigned long			: maxul(x,y),		\
		signed long long	: maxll(x,y),		unsigned long long	: maxull(x,y),		\
		default				: maxl(x,y)																\
	)
#else
#define max(x,y)	((x) > (y) ? (x) : (y))
#endif

#define maximum(x,y)	max(x,y)

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : min / minul / minl / minull / minll
 * Description   : The minimum of two values.
 * -----------------------------------------------------------------------------------------------------
 * Input         : The two unsigned / signed integers to compare.
 * Output        : The integer value that is the minimum of the two integer values.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : On a RISC machine this algorithm might be implemented in 18 machine
 *                 instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                 For even faster implementation code the algorithm in Assembler using the
 *                 RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_MIN_INSTRUCTIONS__
#	define mini		__arch_min_i
#	define minui	__arch_min_ui
#	define minl		__arch_min_l
#	define minul	__arch_min_ul
#	define minll	__arch_min_ll
#	define minull	__arch_min_ull
#elif defined(__COMPILER_HAS_BUILTIN_MIN_FUNCTIONS__)
#	define mini		__compiler_builtin_min_i
#	define minui	__compiler_builtin_min_ui
#	define minl		__compiler_builtin_min_l
#	define minul	__compiler_builtin_min_ul
#	define minll	__compiler_builtin_min_ll
#	define minull	__compiler_builtin_min_ull
#else
static inline signed long
minl (register signed long x, register signed long y)
{
	return x < y ? x : y;
}
static inline unsigned long
minul (register unsigned long x, register unsigned long y)
{
	return x < y ? x : y;
}
static inline signed long long
minll (register signed long long x, register signed long long y)
{
	return x < y ? x : y;
}
static inline unsigned long long
minull (register unsigned long long x, register unsigned long long y)
{
	return x < y ? x : y;
}
static inline signed int
mini (register signed int x, register signed int y)
{
	return minl(x,y);
}
static inline unsigned int
minui (register unsigned int x, register unsigned int y)
{
	return minul(x,y);
}
#endif /* __ARCH_HAS_MIN_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_MIN_FUNCTIONS__ */

#if 0
#define min(x,y) \
	_Generic((x), 																						\
		signed char			: mini(x,y),		unsigned char			: minui(x,y),		\
		signed short		: mini(x,y),		unsigned short			: minui(x,y),		\
		signed int			: mini(x,y),		unsigned int			: minui(x,y),		\
		signed long			: minl(x,y),		unsigned long			: minul(x,y),		\
		signed long long	: minll(x,y),		unsigned long long	: minull(x,y),		\
		default				: minl(x,y)																\
	)
#else
#define min(x,y)	((x) < (y) ? (x) : (y))
#endif

#define minimum(x,y)	min(x,y)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_DOZ_MAX_MIN_H__ */
