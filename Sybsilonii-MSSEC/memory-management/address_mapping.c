
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/address_mapping.c                                             **
 **  Description: Service functions for mapping virtual and physical addresses via the MMU.       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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
#include <memory-management/mm_types.h>
#include <memory-management/mm_address_mapping.h>
#include <memory-management/address_space.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_virtual_address
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the virtual address @virt_addr.
 ************************************************************************************************/

extern status_t
mm_map_virtual_address (address_space_t* addrspace, const void* virtaddr, phys_addr_t physaddr, const size_t size,
								const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("addrspace=%p,virtaddr=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,&out_adjusted_virtaddr=%p",
		addrspace, virtaddr, physaddr, size, permissions, attributes, out_adjusted_virtaddr);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Mapping virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p) into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx)... ",
							 virtaddr, size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr),
							 permissions, attributes);

	status_t status = __arch_mm_map_virtual_address(addrspace, virtaddr, physaddr, size, permissions, attributes, out_adjusted_virtaddr);

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p) was mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx)",
								 virtaddr, size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr),
								 permissions, attributes);
	else
		debug_printf_trace("ERROR: The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p) could not be mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) - %s",
								 virtaddr, size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr),
								 permissions, attributes, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_virtual_address_overlap
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the virtual address @virt_addr.
 ************************************************************************************************/

extern status_t
mm_map_virtual_address_overlap (address_space_t* addrspace, const void* _virtaddr, phys_addr_t physaddr, const size_t _size,
										  const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("addrspace=%p,virtaddr=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,&out_adjusted_virtaddr=%p",
		addrspace, _virtaddr, physaddr, _size, permissions, attributes, out_adjusted_virtaddr);

	function_precondition ( addrspace != NULL );
	function_precondition ( _size > 0 );

	debug_printf_trace("Mapping virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p) into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx)... ",
							 _virtaddr, _size, mm_vpn_of_virtaddr(_virtaddr), mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr),
							 permissions, attributes);

	status_t status;
	unsigned long virtaddr = (unsigned long) _virtaddr;
	size_t size = _size;

	while ( size > 0 ) {

		status = __arch_mm_map_virtual_address(addrspace, (void*)virtaddr, physaddr, size, permissions, attributes, out_adjusted_virtaddr);

		if ( likely ( status == SUCCESS || _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) )
			break;

		status = SUCCESS;

		unsigned long offset = virtaddr & PAGE_MASK;
		virtaddr &= ~PAGE_MASK;

		if ( offset + size <= PAGE_SIZE )
			break;

		virtaddr += PAGE_SIZE;
		physaddr += PAGE_SIZE;
		size		-= PAGE_SIZE - offset;	/* (size > PAGE_SIZE - offset) */

	}

	debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p) was mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx)",
							 _virtaddr, _size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr),
							 permissions, attributes);

	return status;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_unmap_virtual_address
 * Description   : Remove a given virtual address range [@virtaddr,@virtaddr+size) from the page tables
 *                 belonging to the address space @addrspace.
 *******************************************************************************************************/

extern status_t
mm_unmap_virtual_address (address_space_t* addrspace, const void* virtaddr, const size_t size)
{
	debug_printf_function_trace("addrspace=%p,virtaddr=%p,size=%zu", addrspace, virtaddr, size);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Unmapping (virtaddr=%p,size=%zu,vpn=%lu) from address space ‘%s’ (%p)... ",
		virtaddr, size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace);

	status_t status = __arch_mm_unmap_virtual_address(addrspace, virtaddr, size);

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) was unmapped from address space ‘%s’ (%p)",
			virtaddr, size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace);
	else
		debug_printf_trace("ERROR: The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) could not be unmapped from address space ‘%s’ (%p) - %s",
			virtaddr, size, mm_vpn_of_virtaddr(virtaddr), mm_addrspace_name(addrspace), addrspace, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __mm_map_clone_virtual_address_mapping
 * Description   : Clone a virtual address mapping from a given address space @src_addrspace by mapping
 *                 the given virtual address @virtaddr to its correspnding physical address in that address
 *                 space with specific @permissions and @attributes in @dst_addrspace address space.
 ***********************************************************************************************************/

extern status_t
__mm_map_clone_virtual_address_mapping (const address_space_t* src_addrspace, const void* src_virtaddr, size_t size, const void* dst_virtaddr,
													 mm_page_permissions_t permissions, mm_page_attributes_t attributes, address_space_t* dst_addrspace,
													 void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("src_addrspace=%p,src_virtaddr=%p,size=%zu,dst_virtaddr=%p,permissions=0x%lx,attributes=0x%lx,dst_addrspace=%p,&out_adjusted_virtaddr=%p",
		src_addrspace, src_virtaddr, size, dst_virtaddr, permissions, attributes, dst_addrspace, out_adjusted_virtaddr);

	function_precondition ( src_addrspace != NULL );
	function_precondition ( dst_addrspace != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Cloning the virtual address mapping mapping range (src_virtaddr=%p,size=%zu,src_vpn=%lu) of address space ‘%s’ %p into address space ‘%s’ %p (dst_virtaddr=%p,dst_vpn=%lu,permissions=0x%lx,attributes=0x%lx)... ",
							 src_virtaddr, size, mm_vpn_of_virtaddr(src_virtaddr), mm_addrspace_name(src_addrspace), dst_addrspace,
							 mm_addrspace_name(dst_addrspace), dst_addrspace, dst_virtaddr, mm_vpn_of_virtaddr(dst_virtaddr), permissions, attributes);

	const phys_addr_t physaddr = mm_virtual_to_physical_address(src_virtaddr, src_addrspace);

	return mm_map_virtual_address (dst_addrspace, dst_virtaddr, physaddr, size,
											 permissions, attributes, out_adjusted_virtaddr);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_map_clone_virtual_address_mapping
 * Description   : Clone a virtual address mapping from a given address space @src_addrspace by mapping the
 *                 virtual address @dst_virtaddr in the address space @dst_addrspace to the physical address
 *                 that is associated with the virtual address @src_virtaddr in @src_addrspace with the same
 *                 permissions and attributes as the mapping in the original mapping.
 ***********************************************************************************************************/

extern status_t
mm_map_clone_virtual_address_mapping (const address_space_t* src_addrspace, const void* src_virtaddr, size_t size, const void* dst_virtaddr,
												  address_space_t* dst_addrspace, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("src_addrspace=%p,src_virtaddr=%p,size=%zu,dst_virtaddr=%p,dst_addrspace=%p,&out_adjusted_virtaddr=%p",
		src_addrspace, src_virtaddr, size, dst_virtaddr, dst_addrspace, out_adjusted_virtaddr);

	function_precondition ( src_addrspace != NULL );
	function_precondition ( dst_addrspace != NULL );
	function_precondition ( size > 0 );

	mm_page_permissions_t permissions = __mm_PAGE_PERMISSIONS_INIT;
	mm_page_attributes_t attributes = __mm_PAGE_ATTRIBUTES_INIT;

	status_t status = __arch_get_virtual_address_permissions_attributes(src_addrspace, (unsigned long) src_virtaddr, &permissions, &attributes);

	if ( status != SUCCESS )
		return status;

	return __mm_map_clone_virtual_address_mapping(src_addrspace, src_virtaddr, size, dst_virtaddr,
																 permissions, attributes, dst_addrspace, out_adjusted_virtaddr);
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physical_address
 * Description   : Add a given physical page address range [@phys_addr,@phys_addr+size) to the
 *                 page tables of address space @addrspace.
 ************************************************************************************************/

extern status_t
mm_map_physical_address (address_space_t* addrspace, const phys_addr_t physaddr, const size_t size,
								 const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_virtaddr)
{
	debug_printf_function_trace("addrspace=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,&out_virtaddr=%p",
		addrspace, physaddr, size, permissions, attributes, out_virtaddr);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Mapping physical address range (physaddr=%pa,size=%zu,ppn=%lu,permissions=0x%lx,attributes=0x%lx) into address space ‘%s’ (%p)... ",
		physaddr, size, mm_ppn_of_physaddr(physaddr), permissions, attributes, mm_addrspace_name(addrspace), addrspace);

	status_t status = __arch_mm_map_physical_address(addrspace, physaddr, size, permissions, attributes, out_virtaddr);

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) was mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) of address space ‘%s’ (%p)",
			(out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr), size, mm_vpn_of_virtaddr((out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr)),
			physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, mm_addrspace_name(addrspace), addrspace);
	else
		debug_printf_trace("ERROR: The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p), could not be mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) - %s",
			(out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr), size, mm_vpn_of_virtaddr((out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr)),
			mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_map_physical_address_overlap
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addrspace at the physical address @virt_addr.
 ************************************************************************************************/

extern status_t
mm_map_physical_address_overlap (address_space_t* addrspace, const phys_addr_t _physaddr, const size_t _size,
										  const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_virtaddr)
{
	debug_printf_function_trace("addrspace=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,&out_virtaddr=%p",
		addrspace, _physaddr, _size, permissions, attributes, out_virtaddr);

	function_precondition ( addrspace != NULL );
	function_precondition ( _size > 0 );

	debug_printf_trace("Mapping physical address range (physaddr=%pa,size=%zu,ppn=%lu,permissions=0x%lx,attributes=0x%lx) into address space ‘%s’ (%p)... ",
		_physaddr, _size, mm_ppn_of_physaddr(_physaddr), permissions, attributes, mm_addrspace_name(addrspace), addrspace);

	status_t status;
	phys_addr_t physaddr = _physaddr;
	size_t size = _size;

	while ( size > 0 ) {

		status = __arch_mm_map_physical_address(addrspace, physaddr, size, permissions, attributes, out_virtaddr);

		if ( likely ( status == SUCCESS || _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) )
			break;

		status = SUCCESS;

		unsigned long offset = physaddr & PAGE_MASK;
		physaddr &= ~PAGE_MASK;

		if ( offset + size <= PAGE_SIZE )
			break;

		physaddr += PAGE_SIZE;
		size		-= PAGE_SIZE - offset;	/* (size > PAGE_SIZE - offset) */
	}

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) was mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) of address space ‘%s’ (%p)",
			(out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr), size, mm_vpn_of_virtaddr((out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr)),
			physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, mm_addrspace_name(addrspace), addrspace);
	else
		debug_printf_trace("ERROR: The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) of address space ‘%s’ (%p), could not be mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) - %s",
			(out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr), size, mm_vpn_of_virtaddr((out_virtaddr != NULL) ? *out_virtaddr : mm_phys_to_virt_addr(physaddr)),
			mm_addrspace_name(addrspace), addrspace, physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_unmap_physical_address
 * Description   : Remove a given physical page address range [@physaddr,@physaddr+size) from the
 *                 page tables belonging to the address space @addrspace.
 ************************************************************************************************/

extern status_t
mm_unmap_physical_address (address_space_t* addrspace, const phys_addr_t physaddr, const size_t size)
{
	debug_printf_function_trace("addrspace=%p,physaddr=%pa,size=%zu", addrspace, physaddr, size);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Unmapping physical address range (physaddr=%pa,size=%zu,ppn=%lu) from address space ‘%s’ (%p)... ",
		physaddr, size, mm_ppn_of_physaddr(physaddr), mm_addrspace_name(addrspace), addrspace);

	status_t status = __arch_mm_unmap_physical_address(addrspace, physaddr, size);

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The physical address range (physaddr=%pa,size=%zu,ppn=%lu) was unmapped from address space ‘%s’ (%p)",
			physaddr, size, mm_ppn_of_physaddr(physaddr), mm_addrspace_name(addrspace), addrspace);
	else
		debug_printf_trace("ERROR: The physical address range (physaddr=%pa,size=%zu,ppn=%lu) could not be unmapped from address space %s' (%p) - %s",
			physaddr, size, mm_ppn_of_physaddr(physaddr), mm_addrspace_name(addrspace), addrspace, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_map_virtual_address_into_page_table
 * Description   : This is the same as `mm_map_virtual_address' but installs the mapping into the page
 *                 table @page_table instead of into an address space.
 *******************************************************************************************************/

extern status_t
mm_map_virtual_address_into_page_table (mm_page_table_t* page_table, const void* virtaddr, phys_addr_t physaddr, const size_t size,
													 const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,out_adjusted_virtaddr=%p",
		page_table, virtaddr, physaddr, size, permissions, attributes, out_adjusted_virtaddr);

	function_precondition ( page_table != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Mapping the physical address range (physaddr=%pa,size=%zu,ppn=%lu,permissions=0x%lx,attributes=0x%lx) in page table %p... ",
		physaddr, size, mm_ppn_of_physaddr(physaddr), permissions, attributes, page_table);

	status_t status = __arch_mm_map_virtual_address_into_page_table(page_table, virtaddr, physaddr, size,
																						 permissions, attributes, out_adjusted_virtaddr);

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) was mapped into physical address (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) in page table %p",
								 virtaddr, size, mm_vpn_of_virtaddr(virtaddr), physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, page_table);
	else
		debug_printf_trace("ERROR: The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) could not be mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) in page table %p - %s",
								 virtaddr, size, mm_vpn_of_virtaddr(virtaddr), physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, page_table, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_map_virtual_address_into_page_table_overlap
 * Description   : This is the same as `mm_map_virtual_address' but installs the mapping into the page
 *                 table @page_table instead of into an address space.
 *******************************************************************************************************/

extern status_t
mm_map_virtual_address_into_page_table_overlap (mm_page_table_t* page_table, const void* _virtaddr, phys_addr_t physaddr, const size_t _size,
													  			const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,out_adjusted_virtaddr=%p",
		page_table, _virtaddr, physaddr, _size, permissions, attributes, out_adjusted_virtaddr);

	function_precondition ( page_table != NULL );
	function_precondition ( _size > 0 );

	debug_printf_trace("Mapping the physical address range (physaddr=%pa,size=%zu,ppn=%lu,permissions=0x%lx,attributes=0x%lx) in page table %p... ",
		physaddr, _size, mm_ppn_of_physaddr(physaddr), permissions, attributes, page_table);

	status_t status = __sys_Status_ERROR_General_Fault;

	unsigned long virtaddr = (unsigned long) _virtaddr;
	size_t size = _size;

	while ( size > 0 ) {

		status = __arch_mm_map_virtual_address_into_page_table(page_table, (void*)virtaddr, physaddr, size,
																				 permissions, attributes, out_adjusted_virtaddr);

		if ( likely ( status == SUCCESS || _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) )
			break;

		status = SUCCESS;

		unsigned long offset = virtaddr & PAGE_MASK;
		virtaddr &= ~PAGE_MASK;

		if ( offset + size <= PAGE_SIZE )
			break;

		virtaddr += PAGE_SIZE;
		physaddr += PAGE_SIZE;
		size		-= PAGE_SIZE - offset;	/* (size > PAGE_SIZE - offset) */

	}

	debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) was mapped into physical address range (physaddr=%pa,ppn=%lu,permissions=0x%lx,attributes=0x%lx) in page table %p",
							 _virtaddr, _size, mm_vpn_of_virtaddr(virtaddr), physaddr, mm_ppn_of_physaddr(physaddr), permissions, attributes, page_table);

	return status;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_unmap_virtual_address_from_page_table
 * Description   : This is the same as `mm_unmap_virtual_address' but removes the mapping from the page
 *                 table @page_table instead of from an address space.
 *******************************************************************************************************/

extern status_t
mm_unmap_virtual_address_from_page_table (mm_page_table_t* page_table, const void* virtaddr, const size_t size)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,size=%zu", page_table, virtaddr, size);

	function_precondition ( page_table != NULL );
	function_precondition ( size > 0 );

	debug_printf_trace("Unmapping the virtual address range (virtaddr=%p,size=%zu,vpn=%lu) from page table %p... ",
		virtaddr, size, mm_vpn_of_virtaddr(virtaddr), page_table);

	status_t status = __arch_mm_unmap_virtual_address_from_page_table(page_table, virtaddr, size);

#ifdef FUNCTION_TRACE
	if ( likely ( status == SUCCESS ) )
		debug_printf_trace("The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) was unmapped from page table %p",
			virtaddr, size, mm_vpn_of_virtaddr(virtaddr), page_table);
	else
		debug_printf_trace("ERROR: The virtual address range (virtaddr=%p,size=%zu,vpn=%lu) could not be unmapped from page table %p - %s",
			virtaddr, size, mm_vpn_of_virtaddr(virtaddr), page_table, _error_description(status));
#endif /* FUNCTION_TRACE */

	return status;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
