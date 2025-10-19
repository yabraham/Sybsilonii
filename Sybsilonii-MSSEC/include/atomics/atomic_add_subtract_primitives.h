
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_add_subtract_primitives.h                                                **
 **  Description: Header file for including all Sibex-defined atomic primitives.                  **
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

#if !defined ( __SYBSILONII_ATOMIC_FETCH_ADD_SUBTRACT_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_FETCH_ADD_SUBTRACT_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_add_subtract_primitives.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : atomic_add
 * --------------------------------------------------------------------------------------------
 * Description   : Atomically read a varaiable from memory, add a given value to it and store
 *                 it back to memory returning the older value of the variable.
 **********************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_ADD_SUPPORT__)
#	if defined(__arch_atomic_add_macro)
#		define __atomic_add __arch_atomic_add_macro
#	else
#  	define __atomic_add __arch_atomic_add
extern unsigned long __arch_atomic_add (void* V, const void* X, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_ADD_SUPPORT__)
#	if defined(__compiler_atomic_add_macro)
#		define __atomic_add __compiler_atomic_add_macro
#	else
#		define __atomic_add __compiler_atomic_add
#	endif
extern unsigned long __compiler_atomic_add (void* V, const void* X, unsigned int length);
#else
extern unsigned long __atomic_add (void* V, const void* X, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_ADD_SUPPORT__ */

#define atomic_add(V,X)	__atomic_add((V), (X), sizeof(*(V)))

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_subtract
 * ----------------------------------------------------------------------------------------
 * Description   : Atomically read a variable from memory, subtract a given value from it
 *                 and store it back to memory returning the older value.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_FETCH_AND_SUBTRACT_SUPPORT__)
#	if defined(__arch_atomic_subtract_macro)
#  	define __atomic_subtract __arch_atomic_subtract_macro
#	else
#		define __atomic_subtract __arch_atomic_subtract
extern unsigned long __arch_atomic_subtract (void* V, const void* X, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_FETCH_AND_SUBTRACT_SUPPORT__)
#	if defined(__compiler_atomic_subtract_macro)
#		define __atomic_subtract __compiler_atomic_subtract_macro
#	else
#		define __atomic_subtract __compiler_atomic_subtract
#	endif
extern unsigned long __compiler_atomic_subtract (void* V, const void* X, unsigned int length);
#else
extern unsigned long __atomic_subtract (void* V, const void* X, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_FETCH_AND_SUBTRACT_SUPPORT__ */

#define atomic_subtract(V,X)	__atomic_subtract((V), (X), sizeof(*(V)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_FETCH_ADD_SUBTRACT_PRIMITIVES_H__ */
