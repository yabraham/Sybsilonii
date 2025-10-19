
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_virtual_page_descriptor.h                                  **
 **  Description: This is the implementation of the buddy virtual page allocator that provides    **
 **               the kernel with virtual page allocation services and is based on the binary     **
 **               buddy algorithm.                                                                **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_PAGE_DESCRIPTOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_PAGE_DESCRIPTOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_page_color.h>
#include <compiler/optimizations.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __virtpage_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the virtcal page alignment (__virtpage_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __virtpage_Alignment alignas(long)
#endif /* __virtpage_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct address_space address_space_t;
typedef __mm_page_pending_op_descriptor_t mm_virtpage_pending_op_descriptor_t;
typedef __mm_page_link_State_descriptor_t mm_virtpage_link_State_desc_t;
typedef __mm_page_pagelist_t mm_virtpage_pagelist_t;
typedef __mm_memzone_pagelist_t mm_addrspace_pagelist_t;

typedef enum mm_virtpage_link_State {
	__mm_virtpage_link_State_Consistent 	= __mm_page_link_State_Consistent,
	__mm_virtpage_link_State_Updating		= __mm_page_link_State_Updating,
	__mm_virtpage_link_State_Removing		= __mm_page_link_State_Removing,
	__mm_virtpage_link_State_Updating_Both = __mm_page_link_State_Updating_Both,
	__mm_virtpage_link_State_Removing_Both = __mm_page_link_State_Removing_Both,
} mm_virtpage_link_State_t;

typedef enum mm_virtpage_pending_op_type {
	__mm_virtpage_pending_op_valid		= __mm_page_pending_op_valid,
	__mm_virtpage_pending_op_Pushing		= __mm_page_pending_op_Pushing,
	__mm_virtpage_pending_op_Picking		= __mm_page_pending_op_Picking,
	__mm_virtpage_pending_op_Removing	= __mm_page_pending_op_Removing,
	__mm_virtpage_pending_op_invalid		= __mm_page_pending_op_invalid,
} mm_virtpage_pending_op_type_t;

/*
 * structure `mm_virtpage' - memory management's virtual page abstraction
 * -----------------------------------------------------------------------------------------------------------
 * DESCRIPTION: Every allocated physical page in the main memory is associated with an instantiated object
 * of memory_management abstract type.  This allow the system to have bookkeeping of each page
 * such as number of references to it, which thread allocated it, which threads are referring to
 * the page, etc. as well as keep track of all pages allocated in the system,
 * PARAMETERS:
 * @address_space: The address space that is associated with the page.
 * @reference_counter: The number of active references to the object.
 * @construct: Method that is called to initialize the page.
 * @destruct: Method that is called before the page is returned back to the system.
 *
 */

typedef struct mm_virtpage {

   /* control information
	 * ------------------------------------------------------------------------------------- */

	mm_physpageblk_t __virtpage_Alignment	*	physical_backend;		/* the physical address of the page */
	compound_virtual_address_t						virtual_address;		/* the kernel virtual mapping address of the page */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	address_space_t			*	address_space;		/* the address spaces the page is part of */
	mm_page_permissions_t		permissions;		/* Access control (R/W/X) */
	mm_page_attributes_t			attributes;			/* The page is cached, refered to memory-mapped I/O, shared, etc. */
	/*
	 * The @pagelist is a linked list of allocatable pages associated with several memory allocators
	 * such as the page allocator and the buddy allocator, CPU-local memory allocator and memory pool allocators. */
	mm_virtpage_pagelist_t		pagelist;

   /* status information
	 * ------------------------------------------------------------------------------------- */

	unsigned char		blk_level;				/* # of pages at a block level is equal to 2^blk_level */

	/*
	 * The @freelist is a linked list of allocatable pages associated with the physical page allocator,
	 * and should not be used by any other memory allocator. (See the `memory-management/mm_physical_page_allocator.c' file).
	 */
	mm_virtpage_pagelist_t __cacheline_aligned	freelist;

} mm_virtpage_t;

typedef mm_virtpage_t mm_virtpageblk_t;

#define mm_virtpage_address_space(_virtpage)		((_virtpage)->address_space)
#define mm_virtpage_virtual_address(_virtpage)	((_virtpage)->virtual_address.address)
#define mm_virtpage_physical_address(_virtpage)	((_virtpage)->physical_backend->physical_address)
#define mm_virtpage_virtual_addressp(_virtpage)	((_virtpage)->virtual_address.pointer)
#define mm_virtpage_vpn(_virtpage)					mm_vpn_of_virtaddr(mm_virtpage_virtual_address(_virtpage))
#define mm_virtpage_ppn(_virtpage)					mm_ppn_of_physaddr((_virtpage)->physical_backend->physical_address)
#define mm_virtpage_permissions(_virtpage)		((_virtpage)->permissions)
#define mm_virtpage_attributes(_virtpage)			((_virtpage)->attributes)
#define mm_virtpage_length(_virtpage)				(1ul << (_virtpage)->blk_level)
#define mm_virtpage_size(_virtpage)					(mm_virtpage_length(_virtpage) * __sys_PAGE_SIZE)

#ifndef mm_vpn_of_virtaddr
#	define mm_vpn_of_virtaddr(_virtaddr)		(((virt_addr_t)(_virtaddr)) >> PAGE_SHIFT)
#endif	/* mm_vpn_of_virtaddr */

#define mm_virtpage_refcounter(_virtpage)		(&(_virtpage)->freelist.refcounter)
#define mm_virtpage_block_level(_virtpage)	((_virtpage)->blk_level)
#define mm_virtpage_is_free(_virtpage)			mm_physpage_is_free((_virtpage)->physical_backend)

#ifndef mm_offset_in_page_of_virtaddr
#	define mm_offset_in_page_of_virtaddr(_virtaddr)		((unsigned long)(_virtaddr) & PAGE_MASK)
#endif	/* mm_offset_in_page_of_virtaddr */

#define mm_offset_in_page_of_virtpage(_virtpage)		mm_offset_in_page_of_virtaddr(mm_virtpage_virtual_address(_virtpage))

#define mm_virtpageblock_virtual_address(_virtpage)	mm_virtpage_virtual_address(_virtpage)
#define mm_virtpageblock_physical_address(_virtpage)	mm_virtpage_physical_address(_virtpage)
#define mm_virtpageblock_virtual_addressp(_virtpage)	mm_virtpage_virtual_addressp(_virtpage)
#define mm_virtpageblock_vpn(_virtpage)					mm_virtpage_vpn(_virtpage)
#define mm_virtpageblock_ppn(_virtpage)					mm_virtpage_ppn(_virtpage)
#define mm_virtpageblock_permissions(_virtpage)			mm_virtpage_permissions(_virtpage)
#define mm_virtpageblock_attributes(_virtpage)			mm_virtpage_attributes(_virtpage)
#define mm_virtpageblock_blklevel(_virtpage)				mm_virtpage_block_level(_virtpage)
#define mm_virtpageblock_length(_virtpage)				mm_virtpage_length(_virtpage)
#define mm_virtpageblock_size(_virtpage)					mm_virtpage_size(_virtpage)

#define mm_offset_in_page_of_virtpageblock(_virtpage)		mm_offset_in_page_of_virtaddr(mm_virtpageblock_virtual_address(_virtpage))

#define mm_virtpage_alignment_mask(_addrspace)	((1ul << (_addrspace)->as_nr_pgfl_alignment_levels) - 1)

#define mm_virtpage_alignment(_virtpage)																									\
	(1ul << (ffs(mm_virtpage_vpn(_virtpage)) & mm_virtpage_alignment_mask(mm_virtpage_address_space(_virtpage))))

#define mm_virtpage_alignment_level(_virtpage)			ffs(mm_virtpage_vpn(_virtpage))
#define mm_virtpageblock_alignment_level(_virtpage)	mm_virtpage_alignment_level(_virtpage)

#define mm_virtpage_alignment_level_adjusted(_virtpage,_addrspace)	min(ffs(mm_virtpage_vpn(_virtpage)), (_addrspace)->as_nr_vpgfl_alignment_levels - 1)
#define mm_virtpageblock_alignment_level_adjusted	mm_virtpage_alignment_level_adjusted

#define mm_virtpage_pagelist_head(_pagelist, list)		structof((_pagelist)->next, list, mm_virtpage_t)
#define mm_virtpage_pagelist_tail(_pagelist, list)		structof((_pagelist)->previous, list, mm_virtpage_t)
#define mm_virtpage_pagelist_pageof(_pagelist, list)	structof((_pagelist), list, mm_virtpage_t)

#define mm_virtpage_freelist_head(_freelist)		mm_virtpage_pagelist_head((_freelist), freelist)
#define mm_virtpage_freelist_tail(_freelist)		mm_virtpage_pagelist_tail((_freelist), freelist)
#define mm_virtpage_freelist_pageof(_freelist)	mm_virtpage_pagelist_pageof((_freelist), freelist)

#define mm_virtpageblock_freelist_head(_freelist)		mm_virtpage_freelist_head(_freelist)
#define mm_virtpageblock_freelist_tail(_freelist)		mm_virtpage_freelist_tail(_freelist)
#define mm_virtpageblock_freelist_pageof(_freelist)	mm_virtpage_freelist_pageof(_freelist)

#define mm_virtpageblk_pagelist_head(_pagelist, list)		structof((_pagelist)->next, list, mm_virtpage_t)
#define mm_virtpageblk_pagelist_tail(_pagelist, list)		structof((_pagelist)->previous, list, mm_virtpage_t)
#define mm_virtpageblk_pagelist_pageof(_pagelist, list)	structof((_pagelist), list, mm_virtpage_t)

#define mm_virtpagelist_is_empty(_pglist)				mm_virtpage_pagelist_is_empty(_pgblklist)
#define mm_virtpageblklist_is_empty(_pgblklist)		mm_virtpage_pagelist_is_empty(_pgblklist)

typedef struct __mm_virtual_page_set_entry {
	mm_virtpage_t										*	vpse_virtpage;
	list_entry_t(__mm_virtual_page_set_entry)		vpse_entry;
} __mm_virtual_page_set_entry_t;

/* A set of adjacent/contiguous/unrelated/whatever physical memory zones.
 */
typedef struct mm_virtual_pages_set {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const mm_virtpage_t 								_baseclass_;		/* mm_virtual_pages_set : mm_virtpage */
	list_head_t(__mm_virtual_page_set_entry)	vpe_list;

} mm_virtual_pages_set_t;

#define __mm_to_addrspace_set(_asset) (upcast(address_spaces_set_t,__class_AddressSpacesSet,(_asset)))
#define __mm_is_addrspace_set(_asset) (dynamic_cast(address_spaces_set_t,__class_AddressSpacesSet,(_asset)) != NULL)

typedef struct __oca_virtual_pages_set_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	mm_virtpage_t									*	vpages_vector;
	unsigned int										vpgvec_length;
} __oca_virtual_pages_set_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const VirtualPages_Set_Class;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void mm_virtpage_init (mm_virtpage_t * page);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_access_virtual_page / mm_release_virtual_page
 * Description   : Reference a virtual page by making use of @page's reference counter / Release @page.
 * Return        : The old value (before increment / decrement) of the reference counter of @page.
 ***********************************************************************************************************/

static inline unsigned long mm_access_virtual_page (mm_virtpage_t* page);
static inline unsigned long mm_release_virtual_page (mm_virtpage_t* page);

/* __________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************
 * Function Name : mm_virtpage_add/remove_address_space
 * Description   : Add/remove an address_space reference to/from a physical page descriptor.
 ********************************************************************************************/

extern status_t mm_virtpage_add_address_space (mm_virtpage_t* virtpage, address_space_t* as);
extern void mm_virtpage_remove_address_space (mm_virtpage_t* virtpage, address_space_t* as);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_virtpage_pagelist_init
 * Description   : Initialize a @pagelist.
 *******************************************************************************************************/

static inline void mm_virtpage_pagelist_init (mm_virtpage_pagelist_t* pagelist);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_virtpage_pending_operation_initialize
 * Description   : Initialize a pending operation descriptor @op_desc for @pagelist.
 *******************************************************************************************************/

extern void mm_virtpage_pending_operation_initialize (mm_virtpage_pending_op_descriptor_t* op, mm_virtpage_pagelist_t* pagelist);
extern void mm_virtpage_pending_operation_reinit (mm_virtpage_pending_op_descriptor_t* op);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_virtpage_publish_pending_operation
 * ----------------------------------------------------------------------------------------------------
 * Description   : Publish (make it available to any concurrent thread) a pagelist operation that the
 *                 calling thread cannot complete immediately (and so is blocked on it) so that other
 *                 concurrent (aka foreign) threads can complete it on behalf of the calling thead and
 *                 so unblock it.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @pagelist - The page link of which pending operation is to be published.
 *                 @op_desc  - The pending operation descriptor of the current thread's.
 * ----------------------------------------------------------------------------------------------------
 * Return        : true - The pending operation published successfully, otherwise false.
 ******************************************************************************************************/

extern bool mm_virtpage_publish_pending_operation (mm_virtpage_pending_op_descriptor_t* op_desc);

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : mm_virtpage_unpublish_pending_operation
 * Description   : Remove a published operation description from a pagelist.
 * Return        : true - The pending operation description was removed (unpublished) successfully, otherwise false.
 *********************************************************************************************************************/

extern bool mm_virtpage_unpublish_pending_operation (mm_virtpage_pending_op_descriptor_t* op_desc);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_virtpage_reference_pending_operation
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return a pointer to a pending operation descriptor of @pagelist by a foreign (i.e.
 *                 the thread other than the thread that created the pending operation descriptpr @op_desc
 *                 so that in can be processed by it.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor to get a reference to.
 *                 @pagelist - The pagelist whose pending operation descriptor is to be taken.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the operation descriptor that can be used by a foreign thread.
 ***********************************************************************************************************/

extern mm_virtpage_pending_op_descriptor_t* mm_virtpage_reference_pending_operation (mm_virtpage_pagelist_t* pagelist);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_virtpage_dereference_pending_operation
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return a pointer to a pending operation descriptor of @pagelist by a foreign (i.e.
 *                 the thread other than the thread that created the pending operation descriptpr @op_desc
 *                 so that in can be processed by it.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor to get a reference to.
 *                 @pagelist - The pagelist whose pending operation descriptor is to be taken.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the operation descriptor that can be used by a foreign thread.
 ***********************************************************************************************************/

extern mm_virtpage_pending_op_descriptor_t* mm_virtpage_dereference_pending_operation (mm_virtpage_pending_op_descriptor_t* op);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : mm_virtpage_start_pending_operation
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Start processing the pending operation described by @op_desc with potentially completing and
 *                 committing or aborting that operation.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor of the operation to start.
 ***************************************************************************************************************/

extern bool mm_virtpage_start_pending_operation (mm_virtpage_pending_op_descriptor_t* op_desc);

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mm_virtpage_wait_pending_operation
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Wait for the operation described by @op_desc to be either committed or aborted by any foreign
 *                 thread that might got hold of the pending operation descriptor @op_desc.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor of the operation to wait for completion or abortion.
 ********************************************************************************************************************/

extern void mm_virtpage_wait_pending_operation (mm_virtpage_pending_op_descriptor_t* op);

static inline mm_virtpage_pending_op_descriptor_t* mm_virtpage_read_pending_operation (const mm_virtpage_pagelist_t* pagelist);
static inline bool mm_virtpage_pending_operation_is_completed (const mm_virtpage_pending_op_descriptor_t* op_desc);
static inline bool mm_virtpage_pending_operation_is_in_progress (const mm_virtpage_pending_op_descriptor_t* op_desc);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_virtpage_pagelist_nullify
 * Description   : Remove @pagelist from the list.
 *******************************************************************************************************/

static inline void mm_virtpage_pagelist_nullify (mm_virtpage_pagelist_t* pagelist);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_virtpage_pagelist_is_empty
 * Description   : Test whether @pagelist contains any element or not.
 *******************************************************************************************************/

static inline bool mm_virtpage_pagelist_is_empty (const mm_virtpage_pagelist_t* pagelist);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_virtpage_pagelist_add
 * Description   : Add @page into the list between @previous and @next.
 *******************************************************************************************************/

static inline void mm_virtpage_pagelist_add (mm_virtpage_pagelist_t *const page,
															mm_virtpage_pagelist_t *const previous, mm_virtpage_pagelist_t *const next);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_virtpage_pagelist_remove / mm_virtpage_pageset_remove
 * Description   : Remove a @page from its associated freelist / set.
 *******************************************************************************************************/

static inline void mm_virtpage_pagelist_remove (mm_virtpage_pagelist_t* page);

/* __________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************
 * Function Name : mm_virtpage_add/remove_address_space
 * Description   : Add/remove an address_space reference to/from a virtical page descriptor.
 ********************************************************************************************/

static inline mm_vpn_t mm_virtpage_merged_vpn (mm_vpn_t page1_vpn, mm_vpn_t page2_vpn);

static inline mm_vpn_t mm_virtpage_buddy_vpn (const mm_virtpage_t* page);
static inline mm_vpn_t mm_virtpage_buddy_vpn_at_level (const mm_virtpage_t* page, unsigned int level);

static inline const mm_virtpage_t* mm_virtpage_buddy (const mm_virtpage_t* page);
static inline const mm_virtpage_t* mm_virtpage_buddy_at_level (const mm_virtpage_t* page, unsigned int level);

#ifdef DEBUG
static inline bool debug_virtpage_validate_pagelist (const mm_virtpage_pagelist_t *const pagelist);
static inline bool debug_virtpage_validate_all_pagelists (const mm_virtpage_t *const page);
#else
#	define debug_virtpage_validate_pagelist(pagelist)	true
#	define debug_virtpage_validate_all_pagelists(page)	true
#endif /* DEBUG */

/* ____________________________________________________________________________________________________________
 * Page iteration within a list */

#define for_each_virtpage_in_pagelist_forward(_page, list, _pagelist)			\
	for ( (_page) = mm_virtpage_pagelist_pageof((_pagelist)->next, list);		\
			&(_page)->list != (_pagelist);													\
			(_page) = mm_virtpage_pagelist_pageof((_page)->list.next, list) )

#define for_each_virtpage_in_pagelist_forward_mutable(_page, _pagesav, list, _pagelist)							\
	for ( (_pagesav) = mm_virtpage_pagelist_pageof((_pagelist)->next->next, list),								\
				(_page) = mm_virtpage_pagelist_pageof((_pagelist)->next, list);										\
			&(_page)->list != (_pagelist);																						\
			(_page) = (_pagesav), (_pagesav) = mm_virtpage_pagelist_pageof((_page)->list.next, list) )

#define for_each_virtpage_in_pagelist_backward(_page, list, _pagelist)						\
	for ( (_page) = mm_virtpage_pagelist_pageof((_pagelist)->previous, list);			\
			&(_page)->list != (_pagelist);															\
			(_page) = mm_virtpage_pagelist_pageof((_page)->list.previous, list) )

#define for_each_virtpage_in_pagelist_backward_mutable(_page, _pagesav, list, _pagelist)							\
	for ( (_pagesav) = mm_virtpage_pagelist_pageof((_pagelist)->previous->previous, list),							\
				(_page) = mm_virtpage_pagelist_pageof((_pagelist)->previous, list);										\
			&(_page)->list != (_pagelist);																							\
			(_page) = (_pagesav), (_pagesav) = mm_virtpage_pagelist_pageof((_page)->list.previous, list) )

#define for_each_virtpage_in_pagelist(_page, list, _pagelist)											\
	for_each_virtpage_in_pagelist_forward((_page), list, (_pagelist))

#define for_each_virtpage_in_pagelist_mutable(_page, _pagesav, list, _pagelist)					\
	for_each_virtpage_in_pagelist_forward_mutable((_page), (_pagesav), list, (_pagelist))

/* ____________________________________________________________________________________________________________
 * Pageblock iteration within a list */

#define for_each_virtpageblock_in_pageblklist_forward(_pgblk, list, _pgblklist)										\
	for_each_virtpage_in_pagelist_forward((_pgblk), list, (_pgblklist))

#define for_each_virtpageblock_in_pageblklist_forward_mutable(_pgblk, _pgblksav, list, _pgblklist)				\
	for_each_virtpage_in_pagelist_forward_mutable((_pgblk), (_pgblksav), list, (_pgblklist))

#define for_each_virtpageblock_in_pageblklist_backward(_pgblk, list, _pgblklist)										\
	for_each_virtpage_in_pagelist_backward((_pgblk), list, (_pgblklist))

#define for_each_virtpageblock_in_pageblklist_backward_mutable(_pgblk, _pgblksav, list, _pgblklist)			\
	for_each_virtpage_in_pagelist_backward_mutable((_pgblk), (_pgblksav), list, (_pgblklist))

#define for_each_virtpageblock_in_pageblklist(_pgblk, list, _pgblklist)													\
	for_each_virtpage_in_pagelist((_pgblk), list, (_pgblklist))

#define for_each_virtpageblock_in_pageblklist_mutable(_pgblk, _pgblksav, list, _pgblklist)						\
	for_each_virtpage_in_pagelist_mutable((_pgblk), (_pgblksav), list, (_pgblklist))

#define for_each_virtpageblock_in_freelist_forward(_pgblk, _freelist)													\
	for_each_virtpageblock_in_pageblklist_forward((_pgblk), freelist, (_freelist))

#define for_each_virtpageblock_in_freelist_forward_mutable(_pgblk, _pgblksav, _freelist)							\
	for_each_virtpageblock_in_pageblklist_forward_mutable((_pgblk), (_pgblksav), freelist, (_freelist))

#define for_each_virtpageblock_in_freelist_backward(_pgblk, _freelist)													\
	for_each_virtpageblock_in_pageblklist_backward((_pgblk), freelist, (_freelist))

#define for_each_virtpageblock_in_freelist_backward_mutable(_pgblk, _pgblksav, _freelist)							\
	for_each_virtpageblock_in_pageblklist_backward_mutable((_pgblk), (_pgblksav), freelist, (_freelist))

#define for_each_virtpageblock_in_freelist(_pgblk, _freelist)																\
	for_each_virtpageblock_in_freelist_forward((_pgblk), (_freelist))

#define for_each_virtpageblock_in_freelist_mutable(_pgblk, _blksav, _freelist)										\
	for_each_virtpageblock_in_freelist_forward_mutable((_pgblk), (_blksav), (_freelist))

static inline __mm_virtual_page_set_entry_t * __mm_virtpage_set_add (mm_virtpage_t *const virtpage, mm_virtual_pages_set_t *const set);
static inline void __mm_virtpage_set_remove (__mm_virtual_page_set_entry_t *const vpe, mm_virtual_pages_set_t *const set);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
mm_virtpage_pagelist_init (mm_virtpage_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );

	pagelist->previous = pagelist;
	pagelist->next = pagelist;
	pagelist->__link_State = __mm_virtpage_link_State_Consistent;

	assert ( pagelist->__link_State == __mm_virtpage_link_State_Consistent );
	assert ( pagelist->__previous_link_State == __mm_virtpage_link_State_Consistent );
	assert ( pagelist->__next_link_State == __mm_virtpage_link_State_Consistent );

	pagelist->pending_op_descriptor = NULL;
	reference_counter_reset(&pagelist->refcounter);

	function_postcondition ( pagelist->__previous_link_State == __mm_virtpage_link_State_Consistent );
	function_postcondition ( pagelist->__next_link_State == __mm_virtpage_link_State_Consistent );
	function_postcondition ( pagelist->__link_State == __mm_virtpage_link_State_Consistent );
}

static inline void
mm_virtpage_pagelist_nullify (mm_virtpage_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );
	pagelist->next = pagelist;
	pagelist->previous = pagelist;
	pagelist->pending_op_descriptor = NULL;
}

static inline bool
mm_virtpage_pagelist_is_empty (const mm_virtpage_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );
	return pagelist->next == pagelist;
}

static inline mm_virtpage_pending_op_descriptor_t *
mm_virtpage_read_pending_operation (const mm_virtpage_pagelist_t *const pagelist)
{
	return atomic_pointer_read(&pagelist->pending_op_descriptor);
}

static inline void
mm_virtpage_pagelist_add (mm_virtpage_pagelist_t *const page,
								  mm_virtpage_pagelist_t *const previous, mm_virtpage_pagelist_t *const next)
{
	function_precondition ( page != NULL );
	function_precondition ( previous != NULL );
	function_precondition ( next != NULL );

	function_precondition ( page->next != next );
	function_precondition ( page->previous != previous );
	function_precondition ( next->previous != page );
	function_precondition ( previous->next != page );

	page->next = next;
	page->previous = previous;
	next->previous = page;
	previous->next = page;
}

static inline void
mm_virtpage_pagelist_remove (mm_virtpage_pagelist_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( page->previous != NULL );
	function_precondition ( page->next != NULL );

	page->previous->next = page->next;
	page->next->previous = page->previous;

	mm_virtpage_pagelist_nullify(page);
}

static inline mm_vpn_t mm_virtpage_merged_vpn (const mm_vpn_t virtpage1_vpn, const mm_vpn_t virtpage2_vpn)
{
	const mm_vpn_t merged_vpn = virtpage1_vpn & virtpage2_vpn;
	function_postcondition ( merged_vpn == virtpage1_vpn || merged_vpn == virtpage2_vpn );
	return merged_vpn;
}

static inline mm_vpn_t mm_virtpage_buddy_vpn (const mm_virtpage_t* page)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_virtpage_address_space(page) != NULL );
	return mm_virtpage_vpn(page) ^ (1ul << mm_virtpage_block_level(page));
}

static inline mm_vpn_t mm_virtpage_buddy_vpn_at_level (const mm_virtpage_t* page, const unsigned int level)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_virtpage_address_space(page) != NULL );
	return mm_virtpage_vpn(page) ^ (1ul << level);
}

static inline const mm_virtpage_t* mm_virtpage_buddy (const mm_virtpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_virtpage_address_space(page) != NULL );
	return page + (mm_virtpage_buddy_vpn(page) - mm_virtpage_vpn(page));
}

static inline const mm_virtpage_t* mm_virtpage_buddy_at_level (const mm_virtpage_t *const page, const unsigned int level)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_virtpage_address_space(page) != NULL );
	return page + (mm_virtpage_buddy_vpn_at_level(page, level) - mm_virtpage_vpn(page));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_virtpage_complete_pending_operation
 * Description   : Stop a pending operation and mark it as completed and committed.
 * Parameters    : @op_desc - The pending operation descriptor to mark as completed.
 ******************************************************************************************************/

static inline mm_virtpage_pending_op_descriptor_t*
mm_virtpage_complete_pending_operation (mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	function_precondition ( op_desc != NULL );

	memory_barrier_memory_write_mp;

	atomic_write(&op_desc->completed, true);
	atomic_write(&op_desc->in_progress, false);

	return op_desc;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_virtpage_complete_pending_operation
 * Description   : Stop a pending operation and mark it as incompleted.
 * Parameters    : @op_desc - The pending operation descriptor to mark as incompleted.
 ******************************************************************************************************/

static inline mm_virtpage_pending_op_descriptor_t*
mm_virtpage_abort_pending_operation (mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	function_precondition ( op_desc != NULL );

	memory_barrier_memory_write_mp;

	atomic_write(&op_desc->completed, false);
	atomic_write(&op_desc->in_progress, false);

	return op_desc;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_virtpage_pending_operation_is_completed
 * Description   : Query function to determine whether or not a pending operation @op_desc in completed.
 * Parameters    : @op_desc - The pending operation descriptor to query.
 * Return        : true if @op_desc is completed, false otherwise.
 ********************************************************************************************************/

static inline bool
mm_virtpage_pending_operation_is_completed (const mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);
	function_precondition ( op_desc != NULL );
	return atomic_read(&op_desc->completed) == true;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_virtpage_pending_operation_is_in_progress
 * Description   : Query function to determine whether or not a pending operation @op_desc is curently
 *                 being processed.
 * Parameters    : @op_desc - The pending operation descriptor to query.
 * Return        : true if @op_desc is currently being processed, false otherwise.
 ********************************************************************************************************/

static inline bool
mm_virtpage_pending_operation_is_in_progress (const mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);
	function_precondition ( op_desc != NULL );
	return atomic_read(&op_desc->in_progress) == true;
}

static inline unsigned long
mm_access_virtual_page (mm_virtpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( !mm_virtpage_is_free(page) );
	return reference_counter_increment(mm_virtpage_refcounter(page));
}

static inline unsigned long
mm_release_virtual_page (mm_virtpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( !mm_virtpage_is_free(page) );
	return reference_counter_decrement(mm_virtpage_refcounter(page));
}

static inline int
mm_virtpage_is_valid (const mm_virtpage_t *const page)
{
	if ( page == NULL ) return 0;
	if ( alignment_of_pointer(page) < alignof(mm_virtpage_t) ) return 0;
	const address_space_t *const addrspace = mm_virtpage_address_space(page);
	if ( addrspace == NULL ) return 0;
	return 1;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_virtual_pages_set_allocate
 * Description   : Allocate a new set of virtual pages.
 *******************************************************************************************************/

static inline mm_virtual_pages_set_t *
__mm_virtual_pages_set_allocate (const memory_allocator_t *const A, mm_virtpage_t* vpevec, unsigned int vpevec_length,
											 const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("A=%p,vpevec=%p,vpevec_length=%u,name=%p,parent=%p,cookie=%p",
										  A, vpevec, vpevec_length, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_virtual_pages_set_construction_arguments_t vpsca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.vpages_vector = vpevec,
		.vpgvec_length = vpevec_length,
	};

	mm_virtual_pages_set_t *const _vpset = new (VirtualPages_Set_Class, A, &status, &vpsca);

	return ( likely ( status == SUCCESS ) ) ? _vpset : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_virtual_pages_set_initialize
 * Description   : Initialize a set of physical memory zones.
 *******************************************************************************************************/

static inline mm_virtual_pages_set_t *
__mm_virtual_pages_set_initialize (mm_virtual_pages_set_t* vpset, mm_virtpage_t* vpevec, unsigned int vpevec_length,
											  const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("vpset=%p,asevec=%p,asevec_length=%u,name=%p,parent=%p,cookie=%p",
										  vpset, vpevec, vpevec_length, name, parent, cookie);

	function_precondition ( vpset != NULL );
	function_precondition ( name != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_virtual_pages_set_construction_arguments_t vpsca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.vpages_vector = vpevec,
		.vpgvec_length = vpevec_length,
	};

	mm_virtual_pages_set_t *const _vpset = init (vpset, VirtualPages_Set_Class, &status, &vpsca);

	return ( likely ( status == SUCCESS ) ) ? _vpset : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __mm_virtpage_set_add
 * Description   : Add a physical memory zone @ase to the zones set @set.
 ******************************************************************************************/

static inline __mm_virtual_page_set_entry_t *
__mm_virtpage_set_add (mm_virtpage_t *const virtpage, mm_virtual_pages_set_t *const set)
{
	function_precondition ( virtpage != NULL );
	function_precondition ( set != NULL );

#if 0
	enum { __virtpageset_status_X_Set_Already_Exist	= 1 };
	define_function_error(__virtpageset_status_X_Set_Already_Exist, "Virtual page reference is already exist in the set");
#endif

	__mm_virtual_page_set_entry_t *const entry = kmemallocate(sizeof(*entry));

	if ( unlikely ( entry == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	entry->vpse_virtpage = virtpage;
	list_append(&set->vpe_list, entry, vpse_entry);

	return entry;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __mm_virtpage_set_remove
 * Description   : Remove a physical memory zone @ase from a zones set.
 * Notes         : Does not delete the actual segment just removes it from the list of
 *                 segments of the address space.
 ******************************************************************************************/

static inline void
__mm_virtpage_set_remove (__mm_virtual_page_set_entry_t *const vpe, mm_virtual_pages_set_t *const set)
{
	function_precondition ( vpe != NULL );
	function_precondition ( set != NULL );

	list_remove(&set->vpe_list, vpe, vpse_entry);
	kmemfree(vpe);
}

#ifdef DEBUG

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : debug_virtpage_validate_pagelist
 * ----------------------------------------------------------------------------------------------------
 * Description   : Check the integrity of the given pagelist @pagelist.
 * Parameters    : @pagelist - The pagelist to check.
 * Return        : true  - Pagelist @pagelist is OK.
 *                 false - the pagelist @pagelist is corrupted in some way.
 ******************************************************************************************************/

static inline bool
debug_virtpage_validate_pagelist (const mm_virtpage_pagelist_t *const pagelist)
{
	debugv_printf_function_trace("pagelist=%p", pagelist);

	if ( unlikely ( pagelist == NULL ) )
		return false;

	if ( unlikely ( pagelist->previous == NULL || pagelist->next == NULL ) )
		return false;

	if ( unlikely ( pagelist->previous->next != pagelist ) )
		return false;

	if ( unlikely ( pagelist->next->previous != pagelist ) )
		return false;

	return true;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : debug_virtpage_validate_all_pagelists
 * ----------------------------------------------------------------------------------------------------
 * Description   : Check the integrity of the of all pagelists of page @page.
 * Parameters    : @page - The page to check.
 * Return        : true  - All the pagelists of @page are OK.
 *                 false - At least one of the pagelists of @page is corrupted in some way.
 ******************************************************************************************************/

static inline bool
debug_virtpage_validate_all_pagelists (const mm_virtpage_t *const page)
{
	debugv_printf_function_trace("page=%p", page);

	function_precondition ( page != NULL );

	if ( unlikely ( debug_virtpage_validate_pagelist(&page->freelist) ) )
		return false;

	return true;
}

#endif /* DEBUG */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_PAGE_DESCRIPTOR_H__ */
