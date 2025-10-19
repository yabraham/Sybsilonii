
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/address_space.c                                               **
 **  Description: The memory allocator facility abstract class.                                   **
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

#include <types.h>
#include <string.h>
#include <system.h>
#include <resource.h>
#include <assertion.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/address_space_classes.h>
#include <utilities/ilog2.h>
#include <utilities/function_macros.h>
#include <debugging/overflow.h>
#include <debug/debug_trace_print.h>
#include <syslogger.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description function prototypes (private) ░░░▒▒▓█  |                           //
 //  V                                                                  V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	address_space_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		address_space_destructor	(void *const self);

static address_space_t* address_space_init (address_space_t* addrspace, const __oca_address_space_construction_arguments_t* asca);

static void * address_spaces_set_constructor (void* self, status_t* statusp, va_list* vargs);
static void address_spaces_set_destructor (void* self);

static address_spaces_set_t * address_spaces_set_init (address_spaces_set_t* aslist, const __oca_address_space_set_construction_arguments_t* assca);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

static status_t
	add_virtpages_to_addrspace (address_space_t *const addrspace, const mm_vpn_t base_vpn, const unsigned long nr_pages,
										 mm_virtual_pages_set_t* out_set);

static status_t
	remove_virtpages_from_addrspace (address_space_t *const addrspace, const mm_vpn_t base_vpn, const unsigned long nr_pages,
												mm_virtual_pages_set_t* out_set);

static void mm_addrspace_pagelist_init (mm_addrspace_pagelist_t *const pagelist);

#ifdef DEBUG
static void debug_validate_freelist (const mm_addrspace_pagelist_t *const freelist, const address_space_t *const addrspace);
static void debug_validate_freelist_init (const mm_addrspace_pagelist_t *const freelist, const address_space_t *const addrspace);
static void debug_validate_pagelist (const mm_virtpage_pagelist_t *const pagelist, const address_space_t *const addrspace);
static void debug_validate_pagelist_init (const mm_virtpage_pagelist_t *const pagelist, const address_space_t *const addrspace);
#endif /* DEBUG_VERBOSE */

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const address_space_t _AddressSpaceClass_ = {
	._baseclass_ = {
		.name				= "address_space",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= address_space_constructor,
			.destruct	= address_space_destructor,
			.size			= sizeof(address_space_t),
			.alignment	= alignof(address_space_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_AddressSpaceClass_,
		},
	},
};

const address_space_t *const __class_AddressSpace = &_AddressSpaceClass_;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

const object _AddressSpacesListClass_ = {
	.name				= "address_spaces_set",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= address_spaces_set_constructor,
		.destruct	= address_spaces_set_destructor,
		.size			= sizeof(address_spaces_set_t),
		.alignment	= alignof(address_spaces_set_t),
		.base			= (type_descriptor_t*) &_AddressSpaceClass_,
		.Type			= &_AddressSpacesListClass_,
	},
};

const object *const __class_AddressSpacesList = &_AddressSpacesListClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __mm_addrspace_allocate_virtpage_blocks_freelist
 * Description   : Reserve a number of pages (@nr_pages) in a bootstrap memory allocator @memory_allocator
 *                 starting from a given physical page number (ppn, aka Page Frame Number, or pfn).
 * ---------------------------------------------------------------------------------------------------------
 * Return        : Return the physical address of the page reserved (@p).
 ***********************************************************************************************************/

extern status_t
__mm_addrspace_allocate_virtpage_blocks_freelist (address_space_t *const addrspace, const memory_allocator_t *const memory_allocator,
																  const unsigned int nr_block_levels, const unsigned int nr_alignment_levels)
{
	debug_printf_function_trace("addrspace=%p,memory_allocator=%p,nr_block_levels=%u,nr_alignment_levels=%u",
		addrspace, memory_allocator, nr_block_levels, nr_alignment_levels);

	function_precondition ( addrspace != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( nr_block_levels > 0 );
	function_precondition ( nr_alignment_levels > 0 );

	debug_printf_trace("Allocating the page block freelists for %u alignment and %u page block levels of addrspace ‘%s’ (%p)... ",
							 nr_alignment_levels, nr_block_levels, mm_addrspace_name(addrspace), addrspace);

	/*
	 * Allocate physical memory for the page blocks tables.
	 */

	assert ( !__check_for_multiplication_overflow(nr_alignment_levels, sizeof(*addrspace->as_vpgblk_freelist->align_pagelists)) );
	assert ( !__ulong_check_for_multiplication_overflow(nr_block_levels, sizeof(*addrspace->as_vpgblk_freelist->align_pagelists->blk_pagelists)) );
	assert ( !__check_for_multiplication_overflow(sizeof(*addrspace->as_vpgblk_freelist),
																 nr_alignment_levels * sizeof(*addrspace->as_vpgblk_freelist->align_pagelists)) );
	assert ( !__check_for_multiplication_overflow(sizeof(*addrspace->as_vpgblk_freelist)
																 + nr_alignment_levels * sizeof(*addrspace->as_vpgblk_freelist->align_pagelists),
																 nr_block_levels * sizeof(*addrspace->as_vpgblk_freelist->align_pagelists->blk_pagelists)) );

	const size_t freelist_size =
		align_up_to(
			  sizeof(*addrspace->as_vpgblk_freelist)
				+ nr_alignment_levels * (sizeof(*addrspace->as_vpgblk_freelist->align_pagelists)
				+ nr_block_levels * sizeof(*addrspace->as_vpgblk_freelist->align_pagelists->blk_pagelists)),
			CACHE_LINE_SIZE);

	mm_addrspace_virtpage_freelist_t *const freelists =
		memory_zallocate_aligned(memory_allocator, freelist_size, alignof(mm_addrspace_virtpage_freelist_t));

	if ( unlikely ( freelists == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	debug_printf_trace("Allocated %zu bytes for the virtpageblock freelists at %p of address space %p (‘%s’).",
							 freelist_size, freelists, addrspace, mm_addrspace_name(addrspace));

	debug_printf_trace("SUCCESS: Allocation of all freelists of addrspace ‘%s’ (%p) was successful.",
							 mm_addrspace_name(addrspace), addrspace);

	addrspace->as_nr_vpgfl_alignment_levels = nr_alignment_levels;
	addrspace->as_nr_vpgfl_block_levels = nr_block_levels;

	debug_printf_trace("Initializing global pageblocks freelists of addrspace ‘%s’ (%p)...",
							 mm_addrspace_name(addrspace), addrspace);

	/* _________________________________________________________________________
	 * Initializing the address space's virtpageblock freelists.
	 */

	freelists->align_pagelists = (void *) ((char *) freelists + sizeof(*addrspace->as_vpgblk_freelist));
	freelists->free_bitmap = 0;

	freelists->align_pagelists[0].blk_pagelists = (void *) &freelists->align_pagelists[addrspace->as_nr_vpgfl_alignment_levels];
	freelists->align_pagelists[0].free_bitmap = 0;
	freelists->align_pagelists[0].alignment_level = 0;

	for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

		mm_addrspace_pagelist_init(&freelists->align_pagelists[0].blk_pagelists[blk_lvl]);
		freelists->align_pagelists[0].blk_pagelists[blk_lvl].list.blk_level = blk_lvl;

		debug_printf_trace("Initialized the virtpageblocks freelist %p (alignment %u, level %u) of addrspace ‘%s’ (%p).",
								 &freelists->align_pagelists[0].blk_pagelists[blk_lvl].list, 0, blk_lvl,
								 mm_addrspace_name(addrspace), addrspace);
	}

	for ( unsigned int align_lvl = 1; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {

		freelists->align_pagelists[align_lvl].blk_pagelists =
			freelists->align_pagelists[align_lvl - 1].blk_pagelists + addrspace->as_nr_vpgfl_block_levels;

		freelists->align_pagelists[align_lvl].free_bitmap = 0;
		freelists->align_pagelists[align_lvl].alignment_level = align_lvl;

		for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			mm_addrspace_pagelist_init(&freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl]);
			freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list.blk_level = blk_lvl;

			debug_printf_trace("Initialized the virtpageblocks freelist %p (alignment %u, level %u) of addrspace ‘%s’ (%p).",
									 &freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list, align_lvl, blk_lvl,
									 mm_addrspace_name(addrspace), addrspace);
		}
	}

	addrspace->as_vpgblk_freelist = freelists;

	assert_loop (
		for ( unsigned int align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl )
			for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ),
				mm_virtpage_pagelist_is_empty(&addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) );

	debug_printf_trace("SUCCESS: The virtpageblocks freelists of address space ‘%s’ (%p) has been successfully allocated.",
							 mm_addrspace_name(addrspace), addrspace);
	debug_printf_trace("Address space ‘%s’ (%p) has %lu levels of aligned virtpageblocks and %lu levels [%'zu bytes - %'zu bytes] of block pages.",
							 mm_addrspace_name(addrspace), addrspace, nr_alignment_levels, nr_block_levels, 1 * PAGE_SIZE, (1ul << nr_block_levels) * PAGE_SIZE);

	function_postcondition ( addrspace->as_vpgblk_freelist != NULL );

	return SUCCESS;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_add_pageblock
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Reserve (pre-allocate) virtual memory pageblock of @nr_pages pages starting from the page whose
 *                 virtual page number (VPN) is @vpn or starting from the virtual address @vaddr and size @size.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace   - The address space to reserve the virtal pages of.
 *                 @vpn         - The virtual page number (VPN) of the pageblock to start at.
 *                 @nr_pages    - The required number of virtual memory pages to reserve.
 * ----------------------------------------------------------------------------------------------------------------
 * Return        : Descriptor of the virtual page that was added or status code.
 ******************************************************************************************************************/

extern status_t
__mm_addrspace_virtpage_add_pageblocks (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_virtual_pages_set_t *const out_set)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_pages=%lu,out_set=%p", addrspace, vpn, nr_pages, out_set);

	function_precondition ( addrspace != NULL );
	function_precondition ( nr_pages > 0);
	function_precondition ( addrspace->as_vpgblk_freelist != NULL );

	define_function_error(Status_Code_ERROR_Function_Specific_0,
								 "The address space has not been properly initialized for virtual address space");

	if ( addrspace->as_vpgblk_freelist == NULL )
		return function_error_reference (Status_Code_ERROR_Function_Specific_0);

	/* Add the pages to the freelists and pagelist of addrspace.
	 */
	status_t status = add_virtpages_to_addrspace(addrspace, vpn, nr_pages, out_set);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("FAILURE: Could not add the virtual pageblock (vpn=%lu,virtaddr=%p,nr_pages=%'lu) to the addrspace ‘%s’ (%p) - %s ! ",
								 vpn, mm_virtaddr_of_vpn(vpn), nr_pages, mm_addrspace_name(addrspace), addrspace, _error_description(status));
		return status;
	}

	debug_printf_trace("Added the virtual pageblock (virtaddr=%p,vpn=%lu,nr_pages=%'lu) to the addrspace ‘%s’ (%p). ",
							 mm_virtaddr_of_vpn(vpn), vpn, nr_pages, mm_addrspace_name(addrspace), addrspace);

	return SUCCESS;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_remove_pageblock
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Remove pre-allocated virtual memory pageblock of @nr_pages pages starting from the page whose
 *                 virtual page number (VPN) is @vpn or starting from the virtual address @vaddr and size @size.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace   - The address space to remove the virtual pages from.
 *                 @vpn         - The virtual page number (VPN) of the pageblock to start at.
 *                 @nr_pages    - The required number of virtual memory pages to remove.
 * ----------------------------------------------------------------------------------------------------------------
 * Return        : Descriptor of the virtual page that was added or status code.
 ******************************************************************************************************************/

extern status_t
__mm_addrspace_virtpage_remove_pageblocks (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_virtual_pages_set_t *const out_set)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_pages=%lu,out_set=%p", addrspace, vpn, nr_pages, out_set);

	function_precondition ( addrspace != NULL );
	function_precondition ( nr_pages > 0);
	function_precondition ( addrspace->as_vpgblk_freelist != NULL );

	if ( addrspace->as_vpgblk_freelist == NULL )
		return SUCCESS;

	status_t status = remove_virtpages_from_addrspace(addrspace, vpn, nr_pages, out_set);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("FAILURE: Could not remove the virtual pageblock (vpn=%lu,virtaddr=%p,nr_pages=%'lu) from the addrspace ‘%s’ (%p) - %s ! ",
								 vpn, mm_virtaddr_of_vpn(vpn), nr_pages, mm_addrspace_name(addrspace), addrspace, _error_description(status));
		return status;
	}

	debug_printf_trace("Removed the virtual pageblock (virtaddr=%p,vpn=%lu,nr_pages=%'lu) from the addrspace ‘%s’ (%p). ",
							 mm_virtaddr_of_vpn(vpn), vpn, nr_pages, mm_addrspace_name(addrspace), addrspace);

	return SUCCESS;
}

extern int
__mm_addrspace_vpagemap_comparator (const map_key_t key1, const map_key_t key2)
{
	debug_printf_function_trace("key1=%p,key2=%p", key1, key2);

	function_precondition ( key1 != NULL );
	function_precondition ( key2 != NULL );

	const __mm_addrspace_vpgblk_t *const vpg1 = (__mm_addrspace_vpgblk_t *) key1;
	const __mm_addrspace_vpgblk_t *const vpg2 = (__mm_addrspace_vpgblk_t *) key2;

	return unlikely ( vpg1->address == vpg2->address ) ? 0 : (vpg1->address > vpg2->address) ? 1 : -1;
}

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static address_space_t*
address_space_init (address_space_t *const addrspace, const __oca_address_space_construction_arguments_t *const asca)
{
	debug_printf_function_trace("addrspace=%p,asca=%p", addrspace, asca);

	function_precondition ( addrspace != NULL );
	function_precondition ( asca != NULL );

	const __mm_addrspace_segment_list_t	*const segslist	= asca->segments_list;
	const mm_page_table_allocator_t *const pgtblallocator = asca->page_table_allocator;

	debug_printf_trace("addrspace=%p,segslist=%p,pgtblallocator=%p", addrspace, segslist, pgtblallocator);

	addrspace->as_segments = *segslist;
	addrspace->as_page_tables.pgtab_allocator = pgtblallocator;

	status_t status = __arch_address_space_initialize(&addrspace->as_arch_addrspace_context);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

	mm_virtpage_pagelist_init(&addrspace->as_vpgblk_pagelist);
	assert ( mm_virtpage_pagelist_is_empty(&addrspace->as_vpgblk_pagelist));

	status = __mm_virtual_page_allocator_initialize (addrspace,
																	 __virtpage_alloc_ADDRSPACE_LOW, __virtpage_alloc_ADDRSPACE_HIGH);

	if ( unlikely ( status != SUCCESS ) ) {
		syslog_printf_error("FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return _MkError(status);
	}

	/* _____________________________________________________________________________________
	 * Reserve (pre-allocate) the virtual pages that makes up the virtual address space by
	 * reserving the segments' addresses so future virtual page and memory allocations will
	 * not allocate memory that overlapps wholely or partially with those segments.
	 */
	status = __mm_addrspace_allocate_virtpage_blocks_freelist(addrspace, __sys_kmem,
																				 __sys_ARCH_BITS - PAGE_SHIFT + 1, PAGE_SHIFT);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	debug_printf_trace("Adding the virtual address range [%p, %p] to address space ‘%s’ (%p)...",
		__virtpage_alloc_ADDRSPACE_LOW, __virtpage_alloc_ADDRSPACE_HIGH, mm_addrspace_name(addrspace), addrspace);

	status = __mm_addrspace_virtpage_add_address_range(addrspace, __virtpage_alloc_ADDRSPACE_LOW, __virtpage_alloc_ADDRSPACE_HIGH, NULL);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	debug_printf_trace("Removing segments of address space ‘%s’ (%p) from its available virtual address space...",
		mm_addrspace_name(addrspace), addrspace);

	__mm_addrspace_segment_t* segs_iter = NULL;

	list_foreach(segs_iter, &addrspace->as_segments.msl_segments, mse_seglentry) {

		mm_memory_segment_t *const segment = segs_iter->mse_segment;

		if ( segment == NULL || __mm_segment_has_attributes_mask(segment, mm_segment_attribute_NotMapped) )
			continue;

		debugv_printf_trace("Removing the segment ‘%s’ (%p) vaddr [%p, %p] (size %'zu bytes) of address space ‘%s’ (%p) from its available virtual address space...",
			mm_memory_segment_name(segment), segment,
			mm_memory_segment_virtual_base_address(segment), mm_memory_segment_virtual_end_address(segment), mm_memory_segment_size(segment),
			mm_addrspace_name(addrspace), addrspace);

		/* Remove the virtual pages occupying the kernel virtual image. */
		status = __mm_addrspace_virtpage_remove_segment(addrspace, segment, NULL);

		if ( unlikely ( status != SUCCESS ) ) {
			syslog_printf_error("FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
			return _MkError(status);
		}
	}

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

	return addrspace;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : address_spaces_set_init
 * Description   : Initialize the address spaces set @pmzset with the vector of physical memory
 *                 zones @pmzvec of length @pmz_length.
 *********************************************************************************************************/

static address_spaces_set_t *
address_spaces_set_init (address_spaces_set_t* as_set, const __oca_address_space_set_construction_arguments_t *const assca)
{
	debug_printf_function_trace("as_set=%p,assca=%p", as_set, assca);

	function_precondition ( as_set != NULL );
	function_precondition ( assca != NULL );

	address_space_t	*	asevec  = assca->addrspaces_list;
	unsigned int			nr_ases = assca->nr_addrspaces;

	debug_printf_trace("as_set=%p,asevec=%p,nr_ases=%u", as_set, asevec, nr_ases);

	list_init(&as_set->asl_list);

	const memory_allocator_t *const A = (memory_allocator_of(as_set) != NULL) ? memory_allocator_of(as_set) : __sys_kmem;
	__mm_address_space_set_entry_t *const ase_list = A->allocate(A, nr_ases * sizeof(*ase_list));

	if ( unlikely ( ase_list == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	if ( nr_ases > 0 ) {
		for ( unsigned int asevec_i = 0; asevec_i < nr_ases; ++asevec_i ) {
			ase_list[asevec_i].asle_addrspace = &asevec[asevec_i];
			list_append(&as_set->asl_list, &ase_list[asevec_i], asle_entry);
		}
	}

	return as_set;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : mm_map_address_space
 * Description   : Map a given memory addrspace @addrspace into the virtual address space of of the address space @addrspace.
 *************************************************************************************************************************/

extern status_t
mm_map_address_space (address_space_t* addrspace)
{
	debug_printf_function_trace("addrspace=%p", addrspace);

	function_precondition ( addrspace != NULL );

	debug_printf_trace("Mapping the address space ‘%s’ (%p) type %s... ",
							 mm_addrspace_name(addrspace), addrspace, mm_addrspace_typename(addrspace));

	status_t status = SUCCESS;
	__mm_addrspace_segment_t* segs_iter = NULL;

	list_foreach(segs_iter, &addrspace->as_segments.msl_segments, mse_seglentry) {

		mm_memory_segment_t *const segment = segs_iter->mse_segment;

		if ( segment == NULL || __mm_segment_has_attributes_mask(segment, mm_segment_attribute_NotMapped) )
			continue;

		status = mm_map_memory_segment(segment, addrspace);

		if ( unlikely ( status != SUCCESS ) )
			break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("FAILURE: Could not map segment ‘%s’ (%p) of the address space %p of type %s !",
								 mm_memory_segment_name(segs_iter->mse_segment), segs_iter->mse_segment, addrspace, mm_addrspace_typename(addrspace));
		return status;
	}

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************************
 * Function Name : mm_unmap_address_space
 * Description   : Remove a given virtual address mapping of the given memory addrspace @addrspace from the address space @addrspace.
 *********************************************************************************************************************************/

extern status_t
mm_unmap_address_space (address_space_t* addrspace)
{
	debug_printf_function_trace("addrspace=%p", addrspace);

	function_precondition ( addrspace != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;
	__mm_addrspace_segment_t* segs_iter = NULL;

	list_foreach(segs_iter, &addrspace->as_segments.msl_segments, mse_seglentry) {

		mm_memory_segment_t *const segment = segs_iter->mse_segment;

		if ( segment == NULL || __mm_segment_has_attributes_mask(segment, mm_segment_attribute_NotMapped) )
			continue;

		status = mm_unmap_memory_segment(segment, addrspace);

		if ( unlikely ( status != SUCCESS ) )
			break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("FAILURE: Could not unmap the address space %p of type %u !", addrspace, mm_addrspace_type(addrspace));
		return status;
	}

	return SUCCESS;
}

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : add_virtpages_to_addrspace
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Add virtual pageblocks to the freelist and pagelist of address space @addrspace.
 * -----------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 *************************************************************************************************************/

static status_t
add_virtpages_to_addrspace (address_space_t *const addrspace, const mm_vpn_t base_vpn, const unsigned long nr_pages,
									 mm_virtual_pages_set_t* out_set)
{
	debug_printf_function_trace("addrspace=%p,base_vpn=%lu,nr_pages=%zu,out_set=%p", addrspace, base_vpn, nr_pages, out_set);

	function_precondition ( addrspace != NULL );

	function_precondition ( addrspace->as_vpgblk_freelist != NULL );
	function_precondition ( addrspace->as_nr_vpgfl_alignment_levels > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_block_levels > 0 );

	mm_addrspace_virtpage_freelist_t *const freelists = addrspace->as_vpgblk_freelist;

	const memory_allocator_t *const memory_allocator =
		(memory_allocator_of(addrspace) != NULL) ? memory_allocator_of(addrspace) : __sys_kmem;

	assert ( memory_allocator != NULL );
	assert ( memory_allocator->allocate != NULL );

	debug_printf_trace("Adding virtual pages to the virtual pageblocks freelist %p of addrspace ‘%s’ (%p)... ",
							 freelists, mm_addrspace_name(addrspace), addrspace);

	if ( out_set != NULL )
		list_init(&out_set->vpe_list);

#ifdef DEBUG_VERBOSE

	for ( unsigned long align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {
		for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			mm_virtpage_t* page_cursor;

			for_each_virtpage_in_pagelist_forward (page_cursor, freelist, &freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("BEFORE: fwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}

			for_each_virtpage_in_pagelist_backward (page_cursor, freelist, &freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("BEFORE: bkwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}
		}
	}

#endif /* DEBUG_VERBOSE */

	ON_FUNCTION_TRACE (unsigned long total_pages = 0);
	unsigned long total_pageblocks = 0;

	const mm_vpn_t end_vpn = base_vpn + nr_pages - 1;	/* nr_pages > 0 */
	mm_vpn_t current_base_vpn = base_vpn;

	assert ( addrspace->as_nr_vpgfl_block_levels > 0 );

	unsigned long blk_lvl = addrspace->as_nr_vpgfl_block_levels - 1;
	unsigned long curr_nr_pages = 1ul << blk_lvl;

	assert ( curr_nr_pages > 0 );

	while ( (current_base_vpn + (curr_nr_pages - 1)) > end_vpn )
		curr_nr_pages = 1ul << --blk_lvl;

	while ( current_base_vpn <= end_vpn ) {

		debugv_printf_trace("Adding the virtual pageblock (vpn=%lu,virtaddr=%p,blk_lvl=%u,nr_pages=%'lu) to the addrspace ‘%s’ (%p)... ",
								  current_base_vpn, mm_virtaddr_of_vpn(current_base_vpn), blk_lvl, curr_nr_pages, mm_addrspace_name(addrspace), addrspace);

		/* Allocate a virtual pageblock descriptor for the current virtpageblock. */
		mm_virtpage_t *const virtpageblock = memory_allocator->allocate(memory_allocator, sizeof(*virtpageblock));

		if ( unlikely ( virtpageblock == NULL ) ) {
			debug_printf_trace("FAILURE: Could not add the virtual pageblock (vpn=%lu,virtaddr=%p,nr_pages=%'lu) to the addrspace ‘%s’ (%p) ! ",
									 current_base_vpn, mm_virtaddr_of_vpn(current_base_vpn), curr_nr_pages, mm_addrspace_name(addrspace), addrspace);
			return __sys_Status_ERROR_Out_Of_Memory;
		}

		virtpageblock->physical_backend			= NULL;
		virtpageblock->virtual_address.address	= mm_virtaddr_of_vpn(current_base_vpn);
		virtpageblock->address_space				= addrspace;

		mm_virtpage_pagelist_init(&virtpageblock->pagelist);
		mm_virtpage_pagelist_init(&virtpageblock->freelist);

		assert ( mm_virtpage_is_valid(virtpageblock) );
		assert ( mm_virtpage_vpn(virtpageblock) == current_base_vpn );
		assert ( mm_virtpage_pagelist_is_empty(&virtpageblock->pagelist) );
		assert ( mm_virtpage_pagelist_is_empty(&virtpageblock->freelist) );

		unsigned int blk_lvl = addrspace->as_nr_vpgfl_block_levels - 1;

		while ( blk_lvl > 0 ) {
			if ( (current_base_vpn + (1ul << blk_lvl)) <= end_vpn ) break;
			blk_lvl--;
		}

		const unsigned int align_lvl = mm_virtpageblock_alignment_level_adjusted(virtpageblock, addrspace);

		assert ( align_lvl < addrspace->as_nr_vpgfl_alignment_levels );
		assert ( blk_lvl < addrspace->as_nr_vpgfl_block_levels );

		mm_addrspace_pagelist_t *const selected_freelist = &freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl];

		debug_printf_trace("Init virtual page blocks freelist %p of addrspace ‘%s’ (%p): pg_vpns=[%lu,%lu] -> nr_pages=%lu -> merged_vpn=%lu (align_level=%u,blk_level=%u)",
				freelists, mm_addrspace_name(addrspace), addrspace, current_base_vpn, end_vpn,
				1ul << blk_lvl, mm_virtpage_vpn(virtpageblock), align_lvl, blk_lvl);

		mm_virtpage_block_level(virtpageblock) = blk_lvl;
		virtpageblock->freelist.blk_level = blk_lvl;

		reference_counter_reset(mm_virtpage_refcounter(virtpageblock));
		reference_counter_init(&virtpageblock->pagelist.refcounter);

		debug_printf_trace("Adding the virtual pageblock %p to freelist %p (align_lvl=%u,blk_lvl=%u) of addrspace ‘%s’ (%p)...",
								 virtpageblock, selected_freelist, align_lvl, blk_lvl, mm_addrspace_name(addrspace), addrspace);

		/* Add @page to the blocks freelist (insert at the tail) */
		mm_addrspace_add_virtpage_to_list_tail(&virtpageblock->freelist, selected_freelist);

		freelists->free_bitmap |= (1ul << align_lvl);
		freelists->align_pagelists[align_lvl].free_bitmap |= (1ul << blk_lvl);

		current_base_vpn += (1ul << blk_lvl);
		ON_FUNCTION_TRACE (total_pages += (1ul << blk_lvl));

		total_pageblocks++;

		mm_virtpage_t* iter_virtpageblk = NULL;

		for_each_virtpage_in_pagelist_forward (iter_virtpageblk, pagelist, &addrspace->as_vpgblk_pagelist)
			if ( mm_virtpage_virtual_address(virtpageblock) < mm_virtpage_virtual_address(iter_virtpageblk) )
				break;

		/* Add @virtpagelock to the @addrspace's ordered pageblocks list.
		 */
		if ( iter_virtpageblk != NULL )
			mm_virtpage_pagelist_add(&virtpageblock->pagelist, iter_virtpageblk->pagelist.previous, &iter_virtpageblk->pagelist);
		else
			mm_virtpage_pagelist_add(&virtpageblock->pagelist, addrspace->as_vpgblk_pagelist.previous, &addrspace->as_vpgblk_pagelist);

		assert ( mm_virtpage_block_level(virtpageblock) == blk_lvl );
		assert ( reference_counter_read(mm_virtpage_refcounter(virtpageblock)) == 0 );
		assert ( reference_counter_read(&virtpageblock->pagelist.refcounter) == 1 );

		assert ( (virtpageblock->freelist.previous != &selected_freelist->list
					&& mm_virtpage_is_valid(structof(virtpageblock->freelist.previous, freelist, mm_virtpage_t)))
					|| virtpageblock->freelist.previous == &selected_freelist->list );

		assert ( (virtpageblock->freelist.next != &selected_freelist->list
					&& mm_virtpage_is_valid(structof(virtpageblock->freelist.next, freelist, mm_virtpage_t)))
					|| virtpageblock->freelist.next == &selected_freelist->list );

		assert ( selected_freelist->list.previous == &virtpageblock->freelist );
		assert ( virtpageblock->freelist.next == &selected_freelist->list );
		assert ( (mm_virtpage_pagelist_is_empty(&selected_freelist->list) && selected_freelist->list.next == &virtpageblock->freelist)
					|| !mm_virtpage_pagelist_is_empty(&selected_freelist->list) );
		assert ( (mm_virtpage_pagelist_is_empty(&selected_freelist->list) && selected_freelist->list.previous == &virtpageblock->freelist)
					|| !mm_virtpage_pagelist_is_empty(&selected_freelist->list) );

		assert ( virtpageblock->freelist.previous->next == &virtpageblock->freelist );
		assert ( virtpageblock->freelist.next->previous == &virtpageblock->freelist );

		assert ( virtpageblock->freelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( virtpageblock->freelist.__next_link_State == __mm_virtpage_link_State_Consistent );

		if ( out_set != NULL )
			__mm_virtpage_set_add(virtpageblock, out_set);

		debug_printf_trace("Added the virtual pageblock %p (virtaddr=%p,vpn=%lu,align_level=%u,blk_level=%u) to alignment level %u and block level %u of freelist %p.",
				virtpageblock, mm_virtpage_virtual_address(virtpageblock), mm_virtpage_vpn(virtpageblock),
				mm_virtpage_alignment_level(virtpageblock), mm_virtpage_block_level(virtpageblock), align_lvl, blk_lvl, selected_freelist);

	} /* while */

	addrspace->as_nr_pageblocks += total_pageblocks;

#ifdef DEBUG_VERBOSE

	for ( unsigned long align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {
		for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			mm_virtpage_t* page_cursor;

			for_each_virtpage_in_pagelist_forward (page_cursor, freelist, &freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("AFTER: fwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}

			for_each_virtpage_in_pagelist_backward (page_cursor, freelist, &freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("AFTER: bkwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}

			assert ( page_cursor->freelist.previous->next == &page_cursor->freelist );
			assert ( page_cursor->freelist.next->previous == &page_cursor->freelist );

			debug_validate_freelist(&freelists->align_pagelists[align_lvl].blk_pagelists[blk_lvl], addrspace);
		}
	}

	debug_validate_pagelist(&addrspace->as_vpgblk_pagelist, addrspace);

#endif /* DEBUG_VERBOSEE */

	function_postcondition ( !mm_virtpage_pagelist_is_empty(&addrspace->as_vpgblk_pagelist) );

	debug_printf_trace("Added %'lu new pages (%'zu bytes) of which %'lu are pageblocks to the blocks freelist of addrspace ‘%s’ (%p).",
		total_pages, total_pages * PAGE_SIZE, total_pageblocks, mm_addrspace_name(addrspace), addrspace);

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : remove_virtpages_from_addrspace
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Remove virtual pageblocks from the freelist and pagelist of address space @addrspace.
 * -----------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 *************************************************************************************************************/

static status_t
remove_virtpages_from_addrspace (address_space_t *const addrspace, const mm_vpn_t base_vpn, const unsigned long nr_pages,
											mm_virtual_pages_set_t* out_set)
{
	debug_printf_function_trace("addrspace=%p,base_vpn=%lu,nr_pages=%zu,out_set=%p",
										 addrspace, base_vpn, nr_pages, out_set);

	function_precondition ( addrspace != NULL );
	function_precondition ( nr_pages > 0 );

	const memory_allocator_t *const memory_allocator =
		(memory_allocator_of(addrspace) != NULL) ? memory_allocator_of(addrspace) : __sys_kmem;

	assert ( memory_allocator != NULL );
	assert ( memory_allocator->free != NULL );

	mm_virtpage_pagelist_t *const pagelist = &addrspace->as_vpgblk_pagelist;

	debug_printf_trace("Removing %lu pages based at %p from the virtual pageblocks pagelist %p of address space ‘%s’ (%p) - vpn:[%lu, %lu]... ",
							 nr_pages, mm_virtaddr_of_vpn(base_vpn), pagelist, mm_addrspace_name(addrspace), addrspace, base_vpn, base_vpn + nr_pages - 1);

	if ( out_set != NULL )
		list_init(&out_set->vpe_list);

#if defined DIAGNOSTICS && defined DEBUG_VERBOSE

	for ( unsigned long align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {
		for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			mm_virtpage_t* page_cursor;

			for_each_virtpage_in_pagelist_forward (page_cursor, freelist, &addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("BEFORE: fwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}

			for_each_virtpage_in_pagelist_backward (page_cursor, freelist, &addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("BEFORE: bkwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}
		}
	}

	debug_validate_pagelist(&addrspace->as_vpgblk_pagelist, addrspace);

#endif /* DIAGNOSTICS && DEBUG_VERBOSE */

	ON_FUNCTION_TRACE (unsigned long total_pages = 0);
	unsigned long total_pageblocks = 0;

	const mm_vpn_t exclude_base_vpn = base_vpn;
	const mm_vpn_t exclude_end_vpn = base_vpn + nr_pages - 1;	/* nr_pages > 0 */

	mm_virtpage_t * curr_virtpageblk, * _virtpagesav = NULL;
	unsigned long nr_pages_left = nr_pages;

	for_each_virtpage_in_pagelist_forward_mutable(curr_virtpageblk, _virtpagesav, pagelist, pagelist) {

		assert ( mm_virtpage_length(curr_virtpageblk) > 0 );

		const unsigned long current_nr_pages	= mm_virtpage_length(curr_virtpageblk);
		const mm_vpn_t current_base_vpn			= mm_virtpage_vpn(curr_virtpageblk);
		const mm_vpn_t current_end_vpn			= current_base_vpn + current_nr_pages - 1;

		/* Skip pages that does not overlap the range to be removed. */
		if ( current_end_vpn < exclude_base_vpn )
			continue;

		/* Stop when all pages that are left are beyond the end of the range (the pagelist is sorted) */
		if ( current_base_vpn > exclude_end_vpn )
			break;

		assert ( current_nr_pages > 0 );
		assert ( current_end_vpn >= current_base_vpn );

		debugv_printf_trace("Removing the virtual pageblock (vpn=%lu,virtaddr=%p,nr_pages=%'lu) from address space ‘%s’ (%p)... ",
								  current_base_vpn, mm_virtaddr_of_vpn(current_base_vpn), current_nr_pages, mm_addrspace_name(addrspace), addrspace);

		mm_virtpage_pagelist_remove(&curr_virtpageblk->pagelist);
		mm_virtpage_pagelist_remove(&curr_virtpageblk->freelist);

		mm_vpn_t new_base_vpn	= current_base_vpn;
		mm_vpn_t new_end_vpn		= current_end_vpn;

		if ( current_base_vpn < exclude_base_vpn ) {
			assert ( current_end_vpn >= exclude_base_vpn );
			new_end_vpn = exclude_base_vpn - 1;
		}
		if ( current_end_vpn > exclude_end_vpn ) {
			assert ( exclude_end_vpn >= current_base_vpn );
			new_base_vpn = exclude_end_vpn + 1;
		}

		/* Deallocate the memory used by the virtual pageblock descriptor for the current virtpageblock. */
		memory_allocator->free(memory_allocator, curr_virtpageblk), curr_virtpageblk = NULL;

		if ( new_end_vpn < new_base_vpn ) {
			add_virtpages_to_addrspace(addrspace, current_base_vpn, (new_end_vpn - current_base_vpn) + 1, out_set);
			add_virtpages_to_addrspace(addrspace, new_base_vpn, (current_end_vpn - new_base_vpn) + 1, out_set);
		} else if ( (new_base_vpn < exclude_base_vpn || new_end_vpn > exclude_end_vpn) ) {
			assert ( new_end_vpn >= new_base_vpn );
			add_virtpages_to_addrspace(addrspace, new_base_vpn, (new_end_vpn - new_base_vpn) + 1, out_set);
		}

		ON_FUNCTION_TRACE (assert ( current_nr_pages >= (new_end_vpn - current_base_vpn) + 1 ) );
		ON_FUNCTION_TRACE (total_pages += current_nr_pages - (new_end_vpn - current_base_vpn) + 1);

		total_pageblocks++;

		if ( nr_pages_left <= current_nr_pages )
			break;

		assert ( nr_pages_left >= current_nr_pages );
		nr_pages_left -= current_nr_pages;

	} /* for_each_virtpage_in_pagelist_forward_mutable */

	assert ( addrspace->as_nr_pageblocks >= total_pageblocks );
	addrspace->as_nr_pageblocks -= total_pageblocks;

#if defined DIAGNOSTICS && defined DEBUG_VERBOSE

	for ( unsigned long align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {
		for ( unsigned int blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			mm_virtpage_t* page_cursor;

			for_each_virtpage_in_pagelist_forward (page_cursor, freelist, &addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("AFTER: fwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}

			for_each_virtpage_in_pagelist_backward (page_cursor, freelist, &addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) {
				debugv_printf_trace("AFTER: bkwd: (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u)",
					page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
					mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor));
			}

			assert ( page_cursor->freelist.previous->next == &page_cursor->freelist );
			assert ( page_cursor->freelist.next->previous == &page_cursor->freelist );

			debug_validate_freelist(&addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl], addrspace);
		}
	}

	debug_validate_pagelist(&addrspace->as_vpgblk_pagelist, addrspace);

#endif /* DIAGNOSTICS && DEBUG_VERBOSE */

	debug_printf_trace("Removed %'lu pages (%'zu bytes) of which %'lu are pageblocks from the blocks freelist of addrspace ‘%s’ (%p).",
		total_pages, total_pages * PAGE_SIZE, total_pageblocks, mm_addrspace_name(addrspace), addrspace);

	return SUCCESS;
}

static void
mm_addrspace_pagelist_init (mm_addrspace_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );

	mm_virtpage_pagelist_init(&pagelist->list);

	cpuidx_t cpuidx;
	for_each_cpu_index_in_system(cpuidx) {
		__static_percpu_variable(pagelist->phase, cpuidx).pick = NULL;
		__static_percpu_variable(pagelist->phase, cpuidx).push = NULL;
	}
}

#ifdef DEBUG

extern void
__mm_addrspace_debug_validate_freelists (const address_space_t *const addrspace)
{
	debug_printf_function_trace("addrspace=%p", addrspace);

	assert ( addrspace != NULL );
	assert ( addrspace->as_vpgblk_freelist != NULL );

	debug_printf_trace("START: Validating integrity of virtual page freelists of address space ‘%s’ (%p)...",
							 mm_addrspace_name(addrspace), addrspace);

	for ( unsigned int align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {
		for ( unsigned long blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			debug_validate_freelist(&addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl], addrspace);

			const mm_virtpage_pagelist_t *const pagelist = &addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list;
			const mm_virtpage_pagelist_t *iter = pagelist->next;

			while ( iter != pagelist ) {
				for ( unsigned int i = 0; i < addrspace->as_nr_vpgfl_alignment_levels; ++i ) {
					for ( unsigned int j = 0; j < addrspace->as_nr_vpgfl_block_levels; ++j ) {
						assert ( iter != &addrspace->as_vpgblk_freelist->align_pagelists[i].blk_pagelists[j].list );
					}
				}
				iter = iter->next;
			}
		}
	}

	debug_validate_pagelist(&addrspace->as_vpgblk_pagelist, addrspace);

	debug_printf_trace("END: Finished validating integrity of virtual page freelists of address space ‘%s’ (%p)...",
							 mm_addrspace_name(addrspace), addrspace);
}

extern void
__mm_addrspace_debug_validate_freelists_init (const address_space_t *const addrspace)
{
	debug_printf_function_trace("addrspace=%p", addrspace);

	assert ( addrspace != NULL );
	assert ( addrspace->as_vpgblk_freelist != NULL );

	for ( unsigned int align_lvl = 0; align_lvl < addrspace->as_nr_vpgfl_alignment_levels; ++align_lvl ) {
		for ( unsigned long blk_lvl = 0; blk_lvl < addrspace->as_nr_vpgfl_block_levels; ++blk_lvl ) {

			debug_validate_freelist_init(&addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl], addrspace);

			const mm_virtpage_pagelist_t *const pagelist = &addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list;
			const mm_virtpage_pagelist_t *iter = pagelist->next;

			while ( iter != pagelist ) {
				for ( unsigned int i = 0; i < addrspace->as_nr_vpgfl_alignment_levels; ++i ) {
					for ( unsigned int j = 0; j < addrspace->as_nr_vpgfl_block_levels; ++j ) {
						assert ( iter != &addrspace->as_vpgblk_freelist->align_pagelists[i].blk_pagelists[j].list );
					}
				}
				iter = iter->next;
			}
		}
	}

	debug_validate_pagelist_init(&addrspace->as_vpgblk_pagelist, addrspace);
}

static void
debug_validate_freelist (const mm_addrspace_pagelist_t *const freelist, const address_space_t *const addrspace)
{
	debug_printf_function_trace("freelist=%p,addrspace=%p", freelist, addrspace);

	function_precondition ( freelist != NULL );
	function_precondition ( addrspace != NULL );

	if ( mm_virtpageblklist_is_empty(&freelist->list) ) {
		debug_printf_trace("The freelist %p of address space ‘%s’ (%p) is empty -> skipping.",
								 freelist, mm_addrspace_name(addrspace), addrspace);
		return;
	}

	debug_printf_trace("Validating integrity of freelist %p of address space ‘%s’ (%p)...",
							 freelist, mm_addrspace_name(addrspace), addrspace);

	const mm_virtpage_t* page;
	unsigned long idx = 0;

	const unsigned int align_lvl = mm_virtpageblock_alignment_level_adjusted(mm_virtpageblock_freelist_head(&freelist->list), addrspace);
	const unsigned int blk_lvl = mm_virtpageblock_blklevel(mm_virtpageblock_freelist_head(&freelist->list));

	assert ( mm_virtpageblock_alignment_level_adjusted(mm_virtpageblock_freelist_tail(&freelist->list), addrspace) == align_lvl );
	assert ( mm_virtpageblock_blklevel(mm_virtpageblock_freelist_tail(&freelist->list)) == blk_lvl );

	assert ( freelist->list.next->previous == freelist->list.previous->next );
	assert ( freelist->list.next->previous == &freelist->list );

	for_each_virtpage_in_pagelist_forward (page, freelist, &freelist->list) {

		debugv_printf_trace("fwd: (idx=%lu) page=(%p,vpn=%lu,virtaddr=%p,blk_level=%u,refcount=%lu)",
			idx, page, mm_virtpage_vpn(page), mm_virtpage_virtual_address(page), mm_virtpage_block_level(page),
			reference_counter_read(mm_virtpage_refcounter(page)));

		assert ( mm_virtpage_is_valid(page) );
		assert ( mm_virtpage_alignment_level_adjusted(page, addrspace) == align_lvl );
		assert ( mm_virtpage_block_level(page) == blk_lvl );
		assert ( mm_virtpage_address_space(page) == addrspace );

		const mm_virtpage_t *const previous = structof(page->freelist.previous, freelist, mm_virtpage_t);
		const mm_virtpage_t *const next = structof(page->freelist.next, freelist, mm_virtpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( mm_virtpage_length(page) > 0 );
		assert ( page->virtual_address.address < page->virtual_address.address + mm_virtpage_length(page) );

		assert ( (page->freelist.previous != &freelist->list && mm_virtpage_is_valid(previous))
					|| page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list && mm_virtpage_is_valid(next))
					|| page->freelist.next == &freelist->list );

		if ( page->freelist.previous != &freelist->list ) {
			debugv_printf_trace("fwd: (idx=%lu) previous_page=(%p,addrspace=‘%s’(%p),vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
				idx, previous, mm_addrspace_name(mm_virtpage_address_space(previous)), mm_virtpage_address_space(previous),
				mm_virtpage_vpn(previous), mm_virtpage_virtual_address(previous),
				mm_virtpage_alignment_level(previous), mm_virtpage_block_level(previous),
				reference_counter_read(mm_virtpage_refcounter(previous)));
		}

		if ( page->freelist.next != &freelist->list ) {
			debugv_printf_trace("fwd: (idx=%lu) next_page=(virtpage=%p,addrspace=‘%s’(%p),vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
				idx, next, mm_addrspace_name(mm_virtpage_address_space(next)), mm_virtpage_address_space(next),
				mm_virtpage_vpn(next), mm_virtpage_virtual_address(next),
				mm_virtpage_alignment_level(next), mm_virtpage_block_level(next),
				reference_counter_read(mm_virtpage_refcounter(next)));
		}

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( page->freelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__link_State == __mm_virtpage_link_State_Consistent );

		idx++;
	}

	for_each_virtpage_in_pagelist_backward (page, freelist, &freelist->list) {

		debugv_printf_trace("bkwd: (idx=%lu) page=(%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
			idx, page, mm_virtpage_vpn(page), mm_virtpage_virtual_address(page),
			mm_virtpage_alignment_level(page), mm_virtpage_block_level(page), reference_counter_read(mm_virtpage_refcounter(page)));

		assert ( mm_virtpage_is_valid(page) );
		assert ( mm_virtpage_alignment_level_adjusted(page, addrspace) == align_lvl );
		assert ( mm_virtpage_block_level(page) == blk_lvl );
		assert ( mm_virtpage_address_space(page) == addrspace );

		const mm_virtpage_t *const previous = structof(page->freelist.previous, freelist, mm_virtpage_t);
		const mm_virtpage_t *const next = structof(page->freelist.next, freelist, mm_virtpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( (page->freelist.previous != &freelist->list && mm_virtpage_is_valid(previous))
					|| page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list && mm_virtpage_is_valid(next))
					|| page->freelist.next == &freelist->list );

		if ( page->freelist.previous != &freelist->list ) {
			debugv_printf_trace("bkwd: (idx=%lu) previous_page=(%p,addrspace=‘%s’(%p),vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
				idx, previous, mm_addrspace_name(mm_virtpage_address_space(previous)), mm_virtpage_address_space(previous),
				mm_virtpage_vpn(previous), mm_virtpage_virtual_address(previous),
				mm_virtpage_alignment_level(previous), mm_virtpage_block_level(previous),
				reference_counter_read(mm_virtpage_refcounter(previous)));
		}

		if ( page->freelist.next != &freelist->list ) {
			debugv_printf_trace("bkwd: (idx=%lu) next_page=(virtpage=%p,addrspace=‘%s’(%p),vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
				idx, next, mm_addrspace_name(mm_virtpage_address_space(next)), mm_virtpage_address_space(next),
				mm_virtpage_vpn(next), mm_virtpage_virtual_address(next),
				mm_virtpage_alignment_level(next), mm_virtpage_block_level(next),
				reference_counter_read(mm_virtpage_refcounter(next)));
		}

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( page->freelist.__link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_virtpage_link_State_Consistent );

		idx--;
	}
}

static void
debug_validate_freelist_init (const mm_addrspace_pagelist_t *const freelist, const address_space_t *const addrspace)
{
	debug_validate_freelist(freelist, addrspace);

	const unsigned int align_lvl = mm_virtpage_alignment_level_adjusted(mm_virtpageblock_freelist_head(&freelist->list), addrspace);
	const unsigned int blk_lvl = mm_virtpageblock_blklevel(mm_virtpageblock_freelist_head(&freelist->list));

	const mm_virtpage_t* page;

	for_each_virtpage_in_pagelist_forward (page, freelist, &freelist->list) {

		assert ( mm_virtpage_is_valid(page) );
		assert ( mm_virtpage_alignment_level_adjusted(page, addrspace) == align_lvl );
		assert ( mm_virtpage_block_level(page) == blk_lvl );
		assert ( mm_virtpage_address_space(page) == addrspace );

		const mm_virtpage_t *const previous = structof(page->freelist.previous, freelist, mm_virtpage_t);
		const mm_virtpage_t *const next = structof(page->freelist.next, freelist, mm_virtpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( mm_virtpage_length(page) > 0 );
		assert ( page->virtual_address.address < page->virtual_address.address + mm_virtpage_length(page) );

		assert ( (page->freelist.previous != &freelist->list && mm_virtpage_is_valid(previous))
					|| page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list && mm_virtpage_is_valid(next))
					|| page->freelist.next == &freelist->list );

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_virtpage_refcounter(page)) == 0 );
		assert ( reference_counter_read(&page->pagelist.refcounter) == 1 );

		assert ( page->freelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__link_State == __mm_virtpage_link_State_Consistent );
	}

	for_each_virtpage_in_pagelist_backward (page, freelist, &freelist->list) {

		assert ( mm_virtpage_is_valid(page) );
		assert ( mm_virtpage_alignment_level_adjusted(page, addrspace) == align_lvl );
		assert ( mm_virtpage_block_level(page) == blk_lvl );
		assert ( mm_virtpage_address_space(page) == addrspace );

		const mm_virtpage_t *const previous = structof(page->freelist.previous, freelist, mm_virtpage_t);
		const mm_virtpage_t *const next = structof(page->freelist.next, freelist, mm_virtpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( (page->freelist.previous != &freelist->list && mm_virtpage_is_valid(previous))
					|| page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list && mm_virtpage_is_valid(next))
					|| page->freelist.next == &freelist->list );

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_virtpage_refcounter(page)) == 0 );
		assert ( reference_counter_read(&page->pagelist.refcounter) == 1 );

		assert ( page->freelist.__link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_virtpage_link_State_Consistent );
	}
}

static void
debug_validate_pagelist (const mm_virtpage_pagelist_t *const pagelist, const address_space_t *const addrspace)
{
	debug_printf_function_trace("pagelist=%p,addrspace=%p", pagelist, addrspace);

	function_precondition ( pagelist != NULL );
	function_precondition ( addrspace != NULL );

	if ( mm_virtpageblklist_is_empty(pagelist) ) {
		debug_printf_trace("The pagelist %p of address space ‘%s’ (%p) is empty -> skipping.",
								 pagelist, mm_addrspace_name(addrspace), addrspace);
		return;
	}

	debug_printf_trace("Validating integrity of pagelist %p of address space ‘%s’ (%p)...",
							 pagelist, mm_addrspace_name(addrspace), addrspace);

	const mm_virtpage_t* page_cursor;
	unsigned long idx = 0;

	for_each_virtpage_in_pagelist_forward (page_cursor, pagelist, &addrspace->as_vpgblk_pagelist) {

		debugv_printf_trace("fwd: (idx=%lu) page_cursor=(%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
			idx, page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
			mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor),
			reference_counter_read(mm_virtpage_refcounter(page_cursor)));

		assert ( mm_virtpageblock_alignment_level_adjusted(page_cursor, addrspace) < addrspace->as_nr_vpgfl_alignment_levels );
		assert ( mm_virtpageblock_blklevel(page_cursor) < addrspace->as_nr_vpgfl_block_levels );

		assert ( page_cursor->pagelist.previous != NULL );
		assert ( page_cursor->pagelist.next != NULL );

		assert ( page_cursor->pagelist.previous->next == &page_cursor->pagelist );
		assert ( page_cursor->pagelist.next->previous == page_cursor->pagelist.previous->next );

		assert ( page_cursor->pagelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__next_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__link_State == __mm_virtpage_link_State_Consistent );

		const mm_virtpage_t *const previous = structof(page_cursor->pagelist.previous, pagelist, mm_virtpage_t);
		const mm_virtpage_t *const next = structof(page_cursor->pagelist.next, pagelist, mm_virtpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		if ( page_cursor->pagelist.previous !=  &addrspace->as_vpgblk_pagelist ) {
			debugv_printf_trace("fwd: (idx=%lu) previous_page=(%p,addrspace=‘%s’(%p),vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
				idx, previous, mm_addrspace_name(mm_virtpage_address_space(previous)), mm_virtpage_address_space(previous),
					mm_virtpage_vpn(previous), mm_virtpage_virtual_address(previous),
					mm_virtpage_alignment_level(previous), mm_virtpage_block_level(previous), reference_counter_read(mm_virtpage_refcounter(previous)));
			assert ( mm_virtpage_length(previous) > 0 );
			assert ( mm_virtpage_is_valid(previous) );
			assert ( previous->virtual_address.address < page_cursor->virtual_address.address );
			assert ( previous->virtual_address.address + mm_virtpage_length(previous) <= page_cursor->virtual_address.address );
			assert ( previous->virtual_address.address + mm_virtpage_length(previous) > previous->virtual_address.address );
		}

		if ( page_cursor->pagelist.next != &addrspace->as_vpgblk_pagelist ) {
			debugv_printf_trace("fwd: (idx=%lu) next_page=(%p,addrspace=‘%s’(%p)," "vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
				idx, next, mm_addrspace_name(mm_virtpage_address_space(next)), mm_virtpage_address_space(next),
				mm_virtpage_vpn(next), mm_virtpage_virtual_address(next),
				mm_virtpage_alignment_level(next), mm_virtpage_block_level(next), reference_counter_read(mm_virtpage_refcounter(next)));
			assert ( mm_virtpage_length(next) > 0 );
			assert ( mm_virtpage_is_valid(next) );
			assert ( next->virtual_address.address >= page_cursor->virtual_address.address + mm_virtpage_length(page_cursor) );
			assert ( next->virtual_address.address + mm_virtpage_length(next) > next->virtual_address.address );
		}

		assert ( 	((page_cursor->pagelist.previous != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist))
						 + mm_virtpage_size(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist)) <= mm_virtpage_virtual_address(page_cursor)))
					|| (page_cursor->pagelist.previous == &addrspace->as_vpgblk_pagelist) );

		assert ( 	((page_cursor->pagelist.next != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.next, pagelist))
						 >= mm_virtpage_virtual_address(page_cursor) + mm_virtpage_size(page_cursor)))
					|| (page_cursor->pagelist.next == &addrspace->as_vpgblk_pagelist) );

		idx++;
	}

	for_each_virtpage_in_pagelist_backward (page_cursor, pagelist, &addrspace->as_vpgblk_pagelist) {

		debugv_printf_trace("bkwd: (idx=%lu) (page=%p,vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu)",
			idx, page_cursor, mm_virtpage_vpn(page_cursor), mm_virtpage_virtual_address(page_cursor),
			mm_virtpage_alignment_level(page_cursor), mm_virtpage_block_level(page_cursor),
			reference_counter_read(mm_virtpage_refcounter(page_cursor)));

		assert ( mm_virtpageblock_alignment_level_adjusted(page_cursor, addrspace) < addrspace->as_nr_vpgfl_alignment_levels );
		assert ( mm_virtpageblock_blklevel(page_cursor) < addrspace->as_nr_vpgfl_block_levels );

		assert ( page_cursor->pagelist.previous != NULL );
		assert ( page_cursor->pagelist.next != NULL );

		assert ( page_cursor->pagelist.previous->next == &page_cursor->pagelist );
		assert ( page_cursor->pagelist.next->previous == page_cursor->pagelist.previous->next );

		assert ( page_cursor->pagelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__next_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__link_State == __mm_virtpage_link_State_Consistent );

		assert ( 	((page_cursor->pagelist.previous != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist))
						 + mm_virtpage_size(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist)) <= mm_virtpage_virtual_address(page_cursor)))
					|| (page_cursor->pagelist.previous == &addrspace->as_vpgblk_pagelist) );

		assert ( 	((page_cursor->pagelist.next != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.next, pagelist))
						 >= mm_virtpage_virtual_address(page_cursor) + mm_virtpage_size(page_cursor)))
					|| (page_cursor->pagelist.next == &addrspace->as_vpgblk_pagelist) );

		idx--;
	}
}

static void
debug_validate_pagelist_init (const mm_virtpage_pagelist_t *const pagelist, const address_space_t *const addrspace)
{
	debug_printf_function_trace("pagelist=%p,addrspace=%p", pagelist, addrspace);

	function_precondition ( pagelist != NULL );
	function_precondition ( addrspace != NULL );

	debug_validate_pagelist (pagelist, addrspace);

	const mm_virtpage_t* page_cursor;

	for_each_virtpage_in_pagelist_forward (page_cursor, pagelist, &addrspace->as_vpgblk_pagelist) {

		assert ( mm_virtpageblock_alignment_level_adjusted(page_cursor, addrspace) < addrspace->as_nr_vpgfl_alignment_levels );
		assert ( mm_virtpageblock_blklevel(page_cursor) < addrspace->as_nr_vpgfl_block_levels );

		assert ( page_cursor->pagelist.previous != NULL );
		assert ( page_cursor->pagelist.next != NULL );

		assert ( reference_counter_read(mm_virtpage_refcounter(page_cursor)) == 0 );
		assert ( reference_counter_read(&page_cursor->pagelist.refcounter) == 1 );

		assert ( page_cursor->pagelist.previous->next == &page_cursor->pagelist );
		assert ( page_cursor->pagelist.next->previous == page_cursor->pagelist.previous->next );

		assert ( page_cursor->pagelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__next_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__link_State == __mm_virtpage_link_State_Consistent );

		const mm_virtpage_t *const previous = structof(page_cursor->pagelist.previous, pagelist, mm_virtpage_t);
		const mm_virtpage_t *const next = structof(page_cursor->pagelist.next, pagelist, mm_virtpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		if ( page_cursor->pagelist.previous !=  &addrspace->as_vpgblk_pagelist ) {
			assert ( mm_virtpage_length(previous) > 0 );
			assert ( mm_virtpage_is_valid(previous) );
			assert ( previous->virtual_address.address < page_cursor->virtual_address.address );
			assert ( previous->virtual_address.address + mm_virtpage_length(previous) <= page_cursor->virtual_address.address );
			assert ( previous->virtual_address.address + mm_virtpage_length(previous) > previous->virtual_address.address );
		}

		if ( page_cursor->pagelist.next != &addrspace->as_vpgblk_pagelist ) {
			assert ( mm_virtpage_length(next) > 0 );
			assert ( mm_virtpage_is_valid(next) );
			assert ( next->virtual_address.address >= page_cursor->virtual_address.address + mm_virtpage_length(page_cursor) );
			assert ( next->virtual_address.address + mm_virtpage_length(next) > next->virtual_address.address );
		}

		assert ( 	((page_cursor->pagelist.previous != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist))
						 + mm_virtpage_size(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist)) <= mm_virtpage_virtual_address(page_cursor)))
					|| (page_cursor->pagelist.previous == &addrspace->as_vpgblk_pagelist) );

		assert ( 	((page_cursor->pagelist.next != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.next, pagelist))
						 >= mm_virtpage_virtual_address(page_cursor) + mm_virtpage_size(page_cursor)))
					|| (page_cursor->pagelist.next == &addrspace->as_vpgblk_pagelist) );
	}

	for_each_virtpage_in_pagelist_backward (page_cursor, pagelist, &addrspace->as_vpgblk_pagelist) {

		assert ( mm_virtpageblock_alignment_level_adjusted(page_cursor, addrspace) < addrspace->as_nr_vpgfl_alignment_levels );
		assert ( mm_virtpageblock_blklevel(page_cursor) < addrspace->as_nr_vpgfl_block_levels );

		assert ( page_cursor->pagelist.previous != NULL );
		assert ( page_cursor->pagelist.next != NULL );

		assert ( page_cursor->pagelist.previous->next == &page_cursor->pagelist );
		assert ( page_cursor->pagelist.next->previous == page_cursor->pagelist.previous->next );

		assert ( reference_counter_read(mm_virtpage_refcounter(page_cursor)) == 0 );
		assert ( reference_counter_read(&page_cursor->pagelist.refcounter) == 1 );

		assert ( page_cursor->pagelist.__previous_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__next_link_State == __mm_virtpage_link_State_Consistent );
		assert ( page_cursor->pagelist.__link_State == __mm_virtpage_link_State_Consistent );

		assert ( 	((page_cursor->pagelist.previous != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist))
						 + mm_virtpage_size(mm_virtpage_pagelist_pageof(page_cursor->pagelist.previous, pagelist)) <= mm_virtpage_virtual_address(page_cursor)))
					|| (page_cursor->pagelist.previous == &addrspace->as_vpgblk_pagelist) );

		assert ( 	((page_cursor->pagelist.next != &addrspace->as_vpgblk_pagelist)
					&& (mm_virtpage_virtual_address(mm_virtpage_pagelist_pageof(page_cursor->pagelist.next, pagelist))
						 >= mm_virtpage_virtual_address(page_cursor) + mm_virtpage_size(page_cursor)))
					|| (page_cursor->pagelist.next == &addrspace->as_vpgblk_pagelist) );
	}
}

#endif /* DEBUG */

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : address_space_constructor (address_space::constructor)
 * Description   : This is the constructor function for the class address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the address_space class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed address_space.
 *                 @parent - The parent of the constructed address_space or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the address_space.
 * Return        : A pointer to the newly initialized address_space.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed address_spaces, therefore the memory for the address_space (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
address_space_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	address_space_t *const self_address_space = self;
	const __oca_address_space_construction_arguments_t *const asca =
		(__oca_address_space_construction_arguments_t *) vargs;

	function_precondition ( asca != NULL );

	/* construction of the address_space's part of the object */
	return address_space_init (self_address_space, asca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : address_space_destructor (address_space::destructor)
 * Description   : This is the destructor function for the class address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the address_space class to be destroyed.
 * Return        : A pointer to a constructed address_space (address_space whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
address_space_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(address_space_t*,self) != &_AddressSpaceClass_ );
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : address_spaces_set_constructor (address_spaces_set_t::constructor)
 * Description   : This is the constructor function for the class address_spaces_set_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the address_space_t class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed physmemory_zone.
 *                 @parent - The parent of the constructed physmemory_zone or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the physmemory_zone.
 * Return        : A pointer to the newly initialized physmemory_zone.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed physmemory_zones, therefore the memory for the physmemory_zone (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
address_spaces_set_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );

	address_spaces_set_t *const self_asl = self;
	const __oca_address_space_set_construction_arguments_t *const assca =
		(__oca_address_space_set_construction_arguments_t *) vargs;

	function_precondition ( assca != NULL );

	return address_spaces_set_init(self_asl, assca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : address_spaces_set_destructor (address_spaces_set_t::destructor)
 * Description   : This is the destructor function for the class address_spaces_set_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the address_space_t class to be destroyed.
 * Return        : A pointer to a constructed physmemory_zone (physmemory_zone whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
address_spaces_set_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(object*,self) != &_AddressSpacesListClass_);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
