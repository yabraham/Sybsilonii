
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_counter_primitives.h                                                     **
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

#if !defined ( __SYBSILONII_ATOMIC_COUNTER_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_COUNTER_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_counter_primitives.h>
#include <atomics/atomic_load_store_primitives.h>
#include <atomics/atomic_add_subtract_primitives.h>
#include <atomics/atomic_increment_decrement_primitives.h>
#include <atomics/atomic_exchange.h>
#include <atomics/atomic_compare_exchange.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_counter_init
 * ----------------------------------------------------------------------------------------
 * Description   : Initialize an atomic counter variable @V.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_INIT_SUPPORT__)
#	if defined(__arch_atomic_counter_init_macro)
#  	define __atomic_counter_init __arch_atomic_counter_init_macro
#	else
#  	define __atomic_counter_init __arch_atomic_counter_init
extern void __arch_atomic_counter_init (atomic_counter_t * V, const unsigned long value);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_INIT_SUPPORT__)
#  define __atomic_counter_init __compiler_atomic_counter_init
extern void __compiler_atomic_counter_init (atomic_counter_t * V, const unsigned value);
#else
static inline void __atomic_counter_init (atomic_counter_t * V, const unsigned long value)
{
	V->value = value;
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_INIT_SUPPORT__ */

#define atomic_counter_init(V,value) __atomic_counter_init((V), (value))

static inline void atomic_counter_reset (atomic_counter_t * V)
{
	atomic_counter_init(V, 0);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_counter_load
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically read the value of an atomic counter variable @V from memory.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_LOAD_SUPPORT__)
#	if defined(__arch_atomic_counter_load_macro)
#  	define __atomic_counter_load __arch_atomic_counter_load_macro
#	else
#  	define __atomic_counter_load __arch_atomic_counter_load
extern unsigned long __arch_atomic_counter_load (const atomic_counter_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_LOAD_SUPPORT__)
#  define __atomic_counter_load __compiler_atomic_counter_load
extern unsigned long __compiler_atomic_counter_load (const atomic_counter_t * V);
#else
static inline unsigned long __atomic_counter_load (const atomic_counter_t * V)
{
	unsigned long value;
	__atomic_load(&V->value, &value, sizeof(V->value));
	return value;
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_LOAD_SUPPORT__ */

#define __atomic_counter_read	__atomic_counter_load
#define atomic_counter_read	__atomic_counter_read

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_counter_store
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically store the value of @V to an atomic counter variable @V.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_STORE_SUPPORT__)
#	if defined(__arch_atomic_counter_store_macro)
#  	define __atomic_counter_store __arch_atomic_counter_store_macro
#	else
#  	define __atomic_counter_store __arch_atomic_counter_store
extern void __arch_atomic_counter_store (atomic_counter_t * V, unsigned long X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_STORE_SUPPORT__)
#  define __atomic_counter_store __compiler_atomic_counter_store
extern void __compiler_atomic_counter_store (atomic_counter_t * V, unsigned long X);
#else
static inline void __atomic_counter_store (atomic_counter_t * V, unsigned long X)
{
	__atomic_store(&V->value, &X, sizeof(V->value));
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_STORE_SUPPORT__ */

#define __atomic_counter_write	__atomic_counter_store
#define atomic_counter_write		__atomic_counter_write
#define atomic_counter_set			__atomic_counter_write

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_counter_exchange
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically swap the values of two atomic counter variables @V and @X.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_EXCHANGE_SUPPORT__)
#	if defined(__arch_atomic_counter_exchange_macro)
#		define __atomic_counter_exchange __arch_atomic_counter_exchange_macro
#	else
#		define __atomic_counter_exchange __arch_atomic_counter_exchange
extern void __arch_atomic_counter_exchange (atomic_counter_t *restrict V, atomic_counter_t *restrict X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_EXCHANGE_SUPPORT__)
#  define __atomic_counter_exchange __compiler_atomic_counter_exchange
extern void __compiler_atomic_counter_exchange (atomic_counter_t *restrict V, atomic_counter_t *restrict X);
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_EXCHANGE_SUPPORT__)
#else
extern void __atomic_counter_exchange (atomic_counter_t *restrict V, atomic_counter_t *restrict X);
#endif /* __ARCH_HAS_ATOMIC_COUNTER_EXCHANGE_SUPPORT__ */

#define atomic_counter_exchange	__atomic_counter_exchange

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : atomic_counter_compare_exchange
 * Description   : Atomically compare a variable's value @V to a given expected value @expected
 *                 and update it to a desired value @desired if and only if its value matched the expected.
 * Return        : True if the CAS was successfull (meaning @V's value was @expected and now it's @desired),
 *                 false otherwise (no modification has been made.)
 ************************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__arch_atomic_counter_compare_exchange_macro)
#  	define __atomic_counter_compare_exchange __arch_atomic_counter_compare_exchange_macro
#	else
#  	define __atomic_counter_compare_exchange __arch_atomic_counter_compare_exchange
extern bool __arch_atomic_counter_compare_exchange
	(atomic_counter_t *restrict V, const void *restrict expected, const void *restrict desired);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__compiler_atomic_counter_compare_exchange_macro)
#  	define __atomic_counter_compare_exchange __compiler_atomic_counter_compare_exchange_macro
#	else
#  	define __atomic_counter_compare_exchange __compiler_atomic_counter_compare_exchange
#	endif
extern bool __compiler_atomic_counter_compare_exchange
	(atomic_counter_t *restrict V, const void *restrict expected, const void *restrict desired);
#else
static inline bool
__atomic_counter_compare_exchange (atomic_counter_t *restrict V, const void *restrict expected, const void *restrict desired)
{
	return __atomic_compare_exchange(&V->value, expected, desired, sizeof(V->value));
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_COMPARE_EXCHANGE_SUPPORT__ */

#define atomic_counter_compare_exchange	__atomic_counter_compare_exchange

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : atomic_counter_increment
 * --------------------------------------------------------------------------------------------------------
 * Description   : Atomically read an atomic counter variable @V, increase it by one and upadte the result.
 * Return        : Return the previous value of the counter @V before the increment.
 **********************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_INCREMENT_SUPPORT__)
#	if defined(__arch_atomic_counter_increment_macro)
#  	define __atomic_counter_increment __arch_atomic_counter_increment_macro
#	else
#  	define __atomic_counter_increment __arch_atomic_counter_increment
extern unsigned long __arch_atomic_counter_increment (atomic_counter_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_INCREMENT_SUPPORT__)
#  define __atomic_counter_increment __compiler_atomic_counter_increment
extern unsigned long __compiler_atomic_counter_increment (atomic_counter_t * V);
#else
static inline unsigned long __atomic_counter_increment (atomic_counter_t * V)
{
	const typeof(V->value) count = __atomic_increment(&V->value, sizeof(V->value));
	function_postcondition ( count < (typeof(V->value)) ~0 );
	return count;
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_INCREMENT_SUPPORT__ */

#define atomic_counter_increment	__atomic_counter_increment

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : atomic_counter_decrement
 * --------------------------------------------------------------------------------------------------------
 * Description   : Atomically read an atomic counter variable @V, decrease it by one and upadte the result.
 * Return        : Return the previous value of the counter @V before the decrement.
 **********************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_DECREMENT_SUPPORT__)
#	if defined(__arch_atomic_counter_decrement_macro)
#  	define __atomic_counter_decrement __arch_atomic_counter_decrement_macro
#	else
#  	define __atomic_counter_decrement __arch_atomic_counter_decrement
extern unsigned long __arch_atomic_counter_decrement (atomic_counter_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_DECREMENT_SUPPORT__)
#  define __atomic_counter_decrement __compiler_atomic_counter_decrement
extern unsigned long __compiler_atomic_counter_decrement (atomic_counter_t * V);
#else
static inline unsigned long __atomic_counter_decrement (atomic_counter_t * V)
{
	const typeof(V->value) count = __atomic_decrement(&V->value, sizeof(V->value));
	function_postcondition ( count > (typeof(V->value)) 0 );
	return count;
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_DECREMENT_SUPPORT__ */

#define atomic_counter_decrement	__atomic_counter_decrement

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : atomic_counter_add
 * --------------------------------------------------------------------------------------------------------
 * Description   : Atomically read an atomic counter variable @V, add a value to it and upadte the result.
 * Return        : Return the previous value of the counter @V before the addition.
 **********************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_ADD_SUPPORT__)
#	if defined(__arch_atomic_counter_add_macro)
#  	define __atomic_counter_add __arch_atomic_counter_add_macro
#	else
#  	define __atomic_counter_add __arch_atomic_counter_add
extern unsigned long __arch_atomic_counter_add (atomic_counter_t * V, unsigned long X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_ADD_SUPPORT__)
#  define __atomic_counter_add __compiler_atomic_counter_add
extern unsigned long __compiler_atomic_counter_add (atomic_counter_t * V, unsigned long X);
#else
static inline unsigned long __atomic_counter_add (atomic_counter_t * V, unsigned long X)
{
	const typeof(V->value) value = __atomic_add(&V->value, &X, sizeof(V->value));
	function_postcondition ( value < (typeof(V->value)) ~0 );
	return value;
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_ADD_SUPPORT__ */

#define atomic_counter_add	__atomic_counter_add

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : atomic_counter_subtract
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Atomically read an atomic counter variable @V, subtract a value to it and upadte the result.
 * Return        : Return the previous value of the counter @V before the subtraction.
 ***************************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_COUNTER_SUBTRACT_SUPPORT__)
#	if defined(__arch_atomic_counter_subtract_macro)
#  	define __atomic_counter_subtract __arch_atomic_counter_subtract_macro
#	else
#  	define __atomic_counter_subtract __arch_atomic_counter_subtract
extern unsigned long __arch_atomic_counter_subtract (atomic_counter_t * V, unsigned long X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_COUNTER_SUBTRACT_SUPPORT__)
#  define __atomic_counter_subtract __compiler_atomic_counter_subtract
extern unsigned long __compiler_atomic_counter_subtract (atomic_counter_t * V, unsigned long X);
#else
static inline unsigned long __atomic_counter_subtract (atomic_counter_t * V, unsigned long X)
{
	const typeof(V->value) value = __atomic_subtract(&V->value, &X, sizeof(V->value));
	function_postcondition ( value > (typeof(V->value)) 0 );
	return value;
}
#endif /* __ARCH_HAS_ATOMIC_COUNTER_SUBTRACT_SUPPORT__ */

#define atomic_counter_subtract	__atomic_counter_subtract

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_COUNTER_PRIMITIVES_H__ */
