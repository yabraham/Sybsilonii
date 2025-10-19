
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mm_page_table.c                                                                 **
 **  Description: x86's page table management (e.g. mapping and unmapping of physical pages.)     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <system/physmemzones.h>
#include <system/configuration.h>
#include <error-handling/error.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_page_table.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/mmu.h>
#include <architecture/memory-management.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/boot/boot_page_tables.h>
#include <architecture/kernel/page_tables.h>
#include <memallocate_aligned.h>
#include <kernel/kernel_address_space.h>
#include <utilities/bitsop_doz_max_min.h>
#include <utilities/function_macros.h>
#include <utilities/alignment.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t map_ptes
	(__arch_x86_page_table_t* page_table, unsigned long* virt_addr, phys_addr_t* phys_addr, size_t* size, unsigned long flags,
	 const mm_page_table_allocator_t* allocator, bool abort_if_overlap, bool rollback_on_error);

static status_t map_pdes
	(__arch_x86_page_directory_t* pgd_table, unsigned long* virt_addr, phys_addr_t* phys_addr, size_t* size, unsigned long flags,
	 const mm_page_table_allocator_t* allocator, bool abort_if_overlap, bool rollback_on_error);

#ifdef __x86_64__

static status_t map_pdpes
	(__arch_x86_pagedir_pointer_table_t* pdp_table, unsigned long* virt_addr, phys_addr_t* phys_addr, size_t* size,
	 unsigned long flags, const mm_page_table_allocator_t* allocator, bool abort_if_overlap, bool rollback_on_error);

static status_t map_pml4es
	(__arch_x86_pml4_table_t* pml4_table, unsigned long* virt_addr, phys_addr_t* phys_addr, size_t* size, unsigned long flags,
	 const mm_page_table_allocator_t* allocator, bool abort_if_overlap, bool rollback_on_error);

#endif /* __x86_64__ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static status_t unmap_ptes
	(__arch_x86_page_table_t* pg_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator);

static status_t unmap_pdes
	(__arch_x86_page_directory_t* pgd_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator);

#ifdef __x86_64__

static status_t unmap_pdpes
	(__arch_x86_pagedir_pointer_table_t* pdp_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator);

static status_t unmap_pml4es
	(__arch_x86_pml4_table_t* pml4_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator);

#endif /* __x86_64__ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static inline status_t allocate_page_table (const mm_page_table_allocator_t* allocator, phys_addr_t* physaddr, void** virtaddr);
static inline void free_page_table (const mm_page_table_allocator_t* allocator, void* pgtbl);

static inline bool is_pagetable_cleared (const void* pgtbl);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __x86_mm_status_code_Address_Mapping {
	__x86_mm_status_code_ERROR_Address_Mapping_Overlap			= __mm_status_code_ERROR_Address_Mapping_Overlap,		/* Page mapping already exist in the page table */
	__x86_mm_status_code_ERROR_Address_Mapping_U_S_Overlap	= __mm_status_code_ERROR_Address_Mapping_U_S_Overlap,	/* Pages with different U/S (User/Supervisor) access cannot overlap */
} __x86_mm_status_code_Address_Mapping_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : __arch_x86_map_virtual_address
 * Description   : Map a given virtual address range of address space @addr_space to a given physical address range.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to add the mapping to.
 *                 @virtaddr   - The virtual address.
 *                 @physaddr   - The physical address to map @virtaddr address to.
 *                 @size       - The size of the mapping ([@virtaddr,@virtaddr+@size] in bytes.
 *                 @flags      - The x86 page access permissions and attributes.
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *************************************************************************************************************************/

extern status_t
__arch_x86_map_virtual_address (address_space_t *const addr_space, virt_addr_t virtaddr, phys_addr_t physaddr, size_t size,
										  const unsigned long flags)
{
	debug_printf_function_trace("addr_space=%p,virtaddr=%p,physaddr=%pa,size=%zu,flags=0x%lx",
										 addr_space, virtaddr, physaddr, size, flags);

	function_precondition ( addr_space != NULL );
#ifdef __x86_64__
	function_precondition ( size > 0 && size <= Size_512GiB );
#else /* __i386__ */
	function_precondition ( size > 0 && size <= Size_2GiB );
#endif /* __x86_64__ */
	function_precondition ( addr_space->as_page_tables.pgtab_allocator != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_allocator->allocate != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_allocator->free != NULL );

	ON_FUNCTION_TRACE (const virt_addr_t orig_virtaddr = virtaddr);
	ON_FUNCTION_TRACE (const phys_addr_t orig_physaddr = physaddr);
	ON_FUNCTION_TRACE (const size_t orig_size = size);

	virtaddr	= mm_align_virtaddr_to_page(virtaddr);
	physaddr	= mm_align_physaddr_to_page(physaddr);

	debug_printf_trace("x86: Mapping (virtaddr=%p,size=%zu) to (physaddr=%pa,addr_space=‘%s’(%p),flags=0x%lx)... ",
							 virtaddr, size, physaddr, mm_addrspace_name(addr_space), addr_space, flags);

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) addr_space->as_page_tables.pgtab_pointer;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) addr_space->as_page_tables.pgtab_pointer;
#endif

	debug_printf_trace("x86: Page table of addrspace %p (%s) is at (virt=%p,phys=%pa).",
							 addr_space, object_name(addr_space), addr_space->as_page_tables.pgtab_pointer,
							 __x86_mm_virt_to_phys_addr(addr_space->as_page_tables.pgtab_pointer));

#ifdef __x86_64__
	status_t status = map_pml4es(pml4_table, &virtaddr, &physaddr, &size, flags, addr_space->as_page_tables.pgtab_allocator, true, false);
#else /* __i386__ */
	status_t status = map_pdes(pagedir_table, &virtaddr, &physaddr, &size, flags, addr_space->as_page_tables.pgtab_allocator, true, false);
#endif /* __x86_64__ */

#ifdef FUNCTION_TRACE
	if ( status == SUCCESS )
		debug_printf_trace("x86: The virtual address (virtaddr=%p,size=%zu) has been mapped to (physaddr=%pa,addr_space=‘%s’(%p),flags=0x%lx).",
								 orig_virtaddr, orig_size, orig_physaddr, mm_addrspace_name(addr_space), addr_space, flags);
	else
		debug_printf_trace("x86: ERROR: The virtual address (virtaddr=%p,size=%zu) could not be mapped to (physaddr=%pa,addr_space=‘%s’(%p),flags=0x%lx) - %s.",
								 orig_virtaddr, orig_size, orig_physaddr, mm_addrspace_name(addr_space), addr_space, flags, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_unmap_virtual_address
 * Description   : Unmap a given virtual address range of address space @addr_space.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to remove the mapping from.
 *                 @virtaddr   - The virtual address to unmap.
 *                 @size       - The size of the mapping ([@virtaddr,@virtaddr+@size] in bytes.
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 ********************************************************************************************************************/

extern status_t
__arch_x86_unmap_virtual_address (address_space_t *const addr_space, virt_addr_t virtaddr, size_t size)
{
	debug_printf_function_trace("addr_space=%p,virtaddr=%p,size=%zu", addr_space, virtaddr, size);

	function_precondition ( addr_space != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_allocator != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_allocator->allocate != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_allocator->free != NULL );

	ON_FUNCTION_TRACE (const virt_addr_t orig_virtaddr = virtaddr);
	ON_FUNCTION_TRACE (const size_t orig_size = size);

	virtaddr = mm_align_virtaddr_to_page(virtaddr);

	debug_printf_trace("x86: Unmapping (virtaddr=%p,size=%zu,addr_space=‘%s’[%p])... ",
							 virtaddr, size, mm_addrspace_name(addr_space), addr_space);

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) addr_space->as_page_tables.pgtab_pointer;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) addr_space->as_page_tables.pgtab_pointer;
#endif /* __x86_64__ */

	debug_printf_trace("x86: Page table of address space %p is at (virt=%p,phys=%pa).",
							 addr_space, addr_space->as_page_tables.pgtab_pointer,
							 __x86_mm_virt_to_phys_addr(addr_space->as_page_tables.pgtab_pointer));

#ifdef __x86_64__
	status_t status = unmap_pml4es(pml4_table, &virtaddr, &size, addr_space->as_page_tables.pgtab_allocator);
#else /* __i386__ */
	status_t status = unmap_pdes(pagedir_table, &virtaddr, &size, addr_space->as_page_tables.pgtab_allocator);
#endif /* __x86_64__ */

#if 0
	if ( likely ( status == SUCCESS && addr_space == __sys_kernel_addrspace ) )
		for ( char* p_va = (char *) virtaddr; size >= PAGE_SIZE; --size, p_va += PAGE_SIZE )
			__arch_x86_invalidate_tlb_entry(p_va);
#endif

#ifdef FUNCTION_TRACE
	if ( status == SUCCESS )
		debug_printf_trace("x86: The virtual address (virtaddr=%p,size=%zu) was unmapped from address space ‘%s’ (%p).",
								 orig_virtaddr, orig_size, mm_addrspace_name(addr_space), addr_space);
	else
		debug_printf_trace("x86: ERROR: The virtual address (virtaddr=%p,size=%zu) could not be unmapped from address space ‘%s’ (%p).",
								 orig_virtaddr, orig_size, mm_addrspace_name(addr_space), addr_space);
#endif /* FUNCTION_TRACE */

	return status;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : __arch_x86_get_virtual_address_entry
 * Description   : Get the virtual address mapping entry of address space @addr_space that corresponds
 *                 to virtual address @virt_addr.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to add the mapping to.
 *                 @virtaddr   - The virtual address to return its mapping entry.
 *                 @out_entry  - The page's mapping entry in the page table (either PML4E, PDPE, PDE or PTE).
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *************************************************************************************************************************/

extern status_t
__arch_x86_get_virtual_address_entry (const address_space_t *const addr_space, virt_addr_t virt_addr, phys_addr_t* out_entry)
{
	debug_printf_function_trace("addr_space=%p,virt_addr=%p,out_entry=%p", addr_space, virt_addr, out_entry);

	function_precondition ( addr_space != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_allocator != NULL );
	function_precondition ( out_entry != NULL );

	define_function_error(Status_Code_ERROR_Entry_Not_Found, "The virtual address mapping entry does not exist");

	virt_addr	= mm_align_virtaddr_to_page(virt_addr);

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) addr_space->as_page_tables.pgtab_pointer;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) addr_space->as_page_tables.pgtab_pointer;
#endif

	debug_printf_trace("x86: Page table of addrspace %p (%s) is at (virt=%p,phys=%pa).",
							 addr_space, object_name(addr_space), addr_space->as_page_tables.pgtab_pointer,
							 __x86_mm_virt_to_phys_addr(addr_space->as_page_tables.pgtab_pointer));

	/* PML4 Table */

	const unsigned long pml4e_idx = mm_va_pml4e_index_of(virt_addr);

	if ( pml4e_idx >= NR_PDPT_ENTRIES )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	const __arch_x86_pml4e_t *const pml4e = &pml4_table->pml4e[pml4e_idx];

	if ( !(*pml4e & PG_F_V) )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	/* Page Directory Pointer (PDP) Table */

	const __arch_x86_pagedir_pointer_table_t* pdp_table = __x86_mm_phys_to_virt_addr(mm_pml4e_phys_addr(*pml4e));
	const unsigned long pdpe_idx = mm_va_pdpe_index_of(virt_addr);

	if ( pdpe_idx >= NR_PDPT_ENTRIES )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	const __arch_x86_pdpe_t *const pdpe = &pdp_table->pdpe[pdpe_idx];

	if ( !(*pdpe & PG_F_V) )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	if ( (*pdpe & PG_F_PSE) ) {	/* a big 1GiB page? */
		*out_entry = * (unsigned long long*) pdpe;
		return SUCCESS;
	}

	/* Page Directory (PD) Table */

	const __arch_x86_page_directory_t *const pgd_table = __x86_mm_phys_to_virt_addr(mm_pdpe_phys_addr(*pdpe));
	const unsigned long pde_idx = mm_va_pde_index_of(virt_addr);

	if ( pde_idx >= NR_PDT_ENTRIES )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	const __arch_x86_pdpe_t *const pde = &pgd_table->pde[pde_idx];

	if ( !(*pde & PG_F_V) )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	/* Page Table Table */

	const __arch_x86_page_table_t *const page_table = __x86_mm_phys_to_virt_addr(mm_pdpe_phys_addr(*pde));
	const unsigned long pte_idx = mm_va_pde_index_of(virt_addr);

	if ( pte_idx >= NR_PAGE_TABLE_ENTRIES )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	const __arch_x86_pte_t *const pte = &page_table->pte[pte_idx];

	if ( !(*pte & PG_F_V) )
		return function_error_reference(Status_Code_ERROR_Entry_Not_Found);

	debug_printf_trace("x86: The entry of the virtual address (virt_addr=%p) mapping of address space ‘%s’ %p is 0x%llx.",
							 virt_addr, mm_addrspace_name(addr_space), addr_space, *out_entry);

	return SUCCESS;
}

extern status_t
__arch_x86_get_virtual_address_permissions_attributes (const address_space_t* addr_space, virt_addr_t virt_addr,
																		 mm_page_permissions_t* out_permissions, mm_page_attributes_t* out_attribs)
{
	debug_printf_function_trace("addr_space=%p,virt_addr=%p,out_permissions=%p,out_attribs=%p", addr_space, virt_addr, out_permissions, out_attribs);

	phys_addr_t entry;
	status_t status = __arch_x86_get_virtual_address_entry(addr_space, virt_addr, &entry);

	if ( status != SUCCESS )
		return status;

	__arch_x86_flags_to_page_permissions_attributes(entry & PG_F_ALL, out_permissions, out_attribs);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : __arch_x86_map_physical_address
 * Description   : Map a given virtual address range of address space @addr_space to a given physical address range.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to add the mapping to.
 *                 @physaddr   - The physical address to map into the address space @addr_space.
 *                 @size       - The size of the mapping ([@physaddr,@physaddr+@size] in bytes.
 *                 @flags      - The x86 page access permissions and attributes.
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *************************************************************************************************************************/

extern status_t
__arch_x86_map_physical_address (address_space_t *const addr_space, phys_addr_t physaddr, size_t size,
											const unsigned long flags, void** virtaddrp)
{
	debug_printf_function_trace("addr_space=%p,physaddr=%pa,size=%zu,flags=0x%lx,virtaddrp=%p",
										 addr_space, physaddr, size, flags, virtaddrp);

	function_precondition ( addr_space != NULL );

	physaddr	= mm_align_physaddr_to_page(physaddr);

	debug_printf_trace("x86: Mapping (physaddr=%pa,size=%zu) to (addr_space=‘%s’[%p],flags=0x%lx)... ",
							 physaddr, size, mm_addrspace_name(addr_space), addr_space, flags);

	const virt_addr_t virtaddr = (virt_addr_t) __x86_mm_phys_to_virt_addr(physaddr);

	if ( virtaddrp )
		*virtaddrp = (void *) virtaddr;

	return __arch_x86_map_virtual_address(addr_space, virtaddr, physaddr, size, flags);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_unmap_physical_address
 * Description   : Unmap a given virtual address range of address space @addr_space.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to remove the mapping from.
 *                 @physaddr   - The physical address to unmap.
 *                 @size       - The size of the mapping ([@physaddr,@physaddr+@size] in bytes.
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 ********************************************************************************************************************/

extern status_t
__arch_x86_unmap_physical_address (address_space_t *const addr_space, const phys_addr_t physaddr, const size_t size)
{
	debug_printf_function_trace("addr_space=%p,physaddr=%pa,size=%zu", addr_space, physaddr, size);
	function_precondition ( addr_space != NULL );
	debug_printf_trace("x86: Unmapping (physaddr=%pa,size=%zu,addr_space=‘%s’[%p])... ", physaddr, size, mm_addrspace_name(addr_space), addr_space);
	return __arch_x86_unmap_virtual_address(addr_space, (virt_addr_t) __x86_mm_phys_to_virt_addr(physaddr), size);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_map_virtual_address_into_page_table
 * Description   : Same as __arch_x86_map_virtual_address but to a specific page table instead of an address space.
 *****************************************************************************************************************/

extern status_t
__arch_x86_map_virtual_address_into_page_table (__arch_x86_page_table_t* page_table, unsigned long virtaddr, phys_addr_t physaddr,
																size_t size, const unsigned long flags, const mm_page_table_allocator_t *const pgtbl_allocator)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,physaddr=%pa,size=%zu,flags=0x%lx,pgtbl_allocator=%p",
										 page_table, virtaddr, physaddr, size, flags, pgtbl_allocator);

	function_precondition ( page_table != NULL );
#ifdef __x86_64__
	function_precondition ( size > 0 && size <= Size_512GiB );
#else /* __i386__ */
	function_precondition ( size > 0 && size <= Size_2GiB );
#endif /* __x86_64__ */

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) page_table;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) page_table;
#endif /* __x86_64__ */

#ifdef __x86_64__
	return map_pml4es(pml4_table, &virtaddr, &physaddr, &size, flags, pgtbl_allocator, true, false);
#else /* __i386__ */
	return map_pdes(pagedir_table, &virtaddr, &physaddr, &size, flags, pgtbl_allocator, true, false);
#endif /* __x86_64__ */
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_unmap_virtual_address_from_page_table
 * Description   : Remove mapping of a given virtual address range from page table @page_table.
 *****************************************************************************************************************/

extern status_t
__arch_x86_unmap_virtual_address_from_page_table (__arch_x86_page_table_t* page_table, unsigned long virtaddr, size_t size,
																  const mm_page_table_allocator_t *const pgtbl_allocator)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,size=%zu,pgtbl_allocator=%p",
										 page_table, virtaddr, size, pgtbl_allocator);

	function_precondition ( page_table != NULL );
#ifdef __x86_64__
	function_precondition ( size > 0 && size <= Size_512GiB );
#else /* __i386__ */
	function_precondition ( size > 0 && size <= Size_2GiB );
#endif /* __x86_64__ */

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) page_table;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) page_table;
#endif /* __x86_64__ */

#ifdef __x86_64__
	return unmap_pml4es(pml4_table, (virt_addr_t *) &virtaddr, &size, pgtbl_allocator);
#else /* __i386__ */
	return unmap_pdes(pagedir_table, (virt_addr_t *) &virtaddr, &size, pgtbl_allocator);
#endif /* __x86_64__ */
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_map_physical_address_into_page_table
 * Description   : Same as __arch_x86_map_physical_address but to a specific page table instead of an address space.
 *****************************************************************************************************************/

extern status_t
__arch_x86_map_physical_address_into_page_table (__arch_x86_page_table_t* page_table, phys_addr_t physaddr, size_t size,
																 const unsigned long flags, void** virtaddr, const mm_page_table_allocator_t *const pgtbl_allocator)
{
	debug_printf_function_trace("page_table=%p,physaddr=%pa,size=%zu,flags=0x%lx,&virtaddr=%p,pgtbl_allocator=%p",
										 page_table, physaddr, size, flags, virtaddr, pgtbl_allocator);

	function_precondition ( page_table != NULL );
#ifdef __x86_64__
	function_precondition ( size > 0 && size <= Size_512GiB );
#else /* __i386__ */
	function_precondition ( size > 0 && size <= Size_2GiB );
#endif /* __x86_64__ */

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) page_table;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) page_table;
#endif /* __x86_64__ */

#ifdef __x86_64__
	return map_pml4es(pml4_table, (virt_addr_t *) &virtaddr, &physaddr, &size, flags, pgtbl_allocator, true, false);
#else /* __i386__ */
	return map_pdes(pagedir_table, (virt_addr_t *) &virtaddr, &physaddr, &size, flags, pgtbl_allocator, true, false);
#endif /* __x86_64__ */
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_unmap_physical_address_from_page_table
 * Description   : Remove mapping of a given physical address range from page table @page_table.
 *****************************************************************************************************************/

extern status_t
__arch_x86_unmap_physical_address_from_page_table (__arch_x86_page_table_t* page_table, phys_addr_t physaddr, size_t size,
																	const mm_page_table_allocator_t *const pgtbl_allocator)
{
	debug_printf_function_trace("page_tables=%p,physaddr=%pa,size=%zu,pgtbl_allocator=%p",
										 page_table, physaddr, size, pgtbl_allocator);

	function_precondition ( page_table != NULL );
#ifdef __x86_64__
	function_precondition ( size > 0 && size <= Size_512GiB );
#else /* __i386__ */
	function_precondition ( size > 0 && size <= Size_2GiB );
#endif /* __x86_64__ */

#ifdef __x86_64__
	__arch_x86_pml4_table_t *const pml4_table = (__arch_x86_pml4_table_t *) page_table;
#else /* __i386__ */
	__arch_x86_page_directory_t *const pagedir_table = (__arch_x86_page_directory_t *) page_table;
#endif /* __x86_64__ */

	virt_addr_t virtaddr = (virt_addr_t) __x86_mm_phys_to_virt_addr(physaddr);

#ifdef __x86_64__
	return unmap_pml4es(pml4_table, &virtaddr, &size, pgtbl_allocator);
#else /* __i386__ */
	return unmap_pdes(pagedir_table, &virtaddr, &size, pgtbl_allocator);
#endif /* __x86_64__ */
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_mm_allocate_page_table
 * Description   : Allocate and initialize a fresh x86 hardware page tables (PML4,PDP,PD,PT).
 ***************************************************************************************************************/

extern status_t
__arch_x86_mm_allocate_page_table (__arch_x86_page_table_t ** out_page_tables, unsigned int nr_tables, memory_allocator_t *const memalloc)
{
	debug_printf_function_trace("out_page_tables=%p,nr_tables=%u,memalloc=%p", out_page_tables, nr_tables, memalloc);

	function_precondition ( out_page_tables != NULL );
	function_precondition ( nr_tables > 0 );
	function_precondition ( memalloc != NULL );

	__arch_x86_page_table_t* page_tables = physpage_zallocate(__sys_mm_physmemzone_normal, nr_tables);

	if ( unlikely ( page_tables == NULL ) ) {
		define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate memory for a new page table - Out of memory");
		return function_error_reference(Status_Code_ERROR_Out_Of_Memory);
	}

	*out_page_tables = page_tables;

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_mm_free_page_table
 * Description   : Remove page table allocated with __arch_x86_mm_allocate_page_table and release its resources.
 ***************************************************************************************************************/

extern void
__arch_x86_mm_free_page_table (__arch_x86_page_table_t ** page_tables, unsigned int nr_tables, memory_allocator_t *const memalloc)
{
	debug_printf_function_trace("page_tables=%p,nr_tables=%u,memalloc=%p", page_tables, nr_tables, memalloc);

	function_precondition ( page_tables != NULL );
	function_precondition ( nr_tables > 0 );
	function_precondition ( memalloc != NULL );

	memfree_aligned(page_tables, memalloc);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_mm_set_page_table
 * Description   : Change the page tables of the address space @addr_space to the given page tables @pgtables.
 **************************************************************************************************************/

extern status_t
__arch_x86_mm_set_page_table (address_space_t *const addr_space, __arch_x86_page_table_t *const pgtables)
{
	debug_printf_function_trace("addr_space=%p,pgtables=%p", addr_space, pgtables);

	function_precondition ( addr_space != NULL );
	function_precondition ( addr_space->as_page_tables.pgtab_pointer == NULL );
	function_precondition ( pgtables != NULL );

	addr_space->as_page_tables.pgtab_pointer = pgtables;

	return SUCCESS;
}

  //////////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                    //
 //   _                                                                          _   ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Actual x86 mapping functions implementation (private) ░░░▒▒▓█  |                       //
 //  V                                                                         V     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                    //
  //////////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : map_ptes
 * Description   : Map Page Table Entries (PTEs) for a given tuple (@virt_addr,@phys_addr) into the page table
 *                 @pg_table of address space @as.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @pg_table  - The page table to add the mapping to.
 *                 @virt_addr - The virtual address of the requested mapping.
 *                 @phys_addr - The physical address to map @virt_addr address to.
 *                 @size      - The size of the mapping in bytes.
 *                 @flags     - The x86 page access permissions and attributes.
 *                 @allocator - The page table allocator that will be called in case that a new page table is
 *                              required (e.g. when splitting a large page mapping into a page table.)
 *                 @abort_if_overlap - In case a mapping is either fully or partially overlap abort immediately
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS - if mapping was installed successfully or
 *                 __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned,
 *                 __sys_Status_ERROR_Out_Of_Memory if no available memory for creating a new page table in case needed
 *************************************************************************************************************************/

static status_t
map_ptes (__arch_x86_page_table_t *const page_table, unsigned long *const virt_addr, phys_addr_t *const phys_addr,
			 size_t* size, unsigned long flags, const mm_page_table_allocator_t* page_table_allocator,
			 bool abort_if_overlap, bool rollback_on_error)
{
	debug_printf_function_trace("page_table=%p,&virt_addr=%p,&phys_addr=%pa,&size=%p,flags=0x%lx,allocator=%p,abort_if_overlap=%d,rollback_on_error=%d",
										 page_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

	function_precondition ( page_table != NULL );
	function_precondition ( virt_addr != NULL );
	function_precondition ( phys_addr != NULL );
	function_precondition ( size != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( page_table_allocator != NULL );

	define_function_error(__x86_mm_status_code_ERROR_Address_Mapping_Overlap,
								 "Attempted to overwrite a page table entry (PTE) which is already populated (P=1)");

	flags &= ~PG_F_PSE;

	unsigned long pte_idx = mm_va_pte_index_of(*virt_addr);
	const unsigned long start_pte_idx = pte_idx;

	function_precondition ( pte_idx < NR_PAGE_TABLE_ENTRIES );

	debug_printf_trace("Mapping PTEs: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
							 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

	while ( *size > 0 && pte_idx < NR_PAGE_TABLE_ENTRIES ) {

		assert_error_descriptive (is_aligned_to(*phys_addr, PAGE_SIZE_4KiB), __sys_Status_ERROR_Unaligned_Address,
			"Attempted to map 4KiB virtual page to an unaligned physical page address %pa!", *phys_addr);

		debugv_printf_trace("Mapping PTE[%lu]: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx... ",
								  pte_idx, *virt_addr, *virt_addr + PAGE_SIZE - 1, *phys_addr, *phys_addr + PAGE_SIZE - 1, *size, flags);

		if ( page_table->pte[pte_idx] & PG_F_V ) {
			if ( (page_table->pte[pte_idx] & ~(PG_F_STATE)) != (((*phys_addr & ~PAGE_MASK_PTE) | flags) & ~PG_F_STATE) ) {
				debug_printf_trace("The entry at PTE[%lu] is already populated (0x%lx) and different than 0x%lx.",
										 pte_idx, page_table->pte[pte_idx], (*phys_addr & ~PAGE_MASK_PTE) | flags);
				if ( abort_if_overlap )
					break;
			}
		}

		page_table->pte[pte_idx++] = (*phys_addr & ~PAGE_MASK_PTE) | flags;

		*phys_addr += PAGE_SIZE;
		*virt_addr += PAGE_SIZE;
		*size -= min(*size, PAGE_SIZE);

	} /* while */

	/* Rollback in case of an error. */
	if ( unlikely ( *size > 0 && pte_idx < NR_PAGE_TABLE_ENTRIES ) ) {
		if ( rollback_on_error ) {
			debug_printf_trace("Rolling back changes made to the page table at %p...", page_table);
			while ( pte_idx > start_pte_idx ) page_table->pte[pte_idx--] = 0;
			page_table->pte[pte_idx] = 0;
		}
		return function_error_reference(__x86_mm_status_code_ERROR_Address_Mapping_Overlap);
	}

	function_postcondition ( *size == 0 || pte_idx == NR_PAGE_TABLE_ENTRIES );

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : map_pdes
 * Description   : Map Page Directory Entries (PDEs) for a given tuple (@virt_addr,@phys_addr) into the page directory
 *                 table @pgd_table of address space @as.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @pgd_table - The page directory table to add the mapping to.
 *                 @virt_addr - The virtual address of the requested mapping.
 *                 @phys_addr - The physical address to map @virt_addr address to.
 *                 @size      - The size of the mapping in bytes.
 *                 @flags     - The x86 page access permissions and attributes.
 *                 @allocator - The page table allocator that will be called in case that a new page directory
 *                              is required (e.g. when splitting a large page mapping into a page directory.)
 *                 @abort_if_overlap - In case a mapping is either fully or partially overlap abort immediately
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was installed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned,
 *                  __sys_Status_ERROR_Out_Of_Memory if no available memory for creating a new page table in case neede.)
 *************************************************************************************************************************/

static status_t
map_pdes (__arch_x86_page_directory_t *const pgd_table, unsigned long *const virt_addr, phys_addr_t *const phys_addr,
			 size_t* size, unsigned long flags, const mm_page_table_allocator_t* page_table_allocator,
			 bool abort_if_overlap, bool rollback_on_error)
{
	debug_printf_function_trace("pgd_table=%p,&virt_addr=%p,&phys_addr=%p,&size=%p,flags=0x%lx,allocator=%p,abort_if_overlap=%d,rollback_on_error=%d",
										 pgd_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

	function_precondition ( pgd_table != NULL );
	function_precondition ( virt_addr != NULL );
	function_precondition ( phys_addr != NULL );
	function_precondition ( size != NULL );
	function_precondition ( *size > 0 );

	unsigned long pde_idx = mm_va_pde_index_of(*virt_addr);
	const unsigned long start_pde_idx = pde_idx;

	debug_printf_trace("Mapping PDEs: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
							 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

	status_t status = SUCCESS;

	while ( *size > 0 && pde_idx < NR_PDT_ENTRIES ) {

		debugv_printf_trace("Mapping PDE[%lu]: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
								  pde_idx, *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

		__arch_x86_pde_t *const pde = &pgd_table->pde[pde_idx++];

		if ( (*pde & PG_F_V) && !(*pde & PG_F_PSE) ) {	/* a page table? */

			debug_printf_trace("The entry at PDE[%lu] is a valid page table: 0x%lx.", pde_idx - 1, *pde);

			if ( (flags & PG_F_USR) ) {
				*pde |= PG_F_USR;	/* allow for user page access within the page table */
				debug_printf_trace("The entry at PDE[%lu] transformed the page table from supervisor to user access mode.\n", pde_idx - 1);
			}

			__arch_x86_page_table_t *const pg_table = __x86_mm_phys_to_virt_addr(mm_pde_phys_addr(*pde));
			status = map_ptes(pg_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

			if ( unlikely ( status != SUCCESS ) ) {
				debug_printf_trace("ERROR: Could not add PTE table virt [%p..%p] -> phys [%pa..%pa] into page table %p - %s.",
										 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, pg_table, _error_description(status));
				break;
			}

		} else {

			if ( (*size >= PAGE_SIZE_2MiB) && is_aligned_to(*phys_addr, PAGE_SIZE_2MiB) ) {
				if ( !(*pde & PG_F_V) ) {	/* !(*pde & PG_F_V) && (*size >= PAGE_SIZE_2MiB) && is_aligned_to(*phys_addr, PAGE_SIZE_2MiB) */
					/* install new PDE */
					debugv_printf_trace("Installing new PDE (2MiB) virt mapping [%p..%p] -> phys [%pa..%pa] at PDE[%lu].",
											  *virt_addr, *virt_addr + PAGE_SIZE_2MiB - 1, *phys_addr, *phys_addr + PAGE_SIZE_2MiB - 1, pde_idx - 1);
					*pde = (*phys_addr & ~PAGE_MASK_PDE) | PG_F_PSE | flags;
					*phys_addr += PAGE_SIZE_2MiB;
					*virt_addr += PAGE_SIZE_2MiB;
					assert ( *size >= PAGE_SIZE_2MiB );
					*size -= PAGE_SIZE_2MiB;
				} else {	/* (*pde & PG_F_V) && (*size >= PAGE_SIZE_2MiB) && is_aligned_to(*phys_addr, PAGE_SIZE_2MiB) */
					/* use the existing mapping */
					debugv_printf_trace("Using existing PDE (2MiB) virt mapping [%p..%p] at pde[%lu]: 0x%lx.",
											  *virt_addr, *virt_addr + PAGE_SIZE_2MiB - 1, pde_idx - 1, *pde);
					*virt_addr += PAGE_SIZE_2MiB;
					assert ( *size >= PAGE_SIZE_2MiB );
					*size -= PAGE_SIZE_2MiB;
					continue;
				}
			} else { /* (!(*pde & PG_F_V) || (*pde & PG_F_PSE)) && ((*size < PAGE_SIZE_2MiB) || !is_aligned_to(*phys_addr, PAGE_SIZE_2MiB)) */

				phys_addr_t new_pgtab_physaddr;
				__arch_x86_page_table_t* new_pgtable;

				status = allocate_page_table(page_table_allocator, &new_pgtab_physaddr, (void**) &new_pgtable);

				if ( unlikely ( status != SUCCESS || new_pgtable == NULL ) ) {
					debug_printf_trace("ERROR: Could not allocate new page table for mapping %p - Out of memory.",
											 *virt_addr, *virt_addr + *size);
					break;
				}

				if ( *pde & PG_F_V ) {

					/*
					 * Split the 2MiB page mapping into 4KiB page tables.
					 */

					phys_addr_t old_flags		= mm_pde_attributes(*pde) & ~PG_F_PSE;	/* Intel's TLB application note (317080) */
					phys_addr_t old_phys_addr	= mm_pde_phys_addr(*pde) & ~PG_F_ALL;	/* Intel's TLB application note (317080) */
					virt_addr_t old_virt_addr	= (virt_addr_t) __x86_mm_phys_to_virt_addr(old_phys_addr);
					size_t entry_size				= Size_2MiB;

					status = map_ptes(new_pgtable, &old_virt_addr, &old_phys_addr, &entry_size, old_flags, page_table_allocator,
											abort_if_overlap, rollback_on_error);

					if ( unlikely ( status != SUCCESS ) ) {
						debug_printf_trace("ERROR: Could not map PTEs virt [%lx..%lx] -> phys [%pa..%pa] - %s.",
												 old_virt_addr, old_virt_addr + entry_size - 1, old_phys_addr, old_phys_addr + entry_size - 1,
												 _error_description(status));
						break;
					}
				} /* (*pde & PG_F_V) */

				status = map_ptes(new_pgtable, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

				if ( unlikely ( status != SUCCESS ) ) {
					debug_printf_trace("ERROR: Could not map PTEs virt [%p..%p] -> phys [%pa..%pa] - %s.",
											 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, _error_description(status));
					break;
				}

				/* install the new page directory entry */
				*pde = (new_pgtab_physaddr & ~PG_F_ALL) | PG_F_V | PG_F_RW | (flags & PG_F_USR);
			}
		}
	} /* while */

	/* Rollback in case of an error. */
	if ( unlikely ( status != SUCCESS || (*size > 0 && pde_idx < NR_PDT_ENTRIES) ) ) {
		if ( rollback_on_error ) {
			debug_printf_trace("Rolling back changes made to the page directory table at %p...", pgd_table);
			while ( pde_idx > start_pde_idx ) pgd_table->pde[pde_idx--] = 0;
			pgd_table->pde[pde_idx] = 0;
		}
		assert ( status != SUCCESS );
		return status;
	}

	function_postcondition ( *size == 0 || pde_idx == NR_PDT_ENTRIES );

	return SUCCESS;
}

#ifdef __x86_64__

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : map_pdpes
 * Description   : Map Page Directory Pointer Entries (PDEs) for a given tuple (@virt_addr,@phys_addr) into the
 *                 page directory pointer table @pdp_table of address space @as.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @pdp_table - The page directory pointer table to add the mapping to.
 *                 @virt_addr - The virtual address of the requested mapping.
 *                 @phys_addr - The physical address to map @virt_addr address to.
 *                 @size      - The size of the mapping in bytes.
 *                 @flags     - The x86 page access permissions and attributes.
 *                 @allocator - The page table allocator that will be called in case that a new page directory
 *                              pointer table is required (e.g. when splitting a large page mapping into a page
 *                              directory pointer table.)
 *                 @abort_if_overlap - In case a mapping is either fully or partially overlap abort immediately
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was installed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned,
 *                  __sys_Status_ERROR_Out_Of_Memory if no available memory for creating a new page table in case neede.)
 *************************************************************************************************************************/

static status_t
map_pdpes (__arch_x86_pagedir_pointer_table_t *const pdp_table, unsigned long* virt_addr, phys_addr_t* phys_addr,
			  size_t* size, unsigned long flags, const mm_page_table_allocator_t* page_table_allocator,
			  bool abort_if_overlap, bool rollback_on_error)
{
	debug_printf_function_trace("pdp_table=%p,&virt_addr=%p,&phys_addr=%p,&size=%p,flags=0x%lx,allocator=%p,abort_if_overlap=%d,rollback_on_error=%d",
										 pdp_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

	function_precondition ( pdp_table != NULL );
	function_precondition ( size != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( page_table_allocator != NULL );

	unsigned long pdpe_idx = mm_va_pdpe_index_of(*virt_addr);
	const unsigned long start_pdpe_idx = pdpe_idx;

	debug_printf_trace("Mapping PDPEs: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
							 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

	status_t status = SUCCESS;

	while ( *size > 0 && pdpe_idx < NR_PDPT_ENTRIES ) {

		debugv_printf_trace("Mapping PDPE[%lu]: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
								  pdpe_idx, *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

		__arch_x86_pdpe_t *const pdpe = &pdp_table->pdpe[pdpe_idx++];

		if ( (*pdpe & PG_F_V) && !(*pdpe & PG_F_PSE) ) {	/* a page directory? */

			debug_printf_trace("Entry at PDPE[%lu] is a valid page directory table: 0x%lx.", pdpe_idx - 1, *pdpe);
			__arch_x86_page_directory_t *const pgd_table = __x86_mm_phys_to_virt_addr(mm_pdpe_phys_addr(*pdpe));

			if ( (flags & PG_F_USR) ) {
				*pdpe |= PG_F_USR;	/* allow for user page access within the page directory table */
				debug_printf_trace("The entry at PDPE[%lu] transformed the page directory from supervisor to user access mode.\n", pdpe_idx - 1);
			}

			status = map_pdes(pgd_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);
			if ( unlikely ( status != SUCCESS ) ) {
				debug_printf_trace("ERROR: Could not add PDPE table virt [%p..%p] -> phys [%pa..%pa] into the page directory pointer table (PDPT) %p - %s.",
										 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, pgd_table, _error_description(status));
				break;
			}

		} else {

			if ( (*size >= PAGE_SIZE_1GiB) && is_aligned_to(*phys_addr, PAGE_SIZE_1GiB) ) {
				if ( !(*pdpe & PG_F_V) ) {	/* !(*pdpe & PG_F_V) && (*size >= PAGE_SIZE_1GiB) && is_aligned_to(*phys_addr, PAGE_SIZE_1GiB) */
					/* install new PDPE for 1GiB mapping */
					debugv_printf_trace("Installing new PDPE (1GiB) virt mapping [%p..%p] -> phys [%pa..%pa] at PDPE[%lu].",
											  *virt_addr, *virt_addr + PAGE_SIZE_1GiB - 1, *phys_addr, *phys_addr + PAGE_SIZE_1GiB - 1, pdpe_idx - 1);
					*pdpe = (*phys_addr & ~PAGE_MASK_PDPE) | PG_F_PSE | flags;
					*phys_addr += PAGE_SIZE_1GiB;
					*virt_addr += PAGE_SIZE_1GiB;
					assert ( *size >= PAGE_SIZE_1GiB );
					*size -= PAGE_SIZE_1GiB;
				} else {	/* (*pdpe & PG_F_V) && (*size >= PAGE_SIZE_1GiB) && is_aligned_to(*phys_addr, PAGE_SIZE_1GiB) */
					/* use the existing mapping */
					debugv_printf_trace("Using existing PDPE (1GiB) virt mapping [%p..%p] at PDE[%lu]: 0x%lx.",
											  *virt_addr, *virt_addr + PAGE_SIZE_1GiB - 1, pdpe_idx - 1, *pdpe);
					*virt_addr += PAGE_SIZE_1GiB;
					assert ( *size >= PAGE_SIZE_1GiB );
					*size -= PAGE_SIZE_1GiB;
					continue;
				}

			} else { /* (!(*pdpe & PG_F_V) || (*pdpe & PG_F_PSE)) && (*size < PAGE_SIZE_1GiB) || !is_aligned_to(*phys_addr, PAGE_SIZE_1GiB) */

				phys_addr_t new_pgdtab_physaddr;
				__arch_x86_page_directory_t* new_pgdtable;

				status = allocate_page_table(page_table_allocator, &new_pgdtab_physaddr, (void**) &new_pgdtable);

				if ( unlikely ( status != SUCCESS || new_pgdtable == NULL)  ) {
					debug_printf_trace("ERROR: Could not allocate new page directory table (PDT) for mapping %p - %s.",
											 *virt_addr, *virt_addr + *size, _error_description(status));
					break;
				}

				if ( *pdpe & PG_F_V ) {

					/*
					 * Split the 1GiB page mapping into a 2MiB page directory.
					 */

					phys_addr_t old_flags		= mm_pdpe_attributes(*pdpe) & ~PG_F_PSE;	/* Intel's TLB application note (317080) */
					phys_addr_t old_phys_addr	= mm_pdpe_phys_addr(*pdpe) & ~PG_F_ALL;	/* Intel's TLB application note (317080) */
					virt_addr_t old_virt_addr	= (virt_addr_t) __x86_mm_phys_to_virt_addr(old_phys_addr);
					size_t entry_size				= Size_1GiB;

					status = map_pdes(new_pgdtable, &old_virt_addr, &old_phys_addr, &entry_size, old_flags, page_table_allocator,
											abort_if_overlap, rollback_on_error);

					if ( unlikely ( status != SUCCESS)  ) {
						debug_printf_trace("ERROR: Could not map PDEs virt [%lx..%lx] -> phys [%pa..%pa] - %s.",
												 old_virt_addr, old_virt_addr + entry_size - 1, old_phys_addr, old_phys_addr + entry_size - 1,
												 _error_description(status));
						break;
					}
				}	/* (*pdpe & PG_F_V) */

				status = map_pdes(new_pgdtable, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

				if ( unlikely ( status != SUCCESS ) ) {
					debug_printf_trace("ERROR: Could not map PDEs virt [%p..%p] -> phys [%pa..%pa] - %s.",
											 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, _error_description(status));
					break;
				}

				/* install the new page directory pointer entry */
				*pdpe = (new_pgdtab_physaddr & ~PG_F_ALL) | PG_F_V | PG_F_RW | (flags & PG_F_USR);
			}
		}
	} /* while */

	/* Rollback in case of an error. */
	if ( unlikely ( status != SUCCESS || (*size > 0 && pdpe_idx < NR_PDPT_ENTRIES) ) ) {
		if ( rollback_on_error ) {
			debug_printf_trace("Rolling back changes made to the page directory pointer table (PDPT) at %p...", pdp_table);
			while ( pdpe_idx > start_pdpe_idx ) pdp_table->pdpe[pdpe_idx--] = 0;
			pdp_table->pdpe[pdpe_idx] = 0;
		}
		assert ( status != SUCCESS );
		return status;
	}

	function_postcondition ( *size == 0 || pdpe_idx == NR_PDPT_ENTRIES );

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : map_pml4es
 * Description   : Map Page Map Level 4 Entries (PML4Es) for a given tuple (@virt_addr,@phys_addr) into the
 *                 page map level 4 table @pml4_table of address space @as.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @pml4_table - The page map level 4 table to add the mapping to.
 *                 @virt_addr  - The virtual address of the requested mapping.
 *                 @phys_addr  - The physical address to map @virt_addr address to.
 *                 @size       - The size of the mapping in bytes.
 *                 @flags      - The x86 page access permissions and attributes.
 *                 @allocator  - The page table allocator that will be called in case that a new page directory
 *                               pointer table is required (e.g. when splitting a large page mapping into a page
 *                               directory pointer table.)
 *                 @abort_if_overlap - In case a mapping is either fully or partially overlap abort immediately
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was installed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned,
 *                  __sys_Status_ERROR_Out_Of_Memory if no available memory for creating a new page table in case neede.)
 *************************************************************************************************************************/

static status_t
map_pml4es (__arch_x86_pml4_table_t *const pml4_table, unsigned long* virt_addr, phys_addr_t* phys_addr,
				size_t* size, unsigned long flags, const mm_page_table_allocator_t* page_table_allocator,
				bool abort_if_overlap, bool rollback_on_error)
{
	debug_printf_function_trace("pml4_table=%p,&virt_addr=%p,&phys_addr=%p,&size=%p,flags=0x%lx,allocator=%p,abort_if_overlap=%d,rollback_on_error=%d",
										 pml4_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

	function_precondition ( pml4_table != NULL );
	function_precondition ( size != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( page_table_allocator != NULL );

	flags &= ~PG_F_PSE;

	unsigned long pml4e_idx = mm_va_pml4e_index_of(*virt_addr);
	const unsigned long start_pml4e_idx = pml4e_idx;

	debug_printf_trace("Mapping PML4Es: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
							 *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

	status_t status = SUCCESS;

	while ( *size > 0 && pml4e_idx < NR_PML4T_ENTRIES ) {

		debugv_printf_trace("Mapping PML4E[%lu]: virt [%p..%p] -> phys [%pa..%pa] size is %'zu bytes with flags 0x%lx.",
								  pml4e_idx, *virt_addr, *virt_addr + *size - 1, *phys_addr, *phys_addr + *size - 1, *size, flags);

		__arch_x86_pml4e_t *const pml4e = &pml4_table->pml4e[pml4e_idx++];
		__arch_x86_pagedir_pointer_table_t* pdp_table = __x86_mm_phys_to_virt_addr(mm_pml4e_phys_addr(*pml4e));

		if ( !(*pml4e & PG_F_V) ) {

			phys_addr_t new_pdptab_physaddr;
			__arch_x86_page_table_t* new_pdptable;

			status = allocate_page_table(page_table_allocator, &new_pdptab_physaddr,  (void**) &new_pdptable);

			if ( unlikely ( status != SUCCESS || new_pdptable == NULL)  ) {
					debug_printf_trace("ERROR: Could not allocate new page directory pointer table (PDPT) for mapping %p - %s.",
											 *virt_addr, *virt_addr + *size, _error_description(status));
				break;
			}

			/* install the new page directory table entry */
			*pml4e = (new_pdptab_physaddr & ~PG_F_ALL) | PG_F_V | PG_F_RW | (flags & PG_F_USR);

			pdp_table = (__arch_x86_pagedir_pointer_table_t *) new_pdptable;

		} /* !(*pml4e & PG_F_V) */

		status = map_pdpes(pdp_table, virt_addr, phys_addr, size, flags, page_table_allocator, abort_if_overlap, rollback_on_error);

		if ( unlikely ( status != SUCCESS ) )
			break;

	} /* while */

	/* Rollback in case of an error. */
	if ( unlikely ( status != SUCCESS || (*size > 0 && pml4e_idx < NR_PML4T_ENTRIES) ) ) {
		if ( rollback_on_error ) {
			debug_printf_trace("Rolling back changes made to the page map level 4 table (PML4T) at %p...", pml4_table);
			while ( pml4e_idx > start_pml4e_idx ) pml4_table->pml4e[pml4e_idx--] = 0;
			pml4_table->pml4e[pml4e_idx] = 0;
		}
		assert ( status != SUCCESS );
		return status;
	}

	function_postcondition ( *size == 0 || pml4e_idx == NR_PML4T_ENTRIES );

	return SUCCESS;
}

#endif /* __x86_64__ */

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : unmap_ptes
 * Description   : Unmap Page Table Entries (PTEs) for a given virtual address @virt_addr and remove the mapping
 *                 from the page table @pg_table of address space @as.
 * -----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @pg_table    - The page table to remove the mapping from.
 *                 @virt_addr   - The virtual address to unmap.
 *                 @size        - The size of the mapping in bytes to unmap.
 *                 @deallocator - The page table deallocator that will be called in case the page table @pg_table
 *                                becomes completely empty after removing the requested mapping to release the
 *                                memory back to the system.
 * -----------------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was removed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned)
 *************************************************************************************************************************/

static status_t
unmap_ptes (__arch_x86_page_table_t* pg_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator)
{
	debug_printf_function_trace("pg_table=%p,&virt_addr=%p,&size=%p,allocator=%p", pg_table, virt_addr, size, allocator);

	function_precondition ( pg_table != NULL );
	function_precondition ( virt_addr != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	unsigned long pte_idx = mm_va_pte_index_of(*virt_addr);

	function_precondition ( pte_idx < NR_PAGE_TABLE_ENTRIES );

	debug_printf_trace("Unmapping PTEs: virt [%p..%p] size is %'zu bytes from page table %p.",
							 *virt_addr, *virt_addr + *size - 1, *size, pg_table);

	while ( *size > 0 && pte_idx < NR_PAGE_TABLE_ENTRIES ) {

		debugv_printf_trace("Removing PTE[%lu]: virt [%p..%p] size is %'zu bytes... ",
								  pte_idx, *virt_addr, *virt_addr + PAGE_SIZE - 1, PAGE_SIZE);

		pg_table->pte[pte_idx++] = 0;

		*virt_addr += PAGE_SIZE;
		*size -= min(*size, PAGE_SIZE);

	} /* while */

	return SUCCESS;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : unmap_pdes
 * Description   : Unmap Page Directory Entries (PDEs) for a given virtual address @virt_addr and remove the
 *                 mapping from the page directory table @pgd_table of address space @as.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @pgd_table   - The page directory table to remove the mapping from.
 *                 @virt_addr   - The virtual address to unmap.
 *                 @size        - The size of the mapping in bytes to unmap.
 *                 @deallocator - The page table deallocator that will be called in case the page directory table
 *                                @pgd_table becomes completely empty after removing the requested mapping to
 *                                release the memory back to the system.
 * -----------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was removed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned)
 ******************************************************************************************************************/

static status_t
unmap_pdes	(__arch_x86_page_directory_t* pgd_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator)
{
	debug_printf_function_trace("pgd_table=%p,&virt_addr=%p,&size=%p,allocator=%p", pgd_table, virt_addr, size, allocator);

	function_precondition ( pgd_table != NULL );
	function_precondition ( virt_addr != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	unsigned long pde_idx = mm_va_pde_index_of(*virt_addr);

	debug_printf_trace("Unmapping PDEs: virt [%p..%p] size is %'zu bytes from page directory table (PDT) at %p.",
							 *virt_addr, *virt_addr + *size - 1, *size, pgd_table);

	while ( *size > 0 && pde_idx < NR_PDT_ENTRIES ) {

		debugv_printf_trace("Removing PDE[%lu]: virt [%p..%p] size is %'zu bytes... ",
								  pde_idx, *virt_addr, *virt_addr + *size, *size);

		__arch_x86_pde_t *const pde = &pgd_table->pde[pde_idx++];

		if ( !(*pde & PG_F_V) ) {
			*virt_addr += PAGE_SIZE_2MiB;
			*size -= min(*size, PAGE_SIZE_2MiB);
			continue;
		}

		if ( !(*pde & PG_F_PSE) ) {	/* a page table? */
			__arch_x86_page_table_t *const pg_table = __x86_mm_phys_to_virt_addr(mm_pde_phys_addr(*pde));

			/* Unmap the entries in the page table pointed to by this page directory entry */
			status_t status = unmap_ptes(pg_table, virt_addr, size, allocator);

			if ( unlikely ( status != SUCCESS ) ) {
				debug_printf_trace("ERROR: Could not unmap PTEs virt [%p..%p] from page table %p - %s.",
										 *virt_addr, *virt_addr + *size - 1, pg_table, _error_description(status));
				return status;
			}

			/* check if the whole page table should be removed */
			if ( is_pagetable_cleared(pg_table) ) {
				free_page_table(allocator, pg_table);
				*pde = 0;
			}

		} else {

			if ( (*size >= PAGE_SIZE_2MiB) && is_aligned_to(*virt_addr, PAGE_SIZE_2MiB)
					&& is_aligned_to(*virt_addr + *size, PAGE_SIZE_2MiB) )
			{
				/* remove the whole page table */
				__arch_x86_page_table_t *const pg_table = __x86_mm_phys_to_virt_addr(mm_pde_phys_addr(*pde));
				free_page_table(allocator, pg_table);
				*pde = 0;
				*virt_addr += PAGE_SIZE_2MiB;
				assert ( *size >= PAGE_SIZE_2MiB );
				*size -= PAGE_SIZE_2MiB;
				continue;

			} else { /* (*size < PAGE_SIZE_2MiB) || !is_aligned_to(*phys_addr, PAGE_SIZE_2MiB) */

				__arch_x86_page_table_t *const pg_table = __x86_mm_phys_to_virt_addr(mm_pde_phys_addr(*pde));

				/* Unmap the entries in the page table pointed to by this page directory entry */
				status_t status = unmap_ptes(pg_table, virt_addr, size, allocator);

				if ( unlikely ( status != SUCCESS ) ) {
					debug_printf_trace("ERROR: Could not unmap PTEs virt [%p..%p] from page table %p - %s.",
											 *virt_addr, *virt_addr + *size - 1, pg_table, _error_description(status));
					return status;
				}
			}
		}
	} /* while */

	return SUCCESS;
}

#ifdef __x86_64__

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : unmap_pdpes
 * Description   : Unmap Page Directory Pointer Entries (PDPEs) for a given virtual address @virt_addr and remove
 *                 the mapping from the page directory pointer table @pdp_table of address space @as.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @pgd_table   - The page directory pointer table to remove the mapping from.
 *                 @virt_addr   - The virtual address to unmap.
 *                 @size        - The size of the mapping in bytes to unmap.
 *                 @deallocator - The page table deallocator that will be called in case the page directory pointer
 *                                table @pdp_table becomes completely empty after removing the requested mapping to
 *                                release the memory back to the system.
 * -----------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was removed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned)
 ******************************************************************************************************************/

static status_t
unmap_pdpes (__arch_x86_pagedir_pointer_table_t* pdp_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator)
{
	debug_printf_function_trace("pdp_table=%p,&virt_addr=%p,&size=%p,allocator=%p", pdp_table, virt_addr, size, allocator);

	function_precondition ( pdp_table != NULL );
	function_precondition ( virt_addr != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	unsigned long pdpe_idx = mm_va_pdpe_index_of(*virt_addr);

	debug_printf_trace("Unmapping PDPEs: virt [%p..%p] size is %'zu bytes from page directory pointer table (PDPT) at %p... ",
							 *virt_addr, *virt_addr + *size - 1, *size, pdp_table);

	while ( *size > 0 && pdpe_idx < NR_PDPT_ENTRIES ) {

		debugv_printf_trace("Removing PDPE[%lu]: virt [%p..%p] size is %'zu bytes from page directory pointer table (PDPT) at %p... ",
								  pdpe_idx, *virt_addr, *virt_addr + *size - 1, *size, pdp_table);

		__arch_x86_pdpe_t *const pdpe = &pdp_table->pdpe[pdpe_idx++];

		if ( !(*pdpe & PG_F_V) ) {
			*virt_addr += PAGE_SIZE_1GiB;
			*size -= min(*size, PAGE_SIZE_1GiB);
			continue;
		}

		if ( !(*pdpe & PG_F_PSE) ) {	/* a page directory? */
			__arch_x86_page_directory_t *const pgd_table = __x86_mm_phys_to_virt_addr(mm_pdpe_phys_addr(*pdpe));

			/* Unmap the entries in the page directory table pointed to by this page directory pointer entry */
			status_t status = unmap_pdes(pgd_table, virt_addr, size, allocator);

			if ( unlikely ( status != SUCCESS ) ) {
				debug_printf_trace("ERROR: Could not unmap PDEs virt [%p..%p] from page directory pointer table (PDPT) at %p - %s.",
										 *virt_addr, *virt_addr + *size - 1, *size, pgd_table, _error_description(status));
				return status;
			}

			/* check if the whole page directory table should be removed */
			if ( is_pagetable_cleared(pgd_table) ) {
				free_page_table(allocator, pgd_table);
				*pdpe = 0;
			}
		} else {
			if ( (*size >= PAGE_SIZE_1GiB) && is_aligned_to(*virt_addr, PAGE_SIZE_1GiB)
					&& is_aligned_to(*virt_addr + *size, PAGE_SIZE_1GiB) )
			{
				/* remove the whole page directory table */
				__arch_x86_page_directory_t *const pgd_table = __x86_mm_phys_to_virt_addr(mm_pdpe_phys_addr(*pdpe));
				free_page_table(allocator, pgd_table);
				*pdpe = 0;
				*virt_addr += PAGE_SIZE_1GiB;
				assert ( *size >= PAGE_SIZE_1GiB );
				*size -= PAGE_SIZE_1GiB;

			} else { /* (*size < PAGE_SIZE_1GiB) || !is_aligned_to(*phys_addr, PAGE_SIZE_1GiB) */

				__arch_x86_page_directory_t *const pgd_table = __x86_mm_phys_to_virt_addr(mm_pdpe_phys_addr(*pdpe));

				/* Unmap the entries in the page directory table pointed to by this page directory pointer entry */
				status_t status = unmap_pdes(pgd_table, virt_addr, size, allocator);

				if ( unlikely ( status != SUCCESS ) ) {
					debug_printf_trace("ERROR: Could not unmap PDEs virt [%p..%p] from page directory pointer table (PDPT) at %p - %s.",
											 *virt_addr, *virt_addr + *size - 1, pgd_table, _error_description(status));
					return status;
				}
			}
		}
	} /* while */

	return SUCCESS;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : unmap_pml4es
 * Description   : Unmap Page Map Level 4 Entries (PML4Es) for a given virtual address @virt_addr and remove
 *                 the mapping from the page map level 4 page table @pml4_table of address space @as.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @pgd_table   - The page map level 4 table to remove the mapping from.
 *                 @virt_addr   - The virtual address to unmap.
 *                 @size        - The size of the mapping in bytes to unmap.
 *                 @deallocator - The page table deallocator that will be called in case the page map level 4 table
 *                                @pml4_table becomes completely empty after removing the requested mapping to
 *                                release the memory back to the system.
 * -----------------------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS - if mapping was removed successfully or
 *                  __sys_Status_ERROR_Unaligned_Address if the addresses are not aligned)
 ******************************************************************************************************************/

static status_t
unmap_pml4es (__arch_x86_pml4_table_t* pml4_table, unsigned long* virt_addr, size_t* size, const mm_page_table_allocator_t* allocator)
{
	debug_printf_function_trace("pml4_table=%p,&virt_addr=%p,&size=%p,allocator=%p", pml4_table, virt_addr, size, allocator);

	function_precondition ( pml4_table != NULL );
	function_precondition ( virt_addr != NULL );
	function_precondition ( *size > 0 );
	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	unsigned long pml4e_idx = mm_va_pml4e_index_of(*virt_addr);

	debug_printf_trace("Unmapping PML4Es: virt [%p..%p] size is %'zu bytes from page map level 4 table (PML4T) at %p... ",
							 *virt_addr, *virt_addr + *size - 1, *size, pml4_table);

	while ( *size > 0 && pml4e_idx < NR_PML4T_ENTRIES ) {

		debugv_printf_trace("Removing PML4E[%lu]: virt [%p..%p] size is %'zu bytes from page map level 4 table (PML4T)... ",
								  pml4e_idx, *virt_addr, *virt_addr + *size - 1, *size, pml4_table);

		__arch_x86_pml4e_t *const pml4e = &pml4_table->pml4e[pml4e_idx++];

		if ( !(*pml4e & PG_F_V) ) {
			*virt_addr += PAGE_SIZE_512GiB;
			*size -= min(*size, PAGE_SIZE_512GiB);
			continue;
		}

		__arch_x86_pagedir_pointer_table_t *const pdp_table = __x86_mm_phys_to_virt_addr(mm_pml4e_phys_addr(*pml4e));

		status_t status = unmap_pdpes(pdp_table, virt_addr, size, allocator);

		if ( unlikely ( status != SUCCESS ) ) {
			debug_printf_trace("ERROR: Could not unmap PDPEs virt [%p..%p] from page map level 4 table (PML4T) at %p - %s.",
									 *virt_addr, *virt_addr + *size - 1, pdp_table, _error_description(status));
			return status;
		}

		/* check if the whole page directory pointer table should be removed */
		if ( is_pagetable_cleared(pdp_table) ) {
			free_page_table(allocator, pdp_table);
			*pml4e = 0;
		}
	}

	return SUCCESS;
}

#endif /* __x86_64__ */

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_page_table
 * Description   : Allocate a new page table for @addr_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @allocator  - The memory allocator to carry out the actual allocation.
 *                 @addr_space - The address space from which to reserve a new page table.
 *                 @phys_addr  - The physical address of the newly allocate page table.
 *                 @virt_addr  - The virtual address of the newly allocated page table.
 * -----------------------------------------------------------------------------------------------------
 * Return        : The newly allocate page table or NULL in case of out of memory.
 *******************************************************************************************************/

static inline status_t
allocate_page_table (const mm_page_table_allocator_t *const allocator, phys_addr_t* phys_addr, void** virt_addr)
{
	debug_printf_function_trace("allocator=%p,&phys_addr=%p,&virt_addr=%p", allocator, phys_addr, virt_addr);

	function_precondition ( allocator != NULL );
	function_precondition ( !(phys_addr == NULL && virt_addr == NULL) );
	function_precondition ( allocator->allocate != NULL );

	return allocator->allocate(allocator, 1, phys_addr, virt_addr);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : free_page_table
 * Description   : Release a page table back to the system memory or @addr_space's reserve.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @allocator  - The memory allocator to carry out the actual deallocation.
 *                 @addr_space - The address space to which the page table @pgtbl belongs.
 *                 @pgtbl      - The virtual address of the page table to free.
 *******************************************************************************************************/

static inline void
free_page_table (const mm_page_table_allocator_t *const allocator, void* pgtbl)
{
	debug_printf_function_trace("allocator=%p,pgtbl=%p", allocator, pgtbl);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	if ( pgtbl == NULL )
		return;

	memset(pgtbl, 0, PAGE_SIZE);
	allocator->free(allocator, pgtbl);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : is_pagetable_cleared
 * Description   : Check whether the given page table @pgtbl is empty (not valid entries).
 *******************************************************************************************************/

static inline bool
is_pagetable_cleared (const void* pgtbl)
{
	debug_printf_function_trace("pgtbl=%p", pgtbl);

	function_precondition ( pgtbl != NULL );

	const unsigned long* pgtble = pgtbl;

	for ( int len = PAGE_SIZE / sizeof(*pgtble); len > 0; --len, ++pgtble )
		if ( *pgtble != 0 )
			return false;

	return true;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
