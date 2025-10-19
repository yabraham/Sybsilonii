
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_memory_pool_allocator.h                                    **
 **  Description: This is the header file of the memory pool allocator and cache.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The memory pool is a memory allocator that allows dynamically sized memory areas to be allo- **
 *   cated from a designated memory region. The memory areas in a memory pool are of specific fi- **
 **  xed size, thereby reducing the amount of external fragmented memory.                         **
 **                                                                                               **
 **  The memory pool is comprise a linked list of physical pages. Each page contains a control    **
 **  header at the beginning of the page (at offset 0) and in turn comprise several blocks of     **
 **  fixed size where memory allocation requests are services from.                               **
 **    ________________________________________          ______________________________________   **
 **   /                                        \        /                                      \  **
 **   |            Physical Page 0             |       |            Physical Page N             | **
 **   |          ______   ______       ______  |  <--  |          ______   ______       ______  | **
 **   | ####### |      | |      |     |      | |  -->  | ####### |      | |      |     |      | | **
 **   | # Hdr # | Blk0 | | Blk1 | ... | BlkN | |       | # Hdr # | Blk0 | | Blk1 | ... | BlkN | | **
 **   | ####### |______| |______|     |______| |       | ####### |______| |______|     |______| | **
 **   |                            ^           |       |                            ^           | **
 **   |         free_element_pointer           |       |         free_element_pointer           | **
 **   \________________________________________/       \________________________________________/ **
 **                                                                                               **
 **  The memory pool cache is a memory allocator that wrap several memory pools of fixed sizes in **
 **  order to service allocation requests of different sizes. It works by directing allocation    **
 **  requests to the appropriate memory pool whose block size best matches the original size that **
 **  is needed.                                                                                   **
 **                                                                                               **
 **      active_slab --------------------------------------------\                                **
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
#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_POOL_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_POOL_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/address_space.h>
#include <memory_allocator.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __mempool_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the memory pool alignment (__mempool_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mempool_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __mempool_Alignment */

#ifndef __mempools_cache_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the memory pools cache alignment (__mempools_cache_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mempools_cache_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __mempools_cache_Alignment */

#ifndef __mempool_freelist_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the memory pools cache alignment (__mempool_freelist_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mempool_freelist_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __mempool_freelist_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef mm_physpage_t			mm_memory_pool_slab_t;
typedef mm_physpage_pageset_t	mm_memory_pool_slabset_t;

typedef struct physical_memory_zone		physical_memory_zone_t;
typedef struct memory_pool					memory_pool_t;
typedef struct memory_pool_slab_header	memory_pool_slab_header_t;

typedef struct mm_memory_pool_freelist {
	mm_physpage_pageset_t	__mempool_freelist_Alignment	freelist;
} mm_memory_pool_freelist_t;

typedef struct mm_memory_pool_descriptor {
	const char		*	name;
	unsigned int		size;
	unsigned int		alignment;
	unsigned long		nr_minimum_elements;
} mm_memory_pool_descriptor_t;

#define mm_mempooldesc_name(mempooldesc)					((mempool_desc)->name)
#define mm_mempooldesc_size(mempooldesc)					((mempool_desc)->size)
#define mm_mempooldesc_alignment(mempooldesc)			((mempool_desc)->alignment)
#define mm_mempooldesc_nr_min_elements(mempooldesc)	((mempool_desc)->nr_min_elements)

/*
 * structure memory_pools_cache - A generic memory allocator
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: The memory pools cache provides a generic memory allocations services to kernel by
 *              directing allocation requests to a memory pool based on the size requirement of the
 *              allocation request.
 * PARAMETERS:
 * @address_space: The address space that is associated with the page.
 * @refcounter: The number of active references to the object.
 * @construct: Method that is called to initialize the page.
 * @destruct: Method that is called before the page is returned back to the system.
 *
 */

typedef struct memory_pools_cache {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __mempools_cache_Alignment	_baseclass_;		/* memory_pools_cache : object (memory_pools_cache is an object) */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	physical_memory_zone_t		*	physmemzone;				/* The associated physical memory zone. */
	memory_pool_t					*	memory_pools;				/* Array of the associated (fixed size) memory pools. */
	unsigned int						nr_memory_pools;			/* The number of memory pools in this cache. */

	const memory_allocator_t	*	memory_allocator;		/* the memory allocator used to allocate memory for
																			data structures and the metadata. */
	/* Associative table of size to the memory pool (mapping of size to the minimum memory pool) */
	struct {
		mm_physpage_t			*	backend_page_descriptor;
		const unsigned char	*	table;
	} index_lookup;

	const mm_memory_pool_descriptor_t	*	descriptors;				/* The memory pools configuration of the cache. */
	unsigned int									nr_descriptors;			/* The number of descriptors in @descriptors table. */

	bool	can_merge_allocations;	/* Whether or not small elements can be merged to satisfy
											 * allocation requests of larger elements. */

#if defined(CONFIG_MM_MEMPOOL_CACHE_COLLECT_STATISTICS)
	/* Statistics */
	__define_static_percpu_variable(struct {
		atomic_counter_t	nr_allocated_elements;			/* Total number of allocated (used) elements. */
		atomic_counter_t	nr_free_elements;					/* Total number of free (allocatable) elements. */
		atomic_counter_t	nr_successful_allocations;		/* Number of times allocation requests were satisfied. */
		atomic_counter_t	nr_failed_allocations;			/* Number of times requested could not be satisifed. */
	}) statistics;
#endif /* CONFIG_MM_MEMPOOL_CACHE_COLLECT_STATISTICS */

} memory_pools_cache_t;

#define __mm_to_memory_pools_cache(_obj) (upcast(memory_pools_cache_t,__class_MemoryPoolsCache,(_obj)))
#define __mm_is_memory_pools_cache(_obj) (dynamic_cast(memory_pools_cache_t,__class_MemoryPoolsCache,(_obj)) != NULL)

/*
 * structure ‘__oca_memory_pools_cache_construction_arguments’ -
 *   Arguments passed to the general memory pools_cache's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_memory_pools_cache_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	physical_memory_zone_t						*	physical_memory_zone;
	const memory_allocator_t					*	memory_allocator;
	const mm_memory_pool_descriptor_t		*	memory_pool_descriptor;
	unsigned int										nr_mempool_descriptors;
	memory_pool_t									*	preallocated_memory_pools;
} __oca_memory_pools_cache_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_MemoryPoolsCache;
/* --------------------------------------------------------------------------------------------------- */

#define mm_mempoolcache_name(mempool_cache)						(object_name(mempool_cache))
#define mm_mempoolcache_physmemzone(mempool_cache)				((mempool_cache)->physmemzone)
#define mm_mempoolcache_pools(mempool_cache)						((mempool_cache)->memory_pools)
#define mm_mempoolcache_nr_pools(mempool_cache)					((mempool_cache)->nr_memory_pools)
#define mm_mempoolcache_index_lookup_table(mempool_cache)	((mempool_cache)->index_lookup.table)
#define mm_mempoolcache_index_lookup_page(mempool_cache)		((mempool_cache)->index_lookup.backend_page_descriptor)
#define mm_mempoolcache_descriptors(mempool_cache)				((mempool_cache)->descriptors)
#define mm_mempoolcache_nr_descriptors(mempool_cache)			((mempool_cache)->nr_descriptors)

typedef struct __memory_pool_element __memory_pool_element_t;

/*
 * structure memory_pool - Allocatable collection of fixed-size memory blocks.
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: The memory pool provides memory allocation services of fixed-size memory blocks.
 * PARAMETERS:
 * @address_space: The address space that is associated with the page.
 * @refcounter: The number of active references to the object.
 * @construct: Method that is called to initialize the page.
 * @destruct: Method that is called before the page is returned back to the system.
 *
 */

typedef struct memory_pool {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __mempool_Alignment	_baseclass_;		/* memory_pool : object (memory_pool is an object) */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	/* The slab from which memory allocations are actively serviced from. */
	__define_static_percpu_variable(mm_memory_pool_slab_t*) mp_active_slab;

	mm_memory_pool_freelist_t	mpfl_Slabs_full;				/* Slabs which are completely full (no free elements). */
	mm_memory_pool_freelist_t	mpfl_Slabs_partial_Q25P;	/* Slabs consisting between 0% and 25% free elements. */
	mm_memory_pool_freelist_t	mpfl_Slabs_partial_Q50P;	/* Slabs consisting between 25% and 50% free elements. */
	mm_memory_pool_freelist_t	mpfl_Slabs_partial_Q75P;	/* Slabs consisting between 50% and 75% free elements. */
	mm_memory_pool_freelist_t	mpfl_Slabs_empty;				/* Slabs that are almost completely free (between 75% and 100% free elements). */

	physical_memory_zone_t		*	physmemzone;	/* The associated physical memory zone from which slabs (pageblocks) are
																 * allocated from and released to. */

	const memory_allocator_t	*	memory_allocator;		/* the memory allocator used to allocate memory for
																			data structures and the metadata. */

	const unsigned int	element_size;					/* the size in bytes of each element in the pool. */
	const unsigned int	element_alignment;			/* the address alignment requirement of each element in the pool. */
	const unsigned int	allocation_size;				/* the actual allocation size considering alignment (@element_alignment). */
	const unsigned int	slab_pageblk_length;			/* The number of pageblocks (contiguous pages) that comprise a single slab. */
	unsigned long			nr_minimum_elements;			/* the number of free elements to keep around for quick allocations. */

   /* statistics
	 * ------------------------------------------------------------------------------------- */

#if defined(CONFIG_MM_MEMPOOL_COLLECT_STATISTICS)
	/* Statistics */
	__define_static_percpu_variable(struct {
		atomic_counter_t	nr_allocated_elements;			/* Total number of allocated (used) elements. */
		atomic_counter_t	nr_free_elements;					/* Total number of free (allocatable) elements. */
		atomic_counter_t	nr_successful_allocations;		/* Number of times allocation requests were satisfied. */
		atomic_counter_t	nr_failed_allocations;			/* Number of times requested could not be satisifed. */
	}) statistics;
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

} memory_pool_t;

#define __mm_to_memory_pool(_obj) (upcast(memory_pool_t,__class_MemoryPool,(_obj)))
#define __mm_is_memory_pool(_obj) (dynamic_cast(memory_pool_t,__class_MemoryPool,(_obj)) != NULL)

/*
 * structure ‘__oca_memory_pool_construction_arguments’ -
 *   Arguments passed to the general memory pool's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_memory_pool_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	physical_memory_zone_t						*	physical_memory_zone;
	const memory_allocator_t					*	memory_allocator;
	unsigned int										element_size;
	unsigned int										element_alignment;
	unsigned long										nr_minimum_elements;
} __oca_memory_pool_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_MemoryPool;
/* --------------------------------------------------------------------------------------------------- */

#define mm_mempool_name(mempool)							(object_name(mempool))
#define mm_mempool_physmemzone(mempool)				((mempool)->physmemzone)
#define mm_mempool_virtmemzone(mempool)				((mempool)->virtmemzone)
#define mm_mempool_freelist_full(mempool)				((mempool)->mpfl_Slabs_full)
#define mm_mempool_freelist_partial_Q25P(mempool)	((mempool)->mpfl_Slabs_partial_Q25P)
#define mm_mempool_freelist_partial_Q50P(mempool)	((mempool)->mpfl_Slabs_partial_Q50P)
#define mm_mempool_freelist_partial_Q75P(mempool)	((mempool)->mpfl_Slabs_partial_Q75P)
#define mm_mempool_freelist_partial(mempool)			((mempool)->mpfl_Slabs_partial)
#define mm_mempool_freelist_empty(mempool)			((mempool)->mpfl_Slabs_empty)
#define mm_mempool_active_slab(mempool,cpuidx)		__mm_percpu((mempool)->mp_active_slab, (cpuidx))
#define mm_mempool_element_size(mempool)				((mempool)->element_size)
#define mm_mempool_element_alignment(mempool)		((mempool)->element_alignment)
#define mm_mempool_nr_minimum_elements(mempool)		((mempool)->nr_minimum_elements)
#if defined(CONFIG_MM_MEMPOOL_COLLECT_STATISTICS)
#	define mm_mempool_nr_free_elements(mempool)		((mempool)->nr_free_elements)
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static inline memory_pool_t* mm_get_memory_pool_by_size (memory_pools_cache_t *const mempool_cache, size_t size);

#define mm_mempool_slab_blklevel(pageblk)		mm_physpage_blklevel(pageblk)
#define mm_mempool_slab_freelist(pageblk)		mm_physpage_freelist(pageblk)
#define mm_mempool_slab_page_index(pageblk)	mm_physpage_block_index(pageblk)
#define mm_mempool_slab_pagelist(pageblk)		mm_physpage_pagelist(pageblk)
#define mm_mempool_slab_refcounter(pageblk)	(&((pageblk)->pagelist.refcounter))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //  Memory Pools Cache                                                                             //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_create
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a memory pools cache @mempool_cache named @name that allocates defined
 *                 sized allocations from the physical memory zone @physmemzone.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mempool_desc     - The description of the sizes of each memory pool in the cache.
 *                 @nr_mempool_descs - The number of descriptors pointed to by @mempool_desc.
 *******************************************************************************************************/

static inline status_t memory_pools_cache_create
	(memory_pools_cache_t* mempool_cache, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name,
	 const mm_memory_pool_descriptor_t* mempool_desc, unsigned int nr_mempool_descs);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a memory pools cache @mempool_cache named @name.
 *******************************************************************************************************/

static inline status_t memory_pools_cache_initialize
	(memory_pools_cache_t* mempool_cache, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name,
	 const mm_memory_pool_descriptor_t* mempool_desc, unsigned int nr_mempool_descs);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_initialize_bootstrap
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a memory pools cache @mempool_cache named @name using the preallocated
 *                 memory pools @preallocated_mempools during bootstrap when no memory pool is available
 *                 to allocate the required memory for the pools themselves.
 *******************************************************************************************************/

static inline status_t memory_pools_cache_initialize_bootstrap
	(memory_pools_cache_t* mempool_cache, physical_memory_zone_t* physmemzone, const char* name,
	 const mm_memory_pool_descriptor_t* mempool_desc, unsigned int nr_mempool_descs, memory_pool_t* preallocated_mempools);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_prime_default / memory_pools_cache_prime
 * -----------------------------------------------------------------------------------------------------
 * Description   : Prime the memory pool cache @mempool_cache by allocating its memory pools for size
 *                 @size in the anticipation for future allocation requestes and thus reduce the latency
 *                 that occur during initial set up of the cache when allocations are first requested.
 *******************************************************************************************************/

static inline status_t memory_pools_cache_prime_default (memory_pools_cache_t* mempool_cache);
static inline status_t memory_pools_cache_prime (memory_pools_cache_t* mempool_cache, unsigned long nr_elements);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_prime_size / memory_pools_cache_prime_size_wmin
 * -----------------------------------------------------------------------------------------------------
 * Description   : Same as the memory_pools_cache_prime and memory_pools_cache_prime_wmin pair but for
 *                 specific pool selected by size @size.
 *******************************************************************************************************/

static inline status_t memory_pools_cache_prime_size_default (memory_pools_cache_t* mempool_cache, size_t size);
static inline status_t memory_pools_cache_prime_size (memory_pools_cache_t* mempool_cache, size_t size, unsigned long nr_elements);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_drain
 * -----------------------------------------------------------------------------------------------------
 * Description   : Drain the memory pools cache by releasing all the empty freelist's slabs back to the
 *                 physical memory zone associated with the memory pools cache @mempool_cache.
 *******************************************************************************************************/

static inline status_t memory_pools_cache_drain (memory_pools_cache_t* mempool_cache);
static inline status_t memory_pools_cache_drain_size (memory_pools_cache_t* mempool_cache, size_t size);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : memory_pools_cache_delete
 * --------------------------------------------------------------------------------------------------------------
 * Description   : Destroy a memory pools cache @mempool_cache that was created by `memory_pools_cache_create'
 *                 and release all associated resources back to the system.
 ****************************************************************************************************************/

static inline void memory_pools_cache_delete (memory_pools_cache_t* mempool_cache);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_allocate / memory_pools_cache_zallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the kernel's virtual memory store and
 *                 clear its content to zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size - The required size of the memory.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* memory_pools_cache_allocate (memory_pools_cache_t* mempool_cache, size_t size);
static inline void* memory_pools_cache_zallocate (memory_pools_cache_t* mempool_cache, size_t size);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_allocate_aligned / memory_pools_cache_zallocate_aligned
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the memory pools cache @mempool_cache
 *                 that is aligned according to alignment specification @align (that may be different
 *                 than the default alignment of the chosen memory pool) and clear its content to
 *                 zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size  - The required size of the memory.
 *               : @align - The alignment requirement of the block of memory requested.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* memory_pools_cache_allocate_aligned (memory_pools_cache_t* mempool_cache, size_t size, unsigned int alignment);
static inline void* memory_pools_cache_zallocate_aligned (memory_pools_cache_t* mempool_cache, size_t size, unsigned int alignment);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_allocate_bulk / memory_pools_cache_zallocate_bulk
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several elements from the memory pool @mempool and optionally clear its
 *                 content in case of memory_pools_cache_zallocate_bulk.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @elements_vector - An array that will receive the elements allocated from the pool.
 *                 @nr              - The number of elements to allocate (must less than or equal to
 *                                    the capacity of @elements_vector).
 * Return        : An array of elements pointing to the allocated memory or NULL if the request could
 *                 not be satisfied
 *******************************************************************************************************/

extern unsigned long memory_pools_cache_allocate_bulk
	(memory_pools_cache_t* mempool, size_t size, void ** elements_vector, unsigned long nr);

static inline unsigned long memory_pools_cache_zallocate_bulk
	(memory_pools_cache_t* mempool, size_t size, void ** elements_vector, unsigned long nr);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : memory_pools_cache_reallocate
 * ----------------------------------------------------------------------------------------------------------
 * Description   : This function changes the size of the memory area pointed to by @p to @new_size bytes.
 *                 The contents will be unchanged in the range from the start of the area up to the minimum
 *                 of the old and new sizes.  If @new_size is larger than the old size, the added memory
 *                 will not be initialized.  If @p is NULL, then the call is equivalent to
 *                    memory_pools_cache_allocate(size),
 *                 for all values of size; if size is equal to zero, and @p is not NULL, then the call is
 *                 equivalent to memory_pools_cache_free(p).
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @p        - The allocated memory area to increase or decrease.
 *                 @new_size - The new size of the memory.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ************************************************************************************************************/

extern void* memory_pools_cache_reallocate (memory_pools_cache_t* mempool_cache, void* p, size_t new_size);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_free
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by mempool_allocate, mempool_zallocate
 *                 or mempool_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p - The memory to be released back to the system.
 * Return        : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes         :
 *******************************************************************************************************/

extern void memory_pools_cache_free (memory_pools_cache_t* mempool_cache, void* p);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //  Memory Pool Allocator                                                                          //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_create
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate and initialize a memory pool @mempool named @name with memory allocation
 *                 from physical memory zone @physmemzone.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mempool_desc - The description of the sizes of each memory pool in the cache.
 *                 @nr_mempool_descs - The number of descriptors pointed to by @mempool_desc.
 *******************************************************************************************************/

static inline status_t memory_pool_create
	(memory_pool_t* mempool, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name,
	 unsigned int element_size, unsigned int element_alignment, unsigned long nr_min_elems);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a memory pool @mempool named @name with allocation unit of @element_size
 *                 bytes and address alignment of @element_alignment with at least @nr_min_elements
 *                 free elements to keep at all times as much as it is possible.
 *******************************************************************************************************/

static inline status_t memory_pool_initialize
	(memory_pool_t* mempool, memory_pools_cache_t*, physical_memory_zone_t* physmemzone, const memory_allocator_t* A,
	 const char* name, unsigned int element_size, unsigned int element_alignment, unsigned long nr_min_elements);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : memory_pool_delete
 * --------------------------------------------------------------------------------------------------------
 * Description   : Destroy a memory pool @mempool and release all associated resources back to the system.
 **********************************************************************************************************/

static inline void memory_pool_delete (memory_pool_t* mempool);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_prime / memory_pool_prime_default
 * -----------------------------------------------------------------------------------------------------
 * Description   : Prime the memory pool @mempoole by allocating its memory pools for @nr_elements
 *                 elements in the anticipation for future allocation requestes and thus reduce the
 *                 latency that occur during initial set up of the cache when allocations are first
 *                 requested.
 *******************************************************************************************************/

extern status_t memory_pool_prime (memory_pool_t* mempool, unsigned long nr_elements);
static inline status_t memory_pool_prime_default (memory_pool_t* mempool);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_drain
 * -----------------------------------------------------------------------------------------------------
 * Description   : Drain the memory pool by releasing all the empty freelist's slabs back to the
 *                 physical memory zone associated with the memory pool @mempool.
 *******************************************************************************************************/

extern status_t memory_pool_drain (memory_pool_t* mempool);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate / memory_pool_zallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the kernel's virtual memory store and
 *                 clear its content to zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size - The required size of the memory.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

static inline void* memory_pool_allocate (memory_pool_t* mempool);
static inline void* memory_pool_zallocate (memory_pool_t* mempool);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_aligned / memory_pool_zallocate_aligned
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the memory pool @mempool that is aligned
 *                 according to alignment specification @align (that may be different than the default
 *                 element alignment of the pool) and clear its content to zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size  - The required size of the memory.
 *               : @align - The required alignment requirement of the block of memory requested.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* memory_pool_allocate_aligned (memory_pool_t* mempool, unsigned int alignment);
static inline void* memory_pool_zallocate_aligned (memory_pool_t* mempool, unsigned int alignment);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_bulk / memory_pool_zallocate_bulk
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several elements from the memory pool @mempool and optionally clear its
 *                 content in case of memory_pool_zallocate_bulk.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @elements_vector - An array that will receive the elements allocated from the pool.
 *                 @nr              - The number of elements to allocate (must less than or equal to
 *                                    the capacity of @elements_vector).
 * Return        : An array of elements pointing to the allocated memory or NULL if the request could
 *                 not be satisfied
 *******************************************************************************************************/

extern unsigned long memory_pool_allocate_bulk (memory_pool_t* mempool, void ** elements_vector, unsigned long nr);
static inline unsigned long memory_pool_zallocate_bulk (memory_pool_t* mempool, void ** elements_vector, unsigned long nr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_contiguous / memory_pool_zallocate_contiguous
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several elements from the memory pool @mempool that adjacent to each other
 *                 (in other words form a contiguous block of memory).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @nr - The number of elements to allocate (total size = mempool->element_size * nr)
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* memory_pool_allocate_contiguous (memory_pool_t* mempool, unsigned long nr);
static inline void* memory_pool_zallocate_contiguous (memory_pool_t* mempool, unsigned long nr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pool_allocate_contiguous_aligned / memory_pool_zallocate_contiguous_aligned
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several elements from the memory pool @mempool that adjacent to each other
 *                 (in other words form a contiguous block of memory). The allocated block should be
 *                 aligned at @align boundary.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @nr    - The number of elements to allocate (total size = mempool->element_size * nr)
 *               : @align - The required alignment of the block to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* memory_pool_allocate_contiguous_aligned (memory_pool_t* mempool, unsigned long nr, unsigned int alignment);
static inline void* memory_pool_zallocate_contiguous_aligned (memory_pool_t* mempool, unsigned long nr, unsigned int alignment);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : memory_pool_free
 * --------------------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by memory_pool_allocate, memory_pool_zallocate
 *                 or memory_pool_reallocate functions and return it back to the system, making it available to
 *                 other parts in the kernel.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @p - The memory to be released back to the system.
 * Return        : None.
 *****************************************************************************************************************/

extern void memory_pool_free (memory_pool_t* mempool, void *p);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : memory_pool_free_bulk
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by memory_pool_allocate_bulk, memory_pool_zallocate_bulk
 *                 or memory_pool_reallocate functions and return it back to the system, making it available to
 *                 other parts in the kernel.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @p - The memory to be released back to the system.
 * Return        : None.
 ********************************************************************************************************************/

static inline void memory_pool_free_bulk (memory_pool_t* mempool, void ** elements_vector, unsigned long nr);

#define mm_mempool_slabset_head(slabset)	mm_pageset_head_page(slabset)
#define mm_mempool_slabset_tail(slabset)	mm_pageset_tail_page(slabset)

/* Iteration over freelist */

#define for_each_slab_in_freelist_forward(_slab, _freelist)																	\
	for_each_page_in_pagelist_forward((_slab), pagelist, &(_freelist)->freelist.set)

#define for_each_slab_in_freelist_forward_mutable(_slab, _slabsav, _freelist)											\
	for_each_page_in_pagelist_forward_mutable((_slab), (_slabsav), pagelist, &(_freelist)->freelist.set)

#define for_each_slab_in_freelist_backward(_slab, _freelist)																\
	for_each_page_in_pagelist_backward((_slab), pagelist, &(_freelist)->set)

#define for_each_slab_in_freelist_backward_mutable(_slab, _slabsav, _freelist)										\
	for_each_page_in_pagelist_backward_mutable((_slab), (_slabsav), pagelist, &(_freelist)->freelist.set)

#define for_each_slab_in_freelist(_slab, _freelist)																			\
	for_each_slab_in_freelist_forward((_slab), &(_freelist))

#define for_each_slab_in_freelist_mutable(_slab, _slabsav, _freelist)													\
	for_each_slab_in_freelist_forward_mutable((_slab), (_slabsav), (_freelist))

/* Iteration over slabset */

#define for_each_slab_in_slabset_forward(_slab, _slabset)																	\
	for_each_page_in_pagelist_forward((_slab), pagelist, &(_slabset)->set)

#define for_each_slab_in_slabset_forward_mutable(_slab, _slabsav, _slabset)											\
	for_each_page_in_pagelist_forward_mutable((_slab), (_slabsav), pagelist, &(_slabset)->set)

#define for_each_slab_in_slabset_backward(_slab, _slabset)																	\
	for_each_page_in_pagelist_backward((_slab), pagelist, &(_slabset)->set)

#define for_each_slab_in_slabset_backward_mutable(_slab, _slabsav, _slabset)											\
	for_each_page_in_pagelist_backward_mutable((_slab), (_slabsav), pagelist, &(_slabset)->set)

#define for_each_slab_in_slabset(_slab, _slabset)																				\
	for_each_slab_in_slabset_forward((_slab), (_slabset))

#define for_each_slab_in_slabset_mutable(_slab, _slabsav, _slabset)														\
	for_each_slab_in_slabset_forward_mutable((_slab), (_slabsav), (_slabset))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //  Memory Pools Cache                                                                             //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
memory_pools_cache_initialize_bootstrap (memory_pools_cache_t *const mempool_cache, physical_memory_zone_t *const physmemzone,
													  const char *const name, const mm_memory_pool_descriptor_t *const mempool_desc,
													  unsigned int nr_mempool_descs, memory_pool_t *const preallocated_mempools)
{
	debug_printf_function_trace("mempool_cache=%p,physmemzone=%p,name=%p,mempool_desc=%p,nr_mempool_descs=%u,preallocated_mempools=%p",
										mempool_cache, physmemzone, name, mempool_desc, nr_mempool_descs, preallocated_mempools);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( preallocated_mempools != NULL );
	function_precondition ( nr_mempool_descs <= 256 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_pools_cache_construction_arguments_t mpcca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone		= physmemzone,
		.memory_allocator				= NULL,
		.memory_pool_descriptor		= mempool_desc,
		.nr_mempool_descriptors		= nr_mempool_descs,
		.preallocated_memory_pools	= preallocated_mempools,
	};

	return likely ( init (mempool_cache, __class_MemoryPoolsCache, &status, &mpcca) != NULL ) ? SUCCESS : status;
}

static inline status_t
memory_pools_cache_initialize (memory_pools_cache_t *const mempool_cache, physical_memory_zone_t *const physmemzone,
										 const memory_allocator_t *const A, const char *const name,
										 const mm_memory_pool_descriptor_t *const mempool_desc, unsigned int nr_mempool_descs)
{
	debug_printf_function_trace("mempool_cache=%p,physmemzone=%p,A=%p,name=%p,mempool_desc=%p,nr_mempool_descs=%lu",
		mempool_cache, physmemzone, A, name, mempool_desc, nr_mempool_descs);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( nr_mempool_descs <= 256 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_pools_cache_construction_arguments_t mpcca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone		= physmemzone,
		.memory_allocator				= A,
		.memory_pool_descriptor 	= mempool_desc,
		.nr_mempool_descriptors		= nr_mempool_descs,
		.preallocated_memory_pools = NULL,
	};

	return likely ( init (mempool_cache, __class_MemoryPoolsCache, &status, &mpcca) != NULL ) ? SUCCESS : status;
}

static inline status_t
memory_pools_cache_create (memory_pools_cache_t *const mempool_cache, physical_memory_zone_t *const physmemzone,
									const memory_allocator_t *const A, const char *const name,
									const mm_memory_pool_descriptor_t *const mempool_desc, unsigned int nr_mempool_descs)
{
	debug_printf_function_trace("mempool_cache=%p,physmemzone=%p,A=%p,name=%p,mempool_desc=%p,nr_mempool_descs=%u,memory_allocator=%p",
		mempool_cache, physmemzone, A, name, mempool_desc, nr_mempool_descs);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( nr_mempool_descs <= 256 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_pools_cache_construction_arguments_t mpcca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone		= physmemzone,
		.memory_allocator				= A,
		.memory_pool_descriptor		= mempool_desc,
		.nr_mempool_descriptors		= nr_mempool_descs,
		.preallocated_memory_pools = NULL,
	};

	return likely ( new (__class_MemoryPoolsCache, A, &status, &mpcca) != NULL ) ? SUCCESS : status;
}

static inline void
memory_pools_cache_delete (memory_pools_cache_t *const mempool_cache)
{
	debug_printf_function_trace("mempool_cache=%p", mempool_cache);
	delete(mempool_cache);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_prime_default
 * Description   : Prime the memory pool cache @mempool_cache by allocating its memory pools for size
 *                 @size in the anticipation for future allocation requestes and thus reduce the latency
 *                 that occur during initial set up of the cache when allocations are first requested.
 *******************************************************************************************************/

static inline status_t
memory_pools_cache_prime_default (memory_pools_cache_t* mempool_cache)
{
	debug_printf_function_trace("mempool_cache=%p", mempool_cache);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->memory_pools != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	for ( unsigned int mempoolidx = 0; mempoolidx < mempool_cache->nr_memory_pools; ++mempoolidx )
		if ( unlikely ( (status = memory_pool_prime_default(&mempool_cache->memory_pools[mempoolidx])) != SUCCESS ) )
			return status;

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_prime
 * Description   : Same as memory_pools_cache_prime but with at least @nr_elements free elements.
 *******************************************************************************************************/

static inline status_t
memory_pools_cache_prime (memory_pools_cache_t* mempool_cache, const unsigned long nr_elements)
{
	debug_printf_function_trace("mempool_cache=%p,nr_elements=%lu", mempool_cache, nr_elements);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->memory_pools != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );
	function_precondition ( nr_elements > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	for ( unsigned int mempoolidx = 0; mempoolidx < mempool_cache->nr_memory_pools; ++mempoolidx ) {
	   memory_pool_t *const mempool = &mempool_cache->memory_pools[mempoolidx];
		if ( unlikely ( (status = memory_pool_prime(mempool, nr_elements)) != SUCCESS ) )
			return status;
	}

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_pools_cache_prime_size_default
 * Description   : Same as memory_pools_cache_prime but for specific pool selected by @size.
 *******************************************************************************************************/

static inline status_t
memory_pools_cache_prime_size_default (memory_pools_cache_t* mempool_cache, const size_t size)
{
	debug_printf_function_trace("mempool_cache=%p,size=%zu", mempool_cache, size);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->memory_pools != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );
	function_precondition ( size > 0 );

	const unsigned int mempoolidx = mempool_cache->index_lookup.table[size % __sys_PAGE_SIZE];

	assert ( mempoolidx <= mempool_cache->nr_memory_pools );
	assert ( mempoolidx > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	const unsigned long nr_min_elems = mempool_cache->descriptors[mempoolidx].nr_minimum_elements;

	if ( nr_min_elems > 0 ) {
   	memory_pool_t *const mempool = &mempool_cache->memory_pools[mempoolidx];
		if ( unlikely ( (status = memory_pool_prime(mempool, nr_min_elems)) != SUCCESS ) )
			return status;
	}

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : memory_pools_cache_prime_size
 * Description   : Same as memory_pools_cache_prime_size_wmin but with at least @nr_elements free elements.
 ***************************************************************************************************************/

static inline status_t
memory_pools_cache_prime_size (memory_pools_cache_t* mempool_cache, const size_t size, const unsigned long nr_elements)
{
	debug_printf_function_trace("mempool_cache=%p,nr_elements=%lu", mempool_cache, nr_elements);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->memory_pools != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );
	function_precondition ( size > 0 );
	function_precondition ( nr_elements > 0 );

	const unsigned int mempoolidx = mempool_cache->index_lookup.table[size % __sys_PAGE_SIZE];

	assert ( mempoolidx <= mempool_cache->nr_memory_pools );
	assert ( mempoolidx > 0 );

  	memory_pool_t *const mempool = &mempool_cache->memory_pools[mempoolidx];

	return memory_pool_prime(mempool, nr_elements);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : memory_pools_cache_drain
 * Description   : Drain the memory pools cache by releasing all the empty freelist's slabs back to the
 *                 physical memory zone associated with the memory pools cache @mempool_cache.
 ***************************************************************************************************************/

static inline status_t
memory_pools_cache_drain (memory_pools_cache_t* mempool_cache)
{
	debug_printf_function_trace("mempool_cache=%p", mempool_cache);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->memory_pools != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	for ( unsigned int mempoolidx = 0; mempoolidx < mempool_cache->nr_memory_pools; ++mempoolidx ) {
	   memory_pool_t *const mempool = &mempool_cache->memory_pools[mempoolidx];
		if ( unlikely ( (status = memory_pool_drain(mempool)) != SUCCESS ) )
			return status;
	}

	return SUCCESS;
}

static inline status_t
memory_pools_cache_drain_size (memory_pools_cache_t* mempool_cache, size_t size)
{
	debug_printf_function_trace("mempool_cache=%p,size=%zu", mempool_cache, size);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->memory_pools != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );
	function_precondition ( size > 0 );

	const unsigned int mempoolidx = mempool_cache->index_lookup.table[size % __sys_PAGE_SIZE];

	assert ( mempoolidx <= mempool_cache->nr_memory_pools );
	assert ( mempoolidx > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

  	memory_pool_t *const mempool = &mempool_cache->memory_pools[mempoolidx];
	if ( mempool_cache->descriptors[mempoolidx].nr_minimum_elements > 0 ) {
		if ( unlikely ( (status = memory_pool_drain(mempool)) != SUCCESS ) )
			return status;
	}

	return SUCCESS;
}

static inline void *
memory_pools_cache_zallocate (memory_pools_cache_t* mempool_cache, size_t size)
{
	debug_printf_function_trace("mempool_cache=%p,size=%u", mempool_cache, size);

	function_precondition ( mempool_cache != NULL );

	void *const p = memory_pools_cache_allocate(mempool_cache, size);

	if ( likely ( p != NULL ) )
		memset(p, 0, size);

	return p;
}

static inline void *
memory_pools_cache_zallocate_aligned (memory_pools_cache_t* mempool_cache, size_t size, unsigned int align)
{
	debug_printf_function_trace("mempool_cache=%p,size=%u,align=%d", mempool_cache, size, align);

	function_precondition ( mempool_cache != NULL );

	void *const p = memory_pools_cache_allocate_aligned(mempool_cache, size, align);

	if ( likely ( p != NULL ) )
		memset(p, 0, size);

	return p;
}

static inline unsigned long
memory_pools_cache_zallocate_bulk (memory_pools_cache_t* mempool_cache, size_t size, void ** elements_vector, unsigned long nr)
{
	debug_printf_function_trace("mempool=%p,size=%zu,elements_vector=%p,nr=%lu", mempool_cache, size, elements_vector, nr);

	function_precondition ( mempool_cache != NULL );
	function_precondition ( elements_vector != NULL );
	function_precondition ( nr > 0 );

	nr = memory_pools_cache_allocate_bulk(mempool_cache, size, elements_vector, nr);

	memory_pool_t *const mempool = mm_get_memory_pool_by_size(mempool_cache, size);
	assert ( mempool != NULL );

	for ( unsigned long idx = 0; idx < nr; ++idx )
		memset(elements_vector[idx], 0, mempool->element_size);

	return nr;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //  Memory Pool Class                                                                              //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
memory_pool_create (memory_pool_t* mempool, physical_memory_zone_t* physmemzone, const memory_allocator_t *const A,
						  const char *const name, unsigned int element_size, unsigned int element_alignment, unsigned long nr_min_elems)
{
	debug_printf_function_trace("mempool=%p,physmemzone=%p,A=%p,name=%p,element_size=%u,element_alignment=%u,nr_min_elems=%lu",
		mempool, physmemzone, A, name, element_size, element_alignment, nr_min_elems);

	function_precondition ( mempool != NULL );
	function_precondition ( physmemzone != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_pool_construction_arguments_t mpca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
		.memory_allocator		 = A,
		.element_size			 = element_size,
		.element_alignment	 = element_alignment,
		.nr_minimum_elements	 = nr_min_elems,
	};

	return likely ( new (__class_MemoryPool, A, &status, &mpca) != NULL ) ? SUCCESS : status;
}

static inline status_t
memory_pool_initialize (memory_pool_t *const mempool, memory_pools_cache_t* cache, physical_memory_zone_t *const physmemzone,
								const memory_allocator_t *const A, const char *const name,
								unsigned int element_size, unsigned int element_alignment, unsigned long nr_min_elems)
{
	debug_printf_function_trace("mempool=%p,cache=%p,physmemzone=%p,A=%p,name=%p,element_size=%u,element_alignment=%u,nr_min_elems=%lu",
		mempool, cache, physmemzone, A, name, element_size, element_alignment, nr_min_elems);

	function_precondition ( mempool != NULL );
	function_precondition ( physmemzone != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_pool_construction_arguments_t mpca = {
		.oca = {
			.name = name,
			.parent = cache,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
		.memory_allocator		 = A,
		.element_size			 = element_size,
		.element_alignment	 = element_alignment,
		.nr_minimum_elements	 = nr_min_elems,
	};

	return unlikely ( init (mempool, __class_MemoryPool, &status, &mpca) != NULL ) ? SUCCESS : status;
}

static inline void
memory_pool_delete (memory_pool_t *const mempool)
{
	debug_printf_function_trace("mempool=%p", mempool);
	delete(mempool);
}

static inline status_t
memory_pool_prime_default (memory_pool_t *const mempool)
{
	debug_printf_function_trace("mempool=%p", mempool);

	function_precondition ( mempool != NULL );

	if ( mempool->nr_minimum_elements == 0 )
		return SUCCESS;

	return memory_pool_prime(mempool, mempool->nr_minimum_elements);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : memory_pool_allocate / memory_pool_zallocate
 * Description    : Allocate memory from a memory pool @mempool.
 ******************************************************************************************************************/

static inline void *
memory_pool_allocate (memory_pool_t *const mempool)
{
	debug_printf_function_trace("mempool=%p", mempool);
	function_precondition ( mempool != NULL );
	return memory_pool_allocate_aligned(mempool, mempool->element_alignment);
}

static inline void *
memory_pool_zallocate (memory_pool_t *const mempool)
{
	debug_printf_function_trace("mempool=%p", mempool);

	function_precondition ( mempool != NULL );

	void *const p = memory_pool_allocate(mempool);

	if ( likely ( p != NULL ) )
		memset(p, 0, mempool->element_size);

	return p;
}

static inline void *
memory_pool_zallocate_aligned (memory_pool_t *const mempool, unsigned int align)
{
	debug_printf_function_trace("mempool=%p,align=%d", mempool, align);

	function_precondition ( mempool != NULL );

	void *const p = memory_pool_allocate_aligned(mempool, align);

	if ( likely ( p != NULL ) )
		memset(p, 0, mempool->element_size);

	return p;
}

static inline unsigned long
memory_pool_zallocate_bulk (memory_pool_t* mempool, void ** elements_vector, unsigned long nr)
{
	debug_printf_function_trace("mempool=%p,elements_vector=%p,nr=%lu", mempool, elements_vector, nr);

	function_precondition ( mempool != NULL );
	function_precondition ( elements_vector != NULL );
	function_precondition ( nr > 0 );

	nr = memory_pool_allocate_bulk(mempool, elements_vector, nr);

	for ( unsigned long idx = 0; idx < nr; ++idx )
		memset(elements_vector[idx], 0, mempool->element_size);

	return nr;
}

static inline void *
memory_pool_zallocate_contiguous (memory_pool_t* mempool, const unsigned long nr)
{
	debug_printf_function_trace("mempool=%p", mempool);

	function_precondition ( mempool != NULL );

	void *const p = memory_pool_allocate_contiguous(mempool, nr);

	if ( likely ( p != NULL ) )
		memset(p, 0, nr * mempool->element_size);

	return p;
}

static inline void *
memory_pool_zallocate_contiguous_aligned (memory_pool_t* mempool, const unsigned long nr, const unsigned int align)
{
	debug_printf_function_trace("mempool=%p,align=%d", mempool, align);

	function_precondition ( mempool != NULL );

	void *const p = memory_pool_allocate_contiguous_aligned(mempool, nr, align);

	if ( likely ( p != NULL ) )
		memset(p, 0, nr * mempool->element_size);

	return p;
}

static inline void
memory_pool_free_bulk (memory_pool_t *const mempool, void ** elements_vector, const unsigned long nr)
{
	for ( unsigned long i = 0; i < nr; ++i )
		memory_pool_free(mempool, elements_vector[i]);
}

static inline memory_pool_t *
mm_get_memory_pool_by_size (memory_pools_cache_t *const mempool_cache, size_t size)
{
	function_precondition ( mempool_cache != NULL );
	function_precondition ( mempool_cache->index_lookup.table != NULL );

	const unsigned int index = mempool_cache->index_lookup.table[size % __sys_PAGE_SIZE];
	assert ( index <= mempool_cache->nr_memory_pools );

	return (index > 0) ? &mempool_cache->memory_pools[index - 1] : NULL;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_POOL_ALLOCATOR_H__ */
