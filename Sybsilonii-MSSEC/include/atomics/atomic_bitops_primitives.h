
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_bitops_primitives.h                                                      **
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

#if !defined ( __SYBSILONII_ATOMIC_FETCH_AND_BITOPS_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_FETCH_AND_BITOPS_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_bitops_primitives.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_and
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, bitwise AND it with a given value and store the
 *                 updated value back to memory.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_AND_SUPPORT__)
#	if defined(__arch_atomic_and_macro)
#  	define __atomic_and __arch_atomic_and_macro
#	else
#  	define __atomic_and __arch_atomic_and
extern unsigned long __arch_atomic_and (void* V, const void* X, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_AND_SUPPORT__)
#	if defined(__compiler_atomic_and_macro)
#  	define __atomic_and __compiler_atomic_and_macro
#	else
#		define __atomic_and __compiler_atomic_and
#	endif
extern unsigned long __compiler_atomic_and (void* V, const void* X, unsigned int length);
#else
extern unsigned long __atomic_and (void* V, const void* X, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_AND_SUPPORT__ */

#define atomic_and(V,X)	__atomic_and((V), (X), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_or
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, bitwise OR it with a given value and store the
 *                 updated value back to memory.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_OR_SUPPORT__)
#	if defined(__arch_atomic_or_macro)
#  	define __atomic_or __arch_atomic_or_macro
#	else
#  	define __atomic_or __arch_atomic_or
extern unsigned long __arch_atomic_or (void* V, const void* X, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_OR_SUPPORT__)
#	if defined(__compiler_atomic_or_macro)
#  	define __atomic_or __compiler_atomic_or_macro
#	else
#		define __atomic_or __compiler_atomic_or
#	endif
extern unsigned long __compiler_atomic_or (void* V, const void* X, unsigned int length);
#else
extern unsigned long __atomic_or (void* V, const void* X, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_OR_SUPPORT__ */

#define atomic_or(V,X)	__atomic_or((V), (X), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_not
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, invert its bits and store the updated value
 *                 back to memory.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_NOT_SUPPORT__)
#	if defined(__arch_atomic_not_macro)
#  	define __atomic_not __arch_atomic_not_macro
#	else
#  	define __atomic_not __arch_atomic_not
extern unsigned long __arch_atomic_not (void* V, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_NOT_SUPPORT__)
#	if defined(__compiler_atomic_not_macro)
#  	define __atomic_not __compiler_atomic_not_macro
#	else
#		define __atomic_not __compiler_atomic_not
#	endif
extern unsigned long __compiler_atomic_not (void* V, unsigned int length);
#else
extern unsigned long __atomic_not (void* V, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_NOT_SUPPORT__ */

#define atomic_not(V)	__atomic_not((V), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_xor
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, bitwise XOR it with a given value and store the
 *                 updated value back to memory.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_XOR_SUPPORT__)
#	if defined(__arch_atomic_xor_macro)
#  	define __atomic_xor __arch_atomic_xor_macro
#	else
#  	define __atomic_xor __arch_atomic_xor
extern unsigned long __arch_atomic_xor (void* V, const void* X, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_XOR_SUPPORT__)
#	if defined(__compiler_atomic_xor_macro)
#  	define __atomic_xor __compiler_atomic_xor_macro
#	else
#		define __atomic_xor __compiler_atomic_xor
#	endif
extern unsigned long __compiler_atomic_xor (void* V, const void* X, unsigned int length);
#else
extern unsigned long __atomic_xor (void* V, const void* X, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_XOR_SUPPORT__ */

#define atomic_xor(V,X)	__atomic_xor((V), (X), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_shift_right
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, shift it n bits right and store the updated
 *                 value back to memory.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_SHIFT_RIGHT_SUPPORT__)
#	if defined(__arch_atomic_shift_right_macro)
#  	define __atomic_shift_right __arch_atomic_shift_right_macro
#	else
#  	define __atomic_shift_right __arch_atomic_shift_right
extern unsigned long __arch_atomic_shift_right (void* V, unsigned long X, unsigned int n);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_SHIFT_RIGHT_SUPPORT__)
#	if defined(__compiler_atomic_shift_right_macro)
#  	define __atomic_shift_right __compiler_atomic_shift_right_macro
#	else
#		define __atomic_shift_right __compiler_atomic_shift_right
#	endif
extern unsigned long __compiler_atomic_shift_right (void* V, unsigned long X, unsigned int n);
#else
extern unsigned long __atomic_shift_right (void* V, unsigned long X, unsigned int n);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_SHIFT_RIGHT_SUPPORT__ */

#define atomic_shift_right(V,X,n)	__atomic_shift_right((V), (X), (n))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_shift_left
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, shift it n bits left and store the updated
 *                 value back to memory.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_SHIFT_LEFT_SUPPORT__)
#	if defined(__arch_atomic_shift_left_macro)
#	  define __atomic_shift_left __arch_atomic_shift_left_macro
#	else
#	  define __atomic_shift_left __arch_atomic_shift_left
extern unsigned long __arch_atomic_shift_left (void* V, unsigned long X, unsigned int n);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_SHIFT_LEFT_SUPPORT__)
#	if defined(__compiler_atomic_shift_left_macro)
#		define __atomic_shift_left __compiler_atomic_shift_left_macro
#	else
#		define __atomic_shift_left __compiler_atomic_shift_left
#	endif
extern unsigned long __compiler_atomic_shift_left (void* V, unsigned long X, unsigned int n);
#else
extern unsigned long __atomic_shift_left (void* V, unsigned long X, unsigned int n);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_SHIFT_RIGHT_SUPPORT__ */

#define atomic_shift_left(V,X,n)	__atomic_shift_left((V), (X), (n))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_set_bit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, test whether a given bit is set and set it.
 *                 Return the previous bit state.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_SET_BIT_SUPPORT__)
#	if defined(__arch_atomic_set_bit_macro)
#  	define __atomic_set_bit __arch_atomic_set_bit_macro
#	else
#  	define __atomic_set_bit __arch_atomic_set_bit
extern int __arch_atomic_set_bit (void* V, unsigned int bit, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_SET_BIT_SUPPORT__)
#	if defined(__compiler_atomic_set_bit_macro)
#  	define __atomic_set_bit __compiler_atomic_set_bit_macro
#	else
#  	define __atomic_set_bit __compiler_atomic_set_bit
#	endif
extern int __compiler_atomic_set_bit (void* V, unsigned int bit, unsigned int length);
#else
extern int __atomic_set_bit (void* V, unsigned int bit, unsigned int lengt);
#endif /* __ARCH_HAS_ATOMIC_SET_BIT_SUPPORT__ */

#define atomic_set_bit(V,bit)	__atomic_set_bit((V), (bit), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_clear_bit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, test whether a given bit is set and set it.
 *                 Return the previous bit state.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_CLEAR_BIT_SUPPORT__)
#	if defined(__arch_atomic_clear_bit_macro)
#  	define __atomic_clear_bit __arch_atomic_clear_bit_macro
#	else
#  	define __atomic_clear_bit __arch_atomic_clear_bit
extern int __arch_atomic_clear_bit (void* V, unsigned int bit, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_CLEAR_BIT_SUPPORT__)
#	if defined(__compiler_atomic_clear_bit_macro)
#  	define __atomic_clear_bit __compiler_atomic_clear_bit_macro
#	else
#  	define __atomic_clear_bit __compiler_atomic_clear_bit
#	endif
extern int __compiler_atomic_clear_bit (void* V, unsigned int bit, unsigned int length);
#else
extern int __atomic_clear_bit (void* V, unsigned int bit, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_CLEAR_BIT_SUPPORT__ */

#define atomic_clear_bit(V,bit)	__atomic_clear_bit((V), (bit), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_test_and_set_bit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, test whether a given bit is set and set it.
 *                 Return the previous bit state.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_TEST_AND_SET_BIT_SUPPORT__)
#	if defined(__arch_atomic_test_and_set_bit_macro)
#  	define __atomic_test_and_set_bit __arch_atomic_test_and_set_bit_macro
#	else
#  	define __atomic_test_and_set_bit __arch_atomic_test_and_set_bit
extern int __arch_atomic_test_and_set_bit (void* V, unsigned int bit, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_TEST_AND_SET_BIT_SUPPORT__)
#	if defined(__compiler_atomic_test_and_set_bit_macro)
#  	define __atomic_test_and_set_bit __compiler_atomic_test_and_set_bit_macro
#	else
#  	define __atomic_test_and_set_bit __compiler_atomic_test_and_set_bit
#	endif
extern int __compiler_atomic_test_and_set_bit (void* V, unsigned int bit, unsigned int length);
#else
extern int __atomic_test_and_set_bit (void* V, unsigned int bit, unsigned int lengt);
#endif /* __ARCH_HAS_ATOMIC_TEST_AND_SET_BIT_SUPPORT__ */

#define atomic_test_and_set_bit(V,bit)	__atomic_test_and_set_bit((V), (bit), sizeof(*(V)))

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : atomic_test_and_clear_bit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory, test whether a given bit is set and set it.
 *                 Return the previous bit state.
 *******************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_TEST_AND_CLEAR_BIT_SUPPORT__)
#	if defined(__arch_atomic_test_and_clear_bit_macro)
#  	define __atomic_test_and_clear_bit __arch_atomic_test_and_clear_bit_macro
#	else
#  	define __atomic_test_and_clear_bit __arch_atomic_test_and_clear_bit
extern int __arch_atomic_test_and_clear_bit (void* V, unsigned int bit, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_TEST_AND_CLEAR_BIT_SUPPORT__)
#	if defined(__compiler_atomic_test_and_clear_bit_macro)
#  	define __atomic_test_and_clear_bit __compiler_atomic_test_and_clear_bit_macro
#	else
#  	define __atomic_test_and_clear_bit __compiler_atomic_test_and_clear_bit
#	endif
extern int __compiler_atomic_test_and_clear_bit (void* V, unsigned int bit, unsigned int length);
#else
extern int __atomic_test_and_clear_bit (void* V, unsigned int bit, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_TEST_AND_CLEAR_BIT_SUPPORT__ */

#define atomic_test_and_clear_bit(V,bit)	__atomic_test_and_clear_bit((V), (bit), sizeof(*(V)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_FETCH_AND_BITOPS_PRIMITIVES_H__ */
