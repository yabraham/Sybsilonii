
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cache.h                                                                         **
 **  Description: Cache mangement service functions such as invalidation and flushing.            **
 ** _____________________________________________________________________________________________ **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_CACHE_MANAGEMENT_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_CACHE_MANAGEMENT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/memory-management/cache.h>
#include <compiler/builtins/cache.h>
#include <debugging/function_invariants.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mm_cache_invalidate_cacheline
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_INVALIDATE_CACHELINE_INSTRUCTION__
#  define mm_cache_invalidate_cacheline __arch_mm_cache_invalidate_cacheline
extern asmlinkage void __arch_mm_cache_invalidate_cacheline (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_INVALIDATE_CACHELINE_FUNCTION__)
#	define mm_cache_invalidate_cacheline __compiler_builtin_cache_invalidate_cacheline
#else
# define mm_cache_invalidate_cacheline
#endif /* __ARCH_HAS_CACHE_INVALIDATE_CACHELINE_INSTRUCTION__ */

/*
 * mm_cache_writeback_cacheline
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_WRITEBACK_CACHELINE_INSTRUCTION__
#  define mm_cache_writeback_cacheline __arch_mm_cache_writeback_cacheline
extern asmlinkage void __arch_mm_cache_writeback_cacheline (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_WRITEBACK_CACHELINE_FUNCTION__)
#	define mm_cache_writeback_cacheline __compiler_builtin_cache_writeback_cacheline
#else
# define mm_cache_writeback_cacheline
#endif /* __ARCH_HAS_CACHE_WRITEBACK_CACHELINE_INSTRUCTION__ */

/*
 * mm_cache_writeback_inv_cacheline
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_CACHELINE_INSTRUCTION__
#  define mm_cache_writeback_inv_cacheline __arch_mm_cache_writeback_inv_cacheline
extern asmlinkage void __arch_mm_cache_writeback_inv_cacheline (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_WRITEBACK_INVALIDATE_CACHELINE_FUNCTION__)
#	define mm_cache_writeback_inv_cacheline __compiler_builtin_cache_writeback_inv_cacheline
#else
# define mm_cache_writeback_inv_cacheline
#endif /* __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_CACHELINE_INSTRUCTION__ */

/*
 * mm_cache_invalidate_range
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_INVALIDATE_RANGE_INSTRUCTION__
#  define mm_cache_invalidate_range __arch_mm_cache_invalidate_range
extern asmlinkage void __arch_mm_cache_invalidate_range (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_INVALIDATE_RANGE_FUNCTION__)
#	define mm_cache_invalidate_range __compiler_builtin_cache_invalidate_range
#else
# define mm_cache_invalidate_range
#endif /* __ARCH_HAS_CACHE_INVALIDATE_RANGE_INSTRUCTION__ */

/*
 * mm_cache_writeback_range
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_WRITEBACK_RANGE_INSTRUCTION__
#  define mm_cache_writeback_range __arch_mm_cache_writeback_range
extern asmlinkage void __arch_mm_cache_writeback_range (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_WRITEBACK_RANGE_FUNCTION__)
#	define mm_cache_writeback_range __compiler_builtin_cache_writeback_range
#else
# define mm_cache_writeback_range
#endif /* __ARCH_HAS_CACHE_WRITEBACK_RANGE_INSTRUCTION__ */

/*
 * mm_cache_writeback_inv_range
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_RANGE_INSTRUCTION__
#  define mm_cache_writeback_inv_range __arch_mm_cache_writeback_inv_range
extern asmlinkage void __arch_mm_cache_writeback_inv_range (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_WRITEBACK_INVALIDATE_RANGE_FUNCTION__)
#	define mm_cache_writeback_inv_range __compiler_builtin_cache_writeback_inv_range
#else
# define mm_cache_writeback_inv_range
#endif /* __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_RANGE_INSTRUCTION__ */

/*
 * mm_cache_invalidate
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_INVALIDATE_INSTRUCTION__
#  define mm_cache_invalidate __arch_mm_cache_invalidate
extern asmlinkage void __arch_mm_cache_invalidate (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_INVALIDATE_FUNCTION__)
#	define mm_cache_invalidate __compiler_builtin_cache_invalidate
#else
# define mm_cache_invalidate
#endif /* __ARCH_HAS_CACHE_INVALIDATE_INSTRUCTION__ */

/*
 * mm_cache_writeback
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_WRITEBACK_INSTRUCTION__
#  define mm_cache_writeback __arch_mm_cache_writeback
extern asmlinkage void __arch_mm_cache_writeback (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_WRITEBACK_FUNCTION__)
#	define mm_cache_writeback __compiler_builtin_cache_writeback
#else
# define mm_cache_writeback
#endif /* __ARCH_HAS_CACHE_WRITEBACK_INSTRUCTION__ */

/*
 * mm_cache_writeback_invalidate
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_INSTRUCTION__
#  define mm_cache_writeback_invalidate __arch_mm_cache_writeback_invalidate
extern asmlinkage void __arch_mm_cache_writeback_invalidate (const void *restrict mem_addr) __asmlinkage;
#elif defined(__COMPILER_HAS_BUILTIN_CACHE_WRITEBACK_INVALIDATE_FUNCTION__)
#	define mm_cache_writeback_invalidate __compiler_builtin_cache_writeback_invalidate
#else
# define mm_cache_writeback_invalidate
#endif /* __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_INSTRUCTION__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_CACHE_MANAGEMENT_H__ */
