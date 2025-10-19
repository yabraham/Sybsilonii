
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_physical_page_allocator.h                                  **
 **  Description: This is the header file for the buddy physical page allocator that provides the **
 **               physical page allocation services.                                              **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_PAGE_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_PAGE_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_page_color.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/translation.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physical_page_allocator_initialize
 * Description   : Initialize a physical memory page allocator.
 *******************************************************************************************************/

extern status_t __mm_physical_page_allocator_initialize (bootmemory_allocator_t* bootmemalloc);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate / __physpage_zallocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate physical memory pages and optionally clear their content to zero (in the case of the
 *                 `__physpage_zallocate' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_physpage_t* __physpage_allocate (physical_memory_zone_t* physmemzone, unsigned long nr_pages);
static inline mm_physpage_t* __physpage_zallocate (physical_memory_zone_t* physmemzone, unsigned long nr_pages);

#define __mm_page_allocate(physmemzone, nr_pages) __physpage_allocate((physmemzone), (nr_pages))
#define __mm_page_zallocate(physmemzone, nr_pages) __physpage_zallocate((physmemzone), (nr_pages))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate / physpage_zallocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __physpage_allocate and __physpage_zallocate but returns the virtual address instead of
 *                 the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate (physical_memory_zone_t* physmemzone, unsigned long nr_pages);
static inline void* physpage_zallocate (physical_memory_zone_t* physmemzone, unsigned long nr_pages);

#define mm_page_allocate(physmemzone, nr_pages) physpage_allocate((physmemzone), (nr_pages))
#define mm_page_zallocate(physmemzone, nr_pages) physpage_zallocate((physmemzone), (nr_pages))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_at / __physpage_zallocate_at
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate physical memory pages and optionally clear their content to zero (in the case of the
 *                 `__physpage_zallocate' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_physpage_t* __physpage_allocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages);
static inline mm_physpage_t* __physpage_zallocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages);

#define __mm_page_allocate_at(physmemzone, ppn, nr_pages) __physpage_allocate_at((physmemzone), (ppn), (nr_pages))
#define __mm_page_zallocate_at(physmemzone, ppn, nr_pages) __physpage_zallocate_at((physmemzone), (ppn), (nr_pages))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_at / physpage_zallocate_at
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __physpage_allocate and __physpage_zallocate but returns the virtual address instead of
 *                 the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages);
static inline void* physpage_zallocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages);

#define mm_page_allocate_at(physmemzone, ppn, nr_pages) physpage_allocate_at((physmemzone), (ppn), (nr_pages))
#define mm_page_zallocate_at(physmemzone, ppn, nr_pages) physpage_zallocate_at((physmemzone), (ppn), (nr_pages))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_oforder / __physpage_zallocate_oforder
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate physical memory pages in power of 2 (order) and optionally clear their content to zero
 *                 (in the case of `__physpage_zallocate' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_physpage_t* __physpage_allocate_oforder (physical_memory_zone_t* physmemzone, unsigned int order);
static inline mm_physpage_t* __physpage_zallocate_oforder (physical_memory_zone_t* physmemzone, unsigned int order);

#define __mm_page_allocate_oforder(physmemzone, order) __physpage_allocate_oforder((physmemzone), (order))
#define __mm_page_zallocate_oforder(physmemzone, order) __physpage_zallocate_oforder((physmemzone), (order))

static inline mm_physpage_t* __physpage_allocate_oforder_quick (physical_memory_zone_t* physmemzone, unsigned int order);
static inline mm_physpage_t* __physpage_zallocate_oforder_quick (physical_memory_zone_t* physmemzone, unsigned int order);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_oforder / physpage_zallocate_oforder
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__physpage_allocate_oforder' and `__physpage_zallocate_oforder' but returns the virtual
 *                 address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_oforder (physical_memory_zone_t* physmemzone, unsigned int order);
static inline void* physpage_zallocate_oforder (physical_memory_zone_t* physmemzone, unsigned int order);

#define mm_page_allocate_oforder(physmemzone, order) physpage_allocate_oforder((physmemzone), (order))
#define mm_page_zallocate_oforder(physmemzone, order) physpage_zallocate_oforder((physmemzone), (order))

static inline void* physpage_allocate_oforder_quick (physical_memory_zone_t* physmemzone, unsigned int order);
static inline void* physpage_zallocate_oforder_quick (physical_memory_zone_t* physmemzone, unsigned int order);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_for_cpu / __physpage_zallocate_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate physical memory pages from the per-CPU freelist and optionally clear their content to
 *                 zero (in the case of `physpage_zallocate_for_cpu' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the per-CPU pages from.
 *                 @cpuidx - The CPU index for which to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

static inline mm_physpage_t* __physpage_allocate_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);
static inline mm_physpage_t* __physpage_zallocate_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);

#define __mm_page_allocate_for_cpu(physmemzone, nr_pages, cpuidx) __physpage_allocate_for_cpu((physmemzone), (nr_pages), (cpuidx))
#define __mm_page_zallocate_for_cpu(physmemzone, nr_pages, cpuidx) __physpage_zallocate_for_cpu((physmemzone), (nr_pages), (cpuidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_for_cpu / physpage_zallocate_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__physpage_allocate' and `__physpage_zallocate' but return the virtual address instead
 *                 of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);
static inline void* physpage_zallocate_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);

#define mm_page_allocate_for_cpu(physmemzone, nr_pages, cpuidx) physpage_allocate_for_cpu((physmemzone), (nr_pages), (cpuidx))
#define mm_page_zallocate_for_cpu(physmemzone, nr_pages, cpuidx) physpage_zallocate_for_cpu((physmemzone), (nr_pages), (cpuidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_aligned / __physpage_zallocate_aligned
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate physical memory pages aligned at a n * PAGE_SIZE boundary and optionally clear their
 *                 content to zero (in the case of `physpage_zallocate_aligned' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @alignment   - The alignment requirement which is interpreted as @align * PAGE_SIZE.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

extern mm_physpage_t* __physpage_allocate_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment);
static inline mm_physpage_t* __physpage_zallocate_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment);

#define __mm_page_allocate_aligned(physmemzone, nr_pages, alignment) __physpage_allocate_aligned((physmemzone), (nr_pages), (alignment))
#define __mm_page_zallocate_aligned(physmemzone, nr_pages, alignment) __physpage_zallocate_aligned((physmemzone), (nr_pages), (alignment))

extern mm_physpage_t* __physpage_allocate_aligned_quick (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_aligned / physpage_zallocate_aligned
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__physpage_allocate_aligned' and `__physpage_zallocate_aligned' but returns the virtual
 *                 address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment);
static inline void* physpage_zallocate_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment);

#define mm_page_allocate_aligned(physmemzone, nr_pages, alignment) physpage_allocate_aligned((physmemzone), (nr_pages), (alignment))
#define mm_page_zallocate_aligned(physmemzone, nr_pages, alignment) physpage_zallocate_aligned((physmemzone), (nr_pages), (alignment))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_colored / __physpage_zallocate_colored
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a single physical memory page aligned at a specific cache color boundary, optionally
 *                 clearing its content to zero (in the case of `physpage_zallocate_colored' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @color       - The cache color requirement of the request page.
 * Return        : A pointer to the newly allocate memory page or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_physpage_t* __physpage_allocate_colored (physical_memory_zone_t* physmemzone, unsigned int color);
static inline mm_physpage_t* __physpage_zallocate_colored (physical_memory_zone_t* physmemzone, unsigned int color);

#define __mm_page_allocate_colored(physmemzone, color) __physpage_allocate_colored((physmemzone), (color))
#define __mm_page_zallocate_colored(physmemzone, color) __physpage_zallocate_colored((physmemzone), (color))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_colored / physpage_zallocate_colored
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __physpage_allocate_colored and __physpage_zallocate_colored but returns the virtual address
 *                 instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_colored (physical_memory_zone_t* physmemzone, unsigned int color);
static inline void* physpage_zallocate_colored (physical_memory_zone_t* physmemzone, unsigned int color);

#define mm_page_allocate_colored(physmemzone, color) physpage_allocate_colored((physmemzone), (color))
#define mm_page_zallocate_colored(physmemzone, color) physpage_zallocate_colored((physmemzone), (color))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_aligned_for_cpu / __physpage_zallocate_aligned_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate physical memory pages aligned at a n * PAGE_SIZE boundary and optionally clear their
 *                 content to zero (in the case of `physpage_zallocate_aligned' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @alignment   - The alignment requirement which is interpreted as @align * PAGE_SIZE.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

extern mm_physpage_t* __physpage_allocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment, cpuidx_t cpuidx);
static inline mm_physpage_t* __physpage_zallocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment, cpuidx_t cpuidx);

#define __mm_page_allocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	__physpage_allocate_aligned_for_cpu((physmemzone), (nr_pages), (alignment), (cpuidx))
#define __mm_page_zallocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	__physpage_zallocate_aligned_for_cpu((physmemzone), (nr_pages), (alignment), (cpuidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_aligned_for_cpu / physpage_zallocate_aligned_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__physpage_allocate_aligned' and `__physpage_zallocate_aligned' but returns the virtual
 *                 address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment, cpuidx_t cpuidx);
static inline void* physpage_zallocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment, cpuidx_t cpuidx);

#define mm_page_allocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	physpage_allocate_aligned_for_cpu((physmemzone), (nr_pages), (alignment), (cpuidx))
#define mm_page_zallocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	physpage_zallocate_aligned_for_cpu((physmemzone), (nr_pages), (alignment), (cpuidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_colored_for_cpu / __physpage_zallocate_colored_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a single physical memory page aligned at a specific cache color boundary, optionally
 *                 clearing its content to zero (in the case of `physpage_zallocate_colored' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @color       - The cache color requirement of the request page.
 * Return        : A pointer to the newly allocate memory page or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_physpage_t* __physpage_allocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpuidx);
static inline mm_physpage_t* __physpage_zallocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpuidx);

#define __mm_page_allocate_colored_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	__physpage_allocate_colored_for_cpu((physmemzone), (color), (cpuidx))
#define __mm_page_zallocate_colored_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	__physpage_zallocate_colored_for_cpu((physmemzone), (color), (cpidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_colored_for_cpu / physpage_zallocate_colored_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__physpage_allocate_colored' and `__physpage_zallocate_colored' but returns the virtual
 *                 address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpuidx);
static inline void* physpage_zallocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpidx);

#define mm_page_allocate_colored_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	physpage_allocate_colored_for_cpu((physmemzone), (color), (cpuidx))
#define mm_page_zallocate_colored_for_cpu(physmemzone, nr_pages, alignment, cpuidx)	\
	physpage_zallocate_colored_for_cpu((physmemzone), (color), (cpidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_pageset / __physpage_zallocate_pageset
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a set of physical memory pages and optionally clear their content to zero (in the case
 *                 of `physpage_zallocate_pageset'). Set of physical pages is a linked list of pages and thus are NOT
 *                 necessarily contiguous (most probably they are not).
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory pageset or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_physpage_pageset_t* __physpage_allocate_pageset (physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset);
static inline mm_physpage_pageset_t* __physpage_zallocate_pageset (physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset);

#define __mm_page_allocate_pageset(physmemzone, nr_pages, pageset) __physpage_allocate_pageset((physmemzone), (nr_pages), (pageset))
#define __mm_page_zallocate_pageset(physmemzone, nr_pages, pageset) __physpage_zallocate_pageset((physmemzone), (nr_pages), (pageset))

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : physpage_allocate_pageset / physpage_zallocate_pageset
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageset' and `physpage_zallocate_pageset' but return the virtual address
 *                 instead of the page descriptor.
 **********************************************************************************************************************/

static inline void* physpage_allocate_pageset (physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset);
static inline void* physpage_zallocate_pageset (physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset);

#define mm_page_allocate_pageset(physmemzone, nr_pages, pageset) physpage_allocate_pageset((physmemzone), (nr_pages), (pageset))
#define mm_page_zallocate_pageset(physmemzone, nr_pages, pageset) physpage_zallocate_pageset((physmemzone), (nr_pages), (pageset))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset_aligned / __physpage_zallocate_pageblkset_aligned
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a set of aligned physical memory pages and optionally clear their content to zero (in
 *                 the case of `physpage_zallocate_pageset_aligned'). Set of physical pages is a linked list of
 *                 pages and thus are NOT necessarily contiguous (most probably they are not).
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *               : @alignmenr   - The required alignment.
 * Return        : A pointer to the newly allocate memory pageset or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_physpage_pageset_t* __physpage_allocate_pageblkset_aligned
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_physpage_pageset_t* pageset);

static inline mm_physpage_pageset_t* __physpage_zallocate_pageblkset_aligned
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_physpage_pageset_t* pageset);

#define __mm_page_allocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset) \
	__physpage_allocate_pageblkset_aligned((physmemzone), (nr_pages), (blk_len), (alignment), (pageset))
#define __mm_page_zallocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset) \
	__physpage_zallocate_pageblkset_aligned((physmemzone), (nr_pages), (blk_len), (alignment), (pageset))

/* __________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************************
 * Function Name : physpage_allocate_pageblkset_aligned / physpage_zallocate_pageblkset_aligned
 * --------------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageblkset_aligned' and `physpage_zallocate_pageblkset_aligned' but return the
 *                 virtual address instead of the page descriptor.
 ****************************************************************************************************************************/

static inline void* physpage_allocate_pageblkset_aligned
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_physpage_pageset_t* pageset);

static inline void* physpage_zallocate_pageblkset_aligned
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_physpage_pageset_t* pageset);

#define mm_page_allocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset) \
	physpage_allocate_pageblkset_aligned((physmemzone), (nr_pages), (blk_len), (alignment), (pageset))
#define mm_page_zallocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset) \
	physpage_zallocate_pageblkset_aligned((physmemzone), (nr_pages), (blk_len), (alignment), (pageset))

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset_for_cpu
 * Description   : Same as `__physpage_allocate_pageblkset_aligned' but allocate from the CPU-local page
 *                 freelists instead of the global page freelists.
 * Return        : Pointer to the pageset descriptor of the pageblocks allocated or NULL if out of memory.
 **********************************************************************************************************/

extern mm_physpage_pageset_t * __physpage_allocate_pageblkset_aligned_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_physpage_pageset_t* pageblkset,
	 const cpuidx_t cpuidx);

#define __mm_page_allocate_pageblkset_aligned_for_cpu(physmemzone, nr_pages, blk_len, alignment, pageblkset, cpuidx) \
	__physpage_allocate_pageblkset((physmemzone), (nr_pages), (blk_len), (alignment), (pageblkset), (cpuidx))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset / __physpage_zallocate_pageblkset
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a set of physical memory pageblocks and optionally clear their content to zero (in the
 *                 case of `physpage_zallocate_pageblkset`). Set of physical pageblocks is a linked list of pageblocks
 *                 (contiguous array of physical pages), and although each pageblock in the set is contiguous the
 *                 set itself may not be (and usually isn't).
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

extern mm_physpage_pageset_t* __physpage_allocate_pageblkset
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset);

static inline mm_physpage_pageset_t* __physpage_zallocate_pageblkset
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset);

#define __mm_page_allocate_pageblkset(physmemzone, nr_pages, blk_len, pageset) \
	__physpage_allocate_pageblkset((physmemzone), (nr_pages), (blk_len), (pageset))
#define __mm_page_zallocate_pageblkset(physmemzone, nr_pages, blk_len, pageset) \
	__physpage_zallocate_pageblkset((physmemzone), (nr_pages), (blk_len), (pageset))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : physpage_allocate_pageblkset / physpage_zallocate_pageblkset
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageblkset' and `physpage_zallocate_pageblkset' but returns the virtual
 *                 address instead of the page descriptor.
 **********************************************************************************************************************/

static inline void* physpage_allocate_pageblkset
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset);

static inline void* physpage_zallocate_pageblkset
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset);

#define mm_page_allocate_pageblkset(physmemzone, nr_pages, blk_len, pageset) \
	physpage_allocate_pageblkset((physmemzone), (nr_pages), (blk_len), (pageset))
#define mm_page_zallocate_pageblkset(physmemzone, nr_pages, blk_len, pageset) \
	physpage_zallocate_pageblkset((physmemzone), (nr_pages), (blk_len), (pageset))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_pageset_for_cpu / __physpage_zallocate_pageset_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageset' and `physpage_zallocate_pageset' but allocate from the
 *                 CPU-local page freelists instead of the global freelists.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @cpu_idx     - The CPU (identified by its CPU index) to allocate the pages to.
 * Return        : A pointer to the newly allocate memory pageset or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_physpage_pageset_t* __physpage_allocate_pageset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset, cpuidx_t cpuidx);

static inline mm_physpage_pageset_t* __physpage_zallocate_pageset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset, cpuidx_t cpuidx);

#define __mm_page_allocate_pageset_for_cpu(physmemzone, nr_pages, pageset, cpuidx) \
	__physpage_allocate_pageblkset((physmemzone), (nr_pages), (pageset), (cpuidx))
#define __mm_page_zallocate_pageset_for_cpu(physmemzone, pageset, cpuidx) \
	__physpage_zallocate_pageblkset((physmemzone), (nr_pages), (pageset), (cpuidx))

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : physpage_allocate_pageset_for_cpu / physpage_zallocate_pageset_for_cpu
 * -----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageset' and `physpage_zallocate_pageset' byt allocate from the
 *                 CPU-local page freelists instead of the global freelists.
 * -----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @cpu_idx     - The CPU (identified by its CPU index) to allocate the pages to.
 * Return        : A pointer to the newly allocate memory pageset or NULL if the request could not be satisfied.
 *******************************************************************************************************************/

static inline void* physpage_allocate_pageset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset, cpuidx_t cpuidx);

static inline void* physpage_zallocate_pageset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset, cpuidx_t cpuidx);

#define mm_page_allocate_pageset_for_cpu(physmemzone, nr_pages, pageset, cpuidx) \
	physpage_allocate_pageblkset((physmemzone), (nr_pages), (pageset), (cpuidx))
#define mm_page_zallocate_pageset_for_cpu(physmemzone, pageset, cpuidx) \
	physpage_zallocate_pageblkset((physmemzone), (nr_pages), (pageset), (cpuidx))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __physpage_allocate_pageblkset_for_cpu / __physpage_zallocate_pageblkset_for_cpu
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageblkset' and `physpage_zallocate_pageblkset' but allocate from the
 *                 CPU-local page freelists instead of the global freelists.
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @cpu_idx     - The CPU (identified by its CPU index) to allocate the pages to.
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

extern mm_physpage_pageset_t* __physpage_allocate_pageblkset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset,
	 cpuidx_t cpuidx);

static inline mm_physpage_pageset_t* __physpage_zallocate_pageblkset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset,
	 cpuidx_t cpuidx);

#define __mm_page_allocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, pgblkset, cpuidx) \
	__physpage_allocate_pageblkset_for_cpu((physmemzone), (nr_pages), (blk_len), (pgblkset), (cpuidx))
#define __mm_page_zallocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, pgblkset, cpuidx) \
	__physpage_zallocate_pageblkset_for_cpu((physmemzone), (nr_pages), (blk_len), (pgblkset), (cpuidx))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : physpage_allocate_pageblkset_for_cpu / physpage_zallocate_pageblkset_for_cpu
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `page_allocate_pageblkset' and `page_zallocate_pageblkset' but allocate from the CPU-lcoal
 *                 page freelists instead of the global freelists.
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @cpu_idx     - The CPU (identified by its CPU index) to allocate the pages to.
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

static inline void* physpage_allocate_pageblkset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset,
	 cpuidx_t cpuidx);

static inline void* physpage_zallocate_pageblkset_for_cpu
	(physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len, mm_physpage_pageset_t* pgblkset,
	 cpuidx_t cpuidx);

#define mm_page_allocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, pgblkset, cpuidx) \
	physpage_allocate_pageblkset_for_cpu((physmemzone), (nr_pages), (blk_len), (pgblkset), (cpuidx))
#define mm_page_zallocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, pgblkset, cpuidx) \
	physpage_zallocate_pageblkset_for_cpu((physmemzone), (nr_pages), (blk_len), (pgblkset), (cpuidx))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __physpage_allocate_pageblk / __physpage_zallocate_pageblk
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a physical memory pageblock and optionally clear their content to zero (in the case of the
 *                 `physpage_zallocate_pageblk` function).
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

static inline mm_physpageblk_t* __physpage_allocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages);
static inline mm_physpageblk_t* __physpage_zallocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages);

#define __mm_page_allocate_pageblk(physmemzone, nr_pages) __physpage_allocate_pageblk((physmemzone), (nr_pages))
#define __mm_page_zallocate_pageblk(physmemzone, nr_pages) __physpage_zallocate_pageblk((physmemzone), (nr_pages))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : physpage_allocate_pageblk / physpage_zallocate_pageblk
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageblk' and `physpage_zallocate_pageblk' but returns the virtual
 *                 address instead of the page descriptor.
 **********************************************************************************************************************/

static inline void* physpage_allocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages);
static inline void* physpage_zallocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages);

#define mm_page_allocate_pageblk(physmemzone, nr_pages) physpage_allocate_pageblk((physmemzone), (nr_pages))
#define mm_page_zallocate_pageblk(physmemzone, nr_pages) physpage_zallocate_pageblk((physmemzone), (nr_pages))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __physpage_allocate_pageblk_for_cpu / __physpage_zallocate_pageblk_for_cpu
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageblkset' and `physpage_zallocate_pageblkset' but allocate from the
 *                 CPU-local page freelists instead of the global freelists.
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @cpu_idx     - The CPU (identified by its CPU index) to allocate the pages to.
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

static inline mm_physpageblk_t* __physpage_allocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);
static inline mm_physpageblk_t* __physpage_zallocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);

#define __mm_page_allocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx) __physpage_allocate_pageblk((physmemzone), (nr_pages), (cpuidx))
#define __mm_page_zallocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx) __physpage_zallocate_pageblk((physmemzone), (nr_pages), (cpuidx))

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : physpage_allocate_pageblk_for_cpu / physpage_zallocate_pageblk_for_cpu
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `physpage_allocate_pageblk_for_cpu' and `physpage_zallocate_pageblk_for_cpu' but return the
 *                 virtual pageblock address instead of the pageblock descriptor.
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 *                 @nr_pages    - The required number of physical memory pages to allocate.
 *                 @cpu_idx     - The CPU (identified by its CPU index) to allocate the pages to.
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

static inline void* physpage_allocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);
static inline void* physpage_zallocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx);

#define mm_page_allocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx) physpage_allocate_pageblk((physmemzone), (nr_pages), (cpuidx))
#define mm_page_zallocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx) physpage_zallocate_pageblk((physmemzone), (nr_pages), (cpuidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __physpage_allocate_single / __physpage_zallocate_single
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a single physical memory page and optionally clear its content to zero (in the case
 *                 of `physpage_zallocate_single' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

static inline mm_physpage_t* __physpage_allocate_single (physical_memory_zone_t* physmemzone);
static inline mm_physpage_t* __physpage_zallocate_single (physical_memory_zone_t* physmemzone);

#define __mm_page_allocate_single(physmemzone) __physpage_allocate_single((physmemzone))
#define __mm_page_zallocate_single(physmemzone) __physpage_zallocate_single((physmemzone))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_single / physpage_zallocate_single
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __physpage_allocate_single and __physpage_zallocate_single but return the virtual address
 *                 instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_single (physical_memory_zone_t* physmemzone);
static inline void* physpage_zallocate_single (physical_memory_zone_t* physmemzone);

#define mm_page_allocate_single(physmemzone) physpage_allocate_single((physmemzone))
#define mm_page_zallocate_single(physmemzone) physpage_zallocate_single((physmemzone))

/******************************************************************************************************************
 * Function Name : __physpage_allocate_single_for_cpu / __physpage_zallocate_single_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a single physical memory page from per-CPU freelist and optionally clear its content
 *                 to zero (in the case of `physpage_zallocate_single_for_cpu' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @physmemzone - The physical memory zone to allocate the pages from.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

static inline mm_physpage_t* __physpage_allocate_single_for_cpu (physical_memory_zone_t* physmemzone, cpuidx_t cpuidx);
static inline mm_physpage_t* __physpage_zallocate_single_for_cpu (physical_memory_zone_t* physmemzone, cpuidx_t cpuidx);

#define __mm_page_allocate_single_for_cpu(physmemzone, cpuidx) __physpage_allocate_single_for_cpu((physmemzone), (cpuidx))
#define __mm_page_zallocate_single_for_cpu(physmemzone, cpuidx) __physpage_zallocate_single_for_cpu((physmemzone), (cpuidx))

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : physpage_allocate_single_for_cpu / physpage_zallocate_single_for_cpu
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__physpage_allocate_single_for_cpu' and `__physpage_zallocate_single_for_cpu' but
 *                 return the virtual address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* physpage_allocate_single_for_cpu (physical_memory_zone_t* physmemzone, cpuidx_t cpuidx);
static inline void* physpage_zallocate_single_for_cpu (physical_memory_zone_t* physmemzone, cpuidx_t cpuidx);

#define mm_page_allocate_single_for_cpu(physmemzone, cpuidx) physpage_allocate_single_for_cpu((physmemzone), (cpuidx))
#define mm_page_zallocate_single_for_cpu(physmemzone, cpuidx) physpage_zallocate_single_for_cpu((physmemzone), (cpuidx))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __physpage_free / physpage_free
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the physical pages pointed to by @page back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @page - The memory to be released back to the system.
 * Return        : @nr_pages - The number of pages to release.
 *******************************************************************************************************/

extern void __physpage_free (mm_physpage_t* page);
static inline void __physpage_free_pageblock (mm_physpageblk_t* pageblk);
static inline void physpage_free (physical_memory_zone_t* physmemzone, void* page);

#define __mm_page_free(page) 					__physpage_free(page)
#define __mm_page_free_pageblock(pageblk)	__physpage_free_pageblock(pageblk)

extern void __physpage_free_isolated (mm_physpage_t* page);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __physpage_free_pageset
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory taken by the pageset @pageset back to the system making.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @pageset - The set of pages to be released back to the system.
 *******************************************************************************************************/

extern void __physpage_free_pageset (mm_physpage_pageset_t* pageset);

#define __mm_page_free_pageset(pageset)	__physpage_free_pageset(pageset)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_phys_page_reallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 kmemalloc or kmemzalloc.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p    - The memory of which size is to be changed.
 * Parameters    : @size - The new memory size required (can be smaller or larger than the original)
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 *******************************************************************************************************/

extern mm_physpage_t* __physpage_reallocate
	(physical_memory_zone_t* physmemzone, mm_physpage_t* page, unsigned long new_nr_papes);

#define __mm_page_reallocate(physmemzone, page, new_nr_pages)	__physpage_reallocate((physmemzone), (page), (new_nr_pages))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __physpage_allocate / __physpage_zallocate
 * Description   : Allocate @nr_pages physical pages from the physical memory zone @physmemzone.
 * Return        : Pointer to the page descriptor of the first page allocated or NULL if out of memory.
 *******************************************************************************************************/

static inline mm_physpage_t *
__physpage_allocate (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu", physmemzone, nr_pages);

	function_precondition ( physmemzone != NULL );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	debug_printf_trace("Allocating %lu page(s) from physmemzone ‘%s’ (%p)... ", nr_pages, mm_physmemzone_name(physmemzone), physmemzone);

	mm_physpage_t *const physpage =
		__physpage_allocate_aligned(physmemzone, nr_pages, 0);

#ifdef FUNCTION_TRACE
	if ( physpage != NULL )
		debug_printf_trace("SUCCESS: Allocated %lu page(s) from physmemzone ‘%s’ (%p).",
								 nr_pages, mm_physmemzone_name(physmemzone), physmemzone);
	else
		debug_printf_trace("FAILURE: Could not allocate %lu page(s) from physmemzone ‘%s’ (%p) - Out of free pages.",
								 nr_pages, mm_physmemzone_name(physmemzone), physmemzone);
#endif /* FUNCTION_TRACE */

	return physpage;
}

static inline mm_physpage_t*
__physpage_zallocate (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages)
{
	mm_physpage_t *const page = __physpage_allocate(physmemzone, nr_pages);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
physpage_allocate (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages)
{
	mm_physpage_t *const page = __physpage_allocate(physmemzone, nr_pages);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages)
{
	mm_physpage_t *const page = __physpage_zallocate(physmemzone, nr_pages);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_zallocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages)
{
	mm_physpage_t *const page = __physpage_allocate_at(physmemzone, ppn, nr_pages);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
physpage_allocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages)
{
	mm_physpage_t *const page = __physpage_allocate_at(physmemzone, ppn, nr_pages);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;

}

static inline void*
physpage_zallocate_at (physical_memory_zone_t* physmemzone, mm_ppn_t ppn, unsigned long nr_pages)
{
	mm_physpage_t *const page = __physpage_zallocate_at(physmemzone, ppn, nr_pages);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_allocate_oforder (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	const unsigned long nr_pages = (1UL << order);
	return __physpage_allocate(physmemzone, nr_pages);
}

static inline mm_physpage_t*
__physpage_zallocate_oforder (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	mm_physpage_t *const page = __physpage_allocate_oforder(physmemzone, order);

	if ( likely ( page != NULL ) ) {
		const unsigned long nr_pages = (1UL << order);
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);
	}

	return page;
}

static inline void*
physpage_allocate_oforder (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	mm_physpage_t *const page = __physpage_allocate_oforder(physmemzone, order);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_oforder (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	mm_physpage_t *const page = __physpage_zallocate_oforder(physmemzone, order);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_allocate_oforder_quick (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	const unsigned long nr_pages = (1UL << order);
	return __physpage_allocate_aligned_quick(physmemzone, nr_pages, 0);
}

static inline mm_physpage_t*
__physpage_zallocate_oforder_quick (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	mm_physpage_t *const page = __physpage_allocate_oforder_quick(physmemzone, order);

	if ( likely ( page != NULL ) ) {
		const unsigned long nr_pages = (1UL << order);
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);
	}

	return page;
}

static inline void*
physpage_allocate_oforder_quick (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	mm_physpage_t *const page = __physpage_allocate_oforder_quick(physmemzone, order);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_oforder_quick (physical_memory_zone_t *const physmemzone, const unsigned int order)
{
	mm_physpage_t *const page = __physpage_zallocate_oforder_quick(physmemzone, order);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_zallocate_aligned (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const int alignment)
{
	mm_physpage_t *const page = __physpage_allocate_aligned(physmemzone, nr_pages, alignment);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
physpage_allocate_aligned (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const int alignment)
{
	mm_physpage_t *const page = __physpage_allocate_aligned(physmemzone, nr_pages, alignment);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_aligned (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const int alignment)
{
	mm_physpage_t *const page = __physpage_zallocate_aligned(physmemzone, nr_pages, alignment);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_zallocate_colored (physical_memory_zone_t *const physmemzone, const unsigned int color)
{
	mm_physpage_t *const page = __physpage_allocate_colored(physmemzone, color);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE);

	return page;
}

static inline void*
physpage_allocate_colored (physical_memory_zone_t *const physmemzone, const unsigned int color)
{
	mm_physpage_t *const page = __physpage_allocate_colored(physmemzone, color);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_colored (physical_memory_zone_t *const physmemzone, const unsigned int color)
{
	mm_physpage_t *const page = __physpage_zallocate_colored(physmemzone, color);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __physpage_allocate_for_cpu / __physpage_zallocate_for_cpu
 * Description   : Allocate physical memory pages from the CPU-local freelist.
 ***************************************************************************************************************/

static inline mm_physpage_t*
__physpage_allocate_for_cpu (physical_memory_zone_t* physmemzone, const unsigned long nr_pages, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,cpuidx=%u",
		physmemzone, nr_pages, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	return __physpage_allocate_aligned_for_cpu(physmemzone, nr_pages, 0, cpuidx);
}

static inline mm_physpage_t*
__physpage_zallocate_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_allocate_for_cpu(physmemzone, nr_pages, cpuidx);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
physpage_allocate_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_allocate_for_cpu(physmemzone, nr_pages, cpuidx);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_zallocate_for_cpu(physmemzone, nr_pages, cpuidx);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_zallocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment,
												  cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_allocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
physpage_allocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_allocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_aligned_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, int alignment, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_zallocate_aligned_for_cpu(physmemzone, nr_pages, alignment, cpuidx);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline mm_physpage_t*
__physpage_zallocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_allocate_colored_for_cpu(physmemzone, color, cpuidx);

	if ( likely ( page != NULL ) )
		memset(mm_physpage_virtual_address(page), 0, PAGE_SIZE);

	return page;
}

static inline void*
physpage_allocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_allocate_colored_for_cpu(physmemzone, color, cpuidx);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void*
physpage_zallocate_colored_for_cpu (physical_memory_zone_t* physmemzone, unsigned int color, cpuidx_t cpuidx)
{
	mm_physpage_t *const page = __physpage_zallocate_colored_for_cpu(physmemzone, color, cpuidx);
	return ( likely ( page != NULL ) ) ? mm_phys_to_virt_addr(mm_physpage_physical_address(page)) : NULL;
}

static inline void
physpage_free (physical_memory_zone_t *const physmemzone, void* page)
{
	__physpage_free(__mm_physpage_descriptor_of_physical_address(physmemzone, page));
}

static inline mm_physpage_pageset_t*
__physpage_allocate_pageset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
									  mm_physpage_pageset_t *const pageset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,pageset=%p",
		physmemzone, nr_pages, pageset);

	function_precondition ( physmemzone != NULL );
	function_precondition ( pageset != NULL );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	mm_physpage_pageset_t *const _pageset =
		__physpage_allocate_pageblkset (physmemzone, nr_pages, 1, pageset);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	if ( likely ( _pageset != NULL ) )
		atomic_counter_increment(&physmemzone->statistics.global.nr_successful_requests);
	else
		atomic_counter_increment(&physmemzone->statistics.global.nr_failed_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	return _pageset;
}

static inline mm_physpage_pageset_t*
__physpage_zallocate_pageset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
										mm_physpage_pageset_t* pageset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,pageset=%p",
		physmemzone, nr_pages, pageset);

	pageset = __physpage_allocate_pageset(physmemzone, nr_pages, pageset);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_physpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_physpage_physical_address(page)), 0, PAGE_SIZE);

	return mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset));
}

static inline void*
physpage_allocate_pageset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, mm_physpage_pageset_t *const pageset)
{
	return ( likely ( __physpage_allocate_pageset(physmemzone, nr_pages, pageset) != NULL ) )
					? mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset)) : NULL;
}

static inline void*
physpage_zallocate_pageset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, mm_physpage_pageset_t *const _pageset)
{
	mm_physpage_pageset_t *const pageset = __physpage_zallocate_pageset(physmemzone, nr_pages, _pageset);
	return ( likely ( pageset != NULL ) ) ? mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset)) : NULL;
}

static inline mm_physpage_pageset_t*
__physpage_allocate_pageset_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, mm_physpage_pageset_t* pageset,
												 const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,pageset=%p,cpuidx=%lu",
		physmemzone, nr_pages, pageset, cpuidx);

	function_precondition ( physmemzone != NULL );
	function_precondition ( pageset != NULL );
	function_precondition ( cpuidx < __static_percpu_variable_capacity(physmemzone->pgfl_cpulocal_pageblocks) );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	mm_physpage_pageset_t *const _pageset =
		__physpage_allocate_pageblkset_for_cpu (physmemzone, nr_pages, 1, pageset, cpuidx);

#if defined(CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS)
	if ( likely ( _pageset != NULL ) )
		atomic_counter_increment(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_successful_requests);
	else
		atomic_counter_increment(&__static_percpu_variable(physmemzone->statistics.cpulocal, cpuidx).nr_failed_requests);
#endif /* CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS */

	return _pageset;
}

static inline mm_physpage_pageset_t*
__physpage_zallocate_pageset_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
												  mm_physpage_pageset_t* pageset, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,pageset=%p,cpuidx=%lu",
		physmemzone, nr_pages, pageset, cpuidx);

	pageset = __physpage_allocate_pageset_for_cpu(physmemzone, nr_pages, pageset, cpuidx);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_physpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_physpage_physical_address(page)), 0, PAGE_SIZE);

	return mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset));
}

static inline void*
physpage_allocate_pageset_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
										 mm_physpage_pageset_t *const pageset, cpuidx_t cpuidx)
{
	return ( likely ( __physpage_allocate_pageset_for_cpu(physmemzone, nr_pages, pageset, cpuidx) != NULL ) )
				? mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset)) : NULL;
}

static inline void*
physpage_zallocate_pageset_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
										  mm_physpage_pageset_t *const _pageset, const cpuidx_t cpuidx)
{
	mm_physpage_pageset_t *const pageset = __physpage_zallocate_pageset_for_cpu(physmemzone, nr_pages, _pageset, cpuidx);
	return ( unlikely ( pageset != NULL ) ) ? mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset)) : NULL;
}

static inline mm_physpage_pageset_t *
__physpage_zallocate_pageblkset_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len,
													  int alignment, mm_physpage_pageset_t* pageset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageset=%p",
		physmemzone, nr_pages, blk_len, alignment, pageset);

	pageset = __physpage_allocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_physpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_physpage_physical_address(page)), 0, PAGE_SIZE);

	return pageset;
}

static inline void *
physpage_allocate_pageblkset_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len,
												  int alignment, mm_physpage_pageset_t* pageset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageset=%p", physmemzone, nr_pages, blk_len, alignment, pageset);
	pageset = __physpage_allocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset);
	return mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset));
}

static inline void *
physpage_zallocate_pageblkset_aligned (physical_memory_zone_t* physmemzone, unsigned long nr_pages, unsigned int blk_len,
													int alignment, mm_physpage_pageset_t* pageset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageset=%p",
		physmemzone, nr_pages, blk_len, alignment, pageset);

	pageset = __physpage_allocate_pageblkset_aligned(physmemzone, nr_pages, blk_len, alignment, pageset);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_physpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_physpage_physical_address(page)), 0, PAGE_SIZE);

	return mm_phys_to_virt_addr(mm_physpageset_physical_address(pageset));
}

static inline mm_physpage_pageset_t*
__physpage_zallocate_pageblkset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const unsigned int blk_len,
											mm_physpage_pageset_t *const pgblkset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,pgblkset=%p",
		physmemzone, nr_pages, blk_len,pgblkset);

	mm_physpage_pageset_t *const pageblkset =
		__physpage_allocate_pageblkset(physmemzone, nr_pages, blk_len, pgblkset);

	mm_physpage_pageset_t* pageblkset_it = pageblkset;
	mm_physpage_t* pageblk_it;

	function_postcondition_loop (
		for_each_page_in_pageset(pageblk_it, pageblkset_it),
			mm_physpageblock_length(pageblk_it) == blk_len );

	for_each_page_in_pageset(pageblk_it, pageblkset_it)
		memset(mm_phys_to_virt_addr(mm_physpageblock_physaddr(pageblk_it)), 0, PAGE_SIZE * mm_physpageblock_length(pageblk_it));

	return mm_phys_to_virt_addr(mm_physpageset_physical_address(pageblkset));
}

static inline void*
physpage_allocate_pageblkset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const unsigned int blk_len,
								  mm_physpage_pageset_t *const _pgblkset)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,pageblkset=%p", physmemzone, nr_pages, blk_len, _pgblkset);
	mm_physpage_pageset_t *const pageblkset = __physpage_allocate_pageblkset(physmemzone, nr_pages, blk_len, _pgblkset);
	return ( likely ( pageblkset != NULL ) ) ? mm_phys_to_virt_addr(mm_physpageset_physical_address(pageblkset)) : NULL;
}

static inline void*
physpage_zallocate_pageblkset (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const unsigned int blk_len,
									mm_physpage_pageset_t *const pgblkset)
{
	return ( likely ( __physpage_zallocate_pageblkset(physmemzone, nr_pages, blk_len, pgblkset) != NULL ) )
					? mm_phys_to_virt_addr(mm_physpageset_physical_address(pgblkset)) : NULL;
}

static inline void*
physpage_allocate_pageblkset_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages, const unsigned int blk_len,
											 mm_physpage_pageset_t *const _pgblkset, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,pageblkset=%p,cpuidx=%lu",
		physmemzone, nr_pages, blk_len, _pgblkset, cpuidx);

	mm_physpage_pageset_t *const pageblkset =
		__physpage_allocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, _pgblkset, cpuidx);

	return ( likely ( pageblkset != NULL ) ) ? mm_phys_to_virt_addr(mm_physpageset_physical_address(pageblkset)) : NULL;
}

static inline mm_physpage_pageset_t*
__physpage_zallocate_pageblkset_for_cpu (physical_memory_zone_t *const physmemzone, const unsigned long nr_pages,
													  const unsigned int blk_len, mm_physpage_pageset_t *const pgblkset, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("physmemzone=%p,nr_pages=%lu,blk_len=%u,pgblkset=%p,cpuidx=%lu",
		physmemzone, nr_pages, blk_len,pgblkset, cpuidx);

	mm_physpage_pageset_t *const pageblkset =
		__physpage_allocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, pgblkset, cpuidx);

	mm_physpage_pageset_t* pageblkset_it = pageblkset;
	mm_physpage_t* pageblk_it;

	function_postcondition_loop (
		for_each_page_in_pageset(pageblk_it, pageblkset_it),
			mm_physpageblock_length(pageblk_it) == blk_len );

	for_each_page_in_pageset(pageblk_it, pageblkset_it)
		memset(mm_phys_to_virt_addr(mm_physpageblock_physaddr(pageblk_it)), 0, PAGE_SIZE * mm_physpageblock_length(pageblk_it));

	return mm_phys_to_virt_addr(mm_physpageset_physical_address(pageblkset));
}

static inline void*
physpage_zallocate_pageblkset_for_cpu (physical_memory_zone_t *const physmemzone, unsigned long nr_pages, unsigned int blk_len,
											  mm_physpage_pageset_t *const pgblkset, cpuidx_t cpuidx)
{
	return ( likely ( __physpage_zallocate_pageblkset_for_cpu(physmemzone, nr_pages, blk_len, pgblkset, cpuidx) != NULL ) )
					? mm_phys_to_virt_addr(mm_physpageset_physical_address(pgblkset)) : NULL;
}

static inline mm_physpageblk_t*
__physpage_allocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages)
{
	mm_physpage_pageset_t pageset;
	return ( likely ( __physpage_allocate_pageblkset(physmemzone, 1, nr_pages, &pageset) != NULL ) )
				? mm_physpageset_head_page(&pageset) : NULL;
}

static inline mm_physpageblk_t*
__physpage_zallocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages)
{
	mm_physpageblk_t *const pageblk = __physpage_allocate_pageblk(physmemzone, nr_pages);

	if ( unlikely ( pageblk == NULL ) )
		return NULL;

	memset(mm_physpageblock_virtaddr(pageblk), 0, mm_physpageblock_length(pageblk) * PAGE_SIZE);

	return pageblk;
}

static inline void*
physpage_allocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages)
{
	mm_physpageblk_t *const pageblk = __physpage_allocate_pageblk(physmemzone, nr_pages);
	return likely ( pageblk != NULL ) ? mm_physpageblock_virtaddr(pageblk) : NULL;
}

static inline void*
physpage_zallocate_pageblk (physical_memory_zone_t* physmemzone, unsigned long nr_pages)
{
	mm_physpageblk_t *const pageblk = __physpage_zallocate_pageblk(physmemzone, nr_pages);
	return likely ( pageblk != NULL ) ? mm_physpageblock_virtaddr(pageblk) : NULL;
}

static inline mm_physpageblk_t*
__physpage_allocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpage_pageset_t pageset;
	return ( likely ( __physpage_allocate_pageblkset_for_cpu(physmemzone, 1, nr_pages, &pageset, cpuidx) != NULL ) )
					? mm_physpageset_head_page(&pageset) : NULL;
}

static inline mm_physpageblk_t*
__physpage_zallocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpageblk_t *const pageblk = __physpage_allocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx);

	if ( unlikely ( pageblk == NULL ) )
		return NULL;

	memset(mm_physpageblock_virtaddr(pageblk), 0, mm_physpageblock_length(pageblk) * PAGE_SIZE);

	return pageblk;
}

static inline void*
physpage_allocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpageblk_t *const pageblk = __physpage_allocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx);
	return likely ( pageblk != NULL ) ? mm_physpageblock_virtaddr(pageblk) : NULL;
}

static inline void*
physpage_zallocate_pageblk_for_cpu (physical_memory_zone_t* physmemzone, unsigned long nr_pages, cpuidx_t cpuidx)
{
	mm_physpageblk_t *const pageblk = __physpage_zallocate_pageblk_for_cpu(physmemzone, nr_pages, cpuidx);
	return likely ( pageblk != NULL ) ? mm_physpageblock_virtaddr(pageblk) : NULL;
}

static inline mm_physpage_t*
__physpage_allocate_single (physical_memory_zone_t *const physmemzone)
{
	return __physpage_allocate(physmemzone, 1);
}

static inline mm_physpage_t*
__physpage_zallocate_single (physical_memory_zone_t *const physmemzone)
{
	return __physpage_zallocate(physmemzone, 1);
}

static inline void*
physpage_allocate_single (physical_memory_zone_t *const physmemzone)
{
	return physpage_allocate(physmemzone, 1);
}

static inline void*
physpage_zallocate_single (physical_memory_zone_t *const physmemzone)
{
	return physpage_zallocate(physmemzone, 1);
}

static inline mm_physpage_t*
__physpage_allocate_single_for_cpu (physical_memory_zone_t *const physmemzone, cpuidx_t cpuidx)
{
	return __physpage_allocate_for_cpu(physmemzone, 1, cpuidx);
}

static inline mm_physpage_t*
__physpage_zallocate_single_for_cpu (physical_memory_zone_t *const physmemzone, cpuidx_t cpuidx)
{
	return __physpage_zallocate_for_cpu(physmemzone, 1, cpuidx);
}

static inline void*
physpage_allocate_single_for_cpu (physical_memory_zone_t *const physmemzone, cpuidx_t cpuidx)
{
	return physpage_allocate_for_cpu(physmemzone, 1, cpuidx);
}

static inline void*
physpage_zallocate_single_for_cpu (physical_memory_zone_t *const physmemzone, cpuidx_t cpuidx)
{
	return physpage_zallocate_for_cpu(physmemzone, 1, cpuidx);
}

static inline void
__physpage_free_pageblock (mm_physpageblk_t *const pageblk)
{
	__physpage_free(pageblk);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_PAGE_ALLOCATOR_H__ */
