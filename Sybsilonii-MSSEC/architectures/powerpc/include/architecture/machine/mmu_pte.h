
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mmu_pte.h                                                                       **
 **  Description: This file contains defintions and macros for the PowerPC MMU's PTE.             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **   This code follows the PowerPC Architecture and Execution Environment as specified and       **
 **   described in the official PowerPC documents and manuals:                                    **
 **     "The Programming Environments For 32-Bit Microprocessors" by IBM and Motorola,            **
 **     Book   I -- "PowerPC User Instruction Set Architecture",                                  **
 **     Book  II -- "PowerPC Virtual Environment Architecture",                                   **
 **     Book III -- "PowerPC Operating Environment Architecture"                                  **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_POWERPC_MMU_PTE_H__ )
#define __SYBSILONII_ARCHITECTURE_POWERPC_MMU_PTE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <size.h>

#define TLB_WIMG_GUARDED			0x01
#define TLB_WIMG_COHERENT			0x02
#define TLB_WIMG_CACHE_INHIBIT	0x04
#define TLB_WIMG_WRITETHRU			0x08

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*** The Page Table Entry (PTE) ***/
typedef struct {
	unsigned int present					: 1;		/* Present */
	unsigned int page_write_through	: 1;		/* Write Through Caching */
	unsigned int page_cache_disable	: 1;		/* Cache Inhibit */
	unsigned int accessed				: 1;		/* Accessed */
	unsigned int global					: 1;		/* Global */
	unsigned int valid					: 1;		/* Valid Content */
	unsigned int ppn						: 20;		/* Physical Page Number */
} pte_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline uint32_t
get_pte_flags(pte_t* pte_table, uidx_t index)
{
/*	pte_t *const pte = &pte_table[index];
	return (((!pte->page_cache_disable) << PAGE_CACHEABLE_SHIFT) |
		((!pte->present) << PAGE_PRESENT_SHIFT) |
		(1 << PAGE_USER_SHIFT) |
		(1 << PAGE_READ_SHIFT) |
		(1 << PAGE_WRITE_SHIFT) |
		(1 << PAGE_EXEC_SHIFT) |
		(pte->global << PAGE_GLOBAL_SHIFT));*/
	return 0;
}

static inline void
set_pte_flags (pte_t* pte_table, uidx_t index, unsigned long flags)
{
/*	pte_t *const pte = &pte_table[index];
	pte->page_cache_disable = !(flags & PAGE_CACHEABLE);
	pte->present = !(flags & PAGE_NOT_PRESENT);
	pte->global = (flags & PAGE_GLOBAL) != 0;
	pte->valid = 1;*/
}

static inline void
set_pte_present(pte_t *pte_table, uidx_t index)
{
	pte_t *const pte = &pte_table[index];
	pte->present = 1;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_POWERPC_MMU_PTE_H__ */
