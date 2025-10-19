
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_address_mapping.h                                          **
 **  Description: Service functions for mapping virtual and physical addresses via the MMU.       **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_ADDRESS_MAPPING_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_ADDRESS_MAPPING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <memory-management/mm_types.h>
#include <memory-management/mm_physical_page_descriptor.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <architecture/memory-management/mm_translation.h>
#include <architecture/memory-management/mm_page_table.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef enum __status_mm_Address_Mapping_code {
	__mm_status_code_ERROR_Address_Mapping_Overlap			= 1,		/* Page mapping already exist in the page table */
	__mm_status_code_ERROR_Address_Mapping_U_S_Overlap,				/* Pages with different U/S (User/Supervisor) access cannot overlap */
} __status_mm_Address_Mapping_code_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_virtual_address
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the virtual address @virt_addr.
 ************************************************************************************************/

extern status_t mm_map_virtual_address
	(address_space_t* addrspace, const void* virtaddr, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** out_adjusted_virtaddr);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_virtual_address_overlap
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the virtual address @virt_addr.
 * Notes         : This is exactly the same as mm_map_virtual_address() but rather allows for
 *                 page overlap meaning that addresses falling on the same page will not trigger
 *                 an_error, rather expand the existing address mapping PAGE_SIZE-wise.
 ************************************************************************************************/

extern status_t mm_map_virtual_address_overlap
	(address_space_t* addrspace, const void* virtaddr, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** out_adjusted_virtaddr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_unmap_virtual_address
 * Description   : Remove a given virtual address range [@virtaddr,@virtaddr+size) from the page tables
 *                 belonging to the address space @addrspace.
 *******************************************************************************************************/

extern status_t mm_unmap_virtual_address (address_space_t* addrspace, const void* virtaddr, size_t size);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __mm_map_clone_virtual_address_mapping
 * Description   : Clone a virtual address mapping from a given address space @src_addrspace by mapping the
 *                 virtual address @dst_virtaddr in the address space @dst_addrspace to the physical address
 *                 that is associated with the virtual address @src_virtaddr in @src_addrspace with
 *                 specific @permissions and @attributes.
 ************************************************************************************************************/

extern status_t __mm_map_clone_virtual_address_mapping
	(const address_space_t* src_addrspace, const void* src_virtaddr, size_t size, const void* dst_virtaddr,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, address_space_t* dst_addrspace,
	 void** out_adjusted_virtaddr);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_map_clone_virtual_address_mapping
 * Description   : Clone a virtual address mapping from a given address space @src_addrspace by mapping the
 *                 virtual address @dst_virtaddr in the address space @dst_addrspace to the physical address
 *                 that is associated with the virtual address @src_virtaddr in @src_addrspace with the same
 *                 permissions and attributes as the mapping in the original mapping.
 ***********************************************************************************************************/

extern status_t mm_map_clone_virtual_address_mapping
	(const address_space_t* src_addrspace, const void* src_virtaddr, size_t size, const void* dst_virtaddr,
	 address_space_t* dst_addrspace, void** out_adjusted_virtaddr);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physical_address
 * Description   : Add a given physical page address range [@phys_addr,@phys_addr+size) to the
 *                 page tables of address space @addrspace.
 ************************************************************************************************/

extern status_t mm_map_physical_address
	(address_space_t* addrspace, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** out_virtaddr);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_unmap_physical_address
 * Description   : Remove a given physical page address range [@physaddr,@physaddr+size) from the
 *                 page tables belonging to the address space @addrspace.
 ************************************************************************************************/

extern status_t mm_unmap_physical_address (address_space_t* addrspace, phys_addr_t physaddr, size_t size);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_map_virtual_address_into_page_table
 * Description   : This is the same as `mm_map_virtual_address' but installs the mapping into the page
 *                 table @page_table instead of into an address space.
 *******************************************************************************************************/

extern status_t mm_map_virtual_address_into_page_table
	(mm_page_table_t* page_table, const void* virtaddr, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** out_adjusted_virtaddr);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_virtual_address_into_page_table_overlap
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the virtual address @virt_addr.
 * Notes         : This is exactly the same as mm_map_virtual_address() but rather allows for
 *                 page overlap meaning that addresses falling on the same page will not trigger
 *                 an_error, rather expand the existing address mapping PAGE_SIZE-wise.
 ************************************************************************************************/

extern status_t mm_map_virtual_address_into_page_table_overlap
	(mm_page_table_t* page_table, const void* virtaddr, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** out_adjusted_virtaddr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_unmap_virtual_address_from_page_table
 * Description   : This is the same as `mm_unmap_virtual_address' but removes the mapping from the page
 *                 table @page_table instead of from an address space.
 *******************************************************************************************************/

extern status_t mm_unmap_virtual_address_from_page_table (mm_page_table_t* page_table, const void* virtaddr, size_t size);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_map_physical_address_into_page_table
 * Description   : This is the same as `mm_map_physical_address' but installs the mapping into the page
 *                 table @page_table instead of into an address space.
 *******************************************************************************************************/

static inline status_t mm_map_physical_address_into_page_table
	(mm_page_table_t* page_table, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** virtaddr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_unmap_physical_address_from_page_table
 * Description   : This is the same as `mm_unmap_physical_address' but removes the mapping from the page
 *                 table @page_table instead of from an address space.
 *******************************************************************************************************/

static inline status_t mm_unmap_physical_address_from_page_table (mm_page_table_t* page_table, phys_addr_t physaddr, size_t size);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physpage
 * Description   : Map a given physical page into the virtual address space of @addrspace.
 ************************************************************************************************/

static inline status_t mm_map_physpage (address_space_t* addrspace, mm_physpage_t* physpage);
static inline status_t mm_map_physpage_at (address_space_t* addrspace, const void* virtaddr, mm_physpage_t* physpage);
static inline status_t mm_unmap_physpage (address_space_t* addrspace, mm_physpage_t* physpage);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physpageset
 * Description   : Map a given physical pageset into the virtual address space of @addrspace.
 ************************************************************************************************/

static inline status_t mm_map_physpageset (address_space_t* addrspace, mm_physpage_pageset_t* physpageset);
static inline status_t mm_map_physpageset_at (address_space_t* addrspace, const void* virtaddr, mm_physpage_pageset_t* physpageset);
static inline status_t mm_unmap_physpageset (address_space_t* addrspace, mm_physpage_pageset_t* physpageset);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physpage_into_table
 * Description   : Map a given physical page into the page table of @page_table.
 ************************************************************************************************/

static inline status_t mm_map_physpage_into_page_table (mm_page_table_t* page_table, mm_physpage_t* physpage);
static inline status_t mm_map_physpage_into_page_table_at (mm_page_table_t* page_table, const void* virtaddr, mm_physpage_t* physpage);
static inline status_t mm_unmap_physpage_from_page_table (mm_page_table_t* page_table, mm_physpage_t* physpage);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physpageset_into_page_table
 * Description   : Map a given physical pageset into the page table of @page_table.
 ************************************************************************************************/

static inline status_t mm_map_physpageset_into_page_table (mm_page_table_t* page_table, mm_physpage_pageset_t* physpageset);
static inline status_t mm_map_physpageset_into_page_table_at (mm_page_table_t* page_table, const void* virtaddr, mm_physpage_pageset_t* physpageset);
static inline status_t mm_unmap_physpageset_from_page_table (mm_page_table_t* page_table, mm_physpage_pageset_t* physpageset);

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physical_address_overlap
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the physical address @virt_addr.
 * Notes         : This is exactly the same as mm_map_physical_address() but rather allows for
 *                 page overlap meaning that addresses falling on the same page will not trigger
 *                 an_error, rather expand the existing address mapping PAGE_SIZE-wise.
 ************************************************************************************************/

extern status_t mm_map_physical_address_overlap
	(address_space_t* addrspace, phys_addr_t physaddr, size_t size,
	 mm_page_permissions_t permissions, mm_page_attributes_t attributes, void** out_adjusted_virtaddr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_unmap_virtual_address
 * Description   : Remove a given virtual address range [@virtaddr,@virtaddr+size) from the page tables
 *                 belonging to the address space @addrspace.
 *******************************************************************************************************/

extern status_t mm_unmap_virtual_address (address_space_t* addrspace, const void* virtaddr, size_t size);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_get_page_permissions
 * Description   : Return the page permissions associated with the virtual address @virt_addr in the
 *                 address space @addr_space.
 *******************************************************************************************************/

extern mm_page_permissions_t mm_get_page_permissions (const void* virt_addr, const address_space_t* addr_space);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_get_page_attributes
 * Description   : Return the page attributes associated with the virtual address @virt_addr in the
 *                 address space @addr_space.
 *******************************************************************************************************/

extern mm_page_attributes_t mm_get_page_attributes (const void* virt_addr, const address_space_t* addr_space);

#endif /* !__ASSEMBLY__ */

/* mm_phys_to_virt_addr */
#ifdef __arch_mm_phys_to_virt_addr
#	define mm_phys_to_virt_addr(phys_addr)	((void*)__arch_mm_phys_to_virt_addr(phys_addr))
#else
#	define mm_phys_to_virt_addr(phys_addr)	((void*)(phys_addr))
#endif

/* mm_virt_to_phys_addr */
#ifdef __arch_mm_virt_to_phys_addr
#	define mm_virt_to_phys_addr(virt_addr)	__arch_mm_virt_to_phys_addr(virt_addr)
#else
#	define mm_virt_to_phys_addr(phys_addr)	((phys_addr_t)((void*)(phys_addr)))
#endif

#ifndef __ASSEMBLY__
static inline void* mm_physical_to_virtual_address (phys_addr_t phys_addr, const address_space_t* addr_space);
static inline phys_addr_t mm_virtual_to_physical_address (const void* virt_addr, const address_space_t* addr_space);
#endif /* !__ASSEMBLY__ */

/* mm_phys_to_kernel_virtpages_addrspace */
#ifdef __arch_mm_phys_to_kernel_virtpages_addrspace
#	define mm_phys_to_kernel_virtpages_addrspace(phys_addr)	((void*)__arch_mm_phys_to_kernel_virtpages_addrspace(phys_addr))
#else
#	define mm_phys_to_kernel_virtpages_addrspace(phys_addr)	((void*)(phys_addr))
#endif

/* mm_phys_to_kernel_virtmempool_addrspace */
#ifdef __arch_mm_phys_to_kernel_virtmempools_addrspace
#	define mm_phys_to_kernel_virtmempools_addrspace(phys_addr)	((void*)__arch_mm_phys_to_kernel_virtmempools_addrspace(phys_addr))
#else
#	define mm_phys_to_kernel_virtmempools_addrspace(phys_addr)	((void*)(phys_addr))
#endif

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void*
mm_physical_to_virtual_address (phys_addr_t phys_addr, const address_space_t *const addr_space)
{
//	return __arch_mm_physical_to_virtual_address(phys_addr, addr_space);
	return mm_phys_to_virt_addr(phys_addr);
}

static inline phys_addr_t
mm_virtual_to_physical_address (const void* virt_addr, const address_space_t *const addr_space)
{
	return __arch_mm_virtual_to_physical_address((virt_addr_t)virt_addr, addr_space);
}

static inline status_t
mm_map_physical_address_into_page_table (mm_page_table_t* page_table, const phys_addr_t physaddr, const size_t size,
													  const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** virtaddr)
{
	debug_printf_function_trace("page_table=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,&virtaddr=%p",
		page_table, physaddr, size, permissions, attributes, virtaddr);

	function_precondition ( page_table != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Mapping (physaddr=%pa,size=%zu,page_table=%p,permissions=0x%lx,attributes=0x%lx)... ",
		physaddr, size, page_table, permissions, attributes);

	status_t status = __arch_mm_map_physical_address_into_page_table(page_table, physaddr, size, permissions, attributes, virtaddr);

	debug_printf_trace("The address region (virtaddr=%p,size=%zu) was mapped into (physaddr=%pa,page_table=%p,permissions=0x%lx,attributes=0x%lx)",
		(virtaddr != NULL) ? *virtaddr : mm_phys_to_virt_addr(physaddr), size, physaddr, page_table, permissions, attributes);

	return status;
}

static inline status_t
mm_unmap_physical_address_from_page_table (mm_page_table_t* page_table, phys_addr_t physaddr, size_t size)
{
	debug_printf_function_trace("page_table=%p,physaddr=%pa,size=%zu", page_table, physaddr, size);

	function_precondition ( page_table != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Unmapping (physaddr=%p,size=%zu) from (page_table=%p)... ", physaddr, size, page_table);

	status_t status = __arch_mm_unmap_physical_address_from_page_table(page_table, physaddr, size);

	debug_printf_trace("Unmapped (physaddr=%pa,size=%zu) from (page_table=%p)", physaddr, size, page_table);

	return status;
}

static inline status_t
mm_map_physpage (address_space_t* addrspace, mm_physpage_t* physpage)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( physpage != NULL );
	return mm_map_physical_address(addrspace, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
											 __mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
											 __mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);
}

static inline status_t
mm_map_physpage_at (address_space_t* addrspace, const void* virtaddr, mm_physpage_t* physpage)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( physpage != NULL );
	return mm_map_virtual_address(addrspace, virtaddr, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
											__mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
											__mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);
}

static inline status_t
mm_unmap_physpage (address_space_t* addrspace, mm_physpage_t* physpage)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( physpage != NULL );
	return mm_unmap_physical_address(addrspace, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage));
}

static inline status_t
mm_map_physpageset (address_space_t* addrspace, mm_physpage_pageset_t* physpageset)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( physpageset != NULL );

	mm_physpage_t* physpage;
	status_t status = SUCCESS;

	for_each_physpage_in_pageset(physpage, physpageset) {

		status = mm_map_physical_address(addrspace, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
													__mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
													__mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);

		if ( unlikely ( status != SUCCESS && _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) )
			break;
	}

	if ( unlikely ( status != SUCCESS && _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) ) {
		mm_unmap_physpageset(addrspace, physpageset);
		return status;
	}

	return SUCCESS;
}

static inline status_t
mm_map_physpageset_at (address_space_t* addrspace, const void* virtaddr, mm_physpage_pageset_t* physpageset)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( physpageset != NULL );

	mm_physpage_t* physpage;
	status_t status = SUCCESS;

	for_each_physpage_in_pageset(physpage, physpageset) {

		status = mm_map_virtual_address(addrspace, virtaddr, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
												  __mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
												  __mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);

		if ( unlikely ( status != SUCCESS && _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) )
			break;

		virtaddr = (void *) ((unsigned long ) virtaddr + mm_physpageblock_size(physpage));
	}

	if ( unlikely ( status != SUCCESS && _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) ) {
		mm_unmap_physpageset(addrspace, physpageset);
		return status;
	}

	return SUCCESS;
}

static inline status_t
mm_unmap_physpageset (address_space_t* addrspace, mm_physpage_pageset_t* physpageset)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( physpageset != NULL );

	mm_physpage_t* physpage, *physpage_sav;
	status_t status = SUCCESS;

	for_each_physpage_in_pageset_backward_mutable(physpage, physpage_sav, physpageset) {

		status = mm_unmap_physical_address(addrspace, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage));

		if ( unlikely ( status != SUCCESS ) )
			break;
	}

	return status;
}

static inline status_t
mm_map_physpage_into_page_table (mm_page_table_t* page_table, mm_physpage_t* physpage)
{
	return mm_map_physical_address_into_page_table(page_table, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
																  __mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
																  __mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);
}

static inline status_t
mm_map_physpage_into_page_table_at (mm_page_table_t* page_table, const void* virtaddr, mm_physpage_t* physpage)
{
	return mm_map_virtual_address_into_page_table(page_table, virtaddr, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
																 __mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
																 __mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);
}

static inline status_t
mm_unmap_physpage_from_page_table (mm_page_table_t* page_table, mm_physpage_t* physpage)
{
	return mm_unmap_physical_address_from_page_table(page_table, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage));
}

static inline status_t
mm_unmap_virtual_page (address_space_t* addrspace, mm_physpage_t* physpage)
{
	return mm_unmap_virtual_address(addrspace, mm_physpage_virtual_address(physpage), mm_physpageblock_size(physpage));
}

static inline status_t
mm_map_physpageset_into_page_table (mm_page_table_t* page_table, mm_physpage_pageset_t* physpageset)
{
	function_precondition ( page_table != NULL );
	function_precondition ( physpageset != NULL );

	mm_physpage_t* physpage;
	status_t status = SUCCESS;

	for_each_physpage_in_pageset(physpage, physpageset) {

		status = mm_map_physical_address_into_page_table(page_table, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
																		 __mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
																		 __mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);

		if ( unlikely ( status != SUCCESS ) )
			break;
	}

	if ( unlikely ( status != SUCCESS ) )
		mm_unmap_physpageset_from_page_table(page_table, physpageset);

	return status;
}

static inline status_t
mm_map_physpageset_into_page_table_at (mm_page_table_t* page_table, const void* virtaddr, mm_physpage_pageset_t* physpageset)
{
	function_precondition ( page_table != NULL );
	function_precondition ( physpageset != NULL );

	mm_physpage_t* physpage;
	status_t status = SUCCESS;

	for_each_physpage_in_pageset(physpage, physpageset) {

		status = mm_map_virtual_address_into_page_table(page_table, virtaddr, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage),
																		__mm_to_page_permissions(__mm_physpage_permissions(mm_physpage_permissions(physpage))),
																		__mm_to_page_attributes(__mm_physpage_attributes(mm_physpage_attributes(physpage))), NULL);

		if ( unlikely ( status != SUCCESS ) )
			break;

		virtaddr = (void *) ((unsigned long ) virtaddr + mm_physpageblock_size(physpage));
	}

	if ( unlikely ( status != SUCCESS ) )
		mm_unmap_physpageset_from_page_table(page_table, physpageset);

	return status;
}

static inline status_t
mm_unmap_physpageset_from_page_table (mm_page_table_t* page_table, mm_physpage_pageset_t* physpageset)
{
	function_precondition ( page_table != NULL );
	function_precondition ( physpageset != NULL );

	mm_physpage_t* physpage, *physpage_sav;
	status_t status = SUCCESS;

	for_each_physpage_in_pageset_backward_mutable(physpage, physpage_sav, physpageset) {

		status = mm_unmap_physical_address_from_page_table(page_table, mm_physpage_physical_address(physpage), mm_physpageblock_size(physpage));

		if ( unlikely ( status != SUCCESS ) )
			break;
	}

	return status;
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_ADDRESS_MAPPING_H__ */
