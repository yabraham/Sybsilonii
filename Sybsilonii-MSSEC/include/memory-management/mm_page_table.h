
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_page_table.h                                               **
 **  Description: Definition of the architecture-independant page table.                          **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PAGE_TABLE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PAGE_TABLE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <architecture/memory-management/mm_page_table.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if !defined __ASSEMBLY__

typedef struct address_space address_space_t;

typedef enum __mm_page_table_permissions {
	mm_page_table_access_None			= mm_page_access_None,
	mm_page_table_access_Readable		= mm_page_access_Readable,
	mm_page_table_access_Readonly		= mm_page_access_Readonly,
	mm_page_table_access_Writable		= mm_page_access_Writable,
	mm_page_table_access_Writeonly	= mm_page_access_Writeonly,
	mm_page_table_access_Kernel		= mm_page_access_Kernel,
	mm_page_table_access_System		= mm_page_access_System,
	mm_page_table_access_Driver		= mm_page_access_Driver,
	mm_page_table_access_Userland		= mm_page_access_Userland,
} __mm_page_table_permissions_t;

typedef union mm_page_table_permissions { unsigned long permissions; } mm_page_table_permissions_t;

#define __mm_PAGE_TABLE_PERMISSIONS_INIT												((mm_page_table_permissions_t) { .permissions = 0, })
#define __mm_to_page_table_permissions(_permissions)								((mm_page_table_permissions_t) { .permissions = (_permissions), })
#define __mm_page_table_permissions(_permissions_struct)							((_permissions_struct).permissions)
#define __mm_page_table_add_permissions(_permissions_struct, _permissions)	((_permissions_struct).permissions |= (_permissions))
#define __mm_page_table_del_permissions(_permissions_struct, _permissions)	((_permissions_struct).permissions &= ~(_permissions))
#define __mm_page_table_has_permissions(_permissions_struct, _permissions)	((_permissions_struct).permissions & (_permissions))

typedef enum __mm_page_table_attributes {
	mm_page_table_attribute_None		 	= mm_page_attribute_None,
	mm_page_table_attribute_Cacheable 	= mm_page_attribute_Cacheable,
	mm_page_table_attribute_MMIO			= mm_page_attribute_MMIO,
	mm_page_table_attribute_Protected	= mm_page_attribute_Protected,
	mm_page_table_attribute_Private		= mm_page_attribute_Private,
	mm_page_table_attribute_Shared		= mm_page_attribute_Shared,
	mm_page_table_attribute_Global		= mm_page_attribute_Global,
	mm_page_table_attribute_Uncached		= mm_page_attribute_Uncached,
	mm_page_table_attribute_Guarded		= mm_page_attribute_Guarded,
	mm_page_table_attribute_NotMapped	= mm_page_attribute_NotMapped,
} __mm_page_table_attributes_t;

typedef union mm_page_table_attributes { unsigned long attributes; } mm_page_table_attributes_t;

#define __mm_PAGE_TABLE_ATTRIBUTES_INIT											((mm_page_table_attributes_t) { .attributes = 0, })
#define __mm_to_page_table_attributes(_attributes)								((mm_page_table_attributes_t) { .attributes = (_attributes), })
#define __mm_page_table_attributes(_attributes_struct)						((_attributes_struct).attributes)
#define __mm_page_table_add_attributes(_attributes_struct, _attributes)	((_attributes_struct).attributes |= (_attributes))
#define __mm_page_table_del_attributes(_attributes_struct, _attributes)	((_attributes_struct).attributes &= ~(_attributes))
#define __mm_page_table_has_attributes(_attributes_struct, _attributes)	((_attributes_struct).attributes & (_attributes))

typedef status_t (*mm_pagetable_allocate_func_t) (const mm_page_table_allocator_t* allocator, unsigned int nr, phys_addr_t* phys_addr, void** virt_addr);
typedef void (*mm_pagetable_free_func_t) (const mm_page_table_allocator_t* allocator, void* table);

typedef struct mm_page_table_allocator {
	const char									*	name;					/* the name of the page table allocator. */
	mm_pagetable_allocate_func_t 				allocate;			/* callback to allocate memory where the page table will be resided. */
	mm_pagetable_free_func_t 					free;					/* callback to release memory used by the page table. */
} mm_page_table_allocator_t;

/*
 * struct mm_page_table - the memory management's page table abstraction
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: Every address space (threads, interrupt handlers, etc.) is represented and tracked by the
 * page_table abstract type.  This is to allow bookkeeping of related address space and memory-related
 * activities such as address space and memory sharing, copy-on-write, etc. as well as keeping statistical
 * and benchmarks concerning address space uses.
 * PARAMETERS:
 * @permissions: The global (i.e. not per page or memory segment) access permission to the page table.
 * @attributes: The attributes associtaed with the address space.
 * @construct: Method that is called to initialize the address space.
 * @destruct: Method that is called before the memory taken by the address space is returned back to the system.
 *
 */

typedef struct mm_page_table {

	__arch_page_table_t					*	pgtab_pointer;					/* pointer to the top of the page tables hierarchy */
	physical_address_t						pgtab_physical_address;		/* the physical address of @pgtab_pointer above */

#ifdef __arch_page_table_context_t
	__arch_page_table_context_t			pgtab_arch_context;			/* architecture-specific context associated with each page table */
#endif /* __arch_page_table_context_t */

	const mm_page_table_allocator_t	*	pgtab_allocator;				/* the backend memory allocator used for allocating page tables */

	mm_page_table_permissions_t			pgtab_permissions;			/* access permissions (R/W) */
	mm_page_table_attributes_t				pgtab_attributes;				/* common architecture page table attributes */

} mm_page_table_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline mm_page_table_t* mm_page_table_allocate
	(const mm_page_table_allocator_t* allocator, mm_page_table_attributes_t attributes, mm_page_table_permissions_t permissions);

static inline mm_page_table_t * mm_page_table_allocate_array
	(const mm_page_table_allocator_t* A, unsigned int nr_pages, mm_page_table_attributes_t attributes, mm_page_table_permissions_t permissions);

static inline mm_page_table_t * mm_page_table_initialize
	(mm_page_table_t* page_table, const mm_page_table_allocator_t *const A, mm_page_table_attributes_t attributes, mm_page_table_permissions_t permissions);

static inline void mm_page_table_free (mm_page_table_t* page_table, const mm_page_table_allocator_t* pagetable_allocator);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_page_table_allocate
 * Description   : Allocate a new page table.
 * Return        : Return a pointer to the new page table or NULL if there is not enough memory for it.
 ********************************************************************************************************/

static inline mm_page_table_t *
mm_page_table_allocate (const mm_page_table_allocator_t *const A, mm_page_table_attributes_t attributes, mm_page_table_permissions_t permissions)
{
	debug_printf_function_trace("allocator=%p,attributes=0x%lx,permissions=0x%lx", A, attributes, permissions);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	mm_page_table_t *const page_table = kmemzallocate(sizeof(*page_table));

	if ( unlikely ( page_table == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	phys_addr_t phys_addr;

	status_t status = A->allocate(A, 1, &phys_addr, (void**) &page_table->pgtab_pointer);

	if ( unlikely ( status != SUCCESS ) ) {
		kmemfree(page_table);
		return _MkError(status);
	}

	page_table->pgtab_physical_address = phys_addr;
	page_table->pgtab_allocator = A;

	page_table->pgtab_permissions = permissions;
	page_table->pgtab_attributes = attributes;

#ifdef __arch_page_table_context_t
	__arch_page_table_context_init(&page_table->pgtab_arch_context);
#endif /* __arch_page_table_context_t */

	function_postcondition ( page_table->pgtab_pointer != NULL );

	return page_table;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_page_table_allocate_array
 * Description   : Allocate a new page table.
 * Return        : Return a pointer to the new page table or NULL if there is not enough memory for it.
 ********************************************************************************************************/

static inline mm_page_table_t *
mm_page_table_allocate_array (const mm_page_table_allocator_t *const A, unsigned int nr_tables,
										mm_page_table_attributes_t attributes, mm_page_table_permissions_t permissions)
{
	debug_printf_function_trace("allocator=%p,nr_tables=%u,attributes=0x%lx,permissions=0x%lx",
		A, nr_tables, attributes, permissions);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( nr_tables > 0 );

	mm_page_table_t *const page_table = kmemzallocate(sizeof(*page_table));

	if ( unlikely ( page_table == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	phys_addr_t phys_addr;

	status_t status = A->allocate(A, nr_tables, &phys_addr, (void**) &page_table->pgtab_pointer);

	if ( unlikely ( status != SUCCESS ) ) {
		kmemfree(page_table);
		return _MkError(status);
	}

	page_table->pgtab_physical_address = phys_addr;
	page_table->pgtab_allocator = A;

#ifdef __arch_page_table_context_t
	__arch_page_table_context_init(&page_table->pgtab_arch_context);
#endif /* __arch_page_table_context_t */

	function_postcondition ( page_table->pgtab_pointer != NULL );

	return page_table;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_page_table_initialize
 * Description   : Initialize a page table.
 * Return        : Return a pointer to the new page table or NULL if there is not enough memory for it.
 ********************************************************************************************************/

static inline mm_page_table_t *
mm_page_table_initialize (mm_page_table_t* page_table, const mm_page_table_allocator_t *const A,
								  mm_page_table_attributes_t attributes, mm_page_table_permissions_t permissions)
{
	debug_printf_function_trace("page_table=%p,allocator=%p,attributes=0x%lx,permissions=0x%lx", page_table, A, attributes, permissions);

	function_precondition ( page_table != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	phys_addr_t phys_addr;

	status_t status = A->allocate(A, 1, &phys_addr, (void**) &page_table->pgtab_pointer);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	page_table->pgtab_physical_address = phys_addr;
	page_table->pgtab_allocator = A;

	page_table->pgtab_permissions = permissions;
	page_table->pgtab_attributes = attributes;

#ifdef __arch_page_table_context_t
	__arch_page_table_context_init(&page_table->pgtab_arch_context);
#endif /* __arch_page_table_context_t */

	function_postcondition ( page_table->pgtab_pointer != NULL );

	return page_table;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_page_table_free
 * Description   : Deallocate a new page_table and release associated resources.
 ********************************************************************************************************/

static inline void
mm_page_table_free (mm_page_table_t* page_table, const mm_page_table_allocator_t* A)
{
	debug_printf_function_trace("page_table=%p,allocator=%p", page_table, A);

	function_precondition ( page_table != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->free != NULL );

	A->free(A, page_table->pgtab_pointer);
	kmemfree(page_table);
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PAGE_TABLE_H__ */
