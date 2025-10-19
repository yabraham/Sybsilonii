
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_compare_exchange.h                                                       **
 **  Description: Header file for including all Sybsilonii-defined atomic primitives.             **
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

#if !defined ( __SYBSILONII_ATOMIC_COMPARE_EXCHANGE_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_COMPARE_EXCHANGE_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_compare_exchange.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : atomic_compare_exchange
 * Description   : Atomically compare a variable's value @V to a given expected value @expected
 *                 and update it to a desired value @desired if and only if its value matched the expected.
 * Return        : True if the CAS was successfull (meaning @V's value was @expected and now it's @desired),
 *                 false otherwise (no modification has been made.)
 ************************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__arch_atomic_compare_exchange_macro)
#  	define __atomic_compare_exchange __arch_atomic_compare_exchange_macro
#	else
#  	define __atomic_compare_exchange __arch_atomic_compare_exchange
extern bool __arch_atomic_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__compiler_atomic_compare_exchange_macro)
#  	define __atomic_compare_exchange __compiler_atomic_compare_exchange_macro
#	else
#  	define __atomic_compare_exchange __compiler_atomic_compare_exchange
#	endif
extern bool __compiler_atomic_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#else
extern bool __atomic_compare_exchange
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_SUPPORT__ */

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : atomic_compare_exchange_value
 * Description   : Same as atomic_compare_exchange but instead of returning true or false return the value
 *                 of @V before the exchange of values.
 * Return        : The older value of @V (and so @expected if the CAS was successfull).
 ************************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_VALUE_SUPPORT__)
#	if defined(__arch_atomic_compare_exchange_value_macro)
#  	define __atomic_compare_exchange_value __arch_atomic_compare_exchange_value_macro
#	else
#  	define __atomic_compare_exchange_value __arch_atomic_compare_exchange_value
extern unsigned long __arch_atomic_compare_exchange_value
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COMPARE_EXCHANGE_VALUE_SUPPORT__)
#	if defined(__compiler_atomic_compare_exchange_value_macro)
#  	define __atomic_compare_exchange_value __compiler_atomic_compare_exchange_value_macro
#	else
#  	define __atomic_compare_exchange_value __compiler_atomic_compare_exchange_value
#	endif
extern unsigned long __compiler_atomic_compare_exchange_value
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#else
extern unsigned long __atomic_compare_exchange_value
	(void *restrict V, const void *restrict expected, const void *restrict desired, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_VALUE_SUPPORT__ */

#define atomic_compare_exchange_value(V,expected,desired)	__atomic_compare_exchange_value((V), (expected), (desired), sizeof(*(V)))

static inline bool
__atomic_compare_exchange_values (void* V, unsigned long expected, unsigned long desired, size_t size)
{
	return __atomic_compare_exchange(V, &expected, &desired, size);
}

#define atomic_compare_exchange(_V, _expected, _desired)	 __atomic_compare_exchange_values((_V), (_expected), (_desired), sizeof(*(_V)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_COMPARE_EXCHANGE_PRIMITIVES_H__ */
