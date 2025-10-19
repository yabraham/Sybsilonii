
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    stack_allocator.h                                                               **
 **  Description: Allocates memory space in the stack frame of the caller.                        **
 **               This temporary space is automatically freed when the function returns.          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_UTILITIES_STACK_ALLOCATOR_H__ )
#define __SYBSILONII_UTILITIES_STACK_ALLOCATOR_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/builtins/alloca.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __stack_memory_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocates memory space in the stack frame of the caller.
 *                 This temporary space is automatically freed when the function returns.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size - The size in bytes of the stack memory to allocate.
 * Return        : A pointer to the beginning of the allocated space.
 * -----------------------------------------------------------------------------------------------------
 * NOTES         : If the allocation causes stack overflow, program behavior is undefined.
 *******************************************************************************************************/

#if defined(__COMPILER_HAS_BUILTIN_STACK_MEMORY_ALLOCATOR)
# 	define __stack_memory_allocate __compiler_builtin_stack_memory_allocate
#elif defined(__ARCH_HAS_BUILTIN_STACK_MEMORY_ALLOCATOR)
# 	define __stack_memory_allocate __arch_stack_memory_allocate
#else
static inline void* __stack_memory_allocate (size_t size) { return NULL; }
#endif /* __ARCH_HAS_BUILTIN_STACK_MEMORY_ALLOCATOR */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_STACK_ALLOCATOR_H__ */
