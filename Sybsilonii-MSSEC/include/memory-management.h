
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management.h                                                             **
 **  Description: Header file for including all memory-management related files.                  **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <architecture/memory-management.h>
#include <memory-management/mm_types.h>
#include <error-handling/error.h>
#include <memory-management/translation.h>
#include <memory-management/address_space.h>
#include <memory-management/cache.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_tlb.h>
#include <memory-management/mm_mmu.h>
#include <memory-management/mm_physical_memory_allocator.h>
#include <memory-management/mm_page_color.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/mm_percpu_memory.h>
#include <memory-management/mm_virtual_memory_allocator.h>
#include <memory-management/mm_memory_pool_allocator.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_backing_store.h>
#include <memory-management/transactional_memory.h>

/* ---------------------------------------------------------------------------------------------------- */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_H__ */
