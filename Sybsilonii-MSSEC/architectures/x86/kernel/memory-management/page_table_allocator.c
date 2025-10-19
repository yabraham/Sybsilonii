
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/memory-management/page_table_allocators.c                                **
 **  Description: This code allocates x86 page tables for use by the x86 MMU.                     **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 ** The paging tables structure on 4-level PAE paging mode:                                       **
 **                                                                                               **
 **   Paging Structure        | Entry Name  | Address | Bits  | Size   | Entry Page Mapping       **
 **   ------------------------+-------------+---------+-------+--------------------------------   **
 **    PML4 table             | 4-level     | CR3     | 47:39 | 512GiB | N/A (PS must be 0)       **
 **    Page-directory-pointer | PDPTE       | PML4E   | 38:30 | 1GiB   | 1-GByte page if PS=1     **
 **    Page directory         | PDE         | PDPTE   | 29:21 | 2MiB   | 2-MByte page if PS=1     **
 **    Page table             | PTE         | PDE     | 20:12 | 4KiB   | 4-KByte page             **
 **   ------------------------+-------------+---------+-------+---------------------------------  **
 **                                                                                               **
 **  Bits [0:20] (of the physical address) are used as the page offset in a 2MiB page setting     **
 **  employed by this code.                                                                       **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <system/configuration.h>
#include <utilities/alignment.h>
#include <utilities/function_macros.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/mmu.h>
#include <architecture/memory-management.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/boot/boot_page_tables.h>
#include <architecture/kernel/page_tables.h>
#include <architecture/kernel/address_space.h>
#include <architecture/kernel/segments.h>
#include <architecture/kernel/tables.h>
#include <architecture/kernel/stack.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/machine/descriptors.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <memory-management.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <system/physmemzones.h>
#include <library/bitmap.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static status_t allocate_kernel_page_table (const mm_page_table_allocator_t* allocator, unsigned int nr_tables, phys_addr_t* out_phys_addr, void** out_virt_addr);
static void free_kernel_page_table (const mm_page_table_allocator_t* allocator, void* pgtbl);

static status_t allocate_page_table_from_reserve (const mm_page_table_allocator_t* allocator, phys_addr_t* out_phys_addr, void** out_virt_addr);
static void free_page_table_to_reserve (const mm_page_table_allocator_t* allocator, void* pgtbl);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
__x86_init_boot_page_table_allocator (mm_page_table_allocator_t* allocator)
{
	debug_printf_function_trace("allocator=%p", allocator);

	function_precondition ( allocator != NULL );

	allocator->name		= "__x86_kernel_page_table_reserve";
	allocator->allocate	= allocate_kernel_page_table;
	allocator->free		= free_kernel_page_table;

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_kernel_page_table / free_kernel_page_table
 * Description   : Allocate a new page table for the kernel from the given @addr_space /
 *                 Release a page table back to the reserve or system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space    - The address space from which to reserve a new page table.
 *                 @out_phys_addr - (OUTPUT) The physical address of the newly allocate page table.
 *                 @out_virt_addr - (OUTPUT) The virtual address of the newly allocated page table.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

static status_t
allocate_kernel_page_table (const mm_page_table_allocator_t *const allocator, unsigned int nr_tables, phys_addr_t* out_phys_addr, void** out_virt_addr)
{
	debug_printf_function_trace("allocator=%p,nr_tables=%u,phys_addr=%p,virt_addr=%p", allocator, nr_tables, out_phys_addr, out_virt_addr);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->allocate != NULL );
	function_precondition ( nr_tables > 0 );
	function_precondition ( out_phys_addr != NULL );
	function_precondition ( out_virt_addr != NULL );

	status_t status = allocate_page_table_from_reserve(allocator, out_phys_addr, out_virt_addr);

	if ( unlikely ( status != SUCCESS ) ) {
		mm_physpage_t* page = __physpage_allocate(__sys_mm_physmemzone_normal, nr_tables);
		if ( likely ( page != NULL && !_isError(page) ) ) {
			*out_virt_addr = mm_page_virtual_address(page);
			*out_phys_addr = mm_page_physical_address(page);
			status = SUCCESS;
		}
	}

	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("Allocated %u page tables at virtual address %p physical address %pa.", nr_tables, *out_virt_addr, *out_phys_addr);

	return status;
}

static void
free_kernel_page_table (const mm_page_table_allocator_t *const allocator, void* pgtbl)
{
	debug_printf_function_trace("allocator=%p,pgtbl=%p", allocator, pgtbl);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	__x86_kernel_page_table_reserve_t *const reserve = (__x86_kernel_page_table_reserve_t *) allocator;

	if ( pgtbl >= (void *)reserve->pgtbls_array && pgtbl < (void *)(reserve->pgtbls_array + reserve->nr_pgtables) )
		free_page_table_to_reserve (allocator, pgtbl);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_page_table_from_reserve
 * Description   : Allocate a new page table from the given @addr_space's page tables reserve.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space    - The address space from which to reserve a new page table.
 *                 @out_phys_addr - (OUTPUT) The physical address of the newly allocate page table.
 *                 @out_virt_addr - (OUTPUT) The virtual address of the newly allocated page table.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

static status_t
allocate_page_table_from_reserve (const mm_page_table_allocator_t *const allocator, phys_addr_t* out_phys_addr, void** out_virt_addr)
{
	debug_printf_function_trace("allocator=%p,out_phys_addr=%p,out_virt_addr=%p", allocator, out_phys_addr, out_virt_addr);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->allocate != NULL );
	function_precondition ( out_phys_addr != NULL );
	function_precondition ( out_virt_addr != NULL );

	__x86_kernel_page_table_reserve_t *const reserve = (__x86_kernel_page_table_reserve_t *) allocator;

	if ( reserve->nr_pgtables == 0 ) {
		debug_printf_trace("could not allocate a new page table from the page allocator %p.", allocator);
		define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate a new page table from the reserve");
		return function_error_reference(Status_Code_ERROR_Out_Of_Memory);
	}

	const unsigned long bit_idx = bitmap_ffs_from_bit(&reserve->pgtblfl_bitmap, reserve->alloc_bitidx_hint);
	assert ( bit_idx < bitmap_numofbits(&reserve->pgtblfl_bitmap) );

	bitmap_clear_bit(&reserve->pgtblfl_bitmap, bit_idx);

	const phys_addr_t	pa = __x86_mm_virt_to_phys_addr(reserve->pgtbls_array) + sizeof(__arch_x86_page_table_t) * bit_idx;
	void *const			va = reserve->pgtbls_array + bit_idx;

	reserve->nr_pgtables--;
	reserve->alloc_bitidx_hint = bit_idx + 1;

	*out_phys_addr = pa;
	*out_virt_addr = va;

	debug_printf_trace("Successfully allocated a new page table with allocator %p at physical addr %pa (virtual addr %p).",
							 allocator, pa, va);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : free_page_table_to_reserve
 * Description   : Release a page table back to the page tables reserve of address space @addr_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to which the page table should be returned to.
 *                 @pgtbl      - The virtual address of the page table.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

static void
free_page_table_to_reserve (const mm_page_table_allocator_t *const allocator, void* _pgtbl)
{
	debug_printf_function_trace("allocator=%p,pgtbl=%p", allocator, _pgtbl);

	/* TODO: Add logic to release tables back to the physical memory zone, allocated with __physpage_allocate */
	return;

	if ( unlikely ( _pgtbl == NULL ) )
		return;

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->allocate != NULL );

	__x86_kernel_page_table_reserve_t *const reserve = (__x86_kernel_page_table_reserve_t *) allocator;

	__arch_x86_page_table_t *const pgtbl_base = reserve->pgtbls_array;
	__arch_x86_page_table_t *const pgtbl = _pgtbl;

	assert ( pgtbl >= pgtbl_base );

	unsigned long idx = pgtbl - pgtbl_base;

	debug_printf_trace("freeing page table %p at idx %lu back to the reserve allocator %p...", pgtbl, idx, allocator);

	bitmap_set_bit(&reserve->pgtblfl_bitmap, idx);

	reserve->nr_pgtables++;
	reserve->alloc_bitidx_hint = min(reserve->alloc_bitidx_hint, idx);

	debug_printf_trace("Successfully released the page table %p at physical addr %pa back to the allocator %p.",
							 pgtbl, mm_virt_to_phys_addr(pgtbl), allocator);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
