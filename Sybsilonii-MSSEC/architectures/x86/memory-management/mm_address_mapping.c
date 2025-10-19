
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architectures/x86/memory-management/mm_mapping.c                                **
 **  Description: x86 architecture-specific page services.                                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <system/configuration.h>
#include <types.h>
#include <memory-management.h>
#include <architecture/memory-management/mm_address_mapping.h>
#include <memory-management/address_spaces/address_space_classes.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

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
 * Function Name : __arch_x86_mm_map_virtual_address
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addr_space at the virtual address @virtaddr.
 * Notes         : More often than not @out_adjusted_virtaddr points to @virtaddr.
 ************************************************************************************************/

extern status_t
__arch_x86_mm_map_virtual_address (address_space_t* addrspace, const void* virtaddr, const phys_addr_t physaddr, const size_t size,
											  const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("addr_space=%p,virtaddr=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,out_adjusted_virtaddr=%p",
		addrspace, virtaddr, physaddr, size, permissions, attributes, out_adjusted_virtaddr);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up(physaddr + size, __sys_PAGE_SIZE)
		- round_down(physaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	const offset_t offset		= mm_offset_in_page_of_physaddr(physaddr);
	const unsigned long flags	= __arch_x86_page_permissions_attribs_to_x86_flags(permissions, attributes) | PG_F_V;

	debug_printf_trace("addrspace=‘%s’(%p), page_tables_pointer=%p, virtaddr=%p, physaddr=%pa, size=%zu, offset=0x%lx, flags=0x%lx.",
		mm_addrspace_name(addrspace), addrspace, addrspace->as_page_tables.pgtab_pointer, virtaddr, physaddr, size, offset, flags);

	if ( out_adjusted_virtaddr != NULL )
		*out_adjusted_virtaddr = (char *) virtaddr + offset;

	return __arch_x86_map_virtual_address(addrspace, (virt_addr_t) virtaddr, physaddr, adjusted_size, flags);
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : __arch_x86_mm_unmap_virtual_address
 * Description   : Remove a given physical page address range [@physaddr,@physaddr+size) mapping
 *                 from the page table of address space @addr_space.
 ************************************************************************************************/

extern status_t
__arch_x86_mm_unmap_virtual_address (address_space_t* addrspace, const void* virtaddr, const size_t size)
{
	debug_printf_function_trace("addr_space=%p,virtaddr=%p,size=%zu", addrspace, virtaddr, size);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up((virt_addr_t)virtaddr + size, __sys_PAGE_SIZE)
		- round_down((virt_addr_t)virtaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	debug_printf_trace("addrspace=‘%s’(%p), page_tables_pointer=%p, virtaddr=%p, size=%zu",
		mm_addrspace_name(addrspace), addrspace, addrspace->as_page_tables.pgtab_pointer, virtaddr, size);

	return __arch_x86_unmap_virtual_address(addrspace, (virt_addr_t) virtaddr, adjusted_size);
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : __arch_x86_mm_map_physical_address
 * Description   : Add a given physical page address range [@physaddr,@physaddr+size) to the
 *                 page tables of address space @addr_space.
 ************************************************************************************************/

extern status_t
__arch_x86_mm_map_physical_address (address_space_t* addrspace, const phys_addr_t physaddr, const size_t size,
												const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_virtaddr)
{
	debug_printf_function_trace("addr_space=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,out_virtaddr=%p",
		addrspace, physaddr, size, permissions, attributes, out_virtaddr);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up(physaddr + size, __sys_PAGE_SIZE)
		- round_down(physaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	const offset_t offset		= mm_offset_in_page_of_physaddr(physaddr);
	const unsigned long flags 	= __arch_x86_page_permissions_attribs_to_x86_flags(permissions, attributes) | PG_F_V;

	debug_printf_trace("addrspace=‘%s’(%p), page_tables_pointer=%p, physaddr=%pa, size=%zu, offset=0x%lx, flags=0x%lx.",
		mm_addrspace_name(addrspace), addrspace, addrspace->as_page_tables.pgtab_pointer, physaddr, size, offset, flags);

	status_t status = __arch_x86_map_physical_address(addrspace, physaddr, adjusted_size, flags, out_virtaddr);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	if ( out_virtaddr != NULL )
		*out_virtaddr = (char *) *out_virtaddr + offset;

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_mm_unmap_physical_address
 * Description   : Remove the virtual mapping of a given physical page address range [@physaddr,@physaddr+size)
 *                 from the page tables of address space @addr_space.
 ***************************************************************************************************************/

extern status_t
__arch_x86_mm_unmap_physical_address (address_space_t* addrspace, const phys_addr_t physaddr, const size_t size)
{
	debug_printf_function_trace("addr_space=%p,physaddr=%pa,size=%zu", addrspace, physaddr, size);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up(physaddr + size, __sys_PAGE_SIZE)
		- round_down(physaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	debug_printf_trace("addrspace=‘%s’(%p), page_tables_pointer=%p, physaddr=%pa, size=%zu.",
		mm_addrspace_name(addrspace), addrspace, addrspace->as_page_tables.pgtab_pointer, physaddr, size);

	return __arch_x86_unmap_physical_address(addrspace, physaddr, adjusted_size);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_mm_map_virtual_address_into_page_table
 * Description   : This is the same as `mm_map_virtual_address' but installs the mapping into the page
 *                 table @page_table instead of into an address space.
 * Notes         : More often than not @out_adjusted_virtaddr points to @virtaddr.
 *******************************************************************************************************/

extern status_t
__arch_x86_mm_map_virtual_address_into_page_table (mm_page_table_t* page_table, const void* virtaddr, const phys_addr_t physaddr, const size_t size,
																	const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** out_adjusted_virtaddr)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,out_adjusted_virtaddr=%p",
		page_table, virtaddr, physaddr, size, permissions, attributes, out_adjusted_virtaddr);

	function_precondition ( page_table != NULL );
	function_precondition ( page_table->pgtab_pointer != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up(physaddr + size, __sys_PAGE_SIZE)
		- round_down(physaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	const offset_t offset		= mm_offset_in_page_of_physaddr(physaddr);
	const unsigned long flags 	= __arch_x86_page_permissions_attribs_to_x86_flags(permissions, attributes) | PG_F_V;

	debug_printf_trace("page_tables_pointer=%p, virtaddr=%p, physaddr=%pa, size=%zu, offset=0x%lx, flags=0x%lx.",
		page_table->pgtab_pointer, virtaddr, physaddr, size, offset, flags);

	if ( out_adjusted_virtaddr != NULL )
		*out_adjusted_virtaddr = (char *) virtaddr + offset;

	return __arch_x86_map_virtual_address_into_page_table(page_table->pgtab_pointer, (virt_addr_t) virtaddr, physaddr,
																			adjusted_size, flags, page_table->pgtab_allocator);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_mm_unmap_virtual_address_from_page_table
 * Description   : This is the same as `mm_unmap_virtual_address' but removes the mapping from the page
 *                 table @page_table instead of from an address space.
 *******************************************************************************************************/

extern status_t
__arch_x86_mm_unmap_virtual_address_from_page_table (mm_page_table_t* page_table, const void* virtaddr, const size_t size)
{
	debug_printf_function_trace("page_table=%p,virtaddr=%p,size=%zu", page_table, virtaddr, size);

	function_precondition ( page_table != NULL );
	function_precondition ( page_table->pgtab_pointer != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up((virt_addr_t)virtaddr + size, __sys_PAGE_SIZE)
		- round_down((virt_addr_t)virtaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	debug_printf_trace("page_tables_pointer=%p, virtaddr=%p, size=%zu.", page_table->pgtab_pointer, virtaddr, size);

	return __arch_x86_unmap_virtual_address_from_page_table(page_table->pgtab_pointer, (virt_addr_t) virtaddr, adjusted_size,
																			  page_table->pgtab_allocator);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_mm_map_physical_address_into_page_table
 * Description   : This is the same as `mm_map_physical_address' but installs the mapping into the page
 *                 table @page_table instead of into an address space.
 *******************************************************************************************************/

extern status_t
__arch_x86_mm_map_physical_address_into_page_table (mm_page_table_t* page_table, phys_addr_t physaddr, const size_t size,
																	 const mm_page_permissions_t permissions, const mm_page_attributes_t attributes, void** virtaddrp)
{
	debug_printf_function_trace("page_table=%p,physaddr=%pa,size=%zu,permissions=0x%lx,attributes=0x%lx,virtaddrp=%p",
		page_table, physaddr, size, permissions, attributes, virtaddrp);

	function_precondition ( page_table != NULL );
	function_precondition ( page_table->pgtab_pointer != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up(physaddr + size, __sys_PAGE_SIZE)
		- round_down(physaddr, __sys_PAGE_SIZE);

	assert ( adjusted_size >= size );

	const unsigned long flags = __arch_x86_page_permissions_attribs_to_x86_flags(permissions, attributes) | PG_F_V;

	debug_printf_trace("page_tables_pointer=%p, physaddr=%pa, size=%zu, offset=%lu, flags=0x%lx.",
		page_table->pgtab_pointer, physaddr, size, mm_offset_in_page_of_physaddr(physaddr), flags);

	return __arch_x86_map_physical_address_into_page_table(page_table->pgtab_pointer, physaddr, adjusted_size, flags, virtaddrp,
																			 page_table->pgtab_allocator);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_mm_unmap_physical_address_from_page_table
 * Description   : This is the same as `mm_unmap_physical_address' but removes the mapping from the page
 *                 table @page_table instead of from an address space.
 *******************************************************************************************************/

extern status_t
__arch_x86_mm_unmap_physical_address_from_page_table (mm_page_table_t* page_table, const phys_addr_t physaddr, const size_t size)
{
	debug_printf_function_trace("page_table=%p,physaddr=%pa,size=%zu", page_table, physaddr, size);

	function_precondition ( page_table != NULL );
	function_precondition ( page_table->pgtab_pointer != NULL );
	function_precondition ( size > 0 );

	const size_t adjusted_size =
		  round_up(physaddr + size, __sys_PAGE_SIZE)
		- round_down(physaddr, __sys_PAGE_SIZE);

	return __arch_x86_unmap_physical_address_from_page_table(page_table->pgtab_pointer, physaddr, adjusted_size, page_table->pgtab_allocator);
}

extern phys_addr_t
__asm_x86_mm_virt_to_phys_addr(virt_addr_t virt_addr)
{
	return __x86_mm_virt_to_phys_addr(virt_addr);
}

extern virt_addr_t
__asm_x86_mm_phys_to_virt_addr(phys_addr_t phys_addr)
{
	return (virt_addr_t) __x86_mm_phys_to_virt_addr(phys_addr);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
