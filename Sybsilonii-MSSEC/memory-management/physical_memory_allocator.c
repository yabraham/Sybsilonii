
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/physical_memory_allocator.c                                   **
 **  Description: This is the implementation of the dynamic physical memory allocator providing   **
 **               physical memory allocation services on a first-fit basis during runtime.        **
 ** _____________________________________________________________________________________________ **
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
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_physical_memory_allocator.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/translation.h>
#include <kernel/kernel_address_space.h>
#include <utilities/ilog2.h>
#include <utilities/alignment.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <debug/debug_conditional.h>
#include <debugging.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description function prototypes (private) ░░░▒▒▓█  |                           //
 //  V                                                                  V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* physmemory_allocator_constructor (void *const self, status_t *const status, va_list * vargs);
static void physmemory_allocator_destructor (void *const self);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _PhysicalMemoryAllocatorClass_ = {
	.name				= "PhysicalMemoryAllocatorClass",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= physmemory_allocator_constructor,
		.destruct	= physmemory_allocator_destructor,
		.size			= sizeof(physmemory_allocator_t),
		.alignment	= alignof(physmemory_allocator_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_PhysicalMemoryAllocatorClass_,
	},
};

const object *const __class_PhysicalMemoryAllocator = &_PhysicalMemoryAllocatorClass_;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct mm_physmemalloc_pageblock_header mm_physmemalloc_pageblock_header_t;

typedef struct mm_physmemalloc_element {
	unsigned int	header_distance;	/* distance in bytes from the element location to the header */
	unsigned int	nr_words;			/* no. of words that constitute the element */
	unsigned long	dataword;			/* the dataword (placeholder) */
} mm_physmemalloc_element_t;

typedef struct mm_physmemalloc_pageblock_header {
	physmemory_allocator_t __cacheline_aligned	*	physmemory_allocator;
	mm_physpageblk_t										*	backend_pageblk_descriptor;
	declare_static_bitmap_aligned(free_elements_bitmap, 1 /*updated at runtime*/, alignas(long));
} mm_physmemalloc_pageblock_header_t;

#define ELEMENTS_ARRAY_BASEADDR(_pgblkheader)																\
	((mm_physmemalloc_element_t *) (((char *) &(_pgblkheader)->free_elements_bitmap)				\
											 + bitmap_sizeof(&(_pgblkheader)->free_elements_bitmap)))

#define FREELIST_INDEX_OF_NR_WORDS(_nr_words)	(fls((_nr_words)) + !is_power_of_2((_nr_words)))
#define FREELIST_INDEX_OF_ELEMENT(_elem)			FREELIST_INDEX_OF_NR_WORDS((_elem)->nr_words)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t physmemory_allocator_init (physmemory_allocator_t* physmemalloc, physical_memory_zone_t* physmemzone);
static void physmemory_allocator_deinit (physmemory_allocator_t* physmemalloc);

static inline void * __physmemory_allocate_fastpath
	 (physmemory_allocator_t* physmemalloc, unsigned long nr_words, unsigned int alignment, cpuidx_t cpuidx);

static void * __physmemory_allocate_slowpath
	(physmemory_allocator_t* physmemalloc, unsigned long nr_words, unsigned int alignment, cpuidx_t cpuidx);

static inline void* allocate_element_from_freelist
	(mm_physmemoryalloc_freelist_t *const freelist, physmemory_allocator_t *const physmemalloc,
	 unsigned long nr_words, unsigned int alignment, cpuidx_t cpuidx);

static inline void add_pageblk_to_freelist
	(mm_physmemoryalloc_freelist_t* pageblk, mm_physmemoryalloc_freelist_t* previous, mm_physmemoryalloc_freelist_t* next);

static inline void add_pageblk_to_freelist_head (mm_physpageblk_t* pageblk, mm_physmemoryalloc_freelist_t* freelist);
static inline void add_pageblk_to_freelist_tail (mm_physpageblk_t* pageblk, mm_physmemoryalloc_freelist_t* freelist);
static inline void remove_pageblk_from_freelist (mm_physpageblk_t* pageblk);
static inline void delete_pageblk (mm_physpageblk_t* pageblk);

static void init_pageblock (physmemory_allocator_t *const physmemalloc, mm_physpageblk_t* pageblk, cpuidx_t cpuidx);

static inline bool freelist_is_empty (const mm_physmemoryalloc_freelist_t* freelist);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : physmemory_allocate
 * ----------------------------------------------------------------------------------------------------
 * Description   : Allocate memory from the physical memory area.
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 ******************************************************************************************************/

extern void *
physmemory_allocate (physmemory_allocator_t *const physmemalloc, size_t size, unsigned int alignment)
{
	debug_printf_function_trace("physmemalloc=%p,size=%zu,alignment=%u", physmemalloc, size, alignment);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( physmemalloc->physmemzone != NULL );
	function_precondition ( size > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );

	const cpuidx_t cpuidx = __sys_current_cpu_index;

	const unsigned long nr_words = divide_round_up(size, member_sizeof(mm_physmemalloc_element_t, dataword));
	void *p = __physmemory_allocate_fastpath(physmemalloc, nr_words, alignment, cpuidx);

	if ( unlikely ( p == NULL ) )
		p = __physmemory_allocate_slowpath(physmemalloc, nr_words, alignment, cpuidx);

#ifdef FUNCTION_TRACE
	if ( likely ( p != NULL ) ) {
		debug_printf_trace("Allocated %zu bytes by the physical memory allocator ‘%s’ (%p) of physmemzone ‘%s’ (%p) at (virtaddr=%p,physaddr=%pa).",
			size, mm_physmemory_allocator_name(physmemalloc), physmemalloc,
			mm_physmemzone_name(physmemalloc->physmemzone), physmemalloc->physmemzone, p, mm_virt_to_phys_addr(p));

	} else {
		debug_printf_trace("ERROR: could not allocate %zu bytes by the physical memory allocator ‘%s’ (%p) of physmemzone ‘%s’ (%p).",
			size, mm_physmemory_allocator_name(physmemalloc), physmemalloc,
			mm_physmemzone_name(physmemalloc->physmemzone), physmemalloc->physmemzone);
	}
#endif /* FUNCTION_TRACE */

	function_postcondition ( (p != NULL && is_pointer_aligned_to(p, alignment)) || p == NULL );

	return p;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : physmemory_reallocate
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 physmemory_allocate or physmemory_zallocate.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemalloc - The physical memory allocator to satisfy the request.
 *                 @p            - The memory of which size is to be changed.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @alignment    - The required alignment of the memory block.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * ----------------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 ************************************************************************************************************/

extern void *
physmemory_reallocate (physmemory_allocator_t *const physmemalloc, void *const p, const size_t new_size, unsigned int alignment)
{
	debug_printf_function_trace("physmemalloc=%p,p=%p,size=%zu,alignment=%u", physmemalloc, p, new_size, alignment);
	function_precondition ( new_size > 0 );
	function_precondition ( physmemalloc != NULL );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	return NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemory_free
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by physmemory_allocate, physmemory_zallocate
 *                 or physmemory_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p - The memory to be released back to the system.
 * Return        : None.
 *******************************************************************************************************/

extern void
physmemory_free (physmemory_allocator_t *const physmemalloc, void *const p)
{
	debug_printf_function_trace("physmemalloc=%p,p=%p", physmemalloc, p);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( physmemalloc->physmemzone != NULL );

	if ( unlikely ( p == NULL ) )
		return;

	debug_printf_trace("Freeing the element at %p by physmemory allocator ‘%s’ (%p).", p, mm_physmemory_allocator_name(physmemalloc), physmemalloc);

	const mm_physmemalloc_element_t *const elementhdr =
		(mm_physmemalloc_element_t *) structof(p, dataword, mm_physmemalloc_element_t);

	function_postcondition ( elementhdr != NULL);

	mm_physmemalloc_pageblock_header_t *const pgblkheader =
		(mm_physmemalloc_pageblock_header_t *) ((char *) elementhdr - elementhdr->header_distance);

	debug_printf_trace("element_header=%p::[pageblock_header_pointer=%p, nr_words=%lu, dataword=%p]",
		elementhdr, pgblkheader, elementhdr->nr_words, &elementhdr->dataword);

	debug_printf_trace("page_block_header=%p::[pageblk_descriptor=%p, allocator=‘%s’(%p)]",
		pgblkheader, pgblkheader->backend_pageblk_descriptor,
		mm_physmemory_allocator_name(pgblkheader->physmemory_allocator), pgblkheader->physmemory_allocator);

	function_precondition ( pgblkheader->physmemory_allocator == physmemalloc );
	function_precondition ( mm_physpageblock_is_valid(pgblkheader->backend_pageblk_descriptor) );

	unsigned int flidx = FREELIST_INDEX_OF_ELEMENT(elementhdr);

	if ( flidx >= array_capacity(physmemalloc->pmafl_pageblks_available) )
		flidx = array_capacity(physmemalloc->pmafl_pageblks_available) - 1;

	const mm_physmemalloc_element_t *const elements_array = ELEMENTS_ARRAY_BASEADDR(pgblkheader);

	assert ( !__long_check_for_subtraction_underflow((long)(char*)elementhdr, (long)(char*)elements_array) );

	const unsigned long element_idx =
		((unsigned long) ((char*)elementhdr - (char*)elements_array)) / sizeof(mm_physmemalloc_element_t);

	assert ( !__check_for_addition_overflow(element_idx, elementhdr->nr_words) );
	assert ( (element_idx + elementhdr->nr_words) < bitmap_numofbits(&pgblkheader->free_elements_bitmap) );

	bitmap_set_nr_bits(&pgblkheader->free_elements_bitmap, element_idx, elementhdr->nr_words);

	remove_pageblk_from_freelist(pgblkheader->backend_pageblk_descriptor);
	add_pageblk_to_freelist_head(pgblkheader->backend_pageblk_descriptor, &physmemalloc->pmafl_pageblks_available[flidx]);

#if 0
	/* TODO: Which CPU should have its statistics updated? */
#ifdef CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS
	atomic_counter_increment(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_free_words);
	debug_printf_trace("The total # of free words in physmemory allocator ‘%s’ (%p) of cpuidx %u is %lu.",
		mm_physmemory_allocator_name(physmemalloc), physmemalloc, cpuidx,
		__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_free_words);
#endif /* CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS */
#endif
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : physmemory_allocator_init
 * -------------------------------------------------------------------------------------------------------
 * Description   : Initialize the physical memory allocator and prepare it for memory allocations and
 *                 deallocations of physical memory.
 *********************************************************************************************************/

static status_t
physmemory_allocator_init (physmemory_allocator_t *const physmemalloc, physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("physmemalloc=%p,physmemzone=%p", physmemalloc, physmemzone);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( physmemzone != NULL );

	debug_printf_trace("Initializing physical memory allocator ‘%s’ (%p) over the physmemzone ‘%s’ (%p)...",
		mm_physmemory_allocator_name(physmemalloc), physmemalloc, mm_physmemzone_name(physmemzone), physmemzone);

	physmemalloc->physmemzone = physmemzone;

	for ( unsigned int flidx = 0; flidx < array_capacity(physmemalloc->pmafl_pageblks_available); ++flidx )
		mm_physpage_pagelist_init(&physmemalloc->pmafl_pageblks_available[flidx]);

	mm_physpage_pagelist_init(&physmemalloc->pmafl_pageblks_full);

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {
		for ( unsigned int flidx = 0;
				flidx < array_capacity(__static_percpu_variable(physmemalloc->pmafl_active_pageblk, 0).pageblk_pointersv);
				++flidx )
		{
			__static_percpu_variable(physmemalloc->pmafl_active_pageblk, cpuidx).pageblk_pointersv[flidx] = NULL;
		}
	}

#ifdef CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS
	for_each_cpu_index_in_system(cpuidx) {
		atomic_counter_init(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_free_words);
		atomic_counter_init(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_allocated_words);
		atomic_counter_init(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_successful_allocations);
		atomic_counter_init(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_failed_allocations);
	}
#endif /* CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS */

	function_postcondition_loop (
		for ( unsigned int flidx = 0; flidx < array_capacity(physmemalloc->pmafl_pageblks_available); ++flidx ),
			freelist_is_empty(&physmemalloc->pmafl_pageblks_available[flidx]) );
	function_postcondition ( freelist_is_empty(&physmemalloc->pmafl_pageblks_full) );

	debug_printf_trace("The physical memory allocator ‘%s’ (%p) has been initialized successfully.",
		mm_physmemory_allocator_name(physmemalloc), physmemalloc);

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : physmemory_allocator_deinit
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by physmemalloc_allocate, physmemalloc_zallocate
 *                 or physmemalloc_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 ***********************************************************************************************************/

static void
physmemory_allocator_deinit (physmemory_allocator_t* physmemalloc)
{
	debug_printf_function_trace("physmemalloc=%p", physmemalloc);

	if ( unlikely ( physmemalloc == NULL ) )
		return;

	function_precondition ( physmemalloc->physmemzone != NULL );

	mm_physpageblk_t* pageblk, * pageblk_save;

	for_each_pageblock_in_freelist_mutable(pageblk, pageblk_save, &physmemalloc->pmafl_pageblks_full)
		delete_pageblk(pageblk);

	for ( unsigned int flidx = 0; flidx < array_capacity(physmemalloc->pmafl_pageblks_available); ++flidx )
		for_each_pageblock_in_freelist_mutable(pageblk, pageblk_save, &physmemalloc->pmafl_pageblks_available[flidx])
			delete_pageblk(pageblk);

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {
		for ( unsigned int flidx = 0;
				flidx < array_capacity(__static_percpu_variable(physmemalloc->pmafl_active_pageblk, 0).pageblk_pointersv);
				++flidx )
		{
			__static_percpu_variable(physmemalloc->pmafl_active_pageblk, cpuidx).pageblk_pointersv[flidx] = NULL;
		}
	}

#if defined(CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS)
	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			atomic_counter_read(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_free_words) == 0 );
#endif /* CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS */

	function_postcondition_loop (
		for ( unsigned int flidx = 0; flidx < array_capacity(physmemalloc->pmafl_pageblks_available); ++flidx ),
			freelist_is_empty(&physmemalloc->pmafl_pageblks_available[flidx]) );
	function_postcondition ( freelist_is_empty(&physmemalloc->pmafl_pageblks_full) );
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __physmemory_allocate_fastpath
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : This is the fast path to memory allocation from pool @physmemalloc: Just return the element
 *                 that is currently free or scan the active pageblk for a properly aligned (@alignment) element.
 *****************************************************************************************************************/

static inline void *
__physmemory_allocate_fastpath (physmemory_allocator_t *const physmemalloc, unsigned long nr_words,
										  unsigned int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemalloc=%p,nr_words=%lu,alignment=%d,cpuidx=%u",
		physmemalloc, nr_words, alignment, cpuidx);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( physmemalloc->physmemzone != NULL );
	function_precondition ( nr_words > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	const unsigned int _flidx = FREELIST_INDEX_OF_NR_WORDS(nr_words);

	mm_physpageblk_t *const active_pageblk =
		__static_percpu_variable(physmemalloc->pmafl_active_pageblk, cpuidx).pageblk_pointersv[_flidx];

	debug_printf_trace("The active pageblock(flidx=%u) of physmemory allocator ‘%s’ (%p) for cpuidx %u is %p.",
		_flidx, mm_physmemory_allocator_name(physmemalloc), physmemalloc, cpuidx, active_pageblk);

	if ( unlikely ( active_pageblk == NULL ) )
		return NULL;	/* will be handled by the slowpath code (`__physmemory_allocate_slowpath') */

	mm_physmemalloc_pageblock_header_t *const pgblkheader = mm_physpage_virtaddr(active_pageblk);

	assert ( pgblkheader != NULL );
	assert ( pgblkheader->physmemory_allocator == physmemalloc );

	const unsigned int alloced_element_idx = bitmap_find_1s_block(&pgblkheader->free_elements_bitmap, 0, nr_words);

	if ( unlikely ( alloced_element_idx >= bitmap_numofbits(&pgblkheader->free_elements_bitmap) ) )
		return NULL;	/* will be handled by the slowpath code (`__physmemory_allocate_slowpath') */

	bitmap_clear_nr_bits(&pgblkheader->free_elements_bitmap, alloced_element_idx, nr_words);

	debug_printf_trace("Found %lu free contiguous word(s) in pageblock %p of flidx %u of cpuidx %u of physmemory allocator ‘%s’ (%p) at word index %u.",
		nr_words, active_pageblk, _flidx, cpuidx, mm_physmemory_allocator_name(physmemalloc), physmemalloc, alloced_element_idx);

#ifdef CONFIG_MM_PHYSMEMALLOC_COLLECT_STATISTICS
	atomic_counter_decrement(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_free_words);
#endif /* CONFIG_MM_PHYSMEMALLOC_COLLECT_STATISTICS */

	mm_physmemalloc_element_t *const elements_array = ELEMENTS_ARRAY_BASEADDR(pgblkheader);
	mm_physmemalloc_element_t *const allocated_element = &elements_array[alloced_element_idx];

	assert ( ((char *) allocated_element - (char *) pgblkheader) >= 0 );

	allocated_element->header_distance	= (char *) allocated_element - (char *) pgblkheader;
	allocated_element->nr_words			= nr_words;

	function_postcondition ( is_pointer_aligned_to(&allocated_element->dataword, alignment) );

	debug_printf_trace("Allocation SUCCESS: Allocated %lu word(s) (%zu bytes) at (virtaddr=%p,physaddr=%pa) by physmemory allocator ‘%s’ (%p) from physmemzone ‘%s’ (%p)",
		nr_words, nr_words * member_sizeof(mm_physmemalloc_element_t, dataword),
		&allocated_element->dataword, mm_virt_to_phys_addr(&allocated_element->dataword),
		mm_physmemory_allocator_name(physmemalloc), physmemalloc,
		mm_physmemzone_name(physmemalloc->physmemzone), physmemalloc->physmemzone);

	return &allocated_element->dataword;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __physmemory_allocate_slowpath
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Allocate element from the given memory pool @physmemalloc possibly requesting page memory
 *                 from the backend page allocator if more memory is needed to satisfy the request.
 *************************************************************************************************************/

static void *
__physmemory_allocate_slowpath (physmemory_allocator_t *const physmemalloc, const unsigned long nr_words,
										  const unsigned int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemalloc=%p,nr_words=%lu,alignment=%u,cpuidx=%u",
		physmemalloc, nr_words, alignment, cpuidx);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( nr_words > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	/*
	 * Walk the array of pageblock freelists trying to find one with enough contiguous words
	 * to satisfy the request...
	 */

	unsigned int start_flidx = FREELIST_INDEX_OF_NR_WORDS(nr_words);

	if ( start_flidx >= array_capacity(physmemalloc->pmafl_pageblks_available) )
		start_flidx = array_capacity(physmemalloc->pmafl_pageblks_available) - 1;

	for ( unsigned int flidx = start_flidx; flidx < array_capacity(physmemalloc->pmafl_pageblks_available); ++flidx ) {
		void *p = allocate_element_from_freelist(&physmemalloc->pmafl_pageblks_available[flidx], physmemalloc,
															  nr_words, alignment, cpuidx);
		if ( p != NULL )
			return p;
	}

	/*
	 * ... Otherwise, allocate new page(s) from the page allocator,
	 * initialize them as pageblks and add them to the empty freelist.
	 */

	assert ( !__check_for_multiplication_overflow(nr_words, member_sizeof(mm_physmemalloc_element_t, dataword)) );
	assert ( !__check_for_addition_overflow(sizeof(mm_physmemalloc_element_t), nr_words * member_sizeof(mm_physmemalloc_element_t, dataword)) );

	const unsigned int pageblk_len =
		divide_round_up(sizeof(mm_physmemalloc_element_t)
							  + nr_words * member_sizeof(mm_physmemalloc_element_t, dataword),
							 PAGE_SIZE);

	debug_printf_trace("Allocating a new pageblock comprising %lu physical page(s) for physmemory allocator ‘%s’ (%p) from physmemzone ‘%s’ (%p)... ",
		pageblk_len, mm_physmemory_allocator_name(physmemalloc), physmemalloc,
		mm_physmemzone_name(physmemalloc->physmemzone), physmemalloc->physmemzone);

	mm_physpageblk_t* pageblk = __physpage_allocate_pageblk(physmemalloc->physmemzone, pageblk_len);

	if ( unlikely ( pageblk == NULL ) ) {
		debug_printf_trace("ERROR: the backend memory allocator has no more free space memory to allocate new pageblks for physmemalloc ‘%s’ (%p).",
			mm_physmemory_allocator_name(physmemalloc), physmemalloc);
		return NULL;	/* memory is probably exhausted */
	}

	unsigned int _flidx = FREELIST_INDEX_OF_NR_WORDS(nr_words);

	if ( _flidx >= array_capacity(physmemalloc->pmafl_pageblks_available) )
		_flidx = array_capacity(physmemalloc->pmafl_pageblks_available) - 1;

	init_pageblock(physmemalloc, pageblk, cpuidx);
	add_pageblk_to_freelist_tail(pageblk, &physmemalloc->pmafl_pageblks_available[_flidx]);

	__static_percpu_variable(physmemalloc->pmafl_active_pageblk, cpuidx).pageblk_pointersv[_flidx] =
		mm_physmemalloc_pageblklist_tail(&physmemalloc->pmafl_pageblks_available[_flidx]);

	debug_printf_trace("Pageblock allocation completed: pmafl_active_pageblk[cpuidx=%u][flidx=%u]=%p",
		cpuidx, _flidx, __static_percpu_variable(physmemalloc->pmafl_active_pageblk, cpuidx));

	function_postcondition ( mm_physpageblock_length(pageblk) == pageblk_len );
	function_postcondition ( !mm_physpageblklist_is_empty(&physmemalloc->pmafl_pageblks_available[_flidx]) );
	function_postcondition ( __static_percpu_variable(physmemalloc->pmafl_active_pageblk, cpuidx).pageblk_pointersv[_flidx] != NULL );

	return __physmemory_allocate_fastpath(physmemalloc, nr_words, alignment, cpuidx);
}

/* ________________________________________________________________________________________________________________*/
/******************************************************************************************************************
 * Function Names : allocate_element_from_freelist
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Allocate a memory pool element from @mempool from the given freelist @freelist aligned
 *                  at @alignment boundary.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @freelist  - The freelist to try to allocate from.
 *                 @mempool   - The associated memory pool from which to allocate.
 *                 @alignment - The alignment requirement of the allocation request (must be > 0).
 * Return        : A pointer to the allocated memory pool's element or NULL if the allocation cannot be satisifed
 *                 (either because the freelist is completely full or a block of alignment requirement @alignment
 *                 cannot be found.)
 ******************************************************************************************************************/

static inline void*
allocate_element_from_freelist (mm_physmemoryalloc_freelist_t *const freelist, physmemory_allocator_t *const physmemalloc,
										  unsigned long nr_words, unsigned int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("freelist=%p,physmemalloc=%p,alignment=%d,cpuidx=%u",
		freelist, physmemalloc, alignment, cpuidx);

	function_precondition ( freelist != NULL );
	function_precondition ( physmemalloc != NULL );
	function_precondition ( nr_words > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	mm_physpageblk_t* pageblkdesc, *pageblkdesc_sav;

	for_each_pageblock_in_freelist_mutable(pageblkdesc, pageblkdesc_sav, freelist) {

		debug_printf_trace("Pageblock: (%p,ppn=%lu,virtaddr=%p,physaddr=%pa)",
			pageblkdesc, mm_physpageblock_ppn(pageblkdesc), mm_physpageblock_virtaddr(pageblkdesc), mm_physpageblock_physaddr(pageblkdesc));

		mm_physmemalloc_pageblock_header_t *const pgblkheader = mm_physpageblock_virtaddr(pageblkdesc);
		unsigned int alloced_element_idx = bitmap_find_1s_block(&pgblkheader->free_elements_bitmap, 0, nr_words);

		if ( alloced_element_idx < bitmap_numofbits(&pgblkheader->free_elements_bitmap) ) {

			bitmap_clear_nr_bits(&pgblkheader->free_elements_bitmap, alloced_element_idx, nr_words);

			debug_printf_trace("Found %lu free contiguous word(s) in pageblock %p of physmemory allocator ‘%s’ (%p) at word index %u.",
				nr_words, pgblkheader->backend_pageblk_descriptor, mm_physmemory_allocator_name(physmemalloc), physmemalloc,
				alloced_element_idx);

			mm_physmemalloc_element_t *const elements_array = ELEMENTS_ARRAY_BASEADDR(pgblkheader);
			mm_physmemalloc_element_t *const allocated_element = &elements_array[alloced_element_idx];

			assert ( (char *) allocated_element - (char *) pgblkheader >= 0 );

			allocated_element->header_distance	= (char *) allocated_element - (char *) pgblkheader;
			allocated_element->nr_words			= nr_words;

#ifdef CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS
			atomic_counter_decrement(&__static_percpu_variable(physmemalloc->statistics, cpuidx).nr_free_words);
#endif /* CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS */

			function_postcondition ( is_pointer_aligned_to(&allocated_element->dataword, alignment) );

			return &allocated_element->dataword;
		}
	} /* for_each_pageblock_in_freelist */

	return NULL;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : init_pageblock
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize the pageblk freelist @pageblkset and chain all elements to one another.
 *******************************************************************************************************/

static void
init_pageblock (physmemory_allocator_t *const physmemalloc, mm_physpageblk_t *const pageblk, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemalloc=%p,pageblk=%p,cpuidx=%u", physmemalloc, pageblk, cpuidx);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( pageblk != NULL );

	debug_printf_trace("Initializing pageblock %p of physmemory allocator ‘%s’ (%p)... ",
		pageblk, mm_physmemory_allocator_name(physmemalloc), physmemalloc);

	debug_printf_trace("Pageblock: (%p,nr_pages=%lu,ppn=%lu,virtaddr=%p,physaddr=%pa) of physmemory allocator ‘%s’ (%p)... ",
		pageblk, mm_physpageblock_length(pageblk), mm_physpageblock_ppn(pageblk),
		mm_physpageblock_virtaddr(pageblk), mm_physpageblock_physaddr(pageblk),
		mm_physmemory_allocator_name(physmemalloc), physmemalloc);

	assert ( !__ulong_check_for_multiplication_overflow(mm_physpageblock_length(pageblk), PAGE_SIZE) );

	mm_physmemalloc_pageblock_header_t *const pgblkheader = mm_physpage_virtaddr(pageblk);
	unsigned int nr_words_capacity = (mm_physpageblock_length(pageblk) * PAGE_SIZE) / member_sizeof(mm_physmemalloc_element_t, dataword);

	pgblkheader->physmemory_allocator		 = physmemalloc;
	pgblkheader->backend_pageblk_descriptor = pageblk;

	static_bitmap_init_at(&pgblkheader->free_elements_bitmap, nr_words_capacity);

	const size_t header_size =
		offsetof(mm_physmemalloc_pageblock_header_t, free_elements_bitmap) + bitmap_sizeof(&pgblkheader->free_elements_bitmap);

	debug_printf_trace("Header size of pageblock %p of physmemory allocator ‘%s’ (%p) is %zu bytes.",
		pageblk, mm_physmemory_allocator_name(physmemalloc), physmemalloc, header_size);

	assert ( nr_words_capacity > divide_round_up(header_size, member_sizeof(mm_physmemalloc_element_t, dataword)) );
	nr_words_capacity -= divide_round_up(header_size, member_sizeof(mm_physmemalloc_element_t, dataword));

	static_bitmap_init_at(&pgblkheader->free_elements_bitmap, nr_words_capacity);

	bitmap_set_nr_bits(&pgblkheader->free_elements_bitmap, 0, nr_words_capacity);

	debug_printf_trace("Free elements bitmap in pageblock %p of physmemory allocator ‘%s’ (%p) is %zu bits long (%zu bytes).",
		pageblk, mm_physmemory_allocator_name(physmemalloc), physmemalloc,
		bitmap_numofbits(&pgblkheader->free_elements_bitmap), bitmap_sizeof(&pgblkheader->free_elements_bitmap));

#ifdef FUNCTION_TRACE
	const mm_physmemalloc_element_t *const elements_array = ELEMENTS_ARRAY_BASEADDR(pgblkheader);
	debug_printf_trace("Elements array of pageblock %p of physmemory allocator ‘%s’ (%p) starts at %p (offset %lu)... ",
		pageblk, mm_physmemory_allocator_name(physmemalloc), physmemalloc, elements_array,
		(char *)elements_array - (char *)pgblkheader);
#endif /* FUNCTION_TRACE */

	assert ( bitmap_ffs(&pgblkheader->free_elements_bitmap) == 0 );
	assert ( bitmap_fls(&pgblkheader->free_elements_bitmap) == bitmap_numofbits(&pgblkheader->free_elements_bitmap) - 1 );
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_pageblk_to_freelist
 * Description   : Add a given @pageblk to the freelist between its @previous and @next pageblks.
 *******************************************************************************************************/

static inline void
add_pageblk_to_freelist (mm_physmemoryalloc_freelist_t *const pageblk,
								 mm_physmemoryalloc_freelist_t *const previous, mm_physmemoryalloc_freelist_t *const next)
{
	function_precondition ( pageblk != NULL );
	function_precondition ( previous != NULL );
	function_precondition ( next != NULL );

	mm_physpage_pagelist_add(pageblk, previous, next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_pageblk_to_freelist_head
 * Description   : Add a given @pageblk to the head of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_pageblk_to_freelist_head (mm_physpageblk_t *const pageblk, mm_physmemoryalloc_freelist_t *const freelist)
{
	function_precondition ( pageblk != NULL );
	function_precondition ( freelist != NULL );

	add_pageblk_to_freelist(&pageblk->freelist, freelist, freelist->next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_pageblk_to_freelist_tail
 * Description   : Add a given @pageblk to the tail of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_pageblk_to_freelist_tail (mm_physpageblk_t *const pageblk, mm_physmemoryalloc_freelist_t *const freelist)
{
	function_precondition ( pageblk != NULL );
	function_precondition ( freelist != NULL );

	add_pageblk_to_freelist(&pageblk->freelist, freelist->previous, freelist);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : delete_pageblk
 * Description   : Remove a pageblk from its associated freelist and release its page back to the physical
 *                 page allocator.
 *******************************************************************************************************/

static inline void
delete_pageblk (mm_physpageblk_t *const pageblk)
{
	debug_printf_function_trace("pageblk=%p", pageblk);

	function_precondition ( pageblk != NULL );

	mm_physmemalloc_pageblock_header_t *const pgblkheader = mm_physpage_virtaddr(pageblk);
	assert ( pgblkheader != NULL );

#ifdef FUNCTION_TRACE
	physmemory_allocator_t *const physmemalloc = pgblkheader->physmemory_allocator;
	assert ( physmemalloc != NULL );

	debug_printf_trace("Releasing pageblk (%p,ppn=%lu,virtaddr=%p,physaddr=%pa) of physmemory allocator ‘%s’ (%p)... ",
		pageblk, mm_physpageblock_ppn(pageblk),mm_physpageblock_virtaddr(pageblk), mm_physpageblock_physaddr(pageblk),
		mm_physmemory_allocator_name(physmemalloc), physmemalloc);
#endif /* FUNCTION_TRACE */

	remove_pageblk_from_freelist(pgblkheader->backend_pageblk_descriptor);
	__physpage_free_pageblock(pageblk);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_is_empty
 * Description   : Check whether or not the given freelist @freelist is empty.
 *******************************************************************************************************/

static inline bool
freelist_is_empty(const mm_physmemoryalloc_freelist_t* freelist)
{
	function_precondition ( freelist != NULL );

	return freelist->next == freelist;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : remove_pageblk_from_freelist
 * Description   : Remove a given @pageblk from its associated freelist.
 *******************************************************************************************************/

static inline void
remove_pageblk_from_freelist (mm_physpageblk_t *const pageblk)
{
	function_precondition ( pageblk != NULL );
	mm_physpage_pagelist_remove(&pageblk->freelist);
}

#ifdef FUNCTION_TRACE
static inline void
__debug_printf_small_pageblk_bitmap(const bitmap_t* bitmap, const char* varname)
{
	extern int printf(const char* fmt,...);
   printf("%20s (%lu bits | size %u bytes): 0x", varname, bitmap->bitlen, bitmap_sizeof(bitmap));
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

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : physmemory_allocator_constructor (physmemory_allocator_t::constructor)
 * Description   : This is the constructor function for the class physmemory_allocator_t.
 * ------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the physmemory_allocator_t class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed physmemory_allocator.
 *                 @parent - The parent of the constructed physmemory_allocator or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the physmemory_allocator.
 * Return        : A pointer to the newly initialized physmemory_allocator.
 * ------------------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed physmemory_allocators, therefore the memory for the physmemory_allocator (@self)
 *                 should have already been allocated before the constructor is called!
 **************************************************************************************************************/

static void*
physmemory_allocator_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );

	physmemory_allocator_t *const self_physmemory_allocator = self;

	const __oca_physmemory_allocator_construction_arguments_t *const pmzaca =
		(__oca_physmemory_allocator_construction_arguments_t *) vargs;

	physical_memory_zone_t *const physmemzone	= pmzaca->physical_memory_zone;

	/* construction of the physmemory_allocator's part of the object */
	status_t status = physmemory_allocator_init (self_physmemory_allocator, physmemzone);

	if ( statusp != NULL )
		*statusp = status;

	if ( unlikely ( status != SUCCESS ) )
		return NULL;

	return self_physmemory_allocator;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemory_allocator_destructor (physmemory_allocator_t::destructor)
 * Description   : This is the destructor function for the class physmemory_allocator_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the physmemory_allocator class to be destroyed.
 *******************************************************************************************************/

static void
physmemory_allocator_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(object*,self) != &_PhysicalMemoryAllocatorClass_ );

	physmemory_allocator_t *const physmemalloc = static_cast(physmemory_allocator_t*,self);
	physmemory_allocator_deinit (physmemalloc);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
