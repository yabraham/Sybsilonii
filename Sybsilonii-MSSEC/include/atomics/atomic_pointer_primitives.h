
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_pointer_primitives.h                                                     **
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

#if !defined ( __SYBSILONII_ATOMIC_POINTER_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_POINTER_PRIMITIVES_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_pointer_primitives.h>
#include <atomics/atomic_load_store_primitives.h>
#include <atomics/atomic_add_subtract_primitives.h>
#include <atomics/atomic_increment_decrement_primitives.h>
#include <atomics/atomic_exchange.h>
#include <atomics/atomic_compare_exchange.h>
#include <runtime-type-system/type_descriptor.h>
#include <debugging.h>

/* ---------------------------------------------------------------------------------------------------- */

#define atomic_pointer_init(atomic_ptr)	((atomic_ptr)->word = 0)

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_pointer_load
 * Description   : Read a pointer from memory atomically.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_LOAD_SUPPORT__)
#	if defined(__arch_atomic_pointer_load_macro)
#  	define __atomic_pointer_load __arch_atomic_pointer_load_macro
#	else
#  	define __atomic_pointer_load __arch_atomic_pointer_load
extern void* __arch_atomic_pointer_load (const void* atomic_ptr);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_LOAD_SUPPORT__)
#  define __atomic_pointer_load __compiler_atomic_pointer_load
extern void* __compiler_atomic_pointer_load (const void* atomic_ptr);
#else
static inline void* __atomic_pointer_load (const void* atomic_ptr)
{
	void* ptr;
	__atomic_load(atomic_ptr, &ptr, sizeof(atomic_ptr));
	return ptr;
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_LOAD_SUPPORT__ */

#define atomic_pointer_load	__atomic_pointer_load

static inline void*
atomic_const_pointer_load (const void* atomic_ptr)
{
	return (void *) atomic_pointer_load(atomic_ptr);
}

#define atomic_pointer_read						atomic_pointer_load
#define atomic_const_pointer_read				atomic_const_pointer_load
#define atomic_pointer_read_t(_atomic_ptr)	((typeof((_atomic_ptr)->pointer)atomic_pointer_read(_atomic_ptr))

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_pointer_store
 * Description   : Store a pointer into memory atomically.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_STORE_SUPPORT__)
#	if defined(__arch_atomic_pointer_store_macro)
#  	define __atomic_pointer_store __arch_atomic_pointer_store_macro
#	else
#  	define __atomic_pointer_store __arch_atomic_pointer_store
extern void __arch_atomic_pointer_store (void *restrict atomic_ptr, const void *restrict ptr);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_STORE_SUPPORT__)
#  define __atomic_pointer_store __compiler_atomic_pointer_store
extern void __compiler_atomic_pointer_store (void *restrict atomic_ptr, const void *restrict ptr);
#else
static inline void
__atomic_pointer_store (void *restrict atomic_ptr, const void *restrict ptr)
{
	__atomic_store(atomic_ptr, ptr, sizeof(atomic_ptr));
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_STORE_SUPPORT__ */

#define atomic_pointer_store	__atomic_pointer_store

static inline void
atomic_const_pointer_store (const void *restrict atomic_ptr, const void *restrict ptr)
{
	atomic_pointer_store((void*)atomic_ptr, ptr);
}

#define atomic_pointer_write			atomic_pointer_store
#define atomic_const_pointer_write	atomic_const_pointer_store

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_pointer_equal
 * Description   : Check two pointers for equality (point to the same addr.) atomically.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_EQUAL_SUPPORT__)
#	if defined(__arch_atomic_pointer_equal_macro)
#  	define __atomic_pointer_equal __arch_atomic_pointer_equal_macro
#	else
#  	define __atomic_pointer_equal __arch_atomic_pointer_equal
extern int __arch_atomic_pointer_equal (const void *restrict atomic_ptr1, const void *restrict atomic_ptr2);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_EQUAL_SUPPORT__)
#  define __atomic_pointer_equal __compiler_atomic_pointer_equal
extern int __compiler_atomic_pointer_equal (const void *restrict atomic_ptr1, const void *restrict atomic_ptr2);
#else
static inline int
__atomic_pointer_equal (const void *restrict atomic_ptr1, const void *restrict atomic_ptr2)
{
	return * (const void**) atomic_ptr1 == * (const void**) atomic_ptr2;
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_EQUAL_SUPPORT__ */

#define atomic_pointer_equal	__atomic_pointer_equal

static inline int
atomic_const_pointer_equal (const void *restrict atomic_ptr1, const void *restrict atomic_ptr2)
{
	return atomic_pointer_equal(atomic_ptr1, atomic_ptr2);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_pointer_copy
 * Description   : Store a pointer into memory atomically.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_COPY_SUPPORT__)
#	if defined(__arch_atomic_pointer_copy_macro)
#  	define __atomic_pointer_copy __arch_atomic_pointer_copy_macro
#	else
#  	define __atomic_pointer_copy __arch_atomic_pointer_copy
extern void __arch_atomic_pointer_copy (void *restrict atomic_ptr, const void *restrict ptr);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_COPY_SUPPORT__)
#  define __atomic_pointer_copy __compiler_atomic_pointer_copy
extern void __compiler_atomic_pointer_copy (void *restrict atomic_ptr, const void *restrict ptr);
#else
static inline void
__atomic_pointer_copy (void *restrict atomic_ptr, const void *restrict ptr)
{
	__atomic_store(atomic_ptr, ptr, sizeof(atomic_ptr));
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_COPY_SUPPORT__ */

#define atomic_pointer_copy	__atomic_pointer_copy

static inline void
__atomic_const_pointer_copy (const void *restrict atomic_ptr, const void *restrict ptr)
{
	atomic_pointer_copy((void*)atomic_ptr, ptr);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_pointers_exchange
 * Description   : Atomically swap two pointers in memory.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTERS_EXCHANGE_SUPPORT__)
#	if defined(__arch_atomic_pointers_exchange_macro)
#  	define __atomic_pointers_exchange __arch_atomic_pointers_exchange_macro
#	else
#  	define __atomic_pointers_exchange __arch_atomic_pointers_exchange
extern void __arch_atomic_pointers_exchange (void * V, void * X);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTERS_EXCHANGE_SUPPORT__)
#  define __atomic_pointers_exchange __compiler_atomic_pointers_exchange
extern void __compiler_atomic_pointers_exchange (void * V, void * X);
#else
static inline void
__atomic_pointers_exchange (void * V, void * X)
{
	__atomic_exchange(V, X, sizeof(X));
}
#endif /* __ARCH_HAS_ATOMIC_POINTERS_EXCHANGE_SUPPORT__ */

#define atomic_pointers_exchange	__atomic_pointers_exchange

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : atomic_pointer_compare_exchange
 * Description   : Atomically compare a pointer @V against an address (pointer) @expected
 *                 and swap it to a desired address (pointer) @desired if the compare matches.
 **********************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_COMPARE_EXCHANGE_SUPPORT__)
#	if defined(__arch_atomic_pointer_compare_exchange_macro)
#  	define __atomic_pointer_compare_exchange __arch_atomic_pointer_compare_exchange_macro
#	else
#  	define __atomic_pointer_compare_exchange __arch_atomic_pointer_compare_exchange
extern bool __arch_atomic_pointer_compare_exchange (void * V, const void *restrict expected, const void *restrict desired);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_COMPARE_EXCHANGE_SUPPORT__)
#  define __atomic_pointer_compare_exchange __compiler_atomic_pointer_compare_exchange
extern bool __compiler_atomic_pointer_compare_exchange (void * V, const void *restrict expected, const void *restrict desired);
#else
extern bool __atomic_pointer_compare_exchange (void * V, const void *restrict expected, const void *restrict desired);
#endif /* __ARCH_HAS_ATOMIC_POINTER_COMPARE_EXCHANGE_SUPPORT__ */

#define atomic_pointer_compare_exchange	__atomic_pointer_compare_exchange

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : atomic_pointer_add
 * Description   : Atomically read a pointer from memory, add to it and store it back to memory.
 ************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_FETCH_ADD_SUPPORT__)
#	if defined(__arch_atomic_pointers_fech_add_macro)
#  	define __atomic_pointers_add __arch_atomic_pointers_add_macro
#	else
#  	define __atomic_pointer_add __arch_atomic_pointer_add
extern void* __arch_atomic_pointer_add (void * atomic_ptr, unsigned long addend, unsigned long object_size);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_FETCH_ADD_SUPPORT__)
#  define __atomic_pointer_add __compiler_atomic_pointer_add
extern void* __compiler_atomic_pointer_add (void * atomic_ptr, unsigned long addend, unsigned long object_size);
#else
static inline void*
__atomic_pointer_add (void * atomic_ptr, unsigned long addend, unsigned long object_size)
{
	function_precondition ( object_size > 0 );
	function_precondition ( !__check_for_multiplication_overflow(addend, object_size) );
	return (void *) __atomic_add(atomic_ptr, (addend *= object_size, &addend), sizeof(atomic_ptr));
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_FETCH_ADD_SUPPORT__ */

#define atomic_pointer_add(_atomic_ptr)	((typeof(*_atomic_ptr))__atomic_pointer_add((_atomic_ptr), sizeof(**_atomic_ptr))

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : atomic_pointer_subtract
 * Description   : Atomically read a pointer from memory, subtract it and store it back to memory.
 **************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_FETCH_SUBTRACT_SUPPORT__)
#	if defined(__arch_atomic_pointers_subtract_macro)
#  	define __atomic_pointers_subtract __arch_atomic_pointers_subtract_macro
#	else
#  	define __atomic_pointer_subtract __arch_atomic_pointer_subtract
extern void* __arch_atomic_pointer_subtract (void * atomic_ptr, unsigned long subtracted, unsigned long object_size);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_FETCH_SUBTRACT_SUPPORT__)
#  define __atomic_pointer_subtract __compiler_atomic_pointer_subtract
extern void* __compiler_atomic_pointer_subtract (void * atomic_ptr, unsigned long subtracted, unsigned long object_size);
#else
static inline void*
__atomic_pointer_subtract (void * atomic_ptr, unsigned long subtracted, unsigned long object_size)
{
	function_precondition ( object_size > 0 );
	function_precondition ( !__check_for_multiplication_overflow(subtracted, object_size) );
	return (void *) __atomic_subtract(atomic_ptr, (subtracted *= object_size, &subtracted), sizeof(atomic_ptr));
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_FETCH_SUBTRACT_SUPPORT__ */

#define atomic_pointer_subtract(_atomic_ptr)	((typeof(*_atomic_ptr))__atomic_pointer_subtract((_atomic_ptr), sizeof(**_atomic_ptr)))

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : atomic_pointer_increment
 * Description   : Atomically read a pointer from memory, add to it and store it back to memory.
 ************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_INCREMENT_SUPPORT__)
#	if defined(__arch_atomic_pointers_increment_macro)
#  	define __atomic_pointers_increment __arch_atomic_pointers_increment_macro
#	else
#  	define __atomic_pointer_increment __arch_atomic_pointer_increment
extern void* __arch_atomic_pointer_increment (void * atomic_ptr, unsigned long object_size);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_INCREMENT_SUPPORT__)
#  define __atomic_pointer_increment __compiler_atomic_pointer_increment
extern void* __compiler_atomic_pointer_increment (void * atomic_ptr, unsigned long object_size);
#else
static inline void*
__atomic_pointer_increment (void * atomic_ptr, unsigned long object_size)
{
	function_precondition ( object_size > 0 );
	return __atomic_pointer_add(atomic_ptr, 1, object_size);
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_INCREMENT_SUPPORT__ */

#define atomic_pointer_increment(_atomic_ptr)	((typeof(*_atomic_ptr))__atomic_pointer_increment((_atomic_ptr), sizeof(**_atomic_ptr)))

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : atomic_pointer_decrement
 * Description   : Atomically read a pointer from memory, subtract it and store it back to memory.
 **************************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_POINTER_DECREMENT_SUPPORT__)
#	if defined(__arch_atomic_pointers_decrement_macro)
#  	define __atomic_pointers_decrement __arch_atomic_pointers_decrement_macro
#	else
#  	define __atomic_pointer_decrement __arch_atomic_pointer_decrement
extern void* __arch_atomic_pointer_decrement (void * atomic_ptr, unsigned long object_size);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_POINTER_DECREMENT_SUPPORT__)
#  define __atomic_pointer_decrement __compiler_atomic_pointer_decrement
extern void* __compiler_atomic_pointer_decrement (void * atomic_ptr, unsigned long object);
#else
static inline void*
__atomic_pointer_decrement (void * atomic_ptr, unsigned long object_size)
{
	function_precondition ( object_size > 0 );
	return __atomic_pointer_subtract(atomic_ptr, 1, object_size);
}
#endif /* __ARCH_HAS_ATOMIC_POINTER_DECREMENT_SUPPORT__ */

#define atomic_pointer_decrement(_atomic_ptr)	((typeof(*_atomic_ptr)__atomic_pointer_decrement((_atomic_ptr), sizeof(**_atomic_ptr)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_POINTER_PRIMITIVES_H__ */
