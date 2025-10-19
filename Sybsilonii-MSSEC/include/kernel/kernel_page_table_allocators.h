
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel_objects_pool.h                                                          **
 **  Description : The Kernel standard general-purpose memory allocators.                         **
 ** _____________________________________________________________________________________________ **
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

#if !defined ( __SYBSILONII_KERNEL_PAGE_TABLE_ALLOCATORS_H__ )
#define __SYBSILONII_KERNEL_PAGE_TABLE_ALLOCATORS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management.h>
#include <error-handling/error.h>
#include <boot/kernel_bootstrap_parameters.h>

/* --------------------------------------------------------------------------------------------------- */

#if defined __ARCH_HAS_PAGE_TABLE_ALLOCATORS__
#	define __sys_page_table_allocator	__arch_page_table_allocator
#	define __sys_page_table_allocate(allocator, out_phys_addr, out_virt_addr)	__arch_page_table_allocator((allocator), (out_phys_addr), (out_virt_addr))
#	define __sys_page_table_free (allocator, pgtbl)	__arch_page_table_free((allocator), (pgtbl))
#else /* !__ARCH_HAS_PAGE_TABLE_ALLOCATORS__ */
extern const mm_page_table_allocator_t *const __sys_page_table_allocator;
extern status_t __sys_page_table_allocate (const mm_page_table_allocator_t* allocator, phys_addr_t* out_phys_addr, void** out_virt_addr);
extern void __sys_page_table_free (const mm_page_table_allocator_t* allocator, void* pgtbl);
#endif /* __ARCH_HAS_PAGE_TABLE_ALLOCATORS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_PAGE_TABLE_ALLOCATORS_H__ */
