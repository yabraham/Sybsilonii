
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_physical_page_descriptor.h                                 **
 **  Description: Abstraction on the machine's physical memory page (aka frame).                  **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PHYSPAGE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PHYSPAGE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <runtime-type-system.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <reference_counter.h>
#include <library/bitmap.h>
#include <library/list.h>
#include <system/configuration.h>
#include <memory-management/mm_page_descriptor.h>
#include <machine/processor.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <synchronization/memory_barriers.h>
#include <utilities/function_macros.h>
#include <utilities/alignment.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* This macro defines the maximum allowable size of the page descriptor type (mm_physpage_t) below
 * as percentage of the machine page size (PAGE_SIZE).
 * Balance wisely between the information required to be encoded in mm_physpage_t and memory overhead. */
#define __MAXIMUM_ALLOWABLE_PAGE_DESCRIPTOR_PERCENTAGE__ 4

#ifndef __physpage_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the physcal page alignment (__physpage_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __physpage_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __physpage_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef struct mm_physpage					mm_physpage_t;
typedef struct mm_backing_store			mm_backing_store_t;
typedef struct physical_memory_zone		physical_memory_zone_t;

typedef struct memory_pool				memory_pool_t;
typedef struct address_space			address_space_t;
typedef struct address_spaces_set	address_spaces_set_t;

typedef __mm_page_pending_op_descriptor_t mm_physpage_pending_op_descriptor_t;
typedef __mm_page_link_State_descriptor_t mm_physpage_link_State_desc_t;
typedef __mm_page_pagelist_t mm_physpage_pagelist_t;
typedef __mm_memzone_pagelist_t mm_physmemzone_pagelist_t;

typedef enum mm_physpage_link_State {
	__mm_physpage_link_State_Consistent 	= __mm_page_link_State_Consistent,
	__mm_physpage_link_State_Updating		= __mm_page_link_State_Updating,
	__mm_physpage_link_State_Removing		= __mm_page_link_State_Removing,
	__mm_physpage_link_State_Updating_Both = __mm_page_link_State_Updating_Both,
	__mm_physpage_link_State_Removing_Both = __mm_page_link_State_Removing_Both,
} mm_physpage_link_State_t;

typedef enum mm_physpage_pending_op_type {
	__mm_physpage_pending_op_valid		= __mm_page_pending_op_valid,
	__mm_physpage_pending_op_Pushing		= __mm_page_pending_op_Pushing,
	__mm_physpage_pending_op_Picking		= __mm_page_pending_op_Picking,
	__mm_physpage_pending_op_Removing	= __mm_page_pending_op_Removing,
	__mm_physpage_pending_op_invalid		= __mm_page_pending_op_invalid,
} mm_physpage_pending_op_type_t;

typedef enum __mm_physpage_permissions {
	mm_physpage_access_None				= mm_page_access_None,
	mm_physpage_access_Readable		= mm_page_access_Readable,		mm_physpage_access_Readonly	= mm_physpage_access_Readable,
	mm_physpage_access_Writable		= mm_page_access_Writable,		mm_physpage_access_Writeonly	= mm_physpage_access_Writable,
	mm_physpage_access_Executable		= mm_page_access_Executable,
	mm_physpage_access_Kernel			= mm_page_access_Kernel,
	mm_physpage_access_System			= mm_page_access_System,
	mm_physpage_access_Driver			= mm_page_access_Driver,
	mm_physpage_access_Userland		= mm_page_access_Userland,
	mm_physpage_access_Defaults		= mm_physpage_access_Writable | mm_physpage_access_Kernel,
} __mm_physpage_permissions_t;

typedef union mm_physpage_permissions { unsigned long permissions; } mm_physpage_permissions_t;

#define __mm_PHYSPAGE_PERMISSIONS_INIT							((mm_physpage_permissions_t) { .permissions = 0, })
#define __mm_to_physpage_permissions(_permissions)			((mm_physpage_permissions_t) { .permissions = (_permissions), })
#define __mm_physpage_permissions(_permissions_struct)	((_permissions_struct).permissions)
#define __mm_physpage_default_permissions						((mm_physpage_permissions_t) { .permissions = mm_physpage_access_Defaults, })

#define __mm_physpage_add_permissions_mask(_permissions_struct, _permissions)			((_permissions_struct).permissions |= (_permissions))
#define __mm_physpage_del_permissions_mask(_permissions_struct, _permissions)			((_permissions_struct).permissions &= ~(_permissions))
#define __mm_physpage_has_permissions_mask(_permissions_struct, _permissions)			((_permissions_struct).permissions & (_permissions))
#define __mm_physpage_test_and_permissions_mask(_permissions_struct1, _permissions)	((_permissions_struct1).permissions & (_permissions))
#define __mm_physpage_test_or_permissions_mask(_permissions_struct1, _permissions)	((_permissions_struct1).permissions | (_permissions))

#define __mm_physpage_add_permissions(_permissions_struct1, _permissions_struct2)		((_permissions_struct1).permissions |= (_permissions_struct2).permissions)
#define __mm_physpage_del_permissions(_permissions_struct1, _permissions_struct2)		((_permissions_struct1).permissions &= ~(_permissions_struct2).permissions)
#define __mm_physpage_has_permissions(_permissions_struct1, _permissions_struct2)		((_permissions_struct1).permissions & (_permissions_struct2).permissions)
#define __mm_physpage_test_and_permissions(_permissions_struct1, _permissions_struct2)	((_permissions_struct1).permissions & (_permissions_struct2).permissions)
#define __mm_physpage_test_or_permissions(_permissions_struct1, _permissions_struct2)	((_permissions_struct1).permissions | (_permissions_struct2).permissions)

typedef enum __mm_physpage_attributes {
	mm_physpage_attribute_None			= mm_page_attribute_None,
	mm_physpage_attribute_Cacheable	= mm_page_attribute_Cacheable,
	mm_physpage_attribute_MMIO			= mm_page_attribute_MMIO,
	mm_physpage_attribute_Protected	= mm_page_attribute_Protected,
	mm_physpage_attribute_Private		= mm_page_attribute_Private,
	mm_physpage_attribute_Shared		= mm_page_attribute_Shared,
	mm_physpage_attribute_Global		= mm_page_attribute_Global,
	mm_physpage_attribute_Uncached	= mm_page_attribute_Uncached,
	mm_physpage_attribute_Guarded		= mm_page_attribute_Guarded,
	mm_physpage_attribute_NotMapped	= mm_page_attribute_NotMapped,
	mm_physpage_attribute_Defaults	= mm_physpage_attribute_Cacheable | mm_physpage_attribute_Protected | mm_physpage_attribute_Shared,
} __mm_physpage_attributes_t;

typedef union mm_physpage_attributes { unsigned long attributes; } mm_physpage_attributes_t;

#define __mm_PHYSPAGE_ATTRIBUTES_INIT						((mm_physpage_attributes_t) { .attributes = 0, })
#define __mm_to_physpage_attributes(_attributes)		((mm_physpage_attributes_t) { .attributes = (_attributes), })
#define __mm_physpage_attributes(_attributes_struct)	((_attributes_struct).attributes)
#define __mm_physpage_default_attributes					((mm_physpage_attributes_t) { .attributes = mm_physpage_attribute_Defaults, })

#define __mm_physpage_add_attributes_mask(_attributes_struct, _attributes)			((_attributes_struct).attributes |= (_attributes))
#define __mm_physpage_del_attributes_mask(_attributes_struct, _attributes)			((_attributes_struct).attributes &= ~(_attributes))
#define __mm_physpage_has_attributes_mask(_attributes_struct, _attributes)			((_attributes_struct).attributes & (_attributes))
#define __mm_physpage_test_and_attributes_mask(_attributes_struct1, _attributes)	((_attributes_struct1).attributes & (_attributes))
#define __mm_physpage_test_or_attributes_mask(_attributes_struct1, _attributes)	((_attributes_struct1).attributes | (_attributes))

#define __mm_physpage_add_attributes(_attributes_struct1, _attributes_struct2)		((_attributes_struct1).attributes |= (_attributes_struct2).attributes)
#define __mm_physpage_del_attributes(_attributes_struct1, _attributes_struct2)		((_attributes_struct1).attributes &= ~(_attributes_struct2).attributes)
#define __mm_physpage_has_attributes(_attributes_struct1, _attributes_struct2)		((_attributes_struct1).attributes & (_attributes_struct2).attributes)
#define __mm_physpage_test_and_attributes(_attributes_struct1, _attributes_struct2)	((_attributes_struct1).attributes & (_attributes_struct2).attributes)
#define __mm_physpage_test_or_attributes(_attributes_struct1, _attributes_struct2)	((_attributes_struct1).attributes | (_attributes_struct2).attributes)

/*
 * structure `mm_physpage' - memory management's page abstraction
 * -----------------------------------------------------------------------------------------------------------
 * DESCRIPTION: Every allocated physical page in the main memory is associated with an instantiated object
 * of memory_management abstract type.  This allow the system to have bookkeeping of each page
 * such as number of references to it, which thread allocated it, which threads are referring to
 * the page, etc. as well as keep track of all pages allocated in the system,
 * PARAMETERS:
 * @address_space: The address space that is associated with the page.
 * @reference_counter: The number of active references to the object.
 * @construct: Method that is called to initialize the page.
 * @destruct: Method that is called before the page is returned back to the system.
 *
 */

typedef struct mm_physpage {

   /* control information
	 * ------------------------------------------------------------------------------------- */

	const phys_addr_t __physpage_Alignment		physical_address;		/* the physical address of the page */
	compound_virtual_address_t						virtual_address;		/* the kernel virtual mapping address of the page */
	physical_memory_zone_t						*	physmemzone;			/* The associated physical memory zone the page is member of */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	address_spaces_set_t			*	address_spaces;	/* the address spaces the page is part of */
	mm_physpage_permissions_t		permissions;		/* Access control (R/W/X) */
	mm_physpage_attributes_t		attributes;			/* The page is cached, refered to memory-mapped I/O, shared, etc. */
	/*
	 * The @pagelist is a linked list of allocatable pages associated with several memory allocators
	 * such as the page allocator and the buddy allocator, CPU-local memory allocator and memory pool allocators. */
	mm_physpage_pagelist_t	pagelist;

	/* The @pageblock_index member variable is used to locate the page descriptor of the first page of the
	 * pageblock with: &this_physpage_desc[-this_physpage_desc.block.pageblock_index] */
	long			pageblock_index;		/* The offset of this page within a larger pageblock (0 <= index < @nr_pages). */
	cpuidx_t		cpulocal_cpu_index;	/* Valid only if @status.is_cpulocal below is true */

   /* status information
	 * ------------------------------------------------------------------------------------- */

	struct {

		unsigned char	is_formatted	: 1;		/* whether the page(block) has a specific format (e.g. mempool) or its content is "raw" */
		unsigned char	is_cpulocal		: 1;		/* the page is belongs to CPU-local memory space, esp. useful in NUMA systems */
		unsigned char	is_isolated		: 1;		/* for pages that are not part of any physical memory zone */

	} status;

	/* The @freelist is a linked list of allocatable pages associated with the physical page allocator,
	 * and should not be used by any other memory allocator.
	 * (See the `memory-management/mm_physical_page_allocator.c' file).
	 */
	mm_physpage_pagelist_t __cacheline_aligned	freelist;

} mm_physpage_t;

_Static_assert((sizeof(mm_physpage_t) * 100) / PAGE_SIZE <= __MAXIMUM_ALLOWABLE_PAGE_DESCRIPTOR_PERCENTAGE__,
					"The size of the page descriptor (mm_physpage_t) is too big! (constitues more than __MAXIMUM_ALLOWABLE_PAGE_DESCRIPTOR_PERCENTAGE__ percent of a machine page (PAGE_SIZE)");

typedef mm_physpage_t mm_physpageblk_t;

/* Reference to a set of physical pages. */
typedef struct mm_physpage_pageset {
	mm_physpage_pagelist_t	set;			/* Set of mm_physpage_t pages. */
	unsigned long				nr_pages;	/* The number of pages in the set. */
} mm_physpage_pageset_t;

extern bool mm_physpage_check_access		(const mm_physpage_t * page, mm_physpage_permissions_t permissions);
extern bool mm_physpage_check_attributes	(const mm_physpage_t * page, mm_physpage_attributes_t attributes);

extern void mm_physpage_set_access_permissions	(mm_physpage_t * page, mm_physpage_permissions_t permissions);
extern void mm_physpage_set_attributes				(mm_physpage_t * page, mm_physpage_attributes_t attributes);

#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef mm_align_to_page
#	define mm_align_to_page(addr)						((void*) align_to(((unsigned long)(addr)), PAGE_SIZE))
#endif	/* mm_align_to_page */

#ifndef mm_align_to_pageblock
#	define mm_align_to_pageblock(addr,n_pages)	((void*) align_to(((unsigned long)(addr)), (n_pages) * PAGE_SIZE))
#endif	/* mm_align_to_pageblock */

#ifndef mm_align_up_to_page
#	define mm_align_up_to_page(addr)					((void*) align_up_to(((unsigned long)(addr)), PAGE_SIZE))
#endif	/* mm_align_up_to_page */

#ifndef mm_align_down_to_page
#	define mm_align_down_to_page(addr)				((void*) align_down_to(((unsigned long)(addr)), PAGE_SIZE))
#endif	/* mm_align_down_to_page */

#ifndef mm_align_up_to_pageblock
#	define mm_align_up_to_pageblock(addr,n_pages)	((void*) align_up_to(((unsigned long)(addr)), (n_pages) * PAGE_SIZE))
#endif	/* mm_align_up_to_pageblock */

#ifndef mm_align_down_to_pageblock
#	define mm_align_down_to_pageblock(addr,n_pages)	((void*) align_down_to(((unsigned long)(addr)), (n_pages) * PAGE_SIZE))
#endif	/* mm_align_down_to_pageblock */

#ifndef mm_align_physaddr_to_page
#	define mm_align_physaddr_to_page(physaddr)			align_to(((unsigned long)(physaddr)), PAGE_SIZE)
#endif	/* mm_align_physaddr_to_page */

#ifndef mm_offset_in_page_of_physaddr
#	define mm_offset_in_page_of_physaddr(physaddr)		((unsigned long)(physaddr) & PAGE_MASK)
#endif	/* mm_offset_in_page_of_physaddr */

#ifndef mm_align_physaddr_up_to_page
#	define mm_align_physaddr_up_to_page(addr)		align_up_to(((unsigned long)(addr)), PAGE_SIZE)
#endif	/* mm_align_physaddr_up_to_page */

#ifndef mm_align_physaddr_down_to_page
#	define mm_align_physaddr_down_to_page(addr)	align_down_to(((unsigned long)(addr)), PAGE_SIZE)
#endif	/* mm_align_physaddr_down_to_page */

#ifndef mm_align_physaddr_to_pageblock
#	define mm_align_physaddr_to_pageblock(addr,n_pages)		align_to(((unsigned long)(addr)), (n_pages) * PAGE_SIZE)
#endif	/* mm_align_physaddr_to_pageblock */

#ifndef mm_align_physaddr_up_to_pageblock
#	define mm_align_physaddr_up_to_pageblock(addr,n_pages)	align_up_to(((unsigned long)(addr)), (n_pages) * PAGE_SIZE)
#endif	/* mm_align_physaddr_up_to_pageblock */

#ifndef mm_align_physaddr_down_to_pageblock
#	define mm_align_physaddr_down_to_pageblock(addr,n_pages)	align_down_to(((unsigned long)(addr)), (n_pages) * PAGE_SIZE)
#endif	/* mm_align_physaddr_down_to_pageblock */

#ifndef mm_ppn_of_physaddr
#	define mm_ppn_of_physaddr(physaddr)				(((phys_addr_t)(physaddr)) >> PAGE_SHIFT)
#endif	/* mm_ppn_of_physaddr */

#ifndef mm_physaddr_of_ppn
#	define mm_physaddr_of_ppn(ppn)					(((phys_addr_t)(ppn)) << PAGE_SHIFT)
#endif	/* mm_physaddr_of_ppn */

#ifndef mm_physpageaddr_of_physaddr
#	define mm_physpageaddr_of_physaddr(physaddr)		((physaddr) & ~PAGE_MASK)
#endif /* mm_physpageaddr_of_physaddr */

#ifndef mm_vpn_of_virtaddr
#	define mm_vpn_of_virtaddr(virtaddr)				(((virt_addr_t)(virtaddr)) >> PAGE_SHIFT)
#endif	/* mm_vpn_of_virtaddr */

#ifndef mm_virtaddr_of_vpn
#	define mm_virtaddr_of_vpn(vpn)					(((virt_addr_t)(vpn)) << PAGE_SHIFT)
#endif	/* mm_virtaddr_of_ppn */

#ifndef mm_virtaddr_of_ppn
#	define mm_virtaddr_of_ppn(ppn)					mm_phys_to_virt_addr(((phys_addr_t)(ppn)) << PAGE_SHIFT)
#endif	/* mm_virtaddr_of_ppn */

#ifndef mm_align_virtaddr_to_page
#	define mm_align_virtaddr_to_page(addr)			align_to(((virt_addr_t)(addr)), PAGE_SIZE)
#endif	/* mm_align_virtaddr_to_page */

#ifndef mm_align_virtaddr_up_to_page
#	define mm_align_virtaddr_up_to_page(addr)		align_up_to(((virt_addr_t)(addr)), PAGE_SIZE)
#endif	/* mm_align_virtaddr_up_to_page */

#ifndef mm_align_virtaddr_down_to_page
#	define mm_align_virtaddr_down_to_page(addr)	align_down_to(((virt_addr_t)(addr)), PAGE_SIZE)
#endif	/* mm_align_virtaddr_down_to_page */

#define mm_align_ppn_down(phys_addr)	(mm_ppn_of_physaddr(phys_addr))
#define mm_align_ppn_up(phys_addr)		(mm_ppn_of_physaddr((phys_addr) + PAGE_SIZE - 1))

#define mm_physpage_physical_address(_physpage)	((_physpage)->physical_address)
#define mm_physpage_virtual_address(_physpage)	((_physpage)->virtual_address.pointer)

#define mm_physpage_physaddr(_physpage)		((_physpage)->physical_address)
#define mm_physpage_virtaddr(_physpage)		((_physpage)->virtual_address.pointer)
#define mm_physpage_vpn(_physpage)				mm_vpn_of_virtaddr((_physpage)->virtual_address.address)
#define mm_physpage_ppn(_physpage)				mm_ppn_of_physaddr((_physpage)->physical_address)
#define mm_physpage_physmemzone(_physpage)	((_physpage)->physmemzone)
#define mm_physpage_refcounter(_physpage)		(&((_physpage)->freelist.refcounter))

#define mm_physpage_is_in_physmemzone(_physpage,_physmemzone)											\
	(((mm_physpage_physmemzone(_physpage) == (_physmemzone)))											\
		&& (_physpage) >= (_physmemzone)->page_descriptors 												\
		&& ((_physpage) < &((_physmemzone)->page_descriptors[(_physmemzone)->nr_pages])))

#define mm_physpage_permissions(_physpage)	((_physpage)->permissions)
#define mm_physpage_attributes(_physpage)		((_physpage)->attributes)

#define mm_physpage_block_level(_physpage)	((_physpage)->freelist.blk_level)
#define mm_physpage_freelist(_physpage)		(&((_physpage)->freelist))
#define mm_physpage_pagelist(_physpage)		(&((_physpage)->pagelist))
#define mm_physpage_block_index(_physpage)	((_physpage)->pageblock_index)

#define mm_physpageblock_blklevel(pageblk)		mm_physpage_block_level(pageblk)
#define mm_physpageblock_freelist(pageblk)		mm_physpage_freelist(pageblk)
#define mm_physpageblock_block_index(pageblk)	mm_physpage_block_index(pageblk)
#define mm_physpageblock_pagelist(pageblk)		mm_physpage_pagelist(pageblk)
#define mm_physpageblock_refcounter(pageblk)		(&((pageblk)->freelist.refcounter))

#define mm_physpage_is_free(_physpage)				(reference_counter_read(&(_physpage)->freelist.refcounter) <= 1)
#define mm_physpage_is_blkhead(_physpage)			((_physpage)->pageblock_index == 0)
#define mm_physpage_is_formatted(_physpage)		((_physpage)->status.is_formatted)
#define mm_physpage_is_cpulocal(_physpage)		((_physpage)->status.is_cpulocal)
#define mm_physpage_is_isolated(_physpage)		((_physpage)->status.is_isolated)

#define mm_physpage_cpulocal_index(_physpage)		((_physpage)->cpulocal_cpu_index)

#define mm_physpageblock_is_free(pageblk)				mm_physpage_is_free(pageblk)
#define mm_physpageblock_is_formatted(pageblk)		mm_physpage_is_formatted(pageblk)
#define mm_physpageblock_physaddr(pgblk)				mm_physpage_physaddr(pgblk)
#define mm_physpageblock_physical_address(pgblk)	mm_physpage_physical_address(pgblk)
#define mm_physpageblock_virtaddr(pgblk)				mm_physpage_virtaddr(pgblk)
#define mm_physpageblock_virtual_address(pgblk)		mm_physpage_virtual_address(pgblk)
#define mm_physpageblock_vpn(pgblk)						mm_physpage_vpn(pgblk)
#define mm_physpageblock_ppn(pgblk)						mm_physpage_ppn(pgblk)
#define mm_physpageblock_length(pgblk)					(1ul << mm_physpage_block_level(pgblk))
#define mm_physpageblock_size(pgblk)					(mm_physpageblock_length(pgblk) * PAGE_SIZE)

#define mm_physpage_next_free_page(pg)				((mm_physpage_t *)atomic_pointer_read(&((pg)->freelist.next)))
#define mm_physpage_previous_free_page(pg)		((mm_physpage_t *)atomic_pointer_read(&((pg)->freelist.previous)))
#define mm_physpage_next_pagelist_page(pg)		((mm_physpage_t *)atomic_pointer_read(&((pg)->pagelist.next)))
#define mm_physpage_previous_pagelist_page(pg)	((mm_physpage_t *)atomic_pointer_read(&((pg)->pagelist.previous)))

/*
 * NOTICE: Validate the page @page is indeed part of the physical memory zone @physmemzone,
 * using the `mm_physpage_is_in_physmemzone' macro or any other way, before using these macros.
 */
#define mm_physpage_index(_physpage)						((unsigned long)((_physpage) - mm_physpage_physmemzone(_physpage)->page_descriptors))
#define mm_physpage_index_is_valid(pgidx,physmemzone)	((pgidx) < (physmemzone)->nr_pages)

#define __mm_physpage_descriptor_of_physaddr(physmemzone,physaddr)				physmemzone_ppn_to_page((physmemzone), mm_ppn_of_physaddr(physaddr), NULL)
#define __mm_physpage_descriptor_of_physical_address(physmemzone,physaddr)		__mm_physpage_descriptor_of_physaddr((physmemzone),(physaddr))
#define __mm_physpage_descriptor_of_virtaddr(physmemzone,virtaddr)				__mm_physpage_descriptor_of_physaddr((physmemzone), mm_virt_to_phys_addr(virtaddr))
#define __mm_physpage_descriptor_of_virtual_address(physmemzone,virtaddr)		__mm_physpage_descriptor_of_virtaddr((physmemzone),(virtaddr))
#define __mm_physpage_descriptor_of_ppn(physmemzone,ppn)								physmemzone_ppn_to_page((physmemzone), (ppn), NULL)

#define mm_physpage_alignment_mask(physmemzone)	((1ul << (physmemzone)->nr_pgfl_alignment_levels) - 1)

#define mm_physpage_alignment(_physpage)																				\
	((1ul << (ffs(mm_physpage_ppn(_physpage)) & mm_physpage_alignment_mask(mm_physpage_physmemzone(_physpage)))) * PAGE_SIZE)

#define mm_physpage_alignment_level(_physpage)			min(ffs(mm_physpage_ppn(_physpage)), mm_physpage_physmemzone(_physpage)->nr_pgfl_alignment_levels - 1)
#define mm_physpageblock_alignment_level(pageblock)	mm_physpage_alignment_level(pageblock)

#define mm_physpage_pagelist_head(_pagelist, list)		structof((_pagelist)->next, list, mm_physpage_t)
#define mm_physpage_pagelist_tail(_pagelist, list)		structof((_pagelist)->previous, list, mm_physpage_t)
#define mm_physpage_pagelist_pageof(_pagelist, list)	structof((_pagelist), list, mm_physpage_t)

#define mm_physpage_freelist_head(_freelist)		mm_physpage_pagelist_head((_freelist), freelist)
#define mm_physpage_freelist_tail(_freelist)		mm_physpage_pagelist_tail((_freelist), freelist)
#define mm_physpage_freelist_pageof(_freelist)	mm_physpage_pagelist_pageof((_freelist), freelist)

#define mm_physpageblock_freelist_head(_freelist)	mm_physpage_freelist_head(_freelist)
#define mm_physpageblock_freelist_tail(_freelist)	mm_physpage_freelist_tail(_freelist)
#define mm_physpageblock_freelist_pageof(_freelist)	mm_physpage_freelist_pageof(_freelist)

#define mm_physpageblk_pagelist_head(_pagelist, list)		structof((_pagelist)->next, list, mm_physpage_t)
#define mm_physpageblk_pagelist_tail(_pagelist, list)		structof((_pagelist)->previous, list, mm_physpage_t)
#define mm_physpageblk_pagelist_pageof(_pagelist, list)	structof((_pagelist), list, mm_physpage_t)

#define mm_physpagelist_is_empty(_pglist)				mm_physpage_pagelist_is_empty(_pgblklist)
#define mm_physpageblklist_is_empty(_pgblklist)		mm_physpage_pagelist_is_empty(_pgblklist)

#define mm_physpagelist_refcounter(_physpage)	(&((pagelist)->refcounter))
#define mm_physpagelist_refcount(_physpage)		reference_counter_read(mm_physpagelist_refcounter(pagelist))

/* ____________________________________________________________________________________________________________
 * Page iteration within a list */

#define for_each_physpage_in_pagelist_forward(_page, list, _pagelist)			\
	for ( (_page) = mm_physpage_pagelist_pageof((_pagelist)->next, list);		\
			&(_page)->list != (_pagelist);													\
			(_page) = mm_physpage_pagelist_pageof((_page)->list.next, list) )

#define for_each_physpage_in_pagelist_forward_mutable(_page, _pagesav, list, _pagelist)						\
	for ( (_pagesav) = mm_physpage_pagelist_pageof((_pagelist)->next->next, list),								\
				(_page) = mm_physpage_pagelist_pageof((_pagelist)->next, list);										\
			&(_page)->list != (_pagelist);																						\
			(_page) = (_pagesav), (_pagesav) = mm_physpage_pagelist_pageof((_page)->list.next, list) )

#define for_each_physpage_in_pagelist_backward(_page, list, _pagelist)					\
	for ( (_page) = mm_physpage_pagelist_pageof((_pagelist)->previous, list);			\
			&(_page)->list != (_pagelist);															\
			(_page) = mm_physpage_pagelist_pageof((_page)->list.previous, list) )

#define for_each_physpage_in_pagelist_backward_mutable(_page, _pagesav, list, _pagelist)							\
	for ( (_pagesav) = mm_physpage_pagelist_pageof((_pagelist)->previous->previous, list),							\
				(_page) = mm_physpage_pagelist_pageof((_pagelist)->previous, list);										\
			&(_page)->list != (_pagelist);																							\
			(_page) = (_pagesav), (_pagesav) = mm_physpage_pagelist_pageof((_page)->list.previous, list) )

#define for_each_physpage_in_pagelist(_page, list, _pagelist)											\
	for_each_physpage_in_pagelist_forward((_page), list, (_pagelist))

#define for_each_physpage_in_pagelist_mutable(_page, _pagesav, list, _pagelist)					\
	for_each_physpage_in_pagelist_forward_mutable((_page), (_pagesav), list, (_pagelist))

/* ____________________________________________________________________________________________________________
 * Pageblock iteration within a list */

#define for_each_physpageblock_in_pageblklist_forward(_pgblk, list, _pgblklist)										\
	for_each_physpage_in_pagelist_forward((_pgblk), list, (_pgblklist))

#define for_each_physpageblock_in_pageblklist_forward_mutable(_pgblk, _pgblksav, list, _pgblklist)				\
	for_each_physpage_in_pagelist_forward_mutable((_pgblk), (_pgblksav), list, (_pgblklist))

#define for_each_physpageblock_in_pageblklist_backward(_pgblk, list, _pgblklist)										\
	for_each_physpage_in_pagelist_backward((_pgblk), list, (_pgblklist))

#define for_each_physpageblock_in_pageblklist_backward_mutable(_pgblk, _pgblksav, list, _pgblklist)			\
	for_each_physpage_in_pagelist_backward_mutable((_pgblk), (_pgblksav), list, (_pgblklist))

#define for_each_physpageblock_in_pageblklist(_pgblk, list, _pgblklist)													\
	for_each_physpage_in_pagelist((_pgblk), list, (_pgblklist))

#define for_each_physpageblock_in_pageblklist_mutable(_pgblk, _pgblksav, list, _pgblklist)						\
	for_each_physpage_in_pagelist_mutable((_pgblk), (_pgblksav), list, (_pgblklist))

#define for_each_physpageblock_in_freelist_forward(_pgblk, _freelist)													\
	for_each_physpageblock_in_pageblklist_forward((_pgblk), freelist, (_freelist))

#define for_each_physpageblock_in_freelist_forward_mutable(_pgblk, _pgblksav, _freelist)							\
	for_each_physpageblock_in_pageblklist_forward_mutable((_pgblk), (_pgblksav), freelist, (_freelist))

#define for_each_physpageblock_in_freelist_backward(_pgblk, _freelist)													\
	for_each_physpageblock_in_pageblklist_backward((_pgblk), freelist, (_freelist))

#define for_each_physpageblock_in_freelist_backward_mutable(_pgblk, _pgblksav, _freelist)							\
	for_each_physpageblock_in_pageblklist_backward_mutable((_pgblk), (_pgblksav), freelist, (_freelist))

#define for_each_physpageblock_in_freelist(_pgblk, _freelist)																\
	for_each_physpageblock_in_freelist_forward((_pgblk), (_freelist))

#define for_each_physpageblock_in_freelist_mutable(_pgblk, _blksav, _freelist)										\
	for_each_physpageblock_in_freelist_forward_mutable((_pgblk), (_blksav), (_freelist))

#ifndef __ASSEMBLY__

#define mm_physpageset_pageof(_pgset)					structof((_pgset), pagelist, mm_physpage_t)
#define mm_physpageset_head_page(_pgset)				mm_physpage_pagelist_pageof((_pgset)->set.next, pagelist)
#define mm_physpageset_tail_page(_pgset)				mm_physpage_pagelist_pageof((_pgset)->set.previous, pagelist)
#define mm_physpageset_is_empty(_pgset)				((_pgset)->set.next == (_pgset)->set.previous)
#define mm_physpageset_physical_address(_pgset)		mm_physpage_physaddr(mm_physpage_pagelist_pageof(&(_pgset)->set, pagelist))
#define mm_physpageset_physaddr(_pgset)				mm_physpageset_physical_address(_pgset)
#define mm_physpageset_virtual_address(_pgset)		mm_physpage_virtaddr(mm_physpage_pagelist_pageof(&(_pgset)->set, pagelist))
#define mm_physpageset_virtaddr(_pgset)				mm_physpageset_virtual_address(_pgset)
#define mm_physpageset_nr_pages(_pgset)				((_pgset)->nr_pages)

/* ____________________________________________________________________________________________________________
 * Page iteration within a set */

#define for_each_physpage_in_pageset_forward(_pg, _pgset)														\
	for_each_physpage_in_pagelist_forward((_pg), pagelist, &(_pgset)->set)

#define for_each_physpage_in_pageset_forward_mutable(_pg, _pgsav, _pgset)									\
	for_each_physpage_in_pagelist_forward_mutable((_pg), (_pgsav), pagelist, &(_pgset)->set)

#define for_each_physpage_in_pageset_backward(_pg, _pgset)														\
	for_each_physpage_in_pagelist_backward((_pg), pagelist, &(_pgset)->set)

#define for_each_physpage_in_pageset_backward_mutable(_pg, _pgsav, _pgset)									\
	for_each_physpage_in_pagelist_backward_mutable((_pg), (_pgsav), pagelist, &(_pgset)->set)

#define for_each_physpage_in_pageset(pg, pgset)																		\
	for_each_physpage_in_pageset_forward((pg), (pgset))

#define for_each_physpage_in_pageset_mutable(pg, pgsav, pgset)													\
	for_each_physpage_in_pageset_forward_mutable((pg), (pgsav), (pgset))

/* ____________________________________________________________________________________________________________
 * Pageblock iteration with a set */

#define for_each_physpageblock_in_pageblkset_forward(_pgblk, _pgblkset)										\
	for_each_physpage_in_pageset_forward(_pgblk, _pgblkset)

#define for_each_physpageblock_in_pageblkset_forward_mutable(_pgblk, _pgblksav, _pgblkset)			\
	for_each_physpage_in_pageset_forward_mutable(_pgblk, _pgblksav, _pgblkset)

#define for_each_physpageblock_in_pageblkset_backward(_pgblk, _pgsetblk)									\
	for_each_physpage_in_pageset_backward(_pg, _pgset)

#define for_each_physpageblock_in_pageblkset_backward_mutable(_pgblk, _pgblksav, _pgblkset)			\
	for_each_physpage_in_pageset_backward_mutable(_pgblk, _pgblksav, _pgblkset)

#define for_each_physpageblock_in_pageblkset(_pgblk, _pgblkset)												\
	for_each_physpage_in_pageset(_pgblk, _pgblkset)

#define for_each_physpageblock_in_pageblkset_mutable(_pgblk, _pgblksav, _pgblkset)						\
	for_each_physpage_in_pageset_mutable(_pgblk, _pgblksav, _pgblkset)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void mm_physical_page_init (mm_physpage_t * page);

#ifdef DEBUG
static inline bool debug_physpage_validate_pagelist (const mm_physpage_pagelist_t *const pagelist);
static inline bool debug_physpage_validate_all_pagelists (const mm_physpage_t *const page);
#else
#	define debug_physpage_validate_pagelist(pagelist)	true
#	define debug_physpage_validate_all_pagelists(_physpage)	true
#endif /* DEBUG */

#ifdef DEBUG
static inline bool debug_physpage_validate_pageset (const mm_physpage_pageset_t *const pageset);
#else
#	define debug_physpage_validate_pageset(pagelist) true
#endif /* DEBUG */

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_access_physical_page / mm_release_physical_page
 * Description   : Reference a physical page by making use of @page's reference counter / Release @page.
 * Return        : The old value (before increment / decrement) of the reference counter of @page.
 ***********************************************************************************************************/

static inline unsigned long mm_access_physical_page (mm_physpage_t* page);
static inline unsigned long mm_release_physical_page (mm_physpage_t* page);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physpage_pagelist_init / mm_physpage_pageset_init
 * Description   : Initialize a @pagelist / @pageset.
 *******************************************************************************************************/

static inline void mm_physpage_pagelist_init (mm_physpage_pagelist_t* pagelist);
static inline void mm_physpage_pageset_init (mm_physpage_pageset_t* pageset);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physpage_pending_operation_initialize
 * Description   : Initialize a pending operation descriptor @op_desc for @pagelist.
 *******************************************************************************************************/

extern void mm_physpage_pending_operation_initialize (mm_physpage_pending_op_descriptor_t* op, mm_physpage_pagelist_t* pagelist OPTIONAL);
extern void mm_physpage_pending_operation_reinit (mm_physpage_pending_op_descriptor_t* op);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_physpage_publish_pending_operation
 * ----------------------------------------------------------------------------------------------------
 * Description   : Publish (make it available to any concurrent thread) a pagelist operation that the
 *                 calling thread cannot complete immediately (and so is blocked on it) so that other
 *                 concurrent (aka foreign) threads can complete it on behalf of the calling thead and
 *                 so unblock it.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @pagelist - The page link of which pending operation is to be published.
 *                 @op_desc  - The pending operation descriptor of the current thread's.
 * ----------------------------------------------------------------------------------------------------
 * Return        : true - The pending operation published successfully, otherwise false.
 ******************************************************************************************************/

extern bool mm_physpage_publish_pending_operation (mm_physpage_pending_op_descriptor_t* op_desc, mm_physpage_pagelist_t* pagelist);

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : mm_physpage_unpublish_pending_operation
 * Description   : Remove a published operation description from a pagelist.
 * Return        : true - The pending operation description was removed (unpublished) successfully, otherwise false.
 *********************************************************************************************************************/

extern bool mm_physpage_unpublish_pending_operation (mm_physpage_pending_op_descriptor_t* op_desc);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_physpage_reference_pending_operation
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return a pointer to a pending operation descriptor of @pagelist by a foreign (i.e.
 *                 the thread other than the thread that created the pending operation descriptpr @op_desc
 *                 so that in can be processed by it.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor to get a reference to.
 *                 @pagelist - The pagelist whose pending operation descriptor is to be taken.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the operation descriptor that can be used by a foreign thread.
 ***********************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t* mm_physpage_reference_pending_operation (mm_physpage_pagelist_t* pagelist);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_physpage_dereference_pending_operation
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return a pointer to a pending operation descriptor of @pagelist by a foreign (i.e.
 *                 the thread other than the thread that created the pending operation descriptpr @op_desc
 *                 so that in can be processed by it.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor to get a reference to.
 *                 @pagelist - The pagelist whose pending operation descriptor is to be taken.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the operation descriptor that can be used by a foreign thread.
 ***********************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t* mm_physpage_dereference_pending_operation (mm_physpage_pagelist_t* pagelist);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : mm_physpage_start_pending_operation
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Start processing the pending operation described by @op_desc with potentially completing and
 *                 committing or aborting that operation.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor of the operation to start.
 ***************************************************************************************************************/

extern bool mm_physpage_start_pending_operation (mm_physpage_pending_op_descriptor_t* op_desc);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_physpage_complete_pending_operation
 * Description   : Stop a pending operation and mark it as completed and committed.
 * Parameters    : @op_desc - The pending operation descriptor to mark as completed.
 ******************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t * mm_physpage_complete_pending_operation (mm_physpage_pending_op_descriptor_t* op_desc);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_physpage_cancel_pending_operation
 * Description   : Stop a pending operation and mark it as incompleted.
 * Parameters    : @op_desc - The pending operation descriptor to mark as incompleted.
 ******************************************************************************************************/

extern mm_physpage_pending_op_descriptor_t * mm_physpage_cancel_pending_operation (mm_physpage_pending_op_descriptor_t* op_desc);

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mm_physpage_wait_pending_operation
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Wait for the operation described by @op_desc to be either committed or aborted by any foreign
 *                 thread that might got hold of the pending operation descriptor @op_desc.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor of the operation to wait for completion or abortion.
 ********************************************************************************************************************/

extern void mm_physpage_wait_pending_operation (mm_physpage_pending_op_descriptor_t* op);

static inline mm_physpage_pending_op_descriptor_t* mm_physpage_read_pending_operation (const mm_physpage_pagelist_t* pagelist);
static inline bool mm_physpage_pending_operation_is_completed (const mm_physpage_pending_op_descriptor_t* op_desc);
static inline bool mm_physpage_pending_operation_is_in_progress (const mm_physpage_pending_op_descriptor_t* op_desc);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physpage_pagelist_is_empty
 * Description   : Test whether @pagelist contains any element or not.
 *******************************************************************************************************/

static inline bool mm_physpage_pagelist_is_empty (const mm_physpage_pagelist_t* pagelist);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physpage_pagelist_add
 * Description   : Add @page into the list between @previous and @next.
 *******************************************************************************************************/

static inline void mm_physpage_pagelist_add (mm_physpage_pagelist_t *const page,
															mm_physpage_pagelist_t *const previous, mm_physpage_pagelist_t *const next);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physpage_pagelist_remove / mm_physpage_pageset_remove
 * Description   : Remove a @page from its associated freelist / set.
 *******************************************************************************************************/

static inline void mm_physpage_pagelist_remove (mm_physpage_pagelist_t* page);
static inline void mm_physpage_pageset_remove (mm_physpage_pageset_t* page);

/* __________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************
 * Function Name : mm_physpage_add/remove_address_space
 * Description   : Add/remove an address_space reference to/from a physical page descriptor.
 ********************************************************************************************/

extern status_t mm_physpage_add_address_space (mm_physpage_t* physpage, address_space_t* as);
extern void mm_physpage_remove_address_space (mm_physpage_t* physpage, address_space_t* as);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_physpage_pageset_add_to_head / mm_physpage-pageset_add_to_tail
 * Description   : Add @page to the pageset @pageset.
 *******************************************************************************************************/

static inline void mm_physpage_pageset_add_to_head (mm_physpage_pagelist_t *const page, mm_physpage_pageset_t *const pageset);
static inline void mm_physpage_pageset_add_to_tail (mm_physpage_pagelist_t *const page, mm_physpage_pageset_t *const pageset);

static inline mm_ppn_t mm_physpage_merged_ppn (mm_ppn_t page1_ppn, mm_ppn_t page2_ppn);

static inline mm_ppn_t mm_physpage_buddy_ppn (const mm_physpage_t* page);
static inline mm_ppn_t mm_physpage_buddy_ppn_at_level (const mm_physpage_t* page, unsigned int level);

static inline const mm_physpage_t* mm_physpage_buddy (const mm_physpage_t* page);
static inline const mm_physpage_t* mm_physpage_buddy_at_level (const mm_physpage_t* page, unsigned int level);

static inline mm_ppn_t mm_physpage_parent_ppn (const mm_physpage_t* page);
static inline mm_ppn_t mm_physpage_parent_ppn_of_level (const mm_physpage_t* page, unsigned int level);

static inline const mm_physpage_t* mm_physpage_parent (const mm_physpage_t* page);
static inline const mm_physpage_t* mm_physpage_parent_of_level (const mm_physpage_t* page, unsigned int level);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
mm_physpage_pagelist_init (mm_physpage_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );

	pagelist->previous = pagelist;
	pagelist->__previous_link_State = __mm_physpage_link_State_Consistent;
	pagelist->next = pagelist;
	pagelist->__next_link_State = __mm_physpage_link_State_Consistent;

	assert ( pagelist->__link_State == __mm_physpage_link_State_Consistent );

	pagelist->__link_State = __mm_physpage_link_State_Consistent;

	pagelist->pending_op_descriptor = NULL;
	reference_counter_reset(&pagelist->refcounter);

	function_postcondition ( pagelist->__previous_link_State == __mm_physpage_link_State_Consistent );
	function_postcondition ( pagelist->__next_link_State == __mm_physpage_link_State_Consistent );
	function_postcondition ( pagelist->__link_State == __mm_physpage_link_State_Consistent );
}

static inline bool
mm_physpage_pagelist_is_empty (const mm_physpage_pagelist_t *const pagelist)
{
	function_precondition ( pagelist != NULL );
	return pagelist->next == pagelist;
}

static inline mm_physpage_pending_op_descriptor_t *
mm_physpage_read_pending_operation (const mm_physpage_pagelist_t *const pagelist)
{
	return atomic_pointer_read(&pagelist->pending_op_descriptor);
}

static inline void
mm_physpage_pagelist_add (mm_physpage_pagelist_t *const page,
								  mm_physpage_pagelist_t *const previous, mm_physpage_pagelist_t *const next)
{
	function_precondition ( page != NULL );
	function_precondition ( previous != NULL );
	function_precondition ( next != NULL );

	function_precondition ( page->next != next );
	function_precondition ( page->previous != previous );
	function_precondition ( next->previous != page );
	function_precondition ( previous->next != page );

	page->next = next;
	page->previous = previous;
	next->previous = page;
	previous->next = page;
}

static inline void
mm_physpage_pagelist_remove (mm_physpage_pagelist_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( page->previous != NULL );
	function_precondition ( page->next != NULL );

	page->previous->next = page->next;
	page->next->previous = page->previous;

	page->next = page;
	page->previous = page;
}

static inline void
mm_physpage_pageset_remove (mm_physpage_pageset_t *const page)
{
	function_precondition ( page != NULL );
	mm_physpage_pagelist_remove(&page->set);
}

static inline void
mm_physpageblock_init (mm_physpageblk_t *const pageblock)
{
	mm_physical_page_init(pageblock);
}

static inline void
mm_physpage_pageset_init (mm_physpage_pageset_t *const pageset)
{
	function_precondition ( pageset != NULL );
	mm_physpage_pagelist_init(&pageset->set);
	pageset->nr_pages = 0;
}

static inline void
mm_physpage_pageset_add_to_head (mm_physpage_pagelist_t *const page, mm_physpage_pageset_t *const pageset)
{
	function_precondition ( page != NULL );
	function_precondition ( pageset != NULL );
	mm_physpage_pagelist_add(page, &pageset->set, pageset->set.next);
	pageset->nr_pages++;
}

static inline void
mm_physpage_pageset_add_to_tail (mm_physpage_pagelist_t *const page, mm_physpage_pageset_t *const pageset)
{
	function_precondition ( page != NULL );
	function_precondition ( pageset != NULL );
	mm_physpage_pagelist_add(page, pageset->set.previous, &pageset->set);
	pageset->nr_pages++;
}

static inline void
mm_physpageset_remove_page (mm_physpage_t *const page, mm_physpage_pageset_t *const pageset)
{
	function_precondition ( pageset != NULL );
	function_precondition ( pageset->nr_pages >= mm_physpageblock_length(page) );
	pageset->nr_pages--;
	mm_physpage_pagelist_remove(&page->pagelist);
}

static inline unsigned long
mm_access_physical_page (mm_physpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( !mm_physpage_is_free(page) );
	return reference_counter_increment(mm_physpage_refcounter(page));
}

static inline unsigned long
mm_release_physical_page (mm_physpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( !mm_physpage_is_free(page) );
	return reference_counter_decrement(mm_physpage_refcounter(page));
}

static inline mm_ppn_t mm_physpage_merged_ppn (const mm_ppn_t page1_ppn, const mm_ppn_t page2_ppn)
{
	const mm_ppn_t merged_ppn = page1_ppn & page2_ppn;
	function_postcondition ( merged_ppn == page1_ppn || merged_ppn == page2_ppn );
	return merged_ppn;
}

static inline mm_ppn_t mm_physpage_buddy_ppn (const mm_physpage_t* page)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	function_precondition ( mm_physpage_block_level(page) < BITS_IN_LONG );
	return mm_physpage_ppn(page) ^ (1ul << mm_physpage_block_level(page));
}

static inline mm_ppn_t mm_physpage_buddy_ppn_at_level (const mm_physpage_t* page, const unsigned int level)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	function_precondition ( level < BITS_IN_LONG );
	return mm_physpage_ppn(page) ^ (1ul << level);
}

static inline mm_ppn_t mm_physpage_parent_ppn (const mm_physpage_t* page)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	function_precondition ( mm_physpage_block_level(page) < BITS_IN_LONG );
	return mm_physpage_ppn(page) & ~(1ul << mm_physpage_block_level(page));
}

static inline mm_ppn_t mm_physpage_parent_ppn_of_level (const mm_physpage_t* page, const unsigned int level)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	function_precondition ( level < BITS_IN_LONG );
	return mm_physpage_ppn(page) & ~(1ul << level);
}

static inline const mm_physpage_t* mm_physpage_buddy (const mm_physpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );

	const mm_physpage_t* buddy = ( mm_physpage_buddy_ppn(page) > mm_physpage_ppn(page) )
		?	page + (mm_physpage_buddy_ppn(page) - mm_physpage_ppn(page))
		:	page - (mm_physpage_ppn(page) - mm_physpage_buddy_ppn(page));

	function_postcondition ( mm_physpage_buddy_ppn(page) == mm_physpage_ppn(buddy) );

	return buddy;
}

static inline const mm_physpage_t* mm_physpage_buddy_at_level (const mm_physpage_t *const page, const unsigned int level)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );

	const mm_physpage_t* buddy = ( mm_physpage_buddy_ppn_at_level(page, level) > mm_physpage_ppn(page) )
		?	page + (mm_physpage_buddy_ppn_at_level(page, level) - mm_physpage_ppn(page))
		:	page - (mm_physpage_ppn(page) - mm_physpage_buddy_ppn_at_level(page, level));

	function_postcondition ( mm_physpage_buddy_ppn_at_level(page, level) == mm_physpage_ppn(buddy) );

	return buddy;
}

static inline const mm_physpage_t* mm_physpage_parent (const mm_physpage_t *const page)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );
	return page + ((long)mm_physpage_parent_ppn(page) - (long)mm_physpage_ppn(page));

	const mm_physpage_t* parent = ( mm_physpage_parent_ppn(page) > mm_physpage_ppn(page) )
		?	page + (mm_physpage_parent_ppn(page) - mm_physpage_ppn(page))
		:	page - (mm_physpage_ppn(page) - mm_physpage_parent_ppn(page));

	function_postcondition ( mm_physpage_parent_ppn(page) == mm_physpage_ppn(parent) );

	return parent;
}

/* The parent pageblock directly above block @level (so @level must be < nr_pgfl_block_levels - 1) */
static inline const mm_physpage_t* mm_physpage_parent_of_level (const mm_physpage_t *const page, const unsigned int level)
{
	function_precondition ( page != NULL );
	function_precondition ( mm_physpage_physmemzone(page) != NULL );

	const mm_physpage_t* parent = ( mm_physpage_parent_ppn_of_level(page, level) > mm_physpage_ppn(page) )
		?	page + (mm_physpage_parent_ppn_of_level(page, level) - mm_physpage_ppn(page))
		:	page - (mm_physpage_ppn(page) - mm_physpage_parent_ppn_of_level(page, level));

	function_postcondition ( mm_physpage_parent_ppn_of_level(page, level) == mm_physpage_ppn(parent) );

	return parent;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_physpage_pending_operation_is_completed
 * Description   : Query function to determine whether or not a pending operation @op_desc in completed.
 * Parameters    : @op_desc - The pending operation descriptor to query.
 * Return        : true if @op_desc is completed, false otherwise.
 ********************************************************************************************************/

static inline bool
mm_physpage_pending_operation_is_completed (const mm_physpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);
	function_precondition ( op_desc != NULL );
	return atomic_read(&op_desc->completed) == true;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : mm_physpage_pending_operation_is_in_progress
 * Description   : Query function to determine whether or not a pending operation @op_desc is curently
 *                 being processed.
 * Parameters    : @op_desc - The pending operation descriptor to query.
 * Return        : true if @op_desc is currently being processed, false otherwise.
 ********************************************************************************************************/

static inline bool
mm_physpage_pending_operation_is_in_progress (const mm_physpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);
	function_precondition ( op_desc != NULL );
	return atomic_read(&op_desc->in_progress) == true;
}

#ifdef DEBUG

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : debug_physpage_validate_pagelist
 * ----------------------------------------------------------------------------------------------------
 * Description   : Check the integrity of the given pagelist @pagelist.
 * Parameters    : @pagelist - The pagelist to check.
 * Return        : true  - Pagelist @pagelist is OK.
 *                 false - the pagelist @pagelist is corrupted in some way.
 ******************************************************************************************************/

static inline bool
debug_physpage_validate_pagelist (const mm_physpage_pagelist_t *const pagelist)
{
	debugv_printf_function_trace("pagelist=%p", pagelist);

	if ( unlikely ( pagelist == NULL ) )
		return false;

	if ( unlikely ( pagelist->previous == NULL || pagelist->next == NULL ) )
		return false;

	if ( unlikely ( pagelist->previous->next != pagelist ) )
		return false;

	if ( unlikely ( pagelist->next->previous != pagelist ) )
		return false;

#if 0
#ifdef DIAGNOSTICS
	const mm_physpage_pagelist_t* pagelist_cursor = pagelist->next;

	while ( pagelist_cursor != pagelist ) {

		if ( unlikely ( pagelist_cursor->previous == NULL || pagelist_cursor->next == NULL ) )
			return false;

		if ( unlikely ( pagelist_cursor->previous->next != pagelist_cursor ) )
			return false;

		if ( unlikely ( pagelist_cursor->next->previous != pagelist_cursor ) )
			return false;

		pagelist_cursor = pagelist_cursor->next;
	}
#endif /* DIAGNOSTICS */
#endif

	return true;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : debug_physpage_validate_all_pagelists
 * ----------------------------------------------------------------------------------------------------
 * Description   : Check the integrity of the of all pagelists of page @page.
 * Parameters    : @page - The page to check.
 * Return        : true  - All the pagelists of @page are OK.
 *                 false - At least one of the pagelists of @page is corrupted in some way.
 ******************************************************************************************************/

static inline bool
debug_physpage_validate_all_pagelists (const mm_physpage_t *const page)
{
	debugv_printf_function_trace("page=%p", page);

	function_precondition ( page != NULL );

	if ( unlikely ( debug_physpage_validate_pagelist(&page->freelist) ) )
		return false;

	return true;
}

static inline bool
debug_physpage_validate_pageset (const mm_physpage_pageset_t *const pageset)
{
	debugv_printf_function_trace("pageset=%p", pageset);
	function_precondition (pageset != NULL);
	return debug_physpage_validate_pagelist(&pageset->set);
}

#endif /* DEBUG */

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PHYSPAGE_H__ */
