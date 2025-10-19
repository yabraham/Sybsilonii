
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_page_descriptor.h                                          **
 **  Description: Abstraction on the machine's memory page.                                       **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PAGE_DESCRIPTOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PAGE_DESCRIPTOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <reference_counter.h>
#include <library/bitmap.h>
#include <system/configuration.h>
#include <machine/processor.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <utilities/function_macros.h>
#include <utilities/alignment.h>
#include <compiler/optimizations.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if !defined __ASSEMBLY__

typedef struct mm_physpage mm_physpage_t;
typedef mm_physpage_t mm_page_t;

typedef enum __mm_page_link_State {
	__mm_page_link_State_Consistent		= 0,
	__mm_page_link_State_Updating			= 1,
	__mm_page_link_State_Removing			= 2,
	__mm_page_link_State_Updating_Both	= __mm_page_link_State_Updating | (__mm_page_link_State_Updating << BITS_IN_BYTE),
	__mm_page_link_State_Removing_Both	= __mm_page_link_State_Removing | (__mm_page_link_State_Removing << BITS_IN_BYTE),
} __mm_page_link_State_t;

typedef enum __mm_page_pending_op_type {
	__mm_page_pending_op_valid			= 0,
	__mm_page_pending_op_Pushing		= 1,
	__mm_page_pending_op_Picking,
	__mm_page_pending_op_Removing,
	__mm_page_pending_op_invalid,
} __mm_page_pending_op_type_t;

typedef struct __mm_memzone_pagelist __mm_memzone_pagelist_t;
typedef struct __mm_page_pagelist __mm_page_pagelist_t;

/* Identify an in-progress (i.e. pending) operation on a pagelist. */
typedef struct __mm_page_pending_op_descriptor {

	volatile int __cacheline_aligned				type;			/* The type of operation on the pagelist (see above). */
	__mm_page_pagelist_t					*const	pagelist;	/* The pagelist on which to perform this operation. */

	union {

		struct {
			__mm_page_pagelist_t			*	page;			/* The page to be added to mentioned @pagelist below. */
			__mm_memzone_pagelist_t		*	pagelist;	/* The pagelist to add this @page (above) to. */
			volatile bool						page_was_snatched;	/* The page was picked by a foreign thread. */
		} push_ctrl;

		struct {
			__mm_memzone_pagelist_t		*	pagelist;	/* The pagelist to pick a page from. */
			__mm_page_pagelist_t			*	out_page;	/* The page that has been picked from @pagelist. */
		} pick_ctrl;

		struct {
			__mm_page_pagelist_t	*	page;
			__mm_page_pagelist_t	*	new_previous, ** old_previous;
			__mm_page_pagelist_t	*	new_next, ** old_next;
		} remove_ctrl;

	} volatile;

	unsigned char	in_progress;	/* Whether or not this pending op is currently being processed. */
	unsigned char	completed;		/* Whether this pending op has been completed and committed. */
	unsigned char	stop;				/* Signal potential concurrent helper threads that this pending op is about to be discarded */

} __mm_page_pending_op_descriptor_t;

_Static_assert_struct_alignment(__mm_page_pending_op_descriptor_t, CACHE_LINE_SIZE);

typedef union __mm_page_link_State_descriptor {

	struct {
		volatile unsigned char	__previous_link_State;	/* Locking state of the previous pointer @previous above. */
		volatile unsigned char	__next_link_State;		/* Locking state of the next pointer @next above. */
	};

	volatile unsigned short	__link_State;	/* Locking state of the pagelist. */

} __mm_page_link_State_descriptor_t;

//_Static_assert ( offsetof(__mm_page_link_State_descriptor_t,__link_State) == offsetof(__mm_page_link_State_descriptor_t,__previous_link_State) );
_Static_assert ( member_sizeof(__mm_page_link_State_descriptor_t,__link_State) == 2 * member_sizeof(__mm_page_link_State_descriptor_t,__previous_link_State) );
_Static_assert ( member_sizeof(__mm_page_link_State_descriptor_t,__link_State) == 2 * member_sizeof(__mm_page_link_State_descriptor_t,__next_link_State) );

/* Reference to a list of physical pages. */
typedef struct __mm_page_pagelist {

	__mm_page_pagelist_t						*	previous;
	__mm_page_pagelist_t						*	next;
	__mm_page_pending_op_descriptor_t	*	pending_op_descriptor;	/* Operation describing the current operation registered
																						 * so that other potential threads can help to commit. */

	union {
		struct {
			unsigned char	__previous_link_State;	/* Locking state of the previous pointer @previous above. */
			unsigned char	__next_link_State;		/* Locking state of the next pointer @next above. */
		};
		unsigned short		__link_State;	/* Locking state of the pagelist. */
	};

	reference_counter_t	refcounter;		/* Reference counter recording the number of active users. */
	unsigned char			blk_level;		/* The block level -- 2exp(@level) -- of the pagelist. */
	unsigned char			align_level;	/* The alignment level of the pagelist. */

} __mm_page_pagelist_t;

//_Static_assert ( offsetof(__mm_page_pagelist_t,__link_State) == offsetof(__mm_page_pagelist_t,__previous_link_State) );
_Static_assert ( member_sizeof(__mm_page_pagelist_t,__link_State) == 2 * member_sizeof(__mm_page_pagelist_t,__previous_link_State) );
_Static_assert ( member_sizeof(__mm_page_pagelist_t,__link_State) == 2 * member_sizeof(__mm_page_pagelist_t,__next_link_State) );

typedef struct __mm_memzone_pagelist {
	__mm_page_pagelist_t			list;
	__define_static_percpu_variable ( struct {
		__mm_page_pagelist_t *	pick;
		__mm_page_pagelist_t *	push;
	}) phase;
} __mm_memzone_pagelist_t;

/* Reference to a set of pages. */
typedef struct __mm_page_pageset {
	__mm_page_pagelist_t	set;			/* Set of [mm_phys|virt]page_t pages. */
	unsigned long			nr_pages;	/* The number of pages in the set. */
} __mm_page_pageset_t;

typedef enum __mm_page_permissions {
	mm_page_access_None				= 0,
	mm_page_access_Readable			= 1,		mm_page_access_Readonly		= mm_page_access_Readable,
	mm_page_access_Writable			= 0x2,	mm_page_access_Writeonly	= mm_page_access_Writable,
	mm_page_access_Executable		= 0x4,
	mm_page_access_Kernel			= 0x10,
	mm_page_access_System			= 0x20,
	mm_page_access_Driver			= 0x40,
	mm_page_access_Userland			= 0x80,
	mm_page_access_Defaults			= mm_page_access_Readable | mm_page_access_Kernel,
} __mm_page_permissions_t;

typedef union mm_page_permissions { unsigned long permissions; } mm_page_permissions_t;

#endif /* !__ASSEMBLY__ */

#define __mm_PAGE_PERMISSIONS_INIT							((mm_page_permissions_t) { .permissions = 0, })
#define __mm_to_page_permissions(_permissions)			((mm_page_permissions_t) { .permissions = (_permissions), })
#define __mm_page_permissions(_permissions_struct)		((_permissions_struct).permissions)
#define __mm_page_default_permissions						((mm_page_permissions_t) { .permissions = mm_page_access_Defaults, })

#define __mm_page_add_permissions_mask(_permissions_struct, _permissions)			((_permissions_struct).permissions |= (_permissions))
#define __mm_page_del_permissions_mask(_permissions_struct, _permissions)			((_permissions_struct).permissions &= ~(_permissions))
#define __mm_page_has_permissions_mask(_permissions_struct, _permissions)			((_permissions_struct).permissions & (_permissions))
#define __mm_page_test_and_permissions_mask(_permissions_struct1, _permissions)	((_permissions_struct1).permissions & (_permissions))
#define __mm_page_test_or_permissions_mask(_permissions_struct1, _permissions)	((_permissions_struct1).permissions | (_permissions))

#define __mm_page_add_permissions(_permissions_struct1, _permissions_struct2)			((_permissions_struct1).permissions |= (_permissions_struct2).permissions)
#define __mm_page_del_permissions(_permissions_struct1, _permissions_struct2)			((_permissions_struct1).permissions &= ~(_permissions_struct2).permissions)
#define __mm_page_has_permissions(_permissions_struct1, _permissions_struct2)			((_permissions_struct1).permissions & (_permissions_struct2).permissions)
#define __mm_page_test_and_permissions(_permissions_struct1, _permissions_struct2)	((_permissions_struct1).permissions & (_permissions_struct2).permissions)
#define __mm_page_test_or_permissions(_permissions_struct1, _permissions_struct2)	((_permissions_struct1).permissions | (_permissions_struct2).permissions)

#if !defined __ASSEMBLY__

typedef enum __mm_page_attributes {
	mm_page_attribute_None			= 0,
	mm_page_attribute_Cacheable	= 0x1,
	mm_page_attribute_MMIO			= 0x2,
	mm_page_attribute_Protected	= 0x4,
	mm_page_attribute_Private		= 0x8,
	mm_page_attribute_Shared		= 0x10,
	mm_page_attribute_Global		= 0x20,
	mm_page_attribute_Uncached		= 0x40,
	mm_page_attribute_Guarded		= 0x80,
	mm_page_attribute_NotMapped	= 0x100,
	mm_page_attribute_Defaults		= mm_page_attribute_Cacheable | mm_page_attribute_Protected | mm_page_attribute_Shared,
} __mm_page_attributes_t;

typedef union mm_page_attributes { unsigned long attributes; } mm_page_attributes_t;

#endif /* !__ASSEMBLY__ */

#define __mm_PAGE_ATTRIBUTES_INIT						((mm_page_attributes_t) { .attributes = 0, })
#define __mm_to_page_attributes(_attributes)			((mm_page_attributes_t) { .attributes = (_attributes), })
#define __mm_page_attributes(_attributes_struct)	((_attributes_struct).attributes)
#define __mm_page_default_attributes					((mm_page_attributes_t) { .attributes = mm_page_attribute_Defaults, })

#define __mm_page_add_attributes_mask(_attributes_struct, _attributes)			((_attributes_struct).attributes |= (_attributes))
#define __mm_page_del_attributes_mask(_attributes_struct, _attributes)			((_attributes_struct).attributes &= ~(_attributes))
#define __mm_page_has_attributes_mask(_attributes_struct, _attributes)			((_attributes_struct).attributes & (_attributes))
#define __mm_page_test_and_attributes_mask(_attributes_struct1, _attributes)	((_attributes_struct1).attributes & (_attributes))
#define __mm_page_test_or_attributes_mask(_attributes_struct1, _attributes)	((_attributes_struct1).attributes | (_attributes))

#define __mm_page_add_attributes(_attributes_struct1, _attributes_struct2)			((_attributes_struct1).attributes |= (_attributes_struct2).attributes)
#define __mm_page_del_attributes(_attributes_struct1, _attributes_struct2)			((_attributes_struct1).attributes &= ~(_attributes_struct2).attributes)
#define __mm_page_has_attributes(_attributes_struct1, _attributes_struct2)			((_attributes_struct1).attributes & (_attributes_struct2).attributes)
#define __mm_page_test_and_attributes(_attributes_struct1, _attributes_struct2)	((_attributes_struct1).attributes & (_attributes_struct2).attributes)
#define __mm_page_test_or_attributes(_attributes_struct1, _attributes_struct2)	((_attributes_struct1).attributes | (_attributes_struct2).attributes)

#if !defined __ASSEMBLY__

extern bool mm_page_check_access			(const mm_page_t * page, mm_page_permissions_t permissions);
extern bool mm_page_check_attributes	(const mm_page_t * page, mm_page_attributes_t attributes);

extern bool mm_page_set_access_permissions	(mm_page_t * page, mm_page_permissions_t permissions);
extern bool mm_page_set_attributes				(mm_page_t * page, mm_page_attributes_t attributes);

#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define mm_page_physical_address(_page) 	mm_physpage_physical_address(_page)
#define mm_page_virtual_address(_page) 	mm_physpage_virtual_address(_page)

#define mm_page_physaddr(_page) 			mm_physpage_physaddr(_page)
#define mm_page_virtaddr(_page) 			mm_physpage_virtaddr(_page)
#define mm_page_vpn(_page) 				mm_physpage_vpn(_page)
#define mm_page_ppn(_page) 				mm_physpage_ppn(_page)
#define mm_page_physmemzone(_page) 		mm_physpage_physmemzone(_page)
#define mm_page_refcounter(_page) 		mm_physpage_refcounter(_page)

#define mm_page_is_in_physmemzone(_page)	mm_physpage_is_in_physmemzone(_page,_physmemzone)

#define mm_page_block_level(_page) 		mm_physpage_block_level(_page)
#define mm_page_freelist(_page) 			mm_physpage_freelist(_page)
#define mm_page_pagelist(_page) 			mm_physpage_pagelist(_page)
#define mm_page_block_index(_page) 		mm_physpage_block_index(_page)

#define mm_pageblock_blklevel(_pageblk) 		mm_physpageblock_blklevel(_pageblk)
#define mm_pageblock_freelist(_pageblk) 		mm_physpageblock_freelist(_pageblk)
#define mm_pageblock_page_index(_pageblk) 	mm_physpageblock_page_index(_pageblk)
#define mm_pageblock_pagelist(_pageblk) 		mm_physpageblock_pagelist(_pageblk)
#define mm_pageblock_refcounter(_pageblk)		mm_physpageblock_refcounter(_pageblk)

#define mm_page_is_free(_page) 			mm_physpage_is_free(_page)
#define mm_page_is_blkhead(_page) 		mm_physpage_is_blkhead(_page)
#define mm_page_is_fragmented(_page) 	mm_physpage_is_fragmented(_page)
#define mm_page_is_formatted(_page) 	mm_physpage_is_formatted(_page)
#define mm_page_is_cpulocal(_page) 		mm_physpage_is_cpulocal(_page)
#define mm_page_is_isolated(_page) 		mm_physpage_is_isolated(_page)
#define mm_page_is_valid(pg) 				mm_physpage_is_valid(pg)

#define mm_page_fragments_freebmp(_page) 		mm_physpage_fragments_freebmp(_page)
#define mm_page_cpulocal_index(_page) 			mm_physpage_cpulocal_index(_page)

#define mm_pageblock_is_free(_pageblk) 				mm_physpageblock_is_free(_pageblk)
#define mm_pageblock_is_formatted(_pageblk) 			mm_physpageblock_is_formatted(_pageblk)
#define mm_pageblock_physaddr(_pageblk) 				mm_physpageblock_physaddr(_pageblk)
#define mm_pageblock_physical_address(_pageblk) 	mm_physpageblock_physical_address(_pageblk)
#define mm_pageblock_virtaddr(_pageblk) 				mm_physpageblock_virtaddr(_pageblk)
#define mm_pageblock_virtual_address(_pageblk) 		mm_physpageblock_virtual_address(_pageblk)
#define mm_pageblock_vpn(_pageblk) 						mm_physpageblock_vpn(_pageblk)
#define mm_pageblock_ppn(_pageblk) 						mm_physpageblock_ppn(_pageblk)
#define mm_pageblock_length(_pageblk) 					mm_physpageblock_length(_pageblk)
#define mm_pageblock_nr_pages(_pageblk) 				mm_physpageblock_nr_pages(_pageblk)
#define mm_pageblock_index(_pageblk) 					mm_physpageblock_index(_pageblk)
#define mm_pageblock_size(_pageblk) 					mm_physpageblock_size(_pageblk)

/* ____________________________________________________________________________________________________________
 * Page iteration within a list */

#define for_each_page_in_pagelist_forward(_page, list, _pagelist) 							for_each_physpage_in_pagelist_forward(_page, list, _pagelist)
#define for_each_page_in_pagelist_forward_mutable(_page, _pagesav, list, _pagelist)		for_each_physpage_in_pagelist_forward_mutable(_page, _pagesav, list, _pagelist)
#define for_each_page_in_pagelist_backward(_page, list, _pagelist) 							for_each_physpage_in_pagelist_backward(_page, list, _pagelist)
#define for_each_page_in_pagelist_backward_mutable(_page, _pagesav, list, _pagelist) 	for_each_physpage_in_pagelist_backward_mutable(_page, _pagesav, list, _pagelist)
#define for_each_page_in_pagelist(_page, list, _pagelist) 										for_each_physpage_in_pagelist(_page, list, _pagelist)
#define for_each_page_in_pagelist_mutable(_page, _pagesav, list, _pagelist) 				for_each_physpage_in_pagelist_mutable(_page, _pagesav, list, _pagelist)

/* ____________________________________________________________________________________________________________
 * Pageblock iteration within a list */

#define for_each_pageblock_in_pageblklist_forward(_pgblk, list, _pgblklist) 							for_each_physpageblock_in_pageblklist_forward(_pgblk, list, _pgblklist)
#define for_each_pageblock_in_pageblklist_forward_mutable(_pgblk, _pgblksav, list, _pgblklist)	for_each_physpageblock_in_pageblklist_forward_mutable(_pgblk, _pgblksav, list, _pgblklist)
#define for_each_pageblock_in_pageblklist_backward(_pgblk, list, _pgblklist) 							for_each_physpageblock_in_pageblklist_backward(_pgblk, list, _pgblklist)
#define for_each_pageblock_in_pageblklist_backward_mutable(_pgblk, _pgblksav, list, _pgblklist) for_each_physpageblock_in_pageblklist_backward_mutable(_pgblk, _pgblksav, list, _pgblklist)
#define for_each_pageblock_in_pageblklist(_pgblk, list, _pgblklist) 										for_each_physpageblock_in_pageblklist(_pgblk, list, _pgblklist)
#define for_each_pageblock_in_pageblklist_mutable(_pgblk, _pgblksav, list, _pgblklist) 			for_each_physpageblock_in_pageblklist_mutable(_pgblk, _pgblksav, list, _pgblklist)
#define for_each_pageblock_in_freelist_forward(_pgblk, _freelist) 										for_each_physpageblock_in_freelist_forward(_pgblk, _freelist)
#define for_each_pageblock_in_freelist_forward_mutable(_pgblk, _pgblksav, _freelist) 				for_each_physpageblock_in_freelist_forward_mutable(_pgblk, _pgblksav, _freelist)
#define for_each_pageblock_in_freelist_backward(_pgblk, _freelist) 										for_each_physpageblock_in_freelist_backward(_pgblk, _freelist)
#define for_each_pageblock_in_freelist_backward_mutable(_pgblk, _pgblksav, _freelist) 				for_each_physpageblock_in_freelist_backward_mutable(_pgblk, _pgblksav, _freelist)
#define for_each_pageblock_in_freelist(_pgblk, _freelist) 													for_each_physpageblock_in_freelist(_pgblk, _freelist)
#define for_each_pageblock_in_freelist_mutable(_pgblk, _blksav, _freelist) 							for_each_physpageblock_in_freelist_mutable(_pgblk, _blksav, _freelist)

#define mm_pageset_pageof(_pgset)					mm_physpageset_pageof(_pgset)
#define mm_pageset_head_page(_pgset)				mm_physpageset_head_page(_pgset)
#define mm_pageset_tail_page(_pgset)				mm_physpageset_tail_page(_pgset)
#define mm_pageset_is_empty(_pgset)					mm_physpageset_is_empty(_pgset)
#define mm_pageset_physical_address(_pgset)		mm_physpageset_physical_address(_pgset)
#define mm_pageset_physaddr(_pgset)					mm_physpageset_physaddr(_pgset)
#define mm_pageset_virtual_address(_pgset)		mm_physpageset_virtual_address(_pgset)
#define mm_pageset_virtaddr(_pgset)					mm_physpageset_virtaddr(_pgset)
#define mm_pageset_nr_pages(_pgset)					mm_physpageset_nr_pages(_pgset)

/* ____________________________________________________________________________________________________________
 * Page iteration within a set */

#define for_each_page_in_pageset_forward(_pg, _pgset) 						for_each_physpage_in_pageset_forward(_pg, _pgset)
#define for_each_page_in_pageset_forward_mutable(_pg, _pgsav, _pgset) 	for_each_physpage_in_pageset_forward_mutable(_pg, _pgsav, _pgset)
#define for_each_page_in_pageset_backward(_pg, _pgset) 						for_each_physpage_in_pageset_backward(_pg, _pgset)
#define for_each_page_in_pageset_backward_mutable(_pg, _pgsav, _pgset) 	for_each_physpage_in_pageset_backward_mutable(_pg, _pgsav, _pgset)
#define for_each_page_in_pageset(pg, pgset) 										for_each_physpage_in_pageset(pg, pgset)
#define for_each_page_in_pageset_mutable(pg, pgsav, pgset) 					for_each_physpage_in_pageset_mutable(pg, pgsav, pgset)

/* ____________________________________________________________________________________________________________
 * Pageblock iteration with a set */

#define for_each_pageblock_in_pageblkset_forward(_pgblk, _pgblkset) 								for_each_physpageblock_in_pageblkset_forward(_pgblk, _pgblkset)
#define for_each_pageblock_in_pageblkset_forward_mutable(_pgblk, _pgblksav, _pgblkset) 	for_each_physpageblock_in_pageblkset_forward_mutable(_pgblk, _pgblksav, _pgblkset)
#define for_each_pageblock_in_pageblkset_backward(_pgblk, _pgsetblk) 							for_each_physpageblock_in_pageblkset_backward(_pgblk, _pgsetblk)
#define for_each_pageblock_in_pageblkset_backward_mutable(_pgblk, _pgblksav, _pgblkset) 	for_each_physpageblock_in_pageblkset_backward_mutable(_pgblk, _pgblksav, _pgblkset)
#define for_each_pageblock_in_pageblkset(_pgblk, _pgblkset) 										for_each_physpageblock_in_pageblkset(_pgblk, _pgblkset)
#define for_each_pageblock_in_pageblkset_mutable(_pgblk, _pgblksav, _pgblkset) 				for_each_physpageblock_in_pageblkset_mutable(_pgblk, _pgblksav, _pgblkset)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PAGE_DESCRIPTOR_H__ */
