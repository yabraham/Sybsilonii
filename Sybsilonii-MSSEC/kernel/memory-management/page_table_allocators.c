
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel/memory-management/page_table_allocators.c                               **
 **  Description : The kernel standard page table allocators.                                     **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <system/configuration.h>
#include <memory-management.h>
#include <memory-management/mm_page_table.h>
#include <kernel/kernel_page_table_allocators.h>
#include <kernel/kernel_memory_pools.h>
#include <kernel/kernel_objects_pools.h>
#include <system/physmemzones.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * The standard kernel page table allocators, in case the architecture did not define one.
 */

#if !defined __ARCH_HAS_PAGE_TABLE_ALLOCATORS__

static status_t page_table_allocate (const mm_page_table_allocator_t* allocator, unsigned int nr_tables, phys_addr_t* out_phys_addr, void** out_virt_addr);
static void page_table_free (const mm_page_table_allocator_t* allocator, void* pgtbl);

const mm_page_table_allocator_t __sys_page_table_allocator__ = {
	.name			= "__sys_page_table_allocator",
	.allocate	= page_table_allocate,
	.free			= page_table_free,
};

const mm_page_table_allocator_t *const __sys_page_table_allocator = &__sys_page_table_allocator__;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_page_table_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a page table to be used in tandem with the Memory Management Unit (MMU).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @allocator     - The page table allocator.
 *                 @out_phys_addr - Will receive the physical address of the page table.
 *                 @out_virt_addr - Will receive the virtual address of the page table.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

static status_t
page_table_allocate (const mm_page_table_allocator_t* allocator, unsigned int nr_tables, phys_addr_t* out_phys_addr, void** out_virt_addr)
{
	debug_printf_function_trace("allocator=%p,nr_tables=%p,out_phys_addr=%p,out_virt_addr=%p",
		allocator, nr_tables, out_phys_addr, out_virt_addr);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->allocate != NULL );
	function_precondition ( out_phys_addr != NULL );
	function_precondition ( out_virt_addr != NULL );

#ifdef __ARCH_HAS_PAGE_TABLE_ALLOCATOR__
	return __arch_page_table_allocate(allocator, nr_tables, out_phys_addr, out_virt_addr);
#endif /* __ARCH_HAS_PAGE_TABLE_ALLOCATOR__ */

	const mm_physpage_t *const page = __physpage_zallocate(__sys_mm_physmemzone_normal, nr_tables);

	if ( unlikely ( page == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	mm_physpage_is_valid(page);

	*out_virt_addr = mm_page_virtual_address(page);
	*out_phys_addr = mm_page_physical_address(page);

	debug_printf_trace("Allocated %u page tables at virtual address %p physical address %pa.", nr_tables, *out_virt_addr, *out_phys_addr);

	return SUCCESS;
}

static void
page_table_free (const mm_page_table_allocator_t* allocator, void* pgtbl)
{
	debug_printf_function_trace("pgtbl=%p", pgtbl);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

#ifdef __ARCH_HAS_PAGE_TABLE_ALLOCATOR__
	__arch_page_table_free(allocator, pgtbl);
#endif /* __ARCH_HAS_PAGE_TABLE_ALLOCATOR__ */
}

#endif /* !__ARCH_HAS_PAGE_TABLE_ALLOCATORS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
