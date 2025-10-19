
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_increment_decrement_primitives.h                                         **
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

#if !defined ( __SYBSILONII_ATOMIC_FETCH_AND_INCREMENT_DECREMENT_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_FETCH_AND_INCREMENT_DECREMENT_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_increment_decrement_primitives.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_increment
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory @V, increase it by one and store it
 *                 back to memory. Return the old value of @V.
 * Return        : The previous value of @V before the increment.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_INCREMENT_SUPPORT__)
#	if defined(__arch_atomic_increment_macro)
#	  define __atomic_increment __arch_atomic_increment_macro
#	else
#	  define __atomic_increment __arch_atomic_increment
extern unsigned long __arch_atomic_increment (void* V, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_INCREMENT_SUPPORT__)
#	if defined(__compiler_atomic_increment_macro)
#		define __atomic_increment __compiler_atomic_increment_macro
#	else
#		define __atomic_increment __compiler_atomic_increment
#	endif
extern unsigned long __compiler_atomic_increment (void* V, unsigned int length);
#else
extern unsigned long __atomic_increment (void* V, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_INCREMENT_SUPPORT__ */

#define atomic_increment(V)	__atomic_increment((V), sizeof(*(V)))

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_decrement
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically read a value from memory @V, decrease it by one and store it
 *                 back to memory. Return the old value of @V.
 * Return        : The previous value of @V before the decrement.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_DECREMENT_SUPPORT__)
#	if defined(__arch_atomic_decrement_macro)
#	  define __atomic_decrement __arch_atomic_decrement_macro
#	else
#	  define __atomic_decrement __arch_atomic_decrement
extern unsigned long __arch_atomic_decrement (void* V, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_DECREMENT_SUPPORT__)
#	if defined(__compiler_atomic_decrement_macro)
#		define __atomic_decrement __compiler_atomic_decrement_macro
#	else
#		define __atomic_decrement __compiler_atomic_decrement
#	endif
extern unsigned long __compiler_atomic_decrement (void* V, unsigned int length);
#else
extern unsigned long __atomic_decrement (void* V, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_DECREMENT_SUPPORT__ */

#define atomic_decrement(V)	__atomic_decrement((V), sizeof(*(V)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_FETCH_AND_INCREMENT_DECREMENT_PRIMITIVES_H__ */
