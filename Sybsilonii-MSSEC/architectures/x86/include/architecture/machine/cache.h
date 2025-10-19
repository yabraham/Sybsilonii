
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cache.h                                                                         **
 **  Description: Intel x86 architecture cache operation instructions.                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CACHE__H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CACHE__H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#ifndef __ASSEMBLY__
#include <types.h>
#include <architecture/types.h>
#endif /* __ASSEMBLY__ */
#include <architecture/machine/machine_registers.h>

#define __ARCH_HAS_CACHE_WRITEBACK_CACHELINE_INSTRUCTION__
#define __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_CACHELINE_INSTRUCTION__
#define __ARCH_HAS_CACHE_WRITEBACK_INVALIDATE_INSTRUCTION__
#define __ARCH_HAS_CACHE_INVALIDATE_INSTRUCTION__

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_cache_type {
	__x86_cache_type_Invalid	= 0,
	__x86_cache_type_L1_iCACHE	= 1,	/* Level 1 Instruction cache */
	__x86_cache_type_L1_dCACHE,		/* Level 1 Data cache */
	__x86_cache_type_L2_CACHE,			/* Level 2 Unified cache */
	__x86_cache_type_L3_CACHE,			/* Level 3 Unified cache */
	__x86_cache_NR_types,
} __arch_x86_cache_type_t;

typedef enum __arch_x86_cache_level {
	__x86_cache_level_Invalid	= 0,
	__x86_cache_level_L1			= 1,
	__x86_cache_level_L2,
	__x86_cache_level_L3,
	__x86_cache_NR_levels,
} __arch_x86_cache_level_t;

#define __arch_x86_CACHE_DESCRIPTION_MAX_LEN	64

typedef struct __arch_x86_cache_information {
	__arch_x86_cache_type_t		ci_type;
	__arch_x86_cache_level_t	ci_level;
	unsigned short					ci_line_size;
	unsigned char					ci_associativity;
	unsigned char					ci_is_fully_associative;
	unsigned short					ci_nr_sets;
	size_t							ci_total_size;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
	const char					*	ci_text_description;
	char								ci_text_desc_buffer[__arch_x86_CACHE_DESCRIPTION_MAX_LEN];
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
} __arch_x86_cache_information_t;

typedef __arch_x86_cache_information_t __arch_cache_information;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_writeback_cacheline
 * -----------------------------------------------------------------------------------------------------
 * Description   : Writes back to memory the cache line (if modified) that contains the linear address
 *                 specified with the memory operand from any level of the cache hierarchy in the cache
 *                 coherence domain.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_writeback_cacheline (const void *restrict mem_addr) __asmlinkage __leafcall;
#define __arch_mm_cache_writeback_cacheline __arch_x86_writeback_cacheline

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_writeback_invalidate_cacheline
 * -----------------------------------------------------------------------------------------------------
 * Description   : Invalidates from every level of the cache hierarchy in the cache coherence domain the
 *                 cache line that contains the linear address specified with the memory operand. If
 *                 that cache line contains modified data at any level of the cache hierarchy, that data
 *                 is written back to memory.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_writeback_invalidate_cacheline (const void *restrict mem_addr) __asmlinkage __leafcall;
#define __arch_mm_cache_writeback_inv_cacheline __arch_x86_writeback_invalidate_cacheline
extern asmlinkage leafcall void __arch_x86_invalidate_cacheline_optimized (const void *restrict mem_addr) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_invalidate_cache
 * -----------------------------------------------------------------------------------------------------
 * Description   : Invalidates (flushes) the processor's internal cache and issues a special-function
 *                 bus cycle that directs external caches to also flush themselves. Data held in internal
 *                 caches is NOT written back to main memory.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : To write the cache's data back to main memory as well as to invalidate it use
 *                 `__arch_x86_writeback_invalidate_cache's function below instead.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_invalidate_cache (void) __asmlinkage;
#define __arch_mm_cache_invalidate_cache __arch_x86_invalidate_cache

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_writeback_invalidate_cache
 * -----------------------------------------------------------------------------------------------------
 * Description   : Writes back all modified cache lines in the processor's internal cache to main memory
 *                 and invalidates (flushes) the internal cache. The instruction then issues a special-
 *                 function bus cycle that directs external caches to also write back modified data and
 *                 another bus cycle to indicate that the external caches should be invalidated.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_writeback_invalidate_cache (void) __asmlinkage __leafcall;
#define __arch_mm_cache_writeback_invalidate_cache __arch_x86_writeback_invalidate_cache

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_invalidate_internal_caches
 * -----------------------------------------------------------------------------------------------------
 * Description   : Invalidates the processor's internal caches and issues a special-function bus cycle
 *                 that directs external caches to also flush themselves. Data held in the caches domain
 *                 is written back to main memory if modified.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_invalidate_internal_caches (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_cache_prefetch_all_levels / _l2l1 / _l3l2l1
 * -----------------------------------------------------------------------------------------------------
 * Description   : Prefetch memory cache line into all cache levels / cache level 2 and higher / cache
 *                 level 3 and higher in anticipation that the prefetched memory will be used soon.
 ********************************************************************************************************/

extern void asmlinkage leafcall __arch_x86_cache_prefetch_to_all_levels (const char* line) __asmlinkage __leafcall;
extern void asmlinkage leafcall __arch_x86_cache_prefetch_to_l2l1 (const char* line) __asmlinkage __leafcall;
extern void asmlinkage leafcall __arch_x86_cache_prefetch_to_l3l2l1 (const char* line) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_cache_prefetch_write_l2l1
 * -----------------------------------------------------------------------------------------------------
 * Description   : Prefetch memory cache line into cache levels 1 and 2 in anticipation that the
 *                 prefetched memory will be written to soon.
 ********************************************************************************************************/

extern void asmlinkage leafcall __arch_x86_cache_prefetch_write_to_l2l1 (const char* line) __asmlinkage __leafcall;

#endif /* !__ASSEMBLY__ */

#define _INIT_CACHE_INFO_ENTRY(_type, _index, _assoc, _linesize, _totalsize)								\
	.ci_type = (_type),				.ci_descriptor_index = (_index),	.ci_associativity = (_assoc), 	\
	.ci_line_size = (_linesize),	.ci_total_size = (_totalsize)

#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
#	define INIT_CACHE_INFO_ENTRY(_type, _index, _assoc, _linesize, _totalsize, _description)		\
		_INIT_CACHE_INFO_ENTRY((_type), (_index), (_assoc), (_linesize), (_totalsize)), 				\
		.ci_text_description = (_description),
#else	/* !CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
#	define INIT_CACHE_INFO_ENTRY(_type, _index, _assoc, _linesize, _totalsize, _description)		\
		_INIT_CACHE_INFO_ENTRY((_type), (_index), (_assoc), (_linesize), (_totalsize)),
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CACHE__H__ */
