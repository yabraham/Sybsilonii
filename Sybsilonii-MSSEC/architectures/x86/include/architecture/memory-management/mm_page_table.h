
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    page_table.h                                                                    **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MM_PAGE_TABLE_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MM_PAGE_TABLE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <macros.h>
#if !defined(__ASSEMBLY__)
#	include <types.h>
#	include <architecture/memory-management/mm_types.h>
#	include <architecture/memory-management/mm_page.h>
#	include <architecture/memory-management/mm_page_flags.h>
#	include <architecture/machine/registers_accessors.h>
#	include <architecture/memory-management/address_space.h>
#	include <memory-management/mm_page_descriptor.h>
#endif /* !__ASSEMBLY__ */

/*
 * Generate an index into the PML4T/PDPT/PDT/PT in virtual address space.
 */

#define mm_vpn_pte_index_of(vpn)		(((vpn) >> PAGE_SHIFT_PTE) & PAGE_TABLE_SIZE_MASK)
#define mm_vpn_pde_index_of(vpn)		(((vpn) >> PAGE_SHIFT_PDE) & PAGE_TABLE_SIZE_MASK)
#define mm_vpn_pdpe_index_of(vpn)	(((vpn) >> PAGE_SHIFT_PDPE) & PAGE_TABLE_SIZE_MASK)
#define mm_vpn_pml4e_index_of(vn)	(((vpn) >> PAGE_SHIFT_PML4E) & PAGE_TABLE_SIZE_MASK)

#define mm_va_pte_index_of(va)	(((va) >> PAGE_SHIFT_PTE) & PAGE_TABLE_SIZE_MASK)
#define mm_va_pde_index_of(va)	(((va) >> PAGE_SHIFT_PDE) & PAGE_TABLE_SIZE_MASK)
#define mm_va_pdpe_index_of(va)	(((va) >> PAGE_SHIFT_PDPE) & PAGE_TABLE_SIZE_MASK)
#define mm_va_pml4e_index_of(va)	(((va) >> PAGE_SHIFT_PML4E) & PAGE_TABLE_SIZE_MASK)

#define mm_pte_attributes(pte)		((pte) & PG_F_ALL)
#define mm_pde_attributes(pde)		((pde) & PG_F_ALL)
#define mm_pdpe_attributes(pdpe)		((pdpe) & PG_F_ALL)
#define mm_pml4e_attributes(pml4e)	((pml4e) & PG_F_ALL)

#define mm_pte_phys_addr(pte)			(PGE_ADDR(pte) & ~PAGE_MASK)
#define mm_pde_phys_addr(pde)			(PGE_ADDR(pde) & ~PAGE_MASK)
#define mm_pdpe_phys_addr(pdpe)		(PGE_ADDR(pdpe) & ~PAGE_MASK)
#define mm_pml4e_phys_addr(pml4e)	(PGE_ADDR(pml4e) & ~PAGE_MASK)

#if !defined(__ASSEMBLY__) && !defined(__LINKER_SCRIPT__)

typedef struct address_space address_space_t;

typedef struct mm_page_table mm_page_table_t;
typedef struct __arch_x86_mm_pagetbl_entry { phys_addr_t phys; } __arch_x86_mm_pagetbl_entry_t;
typedef __arch_x86_mm_pagetbl_entry_t __arch_mm_pagetbl_entry_t;

typedef phys_addr_t	__arch_x86_pte_t;
typedef phys_addr_t	__arch_x86_pde_t;
#	ifdef __x86_64__
typedef phys_addr_t	__arch_x86_pdpe_t;
typedef phys_addr_t	__arch_x86_pml4e_t;
#	endif /* __x86_64__ */

/* Page Table */
typedef struct __arch_x86_page_table {
	__arch_x86_pte_t alignas(PAGE_SIZE)	pte [PAGE_SIZE / sizeof(__arch_x86_pte_t)];
} __arch_x86_page_table_t;

/* Page Directory */
typedef struct __arch_x86_page_directory {
	__arch_x86_pde_t alignas(PAGE_SIZE)	pde [PAGE_SIZE / sizeof(__arch_x86_pde_t)];
} __arch_x86_page_directory_t;

#	ifdef __x86_64__

/* Page Directory Pointer Table */
typedef struct __arch_x86_pagedir_pointer_table {
	__arch_x86_pdpe_t alignas(PAGE_SIZE)	pdpe [PAGE_SIZE / sizeof(__arch_x86_pdpe_t)];
} __arch_x86_pagedir_pointer_table_t;

/* Page Map Level 4 Table */
typedef struct __arch_x86_pml4_table {
	__arch_x86_pml4e_t alignas(PAGE_SIZE)	pml4e [PAGE_SIZE / sizeof(__arch_x86_pml4e_t)];
} __arch_x86_pml4_table_t;

#	endif /* __x86_64__ */

typedef __arch_x86_page_table_t __arch_page_table_t;

typedef struct mm_page_table_allocator mm_page_table_allocator_t;
extern const mm_page_table_allocator_t __arch_x86_mm_page_table_allocator;

static inline void __arch_x86_load_page_tables(phys_addr_t _pgtblptr_physaddr)
	{  __arch_x86_write_control_register_3((unsigned long)(_pgtblptr_physaddr)); }

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_map_virtual_address
 * Description   : Map a given virtual address range of address space @addr_space to a given physical
 *                 address range .
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to add the mapping into.
 *                 @virt_addr  - The virtual address.
 *                 @phys_addr  - The physical address to map @virt_addr address to.
 *                 @size       - The size of the mapping ([@virt_addr,@virt_addr+@size] in bytes.
 *                 @flags      - The x86 page attributes (PAT). Please note PG_F_V is implicit.
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *****************************************************************************************************************/

extern status_t __arch_x86_map_virtual_address
	(address_space_t* addr_space, unsigned long virt_addr, phys_addr_t phys_addr, size_t size, unsigned long flags);

#define __arch_map_virtual_address	__arch_x86_map_virtual_address

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_unmap_virtual_address
 * Description   : Remove mapping of a given virtual address range of address space @addr_space.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to remove the mapping from.
 *                 @virt_addr  - The virtual address.
 *                 @size       - The size of the mapping ([@virt_addr,@virt_addr+@size] in bytes.
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *****************************************************************************************************************/

extern status_t __arch_x86_unmap_virtual_address (address_space_t* addr_space, unsigned long virt_addr, size_t size);

#define __arch_unmap_virtual_address	__arch_x86_unmap_virtual_address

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

extern status_t __arch_x86_get_virtual_address_entry (const address_space_t* addr_space, virt_addr_t virtaddr, phys_addr_t* out_entry);

extern status_t __arch_x86_get_virtual_address_permissions_attributes (const address_space_t* addr_space, virt_addr_t virtaddr,
																							  mm_page_permissions_t* out_permissions, mm_page_attributes_t* out_attribs);

#define __arch_get_virtual_address_permissions_attributes __arch_x86_get_virtual_address_permissions_attributes

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_map_physical_address
 * Description   : Map a given virtual address range of address space @addr_space to a given physical
 *                 address range .
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to add the mapping into.
 *                 @phys_addr  - The physical address to map into the address space @addr_space.
 *                 @size       - The size of the mapping ([@phys_addr,@phys_addr+@size] in bytes.
 *                 @flags      - The x86 page attributes (PAT). Please note PG_F_V is implicit.
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *****************************************************************************************************************/

extern status_t __arch_x86_map_physical_address
	(address_space_t* addr_space, phys_addr_t phys_addr, size_t size, unsigned long flags, void** virt_addrp);

#define __arch_map_physical_address	__arch_x86_map_physical_address

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_unmap_physical_address
 * Description   : Remove mapping of a given physical address range of address space @addr_space.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @addr_space - The address space to remove the mapping from.
 *                 @phys_addr  - The physical address to map into the address space @addr_space.
 *                 @size       - The size of the mapping ([@phys_addr,@phys_addr+@size] in bytes.
 * Return        : Status (SUCCESS for success, Status_ERROR_xxx for an error).
 *****************************************************************************************************************/

extern status_t __arch_x86_unmap_physical_address (address_space_t* addr_space, phys_addr_t phys_addr, size_t size);

#define __arch_unmap_physical_address	__arch_x86_unmap_physical_address

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_map_virtual_address_into_page_table
 * Description   : Same as __arch_x86_map_virtual_address but to a specific page table instead of an address space.
 *****************************************************************************************************************/

extern status_t __arch_x86_map_virtual_address_into_page_table
	(__arch_x86_page_table_t* page_table, unsigned long virt_addr, phys_addr_t phys_addr, size_t size, unsigned long flags,
	 const mm_page_table_allocator_t* pgtbl_allocator);

#define __arch_map_virtual_address_into_page_table	__arch_x86_map_virtual_address_into_page_table

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_unmap_virtual_address_from_page_table
 * Description   : Remove mapping of a given virtual address range from page table @page_table.
 *****************************************************************************************************************/

extern status_t __arch_x86_unmap_virtual_address_from_page_table
	(__arch_x86_page_table_t* page_table, unsigned long virt_addr, size_t size, const mm_page_table_allocator_t* pgtbl_allocator);

#define __arch_unmap_virtual_address_from_page_table	__arch_x86_unmap_virtual_address_from_page_table

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_map_physical_address_into_page_table
 * Description   : Same as __arch_x86_map_physical_address but to a specific page table instead of an address space.
 *****************************************************************************************************************/

extern status_t __arch_x86_map_physical_address_into_page_table
	(__arch_x86_page_table_t* page_table, phys_addr_t phys_addr, size_t size, unsigned long flags, void** virt_addrp,
	 const mm_page_table_allocator_t* pgtbl_allocator);

#define __arch_map_physical_address_into_page_table	__arch_x86_map_physical_address_into_page_table

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_unmap_physical_address_from_page_table
 * Description   : Remove mapping of a given physical address range from page table @page_table.
 *****************************************************************************************************************/

extern status_t __arch_x86_unmap_physical_address_from_page_table
	(__arch_x86_page_table_t* page_table, phys_addr_t phys_addr, size_t size, const mm_page_table_allocator_t* pgtbl_allocator);

#define __arch_unmap_physical_address_from_page_table __arch_x86_unmap_physical_address_from_page_table

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_mm_allocate_page_table
 * Description   : Allocate and initialize a fresh x86 hardware page tables (PML4,PDP,PD,PT).
 ***************************************************************************************************************/

extern status_t __arch_x86_mm_allocate_page_table (__arch_x86_page_table_t ** page_tables, unsigned int nr_tables, memory_allocator_t* memalloc);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_mm_free_page_table
 * Description   : Remove page table allocated with __arch_x86_mm_allocate_page_table and release its resources.
 ***************************************************************************************************************/

extern void __arch_x86_mm_free_page_table (__arch_x86_page_table_t ** page_tables, unsigned int nr_tables, memory_allocator_t* memalloc);

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_mm_page_table_set_pte / pde / pdpe / pml4e
 * Description   : Set a Page Table Entry (PTE) / Page Directory Entry (PDE) / Page Directory Pointer Entry (PDPE) /
 *                 or Page Map Level 4 Entry (PML4E) mapping in the page table @page_table / directory table @pgd_table /
 *                 directory pointer table @pdp_table / page map level 4 table @pml4_table at offset @index to
 *                 the physical address @physaddr and flags @flags.
 *********************************************************************************************************************/

static inline void __arch_x86_mm_page_table_set_pte
	(__arch_x86_page_table_t* page_table, unsigned long pte_index, __arch_x86_pte_t physaddr, unsigned long flags);

static inline void __arch_x86_mm_page_table_set_pde
	(__arch_x86_page_directory_t* pgd_table, unsigned long pde_index, __arch_x86_pde_t physaddr, unsigned long flags);

#ifdef __x86_64__
static inline void __arch_x86_mm_page_table_set_pdpe
	(__arch_x86_pagedir_pointer_table_t* pdp_table, unsigned long pdpe_index, __arch_x86_pdpe_t physaddr, unsigned long flags);

static inline void __arch_x86_mm_page_table_set_pml4e
	(__arch_x86_pml4_table_t* pml4_table, unsigned long pml4e_index, __arch_x86_pml4e_t physaddr, unsigned long flags);
#endif /* __x86_64__ */


/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_mm_page_table_get_pte / pde / pdpe / pml4e
 * Description   : Get a Page Table Entry (PTE) / Page Directory Entry (PDE) / Page Directory Pointer Entry (PDPE) /
 *                 or Page Map Level 4 Entry (PML4E) mapping from the page table @page_table / directory @pgd_table /
 *                 directory pointer @pdp_table / page map level 4 table @pml4_table at offset @index.
 *********************************************************************************************************************/

static inline __arch_x86_pte_t __arch_x86_mm_page_table_get_pte (const __arch_x86_page_table_t* page_table, unsigned long pte_index);
static inline __arch_x86_pde_t __arch_x86_mm_page_table_get_pde (const __arch_x86_page_directory_t* pgd_table, unsigned long pde_index);
#ifdef __x86_64__
static inline __arch_x86_pdpe_t __arch_x86_mm_page_table_get_pdpe (const __arch_x86_pagedir_pointer_table_t* pdp_table, unsigned long pdpe_index);
static inline __arch_x86_pml4e_t __arch_x86_mm_page_table_get_pml4e (const __arch_x86_pml4_table_t* pml4_table, unsigned long pml4e_index);
#endif /* __x86_64__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__arch_x86_mm_page_table_set_pte (__arch_x86_page_table_t *const page_table, const unsigned long pte_index,
								  const __arch_x86_pte_t physaddr, const unsigned long flags)
{
	debug_printf_function_trace("page_table=%p,pte_index=%lu,physaddr=%pa,flags=0x%lx", page_table, pte_index, physaddr, flags);

	function_precondition ( page_table != NULL );
	function_precondition ( !(flags & PG_F_PSE) );

	page_table->pte[pte_index] = physaddr | flags;
}

static inline void
__arch_x86_mm_page_table_set_pde (__arch_x86_page_directory_t *const pgd_table, const unsigned long pde_index,
								  const __arch_x86_pde_t physaddr, const unsigned long flags)
{
	debug_printf_function_trace("pgd_table=%p,pde_index=%lu,physaddr=%pa,flags=0x%lx", pgd_table, pde_index, physaddr, flags);
	function_precondition ( pgd_table != NULL );
	pgd_table->pde[pde_index] = physaddr | flags;
}

#ifdef __x86_64__

static inline void
__arch_x86_mm_page_table_set_pdpe (__arch_x86_pagedir_pointer_table_t *const pdp_table, const unsigned long pdpe_index,
									const __arch_x86_pdpe_t physaddr, const unsigned long flags)
{
	debug_printf_function_trace("pdp_table=%p,pdpe_index=%lu,physaddr=%pa,flags=0x%lx", pdp_table, pdpe_index, physaddr, flags);
	function_precondition ( pdp_table != NULL );
	pdp_table->pdpe[pdpe_index] = physaddr | flags;
}

static inline void
__arch_x86_mm_page_table_set_pml4e	(__arch_x86_pml4_table_t *const pml4_table, const unsigned long pml4e_index,
									 const __arch_x86_pml4e_t physaddr, const unsigned long flags)
{
	debug_printf_function_trace("pml4_table=%p,pml4e_index=%lu,physaddr=%pa,flags=0x%lx", pml4_table, pml4e_index, physaddr, flags);
	function_precondition ( pml4_table != NULL );
	pml4_table->pml4e[pml4e_index] = physaddr | flags;
}

#endif /* __x86_64__ */

static inline __arch_x86_pte_t
__arch_x86_mm_page_table_get_pte (const __arch_x86_page_table_t* page_table, const unsigned long pte_index)
{
	debug_printf_function_trace("page_table=%p,pte_index=%lu", page_table, pte_index);
	return page_table->pte[pte_index];
}

static inline __arch_x86_pde_t
__arch_x86_mm_page_table_get_pde (const __arch_x86_page_directory_t* pgd_table, const unsigned long pde_index)
{
	debug_printf_function_trace("pgd_table=%p,pde_index=%lu", pgd_table, pde_index);
	function_precondition ( pgd_table != NULL );
	return pgd_table->pde[pde_index];
}

#ifdef __x86_64__

static inline __arch_x86_pdpe_t
__arch_x86_mm_page_table_get_pdpe (const __arch_x86_pagedir_pointer_table_t* pdp_table, const unsigned long pdpe_index)
{
	debug_printf_function_trace("pdp_table=%p,pdpe_index=%lu", pdp_table, pdpe_index);
	function_precondition ( pdp_table != NULL );
	return pdp_table->pdpe[pdpe_index];
}

static inline __arch_x86_pml4e_t
__arch_x86_mm_page_table_get_pml4e (const __arch_x86_pml4_table_t* pml4_table, const unsigned long pml4e_index)
{
	debug_printf_function_trace("pml4_table=%p,pml4e_index=%lu", pml4_table, pml4e_index);
	function_precondition ( pml4_table != NULL );
	return pml4_table->pml4e[pml4e_index];
}

#endif /* __x86_64__ */

#endif /* !__ASSEMBLY__ && !__LINKER_SCRIPT__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MM_PAGE_TABLE_H__ */
