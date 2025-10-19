
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cache.h                                                                         **
 **  Description: Special architecture and compiler cache macros.                                 **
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

#if !defined ( __SYBSILONII_SYS_CACHE_H__ )
#define __SYBSILONII_SYS_CACHE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <sysconfig.h>
#include <macros.h>
#include <architecture/cache.h>

/* ____________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct __arch_cache_information_t __cache_information_t;

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE_SIZE		CONFIG_MACHINE_CACHE_LINE_SIZE
#elif defined(CONFIG_SYSTEM_CACHE_LINE_SIZE)
#	define CACHE_LINE_SIZE		CONFIG_SYSTEM_CACHE_LINE_SIZE
#elif defined(CONFIG_MACHINE_L1_CACHE_LINE_SIZE)
#	if defined(CONFIG_MACHINE_L2_CACHE_LINE_SIZE)
#		define CACHE_LINE_SIZE	MAX(CONFIG_MACHINE_L1_CACHE_LINE_SIZE, CONFIG_MACHINE_L2_CACHE_LINE_SIZE)
#	else
#		define CACHE_LINE_SIZE	CONFIG_MACHINE_L1_CACHE_LINE_SIZE
#	endif /* CONFIG_MACHINE_L2_CACHE_LINE_SIZE */
#endif /* CONFIG_MACHINE_CACHE_LINE_SIZE */

#ifndef CACHE_LINE_SIZE
#	error ERROR: Could not detect the machine cache line size. Define CONFIG_MACHINE_CACHE_LINE_SIZE.
#endif /* !CACHE_LINE_SIZE */

#ifndef __sys_cacheline_size
#	define __sys_cacheline_size	CACHE_LINE_SIZE
#endif /* __sys_cacheline_size */

#ifndef __cacheline_aligned
#	define __cacheline_aligned	alignas(CACHE_LINE_SIZE)
#endif /* __cacheline_aligned */

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Macro Name  : cache_prefetch_cacheline
 * Description : Load the cache line containing @addr from main memory into the cache hierarchy.
 ************************************************************************************************/

#if defined(__ARCH_HAS_CACHE_PREFETCH_CACHELINE_SUPPORT__)
#	define cache_prefetch_cacheline_read(addr) __arch_cache_prefetch_cacheline_read(addr, sizeof(*(addr)))
#	define cache_prefetch_cacheline_write(addr) __arch_cache_prefetch_cacheline_write(addr, sizeof(*(addr)))
#elif defined(__COMPILER_HAS_CACHE_PREFETCH_CACHELINE_SUPPORT__)
#	define cache_prefetch_cacheline_read(addr) __compiler_cache_prefetch_cacheline_read(addr, sizeof(*(addr)))
#	define cache_prefetch_cacheline_write(addr) __compiler_cache_prefetch_cacheline_write(addr, sizeof(*(addr)))
#else
#	define cache_prefetch_cacheline_read(addr)	{;}
#	define cache_prefetch_cacheline_write(addr)	{;}
#endif /* __ARCH_HAS_CACHE_PREFETCH_CACHELINE_SUPPORT__ */

#define cache_prefetch_cacheline(addr,type) cache_prefetch_cacheline_ ## type(addr)

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Macro Name  : cache_prefetch_explicit
 * Description : Load all of the cachelines corresponding to @size from @addr from main memory into the cache hierarchy.
 ************************************************************************************************************************/

#if defined(__ARCH_HAS_CACHE_PREFETCH_EXPLICIT_SUPPORT__)
#	define cache_prefetch_explicit_read(addr,size) __arch_cache_prefetch_explicit_read((addr), (size))
#	define cache_prefetch_explicit_write(addr,size) __arch_cache_prefetch_explicit_write((addr), (size))
#elif defined(__COMPILER_HAS_CACHE_PREFETCH_EXPLICIT_SUPPORT__)
#	define cache_prefetch_explicit_read(addr,size) __compiler_cache_prefetch_explicit_read((addr), (size))
#	define cache_prefetch_explicit_write(addr,size) __compiler_cache_prefetch_explicit_write((addr), (size))
#else
#	define cache_prefetch_explicit_read(addr,size)	{;}
#	define cache_prefetch_explicit_write(addr,size)	{;}
#endif /* __ARCH_HAS_CACHE_PREFETCH_EXPLICIT_SUPPORT__ */

#define cache_prefetch_explicit(addr,size,type) cache_prefetch_explicit_ ## type((addr), (size))

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Macro Name  : cache_prefetch
 * Description : Load all the cache lines of the object pointed by @addr from main memory into the cache hierarchy.
 ********************************************************************************************************************/

#if defined(__ARCH_HAS_CACHELINE_PREFETCH_SUPPORT__)
#	define cacheline_prefetch_read(addr) __arch_cacheline_prefetch_explicit_read((addr), sizeof(*(addr)))
#	define cacheline_prefetch_write(addr) __arch_cacheline_prefetch_explicit_write((addr), sizeof(*(addr)))
#elif defined(__COMPILER_HAS_CACHELINE_PREFETCH_SUPPORT__)
#	define cacheline_prefetch_read(addr) __compiler_cacheline_prefetch_explicit_read((addr), sizeof(*(addr)))
#	define cacheline_prefetch_write(addr) __compiler_cacheline_prefetch_explicit_write((addr), sizeof(*(addr)))
#else
#	define cacheline_prefetch_read(addr)		{;}
#	define cacheline_prefetch_write(addr)	{;}
#endif /* __ARCH_HAS_CACHE_PREFETCH_SUPPORT__ */

#define cacheline_prefetch(addr,type) cache_prefetch_ ## type(addr)

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Macro Name  : cache_flush
 * Description : Flush the cache line containing the address @addr.
 **********************************************************************************************/

#if defined(__ARCH_HAS_CACHE_FLUSH_CACHELINE_SUPPORT__)
#	define cache_flush_cacheline(addr) __arch_cache_flush_cacheline(addr)
#elif defined(__COMPILER_HAS_CACHE_FLUSH_CACHELINE_SUPPORT__)
#	define cache_flush_cacheline(addr) __compiler_cache_flush_cacheline(addr)
#else
#	define cache_flush_cacheline(addr)	{;}
#endif /* __ARCH_HAS_CACHE_FLUSH_CACHELINE_SUPPORT__ */

typedef struct __sys_cacheline {
	union {
		unsigned long word[CACHE_LINE_SIZE / sizeof(long)];
		unsigned char byte[CACHE_LINE_SIZE];
	};
} __sys_cacheline_t;

typedef struct __sys_cacheline_aligned {
	union {
		unsigned long __cacheline_aligned word[CACHE_LINE_SIZE / sizeof(long)];
		unsigned char __cacheline_aligned byte[CACHE_LINE_SIZE];
	};
} __sys_cacheline_aligned_t;

_Static_assert(sizeof(__sys_cacheline_t) == CACHE_LINE_SIZE, "ERROR: sizeof(__sys_cacheline_t) must be equal to CACHE_LINE_SIZE");
_Static_assert(sizeof(__sys_cacheline_aligned_t) == CACHE_LINE_SIZE, "ERROR: sizeof(__sys_cacheline_aligned_t) must be equal to CACHE_LINE_SIZE");
_Static_assert(alignof(__sys_cacheline_aligned_t) == CACHE_LINE_SIZE, "ERROR: alignof(__sys_cacheline) must be equal to CACHE_LINE_SIZE");

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_CACHE_H__ */
