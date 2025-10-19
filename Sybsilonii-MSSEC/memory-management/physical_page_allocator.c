
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/physical_page_allocator.c                                     **
 **  Description: This is the implementation of the buddy physical page allocator that provides   **
 **               the kernel with physical page allocation services and is based on the binary    **
 **               buddy algorithm.(*)                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The binary buddy memory allocator is a memory allocation algorithm that divides memory into  **
 **  blocks in powers of 2 in attempt to satisfy memory requests in a best-fit way to eliminate   **
 **  external memory fragmentation. The buddy memory allocator has two fundamental operations of  **
 **  splitting and coalescing of memory blocks.                                                   **
 **                                                                                               **
 **  Every memory block in this system has a level, where the level is an integer ranging from 0  **
 **  to an upper limit of the associated physical memory zone. The size of a block of level 0 is  **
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
 ** The physical page allocator provides two fundamental operations to support dynamic memory     **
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
 **                                                                                               **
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

#include <debug/debug_trace_print.h>
#include <types.h>
#include <string.h>
#include <memory-management/mm_types.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <memory-management/mm_physical_page_allocator.h>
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
#include <stacktrace.h>
#include <debugging.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

#ifdef DEBUG
#undef assert
#define assert(expr)\
	{\
		if ( !(expr) ) {\
			printf(__CONSOLE_ENDL "%s: cpu%d: error in line %d" __CONSOLE_ENDL "(%s)." __CONSOLE_ENDL, __func__, __sys_current_cpu_index, __LINE__, #expr);\
			for(;;) __cpu_halt();\
		} \
	}
#endif /* DEBUG */

//_Static_assert ( offsetof(mm_physpage_pagelist_t,__link_State) == offsetof(mm_physpage_pagelist_t,__previous_link_State) );
_Static_assert ( member_sizeof(mm_physpage_pagelist_t,__link_State) == 2 * member_sizeof(mm_physpage_pagelist_t,__previous_link_State) );
_Static_assert ( member_sizeof(mm_physpage_pagelist_t,__link_State) == 2 * member_sizeof(mm_physpage_pagelist_t,__next_link_State) );

_Static_assert ( __mm_physpage_link_State_Consistent != __mm_physpage_link_State_Updating, "inconsistency in macros definition!" );
_Static_assert ( __mm_physpage_link_State_Consistent != __mm_physpage_link_State_Removing, "inconsistency in macros definition!" );
_Static_assert ( __mm_physpage_link_State_Consistent != __mm_physpage_link_State_Updating_Both, "inconsistency in macros definition!" );
_Static_assert ( __mm_physpage_link_State_Consistent != __mm_physpage_link_State_Removing_Both, "inconsistency in macros definition!" );

_Static_assert ( __mm_physpage_link_State_Updating != __mm_physpage_link_State_Removing, "inconsistency in macros definition!" );
_Static_assert ( __mm_physpage_link_State_Updating != __mm_physpage_link_State_Updating_Both, "inconsistency in macros definition!" );
_Static_assert ( __mm_physpage_link_State_Updating != __mm_physpage_link_State_Removing_Both, "inconsistency in macros definition!" );

_Static_assert ( __mm_physpage_link_State_Removing != __mm_physpage_link_State_Updating_Both, "inconsistency in macros definition!" );
_Static_assert ( __mm_physpage_link_State_Removing != __mm_physpage_link_State_Removing_Both, "inconsistency in macros definition!" );

_Static_assert ( __mm_physpage_link_State_Removing != __mm_physpage_link_State_Removing_Both, "inconsistency in macros definition!" );

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                     _                     ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (public) ░░░▒▒▓█  |                                      //
 //  V                                                       V                    ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern mm_physpage_pending_op_descriptor_t* __mm_page_commit_foreign_pending_operation
	(mm_physpage_pagelist_t* pagelist, mm_physpage_pending_op_descriptor_t* op_desc);

extern mm_physpage_pending_op_descriptor_t* __mm_page_commit_foreign_pending_push_operation
	(mm_physpage_pending_op_descriptor_t* foreign_op_desc, mm_physpage_pending_op_descriptor_t* local_op_desc);

extern mm_physpage_pending_op_descriptor_t* __mm_page_commit_foreign_pending_pick_operation
	(mm_physpage_pending_op_descriptor_t* foreign_op_desc, mm_physpage_pending_op_descriptor_t* local_op_desc);

extern mm_physpage_pending_op_descriptor_t* __mm_page_commit_foreign_pending_remove_operation
	(mm_physpage_pending_op_descriptor_t* foreign_op_desc, mm_physpage_pending_op_descriptor_t* local_op_desc);

static mm_physpage_pagelist_t* __push_physpage_to_pagelist (mm_physpage_pagelist_t* page, mm_physmemzone_pagelist_t* pagelist);
static mm_physpage_pagelist_t* __pick_physpage_from_pagelist (mm_physmemzone_pagelist_t* pagelist);
static void __remove_physpage_from_its_pagelist (mm_physpage_pagelist_t* page);

static void __finalize_physpage_allocation (mm_physpage_t* page);
static void __finalize_physpage_freeing (mm_physpage_t* page);

static mm_physpage_t* __return_physpage_back_to_freelist (mm_physpage_t* page);

static mm_physpage_t* process_allocated_physpageblock
	(mm_physpage_t* pageblock, unsigned long nr_required_pages, mm_physmemzone_freelist_t* freelist);

static inline mm_physpage_t* coalesce_physpage_buddies_into_physpageblock (mm_physpage_t* page, mm_physpage_t** buddy INOUT);
static inline mm_physpage_t* split_physpageblock_into_buddies (mm_physpage_t* pageblock, mm_physpage_t** out_buddyp, unsigned int* new_levelp);
static inline bool test_pages_can_be_buddies (const mm_physpage_t* page1, const mm_physpage_t* page2);

static mm_physpage_t * __physpage_allocate_physpageblk_fastpath
	(physical_memory_zone_t* physmemzone, mm_physmemzone_freelist_t* freelist, unsigned long nr_pages, unsigned int alignment,
	 unsigned int* out_blklevel, unsigned int* out_alignidx);

static mm_physpage_t * __physpage_allocate_physpageblk_slowpath
	(physical_memory_zone_t* physmemzone, mm_physmemzone_freelist_t* freelist, unsigned long nr_pages,
	 unsigned int* block_level, unsigned int* alignment);

static mm_physpage_t * __physpage_allocate_physpageblk_fastpath_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages);

#ifdef DEBUG
static inline bool debug_validate_physpageset (const mm_physpage_pageset_t *const pageset);
static inline bool debug_validate_physpageblock_free (const mm_physpage_t* page, const physical_memory_zone_t* physmemzone);
#else
#	define debug_validate_physpageset(pageset)						true
#	define debug_validate_physpageblock_free(page, physmemzone)	true
#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __mm_physical_page_allocator_initialize
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : Initialize the physical memory area to be managed by the @physmemalloc physical memory
 *                 allocator and prepare it for memory allocations and deallocations of @max_size
 *                 bytes of physical memory by the boot code.
 * Return        : Status (SUCCESS - if initialization completed successfully).
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 *********************************************************************************************************/

extern status_t
__mm_physical_page_allocator_initialize (bootmemory_allocator_t *const bootmemalloc)
{
	debug_printf_function_trace("bootmemalloc=%p", bootmemalloc);
	function_precondition ( bootmemalloc != NULL );
	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __physpage_allocate_aligned
 * Description   : Allocate @nr_pages physical pages from the physical memory zone @physmemzone aligned
 *                 at 2^@alignment * PAGE_SIZE boundary.
 * ------------------------------------------------------------------------------------------------------ ░░░▒▒▓█
 * Return        : Pointer to the physical page descriptor of the first page allocated or NULL if out of memory.
 ****************************************************************************************************************/

extern mm_physpage_t *
__physpage_allocate_aligned (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const int alignment)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,alignment=%u", physmemzone, nr_pages, alignment);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( physmemzone->pgfl_global_pageblocks != NULL );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	debug_printf_trace("Allocating %'lu physical page(s) from the physmemzone ‘%s’ (%p) aligned at %u page boundary... ",
							 nr_pages, mm_physmemzone_name(physmemzone), physmemzone, 1ul << alignment);

	unsigned int blk_lvl = 0;
	unsigned int align_lvl = 0;

	mm_physpage_t* page = NULL;

	if ( is_power_of_2(nr_pages) ) {
		page = __physpage_allocate_physpageblk_fastpath(physmemzone, physmemzone->pgfl_global_pageblocks, nr_pages, alignment, &blk_lvl, &align_lvl);
		if ( unlikely ( page == NULL ) )
			page = __physpage_allocate_physpageblk_slowpath(physmemzone, physmemzone->pgfl_global_pageblocks, nr_pages, &blk_lvl, &align_lvl);
#if defined(DEBUG) && defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
		else
			atomic_counter_increment(&physmemzone->statistics.global.nr_fastpath_allocations);
#endif /* DEBUG && CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */
	} else {
		page = __physpage_allocate_physpageblk_slowpath(physmemzone, physmemzone->pgfl_global_pageblocks, nr_pages, &blk_lvl, &align_lvl);
	}

	if ( unlikely ( page == NULL ) ) {
#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
		atomic_counter_increment(&physmemzone->statistics.global.nr_failed_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */
		debug_printf_trace("FAILURE! Could not allocate %'lu physical page(s) aligned at %u page boundary "
								 "from the physmemzone ‘%s’ (%p): Out of free physical pages of the required block and alignment levels.",
								 nr_pages, alignment, mm_physmemzone_name(physmemzone), physmemzone);
		return NULL;
	}

	assert ( mm_physpageblock_length(page) >= nr_pages );

	__finalize_physpage_allocation(page);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	assert ( blk_lvl <= physmemzone->nr_pgfl_block_levels );
	atomic_counter_increment(&physmemzone->statistics.global.nr_block_requests[blk_lvl]);
	assert ( align_lvl < physmemzone->nr_pgfl_alignment_levels );
	atomic_counter_increment(&physmemzone->statistics.global.nr_Aligned_requests[align_lvl]);
	atomic_counter_increment(&physmemzone->statistics.global.nr_successful_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) > 0 );
	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( !mm_physpage_is_formatted(page) );
	function_postcondition ( !mm_physpage_is_cpulocal(page) );
	function_postcondition ( mm_physpageblock_length(page) >= nr_pages );
	function_postcondition ( mm_physpage_alignment(page) >= (1ul << alignment) * PAGE_SIZE );

	function_postcondition ( debug_physpage_validate_pagelist(&page->pagelist) );

	function_postcondition ( 		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition ( 		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 2 );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */

	ON_FUNCTION_TRACE(const mm_physpage_t *const pgblk_end = page + (mm_physpage_is_isolated(page) ? 0 : mm_physpageblock_length(page) - 1));

	debug_printf_trace("SUCCESS: (cpu%u) Allocated %'lu (requested %'lu) physically aligned page(s) aligned at %u page boundary starting at "
		"(page=%p,physaddr=%pa,ppn=%lu,nr_pages=%u,virtaddr=%p,is_free=%d,refcount=%lu) and ending at "
		"(page=%p,physaddr=%pa,ppn=%lu,nr_pages=%u,virtaddr=%p,is_free=%d,refcount=%lu) from alignment level %u and block level %u of physmemzone ‘%s’ (%p).",
		__sys_current_cpu_index, mm_physpageblock_length(page), nr_pages, 1ul << alignment,
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpageblock_length(page), mm_physpage_virtual_address(page),
		mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)),
		pgblk_end, mm_physpage_physical_address(pgblk_end), mm_physpage_ppn(pgblk_end), mm_physpageblock_length(pgblk_end), mm_physpage_virtual_address(pgblk_end),
		mm_physpage_is_free(pgblk_end), reference_counter_read(mm_physpage_refcounter(pgblk_end)),
		align_lvl, blk_lvl, mm_physmemzone_name(physmemzone), physmemzone);

	return page;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __physpage_allocate_aligned_quick
 * Description   : Allocate @nr_pages physical pages from the physical memory zone @physmemzone aligned
 *                 at 2^@alignment * PAGE_SIZE boundary.  The difference between this function and the
 *                 function `__physpage_allocate_aligned' above is that this function only tries the
 *                 fastpath and fails immediately skipping the slowpath if it could not allocate it
 *                 with the fastpath.
 * ------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : Pointer to the physical page descriptor of the first page allocated or NULL if out of memory.
 *****************************************************************************************************************/

extern mm_physpage_t *
__physpage_allocate_aligned_quick (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const int alignment)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,alignment=%u", physmemzone, nr_pages, alignment);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( physmemzone->pgfl_global_pageblocks != NULL );

	/* Should be handled by the slowpath code (the ‘__physpage_allocate_aligned_slowpath’ function) */
	if ( unlikely ( nr_pages == 0 || !is_power_of_2(nr_pages) ) )
		return NULL;

	debug_printf_trace("Allocating %'lu physical page(s) from the physmemzone ‘%s’ (%p) aligned at %u page boundary... ",
							 nr_pages, mm_physmemzone_name(physmemzone), physmemzone, 1ul << alignment);

	unsigned int blk_lvl = 0;
	unsigned int align_lvl = 0;

	mm_physpage_t* page =
		__physpage_allocate_physpageblk_fastpath(physmemzone, physmemzone->pgfl_global_pageblocks, nr_pages, alignment, &blk_lvl, &align_lvl);

	if ( unlikely ( page == NULL ) ) {
#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
		atomic_counter_increment(&physmemzone->statistics.global.nr_failed_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */
		debug_printf_trace("FAILURE! Could not allocate %'lu physical page(s) aligned at %u page boundary "
								 "from the physmemzone ‘%s’ (%p): Out of free physical pages of the required block and alignment levels.",
								 nr_pages, 1ul << alignment, mm_physmemzone_name(physmemzone), physmemzone);
		return NULL;
	}

#if defined(DEBUG) && defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	atomic_counter_increment(&physmemzone->statistics.global.nr_fastpath_allocations);
#endif /* DEBUG && CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	assert ( mm_physpageblock_length(page) >= nr_pages );

	__finalize_physpage_allocation(page);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	assert ( blk_lvl <= physmemzone->nr_pgfl_block_levels );
	atomic_counter_increment(&physmemzone->statistics.global.nr_block_requests[blk_lvl]);
	assert ( align_lvl < physmemzone->nr_pgfl_alignment_levels );
	atomic_counter_increment(&physmemzone->statistics.global.nr_Aligned_requests[align_lvl]);
	atomic_counter_increment(&physmemzone->statistics.global.nr_successful_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( !mm_physpage_is_formatted(page) );
	function_postcondition ( !mm_physpage_is_cpulocal(page) );
	function_postcondition ( mm_physpageblock_length(page) >= nr_pages );
	function_postcondition ( mm_physpage_alignment(page) >= (1ul << alignment) * PAGE_SIZE );

	function_postcondition ( debug_physpage_validate_pagelist(&page->pagelist) );

	function_postcondition ( 		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition ( 		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 2 );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */

	ON_FUNCTION_TRACE(const mm_physpage_t *const pgblk_end = page + mm_physpageblock_length(page) - 1);

	debug_printf_trace("SUCCESS: (cpu%u) Allocated %'lu (requested %'lu) physically aligned page(s) aligned at %u page boundary starting at "
		"(page=%p,physaddr=%pa,ppn=%lu,nr_pages=%u,virtaddr=%p,is_free=%d,refcount=%lu) and ending at "
		"(page=%p,physaddr=%pa,ppn=%lu,nr_pages=%u,virtaddr=%p,is_free=%d,refcount=%lu) from block level %u and alignment level %u of physmemzone ‘%s’ (%p).",
		__sys_current_cpu_index, mm_physpageblock_length(page), nr_pages, 1ul << alignment,
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpageblock_length(page), mm_physpage_virtual_address(page),
		mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)),
		pgblk_end, mm_physpage_physical_address(pgblk_end), mm_physpage_ppn(pgblk_end), mm_physpageblock_length(pgblk_end), mm_physpage_virtual_address(pgblk_end),
		mm_physpage_is_free(pgblk_end), reference_counter_read(mm_physpage_refcounter(pgblk_end)),
		blk_lvl, align_lvl, mm_physmemzone_name(physmemzone), physmemzone);

	return page;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_at
 * -------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : Allocate physical memory pages and optionally clear their content to zero (in the case of the
 *                 `__physpage_zallocate' function)
 * -------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_physpage_t *
__physpage_allocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,ppn=%lu,nr_pages=%lu", physmemzone, ppn, nr_pages);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( physmemzone->pgfl_global_pageblocks != NULL );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	mm_physpage_t* page = __physpage_allocate_physpageblk_fastpath_at(physmemzone, ppn, nr_pages);

	if ( unlikely ( page == NULL ) ) {
		debug_printf_trace("FAILURE! Could not allocate %'lu physical page(s) at ppn %lu from the physmemzone ‘%s’ (%p): Page is not available",
								 nr_pages, ppn, mm_physmemzone_name(physmemzone), physmemzone);
		return NULL;
	}

	__finalize_physpage_allocation(page);

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( !mm_physpage_is_formatted(page) );
	function_postcondition ( !mm_physpage_is_cpulocal(page) );
	function_postcondition ( mm_physpageblock_length(page) >= nr_pages );

	function_postcondition ( debug_physpage_validate_pagelist(&page->pagelist) );

	function_postcondition ( 		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition ( 		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 2 );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */

	ON_FUNCTION_TRACE(const mm_physpage_t *const pgblk_end = page + mm_physpageblock_length(page) - 1);

	debug_printf_trace("SUCCESS: (cpu%u) Allocated %'lu physical page(s) starting at "
		"(page=%p,physaddr=%pa,ppn=%lu,nr_pages=%u,virtaddr=%p,is_free=%d,refcount=%lu) and ending at "
		"(page=%p,physaddr=%pa,ppn=%lu,nr_pages=%u,virtaddr=%p,is_free=%d,refcount=%lu) from physmemzone ‘%s’ (%p).",
		__sys_current_cpu_index, nr_pages,
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpageblock_length(page), mm_physpage_virtual_address(page),
		mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)),
		pgblk_end, mm_physpage_physical_address(pgblk_end), mm_physpage_ppn(pgblk_end), mm_physpageblock_length(pgblk_end), mm_physpage_virtual_address(pgblk_end),
		mm_physpage_is_free(pgblk_end), reference_counter_read(mm_physpage_refcounter(pgblk_end)),
		mm_physmemzone_name(physmemzone), physmemzone);

	return page;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __physpage_allocate_colored
 * Description   : Allocate @nr_pages physical pages from the physical memory zone @physmemzone aligned
 *                 at cache line boundary @color.
 * ------------------------------------------------------------------------------------------------------ ░░░▒▒▓█
 * Return        : Pointer to the physical page descriptor of the first page allocated or NULL if out of memory.
 ****************************************************************************************************************/

extern mm_physpage_t *
__physpage_allocate_colored (physical_memory_zone_t *const physmemzone, const unsigned int color)
{
	debug_printf_function_trace("physmemzone=%p,color=%u", physmemzone, color);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( physmemzone->pgfl_global_pageblocks != NULL );

	debug_printf_trace("Allocating a physical colored page from the physmemzone ‘%s’ (%p) with color %u... ",
							 mm_physmemzone_name(physmemzone), physmemzone, color);

	return NULL;

#if 0
	__finalize_physpage_allocation(page);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	assert ( blk_lvl <= physmemzone->nr_block_levels );
	atomic_counter_increment(&physmemzone->statistics.global.nr_block_requests[blk_lvl]);
	assert ( color < array_capacity(physmemzone->statistics.global.nr_Colored_requests) );
	atomic_counter_increment(&physmemzone->statistics.global.nr_Colored_requests[color]);
	atomic_counter_increment(&physmemzone->statistics.global.nr_successful_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( !mm_physpage_is_cpulocal(page) );
	function_postcondition ( debug_physpage_validate_pageset(&page->pageset) );

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_formatted(page) );
	function_postcondition ( !mm_physpage_is_cpulocal(page) );
	function_postcondition ( mm_physpageblock_length(page) >= nr_pages );
	function_postcondition ( debug_physpage_validate_pagelist(&page->pagelist) );
	function_postcondition ( (page->freelist.previous != &page->freelist && page->freelist.previous->next != &page->freelist)
									|| (page->freelist.previous == &page->freelist) );
	function_postcondition ( (page->freelist.next != &page->freelist && page->freelist.next->previous != &page->freelist)
									|| (page->freelist.next == &page->freelist) );

	debug_printf_trace("SUCCESS: Allocated a %u-colored page at (page=%p,physaddr=%pa,ppn=%lu,color=%u,virtaddr=%p) from block level %u of physmemzone ‘%s’ (%p).",
							 color, page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_color(page), mm_physpage_virtual_address(page),
							 blk_lvl, mm_physmemzone_name(physmemzone), physmemzone);

	return page;
#endif
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_aligned_for_cpu
 * Description   : Allocate physical memory pages aligned at a n * PAGE_SIZE boundary.
 * -------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @alignment   - The alignment requirement which is interpreted as 2^@align * PAGE_SIZE.
 * -------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

extern mm_physpage_t *
__physpage_allocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, const unsigned long nr_pages, int alignment,
												 const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,alignment=%u,cpuidx=%u", physmemzone, nr_pages, alignment, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( mm_percpu(physmemzone->pgfl_cpulocal_pageblocks) != NULL );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	debug_printf_trace("Allocating %'lu physical page(s) from the physmemzone ‘%s’ (%p) aligned at %u page boundary from the CPU-local freelist (cpuidx=%u)... ",
							 nr_pages, mm_physmemzone_name(physmemzone), physmemzone, 1ul << alignment, cpuidx);

	unsigned int blk_lvl = 0;
	unsigned int align_lvl = 0;

	mm_physpage_t* page = NULL;

	if ( is_power_of_2(nr_pages) ) {
		mm_physmemzone_freelist_t *const freelist = __mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, cpuidx);
		page = __physpage_allocate_physpageblk_fastpath(physmemzone, freelist, nr_pages, alignment, &blk_lvl, &align_lvl);
		if ( unlikely ( page == NULL ) )
			page = __physpage_allocate_physpageblk_slowpath(physmemzone, freelist, nr_pages, &blk_lvl, &align_lvl);
#if defined(DEBUG) && defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
		else
			atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_fastpath_allocations);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */
	} else {
		mm_physmemzone_freelist_t *const freelist = __mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, cpuidx);
		page = __physpage_allocate_physpageblk_slowpath(physmemzone, freelist, nr_pages, &blk_lvl, &align_lvl);
	}

	if ( unlikely ( page == NULL ) ) {
#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
		atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_failed_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */
		debug_printf_trace("FAILURE! Could not allocate %'lu physical page(s) aligned at %u page boundary "
								 "from the physmemzone ‘%s’ (%p): Out of free physical pages of the required block and alignment levels.",
								 nr_pages, 1ul << alignment, mm_physmemzone_name(physmemzone), physmemzone);
		return NULL;
	}

	assert ( mm_physpageblock_length(page) >= nr_pages );

	__finalize_physpage_allocation(page);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	assert ( blk_lvl <= physmemzone->nr_pgfl_block_levels );
	atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests[blk_lvl]);
	assert ( align_lvl < physmemzone->nr_pgfl_alignment_levels );
	atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_Aligned_requests[align_lvl]);
	atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_successful_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( !mm_physpage_is_formatted(page) );
	function_postcondition ( mm_physpage_is_cpulocal(page) );
	function_postcondition ( mm_physpageblock_length(page) >= nr_pages );
	function_postcondition ( mm_physpage_alignment(page) >= (1ul << alignment) * PAGE_SIZE );

	function_postcondition ( debug_physpage_validate_pagelist(&page->pagelist) );

	function_postcondition ( 		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition ( 		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	debug_printf_trace("SUCCESS: Allocated %'lu physically aligned page(s) aligned at %u page boundary starting "
							 "at (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p) from CPU-local freelist (cpuidx=%u) level %u of physmemzone ‘%s’ (%p).",
							 nr_pages, 1ul << alignment, page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
							 cpuidx, blk_lvl, mm_physmemzone_name(physmemzone), physmemzone);

	return page;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_colored_for_cpu
 * Description   : Allocate a single physical memory page aligned at a specific cache color boundary.
 * -------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @color       - The cache color requirement of the request page.
 * -------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : A pointer to the newly allocate memory page or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_physpage_t *
__physpage_allocate_colored_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned int color, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,color=%u,cpuidx=%u", physmemzone, color, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( mm_percpu(physmemzone->pgfl_cpulocal_pageblocks) != NULL );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	debug_printf_trace("Allocating a physical colored page from the physmemzone ‘%s’ (%p) with color %u from CPU-local freelist (cpuidx=%u)... ",
							 mm_physmemzone_name(physmemzone), physmemzone, color, cpuidx);

	return NULL;

#if 0
	__finalize_physpage_allocation(page);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	assert ( blk_lvl <= physmemzone->nr_block_levels );
	atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests[level]);
	assert ( color < array_capacity(physmemzone->statistics.global.nr_Colored_requests) );
	atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests[color]);
	atomic_counter_increment(&__mm_percpu(physmemzone->statistics.cpulocal, cpuidx).nr_successful_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( mm_physpage_is_cpulocal(page) );
	function_postcondition ( debug_physpage_validate_pageset(&page->pageset) );
	function_postcondition ( (page->freelist.previous != &page->freelist && page->freelist.previous->next != &page->freelist)
									|| (page->freelist.previous == &page->freelist) );
	function_postcondition ( (page->freelist.next != &page->freelist && page->freelist.next->previous != &page->freelist)
									|| (page->freelist.next == &page->freelist) );

	debug_printf_trace("SUCCESS: Allocated a %u-colored page at (page=%p,physaddr=%pa,ppn=%lu,color=%u,virtaddr=%p) from CPU-local freelist (cpuidx=%u) level %u of physmemzone ‘%s’ (%p).",
							 color, page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_color(page), mm_physpage_virtual_address(page),
							 cpuidx, blk_lvl, mm_physmemzone_name(physmemzone), physmemzone);

	return page;
#endif
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset
 * Description   : Allocate a set of physical page blocks of length @blk_len of @nr_pages from the
 *                 physical memory zone @physmemzone.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : Pointer to thep physical pageset descriptor of the pageblocks allocated or NULL if
 *                 could not satisfy the complete request.
 ******************************************************************************************************/

extern mm_physpage_pageset_t *
__physpage_allocate_pageblkset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const unsigned int blk_len,
										  mm_physpage_pageset_t *const pageblkset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,pageblkset=%p",
		physmemzone, nr_pages, blk_len, pageblkset);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( physmemzone->pgfl_global_pageblocks != NULL );
	function_precondition ( pageblkset != NULL );

	if ( unlikely ( nr_pages == 0 || blk_len == 0 ) )
		return NULL;

	mm_physpage_pageset_init(pageblkset);

	unsigned long nr_pages_left = nr_pages;

	while ( nr_pages_left > 0 ) {

		mm_physpage_t *const pageblk = __physpage_allocate(physmemzone, blk_len);

		if ( unlikely ( pageblk == NULL ) )
			break;

		mm_physpage_pageset_add_to_tail(&pageblk->pagelist, pageblkset);

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
		function_postcondition ( reference_counter_read(mm_physpage_refcounter(pageblk)) == 2 );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */

		nr_pages_left--;
	}

	if ( unlikely ( nr_pages_left > 0 ) ) {
		/* Could not satisfy the whole request, free everything that was allocated so far */
		__physpage_free_pageset(pageblkset);
		mm_physpage_pageset_init(pageblkset);
		return NULL;
	}

	function_postcondition ( debug_validate_physpageset(pageblkset) );
	function_postcondition ( pageblkset->nr_pages == nr_pages );

	return pageblkset;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset_for_cpu
 * Description   : Same as `__physpage_allocate_pageblkset' but allocate from the CPU-local page freelists
 *                 instead of the global page freelists.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : Pointer to the physical pageset descriptor of the pageblocks allocated or NULL if out of memory.
 *******************************************************************************************************************/

extern mm_physpage_pageset_t *
__physpage_allocate_pageblkset_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
													 unsigned int blk_len, mm_physpage_pageset_t *const pageblkset, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,pageblkset=%p,cpuidx=%lu",
		physmemzone, nr_pages, blk_len, pageblkset, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( mm_percpu(physmemzone->pgfl_cpulocal_pageblocks) != NULL );
	function_precondition ( pageblkset != NULL );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	if ( unlikely ( nr_pages == 0 || blk_len == 0 ) )
		return NULL;

	mm_physpage_pageset_init(pageblkset);

	unsigned long nr_pages_left = nr_pages;

	while ( nr_pages_left > 0 ) {

		mm_physpage_t *const pageblk = __physpage_allocate_for_cpu(physmemzone, blk_len, cpuidx);

		if ( unlikely ( pageblk == NULL ) )
			break;

		assert ( mm_physpage_is_cpulocal(pageblk) );

		mm_physpage_pageset_add_to_tail(&pageblk->pagelist, pageblkset);

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
		function_postcondition ( reference_counter_read(mm_physpage_refcounter(pageblk)) == 2 );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */

		nr_pages_left--;
	}

	if ( unlikely ( nr_pages_left > 0 ) ) {
		/* Could not satisfy the whole request, free everything that was allocated so far */
		__physpage_free_pageset(pageblkset);
		mm_physpage_pageset_init(pageblkset);
		return NULL;
	}

	function_postcondition ( debug_validate_physpageset(pageblkset) );
	function_postcondition ( pageblkset->nr_pages == nr_pages );

	return pageblkset;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset_aligned
 * Description   : Allocate a set of aligned physical page blocks of length @blk_len of @nr_pages from
 *                 the physical memory zone @physmemzone.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : Pointer to the physical pageset descriptor of the pageblocks allocated or NULL if
 *                 could not satisfy the complete request.
 ******************************************************************************************************/

extern mm_physpage_pageset_t *
__physpage_allocate_pageblkset_aligned (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
													 const unsigned int blk_len, const int alignment, mm_physpage_pageset_t *const pageblkset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageblkset=%p",
		physmemzone, nr_pages, blk_len, alignment, pageblkset);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( physmemzone->pgfl_global_pageblocks != NULL );
	function_precondition ( pageblkset != NULL );

	if ( unlikely ( nr_pages == 0 || blk_len == 0 ) )
		return NULL;

	mm_physpage_pageset_init(pageblkset);

	unsigned long nr_pages_left = nr_pages;

	while ( nr_pages_left > 0 ) {

		mm_physpage_t *const pageblk = __physpage_allocate_aligned(physmemzone, blk_len, alignment);

		if ( unlikely ( pageblk == NULL ) )
			break;

		assert ( (mm_physpage_ppn(pageblk) & ((1ul << alignment) - 1)) == 0 );

		mm_physpage_pageset_add_to_tail(&pageblk->pagelist, pageblkset);
		nr_pages_left--;
	}

	if ( unlikely ( nr_pages_left > 0 ) ) {
		/* Could not satisfy the whole request, free everything that was allocated so far */
		__physpage_free_pageset(pageblkset);
		mm_physpage_pageset_init(pageblkset);
		return NULL;
	}

	function_postcondition ( debug_validate_physpageset(pageblkset) );
	function_postcondition ( pageblkset->nr_pages == nr_pages );

	return pageblkset;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset_for_cpu
 * Description   : Same as `__physpage_allocate_pageblkset_aligned' but allocate from the CPU-local page
 *                 freelists instead of the global page freelists.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : Pointer to the physical pageset descriptor of the pageblocks allocated or NULL if out of memory.
 *******************************************************************************************************************/

extern mm_physpage_pageset_t *
__physpage_allocate_pageblkset_aligned_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
																const unsigned int blk_len, const int alignment, mm_physpage_pageset_t *const pageblkset,
																const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageblkset=%p,cpuidx=%lu",
		physmemzone, nr_pages, blk_len, alignment, pageblkset, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( pageblkset != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );
	function_precondition ( mm_percpu(physmemzone->pgfl_cpulocal_pageblocks) != NULL );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	if ( unlikely ( nr_pages == 0 || blk_len == 0 ) )
		return NULL;

	mm_physpage_pageset_init(pageblkset);

	unsigned long nr_pages_left = nr_pages;

	while ( nr_pages_left > 0 ) {

		mm_physpage_t *const pageblk = __physpage_allocate_aligned_for_cpu(physmemzone, blk_len, alignment, cpuidx);

		if ( unlikely ( pageblk == NULL ) )
			break;

		assert ( mm_physpage_is_cpulocal(pageblk) );
		assert ( (mm_physpage_ppn(pageblk) & ((1ul << alignment) - 1)) == 0 );

		mm_physpage_pageset_add_to_tail(&pageblk->pagelist, pageblkset);
		nr_pages_left--;
	}

	if ( unlikely ( nr_pages_left > 0 ) ) {
		/* Could not satisfy the whole request, free everything that was allocated so far */
		__physpage_free_pageset(pageblkset);
		mm_physpage_pageset_init(pageblkset);
		return NULL;
	}

	function_postcondition ( debug_validate_physpageset(pageblkset) );
	function_postcondition ( pageblkset->nr_pages == nr_pages );

	return pageblkset;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __physpage_free
 * Description   : Return @page back to the freelist of its physical memory zone.
 ******************************************************************************************************/

extern void
__physpage_free (mm_physpage_t* page)
{
	debug_printf_function_trace("page=%p", page);

	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( mm_physpage_is_blkhead(page) );
	function_precondition ( !mm_physpage_is_isolated(page) );

	ON_FUNCTION_TRACE ( physical_memory_zone_t *const physmemzone = mm_physpage_physmemzone(page) );
	ON_FUNCTION_TRACE ( const unsigned long nr_pages = mm_physpageblock_length(page) );

	debug_printf_trace("Releasing physical pageblock (page=%p,physaddr=%pa,ppn=%lu,pgidx=%lu,virtaddr=%p,refcount=%lu) - "
							 "(page=%p,physaddr=%pa,ppn=%lu,pgidx=%lu,virtaddr=%p,refcount=%lu) back to freelists of physmemzone ‘%s’... ",
							 page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_index(page),
							 mm_physpage_virtual_address(page), reference_counter_read(mm_physpage_refcounter(page)),
							 page + nr_pages - 1, mm_physpage_physical_address(page + nr_pages - 1),
							 mm_physpage_ppn(page + nr_pages - 1), mm_physpage_index(page + nr_pages - 1),
							 mm_physpage_virtual_address(page + nr_pages - 1), reference_counter_read(mm_physpage_refcounter(page + nr_pages - 1)),
							 mm_physmemzone_name(physmemzone));

	if ( unlikely ( assert_bug_descriptive (mm_physpage_is_valid(page),,
			"Attempted to free a physical page that is not valid - (physical page descriptor %p of ppn %lu)", page, mm_physpage_ppn(page)) ) )
		return;

	if ( unlikely ( assert_bug_descriptive (!mm_physpage_is_free(page),,
		"Attempted to free a physical page that is already free - (page=%p,physaddr=%pa,ppn=%lu,blklevel=%u,virtaddr=%p,refount=%'lu)",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_virtual_address(page),
		reference_counter_read(mm_physpage_refcounter(page))) ) )
		return;

	if ( unlikely ( reference_counter_read(mm_physpage_refcounter(page)) > 2 ) ) {
		print_bug_message("Attempted to free a physical page that is in use - (page=%p,physaddr=%pa,ppn=%lu,blklevel=%u,virtaddr=%p,refcount=%lu)" __CONSOLE_ENDL,
								page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page),
								mm_physpage_virtual_address(page), mm_physpage_refcounter(page));
		return;
	}

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 2 );

	function_precondition ( 		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_precondition ( 		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	reference_counter_decrement(mm_physpage_refcounter(page));

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	/* Return the physical page back to the appropriate pageblocks freelist. */
	/* (Once the reference counter of @page is returned back to zero it might be snatched
	 * immediately by a different thread.) */
	if ( (page = __return_physpage_back_to_freelist(page)) == NULL )	/* check whether @page was already snatched by a different thread */
		return;																			/*	just as it was returning back to the freelist. */

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	/* Release the page back to the freelist: It is possible that after releasing @page back to the
	 * freelist and resetting its refcounter that @page might be allocated immediately by another thread.
	 * Consequently, no change nor reference to @page after calling to __finalize_physpage_freeing()
	 * are allowed by this thread.
	 */
	__finalize_physpage_freeing(page);

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */

	debug_printf_trace("Successfully released %'lu physical page(s) (page=%p,physaddr=%pa,ppn=%lu,pgidx=%lu,virtaddr=%p,refcount=%lu) back to the freelist of physmemzone ‘%s’ (%p).",
		nr_pages, page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_index(page), mm_physpage_virtual_address(page),
		reference_counter_read(mm_physpage_refcounter(page)), mm_physmemzone_name(physmemzone), physmemzone);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __physpage_free_isolated
 * Description   : Return @page back to the freelist of its physical memory zone without the preprocessing
 *                 done by ‘__physpage_free’.
 ***********************************************************************************************************/

extern void
__physpage_free_isolated (mm_physpage_t *const page)
{
	debug_printf_function_trace("page=%p", page);

	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	function_precondition ( mm_physpage_is_isolated(page) );

	physical_memory_zone_t *const physmemzone = mm_physpage_physmemzone(page);

	debug_printf_trace("page=%p,ppn=%lu,blklvl=%u,is_free=%d,refcount=%lu.",
		page, mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)));

	debug_printf_trace("Releasing %'lu physical page(s) (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,refcount=%lu) back to freelists of physmemzone ‘%s’... ",
		mm_physpageblock_length(page), page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
		reference_counter_read(mm_physpage_refcounter(page)), mm_physmemzone_name(physmemzone));

	if ( unlikely ( reference_counter_read(mm_physpage_refcounter(page)) > 1 ) ) {
		print_bug_message("Attempted to free a page that is in use - (page=%p,physaddr=%pa,ppn=%lu,blklevel=%u,virtaddr=%p,refcount=%lu)" __CONSOLE_ENDL,
								page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page),
								mm_physpage_virtual_address(page), mm_physpage_refcounter(page));
		return;
	}

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	assert (			(page->freelist.previous != &page->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
				|| page->freelist.previous == &page->freelist );
	assert ( 		(page->freelist.next != &page->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
				|| page->freelist.next == &page->freelist );

	mm_physpage_is_formatted(page) = false;
	mm_physpage_block_index(page)	 = 0;

	const unsigned int pgblklvl = mm_physpage_block_level(page);
	const unsigned int pgalignlvl = mm_physpage_alignment_level(page);

	assert ( pgalignlvl < physmemzone->nr_pgfl_alignment_levels);
	assert ( pgblklvl < physmemzone->nr_pgfl_block_levels);

	mm_physmemzone_freelist_t *const freelist = physmemzone->pgfl_global_pageblocks;
	mm_physmemzone_pagelist_t *const selected_freelist = &freelist->blk_pagelists[pgblklvl].align_pagelists[pgalignlvl];

	/* In case this thread helped a different thread to @page right after @page was pushed to the
	 * freelist abort the freeing of this page.
	 */
	if ( __push_physpage_to_pagelist(&page->freelist, selected_freelist) == NULL ) {
		debug_printf_trace("FAILURE: Could not free the physical page (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,blk_lvl=%u,align_lvl=%u,is_free=%d,refcount=%lu) back to the freelist of physmemzone ‘%s’ (%p).",
			mm_physpageblock_length(page), page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
			mm_physpage_block_level(page), mm_physpage_alignment_level(page), mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)),
			mm_physmemzone_name(physmemzone), physmemzone);
		return;
	}

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	/* Once the reference counter of @page is returned back to zero it might be snatched
	 * immediately by a different thread before the current thread had a chance to update the
	 * @freelist's free and used bitmaps below. However, besides a slight performance hit there's
	 * no harm in having the freebitmaps indicating there's a free page when in fact there isn't any.
	 */
	reference_counter_reset(mm_physpage_refcounter(page));

	assert ( pgblklvl < BITS_IN_LONG && pgblklvl < physmemzone->nr_pgfl_block_levels );
	assert ( pgalignlvl < BITS_IN_LONG && pgalignlvl < physmemzone->nr_pgfl_alignment_levels );

	const unsigned long align_freebitmap = 1ul << pgalignlvl;
	atomic_or(&freelist->blk_pagelists[pgblklvl].free_bitmap, &align_freebitmap);

	const unsigned long blk_freebitmap = 1ul << pgblklvl;
	atomic_or(&freelist->free_bitmap, &blk_freebitmap);

	debug_printf_trace("Successfully freed %'lu physical page(s) (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,blk_lvl=%u,align_lvl=%u,is_free=%d,refcount=%lu) back to the freelist of physmemzone ‘%s’ (%p).",
		mm_physpageblock_length(page), page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
		mm_physpage_block_level(page), mm_physpage_alignment_level(page), mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)),
		mm_physmemzone_name(physmemzone), physmemzone);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __physpage_free_pageset
 * Description   : Return a set of physical pages that was allocated with 'physpage_allocate_set' back
 *                 to the physical memory zone @physmemzone.
 ******************************************************************************************************/

extern void
__physpage_free_pageset (mm_physpage_pageset_t *const pageset)
{
	debug_printf_function_trace("pageset=%p", pageset);

	if ( unlikely ( pageset == NULL ) )
		return;

	mm_physpage_t* page, * pagesav;

	for_each_physpage_in_pageset_backward_mutable(page, pagesav, pageset)
		__physpage_free(page);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __physpage_reallocate
 * ------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : Reallocate a pageblock of some length (of pages) to haver new length of @new_nr_pages,
 *                 Basically the function changes the size of the physical memory block pointed to by @page to
 *                 size @new_nr_pages * PAGE_SIZE. The previous content of the pageblock will be kept in case the
 *                 new size of the block is larger.
 * ------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : Pointer to the physical page descriptor of the first page allocated or NULL if out of memory.
 *****************************************************************************************************************/

extern mm_physpage_t *
__physpage_reallocate (physical_memory_zone_t *const physmemzone, mm_physpage_t *const page, const unsigned long new_nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,page=%p,new_nr_pages=%lu", physmemzone, page, new_nr_pages);
	function_precondition ( physmemzone != NULL );
	return NULL;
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
 * Function Name : __physpage_allocate_physpageblk_fastpath
 * ---------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : Allocate physical pages directly from the blocks freelist in physical memory zone
 *                 @physmemzone. The number of pages requested @nr_pages for allocation must be power
 *                 of 2 in fastpath allocation because it converted directly to the index into the
 *                 appropriate freelist.
 * ---------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @freelist    - The pages freelist to satisfy the allocation.
 *                 @nr_pages    - The number of contiguous pages to allocate.
 *                 @out_levelp  - Will be assigned the buddy level at which the request was satifised.
 * ---------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ********************************************************************************************************/

static mm_physpage_t *
__physpage_allocate_physpageblk_fastpath (physical_memory_zone_t *const physmemzone, mm_physmemzone_freelist_t *const freelist,
														const unsigned long nr_pages, const unsigned int alignment, unsigned int* out_blklevel, unsigned int* out_alignidx)
{
	debug_printf_function_trace("physmemzone=%p,freelist=%p,nr_pages=%lu,alignment=%u,out_alignidx=%p,out_blklevel=%p,",
		physmemzone, freelist, nr_pages, alignment, out_alignidx, out_blklevel);

	function_precondition ( physmemzone != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( nr_pages > 0 );
	/* Should be handled by the slowpath code (the ‘__physpage_allocate_aligned_slowpath’ function) */
	function_precondition ( is_power_of_2(nr_pages) );
	function_precondition ( out_blklevel != NULL );
	function_precondition ( out_alignidx != NULL );

	const unsigned int align_lvl = alignment;

	if ( unlikely ( align_lvl >= physmemzone->nr_pgfl_alignment_levels ) )
		return NULL;	/* alignment request is too restricted for the assocaited physmemzone */

	const unsigned int blk_lvl = ilog2(nr_pages);

	if ( unlikely ( blk_lvl >= physmemzone->nr_pgfl_block_levels ) )
		return NULL;	/* request is too big -- (1ul << blk_lvl) of pages -- for the assocaited physmemzone */

	*out_blklevel = blk_lvl;
	*out_alignidx = align_lvl;

	assert ( blk_lvl < BITS_IN_LONG && blk_lvl < physmemzone->nr_pgfl_block_levels );
	assert ( align_lvl < BITS_IN_LONG && align_lvl < physmemzone->nr_pgfl_alignment_levels );

	assert ( (1ul << blk_lvl) == nr_pages );

	debug_printf_trace("block_level=%u, alignment_level=%u, freelist=%p",
							 blk_lvl, align_lvl, &freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl]);

	mm_physpage_pagelist_t* pagelist = NULL;
	mm_physpage_t* page = NULL;

	assert ( blk_lvl < physmemzone->nr_pgfl_block_levels );
	assert ( align_lvl < physmemzone->nr_pgfl_alignment_levels );

	/* Pick a page from the chosen freelist. */
	pagelist = __pick_physpage_from_pagelist(&freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl]);

	if ( unlikely ( pagelist == NULL ) ) {

		debug_printf_trace("Could not allocate a physical page at block level %u and alignment level %u of the freelist %p of physmemzone ‘%s’ (%p).",
								 blk_lvl, align_lvl, &freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl], mm_physmemzone_name(physmemzone), physmemzone);

		if ( *out_alignidx < physmemzone->nr_pgfl_alignment_levels - 1 )	(*out_alignidx)++;
		else if ( *out_blklevel < physmemzone->nr_pgfl_block_levels - 1 ) (*out_blklevel)++;

		return NULL;	/* will be handled by the slowpath code (the ‘__physpage_allocate_aligned_slowpath’ function) */
	}

	page = structof(pagelist, freelist, mm_physpage_t);

	assert ( page != NULL );
	assert ( mm_physpage_block_level(page) == blk_lvl );

	if ( unlikely ( mm_physpage_pagelist_is_empty(&freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) ) ) {

		assert ( blk_lvl < BITS_IN_LONG && blk_lvl < physmemzone->nr_pgfl_block_levels );
		assert ( align_lvl < BITS_IN_LONG && align_lvl < physmemzone->nr_pgfl_alignment_levels );

		const unsigned long align_freebitmap = ~(1ul << align_lvl);
		atomic_and(&freelist->blk_pagelists[blk_lvl].free_bitmap, &align_freebitmap);

		if ( unlikely ( atomic_read(&freelist->blk_pagelists[blk_lvl].free_bitmap) == 0 ) ) {
			const unsigned long blk_freebitmap = ~(1ul << blk_lvl);
			atomic_and(&freelist->free_bitmap, &blk_freebitmap);
		}
	}

	debug_printf_trace("page: (page=%p,physaddr=%pa,ppn=%lu,blk_level=%u,align_level=%u,is_free=%d,virtaddr=%p,physmemzone=%p(‘%s’)) allocated successfully.",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), blk_lvl, mm_physpage_alignment_level(page),
		mm_physpage_is_free(page), mm_physpage_virtual_address(page), physmemzone, mm_physmemzone_name(physmemzone));

	function_postcondition ( reference_counter_read(&pagelist->refcounter) == 1 );
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	function_postcondition ( mm_physpage_is_free(page) );

	function_postcondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	return page;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __physpage_allocate_physpageblk_slowpath
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : Allocate physical pages from the blocks freelist in physical memory zone @physmemzone.
 *                 In case no free pages exist in the blocks freelist for the required number of pages,
 *                 look at higher level blocks freelists and break suitable pageblock down to fit the
 *                 request of @nr_pages and the rest return to the appropriate block freelist as new
 *                 free pages available for allocation.
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @freelist    - The pages freelist to satisfy the allocation.
 *                 @nr_pages    - The number of contiguous pages to allocate.
 *                 @start_level - The buddy level to start searching for free pageblocks.
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *********************************************************************************************************/

static mm_physpage_t *
__physpage_allocate_physpageblk_slowpath (physical_memory_zone_t *const physmemzone, mm_physmemzone_freelist_t *const freelist,
														const unsigned long nr_pages, unsigned int *const block_level, unsigned int *const alignment)
{
	debug_printf_function_trace("physmemzone=%p,freelist=%p,nr_pages=%lu,&block_level=%p,&alignment=%p",
		physmemzone, freelist, nr_pages, block_level, alignment);

	function_precondition ( physmemzone != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( nr_pages > 0 );
	function_precondition ( block_level != NULL );
	function_precondition ( *block_level < physmemzone->nr_pgfl_block_levels );
	function_precondition ( alignment != NULL );
	function_precondition ( *alignment < physmemzone->nr_pgfl_alignment_levels );

	unsigned long blk_lvl = ilog2(nr_pages);
	unsigned long align_lvl = 0;

	while ( blk_lvl < physmemzone->nr_pgfl_block_levels ) {
		assert ( blk_lvl < BITS_IN_LONG );
		const unsigned long nr_level_pages = (1ul << blk_lvl);
		if ( nr_level_pages >= nr_pages ) break;
		blk_lvl++;
	}

	if ( unlikely ( blk_lvl >= physmemzone->nr_pgfl_block_levels ) )
		return NULL;	/* request is too big -- (1ul << blk_lvl) of pages -- for the associated physmemzone */

	assert ( blk_lvl >= *block_level );
	assert ( blk_lvl < physmemzone->nr_pgfl_block_levels );

	const unsigned long start_block_level = blk_lvl;
	const unsigned long start_alignment_level = align_lvl;

	debug_printf_trace("start_block_level=%u/0x%lx, start_alignment_level=%u, physmemzone->nr_block_levels=%u, physmemzone->nr_alignment_levels=%u",
		start_block_level, atomic_read(&freelist->free_bitmap), start_alignment_level,
		physmemzone->nr_pgfl_block_levels, physmemzone->nr_pgfl_alignment_levels);

	mm_physpage_t* page = NULL;

	assert ( start_block_level < BITS_IN_LONG && start_block_level < physmemzone->nr_pgfl_block_levels );
	assert ( start_alignment_level < BITS_IN_LONG && start_alignment_level < physmemzone->nr_pgfl_alignment_levels );

	unsigned long blk_freebmp = atomic_read(&freelist->free_bitmap) & ~((1ul << start_block_level) - 1);

	while ( (blk_lvl = ffs(blk_freebmp)) < physmemzone->nr_pgfl_block_levels ) {

		unsigned long align_freebmp = atomic_read(&freelist->blk_pagelists[blk_lvl].free_bitmap) & ~((1ul << start_alignment_level) - 1);

		while ( (align_lvl = ffs(align_freebmp)) < physmemzone->nr_pgfl_alignment_levels ) {

			debug_printf_trace("block_level=%u/%u,mask=0x%lx/0x%lx, alignment_level=%u/%u,mask=0x%lx/0x%lx -> pagelist=%p",
				blk_lvl, physmemzone->nr_pgfl_block_levels - 1, blk_freebmp, atomic_read(&freelist->free_bitmap),
				align_lvl, physmemzone->nr_pgfl_alignment_levels - 1, align_freebmp, atomic_read(&freelist->blk_pagelists[blk_lvl].free_bitmap),
				&freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl]);

			mm_physpage_pagelist_t* pagelist = NULL;

			assert ( blk_lvl < physmemzone->nr_pgfl_block_levels );
			assert ( align_lvl < physmemzone->nr_pgfl_alignment_levels );

			/* Pick a page from the chosen freelist. */
			pagelist = __pick_physpage_from_pagelist(&freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl]);

			if ( likely ( pagelist != NULL ) ) {

				assert ( reference_counter_read(&pagelist->refcounter) == 1 );
				assert ( (pagelist->previous != pagelist && atomic_pointer_read(&pagelist->previous->next) != pagelist) || pagelist->previous == pagelist );
				assert ( (pagelist->next != pagelist && atomic_pointer_read(&pagelist->next->previous) != pagelist) || pagelist->next == pagelist );

				page = structof(pagelist, freelist, mm_physpage_t);

				assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
				assert ( mm_physpage_is_valid(page) );
				assert ( mm_physpage_is_free(page) );

				break;
			}

			align_freebmp = turnoff_rightmost_1bit(align_freebmp);

		} /* while ( align_lvl < nr_pgfl_alignment_levels ) */

		if ( page != NULL )
			break;

		blk_freebmp = turnoff_rightmost_1bit(blk_freebmp);

	} /* while ( blk_lvl < nr_pgfl_block_levels ) */

	if ( unlikely ( page == NULL ) )
		return NULL;

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	assert ( mm_physpage_is_valid(page) );
	assert ( mm_physpage_is_free(page) );
	assert ( mm_physpage_block_level(page) == blk_lvl );

	assert ( mm_physpage_block_level(page) < BITS_IN_LONG );
	assert ( (1ul << mm_physpage_block_level(page)) >= nr_pages );

	assert ( start_block_level < BITS_IN_LONG );
	assert ( start_alignment_level < BITS_IN_LONG );

	assert ( blk_lvl < physmemzone->nr_pgfl_block_levels );
	assert ( align_lvl < physmemzone->nr_pgfl_alignment_levels );

	if ( unlikely ( mm_physpage_pagelist_is_empty(&freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) ) ) {

		assert ( blk_lvl < BITS_IN_LONG && blk_lvl < physmemzone->nr_pgfl_block_levels );
		assert ( align_lvl < BITS_IN_LONG && align_lvl < physmemzone->nr_pgfl_alignment_levels );

		const unsigned long align_freebitmap = ~(1ul << align_lvl);
		atomic_and(&freelist->blk_pagelists[blk_lvl].free_bitmap, &align_freebitmap);

		if ( unlikely ( atomic_read(&freelist->blk_pagelists[blk_lvl].free_bitmap) == 0 ) ) {
			const unsigned long blk_freebitmap = ~(1ul << blk_lvl);
			atomic_and(&freelist->free_bitmap, &blk_freebitmap);
		}
	}

	*alignment = align_lvl;
	*block_level = blk_lvl;

	if ( !mm_physpage_is_isolated(page) )
		page = process_allocated_physpageblock(page, nr_pages, freelist);

	debug_printf_trace("The pageblock (page=%p,physaddr=%pa,ppn=%lu,blk_level=%u,align_level=%u,is_free=%d,refcount=%lu,virtaddr=%p,physmemzone=%p(‘%s’)) was allocated successfully.",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_alignment_level(page),
		mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)), mm_physpage_virtual_address(page),
		physmemzone, mm_physmemzone_name(physmemzone));

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( mm_physpage_is_free(page) );

	function_postcondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	return page;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __physpage_allocate_physpageblk_fastpath_at
 * ---------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : Allocate specific physical pages identified by their physical page number (ppn)
 *                 in @physmemzone.
 * ---------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @ppn         - Will be assigned the buddy level at which the request was satifised.
 *                 @nr_pages    - The number of contiguous pages to allocate.
 * ---------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ********************************************************************************************************/

static mm_physpage_t *
__physpage_allocate_physpageblk_fastpath_at (physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn, const unsigned long nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,ppn=%lu,nr_pages=%lu", physmemzone, ppn, nr_pages);

	function_precondition ( physmemzone != NULL );
	function_precondition ( nr_pages > 0 );

	mm_physpage_t *const page = __mm_physpage_descriptor_of_ppn(physmemzone, ppn);

	if ( page == NULL )
		return NULL;

	assert ( mm_physpage_ppn(page) == ppn );
	assert ( mm_physpage_is_valid(page) );
	assert ( mm_physpage_is_free(page) );
	assert ( !mm_physpage_is_formatted(page) );

	unsigned long pgidx = 0;

	while ( pgidx < nr_pages ) {

		/* attempt to lock @page from foreign threads changes. */
		if ( !reference_counter_compare_exchange(mm_physpage_refcounter(page + pgidx), 0, 1) )
			break;

		assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
		assert ( mm_physpage_is_free(page) );

		/* Remove the physical page from its freelist so it would not be available for
		 * future page allocations (until released back to the physmemzone's freelist).
		 */
		__remove_physpage_from_its_pagelist(&page->freelist);

		assert ( pgidx + mm_physpage_block_level(page) > pgidx );
		pgidx += mm_physpage_block_level(page);
	}

	/* it's or all nothing: Rollback if only less than @nr_pages requested
	 * could be satisifed.
	 */
	if ( pgidx < nr_pages ) {

		while ( pgidx > 0 ) {
			__return_physpage_back_to_freelist(page + pgidx);
			assert ( pgidx >= mm_physpage_block_level(page) );
			pgidx -= mm_physpage_block_level(page);
		}

		__return_physpage_back_to_freelist(page);

		return NULL;
	}

	const cpuidx_t cpuidx = mm_physpage_cpulocal_index(page);

	mm_physmemzone_freelist_t *const freelist = (mm_physpage_is_cpulocal(page))
			? __mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)
			: physmemzone->pgfl_global_pageblocks;

	const unsigned int blk_lvl = mm_physpage_block_level(page);
	const unsigned int align_lvl = mm_physpage_alignment_level(page);

	if ( unlikely ( mm_physpage_pagelist_is_empty(&freelist->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) ) ) {

		assert ( blk_lvl < BITS_IN_LONG && blk_lvl < physmemzone->nr_pgfl_block_levels );
		assert ( align_lvl < BITS_IN_LONG && align_lvl < physmemzone->nr_pgfl_alignment_levels );

		const unsigned long align_freebitmap = ~(1ul << align_lvl);
		atomic_and(&freelist->blk_pagelists[blk_lvl].free_bitmap, &align_freebitmap);

		if ( unlikely ( atomic_read(&freelist->blk_pagelists[blk_lvl].free_bitmap) == 0 ) ) {
			const unsigned long blk_freebitmap = ~(1ul << blk_lvl);
			atomic_and(&freelist->free_bitmap, &blk_freebitmap);
		}
	}

	debug_printf_trace("page: (page=%p,physaddr=%pa,ppn=%lu,blk_level=%u,align_level=%u,is_free=%d,virtaddr=%p,physmemzone=%p(‘%s’)) allocated successfully.",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_alignment_level(page),
		mm_physpage_is_free(page), mm_physpage_virtual_address(page), physmemzone, mm_physmemzone_name(physmemzone));

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	function_postcondition ( mm_physpage_is_free(page) );

	function_postcondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	return page;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __finalize_physpage_allocation
 * Description   : Complete allocation operation on @page and bring it to a consistent state.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page - The page to finalize its allocation operation.
 ******************************************************************************************************/

static void
__finalize_physpage_allocation (mm_physpage_t *const page)
{
	debug_printf_function_trace("page=%p", page);

	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_precondition ( mm_physpage_is_free(page) );
	function_precondition ( mm_physpageblock_length(page) > 0 );

	function_precondition (			(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_precondition (			(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	ON_DEBUG ( const unsigned long kernel_image_start_ppn = mm_ppn_of_physaddr(__sys_kernel_image_segment->seg_address.physical.base.address) );
	ON_DEBUG ( const unsigned long kernel_image_end_ppn = mm_ppn_of_physaddr(__sys_kernel_image_segment->seg_address.physical.end.address) );

	ON_DEBUG ( assert ( kernel_image_start_ppn <= kernel_image_end_ppn ) );

	ON_DEBUG ( const unsigned long page_ppn = mm_physpage_ppn(page) );
	ON_DEBUG ( assert ( (page_ppn + mm_physpageblock_length(page) - 1) < kernel_image_start_ppn || page_ppn > kernel_image_end_ppn ) );

	const unsigned long nr_pages = mm_physpageblock_length(page);

	debug_printf_trace("Finalizing page allocation of page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,blk_lvl=%u,align_lvl=%u,nr_pages=%u,is_free=%d,refcount=%lu,isolated=%d,physmemzone=%p(‘%s’)...",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
		mm_physpage_block_level(page), mm_physpage_alignment_level(page), nr_pages, mm_physpage_is_free(page),
		reference_counter_read(mm_physpage_refcounter(page)), mm_physpage_is_isolated(page),
		mm_physpage_physmemzone(page), mm_physmemzone_name(mm_physpage_physmemzone(page)));

	if ( !mm_physpage_is_isolated(page) ) {

		unsigned long pgidx = 0;

		while ( pgidx < nr_pages ) {

			mm_physpage_t *const page_cursor = page + pgidx;

			cacheline_prefetch_write(page_cursor + 1);

			ON_DEBUG ( const unsigned long page_cursor_ppn = mm_physpage_ppn(page_cursor) );
			ON_DEBUG ( assert ( page_cursor_ppn < kernel_image_start_ppn || page_cursor_ppn > kernel_image_end_ppn ) );

			assert (			(page_cursor->freelist.previous != &page_cursor->freelist
							&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page_cursor->freelist.previous->next) != &page_cursor->freelist)
						|| page_cursor->freelist.previous == &page_cursor->freelist );
			assert (			(page_cursor->freelist.next != &page_cursor->freelist
							&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page_cursor->freelist.next->previous) != &page_cursor->freelist)
						|| page_cursor->freelist.next == &page_cursor->freelist );

			mm_physpageblock_block_index(page_cursor) = pgidx;
			mm_physpage_pagelist_init(&page_cursor->pagelist);

			debugv_printf_trace("Finalized page allocation unit (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,blk_lvl=%u,align_lvl=%u,pgidx=%u,is_free=%d).",
				page_cursor, mm_physpage_physical_address(page_cursor), mm_physpage_ppn(page_cursor), mm_physpage_virtual_address(page_cursor),
				mm_physpage_block_level(page_cursor), mm_physpage_alignment_level(page_cursor), pgidx, mm_physpage_is_free(page_cursor));

			pgidx++;

		} /* while */

		debug_printf_trace("Finalized page allocation (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,blk_lvl=%u,align_lvl=%u,pgidx=%u,is_free=%d,refcount=%lu).",
			page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
			mm_physpage_block_level(page), mm_physpage_alignment_level(page), pgidx, mm_physpage_is_free(page),
			reference_counter_read(mm_physpage_refcounter(page)));

	} /* !mm_physpage_is_isolated(page) )*/

	mm_physpageblock_block_index(page) = 0;
	mm_physpage_pagelist_init(&page->pagelist);

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	reference_counter_increment(mm_physpage_refcounter(page));

	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( !mm_physpage_is_free(page) );
	function_postcondition ( mm_physpage_is_blkhead(page) );
	function_postcondition ( mm_physpageblock_block_index(page) == 0 );
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 2 );

	function_postcondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __finalize_physpage_freeing
 * Description   : Complete page free operation on @page and bring it to a consistent state.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page - The page to finalize its free operation.
 ******************************************************************************************************/

static void
__finalize_physpage_freeing (mm_physpage_t *const page)
{
	debug_printf_function_trace("page=%p", page);

	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_precondition ( !mm_physpage_is_isolated(page) );

	debug_printf_trace("Finalizing page freeing: (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,blk_level=%u,align_level=%u,nr_pages=%'lu,is_free=%d,physmemzone=%p(‘%s’)...",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_virtual_address(page),
		mm_physpage_block_level(page), mm_physpage_alignment_level(page), mm_physpageblock_length(page), mm_physpage_is_free(page),
		mm_physpage_physmemzone(page), mm_physmemzone_name(mm_physpage_physmemzone(page)));

	ON_DEBUG ( const unsigned long kernel_image_start_ppn = mm_ppn_of_physaddr(__sys_kernel_image_segment->seg_address.physical.base.address) );
	ON_DEBUG ( const unsigned long kernel_image_end_ppn = mm_ppn_of_physaddr(__sys_kernel_image_segment->seg_address.physical.end.address) );

	ON_DEBUG ( assert ( kernel_image_start_ppn <= kernel_image_end_ppn ) );

	ON_DEBUG ( const unsigned long page_ppn = mm_physpage_ppn(page) );
	ON_DEBUG ( assert ( page_ppn < kernel_image_start_ppn || page_ppn > kernel_image_end_ppn ) );

	function_precondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	function_postcondition ( page->freelist.previous != &page->freelist );
	function_postcondition ( page->freelist.next != &page->freelist );

	function_postcondition ( mm_physpage_is_blkhead(page) );
	function_postcondition ( mm_physpage_is_blkhead(page) );
	function_postcondition ( !mm_physpage_is_formatted(page) );

	assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );

	/* Immediately after resetting of @page's refcounter this page might be allocated
	 * by a different (a.k.a here as "foreign") thread (i.e. "snatched").
	 * Consequently, no change nor reference to @page's beyond this point are allowed by this thread.
	 */
	reference_counter_reset(mm_physpage_refcounter(page));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __push_physpage_to_pagelist
 * Description   : Insert @page to the physical pagelist @pagelist of a physical memory zone.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page     - The page to add to the pagelist @pagelist.
 *                 @pagelist - The pagelist that will accept the page @page.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : The inserted @page.
 ******************************************************************************************************/

static mm_physpage_pagelist_t *
__push_physpage_to_pagelist (mm_physpage_pagelist_t *const page, mm_physmemzone_pagelist_t *const pagelist)
{
	debug_printf_function_trace("page=%p,pagelist=%p", page, pagelist);

	function_precondition ( page != NULL );
	function_precondition ( pagelist != NULL );
	function_precondition ( page != &pagelist->list );
	/* @page is either being released and is going to be returned to the freelist,
	 * or it is just moving between freelists' levels. */
	function_precondition ( reference_counter_read(&page->refcounter) == 1 );
	function_precondition ( mm_physpage_is_valid(structof(page, freelist, mm_physpage_t)) );
	function_precondition ( mm_physpage_is_free(structof(page, freelist, mm_physpage_t)) );
	function_precondition ( mm_physpage_block_level(structof(page, freelist, mm_physpage_t)) == pagelist->list.blk_level );
	function_precondition ( mm_physpage_alignment_level(structof(page, freelist, mm_physpage_t)) == pagelist->list.align_level );

	function_precondition (	(page->previous != page && (mm_physpage_pagelist_t*) atomic_pointer_read(&page->previous->next) != page)
									|| page->previous == page);
	function_precondition (	(page->next != page && (mm_physpage_pagelist_t*) atomic_pointer_read(&page->next->previous) != page)
									|| page->next == page);

	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Consistent );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Consistent );
	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Consistent );

	page->__link_State = __mm_physpage_link_State_Updating_Both;

	mm_physpage_pending_op_descriptor_t pending_push_op;

	mm_physpage_pending_operation_initialize(&pending_push_op, &pagelist->list);

	pending_push_op.type = __mm_physpage_pending_op_Pushing;
	pending_push_op.push_ctrl.page = page;
	pending_push_op.push_ctrl.pagelist = pagelist;

	bool published_successfully = false;
	bool rollback_on_completion = false;

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_push_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_push_op) );
	assert ( !pending_push_op.push_ctrl.page_was_snatched );

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Updating );

	assert ( pagelist->list.previous != NULL );
	assert ( pagelist->list.previous->next != NULL );

	mm_physpage_pagelist_t* tail = &pagelist->list;

	assert ( (tail != &pagelist->list && mm_physpage_is_valid(structof(tail, freelist, mm_physpage_t)))
				|| tail == &pagelist->list );

	mm_physpage_pagelist_t* previous = atomic_pointer_read(&tail->previous);

	assert ( (previous != &pagelist->list && mm_physpage_is_valid(structof(previous, freelist, mm_physpage_t)))
				|| previous == &pagelist->list );

	assert ( pending_push_op.push_ctrl.page == page );
	assert ( atomic_read(&pending_push_op.push_ctrl.page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&pending_push_op.push_ctrl.page->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&pending_push_op.push_ctrl.page->__next_link_State) == __mm_physpage_link_State_Updating );

	while ( !mm_physpage_pending_operation_is_completed(&pending_push_op) ) {

		assert ( rollback_on_completion == false );

		if ( unlikely ( !reference_counter_compare_exchange(&tail->refcounter, 0, 1) ) ) {

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_push_op, &pagelist->list) )
				published_successfully = true;

			tail = atomic_pointer_read(&tail->previous);

			continue;
		}

		assert ( rollback_on_completion == false );

		if ( unlikely ( tail->blk_level != pagelist->list.blk_level || tail->align_level != pagelist->list.align_level ) ) {

			/* rollback all state changes */
			reference_counter_reset(&tail->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_push_op, &pagelist->list) )
				published_successfully = true;

			tail = &pagelist->list;	/* back to where we belong (rewind the original list) */

			continue;
		}

		assert ( rollback_on_completion == false );
		assert ( reference_counter_read(&tail->refcounter) == 1 );
		assert ( (tail != &pagelist->list && tail->previous != tail) || tail == &pagelist->list );
		assert ( (tail != &pagelist->list && mm_physpage_is_valid(structof(tail, freelist, mm_physpage_t)))
					|| tail == &pagelist->list );

		/* Update the next link */
		if ( !atomic_compare_exchange(&tail->__previous_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {

			/* rollback all state changes */
			reference_counter_reset(&tail->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_push_op, &pagelist->list) )
				published_successfully = true;

			tail = atomic_pointer_read(&tail->previous);

			continue;
		}

		assert ( rollback_on_completion == false );
		assert ( reference_counter_read(&tail->refcounter) == 1 );
		assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );

		/* __________________________________________________________________________________________ */

		previous = tail->previous;
		assert ( previous != NULL );

		/* __________________________________________________________________________________________ */

		assert ( reference_counter_read(&tail->refcounter) == 1 );

		assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
		assert ( (tail != &pagelist->list && mm_physpage_is_valid(structof(tail, freelist, mm_physpage_t))) || tail == &pagelist->list );

		assert ( tail->blk_level == pagelist->list.blk_level );
		assert ( previous->blk_level == pagelist->list.blk_level );

		assert ( rollback_on_completion == false );

		/* Update the previous link */
		if ( !atomic_compare_exchange(&previous->__next_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {

			/* rollback all state changes */
			atomic_write(&tail->__previous_link_State, __mm_physpage_link_State_Consistent);
			reference_counter_reset(&tail->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_push_op, &pagelist->list) )
				published_successfully = true;

			tail = atomic_pointer_read(&tail->previous);

			continue;
		}

		/* __________________________________________________________________________________________ */

		/* Rollback checkpoint. */
		rollback_on_completion = true;

		/* __________________________________________________________________________________________ */

		assert ( reference_counter_read(&tail->refcounter) == 1 );

		assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
		assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );

		assert ( (tail != &pagelist->list && mm_physpage_is_valid(structof(tail, freelist, mm_physpage_t))) || tail == &pagelist->list );
		assert ( (previous != &pagelist->list && mm_physpage_is_valid(structof(previous, freelist, mm_physpage_t))) || previous == &pagelist->list );

		assert ( previous == atomic_pointer_read(&tail->previous) );

		assert ( tail->blk_level == pagelist->list.blk_level );
		assert ( previous->blk_level == pagelist->list.blk_level );

		assert ( tail->align_level == pagelist->list.align_level );
		assert ( previous->align_level == pagelist->list.align_level );

		assert ( rollback_on_completion == true );

		break;

	} /* while ( !mm_physpage_pending_operation_is_completed(&pending_push_op) ) */

	if ( published_successfully ) {
		/* Signal other concurrent threads that helping with this pending page insertion is no longer needed. */
		mm_physpage_unpublish_pending_operation(&pending_push_op);
		mm_physpage_wait_pending_operation(&pending_push_op);
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_push_op) );
	assert ( pagelist->list.pending_op_descriptor != &pending_push_op );

	if ( mm_physpage_pending_operation_is_completed(&pending_push_op) ) {

		if ( !pending_push_op.push_ctrl.page_was_snatched ) {
			assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
			atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);
		}

		if ( rollback_on_completion ) {

			/* rollback all state changes */

			assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
			atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);

			assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
			atomic_write(&tail->__previous_link_State, __mm_physpage_link_State_Consistent);

			assert ( reference_counter_read(&tail->refcounter) == 1 );
			reference_counter_reset(&tail->refcounter);
		}

		mm_percpu(pagelist->phase).push = tail->previous;

		function_postcondition ( (!pending_push_op.push_ctrl.page_was_snatched && page->blk_level == pagelist->list.blk_level) || pending_push_op.push_ctrl.page_was_snatched );
		function_postcondition ( (!pending_push_op.push_ctrl.page_was_snatched && page->align_level == pagelist->list.align_level) || pending_push_op.push_ctrl.page_was_snatched );
		function_postcondition ( (!pending_push_op.push_ctrl.page_was_snatched && reference_counter_read(&page->refcounter) == 1) || pending_push_op.push_ctrl.page_was_snatched );

		return (pending_push_op.push_ctrl.page_was_snatched) ? NULL : page;
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_push_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_push_op) );

	assert ( tail != page );
	assert ( tail != NULL );
	assert ( previous != NULL );

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );

	assert ( tail->blk_level == pagelist->list.blk_level );
	assert ( previous->blk_level == pagelist->list.blk_level );

	assert ( tail->align_level == pagelist->list.align_level );
	assert ( previous->align_level == pagelist->list.align_level );

	/* @page is either being released and is going to be returned to the freelist or it is just moving between freelists' levels. */
	assert ( reference_counter_read(&page->refcounter) == 1 );

	ON_DEBUG ( assert ( mm_physpage_block_level(structof(page, freelist, mm_physpage_t)) == pagelist->list.blk_level ); )
	assert ( (previous != &pagelist->list && previous->blk_level == pagelist->list.blk_level) || previous == &pagelist->list );

	assert ( page != &pagelist->list );
	assert ( tail != page );
	assert ( previous != page );

	/* Try to help a concurrent foreign thread by attempting
	 * to commit its pending operation. */
	bool pending_op_committed =
		__mm_page_commit_foreign_pending_operation(&pagelist->list, &pending_push_op) ? true : false;

	if ( pending_op_committed && pending_push_op.push_ctrl.page_was_snatched ) {

		/* rollback all state changes */

		assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
		atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);

		assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
		atomic_write(&tail->__previous_link_State, __mm_physpage_link_State_Consistent);

		assert ( reference_counter_read(&tail->refcounter) == 1 );
		reference_counter_reset(&tail->refcounter);

		return NULL;
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_push_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_push_op) );
	assert ( !pending_push_op.push_ctrl.page_was_snatched );

	/* ________________________________________________________________________________________ */

	/* Add @page between @previous and @tail pages */
	page->previous = previous;
	page->next = tail;

	/* Ensure @page's links are consistent with other CPUs before adding it to the pagelist. */
	memory_barrier_memory_write_mp;

	/* ________________________________________________________________________________________ */

	assert ( tail->blk_level == pagelist->list.blk_level );
	assert ( previous->blk_level == pagelist->list.blk_level );

	assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );

	assert ( previous == atomic_pointer_read(&tail->previous) );

	/* ________________________________________________________________________________________ */

	/* Add @page to the @pagelist. */
	tail->previous = page;
	previous->next = page;

	/* ________________________________________________________________________________________ */

	function_postcondition ( page->previous == previous );
	function_postcondition ( page->next == tail );
	function_postcondition ( tail->previous == page );
	function_postcondition ( previous->next == page );
	function_postcondition ( page != tail );
	function_postcondition ( page->previous->next == page );
	function_postcondition ( page->next->previous == page );

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );

	/* @page is either being released and is going to be returned to the
	 * freelist or it is just moving between freelists' levels. */
	assert ( reference_counter_read(&page->refcounter) == 1 );

	assert ( tail != page );

	assert ( tail->blk_level == pagelist->list.blk_level );
	assert ( previous->blk_level == pagelist->list.blk_level );
	assert ( page->blk_level == pagelist->list.blk_level );

	assert ( tail->align_level == pagelist->list.align_level );
	assert ( previous->align_level == pagelist->list.align_level );
	assert ( page->align_level == pagelist->list.align_level );

	assert ( atomic_read(&tail->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );

	assert ( reference_counter_read(&page->refcounter) == 1 );

	assert ( (tail->previous != &pagelist->list && mm_physpage_is_valid(structof(tail->previous, freelist, mm_physpage_t)))
				|| tail->previous == &pagelist->list );

	/* ________________________________________________________________________________________ */

	/* Ensure @page's links are consistent with other CPUs before adding it to the pagelist. */
	memory_barrier_memory_write_mp;

	atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);
	atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);
	atomic_write(&tail->__previous_link_State, __mm_physpage_link_State_Consistent);

	assert ( reference_counter_read(&tail->refcounter) == 1 );
	reference_counter_reset(&tail->refcounter);

	/* ________________________________________________________________________________________ */

	function_postcondition ( !mm_physpage_pagelist_is_empty(&pagelist->list) );

	function_postcondition ( (tail != &pagelist->list && mm_physpage_is_valid(structof(tail, freelist, mm_physpage_t))) || tail == &pagelist->list );
//	function_postcondition ( (tail->previous != &pagelist->list && mm_physpage_is_valid(structof(tail->previous, freelist, mm_physpage_t))) || tail->previous == &pagelist->list );

	mm_percpu(pagelist->phase).push = tail->previous;

	function_postcondition ( page->blk_level == pagelist->list.blk_level );
	function_postcondition ( page->align_level == pagelist->list.align_level );
	function_postcondition ( mm_physpage_is_valid(structof(page, freelist, mm_physpage_t)) );
	function_postcondition ( mm_physpage_block_level(structof(page, freelist, mm_physpage_t)) == pagelist->list.blk_level );
	function_postcondition ( !mm_physpage_pending_operation_is_in_progress(&pending_push_op) );

	function_postcondition ( !pending_push_op.push_ctrl.page_was_snatched );
	function_postcondition ( reference_counter_read(&page->refcounter) == 1 );

	return page;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __pick_physpage_from_pagelist
 * Description   : Return a page from a specific the pagelist @pagelist to be allocated to the user and
 *                 remove it from that pagelist.
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @pagelist   - The pagelist from which to pick a page.
 *                 @blk_lvl    - The block level of @pagelist.
 * ----------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Return        : The page descriptor of the page removed from the head of the pagelist.
 *                 The page that was successfully picked out (removed) from the pagelist @pagelist or
 *                 NULL in case no pages are available in the requested pagelist @pagelist.
 *********************************************************************************************************/

static mm_physpage_pagelist_t *
__pick_physpage_from_pagelist (mm_physmemzone_pagelist_t *const pagelist)
{
	debug_printf_function_trace("pagelist=%p", pagelist);

	function_precondition ( pagelist != NULL );

	mm_physpage_pagelist_t* current_phase = mm_percpu(pagelist->phase).pick;
	mm_physpage_pagelist_t* head = (current_phase != NULL && reference_counter_read(&current_phase->refcounter) == 0) ? current_phase : &pagelist->list;

	mm_physpage_pagelist_t* previous = NULL;
	mm_physpage_pagelist_t* next = NULL;

	assert ( (head != &pagelist->list && mm_physpage_is_valid(structof(head, freelist, mm_physpage_t))) || head == &pagelist->list );

	mm_physpage_pending_op_descriptor_t pending_pick_op;

	mm_physpage_pending_operation_initialize(&pending_pick_op, &pagelist->list);

	pending_pick_op.type = __mm_physpage_pending_op_Picking;
	pending_pick_op.pick_ctrl.pagelist = pagelist;

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_pick_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_pick_op) );

	bool published_successfully = false;
	bool rollback_on_completion = false;

	/* Choose a free page and remove it from the freelist @pagelist */
	while ( !mm_physpage_pending_operation_is_completed(&pending_pick_op) ) {

		assert ( rollback_on_completion == false );

		head = atomic_pointer_read(&head->next);

		/* First check if the freelist has anything to offer (meaning whether it is empty or not). */
		if ( unlikely ( head == &pagelist->list ) ) {

			if ( current_phase != NULL ) {
				/* need to restart the scan for a page because only part of the freelist was visited */
				current_phase = NULL;
				head = &pagelist->list;	/* rewind (start over) */
				continue;
			}

			if ( published_successfully ) {
				/* Signal other concurrent threads that helping with this pending page picking is no longer needed. */
				mm_physpage_unpublish_pending_operation(&pending_pick_op);
				mm_physpage_wait_pending_operation(&pending_pick_op);
			}

			assert ( !mm_physpage_pending_operation_is_in_progress(&pending_pick_op) );
			assert ( pagelist->list.pending_op_descriptor != &pending_pick_op );

			/* Maybe a pending push operation by another thread had the chance to pass us a page?
			 * Check before finalling giving up. */
			if ( mm_physpage_pending_operation_is_completed(&pending_pick_op) ) {
				/* Yes! Saved at the last minute.... woof... */
				published_successfully = false;
				break;
							/* Try to help a concurrent foreign thread by attempting to commit its pending operation. */
			} else if ( __mm_page_commit_foreign_pending_operation(&pagelist->list, &pending_pick_op)
							&& pending_pick_op.pick_ctrl.out_page != NULL )
			{
				mm_physpage_complete_pending_operation(&pending_pick_op);
				published_successfully = false;
				break;
			}

			debug_printf_trace("Could not pick a physical page from the head of physical pagelist %p: "
									 "No free physical pages available for allocation at block level %u and alignment level %u of the freelist.",
									 pagelist, pagelist->list.blk_level, pagelist->list.align_level);

			return NULL; /* the freelist @pagelist is exhausted */
		}

		assert ( rollback_on_completion == false );

		/* Check whether the page has already been removed from the freelist and so already allocated to a different thread. */
		if ( unlikely ( !reference_counter_compare_exchange(&head->refcounter, 0, 1) ) ) {
			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_pick_op, &pagelist->list) )
				published_successfully = true;
			continue;	/* retry and attempt to pick possibly a different page. */
		}

		assert ( rollback_on_completion == false );
		assert ( reference_counter_read(&head->refcounter) == 1 );

		if ( unlikely ( head->blk_level != pagelist->list.blk_level || head->align_level != pagelist->list.align_level) ) {

			/* rollback all state changes */
			reference_counter_reset(&head->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_pick_op, &pagelist->list) )
				published_successfully = true;

			head = &pagelist->list;	/* back to where we belong (rewind the original list) */

			continue;
		}

		assert ( rollback_on_completion == false );

		assert ( reference_counter_read(&head->refcounter) == 1 );

		assert ( (head != &pagelist->list && mm_physpage_is_valid(structof(head, freelist, mm_physpage_t))) || head == &pagelist->list );
		assert ( (head != &pagelist->list && head->next != head) || head == &pagelist->list );
		assert ( mm_physpage_block_level(structof(head, freelist, mm_physpage_t)) == pagelist->list.blk_level );

		if ( !atomic_compare_exchange(&head->__link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Removing_Both) ) {

			/* rollback all state changes */
			reference_counter_reset(&head->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_pick_op, &pagelist->list) )
				published_successfully = true;

			continue;	/* retry and attempt to pick possibly a different page. */
		}

		assert ( rollback_on_completion == false );

		assert ( reference_counter_read(&head->refcounter) == 1 );
		assert ( mm_physpage_block_level(structof(head, freelist, mm_physpage_t)) == pagelist->list.blk_level );

		assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
		assert ( atomic_read(&head->__previous_link_State) == __mm_physpage_link_State_Removing );
		assert ( atomic_read(&head->__next_link_State) == __mm_physpage_link_State_Removing );

		assert ( mm_physpage_is_valid(structof(head, freelist, mm_physpage_t)) );
		assert ( head->blk_level == pagelist->list.blk_level );

		assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );

		/* ________________________________________________________________________________________ */

		previous	= head->previous; assert ( previous != NULL );
		next		= head->next;		assert ( next != NULL );

		/* ________________________________________________________________________________________ */

		assert ( previous != head && next != head );

		assert ( (previous != &pagelist->list && mm_physpage_is_valid(structof(previous, freelist, mm_physpage_t))) || previous == &pagelist->list );
		assert ( (next != &pagelist->list && mm_physpage_is_valid(structof(next, freelist, mm_physpage_t))) || next == &pagelist->list );

		if ( !atomic_compare_exchange(&previous->__next_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {

			/* rollback all state changes */
			atomic_write_short(&head->__link_State, __mm_physpage_link_State_Consistent);
			reference_counter_reset(&head->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_pick_op, &pagelist->list) )
				published_successfully = true;

			continue;	/* retry and attempt to pick possibly a different page. */
		}

		assert ( rollback_on_completion == false );

		assert ( reference_counter_read(&head->refcounter) == 1 );
		assert ( mm_physpage_block_level(structof(head, freelist, mm_physpage_t)) == pagelist->list.blk_level );

		assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
		assert ( atomic_read(&head->__previous_link_State) == __mm_physpage_link_State_Removing );
		assert ( atomic_read(&head->__next_link_State) == __mm_physpage_link_State_Removing );

		assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );

		assert ( previous == head->previous );
		assert ( next == head->next );

		if ( !atomic_compare_exchange(&next->__previous_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {

			/* rollback all state changes */
			atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);
			atomic_write_short(&head->__link_State, __mm_physpage_link_State_Consistent);
			reference_counter_reset(&head->refcounter);

			/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
			if ( mm_physpage_publish_pending_operation(&pending_pick_op, &pagelist->list) )
				published_successfully = true;

			continue;	/* retry and attempt to pick possibly a different page. */
		}

		/* ________________________________________________________________________________________ */

		/* Rollback checkpoint. */
		rollback_on_completion = true;

		/* ________________________________________________________________________________________ */

		assert ( reference_counter_read(&head->refcounter) == 1 );

		assert ( 	mm_physpage_is_blkhead(structof(head, freelist, mm_physpage_t))
					&& mm_physpage_block_level(structof(head, freelist, mm_physpage_t)) == pagelist->list.blk_level );

		assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
		assert ( atomic_read(&head->__previous_link_State) == __mm_physpage_link_State_Removing );
		assert ( atomic_read(&head->__next_link_State) == __mm_physpage_link_State_Removing );

		assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
		assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

		assert ( (previous != &pagelist->list && mm_physpage_is_valid(structof(previous, freelist, mm_physpage_t))) || previous == &pagelist->list );
		assert ( (next != &pagelist->list && mm_physpage_is_valid(structof(next, freelist, mm_physpage_t))) || next == &pagelist->list );

		assert ( previous == head->previous );
		assert ( next == head->next );

		assert ( rollback_on_completion == true );

		break;

	} /* while ( !mm_physpage_pending_operation_is_completed(&pending_pick_op) ) */

	if ( published_successfully ) {
		/* Signal other concurrent threads that helping with this pending page picking is no longer needed. */
		mm_physpage_unpublish_pending_operation(&pending_pick_op);
		mm_physpage_wait_pending_operation(&pending_pick_op);
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_pick_op) );
	assert ( pagelist->list.pending_op_descriptor != &pending_pick_op );

	if ( mm_physpage_pending_operation_is_completed(&pending_pick_op) ) {

		assert ( pending_pick_op.pick_ctrl.out_page != NULL );
		assert ( pending_pick_op.pick_ctrl.pagelist == pagelist );

		mm_physpage_pagelist_t *const out_page = pending_pick_op.pick_ctrl.out_page;

		assert ( mm_physpage_is_valid(structof(out_page, freelist, mm_physpage_t)) );

		if ( rollback_on_completion ) {

			/* rollback all state changes */

			assert ( (next != &pagelist->list && mm_physpage_is_valid(structof(next, freelist, mm_physpage_t))) || next == &pagelist->list );
			assert ( (previous != &pagelist->list && mm_physpage_is_valid(structof(previous, freelist, mm_physpage_t))) || previous == &pagelist->list );

			assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );
			atomic_write(&next->__previous_link_State, __mm_physpage_link_State_Consistent);

			assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
			atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);

			assert ( head != out_page );

			assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
			atomic_write_short(&head->__link_State, __mm_physpage_link_State_Consistent);

			assert ( reference_counter_read(&head->refcounter) == 1 );
			reference_counter_reset(&head->refcounter);
		}

		mm_percpu(pagelist->phase).pick = next;

		function_postcondition ( mm_physpage_is_valid(structof(out_page, freelist, mm_physpage_t)) );
		function_postcondition ( mm_physpage_is_blkhead(structof(out_page, freelist, mm_physpage_t)) );
		function_postcondition ( mm_physpage_block_level(structof(out_page, freelist, mm_physpage_t)) == pagelist->list.blk_level );
		function_postcondition ( mm_physpage_alignment_level(structof(out_page, freelist, mm_physpage_t)) == pagelist->list.align_level );

		function_postcondition ( reference_counter_read(&out_page->refcounter) == 1 );

		return out_page;
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_pick_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_pick_op) );

	assert ( head != NULL );
	assert ( head != &pagelist->list );

	assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
	assert ( atomic_read(&head->__previous_link_State) == __mm_physpage_link_State_Removing );
	assert ( atomic_read(&head->__next_link_State) == __mm_physpage_link_State_Removing );

	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

	assert ( reference_counter_read(&head->refcounter) == 1 );

	assert ( atomic_pointer_read(&previous->next) == head );
	assert ( atomic_pointer_read(&next->previous) == head );

	assert ( previous == atomic_pointer_read(&head->previous) );
	assert ( next == atomic_pointer_read(&head->next) );

	/* _____________________________________________________________________________________________ */

	/* Remove the page from the list by unlinking it from its (immediate) neighbors. */
	next->previous = previous;
	previous->next = next;

	/* _____________________________________________________________________________________________ */

	assert ( previous == atomic_pointer_read(&head->previous) );
	assert ( next == atomic_pointer_read(&head->next) );

	assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
	assert ( atomic_read(&head->__previous_link_State) == __mm_physpage_link_State_Removing );
	assert ( atomic_read(&head->__next_link_State) == __mm_physpage_link_State_Removing );
	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

	function_postcondition ( (head->previous != head && head->previous->next != head) || (head->previous == head ) );
	function_postcondition ( (head->next != head && head->next->previous != head) || (head->next == head ) );
	function_postcondition ( previous != head && next != head );
	function_postcondition ( previous->next != head );
	function_postcondition ( next->previous != head );

	assert ( atomic_read(&head->__link_State) == __mm_physpage_link_State_Removing_Both );
	assert ( atomic_read(&head->__previous_link_State) == __mm_physpage_link_State_Removing );
	assert ( atomic_read(&head->__next_link_State) == __mm_physpage_link_State_Removing );
	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

	function_postcondition ( reference_counter_read(&head->refcounter) == 1 );
	function_postcondition ( mm_physpage_is_blkhead(structof(head, freelist, mm_physpage_t)) );
	function_postcondition ( mm_physpage_block_level(structof(head, freelist, mm_physpage_t)) == pagelist->list.blk_level );

	/* _____________________________________________________________________________________________ */

	/* Ensure @page's links are consistent with other CPUs before adding it to the pagelist. */
	memory_barrier_memory_write_mp;

	atomic_write(&next->__previous_link_State, __mm_physpage_link_State_Consistent);
	atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);
	atomic_write_short(&head->__link_State, __mm_physpage_link_State_Consistent);

	/* _____________________________________________________________________________________________ */

	mm_percpu(pagelist->phase).pick = next;

	assert ( (next != &pagelist->list && mm_physpage_is_valid(structof(next, freelist, mm_physpage_t))) || next == &pagelist->list );

	function_postcondition ( head != NULL );
	function_postcondition ( mm_physpage_is_valid(structof(head, freelist, mm_physpage_t)) );

	ON_DEBUG ( mm_physpage_t *const _head = structof(head, freelist, mm_physpage_t); )

	function_postcondition (		(_head->freelist.previous != &_head->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&_head->freelist.previous->next) != &_head->freelist)
									|| _head->freelist.previous == &_head->freelist );
	function_postcondition (		(_head->freelist.next != &_head->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&_head->freelist.next->previous) != &_head->freelist)
									|| _head->freelist.next == &_head->freelist );

	function_postcondition ( reference_counter_read(&head->refcounter) == 1 );

	return head;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __remove_physpage_from_its_pagelist
 * Description   : Remove a page from the pagelist @pagelist.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page     - The page to remove.
 *                 @pagelist - The pagelist to remove the page @page from.
 ******************************************************************************************************/

static void
__remove_physpage_from_its_pagelist (mm_physpage_pagelist_t *const page)
{
	debug_printf_function_trace("page=%p", page);

	function_precondition ( mm_physpage_is_valid(structof(page, freelist, mm_physpage_t)) );
	function_precondition ( reference_counter_read(&page->refcounter) == 1 );
	function_precondition ( mm_physpage_is_free(structof(page, freelist, mm_physpage_t)) );

	mm_physpage_pagelist_t* previous = atomic_pointer_read(&page->previous);
	mm_physpage_pagelist_t* next = atomic_pointer_read(&page->next);

	mm_physpage_pending_op_descriptor_t pending_remove_op;

	mm_physpage_pending_operation_initialize(&pending_remove_op, page);

	pending_remove_op.type				  = __mm_physpage_pending_op_Removing;
	pending_remove_op.remove_ctrl.page = page;

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_remove_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_remove_op) );

	bool published_successfully = false;
	bool rollback_on_completion = false;

	while ( !mm_physpage_pending_operation_is_completed(&pending_remove_op) ) {

		assert ( reference_counter_read(&page->refcounter) == 1 );
		assert ( rollback_on_completion == false );

		/* Publish the insertion operation of this page so that other potential concurrent threads can help. */
		if ( mm_physpage_publish_pending_operation(&pending_remove_op, page) )
			published_successfully = true;

		assert ( rollback_on_completion == false );

		if ( !atomic_compare_exchange(&page->__link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Removing_Both) )
			continue;

		assert ( rollback_on_completion == false );

		assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Removing_Both );
		assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Removing );
		assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Removing );

		assert ( reference_counter_read(&page->refcounter) == 1 );

		assert ( atomic_pointer_read(&page->previous->next) == page );
		assert ( atomic_pointer_read(&page->next->previous) == page );

		/* _____________________________________________________________________________________________ */

		previous	= page->previous; assert ( previous != NULL );
		next		= page->next;		assert ( next != NULL );

		/* _____________________________________________________________________________________________ */

		assert ( previous != page && next != page );

		/*
		 * Remove @page from the pagelist @pagelist.
		 */

		if ( !atomic_compare_exchange(&previous->__next_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);
			continue;
		}

		assert ( rollback_on_completion == false );
		assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Removing_Both );
		assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
		assert ( reference_counter_read(&page->refcounter) == 1 );

		if ( !atomic_compare_exchange(&next->__previous_link_State, __mm_physpage_link_State_Consistent, __mm_physpage_link_State_Updating) ) {
			/* rollback all state changes */
			atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);
			atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);
			continue;
		}

		/* __________________________________________________________________________________________ */

		/* Rollback checkpoint. */
		rollback_on_completion = true;

		/* __________________________________________________________________________________________ */

		assert ( reference_counter_read(&page->refcounter) == 1 );

		assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Removing_Both );
		assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Removing );
		assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Removing );
		assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
		assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

		assert ( previous == page->previous );
		assert ( next == page->next );

		assert ( atomic_pointer_read(&previous->next) == page );
		assert ( atomic_pointer_read(&next->previous) == page );

		assert ( pending_remove_op.remove_ctrl.page == page );
		assert ( atomic_read(&pending_remove_op.remove_ctrl.page->__link_State) == __mm_physpage_link_State_Removing_Both );

		assert ( rollback_on_completion == true );

		break;

	} /* while */

	if ( published_successfully ) {
		/* Signal other concurrent threads that helping with this pending page removal is no longer needed. */
		mm_physpage_unpublish_pending_operation(&pending_remove_op);
		mm_physpage_wait_pending_operation(&pending_remove_op);
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_remove_op) );

	if ( mm_physpage_pending_operation_is_completed(&pending_remove_op) ) {

		if ( rollback_on_completion ) {

			assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );
			atomic_write(&next->__previous_link_State, __mm_physpage_link_State_Consistent);

			assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
			atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);

			assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Removing_Both );
			atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);
		}

		function_postcondition ( (page->previous != page && page->previous->next != page) || (page->previous == page) );
		function_postcondition ( (page->next != page && page->next->previous != page) || (page->next == page) );
		function_postcondition ( reference_counter_read(&page->refcounter) == 1 );

		return;
	}

	assert ( !mm_physpage_pending_operation_is_in_progress(&pending_remove_op) );
	assert ( !mm_physpage_pending_operation_is_completed(&pending_remove_op) );

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Removing_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Removing );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Removing );

	assert ( reference_counter_read(&page->refcounter) == 1 );

	assert ( page->previous == previous );
	assert ( page->next == next );
	assert ( mm_physpage_is_valid(structof(page, freelist, mm_physpage_t)) );

	assert ( previous != page );
	assert ( previous->next == page );
	assert ( next != page );
	assert ( next->previous == page );

	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

	assert ( previous == page->previous );
	assert ( next == page->next );

	/* _____________________________________________________________________________________________ */

	previous->next = next;
	next->previous = previous;

	/* _____________________________________________________________________________________________ */

	assert ( previous == page->previous );
	assert ( next == page->next );

	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );

	/* Try to help a concurrent foreign thread by attempting to commit its pending operation. */
	__mm_page_commit_foreign_pending_operation(previous, &pending_remove_op);

	assert ( atomic_read(&previous->__next_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&next->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Removing_Both );

	atomic_write(&next->__previous_link_State, __mm_physpage_link_State_Consistent);
	atomic_write(&previous->__next_link_State, __mm_physpage_link_State_Consistent);
	atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);

	function_postcondition ( reference_counter_read(&page->refcounter) == 1 );
	function_postcondition ( (page->previous != page && atomic_pointer_read(&page->previous->next) != page) || page->previous == page );
	function_postcondition ( (page->next != page && atomic_pointer_read(&page->next->previous) != page) || page->next == page );
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __return_physpage_back_to_freelist
 * Description   : Return a page back to the physical memory zone @physmemzone and try to coalesce
 *                 it recursively with buddies in case they are available and are also free.
 ******************************************************************************************************/

static mm_physpage_t *
__return_physpage_back_to_freelist (mm_physpage_t *const page)
{
	debug_printf_function_trace("page=%p", page);

	physical_memory_zone_t *const physmemzone = mm_physpage_physmemzone(page);

	function_precondition ( physmemzone != NULL );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( mm_physpage_is_free(page) );
	function_precondition ( mm_physpage_is_blkhead(page) );
	function_precondition ( mm_physpage_block_level(page) < physmemzone->nr_pgfl_block_levels );
	function_precondition ( !mm_physpage_is_isolated(page) );

	function_precondition (			(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_precondition (			(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	mm_physpage_t* merged_page = page;

	assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

	unsigned int blk_lvl = mm_physpage_block_level(page);

	/*
	 * Scan the blocks freelists trying to recursively merge the page @merged_page with buddies on
	 * its current level and with buddies on higher levels.
	 */
	while ( blk_lvl < physmemzone->nr_pgfl_block_levels - 1 ) {

		assert (			(merged_page->freelist.previous != &merged_page->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&merged_page->freelist.previous->next) != &merged_page->freelist)
					|| merged_page->freelist.previous == &merged_page->freelist );
		assert (			(merged_page->freelist.next != &merged_page->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&merged_page->freelist.next->previous) != &merged_page->freelist)
					|| merged_page->freelist.next == &merged_page->freelist );

		const mm_ppn_t pg_ppn	 = mm_physpage_ppn(merged_page);
		const mm_ppn_t buddy_ppn = mm_physpage_buddy_ppn_at_level(merged_page, blk_lvl);

		const unsigned long pgidx = mm_physpage_index(merged_page);
		const unsigned long buddyidx = ( buddy_ppn > pg_ppn ) ?	pgidx + (buddy_ppn - pg_ppn) : pgidx - (pg_ppn - buddy_ppn);

		assert ( mm_physpage_index_is_valid(buddyidx, physmemzone) );

		mm_physpage_t* buddy = &physmemzone->page_descriptors[buddyidx];
		assert ( mm_physpage_is_valid(buddy) );

		assert ( mm_physpage_buddy_ppn_at_level(merged_page, blk_lvl) == mm_physpage_ppn(buddy) );
		assert ( mm_physpage_buddy_at_level(merged_page, blk_lvl) == buddy );

		/* ______________________________________________________________________________________________________ */

		/* attempt to lock @buddy from foreign threads changes. */
		if ( !reference_counter_compare_exchange(mm_physpage_refcounter(buddy), 0, 1) )
			break;

		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
		assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

		/* Check whether @buddy is available to be merged into @page to form a new pageblock of a higher level. */
		if ( !test_pages_can_be_buddies(merged_page, buddy) ) {
			reference_counter_reset(mm_physpage_refcounter(buddy));
			break;
		}

		/* ______________________________________________________________________________________________________ */

		assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );
		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
		assert ( mm_physpage_is_valid(buddy) );
		assert ( mm_physpage_is_free(page) );
		assert ( !mm_physpage_is_formatted(buddy) );

		/* ______________________________________________________________________________________________________ */

		if ( buddy->freelist.previous != &buddy->freelist ) {

			assert ( buddy->freelist.next != &buddy->freelist );

			/* Remove the buddy page from the freelist: The buddy seizes to be a page available for
			 * allocation and becomes a part of a larger pageblock so it's going to be reentered as a merged
			 * pageblock on a freelist of a higher block level.
			 */
			__remove_physpage_from_its_pagelist(&buddy->freelist);
		}

		/* ______________________________________________________________________________________________________ */

		assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );
		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );

		assert ( mm_physpage_is_valid(buddy) );
		assert ( mm_physpage_is_free(buddy) );
		assert ( mm_physpage_is_blkhead(buddy) );
		assert ( !mm_physpage_is_formatted(buddy) );

		assert (			(buddy->freelist.previous != &buddy->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
					|| buddy->freelist.previous == &buddy->freelist );
		assert (			(buddy->freelist.next != &buddy->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
					|| buddy->freelist.next == &buddy->freelist );

		/* ______________________________________________________________________________________________________ */

		/* Merge the page with its buddy to form a new higher level pageblock */
		merged_page = coalesce_physpage_buddies_into_physpageblock(merged_page, &buddy);

		/* ______________________________________________________________________________________________________ */

		assert ( mm_physpage_is_valid(merged_page) );
		assert ( mm_physpage_is_valid(buddy) );
		assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );
		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
		assert ( mm_physpage_ppn(merged_page) == (mm_physpage_ppn(merged_page) & mm_physpage_ppn(buddy)) );

		assert (			(merged_page->freelist.previous != &merged_page->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&merged_page->freelist.previous->next) != &merged_page->freelist)
					|| merged_page->freelist.previous == &merged_page->freelist );
		assert (			(merged_page->freelist.next != &merged_page->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&merged_page->freelist.next->previous) != &merged_page->freelist)
					|| merged_page->freelist.next == &merged_page->freelist );

		assert (			(buddy->freelist.previous != &buddy->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
					|| buddy->freelist.previous == &buddy->freelist );
		assert (			(buddy->freelist.next != &buddy->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
					|| buddy->freelist.next == &buddy->freelist );

		assert ( mm_physpage_is_valid(merged_page) );
		assert ( mm_physpage_is_valid(buddy) );

		assert ( mm_physpage_is_free(merged_page) );
		assert ( mm_physpage_is_free(buddy) );

		assert ( mm_physpage_is_blkhead(merged_page) );

		assert ( !mm_physpage_is_formatted(buddy) );
		assert ( !mm_physpage_is_formatted(merged_page) );

		assert ( buddy != merged_page );

		assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );
		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );

		blk_lvl++;

	} /* while ( blk_lvl < physmemzone->nr_pgfl_block_levels ) */

	assert ( blk_lvl < physmemzone->nr_pgfl_block_levels );
	assert ( mm_physpage_is_free(merged_page) );

	assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

	assert (			(page->freelist.previous != &page->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
				|| page->freelist.previous == &page->freelist );
	assert (			(page->freelist.next != &page->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
				|| page->freelist.next == &page->freelist );

	assert (			(merged_page->freelist.previous != &merged_page->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&merged_page->freelist.previous->next) != &merged_page->freelist)
				|| merged_page->freelist.previous == &merged_page->freelist );
	assert (			(merged_page->freelist.next != &merged_page->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&merged_page->freelist.next->previous) != &merged_page->freelist)
				|| merged_page->freelist.next == &merged_page->freelist );

	const cpuidx_t cpuidx = mm_physpage_cpulocal_index(merged_page);

	mm_physmemzone_freelist_t *const freelist = (mm_physpage_is_cpulocal(merged_page))
			? __mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)
			: physmemzone->pgfl_global_pageblocks;

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

	/* ____________________________________________________________________________
	 * Add the merged page @merged_page to the freelist. */

	const unsigned int mpgblklvl = mm_physpage_block_level(merged_page);
	const unsigned int mpgalignlvl = mm_physpage_alignment_level(merged_page);

	assert ( mpgblklvl < physmemzone->nr_pgfl_block_levels );
	assert ( mpgalignlvl < physmemzone->nr_pgfl_alignment_levels );

	assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );
	assert ( mm_physpage_is_valid(merged_page) );
	assert ( mm_physpage_alignment_level(merged_page) == mpgalignlvl );
	assert ( mm_physpage_block_level(merged_page) == mpgblklvl );

	/* ______________________________________________________________________________________________________ */

	mm_physmemzone_pagelist_t *const selected_freelist = &freelist->blk_pagelists[mpgblklvl].align_pagelists[mpgalignlvl];

	/* Return the page @merged_page to the appropriate freelist @selected_freelist.
	 * Although on the freelist it will only be available for allocation by other
	 * threads when its refcounter is reset to zero below.
	 */
	if ( __push_physpage_to_pagelist(&merged_page->freelist, selected_freelist) == NULL )
		return NULL;

	/* ______________________________________________________________________________________________________ */

	assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

	assert ( merged_page->freelist.previous != &merged_page->freelist );
	assert ( merged_page->freelist.next != &merged_page->freelist );

	assert ( mm_physpage_is_valid(merged_page) );
	assert ( mm_physpage_is_blkhead(merged_page) );
	assert ( !mm_physpage_is_formatted(merged_page) );

	assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

#if !defined CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1
	assert ( (page != merged_page || reference_counter_read(mm_physpage_refcounter(page)) == 0) || page == merged_page );
#endif /* !CONFIG_SYSTEM_MULTIPROCESSOR || CONFIG_SYSTEM_NR_CPUS == 1 */
	assert ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

	assert ( mpgblklvl < BITS_IN_LONG && mpgblklvl < physmemzone->nr_pgfl_block_levels );
	assert ( mpgalignlvl < BITS_IN_LONG && mpgalignlvl < physmemzone->nr_pgfl_alignment_levels );

	const unsigned long align_freebitmap = 1ul << mpgalignlvl;
	atomic_or(&freelist->blk_pagelists[mpgblklvl].free_bitmap, &align_freebitmap);

	const unsigned long blk_freebitmap = 1ul << mpgblklvl;
	atomic_or(&freelist->free_bitmap, &blk_freebitmap);

	function_postcondition ( mm_physpage_is_valid(merged_page) );
	function_postcondition ( mm_physpage_is_blkhead(merged_page) );
	function_postcondition ( !mm_physpage_is_formatted(merged_page) );

	function_postcondition ( merged_page->freelist.previous != &merged_page->freelist );
	function_postcondition ( merged_page->freelist.next != &merged_page->freelist );

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );

	return merged_page;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : process_allocated_physpageblock
 * Description   : Recursively split a @pageblock and add its buddies to the block freelist @freelist
 *                 at the respective level until the pageblock comprise exactly @nr_required_pages pages.
 * ------------------------------------------------------------------------------------------------ ░░░▒▒▓█
 * Return        : The processed @pageblock.
 **********************************************************************************************************/

static mm_physpage_t *
process_allocated_physpageblock (mm_physpage_t *const pageblock, const unsigned long nr_required_pages, mm_physmemzone_freelist_t *const freelist)
{
	debug_printf_function_trace("pageblock=%p,nr_required_pages=%lu,freelist=%p", pageblock, nr_required_pages, freelist);

	function_precondition ( freelist != NULL );

	function_precondition ( reference_counter_read(mm_physpage_refcounter(pageblock)) == 1 );
	function_precondition ( mm_physpageblock_is_valid(pageblock) );
	function_precondition ( mm_physpageblock_is_free(pageblock) );
	function_precondition ( !mm_physpageblock_is_formatted(pageblock) );

	function_precondition (			(pageblock->freelist.previous != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.previous->next) != &pageblock->freelist)
									|| pageblock->freelist.previous == &pageblock->freelist );
	function_precondition (			(pageblock->freelist.next != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.next->previous) != &pageblock->freelist)
									|| pageblock->freelist.next == &pageblock->freelist );

	const unsigned int start_level = mm_physpage_block_level(pageblock);
	assert ( start_level < BITS_IN_LONG );
	const unsigned long nr_start_pages = (1ul << start_level);

	if ( start_level == 0 )
		return pageblock;

	debug_printf_trace("pageblock=%p, start_level=%u, nr_start_pages=%'lu -> nr_required_pages=%'lu.",
							 pageblock, start_level, nr_start_pages, nr_required_pages);

	if ( unlikely ( nr_start_pages == nr_required_pages ) )
		return pageblock;	/* no further processing is needed */

	assert ( nr_start_pages >= nr_required_pages );

	mm_physpage_t* page_cursor = pageblock;
	unsigned int curr_blk_lvl = start_level;
	unsigned long total_pages = nr_start_pages;

	/* Partition the pageblock recursively into smaller pageblocks up to (single) pages.
	 */
	while ( (total_pages >> 1) >= nr_required_pages && curr_blk_lvl > 0 ) {

		assert ( mm_physpage_is_valid(page_cursor) );
		assert ( reference_counter_read(mm_physpage_refcounter(page_cursor)) == 1 );

		mm_physpage_t* buddy = NULL;

		assert (			(pageblock->freelist.previous != &pageblock->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.previous->next) != &pageblock->freelist)
					|| pageblock->freelist.previous == &pageblock->freelist );
		assert (			(pageblock->freelist.next != &pageblock->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.next->previous) != &pageblock->freelist)
					|| pageblock->freelist.next == &pageblock->freelist );

		ON_DEBUG ( const unsigned int save_curr_blk_lvl = mm_physpage_block_level(page_cursor) );

		/* ______________________________________________________________________________________________________ */

		/* Attempt at splitting the pageblock into two smaller pageblocks in order to satify the
		 * request in the most economical way possible. */
		page_cursor = split_physpageblock_into_buddies(page_cursor, &buddy, &curr_blk_lvl);
		assert ( page_cursor != NULL );

		/* ______________________________________________________________________________________________________ */

		assert ( curr_blk_lvl == mm_physpage_block_level(page_cursor) );
		assert ( mm_physpage_block_level(page_cursor) == save_curr_blk_lvl - 1 );

		assert ( buddy != pageblock );
		assert ( buddy != page_cursor );
		assert ( buddy->physmemzone != NULL );
		assert ( buddy->physmemzone == page_cursor->physmemzone );

		assert ( reference_counter_read(mm_physpage_refcounter(page_cursor)) == 1 );
		assert ( mm_physpage_is_valid(page_cursor) );
		assert ( mm_physpage_is_blkhead(page_cursor) );

		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
		assert ( mm_physpage_is_valid(buddy) );
		assert ( mm_physpage_is_blkhead(buddy) );

		assert (			(buddy->freelist.previous != &buddy->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
					|| buddy->freelist.previous == &buddy->freelist );
		assert (			(buddy->freelist.next != &buddy->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
					|| buddy->freelist.next == &buddy->freelist );

		assert (			(page_cursor->freelist.previous != &page_cursor->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page_cursor->freelist.previous->next) != &page_cursor->freelist)
					|| page_cursor->freelist.previous == &page_cursor->freelist );
		assert (			(page_cursor->freelist.next != &page_cursor->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page_cursor->freelist.next->previous) != &page_cursor->freelist)
					|| page_cursor->freelist.next == &page_cursor->freelist );

		assert ( mm_physpage_is_free(buddy) );
		assert ( !mm_physpage_is_formatted(buddy) );
		assert ( mm_physpage_block_level(buddy) == curr_blk_lvl );

		/* ______________________________________________________________________________________________________ */

		const unsigned int blk_lvl = mm_physpage_block_level(buddy);
		const unsigned int align_lvl = mm_physpage_alignment_level(buddy);

		const cpuidx_t cpuidx = mm_physpage_cpulocal_index(buddy);

		mm_physmemzone_blks_freelist_t *const blks_freelist =
			mm_physpage_is_cpulocal(buddy)
				? &__mm_percpu(buddy->physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl]
				: &buddy->physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl];

		/* ______________________________________________________________________________________________________ */

		assert ( buddy != pageblock );
		assert ( buddy != page_cursor );
		assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
		assert ( mm_physpage_is_valid(buddy) );
		assert ( mm_physpage_is_free(buddy) );
		assert ( mm_physpage_is_blkhead(buddy) );
		assert ( mm_physpage_block_level(buddy) == blk_lvl );
		assert ( !mm_physpage_is_formatted(buddy) );

		/* ______________________________________________________________________________________________________ */

		if ( __push_physpage_to_pagelist(&buddy->freelist, &blks_freelist->align_pagelists[align_lvl]) )
			/* (Once the reference counter of @page is returned back to zero it might be snatched
			 * immediately by a different thread.) */
			reference_counter_reset(mm_physpage_refcounter(buddy));

		/* ______________________________________________________________________________________________________ */

		assert ( buddy != pageblock );
		assert ( buddy != page_cursor );

		assert ( reference_counter_read(mm_physpage_refcounter(page_cursor)) == 1 );
		assert ( mm_physpage_is_valid(page_cursor) );
		assert ( mm_physpage_is_free(page_cursor) );
		assert ( mm_physpage_is_blkhead(page_cursor) );

		assert (			(page_cursor->freelist.previous != &page_cursor->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page_cursor->freelist.previous->next) != &page_cursor->freelist)
					|| page_cursor->freelist.previous == &page_cursor->freelist );
		assert (			(page_cursor->freelist.next != &page_cursor->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page_cursor->freelist.next->previous) != &page_cursor->freelist)
					|| page_cursor->freelist.next == &page_cursor->freelist );

		assert (			(pageblock->freelist.previous != &pageblock->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.previous->next) != &pageblock->freelist)
					|| pageblock->freelist.previous == &pageblock->freelist );
		assert (			(pageblock->freelist.next != &pageblock->freelist
						&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.next->previous) != &pageblock->freelist)
					|| pageblock->freelist.next == &pageblock->freelist );

		/* ______________________________________________________________________________________________________ */

		/* See the last comment in function ‘__return_physpage_back_to_freelist’
		 * concerning the order of the freebitmap update. */

		assert ( blk_lvl < BITS_IN_LONG && blk_lvl < page_cursor->physmemzone->nr_pgfl_block_levels );
		assert ( align_lvl < BITS_IN_LONG && align_lvl < page_cursor->physmemzone->nr_pgfl_alignment_levels );

		const unsigned long align_freebitmap = 1ul << align_lvl;
		atomic_or(&freelist->blk_pagelists[blk_lvl].free_bitmap, &align_freebitmap);

		const unsigned long blk_freebitmap = 1ul << blk_lvl;
		atomic_or(&freelist->free_bitmap, &blk_freebitmap);

		assert ( curr_blk_lvl < BITS_IN_LONG );

		if ( total_pages < (1ul << curr_blk_lvl) )
			break;

		total_pages -= 1ul << curr_blk_lvl;

	} /* while */

	debug_printf_trace("page=(%p,ppn=%lu,physaddr=%pa,virtaddr=%p,blk_level=%u,align_level=%u)",
		page_cursor, mm_physpage_ppn(page_cursor), mm_physpage_physical_address(page_cursor), mm_physpage_virtual_address(page_cursor),
		mm_physpage_block_level(page_cursor), mm_physpage_alignment_level(page_cursor));

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(pageblock)) == 1 );
	function_postcondition ( mm_physpage_block_level(pageblock) < BITS_IN_LONG );
	function_postcondition ( (1ul << mm_physpage_block_level(pageblock)) >= nr_required_pages );
	function_postcondition (		(pageblock->freelist.previous != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.previous->next) != &pageblock->freelist)
									|| pageblock->freelist.previous == &pageblock->freelist );
	function_postcondition (		(pageblock->freelist.next != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.next->previous) != &pageblock->freelist)
									|| pageblock->freelist.next == &pageblock->freelist );

	return pageblock;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : split_physpageblock_into_buddies
 * Description   : Split one pageblock into two buddy pages.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @pageblock - The page descriptor of the pageblock to be split.
 * Return        : The page @pageblock after partitioning and its buddy page @out_buddyp.
 ******************************************************************************************************/

static inline mm_physpage_t *
split_physpageblock_into_buddies (mm_physpage_t *const pageblock, mm_physpage_t **const out_buddyp, unsigned int* new_levelp)
{
	debug_printf_function_trace("pageblock=%p,out_buddyp=%p,new_levelp=%p", pageblock, out_buddyp, new_levelp);

	function_precondition ( mm_physpage_is_valid(pageblock) );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(pageblock)) == 1 );
	function_precondition ( mm_physpage_is_blkhead(pageblock) );
	function_precondition ( mm_physpage_block_level(pageblock) > 0 );
	function_precondition ( mm_physpage_block_level(pageblock) < BITS_IN_LONG );
	function_precondition ( out_buddyp != NULL );
	function_precondition ( new_levelp != NULL );
	function_precondition ( debug_validate_physpageblock_free(pageblock, mm_physpage_physmemzone(pageblock)) );

	function_precondition (		(pageblock->freelist.previous != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.previous->next) != &pageblock->freelist)
									|| pageblock->freelist.previous == &pageblock->freelist );
	function_precondition (		(pageblock->freelist.next != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.next->previous) != &pageblock->freelist)
									|| pageblock->freelist.next == &pageblock->freelist );

	debug_printf_trace("Splitting the physical pageblock (page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,align_lvl=%u,is_free=%d,virtaddr=%p,refcount=%lu)... ",
		pageblock, mm_physpageblock_physical_address(pageblock), mm_physpageblock_ppn(pageblock),
		mm_physpageblock_blklevel(pageblock), mm_physpageblock_alignment_level(pageblock),
		mm_physpageblock_is_free(pageblock), mm_physpageblock_virtual_address(pageblock),
		reference_counter_read(mm_physpage_refcounter(pageblock)));

	*out_buddyp = NULL;

	const unsigned int blk_lvl = mm_physpageblock_blklevel(pageblock);
	assert ( blk_lvl > 0 );

	const unsigned int new_blk_lvl = blk_lvl - 1;	/* blk_lvl > 0 */

	ON_FUNCTION_TRACE (const unsigned int align_lvl = mm_physpageblock_alignment_level(pageblock));

	assert ( blk_lvl < BITS_IN_LONG );
	/* The assumption here is that, considering that @pageblock's size is going to be smaller (split in half) than
	 * its original size, then its buddy page is surely a valid memory (it is pointing to a valid memory
	 * with mm_physpage_t layout). */
	mm_physpage_t *const buddy	= pageblock + (1ul << new_blk_lvl);

	assert ( mm_physpage_is_valid(buddy) );

	debug_printf_trace("The physical buddy is (page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,align_lvl=%u,is_free=%d,virtaddr=%p,refcount=%lu).",
		buddy, mm_physpage_physical_address(buddy), mm_physpage_ppn(buddy), mm_physpage_block_level(buddy), mm_physpage_alignment_level(buddy),
		mm_physpage_is_free(buddy), mm_physpage_virtual_address(buddy), reference_counter_read(mm_physpage_refcounter(buddy)));

	function_precondition ( reference_counter_read(mm_physpage_refcounter(buddy)) <= 1 );
	function_precondition ( mm_physpage_is_free(buddy) );

	reference_counter_init(mm_physpage_refcounter(buddy));

	assert (		(buddy->freelist.previous != &buddy->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
				|| buddy->freelist.previous == &buddy->freelist );
	assert (			(buddy->freelist.next != &buddy->freelist
					&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
				|| buddy->freelist.next == &buddy->freelist );

	assert ( new_blk_lvl < mm_physpage_block_level(pageblock) );

	mm_physpage_block_level(pageblock) =
		mm_physpage_block_level(buddy) = new_blk_lvl;

	mm_physpageblock_block_index(pageblock) =
		mm_physpageblock_block_index(buddy) = 0;

	*out_buddyp = buddy;
	*new_levelp = new_blk_lvl;

	debug_printf_trace("The physical pageblock (page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,align_lvl=%u,virtaddr=%p,refcount=%lu) was split into "
		"physical page (page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,align_lvl=%u,virtaddr=%p,refcount=%lu) and buddy "
		"(page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,align_lvl=%u,virtaddr=%p,refcount=%lu).",
		pageblock, mm_physpageblock_physical_address(pageblock), mm_physpageblock_ppn(pageblock), blk_lvl, align_lvl,
		mm_physpageblock_virtual_address(pageblock), reference_counter_read(mm_physpage_refcounter(pageblock)),
		pageblock, mm_physpage_physical_address(pageblock), mm_physpage_ppn(pageblock),
		mm_physpage_block_level(pageblock), mm_physpage_alignment_level(pageblock), mm_physpage_virtual_address(pageblock),
		reference_counter_read(mm_physpage_refcounter(pageblock)),
		buddy, mm_physpage_physical_address(buddy), mm_physpage_ppn(buddy), mm_physpage_block_level(buddy), mm_physpage_alignment_level(buddy),
		mm_physpage_virtual_address(buddy), reference_counter_read(mm_physpage_refcounter(buddy)));

	function_postcondition ( mm_physpage_is_valid(pageblock) );
	function_postcondition ( mm_physpage_is_valid(buddy) );

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(pageblock)) == 1 );
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );

	function_postcondition ( mm_physpage_is_free(pageblock) );
	function_postcondition ( mm_physpage_is_free(buddy) );

	function_postcondition ( mm_physpage_is_blkhead(pageblock) );
	function_postcondition ( mm_physpage_is_blkhead(buddy) );

	function_postcondition ( mm_physpage_block_level(buddy) == mm_physpage_block_level(pageblock) );

	function_postcondition ( mm_physpage_block_level(pageblock) == blk_lvl - 1 );
	function_postcondition ( mm_physpage_block_level(buddy) == blk_lvl - 1 );

	function_postcondition ( mm_physpage_block_level(pageblock) < BITS_IN_LONG );
	function_postcondition ( mm_physpage_block_level(buddy) < BITS_IN_LONG );

	function_postcondition ( !__check_for_addition_overflow(mm_physpage_block_level(pageblock), 1ul << mm_physpage_block_level(pageblock)) );
	function_postcondition ( !__check_for_addition_overflow(mm_physpage_block_level(buddy), 1ul << mm_physpage_block_level(buddy)) );

	function_postcondition ( mm_physpage_ppn(pageblock) + (1ul << mm_physpage_block_level(pageblock)) == mm_physpage_ppn(buddy) );
	function_postcondition ( mm_physpage_ppn(buddy) - (1ul << mm_physpage_block_level(pageblock)) == mm_physpage_ppn(pageblock) );

	function_postcondition (		(pageblock->freelist.previous != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.previous->next) != &pageblock->freelist)
									|| pageblock->freelist.previous == &pageblock->freelist );
	function_postcondition (		(pageblock->freelist.next != &pageblock->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&pageblock->freelist.next->previous) != &pageblock->freelist)
									|| pageblock->freelist.next == &pageblock->freelist );

	function_precondition (		(buddy->freelist.previous != &buddy->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
									|| buddy->freelist.previous == &buddy->freelist );
	function_precondition (		(buddy->freelist.next != &buddy->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
									|| buddy->freelist.next == &buddy->freelist );

	return pageblock;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : coalesce_physpage_buddies_into_physpageblock
 * Description   : Merge two buddy pages into one pageblock. In other words perform the reverse of
 *                 the function ‘split_physpageblock_into_buddies’ which split a page into buddies.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page  - The page descriptor of the first page to be merged.
 *                 @buddy - The page descriptor of the second page to be merged.
 * Return        : The page descriptor of the merged pageblock of @page and @buddy.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : This function assumes that the two pages - @page and @buddy - are buddies, so call
 *                 test_pages_can_be_buddies() to ensure they indeed are before calling this function.
 ******************************************************************************************************/

static inline mm_physpage_t *
coalesce_physpage_buddies_into_physpageblock (mm_physpage_t *const page, mm_physpage_t ** inout_buddy INOUT)
{
	debug_printf_function_trace("page=%p,inout_buddy=%p", page, inout_buddy);

	function_precondition ( inout_buddy != NULL );

	mm_physpage_t *const buddy = *inout_buddy;

	function_precondition ( page != buddy );	/* no sense in trying that */

	function_precondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );

	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( mm_physpage_is_valid(buddy) );

	function_precondition ( mm_physpage_is_free(page) );
	function_precondition ( mm_physpage_is_free(buddy) );

	function_precondition ( !mm_physpage_is_formatted(page) );
	function_precondition ( !mm_physpage_is_formatted(buddy) );

	function_precondition ( mm_physpage_block_level(page) < mm_physpage_physmemzone(page)->nr_pgfl_block_levels );
	function_precondition ( mm_physpage_block_level(buddy) == mm_physpage_block_level(page) );

	function_precondition ( debug_validate_physpageblock_free(page, mm_physpage_physmemzone(page)) );
	function_precondition ( debug_validate_physpageblock_free(buddy, mm_physpage_physmemzone(buddy)) );

	function_precondition ( !mm_physpage_is_isolated(page) );

	function_precondition (			(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_precondition (			(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	function_precondition (			(buddy->freelist.previous != &buddy->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
									|| buddy->freelist.previous == &buddy->freelist );
	function_precondition (			(buddy->freelist.next != &buddy->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
									|| buddy->freelist.next == &buddy->freelist );

	debug_printf_trace("Coalescing the physical page%s (page=%p,physaddr=%pa,ppn=%lu,blklevel=%u,virtaddr=%p,refcount=%lu) "
		"with buddy (page=%p,physaddr=%pa,ppn=%lu,blklevel=%u,virtaddr=%p,refcount=%lu)... ",
		mm_physpage_block_level(page) > 0 ? "block" : "",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_virtual_address(page),
		reference_counter_read(mm_physpage_refcounter(buddy)),
		buddy, mm_physpage_physical_address(buddy), mm_physpage_ppn(buddy), mm_physpage_block_level(buddy), mm_physpage_virtual_address(buddy),
		reference_counter_read(mm_physpage_refcounter(buddy)));

	const mm_ppn_t pg_ppn	  = mm_physpage_ppn(page);
	const mm_ppn_t buddy_ppn  = mm_physpage_ppn(buddy);
	const mm_ppn_t merged_ppn = mm_physpage_merged_ppn(pg_ppn, buddy_ppn);

	assert ( merged_ppn == pg_ppn || merged_ppn == buddy_ppn );

	mm_physpage_t *const merged_page =
		( merged_ppn > pg_ppn ) ? page + (merged_ppn - pg_ppn) : page - (pg_ppn - merged_ppn);

	assert ( mm_physpage_is_valid(merged_page) );
	assert ( mm_physpage_ppn(merged_page) == merged_ppn );

	const unsigned int block_level = mm_physpage_block_level(page);

	ON_FUNCTION_TRACE(const int old_page_lvl = mm_physpage_block_level(page));
	ON_FUNCTION_TRACE(const int old_buddy_lvl = mm_physpage_block_level(buddy));

	mm_physpage_block_level(merged_page) = block_level + 1;

	debug_printf_trace("Merged the two level %u physical pages (page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,refcount=%lu) and "
		"(page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u) into level %u physical pageblock (page=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,refcount=%lu) by CPU %u.",
		block_level, buddy, mm_physpage_physical_address(buddy), mm_physpage_ppn(buddy), old_buddy_lvl, reference_counter_read(mm_physpage_refcounter(buddy)),
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), old_page_lvl, mm_physpage_block_level(merged_page),
		merged_page, mm_physpage_physical_address(merged_page), mm_physpage_ppn(merged_page), mm_physpage_block_level(merged_page),
		reference_counter_read(mm_physpage_refcounter(merged_page)), __sys_current_cpu_index);

	if ( buddy == merged_page )
		*inout_buddy = page;

	function_postcondition ( mm_physpage_is_valid(merged_page) );
	function_postcondition ( mm_physpage_is_valid(buddy) );

	function_postcondition ( reference_counter_read(mm_physpage_refcounter(merged_page)) == 1 );
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_postcondition ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );

	function_postcondition ( mm_physpage_is_free(merged_page) );
	function_postcondition ( mm_physpage_is_blkhead(merged_page) );

	function_postcondition ( mm_physpage_block_level(merged_page) < mm_physpage_physmemzone(page)->nr_pgfl_block_levels );
	function_postcondition ( mm_physpage_block_level(page) < mm_physpage_physmemzone(page)->nr_pgfl_block_levels );
	function_postcondition ( mm_physpage_block_level(buddy) < mm_physpage_physmemzone(buddy)->nr_pgfl_block_levels );
	function_postcondition ( page == merged_page || mm_physpage_block_level(page) == block_level );
	function_postcondition ( buddy == merged_page || mm_physpage_block_level(buddy) == block_level );
	function_postcondition ( mm_physpage_block_level(merged_page) == block_level + 1 );

	function_postcondition ( debug_validate_physpageblock_free(page, mm_physpage_physmemzone(page)) );
	function_postcondition ( debug_validate_physpageblock_free(buddy, mm_physpage_physmemzone(buddy)) );

	function_postcondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	function_postcondition (		(buddy->freelist.previous != &buddy->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.previous->next) != &buddy->freelist)
									|| buddy->freelist.previous == &buddy->freelist );
	function_postcondition (		(buddy->freelist.next != &buddy->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&buddy->freelist.next->previous) != &buddy->freelist)
									|| buddy->freelist.next == &buddy->freelist );

	function_postcondition ( *inout_buddy != merged_page );
	function_postcondition ( page == merged_page || buddy == merged_page );

	return merged_page;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : test_pages_can_be_buddies
 * Description   : Test whether two pages @page and @buddy are buddies (can be merged into one page
 *                 block of higher block level than themselves).
 *                 Buddies fulfill the followings constraints:
 *                   1. Both are in the buddy freelist (e.g. not in the color bucket freelist).
 *                   2. They belong to the same physical memory zone.
 *                   3. They are on the same level (both have 1 << level no. of pages).
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page  - The page descriptor of the first page to check.
 *                 @buddy - The page descriptor of the second page to check.
 * Return        : true - The pages are buddies, false otherwise.
 ******************************************************************************************************/

static inline bool
test_pages_can_be_buddies (const mm_physpage_t *const page, const mm_physpage_t *const buddy)
{
	debug_printf_function_trace("page=%p,buddy=%p", page, buddy);

	function_precondition ( page != buddy );	/* no sense in trying that */
	function_precondition ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( mm_physpage_is_free(page) );
	function_precondition ( mm_physpage_is_blkhead(page) );
	function_precondition ( !mm_physpage_is_formatted(page) );
	function_precondition ( !mm_physpage_is_isolated(page) );
	function_precondition ( mm_physpage_is_valid(buddy) );
	function_precondition ( mm_physpage_is_free(buddy) );

	function_precondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_precondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	debug_printf_trace("Testing whether or not physical page%s (page=%p,physaddr=%pa,ppn=%lu,blklvl=%u,"
		"is_free=%d,virtaddr=%p) can be buddied with physical page%s (page=%p,physaddr=%pa,ppn=%lu,blklvl=%u,is_free=%d,virtaddr=%p)... ",
		mm_physpage_block_level(page) > 0 ? "block" : "",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_is_free(page),
		mm_physpage_virtual_address(page), mm_physpage_block_level(buddy) > 0 ? "block" : "",
		buddy, mm_physpage_physical_address(buddy), mm_physpage_ppn(buddy), mm_physpage_block_level(buddy), mm_physpage_is_free(buddy),
		mm_physpage_virtual_address(buddy));

	const physical_memory_zone_t *const page_physmemzone = mm_physpage_physmemzone(page); assert ( page_physmemzone != NULL );
	const physical_memory_zone_t *const buddy_physmemzone = mm_physpage_physmemzone(buddy); assert ( buddy_physmemzone != NULL );

	if ( unlikely ( page_physmemzone != buddy_physmemzone ) ) {
		debug_printf_trace("Physical pages %p and %p CANNOT be merged (different physical memory zones!).", page, buddy);
		return false;
	}

	const physical_memory_zone_t *const physmemzone = page_physmemzone;

	function_precondition ( mm_physpage_block_level(page) < physmemzone->nr_pgfl_block_levels );
	function_precondition ( mm_physpage_block_level(buddy) < physmemzone->nr_pgfl_block_levels );

	if ( mm_physpage_block_level(page) != mm_physpage_block_level(buddy) ) {
		debug_printf_trace("Physical pages %p and %p CANNOT be merged (pages are on different block levels).", page, buddy);
		return false;
	}

	if ( !mm_physpage_is_blkhead(buddy) ) {
		debug_printf_trace("Physical pages %p and %p CANNOT be merged (buddy page is not the head of a pageblock).", page, buddy);
		return false;
	}

	if ( mm_physpage_buddy_ppn(page) != mm_physpage_ppn(buddy) ) {
		debug_printf_trace("Physical pages %p and %p CANNOT be merged (the pages cannot be buddies of one another).", page, buddy);
		return false;
	}

	if ( mm_physpage_block_level(page) >= physmemzone->nr_pgfl_block_levels - 1 ) {
		debug_printf_trace("Physical pages %p and %p CANNOT be merged (blocks are already of the largest possible length).", page, buddy);
		return false;
	}

	assert ( mm_physpage_buddy_ppn_at_level(page, mm_physpage_block_level(page)) == mm_physpage_ppn(buddy) );

	debug_printf_trace("Physical page%s (page=%p,physaddr=%pa,ppn=%lu,blklvl=%u,is_free=%d,virtaddr=%p) can be merged with page%s (page=%p,physaddr=%pa,ppn=%lu,blklvl=%u,is_free=%d,virtaddr=%p). ",
		mm_physpage_block_level(page) > 0 ? "block" : "",
		page, mm_physpage_physical_address(page), mm_physpage_ppn(page), mm_physpage_block_level(page), mm_physpage_is_free(page),
		mm_physpage_virtual_address(page), mm_physpage_block_level(buddy) > 0 ? "block" : "",
		buddy, mm_physpage_physical_address(buddy), mm_physpage_ppn(buddy), mm_physpage_block_level(buddy), mm_physpage_is_free(buddy),
		mm_physpage_virtual_address(buddy));

	function_postcondition ( debug_validate_physpageblock_free(page, mm_physpage_physmemzone(page)) );

	function_postcondition (		(page->freelist.previous != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.previous->next) != &page->freelist)
									|| page->freelist.previous == &page->freelist );
	function_postcondition (		(page->freelist.next != &page->freelist
										&& (mm_physpage_pagelist_t*) atomic_pointer_read(&page->freelist.next->previous) != &page->freelist)
									|| page->freelist.next == &page->freelist );

	return true;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __mm_page_commit_foreign_pending_operation
 * Description   : Test whether there's a pending operation on a page link @pagelist by a different
 *                 thread (foreign) than the current executing thread and apply its operation as
 *                 described by its pending operation descriptor.
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @pagelist      - The page link of which pending operation is to be committed.
 *                 @local_op_desc - The pending operation descriptor of the current thread's used to
 *                                  differeniate between its pending op and the foreign thread's op so
 *                                  that the current thread avoids committed its own pending op.
 * Return        : Pointer to the updated pending operation descriptor on success, otherwise NULL.
 ************************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t *
__mm_page_commit_foreign_pending_operation (mm_physpage_pagelist_t *const pagelist, mm_physpage_pending_op_descriptor_t *const local_op_desc)
{
	debug_printf_function_trace("pagelist=%p,local_op_desc=%p", pagelist, local_op_desc);

	function_precondition ( pagelist != NULL );
	function_precondition ( local_op_desc != NULL );
	function_precondition ( local_op_desc->pagelist != NULL );

	/* Get access to the @pagelist's current pending op descriptor and lock it until we're done with it. */
	mm_physpage_pending_op_descriptor_t *const foreign_op_desc = mm_physpage_reference_pending_operation(pagelist);

	if ( foreign_op_desc == NULL || foreign_op_desc == local_op_desc )
		return NULL;

	function_precondition ( ((long)pagelist->pending_op_descriptor & 1ul) == 1 );
	function_precondition ( foreign_op_desc == ((void *) ((long)pagelist->pending_op_descriptor & ~1ul)) );
	function_precondition ( foreign_op_desc->pagelist == pagelist );

	/* Attempt to start the pending operation. Succeed only if no other concurrent thread has started it yet. */
	if ( !mm_physpage_start_pending_operation(foreign_op_desc) ) {
		mm_physpage_dereference_pending_operation(pagelist);
		return NULL;
	}

	assert ( mm_physpage_pending_operation_is_in_progress(foreign_op_desc) );
	assert ( !mm_physpage_pending_operation_is_completed(foreign_op_desc) );

	mm_physpage_pending_op_descriptor_t* retval = NULL;

	debugv_printf_trace("Trying to commit the pending operation %p of (pagelist=%p)... ", foreign_op_desc, pagelist);

	assert ( ((long)foreign_op_desc & 1ul) == 0 );

	switch ( foreign_op_desc->type ) {
	case __mm_page_pending_op_Pushing:	retval = __mm_page_commit_foreign_pending_push_operation(foreign_op_desc, local_op_desc); break;
	case __mm_page_pending_op_Picking:	retval = __mm_page_commit_foreign_pending_pick_operation(foreign_op_desc, local_op_desc); break;
	case __mm_page_pending_op_Removing:	retval = __mm_page_commit_foreign_pending_remove_operation(foreign_op_desc, local_op_desc); break;
	default:
		mm_physpage_cancel_pending_operation(foreign_op_desc);
		mm_physpage_dereference_pending_operation(pagelist);
		assert_bug_descriptive(0,, "The pending page operation type (%d) is invalid! ", foreign_op_desc->type);
		return NULL;
	}

	if ( retval != NULL ) {
		mm_physpage_complete_pending_operation(foreign_op_desc);
		debugv_printf_trace("The pending operation %p of (pagelist=%p) was successfully committed.", foreign_op_desc, pagelist);
	} else {
		mm_physpage_cancel_pending_operation(foreign_op_desc);
		debugv_printf_trace("The pending operation %p of (pagelist=%p) was canceled.", foreign_op_desc, pagelist);
	}

	function_postcondition ( !mm_physpage_pending_operation_is_in_progress(foreign_op_desc) );
	function_postcondition ( 	 (retval != NULL && mm_physpage_pending_operation_is_completed(foreign_op_desc))
									 || (retval == NULL && !mm_physpage_pending_operation_is_completed(foreign_op_desc)) );

	mm_physpage_dereference_pending_operation(pagelist);

	return retval;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __mm_page_commit_foreign_pending_push_operation
 * Description   : Execute the page push operation described by pending operation descriptor @op_desc of a
 *                 foreign thread.
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @tail            - The page link of which pending push operation is to be committed.
 *                 @foreign_op_desc - The pending operation descriptor of the foreign (owning) thread to
 *                                    complete on its behalf.
 *                 @local_op_desc   - The pending operation descriptor of the local (helper) thread.
 * Return        : Pointer to the updated pending operation descriptor on success, otherwise NULL.
 ************************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t *
__mm_page_commit_foreign_pending_push_operation (mm_physpage_pending_op_descriptor_t *const foreign_op_desc,
																 mm_physpage_pending_op_descriptor_t *const local_op_desc)
{
	debug_printf_function_trace("foreign_op_desc=%p,local_op_desc=%p", foreign_op_desc, local_op_desc);

	function_precondition ( foreign_op_desc != NULL );
	function_precondition ( foreign_op_desc != local_op_desc );
	function_precondition ( foreign_op_desc->type == __mm_physpage_pending_op_Pushing );
	function_precondition ( foreign_op_desc->push_ctrl.page != NULL );
	function_precondition ( foreign_op_desc->push_ctrl.pagelist != NULL );
	function_precondition ( mm_physpage_pending_operation_is_in_progress(foreign_op_desc) );
	function_precondition ( !mm_physpage_pending_operation_is_completed(foreign_op_desc) );

	if ( local_op_desc->type != __mm_physpage_pending_op_Picking )
		return NULL;

	local_op_desc->pick_ctrl.out_page = NULL;
	foreign_op_desc->push_ctrl.page_was_snatched = false;

	/* local_op_desc->type   == __mm_physpage_pending_op_Picking
	 * foreign_op_desc->type == __mm_physpage_pending_op_Pushing */

	mm_physpage_pagelist_t *const pagelist = &foreign_op_desc->push_ctrl.pagelist->list;
	mm_physpage_pagelist_t *const page = foreign_op_desc->push_ctrl.page;

	function_precondition ( pagelist == &local_op_desc->pick_ctrl.pagelist->list );

	debugv_printf_trace("Trying to commit the pending push operation %p of (page=%p,pagelist=%p)...",
							  foreign_op_desc, page, pagelist);

	assert ( mm_physpage_is_valid(structof(page, freelist, mm_physpage_t)) );
	assert ( reference_counter_read(&page->refcounter) == 1 );

	if ( page->blk_level != pagelist->blk_level || page->align_level != pagelist->align_level )
		return NULL;

	/*
	 * Just pass the page -- that the foreign thread is trying to push back to the freelist -- to the local thread
	 * that wants to pick one. (No need for any locking because that page is not part of the freelist.)
	 */

	assert ( reference_counter_read(&page->refcounter) == 1 );
	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Updating );

	local_op_desc->pick_ctrl.out_page = page;
	foreign_op_desc->push_ctrl.page_was_snatched = true;

	assert ( reference_counter_read(&page->refcounter) == 1 );

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Updating );

	atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent);

	function_postcondition ( local_op_desc->pick_ctrl.out_page == foreign_op_desc->push_ctrl.page );
	function_postcondition ( reference_counter_read(&local_op_desc->pick_ctrl.out_page->refcounter) == 1 );
	function_postcondition ( mm_physpage_is_valid(structof(local_op_desc->pick_ctrl.out_page, freelist, mm_physpage_t)) );
	function_postcondition ( local_op_desc->pick_ctrl.out_page->blk_level == pagelist->blk_level );
	function_postcondition ( local_op_desc->pick_ctrl.out_page->align_level == pagelist->align_level );
	function_postcondition ( foreign_op_desc->push_ctrl.page_was_snatched );

	debugv_printf_trace("Committed the pending push operation %p for (page=%p,pagelist=%p).", foreign_op_desc, page, pagelist);

	return foreign_op_desc;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __mm_page_commit_foreign_pending_pick_operation
 * Description   : Execute the page pick operation described by pending operation descriptor @op_desc of a
 *                 foreign thread.
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @pagelist        - The page link of which pending pick operation is to be committed.
 *                 @foreign_op_desc - The pending operation descriptor of the foreign (owning) thread to
 *                                    complete on its behalf.
 *                 @local_op_desc   - The pending operation descriptor of the local (helper) thread.
 * Return        : Pointer to the updated pending operation descriptor on success, otherwise NULL.
 ************************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t *
__mm_page_commit_foreign_pending_pick_operation (mm_physpage_pending_op_descriptor_t *const foreign_op_desc,
																 mm_physpage_pending_op_descriptor_t *const local_op_desc)
{
	debug_printf_function_trace("foreign_op_desc=%p,local_op_desc=%p", foreign_op_desc, local_op_desc);

	function_precondition ( foreign_op_desc != NULL );
	function_precondition ( foreign_op_desc != local_op_desc );
	function_precondition ( foreign_op_desc->type == __mm_physpage_pending_op_Picking );
	function_precondition ( foreign_op_desc->pick_ctrl.pagelist != NULL );
	function_precondition ( mm_physpage_pending_operation_is_in_progress(foreign_op_desc) );
	function_precondition ( !mm_physpage_pending_operation_is_completed(foreign_op_desc) );

	if ( local_op_desc->type != __mm_physpage_pending_op_Pushing )
		return NULL;

	foreign_op_desc->pick_ctrl.out_page = NULL;
	local_op_desc->push_ctrl.page_was_snatched = false;

	/* local_op_desc->type   == __mm_physpage_pending_op_Pushing
	 * foreign_op_desc->type == __mm_physpage_pending_op_Picking */

	mm_physpage_pagelist_t *const page = local_op_desc->push_ctrl.page;
	mm_physpage_pagelist_t *const pagelist = &foreign_op_desc->pick_ctrl.pagelist->list;

	debugv_printf_trace("Trying to commit the pending pick operation %p of pagelist %p...", foreign_op_desc, pagelist);

	function_precondition ( pagelist->next != NULL );

	function_precondition ( reference_counter_read(&page->refcounter) == 1 );
	function_precondition ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );

	if ( page->blk_level != pagelist->blk_level || page->align_level != pagelist->align_level )
		return NULL;

	/*
	 * Just pass the page -- that the local thread is trying to push back to the freelist -- to the foreign thread
	 * that wants to pick one. (No need for any locking because that page is not part of the freelist.)
	 */

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	assert ( atomic_read(&page->__previous_link_State) == __mm_physpage_link_State_Updating );
	assert ( atomic_read(&page->__next_link_State) == __mm_physpage_link_State_Updating );

	assert ( page->blk_level == pagelist->blk_level );
	assert ( page->align_level == pagelist->align_level );

#ifdef DEBUG

	mm_physpage_pagelist_t *const previous	= atomic_pointer_read(&page->previous); assert ( previous != NULL );
	mm_physpage_pagelist_t *const next		= atomic_pointer_read(&page->next);		 assert ( next != NULL );

	function_precondition ( (previous != page && atomic_pointer_read(&previous->next) != page) || previous == page );
	function_precondition ( (next != page && atomic_pointer_read(&next->previous) != page) || next == page );

#endif /* DEBUG */

	assert ( reference_counter_read(&page->refcounter) == 1 );

	assert ( atomic_read(&page->__link_State) == __mm_physpage_link_State_Updating_Both );
	atomic_write_short(&page->__link_State, __mm_physpage_link_State_Consistent );

	foreign_op_desc->pick_ctrl.out_page = page;
	local_op_desc->push_ctrl.page_was_snatched = true;

	debugv_printf_trace("Committed the pending pick operation %p for (page=%p,previous=%p,next=%p) and snatched the page. ",
							  foreign_op_desc, page, page->previous, page->next);

	function_postcondition ( mm_physpage_is_valid(structof(foreign_op_desc->pick_ctrl.out_page, freelist, mm_physpage_t)) );

	function_postcondition ( atomic_read(&foreign_op_desc->pick_ctrl.out_page->__link_State) == __mm_physpage_link_State_Consistent );
	function_postcondition ( (page->previous != page && atomic_pointer_read(&page->previous->next) != page) || page->previous == page );
	function_postcondition ( (page->next != page && atomic_pointer_read(&page->next->previous) != page) || page->next == page );

	function_postcondition ( foreign_op_desc->pick_ctrl.out_page == local_op_desc->push_ctrl.page );
	function_postcondition ( foreign_op_desc->pick_ctrl.out_page->blk_level == pagelist->blk_level );
	function_postcondition ( foreign_op_desc->pick_ctrl.out_page->align_level == pagelist->align_level );
	function_postcondition ( local_op_desc->push_ctrl.page_was_snatched );

	function_postcondition ( reference_counter_read(&foreign_op_desc->pick_ctrl.out_page->refcounter) == 1 );

	return foreign_op_desc;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __mm_page_commit_foreign_pending_remove_operation
 * Description   : Execute the page removal operation described by pending operation descriptor @op_desc of a
 *                 foreign thread.
 * --------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @pagelist        - The page link of which pending removal operation is to be committed.
 *                 @foreign_op_desc - The pending operation descriptor of the foreign (owning) thread to complete
 *                                    on its behalf.
 *                 @local_op_desc   - The pending operation descriptor of the local (helper) thread.
 * Return        : Pointer to the updated pending operation descriptor on success, otherwise NULL.
 *******************************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t *
__mm_page_commit_foreign_pending_remove_operation (mm_physpage_pending_op_descriptor_t *const foreign_op_desc,
																	mm_physpage_pending_op_descriptor_t *const local_op_desc)
{
	return NULL;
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
 * Function Name : debug_validate_physpageset
 * Description   : Check the integrity of the given pageset @pageset.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @pageset - The pageset to check.
 * Return        : true  - Pageset @pageset is OK.
 *                 false - the pageset @pageset is corrupted in some way.
 ******************************************************************************************************/

static inline bool
debug_validate_physpageset (const mm_physpage_pageset_t *const pageset)
{
	debug_printf_function_trace("pageset=%p", pageset);
	function_precondition ( pageset != NULL );
	return debug_physpage_validate_pagelist(&pageset->set);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : debug_validate_physpageblock_free
 * Description   : Walk the given pageblock (contiguous pages) and verify they are all free.
 * -------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @page        - The pageblock to check.
 *                 @physmemzone - The associated physical memory zone.
 * Return        : true  - The page @page and all its contiguous pages are all marked as free.
 *                 false - Either the page @page or at least one of its contiguous pages are not free.
 ******************************************************************************************************/

static inline bool
debug_validate_physpageblock_free (const mm_physpage_t *const page, const physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("page=%p,physmemzone=%p", page, physmemzone);

	function_postcondition ( mm_physpage_is_valid(page) );
	function_postcondition ( physmemzone != NULL );

	const unsigned long blklen = mm_physpageblock_length(page);
	unsigned long pgidx = 0;

	while ( pgidx < blklen ) {

		const mm_physpage_t *const page_cursor = page + pgidx;

		if ( reference_counter_read(mm_physpage_refcounter(page_cursor)) > 1 )
			return false;

		if ( unlikely ( mm_physpage_is_formatted(page_cursor) ) )
			return false;

		assert ( mm_physpage_block_level(page_cursor) < BITS_IN_LONG );

		pgidx += (1ul << mm_physpage_block_level(page_cursor));
	}

	return true;
}

#endif /* DEBUG */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
