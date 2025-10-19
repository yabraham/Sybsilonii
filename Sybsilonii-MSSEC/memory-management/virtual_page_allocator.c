
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/virtual_page_allocator.c                                      **
 **  Description: This is the implementation of the buddy virtual page allocator that provides    **
 **               the kernel with virtual page allocation services and is based on the binary     **
 **               buddy algorithm.(*)                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The binary buddy memory allocator is a memory allocation algorithm that divides memory into  **
 **  blocks in powers of 2 in attempt to satisfy memory requests in a best-fit way to eliminate   **
 **  external memory fragmentation. The buddy memory allocator has two fundamental operations of  **
 **  splitting and coalescing of memory blocks.                                                   **
 **                                                                                               **
 **  Every memory block in this system has a level, where the level is an integer ranging from 0  **
 **  to an upper limit of the associated an address space. The size of a block of level 0 is      **
 **  PAGE_SIZE bytes and at level n is 2n x PAGE_SIZE bytes, so that the blocks are exactly twice **
 **  the size of blocks that are one level lower. The method of power-of-two block sizes make     **
 **  address computation simple, because all buddies are aligned on memory address boundaries     **
 **  that are powers of two. When a larger block is  split it is divided into two smaller blocks, **
 **  and each smaller block becomes a unique buddy to the other. A split block can only be merged **
 **  with its unique buddy block, which then reforms the larger block they were split from.       **
 **                                                                                               **
 **  The page allocator keeps a table of freelists which are linked lists of fixed block sizes    **
 **  that are readily available for allocation.                                                   **
 **                                                                                               **
 **    blktable:                                freelists:                                        **
 **                                                                                               **
 **    _________               /---> Level n List Head                /---> Level n List Tail     **
 **   |         |              |                                      |                           **
 **   |nr_levels|-----> [a0,2^nr_levels) [a1,2^nr_levels) ... (ai,2^nr_levels)                    **
 **   |    .    |              ^____________________________________^  (LnHead.prev==LnTail.next) **
 **   |    .    |                                                                                 **
 **   |    .    |           /---> L2 Head              /---> L2 Tail                              **
 **   |    .    |           |            /--> L1 Head  |                            /--> L1 Tail  **
 **   |    .    |           |            |             |                            |             **
 **   |    2    |-----> [b0,b0+4]  ... ..| ... ... (bi,bi+4]                        |             **
 **   |         |           ^__________________________^ (L2Head.prev=L2Tail.next)  |             **
 **   |    1    |-----------------> [c0,c0+2] ... ... ... ... ...  (ci,c1+2] -------/             **
 **   |         |                       ^____________________________^ (L1Head.prev==L1Tail.next) **
 **   |         |             V--------------------------V (Ln0Head.prev==L0Head.next)            **
 **   |    0    |--------> [d0,d0+1] ... ... ... ... (di,d1+1]                                    **
 **   |_________|             |                          |                                        **
 **                           \--> L0 Head               \--> L0 Tail                             **
 **                                                                                               **
 ** The virtual page allocator provides two fundamental operations to support dynamic memory      **
 ** allocation:                                                                                   **
 **                                                                                               **
 ** 1. Allocate (sz): Find a free block of size (sz), possibly splitting larger blocks that can   **
 **    be used to satisfy the allocation, mark it as allocated (not-free) and returns a pointer   **
 **    to it.                                                                                     **
 ** 2. Deallocate(ptr): Return the pageblock pointed to by @ptr back to the list of available     **
 **    pages at the correct level (depending on the size of the pageblock), possibly merging it   **
 **    with other pageblocks producing even larger pageblocks. Finally marking it as free.        **
 **                                                                                               **
 **  The advantage of buddy systems is that the buddy of a block being freed can be quickly found **
 **  by a simple address arithmetics.                                                             **
 **  There still exists the problem of internal fragmentation which is handled by layering a pool **
 **  allocator on top of the page allocator - see `mm_memory_pool.c' and `mm_objects_pool.c'.     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  (*) The buddy allocator was invented in 1963 by Harry Markovitz (according to Donald Knuth)  **
 **  and was first described by Kenneth C. Knowlton in 1965:                                      **
 **                                                                                               **
 **    Kenneth C. Knowlton. "A Fast storage allocator."                                           **
 **    Communications of the ACM, 8(10):623-625, Oct 1965.                                        **
 **                                                                                               **
 **    Kenneth C. Knowlton. "A programmer's description of L6."                                   **
 **    Communications of the ACM, 9(8):616-625, Aug. 1966.                                        **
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
#include <string.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_virtual_page_descriptor.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_percpu_memory.h>
#include <memory-management/translation.h>
#include <synchronization/memory_barriers.h>
#include <system.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <utilities/function_macros.h>
#include <utilities/compare_exchange.h>
#include <utilities/alignment.h>
#include <utilities/ilog2.h>
#include <machine/processor.h>
#ifdef DEBUG
#	include <kernel/kernel_address_space.h>
#endif /* DEBUG */
#include <debug/debug_trace_print.h>
#include <stacktrace.h>
#include <debugging.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

#define DEBUG_LOG_PREFIX	"MM:virtpage_allocator"

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                     _                                                       //
 //  |  Helper function prototypes (public)  |                                                      //
 //  V                                       V                                                      //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern __mm_page_pending_op_descriptor_t* __mm_page_commit_foreign_pending_operation
	(__mm_page_pagelist_t* head, __mm_page_pagelist_t* pagelist, __mm_page_pending_op_descriptor_t* op_desc);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static mm_virtpage_pagelist_t* __push_virtpage_to_pagelist (mm_virtpage_pagelist_t* virtpage, mm_addrspace_pagelist_t* pagelist);
static mm_virtpage_pagelist_t* __pick_virtpage_from_pagelist (mm_addrspace_pagelist_t* pagelist);
static void __remove_virtpage_from_its_pagelist (mm_virtpage_pagelist_t* virtpage);
#define __remove_virtpage_from_its_freelist(_virtpage) __remove_virtpage_from_its_pagelist(_virtpage)

static bool __return_virtpage_to_freelist (mm_virtpage_t* page);

static mm_virtpage_t* process_allocated_virtpageblock
	(mm_virtpage_t* pageblock, unsigned long nr_required_pages, mm_addrspace_virtpage_freelist_t* freelist, const memory_allocator_t* memory_allocator);

static inline mm_virtpage_t *
	coalesce_virtpage_buddies_into_virtpageblock (mm_virtpage_t *const page, mm_virtpage_t *const buddy, const memory_allocator_t* const memory_allocator);

static mm_virtpage_t * split_virtpageblock (mm_virtpage_t* pageblock, unsigned int* new_levelp, const memory_allocator_t* memory_allocator);

static inline bool test_virtpages_can_be_buddies (const mm_virtpage_t* page1, const mm_virtpage_t* page2);

static mm_virtpage_t * __virtpage_allocate_virtpageblk_fastpath
	(address_space_t* addrspace, mm_addrspace_virtpage_freelist_t* freelist, unsigned long nr_virtpages, unsigned long alignment,
	 unsigned int* out_alignidxp, unsigned int* out_level);

static mm_virtpage_t * __virtpage_allocate_virtpageblk_slowpath
	(address_space_t* addrspace, mm_addrspace_virtpage_freelist_t* freelist, unsigned long nr_virtpages,
	 unsigned int* alignment, unsigned int* block_level);

static mm_virtpage_t * __virtpage_allocate_virtpageblk_fastpath_at
	(address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_virtpages);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __mm_virtual_page_allocator_initialize
 * -------------------------------------------------------------------------------------------------------
 * Description   : Initialize the virtual page allocator to be managed by the @addrspace address space
 *                 allocator and prepare it for memory allocations and deallocations.
 * Return        : Status (SUCCESS - if initialization completed successfully).
 *********************************************************************************************************/

extern status_t
__mm_virtual_page_allocator_initialize (address_space_t *const addrspace, virt_addr_t min_vaddr, virt_addr_t max_vaddr)
{
	debug_printf_function_trace("addrspace=%p,min_vaddr=0x%lx,max_vaddr=0x%lx", addrspace, min_vaddr, max_vaddr);
	function_precondition ( addrspace != NULL );
	function_precondition ( max_vaddr > min_vaddr );
	return SUCCESS;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __virtpage_allocate_aligned
 * Description   : Allocate @nr_virtpages virtual pages from the virtual address space @addrspace aligned
 *                 at @alignment * PAGE_SIZE boundary.
 * -------------------------------------------------------------------------------------------------------
 * Return        : Pointer to the page descriptor of the first page allocated or NULL if out of memory.
 *******************************************************************************************************/

extern mm_virtpage_t *
__virtpage_allocate_aligned (address_space_t *const addrspace, unsigned long nr_virtpages, unsigned long alignment)
{
	debug_printf_function_trace("addrspace=%p,nr_virtpages=%lu,alignment=%lu", addrspace, nr_virtpages, alignment);

	function_precondition ( addrspace != NULL );
	function_precondition ( alignment > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_block_levels > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_alignment_levels > 0 );
	function_precondition ( addrspace->as_vpgblk_freelist != NULL );

	if ( unlikely ( !is_power_of_2(alignment) || nr_virtpages == 0 ) )
		return NULL;

	unsigned int blk_lvl = 0;
	unsigned int align_lvl = 0;

	mm_virtpage_t* page = NULL;

	if ( !is_power_of_2(nr_virtpages) )
		nr_virtpages = 1ul << (fls(nr_virtpages) + 1);

	debug_printf_trace("Allocating %'lu page(s) from the addrspace ‘%s’ (%p) aligned at %lu pages (%'lu bytes)... ",
		nr_virtpages, mm_addrspace_name(addrspace), addrspace, alignment, alignment * PAGE_SIZE);

	if ( is_power_of_2(nr_virtpages) ) {
		page = __virtpage_allocate_virtpageblk_fastpath(addrspace, addrspace->as_vpgblk_freelist, nr_virtpages, alignment, &align_lvl, &blk_lvl);
		if ( unlikely ( page == NULL ) )
			page = __virtpage_allocate_virtpageblk_slowpath(addrspace, addrspace->as_vpgblk_freelist, nr_virtpages, &align_lvl, &blk_lvl);
	} else {
		page = __virtpage_allocate_virtpageblk_slowpath(addrspace, addrspace->as_vpgblk_freelist, nr_virtpages, &align_lvl, &blk_lvl);
	}

	if ( unlikely ( page == NULL ) ) {
		debug_printf_trace("FAILURE! Could not allocate %'lu virtual page(s) aligned at %u page boundrary "
			"from the addrspace ‘%s’ (%p): Out of free virtual pages of the required alignment and level.",
			nr_virtpages, alignment, mm_addrspace_name(addrspace), addrspace);
		return NULL;
	}

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	function_postcondition ( mm_virtpage_is_valid(page) );
	function_postcondition ( mm_virtpageblock_length(page) >= nr_virtpages );
	function_postcondition ( debug_virtpage_validate_pagelist(&page->pagelist) );
	function_postcondition ( (page->freelist.previous != &page->freelist && page->freelist.previous->next != &page->freelist)
									|| (page->freelist.previous == &page->freelist) );
	function_postcondition ( (page->freelist.next != &page->freelist && page->freelist.next->previous != &page->freelist)
									|| (page->freelist.next == &page->freelist) );

	debug_printf_trace("SUCCESS: (cpu%u) Allocated %'lu (requested %'lu) virtual aligned pageblock at %p (vpn=%lu,virtaddr=%p,blk_lvl=%u,nr_virtpages=%lu,refcount=%lu) aligned at %u page boundary from block level %u of addrspace ‘%s’ (%p).",
		__sys_current_cpu_index, mm_virtpageblock_length(page), nr_virtpages,
		page, mm_virtpage_vpn(page), mm_virtpage_virtual_address(page), mm_virtpage_block_level(page), mm_virtpageblock_length(page),
		reference_counter_read(mm_virtpage_refcounter(page)), align_lvl, blk_lvl, mm_addrspace_name(addrspace), addrspace);

	return page;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __virtpage_allocate_aligned_quick
 * Description   : Allocate @nr_virtpages vitrual pages from the address space @addrspace aligned
 *                 at @alignment * PAGE_SIZE boundary.  The difference between this function and the
 *                 function `__virtpage_allocate_aligned' above is that this function only tries the
 *                 fastpath and fails immediately skipping the slowpath if it could not allocate it
 *                 with the fastpath.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Pointer to the page descriptor of the first page allocated or NULL if out of memory.
 *******************************************************************************************************/

extern mm_virtpage_t *
__virtpage_allocate_aligned_quick (address_space_t *const addrspace, unsigned long nr_virtpages, unsigned long alignment)
{
	debug_printf_function_trace("addrspace=%p,nr_virtpages=%lu,alignment=%u", addrspace, nr_virtpages, alignment);

	function_precondition ( addrspace != NULL );
	function_precondition ( alignment > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_block_levels > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_alignment_levels > 0 );
	function_precondition ( addrspace->as_vpgblk_freelist != NULL );

	assert(0);

	if ( unlikely ( !is_power_of_2(nr_virtpages) || !is_power_of_2(alignment) || nr_virtpages == 0 ) )
		return NULL;

	debug_printf_trace("Allocating %'lu virtual page(s) from the addrspace ‘%s’ (%p) aligned at %u page boundary (%'lu bytes)... ",
		nr_virtpages, mm_addrspace_name(addrspace), addrspace, alignment, alignment * PAGE_SIZE);

	unsigned int blk_lvl = 0;
	unsigned int align_lvl = 0;

	mm_virtpage_t* page =
		__virtpage_allocate_virtpageblk_fastpath(addrspace, addrspace->as_vpgblk_freelist, nr_virtpages, alignment, &align_lvl, &blk_lvl);

	if ( unlikely ( page == NULL ) ) {
		debug_printf_trace("FAILURE! Could not allocate %'lu virtual page(s) aligned at %u page boundrary "
			"from the addrspace ‘%s’ (%p): Out of free virtual pages of the required alignment and level.",
			nr_virtpages, alignment, mm_addrspace_name(addrspace), addrspace);
		return NULL;
	}

	assert ( mm_virtpageblock_length(page) >= nr_virtpages );

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	function_postcondition ( mm_virtpage_is_valid(page) );
	function_postcondition ( mm_virtpageblock_length(page) >= nr_virtpages );
	function_postcondition ( debug_virtpage_validate_pagelist(&page->pagelist) );
	function_postcondition ( (page->freelist.previous != &page->freelist && page->freelist.previous->next != &page->freelist)
									|| (page->freelist.previous == &page->freelist) );
	function_postcondition ( (page->freelist.next != &page->freelist && page->freelist.next->previous != &page->freelist)
									|| (page->freelist.next == &page->freelist) );

	ON_FUNCTION_TRACE(const mm_virtpage_t *const pgblk_end = page + mm_virtpageblock_length(page) - 1);

	debug_printf_trace("SUCCESS: (cpu%u) Allocated %'lu (requested %'lu) aligned virtual page(s) aligned at %u page boundary starting at "
		"(page=%p,vpn=%lu,nr_virtpages=%u,virtaddr=%p,refcount=%lu) and ending at "
		"(page=%p,vpn=%lu,nr_virtpages=%u,virtaddr=%p,refcount=%lu) from alignment level %u from block level %u of addrspace ‘%s’ (%p).",
		__sys_current_cpu_index, mm_virtpageblock_length(page), nr_virtpages, alignment,
		page, mm_virtpage_vpn(page), mm_virtpageblock_length(page), mm_virtpage_virtual_address(page),
		reference_counter_read(mm_virtpage_refcounter(page)),
		pgblk_end, mm_virtpage_vpn(pgblk_end), mm_virtpageblock_length(pgblk_end), mm_virtpage_virtual_address(pgblk_end),
		reference_counter_read(mm_virtpage_refcounter(pgblk_end)),
		align_lvl, blk_lvl, mm_addrspace_name(addrspace), addrspace);

	return page;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_at
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual memory pages and optionally clear their content to zero (in the case of the
 *                 `__virtpage_zallocate' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The address space to allocate the virtual pages from.
 *                 @nr_virtpages - The required number of virtual pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_virtpage_t *
__virtpage_allocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_virtpages)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_virtpages=%lu", addrspace, vpn, nr_virtpages);

	function_precondition ( addrspace != NULL );
	function_precondition ( addrspace->as_nr_vpgfl_block_levels > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_alignment_levels > 0 );
	function_precondition ( addrspace->as_vpgblk_freelist != NULL );

	if ( unlikely ( nr_virtpages == 0 ) )
		return NULL;

	mm_virtpage_t* page =
		__virtpage_allocate_virtpageblk_fastpath_at(addrspace, vpn, nr_virtpages);

	if ( unlikely ( page == NULL ) ) {
		debug_printf_trace("FAILURE! Could not allocate %'lu virtual page(s) at vpn %lu from the addrspace ‘%s’ (%p): Page is not available",
			nr_virtpages, vpn, mm_addrspace_name(addrspace), addrspace);
		return NULL;
	}

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	function_postcondition ( mm_virtpage_is_valid(page) );
	function_postcondition ( debug_virtpage_validate_pagelist(&page->pagelist) );
	function_postcondition ( (page->freelist.previous != &page->freelist && page->freelist.previous->next != &page->freelist)
									|| (page->freelist.previous == &page->freelist) );
	function_postcondition ( (page->freelist.next != &page->freelist && page->freelist.next->previous != &page->freelist)
									|| (page->freelist.next == &page->freelist) );

	ON_FUNCTION_TRACE(const mm_virtpage_t *const pgblk_end = page + mm_virtpageblock_length(page) - 1);

	debug_printf_trace("SUCCESS: (cpu%u) Allocated %'lu virtual page(s) starting at (page=%p,vpn=%lu,virtaddr=%p,nr_virtpages=%u,refcount=%lu) and ending at "
		"(page=%p,vpn=%lu,virtaddr=%p,nr_virtpages=%u,refcount=%lu) from addrspace ‘%s’ (%p).",
		__sys_current_cpu_index, nr_virtpages,
		page, mm_virtpage_vpn(page), mm_virtpage_virtual_address(page), 1ul << mm_virtpageblock_length(page),
		reference_counter_read(mm_virtpage_refcounter(page)),
		pgblk_end, mm_virtpage_vpn(pgblk_end), mm_virtpage_virtual_address(pgblk_end), 1ul << mm_virtpageblock_length(pgblk_end),
		reference_counter_read(mm_virtpage_refcounter(pgblk_end)),
		mm_addrspace_name(addrspace), addrspace);

	return page;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __virtpage_allocate_colored
 * Description   : Allocate @nr_virtpages virtual pages from the address space @addrspace aligned
 *                 at cache line boundary @color.
 * ------------------------------------------------------------------------------------------------------
 * Return        : Pointer to the page descriptor of the first page allocated or NULL if out of memory.
 ********************************************************************************************************/

extern mm_virtpage_t *
__virtpage_allocate_colored (address_space_t *const addrspace, unsigned int color)
{
	debug_printf_function_trace("addrspace=%p,color=%u", addrspace, color);

	function_precondition ( addrspace != NULL );
	function_precondition ( addrspace->as_vpgblk_freelist != NULL );
	function_precondition ( addrspace->as_nr_vpgfl_block_levels > 0 );
	function_precondition ( addrspace->as_nr_vpgfl_alignment_levels > 0 );

	debug_printf_trace("Allocating a colored virtual page from the addrspace ‘%s’ (%p) with color %u... ",
		mm_addrspace_name(addrspace), addrspace, color);

	return NULL;

#if 0
	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( mm_virtpage_is_valid(page) );
	function_postcondition ( debug_virtpage_validate_pageset(&page->pageset) );

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( mm_virtpage_is_valid(page) );
	function_postcondition ( mm_virtpageblock_length(page) >= nr_virtpages );
	function_postcondition ( debug_virtpage_validate_pagelist(&page->pagelist) );
	function_postcondition ( (page->freelist.previous != &page->freelist && page->freelist.previous->next != &page->freelist)
									|| (page->freelist.previous == &page->freelist) );
	function_postcondition ( (page->freelist.next != &page->freelist && page->freelist.next->previous != &page->freelist)
									|| (page->freelist.next == &page->freelist) );

	debug_printf_trace("SUCCESS: Allocated a %u-colored page at (virtpage=%p,vpn=%lu,color=%u,virtaddr=%p) from block level %u of addrspace ‘%s’ (%p).",
		color, page, mm_virtpage_vpn(page), mm_virtpage_color(page), mm_virtpage_virtual_address(page),
		blk_lvl, mm_addrspace_name(addrspace), addrspace);

	return page;
#endif
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __virtpage_free
 * Description   : Return a virtual page @virtpage back to the freelist of its address space.
 ******************************************************************************************************/

extern void
__virtpage_free (mm_virtpage_t *const virtpage)
{
	debug_printf_function_trace("virtpage=%p", virtpage);

	function_precondition ( virtpage != NULL );
	function_precondition ( mm_virtpage_address_space(virtpage) != NULL );
	function_precondition ( mm_virtpage_is_valid(virtpage) );

	ON_FUNCTION_TRACE ( unsigned long nr_virtpages = mm_virtpageblock_length(virtpage) );

	ON_FUNCTION_TRACE ( address_space_t *const addrspace = mm_virtpage_address_space(virtpage) );

	debug_printf_trace("virtpage=%p,vpn=%lu,blklvl=%u,refcount=%'lu.",
		virtpage, mm_virtpage_vpn(virtpage), mm_virtpage_block_level(virtpage), reference_counter_read(mm_virtpage_refcounter(virtpage)));

	assert_error_descriptive (mm_virtpage_is_valid(virtpage),, "virtpage %p (vpn %lu) is invalid!", virtpage, mm_virtpage_vpn(virtpage));

	debug_printf_trace("Releasing %'lu virtual pageblock %p (vpn=%lu,virtaddr=%p,blk_lvl=%u,refcount=%lu) back to freelists of addrspace ‘%s’ (%p)... ",
		nr_virtpages, virtpage, mm_virtpage_vpn(virtpage), mm_virtpage_virtual_address(virtpage),
		mm_virtpage_block_level(virtpage), reference_counter_read(mm_virtpage_refcounter(virtpage)),
		mm_addrspace_name(addrspace), addrspace);

	if ( unlikely ( assert_bug_descriptive (mm_virtpage_is_valid(virtpage),,
			"Attempted to free a virtual page that is not valid - (virtpage descriptor %p)", virtpage) ) )
		return;

	if ( unlikely ( reference_counter_read(mm_virtpage_refcounter(virtpage)) > 1 ) ) {
		print_bug_message("Attempted to free a virtual page that is in use - (virtpage=%p,vpn=%lu,blklevel=%u,virtaddr=%p,refcount=%'lu)\n",
								virtpage, mm_virtpage_vpn(virtpage), mm_virtpage_block_level(virtpage),
								mm_virtpage_virtual_address(virtpage), mm_virtpage_refcounter(virtpage));
		return;
	}

	assert ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );

	assert ( (virtpage->freelist.previous != &virtpage->freelist && virtpage->freelist.previous->next != &virtpage->freelist)
				|| (virtpage->freelist.previous == &virtpage->freelist ) );
	assert ( (virtpage->freelist.next != &virtpage->freelist && virtpage->freelist.next->previous != &virtpage->freelist)
				|| (virtpage->freelist.next == &virtpage->freelist ) );

	assert ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	assert ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );

	/* Return the virtpage back to the appropriate virtpageblocks freelist. */
	/* (Once the reference counter of @virtpage is returned back to zero it might be snatched
	 * immediately by a different thread.) */
	if ( !__return_virtpage_to_freelist(virtpage) )	/* check whether @virtpage was already snatched by a different thread */
		return;													/* just as it was returning back to the freelist. */

	debug_printf_trace("freed_virtpage=%p,vpn=%lu,alignment_level=%u,blk_level=%u,refcount=%'lu",
		virtpage, mm_virtpage_vpn(virtpage), mm_virtpage_alignment_level(virtpage), mm_virtpage_block_level(virtpage),
		reference_counter_read(mm_virtpage_refcounter(virtpage)));

	debug_printf_trace("Successfully returned %'lu virtual page(s) (virtpage=%p,vpn=%lu,virtaddr=%p,blk_level=%u) back to the freelist of addrspace ‘%s’ (%p).",
		nr_virtpages, virtpage, mm_virtpage_vpn(virtpage), mm_virtpage_virtual_address(virtpage), mm_virtpage_block_level(virtpage),
		mm_addrspace_name(addrspace), addrspace);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __virtpage_allocate_virtpageblk_fastpath
 * ------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual pages directly from the blocks freelist in address space @addrspace.
 *                 The number of pages requested @nr_virtpages for allocation must be power
 *                 of 2 in fastpath allocation because it converted directly to the index into the
 *                 appropriate freelist.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace    - The address space to allocate the pages from.
 *                 @freelist     - The pages freelist to satisfy the allocation.
 *                 @nr_virtpages - The number of contiguous pages to allocate.
 *                 @out_levelp   - Will be assigned the buddy level at which the request was satifised.
 * ------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ********************************************************************************************************/

static mm_virtpage_t *
__virtpage_allocate_virtpageblk_fastpath (address_space_t *const addrspace, mm_addrspace_virtpage_freelist_t *const freelist,
														unsigned long nr_virtpages, unsigned long alignment,
														unsigned int* out_alignidxp, unsigned int* out_levelp)
{
	debug_printf_function_trace("addrspace=%p,freelist=%p,nr_virtpages=%lu,alignment=%u,out_alignidxp=%p,out_levelp=%p",
		addrspace, freelist, nr_virtpages, alignment, out_alignidxp, out_levelp);

	function_precondition ( addrspace != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( nr_virtpages > 0 );
	function_precondition ( alignment > 0 );
	function_precondition ( is_power_of_2(alignment) );
	function_precondition ( out_alignidxp != NULL );
	function_precondition ( out_levelp != NULL );
	/* Should be handled by the slowpath code (the `__virtpage_allocate_aligned_slowpath' function) */
	function_precondition ( is_power_of_2(nr_virtpages) );

	const unsigned int align_lvl = ilog2(alignment);

	if ( unlikely ( align_lvl >= addrspace->as_nr_vpgfl_alignment_levels ) )
		return NULL;	/* alignment request is too restricted for the assocaited addrspace */

	const unsigned int blk_lvl = ilog2(nr_virtpages);

	if ( unlikely ( blk_lvl >= addrspace->as_nr_vpgfl_block_levels ) )
		return NULL;	/* request is too big -- (1ul << blk_lvl) of pages -- for the assocaited addrspace */

	*out_alignidxp = align_lvl;
	*out_levelp = blk_lvl;

	assert ( blk_lvl < BITS_IN_LONG );
	assert ( (1ul << blk_lvl) == nr_virtpages );

	debug_printf_trace("alignment_level=%u, block_level=%u, freelist=%p",
		align_lvl, blk_lvl, &freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl]);

	mm_virtpage_pagelist_t* pagelist = NULL;
	mm_virtpage_t* page = NULL;

	assert ( blk_lvl < addrspace->as_nr_vpgfl_block_levels );
	assert ( align_lvl < addrspace->as_nr_vpgfl_alignment_levels );

	/* Pick a page from the chosen freelist. */
	pagelist = __pick_virtpage_from_pagelist(&freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl]);

	if ( unlikely ( pagelist == NULL ) ) {
		debug_printf_trace("Could not allocate a virtual page at level %u of the freelist of addrspace=%p(‘%s’)).",
			blk_lvl, addrspace, mm_addrspace_name(addrspace));
		return NULL;	/* will be handled by the slowpath code (the `__virtpage_allocate_aligned_slowpath' function) */
	}

	page = structof(pagelist, freelist, mm_virtpage_t);

	assert ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	assert ( mm_virtpage_is_valid(page) );
	assert ( mm_virtpage_block_level(page) == blk_lvl );
	assert ( reference_counter_read(&page->pagelist.refcounter) == 1 );

	if ( unlikely ( mm_virtpage_pagelist_is_empty(&freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) ) ) {
		assert ( blk_lvl < BITS_IN_LONG );
		const unsigned long freebitmap = ~(1ul << blk_lvl);
		atomic_and(&freelist->align_pagelists[align_lvl].free_bitmap, &freebitmap);
	}

	debug_printf_trace("virtual pageblock %p (vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u,refcount=%lu,addrspace=%p(‘%s’)) allocated successfully.",
		page, mm_virtpage_vpn(page), mm_virtpage_virtual_address(page), mm_virtpage_alignment_level(page), blk_lvl,
		reference_counter_read(mm_virtpage_refcounter(page)), addrspace, mm_addrspace_name(addrspace));

	function_postcondition ( reference_counter_read(&pagelist->refcounter) == 1 );
	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	function_postcondition ( mm_virtpage_pagelist_is_empty(&page->freelist)
									 || (page->freelist.next->previous != &page->freelist && page->freelist.previous->next != &page->freelist) );

	return page;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __virtpage_allocate_virtpageblk_slowpath
 * -------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual pages from the blocks freelist in address space @addrspace.
 *                 In case no free pages exist in the blocks freelist for the required number of pages,
 *                 look at higher level blocks freelists and break suitable pageblock down to fit the
 *                 request of @nr_virtpages and the rest return to the appropriate block freelist as new
 *                 free pages available for allocation.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace    - The address space to allocate the virtual pages from.
 *                 @freelist     - The pages freelist to satisfy the allocation.
 *                 @nr_virtpages - The number of contiguous pages to allocate.
 *                 @start_level  - The buddy level to start searching for free pageblocks.
 * -------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *********************************************************************************************************/

static mm_virtpage_t *
__virtpage_allocate_virtpageblk_slowpath (address_space_t *const addrspace, mm_addrspace_virtpage_freelist_t *const freelist,
														unsigned long nr_virtpages, unsigned int *const alignment, unsigned int *const block_level)
{
	debug_printf_function_trace("addrspace=%p,freelist=%p,nr_virtpages=%lu,alignment_list=%p,block_level_list=%p",
		addrspace, freelist, nr_virtpages, alignment, block_level);

	function_precondition ( addrspace != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( nr_virtpages > 0 );
	function_precondition ( alignment != NULL );
	function_precondition ( *alignment < addrspace->as_nr_vpgfl_alignment_levels );
	function_precondition ( block_level != NULL );
	function_precondition ( *block_level < addrspace->as_nr_vpgfl_block_levels );

	const memory_allocator_t *const memory_allocator = (memory_allocator_of(addrspace) != NULL) ? memory_allocator_of(addrspace) : __sys_kmem;

	unsigned long start_alignment_level = *alignment;
	unsigned long start_block_level = *block_level;

	unsigned long blk_lvl = start_block_level;

	debug_printf_trace("start_alignment_level=%u, start_block_level=%u, addrspace->nr_block_levels=%u",
		start_alignment_level, start_block_level, addrspace->as_nr_vpgfl_block_levels);

	while ( blk_lvl < addrspace->as_nr_vpgfl_block_levels ) {
		assert ( blk_lvl < BITS_IN_LONG );
		const unsigned long nr_level_pages = (1ul << blk_lvl);
		if ( (nr_virtpages == nr_level_pages) || (nr_virtpages / nr_level_pages) == 0 ) break;
		blk_lvl++;
	}

	if ( unlikely ( blk_lvl >= addrspace->as_nr_vpgfl_block_levels ) )
		return NULL;	/* request is too big -- (1ul << blk_lvl) of pages -- for the assocaited addrspace */

	assert ( blk_lvl >= start_block_level );
	assert ( blk_lvl < addrspace->as_nr_vpgfl_block_levels );

	start_block_level = blk_lvl;
	mm_virtpage_t* page = NULL;

	assert ( start_alignment_level < BITS_IN_LONG );

	unsigned long align_freebmp = atomic_read(&freelist->free_bitmap) & ~((1ul << start_alignment_level) - 1);
	unsigned long align_lvl;

	while ( (align_lvl = ffs(align_freebmp)) < addrspace->as_nr_vpgfl_alignment_levels ) {

		assert ( start_block_level < BITS_IN_LONG );
		unsigned long blk_freebmp = atomic_read(&freelist->align_pagelists[align_lvl].free_bitmap) & ~((1ul << start_block_level) - 1);

		while ( (blk_lvl = ffs(blk_freebmp)) < addrspace->as_nr_vpgfl_block_levels ) {

			debug_printf_trace("alignment_level=%u/%u, block_level=%u/%u, pagelist=%p",
				align_lvl, addrspace->as_nr_vpgfl_alignment_levels, blk_lvl, addrspace->as_nr_vpgfl_block_levels,
				&freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl]);

			mm_virtpage_pagelist_t* pagelist = NULL;

			assert ( align_lvl < addrspace->as_nr_vpgfl_alignment_levels );
			assert ( blk_lvl < addrspace->as_nr_vpgfl_block_levels );

			/* Pick a page from the chosen freelist. */
			pagelist = __pick_virtpage_from_pagelist(&freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl]);

			if ( likely ( pagelist != NULL ) ) {

				assert ( pagelist->previous->next != pagelist );
				assert ( pagelist->next->previous != pagelist );

				page = structof(pagelist, freelist, mm_virtpage_t);

				assert ( mm_virtpage_is_valid(page) );
				assert ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
				assert ( reference_counter_read(&page->pagelist.refcounter) == 1 );

				break;
			}

			blk_freebmp = turnoff_rightmost_1bit(blk_freebmp);

		} /* while */

		if ( page != NULL )
			break;

		align_freebmp = turnoff_rightmost_1bit(align_freebmp);

	} /* while */

	if ( unlikely ( page == NULL ) )
		return NULL;

	assert ( mm_virtpage_is_valid(page) );
	assert ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	assert ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	assert ( mm_virtpage_block_level(page) == blk_lvl );
	assert ( mm_virtpage_block_level(page) < BITS_IN_LONG );
	assert ( (1ul << mm_virtpage_block_level(page)) >= nr_virtpages );

	if ( unlikely ( mm_virtpage_pagelist_is_empty(&freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl].list) ) ) {
		assert ( blk_lvl < BITS_IN_LONG );
		const unsigned long freebitmap = ~(1ul << blk_lvl);
		atomic_and(&freelist->align_pagelists[align_lvl].free_bitmap, &freebitmap);
	}

	*alignment = align_lvl;
	*block_level = blk_lvl;

	page = process_allocated_virtpageblock(page, nr_virtpages, freelist, memory_allocator);

	debug_printf_trace("The virtual pageblock (page=%p,vpn=%lu,align_level=%u,blk_level=%u,refcount=%'lu,virtaddr=%p,addrspace=%p(‘%s’)) was allocated successfully.",
		page, mm_virtpage_vpn(page), mm_virtpage_alignment_level(page), mm_virtpage_block_level(page),
		reference_counter_read(mm_virtpage_refcounter(page)), mm_virtpage_virtual_address(page),
		addrspace, mm_addrspace_name(addrspace));

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	function_postcondition ( mm_virtpage_pagelist_is_empty(&page->freelist)
									 || (page->freelist.next->previous != &page->freelist && page->freelist.previous->next != &page->freelist) );

	return page;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __virtpage_allocate_virtpageblk_fastpath_at
 * ------------------------------------------------------------------------------------------------------
 * Description   : Allocate specific virtual pages identified by their virtual page number (vpn)
 *                 in @addrspace.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace    - The address space to allocate the virtual pages from.
 *                 @vpn          - Will be assigned the buddy level at which the request was satifised.
 *                 @nr_virtpages - The number of contiguous pages to allocate.
 * ------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ********************************************************************************************************/

static mm_virtpage_t *
__virtpage_allocate_virtpageblk_fastpath_at (address_space_t *const addrspace, const mm_vpn_t vpn, const unsigned long nr_virtpages)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_virtpages=%lu", addrspace, vpn, nr_virtpages);

	function_precondition ( addrspace != NULL );
	function_precondition ( nr_virtpages > 0 );

	assert ( 0 );

	mm_virtpage_t *const page = NULL;

	if ( page == NULL )
		return NULL;

	assert ( mm_virtpage_vpn(page) == vpn );
	assert ( mm_virtpage_is_valid(page) );

	unsigned long pgidx = 0;

	while ( pgidx < nr_virtpages ) {

		/* attempt to lock @page from foreign threads changes. */
		if ( !reference_counter_compare_exchange(mm_virtpage_refcounter(page + pgidx), 0, 1) )
			break;

		assert ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
		assert ( reference_counter_read(&page->pagelist.refcounter) == 1 );

		/* Remove the page from its freelist so it would not be available for
		 * future page allocations (until released back to the addrspace's freelist). */
		__remove_virtpage_from_its_freelist(&page->freelist);

		assert ( pgidx + mm_virtpage_block_level(page) > pgidx );
		pgidx += mm_virtpage_block_level(page);
	}

	/* it's or all nothing: Rollback if only less than @nr_virtpages requested
	 * could be satisifed.
	 */
	if ( pgidx < nr_virtpages ) {
		while ( pgidx > 0 ) {
			__return_virtpage_to_freelist(page + pgidx);
			assert ( pgidx >= mm_virtpage_block_level(page) );
			pgidx -= mm_virtpage_block_level(page);
		}
		__return_virtpage_to_freelist(page);
		return NULL;
	}

#if 0
	if ( unlikely ( mm_virtpage_pagelist_is_empty(&page->freelist.list) ) ) {
		assert ( blk_lvl < BITS_IN_LONG );
		const unsigned long freebitmap = ~(1ul << blk_lvl);
		atomic_and(&page->freelist.align_pagelists[align_lvl].free_bitmap, &freebitmap);
	}
#endif

	debug_printf_trace("virtual pageblock: (page=%p,vpn=%lu,align_level=%u,blk_level=%u,virtaddr=%p,addrspace=%p(‘%s’)) allocated successfully.",
		page, mm_virtpage_vpn(page), mm_virtpage_alignment_level(page), mm_virtpage_block_level(page),
		mm_virtpage_virtual_address(page), addrspace, mm_addrspace_name(addrspace));

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(&page->pagelist.refcounter) == 1 );
	function_postcondition ( mm_virtpage_pagelist_is_empty(&page->freelist)
									 || (page->freelist.next->previous != &page->freelist && page->freelist.previous->next != &page->freelist) );

	return page;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __push_virtpage_to_pagelist
 * Description   : Insert @page to the pagelist @pagelist of an address space.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @page     - The page to add to the pagelist @pagelist.
 *                 @pagelist - The pagelist that will accept the page @page.
 * -------------------------------------------------------------------------------------------------------
 * Return        : The inserted @page.
 ******************************************************************************************************/

static mm_virtpage_pagelist_t *
__push_virtpage_to_pagelist (mm_virtpage_pagelist_t *const page, mm_addrspace_pagelist_t *const pagelist)
{
	debug_printf_function_trace("page=%p,pagelist=%p", page, pagelist);

	function_precondition ( page != NULL );
	function_precondition ( pagelist != NULL );
	function_precondition ( page != &pagelist->list );
	/* @page is either being released and is going to be returned to the freelist,
	 * or it is just moving between freelists' levels. */
	function_precondition ( reference_counter_read(&page->refcounter) == 1 );
	function_precondition ( mm_virtpage_is_valid(structof(page, freelist, mm_virtpage_t)) );
	function_precondition ( mm_virtpage_block_level(structof(page, freelist, mm_virtpage_t)) == pagelist->list.blk_level );

	ON_DEBUG ( mm_virtpage_t *const _page = structof(page, freelist, mm_virtpage_t); )

	function_precondition (			(_page->freelist.previous != &_page->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&_page->freelist.previous->next) != &_page->freelist)
									|| _page->freelist.previous == &_page->freelist );
	function_precondition (			(_page->freelist.next != &_page->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&_page->freelist.next->previous) != &_page->freelist)
									|| _page->freelist.next == &_page->freelist );

	assert ( atomic_read(&page->__previous_link_State) == __mm_virtpage_link_State_Consistent );
	assert ( atomic_read(&page->__next_link_State) == __mm_virtpage_link_State_Consistent );
	assert ( atomic_read(&page->__link_State) == __mm_virtpage_link_State_Consistent );

	page->__link_State = __mm_virtpage_link_State_Updating_Both;

	mm_virtpage_pending_op_descriptor_t pending_push_op;
	mm_virtpage_pending_operation_initialize(&pending_push_op, &pagelist->list);

	pending_push_op.type = __mm_virtpage_pending_op_Pushing;
	pending_push_op.push_ctrl.page = page;
	pending_push_op.push_ctrl.pagelist = pagelist;
	pending_push_op.push_ctrl.page_was_snatched = false;

	bool published_successfully = false;
	bool rollback_on_completion = false;

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_push_op) );
	assert ( !mm_virtpage_pending_operation_is_completed(&pending_push_op) );

	assert ( atomic_read(&page->__link_State) == __mm_virtpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_virtpage_link_State_Updating );

	assert ( pagelist->list.previous != NULL );
	assert ( pagelist->list.previous->next != NULL );

#if 0
	mm_addrspace_pagelist_t *const current_phase = static_percpu_variable(pagelist->phase).push;

	mm_addrspace_pagelist_t* tail = (current_phase != NULL) ?
		((reference_counter_read(&current_phase->refcounter) == 0) ? current_phase : &pagelist->list) : &pagelist->list;
#else
	mm_virtpage_pagelist_t* tail = &pagelist->list;
#endif

	assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t))) || tail == &pagelist->list );

	mm_virtpage_pagelist_t* previous = tail->previous;

	assert ( (previous != &pagelist->list && mm_virtpage_is_valid(structof(previous, freelist, mm_virtpage_t)))
				|| previous == &pagelist->list );

	rollback_on_completion = false;

	assert ( pending_push_op.push_ctrl.page == page );
	assert ( atomic_read(&pending_push_op.push_ctrl.page->__link_State) == __mm_virtpage_link_State_Updating_Both );
	assert ( atomic_read(&pending_push_op.push_ctrl.page->__previous_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&pending_push_op.push_ctrl.page->__next_link_State) == __mm_virtpage_link_State_Updating );

	while ( !mm_virtpage_pending_operation_is_completed(&pending_push_op) ) {

		assert ( tail != NULL );

		cacheline_prefetch_write(&tail->previous);

		/* Check whether the page has already been removed from the freelist and so is already allocated to a different thread. */
		if ( unlikely ( !reference_counter_compare_exchange(&tail->refcounter, 0, 1) ) ) {
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_push_op) )
				published_successfully = true;
			tail = atomic_pointer_read(&tail->previous);
			continue;
		}

		if ( unlikely ( previous->blk_level != pagelist->list.blk_level ) ) {
			/* rollback all state changes */
			reference_counter_reset(&tail->refcounter);
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_push_op) )
				published_successfully = true;
			tail = &pagelist->list;	/* rewind */
			continue;
		}

		assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t)))
					|| tail == &pagelist->list );

		if ( !atomic_compare_exchange(&tail->__previous_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			reference_counter_reset(&tail->refcounter);
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_push_op) )
				published_successfully = true;
			tail = atomic_pointer_read(&tail->previous);
			continue;
		}

		assert ( atomic_read(&tail->__previous_link_State) == __mm_virtpage_link_State_Updating );

		previous = tail->previous;
		assert ( previous != NULL );

		assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t))) || tail == &pagelist->list );
		assert ( atomic_read(&tail->__previous_link_State) == __mm_virtpage_link_State_Updating );
		assert ( tail->blk_level == pagelist->list.blk_level );
		assert ( previous->blk_level == pagelist->list.blk_level );

		/* Update previous link */
		if ( !atomic_compare_exchange(&previous->__next_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write(&tail->__previous_link_State, __mm_virtpage_link_State_Consistent);
			reference_counter_reset(&tail->refcounter);
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_push_op) )
				published_successfully = true;
			tail = atomic_pointer_read(&tail->previous);
			continue;
		}

		rollback_on_completion = true;

		assert ( tail != NULL );
		assert ( previous != NULL );

		assert ( atomic_read(&tail->__previous_link_State) == __mm_virtpage_link_State_Updating );
		assert ( tail->blk_level == pagelist->list.blk_level );
		assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
		assert ( previous->blk_level == pagelist->list.blk_level );

		assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t))) || tail == &pagelist->list );
		assert ( (previous != &pagelist->list && mm_virtpage_is_valid(structof(previous, freelist, mm_virtpage_t))) || previous == &pagelist->list );

		assert ( reference_counter_read(&tail->refcounter) == 1 );

		break;

	} /* while */

	if ( published_successfully ) {
		/* Signal other concurrent threads that helping with this pending page insertion is no logner needed. */
		mm_virtpage_unpublish_pending_operation(&pending_push_op);
		mm_virtpage_wait_pending_operation(&pending_push_op);
	}

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_push_op) );

	if ( mm_virtpage_pending_operation_is_completed(&pending_push_op) ) {

		assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t))) || tail == &pagelist->list );
		assert ( (tail->previous != &pagelist->list && mm_virtpage_is_valid(structof(tail->previous, freelist, mm_virtpage_t)))
					|| tail->previous == &pagelist->list );

		if ( rollback_on_completion ) {
			atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
			atomic_write(&tail->__previous_link_State, __mm_virtpage_link_State_Consistent);
			reference_counter_reset(&tail->refcounter);
		}

		mm_percpu(pagelist->phase).push = tail->previous;

		function_postcondition ( page->blk_level == pagelist->list.blk_level );
		function_postcondition ( mm_virtpage_block_level(structof(page, freelist, mm_virtpage_t)) == pagelist->list.blk_level );
		/* @page is either being released and is going to be returned to the freelist or it is just moving between freelists' levels. */
		function_postcondition ( reference_counter_read(&page->refcounter) == 1 );

		function_postcondition ( !mm_virtpage_pending_operation_is_in_progress(&pending_push_op) );

		return page;
	}

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_push_op) );
	assert ( !mm_virtpage_pending_operation_is_completed(&pending_push_op) );

	assert ( tail != page );
	assert ( tail != NULL );
	assert ( previous != NULL );

	assert ( atomic_read(&page->__link_State) == __mm_virtpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&tail->__previous_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );

	assert ( reference_counter_read(&tail->refcounter) == 1 );

	assert ( tail->blk_level == pagelist->list.blk_level );
	assert ( previous->blk_level == pagelist->list.blk_level );

	/* @page is either being released and is going to be returned to the freelist or it is just moving between freelists' levels. */
	assert ( reference_counter_read(&page->refcounter) == 1 );

	ON_DEBUG ( assert ( mm_virtpage_block_level(structof(page, freelist, mm_virtpage_t)) == pagelist->list.blk_level ); )
	assert ( (previous != &pagelist->list && previous->blk_level == pagelist->list.blk_level) || previous == &pagelist->list );

	assert ( page != &pagelist->list );
	assert ( tail != page );
	assert ( previous != page );

	/* __________________________________________________________________________________________ */

	page->blk_level = pagelist->list.blk_level;
	page->previous = previous;
	page->next = tail;

	/* Ensure page links are consistent before adding it to the pagelist. */
	memory_barrier_memory_write_mp;

	/* __________________________________________________________________________________________ */

	assert ( tail->blk_level == pagelist->list.blk_level );
	assert ( previous->blk_level == pagelist->list.blk_level );

	/* __________________________________________________________________________________________ */

	/* Add @page to the @pagelist. */
	tail->previous = page;
	previous->next = page;

	/* __________________________________________________________________________________________ */

	function_postcondition ( page->previous == previous );
	function_postcondition ( page->next == tail );
	function_postcondition ( tail->previous == page );
	function_postcondition ( previous->next == page );
	function_postcondition ( page != tail );
	function_postcondition ( page->previous->next == page );
	function_postcondition ( page->next->previous == page );

	assert ( atomic_read(&page->__link_State) == __mm_virtpage_link_State_Updating_Both );
	assert ( atomic_read(&tail->__previous_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );

	/* @page is either being released and is going to be returned to the freelist or it is just moving between freelists' levels. */
	assert ( reference_counter_read(&page->refcounter) == 1 );

	/* Try to help a concurrent foreign thread by attempting to commit its pending operation. */
//	__mm_page_commit_foreign_pending_operation(tail, &pagelist->list, &pending_push_op);

	/* @page is either being released and going to be returned to the freelist or it is just moving between freelists' levels. */
	assert ( reference_counter_read(&page->refcounter) == 1 );

	function_postcondition ( tail != page );
	function_postcondition ( tail->blk_level == pagelist->list.blk_level );
	function_postcondition ( previous->blk_level == pagelist->list.blk_level );
	function_postcondition ( page->blk_level == pagelist->list.blk_level );

	assert ( atomic_read(&tail->__previous_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( (!pending_push_op.push_ctrl.page_was_snatched && atomic_read(&page->__link_State) == __mm_virtpage_link_State_Updating_Both)
				 || pending_push_op.push_ctrl.page_was_snatched );

	assert ( reference_counter_read(&page->refcounter) == 1 );
	assert ( reference_counter_read(&tail->refcounter) == 1 );

	if ( !pending_push_op.push_ctrl.page_was_snatched )
		atomic_write_short(&page->__link_State, __mm_virtpage_link_State_Consistent);
	atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
	atomic_write(&tail->__previous_link_State, __mm_virtpage_link_State_Consistent);

	function_postcondition ( (!pending_push_op.push_ctrl.page_was_snatched && !mm_virtpage_pagelist_is_empty(&pagelist->list))
									  || pending_push_op.push_ctrl.page_was_snatched );

	reference_counter_reset(&tail->refcounter);

	assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t))) || tail == &pagelist->list );
	assert ( (tail->previous != &pagelist->list && mm_virtpage_is_valid(structof(tail->previous, freelist, mm_virtpage_t)))
				|| tail->previous == &pagelist->list );

	mm_percpu(pagelist->phase).push = tail->previous;

	assert ( (tail != &pagelist->list && mm_virtpage_is_valid(structof(tail, freelist, mm_virtpage_t))) || tail == &pagelist->list );
	assert ( (tail->previous != &pagelist->list && mm_virtpage_is_valid(structof(tail->previous, freelist, mm_virtpage_t)))
				|| tail->previous == &pagelist->list );

	function_postcondition ( page->blk_level == pagelist->list.blk_level );
	function_postcondition ( mm_virtpage_is_valid(structof(page, freelist, mm_virtpage_t)) );
	function_postcondition ( (!pending_push_op.push_ctrl.page_was_snatched && (mm_virtpage_block_level(structof(page, freelist, mm_virtpage_t)) == pagelist->list.blk_level))
									 || pending_push_op.push_ctrl.page_was_snatched );
	/* @page is either being released and is going to be returned to the freelist or it is just moving between freelists' levels. */
	function_postcondition ( (!pending_push_op.push_ctrl.page_was_snatched && (reference_counter_read(&page->refcounter) == 1))
									 || pending_push_op.push_ctrl.page_was_snatched );

	function_postcondition ( !mm_virtpage_pending_operation_is_in_progress(&pending_push_op) );

	return (pending_push_op.push_ctrl.page_was_snatched) ? NULL : page;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __pick_virtpage_from_pagelist
 * Description   : Return a page from a specific the pagelist @pagelist to be allocated to the user and
 *                 remove it from that pagelist.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @pagelist   - The pagelist from which to pick a page.
 *                 @blk_lvl    - The block level of @pagelist.
 * -------------------------------------------------------------------------------------------------------
 * Return        : The page descriptor of the page removed from the head of the pagelist.
 *                 The page that was successfully picked out (removed) from the pagelist @pagelist or
 *                 NULL in case no pages are available in the requested pagelist @pagelist.
 *********************************************************************************************************/

static mm_virtpage_pagelist_t *
__pick_virtpage_from_pagelist (mm_addrspace_pagelist_t *const pagelist)
{
	debug_printf_function_trace("pagelist=%p", pagelist);

	function_precondition ( pagelist != NULL );

	mm_virtpage_pagelist_t* current_phase = mm_percpu(pagelist->phase).pick;

	mm_virtpage_pagelist_t* head = (current_phase != NULL) ?
		 ((reference_counter_read(&current_phase->refcounter) == 0) ?
			current_phase : &pagelist->list) : &pagelist->list;

	mm_virtpage_pagelist_t* previous = NULL;
	mm_virtpage_pagelist_t* next = NULL;

	assert ( (head != &pagelist->list && mm_virtpage_is_valid(structof(head, freelist, mm_virtpage_t))) || head == &pagelist->list );

	mm_virtpage_pending_op_descriptor_t pending_pick_op;
	mm_virtpage_pending_operation_initialize(&pending_pick_op, &pagelist->list);

	pending_pick_op.type = __mm_virtpage_pending_op_Picking;
	pending_pick_op.pick_ctrl.pagelist = pagelist;

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_pick_op) );
	assert ( !mm_virtpage_pending_operation_is_completed(&pending_pick_op) );

	bool published_successfully = false;
	bool rollback_on_completion = false;

	cacheline_prefetch_write(&pagelist->list);

	/* Choose a free page and remove it from the freelist @pagelist */
	while ( !mm_virtpage_pending_operation_is_completed(&pending_pick_op) ) {

		head = atomic_pointer_read(&head->next);

		cacheline_prefetch_write(head->next);

		/* First check if the freelist has anything to offer (meaning whether it is empty or not). */
		if ( unlikely ( head == &pagelist->list ) ) {

			if ( current_phase != NULL ) {
				/* need to restart the scan for a page because only part of the freelist was visited */
				current_phase = NULL;
				continue;	/* rewind */
			}

			debug_printf_trace("Could not pick a virtual page from the head of virtual pagelist %p: "
				"No free virtual pages available for allocation at level %u of the freelist.", pagelist, pagelist->list.blk_level);

			if ( published_successfully ) {
				/* Signal other concurrent threads that helping with this pending page picking is no logner needed. */
				mm_virtpage_unpublish_pending_operation(&pending_pick_op);
				mm_virtpage_wait_pending_operation(&pending_pick_op);
			}

			assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_pick_op) );

			return NULL;	/* the freelist @pagelist is exhausted */
		}

		/* Check whether the page has already been removed from the freelist and so already allocated to a different thread. */
		if ( unlikely ( !reference_counter_compare_exchange(&head->refcounter, 0, 1) ) ) {
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_pick_op) )
				published_successfully = true;
			continue;	/* retry and attempt to pick possibly a different page. */
		}

		if ( unlikely ( head->blk_level != pagelist->list.blk_level ) ) {

			/* rollback all state changes */
			reference_counter_reset(&head->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_pick_op) )
				published_successfully = true;

			continue;
		}

		assert ( (head != &pagelist->list && mm_virtpage_is_valid(structof(head, freelist, mm_virtpage_t)))
					|| head == &pagelist->list );

		assert ( mm_virtpage_block_level(structof(head, freelist, mm_virtpage_t)) == pagelist->list.blk_level );

		if ( !atomic_compare_exchange(&head->__link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Removing_Both) ) {
			/* rollback all state changes */
			reference_counter_reset(&head->refcounter);
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_pick_op) )
				published_successfully = true;
			continue;	/* retry and attempt to pick possibly a different page. */
		}

		assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( atomic_read(&head->__previous_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&head->__next_link_State) == __mm_virtpage_link_State_Removing );

		assert ( structof(head, freelist, mm_virtpage_t) != NULL );
		assert ( mm_virtpage_is_valid(structof(head, freelist, mm_virtpage_t)) );
		assert ( head->blk_level == pagelist->list.blk_level );

		assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( reference_counter_read(&head->refcounter) == 1 );

		/* ________________________________________________________________________________________ */

		previous	= head->previous;	assert ( previous != NULL );
		next		= head->next;		assert ( next != NULL );

		/* ________________________________________________________________________________________ */

		assert ( previous != head && next != head );

		assert ( (previous != &pagelist->list && mm_virtpage_is_valid(structof(previous, freelist, mm_virtpage_t))) || previous == &pagelist->list );
		assert ( (next != &pagelist->list && mm_virtpage_is_valid(structof(next, freelist, mm_virtpage_t))) || next == &pagelist->list );

		if ( !atomic_compare_exchange(&previous->__next_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write_short(&head->__link_State, __mm_virtpage_link_State_Consistent);
			reference_counter_reset(&head->refcounter);
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_pick_op) )
				published_successfully = true;
			continue;	/* retry and attempt to pick possibly a different page. */
		}

		assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( atomic_read(&head->__previous_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&head->__next_link_State) == __mm_virtpage_link_State_Removing );
		assert ( reference_counter_read(&head->refcounter) == 1 );
		assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );

		if ( !atomic_compare_exchange(&next->__previous_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
			atomic_write_short(&head->__link_State, __mm_virtpage_link_State_Consistent);
			reference_counter_reset(&head->refcounter);
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_virtpage_publish_pending_operation(&pending_pick_op) )
				published_successfully = true;
			continue;	/* retry and attempt to pick possibly a different page. */
		}

		rollback_on_completion = true;

		assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( atomic_read(&head->__previous_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&head->__next_link_State) == __mm_virtpage_link_State_Removing );

		assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
		assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

		assert ( reference_counter_read(&head->refcounter) == 1 );

		break;

	} /* while */

	if ( published_successfully ) {
		/* Signal other concurrent threads that helping with this pending page picking is no logner needed. */
		mm_virtpage_unpublish_pending_operation(&pending_pick_op);
		mm_virtpage_wait_pending_operation(&pending_pick_op);
	}

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_pick_op) );

	if ( mm_virtpage_pending_operation_is_completed(&pending_pick_op) ) {

		assert ( pending_pick_op.pick_ctrl.out_page != NULL );
		assert ( pending_pick_op.pick_ctrl.pagelist == pagelist );

		mm_virtpage_pagelist_t *const out_page = pending_pick_op.pick_ctrl.out_page;
		assert ( mm_virtpage_is_valid(structof(out_page, freelist, mm_virtpage_t)) );

		if ( rollback_on_completion ) {
			assert ( (next != &pagelist->list && mm_virtpage_is_valid(structof(next, freelist, mm_virtpage_t))) || next == &pagelist->list );
			assert ( (previous != &pagelist->list && mm_virtpage_is_valid(structof(previous, freelist, mm_virtpage_t))) || previous == &pagelist->list );
			assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );
			atomic_write(&next->__previous_link_State, __mm_virtpage_link_State_Consistent);
			assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
			atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
			assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
			atomic_write_short(&head->__link_State, __mm_virtpage_link_State_Consistent);
		}

		mm_percpu(pagelist->phase).pick = next;

#if 0
		if ( !( (next != &pagelist->list && mm_virtpage_is_valid(structof(next, freelist, mm_virtpage_t))) || next == &pagelist->list ) )
			printf("%s: cpu%d: next=%p, &pagelist->list=%p." __CONSOLE_ENDL, __func__, __sys_current_cpu_index, next, &pagelist->list);
		assert ( (next != &pagelist->list && mm_virtpage_is_valid(structof(next, freelist, mm_virtpage_t))) || next == &pagelist->list );
#endif

		function_postcondition ( out_page->blk_level == pagelist->list.blk_level );
		function_postcondition ( mm_virtpage_is_valid(structof(out_page, freelist, mm_virtpage_t)) );
		function_postcondition ( mm_virtpage_block_level(structof(out_page, freelist, mm_virtpage_t)) == pagelist->list.blk_level );
		function_postcondition ( reference_counter_read(&out_page->refcounter) == 1 );

		function_postcondition ( out_page != NULL );
		function_postcondition ( mm_virtpage_is_valid(structof(out_page, freelist, mm_virtpage_t)) );

		return out_page;
	}

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_pick_op) );
	assert ( !mm_virtpage_pending_operation_is_completed(&pending_pick_op) );

	assert ( head != NULL );
	assert ( head != &pagelist->list );

	assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
	assert ( atomic_read(&head->__previous_link_State) == __mm_virtpage_link_State_Removing );
	assert ( atomic_read(&head->__next_link_State) == __mm_virtpage_link_State_Removing );

	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

	assert ( reference_counter_read(&head->refcounter) == 1 );

	assert ( previous->next == head );
	assert ( next->previous == head );

	/* ________________________________________________________________________________________ */

	/* Remove the page from the list by unlinking it from its (immediate) neighbors. */
	next->previous = previous;
	previous->next = next;

	/* ________________________________________________________________________________________ */

	assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
	assert ( atomic_read(&head->__previous_link_State) == __mm_virtpage_link_State_Removing );
	assert ( atomic_read(&head->__next_link_State) == __mm_virtpage_link_State_Removing );
	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

	function_postcondition ( (head->previous != head && head->previous->next != head) || (head->previous == head ) );
	function_postcondition ( (head->next != head && head->next->previous != head) || (head->next == head ) );
	function_postcondition ( previous != head && next != head );
	function_postcondition ( previous->next != head );
	function_postcondition ( next->previous != head );

	assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

	/* Try to help a concurrent foreign thread by attempting to commit its pending operation. */
//	__mm_page_commit_foreign_pending_operation(next, &pagelist->list, &pending_pick_op);

	assert ( atomic_read(&head->__link_State) == __mm_virtpage_link_State_Removing_Both );
	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

	function_postcondition ( reference_counter_read(&head->refcounter) == 1 );
	function_postcondition ( mm_virtpage_block_level(structof(head, freelist, mm_virtpage_t)) == pagelist->list.blk_level );

	atomic_write(&next->__previous_link_State, __mm_virtpage_link_State_Consistent);
	atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
	atomic_write_short(&head->__link_State, __mm_virtpage_link_State_Consistent);

	mm_percpu(pagelist->phase).pick = next;

	assert ( (next != &pagelist->list && mm_virtpage_is_valid(structof(next, freelist, mm_virtpage_t))) || next == &pagelist->list );

	function_postcondition ( head != NULL );
	function_postcondition ( mm_virtpage_is_valid(structof(head, freelist, mm_virtpage_t)) );

	ON_DEBUG ( mm_virtpage_t *const _head = structof(head, freelist, mm_virtpage_t); )

	function_postcondition (		(_head->freelist.previous != &_head->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&_head->freelist.previous->next) != &_head->freelist)
									|| _head->freelist.previous == &_head->freelist );
	function_postcondition (		(_head->freelist.next != &_head->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&_head->freelist.next->previous) != &_head->freelist)
									|| _head->freelist.next == &_head->freelist );

	return head;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __remove_virtpage_from_its_pagelist
 * Description   : Remove a virtual page @virtpage from the pagelist @pagelist.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @virtpage - The virtual page to remove.
 *                 @pagelist - The pagelist to remove the page @page from.
 ******************************************************************************************************/

static void
__remove_virtpage_from_its_pagelist (mm_virtpage_pagelist_t *const virtpage)
{
	debug_printf_function_trace("virtpage=%p", virtpage);

	function_precondition ( virtpage != NULL );
	function_precondition ( 	mm_virtpage_is_valid(structof(virtpage, freelist, mm_virtpage_t))
									||	mm_virtpage_is_valid(structof(virtpage, pagelist, mm_virtpage_t)) );
	function_precondition ( virtpage->previous != NULL );
	function_precondition ( virtpage->next != NULL );
	function_precondition ( reference_counter_read(&virtpage->refcounter) == 1 );

	mm_virtpage_pagelist_t* previous = NULL;
	mm_virtpage_pagelist_t* next = NULL;

	mm_virtpage_pending_op_descriptor_t pending_remove_op;
	mm_virtpage_pending_operation_initialize(&pending_remove_op, virtpage);

	pending_remove_op.type					= __mm_virtpage_pending_op_Removing;
	pending_remove_op.remove_ctrl.page	= virtpage;

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_remove_op) );
	assert ( !mm_virtpage_pending_operation_is_completed(&pending_remove_op) );

	bool published_successfully = false;
	bool rollback_on_completion = false;

	while ( !mm_virtpage_pending_operation_is_completed(&pending_remove_op) ) {

		/* Publish the insertion operation of this virtpage so that other potential concurrent threads can help. */
		if ( mm_virtpage_publish_pending_operation(&pending_remove_op) )
			published_successfully = true;

		if ( !atomic_compare_exchange(&virtpage->__link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Removing_Both) )
			continue;

		assert ( atomic_read(&virtpage->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( atomic_read(&virtpage->__previous_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&virtpage->__next_link_State) == __mm_virtpage_link_State_Removing );

		assert ( atomic_read(&virtpage->__previous_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&virtpage->__next_link_State) == __mm_virtpage_link_State_Removing );

		assert ( reference_counter_read(&virtpage->refcounter) == 1 );
		assert ( !mm_virtpage_pagelist_is_empty(virtpage) );

		previous	= virtpage->previous;	assert ( previous != NULL );
		next		= virtpage->next;			assert ( next != NULL );

		assert ( previous != virtpage && next != virtpage );

		/*
		 * Remove @virtpage from the pagelist @pagelist.
		 */

		if ( !atomic_compare_exchange(&previous->__next_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write_short(&virtpage->__link_State, __mm_virtpage_link_State_Consistent);
			continue;
		}

		assert ( atomic_read(&virtpage->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
		assert ( reference_counter_read(&virtpage->refcounter) == 1 );

		if ( !atomic_compare_exchange(&next->__previous_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
			atomic_write_short(&virtpage->__link_State, __mm_virtpage_link_State_Consistent);
			continue;
		}

		rollback_on_completion = true;

		assert ( atomic_read(&virtpage->__link_State) == __mm_virtpage_link_State_Removing_Both );
		assert ( atomic_read(&virtpage->__previous_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&virtpage->__next_link_State) == __mm_virtpage_link_State_Removing );
		assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
		assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

		assert ( reference_counter_read(&virtpage->refcounter) == 1 );

		assert ( pending_remove_op.remove_ctrl.page == virtpage );
		assert ( atomic_read(&pending_remove_op.remove_ctrl.page->__link_State) == __mm_virtpage_link_State_Removing_Both );

		break;

	} /* while */

	if ( published_successfully ) {
		/* Signal other concurrent threads that helping with this pending virtpage removal is no logner needed. */
		mm_virtpage_unpublish_pending_operation(&pending_remove_op);
		mm_virtpage_wait_pending_operation(&pending_remove_op);
	}

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_remove_op) );

	if ( mm_virtpage_pending_operation_is_completed(&pending_remove_op) ) {

		if ( rollback_on_completion ) {
			assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );
			atomic_write(&next->__previous_link_State, __mm_virtpage_link_State_Consistent);
			assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
			atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
			assert ( atomic_read(&virtpage->__next_link_State) == __mm_virtpage_link_State_Removing );
			atomic_write_short(&virtpage->__link_State, __mm_virtpage_link_State_Consistent);
		}

		function_postcondition ( (virtpage->previous != virtpage && virtpage->previous->next != virtpage) || (virtpage->previous == virtpage) );
		function_postcondition ( (virtpage->next != virtpage && virtpage->next->previous != virtpage) || (virtpage->next == virtpage) );
		function_postcondition ( reference_counter_read(&virtpage->refcounter) == 1 );
		function_postcondition ( (virtpage->previous != virtpage && atomic_pointer_read(&virtpage->previous->next) != virtpage) || virtpage->previous == virtpage );
		function_postcondition ( (virtpage->next != virtpage && atomic_pointer_read(&virtpage->next->previous) != virtpage) || virtpage->next == virtpage );

		return;
	}

	assert ( !mm_virtpage_pending_operation_is_in_progress(&pending_remove_op) );
	assert ( !mm_virtpage_pending_operation_is_completed(&pending_remove_op) );

	assert ( atomic_read(&virtpage->__link_State) == __mm_virtpage_link_State_Removing_Both );
	assert ( atomic_read(&virtpage->__previous_link_State) == __mm_virtpage_link_State_Removing );
	assert ( atomic_read(&virtpage->__next_link_State) == __mm_virtpage_link_State_Removing );

	assert ( reference_counter_read(&virtpage->refcounter) == 1 );

	assert ( atomic_read(&previous->__next_link_State) == __mm_virtpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_virtpage_link_State_Updating );

	assert ( virtpage->previous == previous );
	assert ( virtpage->next == next );
	assert ( 	mm_virtpage_is_valid(structof(virtpage, freelist, mm_virtpage_t))
				|| mm_virtpage_is_valid(structof(virtpage, pagelist, mm_virtpage_t)) );

	assert ( previous != virtpage );
	assert ( previous->next == virtpage );
	assert ( next != virtpage );
	assert ( next->previous == virtpage );

	previous->next = next;
	next->previous = previous;

	/* Try to help a concurrent foreign thread by attempting to commit its pending operation. */
//	__mm_page_commit_foreign_pending_operation(next, previous, &pending_remove_op);

	atomic_write(&next->__previous_link_State, __mm_virtpage_link_State_Consistent);
	atomic_write(&previous->__next_link_State, __mm_virtpage_link_State_Consistent);
	atomic_write_short(&virtpage->__link_State, __mm_virtpage_link_State_Consistent);

	function_postcondition ( (virtpage->previous != virtpage && virtpage->previous->next != virtpage) || (virtpage->previous == virtpage) );
	function_postcondition ( (virtpage->next != virtpage && virtpage->next->previous != virtpage) || (virtpage->next == virtpage) );
	function_postcondition ( reference_counter_read(&virtpage->refcounter) == 1 );

	function_postcondition ( (virtpage->previous != virtpage && atomic_pointer_read(&virtpage->previous->next) != virtpage) || virtpage->previous == virtpage );
	function_postcondition ( (virtpage->next != virtpage && atomic_pointer_read(&virtpage->next->previous) != virtpage) || virtpage->next == virtpage );
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __return_virtpage_to_freelist
 * Description   : Return a page back to the address space and try to coalesce it recursively with
 *                 buddies in case they are available and are also free.
 ******************************************************************************************************/

static bool
__return_virtpage_to_freelist (mm_virtpage_t *const virtpage)
{
	debug_printf_function_trace("virtpage=%p", virtpage);

	address_space_t *const addrspace = mm_virtpage_address_space(virtpage);

	function_precondition ( addrspace != NULL );

	const memory_allocator_t *const memory_allocator =
		(memory_allocator_of(addrspace) != NULL) ? memory_allocator_of(addrspace) : __sys_kmem;

	function_precondition ( virtpage != NULL );
	function_precondition ( mm_virtpage_is_valid(virtpage) );
	function_precondition ( mm_virtpage_block_level(virtpage) < addrspace->as_nr_vpgfl_block_levels );
	function_precondition ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	function_precondition ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );

	function_precondition ( virtpage->pagelist.previous->next == &virtpage->pagelist );
	function_precondition ( virtpage->pagelist.next->previous == &virtpage->pagelist );

	function_precondition (		(virtpage->freelist.previous != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.previous->next) != &virtpage->freelist)
									|| virtpage->freelist.previous == &virtpage->freelist );
	function_precondition (		(virtpage->freelist.next != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.next->previous) != &virtpage->freelist)
									|| virtpage->freelist.next == &virtpage->freelist );

	mm_virtpage_t* merged_virtpage = virtpage;

	assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );

	unsigned int blk_lvl = mm_virtpage_block_level(virtpage);

	debug_printf_trace("virtpageblock=%p, start_level=%u.", virtpage, blk_lvl);

	/*
	 * Scan the blocks freelists trying to recursively merge the virtpage @merged_virtpage with buddies on
	 * its current level and with buddies on higher levels.
	 */

	while ( blk_lvl < addrspace->as_nr_vpgfl_block_levels ) {

		assert (			(merged_virtpage->freelist.previous != &merged_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&merged_virtpage->freelist.previous->next) != &merged_virtpage->freelist)
					|| merged_virtpage->freelist.previous == &merged_virtpage->freelist );
		assert (			(merged_virtpage->freelist.next != &merged_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&merged_virtpage->freelist.next->previous) != &merged_virtpage->freelist)
					|| merged_virtpage->freelist.next == &merged_virtpage->freelist );

		mm_virtpage_pagelist_t *const buddy_pagelist =
				( virtpage->pagelist.next != &virtpage->pagelist ) ? virtpage->pagelist.next
			: ( virtpage->pagelist.previous != &virtpage->pagelist ) ? virtpage->pagelist.previous : NULL;

		if ( buddy_pagelist == NULL )
			break;

		mm_virtpage_t *const buddy_virtpage = structof(buddy_pagelist, pagelist, mm_virtpage_t);
		assert ( mm_virtpage_is_valid(buddy_virtpage) );

		/* attempt to lock @buddy from foreign threads changes. */
		if ( !reference_counter_compare_exchange(mm_virtpage_refcounter(buddy_virtpage), 0, 1) )
			break;

		/* Check whether @buddy is available to be merged into @virtpage to form a new virtpageblock of a higher level. */
		if ( !test_virtpages_can_be_buddies(merged_virtpage, buddy_virtpage) ) {
			reference_counter_reset(mm_virtpage_refcounter(buddy_virtpage));
			break;
		}

		assert ( mm_virtpage_is_valid(buddy_virtpage) );
		assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );
		assert ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpage)) == 1 );

		/* Remove the buddy virtpage from the freelist: The buddy seizes to be a virtpage available for
		 * allocation but rather a part of a virtpageblock so it's going to be reentered as a merged virtpageblock
		 * on a freelist of a higher block level.
		 */
		__remove_virtpage_from_its_freelist(&buddy_virtpage->freelist);

		assert ( buddy_virtpage != virtpage );
		assert ( mm_virtpage_is_valid(buddy_virtpage) );
		assert ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpage)) == 1 );
		assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );

		assert (			(buddy_virtpage->freelist.previous != &buddy_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.previous->next) != &buddy_virtpage->freelist)
					|| buddy_virtpage->freelist.previous == &buddy_virtpage->freelist );
		assert (			(buddy_virtpage->freelist.next != &buddy_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.next->previous) != &buddy_virtpage->freelist)
					|| buddy_virtpage->freelist.next == &buddy_virtpage->freelist );

		/* Merge the virtpage with its buddy to form a new virtpageblock */
		merged_virtpage = coalesce_virtpage_buddies_into_virtpageblock(merged_virtpage, buddy_virtpage, memory_allocator);

		assert (			(merged_virtpage->freelist.previous != &merged_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&merged_virtpage->freelist.previous->next) != &merged_virtpage->freelist)
					|| merged_virtpage->freelist.previous == &merged_virtpage->freelist );
		assert (			(merged_virtpage->freelist.next != &merged_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&merged_virtpage->freelist.next->previous) != &merged_virtpage->freelist)
					|| merged_virtpage->freelist.next == &merged_virtpage->freelist );

		assert (			(buddy_virtpage->freelist.previous != &buddy_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.previous->next) != &buddy_virtpage->freelist)
					|| buddy_virtpage->freelist.previous == &buddy_virtpage->freelist );
		assert (			(buddy_virtpage->freelist.next != &buddy_virtpage->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.next->previous) != &buddy_virtpage->freelist)
					|| buddy_virtpage->freelist.next == &buddy_virtpage->freelist );

		assert ( mm_virtpage_is_valid(merged_virtpage) );

		assert ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpage)) == 1 );
		assert ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
		assert ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );
		assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );

		blk_lvl++;

	} /* while */

	assert ( blk_lvl < addrspace->as_nr_vpgfl_block_levels );

	assert ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );

	assert (			(virtpage->freelist.previous != &virtpage->freelist
					&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.previous->next) != &virtpage->freelist)
				|| virtpage->freelist.previous == &virtpage->freelist );
	assert (			(virtpage->freelist.next != &virtpage->freelist
					&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.next->previous) != &virtpage->freelist)
				|| virtpage->freelist.next == &virtpage->freelist );

	assert (			(merged_virtpage->freelist.previous != &merged_virtpage->freelist
					&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&merged_virtpage->freelist.previous->next) != &merged_virtpage->freelist)
				|| merged_virtpage->freelist.previous == &merged_virtpage->freelist );
	assert (			(merged_virtpage->freelist.next != &merged_virtpage->freelist
					&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&merged_virtpage->freelist.next->previous) != &merged_virtpage->freelist)
				|| merged_virtpage->freelist.next == &merged_virtpage->freelist );

	const unsigned int mpgblklvl = mm_virtpage_block_level(merged_virtpage);
	const unsigned int mpgalignlvl = mm_virtpage_alignment_level_adjusted(merged_virtpage, addrspace);

	mm_addrspace_virtpage_freelist_t *const freelist = addrspace->as_vpgblk_freelist;

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );
	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	function_postcondition ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );

	/*
	 * Add the merged virtpage @merged_virtpage to the freelist. */

	assert ( mm_virtpage_is_valid(merged_virtpage) );
	assert ( mm_virtpage_alignment_level_adjusted(merged_virtpage, addrspace) == mpgalignlvl );
	assert ( mm_virtpage_block_level(merged_virtpage) == mpgblklvl );
	assert ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	assert ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );
	assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );

	mm_addrspace_pagelist_t *const selected_pagelist = &freelist->align_pagelists[mpgalignlvl].blk_pagelists[mpgblklvl];

	/* In case this thread helped a different thread to @merged_virtpage right after @merged_virtpage was pushed to the
	 * freelist abort the freeing of this virtpage.
	 */
	if ( __push_virtpage_to_pagelist(&merged_virtpage->freelist, selected_pagelist) == NULL )
		return false;

	assert ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	assert ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );
	assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );
	/* assert that @merged_virtpage is now part of the freelist and that freelist is not empty. */
	assert ( merged_virtpage->freelist.previous != NULL );
	assert ( merged_virtpage->freelist.previous->next == &merged_virtpage->freelist );
	/* assert that @merged_virtpage is now part of the freelist and that freelist is not empty. */
	assert ( merged_virtpage->freelist.next != NULL );
	assert ( merged_virtpage->freelist.next->previous == &merged_virtpage->freelist );

	/* Immediately after resetting of @merged_virtpage's refcounter this virtpage might be allocated
	 * by a different (a.k.a here as "foreign") thread (i.e. "snatched").
	 * Consequently, no change nor reference to @merge_page's beyond this point are allowed by this thread.
	 */
	reference_counter_reset(mm_virtpage_refcounter(merged_virtpage));

	/* Once the reference counter of @merged_virtpage is returned back to zero it might be snatched
	 * immediately by a different thread before the current thread had a chance to update the
	 * @freelist's free and used bitmaps below. However, besides a slight performance hit there's
	 * no harm in having the freebitmaps indicating there's a free virtpage when in fact there isn't any. */

	assert ( mpgblklvl < BITS_IN_LONG );

	const unsigned long blk_freebitmap = 1ul << mpgblklvl;
	atomic_or(&freelist->align_pagelists[mpgalignlvl].free_bitmap, &blk_freebitmap);

	assert ( mpgalignlvl < BITS_IN_LONG );

	const unsigned long align_freebitmap = 1ul << mpgalignlvl;
	atomic_or(&freelist->free_bitmap, &align_freebitmap);

	return true;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : process_allocated_virtpageblock
 * Description   : Recursively split a @pageblock and add its buddies to the block freelist @freelist
 *                 at the respective level until the pageblock comprise exactly @nr_required_pages pages.
 * --------------------------------------------------------------------------------------------------------
 * Return        : The processed @pageblock.
 **********************************************************************************************************/

static mm_virtpage_t *
process_allocated_virtpageblock (mm_virtpage_t *const virtpageblock, const unsigned long nr_required_pages,
											mm_addrspace_virtpage_freelist_t *const freelist, const memory_allocator_t *const memory_allocator)
{
	debug_printf_function_trace("virtpageblock=%p,nr_required_pages=%lu,freelist=%p,memory_allocator=%p",
										 virtpageblock, nr_required_pages, freelist, memory_allocator);

	function_precondition ( virtpageblock != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( mm_virtpage_is_valid(virtpageblock) );
	function_precondition ( reference_counter_read(mm_virtpage_refcounter(virtpageblock)) == 1 );
	function_precondition ( reference_counter_read(&virtpageblock->pagelist.refcounter) == 1 );

	function_precondition (			(virtpageblock->freelist.previous != &virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.previous->next) != &virtpageblock->freelist)
									|| virtpageblock->freelist.previous == &virtpageblock->freelist );
	function_precondition (			(virtpageblock->freelist.next != &virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.next->previous) != &virtpageblock->freelist)
									|| virtpageblock->freelist.next == &virtpageblock->freelist );

	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );

	const unsigned int start_level = mm_virtpage_block_level(virtpageblock);
	assert ( start_level < BITS_IN_LONG );
	const unsigned long nr_start_pages = (1ul << start_level);

	if ( start_level == 0 )
		return virtpageblock;

	debug_printf_trace("virtpageblock=%p, start_level=%u, nr_start_pages=%'lu -> nr_required_pages=%'lu.",
							 virtpageblock, start_level, nr_start_pages, nr_required_pages);

	if ( unlikely ( nr_start_pages == nr_required_pages ) )
		return virtpageblock;	/* no further processing is needed */

	assert ( nr_start_pages >= nr_required_pages );

	unsigned int curr_blk_lvl = start_level;
	long total_pages = nr_start_pages;

	/* Partition the pageblock recursively into smaller pageblocks up to (single) pages.
	 */
	while ( (total_pages >> 1) >= (long) nr_required_pages && curr_blk_lvl > 0 ) {

		/* Attempt at splitting the virtpageblock into two smaller virtpageblocks in order to satify the
		 * request in the most economical way possible.
		 */
		mm_virtpage_t *const buddy_virtpageblock =
			split_virtpageblock(virtpageblock, &curr_blk_lvl, memory_allocator);

		if ( buddy_virtpageblock == NULL )
			break;

		assert ( mm_virtpage_is_valid(buddy_virtpageblock) );
		assert ( mm_virtpage_block_level(virtpageblock) < BITS_IN_LONG );
		assert ( reference_counter_read(mm_virtpage_refcounter(virtpageblock)) == 1 );
		assert ( reference_counter_read(&virtpageblock->pagelist.refcounter) == 1 );

		assert (			(virtpageblock->freelist.previous != &virtpageblock->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.previous->next) != &virtpageblock->freelist)
					|| virtpageblock->freelist.previous == &virtpageblock->freelist );
		assert (			(virtpageblock->freelist.next != &virtpageblock->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.next->previous) != &virtpageblock->freelist)
					|| virtpageblock->freelist.next == &virtpageblock->freelist );

		assert (			(buddy_virtpageblock->freelist.previous != &buddy_virtpageblock->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpageblock->freelist.previous->next) != &buddy_virtpageblock->freelist)
					|| buddy_virtpageblock->freelist.previous == &buddy_virtpageblock->freelist );
		assert (			(buddy_virtpageblock->freelist.next != &buddy_virtpageblock->freelist
						&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpageblock->freelist.next->previous) != &buddy_virtpageblock->freelist)
					|| buddy_virtpageblock->freelist.next == &buddy_virtpageblock->freelist );

		assert ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpageblock)) == 1 );
		assert ( reference_counter_read(&buddy_virtpageblock->pagelist.refcounter) == 1 );

		assert ( (buddy_virtpageblock->freelist.previous != &buddy_virtpageblock->freelist && buddy_virtpageblock->freelist.previous->next != &buddy_virtpageblock->freelist)
					|| (buddy_virtpageblock->freelist.previous == &buddy_virtpageblock->freelist) );
		assert ( (buddy_virtpageblock->freelist.next != &buddy_virtpageblock->freelist && buddy_virtpageblock->freelist.next->previous != &buddy_virtpageblock->freelist)
					|| (buddy_virtpageblock->freelist.next == &buddy_virtpageblock->freelist) );

		buddy_virtpageblock->address_space = virtpageblock->address_space;

		assert ( buddy_virtpageblock != NULL );
		assert ( buddy_virtpageblock != virtpageblock );
		assert ( mm_virtpage_is_valid(buddy_virtpageblock) );
		assert ( mm_virtpage_block_level(buddy_virtpageblock) < BITS_IN_LONG );
		assert ( mm_virtpage_address_space(buddy_virtpageblock) != NULL );
		assert ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpageblock)) == 1 );
		assert ( reference_counter_read(&buddy_virtpageblock->pagelist.refcounter) == 1 );

		address_space_t *const addrspace = virtpageblock->address_space;

		const unsigned int blk_lvl = mm_virtpage_block_level(buddy_virtpageblock);
		const unsigned int align_lvl = mm_virtpage_alignment_level_adjusted(buddy_virtpageblock, addrspace);

		assert ( align_lvl < addrspace->as_nr_vpgfl_alignment_levels );
		assert ( blk_lvl < addrspace->as_nr_vpgfl_block_levels );

		/*
		 * Add @buddy_virtpageblock to the @addrspace's ordered virtpageblocks list.
		 *                                                                                  Previous                                Next
		 *  .________________________________.      ._______________.________________.      | ._______________.  .________________. |
		 *  |         virtpageblock          | ===> | virtpageblock | buddypageblock | ===> \>| virtpageblock |->| buddypageblock |-/
		 *  .--------------------------------.      .---------------.----------------.        .---------------.  .----------------'
		 */

		mm_virtpage_pagelist_add(&buddy_virtpageblock->pagelist, &virtpageblock->pagelist, virtpageblock->pagelist.next);

		mm_addrspace_pagelist_t *const selected_freelist =
			&addrspace->as_vpgblk_freelist->align_pagelists[align_lvl].blk_pagelists[blk_lvl];

		/* Add @buddy_virtpageblock to the blocks freelist (insert at the tail) */
		mm_addrspace_add_virtpage_to_list_tail(&buddy_virtpageblock->freelist, selected_freelist);

		assert ( buddy_virtpageblock->freelist.blk_level == blk_lvl );

		reference_counter_reset(mm_virtpage_refcounter(buddy_virtpageblock));

		const unsigned long freebitmap = 1ul << mm_virtpage_block_level(buddy_virtpageblock);
		atomic_or(&freelist->free_bitmap, &freebitmap);

		debug_printf_trace("The virtual pageblock %p (vpn=%lu,virtaddr=%p,align_level=%u,blk_level=%u) was added to the freelist %p and pagelist %p of addrspace ‘%s’ (%p).",
			buddy_virtpageblock, mm_virtpage_vpn(buddy_virtpageblock), mm_virtpage_virtual_address(buddy_virtpageblock),
			mm_virtpage_alignment_level(buddy_virtpageblock), mm_virtpage_block_level(buddy_virtpageblock),
			selected_freelist, &addrspace->as_vpgblk_pagelist, mm_addrspace_name(addrspace), addrspace);

		assert ( curr_blk_lvl < BITS_IN_LONG );
		total_pages -= (long)(1ul << curr_blk_lvl);

	} /* while */

	function_postcondition ( (1ul << mm_virtpage_block_level(virtpageblock)) >= nr_required_pages );

	function_postcondition (		(virtpageblock->freelist.previous != &virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.previous->next) != &virtpageblock->freelist)
									|| virtpageblock->freelist.previous == &virtpageblock->freelist );
	function_postcondition (		(virtpageblock->freelist.next != &virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.next->previous) != &virtpageblock->freelist)
									|| virtpageblock->freelist.next == &virtpageblock->freelist );

	return virtpageblock;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : split_virtpageblock
 * Description   : Split one pageblock into two pageblocks.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @pageblock - The page descriptor of the pageblock to be split.
 * Return        : The page @pageblock after partitioning and its buddy page @out_buddyp.
 ******************************************************************************************************/

static mm_virtpage_t *
split_virtpageblock (mm_virtpage_t *const virtpageblock, unsigned int* new_levelp, const memory_allocator_t *const memory_allocator)
{
	debug_printf_function_trace("virtpageblock=%p,new_levelp=%p,memory_allocator=%p", virtpageblock, new_levelp, memory_allocator);

	function_precondition ( virtpageblock != NULL );
	function_precondition ( new_levelp != NULL );
	function_precondition ( *new_levelp > 0 );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );
	function_precondition ( mm_virtpage_is_valid(virtpageblock) );
	function_precondition ( reference_counter_read(mm_virtpage_refcounter(virtpageblock)) == 1 );
	function_precondition ( reference_counter_read(&virtpageblock->pagelist.refcounter) == 1 );

	function_precondition (		(virtpageblock->freelist.previous != &virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.previous->next) != &virtpageblock->freelist)
									|| virtpageblock->freelist.previous == &virtpageblock->freelist );
	function_precondition (		(virtpageblock->freelist.next != &virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpageblock->freelist.next->previous) != &virtpageblock->freelist)
									|| virtpageblock->freelist.next == &virtpageblock->freelist );

	debug_printf_trace("Splitting the virtual pageblock (virtpage=%p,vpn=%lu,virtaddr=%p,align_lvl=%u,blk_lvl=%u)... ",
		virtpageblock, mm_virtpageblock_vpn(virtpageblock), mm_virtpageblock_virtual_address(virtpageblock),
		mm_virtpageblock_alignment_level(virtpageblock), mm_virtpageblock_blklevel(virtpageblock));

	ON_FUNCTION_TRACE (const unsigned int old_blk_lvl = mm_virtpageblock_blklevel(virtpageblock));
	ON_FUNCTION_TRACE (const unsigned int old_align_lvl = mm_virtpageblock_alignment_level(virtpageblock));

	const unsigned int new_blk_lvl = *new_levelp - 1;
	function_precondition ( new_blk_lvl < BITS_IN_LONG );

	/* Allocate a virtual pageblock descriptor for the current virtpageblock.
	 */
	mm_virtpage_t *const buddy_virtpageblock =
		memory_allocator->allocate(memory_allocator, sizeof(*buddy_virtpageblock));

	if ( unlikely ( buddy_virtpageblock == NULL ) ) {
		debug_printf_trace("FAILURE: Could not split the virtual pageblock %p (virtaddr=%p,vpn=%lu,blk_lvl=%u)  - Out of memory ! ",
								 virtpageblock, mm_virtpage_virtual_address(virtpageblock), mm_virtpage_vpn(virtpageblock), mm_virtpage_block_level(virtpageblock));
		return NULL;
	}

	virtpageblock->blk_level =
		virtpageblock->freelist.blk_level = new_blk_lvl;

	buddy_virtpageblock->virtual_address.address	=
		mm_virtpage_virtual_address(virtpageblock) + mm_virtpage_size(virtpageblock);

	buddy_virtpageblock->blk_level =
		buddy_virtpageblock->freelist.blk_level = new_blk_lvl;

	buddy_virtpageblock->address_space = virtpageblock->address_space;

	mm_virtpage_pagelist_init(&buddy_virtpageblock->pagelist);
	mm_virtpage_pagelist_init(&buddy_virtpageblock->freelist);

	reference_counter_init(&buddy_virtpageblock->pagelist.refcounter);
	reference_counter_init(mm_virtpage_refcounter(buddy_virtpageblock));

	assert ( mm_virtpage_pagelist_is_empty(&buddy_virtpageblock->pagelist) );
	assert ( mm_virtpage_pagelist_is_empty(&buddy_virtpageblock->freelist) );

	*new_levelp = new_blk_lvl;
	function_precondition ( *new_levelp < BITS_IN_LONG );

	debug_printf_trace("The buddy is (virtpage=%p,vpn=%lu,virtaddr=%p,align_lvl=%u,blk_lvl=%u).",
		buddy_virtpageblock, mm_virtpage_vpn(buddy_virtpageblock), mm_virtpage_virtual_address(buddy_virtpageblock),
		mm_virtpage_alignment_level(buddy_virtpageblock), mm_virtpage_block_level(buddy_virtpageblock));

	debug_printf_trace("The virtpageblock (virtpage=%p,vpn=%lu,virtaddr=%p,align_lvl=%u,blk_lvl=%u) was split into "
		"virtual page (virtpage=%p,vpn=%lu,virtaddr=%p,align_lvl=%u,blklvl=%u) and buddy virtpageblock "
		"(virtpage=%p,vpn=%lu,virtaddr=%p,align_lvl=%u,blklvl=%u).",
		virtpageblock, mm_virtpageblock_vpn(virtpageblock), mm_virtpageblock_virtual_address(virtpageblock),
		old_align_lvl, old_blk_lvl,
		virtpageblock, mm_virtpage_vpn(virtpageblock), mm_virtpageblock_virtual_address(virtpageblock),
		mm_virtpage_alignment_level(virtpageblock), mm_virtpage_block_level(virtpageblock),
		buddy_virtpageblock, mm_virtpage_vpn(buddy_virtpageblock), mm_virtpage_virtual_address(buddy_virtpageblock),
		mm_virtpage_alignment_level(buddy_virtpageblock), mm_virtpage_block_level(buddy_virtpageblock));

	function_postcondition ( mm_virtpage_is_valid(virtpageblock) );
	function_postcondition ( mm_virtpage_is_valid(buddy_virtpageblock) );

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(virtpageblock)) == 1 );
	function_postcondition ( reference_counter_read(&virtpageblock->pagelist.refcounter) == 1 );
	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpageblock)) == 1 );
	function_postcondition ( reference_counter_read(&buddy_virtpageblock->pagelist.refcounter) == 1 );

	function_postcondition ( mm_virtpage_block_level(virtpageblock) == mm_virtpage_block_level(buddy_virtpageblock) );

	function_postcondition ( mm_virtpage_block_level(virtpageblock) < BITS_IN_LONG );
	function_postcondition ( mm_virtpage_block_level(buddy_virtpageblock) < BITS_IN_LONG );

	function_postcondition ( !__check_for_addition_overflow(mm_virtpage_block_level(virtpageblock), 1ul << mm_virtpage_block_level(virtpageblock)) );
	function_postcondition ( !__check_for_addition_overflow(mm_virtpage_block_level(buddy_virtpageblock), 1ul << mm_virtpage_block_level(buddy_virtpageblock)) );

	function_postcondition ( (mm_virtpage_vpn(virtpageblock) + mm_virtpage_length(virtpageblock)) == mm_virtpage_vpn(buddy_virtpageblock) );
	function_postcondition ( (mm_virtpage_vpn(buddy_virtpageblock) - mm_virtpage_length(virtpageblock)) == mm_virtpage_vpn(virtpageblock) );

	function_postcondition (		(buddy_virtpageblock->freelist.previous != &buddy_virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpageblock->freelist.previous->next) != &buddy_virtpageblock->freelist)
									|| buddy_virtpageblock->freelist.previous == &buddy_virtpageblock->freelist );
	function_postcondition (		(buddy_virtpageblock->freelist.next != &buddy_virtpageblock->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpageblock->freelist.next->previous) != &buddy_virtpageblock->freelist)
									|| buddy_virtpageblock->freelist.next == &buddy_virtpageblock->freelist );

	return buddy_virtpageblock;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : coalesce_virtpage_buddies_into_virtpageblock
 * Description   : Merge two buddy pages into one pageblock. In other words perform the reverse of
 *                 the function `split_virtpageblock' which split a virtpage into two virtpageblocks.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @page  - The page descriptor of the first page to be merged.
 *                 @buddy - The page descriptor of the second page to be merged.
 * Return        : The page descriptor of the merged pageblock of @page and @buddy.
 * --------------------------------------------------------------------------------------------------------
 * Notes         : This function assumes that the two pages - @page and @buddy - are buddies, so call
 *                 test_virtpages_can_be_buddies() to ensure they indeed are before calling this function.
 **********************************************************************************************************/

static inline mm_virtpage_t *
coalesce_virtpage_buddies_into_virtpageblock (mm_virtpage_t *const virtpage, mm_virtpage_t* buddy_virtpage, const memory_allocator_t* const memory_allocator)
{
	debug_printf_function_trace("virtpage=%p,buddy_virtpage=%p,memory_allocator=%p", virtpage, buddy_virtpage, memory_allocator);

	function_precondition ( virtpage != NULL );
	function_precondition ( buddy_virtpage != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->free != NULL );
	function_precondition ( virtpage != buddy_virtpage );	/* no sense in trying that */
	function_precondition ( reference_counter_read(mm_virtpage_refcounter(buddy_virtpage)) == 1 );
	function_precondition ( reference_counter_read(mm_virtpage_refcounter(virtpage)) == 1 );
	function_precondition ( reference_counter_read(&virtpage->pagelist.refcounter) == 1 );
	function_precondition ( reference_counter_read(&buddy_virtpage->pagelist.refcounter) == 1 );
	function_precondition ( mm_virtpage_is_valid(virtpage) );
	function_precondition ( mm_virtpage_is_valid(buddy_virtpage) );
	function_precondition ( mm_virtpage_block_level(virtpage) == mm_virtpage_block_level(buddy_virtpage) );
	function_precondition ( mm_virtpage_block_level(virtpage) < mm_virtpage_address_space(virtpage)->as_nr_vpgfl_block_levels );
	function_precondition ( mm_virtpage_block_level(buddy_virtpage) < mm_virtpage_address_space(buddy_virtpage)->as_nr_vpgfl_block_levels );

	function_precondition ( 	(mm_virtpage_vpn(virtpage) + mm_virtpage_length(virtpage)) == mm_virtpage_vpn(buddy_virtpage)
									|| (mm_virtpage_vpn(buddy_virtpage) + mm_virtpage_length(buddy_virtpage)) == mm_virtpage_vpn(virtpage) );

	function_precondition ( (virtpage->pagelist.next == &buddy_virtpage->pagelist && buddy_virtpage->pagelist.previous == &virtpage->pagelist)
									|| (buddy_virtpage->pagelist.next == &virtpage->pagelist && virtpage->pagelist.previous == &buddy_virtpage->pagelist) );

	function_precondition (			(virtpage->freelist.previous != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.previous->next) != &virtpage->freelist)
									|| virtpage->freelist.previous == &virtpage->freelist );
	function_precondition (			(virtpage->freelist.next != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.next->previous) != &virtpage->freelist)
									|| virtpage->freelist.next == &virtpage->freelist );

	function_precondition (			(buddy_virtpage->freelist.previous != &buddy_virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.previous->next) != &buddy_virtpage->freelist)
									|| buddy_virtpage->freelist.previous == &buddy_virtpage->freelist );
	function_precondition (			(buddy_virtpage->freelist.next != &buddy_virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.next->previous) != &buddy_virtpage->freelist)
									|| buddy_virtpage->freelist.next == &buddy_virtpage->freelist );

	function_precondition ( mm_virtpage_virtual_address(virtpage) + mm_virtpage_size(virtpage) == mm_virtpage_virtual_address(buddy_virtpage) );
	function_precondition ( mm_virtpage_virtual_address(buddy_virtpage) - mm_virtpage_size(virtpage) == mm_virtpage_virtual_address(virtpage) );

	const unsigned int block_level = mm_virtpage_block_level(virtpage);

	debug_printf_trace("Coalescing the virtual page%s (virtpage=%p,virtaddr=%pa,vpn=%lu,blklevel=%u) "
		"with buddy (virtpage=%p,virtaddr=%pa,vpn=%lu,blklevel=%u)... ",
		mm_virtpage_block_level(virtpage) > 0 ? "block" : "",
		virtpage, mm_virtpage_virtual_address(virtpage), mm_virtpage_vpn(virtpage), mm_virtpage_block_level(virtpage),
		buddy_virtpage, mm_virtpage_virtual_address(buddy_virtpage), mm_virtpage_vpn(buddy_virtpage), mm_virtpage_block_level(buddy_virtpage));

	ON_FUNCTION_TRACE (const mm_virtpage_t *const old_virtpage = virtpage);
	ON_FUNCTION_TRACE (const unsigned int old_virtpage_lvl = mm_virtpage_block_level(virtpage));
	ON_FUNCTION_TRACE (const unsigned int old_buddy_lvl = mm_virtpage_block_level(buddy_virtpage));

	ON_DEBUG (const virt_addr_t old_virtaddr = mm_virtpage_virtual_address(virtpage));
	ON_DEBUG (const virt_addr_t old_buddy_virtaddr = mm_virtpage_virtual_address(buddy_virtpage));
	ON_DEBUG (const unsigned long prev_page_size = mm_virtpage_size(virtpage));
	ON_DEBUG (const unsigned long prev_buddy_size = mm_virtpage_size(buddy_virtpage));

	mm_virtpage_t* merged_virtpage = NULL;

	if	( mm_virtpage_vpn(virtpage) > mm_virtpage_vpn(buddy_virtpage) ) {
		merged_virtpage	= buddy_virtpage;
		buddy_virtpage		= virtpage;
	} else {
		merged_virtpage	= virtpage;
	}

	assert ( merged_virtpage != NULL );
	assert ( buddy_virtpage != NULL );
	assert ( merged_virtpage != buddy_virtpage );

	/* Release the buddy page descriptor because it was merged into a bigger pageblock
	 * and so it is no longer needed. */
	__remove_virtpage_from_its_pagelist(&buddy_virtpage->pagelist);
	memory_allocator->free(memory_allocator, buddy_virtpage);

	assert ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );

	merged_virtpage->blk_level =
		merged_virtpage->freelist.blk_level = block_level + 1;

	debug_printf_trace("Merged the two virtual pages (virtpage=%p,virtaddr=%p,vpn=%lu,blk_lvl=%u) and "
		"(virtpage=%p,virtaddr=%p,vpn=%lu,blk_lvl=%u) into level %u virtual pageblock %p (virtaddr=%p,vpn=%lu,blk_lvl=%u) by CPU %u.",
		old_virtpage, old_virtaddr, mm_vpn_of_virtaddr(old_virtaddr), old_virtpage_lvl,
		buddy_virtpage, mm_virtpage_virtual_address(buddy_virtpage), mm_virtpage_vpn(buddy_virtpage), old_buddy_lvl,
		mm_virtpage_block_level(merged_virtpage), merged_virtpage, mm_virtpage_virtual_address(merged_virtpage),
		mm_virtpage_vpn(merged_virtpage), mm_virtpage_block_level(merged_virtpage), __sys_current_cpu_index);

	function_postcondition ( reference_counter_read(mm_virtpage_refcounter(merged_virtpage)) == 1 );
	function_postcondition ( 	 (old_virtaddr > old_buddy_virtaddr && mm_virtpage_virtual_address(merged_virtpage) == old_buddy_virtaddr)
									 || (old_virtaddr < old_buddy_virtaddr && mm_virtpage_virtual_address(merged_virtpage) == old_virtaddr ) );
	function_postcondition ( mm_virtpage_is_valid(merged_virtpage) );
	function_postcondition ( mm_virtpage_size(merged_virtpage) == prev_page_size + prev_buddy_size );

	function_postcondition (		(virtpage->freelist.previous != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.previous->next) != &virtpage->freelist)
									|| virtpage->freelist.previous == &virtpage->freelist );
	function_postcondition (		(virtpage->freelist.next != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.next->previous) != &virtpage->freelist)
									|| virtpage->freelist.next == &virtpage->freelist );

	function_postcondition (		(buddy_virtpage->freelist.previous != &buddy_virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.previous->next) != &buddy_virtpage->freelist)
									|| buddy_virtpage->freelist.previous == &buddy_virtpage->freelist );
	function_postcondition (		(buddy_virtpage->freelist.next != &buddy_virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&buddy_virtpage->freelist.next->previous) != &buddy_virtpage->freelist)
									|| buddy_virtpage->freelist.next == &buddy_virtpage->freelist );

	return merged_virtpage;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : test_virtpages_can_be_buddies
 * Description   : Test whether two pages @page and @buddy are buddies (can be merged into one page
 *                 block of higher block level than themselves).
 *                 Buddies fulfill the followings constraints:
 *                   1. Both are in the buddy freelist (e.g. not in the color bucket freelist).
 *                   2. They belong to the same address space.
 *                   3. They are on the same level (both have 1 << level no. of pages).
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @page  - The page descriptor of the first page to check.
 *                 @buddy - The page descriptor of the second page to check.
 * Return        : true - The pages are buddies, false otherwise.
 ******************************************************************************************************/

static inline bool
test_virtpages_can_be_buddies (const mm_virtpage_t *const virtpage, const mm_virtpage_t *const buddy_virtpage)
{
	debug_printf_function_trace("virtpage=%p,buddy_virtpage=%p", virtpage, buddy_virtpage);

	function_precondition ( virtpage != NULL );
	function_precondition ( buddy_virtpage != NULL );
	function_precondition ( virtpage != buddy_virtpage );	/* no sense in trying that */

	function_precondition (		(virtpage->freelist.previous != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.previous->next) != &virtpage->freelist)
									|| virtpage->freelist.previous == &virtpage->freelist );
	function_precondition (		(virtpage->freelist.next != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.next->previous) != &virtpage->freelist)
									|| virtpage->freelist.next == &virtpage->freelist );

	debug_printf_trace("Testing whether or not virtual page%s (page=%p,virtaddr=%p,vpn=%lu,blklvl=%u) "
		"can be buddied with virtual page%s (page=%p,virtaddr=%p,vpn=%lu,blklvl=%u)... ",
		mm_virtpage_block_level(virtpage) > 0 ? "block" : "",
		virtpage, mm_virtpage_virtual_address(virtpage), mm_virtpage_vpn(virtpage), mm_virtpage_block_level(virtpage),
		mm_virtpage_block_level(buddy_virtpage) > 0 ? "block" : "",
		buddy_virtpage, mm_virtpage_virtual_address(buddy_virtpage), mm_virtpage_vpn(buddy_virtpage), mm_virtpage_block_level(buddy_virtpage));

	const address_space_t *const virtpage_addrspace = mm_virtpage_address_space(virtpage);
	assert ( virtpage_addrspace != NULL );

	function_precondition ( virtpage_addrspace == mm_virtpage_address_space(buddy_virtpage) );

	const address_space_t *const addrspace = virtpage_addrspace;

	function_precondition ( mm_virtpage_block_level(virtpage) < addrspace->as_nr_vpgfl_block_levels );
	function_precondition ( mm_virtpage_block_level(buddy_virtpage) < addrspace->as_nr_vpgfl_block_levels );
	function_precondition ( mm_virtpage_is_valid(virtpage) );
	function_precondition ( mm_virtpage_is_valid(buddy_virtpage) );

	if ( mm_virtpage_block_level(virtpage) != mm_virtpage_block_level(buddy_virtpage) ) {
		debug_printf_trace("Virtual pages %p and %p CANNOT be merged (virtpages are on different block levels).", virtpage, buddy_virtpage);
		return false;
	}

	if ( mm_virtpage_block_level(virtpage) >= addrspace->as_nr_vpgfl_block_levels - 1 ) {
		debug_printf_trace("Virtual pages %p and %p CANNOT be merged (blocks are already of the largest possible length).", virtpage, buddy_virtpage);
		return false;
	}

	const mm_vpn_t virtpg_vpn		 = mm_virtpage_vpn(virtpage);
	const unsigned long virtpg_len = mm_virtpage_length(virtpage);
	const mm_vpn_t buddy_vpn		 = mm_virtpage_vpn(buddy_virtpage);
	const unsigned long buddy_len	 = mm_virtpage_length(buddy_virtpage);

	if ( (virtpg_vpn + virtpg_len) != buddy_vpn && (buddy_vpn + buddy_len) != virtpg_vpn ) {
		debug_printf_trace("Virtual pages %p and %p CANNOT be merged (blocks are not adjcent).", virtpage, buddy_virtpage);
		return false;
	}

	debug_printf_trace("Virtual page%s (virtpage=%p,virtaddr=%p,vpn=%lu,blklvl=%u) can be merged with page%s (virtpage=%p,virtaddr=%p,vpn=%lu,blklvl=%u). ",
		mm_virtpage_block_level(virtpage) > 0 ? "block" : "",
		virtpage, mm_virtpage_virtual_address(virtpage), mm_virtpage_vpn(virtpage), mm_virtpage_block_level(virtpage),
		mm_virtpage_block_level(buddy_virtpage) > 0 ? "block" : "",
		buddy_virtpage, mm_virtpage_virtual_address(buddy_virtpage), mm_virtpage_vpn(buddy_virtpage), mm_virtpage_block_level(buddy_virtpage));

	function_postcondition ( mm_virtpage_virtual_address(virtpage) + mm_virtpage_size(virtpage) == mm_virtpage_virtual_address(buddy_virtpage) );
	function_postcondition ( mm_virtpage_virtual_address(buddy_virtpage) - mm_virtpage_size(virtpage) == mm_virtpage_virtual_address(virtpage) );
	function_postcondition ( mm_virtpage_block_level(virtpage) == mm_virtpage_block_level(buddy_virtpage) );

	function_postcondition (		(virtpage->freelist.previous != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.previous->next) != &virtpage->freelist)
									|| virtpage->freelist.previous == &virtpage->freelist );
	function_postcondition (		(virtpage->freelist.next != &virtpage->freelist
										&& (mm_virtpage_pagelist_t*) atomic_pointer_read(&virtpage->freelist.next->previous) != &virtpage->freelist)
									|| virtpage->freelist.next == &virtpage->freelist );

	return true;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                         _                 ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Debug function implementation (private) ░░░▒▒▓█  |                                  //
 //  V                                                           V                ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef DEBUG

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : debug_validate_pageblock_free
 * Description   : Walk the given pageblock (contiguous pages) and verify they are all free.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @page      - The pageblock to check.
 *                 @addrspace - The associated address space.
 * Return        : true  - The page @page and all its contiguous pages are all marked as free.
 *                 false - Either the page @page or at least one of its contiguous pages are not free.
 ******************************************************************************************************/

static inline bool
debug_validate_pageblock_free (const mm_virtpage_t *const page, const address_space_t *const addrspace)
{
	debug_printf_function_trace("page=%p,addrspace=%p", page, addrspace);

	function_postcondition ( page != NULL );
	function_postcondition ( addrspace != NULL );
	function_postcondition ( mm_virtpage_is_valid(page) );

	const unsigned long blklen = mm_virtpageblock_length(page);
	unsigned long pgidx = 0;

	while ( pgidx < blklen ) {
		const mm_virtpage_t *const page_cursor = page + pgidx;
		assert ( mm_virtpage_block_level(page_cursor) < BITS_IN_LONG );
		pgidx += (1ul << mm_virtpage_block_level(page_cursor));
	}

	return true;
}

#endif /* DEBUG */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
