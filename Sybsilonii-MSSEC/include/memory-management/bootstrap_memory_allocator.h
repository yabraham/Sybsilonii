
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bootstrap_memory_allocator.h                                                    **
 **  Description: This is the implementation of the dynamic physical memory allocator providing   **
 **               physical memory allocation services on a first-fit basis during runtime.        **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_BOOTSTRAP_MEMORY_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_BOOTSTRAP_MEMORY_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#define SKIP_BITMAP_NULL_CHECK
#include <library/bitmap.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct bootmemory_allocator_t - memory management's bootstrap memory allocator.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct bootmemory_allocator {

	/* @pages_freelist_bitmap:
	 * The pages freelist bitmap represents a bit for every physical memory page in the memory
	 * address space including reserved, holes and otherwise non-allocatable memory areas. */
	dynamic_bitmap_t		pages_freelist_bitmap;		/* 1 for a free memory page, 0 for a used one */

	/* @next_alloc_offset:
	 * The end of the last page offset within the @pages_freelist_bitmap bitmap that is allocated. */
	unsigned long			next_alloc_offset;

	/* @freelist_hys_pgidx and @freelist_nr_pages:
	 * The physical page index of and the number of pages in the physical memory page reserved for
	 * the bootmemory allocator itself (specifically for storing the freelist bitmap @pages_freelist_bitmap. */
	mm_ppn_t					freelist_ppn;			/* the Physical Page Number (PPN) where the freelist starts. */
	unsigned long			freelist_nr_pages;

#ifdef CONFIG_SYSTEM_NUMA
	/* @memory_node:
	 * The memory node in a NUMA memory architecture this bootmemory allocator belongs to. */
	mm_memory_node_t	*	memory_node;
#endif /* CONFIG_SYSTEM_NUMA */

	/* Statistical information regarding the number of contiguous memory areas (@nr_contiguous_regions), the
	 * total number of pages (@nr_pages) and the total size in bytes (@total_bytes) of the physical memory
	 * under the direct control of the bootmemory allocator. */
	unsigned long			nr_pages;
	size_t					mem_size;

} bootmemory_allocator_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bootmemory_allocator_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a bootstrap memory allocator u physical address @base_physaddr to handle
 *                 a maximum of @max_size bytes of memory.
 *******************************************************************************************************/

extern status_t bootmemory_allocator_initialize (bootmemory_allocator_t* bootmemalloc, size_t max_size, phys_addr_t freelist_physaddr);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bootmemory_allocate / bootmemory_zallocate
 * -------------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the kernel's virtual memory store and
 *                 clear its content to zero (for kmemzalloc)
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @size         - The required size of the memory.
 *                 @align        - The required alignment of the memory block.
 *                 @map          - Whether or not to map the allocated memory into the virtual address
 *                                 space of the caller.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *********************************************************************************************************/

extern void* bootmemory_allocate (bootmemory_allocator_t* bootmemalloc, size_t size, unsigned int align, bool map);
extern void* bootmemory_zallocate (bootmemory_allocator_t* bootmemalloc, size_t size, unsigned int align, bool map);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : bootmemory_reallocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 bootmemory_allocate or bootmemory_zallocate.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @p            - The memory of which size is to be changed.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @align        - The required alignment of the memory block.
 *                 @map          - Whether or not to map the allocated memory into the virtual address
 *                                 space of the caller.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 *************************************************************************************************************/

extern void* bootmemory_reallocate (bootmemory_allocator_t* bootmemalloc, void* p, size_t new_size, unsigned int align, bool map);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bootmemory_free
 * -------------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by bootmemory_allocate, bootmemory_zallocate
 *                 or bootmemory_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @p     - The memory to be released back to the system.
 *                 @unmap - Whether or not to unmap the page mapping associated with the memory to free.
 * Return        : None.
 * -------------------------------------------------------------------------------------------------------
 * Notes         :
 *********************************************************************************************************/

extern void bootmemory_free (bootmemory_allocator_t* bootmemalloc, void* p, size_t size, bool unmap);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bootmemory_reserve
 * -----------------------------------------------------------------------------------------------------
 * Description   : Reserve specific physical pages from allocation.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @ppn          - The required Physical Page Number (ppn) from which to reserve.
 *                 @count        - The number of pages to reserve.
 *                 @physaddr     - Receive the physical address of the page(s) requested.
 *                 @map          - Whether or not to map the memory allocated to the address space of
 *                                 the caller.
 *******************************************************************************************************/

extern status_t bootmemory_reserve (bootmemory_allocator_t* bootmemalloc, mm_ppn_t ppn, unsigned long count, phys_addr_t* physaddr, bool map);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : bootmemoryalloc_add_region / bootmemoryalloc_remove_region
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Add a range [@physmem_baseaddr,@physmem_baseaddr+@size] of physical memory that will be
 *                  available for memory allocations. / Remove a range [@physmem_baseaddr,@physmem_baseaddr+@size]
 *                  of physical memory from the available memory of bootstrap memory allocator @bootmemalloc.
 ******************************************************************************************************************/

extern status_t bootmemory_allocator_add_region (bootmemory_allocator_t* bootmemalloc, phys_addr_t physmem_baseaddr, size_t size);
extern status_t bootmemory_allocator_remove_region (bootmemory_allocator_t* bootmemalloc, phys_addr_t physmem_baseaddr, size_t size);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : bootmemoryalloc_add_pages / bootmemoryalloc_remove_pages
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Add a range [@base_ppn,@base_ppn+@nr_pages] of physical memory pages that will be
 *                  available for memory allocations. / Remove a range [@base_ppn,@base_ppn+@nr_pages]
 *                  of physical memory pages from the available memory of bootstrap memory allocator @bootmemalloc.
 ******************************************************************************************************************/

extern status_t bootmemory_allocator_add_pages (bootmemory_allocator_t* bootmemalloc, mm_ppn_t base_ppn, unsigned long nr_pages);
extern status_t bootmemory_allocator_remove_pages (bootmemory_allocator_t* bootmemalloc, mm_ppn_t base_ppn, unsigned long nr_pages);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : bootmemoryalloc_next_freepage / bootmemoryalloc_next_allocpage
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Return the next free / allocated page in the bootstrap memory allocator @bootmemalloc starting
 *                  from a given page number (@from_ppn).
 ******************************************************************************************************************/

static inline mm_ppn_t bootmemory_allocator_next_freepage (bootmemory_allocator_t* bootmemalloc, mm_ppn_t from_ppn);
static inline mm_ppn_t bootmemory_allocator_next_allocpage (bootmemory_allocator_t* bootmemalloc, mm_ppn_t from_ppn);

#define bootmemory_self_size(bootmemalloc) \
	(sizeof(*(bootmemalloc)) + bitmap_sizeof(&((bootmemalloc)->pages_freelist_bitmap)))

static inline mm_ppn_t bootmemory_allocator_next_freepage(bootmemory_allocator_t* bootmemalloc, mm_ppn_t from_ppn)
{
	function_precondition ( bootmemalloc != NULL );
	return bitmap_ffs_from_bit(&bootmemalloc->pages_freelist_bitmap, from_ppn);
}

static inline mm_ppn_t bootmemory_allocator_next_allocpage(bootmemory_allocator_t* bootmemalloc, mm_ppn_t from_ppn)
{
	function_precondition ( bootmemalloc != NULL );
	return bitmap_ffz_from_bit(&bootmemalloc->pages_freelist_bitmap, from_ppn);
}

static inline unsigned long bootmemory_allocator_required_prealloc_size (const size_t max_size)
{
	/* Calculate the number of pages required to handle @nr_max_size of bytes in system memory */
	const unsigned long nr_pages = divide_round_up(max_size, PAGE_SIZE);
	return sizeof(bootmemory_allocator_t) + numofbytes_of_bitlen(nr_pages);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : for_each_free_physmem_region_from / for_each_free_physmem_region
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Scan the given physical memory for free page regions (contiguous array of free pages) optionally
 *                  satrting from a given page number (@from_ppn).
 ******************************************************************************************************************/

#define for_each_free_physmem_region_from(bootmemalloc,from_ppn,ppn,ppn_e)							\
	for (																													\
		(ppn) = bitmap_ffs_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (from_ppn)),			\
			(ppn_e) = bitmap_ffz_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (ppn));			\
		(ppn) < bitmap_numofbits(&(bootmemalloc)->pages_freelist_bitmap);								\
		(ppn) = bitmap_ffs_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (ppn_e)), 			\
			(ppn_e) = bitmap_ffz_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (ppn)) )

#define for_each_free_physmem_region(bootmemalloc,ppn,ppn_e)				\
	for_each_free_physmem_region_from((bootmemalloc), 0, (ppn), (ppn_e))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : for_each_allocated_physmem_region_from / for_each_allocated_physmem_region
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Scan the given physical memory for allocated page regions (contiguous array of allocated pages)
 *                  optionally starting from a given page number (@from_ppn).
 ******************************************************************************************************************/

#define for_each_allocated_physmem_region_from(bootmemalloc,from_ppn,ppn,ppn_e)					\
	for (																													\
		(ppn) = bitmap_ffz_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (from_ppn)),			\
			(ppn_e) = bitmap_ffs_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (ppn));			\
		(ppn) < bitmap_numofbits(&(bootmemalloc)->pages_freelist_bitmap);								\
		(ppn) = bitmap_ffz_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (ppn_e)), 			\
			(ppn_e) = bitmap_ffs_from_bit(&(bootmemalloc)->pages_freelist_bitmap, (ppn)) )

#define for_each_allocated_physmem_region(bootmemalloc,ppn,ppn_e)					\
	for_each_allocated_physmem_region_from((bootmemalloc), 0, (ppn), (ppn_e))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_BOOTSTRAP_MEMORY_ALLOCATOR_H__ */
