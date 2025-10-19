
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_physical_memory_zone.h                                     **
 **  description: physical memory zone is a contiguous area of physical memory organized by phys- **
 **               ical pages.                                                                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  the physical memory zone keeps track of information like page usage and free memory informa- **
 **  tion as well as usage statistics. the physical memory zone keeps page descriptors which are  **
 **  allocated added on initialization to the memory zone according to a physical memory map that **
 **  is usually provided by the host firmware (such as the openfirmware in case of arm/powerpc or **
 **  bios in case of a pc).                                                                       **
 **  free space is then added by specifiyng which pages of the physical memory zone are free.     **
 **  the free space itself is organized into two freelists, the glocal freelist and the cpu-local **
 **  freelist, and are further classified by page alignment and pageblock length (number of cons- **
 **  ecutive pages).                                                                              **
 **  memory allocation from the physical memory zone is done in pages by the physical page alloc- **
 **  ator (see `include/memory-management/mm_physical_page_allocator.h' and                       **
 **  `memory-management/mm_physical_page_allocator.c') which manipulates the freelists of the ph- **
 **  ysical memory zone.                                                                          **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_ZONE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_ZONE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomic.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_page_color.h>
#include <memory-management/mm_physical_memory_allocator.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/mm_memory_allocator.h>
#include <library/list.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __physmemzone_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the physical memory zone alignment (__physmemzone_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __physmemzone_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __physmemzone_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if defined(CONFIG_SYSTEM_NR_PAGE_COLORS)
#	define NR_PAGE_COLORS	CONFIG_SYSTEM_NR_PAGE_COLORS
#else
#	define NR_PAGE_COLORS	4
#endif /* CONFIG_SYSTEM_NR_PAGE_COLORS */

#ifndef CACHE_LINE_SIZE
#	define CACHE_LINE_SIZE	CONFIG_MACHINE_CACHE_LINE_SIZE
#endif

#ifdef CONFIG_SYSTEM_NR_INITIAL_PAGEBLOCK_LEVELS
#	define PHYSMEMZONE_INITIAL_BLOCK_LEVELS_NUM	CONFIG_SYSTEM_NR_INITIAL_PAGEBLOCK_LEVELS
#endif /* CONFIG_SYSTEM_NR_INITIAL_PAGEBLOCK_LEVELS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct memory_pools_cache memory_pools_cache_t;
typedef struct objects_pool_cache objects_pool_cache_t;
typedef struct percpu_memory percpu_memory_t;

typedef struct mm_physmemzone_blks_freelist {
	/* List of aligned pages available [0,physmemzone->nr_pgfl_alignment_levels). See physical_memory_zone below. */
	mm_physmemzone_pagelist_t __cacheline_aligned	*	align_pagelists;
	/* bitmap of available aligned pageblock levels (2^level * PAGE_SIZE) */
	unsigned long													free_bitmap;	/* level is: b1 - available / b0 - not available */
} mm_physmemzone_blks_freelist_t;

typedef struct mm_physmemzone_freelist {
	/* List of pageblocks available [0, physmemzone->nr_pgfl_block_levels). See physical_memory_zone below. */
	mm_physmemzone_blks_freelist_t __cacheline_aligned	*	blk_pagelists;
	/* bitmap of available pageblock levels (2^level * PAGE_SIZE) */
	unsigned long														free_bitmap;	/* level is: b1 - available / b0 - not available */
} mm_physmemzone_freelist_t;

typedef struct mm_physmemzone_map_tree_node {
	unsigned long	index;
} mm_physmemzone_map_tree_node_t;

typedef struct mm_physmemzone_map_tree_leaf {
	mm_physpage_t	*	page_descriptor;
} mm_physmemzone_map_tree_leaf_t;

typedef struct mm_physmemzone_map_tree {
	mm_physmemzone_map_tree_node_t	root;
} mm_physmemzone_map_tree_t;

/*
 * structure ‘physical_memory_zone’ - memory management's physical memory zone.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct physical_memory_zone {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __physmemzone_Alignment	_baseclass_;		/* physmemory_zone : object (physmemory_zone is an object) */

   /* physmemzone members
	 * ------------------------------------------------------------------------------------- */

	mm_physpage_t	*	page_descriptors;		/* table of page descriptors of system memory pages */
	unsigned long		nr_pages;				/* # of page descriptors pointed to by @page_descriptors */

	unsigned int	nr_pgfl_block_levels;		/* 1 <= @nr_block_levels < NR_BLOCK_LEVELS */
	unsigned int	nr_pgfl_alignment_levels;	/* 1 <= @nr_alignment_levels < NR_ALIGNMENT_LEVELS */

	/* Global freelist shared by all CPUs in the system.
	 * Hierarchy of @nr_pgfl_block_levels and @nr_pgfl_alignment_levels levels of page blocks lists.
	 */
	mm_physmemzone_freelist_t	*	pgfl_global_pageblocks;

	/* CPU-local freelist per individual CPU.
	 * Hierarchy of @nr_pgfl_block_levels and @nr_pgfl_alignment_levels levels of page blocks lists.
	 */
	__define_static_percpu_variable(mm_physmemzone_freelist_t*) pgfl_cpulocal_pageblocks;

	/* Bitmap recording the usage state (allocated(0) or free(1)) of pages belonging to this physical memory zone. */
//	static_bitmap_t	*	page_mapping_bitmap;

	/* Tree mapping the page blocks hierarchically. */
	mm_physmemzone_map_tree_t	*	pageblocks_mapping_tree;

	mm_physpage_t	**	page_regions_table;
	unsigned long		nr_page_regions, nr_max_page_regions;

	Physical_MemoryMap_table_t *	physmemmap;
	phys_addr_t							start_physaddr, end_physaddr;
	size_t								size;

#ifdef CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS
	/* Statistics */
	struct {

		/* Global statistics */
		struct {
			atomic_counter_t		nr_allocated_pages;			/* Total number of allocated (used) page */
			atomic_counter_t		nr_free_pages;					/* Total number of free (allocatable) pages */
			atomic_counter_t		nr_successful_requests;		/* Number of times allocation requests were satisfied */
			atomic_counter_t		nr_failed_requests;			/* Number of times requested could not be satisifed (failed) */
			atomic_counter_t	*	nr_block_requests;			/* Number of allocations per block size */
			atomic_counter_t	*	nr_Aligned_requests; 		/* Number of aligned pageblock requests */
			atomic_counter_t		nr_Colored_requests [NR_PAGE_COLORS];			/* Number of cache colored pageblock requests */
			atomic_counter_t 		nr_fastpath_allocations;	/* Number of times fastpath satisifed the request for pages */
		} global;

		/* Per-CPU statistics */
		__define_static_percpu_variable ( struct {
			atomic_counter_t		nr_allocated_pages;			/* Total number of allocated (used) page */
			atomic_counter_t		nr_free_pages;					/* Total number of free (allocatable) pages */
			atomic_counter_t		nr_successful_requests;		/* Number of times allocation requests were satisfied */
			atomic_counter_t		nr_failed_requests;			/* Number of times requested could not be satisifed (failed) */
			atomic_counter_t	*	nr_block_requests;			/* Number of allocations per block size */
			atomic_counter_t	*	nr_Aligned_requests;			/* Number of aligned pageblock requests */
			atomic_counter_t		nr_Colored_requests [NR_PAGE_COLORS];			/* Number of cache colored pageblock requests */
			atomic_counter_t		nr_fastpath_allocations;	/* Number of times fastpath satisifed the request for pages */
		}) cpulocal;

	} statistics;
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	/* Default memory allocators */
	memory_pools_cache_t			*	memory_pools_cache;
	percpu_memory_t				*	percpu_memory;

	objects_pool_cache_t			*	objects_pools_cache;
	unsigned int						nr_objects_pools;

} physical_memory_zone_t;

#define __mm_to_physical_memory_zone(_obj) (upcast(physical_memory_zone_t,__class_PhysicalMemoryZone,(_obj)))
#define __mm_is_physical_memory_zone(_obj) (dynamic_cast(physical_memory_zone_t,__class_PhysicalMemoryZone,(_obj)) != NULL)

/*
 * structure ‘__oca_physmemzone_set_construction_arguments’ -
 *   Arguments passed to the physical memory zone constructor.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct __oca_physmemzone_construction_arguments {

	__oca_object_construction_arguments_t	oca;

	const Physical_MemoryMap_table_t	* physical_memory_map;
	const memory_allocator_t			*	memory_allocator;

	unsigned int nr_block_levels;
	unsigned int nr_alignment_levels;

} __oca_physmemzone_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_PhysicalMemoryZone;
/* ------------------------------------------------------------------------------------------------- */

#define __mm_to_physmemzone(_pmz) (upcast(physical_memory_zone_t,__class_PhysicalMemoryZone,(_pmz)))

#define mm_physmemzone_name(physmemzone)						(object_name(physmemzone))
#define mm_physmemzone_size(physmemzone)						((physmemzone)->size)
#define mm_physmemzone_physmemmap(physmemzone)				((physmemzone)->physmemmap)
#define mm_physmemzone_regions(physmemzone)					((physmemzone)->page_regions_table)
#define mm_physmemzone_pages(physmemzone)						((physmemzone)->page_descriptors)
#define mm_physmemzone_nr_pages(physmemzone)					((physmemzone)->nr_pages)
#define mm_physmemzone_nr_block_levels(physmemzone)		((physmemzone)->nr_pgfl_block_levels)
#define mm_physmemzone_nr_alignment_levels(physmemzone)	((physmemzone)->nr_pgfl_alignment_levels)

#define mm_physmemzone_statistics(physmemzone)							((physmemzone)->statistics)
#define mm_physmemzone_global_statistics(physmemzone)					((physmemzone)->statistics.global)
#define mm_physmemzone_cpulocal_statistics(physmemzone,cpuidx)		__mm_percpu((physmemzone)->statistics.cpulocal, (cpuidx))

typedef struct __mm_physical_memory_zone_set_entry {
	physical_memory_zone_t										*	pmzse_physmemzone;
	list_entry_t(__mm_physical_memory_zone_set_entry)		pmzse_entry;
} __mm_physical_memory_zone_set_entry_t;

/* A set of adjacent/contiguous/unrelated/whatever physical memory zones.
 */
typedef struct physical_memory_zones_set {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object  __physmemzone_Alignment					_baseclass_;		/* physmemory_zones_set : object */
	list_head_t(__mm_physical_memory_zone_set_entry)	pmzs_list;

} physical_memory_zones_set_t;

#define __mm_to_physical_memory_zones_set(_obj) (upcast(physical_memory_zones_set_t,__class_PhysicalMemoryZonesSet,(_obj)))
#define __mm_is_physical_memory_zones_set(_obj) (dynamic_cast(physical_memory_zones_set_t,__class_PhysicalMemoryZonesSet,(_obj)) != NULL)

typedef struct __oca_physmemzone_set_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	physical_memory_zone_t						*	physmemzones_table;
	unsigned int										nr_physmemzones;
} __oca_physmemzone_set_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_PhysicalMemoryZonesSet;
/* ------------------------------------------------------------------------------------------------- */

#define __mm_to_physmemzone_set(_pmzset) (upcast(physical_memory_zones_set_t,__class_PhysicalMemoryZonesSet,(_pmzset)))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physmemory_zone_initialize
 * Description   : Initialize a physical memory zone.
 *******************************************************************************************************/

static inline status_t __mm_physical_memory_zone_allocate
	(physical_memory_zone_t* physmemzone, const Physical_MemoryMap_table_t * physmemmap, const char* name,
	 const memory_allocator_t* memory_allocator, unsigned int nr_block_levels, unsigned int nr_alignment_levels, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline status_t __mm_physical_memory_zone_initialize
	(physical_memory_zone_t* physmemzone, const Physical_MemoryMap_table_t * physmemmap, const char* name,
	 const memory_allocator_t* memory_allocator, unsigned int nr_block_levels, unsigned int nr_alignment_levels, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_physical_memory_zones_set_initialize
 * Description   : Initialize a set of physical memory zones.
 *******************************************************************************************************/

static inline physical_memory_zones_set_t * __mm_physical_memory_zones_set_initialize
	(physical_memory_zones_set_t* physmemzoneset, physical_memory_zone_t* pmzvec, unsigned int pmzvec_length, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_physical_memory_zones_set_allocate
 * Description   : Allocate a new set of physical memory zones.
 *******************************************************************************************************/

static inline physical_memory_zones_set_t * __mm_physical_memory_zones_set_allocate
	(const memory_allocator_t *const A, physical_memory_zone_t* pmzvec, unsigned int pmzvec_length, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : physmemzone_add_pages_to_[global,cpulocal]_freelists
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Add a number of physical memory pages [@base_ppn+nr_pages) of physical memory to the global /
 *                  per-CPU buddy (blocks) freelist that will be available to physical page allocations.
 ******************************************************************************************************************/

extern status_t physmemzone_add_pages_to_global_freelists
		(physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages);

extern status_t physmemzone_add_pages_to_cpulocal_freelists
	(physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages, cpuidx_t cpuidx);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : physmemzone_remove_free_pages
 * Description    : Remove a number of pages [@base_ppn+nr_pages) from the physical page allocator @physpgalloc.
 ******************************************************************************************************************/

extern status_t physmemzone_remove_free_pages (physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : physmemzone_add_page_[glob,cpulocal]_freelists
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Add a single page of physical memory @ppn that will be available for page allocations. /
 *                  Remove a single page of physical memory @ppn from the physical page allocator.
 ******************************************************************************************************************/

static inline status_t physmemzone_add_page_to_global_freelists (physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn);
static inline status_t physmemzone_add_page_to_cpulocal_freelists
	(physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn, cpuidx_t cpuidx);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : physmemzone_remove_free_page
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Remove a single page of physical memory @ppn from the physical page allocator.
 ******************************************************************************************************************/

static inline status_t physmemzone_remove_free_page (physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Names : physmemzone_add_memregion_to_[glob,cpulocal]_freelists
 * ------------------------------------------------------------------------------------------------------------------
 * Description    : Add a range [@physmem_baseaddr,@physmem_baseaddr+@size] of physical memory to the buddy (blocks)
 *                  freelist / global color bucket freelist / per-CPU color bucket freelist that will be available
 *                  to physical page allocation.
 ********************************************************************************************************************/

static inline status_t physmemzone_add_memregion_to_global_freelists
	(physical_memory_zone_t* physmemzone, phys_addr_t physmem_baseaddr, size_t size);

static inline status_t physmemzone_add_memregion_to_cpulocal_freelists
	(physical_memory_zone_t* physmemzone, phys_addr_t physmem_baseaddr, size_t size, cpuidx_t cpuidx);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Names : physmemzone_remove_freemem_region
 * ------------------------------------------------------------------------------------------------------------------
 * Description    : Remove a range [@physmem_baseaddr,@physmem_baseaddr+@size] of physical memory from the available
 *                  memory of physical page allocator @physpgagelloc.
 ********************************************************************************************************************/

static inline status_t physmemzone_remove_freemem_region (physical_memory_zone_t* physmemzone, phys_addr_t physmem_baseaddr, size_t size);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physmemzone_ppn_to_page
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Return the page descriptor in the memory zone @physmemzone associated with the physical page
 *                 number (ppn) @ppn and optionally the page index within the page descriptors table of the zone.
 * ----------------------------------------------------------------------------------------------------------------
 * Return        : The page descriptor (mm_physpage_t) of the page with the physical page number @ppn or NULL if no
 *                 such page with that PPN is existed in the given zone @physmemzone.
 ******************************************************************************************************************/

extern mm_physpage_t* physmemzone_ppn_to_page (const physical_memory_zone_t* physmemzone, const mm_ppn_t ppn, unsigned long *const idxp);

#ifdef DEBUG
extern void physmemzone_debug_validate_init (physical_memory_zone_t *const physmemzone);
extern void physmemzone_debug_validate_freelists_init (physical_memory_zone_t* physmemzone);
extern void physmemzone_debug_validate_freelists (physical_memory_zone_t* physmemzone);
#endif /* DEBUG */

#define for_each_physpageblock_in_physmemzone_forward(_pageblk, _physmemzone)										\
	for ( unsigned long pgidx = 0;																								\
			(_pageblk) = &(_physmemzone)->page_descriptors[pgidx], pgidx < (_physmemzone)->nr_pages;			\
			pgidx += mm_physpageblock_length(_pageblk) )

#define for_each_physpageblock_in_physmemzone for_each_physpageblock_in_physmemzone_forward

#define for_each_physpageblock_in_physmemzone_backward(_pageblk, _physmemzone)												\
	for ( unsigned long pgidx = (_physmemzone)->nr_pages;																				\
			(_pageblk) = &(_physmemzone)->page_descriptors[pgidx - 1], pgidx > 0;												\
			pgidx -= ( mm_physpageblock_length(_pageblk) > pgidx ) ? pgidx : mm_physpageblock_length(_pageblk) )		\

#define for_each_physpage_in_physmemzone_forward(_pageblk, _physmemzone)											\
	for ( unsigned long pgidx = 0;																								\
			(_pageblk) = &(_physmemzone)->page_descriptors[pgidx], pgidx < (_physmemzone)->nr_pages;			\
			++pgidx )

#define for_each_physpage_in_physmemzone for_each_physpage_in_physmemzone_forward

#define for_each_physpage_in_physmemzone_backward(_pageblk, _physmemzone)											\
	for ( unsigned long pgidx = (_physmemzone)->nr_pages;																	\
			(_pageblk) = &(_physmemzone)->page_descriptors[pgidx - 1], pgidx > 0;									\
			--pgidx )

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
physmemzone_add_page_to_global_freelists (physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn)
{
	return physmemzone_add_pages_to_global_freelists(physmemzone, ppn, 1);
}

static inline status_t
physmemzone_add_page_to_cpulocal_freelists (physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn, const cpuidx_t cpuidx)
{
	return physmemzone_add_pages_to_cpulocal_freelists(physmemzone, ppn, 1, cpuidx);
}

static inline status_t
physmemzone_remove_free_page (physical_memory_zone_t *const physmemzone, const mm_ppn_t ppn)
{
	return physmemzone_remove_free_pages(physmemzone, ppn, 1);
}

static inline bool
mm_physpage_is_valid (const mm_physpage_t *const page)
{
	if ( page == NULL ) return false;
	if ( alignment_of_pointer(page) < alignof(mm_physpage_t) ) return false;
	const physical_memory_zone_t *const physmemzone = mm_physpage_physmemzone(page);
	if ( physmemzone == NULL ) return false;
	if (	  ! mm_physpage_is_isolated(page)
		  && ! (mm_physpage_is_in_physmemzone(page, physmemzone)
		  && mm_physpage_index_is_valid(mm_physpage_index(page), physmemzone)) ) return false;
	return true;
}

static inline bool
mm_physpageblock_is_valid (const mm_physpage_t *const page)
{
	return mm_physpage_is_valid(page);
}

static inline bool
mm_pagelists_are_valid (const mm_physpage_pagelist_t *const pagelist, const physical_memory_zone_t *const physmemzone)
{
	assert ( physmemzone != NULL );
	assert ( physmemzone->pgfl_global_pageblocks != NULL );

	if ( pagelist->next == pagelist && pagelist->previous == pagelist )
		return true;

	for ( unsigned int blkidx = 0; blkidx < physmemzone->nr_pgfl_block_levels; ++blkidx )
		for ( unsigned int alignidx = 0; alignidx < physmemzone->nr_pgfl_alignment_levels; ++alignidx ) {

			if ( pagelist == &physmemzone->pgfl_global_pageblocks->blk_pagelists[blkidx].align_pagelists[alignidx].list )
				return true;

			for ( cpuidx_t cpuidx = 0; cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks); ++cpuidx )
				if ( pagelist == &__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blkidx].align_pagelists[alignidx].list )
					return true;
		}

	return false;
}

static inline status_t
physmemzone_add_memregion_to_global_freelists (physical_memory_zone_t *const physmemzone, const phys_addr_t physmem_baseaddr,
															  const size_t size)
{
	debug_printf_function_trace("physmemzone=%p,physmem_baseaddr=%pa,size=%zu",
		physmemzone, physmem_baseaddr, size);

	function_precondition ( physmemzone != NULL );
	function_precondition ( size > 0 );

	const mm_ppn_t region_base_ppn		= mm_ppn_of_physaddr(physmem_baseaddr);
	const unsigned long nr_region_pages	= divide_round_up(size, PAGE_SIZE);

	debug_printf_trace("region_base_ppn=%lu, nr_region_pages=%lu.", region_base_ppn, nr_region_pages);

	return physmemzone_add_pages_to_global_freelists(physmemzone, region_base_ppn, nr_region_pages);
}

static inline status_t
physmemzone_add_memregion_to_cpulocal_freelists (physical_memory_zone_t *const physmemzone, const phys_addr_t physmem_baseaddr,
																 const size_t size, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,physmem_baseaddr=%pa,size=%zu,cpuidx=%lu",
		physmemzone, physmem_baseaddr, size, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( size > 0 );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	const mm_ppn_t region_base_ppn		= mm_ppn_of_physaddr(physmem_baseaddr);
	const unsigned long nr_region_pages	= divide_round_up(size, PAGE_SIZE);

	debug_printf_trace("region_base_ppn=%lu, nr_region_pages=%lu.", region_base_ppn, nr_region_pages);

	return physmemzone_add_pages_to_cpulocal_freelists(physmemzone, region_base_ppn, nr_region_pages, cpuidx);
}

static inline status_t
physmemzone_remove_freemem_region (physical_memory_zone_t* physmemzone, phys_addr_t physmem_baseaddr, size_t size)
{
	debug_printf_function_trace("physmemzone=%p,physmem_baseaddr=%pa,size=%zu",
		physmemzone, physmem_baseaddr, size);

	function_precondition ( physmemzone != NULL );
	function_precondition ( size > 0 );

	const mm_ppn_t region_base_ppn		= mm_ppn_of_physaddr(physmem_baseaddr);
	const unsigned long nr_region_pages	= divide_round_up(size, PAGE_SIZE);

	debug_printf_trace("region_base_ppn=%lu, nr_region_pages=%lu.", region_base_ppn, nr_region_pages);

	return physmemzone_remove_free_pages(physmemzone, region_base_ppn, nr_region_pages);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_physical_memory_zone_allocate
 * Description   : Create a physical memory zone.
 *******************************************************************************************************/

static inline status_t
__mm_physical_memory_zone_allocate (physical_memory_zone_t* physmemzone, const Physical_MemoryMap_table_t * physmemmap, const char* name,
												const memory_allocator_t* memory_allocator, unsigned int nr_block_levels, unsigned int nr_alignment_levels, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("physmemzone=%p,physmemmap=%p,name=%p,memory_allocator=%p,nr_block_levels=%u,nr_alignment_levels=%u,parent=%p,cookie=0x%lx",
										physmemzone, physmemmap, name, memory_allocator, nr_block_levels, nr_alignment_levels, parent, cookie);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemmap != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( nr_block_levels > 0 );
	function_precondition ( nr_alignment_levels > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physmemzone_construction_arguments_t pmzca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.physical_memory_map	= physmemmap,
		.memory_allocator		= memory_allocator,
		.nr_block_levels		= nr_block_levels,
		.nr_alignment_levels	= nr_alignment_levels,
	};

	return likely ( init (physmemzone, __class_PhysicalMemoryZone, &status, &pmzca) != NULL ) ? SUCCESS : status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_physical_memory_zone_initialize
 * Description   : Initialize a physical memory zone.
 *******************************************************************************************************/

static inline status_t
__mm_physical_memory_zone_initialize (physical_memory_zone_t* physmemzone, const Physical_MemoryMap_table_t * physmemmap, const char* name,
												  const memory_allocator_t* memory_allocator, unsigned int nr_block_levels, unsigned int nr_alignment_levels, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("physmemzone=%p,physmemmap=%p,name=%p,memory_allocator=%p,nr_block_levels=%u,nr_alignment_levels=%u,parent=%p,cookie=0x%lx",
										 physmemzone, physmemmap, name, memory_allocator, nr_block_levels, nr_alignment_levels, parent, cookie);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemmap != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( nr_block_levels > 0 );
	function_precondition ( nr_alignment_levels > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physmemzone_construction_arguments_t pmzca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.physical_memory_map	= physmemmap,
		.memory_allocator		= memory_allocator,
		.nr_block_levels		= nr_block_levels,
		.nr_alignment_levels	= nr_alignment_levels,
	};

	return likely ( init_superclass (physmemzone, __class_PhysicalMemoryZone, &status, &pmzca) != NULL ) ? SUCCESS : status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_physical_memory_zones_set_initialize
 * Description   : Initialize a set of physical memory zones.
 *******************************************************************************************************/

static inline physical_memory_zones_set_t *
__mm_physical_memory_zones_set_initialize (physical_memory_zones_set_t* physmemzoneset, physical_memory_zone_t* pmzvec, unsigned int pmzvec_length,
														 const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("physmemzoneset=%p,pmzvec=%p,pmzvec_length=%u,name=%p,parent=%p,cookie=%p",
										  physmemzoneset, pmzvec, pmzvec_length, name, parent, cookie);

	function_precondition ( physmemzoneset != NULL );
	function_precondition ( name != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physmemzone_set_construction_arguments_t pmzsca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.physmemzones_table = pmzvec,
		.nr_physmemzones = pmzvec_length,
	};

	physical_memory_zones_set_t *const pmzs = init (physmemzoneset, __class_PhysicalMemoryZonesSet, &status, &pmzsca);

	return ( likely ( status == SUCCESS ) ) ? pmzs : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_physical_memory_zones_set_allocate
 * Description   : Allocate a new set of physical memory zones.
 *******************************************************************************************************/

static inline physical_memory_zones_set_t *
__mm_physical_memory_zones_set_allocate (const memory_allocator_t *const A, physical_memory_zone_t* pmzvec, unsigned int pmzvec_length,
													  const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("A=%p,pmzvec=%p,pmzvec_length=%u,name=%p,parent=%p,cookie=%p",
										  A, pmzvec, pmzvec_length, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physmemzone_set_construction_arguments_t pmzsca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.physmemzones_table = pmzvec,
		.nr_physmemzones = pmzvec_length,
	};

	physical_memory_zones_set_t *const pmzs = new (__class_PhysicalMemoryZonesSet, A, &status, &pmzsca);

	return ( likely ( status == SUCCESS ) ) ? pmzs : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __mm_physmemzone_set_add
 * Description   : Add a physical memory zone @pmz to the zones set @set.
 ******************************************************************************************/

static inline __mm_physical_memory_zone_set_entry_t *
__mm_physmemzone_set_add (physical_memory_zone_t *const pmz, physical_memory_zones_set_t *const set)
{
	function_precondition ( pmz != NULL );
	function_precondition ( set != NULL );

#if 0
	enum { __physmemzoneset_status_X_Set_Already_Exist	= 1 };
	define_function_error(__physmemzoneset_status_X_Set_Already_Exist, "Physical memory zone reference is already exist in the set");
#endif

	__mm_physical_memory_zone_set_entry_t *const entry = kmemallocate(sizeof(*entry));

	if ( unlikely ( entry == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	entry->pmzse_physmemzone = pmz;
	list_append(&set->pmzs_list, entry, pmzse_entry);

	return entry;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __mm_physmemzone_set_remove
 * Description   : Remove a physical memory zone @pmz from a zones set.
 * Notes         : Does not delete the actual segment just removes it from the list of
 *                 segments of the address space.
 ******************************************************************************************/

static inline void
__mm_physmemzone_set_remove (__mm_physical_memory_zone_set_entry_t *const pmz, physical_memory_zones_set_t *const set)
{
	function_precondition ( pmz != NULL );
	function_precondition ( set != NULL );

	list_remove(&set->pmzs_list, pmz, pmzse_entry);
	kmemfree(pmz);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_ZONE_H__ */
