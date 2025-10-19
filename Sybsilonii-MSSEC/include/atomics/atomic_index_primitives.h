
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_index_primitives.h                                                       **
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

#if !defined ( __SYBSILONII_ATOMIC_INDEX_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_INDEX_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_primitives.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_index_init
 * ----------------------------------------------------------------------------------------
 * Description   : Initialize an atomic_index_t variable.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_INDEX_INIT_SUPPORT__)
#	if defined(__arch_atomic_index_init_macro)
#  	define __atomic_index_init __arch_atomic_index_init_macro
#	else
#  	define __atomic_index_init __arch_atomic_index_init
extern void __arch_atomic_index_init (atomic_index_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_INIT_SUPPORT__)
#  define __atomic_index_init __compiler_atomic_index_init
extern void __compiler_atomic_index_init (atomic_index_t * V);
#else
static inline void __atomic_index_init (atomic_index_t * V)
{
	const long init = 0;
	atomic_store(&V->index, &init);
}
#endif /* __ARCH_HAS_ATOMIC_INDEX_INIT_SUPPORT__ */

#define atomic_index_init __atomic_index_init

static inline void atomic_index_reset (atomic_index_t * V)
{
	atomic_index_init(V);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_index_load
 * ----------------------------------------------------------------------------------------
 * Description   : Read the value of an atomic_index_t variable from memory atomically.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_INDEX_LOAD_SUPPORT__)
#	if defined(__arch_atomic_index_load_macro)
#  	define __atomic_index_load __arch_atomic_index_load_macro
#	else
#  	define __atomic_index_load __arch_atomic_index_load
extern long __arch_atomic_index_load (const atomic_index_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_LOAD_SUPPORT__)
#  define __atomic_index_load __compiler_atomic_index_load
extern long __compiler_atomic_index_load (const atomic_index_t * V);
#else
static inline long __atomic_index_load (const atomic_index_t * V)
{
	long value;
	atomic_load(&V->index, &value);
	return value;
}
#endif /* __ARCH_HAS_ATOMIC_INDEX_LOAD_SUPPORT__ */

#define atomic_index_load	__atomic_index_load
#define atomic_index_read	atomic_index_load

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_index_store
 * ----------------------------------------------------------------------------------------
 * Description   : Store the value of an atomic_index_t variable to memory atomically.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_INDEX_STORE_SUPPORT__)
#	if defined(__arch_atomic_index_store_macro)
#  	define __atomic_index_store __arch_atomic_index_store_macro
#	else
#  	define __atomic_index_store __arch_atomic_index_store
extern void __arch_atomic_index_store (atomic_index_t * V, long X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_STORE_SUPPORT__)
#  define __atomic_index_store __compiler_atomic_index_store
extern void __compiler_atomic_index_store (atomic_index_t * V, long X);
#else
static inline void __atomic_index_store (atomic_index_t * V, long X)
{
	atomic_store(&V->index, &X);
}
#endif /* __ARCH_HAS_ATOMIC_INDEX_STORE_SUPPORT__ */

#define atomic_index_store	__atomic_index_store
#define atomic_index_write atomic_index_store

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_index_exchange
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically swap the values of two atomic_index_t variables in memory.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_INDEX_EXCHANGE_SUPPORT__)
#	if defined(__arch_atomic_index_exchange_macro)
#  	define __atomic_index_exchange __arch_atomic_index_exchange_macro
#	else
#  	define __atomic_index_exchange __arch_atomic_index_exchange
extern void __arch_atomic_index_exchange (atomic_index_t *restrict V, atomic_index_t *restrict X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_EXCHANGE_SUPPORT__)
#  define __atomic_index_exchange __compiler_atomic_index_exchange
extern void __compiler_atomic_index_exchange (atomic_index_t *restrict V, atomic_index_t *restrict X);
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_EXCHANGE_SUPPORT__)
#else
extern void __atomic_index_exchange (atomic_index_t *restrict V, atomic_index_t *restrict X);
#endif /* __ARCH_HAS_ATOMIC_INDEX_EXCHANGE_SUPPORT__ */

#define atomic_index_exchange __atomic_index_exchange

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : atomic_index_increment
 * ---------------------------------------------------------------------------------------------------
 * Description   : Atomically read an atomic_index_t value, increase it by one and update the result.
 *****************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_INDEX_INCREMENT_SUPPORT__)
#	if defined(__arch_atomic_index_increment_macro)
#  	define __atomic_index_increment __arch_atomic_index_increment_macro
#	else
#  	define __atomic_index_increment __arch_atomic_index_increment
extern unsigned long __arch_atomic_index_increment (atomic_index_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_INCREMENT_SUPPORT__)
#  define __atomic_index_increment __compiler_atomic_index_increment
extern unsigned long __compiler_atomic_index_increment (atomic_index_t * V);
#else
static inline unsigned long __atomic_index_increment (atomic_index_t * V)
{
	return __atomic_increment(&V->index, sizeof(V->index));
}
#endif /* __ARCH_HAS_ATOMIC_INDEX_INCREMENT_SUPPORT__ */

#define atomic_index_increment	__atomic_index_increment

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : atomic_index_decrement
 * ---------------------------------------------------------------------------------------------------
 * Description   : Atomically read an atomic_index_t value, decrease it by one and update the result.
 *****************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_INDEX_DECREMENT_SUPPORT__)
#	if defined(__arch_atomic_index_decrement_macro)
#  	define __atomic_index_decrement __arch_atomic_index_decrement_macro
#	else
#  	define __atomic_index_decrement __arch_atomic_index_decrement
extern unsigned long __arch_atomic_index_decrement (atomic_index_t * V);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_INDEX_DECREMENT_SUPPORT__)
#	if defined(__compiler_atomic_index_decrement_macro)
#  	define __atomic_index_decrement __compiler_atomic_index_decrement_macro
#	else
#		define __atomic_index_decrement __compiler_atomic_index_decrement
#	endif
extern unsigned long _compiler_atomic_index_decrement (atomic_index_t * V);
#else
static inline unsigned long __atomic_index_decrement (atomic_index_t * V)
{
	return __atomic_decrement(&V->index, sizeof(V->index));
}
#endif /* __ARCH_HAS_ATOMIC_INDEX_DECREMENT_SUPPORT__ */

#define atomic_index_decrement	__atomic_index_decrement

static inline bool compare_and_swap_index (void * V, long expected, long desired)
{
	return __atomic_compare_exchange(V, &expected, &desired, sizeof(expected));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_INDEX_PRIMITIVES_H__ */
