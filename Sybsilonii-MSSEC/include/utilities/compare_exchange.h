
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    compare_exchange.h                                                              **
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

#if !defined ( __SYBSILONII_UTILITIES_COMPARE_EXCHANGE_PRIMITIVES_H__ )
#define __SYBSILONII_UTILITIES_COMPARE_EXCHANGE_PRIMITIVES_H__ __FILE__

#include <types.h>
#include <architecture/machine/compare_exchange.h>

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : compare_exchange
 * --------------------------------------------------------------------------------------------
 * Description   : Compare a variable's value to a given expected value and update
 *                 it to a desired value if and only if its value matched the expected.
 **********************************************************************************************/

#if defined(__ARCH_HAS_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__arch_compare_exchange_macro)
#  	define __compare_exchange __arch_compare_exchange_macro
#	else
#  	define __compare_exchange __arch_compare_exchange
extern bool __arch_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__compiler_compare_exchange_macro)
#  	define __compare_exchange __compiler_compare_exchange_macro
#	else
#  	define __compare_exchange __compiler_compare_exchange
#	endif
extern bool __compiler_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#else
extern bool __compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#endif /* __ARCH_HAS_COMPARE_EXCHANGE_SUPPORT__ */

#define compare_exchange(V,expected,desired)	__compare_exchange((V), (expected), (desired), sizeof(*(V)))

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : exchange
 * --------------------------------------------------------------------------------------------
 * Description   : Exchange between two variables.
 **********************************************************************************************/

#if defined(__ARCH_HAS_EXCHANGE_SUPPORT__)
#	if defined(__arch_exchange_macro)
#  	define __exchange __arch_exchange_macro
#	else
#  	define __exchange __arch_exchange
extern void __arch_exchange (void *restrict V, void *restrict X, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_EXCHANGE_SUPPORT__)
#	if defined(__compiler_exchange_macro)
#  	define __exchange __compiler_exchange_macro
#	else
#  	define __exchange __compiler_exchange
#	endif
extern void __compiler_exchange (void *restrict V, void *restrict X, unsigned int length);
#else
extern void __exchange (void *restrict V, void *restrict X, unsigned int length);
#endif /* __ARCH_HAS_EXCHANGE_SUPPORT__ */

#define exchange(V,X)	__exchange((V), (X), sizeof(*(V)))

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : pointer_compare_exchange
 * --------------------------------------------------------------------------------------------
 * Description   : Atomically compare a variable's value to a given expected value and update
 *                 it to a desired value if and only if its value matched the expected.
 **********************************************************************************************/

#if defined(__ARCH_HAS_POINTER_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__arch_pointer_compare_exchange_macro)
#  	define __pointer_compare_exchange __arch_pointer_compare_exchange_macro
#	else
#  	define __pointer_compare_exchange __arch_pointer_compare_exchange
extern bool __arch_pointer_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired);
#	endif
#elif defined(__COMPILER_HAS_POINTER_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__compiler_pointer_compare_exchange_macro)
#  	define __pointer_compare_exchange __compiler_pointer_compare_exchange_macro
#	else
#  	define __pointer_compare_exchange __compiler_pointer_compare_exchange
#	endif
extern bool __compiler_pointer_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired);
#else
extern bool __pointer_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired);
#endif /* __ARCH_HAS_POINTER_COMPARE_EXCHANGE_SUPPORT__ */

#define pointer_compare_exchange(V,expected,desired)	__pointer_compare_exchange((V), (expected), (desired))

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : pointers_exchange
 * --------------------------------------------------------------------------------------------
 * Description   : Atomically compare a variable's value to a given expected value and update
 *                 it to a desired value if and only if its value matched the expected.
 **********************************************************************************************/

#if defined(__ARCH_HAS_POINTERS_EXCHANGE_SUPPORT__)
#	if defined(__arch_pointers_exchange_macro)
#  	define __pointers_exchange __arch_pointers_exchange_macro
#	else
#  	define __pointers_exchange __arch_pointers_exchange
extern void __arch_pointers_exchange (const void *restrict V, const void *restrict X);
#	endif
#elif defined(__COMPILER_HAS_POINTERS_EXCHANGE_SUPPORT__)
#	if defined(__compiler_pointers_exchange_macro)
#  	define __pointers_exchange __compiler_pointers_exchange_macro
#	else
#  	define __pointers_exchange __compiler_pointers_exchange
#	endif
extern void __compiler_pointers_exchange (const void *restrict V, const void *restrict X);
#else
static inline void __pointers_exchange (const void *restrict V, const void *restrict X);
static inline void
__pointers_exchange (const void *restrict V, const void *restrict X)
{
	const void* t = *(const void**)V;
	*(const void **) V = * (const void **) X;
	*(const void **) X = t;
}
#endif /* __ARCH_HAS_POINTERS_EXCHANGE_SUPPORT__ */

#define pointers_exchange(V,X)	__pointers_exchange((V), (X))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_COMPARE_EXCHANGE_PRIMITIVES_H__ */
