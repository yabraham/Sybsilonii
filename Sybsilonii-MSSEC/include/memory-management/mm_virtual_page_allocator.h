
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_virtual_page_allocator.h                                   **
 **  Description: This is the header file for the virtual page allocator that provides the virtu- **
 **                -al page allocation and temporary mapping services.                            **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_PAGE_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_PAGE_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_virtual_page_descriptor.h>
#include <memory-management/address_space.h>
#include <memory-management/translation.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <system/physmemzones.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ---------------------------------------------------------------------------------------------------- */

#ifdef CONFIG_SYSTEM_VIRTUAL_ADDRSPACE_LOW
#	define __virtpage_alloc_ADDRSPACE_LOW	CONFIG_SYSTEM_VIRTUAL_ADDRSPACE_LOW
#else
#	define __virtpage_alloc_ADDRSPACE_LOW	0x1000
#endif /* CONFIG_SYSTEM_VIRTUAL_ADDRSPACE_LOW */

#ifdef CONFIG_SYSTEM_VIRTUAL_ADDRSPACE_HIGH
#	define __virtpage_alloc_ADDRSPACE_HIGH	CONFIG_SYSTEM_VIRTUAL_ADDRSPACE_HIGH
#else
#	define __virtpage_alloc_ADDRSPACE_HIGH	(~0ull)
#endif /* CONFIG_SYSTEM_VIRTUAL_ADDRSPACE_HIGH */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : virtual_page_allocator_initialize
 * Description   : Initialize a virtual memory page allocator.
 *******************************************************************************************************/

extern status_t __mm_virtual_page_allocator_initialize (address_space_t* addrspace, virt_addr_t min_vaddr, virt_addr_t max_vaddr);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_aligned / __virtpage_zallocate_aligned
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual memory pages aligned at a n * PAGE_SIZE boundary and optionally clear their
 *                 content to zero (in the case of `virtpage_zallocate_aligned' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages  - The required number of virtual memory pages to allocate.
 *                              *** (Will be rounded to nearest power of 2.) ***
 *                 @alignment - The alignment requirement which is interpreted as @align * PAGE_SIZE.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

extern mm_virtpage_t* __virtpage_allocate_aligned (address_space_t* addrspace, unsigned long nr_pages, unsigned long alignment);
static inline mm_virtpage_t* __virtpage_zallocate_aligned (address_space_t* addrspace, unsigned long nr_pages, unsigned long alignment);

#if 0
#define __virtpage_allocate_aligned_defs(addrspace, nr_pages, alignment, perms) __virtpage_allocate_aligned((addrspace), (nr_pages), (alignment), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_aligned_defs(addrspace, nr_pages, alignment, perms) __virtpage_zallocate_aligned((addrspace), (nr_pages), (alignment), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : virtpage_allocate_aligned / virtpage_zallocate_aligned
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__virtpage_allocate_aligned' and `__virtpage_zallocate_aligned' but returns the virtual
 *                 address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* virtpage_allocate_aligned (address_space_t* addrspace, unsigned long nr_pages, int alignment, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_aligned (address_space_t* addrspace, unsigned long nr_pages, int alignment, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_aligned_defs(addrspace, nr_pages, alignment, perms) virtpage_allocate_aligned((addrspace), (nr_pages), (alignment), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_aligned_defs(addrspace, nr_pages, alignment, perms) virtpage_zallocate_aligned((addrspace), (nr_pages), (alignment), (perms), __mm_page_default_attributes)

#endif

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_at / __virtpage_zallocate_at
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual memory pages at specific virtual page number (VPN) and optionally clear their
 *                 content to zero (in the case of the `__virtpage_zallocate_at' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages  - The required number of virtual memory pages to allocate.
 *                              *** (Will be rounded to nearest power of 2.) ***
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_virtpage_t*
	__virtpage_allocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
									physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

static inline mm_virtpage_t*
	__virtpage_zallocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
									 physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#if 0

#define __virtpage_allocate_at_defs(addrspace, nr_pages, perms)	\
	__virtpage_allocate_at((addrspace), (vpn), (nr_pages), (ppn) (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_at_defs(addrspace, nr_pages, perms)	\
	__virtpage_zallocate_at((addrspace), (vpn), (nr_pages), (ppn), (perms), __mm_page_default_attributes)

static inline void *
	virtpage_allocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
								 physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes);

static inline void *
	virtpage_zallocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
								  physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes);

#endif

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate / __virtpage_zallocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual memory pages and optionally clear their content to zero (in the case of the
 *                 `__virtpage_zallocate' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages - The required number of virtual memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_virtpage_t* __virtpage_allocate (address_space_t* addrspace, unsigned long nr_pages);
static inline mm_virtpage_t* __virtpage_zallocate (address_space_t* addrspace, unsigned long nr_pages);

#if 0

#define __virtpage_allocate_defs(addrspace, nr_pages, perms) __virtpage_allocate((addrspace), (nr_pages), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_defs(addrspace, nr_pages, perms) __virtpage_zallocate((addrspace), (nr_pages), (perms), __mm_page_default_attributes)

#endif

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : virtpage_allocate / virtpage_zallocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __virtpage_allocate and __virtpage_zallocate but returns the virtual address instead of
 *                 the page descriptor.
 ******************************************************************************************************************/

static inline void* virtpage_allocate (address_space_t* addrspace, unsigned long nr_pages);
static inline void* virtpage_zallocate (address_space_t* addrspace, unsigned long nr_pages);

#if 0

#define virtpage_allocate_defs(addrspace, nr_pages, perms) virtpage_allocate((addrspace), (nr_pages), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_defs(addrspace, nr_pages, perms) virtpage_zallocate((addrspace), (nr_pages), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_oforder / __virtpage_zallocate_oforder
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate virtual memory pages in power of 2 (order) and optionally clear their content to zero
 *                 (in the case of `__virtpage_zallocate' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages - The required number of virtual memory pages to allocate.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_virtpage_t* __virtpage_allocate_oforder (address_space_t* addrspace, unsigned int order, physical_memory_zone_t* physmemzone,
																			 mm_page_permissions_t, mm_page_attributes_t);
static inline mm_virtpage_t* __virtpage_zallocate_oforder (address_space_t* addrspace, unsigned int order, physical_memory_zone_t* physmemzone,
																			  mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_oforder_defs(addrspace, order, perms) __virtpage_allocate_oforder((addrspace), (order), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_oforder_defs(addrspace, order, perms) __virtpage_zallocate_oforder((addrspace), (order), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : virtpage_allocate_oforder / virtpage_zallocate_oforder
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as `__virtpage_allocate_oforder' and `__virtpage_zallocate_oforder' but returns the virtual
 *                 address instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* virtpage_allocate_oforder (address_space_t* addrspace, unsigned int order, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_oforder (address_space_t* addrspace, unsigned int order, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_oforder_defs(addrspace, order, perms) virtpage_allocate_oforder((addrspace), (order), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_oforder_defs(addrspace, order, perms) virtpage_zallocate_oforder((addrspace), (order), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_colored / __virtpage_zallocate_colored
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a single virtual memory page aligned at a specific cache color boundary, optionally
 *                 clearing its content to zero (in the case of `virtpage_zallocate_colored' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @color       - The cache color requirement of the request page.
 * Return        : A pointer to the newly allocate memory page or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_virtpage_t* __virtpage_allocate_colored (address_space_t* addrspace, unsigned int color, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline mm_virtpage_t* __virtpage_zallocate_colored (address_space_t* addrspace, unsigned int color, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_colored_defs(addrspace, color, perms) __virtpage_allocate_colored((addrspace), (color), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_colored_defs(addrspace, color, perms) __virtpage_zallocate_colored((addrspace), (color), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : virtpage_allocate_colored / virtpage_zallocate_colored
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __virtpage_allocate_colored and __virtpage_zallocate_colored but returns the virtual address
 *                 instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* virtpage_allocate_colored (address_space_t* addrspace, unsigned int color, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_colored (address_space_t* addrspace, unsigned int color, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_colored_defs(addrspace, color, perms) virtpage_allocate_colored((addrspace), (color), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_colored_defs(addrspace, color, perms) virtpage_zallocate_colored((addrspace), (color), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_pageset / __virtpage_zallocate_pageset
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a set of virtual memory pages and optionally clear their content to zero (in the case
 *                 of `virtpage_zallocate_pageset'). Set of virtual pages is a linked list of pages and thus are NOT
 *                 necessarily contiguous (most probably they are not).
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages  - The required number of virtual memory pages to allocate.
 *                              *** (Will be rounded to nearest power of 2.) ***
 * Return        : A pointer to the newly allocate memory pageset or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

static inline mm_virtual_pages_set_t* __virtpage_allocate_pageset (address_space_t* addrspace, unsigned long nr_pages, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline mm_virtual_pages_set_t* __virtpage_zallocate_pageset (address_space_t* addrspace, unsigned long nr_pages, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_pageset_defs(addrspace, nr_pages, pageset, perms) __virtpage_allocate_pageset((addrspace), (nr_pages), (pageset), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_pageset_defs(addrspace, nr_pages, pageset, perms) __virtpage_zallocate_pageset((addrspace), (nr_pages), (pageset), (perms), __mm_page_default_attributes)

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : virtpage_allocate_pageset / virtpage_zallocate_pageset
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `virtpage_allocate_pageset' and `virtpage_zallocate_pageset' but return the virtual address
 *                 instead of the page descriptor.
 **********************************************************************************************************************/

static inline void* virtpage_allocate_pageset (address_space_t* addrspace, unsigned long nr_pages, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_pageset (address_space_t* addrspace, unsigned long nr_pages, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_pageset_defs(addrspace, nr_pages, pageset, perms) virtpage_allocate_pageset((addrspace), (nr_pages), (pageset), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_pageset_defs(addrspace, nr_pages, pageset, perms) virtpage_zallocate_pageset((addrspace), (nr_pages), (pageset), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_pageblkset_aligned / __virtpage_zallocate_pageblkset_aligned
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a set of aligned virtual memory pages and optionally clear their content to zero (in
 *                 the case of `virtpage_zallocate_pageset_aligned'). Set of virtual pages is a linked list of
 *                 pages and thus are NOT necessarily contiguous (most probably they are not).
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages  - The required number of virtual memory pages to allocate.
 *                              *** (Will be rounded to nearest power of 2.) ***
 *               : @alignmenr - The required alignment.
 * Return        : A pointer to the newly allocate memory pageset or NULL if the request could not be satisfied.
 ******************************************************************************************************************/

extern mm_virtual_pages_set_t* __virtpage_allocate_pageblkset_aligned
	(address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

static inline mm_virtual_pages_set_t* __virtpage_zallocate_pageblkset_aligned
	(address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_pageblkset_aligned_defs(addrspace, nr_pages, blk_len, alignment, pageset, perms) \
	__virtpage_allocate_pageblkset_aligned((addrspace), (nr_pages), (blk_len), (alignment), (pageset), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_pageblkset_aligned_defs(addrspace, nr_pages, blk_len, alignment, pageset, perms) \
	__virtpage_zallocate_pageblkset_aligned((addrspace), (nr_pages), (blk_len), (alignment), (pageset), (perms), __mm_page_default_attributes)

/* __________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************************
 * Function Name : virtpage_allocate_pageblkset_aligned / virtpage_zallocate_pageblkset_aligned
 * --------------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `virtpage_allocate_pageblkset_aligned' and `virtpage_zallocate_pageblkset_aligned' but return the
 *                 virtual address instead of the page descriptor.
 ****************************************************************************************************************************/

static inline void* virtpage_allocate_pageblkset_aligned
	(address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

static inline void* virtpage_zallocate_pageblkset_aligned
	(address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, int alignment, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_pageblkset_aligned_defs(addrspace, nr_pages, blk_len, alignment, pageset, perms) \
	virtpage_allocate_pageblkset_aligned((addrspace), (nr_pages), (blk_len), (alignment), (pageset), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_pageblkset_aligned_defs(addrspace, nr_pages, blk_len, alignment, pageset, perms) \
	virtpage_zallocate_pageblkset_aligned((addrspace), (nr_pages), (blk_len), (alignment), (pageset), (perms), __mm_page_default_attributes)

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __virtpage_allocate_pageblkset / __virtpage_zallocate_pageblkset
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a set of virtual memory pageblocks and optionally clear their content to zero (in the
 *                 case of `virtpage_zallocate_pageblkset`). Set of virtual pageblocks is a linked list of pageblocks
 *                 (contiguous array of virtual pages), and although each pageblock in the set is contiguous the
 *                 set itself may not be (and usually isn't).
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages  - The required number of virtual memory pages to allocate.
 *                              *** (Will be rounded to nearest power of 2.) ***
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

extern mm_virtual_pages_set_t* __virtpage_allocate_pageblkset
	(address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, mm_virtual_pages_set_t* pgblkset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

static inline mm_virtual_pages_set_t* __virtpage_zallocate_pageblkset
	(address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, mm_virtual_pages_set_t* pgblkset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_pageblkset_defs(addrspace, nr_pages, blk_len, pageset, perms) \
	__virtpage_allocate_pageblkset((addrspace), (nr_pages), (blk_len), (pageset), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_pageblkset_defs(addrspace, nr_pages, blk_len, pageset, perms) \
	__virtpage_zallocate_pageblkset((addrspace), (nr_pages), (blk_len), (pageset), (perms), __mm_page_default_attributes)

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : virtpage_allocate_pageblkset / virtpage_zallocate_pageblkset
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `virtpage_allocate_pageblkset' and `virtpage_zallocate_pageblkset' but returns the virtual
 *                 address instead of the page descriptor.
 **********************************************************************************************************************/

static inline void* virtpage_allocate_pageblkset (address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, mm_virtual_pages_set_t* pgblkset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_pageblkset (address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len, mm_virtual_pages_set_t* pgblkset, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_pageblkset_defs(addrspace, nr_pages, blk_len, pageset, perms) \
	virtpage_allocate_pageblkset((addrspace), (nr_pages), (blk_len), (pageset), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_pageblkset_defs(addrspace, nr_pages, blk_len, pageset, perms) \
	virtpage_zallocate_pageblkset((addrspace), (nr_pages), (blk_len), (pageset), (perms), __mm_page_default_attributes)

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __virtpage_allocate_pageblk / __virtpage_zallocate_pageblk
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a virtual memory pageblock and optionally clear their content to zero (in the case of the
 *                 `virtpage_zallocate_pageblk` function).
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 *                 @nr_pages  - The required number of virtual memory pages to allocate.
 *                              *** (Will be rounded to nearest power of 2.) ***
 * Return        : A pointer to the newly allocate memory pageblock set or NULL if the request could not be satisfied.
 **********************************************************************************************************************/

static inline mm_virtpageblk_t* __virtpage_allocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline mm_virtpageblk_t* __virtpage_zallocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_pageblk_defs(addrspace, nr_pages, perms) __virtpage_allocate_pageblk((addrspace), (nr_pages), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_pageblk_defs(addrspace, nr_pages, perms) __virtpage_zallocate_pageblk((addrspace), (nr_pages), (perms), __mm_page_default_attributes)

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : virtpage_allocate_pageblk / virtpage_zallocate_pageblk
 * ---------------------------------------------------------------------------------------------------------------------
 * Description   : Same as `virtpage_allocate_pageblk' and `virtpage_zallocate_pageblk' but returns the virtual
 *                 address instead of the page descriptor.
 **********************************************************************************************************************/

static inline void* virtpage_allocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_pageblk_defs(addrspace, nr_pages, perms) virtpage_allocate_pageblk((addrspace), (nr_pages), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_pageblk_defs(addrspace, nr_pages, perms) virtpage_zallocate_pageblk((addrspace), (nr_pages), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __virtpage_allocate_single / __virtpage_zallocate_single
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate a single virtual memory page and optionally clear its content to zero (in the case
 *                 of `virtpage_zallocate_single' function)
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace - The virtual memory zone to allocate the pages from.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 ******************************************************************************************************************/

static inline mm_virtpage_t* __virtpage_allocate_single (address_space_t* addrspace, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline mm_virtpage_t* __virtpage_zallocate_single (address_space_t* addrspace, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define __virtpage_allocate_single_defs(addrspace, perms) __virtpage_allocate_single((addrspace), (perms), __mm_page_default_attributes)
#define __virtpage_zallocate_single_defs(addrspace, perms) __virtpage_zallocate_single((addrspace), (perms), __mm_page_default_attributes)

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : virtpage_allocate_single / virtpage_zallocate_single
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Same as __virtpage_allocate_single and __virtpage_zallocate_single but return the virtual address
 *                 instead of the page descriptor.
 ******************************************************************************************************************/

static inline void* virtpage_allocate_single (address_space_t* addrspace, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);
static inline void* virtpage_zallocate_single (address_space_t* addrspace, physical_memory_zone_t* physmemzone, mm_page_permissions_t, mm_page_attributes_t);

#define virtpage_allocate_single_defs(addrspace, perms) virtpage_allocate_single((addrspace), (perms), __mm_page_default_attributes)
#define virtpage_zallocate_single_defs(addrspace, perms) virtpage_zallocate_single((addrspace), (perms), __mm_page_default_attributes)

#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __virtpage_free / virtpage_free
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the virtual pages pointed to by @page back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @page - The memory to be released back to the system.
 * Return        : @nr_pages - The number of pages to release.
 *******************************************************************************************************/

extern void __virtpage_free (mm_virtpage_t* page);
extern void virtpage_free (address_space_t* addrspace, void* vaddr);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __virtpage_free_pageset
 * Description   : Release the memory taken by the pageset @pageset back to the system making.
 * Parameters    : @pageset - The page set to be released back to the system.
 *******************************************************************************************************/

extern void __virtpage_free_pageset (mm_virtual_pages_set_t* pageset);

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

extern mm_virtpage_t* __virtpage_reallocate (address_space_t* addrspace, mm_virtpage_t* page, unsigned long new_nr_papes);

static inline mm_virtpage_t*
__virtpage_zallocate_aligned (address_space_t *const addrspace, unsigned long nr_pages, unsigned long alignment)
{
	mm_virtpage_t *const page = __virtpage_allocate_aligned(addrspace, nr_pages, alignment);

	if ( likely ( !_isError(page) ) )
		memset(page->virtual_address.pointer, 0, PAGE_SIZE * nr_pages);

	return page;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __virtpage_allocate / __virtpage_zallocate
 * Description   : Allocate @nr_pages virtual pages from the virtual memory zone @addrspace.
 * Return        : Pointer to the page descriptor of the first page allocated or NULL if out of memory.
 *******************************************************************************************************/

static inline mm_virtpage_t *
__virtpage_allocate (address_space_t *const addrspace, unsigned long nr_pages)
{
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu", addrspace, nr_pages);
	function_precondition ( addrspace != NULL );
	function_precondition ( nr_pages > 0 );
	return __virtpage_allocate_aligned(addrspace, nr_pages, 1);
}

static inline mm_virtpage_t *
__virtpage_zallocate (address_space_t *const addrspace, unsigned long nr_pages)
{
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu", addrspace, nr_pages);

	function_precondition ( addrspace != NULL );
	function_precondition ( nr_pages > 0 );

	mm_virtpage_t *const page = __virtpage_allocate_aligned(addrspace, nr_pages, 1);

	if ( likely ( !_isError(page) ) )
		memset(page->virtual_address.pointer, 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
virtpage_allocate (address_space_t *const addrspace, unsigned long nr_pages)
{
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu", addrspace, nr_pages);
	mm_virtpage_t *const page = __virtpage_allocate(addrspace, nr_pages);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline void*
virtpage_zallocate (address_space_t *const addrspace, unsigned long nr_pages)
{
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu", addrspace, nr_pages);

	function_precondition ( addrspace != NULL );
	function_precondition ( nr_pages > 0 );

	mm_virtpage_t *const page = __virtpage_zallocate(addrspace, nr_pages);

	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline mm_virtpage_t*
__virtpage_zallocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
								 physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_pages=%lu,ppn=%lu,physmemzone=%p,permissions=0x%lx,attributes=0x%lx",
										 addrspace, vpn, nr_pages, ppn, physmemzone, permissions, attributes);

	mm_virtpage_t *const page = __virtpage_allocate_at(addrspace, vpn, nr_pages, ppn,
																		physmemzone, permissions, attributes);

	if ( likely ( !_isError(page) ) )
		memset(page->virtual_address.pointer, 0, PAGE_SIZE * nr_pages);

	return page;
}

static inline void*
virtpage_allocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
							 physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_pages=%lu,ppn=%lu,physmemzone=%p,permissions=0x%lx,attributes=0x%lx",
										 addrspace, vpn, nr_pages, ppn, physmemzone, permissions, attributes);

	mm_virtpage_t *const page =  __virtpage_allocate_at(addrspace, vpn, nr_pages, ppn,
																		 physmemzone, permissions, attributes);

	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline void*
virtpage_zallocate_at (address_space_t* addrspace, mm_vpn_t vpn, unsigned long nr_pages, mm_ppn_t ppn,
							  physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	debug_printf_function_trace("addrspace=%p,vpn=%lu,nr_pages=%lu,ppn=%lu,physmemzone=%p,permissions=0x%lx,attributes=0x%lx",
										 addrspace, vpn, nr_pages, ppn, physmemzone, permissions, attributes);

	mm_virtpage_t *const page = __virtpage_zallocate_at(addrspace, vpn, nr_pages, ppn,
																		 physmemzone, permissions, attributes);

	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

#if 0

static inline mm_virtpage_t*
__virtpage_allocate_oforder (address_space_t *const addrspace, unsigned int order, physical_memory_zone_t* physmemzone,
									  mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	const unsigned long nr_pages = (1UL << order);
	return __virtpage_allocate(addrspace, nr_pages, physmemzone, permissions, attributes);
}

static inline mm_virtpage_t*
__virtpage_zallocate_oforder (address_space_t *const addrspace, unsigned int order, physical_memory_zone_t* physmemzone,
										mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_allocate_oforder(addrspace, order, physmemzone, permissions, attributes);

	if ( likely ( !_isError(page) ) ) {
		const unsigned long nr_pages = (1UL << order);
		memset(page->virtual_address.pointer, 0, PAGE_SIZE * nr_pages);
	}

	return page;
}

static inline void*
virtpage_allocate_oforder (address_space_t *const addrspace, unsigned int order, physical_memory_zone_t* physmemzone,
									mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_allocate_oforder(addrspace, order, physmemzone, permissions, attributes);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline void*
virtpage_zallocate_oforder (address_space_t *const addrspace, unsigned int order, physical_memory_zone_t* physmemzone,
									 mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_zallocate_oforder(addrspace, order, physmemzone, permissions, attributes);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline void*
virtpage_allocate_aligned (address_space_t *const addrspace, unsigned long nr_pages, int alignment, physical_memory_zone_t* physmemzone,
									mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_allocate_aligned(addrspace, nr_pages, alignment, physmemzone, permissions, attributes);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline void*
virtpage_zallocate_aligned (address_space_t *const addrspace, unsigned long nr_pages, int alignment, physical_memory_zone_t* physmemzone,
									 mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_zallocate_aligned(addrspace, nr_pages, alignment, physmemzone, permissions, attributes);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline mm_virtpage_t*
__virtpage_zallocate_colored (address_space_t *const addrspace, const unsigned int color, physical_memory_zone_t* physmemzone,
										mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_allocate_colored(addrspace, color, physmemzone, permissions, attributes);

	if ( likely ( !_isError(page) ) )
		memset(page->virtual_address.pointer, 0, PAGE_SIZE);

	return page;
}

static inline void*
virtpage_allocate_colored (address_space_t *const addrspace, unsigned int color, physical_memory_zone_t* physmemzone,
									mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_allocate_colored(addrspace, color, physmemzone, permissions, attributes);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline void*
virtpage_zallocate_colored (address_space_t *const addrspace, unsigned int color, physical_memory_zone_t* physmemzone,
									 mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpage_t *const page = __virtpage_zallocate_colored(addrspace, color, physmemzone, permissions, attributes);
	return ( likely ( !_isError(page) ) ) ? page->virtual_address.pointer : page;
}

static inline mm_virtual_pages_set_t*
__virtpage_allocate_pageset (address_space_t *const addrspace, unsigned long nr_pages, mm_virtual_pages_set_t *const pageset,
									  physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,pageset=%p,physmemzone=%p,permissions=0x%lx,attributes=0x%lx",
										 addrspace, nr_pages, pageset, physmemzone, permissions, attributes);

	function_precondition ( addrspace != NULL );
	function_precondition ( pageset != NULL );

	if ( unlikely ( nr_pages == 0 ) )
		return NULL;

	mm_virtual_pages_set_t *const _pageset = __virtpage_allocate_pageblkset (addrspace, nr_pages, 1, pageset,
																									 physmemzone, permissions, attributes);

#if defined(CONFIG_MM_ADDRESS_SPACE_COLLECT_STATISTICS)
	if ( likely ( _pageset != NULL ) )
		atomic_counter_increment(&addrspace->statistics.global.nr_successful_requests);
	else
		atomic_counter_increment(&addrspace->statistics.global.nr_failed_requests);
#endif /* CONFIG_MM_ADDRESS_SPACE_COLLECT_STATISTICS */

	return _pageset;
}

static inline mm_virtual_pages_set_t*
__virtpage_zallocate_pageset (address_space_t *const addrspace, const unsigned long nr_pages, mm_virtual_pages_set_t* pageset,
										physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,pageset=%p",
		addrspace, nr_pages, pageset);

	pageset = __virtpage_allocate_pageset(addrspace, nr_pages, pageset, physmemzone);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_virtpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_virtpage_virtual_address(page)), 0, PAGE_SIZE);

	return mm_virtpageset_virtual_address(pageset);
#endif
	return NULL;
}

static inline void*
virtpage_allocate_pageset (address_space_t *const addrspace, unsigned long nr_pages, mm_virtual_pages_set_t *const pageset,
									physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	if ( likely ( __virtpage_allocate_pageset(addrspace, nr_pages, pageset, physmemzone) != NULL ) )
		return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pageset));
#endif
	return NULL;
}

static inline void*
virtpage_zallocate_pageset (address_space_t *const addrspace, unsigned long nr_pages, mm_virtual_pages_set_t *const _pageset,
									 physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	mm_virtual_pages_set_t *const pageset = __virtpage_zallocate_pageset(addrspace, nr_pages, _pageset, physmemzone);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pageset));
#endif
	return NULL;
}

static inline mm_virtual_pages_set_t *
__virtpage_zallocate_pageblkset_aligned (address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len,
													  int alignment, mm_virtual_pages_set_t* pageset,
													  physical_memory_zone_t* physmemzone, mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageset=%p",
		addrspace, nr_pages, blk_len, alignment, pageset);

	pageset = __virtpage_allocate_pageblkset_aligned(addrspace, nr_pages, blk_len, alignment, pageset, physmemzone);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_virtpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_virtpage_virtual_address(page)), 0, PAGE_SIZE);

	return pageset;
#endif
	return NULL;
}

static inline void *
virtpage_allocate_pageblkset_aligned (address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len,
												  int alignment, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone,
												  mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageset=%p",
		addrspace, nr_pages, blk_len, alignment, pageset);

	pageset = __virtpage_allocate_pageblkset_aligned(addrspace, nr_pages, blk_len, alignment, pageset, physmemzone);

	return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pageset));
#endif
	return NULL;
}

static inline void *
virtpage_zallocate_pageblkset_aligned (address_space_t* addrspace, unsigned long nr_pages, unsigned int blk_len,
													int alignment, mm_virtual_pages_set_t* pageset, physical_memory_zone_t* physmemzone,
													mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,blk_len=%u,alignment=%d,pageset=%p",
		addrspace, nr_pages, blk_len, alignment, pageset);

	pageset = __virtpage_allocate_pageblkset_aligned(addrspace, nr_pages, blk_len, alignment, pageset, physmemzone);

	if ( unlikely ( pageset == NULL ) )
		return NULL;

	mm_virtpage_t* page;

	for_each_page_in_pageset(page, pageset)
		memset(mm_phys_to_virt_addr(mm_virtpage_virtual_address(page)), 0, PAGE_SIZE);

	return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pageset));
#endif
	return NULL;
}

static inline mm_virtual_pages_set_t*
__virtpage_zallocate_pageblkset (address_space_t *const addrspace, unsigned long nr_pages, unsigned int blk_len,
											mm_virtual_pages_set_t *const pgblkset, physical_memory_zone_t* physmemzone,
											mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,blk_len=%u,pgblkset=%p",
		addrspace, nr_pages, blk_len,pgblkset);

	mm_virtual_pages_set_t *const pageblkset =
		__virtpage_allocate_pageblkset(addrspace, nr_pages, blk_len, pgblkset, physmemzone);

	mm_virtual_pages_set_t* pageblkset_it = pageblkset;
	mm_virtpage_t* pageblk_it;

	function_postcondition_loop (
		for_each_page_in_pageset(pageblk_it, pageblkset_it),
			mm_virtpageblock_nr_pages(pageblk_it) == blk_len );

	for_each_page_in_pageset(pageblk_it, pageblkset_it)
		memset(mm_phys_to_virt_addr(mm_virtpageblock_physaddr(pageblk_it)), 0, PAGE_SIZE * mm_virtpageblock_nr_pages(pageblk_it));

	return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pageblkset));
#endif
	return NULL;
}

static inline void*
virtpage_allocate_pageblkset (address_space_t *const addrspace, unsigned long nr_pages, unsigned int blk_len,
										mm_virtual_pages_set_t *const _pgblkset, physical_memory_zone_t* physmemzone,
										mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	debug_printf_function_trace("addrspace=%p,nr_pages=%lu,blk_len=%u,pageblkset=%p",
		addrspace, nr_pages, blk_len, _pgblkset);

	mm_virtual_pages_set_t *const pageblkset = __virtpage_allocate_pageblkset(addrspace, nr_pages, blk_len, _pgblkset, physmemzone);

	if ( unlikely ( pageblkset == NULL ) )
		return NULL;

	return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pageblkset));
#endif
	return NULL;
}

static inline void*
virtpage_zallocate_pageblkset (address_space_t *const addrspace, unsigned long nr_pages, unsigned int blk_len,
										 mm_virtual_pages_set_t *const pgblkset, physical_memory_zone_t* physmemzone,
										 mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
#if 0
	if ( likely ( __virtpage_zallocate_pageblkset(addrspace, nr_pages, blk_len, pgblkset, physmemzone) != NULL ) )
		return mm_phys_to_virt_addr(mm_virtpageset_virtual_address(pgblkset));

	return NULL;
#endif
	return NULL;
}

static inline mm_virtpageblk_t*
__virtpage_allocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone,
									  mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpageblk_t *const pageblk = __virtpage_allocate_pageblk(addrspace, nr_pages, physmemzone, permissions, attributes);
	return ( unlikely ( pageblk != NULL ) ) ? pageblk->virtual_address.pointer : NULL;
}

static inline mm_virtpageblk_t*
__virtpage_zallocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone,
										mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpageblk_t *const pageblk = __virtpage_allocate_pageblk(addrspace, nr_pages, physmemzone, permissions, attributes);

	if ( unlikely ( pageblk == NULL ) )
		return NULL;

	memset(pageblk->virtual_address.pointer, 0, mm_virtpageblock_size(pageblk));

	return pageblk;
}

static inline void*
virtpage_allocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone,
									mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpageblk_t *const pageblk = __virtpage_allocate_pageblk(addrspace, nr_pages, physmemzone, permissions, attributes);
	return likely ( pageblk != NULL ) ? pageblk->virtual_address.pointer : NULL;
}

static inline void*
virtpage_zallocate_pageblk (address_space_t* addrspace, unsigned long nr_pages, physical_memory_zone_t* physmemzone,
									 mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	mm_virtpageblk_t *const pageblk = __virtpage_zallocate_pageblk(addrspace, nr_pages, physmemzone, permissions, attributes);
	return likely ( pageblk != NULL ) ? pageblk->virtual_address.pointer : NULL;
}

static inline mm_virtpage_t*
__virtpage_allocate_single (address_space_t *const addrspace, physical_memory_zone_t* physmemzone,
									 mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	return __virtpage_allocate(addrspace, 1, physmemzone, permissions, attributes);
}

static inline mm_virtpage_t*
__virtpage_zallocate_single (address_space_t *const addrspace, physical_memory_zone_t* physmemzone,
									  mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	return __virtpage_zallocate(addrspace, 1, physmemzone, permissions, attributes);
}

static inline void*
virtpage_allocate_single (address_space_t *const addrspace, physical_memory_zone_t* physmemzone,
								  mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	return virtpage_allocate(addrspace, 1, physmemzone, permissions, attributes);
}

static inline void*
virtpage_zallocate_single (address_space_t *const addrspace, physical_memory_zone_t* physmemzone,
									mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	return virtpage_zallocate(addrspace, 1, physmemzone, permissions, attributes);
}
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_PAGE_ALLOCATOR_H__ */
