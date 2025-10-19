
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    address_space.h                                                                 **
 **  Description: Definition of the address_space_t data type.                                    **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_ADDRESS_SPACE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_ADDRESS_SPACE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_table.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_physical_memory_zone.h>
#ifdef __arch_SUPPORT_VIRTUAL_MEMORY
#include <memory-management/mm_virtual_page_descriptor.h>
#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */
#include <system/address_region.h>
#include <library/list.h>
#include <library/containers/map.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __mm_addrspace_permissions {
	mm_addrspace_access_None			= mm_page_access_None,
	mm_addrspace_access_Readable		= mm_page_access_Readable,
	mm_addrspace_access_Readonly		= mm_page_access_Readonly,
	mm_addrspace_access_Writable		= mm_page_access_Writable,
	mm_addrspace_access_Writeonly		= mm_page_access_Writeonly,
	mm_addrspace_access_Executable	= mm_page_access_Executable,
	mm_addrspace_access_Kernel			= mm_page_access_Kernel,
	mm_addrspace_access_System			= mm_page_access_System,
	mm_addrspace_access_Driver			= mm_page_access_Driver,
	mm_addrspace_access_Userland		= mm_page_access_Userland,
} __mm_addrspace_permissions_t;

typedef union mm_addrspace_permissions { unsigned long permissions; } mm_addrspace_permissions_t;

#define __mm_ADDRSPACE_PERMISSIONS_INIT(_permissions)				{ .permissions = (_permissions), }
#define __mm_to_addrspace_permissions(_permissions)				((mm_addrspace_permissions_t) { .permissions = (_permissions), })
#define __mm_addrspace_permissions(_permissions_struct)			((_permissions_struct).permissions)

#define __mm_addrspace_permissions_permissions(_permissions_struct)							((_permissions_struct).permissions)
#define __mm_addrspace_permissions_add_permissions(_permissions_struct, _permissions)	((_permissions_struct).permissions |= (_permissions))
#define __mm_addrspace_permissions_del_permissions(_permissions_struct, _permissions)	((_permissions_struct).permissions &= ~(_permissions))
#define __mm_addrspace_permissions_has_permissions(_permissions_struct, _permissions)	((_permissions_struct).permissions & (_permissions))
#define __mm_addrspace_permissions_test_and_permissions_mask(_permissions_struct, _permissions)	((_permissions_struct).permissions & (_permissions_mask))
#define __mm_addrspace_permissions_test_or_permissions_mask(_permissions_struct, _permissions)	((_permissions_struct).permissions | (_permissions_mask))

#define __mm_addrspace_add_permissions(_addrspace, _permissions)	((_addrspace)->as_permissions.permissions |= (_permissions))
#define __mm_addrspace_del_permissions(_addrspace, _permissions)	((_addrspace)->as_permissions.permissions &= ~(_permissions))
#define __mm_addrspace_has_permissions(_addrspace, _permissions)	((_addrspace)->as_permissions.permissions & (_permissions))
#define __mm_addrspace_test_and_permissions(_addrspace, _permissions_struct)	((_addrspace)->as_permissions.permissions & (_permissions_struct).permissions)
#define __mm_addrspace_test_or_permissions(_addrspace, _permissions_struct)	((_addrspace)->as_permissions.permissions | (_permissions_struct).permissions)

#define __mm_addrspace_test_and_permissions_mask(_addrspace, _permissions_mask)	((_addrspace)->as_permissions.permissions & (_permissions_mask))
#define __mm_addrspace_test_or_permissions_mask(_addrspace, _permissions_mask)	((_addrspace)->as_permissions.permissions | (_permissions_mask))

typedef enum __mm_addrspace_attributes {
	mm_addrspace_attribute_None		 	= mm_page_attribute_None,
	mm_addrspace_attribute_Cacheable 	= mm_page_attribute_Cacheable,
	mm_addrspace_attribute_MMIO			= mm_page_attribute_MMIO,
	mm_addrspace_attribute_Protected		= mm_page_attribute_Protected,
	mm_addrspace_attribute_Private		= mm_page_attribute_Private,
	mm_addrspace_attribute_Shared			= mm_page_attribute_Shared,
	mm_addrspace_attribute_Global			= mm_page_attribute_Global,
	mm_addrspace_attribute_Uncached		= mm_page_attribute_Uncached,
	mm_addrspace_attribute_Guarded		= mm_page_attribute_Guarded,
} __mm_addrspace_attributes_t;

typedef union mm_addrspace_attributes { unsigned long attributes; } mm_addrspace_attributes_t;

#define __mm_to_addrspace_attributes(_attributes)								((mm_addrspace_attributes_t) { .attributes = (_attributes), })
#define __mm_addrspace_attributes(_attributes_struct)							((_attributes_struct).attributes)
#define __mm_ADDRSPACE_ATTRIBUTES_INIT(_attributes)							{ .attributes = (_attributes), }

#define __mm_addrspace_attributes_add_attributes(_attributes_struct, _attributes)	((_attributes_struct).attributes |= (_attributes))
#define __mm_addrspace_attributes_del_attributes(_attributes_struct, _attributes)	((_attributes_struct).attributes &= ~(_attributes))
#define __mm_addrspace_attributes_has_attributes(_attributes_struct, _attributes)	((_attributes_struct).attributes & (_attributes))
#define __mm_addrspace_attributes_test_and_attributes(_addrspace_attributes, _attributes_struct)	((_addrspace_attributes).attributes & (_attributes_struct).attributes)
#define __mm_addrspace_attributes_test_or_attributes(_addrspace_attributes, _attributes_struct)		((_addrspace_attributes).attributes | (_attributes_struct).attributes)

#define __mm_addrspace_add_attributes(_addrspace, _attributes)	((_addrspace)->as_attributes.attributes |= (_attributes))
#define __mm_addrspace_del_attributes(_addrspace, _attributes)	((_addrspace)->as_attributes.attributes &= ~(_attributes))
#define __mm_addrspace_has_attributes(_addrspace, _attributes)	((_addrspace)->as_attributes.attributes & (_attributes))
#define __mm_addrspace_test_and_attributes(_addrspace, _attributes_struct)	((_addrspace)->as_attributes.attributes & (_attributes_struct).attributes)
#define __mm_addrspace_test_or_attributes(_addrspace, _attributes_struct)	((_addrspace)->as_attributes.attributes | (_attributes_struct).attributes)

#define __mm_addrspace_attributes_add_attributes_mask(_addrspace_attributes, _attributes_mask)			((_addrspace_attributes).attributes |= (_attributes_mask))
#define __mm_addrspace_attributes_del_attributes_mask(_addrspace_attributes, _attributes_mask)			((_addrspace_attributes).attributes &= ~(_attributes_mask))
#define __mm_addrspace_attributes_has_attributes_mask(_addrspace_attributes, _attributes_mask)			((_addrspace_attributes).attributes & (_attributes_mask))
#define __mm_addrspace_attributes_test_and_attributes_mask(_addrspace_attributes, _attributes_mask)	((_addrspace_attributes).attributes & (_attributes_mask))
#define __mm_addrspace_attributes_test_or_attributes_mask(_addrspace_attributes, _attributes_mask)		((_addrspace_attributes).attributes | (_attributes_mask))

#define __mm_addrspace_to_page_attributes(_addrspace_attribs)	__mm_to_page_attributes((__mm_page_attributes_t)((__addrspace_attribs).attributes))

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

typedef struct mm_virtpage mm_virtpage_t;
typedef __mm_memzone_pagelist_t mm_addrspace_pagelist_t;

typedef struct mm_addrspace_vpgblks_freelist {
	/* List of pageblocks available [0, addrspace->nr_pgfl_block_levels). See physical_memory_zone below. */
	mm_addrspace_pagelist_t __cacheline_aligned	*	blk_pagelists;
	/* bitmap of available pageblock levels (2^level * PAGE_SIZE) */
	unsigned long													free_bitmap;	/* level is: b1 - available / b0 - not available */
	/* bitmap of available pageblock alignment boundaries */
	unsigned long													alignment_level;
} mm_addrspace_vpgblks_freelist_t;

typedef struct mm_addrspace_virtpage_freelist {
	/* List of aligned pages available [0,addrspace->nr_pgfl_alignment_levels). See physical_memory_zone below. */
	mm_addrspace_vpgblks_freelist_t __cacheline_aligned	*	align_pagelists;
	/* bitmap of available pageblock levels (2^level * PAGE_SIZE) */
	unsigned long															free_bitmap;	/* level is: b1 - available / b0 - not available */
} mm_addrspace_virtpage_freelist_t;

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

typedef __mm_memory_segment_entry_t __mm_addrspace_segment_t;
typedef __mm_memory_segments_list_t __mm_addrspace_segment_list_t;

typedef struct physical_memory_zone physical_memory_zone_t;

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

/* Physical memory zone used as a freestore for virtual pages. */
typedef physical_memory_zone_t __mm_virtual_pages_freestore_t;

typedef struct __mm_addrspace_vpgblk {
	virt_addr_t		address;
	unsigned long	length;
} __mm_addrspace_vpgblk_t;

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

/*
 * struct address_space - the global address space abstraction
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: Every address space (threads, interrupt handlers, etc.) is represented and tracked by the
 * address_space abstract type.  This is to allow bookkeeping of related address space and memory-related
 * activities such as address space and memory sharing, copy-on-write, etc. as well as keeping statistical
 * and benchmarks concerning address space uses.
 * PARAMETERS:
 * @permissions: The global (i.e. not per page or segment) access permission to the address space.
 * @attributes: The attributes associtaed with the address space.
 * @construct: Method that is called to initialize the address space.
 * @destruct: Method that is called before the memory taken by the address space is returned back to the system.
 *
 */

typedef struct address_space {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* address_space : object (address_space is an object) */

   /* address space traits
	 * ------------------------------------------------------------------------------------- */

	mm_page_table_t						as_page_tables;	/* the page tables backing this address space. */
	__mm_addrspace_segment_list_t		as_segments; 		/* the set of segments making up the address space. */

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

	mm_virtpage_pagelist_t					as_vpgblk_pagelist;
	mm_addrspace_virtpage_freelist_t	*	as_vpgblk_freelist;

	unsigned int		as_nr_vpgfl_block_levels;		/* 1 <= @nr_block_levels < NR_BLOCKSTBL_LEVELS */
	unsigned int		as_nr_vpgfl_alignment_levels;	/* 1 <= @nr_alignment_levels < NR_ALIGN_LEVELS */

	unsigned long		as_nr_pages;				/* # of virtual page descriptors currently allocated */
	unsigned long		as_nr_pageblocks;			/* # of vitrual page blocks (contiguous array of virtual memory blocks) */

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

	__arch_address_space_context_t	as_arch_addrspace_context;	/* architecture address space specifics. */

	mm_addrspace_permissions_t			as_permissions;	/* address space access control (R/W/X) */
	mm_addrspace_attributes_t			as_attributes;		/* memory attributes (e.g. caching) */

   /* address space methods
	 * ------------------------------------------------------------------------------------- */

	/* Special read and write operation handlers for address spaces that requires special
	 * read and write handling (e.g. devices with memory access side-effects.)
	 * These are NULL for the common case (load and store).
	 */
	status_t	(*	as_read)	(address_space_t* as, void* dest_addr, size_t size);
	status_t	(*	as_write) (address_space_t* as, void* dest_addr, const void* src_addr, size_t size);

} address_space_t;

#define __mm_to_addrspace(_addrspace) (upcast(address_space_t,__class_AddressSpace,(_addrspace)))
#define __mm_is_addrspace(_addrspace) (dynamic_cast(address_space_t,__class_AddressSpace,(_addrspace)) != NULL)

/*
 * structure ‘__oca_address_space_construction_arguments’ -
 *   Arguments passed to the address space constructor.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct __oca_address_space_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	const __mm_addrspace_segment_list_t		*	segments_list;
	const mm_page_table_allocator_t			*	page_table_allocator;
} __oca_address_space_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const address_space_t *const __class_AddressSpace;
/* --------------------------------------------------------------------------------------------------- */

#define mm_addrspace_name(_addrspace)				object_name(_addrspace)
#define mm_addrspace_refcounter(_addrspace)		object_reference_counter(_addrspace)
#define mm_addrspace_type(_addrspace)				object_type_of(_addrspace)
#define mm_addrspace_typename(_addrspace)			object_typename_of(_addrspace)
#define mm_addrspace_page_table(_addrspace)		(__mm_to_addrspace(_addrspace)->as_page_tables.pgtab_pointer)
#define mm_addrspace_permissions(_addrspace)		(__mm_to_addrspace(_addrspace)->as_permissions)
#define mm_addrspace_attributes(_addrspace)		(__mm_to_addrspace(_addrspace)->as_attributes)
#define mm_addrspace_segments(_addrspace)			(__mm_to_addrspace(_addrspace)->as_segments.msl_segment)
#define mm_addrspace_nr_segments(_addrspace)		(__mm_to_addrspace(_addrspace)->as_segments.msl_nr_segments)
#define mm_addrspace_read_handler(_addrspace)	(__mm_to_addrspace(_addrspace)->as_read)
#define mm_addrspace_write_handler(_addrspace)	(__mm_to_addrspace(_addrspace)->as_write)

typedef struct __mm_address_space_set_entry {
	address_space_t									*	asle_addrspace;
	list_entry_t(__mm_address_space_set_entry)	asle_entry;
} __mm_address_space_set_entry_t;

typedef struct address_spaces_set {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const address_space_t 								_baseclass_;		/* address_spaces_set : address_space */
	list_head_t(__mm_address_space_set_entry)		asl_list;

} address_spaces_set_t;

#define __mm_to_addrspace_set(_asset) (upcast(address_spaces_set_t,__class_AddressSpacesSet,(_asset)))
#define __mm_is_addrspace_set(_asset) (dynamic_cast(address_spaces_set_t,__class_AddressSpacesSet,(_asset)) != NULL)

typedef struct __oca_address_space_set_construction_arguments {
	__oca_address_space_construction_arguments_t		asca;
	address_space_t										*	addrspaces_list;
	unsigned int												nr_addrspaces;
} __oca_address_space_set_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_AddressSpacesSet;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline address_space_t * address_space_allocate
	(const memory_allocator_t* A, const mm_page_table_allocator_t* pgtblalloc, const char* name, asid_t asid,
	 const __mm_addrspace_segment_list_t* segs_list, IN void* parent OPTIONAL, IN void* cookie OPTIONAL);

static inline address_space_t * address_space_initialize
	(address_space_t* as, const mm_page_table_allocator_t* pgtblalloc, const char* name, asid_t asid,
	 const __mm_addrspace_segment_list_t* segs_list, IN void* parent OPTIONAL, IN void* cookie OPTIONAL);

static inline address_space_t * address_space_allocate2
	(const memory_allocator_t* A, const mm_page_table_allocator_t* pgtblalloc, const char* name, asid_t asid,
	 const mm_memory_segment_t** segs_tab, unsigned int nr_segs, IN void* parent OPTIONAL, IN void* cookie OPTIONAL);

static inline address_space_t * address_space_initialize2
	(address_space_t* as, const mm_page_table_allocator_t* pgtblalloc, const char* name, asid_t asid,
	 const mm_memory_segment_t** segs_tab, unsigned int nr_segs, IN void* parent OPTIONAL, IN void* cookie OPTIONAL);

static inline address_space_t * address_space_clone
	(const address_space_t* as_src, const memory_allocator_t* A, const char* name, IN void* parent OPTIONAL, IN void* cookie OPTIONAL);

static inline __mm_address_space_set_entry_t * __mm_addrspace_set_add (address_space_t *const addrspace, address_spaces_set_t *const set);
static inline void __mm_addrspace_set_remove (__mm_address_space_set_entry_t *const ase, address_spaces_set_t *const set);

static inline address_spaces_set_t *
__mm_address_spaces_set_allocate (const memory_allocator_t* A, address_space_t* asevec, unsigned int asevec_length,
											 const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline address_spaces_set_t *
__mm_address_spaces_set_initialize (address_spaces_set_t* addrspaceset, address_space_t* asevec, unsigned int asevec_length,
												const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * function name : mm_map_address_space
 * description   : map a given memory addrspace @addrspace into the virtual address space of of the address
 *                 space @addrspace.
 *********************************************************************************************************/

extern status_t mm_map_address_space (address_space_t* addrspace);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * function name : mm_unmap_address_space
 * description   : remove a given virtual address mapping of the given memory addrspace @addrspace from the address
 *                 space @addrspace.
 ****************************************************************************************************************/

extern status_t mm_unmap_address_space (address_space_t* addrspace);

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

extern status_t
	__mm_addrspace_allocate_virtpage_blocks_freelist (address_space_t *const addrspace, const memory_allocator_t *const memory_allocator,
																	  const unsigned int nr_block_levels, const unsigned int nr_alignment_levels);

static inline void mm_addrspace_add_virtpage_to_list_head (mm_virtpage_pagelist_t *const page, mm_addrspace_pagelist_t *const addrspace_pagelist);
static inline void mm_addrspace_add_virtpage_to_list_tail (mm_virtpage_pagelist_t *const page, mm_addrspace_pagelist_t *const addrspace_pagelist);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_add_pageblock(s) / _address_range / _segment
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Reserve (pre-allocate) virtual memory pageblock of @nr_pages pages starting from the page whose
 *                 virtual page number (VPN) is @vpn or starting from the virtual address @vaddr and size @size.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace   - The address space to reserve the pages from.
 *                 @vpn         - The virtual page number (VPN) of the page to start at.
 *                 @nr_pages    - The required number of virtual memory pages to reserve.
 *                 @vaddr       - The virtual address to allocate at.
 *                 @size        - The size of the virtual address space to allocate.
 *                 @start_vaddr - The virtual address to start the allocation at.
 *                 @end_vaddr   - The virtual address to end the allocation at.
 * ----------------------------------------------------------------------------------------------------------------
 * Return        : A status object.
 ******************************************************************************************************************/

extern status_t
	__mm_addrspace_virtpage_add_pageblocks (address_space_t* addrspace, mm_vpn_t base_vpn, unsigned long nr_pages, mm_virtual_pages_set_t* out_set);

static inline status_t
	__mm_addrspace_virtpage_add_address_range (address_space_t* addrspace, virt_addr_t start_vaddr, virt_addr_t end_vaddr,
															 mm_virtual_pages_set_t* out_set);

static inline status_t
	__mm_addrspace_virtpage_add_segment (address_space_t* addrspace, const mm_memory_segment_t* segment,
													 mm_virtual_pages_set_t* out_set);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_remove_pageblock(s) / _address_range / _segment
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Remove pre-reserved virtual memory pageblock of @nr_pages pages starting from the page whose
 *                 virtual page number (VPN) is @vpn or starting from the virtual address @vaddr and size @size.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @addrspace   - The address space to remove the pages from.
 *                 @base_vpn    - The virtual page number (VPN) of the page to start at.
 *                 @nr_pages    - The required number of virtual memory pages to remove.
 *                 @start_vaddr - The virtual address to start the removing from.
 *                 @end_vaddr   - The virtual address to end the removal.
 * ----------------------------------------------------------------------------------------------------------------
 * Return        : A status object.
 ******************************************************************************************************************/

extern status_t
	__mm_addrspace_virtpage_remove_pageblocks (address_space_t* addrspace, mm_vpn_t base_vpn,
															 unsigned long nr_pages, mm_virtual_pages_set_t* out_set);

static inline status_t
	__mm_addrspace_virtpage_remove_address_range (address_space_t* addrspace, virt_addr_t start_vaddr, virt_addr_t end_vaddr,
																 mm_virtual_pages_set_t* out_set);

static inline status_t
	__mm_addrspace_virtpage_remove_segment (address_space_t* addrspace, const mm_memory_segment_t* segment,
														 mm_virtual_pages_set_t* out_set);

#ifdef DEBUG
extern void __mm_addrspace_debug_validate_freelists_init (const address_space_t *const addrspace);
extern void __mm_addrspace_debug_validate_freelists (const address_space_t *const addrspace);
#endif /* DEBUG */

extern int __mm_addrspace_vpagemap_comparator (const map_key_t key1, const map_key_t key2);

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

static inline status_t address_space_add_segment (address_space_t *const as, mm_memory_segment_t *const segment);
static inline void address_space_remove_segment (address_space_t *const as, const mm_memory_segment_t *const segment);
static inline status_t address_space_add_segments_list (address_space_t *const as, const __mm_memory_segments_list_t *const segslist);
static inline void address_space_remove_segments_list (address_space_t *const as, const __mm_memory_segments_list_t *const segslist);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_allocate
 * Description   : Allocate a new address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new address_space.
 ******************************************************************************************/

static inline address_space_t *
address_space_allocate (const memory_allocator_t *const A, const mm_page_table_allocator_t *const pgtblalloc, const char* name, asid_t asid,
								const __mm_addrspace_segment_list_t* segs_list, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,pgtblalloc=%p,name=%p,asid=%lu,segs_list=%p,parent=%p,cookie=%p",
		A, pgtblalloc, name, asid, segs_list, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( segs_list != NULL );
	function_precondition ( pgtblalloc != NULL );
	function_precondition ( pgtblalloc->allocate != NULL );
	function_precondition ( pgtblalloc->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_address_space_construction_arguments_t asca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.segments_list = segs_list,
		.page_table_allocator = pgtblalloc,
	};

	address_space_t *const addrspace = new (__class_AddressSpace, A, &status, &asca);

	return ( likely ( status == SUCCESS ) ) ? addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_initialize
 * Description   : Initialize a newly allocated address_space and needed resources.
 * Notes         : Return NULL if there is not enough memory for the new address_space.
 ******************************************************************************************/

static inline address_space_t *
address_space_initialize (address_space_t *const as, const mm_page_table_allocator_t *const pgtblalloc, const char* name, asid_t asid,
								  const __mm_addrspace_segment_list_t* segs_list, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("as=%p,pgtblalloc=%p,name=%p,asid=%lu,segs_list=%p,parent=%p,cookie=%p",
		as, pgtblalloc, name, asid, segs_list, parent, cookie);

	function_precondition ( as != NULL );
	function_precondition ( segs_list != NULL );
	function_precondition ( pgtblalloc != NULL );
	function_precondition ( pgtblalloc->allocate != NULL );
	function_precondition ( pgtblalloc->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_address_space_construction_arguments_t asca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.segments_list = segs_list,
		.page_table_allocator = pgtblalloc,
	};

	address_space_t *const addrspace = init (as, __class_AddressSpace, &status, &asca);

	return ( likely ( status == SUCCESS ) ) ? addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_allocate2
 * Description   : Allocate a new address_space from a table of memory segments.
 * Notes         : Return NULL if there is not enough memory for the new address_space.
 ******************************************************************************************/

static inline address_space_t *
address_space_allocate2 (const memory_allocator_t *const A, const mm_page_table_allocator_t *const pgtblalloc, const char* name, asid_t asid,
								 const mm_memory_segment_t** segs_tab, unsigned int nr_segs, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,pgtblalloc=%p,name=%p,asid=%lu,segs_tab=%p,nr_segs=%u,parent=%p,cookie=%p",
		A, pgtblalloc, name, asid, segs_tab, nr_segs, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( pgtblalloc != NULL );
	function_precondition ( pgtblalloc->allocate != NULL );
	function_precondition ( pgtblalloc->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__mm_memory_segments_list_t *const segslist = __mm_memory_segment_mklist(segs_tab, nr_segs, A);

	if ( unlikely ( segslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_address_space_construction_arguments_t asca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.segments_list = segslist,
		.page_table_allocator = pgtblalloc,
	};

	address_space_t *const addrspace = new (__class_AddressSpace, A, &status, &asca);

	return ( likely ( status == SUCCESS ) ) ? addrspace : _MkError(status);
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : address_space_initialize2
 * Description   : Initialize a newly allocated address_space from a table of memory segments.
 * Notes         : Return NULL if there is not enough memory for the new address_space.
 ***********************************************************************************************/

static inline address_space_t *
address_space_initialize2 (address_space_t *const as, const mm_page_table_allocator_t *const pgtblalloc, const char* name, asid_t asid,
									const mm_memory_segment_t** segs_tab, unsigned int nr_segs, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("as=%p,pgtblalloc=%p,name=%p,asid=%lu,segs_tab=%p,nr_segs=%u,parent=%p,cookie=%p",
		as, pgtblalloc, name, asid, segs_tab, nr_segs, parent, cookie);

	function_precondition ( as != NULL );
	function_precondition ( pgtblalloc != NULL );
	function_precondition ( pgtblalloc->allocate != NULL );
	function_precondition ( pgtblalloc->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	const memory_allocator_t *const A = memory_allocator_of(as);
	__mm_memory_segments_list_t *const segslist = __mm_memory_segment_mklist(segs_tab, nr_segs, A);

	if ( unlikely ( segslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_address_space_construction_arguments_t asca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.segments_list = segslist,
		.page_table_allocator = pgtblalloc,
	};

	address_space_t *const addrspace = init (as, __class_AddressSpace, &status, &asca);

	return ( likely ( status == SUCCESS ) ) ? addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_clone
 * Description   : Replicate an address_space.
 * Notes         : Return NULL if there is not enough memory for the new address_space.
 ******************************************************************************************/

static inline address_space_t *
address_space_clone (const address_space_t* as_Src, const memory_allocator_t* A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("as_Src=%p,allocator=%p,name=%p,parent=%lu,cookie=%p",
		as_Src, A, name, parent, cookie);

	function_precondition ( as_Src != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	address_space_t *const addrspace = clone (as_Src, A, &status);

	upcast(object,__class_Object,addrspace)->name	= name;
	upcast(object,__class_Object,addrspace)->parent	= parent;
	upcast(object,__class_Object,addrspace)->cookie	= cookie;

	return ( likely ( status == SUCCESS ) ) ? addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_add_segment
 * Description   : Add a memory segment to an address_space.
 ******************************************************************************************/

static inline status_t
address_space_add_segment (address_space_t *const as, mm_memory_segment_t *const segment)
{
	function_precondition ( as != NULL );

	__mm_addrspace_segment_t *const segref = kmemallocate(sizeof(*segref));

	if ( unlikely ( segref == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	segref->mse_segment = segment;
	list_append(&as->as_segments.msl_segments, segref, mse_seglentry);
	as->as_segments.msl_nr_segments++;

	return SUCCESS;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_remove_segment
 * Description   : Remove a memory segment from an address_space.
 * Notes         : Does not delete the actual segment just removes it from the list of
 *                 segments of the address space.
 ******************************************************************************************/

static inline void
address_space_remove_segment (address_space_t *const as, const mm_memory_segment_t *const segment)
{
	function_precondition ( as != NULL );
	function_precondition ( segment != NULL );

	__mm_addrspace_segment_t *segiter, *segnext;

	list_foreach_safe(segiter, &as->as_segments.msl_segments, mse_seglentry, segnext)
		if ( segiter->mse_segment == segment ) {
			as->as_segments.msl_nr_segments--;
			list_remove(&as->as_segments.msl_segments, segiter, mse_seglentry);
			kmemfree(segiter);
			break;
		}
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_add_segments_list
 * Description   : Add all memory segments in segments list to an address_space.
 ******************************************************************************************/

static inline status_t
address_space_add_segments_list (address_space_t *const as, const __mm_memory_segments_list_t *const segslist)
{
	function_precondition ( as != NULL );
	function_precondition ( segslist != NULL );

	status_t status;
	__mm_memory_segment_entry_t* seg_iter;

	for_each_memory_segment(segslist, seg_iter) {
		function_precondition ( seg_iter != NULL );
		if ( unlikely ( (status = address_space_add_segment(as, seg_iter->mse_segment)) != SUCCESS ) )
			return status;
	}

	return SUCCESS;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_remove_segments_list
 * Description   : Remove a memory segment from an address_space.
 * Notes         : Does not delete the actual segment just removes it from the list of
 *                 segments of the address space.
 ******************************************************************************************/

static inline void
address_space_remove_segments_list (address_space_t *const as, const __mm_memory_segments_list_t *const segslist)
{
	function_precondition ( as != NULL );
	function_precondition ( segslist != NULL );

	__mm_addrspace_segment_t *seg_iter, *seg_next;

	list_foreach_safe(seg_iter, &as->as_segments.msl_segments, mse_seglentry, seg_next)
		for_each_memory_segment(segslist, seg_iter)
			address_space_remove_segment(as, seg_iter->mse_segment);
}

static inline const void* 	mm_address_space_type_of (const void *const address_space) { return object_type_of(address_space); }
static inline const char* 	mm_address_space_typename_of (const void *const address_space) { return object_typename_of(address_space); }

static inline bool
mm_address_space_check_access (const address_space_t * addrspace, mm_addrspace_permissions_t permissions)
{
	function_precondition ( addrspace != NULL );
	return __mm_addrspace_test_and_permissions(addrspace, permissions);
}

static inline bool
mm_address_space_check_attributes (const address_space_t * addrspace, mm_addrspace_attributes_t attributes)
{
	function_precondition ( addrspace != NULL );
	return __mm_addrspace_test_and_attributes(addrspace, attributes);
}

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_addrspace_add_page_to_list_head
 * Description   : Add a given @page to the head of addrspace's freelist @addrspace_pagelist.
 *******************************************************************************************************/

static inline void
mm_addrspace_add_virtpage_to_list_head (mm_virtpage_pagelist_t *const page, mm_addrspace_pagelist_t *const addrspace_pagelist)
{
	debug_printf_function_trace("page=%p,pagelist=%o", page, addrspace_pagelist);
	function_precondition ( page != NULL );
	function_precondition ( addrspace_pagelist != NULL );
	mm_virtpage_pagelist_add(page, &addrspace_pagelist->list, addrspace_pagelist->list.next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_addrspace_add_page_to_list_tail
 * Description   : Add a given @page to the tail of virtmemzone's freelist @addrspace_pagelist.
 *******************************************************************************************************/

static inline void
mm_addrspace_add_virtpage_to_list_tail (mm_virtpage_pagelist_t *const page, mm_addrspace_pagelist_t *const addrspace_pagelist)
{
	debug_printf_function_trace("page=%p,pagelist=%p", page, addrspace_pagelist);
	function_precondition ( page != NULL );
	function_precondition ( addrspace_pagelist != NULL );
	mm_virtpage_pagelist_add(page, addrspace_pagelist->list.previous, &addrspace_pagelist->list);
}

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_address_spaces_set_allocate
 * Description   : Allocate a new set of physical memory zones.
 *******************************************************************************************************/

static inline address_spaces_set_t *
__mm_address_spaces_set_allocate (const memory_allocator_t *const A, address_space_t* asevec, unsigned int asevec_length,
											 const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("A=%p,asevec=%p,asevec_length=%u,name=%p,parent=%p,cookie=%p",
										  A, asevec, asevec_length, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_address_space_set_construction_arguments_t assca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
		.addrspaces_list = asevec,
		.nr_addrspaces = asevec_length,
	};

	address_spaces_set_t *const ases = new (__class_AddressSpacesSet, A, &status, &assca);

	return ( likely ( status == SUCCESS ) ) ? ases : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_address_spaces_set_initialize
 * Description   : Initialize a set of physical memory zones.
 *******************************************************************************************************/

static inline address_spaces_set_t *
__mm_address_spaces_set_initialize (address_spaces_set_t* addrspaceset, address_space_t* asevec, unsigned int asevec_length,
												const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("addrspaceset=%p,asevec=%p,asevec_length=%u,name=%p,parent=%p,cookie=%p",
										  addrspaceset, asevec, asevec_length, name, parent, cookie);

	function_precondition ( addrspaceset != NULL );
	function_precondition ( name != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_address_space_set_construction_arguments_t assca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
		.addrspaces_list = asevec,
		.nr_addrspaces = asevec_length,
	};

	address_spaces_set_t *const ases = init (addrspaceset, __class_AddressSpacesSet, &status, &assca);

	return ( likely ( status == SUCCESS ) ) ? ases : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __mm_addrspace_set_add
 * Description   : Add a physical memory zone @ase to the zones set @set.
 ******************************************************************************************/

static inline __mm_address_space_set_entry_t *
__mm_addrspace_set_add (address_space_t *const addrspace, address_spaces_set_t *const set)
{
	function_precondition ( addrspace != NULL );
	function_precondition ( set != NULL );

#if 0
	enum { __addrspaceset_status_X_Set_Already_Exist	= 1 };
	define_function_error(__addrspaceset_status_X_Set_Already_Exist, "Address space reference is already exist in the set");
#endif

	__mm_address_space_set_entry_t *const entry = kmemallocate(sizeof(*entry));

	if ( unlikely ( entry == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	entry->asle_addrspace = addrspace;
	list_append(&set->asl_list, entry, asle_entry);

	return entry;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __mm_addrspace_set_remove
 * Description   : Remove a physical memory zone @ase from a zones set.
 * Notes         : Does not delete the actual segment just removes it from the list of
 *                 segments of the address space.
 ******************************************************************************************/

static inline void
__mm_addrspace_set_remove (__mm_address_space_set_entry_t *const ase, address_spaces_set_t *const set)
{
	function_precondition ( ase != NULL );
	function_precondition ( set != NULL );

	list_remove(&set->asl_list, ase, asle_entry);
	kmemfree(ase);
}

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_add_address_range
 * Description   : Reserve virtual memory pages ranging from @start_vaddr and @end_vaddr.
 ******************************************************************************************************************/

static inline status_t
__mm_addrspace_virtpage_add_address_range (address_space_t* addrspace, virt_addr_t start_vaddr, virt_addr_t end_vaddr,
														 mm_virtual_pages_set_t* out_set)
{
	debug_printf_function_trace("addrspace=%p,start_vaddr=%p,end_vaddr=%p,out_set=%p", addrspace, start_vaddr, end_vaddr, out_set);
	const unsigned long nr_pages = divide_round_up(end_vaddr - start_vaddr + 1, PAGE_SIZE);
	return __mm_addrspace_virtpage_add_pageblocks(addrspace, mm_vpn_of_virtaddr(start_vaddr), nr_pages, out_set);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_add_segment
 * Description   : Reserve virtual memory pages from the virtual boundaries of the memory segment @segment.
 ******************************************************************************************************************/

static inline status_t
__mm_addrspace_virtpage_add_segment (address_space_t* addrspace, const mm_memory_segment_t* segment,
												 mm_virtual_pages_set_t* out_set)
{
	debug_printf_function_trace("addrspace=%p,segment=%p,out_set=%p", addrspace, segment, out_set);

	const unsigned long nr_pages = divide_round_up(mm_memory_segment_size(segment), __sys_PAGE_SIZE);

	debug_printf_trace("Allocating %lu virtpage%s of memory segment ‘%s’ @%p (va=%p,pa=%pa,size=%zu) for the address space ‘%s’ (%p)... ",
							 nr_pages, (nr_pages > 1) ? "s" : "", mm_memory_segment_name(segment), segment,
							 mm_memory_segment_virtual_base_address(segment), mm_memory_segment_physical_base_address(segment),
							 mm_memory_segment_size(segment), mm_addrspace_name(addrspace), addrspace);

	return __mm_addrspace_virtpage_add_address_range(addrspace, mm_memory_segment_virtual_base_address(segment).address, nr_pages, out_set);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_remove_address_range
 * Description   : Reserve virtual memory pages ranging from @start_vaddr and @end_vaddr.
 ******************************************************************************************************************/

static inline status_t
__mm_addrspace_virtpage_remove_address_range (address_space_t* addrspace, virt_addr_t start_vaddr, virt_addr_t end_vaddr,
															 mm_virtual_pages_set_t* out_set)
{
	debug_printf_function_trace("addrspace=%p,start_vaddr=%p,end_vaddr=%p,out_set=%p", addrspace, start_vaddr, end_vaddr, out_set);
	const unsigned long nr_pages = divide_round_up(end_vaddr - start_vaddr + 1, PAGE_SIZE);
	return __mm_addrspace_virtpage_remove_pageblocks(addrspace, mm_vpn_of_virtaddr(start_vaddr), nr_pages, out_set);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __mm_addrspace_virtpage_remove_address_range
 * Description   : Reserve virtual memory pages from the virtual boundaries of the memory segment @segment.
 ******************************************************************************************************************/

static inline status_t
__mm_addrspace_virtpage_remove_segment (address_space_t* addrspace, const mm_memory_segment_t* segment,
													 mm_virtual_pages_set_t* out_set)
{
	debug_printf_function_trace("addrspace=%p,segment=%p,out_set=%p", addrspace, segment, out_set);
	return __mm_addrspace_virtpage_remove_address_range (addrspace,
		mm_memory_segment_virtual_base_address(segment).address, mm_memory_segment_virtual_end_address(segment).address,
		out_set
	);
}

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_ADDRESS_SPACE_H__ */
