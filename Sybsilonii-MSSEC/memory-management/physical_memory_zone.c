
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/physical_memory_zone.c                                        **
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
#include <system.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_memory_allocator.h>
#include <memory-management/mm_memory_allocator.h>
#include <memory-management/translation.h>
#include <utilities/function_macros.h>
#include <utilities/alignment.h>
#include <system/parameters.h>
#include <library/algorithms/binary_search.h>
#include <machine/processor.h>
#include <kernel/kernel_address_space.h>
#include <debugging.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

#define DEBUG_LOG_PREFIX	"MM:physmemzone"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* physical_memory_zone */
static void*	physmemzone_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		physmemzone_destructor	(void *const self);

/* physical_memory_zones_set */
static void*	physmemzone_set_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		physmemzone_set_destructor	(void *const self);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _PhysicalMemoryZone_Class_ = {
	.name				= "physical_memory_zone",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= physmemzone_constructor,
		.destruct	= physmemzone_destructor,
		.size			= sizeof(physical_memory_zone_t),
		.alignment	= alignof(physical_memory_zone_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_PhysicalMemoryZone_Class_,
	},
};

const object *const __class_PhysicalMemoryZone = &_PhysicalMemoryZone_Class_;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

const object _PhysicalMemoryZonesSetClass_ = {
	.name				= "physical_memory_zones_set",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= physmemzone_set_constructor,
		.destruct	= physmemzone_set_destructor,
		.size			= sizeof(physical_memory_zones_set_t),
		.alignment	= alignof(physical_memory_zones_set_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_PhysicalMemoryZonesSetClass_,
	},
};

const object *const __class_PhysicalMemoryZonesSet = &_PhysicalMemoryZonesSetClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t physical_memory_zone_init (physical_memory_zone_t* physmemzone, const __oca_physmemzone_construction_arguments_t* pmzca);
static status_t allocate_page_descriptors (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator, unsigned long nr_physmem_pages);

static status_t allocate_page_blocks_freelist
	(physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator, unsigned int nr_block_levels,
	 unsigned int nr_alignment_levels);

#if 0
static status_t allocate_freepages_mapping_bitmap (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator);
static status_t allocate_pageblocks_mapping_tree (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator);
#endif

static status_t init_page_descriptors (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator);
#if 0
static status_t init_freepages_mapping_bitmap (physical_memory_zone_t *const physmemzone);
static status_t init_pageblocks_mapping_tree (physical_memory_zone_t* physmemzone);
#endif

#ifdef CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS
static status_t init_statistics_bookkeeping (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

static status_t add_pages_to_freelists
	(physical_memory_zone_t* physmemzone, mm_physmemzone_freelist_t* freelists, mm_ppn_t base_ppn, unsigned long nr_pages, bool is_cpulocal, cpuidx_t cpuidx);

static inline status_t add_pages_to_global_blocks_freelists (physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages);
static inline status_t add_pages_to_cpulocal_blocks_freelists (physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages, cpuidx_t cpuidx);

static inline void add_page_to_list_head (mm_physpage_pagelist_t* page, mm_physmemzone_pagelist_t* list);
static inline void add_page_to_list_tail (mm_physpage_pagelist_t* page, mm_physmemzone_pagelist_t* list);

static void mm_physmemzone_pagelist_init (mm_physmemzone_pagelist_t *const pagelist);

static int _compare_pages_by_ppn (const void* ppn, const void* pg, void*);

#ifdef DEBUG
static void validate_page_descriptors_of_physmemzone (physical_memory_zone_t *const physmemzone);
static void debug_validate_freelist_init (mm_physmemzone_pagelist_t *const freelist, physical_memory_zone_t *const physmemzone);
static void debug_validate_freelist (mm_physmemzone_pagelist_t *const freelist, physical_memory_zone_t *const physmemzone);
#endif /* DEBUG */

static physical_memory_zones_set_t* physical_memory_zones_set_init (physical_memory_zones_set_t* pmzset, const __oca_physmemzone_set_construction_arguments_t* pmzsca);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : physical_memory_zone_init
 * Description   : Initialize the physical memory zone @physmemzone to reflect the physical memory mapped
 *                 by @physmemmap.
 *********************************************************************************************************/

static status_t
physical_memory_zone_init (physical_memory_zone_t *const physmemzone, const __oca_physmemzone_construction_arguments_t *const pmzca)
{
	debug_printf_function_trace("physmemzone=%p,pmzca=%p", physmemzone, pmzca);

	function_precondition ( physmemzone != NULL );
	function_precondition ( pmzca != NULL );

	const Physical_MemoryMap_table_t *const physmemmap 			= pmzca->physical_memory_map;
	const memory_allocator_t *const			 memory_allocator		= pmzca->memory_allocator;
	const unsigned int							 nr_block_levels		= pmzca->nr_block_levels;
	const unsigned int							 nr_alignment_levels	= pmzca->nr_alignment_levels;

	debug_printf_trace("physmemzone=%p,physmemmap=%p,memory_allocator=%p,nr_block_levels=%u,nr_alignment_level=%u",
		physmemzone, physmemmap, memory_allocator, nr_block_levels, nr_alignment_levels);

	function_precondition ( physmemmap != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( nr_block_levels > 0 );
	function_precondition ( nr_alignment_levels > 0 );

	function_precondition ( physmemmap->map != NULL );
	function_precondition ( physmemmap->nr_regions > 0 );

	debug_printf_trace("initializing physmemzone ‘%s’ (%p)... ", mm_physmemzone_name(physmemzone), physmemzone);
	debugv_printf_trace("sizeof(mm_physpage_t)=%zu.", sizeof(mm_physpage_t));
	debugv_printf_trace("alignof(mm_physpage_t)=%d.", alignof(mm_physpage_t));
	debugv_printf_trace("sizeof(mm_physmemzone_pagelist_t)=%zu.", sizeof(mm_physmemzone_pagelist_t));
	debugv_printf_trace("alignof(mm_physmemzone_pagelist_t)=%d.", alignof(mm_physmemzone_pagelist_t));
	debugv_printf_trace("sizeof(mm_physmemzone_freelist_t)=%zu.", sizeof(mm_physmemzone_freelist_t));
	debugv_printf_trace("alignof(mm_physmemzone_freelist_t)=%d.", alignof(mm_physmemzone_freelist_t));
	debugv_printf_trace("physmemmap->nr_regions=%lu.", physmemmap->nr_regions);

	unsigned long nr_max_pages = 0;
	unsigned long nr_regions = 0;

	/* Calculate the number of pages needed to support the given physical memory map @physmemmap. */
	for ( unsigned long region_idx = 0; region_idx < physmemmap->nr_regions; ++region_idx ) {
		debugv_printf_trace("physmemmap->map[%lu].type=%d.", region_idx, physmemmap->map[region_idx].type);
		debugv_printf_trace("physmemmap->map[%lu].size=%zu.", region_idx, physmemmap->map[region_idx].size);
		if ( physmemmap->map[region_idx].type != mm_PhysMem_Type_RAM ) continue;
		nr_max_pages += physmemmap->map[region_idx].size / PAGE_SIZE;
		nr_regions++;
	}

	assert ( nr_max_pages > 0 );

	debug_printf_trace("Total pages of RAM: %lu [over %lu region(s) of physical memory].", nr_max_pages, nr_regions);

	assert ( !__check_for_multiplication_overflow(nr_regions, sizeof(Physical_MemoryMap_table_t)) );

	Physical_MemoryMap_table_t *const zone_physmemmap =
		memory_allocate_aligned(memory_allocator, nr_regions * sizeof(Physical_MemoryMap_table_t), sizeof(long));

	if ( unlikely ( zone_physmemmap == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	for ( unsigned long region_idx = 0; region_idx < nr_regions; ++region_idx )
		zone_physmemmap[region_idx] = physmemmap[region_idx];

	physmemzone->physmemmap			= zone_physmemmap;
	physmemzone->start_physaddr	= zone_physmemmap->map[0].base_addr;
	physmemzone->end_physaddr		=	  zone_physmemmap->map[zone_physmemmap->nr_regions - 1].base_addr
												+ zone_physmemmap->map[zone_physmemmap->nr_regions - 1].size - 1;
	physmemzone->size					= physmemzone->end_physaddr - physmemzone->start_physaddr + 1;

	status_t status = __sys_Status_ERROR_General_Fault;
	mm_physpage_t* pages_descs = NULL;

	do {

		/* Allocate the page descriptors table. */
		status = allocate_page_descriptors(physmemzone, memory_allocator, nr_max_pages);
		if ( unlikely ( status != SUCCESS ) )
			break;

		/* Allocate the page blocks. */
		status = allocate_page_blocks_freelist(physmemzone, memory_allocator, nr_block_levels, nr_alignment_levels);
		if ( unlikely ( status != SUCCESS ) )
			break;

#if 0
		status = allocate_freepages_mapping_bitmap(physmemzone, memory_allocator);
		if ( unlikely ( status != SUCCESS ) )
			break;

		status = allocate_pageblocks_mapping_tree(physmemzone, memory_allocator);
		if ( unlikely ( status != SUCCESS ) )
			break;
#endif

		/* Initialize the physical page descriptors for this physmemzone. */
		status = init_page_descriptors(physmemzone, memory_allocator);
		if ( unlikely ( status != SUCCESS ) )
			break;

#ifdef CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS
		init_statistics_bookkeeping(physmemzone, memory_allocator);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {
		assert ( !__ulong_check_for_multiplication_overflow(nr_max_pages, sizeof(*physmemzone->page_descriptors)) );
		memory_free(memory_allocator, pages_descs);//, nr_max_pages * sizeof(*physmemzone->page_descriptors));
		assert ( !__ulong_check_for_multiplication_overflow(nr_regions, sizeof(Physical_MemoryMap_table_t)) );
		memory_free(memory_allocator, zone_physmemmap);//, nr_regions * sizeof(Physical_MemoryMap_table_t));
		return status;
	}

	cpuidx_t cpuidx;

	physmemzone->pgfl_global_pageblocks->free_bitmap = 0;

	for_each_cpu_index_in_system(cpuidx)
		__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->free_bitmap = 0;

	for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
		physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].free_bitmap = 0;
		for_each_cpu_index_in_system(cpuidx)
			__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].free_bitmap = 0;
	}

	debug_printf_trace("COMPLETED: Initialized physical memory zone ‘%s’ at %p.", mm_physmemzone_name(physmemzone), physmemzone);

	function_postcondition ( physmemzone != NULL );

	function_postcondition_loop (
		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
				 mm_physpage_pagelist_is_empty(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx)
			for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl)
				for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
					mm_physpage_pagelist_is_empty(
						&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) );

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : physmemzone_add_pages_to_global_freelists
 * Description    : Add a number of physical memory pages [@base_ppn+nr_pages) that will be available for page
 *                  allocations.
 ******************************************************************************************************************/

extern status_t
physmemzone_add_pages_to_global_freelists (physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,base_ppn=%lu,nr_pages=%lu", physmemzone, base_ppn, nr_pages);

	function_precondition ( physmemzone != NULL );
	function_precondition ( nr_pages > 0 );

#if 0
	function_precondition ( base_ppn >= mm_ppn_of_physaddr(physmemzone->start_physaddr) );
	function_precondition ( base_ppn <= mm_ppn_of_physaddr(physmemzone->end_physaddr) );
	function_precondition ( (base_ppn + nr_pages) <= mm_ppn_of_physaddr(physmemzone->end_physaddr) );
#else
	if ( mm_physaddr_of_ppn(base_ppn) < physmemzone->start_physaddr )
		base_ppn = mm_ppn_of_physaddr(physmemzone->start_physaddr);

	if ( mm_physaddr_of_ppn(base_ppn + nr_pages) > physmemzone->end_physaddr )
		nr_pages = mm_ppn_of_physaddr(physmemzone->end_physaddr) - base_ppn;
#endif

	debug_printf_trace("end_physaddr=%pa", physmemzone->end_physaddr);

	function_precondition ( base_ppn >= mm_ppn_of_physaddr(physmemzone->start_physaddr) );
	function_precondition ( base_ppn <= mm_ppn_of_physaddr(physmemzone->end_physaddr) );
	function_precondition ( (base_ppn + nr_pages) <= mm_ppn_of_physaddr(physmemzone->end_physaddr) );

	ON_DEBUG ( const unsigned long kernel_image_start_ppn = mm_ppn_of_physaddr(__sys_kernel_image_segment->seg_address.physical.base.address) );
	ON_DEBUG ( const unsigned long kernel_image_end_ppn = mm_ppn_of_physaddr(__sys_kernel_image_segment->seg_address.physical.end.address) );

	function_precondition ( kernel_image_start_ppn <= kernel_image_end_ppn );
	function_precondition ( (base_ppn + nr_pages - 1) < kernel_image_start_ppn || base_ppn > kernel_image_end_ppn );

	unsigned long pgdescidx = 0;
	const mm_physpage_t *const pgdesc = physmemzone_ppn_to_page(physmemzone, base_ppn, &pgdescidx);

	if ( pgdesc == NULL ) {
		debug_printf_trace("ERROR: Could not add %lu more page descriptors (out of memory) to physmemzone %p(‘%s’).",
			nr_pages, physmemzone, mm_physmemzone_name(physmemzone));
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	assert ( mm_physpage_ppn(pgdesc) == base_ppn );

	ON_FUNCTION_TRACE (const unsigned long pgdesc_eidx = pgdescidx + (nr_pages - 1));	/* @nr_pages >= 1 */

	debug_printf_trace("Adding pages [%p(idx=%lu)..%p(idx=%lu] to the global freelist of physmemzone %p(‘%s’)...",
		pgdesc, pgdescidx, pgdesc + pgdesc_eidx, pgdesc_eidx, physmemzone, mm_physmemzone_name(physmemzone));

	/*
	 * _________________________________________________________________________________________________
	 * Add pages to the buddy page blocks freelist.
	 */
	status_t status = add_pages_to_global_blocks_freelists(physmemzone, base_ppn, nr_pages);

	if ( unlikely ( status != SUCCESS ) )
		return status;

#ifdef DEBUG
	for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
		debug_printf_trace("physmemzone->pgfl_global_pageblocks[blk_lvl=%u].freebmp=0x%8.8x",
								 blk_lvl, physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].free_bitmap);
#endif /* DEBUG */

	debug_printf_trace("Added a total of %'lu pages (total of %'zu bytes) to the global freelist of physmemzone ‘%s’ (%p).",
		nr_pages, nr_pages * PAGE_SIZE, mm_physmemzone_name(physmemzone), physmemzone);

#ifdef DEBUG
	{
		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
			bool found = false;
			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {
				if ( (physmemzone->pgfl_global_pageblocks->free_bitmap & (1UL << blk_lvl)) )
					if ( !mm_physpage_pagelist_is_empty(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) )
						found = true;
				function_postcondition ( 		((physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].free_bitmap & (1UL << align_lvl))
													&& !mm_physpage_pagelist_is_empty(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list))
												||		(!(physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].free_bitmap & (1UL << align_lvl))
													&& mm_physpage_pagelist_is_empty(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list)) );
			}
			function_postcondition ( ((physmemzone->pgfl_global_pageblocks->free_bitmap & (1UL << blk_lvl)) && found)
											|| (!(physmemzone->pgfl_global_pageblocks->free_bitmap & (1UL << blk_lvl)) && !found) );
		}
	}
#endif /* DEBUG */

	return SUCCESS;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Names : physmemzone_add_pages_to_cpulocal_freelists
 * Description    : Add a number of physical memory pages [@base_ppn+nr_pages) that will be available for CPU-local
 *                  page allocations.
 *******************************************************************************************************************/

extern status_t
physmemzone_add_pages_to_cpulocal_freelists (physical_memory_zone_t* physmemzone, mm_ppn_t base_ppn, unsigned long nr_pages,
															const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,base_ppn=%lu,nr_pages=%lu,cpuidx=%lu", physmemzone, base_ppn, nr_pages, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( nr_pages > 0 );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	function_precondition ( base_ppn >= mm_ppn_of_physaddr(physmemzone->start_physaddr) );
	function_precondition ( base_ppn <= mm_ppn_of_physaddr(physmemzone->end_physaddr) );
	function_precondition ( (base_ppn + nr_pages) <= mm_ppn_of_physaddr(physmemzone->end_physaddr + 1) );

	debug_printf_function_trace("end_physaddr=%pas.\n", physmemzone->end_physaddr);

	unsigned long pgdescidx = 0;
	const mm_physpage_t *const pgdesc = physmemzone_ppn_to_page(physmemzone, base_ppn, &pgdescidx);

	if ( pgdesc == NULL ) {
		debug_printf_trace("ERROR: Could not add %lu more page descriptors to CPU-local (out of memory).", nr_pages);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	assert ( mm_physpage_ppn(pgdesc) == base_ppn );

	const unsigned long pgdesc_eidx = pgdescidx + (nr_pages - 1);	/* @nr_pages >= 1 */

	/*
	 * _________________________________________________________________________________________________
	 * Add pages to the CPU-local buddy blocks freelist.
	 */

	debug_printf_trace("Adding pages to the CPU-local block freelist of physmemzone ‘%s’ (%p) for cpuidx %u... ",
		mm_physmemzone_name(physmemzone), physmemzone, cpuidx);

	/* update the page blocks freelist to reflect the new added pages. */
	status_t status = add_pages_to_cpulocal_blocks_freelists(physmemzone, pgdescidx, pgdesc_eidx, cpuidx);

	if ( unlikely ( status != SUCCESS ) )
		return status;

#ifdef DEBUG
	{
		cpuidx_t _cpuidx;
		for_each_cpu_index_in_system(_cpuidx)
			for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
				bool found = false;
				for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {
					if ( (__mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->free_bitmap & (1UL << blk_lvl)) )
						if ( !mm_physpage_pagelist_is_empty(&__mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) )
							found = true;
					function_postcondition ( 		((__mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].free_bitmap & (1UL << align_lvl))
														&& !mm_physpage_pagelist_is_empty(&__mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list))
													||		(!(__mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].free_bitmap & (1UL << align_lvl))
														&& mm_physpage_pagelist_is_empty(&__mm_percpu(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list)) );
				}
				function_postcondition ( ((physmemzone->pgfl_global_pageblocks->free_bitmap & (1UL << blk_lvl)) && found)
												|| (!(physmemzone->pgfl_global_pageblocks->free_bitmap & (1UL << blk_lvl)) && !found) );
			}
	}
#endif /* DEBUG */

	debug_printf_trace("Added %'lu new pages (total of %'zu bytes) to the CPU-local (cpuidx=%u) block freelist of physmemzone %p (%s)... ",
		nr_pages, nr_pages * PAGE_SIZE, cpuidx, physmemzone, mm_physmemzone_name(physmemzone));

	function_postcondition_loop (
		for ( unsigned long idx = pgdescidx; idx <= pgdesc_eidx; ++idx ),
			((mm_physpage_is_free(&physmemzone->page_descriptors[idx]) && !mm_physpage_pagelist_is_empty(&physmemzone->page_descriptors[idx].freelist))
				|| (!mm_physpage_is_free(&physmemzone->page_descriptors[idx]) && mm_physpage_pagelist_is_empty(&physmemzone->page_descriptors[idx].freelist)))
			 && ((mm_physpage_is_blkhead(&physmemzone->page_descriptors[idx]) && !mm_physpage_pagelist_is_empty(&physmemzone->page_descriptors[idx].freelist))
				|| (!mm_physpage_is_blkhead(&physmemzone->page_descriptors[idx]) && mm_physpage_pagelist_is_empty(&physmemzone->page_descriptors[idx].freelist))) );

	function_postcondition_loop (
		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
				((__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].free_bitmap & (1UL << align_lvl))
					&& (!mm_physpage_pagelist_is_empty(&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list)))
					|| (!(__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].free_bitmap & (1UL << align_lvl))
					&& (mm_physpage_pagelist_is_empty(&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list)))
	);

	return SUCCESS;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : physmemzone_remove_free_pages
 * Description    : Remove a number of pages [@base_ppn+nr_pages) from the physical page allocator.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes          : The physical memory should have been initialized and ready for use before calling
 *                  this function.
 ******************************************************************************************************************/

extern status_t
physmemzone_remove_free_pages (physical_memory_zone_t *const physmemzone, const mm_ppn_t base_ppn, const unsigned long _nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,base_ppn=%lu,nr_pages=%lu", physmemzone, base_ppn, _nr_pages);

	function_precondition ( physmemzone != NULL );
	function_precondition ( _nr_pages > 0 );
	function_precondition ( physmemzone->page_descriptors != NULL );

	if ( unlikely ( physmemzone->nr_pages == 0 ) ) {
		debug_printf_trace("ERROR: Could not remove %lu page descriptors: Physical memoy zone ‘%s’ (%p) no associated pages",
			_nr_pages, mm_physmemzone_name(physmemzone), physmemzone);
		return __sys_Status_ERROR_Out_Of_Bounds;
	}

	const mm_ppn_t first_ppn = mm_physpage_ppn(&physmemzone->page_descriptors[0]);
	const mm_ppn_t end_ppn = mm_physpage_ppn(&physmemzone->page_descriptors[min(_nr_pages, physmemzone->nr_pages) - 1]);

	assert ( end_ppn >= first_ppn );

	const unsigned long nr_pages = end_ppn - first_ppn + 1;

	if ( unlikely ( !(base_ppn >= first_ppn && base_ppn <= end_ppn) ) ) {
		debug_printf_trace("ERROR: Could not remove %lu page descriptors: PPN range [%lu, %lu] is out of bounds of valid range [%lu, %lu]",
			nr_pages, base_ppn, base_ppn + nr_pages - 1, first_ppn, end_ppn);
		return __sys_Status_ERROR_Out_Of_Bounds;
	}

	unsigned long pgdescidx = 0;
	ON_DEBUG ( const mm_physpage_t *const pgdesc = physmemzone_ppn_to_page(physmemzone, base_ppn, &pgdescidx) );

	assert ( pgdesc != NULL );
	assert ( mm_physpage_ppn(pgdesc) == base_ppn );

	assert ( nr_pages > 0 );
	assert ( !__check_for_addition_overflow(pgdescidx, (nr_pages) - 1) );

	const unsigned long pgdesc_eidx = pgdescidx + (nr_pages - 1);		/* @nr_pages > 0 */

	/*
	 * _________________________________________________________________________________________________
	 * Remove pages from the freelist.
	 */

#if 0
	debug_printf_trace("Removing pages (page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p,) - "
			"(page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p) from from the freelist of physmemzone ‘%s’ (%p)... ",
		pgdesc, mm_physpage_ppn(pgdesc), mm_physpage_physical_address(pgdesc), mm_physpage_virtual_address(pgdesc),
		pgdesc + nr_pages - 1, mm_physpage_ppn(pgdesc + nr_pages - 1), mm_physpage_physical_address(pgdesc + nr_pages - 1),
		mm_physpage_virtual_address(pgdesc + nr_pages - 1), mm_physmemzone_name(physmemzone), physmemzone);
#endif

	while ( pgdescidx <= pgdesc_eidx ) {

		reference_counter_init(mm_physpage_refcounter(&physmemzone->page_descriptors[pgdescidx]));
		assert ( reference_counter_read(mm_physpage_refcounter(&physmemzone->page_descriptors[pgdescidx])) == 1 );

		assert ( pgdescidx <= pgdesc_eidx );
		mm_physpage_t *const page = &physmemzone->page_descriptors[pgdescidx++];

		debugv_printf_trace("Removing physical page (page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p) from the freelist of physmemzone allocator ‘%s’ (%p)... ",
			page, mm_physpage_ppn(page), mm_physpage_physical_address(page), mm_physpage_virtual_address(page),
			mm_physmemzone_name(physmemzone), physmemzone);

		mm_physpage_pagelist_remove(&page->freelist);
	}

	/* TODO: Changing from scanning the block levels list to acquire the actual list the removed page was part of
	 *       and only check that list for emptiness. */
	for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl )
			if ( mm_physpage_pagelist_is_empty(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) )
				physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].free_bitmap &= ~(1UL << align_lvl);

	cpuidx_t _cpuidx;

	/* TODO: Changing from scanning the block levels list to acquire the actual list the removed page was part of
	 *       and only check that list for emptiness. */
	for_each_cpu_index_in_system(_cpuidx) {
		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl )
				if ( mm_physpage_pagelist_is_empty(&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) )
				__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].free_bitmap &= ~(1UL << align_lvl);
		function_postcondition_loop (
			for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
				for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
					debug_physpage_validate_pagelist(&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, _cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) )
	}

	debug_printf_trace("Removed %lu pages (total of %zu bytes) from the freelist of physmemzone %p (%s)... ",
		nr_pages, nr_pages * PAGE_SIZE, physmemzone, mm_physmemzone_name(physmemzone));

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : physmemzone_ppn_to_page
 * Description   : Return the page descriptor in the memory zone @physmemzone associated with the physical page
 *                 number (ppn) @ppn and optionally the page index within the page descriptors table of the zone.
 *****************************************************************************************************************/

extern mm_physpage_t *
physmemzone_ppn_to_page (const physical_memory_zone_t* physmemzone, const mm_ppn_t ppn, unsigned long *const idxp)
{
	debug_printf_function_trace("physmemzone=%p,ppn=%lu,idxp=%p", physmemzone, ppn, idxp);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->page_descriptors != NULL );

	mm_physpage_t *const page = binary_search(&ppn, physmemzone->page_descriptors,
															physmemzone->nr_pages, sizeof(mm_physpage_t), _compare_pages_by_ppn, NULL);

	if ( page == NULL ) {
		debug_printf_trace("Could not find a physical page descriptor that is associated with ppn %lu in physmemzone %p (%s).",
			ppn, physmemzone, mm_physmemzone_name(physmemzone));
		return NULL;
	}

	const unsigned long pgidx = page - physmemzone->page_descriptors;

	if ( idxp != NULL )
		*idxp = pgidx;

	debug_printf_trace("The physical page descriptor that is associated with ppn %lu in physmemzone %p (%s) is %p.",
		ppn, physmemzone, mm_physmemzone_name(physmemzone), page);

	function_postcondition ( mm_physpage_ppn(page) == ppn );
	function_postcondition ( pgidx < physmemzone->nr_pages );
	function_postcondition ( mm_physpage_ppn(page) == mm_physpage_ppn(&physmemzone->page_descriptors[pgidx]) );

	return page;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : allocate_page_descriptors
 * Description   : Reserve a number of pages (@nr_pages) in a bootstrap memory allocator @memory_allocator
 *                 starting from a given physical page number (ppn).
 * ---------------------------------------------------------------------------------------------------------
 * Return        : Return the physical address of the page reserved (@p).
 ***********************************************************************************************************/

static status_t
allocate_page_descriptors (physical_memory_zone_t *const physmemzone, const memory_allocator_t *const memory_allocator,
									const unsigned long nr_physmem_pages)
{
	debug_printf_function_trace("physmemzone=%p,memory_allocator=%p,nr_physmem_pages=%zu",
		physmemzone, memory_allocator, nr_physmem_pages);

	function_precondition ( physmemzone != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( nr_physmem_pages > 0 );

	debug_printf_trace("Allocating %zu physical memory pages from memory_allocator %p for the physmemzone at %p... ",
		nr_physmem_pages, memory_allocator, physmemzone);

	debug_printf_trace("sizeof(mm_physpage_t)=%zu bytes.", sizeof(mm_physpage_t));
	debug_printf_trace("alignof(mm_physpage_t)=%zu bytes.", alignof(mm_physpage_t));

	assert ( !__ulong_check_for_addition_overflow(nr_physmem_pages, sizeof(mm_physpage_t)) );

	/* allocate physical memory for the pages descriptors table. */
	const unsigned long pagearray_size	= nr_physmem_pages * sizeof(mm_physpage_t);
	mm_physpage_t *const pages_tbl		= memory_zallocate_aligned(memory_allocator, pagearray_size, alignof(mm_physpage_t));

	if ( unlikely ( pages_tbl == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const Physical_MemoryMap_table_t *const physmemmap = physmemzone->physmemmap;
	assert ( physmemmap != NULL );

	unsigned long nr_regions = 0;
	mm_physpage_t** page_rgns_tbl = NULL;

	for ( unsigned long region_idx = 0; region_idx < physmemmap->nr_regions; ++region_idx )
		if ( physmemmap->map[region_idx].type == mm_PhysMem_Type_RAM )
			nr_regions++;

	assert ( nr_regions > 0 );
	assert ( !__ulong_check_for_addition_overflow(nr_regions, sizeof(mm_physpage_t*)) );

	page_rgns_tbl = memory_zallocate_aligned(memory_allocator, nr_regions * sizeof(mm_physpage_t*), sizeof(long));
	if ( unlikely ( page_rgns_tbl == NULL ) ) {
		memory_free(memory_allocator, pages_tbl);//, pagearray_size);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	assert ( physmemzone->page_descriptors == NULL );
	assert ( physmemzone->page_regions_table == NULL );

	physmemzone->page_descriptors 	= pages_tbl;
	physmemzone->nr_pages				= nr_physmem_pages;
	physmemzone->page_regions_table	= page_rgns_tbl;
	physmemzone->nr_max_page_regions	= nr_regions;
	physmemzone->nr_page_regions		= 0;

	debug_printf_trace("Allocated %zu bytes of physical memory for the %lu system pages descriptors table at %p.",
		pagearray_size, physmemzone->nr_pages, physmemzone->page_descriptors);

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : allocate_page_blocks_freelist
 * Description   : Reserve a number of pages (@nr_pages) in a bootstrap memory allocator @memory_allocator
 *                 starting from a given physical page number (ppn, aka Page Frame Number, or pfn).
 * ---------------------------------------------------------------------------------------------------------
 * Return        : Return the physical address of the page reserved (@p).
 ***********************************************************************************************************/

static status_t
allocate_page_blocks_freelist (physical_memory_zone_t *const physmemzone, const memory_allocator_t *const memory_allocator,
										 const unsigned int nr_block_levels, const unsigned int nr_alignment_levels)
{
	debug_printf_function_trace("physmemzone=%p,memory_allocator=%p,nr_block_levels=%u,nr_alignment_levels=%u",
		physmemzone, memory_allocator, nr_block_levels, nr_alignment_levels);

	function_precondition ( physmemzone != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( nr_block_levels > 0 );
	function_precondition ( nr_alignment_levels > 0 );

	debug_printf_trace("Allocating the page block freelists for %u alignment and %u page block levels of physmemzone ‘%s’ (%p)... ",
							 nr_alignment_levels, nr_block_levels, mm_physmemzone_name(physmemzone), physmemzone);

	/*
	 * Allocate physical memory for the page blocks tables.
	 */

	assert ( !__check_for_multiplication_overflow(nr_block_levels, sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists)) );
	assert ( !__ulong_check_for_multiplication_overflow(nr_alignment_levels, sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists->align_pagelists)) );
	assert ( !__check_for_multiplication_overflow(sizeof(*physmemzone->pgfl_global_pageblocks),
																 nr_block_levels * sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists)) );
	assert ( !__check_for_multiplication_overflow(sizeof(*physmemzone->pgfl_global_pageblocks)
																 + nr_block_levels * sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists),
																 nr_alignment_levels * sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists->align_pagelists)) );

	const size_t freelists_size =
		align_up_to(
			  sizeof(*physmemzone->pgfl_global_pageblocks)
				+ nr_block_levels * (sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists)
				+ nr_alignment_levels * sizeof(*physmemzone->pgfl_global_pageblocks->blk_pagelists->align_pagelists)),
			CACHE_LINE_SIZE);

	mm_physmemzone_freelist_t *const global_freelists =
		memory_zallocate_aligned(memory_allocator, freelists_size, alignof(mm_physmemzone_freelist_t));

	if ( unlikely ( global_freelists == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	debug_printf_trace("Allocated %zu bytes for the global pageblock freelists at %p of physical memory zone %p (‘%s’).",
		freelists_size, global_freelists, physmemzone, mm_physmemzone_name(physmemzone));

	assert ( !__ulong_check_for_addition_overflow(__static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks), freelists_size) );

	const size_t cpulocal_freelists_size =
		align_up_to(
			__static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) * freelists_size,
			CACHE_LINE_SIZE
		);

	mm_physmemzone_freelist_t *const cpulocal_freelists =
		memory_zallocate_aligned(memory_allocator, cpulocal_freelists_size, alignof(mm_physmemzone_freelist_t));

	if ( unlikely ( cpulocal_freelists == NULL ) ) {
		memory_free(memory_allocator, global_freelists);//, freelists_size);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	debug_printf_trace("Allocated %zu bytes for the CPU-local pageblocks freelist at %p of physical memory zone %p (‘%s’).",
		cpulocal_freelists_size, cpulocal_freelists, physmemzone, mm_physmemzone_name(physmemzone));

	debug_printf_trace("Allocation of all freelists of physmemzone ‘%s’ (%p) was successful.",
		mm_physmemzone_name(physmemzone), physmemzone);

	physmemzone->nr_pgfl_block_levels = nr_block_levels;
	physmemzone->nr_pgfl_alignment_levels = nr_alignment_levels;

	debug_printf_trace("Initializing global physical pageblocks freelists of physmemzone ‘%s’ (%p)...",
		mm_physmemzone_name(physmemzone), physmemzone);

	/* _________________________________________________________________________
	 * Initializing the global pageblock freelists.
	 */

	global_freelists->blk_pagelists = (void *) ((char *) global_freelists + sizeof(*physmemzone->pgfl_global_pageblocks));
	global_freelists->free_bitmap = 0;

	global_freelists->blk_pagelists[0].align_pagelists = (void *) &global_freelists->blk_pagelists[physmemzone->nr_pgfl_block_levels];
	global_freelists->blk_pagelists[0].free_bitmap = 0;

	for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

		mm_physmemzone_pagelist_init(&global_freelists->blk_pagelists[0].align_pagelists[align_lvl]);

		global_freelists->blk_pagelists[0].align_pagelists[align_lvl].list.blk_level = 0;
		global_freelists->blk_pagelists[0].align_pagelists[align_lvl].list.align_level = align_lvl;

		debug_printf_trace("Initialized the global physical pageblocks freelist %p (block level %u, alignment level %u) of physmemzone ‘%s’ (%p).",
			&global_freelists->blk_pagelists[0].align_pagelists[align_lvl].list, 0, align_lvl,
			mm_physmemzone_name(physmemzone), physmemzone);
	}

	for ( unsigned int blk_lvl = 1; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {

		global_freelists->blk_pagelists[blk_lvl].align_pagelists =
			global_freelists->blk_pagelists[blk_lvl - 1].align_pagelists + physmemzone->nr_pgfl_alignment_levels;

		global_freelists->blk_pagelists[blk_lvl].free_bitmap = 0;

		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

			mm_physmemzone_pagelist_init(&global_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl]);

			global_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list.blk_level = blk_lvl;
			global_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list.align_level = align_lvl;

			debug_printf_trace("Initialized the global physical pageblocks freelist %p (block level %u, alignment level %u) of physmemzone ‘%s’ (%p).",
				&global_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list, blk_lvl, align_lvl,
				mm_physmemzone_name(physmemzone), physmemzone);
		}
	}

	physmemzone->pgfl_global_pageblocks = global_freelists;

	assert_loop (
		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
				mm_physpage_pagelist_is_empty(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) );

	debug_printf_trace("Initializing CPU-local physical pageblocks freelists of physmemzone ‘%s’ (%p)...",
		mm_physmemzone_name(physmemzone), physmemzone);

	/* _________________________________________________________________________
	 * Initializing the CPU-local physical pageblock freelists.
	 */

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {

		debug_printf_trace("Initializing CPU-local physical pageblocks freelist of physmemzone ‘%s’ (%p) for cpuidx %u...",
			mm_physmemzone_name(physmemzone), physmemzone, cpuidx);

		assert ( !__check_for_multiplication_overflow((typeof(freelists_size))cpuidx, (typeof(cpuidx))freelists_size) );

		mm_physmemzone_freelist_t *const current_cpulocal_freelists = (void *) ((char *) cpulocal_freelists + cpuidx * freelists_size);
		assert ( is_pointer_aligned_to(current_cpulocal_freelists, CACHE_LINE_SIZE) );

		current_cpulocal_freelists->blk_pagelists =
			(void *) ((char*) current_cpulocal_freelists + sizeof(*current_cpulocal_freelists->blk_pagelists));

		current_cpulocal_freelists->free_bitmap = 0;

		current_cpulocal_freelists->blk_pagelists[0].align_pagelists =
			(void *) &current_cpulocal_freelists->blk_pagelists[physmemzone->nr_pgfl_block_levels];

		current_cpulocal_freelists->blk_pagelists[0].free_bitmap = 0;

		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

			mm_physmemzone_pagelist_init(&current_cpulocal_freelists->blk_pagelists[0].align_pagelists[align_lvl]);

			current_cpulocal_freelists->blk_pagelists[0].align_pagelists[align_lvl].list.blk_level = 0;
			current_cpulocal_freelists->blk_pagelists[0].align_pagelists[align_lvl].list.align_level = align_lvl;

			debug_printf_trace("Initialized the CPU-local physical pageblocks freelist %p (CPU %u, block level %u, alignment level %u) of physmemzone ‘%s’ (%p).",
				&current_cpulocal_freelists->blk_pagelists[0].align_pagelists[align_lvl].list,
				cpuidx, 0, align_lvl, mm_physmemzone_name(physmemzone), physmemzone);
		}

		for ( unsigned int blk_lvl = 1; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {

			 current_cpulocal_freelists->blk_pagelists[blk_lvl].align_pagelists =
			 	  current_cpulocal_freelists->blk_pagelists[blk_lvl - 1].align_pagelists + physmemzone->nr_pgfl_alignment_levels;

			current_cpulocal_freelists->blk_pagelists[blk_lvl].free_bitmap = 0;

			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

				mm_physmemzone_pagelist_init(&current_cpulocal_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl]);

				current_cpulocal_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list.blk_level = blk_lvl;
				current_cpulocal_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list.align_level = align_lvl;

				debug_printf_trace("Initialized the CPU-local physical pageblocks freelist %p (CPU %u, block level %u, alignment level %u) of physmemzone ‘%s’ (%p).",
					&current_cpulocal_freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list,
					cpuidx, blk_lvl, align_lvl, mm_physmemzone_name(physmemzone), physmemzone);
			}
		}

		__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx) = current_cpulocal_freelists;

	} /* for_each_cpu_index_in_system */

	assert_loop (
		for_each_cpu_index_in_system(cpuidx)
			for ( unsigned long blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
				for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
					mm_physpage_pagelist_is_empty(
						&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) );

	debug_printf_trace("SUCCESS: The pageblocks freelists of physical memory zone ‘%s’ (%p) has been successfully allocated.",
		mm_physmemzone_name(physmemzone), physmemzone);
	debug_printf_trace("Physical memory zone ‘%s’ (%p) has %lu levels of aligned pageblocks and %lu levels [%'zu bytes - %'zu bytes] of block pages.",
		mm_physmemzone_name(physmemzone), physmemzone, nr_alignment_levels, nr_block_levels, 1 * PAGE_SIZE, (1UL << nr_block_levels) * PAGE_SIZE);

	debug_printf_trace("Allocated %zu bytes of physical memory for the page blocks freelists of physmemzone ‘%s’ (%p).",
		freelists_size + cpulocal_freelists_size, mm_physmemzone_name(physmemzone), physmemzone);

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : allocate_freepages_mapping_bitmap
 * Description   : Allocate memory for the physical memory zone's pages map bitmap data structure from the
 *                 bootstrap memory allocator @memory_allocator.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS if the allocation completed successfully, otherwise an error descriptor.
 ***********************************************************************************************************/

#if 0
static status_t
allocate_freepages_mapping_bitmap (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator)
{
	debug_printf_function_trace("physmemzone=%p,memory_allocator=%p", physmemzone, memory_allocator);

	function_precondition ( physmemzone != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );

	debug_printf_trace("Allocating the pages map bitmap for %lu pages of physmemzone %p... ", physmemzone->nr_pages, physmemzone);

//	define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate memory for the pages map bitmap of physmemzone");
//	return function_error_reference(Status_Code_ERROR_Out_Of_Memory);

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : allocate_page_blocks_mapping_tree
 * Description   : Allocate memory for the physical memory zone's pages mapping binary search tree from the
 *                 bootstrap memory allocator @memory_allocator.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS if the allocation completed successfully, otherwise an error descriptor.
 ***********************************************************************************************************/

static status_t
allocate_pageblocks_mapping_tree (physical_memory_zone_t* physmemzone, const memory_allocator_t* memory_allocator)
{
	debug_printf_function_trace("physmemzone=%p,memory_allocator=%p", physmemzone, memory_allocator);

	function_precondition ( physmemzone != NULL );
	function_precondition ( memory_allocator != NULL );

	function_precondition ( physmemzone->page_descriptors != NULL );
	function_precondition ( physmemzone->nr_pages > 0 );

//	define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate memory for the pages mapping tree of physmemzone");
//	return function_error_reference(Status_Code_ERROR_Out_Of_Memory);

	debug_printf_trace("Allocating the page block mapping tree for %lu pages of physmemzone %p... ", physmemzone->nr_pages, physmemzone);

	/*
	 * Computing the size of the balanced binary search tree (BST) for the @nr_pages managed by the @physmemzone:
	 *  1. Total number of nodes in a balanced binary search tree (BST) is 1 + 2 + 4 + 8 + ... + 2n = 2n - 1
	 *	 2. Total number of leaves in a balanced BST is (n + 1) / 2
	 * (Routing nodes are (internal) non-leaf nodes.)
	*/

#if 0
	assert ( !__check_for_addition_overflow(physmemzone->nr_pages, 1) );
	const unsigned long nr_leaves = (physmemzone->nr_pages + 1) / 2;
	assert ( !__check_for_multiplication_overflow(2, physmemzone->nr_pages - 1) );
	assert ( !__check_for_subtraction_underflow(2 * physmemzone->nr_pages - 1, nr_leaes) );
	const unsigned long nr_routing_nodes = (2 * physmemzone->nr_pages - 1) - nr_leaves;

	assert ( !__check_for_multiplication_overflow(nr_leaves, sizeof(mm_physmemzone_map_tree_leaf_t)) );
	const size_t total_leaves_size = nr_leaves * sizeof(mm_physmemzone_map_tree_leaf_t);

	assert ( !__check_for_multiplication_overflow(nr_routing_nodes, sizeof(mm_physmemzone_map_tree_node_t)) );
	const size_t total_routing_nodes_size = nr_routing_nodes * sizeof(mm_physmemzone_map_tree_node_t);

	assert ( !__check_for_addition_overflow(total_routing_nodes_size, total_leaves_size) );
	const size_t total_tree_size = total_routing_nodes_size + total_leaves_size;

	/*
	 * Allocate physical memory for the page blocks tables.
	 */

	physmemzone->pageblocks_mapping_tree =
		memory_zallocate_aligned(memory_allocator, total_tree_size, __sys_cacheline_size);

	if ( unlikely ( physmemzone->pageblocks_mapping_tree == NULL ) ) {
		define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate memory for the pages mapping tree of physmemzone");
		return function_error_reference(Status_Code_ERROR_Out_Of_Memory);
	}

	debug_printf_trace("Allocated %zu bytes for the pageblocks mapping tree at %p of physical memory zone %p (‘%s’).",
		total_tree_size, physmemzone->pageblocks_mapping_tree, physmemzone, mm_physmemzone_name(physmemzone));

	function_postcondition ( physmemzone->pageblocks_mapping_tree != NULL );
#endif

	return SUCCESS;
}
#endif

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : init_page_descriptors
 * Description   : Reserve a number of pages (@nr_pages) in the memory_allocator memory allocator @memory_allocator
 *                 starting from a given page frame number (ppn).
 * ------------------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS if the initialization completed successfully, otherwise an error descriptor.
 ********************************************************************************************************************/

static status_t
init_page_descriptors (physical_memory_zone_t *const physmemzone, const memory_allocator_t *const memory_allocator)
{
	debug_printf_function_trace("physmemzone=%p,memory_allocator=%p", physmemzone, memory_allocator);

	function_precondition ( physmemzone != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( physmemzone->physmemmap != NULL );
	function_precondition ( physmemzone->page_descriptors != NULL );

	debugv_printf_trace("physmemzone->global_freelists.pgfl_global_pageblocks=%p", physmemzone->pgfl_global_pageblocks);

	unsigned long pgdescidx = 0;
	unsigned long pgrgn_idx = 0;

	const Physical_MemoryMap_table_t *const physmemmap = physmemzone->physmemmap;
	assert ( physmemmap != NULL );

	/* Scan the given physical memory map @physmemmap initializing the pages descriptors of @physmemzone. */
	for ( unsigned long region_idx = 0; region_idx < physmemmap->nr_regions; ++region_idx ) {

		if ( physmemmap->map[region_idx].type != mm_PhysMem_Type_RAM )
			continue;

		const phys_addr_t region_base_physaddr		= physmemmap->map[region_idx].base_addr;
		const phys_addr_t region_end_physaddr		= region_base_physaddr + physmemmap->map[region_idx].size - 1;
		const phys_addr_t region_pgend_physaddr	= region_end_physaddr & ~PAGE_MASK;

		debug_printf_trace("region[%lu]: base_physaddr=%pa, end_physaddr=%pa, pgend_physaddr=%pa.",
			region_idx, region_base_physaddr, region_end_physaddr, region_pgend_physaddr);

		const unsigned long first_pgidx = pgdescidx;

		for ( phys_addr_t physaddr = region_base_physaddr;
				physaddr <= region_pgend_physaddr;
				physaddr += PAGE_SIZE )
		{
			debugv_printf_trace("Initializing the physical page (physaddr=%pa,ppn=%lu,page=%p)... ",
				physaddr, mm_ppn_of_physaddr(physaddr), &physmemzone->page_descriptors[pgdescidx]);

			if ( pgdescidx >= physmemzone->nr_pages ) {
				function_postcondition_loop (
					for ( unsigned long pgidx = 0; pgidx < pgdescidx; ++pgidx ),
							!mm_physpage_is_formatted(&physmemzone->page_descriptors[pgidx])
						&& mm_physpage_is_valid(&physmemzone->page_descriptors[pgidx]) )
				return __sys_Status_ERROR_Out_Of_Bounds;
			}

			assert ( pgdescidx < physmemzone->nr_pages );
			mm_physpage_t *const page = &physmemzone->page_descriptors[pgdescidx++];

			/* init the attributes and traits of the page */
			* ((phys_addr_t *) &page->physical_address)	= physaddr;
			page->virtual_address.pointer						= mm_phys_to_virt_addr(physaddr);
			page->physmemzone										= physmemzone;

			page->address_spaces	= NULL;
			page->permissions		= __mm_PHYSPAGE_PERMISSIONS_INIT;
			page->attributes		= __mm_PHYSPAGE_ATTRIBUTES_INIT;

			assert ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );

			mm_physpage_block_index(page) = 0;

			mm_physpage_is_formatted(page) = false;
			mm_physpage_is_cpulocal(page)	 = false;
			mm_physpage_is_isolated(page)	 = false;

			mm_physpage_pagelist_init(&page->freelist);
			mm_physpage_pagelist_init(&page->pagelist);

			page->freelist.blk_level = mm_physpage_block_index(page);
			page->freelist.align_level = mm_physpage_alignment_level(page);

			reference_counter_init(mm_physpage_refcounter(page));

			debugv_printf_trace("(page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p,refcout=%lu)",
				page, mm_physpage_ppn(page), mm_physpage_physical_address(page), mm_physpage_virtual_address(page),
				reference_counter_read(mm_physpage_refcounter(page)));

			assert ( reference_counter_read(mm_physpage_refcounter(page)) == 1 );
		}

		if ( pgrgn_idx < physmemzone->nr_max_page_regions ) {

			assert ( physmemzone->page_regions_table != NULL );

			physmemzone->page_regions_table[pgrgn_idx++] = &physmemzone->page_descriptors[first_pgidx];

			debug_printf_trace("Initializing physical page region %lu to (page=%p,phys=%pa,ppn=%lu)... ",
				pgrgn_idx - 1, physmemzone->page_regions_table[pgrgn_idx - 1],
				mm_physpage_physical_address(physmemzone->page_regions_table[pgrgn_idx - 1]),
				mm_physpage_ppn(physmemzone->page_regions_table[pgrgn_idx - 1]));
		}
	}

	physmemzone->nr_page_regions = pgrgn_idx;

	function_postcondition ( physmemzone->nr_page_regions > 0 );
	function_postcondition_loop (
		for ( unsigned long pgidx = 0; pgidx < physmemzone->nr_pages; ++pgidx ),
				!mm_physpage_is_formatted(&physmemzone->page_descriptors[pgidx])
			&& mm_physpage_is_valid(&physmemzone->page_descriptors[pgidx]) )

	return SUCCESS;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : init_freepages_mapping_bitmap
 * Description   : Initialize the physical page map of the pages managed by the physical memory zone @physmemzone.
 * ------------------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS if the initialization completed successfully, otherwise an error descriptor.
 ********************************************************************************************************************/

#if 0
static status_t
init_freepages_mapping_bitmap (physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemzone=%p", physmemzone);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->page_descriptors != NULL );
	function_precondition ( physmemzone->nr_pageblocks > 0 );

#if 0
	debugv_printf_trace("physmemzone->freepages_map_bitmap=%p,physmemzone->nr_pageblocks=%lu",
		physmemzone->freepages_map_bitmap, physmemzone->nr_pageblocks);

	static_bitmap_init_at(physmemzone->freepages_map_bitmap, physmemzone->nr_pages);
	bitmap_reset(physmemzone->freepages_map_bitmap);

	extern int printf(const char*,...);
	for_each_long_in_bitmap(physmemzone->freepages_map_bitmap,bits) {
		printf(__CONSOLE_ENDL "%s: bits=%16.16lx.", __func__, bits);
	}
	printf(__CONSOLE_ENDL "%s: ffz(bits)=%lu.", __func__, bitmap_ffz(physmemzone->freepages_map_bitmap));
	printf(__CONSOLE_ENDL "%s: flz(bits)=%lu.", __func__, bitmap_flz(physmemzone->freepages_map_bitmap));

	assert ( bitmap_numofbits(physmemzone->freepages_map_bitmap) >= physmemzone->nr_pages );
	assert ( bitmap_ffz(physmemzone->freepages_map_bitmap) == 0 );
	assert ( bitmap_flz(physmemzone->freepages_map_bitmap) == bitmap_numofbits(physmemzone->freepages_map_bitmap) - 1 );

	function_postcondition ( bitmap_numofbits(physmemzone->freepages_map_bitmap) >= physmemzone->nr_pages );
#endif

	return SUCCESS;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : init_pageblocks_mapping_tree
 * Description   : Reserve a number of pages (@nr_pages) in the memory_allocator memory allocator @memory_allocator
 *                 starting from a given page frame number (ppn).
 * ------------------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS if the initialization completed successfully, otherwise an error descriptor.
 ********************************************************************************************************************/

static status_t
init_pageblocks_mapping_tree (physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemzone=%p", physmemzone);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->page_descriptors != NULL );
	function_precondition ( physmemzone->pageblocks_mapping_tree != NULL );
	function_precondition ( physmemzone->nr_pageblocks > 0 );

	debugv_printf_trace("physmemzone->pageblocks_mapping_tree=%p,physmemzone->nr_pageblocks=%lu",
		physmemzone->pageblocks_mapping_tree, physmemzone->nr_pageblocks);

	return SUCCESS;
}
#endif

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : add_pages_to_freelists
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Reserve a page in the freelist @freelists of bootstrap memory allocator @memory_allocator.
 * -----------------------------------------------------------------------------------------------------------
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 *************************************************************************************************************/

static status_t
add_pages_to_freelists (physical_memory_zone_t *const physmemzone, mm_physmemzone_freelist_t *const freelists,
								const mm_ppn_t base_ppn, const unsigned long nr_pages, const bool is_cpulocal, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,freelists=%p,base_ppn=%lu,nr_pages=%zu,is_cpulocal=%d,cpuidx=%u",
		physmemzone, freelists, base_ppn, nr_pages, is_cpulocal, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( freelists != NULL );
	function_precondition ( nr_pages <= physmemzone->nr_pages );
	function_precondition ( (is_cpulocal && cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks))
									|| !is_cpulocal );

	function_precondition ( physmemzone->page_descriptors != NULL );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );

	debug_printf_trace("Adding pages to the blocks freelist %p of physmemzone ‘%s’ (%p)... ",
		freelists, mm_physmemzone_name(physmemzone), physmemzone);

#ifdef DEBUG_VERBOSE
	for ( unsigned long blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

			const mm_physpage_t* page_cursor;

			for_each_page_in_pagelist_forward (page_cursor, freelist, &freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) {
				debugv_printf_trace("BEFORE: fwd: (page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p,block_level=%u,alignment_level=%u)",
					page_cursor, mm_physpage_ppn(page_cursor), mm_physpage_physical_address(page_cursor), mm_physpage_virtual_address(page_cursor),
					mm_physpage_block_level(page_cursor), mm_physpage_alignment_level(page_cursor));
			}

			for_each_page_in_pagelist_backward (page_cursor, freelist, &freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) {
				debugv_printf_trace("BEFORE: bkwd: (page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p,block_level=%u,alignment_level=%u)",
					page_cursor, mm_physpage_ppn(page_cursor), mm_physpage_physical_address(page_cursor), mm_physpage_virtual_address(page_cursor),
					mm_physpage_block_level(page_cursor), mm_physpage_alignment_level(page_cursor));
			}
		}
	}
#endif /* DEBUG_VERBOSE */

	unsigned long total_pages = 0;

	const mm_ppn_t end_ppn = base_ppn + nr_pages - 1;	/* nr_pages > 0 */
	mm_ppn_t current_ppn = base_ppn;

	while ( current_ppn <= end_ppn ) {

		mm_physpage_t* pageblock = __mm_physpage_descriptor_of_ppn(physmemzone, current_ppn);

		assert ( mm_physpage_is_valid(pageblock) );
		assert ( mm_physpage_ppn(pageblock) == current_ppn );

		unsigned int block_level = physmemzone->nr_pgfl_block_levels - 1;

		while ( block_level > 0 ) {

			const mm_ppn_t buddy_ppn  = mm_physpage_buddy_ppn_at_level(pageblock, block_level);
			const mm_ppn_t merged_ppn = mm_physpage_merged_ppn(current_ppn, buddy_ppn);

			assert ( merged_ppn == current_ppn || merged_ppn == buddy_ppn );

			if ( merged_ppn >= current_ppn && (merged_ppn + (1ul << block_level)) <= end_ppn ) {
				pageblock = __mm_physpage_descriptor_of_ppn(physmemzone, merged_ppn);
				break;
			}

			block_level--;
		}

		const unsigned int alignment_level = mm_physpage_alignment_level(pageblock);

		assert ( block_level < physmemzone->nr_pgfl_block_levels );
		assert ( alignment_level < physmemzone->nr_pgfl_alignment_levels );

		mm_physmemzone_pagelist_t *const selected_freelist = &freelists->blk_pagelists[block_level].align_pagelists[alignment_level];

		debug_printf_trace("Adding physical pageblock to freelist %p of physmemzone ‘%s’ (%p): pg_ppns=[%lu,%lu] -> nr_pages=%lu -> merged_ppn=%lu (block_level=%u,alignment_level=%u)... ",
			freelists, mm_physmemzone_name(physmemzone), physmemzone, current_ppn, end_ppn,
			end_ppn - current_ppn + 1, mm_physpage_ppn(pageblock), block_level, alignment_level);

		pageblock->freelist.blk_level = block_level;
		pageblock->freelist.align_level = alignment_level;

		mm_physpage_is_formatted(pageblock)	= false;
		mm_physpage_is_cpulocal(pageblock)	= is_cpulocal;
		mm_physpage_block_index(pageblock)	= 0;

		if ( is_cpulocal )
			mm_physpage_cpulocal_index(pageblock) = cpuidx;

		assert ( mm_physpage_is_blkhead(pageblock) );

		/* Add @page to the blocks freelist (insert at the tail) */
		add_page_to_list_tail(&pageblock->freelist, selected_freelist);

		assert ( block_level < BITS_IN_LONG );
		assert ( block_level < physmemzone->nr_pgfl_block_levels );
		assert ( alignment_level < BITS_IN_LONG );

		freelists->free_bitmap |= (1ul << block_level);
		freelists->blk_pagelists[block_level].free_bitmap |= (1ul << alignment_level);

		ON_DEBUG ( const mm_ppn_t pageblock_ppn = mm_physpageblock_ppn(pageblock) );

		const unsigned long blk_lvl_pages = 1ul << block_level;

		/* Initialize the buddy pages of @page.
		 */
		for ( unsigned long idx = 1; idx < blk_lvl_pages; ++idx ) {

			mm_physpage_t *const buddy = pageblock + idx;

			cacheline_prefetch_write(buddy + 1);

			assert ( mm_physpage_is_valid(buddy) );
			assert ( mm_physpage_ppn(buddy) == pageblock_ppn + idx );

			mm_physpage_block_index(buddy) = idx;
			mm_physpage_pagelist_init(&buddy->freelist);

			reference_counter_init(mm_physpage_refcounter(buddy));

			assert ( !mm_physpage_is_blkhead(buddy) );

			assert ( buddy->freelist.previous == &buddy->freelist || buddy->freelist.previous->next != &buddy->freelist );
			assert ( buddy->freelist.next == &buddy->freelist || buddy->freelist.next->previous != &buddy->freelist );

			assert ( reference_counter_read(mm_physpage_refcounter(buddy)) == 1 );
		}

		current_ppn += (1UL << block_level);
		total_pages += (1UL << block_level);

		reference_counter_reset(mm_physpage_refcounter(pageblock));

		assert ( mm_physpage_is_blkhead(pageblock) );

		assert ( mm_physpage_block_level(pageblock) == block_level );
		assert ( mm_physpage_alignment_level(pageblock) == alignment_level );

		assert ( (pageblock->freelist.previous != &selected_freelist->list
					&& mm_physpage_is_valid(structof(pageblock->freelist.previous, freelist, mm_physpage_t)))
					|| pageblock->freelist.previous == &selected_freelist->list );

		assert ( (pageblock->freelist.next != &selected_freelist->list
					&& mm_physpage_is_valid(structof(pageblock->freelist.next, freelist, mm_physpage_t)))
					|| pageblock->freelist.next == &selected_freelist->list );

		assert ( selected_freelist->list.previous == &pageblock->freelist );
		assert ( pageblock->freelist.next == &selected_freelist->list );

		assert ( (mm_physpage_pagelist_is_empty(&selected_freelist->list) && selected_freelist->list.next == &pageblock->freelist)
					|| !mm_physpage_pagelist_is_empty(&selected_freelist->list) );
		assert ( (mm_physpage_pagelist_is_empty(&selected_freelist->list) && selected_freelist->list.previous == &pageblock->freelist)
					|| !mm_physpage_pagelist_is_empty(&selected_freelist->list) );

		assert ( pageblock->freelist.previous->next == &pageblock->freelist );
		assert ( pageblock->freelist.next->previous == &pageblock->freelist );

		assert ( pageblock->freelist.__previous_link_State == __mm_physpage_link_State_Consistent );
		assert ( pageblock->freelist.__next_link_State == __mm_physpage_link_State_Consistent );

		debug_printf_trace("Added the pageblock (page_desc=%p,physaddr=%pa,ppn=%lu,blk_lvl=%u,align_lvl=%u,is_free=%d) to block level %u and alignment level %u of freelist %p.",
			pageblock, mm_physpage_physical_address(pageblock), mm_physpage_ppn(pageblock),
			mm_physpage_block_level(pageblock), mm_physpage_alignment_level(pageblock), mm_physpage_is_free(pageblock),
			block_level, alignment_level, selected_freelist);

	} /* while */

#if 0
	/*
	 * Construct the free pages mapping bitmap for all pages managed by this @physmemzone. */

	status_t status = allocate_freepages_mapping_bitmap(physmemzone, memory_allocator);

	if ( unlikely ( status != SUCCESS ) )
		break;

	status = init_freepages_mapping_bitmap(physmemzone);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	/*
	 * Construct the page blocks mapping tree for this physmemzone, */

	status = init_pageblocks_mapping_tree(physmemzone);

	if ( unlikely ( status != SUCCESS ) )
		return status;
#endif

#ifdef DEBUG
	for ( unsigned long blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

			const mm_physpage_t* page_cursor;

			for_each_page_in_pagelist_forward (page_cursor, freelist, &freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) {

				debugv_printf_trace("AFTER: fwd: (page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p,alignment_level=%u,blk_level=%u)",
					page_cursor, mm_physpage_ppn(page_cursor), mm_physpage_physical_address(page_cursor), mm_physpage_virtual_address(page_cursor),
					mm_physpage_alignment_level(page_cursor), mm_physpage_block_level(page_cursor));

				assert ( mm_physpage_parent_ppn(page_cursor) == mm_physpage_ppn(mm_physpage_parent(page_cursor)) );
				assert ( mm_physpage_buddy_ppn(page_cursor) == mm_physpage_ppn(mm_physpage_buddy(page_cursor)) );
			}

			for_each_page_in_pagelist_backward (page_cursor, freelist, &freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list) {

				debugv_printf_trace("AFTER: bkwd: (page=%p,ppn=%lu,physaddr=%pa,virtaddr=%p,alignment_level=%u,blk_level=%u)",
					page_cursor, mm_physpage_ppn(page_cursor), mm_physpage_physical_address(page_cursor), mm_physpage_virtual_address(page_cursor),
					mm_physpage_alignment_level(page_cursor), mm_physpage_block_level(page_cursor));

				assert ( mm_physpage_parent_ppn(page_cursor) == mm_physpage_ppn(mm_physpage_parent(page_cursor)) );
				assert ( mm_physpage_buddy_ppn(page_cursor) == mm_physpage_ppn(mm_physpage_buddy(page_cursor)) );
			}

			assert ( page_cursor->freelist.previous->next == &page_cursor->freelist );
			assert ( page_cursor->freelist.next->previous == &page_cursor->freelist );

			debug_validate_freelist(&freelists->blk_pagelists[blk_lvl].align_pagelists[align_lvl], physmemzone);
		}
	}
#endif /* DEBUG */

	function_postcondition_loop (
		for ( unsigned long pgidx = 0; pgidx < physmemzone->nr_pages; ++pgidx ),
			!mm_physpage_is_formatted(&physmemzone->page_descriptors[pgidx]) )

	debug_printf_trace("Added %'lu new pages (%'zu bytes) to the blocks freelist of physmemzone ‘%s’ (%p).",
		total_pages, total_pages * PAGE_SIZE, mm_physmemzone_name(physmemzone), physmemzone);

	return SUCCESS;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : add_pages_to_global_blocks_freelist
 * Description   : Reserve a page in the global's freelist @bucket of physical memory zone @physmemzone.
 ********************************************************************************************************/

static inline status_t
add_pages_to_global_blocks_freelists (physical_memory_zone_t *const physmemzone, const mm_ppn_t base_ppn, const unsigned long nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,base_ppn=%lu,nr_pages=%zu", physmemzone, base_ppn, nr_pages);
	return add_pages_to_freelists(physmemzone, physmemzone->pgfl_global_pageblocks, base_ppn, nr_pages, false, 0);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : add_pages_to_cpulocal_blocks_freelist
 * Description   : Reserve a page in the CPU-local's freelist @bucket of physical memory zone @physmemzone,
 *                 configuration that is useful in NUMA systems.
 ***********************************************************************************************************/

static inline status_t
add_pages_to_cpulocal_blocks_freelists (physical_memory_zone_t *const physmemzone, const mm_ppn_t base_ppn, const unsigned long nr_pages,
													 const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,base_ppn=%lu,nr_pages=%zu,cpuidx=%lu", physmemzone, base_ppn, nr_pages, cpuidx);
	return add_pages_to_freelists(physmemzone, __static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx),
											base_ppn, nr_pages, true, cpuidx);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_page_to_list_head
 * Description   : Add a given @page to the head of physmemzone's freelist @pmz_pagelist.
 *******************************************************************************************************/

static inline void
add_page_to_list_head (mm_physpage_pagelist_t *const page, mm_physmemzone_pagelist_t *const pmz_pagelist)
{
	debug_printf_function_trace("page=%p,pagelist=%o", page, pmz_pagelist);
	function_precondition ( pmz_pagelist != NULL );
	mm_physpage_pagelist_add(page, &pmz_pagelist->list, pmz_pagelist->list.next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_page_to_list_tail
 * Description   : Add a given @page to the tail of physmemzone's freelist @pmz_pagelist.
 *******************************************************************************************************/

static inline void
add_page_to_list_tail (mm_physpage_pagelist_t *const page, mm_physmemzone_pagelist_t *const pmz_pagelist)
{
	debug_printf_function_trace("page=%p,pagelist=%o", page, pmz_pagelist);
	function_precondition ( pmz_pagelist != NULL );
	mm_physpage_pagelist_add(page, pmz_pagelist->list.previous, &pmz_pagelist->list);
}

static void
mm_physmemzone_pagelist_init (mm_physmemzone_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );

	mm_physpage_pagelist_init(&pagelist->list);

	cpuidx_t cpuidx;
	for_each_cpu_index_in_system(cpuidx) {
		__static_percpu_variable(pagelist->phase, cpuidx).pick = NULL;
		__static_percpu_variable(pagelist->phase, cpuidx).push = NULL;
	}
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : _compare_pages_by_ppn
 * Description   : This is a callback function used by `physmemzone_ppn_to_page' function above (called by the
 *                 binary search algorithm) to compare pages (mm_physpage_t) by their respective Physical Page
 *                 Number (PPN).
 **************************************************************************************************************/

static int
_compare_pages_by_ppn (const void *const ppn, const void *const pg, void* param)
{
	function_precondition ( ppn != NULL );
	function_precondition ( pg != NULL );

	const mm_ppn_t					_ppn	= *(mm_ppn_t*) ppn;
	const mm_physpage_t *const	_pg	= pg;

	return (long)_ppn - (long)mm_ppn_of_physaddr(mm_physpage_physical_address(_pg));
}

#ifdef DEBUG

extern void
physmemzone_debug_validate_init (physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemzone=%p", physmemzone);
	validate_page_descriptors_of_physmemzone(physmemzone);
	physmemzone_debug_validate_freelists_init(physmemzone);
}

extern void
physmemzone_debug_validate_freelists_init (physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemzone=%p", physmemzone);

	for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
		for ( unsigned long align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

			debug_validate_freelist_init(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl], physmemzone);

			const mm_physpage_pagelist_t *const pagelist =
				&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list;
			const mm_physpage_pagelist_t *iter = pagelist->next;

			while ( iter != pagelist ) {
				for ( unsigned int i = 0; i < physmemzone->nr_pgfl_block_levels; ++i ) {
					for ( unsigned int j = 0; j < physmemzone->nr_pgfl_alignment_levels; ++j ) {
						assert ( iter != &physmemzone->pgfl_global_pageblocks->blk_pagelists[i].align_pagelists[j].list );
					}
				}
				iter = iter->next;
			}
		}
	}

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {

		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
			for ( unsigned long align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

				debug_validate_freelist_init(&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl], physmemzone);

				const mm_physpage_pagelist_t *const pagelist =
					&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list;
				const mm_physpage_pagelist_t *iter = pagelist->next;

				while ( iter != pagelist ) {
					for ( unsigned int i = 0; i < physmemzone->nr_pgfl_block_levels; ++i ) {
						for ( unsigned int j = 0; j < physmemzone->nr_pgfl_alignment_levels; ++j ) {
							assert ( iter != &__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[i].align_pagelists[j].list );
						}
					}
					iter = iter->next;
				}
			}
		}
	}
}

extern void
physmemzone_debug_validate_freelists (physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemzone=%p", physmemzone);

	for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
		for ( unsigned long align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

			debug_validate_freelist(&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl], physmemzone);

			const mm_physpage_pagelist_t *const pagelist =
				&physmemzone->pgfl_global_pageblocks->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list;
			const mm_physpage_pagelist_t *iter = pagelist->next;

			while ( iter != pagelist ) {
				for ( unsigned int i = 0; i < physmemzone->nr_pgfl_block_levels; ++i ) {
					for ( unsigned int j = 0; j < physmemzone->nr_pgfl_alignment_levels; ++j ) {
						assert ( iter != &physmemzone->pgfl_global_pageblocks->blk_pagelists[i].align_pagelists[j].list );
					}
				}
				iter = iter->next;
			}
		}
	}

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {

		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ) {
			for ( unsigned long align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ) {

				debug_validate_freelist(&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl], physmemzone);

				const mm_physpage_pagelist_t *const pagelist =
					&__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[blk_lvl].align_pagelists[align_lvl].list;
				const mm_physpage_pagelist_t *iter = pagelist->next;

				while ( iter != pagelist ) {
					for ( unsigned int i = 0; i < physmemzone->nr_pgfl_block_levels; ++i ) {
						for ( unsigned int j = 0; j < physmemzone->nr_pgfl_alignment_levels; ++j ) {
							assert ( iter != &__static_percpu_variable(physmemzone->pgfl_cpulocal_pageblocks, cpuidx)->blk_pagelists[i].align_pagelists[j].list );
						}
					}
					iter = iter->next;
				}
			}
		}
	}
}

#endif /* DEBUG */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : init_statistics_bookkeeping
 * Description   : Allocate and initialize the memory for statistics bookkepping.
 ******************************************************************************************************/

#ifdef CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS

static status_t
init_statistics_bookkeeping (physical_memory_zone_t *const physmemzone, const memory_allocator_t *const memory_allocator)
{
	debug_printf_function_trace("physmemzone=%p,memory_allocator=%p", physmemzone, memory_allocator);

	function_precondition ( physmemzone != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( physmemzone->nr_pgfl_block_levels > 0 );
	function_precondition ( physmemzone->nr_pgfl_alignment_levels > 0 );

	/* Reset statistics counters. */
	memset(&physmemzone->statistics, 0, sizeof(physmemzone->statistics));

	assert ( !__check_for_multiplication_overflow(physmemzone->nr_pgfl_block_levels, sizeof(*physmemzone->statistics.global.nr_block_requests)) );

	const size_t global_stats_size =
		physmemzone->nr_pgfl_block_levels * sizeof(*physmemzone->statistics.global.nr_block_requests);

	assert ( !__check_for_multiplication_overflow(physmemzone->nr_pgfl_alignment_levels, sizeof(*physmemzone->statistics.global.nr_Aligned_requests)) );

	const size_t align_stats_size =
		physmemzone->nr_pgfl_alignment_levels * sizeof(*physmemzone->statistics.global.nr_Aligned_requests);

	debug_printf_trace("Allocating %zu bytes from physmemory (%p) for global requests statistics of physmemzone ‘%s’...",
		global_stats_size, memory_allocator, mm_physmemzone_name(physmemzone));

	atomic_counter_t *const global_stats = memory_zallocate_aligned(memory_allocator, global_stats_size, sizeof(long));
	atomic_counter_t *const align_stats = memory_zallocate_aligned(memory_allocator, align_stats_size, sizeof(long));

	if ( unlikely ( global_stats == NULL || align_stats == NULL ) ) {
		memory_free(memory_allocator, align_stats);//, align_stats_size);
		memory_free(memory_allocator, global_stats);//, global_stats_size);
		if ( global_stats == NULL ) {
			debug_printf_trace("ERROR: Could not allocate memory for the global pageblock requests statistics of physmemzone ‘%s’.",
				mm_physmemzone_name(physmemzone));
		}
		if ( align_stats == NULL ) {
			debug_printf_trace("ERROR: Could not allocate memory for the global aligned page requests statistics of physmemzone ‘%s’.",
				mm_physmemzone_name(physmemzone));
		}
		define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate memory for the statistics bookkeeping of physmemzone");
		return function_error_reference(Status_Code_ERROR_Out_Of_Memory);
	}

	assert ( !__ulong_check_for_multiplication_overflow(__static_percpu_variable_capacity(physmemzone->statistics.cpulocal), global_stats_size) );

	const size_t cpulocal_block_stats_size =
		__static_percpu_variable_capacity(physmemzone->statistics.cpulocal) * global_stats_size;

	assert ( !__ulong_check_for_multiplication_overflow(__static_percpu_variable_capacity(physmemzone->statistics.cpulocal), align_stats_size) );

	const size_t cpulocal_align_stats_size =
		__static_percpu_variable_capacity(physmemzone->statistics.cpulocal) * align_stats_size;

	debug_printf_trace("Allocating %u x %zu = %zu bytes from physmemory (%p) for CPU-local requests statistics of physmemzone ‘%s’...",
		 __static_percpu_variable_capacity(physmemzone->statistics.cpulocal), global_stats_size, cpulocal_block_stats_size,
		memory_allocator, mm_physmemzone_name(physmemzone));

	atomic_counter_t *const cpulocal_block_stats = memory_zallocate_aligned(memory_allocator, cpulocal_block_stats_size, sizeof(long));
	atomic_counter_t *const cpulocal_align_stats = memory_zallocate_aligned(memory_allocator, cpulocal_align_stats_size, sizeof(long));

	if ( unlikely ( cpulocal_block_stats == NULL || cpulocal_align_stats == NULL ) ) {

		memory_free(memory_allocator, cpulocal_align_stats);//, cpulocal_align_stats_size);
		memory_free(memory_allocator, cpulocal_block_stats);//, cpulocal_block_stats_size);
		memory_free(memory_allocator, align_stats);//, align_stats_size);
		memory_free(memory_allocator, global_stats);//, global_stats_size);

		if ( cpulocal_block_stats == NULL )
			debug_printf_trace("ERROR: Could not allocate memory for the CPU-local pageblock requests statistics of physmemzone ‘%s’.", mm_physmemzone_name(physmemzone));

		if ( cpulocal_align_stats == NULL )
			debug_printf_trace("ERROR: Could not allocate memory for the CPU-local aligned page requests statistics of physmemzone ‘%s’.", mm_physmemzone_name(physmemzone));

		define_function_error(Status_Code_ERROR_Out_Of_Memory, "Could not allocate memory for the statistics bookkeeping of physmemzone");
		return function_error_reference(Status_Code_ERROR_Out_Of_Memory);
	}

	physmemzone->statistics.global.nr_block_requests = global_stats;
	physmemzone->statistics.global.nr_Aligned_requests = align_stats;

	/*
	 * Initializing the global physical block requests statistics memory. */

	debug_printf_trace("Initialized the global physical aligned page requests statistics of physmemzone ‘%s’ to %p...",
		mm_physmemzone_name(physmemzone),  physmemzone->statistics.global.nr_Aligned_requests);

	for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
		atomic_counter_reset(&physmemzone->statistics.global.nr_block_requests[blk_lvl]);

	/*
	 * Initializing the global physical aligned requests statistics memory. */

	debug_printf_trace("Initialized the global physical page block requests statistics of physmemzone ‘%s’ to %p...",
		mm_physmemzone_name(physmemzone),  physmemzone->statistics.global.nr_block_requests);

	for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl )
		atomic_counter_reset(&physmemzone->statistics.global.nr_block_requests[align_lvl]);

	/*
	 * Initializing the global physical colored requests statistics memory. */

	debug_printf_trace("Initialized the global physical colored page requests statistics of physmemzone ‘%s’ to %p...",
		mm_physmemzone_name(physmemzone),  physmemzone->statistics.global.nr_Colored_requests);

	for ( unsigned int color = 0; color < array_capacity(physmemzone->statistics.global.nr_Colored_requests); ++color)
		atomic_counter_reset(&physmemzone->statistics.global.nr_Colored_requests[color]);

	/*
	 * Initializing the CPU-local statistics memory. */

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {

		assert ( !__check_for_multiplication_overflow(cpuidx, global_stats_size) );

		__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests =
			(atomic_counter_t *) ((char *) cpulocal_block_stats + cpuidx * global_stats_size);

		assert ( !__check_for_multiplication_overflow(cpuidx, align_stats_size) );

		__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Aligned_requests =
			(atomic_counter_t *) ((char *) cpulocal_align_stats + cpuidx * align_stats_size);

		debug_printf_trace("Initialized the CPU-local physical pageblock requests statistics of cpuidx %u to %p...",
			cpuidx,  __static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests);

		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl )
			atomic_counter_reset(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests[blk_lvl]);

		debug_printf_trace("Initialized the CPU-local physical aligned page requests statistics of physmemzone ‘%s’ to %p...",
			mm_physmemzone_name(physmemzone),  __static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Aligned_requests);

		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl )
			atomic_counter_reset(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Aligned_requests[align_lvl]);

		debug_printf_trace("Initialized the CPU-local physical colored page requests statistics of physmemzone ‘%s’ to %p...",
			mm_physmemzone_name(physmemzone),  __static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests);

		for ( unsigned int color = 0; color < array_capacity(__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests); ++color)
			atomic_counter_reset(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests[color]);

	}

	function_postcondition ( physmemzone->statistics.global.nr_block_requests != NULL );
	function_postcondition ( physmemzone->statistics.global.nr_Aligned_requests != NULL );
	function_postcondition ( physmemzone->statistics.global.nr_Colored_requests != NULL );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests != NULL );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Aligned_requests != NULL );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests != NULL );

	function_postcondition_loop (
		for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ),
			atomic_counter_read(&physmemzone->statistics.global.nr_block_requests[blk_lvl]) == 0 );

	function_postcondition_loop (
		for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
			atomic_counter_read(&physmemzone->statistics.global.nr_Aligned_requests[align_lvl]) == 0 );

	function_postcondition_loop (
		for ( unsigned int color = 0; color < array_capacity(physmemzone->statistics.global.nr_Colored_requests); ++color),
			atomic_counter_read(&physmemzone->statistics.global.nr_Colored_requests[color]) == 0 );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx)
			for ( unsigned int blk_lvl = 0; blk_lvl < physmemzone->nr_pgfl_block_levels; ++blk_lvl ),
				atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_block_requests[blk_lvl]) == 0 );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx)
			for ( unsigned int align_lvl = 0; align_lvl < physmemzone->nr_pgfl_alignment_levels; ++align_lvl ),
				atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Aligned_requests[align_lvl]) == 0 );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx)
			for ( unsigned int color = 0; color < array_capacity(__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests); ++color ),
				atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_Colored_requests[color]) == 0 );

	function_postcondition(
		atomic_counter_read(&physmemzone->statistics.global.nr_free_pages) == 0 &&
		atomic_counter_read(&physmemzone->statistics.global.nr_allocated_pages) == 0 &&
		atomic_counter_read(&physmemzone->statistics.global.nr_successful_requests) == 0 &&
		atomic_counter_read(&physmemzone->statistics.global.nr_failed_requests) == 0 &&
		atomic_counter_read(&physmemzone->statistics.global.nr_fastpath_allocations) == 0 );

	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_free_pages) == 0 &&
			atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_allocated_pages) == 0 &&
			atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_successful_requests) == 0 &&
			atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_failed_requests) == 0 &&
			atomic_counter_read(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_fastpath_allocations) == 0 );

	return SUCCESS;
}

#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                         _                 ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Debug function implementation (private) ░░░▒▒▓█  |                                  //
 //  V                                                           V                ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef DEBUG

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : validate_page_descriptors_of_physmemzone
 * Description   : Reserve a number of pages (@nr_pages) in the memory_allocator memory allocator @memory_allocator
 *                 starting from a given page frame number (ppn).
 ********************************************************************************************************************/

static void
validate_page_descriptors_of_physmemzone (physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemzone=%p", physmemzone);

	function_precondition ( physmemzone != NULL );
	function_precondition ( physmemzone->page_descriptors != NULL );

	debug_printf_trace("physmemzone->page_descriptors=%p", physmemzone->page_descriptors);

	for ( unsigned long pgidx = 0; pgidx < physmemzone->nr_pages; ++pgidx ) {

		const mm_physpage_t *const page = &physmemzone->page_descriptors[pgidx];

		debug_printf_trace("Verifying the page (page=%p,physaddr=%pa,ppn=%lu,align_lvl=%u,blk_lvl=%u,is_free=%d,refcount=%lu)... ",
			page, mm_physpage_physical_address(page), mm_physpage_ppn(page),
			mm_physpage_alignment_level(page), mm_physpage_block_level(page), mm_physpage_is_free(page), reference_counter_read(mm_physpage_refcounter(page)));

		assert ( mm_physpage_physmemzone(page) == physmemzone );

		assert ( page->freelist.previous->next == &page->freelist );
		assert ( page->freelist.next->previous == &page->freelist );

		assert ( mm_physpage_pagelist_is_empty(&page->pagelist) );
	}
}

static void
debug_validate_freelist_init (mm_physmemzone_pagelist_t *const freelist, physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("freelist=%p,physmemzone=%p", freelist, physmemzone);

	function_precondition ( freelist != NULL );
	function_precondition ( physmemzone != NULL );

	if ( mm_physpageblklist_is_empty(&freelist->list) ) {
		debug_printf_trace("The freelist %p of physical memory zone ‘%s’ (%p) is empty -> skipping.",
								 freelist, mm_physmemzone_name(physmemzone), physmemzone);
		return;
	}

	debug_printf_trace("Validating integrity of freelist %p of physical memory zone ‘%s’ (%p)...",
							 freelist, mm_physmemzone_name(physmemzone), physmemzone);

	const mm_physpage_t* page, *next, *previous;
	unsigned long idx = 0;

	const unsigned int blk_lvl = mm_physpage_block_level(mm_physpageblock_freelist_head(&freelist->list));
	const unsigned int align_lvl = mm_physpage_alignment_level(mm_physpageblock_freelist_head(&freelist->list));

	mm_ppn_t last_ppn = 0;

	assert ( mm_physpageblock_blklevel(mm_physpageblock_freelist_tail(&freelist->list)) == blk_lvl );
	assert ( mm_physpageblock_alignment_level(mm_physpageblock_freelist_tail(&freelist->list)) == align_lvl );

	assert ( freelist->list.next->previous == freelist->list.previous->next );
	assert ( freelist->list.next->previous == &freelist->list );

	for_each_page_in_pagelist_forward (page, freelist, &freelist->list) {

		debugv_printf_trace("fwd: (idx=%lu) page=(%p,ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u,physmemzone=‘%s’(%p))",
			idx, page, mm_physpage_ppn(page), mm_physpage_physical_address(page), mm_physpage_virtual_address(page),
			mm_physpage_alignment_level(page), mm_physpage_block_level(page), mm_physmemzone_name(physmemzone), physmemzone);

		assert ( mm_physpage_is_valid(page) );
		assert ( mm_physpage_is_blkhead(page) );
		assert ( mm_physpage_ppn(page) > last_ppn );
		assert ( mm_physpage_alignment_level(page) == align_lvl );
		assert ( mm_physpage_block_level(page) == blk_lvl );
		assert ( mm_physpage_physmemzone(page) == physmemzone );

		previous = structof(page->freelist.previous, freelist, mm_physpage_t);
		next = structof(page->freelist.next, freelist, mm_physpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( (page->freelist.previous != &freelist->list && mm_physpage_is_valid(previous))
					|| page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list && mm_physpage_is_valid(next))
					|| page->freelist.next == &freelist->list );

		assert ( (page->freelist.previous != &freelist->list
					&& mm_physpage_ppn(previous) < mm_physpage_ppn(page)) || page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list
					&& mm_physpage_ppn(next) > mm_physpage_ppn(page)) || page->freelist.next == &freelist->list );

		if ( page->freelist.previous != &freelist->list ) {
			debugv_printf_trace("fwd: (idx=%lu) previous_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_level=%u)",
				idx, previous, mm_physmemzone_name(mm_physpage_physmemzone(previous)), mm_physpage_physmemzone(previous),
					mm_physpage_ppn(previous), mm_physpage_physical_address(previous), mm_physpage_virtual_address(previous),
					mm_physpage_alignment_level(previous), mm_physpage_block_level(previous));
		}

		if ( page->freelist.next != &freelist->list ) {
			debugv_printf_trace("fwd: (idx=%lu) next_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_level=%u)",
				idx, next, mm_physmemzone_name(mm_physpage_physmemzone(next)), mm_physpage_physmemzone(next),
				mm_physpage_ppn(next), mm_physpage_physical_address(next), mm_physpage_virtual_address(next),
				mm_physpage_alignment_level(next), mm_physpage_block_level(next));
		}

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );

		assert ( page->freelist.__previous_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__link_State == __mm_physpage_link_State_Consistent );

		assert ( (last_ppn > 0 && last_ppn + mm_physpageblock_length(page) <= mm_physpage_ppn(page)) || last_ppn == 0 );

		last_ppn = mm_physpage_ppn(page);
		idx++;
	}

	for_each_page_in_pagelist_backward (page, freelist, &freelist->list) {

		debugv_printf_trace("bkwd: (idx=%lu) page=(%p,ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u,physmemzone=‘%s’(%p))",
			idx, page, mm_physpage_ppn(page), mm_physpage_physical_address(page), mm_physpage_virtual_address(page),
			mm_physpage_alignment_level(page), mm_physpage_block_level(page), mm_physmemzone_name(physmemzone), physmemzone);

		assert ( mm_physpage_is_valid(page) );
		assert ( mm_physpage_is_blkhead(page) );
		assert ( mm_physpage_alignment_level(page) == align_lvl );
		assert ( mm_physpage_block_level(page) == blk_lvl );
		assert ( mm_physpage_physmemzone(page) == physmemzone );

		previous = structof(page->freelist.previous, freelist, mm_physpage_t);
		next = structof(page->freelist.next, freelist, mm_physpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( (page->freelist.previous != &freelist->list && mm_physpage_is_valid(previous))
					|| page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list && mm_physpage_is_valid(next))
					|| page->freelist.next == &freelist->list );

		assert ( (page->freelist.previous != &freelist->list
					&& mm_physpage_ppn(previous) < mm_physpage_ppn(page)) || page->freelist.previous == &freelist->list );
		assert ( (page->freelist.next != &freelist->list
					&& mm_physpage_ppn(next) > mm_physpage_ppn(page)) || page->freelist.next == &freelist->list );

		if ( page->freelist.previous != &freelist->list ) {
			debugv_printf_trace("bkwd: (idx=%lu) previous_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
				idx, previous, mm_physmemzone_name(mm_physpage_physmemzone(previous)), mm_physpage_physmemzone(previous),
				mm_physpage_ppn(previous), mm_physpage_physical_address(previous), mm_physpage_virtual_address(previous),
				mm_physpage_alignment_level(previous), mm_physpage_block_level(previous));
		}

		if ( page->freelist.next != &freelist->list ) {
			debugv_printf_trace("bkwd: (idx=%lu) next_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
				idx, next, mm_physmemzone_name(mm_physpage_physmemzone(next)), mm_physpage_physmemzone(next),
				mm_physpage_ppn(next), mm_physpage_physical_address(next), mm_physpage_virtual_address(next),
				mm_physpage_alignment_level(next), mm_physpage_block_level(next));
		}

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );

		assert ( page->freelist.__link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__previous_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_physpage_link_State_Consistent );

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );

		assert ( page->freelist.__link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__previous_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_physpage_link_State_Consistent );

		idx--;
	}
}

static void
debug_validate_freelist (mm_physmemzone_pagelist_t *const freelist, physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("freelist=%p,physmemzone=%p", freelist, physmemzone);

	function_precondition ( freelist != NULL );
	function_precondition ( physmemzone != NULL );

	if ( mm_physpageblklist_is_empty(&freelist->list) ) {
		debug_printf_trace("The freelist %p of physical memory zone ‘%s’ (%p) is empty -> skipping.",
								 freelist, mm_physmemzone_name(physmemzone), physmemzone);
		return;
	}

	debug_printf_trace("Validating integrity of freelist %p of physical memory zone ‘%s’ (%p)...",
							 freelist, mm_physmemzone_name(physmemzone), physmemzone);

	const mm_physpage_t* page, *next, *previous;
	unsigned long idx = 0;

	const unsigned int blk_lvl = mm_physpage_block_level(mm_physpageblock_freelist_head(&freelist->list));
	const unsigned int align_lvl = mm_physpage_alignment_level(mm_physpageblock_freelist_head(&freelist->list));

	assert ( mm_physpageblock_blklevel(mm_physpageblock_freelist_tail(&freelist->list)) == blk_lvl );
	assert ( mm_physpageblock_alignment_level(mm_physpageblock_freelist_tail(&freelist->list)) == align_lvl );

	assert ( freelist->list.next->previous == freelist->list.previous->next );
	assert ( freelist->list.next->previous == &freelist->list );

	for_each_page_in_pagelist_forward (page, freelist, &freelist->list) {

		debugv_printf_trace("fwd: (idx=%lu) page=(%p,ppn=%lu,physaddr=%pa,virtaddr=%p,block_level=%u)",
			idx, page, mm_physpage_ppn(page), mm_physpage_physical_address(page), mm_physpage_virtual_address(page), mm_physpage_block_level(page));

		assert ( mm_physpage_is_valid(page) );
		assert ( mm_physpage_is_blkhead(page) );
		assert ( mm_physpage_alignment_level(page) == align_lvl );
		assert ( mm_physpage_block_level(page) == blk_lvl );
		assert ( mm_physpage_physmemzone(page) == physmemzone );

		previous = structof(page->freelist.previous, freelist, mm_physpage_t);
		next = structof(page->freelist.next, freelist, mm_physpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( page->freelist.previous != &page->freelist );
		assert ( page->freelist.previous->next == &page->freelist );
		assert ( page->freelist.next->previous == &page->freelist );
		assert ( page->freelist.next != &page->freelist );

		if ( page->freelist.previous != &freelist->list ) {
			debugv_printf_trace("fwd: (idx=%lu) previous_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
				idx, previous, mm_physmemzone_name(mm_physpage_physmemzone(previous)), mm_physpage_physmemzone(previous),
					mm_physpage_ppn(previous), mm_physpage_physical_address(previous), mm_physpage_virtual_address(previous),
					mm_physpage_alignment_level(previous), mm_physpage_block_level(previous));
		}

		if ( page->freelist.next != &freelist->list ) {
			debugv_printf_trace("fwd: (idx=%lu) next_page=(%p,physmemzone=‘%s’(%p)," "ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
				idx, next, mm_physmemzone_name(mm_physpage_physmemzone(next)), mm_physpage_physmemzone(next),
				mm_physpage_ppn(next), mm_physpage_physical_address(next), mm_physpage_virtual_address(next),
				mm_physpage_alignment_level(next), mm_physpage_block_level(next));
		}

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );

		assert ( page->freelist.__previous_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__link_State == __mm_physpage_link_State_Consistent );

		assert_loop (
			for ( unsigned long cursor_idx = 1; cursor_idx < mm_physpageblock_length(page); ++cursor_idx ),
					(page + cursor_idx)->freelist.previous == &(page + cursor_idx)->freelist
				|| (page + cursor_idx)->freelist.previous->next != &(page + cursor_idx)->freelist );

		assert_loop (
			for ( unsigned long cursor_idx = 1; cursor_idx < mm_physpageblock_length(page); ++cursor_idx ),
					(page + cursor_idx)->freelist.next == &(page + cursor_idx)->freelist
				|| (page + cursor_idx)->freelist.next->previous != &(page + cursor_idx)->freelist );

		idx++;
	}

	for_each_page_in_pagelist_backward (page, freelist, &freelist->list) {

		debugv_printf_trace("bkwd: (idx=%lu) page=(%p,ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
			idx, page, mm_physpage_ppn(page), mm_physpage_physical_address(page), mm_physpage_virtual_address(page),
			mm_physpage_alignment_level(page), mm_physpage_block_level(page));

		assert ( mm_physpage_is_valid(page) );
		assert ( mm_physpage_is_blkhead(page) );
		assert ( mm_physpage_alignment_level(page) == align_lvl );
		assert ( mm_physpage_block_level(page) == blk_lvl );
		assert ( mm_physpage_physmemzone(page) == physmemzone );

		previous = structof(page->freelist.previous, freelist, mm_physpage_t);
		next = structof(page->freelist.next, freelist, mm_physpage_t);

		assert ( previous != NULL );
		assert ( next != NULL );

		assert ( (page->freelist.previous != &freelist->list && mm_physpage_is_valid(previous)) || page->freelist.previous == &freelist->list );
		assert ( page->freelist.previous->next == &page->freelist );
		assert ( page->freelist.next->previous == &page->freelist );
		assert ( (page->freelist.next != &freelist->list && mm_physpage_is_valid(next)) || page->freelist.next == &freelist->list );

		if ( page->freelist.previous != &freelist->list ) {
			debugv_printf_trace("bkwd: (idx=%lu) previous_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
				idx, previous, mm_physmemzone_name(mm_physpage_physmemzone(previous)), mm_physpage_physmemzone(previous),
				mm_physpage_ppn(previous), mm_physpage_physical_address(previous), mm_physpage_virtual_address(previous),
				mm_physpage_alignment_level(previous), mm_physpage_block_level(previous));
		}

		if ( page->freelist.next != &freelist->list ) {
			debugv_printf_trace("bkwd: (idx=%lu) next_page=(%p,physmemzone=‘%s’(%p),ppn=%lu,physaddr=%pa,virtaddr=%p,align_lvl=%u,blk_lvl=%u)",
				idx, next, mm_physmemzone_name(mm_physpage_physmemzone(next)), mm_physpage_physmemzone(next),
				mm_physpage_ppn(next), mm_physpage_physical_address(next), mm_physpage_virtual_address(next),
				mm_physpage_alignment_level(next), mm_physpage_block_level(next));
		}

		assert ( previous->freelist.next == &page->freelist );
		assert ( next->freelist.previous == &page->freelist );

		assert ( reference_counter_read(mm_physpage_refcounter(page)) == 0 );

		assert ( page->freelist.__link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__previous_link_State == __mm_physpage_link_State_Consistent );
		assert ( page->freelist.__next_link_State == __mm_physpage_link_State_Consistent );

		idx--;
	}
}
#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemzone_constructor (physical_memory_zone_t::constructor)
 * Description   : This is the constructor function for the class physical_memory_zone_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the physical_memory_zone_t class to be initialized (constructed).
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
physmemzone_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	physical_memory_zone_t *const self_physmemory_zone = self;

	const __oca_physmemzone_construction_arguments_t *const pmzca =
		(__oca_physmemzone_construction_arguments_t *) vargs;

	/* construction of the physmemory_zone's part of the object */
	status_t status = physical_memory_zone_init(self_physmemory_zone, pmzca);

	if ( statusp != NULL )
		*statusp = status;

	if ( unlikely ( status != SUCCESS ) )
		return NULL;

	return self_physmemory_zone;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemzone_destructor (physical_memory_zone_t::destructor)
 * Description   : This is the destructor function for the class physical_memory_zone_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the physical_memory_zone_t class to be destroyed.
 * Return        : A pointer to a constructed physmemory_zone (physmemory_zone whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
physmemzone_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(object*,self) != &_PhysicalMemoryZone_Class_);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemzone_set_constructor (physical_memory_zones_set_t::constructor)
 * Description   : This is the constructor function for the class physical_memory_zones_set_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the physical_memory_zone_t class to be initialized (constructed).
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
physmemzone_set_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	physical_memory_zones_set_t *const self_pmzs = self;

	const __oca_physmemzone_set_construction_arguments_t *const pmzsca =
		(__oca_physmemzone_set_construction_arguments_t *) vargs;

	return physical_memory_zones_set_init(self_pmzs, pmzsca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemzone_set_destructor (physical_memory_zones_set_t::destructor)
 * Description   : This is the destructor function for the class physical_memory_zones_set_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the physical_memory_zone_t class to be destroyed.
 * Return        : A pointer to a constructed physmemory_zone (physmemory_zone whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
physmemzone_set_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(object*,self) != &_PhysicalMemoryZonesSetClass_);
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : physical_memory_zones_set_init
 * Description   : Initialize the physical memory zones set @pmzset with the vector of physical memory
 *                 zones @pmzvec of length @pmz_length.
 *********************************************************************************************************/

static physical_memory_zones_set_t *
physical_memory_zones_set_init (physical_memory_zones_set_t* pmzset, const __oca_physmemzone_set_construction_arguments_t *const pmzsca)
{
	debug_printf_function_trace("physmemzone_set=%p,pmzsca=%p", pmzset, pmzsca);

	function_precondition ( pmzset != NULL );
	function_precondition ( pmzsca != NULL );

	const physical_memory_zone_t	*	pmzvec = pmzsca->physmemzones_table;
	const unsigned int					nr_pmz = pmzsca->nr_physmemzones;

	function_precondition ( (nr_pmz > 0 && pmzvec != NULL) || nr_pmz == 0 );

	list_init(&pmzset->pmzs_list);

	if ( nr_pmz > 0 ) {

		__mm_physical_memory_zone_set_entry_t *const pmzlist = kmemallocate(nr_pmz * sizeof(*pmzlist));

		debug_printf_trace("Allocated new physmemzone set ‘%s’ at %p.", object_name(pmzlist), pmzlist);

		if ( unlikely ( pmzlist == NULL ) )
			return _MkError(__sys_Status_ERROR_Out_Of_Memory);

		for ( unsigned int pmzvec_i = 0; pmzvec_i < nr_pmz; ++pmzvec_i ) {
			debugv_printf_trace("Adding physmemzone ‘%s’ (%p) to the physmemzone set ‘%s’ (%p).",
									  mm_physmemzone_name(pmzlist[pmzvec_i].pmzse_physmemzone), pmzlist[pmzvec_i].pmzse_physmemzone,
									  object_name(pmzlist), pmzlist);
			pmzlist[pmzvec_i].pmzse_physmemzone = (void *) &pmzvec[pmzvec_i];
			list_append(&pmzset->pmzs_list, &pmzlist[pmzvec_i], pmzse_entry);
		}
	}

	return pmzset;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
