
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_memory_pool.c                                              **
 **  Description: This is the implementation of the memory pool allocator and cache.              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The memory pool is a memory allocator that allows dynamically sized memory areas to be allo- **
 *   cated from a designated memory region. The memory areas in a memory pool are of specific fi- **
 **  xed size, thereby reducing the amount of external memory fragmentation.                      **
 **                                                                                               **
 **  The memory pool is comprise a linked list of physical pages. Each page contains a control    **
 **  header at the beginning of the page (at offset 0) and in turn comprise several blocks of     **
 **  fixed size where memory allocation requests are services from.                               **
 **    ________________________________________          _______________________________________  **
 **   /                                        \        /                                       \ **
 **   |            Physical Page 0             |       |     (Slab N) Physical Pageblock N      | **
 **   |          ______   ______       ______  |  <--  |          ______   ______       ______  | **
 **   | ####### |      | |      |     |      | |  -->  | ####### |      | |      |     |      | | **
 **   | # Hdr # |Elem0 | |Elem1 | ... |ElemN | |       | # Hdr # |Elem0 | |Elem1 | ... |ElemN | | **
 **   | ####### |______| |______|  ^  |______| |       | ####### |______| |______|  ^  |______| | **
 **   |                      ^     |           |       |                      ^     |           | **
 **   | free_element_pointer-/     |           |       | free_element_pointer-/     |           | **
 **   | unallocated_element_pointer/           |       | unallocated_element_pointer/           | **
 **   \________________________________________/       \________________________________________/ **
 **                                                                                               **
 **  The memory pool cache is a memory allocator that wrap several memory pools of fixed sizes in **
 **  order to service allocation requests of different sizes. It works by directing allocation    **
 **  requests to the appropriate memory pool whose block size best matches the original size that **
 **  is needed.                                                                                   **
 **                                                                                               **
 **      active_slab --------------------------------------------.                                **
 **     _______   ___________   _________   __________________   |   _______                      **
 **    |       | |           | |         | |                  |  V  |       |                     **
 **    | Pool0 | |   Pool1   | |  Pool2  | |       Pool3      | ... | PoolN |                     **
 **    |_______| |___________| |_________| |__________________|     |_______|                     **
 **                                                                                               **
 **  Memory pool allocators are very helpful and memory efficient for allocating and freeing obj- **
 **  cts frequently of a certain size which often have to be created and destroyed dynamically.   **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <string.h>
#include <system.h>
#include <memory-management/mm_percpu_memory.h>
#include <memory-management/mm_memory_pool_allocator.h>
#include <architecture/memory-management.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <system/resources.h>
#include <kernel/kernel_address_space.h>
#include <machine/processor.h>
#include <utilities/ilog2.h>
#include <utilities/function_macros.h>
#include <system/physmemzones.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MM_MEMORY_POOL_MIN_SLAB_UTILIZATION
#	define MIN_SLAB_UTILIZATION CONFIG_MM_MEMORY_POOL_MIN_SLAB_UTILIZATION
#else
#	define MIN_SLAB_UTILIZATION 90
#endif /* CONFIG_MM_MEMORY_POOL_MIN_SLAB_UTILIZATION */

#define MEMPOOL_NR_MIN_ELEMENTS 1

#define __static_bitmap_init_len(_name,_len)								\
	{																					\
		static_bitmap_init(_name);												\
		assert (_len <= sizeof((_name)->va) * BITS_IN_BYTE);			\
		*((unsigned long*) &((_name)->bitlen)) = _len;					\
	}

#if 0
#undef assert
#define assert(expr)\
	{\
		if ( !(expr) ) {\
			printf(__CONSOLE_ENDL "%s: cpu%d: error in line %d" __CONSOLE_ENDL "(%s)." __CONSOLE_ENDL, __func__, __sys_current_cpu_index, __LINE__, #expr);\
			for(;;) {} __cpu_halt();\
		} \
	}
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description function prototypes (private) ░░░▒▒▓█  |                           //
 //  V                                                                  V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* memory_pools_cache_constructor (void *const self, status_t *const status, va_list * vargs);
static void memory_pools_cache_destructor (void *const self);

static void* memory_pool_constructor (void *const self, status_t *const status, va_list * vargs);
static void memory_pool_destructor (void *const self);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _MemoryPoolsCacheClass_ = {
	.name				= "MemoryPoolsCacheClass",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= memory_pools_cache_constructor,
		.destruct	= memory_pools_cache_destructor,
		.size			= sizeof(memory_pools_cache_t),
		.alignment	= alignof(memory_pools_cache_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_MemoryPoolsCacheClass_,
	},
};

const object *const __class_MemoryPoolsCache = &_MemoryPoolsCacheClass_;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

const object _MemoryPoolClass_ = {
	.name				= "MemoryPoolClass",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= memory_pool_constructor,
		.destruct	= memory_pool_destructor,
		.size			= sizeof(memory_pool_t),
		.alignment	= alignof(memory_pool_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_MemoryPoolClass_,
	},
};

const object *const __class_MemoryPool = &_MemoryPoolClass_;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct __memory_pool_element __memory_pool_element_t;

typedef struct memory_pool_slab_header {

	__memory_pool_element_t	*	unallocated_element_pointer;
	__memory_pool_element_t	*	free_element_pointer;

	memory_pool_t				*const	memory_pool;
	mm_memory_pool_slab_t	*			page_descriptor;

			unsigned int	nr_free_elements;
	const unsigned int	nr_elements_capacity;

	const unsigned short	header_size;

} __memory_pool_slab_header_t;

typedef __memory_pool_slab_header_t __memory_pool_normal_slab_header_t;

typedef struct memory_pool_small_slab_header {
	/* NOTE: Keep the same exact layout as `memory_pool_slab_header' above.
	 * (except the addition of the bitmap at the end) ! */
	__memory_pool_slab_header_t	header;
	declare_static_bitmap		  (free_elements_bitmap, __sys_PAGE_SIZE - sizeof(__memory_pool_slab_header_t));
} __memory_pool_small_slab_header_t;

typedef struct __memory_pool_element {
	__memory_pool_element_t	*	next;
} __memory_pool_element_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t memory_pools_cache_init
	(memory_pools_cache_t* mempool, physical_memory_zone_t* physmemzone, const memory_allocator_t* A,
	 const mm_memory_pool_descriptor_t* mempool_desc, unsigned int nr_mempool_descs, memory_pool_t* prealloc_mempools);

static status_t memory_pool_init
	(memory_pool_t* mempool, physical_memory_zone_t* physmemzone, const memory_allocator_t* A,
	 unsigned int element_size, unsigned int element_alignment, unsigned long nr_min_elems);

static void memory_pools_cache_deinit (memory_pools_cache_t* mempools_cache);
static void memory_pool_deinit (memory_pool_t* mempool);

static inline void * __memory_pool_allocate_fastpath (memory_pool_t* mempool, unsigned int alignment, cpuidx_t cpuidx);
static void * __memory_pool_allocate_slowpath (memory_pool_t* mempool, unsigned int alignment, cpuidx_t cpuidx);

static void * allocate_element_from_slab (mm_memory_pool_slab_t* slab, unsigned int alignment, cpuidx_t cpuidx);

static void* allocate_element_from_freelist
	(mm_memory_pool_freelist_t* freelist, memory_pool_t* mempool, unsigned int alignment, cpuidx_t cpuidx);

static mm_memory_pool_slabset_t* allocate_slabset
	(memory_pool_t* mempool, unsigned int element_size, unsigned long nr_elems, mm_memory_pool_slabset_t* slabset);

static void init_slabset (memory_pool_t* mempool, mm_memory_pool_slabset_t* slabset, cpuidx_t cpuidx);
static void delete_slab (mm_memory_pool_slab_t* slab);

static inline void add_slab_to_freelist (mm_memory_pool_slab_t* slab, mm_physpage_pagelist_t* previous, mm_physpage_pagelist_t* next);
static inline void add_slab_to_freelist_head (mm_memory_pool_slab_t* slab, mm_memory_pool_freelist_t* freelist, memory_pool_t* mempool);
static inline void add_slab_to_freelist_tail (mm_memory_pool_slab_t* slab, mm_memory_pool_freelist_t* freelist, memory_pool_t* mempool);

static inline void add_slabset_to_freelist (mm_memory_pool_slabset_t* slab, mm_physpage_pagelist_t* previous, mm_physpage_pagelist_t* next);
static inline void add_slabset_to_freelist_head (mm_memory_pool_slabset_t* slab, mm_memory_pool_freelist_t* freelist, memory_pool_t* mempool);
static inline void add_slabset_to_freelist_tail (mm_memory_pool_slabset_t* slab, mm_memory_pool_freelist_t* freelist, memory_pool_t* mempool);

static inline void remove_slab_from_freelist (mm_memory_pool_slab_t* slab);
//static inline void __remove_slab_from_freelist (mm_memory_pool_slab_t* slab);

static inline mm_memory_pool_slab_t* freelist_head_slab (const mm_memory_pool_freelist_t* freelist);
static inline mm_memory_pool_slab_t* freelist_tail_slab (const mm_memory_pool_freelist_t* freelist);
static inline bool freelist_is_empty (const mm_memory_pool_freelist_t* freelist);

static inline __memory_pool_slab_header_t* get_slab_header_from_slab_descriptor (const mm_memory_pool_slab_t* slab, const memory_pool_t* mempool);
static inline __memory_pool_slab_header_t* get_slab_header_from_pointer (const void* p, const memory_pool_t* mempool);

#if 0
static void move_slab_to_freelist_head (mm_memory_pool_slab_t* slab, memory_pool_t* mempool);
static void move_slab_to_freelist_tail (mm_memory_pool_slab_t* slab, memory_pool_t* mempool);
static mm_memory_pool_freelist_t* select_freelist (const mm_memory_pool_slab_t* slab, memory_pool_t* mempool);
#endif

#ifdef FUNCTION_TRACE
static inline void __debug_printf_small_slab_bitmap (const bitmap_t* bitmap, const char* varname);
#endif /* FUNCTION_TRACE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //               ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓ [ Memory pools cache  ]  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓              //
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : memory_pools_cache_allocate
 * Description   : Allocate memory from a memory pool cache @mempools_cache based on the requested @size.
 *                 The memory pool chosen to satisfy the request will be calcuated based on @size.
 ****************************************************************************************************************/

extern void *
memory_pools_cache_allocate (memory_pools_cache_t *const mempools_cache, const size_t size)
{
	debug_printf_function_trace("mempools_cache=%p,size=%zu", mempools_cache, size);

	function_precondition ( mempools_cache != NULL );
	function_precondition ( mempools_cache->memory_pools != NULL );
	function_precondition ( mempools_cache->index_lookup.table != NULL );
	function_precondition ( size > 0 );

	const cpuidx_t cpuidx = __sys_current_cpu_index;

	assert ( (size % __sys_PAGE_SIZE) == (size & (__sys_PAGE_SIZE - 1)) );
	const unsigned int mempoolidx = mempools_cache->index_lookup.table[size & (__sys_PAGE_SIZE - 1)];

	/* Special case: @size is larger than any memory size pool available to the mempool cache @mempools_cache,
	 * so in this case allocate directly form the physpage allocator instead. */

	if ( size >= __sys_PAGE_SIZE || mempoolidx == 0 ) {
		const unsigned int nr_pages = divide_round_up(size, __sys_PAGE_SIZE);
		mm_physpage_t *const pgblk = __physpage_allocate(mempools_cache->physmemzone, nr_pages);
		return likely ( pgblk != NULL ) ? mm_physpage_virtual_address(pgblk) : NULL;
	}

	assert ( mempoolidx <= mempools_cache->nr_memory_pools );
	assert ( mempoolidx > 0 );

	/* First attempt: Allocate at least @size bytes from the appropriate memory pool. */

	memory_pool_t *const mempool = &mempools_cache->memory_pools[mempoolidx - 1];

	function_precondition ( mempool->element_size >= size );
	function_precondition ( mempool->element_alignment > 0 );
	function_precondition ( is_power_of_2(mempool->element_alignment) );

	void* element = __memory_pool_allocate_fastpath(mempool, mempool->element_alignment, cpuidx);

	if ( likely ( element != NULL ) ) {
		function_postcondition ( mempool->element_size >= size );
		function_postcondition ( is_pointer_aligned_to(element, mempool->element_alignment) );
		return element;
	}

	/* Second attempt: Allocate some pages from the physical page allocator and add them to
	 * designated memory pool. Then try to allocate from that pool again. */

	element = __memory_pool_allocate_slowpath(mempool, mempool->element_alignment, cpuidx);

	if ( likely ( element != NULL ) ) {
		function_postcondition ( mempool->element_size >= size );
		function_postcondition ( is_pointer_aligned_to(element, mempool->element_alignment) );
		return element;
	}

	/* Third and final attempt: Halve the size until a block of @size bytes can be assembled from
	 * the smaller blocks in smaller-sized memory pools. */

	if ( mempools_cache->can_merge_allocations ) {

		assert ( (((size >= 4) ? size >> 1 : 1) % __sys_PAGE_SIZE) == (((size >= 4) ? size >> 1 : 1) & (__sys_PAGE_SIZE - 1)) );
		size_t new_size = ((size >= 4) ? size >> 1 : 1) & (__sys_PAGE_SIZE - 1);

		while ( new_size > 0 ) {

			const unsigned int new_mempoolidx = mempools_cache->index_lookup.table[new_size];
			assert ( new_mempoolidx <= mempools_cache->nr_memory_pools );

			if ( mempoolidx == 0 )
				break;

			/* Allocate several contiguous elements from a smaller-sized pool that together
			 * can satisfy the request for @size bytes. */
			memory_pool_t *const fallback_mempool = &mempools_cache->memory_pools[new_mempoolidx - 1];
			element = memory_pool_allocate_contiguous(fallback_mempool, divide_round_up(size, mempool->allocation_size));

			if ( likely ( element != NULL ) ) {
				function_postcondition ( mempool->element_size >= size );
				function_postcondition ( is_pointer_aligned_to(element, mempool->element_alignment) );
				return element;
			}

			new_size >>= 1;

		} /* while */
	} /* mempools_cache->can_merge_allocations? */

	/* memory is probably completely exhausted or highly fragmented. */
	return NULL;
}

/* _________________________________________________________________________________________________________*/
/***********************************************************************************************************
 * Function Names : memory_pools_cache_allocate_aligned
 * Description    : Allocate memory from a memory pool cache @mempools_cache based on the requested @size
 *                  and aligned at @alignment boundary. The memory pool chosen to satisfy the request will
 *                  be calcuated based on @size.
 ***********************************************************************************************************/

extern void *
memory_pools_cache_allocate_aligned (memory_pools_cache_t *const mempools_cache, const size_t size, const unsigned int alignment)
{
	debug_printf_function_trace("mempools_cache=%p,size=%u,alignment=%d", mempools_cache, size, alignment);

	function_precondition ( mempools_cache != NULL );
	function_precondition ( mempools_cache->memory_pools != NULL );
	function_precondition ( mempools_cache->index_lookup.table != NULL );
	function_precondition ( size > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );

	const cpuidx_t cpuidx = __sys_current_cpu_index;

	assert ( (size % __sys_PAGE_SIZE) == (size & (__sys_PAGE_SIZE - 1)) );
	const unsigned int mempoolidx = mempools_cache->index_lookup.table[size & (__sys_PAGE_SIZE - 1)];

	/* Special case: @size is larger than any memory size pool available to the mempool cache @mempools_cache,
	 * so in this case allocate directly form the physpage allocator instead. */

	if ( size >= __sys_PAGE_SIZE || mempoolidx == 0 ) {
		const unsigned int nr_pages = divide_round_up(size, __sys_PAGE_SIZE);
		mm_physpage_t *const pgblk = __physpage_allocate_aligned(mempools_cache->physmemzone, nr_pages, alignment);
		return likely ( pgblk != NULL ) ? mm_physpage_virtual_address(pgblk) : NULL;
	}

	assert ( mempoolidx <= mempools_cache->nr_memory_pools );
	assert ( mempoolidx > 0 );

	/* First attempt: Allocate at least @size bytes from the designated memory pool. */

	memory_pool_t *const mempool = &mempools_cache->memory_pools[mempoolidx - 1];

	function_precondition ( mempool->element_size >= size );
	function_precondition ( mempool->element_alignment > 0 );
	function_precondition ( is_power_of_2(mempool->element_alignment) );

	void* element = __memory_pool_allocate_fastpath(mempool, alignment, cpuidx);

	if ( likely ( element != NULL ) ) {
		function_postcondition ( mempool->element_size >= size );
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	/* Second attempt: Allocate some pages from the physical page allocator and add them to
	 * requested memory pool. Then try to allocate from that pool again. */

	element = __memory_pool_allocate_slowpath(mempool, alignment, cpuidx);

	if ( likely ( element != NULL ) ) {
		function_postcondition ( mempool->element_size >= size );
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	/* Third and final attempt: Halve the size until a block of @size bytes can be assembled from
	 * the smaller blocks in smaller-sized memory pools. */

	if ( mempools_cache->can_merge_allocations ) {

		assert ( (((size >= 4) ? size >> 1 : 1) % __sys_PAGE_SIZE) == (((size >= 4) ? size >> 1 : 1) & (__sys_PAGE_SIZE - 1)) );
		size_t new_size = ((size >= 4) ? size >> 1 : 1) & (__sys_PAGE_SIZE - 1);

		while ( new_size > 0 ) {

			const unsigned int new_mempoolidx = mempools_cache->index_lookup.table[new_size];
			assert ( new_mempoolidx <= mempools_cache->nr_memory_pools );

			if ( mempoolidx == 0 )
				break;

			/* Allocate several contiguous elements from a smaller-sized pool that together
			 * can satisfy the request for @size bytes. */
			memory_pool_t *const fallback_mempool = &mempools_cache->memory_pools[new_mempoolidx - 1];
			element = memory_pool_allocate_contiguous_aligned(fallback_mempool, divide_round_up(size, mempool->allocation_size), alignment);

			if ( likely ( element != NULL ) ) {
				function_postcondition ( mempool->element_size >= size );
				function_postcondition ( is_pointer_aligned_to(element, alignment) );
				return element;
			}

			new_size >>= 1;

		} /* while */
	}

	return NULL;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_allocate_bulk
 * Description   : Allocate several elements of size @size from the memory pools cache @mempools_cache.
 *******************************************************************************************************/

extern unsigned long
memory_pools_cache_allocate_bulk (memory_pools_cache_t* mempools_cache, const size_t size,
											 void **const elements_vector, const unsigned long nr)
{
	debug_printf_function_trace("mempools_cache=%p,elements_vector=%p,nr=%lu", mempools_cache, elements_vector, nr);

	function_precondition ( mempools_cache != NULL );
	function_precondition ( elements_vector != NULL );
	function_precondition ( nr > 0 );

	assert ( (size % __sys_PAGE_SIZE) == (size & (__sys_PAGE_SIZE - 1)) );
	const unsigned int mempoolidx = mempools_cache->index_lookup.table[size & (__sys_PAGE_SIZE - 1)];

	assert ( mempoolidx <= mempools_cache->nr_memory_pools );
	assert ( mempoolidx > 0 );

	return memory_pool_allocate_bulk(&mempools_cache->memory_pools[mempoolidx - 1], elements_vector, nr);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pools_cache_reallocate
 * Description    : This function changes the size of the memory area pointed to by @p to @new_size bytes.
 *                  The contents will be unchanged in the range from the start of the area up to the minimum
 *                  of the old and new sizes.
 ******************************************************************************************************************/

extern void *
memory_pools_cache_reallocate (memory_pools_cache_t *const mempools_cache, void* element, const size_t new_size)
{
	debug_printf_function_trace("mempools_cache=%p,element=%p,new_size=%u", mempools_cache, element, new_size);

	function_precondition ( mempools_cache != NULL );
	function_precondition ( mempools_cache->memory_pools != NULL );
	function_precondition ( mempools_cache->index_lookup.table != NULL );

	if ( element != NULL && new_size == 0 ) memory_pools_cache_free(mempools_cache, element);
	else if ( element == NULL )				 element = memory_pools_cache_allocate(mempools_cache, new_size);

	return NULL;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pools_cache_free
 * Description    : Release memory from a memory pool cache @mempools_cache that was previously allocated with
 *                  memory_pools_cache_allocate.
 ******************************************************************************************************************/

extern void
memory_pools_cache_free (memory_pools_cache_t *const mempools_cache, void *const element)
{
	debug_printf_function_trace("mempools_cache=%p,element=%p", mempools_cache, element);

	if ( unlikely ( mempools_cache == NULL || element == NULL ) )
		return;

	mm_physpage_t *const page = mm_physpage_descriptor_of_virtual_address(__sys_current_addrspace, element);

	function_precondition ( mm_physpage_is_valid(page) );
	function_precondition ( (unsigned long)element >= (unsigned long)mm_physpage_virtual_address(page)
									&& (unsigned long)element <= (unsigned long)mm_physpage_virtual_address(page) + mm_physpageblock_size(page) );

	/* Check if the backend pageblock was allocated for big allocation sizes (requests for memory larger
	 * than any memory pool available to memory pools cache @mempools_cache.
	 * In that case return the page directly back to its physical memory zone.
	 */
	if ( !mm_physpage_is_formatted(page) ) {
		debug_printf_trace("Freeing the element at %p: the element was allocated directly from the physpage allocator and so will be released back to its backend physmemory zone ‘%s’ (%p)",
			element, mm_physmemzone_name(mm_physpage_physmemzone(page)), mm_physpage_physmemzone(page));
		__physpage_free_pageblock(page);
		return;
	}

	const __memory_pool_slab_header_t *const slab_header = get_slab_header_from_pointer(element, NULL);

	memory_pool_free(slab_header->memory_pool, element);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //              ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓ [ Memory pool allocator ]  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓             //
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pool_allocate_aligned
 * Description    : Allocate memory from a memory pool @mempool aligned at @alignment.
 ******************************************************************************************************************/

extern void *
memory_pool_allocate_aligned (memory_pool_t *const mempool, const unsigned int alignment)
{
	debug_printf_function_trace("mempool=%p,alignment=%d", mempool, alignment);

	function_precondition ( mempool != NULL );
	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );

	/* Fastpath first */

	void* element = __memory_pool_allocate_fastpath(mempool, alignment, __sys_current_cpu_index);

	if ( likely ( element != NULL ) ) {
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	/* Fallback to the slowpath */

	return __memory_pool_allocate_slowpath(mempool, alignment, __sys_current_cpu_index);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_contiguous
 * Description   : Allocate several elements from the memory pool @mempool that adjacent to each other
 *                 (in other words form a contiguous block of memory).
 *******************************************************************************************************/

extern void *
memory_pool_allocate_contiguous (memory_pool_t *const mempool, const unsigned long nr)
{
	debug_printf_function_trace("mempool=%p,nr=%lu", mempool, nr);
	return NULL;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_contiguous_aligned
 * Description   : Allocate several elements from the memory pool @mempool that adjacent to each other
 *                 (in other words form a contiguous block of memory). The block shall be aligned at
 *                 a @alignment boundary.
 *******************************************************************************************************/

extern void *
memory_pool_allocate_contiguous_aligned (memory_pool_t *const mempool, const unsigned long nr, unsigned int alignment)
{
	debug_printf_function_trace("mempool=%p,nr=%lu,alignment=%d", mempool, nr, alignment);
	function_precondition ( nr > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	return NULL;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_bulk
 * Description   : Allocate several elements from the memory pool @mempool.
 *******************************************************************************************************/

extern unsigned long
memory_pool_allocate_bulk (memory_pool_t *const mempool, void **const elements_vector, const unsigned long nr)
{
	debug_printf_function_trace("mempool=%p,elements_vector=%p,nr=%lu", mempool, elements_vector, nr);

	function_precondition ( mempool != NULL );
	function_precondition ( elements_vector != NULL );
	function_precondition ( nr > 0 );

	const cpuidx_t cpuidx = __sys_current_cpu_index;

	unsigned long idx = 0;

	/* Fastpath: */
	while ( idx < nr ) {

		elements_vector[idx] = __memory_pool_allocate_fastpath(mempool, mempool->element_alignment, cpuidx);

		assert ( is_pointer_aligned_to(elements_vector[idx], mempool->element_alignment) );

		if ( unlikely ( elements_vector[idx] == NULL ) )
			break;

		idx++;
	}

	/* Slowpath (the reminder of the request that could not be fullfilled by the fastpath): */
	while ( idx < nr ) {

		elements_vector[idx] = __memory_pool_allocate_slowpath(mempool, mempool->element_alignment, cpuidx);

		if ( unlikely ( elements_vector[idx] == NULL ) )
			break;

		assert ( is_pointer_aligned_to(elements_vector[idx], mempool->element_alignment) );

		idx++;
	}

	return idx;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pool_free
 * Description    : Release memory from a memory pool @mempool previously allocated with memory_pool_allocate.
 ******************************************************************************************************************/

extern void
memory_pool_free (memory_pool_t *const mempool, void *const element)
{
	debug_printf_function_trace("mempool=%p,element=%p", mempool, element);

	if ( unlikely ( mempool == NULL || element == NULL ) )
		return;

	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( mempool->element_alignment > 0 && is_power_of_2(mempool->element_alignment) );

	const cpuidx_t cpuidx = __sys_current_cpu_index;

	__memory_pool_slab_header_t *const slab_header = get_slab_header_from_pointer(element, mempool);

	debug_printf_trace("Freeing the element at %p: The free_element_pointer of slab %p of memory pool ‘%s’ (%p) is %p.",
		element, slab_header->page_descriptor, mm_mempool_name(mempool), mempool, atomic_pointer_read(&slab_header->free_element_pointer));

	if ( unlikely ( assert_bug_descriptive (mm_physpage_is_valid(slab_header->page_descriptor),,
			"Attempted to free a memory pool slab that is not valid - (page descriptor %p)", slab_header->page_descriptor) ) )
		return;

	function_precondition ( reference_counter_read(mm_physpage_refcounter(slab_header->page_descriptor)) >= 2 );
	function_precondition ( slab_header != NULL );
	function_precondition ( slab_header->memory_pool == mempool );
	function_precondition ( mm_physpageblock_is_valid(slab_header->page_descriptor) );

	if ( unlikely ( assert_bug_descriptive (atomic_read(&slab_header->nr_free_elements) < slab_header->nr_elements_capacity,,
			"Attempted to free an element into a slab that is completely free - (page descriptor %p)", slab_header->page_descriptor) ) )
		return;

	function_precondition ( reference_counter_read(mm_physpage_refcounter(slab_header->page_descriptor)) >= 2 );
	function_precondition ( reference_counter_read(mm_mempool_slab_refcounter(slab_header->page_descriptor)) >= 2 );

	switch ( slab_header->memory_pool->allocation_size ) {

	case 1:
	case 2:
#if defined __ARCH_64BIT__
	case 4:
	case 6:
	case 7:
	case 5:
#endif /* __ARCH_64BIT__ */
	case 3:

	{	/* slab_header->memory_pool->allocation_size < sizeof(void*) */

		assert ( slab_header->memory_pool->allocation_size < sizeof(void*) );
		__memory_pool_small_slab_header_t *const small_slab_header = (__memory_pool_small_slab_header_t *) slab_header;
		assert ( (char *) element >= (char *) small_slab_header + sizeof(*small_slab_header) );

		const unsigned int element_bit =
			((char *) element - ((char *) small_slab_header + sizeof(*small_slab_header))) / slab_header->memory_pool->allocation_size;

		bitmap_atomic_set_bit(&small_slab_header->free_elements_bitmap, element_bit);
	}
		break;

	case sizeof(void*):
	default: {	/* slab_header->memory_pool->allocation_size >= sizeof(void*) */

		assert ( slab_header->memory_pool->allocation_size >= sizeof(void*) );

		__memory_pool_element_t *const this_element = element;
		__memory_pool_element_t* free_element_pointer = NULL;

		do {

			free_element_pointer = atomic_pointer_read(&slab_header->free_element_pointer);

			if ( likely ( this_element->next != free_element_pointer ) ) {
				this_element->next = free_element_pointer;
				/* Ensure the list is kept consistent across all other processors. */
				memory_barrier_memory_write_mp;
			}

		} while ( unlikely ( !atomic_pointer_compare_exchange(&slab_header->free_element_pointer,
																				free_element_pointer, this_element) ) );

		debug_printf_trace("The free_element_pointer of slab %p of memory pool ‘%s’ (%p) is %p.",
								 slab_header->page_descriptor, mm_mempool_name(mempool), mempool, free_element_pointer);

		assert ( this_element->next != this_element );
		assert ( is_pointer_aligned_to(free_element_pointer, mempool->element_alignment) );

	} } /* switch ( slab_header->memory_pool->allocation_size ) */

	assert ( is_pointer_aligned_to(atomic_pointer_read(&slab_header->free_element_pointer), mempool->element_alignment) );

	ON_DEBUG ( unsigned long nr_free_elements = )
	atomic_increment(&slab_header->nr_free_elements)
	ON_DEBUG ( + 1 );

	atomic_pointer_compare_exchange(&__mm_percpu(mempool->mp_active_slab, cpuidx), NULL, slab_header->page_descriptor);
//	move_slab_to_freelist_head(slab_header->page_descriptor, mempool);

	debug_printf_trace("The total # of free elements in slab %p is %'lu and slab capacity is %'lu (%u%% utilization / %u%% free)",
							 slab_header->page_descriptor, nr_free_elements, slab_header->nr_elements_capacity,
							 100 - ((nr_free_elements * 100) / slab_header->nr_elements_capacity),
							 ((nr_free_elements * 100) / slab_header->nr_elements_capacity));

	const unsigned long refcounter = reference_counter_decrement(mm_mempool_slab_refcounter(slab_header->page_descriptor));

	assert ( refcounter >= 1 );

	if ( refcounter == 1 ) {

		assert ( nr_free_elements == slab_header->nr_elements_capacity );

		mm_memory_pool_slab_t *const slab = slab_header->page_descriptor;
		assert ( mm_physpage_is_valid(slab) );

		debug_printf_trace("Slab %p (physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu) of memory pool ‘%s’ (%p) is completely free -> "
								 "Releasing the page back to the backend physical page allocator...",
								 slab, mm_physpageblock_physical_address(slab), mm_physpageblock_ppn(slab),
								 mm_physpageblock_virtual_address(slab), mm_physpageblock_vpn(slab),
								 mm_mempool_name(mempool), mempool);

		/* Select the new freelist. */

		mm_memory_pool_slab_t* head = freelist_head_slab(&mempool->mpfl_Slabs_partial_Q50P);	/* [50%, 75%) */
		if ( unlikely ( head == NULL ) )
			head = freelist_head_slab(&mempool->mpfl_Slabs_partial_Q75P);	/* [75%, 100%) */
		if ( unlikely ( head == NULL ) )
			head = freelist_head_slab(&mempool->mpfl_Slabs_partial_Q25P);	/* [25%, 50%) */
		if ( unlikely ( head == NULL ) )
			head = freelist_tail_slab(&mempool->mpfl_Slabs_empty);	/* [0%, 25%) */

		if ( unlikely ( head == slab ) )
			head = NULL;	/* no more slabs available */

		atomic_pointer_write(&__mm_percpu(mempool->mp_active_slab, cpuidx), head);

		delete_slab(slab);
	}

	/*
	 * Scan the empty freelists and release unneeded empty pages back to the physical memory zone.
	 * Reducing it so it's cable of holding at least @nr_minimum_elements elements but not more
	 * than (@nr_minimum_elements + single_slab_capacity).
	 */
	memory_pool_drain(mempool);

	function_postcondition ( nr_free_elements <= slab_header->nr_elements_capacity );

#ifdef CONFIG_MM_MEMPOOL_COLLECT_STATISTICS
	atomic_counter_increment(&__mm_percpu(mempool->statistics, cpuidx).nr_free_elements);
	debug_printf_trace("The total # of free elements in memory pool ‘%s’ (%p) of cpuidx %u is %'lu.",
							 mm_mempool_name(mempool), mempool, cpuidx, nr_free_elements);
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

	debug_printf_trace("Succesfully freed the element of %'zu bytes at %p. The updated free_element_pointer of slab %p of memory pool ‘%s’ (%p) is %p.",
							 mempool->element_size, element, slab_header->page_descriptor, mm_mempool_name(mempool), mempool,
							 slab_header->free_element_pointer);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_prime
 * Description   : Same as memory_pool_prime but with at least @nr_elements free elements.
 *******************************************************************************************************/

extern status_t
memory_pool_prime (memory_pool_t* mempool, const unsigned long nr_elements)
{
	debug_printf_function_trace("mempool=%p,nr_elements=%lu", mempool, nr_elements);

	function_precondition ( mempool != NULL );
	function_precondition ( nr_elements > 0 );
	function_precondition ( mempool->element_size > 0 );
	function_precondition ( mempool->element_alignment > 0 );
	function_precondition ( mempool->allocation_size > 0 );
	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( mempool->element_alignment > 0 && is_power_of_2(mempool->element_alignment) );

	const cpuidx_t cpuidx = __sys_current_cpu_index;
	const unsigned int allocation_size = mempool->allocation_size;

	debug_printf_trace("Priming the memory pool ‘%s’ (%p) with %'zu new elements of %'lu bytes... ",
		mm_mempool_name(mempool), mempool, nr_elements, mempool->element_size);

	mm_memory_pool_slabset_t slabset;
	mm_memory_pool_slabset_t *const new_slabs = allocate_slabset(mempool, allocation_size, nr_elements, &slabset);

	if ( unlikely ( _isError(new_slabs) ) )
		return _status_of_Error(new_slabs);

	init_slabset(mempool, new_slabs, cpuidx);
	add_slabset_to_freelist_tail(new_slabs, &mempool->mpfl_Slabs_empty, mempool);

	function_postcondition ( !freelist_is_empty(&mempool->mpfl_Slabs_empty) );

	debug_printf_trace("SUCCESS: The memory pool ‘%s’ (%p) was primed successfully with %'zu new elements of %'lu bytes.",
							 mm_mempool_name(mempool), mempool, nr_elements, mempool->element_size);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_drain
 * Description   : Drain the memory pool by releasing all the empty freelist's slabs back to the
 *                 physical memory zone associated with the memory pool @mempool.
 *******************************************************************************************************/

extern status_t
memory_pool_drain (memory_pool_t *const mempool)
{
	debug_printf_function_trace("mempool=%p", mempool);

	function_precondition ( mempool != NULL );
	function_precondition ( mempool->physmemzone != NULL );

#if 0

#ifdef CONFIG_MM_MEMPOOL_COLLECT_STATISTICS
	unsigned long nr_total_free_elements = 0;
	cpuidx_t cpuidx;
	atomic_counter_t nr_free_elements;
	for_each_percpu_instance(nr_free_elements, mempool->statistics, cpuidx, nr_free_elements)
		nr_total_free_elements += atomic_counter_read(&nr_free_elements);
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

#if 0
	if ( nr_total_free_elements <= mempool->nr_minimum_elements /*+ slab_capacity*/ )
		return SUCCESS;

	debug_printf_trace("The total # of free elements in mempool ‘%s’ (%p) is %'lu -> Draining the pool...",
		mm_mempool_name(mempool), mempool, nr_total_free_elements);
#endif

	/*
	 * Scan the empty freelist and release the pages back to the physical memory zone.
	 * This reduces its memory footprint and ensuring it's cable of holding at least @nr_minimum_elements elements
	 * but not more than (@nr_minimum_elements + @single_slab_capacity).
	 */

	mm_memory_pool_slab_t* empty_slab, * slab_save;

	for_each_slab_in_freelist_mutable (empty_slab, slab_save, &mempool->mpfl_Slabs_empty) {

		assert ( empty_slab != NULL );
		assert ( mm_physpageblock_is_valid(empty_slab) );

		debug_printf_trace("Draining the empty slab %p of memory pool ‘%s’ (%p)...", empty_slab, mm_mempool_name(mempool), mempool);

		__memory_pool_slab_header_t *const empty_slab_header = mm_physpageblock_virtual_address(empty_slab);
		assert ( empty_slab_header != NULL );

		/* The following test should have been assert()ed but in order to keep __memory_pool_allocate_fastpath()
		 * fast, __memory_pool_allocate_fastpath() does not move partially allocated slabs into the
		 * partial freelists (mpfl_Slabs_partial_QxxP).*/
		if ( empty_slab_header->nr_free_elements < slab_capacity ) {
			move_slab_to_freelist_head(empty_slab, mempool);
			continue;
		}

		assert ( empty_slab_header->nr_free_elements >= slab_capacity );
		delete_slab(empty_slab);
	}

//	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_empty) );
#endif

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //               ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓ [ Memory pools cache  ]  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓              //
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pools_cache_init
 * Description    : Initialize the memory pool cache @mempools_cache and creates its array memory pools (one for
 *                  each size described by the @mempool_desc descriptors table).
 ******************************************************************************************************************/

static status_t
memory_pools_cache_init (memory_pools_cache_t *const mempools_cache, physical_memory_zone_t *const physmemzone,
								 const memory_allocator_t *const A,  const mm_memory_pool_descriptor_t *const mempool_descs,
								 const unsigned int nr_mempool_descs, memory_pool_t *const preallocated_mempools)
{
	debug_printf_function_trace("mempools_cache=%p,physmemzone=%p,A=%p,mempool_descs=%p,nr_mempool_descs=%u,preallocated_mempools=%p",
		mempools_cache, physmemzone, A, mempool_descs, nr_mempool_descs, preallocated_mempools);

	function_precondition ( mempools_cache != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( mempool_descs != NULL );
	function_precondition ( nr_mempool_descs > 0 );

	debug_printf_trace("Initializing memory pool cache ‘%s’ at %p...", mm_mempoolcache_name(mempools_cache), mempools_cache);

	mempools_cache->index_lookup.backend_page_descriptor = __physpage_zallocate_single(physmemzone);
	if ( unlikely ( mempools_cache->index_lookup.backend_page_descriptor == NULL ) ) return __sys_Status_ERROR_Out_Of_Memory;
	mempools_cache->index_lookup.table = mm_physpage_virtual_address(mempools_cache->index_lookup.backend_page_descriptor);

	if ( unlikely ( mempools_cache->index_lookup.table == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	mempools_cache->physmemzone = physmemzone;
	mempools_cache->memory_allocator = (A != NULL) ? A : __sys_kmem;

	const size_t size = sizeof(*mempools_cache->memory_pools) * nr_mempool_descs;

	assert ( mempools_cache->memory_allocator != NULL );

	if ( preallocated_mempools != NULL )
		mempools_cache->memory_pools = preallocated_mempools;
	else
		mempools_cache->memory_pools = mempools_cache->memory_allocator->allocate(mempools_cache->memory_allocator, size);

	if ( unlikely ( mempools_cache->memory_pools == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	status_t status = SUCCESS;

	for ( unsigned int idx = 0; idx < nr_mempool_descs; ++idx ) {

		const char *const name					= mempool_descs[idx].name;
		assert ( (mempool_descs[idx].size % __sys_PAGE_SIZE) == (mempool_descs[idx].size & (__sys_PAGE_SIZE - 1)) );
		const unsigned int size					= mempool_descs[idx].size & (__sys_PAGE_SIZE - 1);
		const unsigned int alignment			= mempool_descs[idx].alignment;
		const unsigned int nr_min_elements	= mempool_descs[idx].nr_minimum_elements;

		assert ( size > 0 );
		assert ( alignment > 0 );

		debug_printf_trace("Initializing memory pool ‘%s’ (%p) of memory pools cache ‘%s’ (%p) of physmemzone ‘%s’ (%p): Size=%'lu bytes, alignment=%u-byte boundary, aligned_corrected_size=%'lu, nr_minimum_elements=%'lu...",
			name, &mempool_descs[idx], mm_mempoolcache_name(mempools_cache), mempools_cache,
			mm_physmemzone_name(physmemzone), physmemzone, size, alignment,
			align_up_to(size + sizeof(__memory_pool_slab_header_t), alignment), nr_min_elements);

		status =
			memory_pool_initialize(&mempools_cache->memory_pools[idx], mempools_cache, physmemzone, mempools_cache->memory_allocator,
										  name, size, alignment, nr_min_elements);

		if ( unlikely ( status != SUCCESS ) )
			break;

		assert ( size < __sys_PAGE_SIZE );
		* (unsigned char *) &mempools_cache->index_lookup.table[size] = idx + 1;

		assert ( mempools_cache->index_lookup.table[size] > 0 );
		assert ( mempools_cache->memory_pools[mempools_cache->index_lookup.table[size] - 1].element_alignment == alignment );
		assert ( mempools_cache->memory_pools[mempools_cache->index_lookup.table[size] - 1].allocation_size == align_up_to(size, alignment) );
		assert ( mempools_cache->memory_pools[mempools_cache->index_lookup.table[size] - 1].allocation_size <= __sys_PAGE_SIZE );
		assert ( align_up_to(mempools_cache->memory_pools[mempools_cache->index_lookup.table[size] - 1].allocation_size,
									mempools_cache->memory_pools[mempools_cache->index_lookup.table[size] - 1].element_alignment) <= __sys_PAGE_SIZE );
	}

	/* Construct the memory pool index lookup page.
	 */

	for ( unsigned int szidx = 0; szidx < __sys_PAGE_SIZE; ++szidx ) {

		unsigned int size = szidx;

		while ( mempools_cache->index_lookup.table[size++] == 0 && size < __sys_PAGE_SIZE );

		if ( unlikely ( size > __sys_PAGE_SIZE || size == 1 ) )
			continue;

		const unsigned int cache_idx = mempools_cache->index_lookup.table[--size];

		while ( size-- > szidx )
			* (unsigned char *) &mempools_cache->index_lookup.table[size] = cache_idx;
	}

	* (unsigned char *) &mempools_cache->index_lookup.table[0] = 0;	/* size 0 bytes is an invalid size */

	mempools_cache->descriptors				= mempool_descs;
	mempools_cache->nr_memory_pools			= nr_mempool_descs;
	mempools_cache->nr_descriptors			= nr_mempool_descs;
	mempools_cache->can_merge_allocations	= false;

	/* Now protect to the index lookup table from writing by
	 * setting the permissions of the backend page to read-only. */
	mm_physpage_set_access_permissions(mempools_cache->index_lookup.backend_page_descriptor,
												  __mm_to_physpage_permissions(mm_physpage_access_Readonly));

	debug_printf_trace("Memory pool cache ‘%s’ (%p) has been initialized successfully.",
							 mm_mempoolcache_name(mempools_cache), mempools_cache);

	function_postcondition ( mempools_cache->index_lookup.table[0] == 0 );

	function_postcondition_loop (
		for ( unsigned int idx = 0; idx < nr_mempool_descs; ++idx ),
			mempool_descs[idx].size > 0 && mempools_cache->index_lookup.table[mempool_descs[idx].size] > 0
			&& mempools_cache->memory_pools[mempools_cache->index_lookup.table[mempool_descs[idx].size] - 1].element_alignment == mempool_descs[idx].alignment
			&& mempools_cache->memory_pools[mempools_cache->index_lookup.table[mempool_descs[idx].size] - 1].allocation_size == align_up_to(mempool_descs[idx].size, mempool_descs[idx].alignment) );

	function_postcondition_loop (
		for ( unsigned int size = 1; size < __sys_PAGE_SIZE; ++size ),
			(mempools_cache->index_lookup.table[size] > 0 && mempools_cache->memory_pools[mempools_cache->index_lookup.table[size] - 1].allocation_size >= size)
			|| mempools_cache->index_lookup.table[size] == 0 );

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_deinit
 * Description   : Release the memory previously allocated by mempool_allocate, mempool_zallocate
 *                 or mempool_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 *******************************************************************************************************/

static void
memory_pools_cache_deinit (memory_pools_cache_t* mempools_cache)
{
	debug_printf_function_trace("mempools_cache=%p", mempools_cache);

	if ( unlikely ( mempools_cache == NULL ) )
		return;

	function_precondition ( mempools_cache->memory_pools != NULL );
	function_precondition ( mempools_cache->index_lookup.table != NULL );

	for ( unsigned int idx = 0; idx < mempools_cache->nr_memory_pools; ++idx )
		memory_pool_deinit(&mempools_cache->memory_pools[idx]);

	mempools_cache->memory_pools = NULL;

	__physpage_free(mempools_cache->index_lookup.backend_page_descriptor);
	* (unsigned char **) &mempools_cache->index_lookup.table = NULL;

	function_postcondition ( mempools_cache->memory_pools == NULL );
	function_postcondition ( mempools_cache->index_lookup.table == NULL );
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //              ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓ [ Memory pool allocator ]  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓             //
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pool_init
 * Description    : Initialize the memory pool @mempool and allocates pages for it from the physical memory zone
 *                  associated with the memory pool (@physmemzone).
 ******************************************************************************************************************/

static status_t
memory_pool_init (memory_pool_t *const mempool, physical_memory_zone_t *const physmemzone, const memory_allocator_t *const A,
						const unsigned int element_size, const unsigned int element_alignment, const unsigned long nr_min_elements)
{
	debug_printf_function_trace("mempool=%p,physmemzone=%p,A=%p,element_size=%u,nr_min_elements=%lu",
		mempool, physmemzone, A, element_size, nr_min_elements);

	function_precondition ( mempool != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( element_size > 0 );
	function_precondition ( element_alignment > 0 );
	function_precondition ( is_power_of_2(element_alignment) );

	const unsigned int aligned_adjusted_element_size = element_alignment * divide_round_up(element_size, element_alignment);

	debug_printf_trace("Initializing memory pool ‘%s’ (%p) of physmemzone ‘%s’ (%p): Allocation Size: %'lu (Element size: %'lu bytes | Element alignment: %'u-byte boundary) | Minimum # of elements: %'lu...",
		mm_mempool_name(mempool), mempool, mm_physmemzone_name(physmemzone), physmemzone,
		aligned_adjusted_element_size, element_size, element_alignment, nr_min_elements);

	mempool->physmemzone = physmemzone;
	mempool->memory_allocator = (A != NULL) ? A : __sys_kmem;

	const unsigned int slab_header_size = ((aligned_adjusted_element_size >= sizeof(void*))
														? round_size_up(sizeof(__memory_pool_normal_slab_header_t),	element_alignment)
														: round_size_up(sizeof(__memory_pool_small_slab_header_t),	element_alignment));

	assert ( __sys_PAGE_SIZE > slab_header_size );

	debug_printf_trace("memory pool ‘%s’: The slab header size is %u bytes and padded to %u bytes to satisfy first element alignment requirements.",
		mm_mempool_name(mempool), (aligned_adjusted_element_size >= sizeof(void*))
			? sizeof(__memory_pool_normal_slab_header_t) : sizeof(__memory_pool_small_slab_header_t), slab_header_size);

	/* The slab capacity in bytes is the total number of bytes in the slab (pageblk)
	 * minus the size in bytes of the slab header. */
	unsigned long slab_capacity_bytes = __sys_PAGE_SIZE - slab_header_size;

	unsigned long nr_whole_elems = slab_capacity_bytes / aligned_adjusted_element_size;
	int capacity_utilization = (nr_whole_elems * aligned_adjusted_element_size * 100) / slab_capacity_bytes;
	unsigned long slab_pageblk_length = 1;

	/* Compute the optimal slab page length for maximum space utilization. */
	while ( capacity_utilization < MIN_SLAB_UTILIZATION ) {
		slab_capacity_bytes += __sys_PAGE_SIZE;
		nr_whole_elems = slab_capacity_bytes / aligned_adjusted_element_size;
		capacity_utilization = (nr_whole_elems * aligned_adjusted_element_size * 100) / slab_capacity_bytes;
		slab_pageblk_length++;
	}

	debug_printf_trace("memory pool ‘%s’: The optimal slab pageblock length computed is %u page%s for %d%% slab space utilization.",
		mm_mempool_name(mempool), slab_pageblk_length, (slab_pageblk_length > 1) ? "s" : "", capacity_utilization);

//	slab_pageblk_length = 1UL << (ilog2(max(divide_round_up(nr_min_elements * aligned_adjusted_element_size, __sys_PAGE_SIZE), slab_pageblk_length)));

	debug_printf_trace("memory pool ‘%s’: Slab pageblock length is %'lu pages (total elements of %'zu and capacity of %'zu bytes).",
		mm_mempool_name(mempool), slab_pageblk_length, (slab_pageblk_length * __sys_PAGE_SIZE - slab_header_size) / aligned_adjusted_element_size, slab_capacity_bytes);

	* ((unsigned int *) &mempool->element_size)			= element_size;
	* ((unsigned int *) &mempool->element_alignment)	= element_alignment;
	* ((unsigned int *) &mempool->allocation_size)		= aligned_adjusted_element_size;
	* ((unsigned int *) &mempool->slab_pageblk_length)	= slab_pageblk_length;

	mempool->nr_minimum_elements = nr_min_elements;

	function_precondition ( (mempool->allocation_size >= sizeof(void*)
			&& (mempool->slab_pageblk_length * __sys_PAGE_SIZE)
				/ (mempool->allocation_size + round_size_up(sizeof(__memory_pool_slab_header_t), element_alignment)) >= 1)
		|| (mempool->allocation_size< sizeof(void*)
			&& (mempool->slab_pageblk_length * __sys_PAGE_SIZE)
				/ (mempool->allocation_size + round_size_up(sizeof(__memory_pool_small_slab_header_t), element_alignment)) >= 1) );

	mm_physpage_pageset_init(&mempool->mpfl_Slabs_empty.freelist);				/* Q0P:   [0, 25%) */
	mm_physpage_pageset_init(&mempool->mpfl_Slabs_partial_Q25P.freelist);	/* Q25P:  [25%..50%) */
	mm_physpage_pageset_init(&mempool->mpfl_Slabs_partial_Q50P.freelist);	/* Q50P:  [50%, 75%) */
	mm_physpage_pageset_init(&mempool->mpfl_Slabs_partial_Q75P.freelist);	/* Q75P:  [75%, 100%) */
	mm_physpage_pageset_init(&mempool->mpfl_Slabs_full.freelist);				/* Q100P: 100% */

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx)
		__mm_percpu(mempool->mp_active_slab, cpuidx) = NULL;

#ifdef CONFIG_MM_MEMPOOL_COLLECT_STATISTICS
	for_each_cpu_index_in_system(cpuidx)
		atomic_counter_reset(&__mm_percpu(mempool->statistics, cpuidx).nr_free_elements);
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

	function_postcondition ( is_power_of_2(mempool->element_alignment) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_empty) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_partial_Q25P) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_partial_Q50P) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_partial_Q75P) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_full) );

	debug_printf_trace("Memory pool ‘%s’ (%p) - Allocation Size: %'lu (Element size: %'lu bytes - Alignment: %'u-byte boundary) - has been initialized successfully.",
							 mm_mempool_name(mempool), mempool, mempool->allocation_size, element_size, element_alignment);

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_deinit
 * Description   : Release the memory previously allocated by mempool_allocate, mempool_zallocate
 *                 or mempool_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 *******************************************************************************************************/

static void
memory_pool_deinit (memory_pool_t* mempool)
{
	debug_printf_function_trace("mempool=%p", mempool);

	if ( unlikely ( mempool == NULL ) )
		return;

	function_precondition ( mempool->physmemzone != NULL );

	mm_memory_pool_slab_t* slab, * slab_save;

	for_each_slab_in_freelist_mutable (slab, slab_save, &mempool->mpfl_Slabs_full)
		delete_slab(slab);

	for_each_slab_in_freelist_mutable (slab, slab_save, &mempool->mpfl_Slabs_partial_Q25P)
		delete_slab(slab);
	for_each_slab_in_freelist_mutable (slab, slab_save, &mempool->mpfl_Slabs_partial_Q50P)
		delete_slab(slab);
	for_each_slab_in_freelist_mutable (slab, slab_save, &mempool->mpfl_Slabs_partial_Q75P)
		delete_slab(slab);

	for_each_slab_in_freelist_mutable (slab, slab_save, &mempool->mpfl_Slabs_empty)
		delete_slab(slab);

	memory_pool_drain(mempool);

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx)
		__mm_percpu(mempool->mp_active_slab, cpuidx) = NULL;

#if defined(CONFIG_MM_MEMPOOL_COLLECT_STATISTICS)
	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			atomic_counter_read(&__mm_percpu(mempool->statistics, cpuidx).nr_free_elements) == 0 );
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_empty) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_partial_Q25P) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_partial_Q50P) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_partial_Q75P) );
	function_postcondition ( freelist_is_empty(&mempool->mpfl_Slabs_full) );
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __memory_pool_allocate_fastpath
 * Description   : This is the fast path to memory allocation from pool @mempool: Just return the element
 *                 that is currently free or scan the active slab for a properly aligned (@alignment) element.
 **************************************************************************************************************/

static inline void *
__memory_pool_allocate_fastpath (memory_pool_t *const mempool, const unsigned int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("mempool=%p,alignment=%d,cpuidx=%u", mempool, alignment, cpuidx);

	function_precondition ( mempool != NULL );
	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( mempool->element_alignment > 0 );
	function_precondition ( is_power_of_2(mempool->element_alignment) );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	debug_printf_trace("Fastpath allocation: allocating new element of size %'zu bytes from the memory pool ‘%s’ (%p) for cpuidx %u...",
							 mempool->element_size, mm_mempool_name(mempool), mempool, cpuidx);

	mm_memory_pool_slab_t *const active_slab = atomic_pointer_read(&__mm_percpu(mempool->mp_active_slab, cpuidx));

	if ( unlikely ( active_slab == NULL ) )
		return NULL;	/* will be handled by the slowpath code (see the `__memory_pool_allocate_slowpath' function) */

	assert ( mm_physpageblock_is_valid(active_slab) );
	assert ( reference_counter_read(mm_physpageblock_refcounter(active_slab)) >= 2 );

	return allocate_element_from_slab(active_slab, alignment, cpuidx);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __memory_pool_allocate_slowpath
 * Description   : Allocate element from the given memory pool @mempool possibly requesting page memory
 *                 from the backend physical page allocator if more memory is needed to satisfy the request.
 ************************************************************************************************************/

static void *
__memory_pool_allocate_slowpath (memory_pool_t *const mempool, const unsigned int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("mempool=%p,alignment=%d,cpuidx=%u", mempool, alignment, cpuidx);

	function_precondition ( mempool != NULL );
	function_precondition ( mempool->element_size > 0 );
	function_precondition ( mempool->element_alignment > 0 );
	function_precondition ( mempool->allocation_size > 0 );
	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	debug_printf_trace("Slowpath allocation: allocating new element of size %'zu bytes from the memory pool ‘%s’ (%p) for cpuidx %u...",
							 mempool->element_size, mm_mempool_name(mempool), mempool, cpuidx);

	/* ___________________________________________________________________________________________________________________
	 * Try allocating an element from the each freelist category in turn.
	 */

	/* Attempt to allocate from the 50%-free freelist. */

	debug_printf_trace("Attempting allocation from the Q50%% partial slab freelist (%p) of memory pool ‘%s’ (%p) for cpuidx %u...",
							 &mempool->mpfl_Slabs_partial_Q50P, mm_mempool_name(mempool), mempool, cpuidx);

	void* element = allocate_element_from_freelist(&mempool->mpfl_Slabs_partial_Q50P, mempool, alignment, cpuidx);	/* [50%, 75%) */

	if ( likely ( element != NULL ) ) {
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	debug_printf_trace("Attempting allocation from the Q25%% partial slab freelist (%p) of memory pool ‘%s’ (%p) for cpuidx %u...",
							 &mempool->mpfl_Slabs_partial_Q25P, mm_mempool_name(mempool), mempool, cpuidx);

	/* Attempt to allocate from the 25%-free freelist. */

	element = allocate_element_from_freelist(&mempool->mpfl_Slabs_partial_Q25P, mempool, alignment, cpuidx);	/* [25%, 50%) */

	if ( likely ( element != NULL ) ) {
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	debug_printf_trace("Attempting allocation from the Q75%% partial slab freelist (%p) of memory pool ‘%s’ (%p) for cpuidx %u...",
							 &mempool->mpfl_Slabs_partial_Q75P, mm_mempool_name(mempool), mempool, cpuidx);

	/* Attempt to allocate from the 75%-free freelist. */

	element = allocate_element_from_freelist(&mempool->mpfl_Slabs_partial_Q75P, mempool, alignment, cpuidx);	/* [75%, 100%) */

	if ( likely ( element != NULL ) ) {
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	/* Attempt to allocate from the empty (100%-free) freelist. */

	debug_printf_trace("Attempting allocation from the empty Q100%% slab freelist (%p) of memory pool ‘%s’ (%p) for cpuidx %u...",
							 &mempool->mpfl_Slabs_empty, mm_mempool_name(mempool), mempool, cpuidx);

	element = allocate_element_from_freelist(&mempool->mpfl_Slabs_empty, mempool, alignment, cpuidx);	/* [0%, 25%) */

	if ( likely ( element != NULL ) ) {
		function_postcondition ( is_pointer_aligned_to(element, alignment) );
		return element;
	}

	/* ___________________________________________________________________________________________________________________
	 * Allocate new page(s) from the page allocator, initialize them as slabs and add them to the empty freelist.
	 */

	const unsigned int allocation_size = mempool->allocation_size;
	const unsigned long nr_elements = max(mempool->nr_minimum_elements, 1);

	debug_printf_trace("Allocating new slabs for the memory pool ‘%s’ (%p)... ", mm_mempool_name(mempool), mempool);

	mm_memory_pool_slabset_t slabset;
	mm_memory_pool_slabset_t *const new_slabset = allocate_slabset(mempool, allocation_size, nr_elements, &slabset);

	if ( unlikely ( _isError(new_slabset) ) )
		return NULL;	/* memory is probably almost completely exhausted or highly fragmented */

	init_slabset(mempool, new_slabset, cpuidx);

	mm_memory_pool_slab_t *const new_slab = mm_mempool_slabset_head(new_slabset); assert ( new_slab != NULL );
	ON_DEBUG ( __memory_pool_slab_header_t *const new_slab_header = mm_physpageblock_virtual_address(new_slab); assert ( new_slab_header != NULL ) );

	assert ( new_slab_header->page_descriptor == new_slab );

	debug_printf_trace("memory pool ‘%s’ (%p): mp_active_slab[cpuidx=%u]=%p: unallocated_element_pointer=%p, free_element_pointer=%p",
							 mm_mempool_name(mempool), mempool, cpuidx, atomic_pointer_read(&__mm_percpu(mempool->mp_active_slab, cpuidx)),
							 new_slab_header->unallocated_element_pointer, new_slab_header->free_element_pointer);

	/* Allocate an element from the newly allocated slab. */
	element = allocate_element_from_slab(new_slab, alignment, cpuidx);

	/* Join the new slab to the club (freelist and optionally the active slab pointer) */
	atomic_pointer_compare_exchange(&__mm_percpu(mempool->mp_active_slab, cpuidx), NULL, new_slab);
	add_slabset_to_freelist_tail(new_slabset, &mempool->mpfl_Slabs_empty, mempool);

	return element;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : allocate_element_from_slab
 * Description   : Allocate an element from a given @slab.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @slab      - The slab to try to allocate from.
 *                 @alignment - The alignment requirement of the allocation request (must be > 0).
 * Return        : A pointer to the allocated slab's element or NULL if the allocation cannot be satisifed from
 *                 the given @slab (either because the freelist is completely full or a block with alignment
 *                 requirement of @alignment cannot be found.)
 ******************************************************************************************************************/

static void *
allocate_element_from_slab (mm_memory_pool_slab_t *const slab, const unsigned int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("slab=%p,alignment=%d,cpuidx=%u", slab, alignment, cpuidx);

	function_precondition ( slab != NULL );
	function_precondition ( mm_physpage_is_valid(slab) );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	mm_physpage_t *const slabhdr_pageblock = &slab[-slab->pageblock_index];

	function_precondition ( slabhdr_pageblock != NULL );
	function_precondition ( mm_physpage_is_blkhead(slabhdr_pageblock) );
	function_precondition ( !mm_physpage_is_free(slabhdr_pageblock) );
	function_precondition ( reference_counter_read(mm_physpage_refcounter(slabhdr_pageblock)) >= 2 );
	function_precondition ( mm_physpage_ppn(slabhdr_pageblock) + slab->pageblock_index == mm_physpage_ppn(slab) );

	__memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slabhdr_pageblock);

	if ( unlikely ( atomic_read(&slab_header->nr_free_elements) == 0 ) )
		return NULL;

	function_precondition ( slab_header != NULL );
	function_precondition ( slab_header->memory_pool != NULL );
	function_precondition ( atomic_read(&slab_header->nr_free_elements) <= slab_header->nr_elements_capacity );

	reference_counter_increment(mm_mempool_slab_refcounter(slab_header->page_descriptor));

	const memory_pool_t *const mempool = slab_header->memory_pool;

	function_precondition ( mempool != NULL );

	assert ( slab_header != NULL );
	assert ( slab_header->memory_pool == mempool );

	assert ( mempool->element_size > 0 );
	assert ( mempool->element_alignment > 0 );
	assert ( mempool->allocation_size > 0 );

	debug_printf_trace("slabhdr_pageblock=%p, slab_header=%p, mempool=%p, nr_elements_capacity=%'lu, nr_free_elements=%'lu element_size=%'zu (allocation_size=%'zu).",
							 slabhdr_pageblock, slab_header, mempool, slab_header->nr_elements_capacity, slab_header->nr_free_elements,
							 mempool->element_size, mempool->allocation_size);

	__memory_pool_element_t* unallocated_element_pointer = NULL;
	__memory_pool_element_t* free_element_pointer = NULL;

	switch ( mempool->allocation_size ) {

	case 1:
	case 2:
#if defined __ARCH_64BIT__
	case 4:
	case 6:
	case 7:
	case 5:
#endif /* __ARCH_64BIT__ */
	case 3:

	{	/* mempool->allocation_size < sizeof(void*) */

		assert ( slab_header != NULL );
		assert ( slab_header->header_size == sizeof(__memory_pool_small_slab_header_t) );
		assert ( mempool->allocation_size < sizeof(void*) );

		__memory_pool_small_slab_header_t *const small_slab_header = (__memory_pool_small_slab_header_t *) slab_header;
		const unsigned int element_bit = bitmap_ffs(&small_slab_header->free_elements_bitmap);

		debug_printf_trace("The next free element bit of memory pool ‘%s’ (%p) is %u out of %u.",
								 mm_mempool_name(mempool), mempool, element_bit, bitmap_numofbits(&small_slab_header->free_elements_bitmap));

		if ( unlikely ( element_bit >= bitmap_numofbits(&small_slab_header->free_elements_bitmap) ) ) {
			debug_printf_trace("Could not allocate memory of size %'zu bytes from the memory pool ‘%s’ (%p): Out of free elements.",
									 mempool->element_size, mm_mempool_name(mempool), mempool, element_bit);
			reference_counter_decrement(mm_mempool_slab_refcounter(slab_header->page_descriptor));
			return NULL;	/* will be handled by the slowpath code (see the `__memory_pool_allocate_slowpath' function) */
		}

		bitmap_atomic_clear_bit(&small_slab_header->free_elements_bitmap, element_bit);

		unallocated_element_pointer = (__memory_pool_element_t *)
			((char *) small_slab_header + round_size_up(sizeof(*small_slab_header), mempool->element_alignment)
			+ element_bit * mempool->allocation_size);

		assert ( is_pointer_aligned_to(unallocated_element_pointer, mempool->element_alignment) );
		assert ( bitmap_test_bit_cleared(&small_slab_header->free_elements_bitmap, element_bit) );

		__memory_pool_element_t *const next_unallocated_element_pointer =  (__memory_pool_element_t *)
			((char *) small_slab_header + round_size_up(sizeof(*small_slab_header), mempool->element_alignment)
			+ bitmap_ffs(&small_slab_header->free_elements_bitmap) * mempool->allocation_size);

		atomic_pointer_write(&slab_header->unallocated_element_pointer, next_unallocated_element_pointer);

		debug_printf_trace("Clearing free element bit %u of slab %p of memory pool ‘%s’ (%p).",
								 element_bit, small_slab_header, mm_mempool_name(mempool), mempool);
	}
		break;

	case sizeof(void*):
	default:

	{	/* mempool->allocation_size >= sizeof(void*) */

		assert ( slab_header != NULL );
		assert ( slab_header->header_size == sizeof(__memory_pool_normal_slab_header_t) );
		assert ( mempool->allocation_size >= sizeof(void*) );

		bool updated_successfully = false;

		do {

			unallocated_element_pointer = atomic_pointer_read(&slab_header->unallocated_element_pointer);

			debug_printf_trace("The current unallocated_element_pointer of active slab %p of memory pool ‘%s’ (%p) is %p.",
									 slab, mm_mempool_name(mempool), mempool, unallocated_element_pointer);

			assert ( is_pointer_aligned_to(unallocated_element_pointer, mempool->element_alignment) );

			if ( unlikely ( unallocated_element_pointer == NULL ) ) {

				/* In this case try to recycle the freelist.
				 */

				debug_printf_trace("The current free_element_pointer of active slab %p of memory pool ‘%s’ (%p) is %p.",
										 slab, mm_mempool_name(mempool), mempool, atomic_pointer_read(&slab_header->free_element_pointer));

				free_element_pointer = atomic_pointer_read(&slab_header->free_element_pointer);

				if ( unlikely ( free_element_pointer == NULL ) ) {	/* is the slab completely full? (unallocated_element_pointer == NULL && free_element_pointer == NULL) */
					assert ( unallocated_element_pointer == NULL );
					debug_printf_trace("Could not allocate memory of size %'zu bytes from slab %p of the memory pool ‘%s’ (%p): Out of free elements.",
											 mempool->element_size, slab, mm_mempool_name(mempool), mempool);
					reference_counter_decrement(mm_mempool_slab_refcounter(slab_header->page_descriptor));
					return NULL;	/* will be handled by the slowpath code (see the `__memory_pool_allocate_slowpath' function) */
				} /* free_element_pointer == NULL */

				assert ( slab_header != NULL );
				assert ( unallocated_element_pointer == NULL );

				/* Swap the unallocated elements list and the freelist. */
				if ( atomic_pointer_compare_exchange(&slab_header->free_element_pointer, free_element_pointer, NULL) )
					atomic_pointer_compare_exchange(&slab_header->unallocated_element_pointer, NULL, free_element_pointer);

				/* Try allocating an element again after the freelist was recycled
				 * (the unallocated and free element pointers were swapped.) */
				continue;

			} else { /* likely ( unallocated_element_pointer != NULL ) */

				assert ( slab_header != NULL );
				assert ( unallocated_element_pointer != NULL );
				assert ( atomic_pointer_read(&unallocated_element_pointer->next) != unallocated_element_pointer );

				/* Advance to the next unallocated element. */
				updated_successfully = atomic_pointer_compare_exchange(&slab_header->unallocated_element_pointer,
																						 unallocated_element_pointer, atomic_pointer_read(&unallocated_element_pointer->next));

				assert ( atomic_pointer_read(&unallocated_element_pointer->next) != unallocated_element_pointer );

			}

		} while ( unlikely ( !updated_successfully ) );

		assert ( updated_successfully );
		assert ( unallocated_element_pointer != NULL );
		assert ( atomic_pointer_read(&slab_header->unallocated_element_pointer) != unallocated_element_pointer );
		assert ( atomic_pointer_read(&slab_header->free_element_pointer) != unallocated_element_pointer );

		assert ( is_pointer_aligned_to(atomic_pointer_read(&slab_header->unallocated_element_pointer), mempool->element_alignment) );
		assert ( is_pointer_aligned_to(atomic_pointer_read(&slab_header->free_element_pointer), mempool->element_alignment) );

		assert ( slab_header != NULL );
		assert ( slab_header->memory_pool == mempool );
		assert ( slab_header->page_descriptor == slab );

		assert ( is_pointer_aligned_to(unallocated_element_pointer, alignment) );
		assert ( is_pointer_aligned_to(free_element_pointer, alignment) );

	} } /* switch ( slab_header->memory_pool->allocation_size ) */

	ON_DEBUG ( const unsigned long nr_free_elements = )
	/* in case `slab_header->nr_free_elements' becomes zero, the associated freelist will be
	 * moved to the full list by the slowpath code at the next allocation request. */
	atomic_decrement(&slab_header->nr_free_elements);
	ON_DEBUG ( assert ( nr_free_elements > 0 ); );

#ifdef CONFIG_MM_MEMPOOL_COLLECT_STATISTICS
	assert ( atomic_counter_read(&__mm_percpu(mempool->statistics, cpuidx).nr_free_elements) >= 1 );
	atomic_counter_decrement(&__mm_percpu(mempool->statistics, cpuidx).nr_free_elements);
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

	assert ( unallocated_element_pointer != NULL );
	unallocated_element_pointer->next = NULL;

	debug_printf_trace(" > The updated unallocated_element_pointer of active slab %p of memory pool ‘%s’ (%p) is %p.",
							 slab_header->page_descriptor, mm_mempool_name(mempool), mempool,
							 atomic_pointer_read(&slab_header->unallocated_element_pointer));
	debug_printf_trace(" > The updated free_element_pointer of active slab %p of memory pool ‘%s’ (%p) is %p.",
							 slab_header->page_descriptor, mm_mempool_name(mempool), mempool,
							 atomic_pointer_read(&slab_header->free_element_pointer));

	debug_printf_trace("COMPLETED: Successfully allocated an element at %p of %'zu bytes in slab %p of memory pool ‘%s’ (%p). "
							 "The current # of free elements in the slab is %'lu.",
							 unallocated_element_pointer, mempool->element_size, slab, mm_mempool_name(mempool), mempool, nr_free_elements - 1);

	function_postcondition ( unallocated_element_pointer != NULL );

	function_postcondition ( atomic_pointer_read(&slab_header->unallocated_element_pointer) != unallocated_element_pointer );
	function_postcondition ( atomic_pointer_read(&slab_header->free_element_pointer) != unallocated_element_pointer );
	function_postcondition ( is_pointer_aligned_to(atomic_pointer_read(&slab_header->unallocated_element_pointer), mempool->element_alignment) );
	function_postcondition ( is_pointer_aligned_to(atomic_pointer_read(&slab_header->free_element_pointer), mempool->element_alignment) );
	function_postcondition ( is_pointer_aligned_to(free_element_pointer, mempool->element_alignment) );
	function_postcondition ( atomic_read(&slab_header->nr_free_elements) < slab_header->nr_elements_capacity );

	function_postcondition ( is_pointer_aligned_to(unallocated_element_pointer, alignment) );

	return unallocated_element_pointer;
}

/* _____________________________________________________________________________________________________________________*/
/***********************************************************************************************************************
 * Function Names : allocate_element_from_freelist
 * ---------------------------------------------------------------------------------------------------------------------
 * Description    : Allocate a memory pool element from @mempool from the given freelist @freelist aligned
 *                  at @alignment boundary.
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @freelist  - The freelist to try to allocate from.
 *                 @mempool   - The associated memory pool from which to allocate.
 *                 @alignment - The alignment requirement of the allocation request (must be > 0).
 * Return        : A pointer to the allocated memory pool's element or NULL if the allocation cannot be satisifed
 *                 (either because the freelist is completely full or a block with alignment requirement of @alignment
 *                 cannot be found.)
 ***********************************************************************************************************************/

static void *
allocate_element_from_freelist (mm_memory_pool_freelist_t *const freelist, memory_pool_t *const mempool, const unsigned int alignment,
										  const cpuidx_t cpuidx)
{
	debug_printf_function_trace("freelist=%p,mempool=%p,alignment=%d,cpuidx=%u", freelist, mempool, alignment, cpuidx);

	function_precondition ( freelist != NULL );
	function_precondition ( mempool != NULL );
	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	mm_memory_pool_slab_t* slab, * slab_save;

	for_each_slab_in_freelist_mutable (slab, slab_save, freelist) {

		ON_DEBUG ( __memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slab) );

		assert ( slab_header != NULL );
		assert ( slab_header->memory_pool == mempool );
		assert ( atomic_read(&slab_header->nr_free_elements) <= slab_header->nr_elements_capacity );
		assert ( slab->pagelist.previous != &slab->pagelist && slab->pagelist.next != &slab->pagelist );

		debug_printf_trace("Trying to allocate %'zu bytes %'zu byte-aligned (%'zu bytes) memory from slab %p (page_descriptor=%p,free_elements=%'lu/%'lu) of memory pool ‘%s’ (%p) of cpuidx %u...",
								 mempool->element_size, mempool->element_alignment, mempool->allocation_size, slab_header,
								 slab_header->page_descriptor, slab_header->nr_free_elements, slab_header->nr_elements_capacity,
								 mm_mempool_name(mempool), mempool, cpuidx);

		/* Retry the allocation request using the partially populated or empty freelists. */
		void *const element = allocate_element_from_slab(slab, alignment, cpuidx);

		assert ( slab->pagelist.previous != &slab->pagelist && slab->pagelist.next != &slab->pagelist );

		if ( element != NULL ) {
//			move_slab_to_freelist_tail(slab, mempool);
			function_precondition ( is_pointer_aligned_to(element, alignment) );
			return element;
		} else {
			atomic_pointer_compare_exchange(&__mm_percpu(mempool->mp_active_slab, cpuidx), slab, NULL);
		}
	}

	debug_printf_trace("Either there are not any free elements or no slabs are available on freelist %p of memory pool ‘%s’ (%p) of cpuidx %u.",
							 freelist, mm_mempool_name(mempool), mempool, cpuidx);

	return NULL;
}

#if 0

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Names : select_freelist
 * Description    : Select a partial freelist of memory pool @mempool based on the utilization in percentage of @slab.
 **********************************************************************************************************************/

static mm_memory_pool_freelist_t *
select_freelist (const mm_memory_pool_slab_t *const slab, memory_pool_t *const mempool)
{
	debug_printf_function_trace("slab=%p,mempool=%p", slab, mempool);

	function_precondition ( slab != NULL );
	function_precondition ( mempool != NULL );

	const __memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slab);
	function_precondition ( slab_header != NULL );
	const int free_percentage = ((atomic_read(&slab_header->nr_free_elements) * 100) / slab_header->nr_elements_capacity);

	debug_printf_trace("slab_header=(%p,page_descriptor=%p,nr_free_elements=%'lu/%'lu,free_percentage=%d)",
		slab_header, slab_header->page_descriptor, slab_header->nr_free_elements, slab_header->nr_elements_capacity, free_percentage);

	assert ( free_percentage >= 0 && free_percentage <= 100 );

	switch ( free_percentage ) {	/* [0, 100] */

	/* free_percentage == (0%..25%] */
	case 1:	case 2:	case 3:	case 4:	case 5:	case 6:	case 7:	case 8:	case 9:	case 10:
	case 11:	case 12:	case 13:	case 14:	case 15:	case 16:	case 17:	case 18:	case 19:
	case 20:	case 21:	case 22:	case 23:	case 24:	case 25:

		debug_printf_trace("Selected the freelist Q25%% (%p) for the new freelist of slab (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu).",
			&mempool->mpfl_Slabs_partial_Q25P, slab_header->page_descriptor,
			mm_physpageblock_physical_address(slab_header->page_descriptor), mm_physpageblock_ppn(slab_header->page_descriptor),
			mm_physpageblock_virtual_address(slab_header->page_descriptor), mm_physpageblock_vpn(slab_header->page_descriptor));
		assert ( free_percentage > 0 && free_percentage <= 25 );

		return &mempool->mpfl_Slabs_partial_Q25P;

	/* free_percentage == (25%..50%] */
	case 26:	case 27:	case 28:	case 29:	case 30:	case 31:	case 32:	case 33:	case 34:	case 35:
	case 36:	case 37:	case 38:	case 39:	case 40:	case 41:	case 42:	case 43:	case 44:
	case 45:	case 46:	case 47:	case 48:	case 49:	case 50:

		debug_printf_trace("Selected the freelist Q50%% (%p) for the new freelist of slab (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu).",
			&mempool->mpfl_Slabs_partial_Q50P, slab_header->page_descriptor,
			mm_physpageblock_physical_address(slab_header->page_descriptor), mm_physpageblock_ppn(slab_header->page_descriptor),
			mm_physpageblock_virtual_address(slab_header->page_descriptor), mm_physpageblock_vpn(slab_header->page_descriptor));
		assert ( free_percentage > 25 && free_percentage <= 50 );

		return &mempool->mpfl_Slabs_partial_Q50P;

	/* free_percentage == (50%..75%] */
	case 51:	case 52:	case 53:	case 54:	case 55:	case 56:	case 57:	case 58:	case 59:	case 60:
	case 61:	case 62:	case 63:	case 64:	case 65:	case 66:	case 67:	case 68:	case 69:
	case 70:	case 71:	case 72:	case 73:	case 74:	case 75:

		debug_printf_trace("Selected the freelist Q75%% (%p) for the new freelist of slab (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu).",
			&mempool->mpfl_Slabs_partial_Q75P, slab_header->page_descriptor,
			mm_physpageblock_physical_address(slab_header->page_descriptor), mm_physpageblock_ppn(slab_header->page_descriptor),
			mm_physpageblock_virtual_address(slab_header->page_descriptor), mm_physpageblock_vpn(slab_header->page_descriptor));
		assert ( free_percentage > 50 && free_percentage <= 75 );

		return &mempool->mpfl_Slabs_partial_Q75P;

	/* free_percentage == (75%, 100%] */
	case 76:	case 77:	case 78:	case 79:	case 80:	case 81:	case 82:	case 83:	case 84:	case 85:
	case 86:	case 87:	case 88:	case 89:	case 90:	case 91:	case 92:	case 93:	case 94:
	case 95:	case 96:	case 97:	case 98:	case 99:	case 100:

		debug_printf_trace("Selected the empty freelist Q100%% (%p) for the new freelist of slab (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu).",
			&mempool->mpfl_Slabs_empty, slab_header->page_descriptor,
			mm_physpageblock_physical_address(slab_header->page_descriptor), mm_physpageblock_ppn(slab_header->page_descriptor),
			mm_physpageblock_virtual_address(slab_header->page_descriptor), mm_physpageblock_vpn(slab_header->page_descriptor));
		assert ( free_percentage > 75 && free_percentage <= 100 );

		return &mempool->mpfl_Slabs_empty;

	default: /* free_percentage == 0 */

		debug_printf_trace("Selected the full freelist Q0%% (%p) for the new freelist of slab (page=%p,physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu).",
			&mempool->mpfl_Slabs_full, slab_header->page_descriptor,
			mm_physpageblock_physical_address(slab_header->page_descriptor), mm_physpageblock_ppn(slab_header->page_descriptor),
			mm_physpageblock_virtual_address(slab_header->page_descriptor), mm_physpageblock_vpn(slab_header->page_descriptor));
		assert ( free_percentage == 0 );

		return &mempool->mpfl_Slabs_full;

	} /* switch */

	return NULL;
}

#endif

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_slabset
 * Description   : Allocate several physical pages or physical pageblocks (depending on the element
 *                 size @element_size) from the backend physical page allocator for the slab freelist.
 *******************************************************************************************************/

static mm_memory_pool_slabset_t *
allocate_slabset (memory_pool_t *const mempool, unsigned int element_size, unsigned long nr_elements,
						mm_memory_pool_slabset_t *const slabset)
{
	debug_printf_function_trace("mempool=%p,element_size=%u,nr_elements=%lu,slabset=%p",
		mempool, element_size, nr_elements, slabset);

	function_precondition ( mempool != NULL );
	function_precondition ( element_size > 0 );
	function_precondition ( nr_elements > 0 );
	function_precondition ( mempool->physmemzone != NULL );

	const unsigned long total_size = element_size * nr_elements;
	const unsigned long nr_pages	 = divide_round_up(total_size, __sys_PAGE_SIZE);

	debug_printf_trace("Allocating %u pageblock%s%s of %u page%s for each slab of memory pool ‘%s’ (%p)... ",
							 nr_pages, ((nr_pages > 1) ? "s" : ""), ((nr_pages > 1) ? " each" : ""), mempool->slab_pageblk_length,
							 ((mempool->slab_pageblk_length > 1) ? "s" : ""), mm_mempool_name(mempool), mempool);

	/* ___________________________________________________________________________________________________________________
	 * Request memory page for the new slabs from the backend physical page allocator. */

	mm_memory_pool_slabset_t *const _slabset =
		__physpage_allocate_pageblkset(mempool->physmemzone, nr_pages, mempool->slab_pageblk_length, slabset);

	if ( unlikely ( _slabset == NULL ) ) {
		debug_printf_trace("ERROR: The backend physical page allocator has no more free pages for allocating new slab(s) the memory pool ‘%s’ (%p).",
								 mm_mempool_name(mempool), mempool);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	/* Allocate a set of several physical pageblocks which become a slabset for the memory pool.
	 */
	status_t status = mm_map_physpageset(__sys_kernel_addrspace, _slabset);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not map the backend physical pageset %p of memory pool ‘%s’ (%p) into the address space ‘%s’ (%p) -- %s",
								 _slabset, mm_mempool_name(mempool), mempool, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace, _error_description(status));
		return _MkError(status);
	}

	mm_memory_pool_slab_t* slab;

	for_each_slab_in_slabset (slab, slabset) {

		ON_DEBUG ( unsigned long refcounter = )
		reference_counter_increment(mm_physpageblock_refcounter(slab));
		ON_DEBUG ( assert ( refcounter == 2 ) );

		for ( unsigned long pgidx = 0; pgidx < mm_physpageblock_length(slab); ++pgidx )
			mm_physpageblock_is_formatted(slab + pgidx) = true;

#ifdef DEBUG_VERBOSE
	debugv_printf_trace(" \\_ Successfully allocated page%s %p at (physaddr=%pa,ppn=%lu,virtaddr=%p,vpn=%lu) for slabs of memory pool ‘%s’ (%p). ",
							  ((mempool->slab_pageblk_length > 1) ? "s" : ""), slab,
							  mm_physpageblock_physical_address(slab), mm_physpageblock_ppn(slab), mm_physpageblock_virtual_address(slab), mm_physpageblock_vpn(slab),
							  mm_mempool_name(mempool), mempool);
#endif /* DEBUG_VERBOSE */
	}

	debug_printf_trace("COMPLETED: Successfully allocated a pageset of %u pageblock%s%s of %u page%s at slabset %p for slabs of memory pool ‘%s’ (%p). ",
							 nr_pages, ((nr_pages > 1) ? "s" : ""), ((nr_pages > 1) ? " each" : ""), mempool->slab_pageblk_length,
							 ((mempool->slab_pageblk_length > 1) ? "s" : ""), slabset, mm_mempool_name(mempool), mempool);

	function_postcondition_loop (
		for_each_slab_in_slabset (slab, slabset),
			reference_counter_read(mm_physpageblock_refcounter(slab)) >= 3 && mm_physpageblock_is_formatted(slab) );

	function_postcondition ( mm_physpageblock_length(mm_mempool_slabset_head(slabset)) >= mempool->slab_pageblk_length );
	function_postcondition ( mm_physpageblock_length(mm_mempool_slabset_tail(slabset)) >= mempool->slab_pageblk_length );
	function_postcondition ( mm_physpageset_nr_pages(slabset) == nr_pages );

	return slabset;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : init_slabset
 * Description   : Initialize the slab freelist @slabset and chain all elements to one another.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @mempool - The memory pool to take parameters from to initialize the slab set @slabset.
 *                 @slabset - The slabs to initialize according to parameters of @mempool.
 *                 @cpuidx  - The index of the CPU initializing the slab set.
 **********************************************************************************************************/

static void
init_slabset (memory_pool_t *const mempool, mm_memory_pool_slabset_t *const slabset, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("mempool=%p,slabset=%p,cpuidx=%u", mempool, slabset, cpuidx);

	function_precondition ( mempool != NULL );
	function_precondition ( slabset != NULL );
	function_precondition ( mempool->physmemzone != NULL );
	function_precondition ( mempool->element_size > 0 );
	function_precondition ( mempool->element_alignment > 0 );
	function_precondition ( mempool->allocation_size > 0 );
	function_precondition ( is_aligned_to(mempool->allocation_size, mempool->element_alignment) );

	debug_printf_trace("Initializing slabset %p of memory pool ‘%s’ (%p) - Allocation Size: %'lu (Element Size: %'lu bytes, Alignment: %'u-byte boundary)... ",
							 slabset, mm_mempool_name(mempool), mempool, mempool->allocation_size, mempool->element_size, mempool->element_alignment);

	const unsigned int allocation_size = mempool->allocation_size;
	const unsigned int element_alignment = mempool->element_alignment;

	mm_memory_pool_slab_t* slab;

	for_each_slab_in_slabset (slab, slabset) {

		assert ( mm_physpageblock_length(slab) > 0 );

		unsigned char *const slab_base_vp = mm_physpageblock_virtual_address(slab);

		debug_printf_trace("Initializing slab %p (physaddr=%pa,ppn=%lu,blk_len=%u,virtaddr=%p,vpn=%lu) of slabset %p of memory pool ‘%s’ (%p) - Allocation Size: %'lu bytes (Element Size: %'lu bytes, Element Alignment: %'u-byte boundary)... ",
								 slab, mm_physpageblock_physical_address(slab), mm_physpageblock_ppn(slab), mm_physpageblock_length(slab),
								 mm_physpageblock_virtual_address(slab), mm_physpageblock_vpn(slab), slabset,
								 mm_mempool_name(mempool), mempool, allocation_size, mempool->element_size, element_alignment);

		/* ___________________________________________________________________________________________________________________
		 * Initialize the slab.
		 */

		__memory_pool_slab_header_t *const slab_header = (__memory_pool_slab_header_t *) slab_base_vp;

		if ( mempool->allocation_size < sizeof(void*) )
			* ((unsigned short *) &slab_header->header_size) = sizeof(__memory_pool_small_slab_header_t);
		else
			* ((unsigned short *) &slab_header->header_size) = sizeof(__memory_pool_normal_slab_header_t);

		assert ( __sys_PAGE_SIZE > slab_header->header_size );

		* ((unsigned int *) &slab_header->nr_elements_capacity) =
			(mm_physpageblock_length(slab) * __sys_PAGE_SIZE - slab_header->header_size) / mempool->allocation_size;

		slab_header->unallocated_element_pointer		  = align_pointer_up(slab_base_vp + slab_header->header_size, element_alignment);
		slab_header->free_element_pointer				  = NULL;
		* (memory_pool_t **) &slab_header->memory_pool = mempool;
		slab_header->page_descriptor						  = slab;
		slab_header->nr_free_elements						  = slab_header->nr_elements_capacity;

		assert ( slab_header->unallocated_element_pointer != NULL );
		assert ( is_pointer_aligned_to(slab_header->unallocated_element_pointer, element_alignment) );
		assert ( slab_header->nr_elements_capacity >= MEMPOOL_NR_MIN_ELEMENTS );

		debug_printf_trace("memory pool ‘%s’ (%p): The capacity of the mempool slab %p is %'lu elements for a total of %'zu bytes.",
								 mm_mempool_name(mempool), mempool, slab, slab_header->nr_elements_capacity, slab_header->nr_elements_capacity * mempool->element_size);

		debug_printf_trace("unallocated_element_pointer[cpuidx=%u](slab=%p,hdr=%p) = element_addr=%p,mempool=%p(‘%s’).",
								 cpuidx, slab, slab_header, slab_header->unallocated_element_pointer,
								 slab_header->memory_pool, mm_mempool_name(slab_header->memory_pool));

		assert ( is_pointer_aligned_to(slab_header->unallocated_element_pointer, mempool->element_alignment) );

#ifdef CONFIG_MM_MEMPOOL_COLLECT_STATISTICS
		atomic_counter_add(&__mm_percpu(mempool->statistics, cpuidx).nr_free_elements, slab_header->nr_free_elements);
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

#if defined(FUNCTION_TRACE) && defined(CONFIG_MM_MEMPOOL_COLLECT_STATISTICS)
		{
			unsigned long nr_total_free_elements = 0;
			atomic_counter_t nr_free_elements;
			cpuidx_t _cpuidx;

			/* Sum all the per-CPU free elements */
			for_each_percpu_instance(nr_free_elements, mempool->statistics, _cpuidx, nr_free_elements)
				nr_total_free_elements += atomic_counter_read(&nr_free_elements);

			debug_printf_trace("The total # of free elements in mempool ‘%s’ (%p) is %'lu.", mm_mempool_name(mempool), mempool, nr_total_free_elements);
		}
#endif /* FUNCTION_TRACE && CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

		switch ( allocation_size ) {

		case 1:
		case 2:
#if defined __ARCH_64BIT__
		case 4:
		case 6:
		case 7:
		case 5:
#endif /* __ARCH_64BIT__ */
		case 3:

		{	/* allocation_size < sizeof(void*) */

			assert ( slab_header->header_size == sizeof(__memory_pool_small_slab_header_t) );
			assert ( allocation_size < sizeof(void*) );
			assert ( (__sys_PAGE_SIZE / allocation_size) >= MEMPOOL_NR_MIN_ELEMENTS );

			__memory_pool_small_slab_header_t *const small_slab_header = (__memory_pool_small_slab_header_t *) slab_base_vp;

			__static_bitmap_init_len(&small_slab_header->free_elements_bitmap, slab_header->nr_elements_capacity);
			bitmap_clear_all_bits(&small_slab_header->free_elements_bitmap);

			assert ( bitmap_ffs(&small_slab_header->free_elements_bitmap) == bitmap_numofbits(&small_slab_header->free_elements_bitmap) );

#ifdef FUNCTION_TRACE
			__debug_printf_small_slab_bitmap((bitmap_t*)&small_slab_header->free_elements_bitmap, "small_slab_header->free_elements_bitmap");
#endif /* FUNCTION_TRACE */

			bitmap_set_nr_bits(&small_slab_header->free_elements_bitmap, 0, slab_header->nr_elements_capacity);

			assert ( bitmap_test_nr_bits_set(&small_slab_header->free_elements_bitmap, 0, slab_header->nr_elements_capacity) );
			assert ( bitmap_ffs(&small_slab_header->free_elements_bitmap) == 0 );

			break;
		}

		case sizeof(void*):
		default:

		{	/* allocation_size >= sizeof(void*) */

			assert ( slab_header->header_size == sizeof(__memory_pool_normal_slab_header_t) );
			assert ( allocation_size >= sizeof(void*) );
			assert ( (mm_physpageblock_length(slab) * __sys_PAGE_SIZE) >= allocation_size + round_size_up(sizeof(*slab_header), element_alignment) );
			assert ( ((mm_physpageblock_length(slab) * __sys_PAGE_SIZE) / allocation_size) >= MEMPOOL_NR_MIN_ELEMENTS );

			const size_t slab_block_end = mm_physpageblock_length(slab) * __sys_PAGE_SIZE;
			unsigned long offset = round_size_up(slab_header->header_size, element_alignment);
			ON_FUNCTION_TRACE (ON_DEBUG_VERBOSE (unsigned long last_offset = offset));

			assert ( slab_header->unallocated_element_pointer != NULL );
			assert ( is_pointer_aligned_to(slab_header->unallocated_element_pointer, element_alignment) );

			__memory_pool_element_t* element = slab_header->unallocated_element_pointer;
			__memory_pool_element_t* prev_element = NULL;

#if defined FUNCTION_TRACE && defined DEBUG_VERBOSE
			unsigned long idx = 0;
#endif /* FUNCTION_TRACE && DEBUG_VERBOSE */

			while ( (offset + allocation_size) <= slab_block_end ) {

				element->next = (__memory_pool_element_t *) ((unsigned char *) element + allocation_size);

				debugv_printf_trace("mempool ‘%s’ (%p): element(idx=%lu,offset:%lu,addr=%p)->next = element(offset:%lu,addr=%p).",
										  mm_mempool_name(mempool), mempool, idx, offset, element, offset + allocation_size, element->next);

				assert ( is_pointer_aligned_to(element, mempool->element_alignment) );
				assert ( is_pointer_aligned_to(element->next, mempool->element_alignment) );

				ON_FUNCTION_TRACE(ON_DEBUG_VERBOSE(last_offset = offset));

				prev_element = element;
				offset		+= allocation_size;
				element		 = element->next;

#if defined FUNCTION_TRACE && defined DEBUG_VERBOSE
				idx++;
#endif /* FUNCTION_TRACE && DEBUG_VERBOSE */

			} /* while */

			element = prev_element;
			element->next = NULL;

			debugv_printf_trace("mempool ‘%s’ (%p): element(offset:%lu,addr=%p)->next = element(offset:%lu,addr=%p).",
									  mm_mempool_name(mempool), mempool, last_offset, element, last_offset + allocation_size, element->next);

			assert ( element != NULL );
			assert ( is_pointer_aligned_to(element, mempool->element_alignment) );
			assert ( element->next == NULL );

		} } /* switch ( allocation_size) */

		reference_counter_init(mm_mempool_slab_refcounter(slab));

	} /* for_each_slab_in_slabset */

	function_postcondition_loop (
		for_each_slab_in_slabset (slab, slabset),
			reference_counter_read(mm_mempool_slab_refcounter(slab)) == 1 );

#if defined(FUNCTION_TRACE) && defined(CONFIG_MM_MEMPOOL_COLLECT_STATISTICS)
	{
		unsigned long nr_total_free_elements = 0;
		atomic_counter_t nr_free_elements;
		cpuidx_t _cpuidx;

		/* Sum all the per-CPU free elements */
		for_each_percpu_instance(nr_free_elements, mempool->statistics, _cpuidx, nr_free_elements)
			nr_total_free_elements += atomic_counter_read(&nr_free_elements);

		debug_printf_trace("Init completed: The total # of free elements in mempool ‘%s’ (%p) is %'lu.",
			mm_mempool_name(mempool), mempool, nr_total_free_elements);
	}
#endif /* FUNCTION_TRACE && CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */
}

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : delete_slab
 * Description   : Remove a slab from its associated freelist and release its page back to the physical page allocator.
 ***********************************************************************************************************************/

static void
delete_slab (mm_memory_pool_slab_t *const slab)
{
	debug_printf_function_trace("slab=%p", slab);

	function_precondition ( mm_physpageblock_is_valid(slab) );

	ON_DEBUG (__memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slab));

	function_precondition ( slab_header != NULL );
	function_precondition ( atomic_read(&slab_header->nr_free_elements) == slab_header->nr_elements_capacity );

	ON_DEBUG ( unsigned long refcounter = )
	reference_counter_decrement(mm_mempool_slab_refcounter(slab));
	ON_DEBUG ( function_precondition ( refcounter == 1 ) );

	ON_DEBUG ( refcounter = )
	reference_counter_decrement(mm_physpage_refcounter(slab));
	ON_DEBUG ( function_precondition ( refcounter == 3) );

	ON_DEBUG ( memory_pool_t *const mempool = slab_header->memory_pool );
	ON_DEBUG ( assert ( mempool != NULL ) );

#ifdef FUNCTION_TRACE
	debug_printf_trace("Releasing slab %p (unallocated_element_pointer=%p,free_element_pointer=%p,nr_free_elements=%'lu) of memory pool ‘%s’ (%p) back to physmemory zone ‘%s’ (%p)...",
							 slab, slab_header->unallocated_element_pointer, slab_header->free_element_pointer,
							 slab_header->nr_free_elements, mm_mempool_name(mempool), mempool, mm_physmemzone_name(mempool->physmemzone),
							 mempool->physmemzone);
#endif /* FUNCTION_TRACE */

	assert ( reference_counter_read(mm_physpageblock_refcounter(slab)) == 2 );
	assert ( reference_counter_read(mm_mempool_slab_refcounter(slab)) == 0 );

	function_postcondition ( atomic_read(&slab_header->nr_free_elements) == slab_header->nr_elements_capacity );

	remove_slab_from_freelist(slab);
	__physpage_free(slab);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_slab_to_freelist
 * Description   : Add a given @slab to the freelist between its @previous and @next slabs.
 *******************************************************************************************************/

static inline void
add_slab_to_freelist (mm_memory_pool_slab_t *const slab,
							 mm_physpage_pagelist_t *const previous, mm_physpage_pagelist_t *const next)
{
	function_precondition ( slab != NULL );
	function_precondition ( previous != NULL );
	function_precondition ( next != NULL );

	mm_physpage_pagelist_add(&slab->pagelist, previous, next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_slab_to_freelist_head
 * Description   : Add a given @slab to the head of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_slab_to_freelist_head (mm_memory_pool_slab_t *const slab, mm_memory_pool_freelist_t *const freelist,
									memory_pool_t *const mempool)
{
	debug_printf_function_trace("slab=%p,freelist=%p,mempool=%p", slab, freelist, mempool);

	function_precondition ( slab != NULL );
	function_precondition ( freelist != NULL );

	debug_printf_trace("Prepending the slab %p to the freelist %p of memory pool ‘%s’ (%p)... ",
							 slab, freelist, mm_mempool_name(mempool), mempool);

	add_slab_to_freelist(slab, &freelist->freelist.set, freelist->freelist.set.next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_slab_to_freelist_tail
 * Description   : Add a given @slab to the tail of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_slab_to_freelist_tail (mm_memory_pool_slab_t *const slab, mm_memory_pool_freelist_t *const freelist,
									memory_pool_t *const mempool)
{
	debug_printf_function_trace("slab=%p,freelist=%p,mempool=%p", slab, freelist, mempool);

	function_precondition ( slab != NULL );
	function_precondition ( freelist != NULL );

	debug_printf_trace("Appending the slab %p to the freelist %p of memory pool ‘%s’ (%p)... ",
							 slab, freelist, mm_mempool_name(mempool), mempool);

	add_slab_to_freelist(slab, freelist->freelist.set.previous, &freelist->freelist.set);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_slabset_to_freelist
 * Description   : Add a given @slabset to the freelist between its @previous and @next slabs.
 *******************************************************************************************************/

static inline void
add_slabset_to_freelist (mm_memory_pool_slabset_t *const slabset,
								 mm_physpage_pagelist_t *const previous, mm_physpage_pagelist_t *const next)
{
	debug_printf_function_trace("slabset=%p,previous=%p,next=%p", slabset, previous, next);

	function_precondition ( slabset != NULL );
	function_precondition ( previous != NULL );
	function_precondition ( next != NULL );

	mm_memory_pool_slab_t* slab, * slab_save;

	for_each_slab_in_slabset_mutable (slab, slab_save, slabset)
		mm_physpage_pagelist_add(&slab->pagelist, previous, next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_slabset_to_freelist_head
 * Description   : Add a given @slab to the head of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_slabset_to_freelist_head (mm_memory_pool_slabset_t *const slabset, mm_memory_pool_freelist_t *const freelist,
										memory_pool_t *const mempool)
{
	debug_printf_function_trace("slabset=%p,freelist=%p,mempool=%p", slabset, freelist, mempool);

	function_precondition ( slabset != NULL );
	function_precondition ( freelist != NULL );

	debug_printf_trace("Prepending the slabset %p to the freelist %p of memory pool ‘%s’ (%p)... ",
							 slabset, freelist, mm_mempool_name(mempool), mempool);

	add_slabset_to_freelist(slabset, &freelist->freelist.set, freelist->freelist.set.next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_slabset_to_freelist_tail
 * Description   : Add a given @slab to the tail of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_slabset_to_freelist_tail (mm_memory_pool_slabset_t *const slabset, mm_memory_pool_freelist_t *const freelist,
										memory_pool_t *const mempool)
{
	debug_printf_function_trace("slabset=%p,freelist=%p,mempool=%p", slabset, freelist, mempool);

	function_precondition ( slabset != NULL );
	function_precondition ( freelist != NULL );

	debug_printf_trace("Appending the slabset %p to the freelist %p of memory pool ‘%s’ (%p)... ",
							 slabset, freelist, mm_mempool_name(mempool), mempool);

	add_slabset_to_freelist(slabset, freelist->freelist.set.previous, &freelist->freelist.set);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : get_slab_header_from_slab_descriptor
 * Description   : Return the slab header of a slab associated with a memory pool element @p.
 *******************************************************************************************************/

static inline __memory_pool_slab_header_t *
get_slab_header_from_slab_descriptor (const mm_memory_pool_slab_t *const slab, const memory_pool_t *const mempool)
{
	debug_printf_function_trace("slab=%p,mempool=%p", slab, mempool);

	function_precondition ( slab != NULL );
	function_precondition ( (mempool != NULL && mm_physpage_is_in_physmemzone(slab, mempool->physmemzone)) || mempool == NULL );

	const mm_physpage_t *const slabhdr_pageblock = &slab[-slab->pageblock_index];

	assert ( mm_physpage_is_valid(slabhdr_pageblock) );
	assert ( mm_physpage_is_blkhead(slabhdr_pageblock) );
	assert ( !mm_physpage_is_free(slabhdr_pageblock) );
	assert ( reference_counter_read(mm_physpage_refcounter(slabhdr_pageblock)) >= 3 );
	assert ( reference_counter_read(mm_mempool_slab_refcounter(slabhdr_pageblock)) >= 1 );
	assert ( mm_physpage_ppn(slabhdr_pageblock) + slab->pageblock_index == mm_physpage_ppn(slab) );
	assert ( mm_physpage_physmemzone(slabhdr_pageblock) == mm_physpage_physmemzone(slab) );

	const __memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slabhdr_pageblock);

	function_postcondition ( slab_header != NULL);
	function_postcondition ( (mempool != NULL && slab_header->memory_pool == mempool) || mempool == NULL );

	debug_printf_trace("slab_header=%p::[unallocated_element_pointer=%p, free_element_pointer=%p, nr_elements_capacity=%'lu, nr_free_elements=%'lu, page_descriptor=%p, memory_pool=%p(‘%s’)]",
							 slab_header, slab_header->unallocated_element_pointer, slab_header->nr_elements_capacity, slab_header->free_element_pointer,
							 slab_header->nr_free_elements, slab_header->page_descriptor, slab_header->memory_pool, mm_mempool_name(slab_header->memory_pool));

	return (__memory_pool_slab_header_t *) slab_header;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : get_slab_header_from_pointer
 * Description   : Return the slab header of a slab associated with a memory pool element @p.
 *******************************************************************************************************/

static inline __memory_pool_slab_header_t *
get_slab_header_from_pointer (const void* pointer, const memory_pool_t *const mempool)
{
	debug_printf_function_trace("pointer=%p,mempool=%p", pointer, mempool);
	function_precondition ( pointer != NULL );
	return get_slab_header_from_slab_descriptor(mm_physpage_descriptor_of_virtual_address(__sys_current_addrspace, pointer), mempool);
}

#if 0

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : move_slab_to_freelist_head
 * Description    : Move a @slab to the correct (according to the policy, also see - function `select_freelist')
 *                  freelist of the memory pool @mempool at the head of that list.
 ******************************************************************************************************************/

static void
move_slab_to_freelist_head (mm_memory_pool_slab_t *const slab, memory_pool_t *const mempool)
{
	debug_printf_function_trace("slab=%p,mempool=%p", slab, mempool);

	function_precondition ( slab != NULL );
	function_precondition ( mempool != NULL );
	function_precondition ( mempool->physmemzone != NULL );

	__memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slab);
	assert ( slab_header != NULL );

	ON_DEBUG ( function_precondition ( slab_header->memory_pool == mempool ) );
	ON_DEBUG ( function_precondition ( slab_header->page_descriptor != NULL ) );
	ON_DEBUG ( function_precondition ( atomic_read(&slab_header->nr_free_elements) <= slab_header->nr_elements_capacity ) );

	mm_memory_pool_freelist_t *const freelist = select_freelist(slab, mempool);
	assert ( freelist != NULL );

	remove_slab_from_freelist(slab);
	add_slab_to_freelist_head(slab, freelist, mempool);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : move_slab_to_freelist_tail
 * Description    : Move a @slab to the correct (according to the policy, also see - function `select_freelist')
 *                  freelist of the memory pool @mempool at the end of that list.
 ******************************************************************************************************************/

static void
move_slab_to_freelist_tail (mm_memory_pool_slab_t *const slab, memory_pool_t *const mempool)
{
	debug_printf_function_trace("slab=%p,mempool=%p", slab, mempool);

	function_precondition ( slab != NULL );
	function_precondition ( mempool != NULL );
	function_precondition ( mempool->physmemzone != NULL );

	__memory_pool_slab_header_t *const slab_header = mm_physpageblock_virtual_address(slab);

	ON_DEBUG ( function_precondition ( slab_header->memory_pool == mempool ) );
	ON_DEBUG ( function_precondition ( slab_header->page_descriptor != NULL ) );
	ON_DEBUG ( function_precondition ( atomic_read(&slab_header->nr_free_elements) <= slab_header->nr_elements_capacity ) );

	mm_memory_pool_freelist_t *const freelist = select_freelist(slab, mempool); assert ( freelist != NULL );

	remove_slab_from_freelist(slab);
	add_slab_to_freelist_tail(slab, freelist, mempool);
}

#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_head_slab
 * Description   : Return the slab that is at the head of freelist @freelist.
 *******************************************************************************************************/

static inline mm_memory_pool_slab_t *
freelist_head_slab (const mm_memory_pool_freelist_t *const freelist)
{
	function_precondition ( freelist != NULL );
	return freelist_is_empty(freelist) ? NULL : mm_physpage_pagelist_head(&freelist->freelist.set, pagelist);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_tail_slab
 * Description   : Return the slab that is at the head of freelist @freelist.
 *******************************************************************************************************/

static inline mm_memory_pool_slab_t *
freelist_tail_slab (const mm_memory_pool_freelist_t *const freelist)
{
	function_precondition ( freelist != NULL );
	return freelist_is_empty(freelist) ? NULL : mm_physpage_pagelist_tail(&freelist->freelist.set, pagelist);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_is_empty
 * Description   : Check whether or not the given freelist @freelist is empty.
 *******************************************************************************************************/

static inline bool
freelist_is_empty(const mm_memory_pool_freelist_t* freelist)
{
	function_precondition ( freelist != NULL );
	return freelist->freelist.set.next == &freelist->freelist.set;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : remove_slab_from_freelist / __remove_slab_from_freelist
 * Description   : Remove a given @slab from its associated freelist.
 *******************************************************************************************************/

static inline void
remove_slab_from_freelist (mm_memory_pool_slab_t *const slab)
{
	function_precondition ( mm_physpageblock_is_valid(slab) );
	function_precondition ( reference_counter_read(mm_physpageblock_refcounter(slab)) >= 2 );
	function_precondition ( reference_counter_read(mm_mempool_slab_refcounter(slab)) > 0 );
	mm_physpage_pagelist_remove(&slab->pagelist);
}

#if 0
static inline void
__remove_slab_from_freelist (mm_memory_pool_slab_t *const slab)
{
	function_precondition ( mm_physpageblock_is_valid(slab) );
	function_precondition ( reference_counter_read(mm_physpageblock_refcounter(slab)) >= 2 );
	function_precondition ( reference_counter_read(mm_mempool_slab_refcounter(slab)) > 0 );
	__mm_physpage_pagelist_remove(&slab->pagelist);
}
#endif

#ifdef FUNCTION_TRACE
static inline void
__debug_printf_small_slab_bitmap(const bitmap_t* bitmap, const char* varname)
{
	extern int printf(const char* fmt,...);
   printf("%20s (%'lu bits | size %u bytes): 0x", varname, bitmap->bitlen, bitmap_sizeof(bitmap));
   for_each_long_in_bitmap(bitmap, chunk) {
		printf("%.*lx_", sizeof(long) * 2, chunk);
   }
   printf("\b \b.\n");
}
#endif /* FUNCTION_TRACE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_constructor (memory_pools_cache_t::constructor)
 * Description   : This is the constructor function for the class memory_pools_cache_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the memory_pool_t class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed memory_pool.
 *                 @parent - The parent of the constructed memory_pool or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the memory_pool.
 * Return        : A pointer to the newly initialized memory_pool.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed memory_pools_cache, therefore the memory for the memory_pools_cache (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
memory_pools_cache_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );

	memory_pools_cache_t *const self_memory_pools_cache = self;

	const __oca_memory_pools_cache_construction_arguments_t *const mpcca =
		(__oca_memory_pools_cache_construction_arguments_t *) vargs;

	physical_memory_zone_t *const physmemzone			= mpcca->physical_memory_zone;
	const memory_allocator_t *const memalloc			= mpcca->memory_allocator;
	const mm_memory_pool_descriptor_t* mempool_desc	= mpcca->memory_pool_descriptor;
	unsigned int nr_mempool_descs							= mpcca->nr_mempool_descriptors;
	memory_pool_t *const prealloc_mempools				= mpcca->preallocated_memory_pools;

	/* construction of the memory_pool's part of the object */
	status_t status =
		memory_pools_cache_init (self_memory_pools_cache, physmemzone, memalloc, mempool_desc,
										 nr_mempool_descs, prealloc_mempools);

	if ( statusp != NULL )
		*statusp = status;

	if ( unlikely ( status != SUCCESS ) )
		return NULL;

	return self_memory_pools_cache;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_destructor (memory_pools_cache_t::destructor)
 * Description   : This is the destructor function for the class memory_pools_cache_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the memory_pools_cache class to be destroyed.
 *******************************************************************************************************/

static void
memory_pools_cache_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(object*,self) != &_MemoryPoolsCacheClass_ );

	memory_pools_cache_t *const mempools_cache = dynamic_cast(memory_pools_cache_t,__class_MemoryPoolsCache,self);
	memory_pools_cache_deinit (mempools_cache);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_constructor (memory_pool_t::constructor)
 * Description   : This is the constructor function for the class memory_pool_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the memory_pool_t class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed memory_pool.
 *                 @parent - The parent of the constructed memory_pool or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the memory_pool.
 * Return        : A pointer to the newly initialized memory_pool.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed memory_pools, therefore the memory for the memory_pool (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
memory_pool_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );

	memory_pool_t *const self_memory_pool = self;

	const __oca_memory_pool_construction_arguments_t *const mpca =
		(__oca_memory_pool_construction_arguments_t *) vargs;

	physical_memory_zone_t *const physmemzone	= mpca->physical_memory_zone;
	const memory_allocator_t *const memalloc	= mpca->memory_allocator;
	const unsigned int element_size				= mpca->element_size;
	const unsigned int element_alignment		= mpca->element_alignment;
	const unsigned long nr_min_elements			= mpca->nr_minimum_elements;

	/* construction of the memory_pool's part of the object */
	status_t status =
		memory_pool_init (self_memory_pool, physmemzone, memalloc,
								element_size, element_alignment, nr_min_elements);

	if ( statusp != NULL )
		*statusp = status;

	if ( unlikely ( status != SUCCESS ) )
		return NULL;

	return self_memory_pool;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_destructor (memory_pool_t::destructor)
 * Description   : This is the destructor function for the class memory_pool_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the memory_pool class to be destroyed.
 *******************************************************************************************************/

static void
memory_pool_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(object*,self) != &_MemoryPoolClass_ );

	memory_pool_t *const mempool = dynamic_cast(memory_pool_t,__class_MemoryPool,self);
	memory_pool_deinit (mempool);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
