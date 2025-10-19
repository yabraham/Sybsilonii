
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_memory_segment.h                                           **
 **  Description: The memory segment artifact describing a virtually or physically contiguous     **
 **               region of memory.                                                               **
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
#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_SEGMENT_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_SEGMENT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <library/list.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __mm_segment_permissions {
	mm_segment_access_None			= mm_page_access_None,
	mm_segment_access_Readable		= mm_page_access_Readable,
	mm_segment_access_Readonly		= mm_page_access_Readonly,
	mm_segment_access_Writable		= mm_page_access_Writable,
	mm_segment_access_Writeonly	= mm_page_access_Writeonly,
	mm_segment_access_Executable	= mm_page_access_Executable,
	mm_segment_access_Kernel		= mm_page_access_Kernel,
	mm_segment_access_System		= mm_page_access_System,
	mm_segment_access_Driver		= mm_page_access_Driver,
	mm_segment_access_Userland		= mm_page_access_Userland,
} __mm_segment_permissions_t;

typedef union mm_memory_segment_permissions { unsigned long permissions; } mm_memory_segment_permissions_t;

#define __mm_SEGMENT_PERMISSION_NAME(_permission)					mm_segment_access_ ## _permission
#define __mm_SEGMENT_PERMISSIONS_INIT(_permissions)				{ .permissions = (_permissions), }
#define __mm_to_memory_segment_permissions(_permissions)			((mm_memory_segment_permissions_t) { .permissions = (_permissions), })
#define __mm_memory_segment_permissions(_permissions_struct)	((_permissions_struct).permissions)

#if 1

/* Use as the macros below: __mm_SEGMENT_PERMISSIONS_x(Readable, Writeable, Executable, ...) */

#define __mm_SEGMENT_PERMISSIONS_0(_permission0, ...)
#define __mm_SEGMENT_PERMISSIONS_1(_permission1) __mm_SEGMENT_PERMISSION_NAME(_permission1)
#define __mm_SEGMENT_PERMISSIONS_2(_permission1, _permission2)										\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_1(_permission2)

#define __mm_SEGMENT_PERMISSIONS_3(_permission1, _permission2, _permission3) 										\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_2(_permission2, _permission3)

#define __mm_SEGMENT_PERMISSIONS_4(_permission1, _permission2, _permission3, _permission4)									\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_3(_permission2, _permission3, _permission4)

#define __mm_SEGMENT_PERMISSIONS_5(_permission1, _permission2, _permission3, _permission4, _permission5)										\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_4(_permission2, _permission3, _permission4, _permission5)

#define __mm_SEGMENT_PERMISSIONS_6(_permission1, _permission2, _permission3, _permission4, _permission5, _permission6)										\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_5(_permission2, _permission3, _permission4, _permission5, _permission6)

#define __mm_SEGMENT_PERMISSIONS_7(_permission1, _permission2, _permission3, _permission4, _permission5, _permission6, _permission7)									\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_6(_permission2, _permission3, _permission4, _permission5, _permission6, _permission7)

#define __mm_SEGMENT_PERMISSIONS_8(_permission1, _permission2, _permission3, _permission4, _permission5, _permission6, _permission7, _permission8)										\
	__mm_SEGMENT_PERMISSION_NAME(_permission1) | __mm_SEGMENT_PERMISSIONS_7(_permission2, _permission3, _permission4, _permission5, _permission6, _permission7, _permission8)

#else

/* Use as the macros below: __mm_SEGMENT_PERMISSIONS_x(Readable, Writeable, Executable, ...)
 * or: __mm_SEGMENT_PERMISSIONS_n(<NUM>, Readable, Writeable, Executable (list of <NUM> access permissions)
 */

#define __mm_SEGMENT_PERMISSIONS_0(_permissions, ...)
#define __mm_SEGMENT_PERMISSIONS_1(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions)
#define __mm_SEGMENT_PERMISSIONS_2(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_1(__VA_ARGS__, )
#define __mm_SEGMENT_PERMISSIONS_3(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_2(__VA_ARGS__)
#define __mm_SEGMENT_PERMISSIONS_4(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_3(__VA_ARGS__)
#define __mm_SEGMENT_PERMISSIONS_5(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_4(__VA_ARGS__)
#define __mm_SEGMENT_PERMISSIONS_6(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_5(__VA_ARGS__)
#define __mm_SEGMENT_PERMISSIONS_7(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_6(__VA_ARGS__)
#define __mm_SEGMENT_PERMISSIONS_8(_permissions, ...)	__mm_SEGMENT_PERMISSION_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_7(__VA_ARGS__)
#define __mm_SEGMENT_PERMISSIONS_n(nr, _permissions, ...)	__mm_SEGMENT_PERMISSIONS_NAME(_permissions) | __mm_SEGMENT_PERMISSIONS_NAME ## _nr __VA_ARGS__

#endif

#define __mm_segment_add_permissions_mask(_segment, _permissions_mask)			((_segment)->seg_permissions.permissions |= (_permissions_mask))
#define __mm_segment_del_permissions_mask(_segment, _permissions_mask)			((_segment)->seg_permissions.permissions &= ~(_permissions_mask))
#define __mm_segment_has_permissions_mask(_segment, _permissions_mask)			((_segment)->seg_permissions.permissions & (_permissions_mask))
#define __mm_segment_test_and_permissions_mask(_segment, _permissions_mask)	((_segment)->seg_permissions.permissions & (_permissions_mask))
#define __mm_segment_test_or_permissions_mask(_segment, _permissions_mask)		((_segment)->seg_permissions.permissions | (_permissions_mask))

#define __mm_segment_permissions_add_permissions_mask(_segment_permissions, _permissions_mask)			((_segment_permissions).permissions |= (_permissions_mask))
#define __mm_segment_permissions_del_permissions_mask(_segment_permissions, _permissions_mask)			((_segment_permissions).permissions &= ~(_permissions_mask))
#define __mm_segment_permissions_has_permissions_mask(_segment_permissions, _permissions_mask)			((_segment_permissions).permissions & (_permissions_mask))
#define __mm_segment_permissions_test_and_permissions_mask(_segment_permissions, _permissions_mask)	((_segment_permissions).permissions & (_permissions_mask))
#define __mm_segment_permissions_test_or_permissions_mask(_segment_permissions, _permissions_mask)		((_segment_permissions).permissions | (_permissions_mask))

#define __mm_segment_add_permissions(_segment, _permissions_struct)			((_segment)->seg_permissions.permissions |= (_permissions_struct).permissions)
#define __mm_segment_del_permissions(_segment, _permissions_struct)			((_segment)->seg_permissions.permissions &= ~(_permissions_struct).permissions)
#define __mm_segment_has_permissions(_segment, _permissions_struct)			((_segment)->seg_permissions.permissions & (_permissions_struct).permissions)
#define __mm_segment_test_and_permissions(_segment, _permissions_struct)	((_segment)->seg_permissions.permissions & (_permissions_struct).permissions)
#define __mm_segment_test_or_permissions(_segment, _permissions_struct)		((_segment)->seg_permissions.permissions | (_permissions_struct).permissions)

#define __mm_segment_permissions_add_permissions(_segment_permissions, _permissions_struct)			((_segment_permissions).permissions |= (_permissions_struct).permissions)
#define __mm_segment_permissions_del_permissions(_segment_permissions, _permissions_struct)			((_segment_permissions).permissions &= ~(_permissions_struct).permissions)
#define __mm_segment_permissions_has_permissions(_segment_permissions, _permissions_struct)			((_segment_permissions).permissions & (_permissions_struct).permissions)
#define __mm_segment_permissions_test_and_permissions(_segment_permissions, _permissions_struct)	((_segment_permissions).permissions & (_permissions_struct).permissions)
#define __mm_segment_permissions_test_or_permissions(_segment_permissions, _permissions_struct)		((_segment_permissions).permissions | (_permissions_struct).permissions)

#define __mm_segment_to_page_permissions(_segperms)	__mm_to_page_permissions((__mm_page_permissions_t)((_segperms).permissions))

typedef enum __mm_segment_attributes {
	mm_segment_attribute_None		 	= mm_page_attribute_None,
	mm_segment_attribute_NotMapped	= mm_page_attribute_None,
	mm_segment_attribute_Cacheable 	= mm_page_attribute_Cacheable,
	mm_segment_attribute_MMIO			= mm_page_attribute_MMIO,
	mm_segment_attribute_Protected	= mm_page_attribute_Protected,
	mm_segment_attribute_Private		= mm_page_attribute_Private,
	mm_segment_attribute_Shared		= mm_page_attribute_Shared,
	mm_segment_attribute_Uncached		= mm_page_attribute_Uncached,
} __mm_segment_attributes_t;

typedef union mm_memory_segment_attributes { unsigned long attributes; } mm_memory_segment_attributes_t;

#define __mm_SEGMENT_ATTRIBUTE_NAME(_attribute)					mm_segment_attribute_ ## _attribute
#define __mm_SEGMENT_ATTRIBUTES_INIT(_attributes)				{ .attributes = (_attributes), }
#define __mm_to_memory_segment_attributes(_attributes)		((mm_memory_segment_attributes_t) { .attributes = (_attributes), })
#define __mm_memory_segment_attributes(_attributes_struct)	((_attributes_struct).attributes)

#if 1

/* Use the macros below as follows: __mm_SEGMENT_ATTRIBUTES_x(Cacheable, MMIO, Protected, ...) */

#define __mm_SEGMENT_ATTRIBUTES_0(_attribute0, ...)
#define __mm_SEGMENT_ATTRIBUTES_1(_attribute1) __mm_SEGMENT_ATTRIBUTE_NAME(_attribute1)
#define __mm_SEGMENT_ATTRIBUTES_2(_attribute1, _attribute2)	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_1(_attribute2)

#define __mm_SEGMENT_ATTRIBUTES_3(_attribute1, _attribute2, _attribute3) 										\
	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_2(_attribute2, _attribute3)

#define __mm_SEGMENT_ATTRIBUTES_4(_attribute1, _attribute2, _attribute3, _attribute4)									\
	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_3(_attribute2, _attribute3, _attribute4)

#define __mm_SEGMENT_ATTRIBUTES_5(_attribute1, _attribute2, _attribute3, _attribute4, _attribute5)										\
	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_4(_attribute2, _attribute3, _attribute4, _attribute5)

#define __mm_SEGMENT_ATTRIBUTES_6(_attribute1, _attribute2, _attribute3, _attribute4, _attribute5, _attribute6)										\
	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_5(_attribute2, _attribute3, _attribute4, _attribute5, _attribute6)

#define __mm_SEGMENT_ATTRIBUTES_7(_attribute1, _attribute2, _attribute3, _attribute4, _attribute5, _attribute6, _attribute7)									\
	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_6(_attribute2, _attribute3, _attribute4, _attribute5, _attribute6, _attribute7)

#define __mm_SEGMENT_ATTRIBUTES_8(_attribute1, _attribute2, _attribute3, _attribute4, _attribute5, _attribute6, _attribute7, _attribute8)										\
	__mm_SEGMENT_ATTRIBUTE_NAME(_attribute1) | __mm_SEGMENT_ATTRIBUTES_7(_attribute2, _attribute3, _attribute4, _attribute5, _attribute6, _attribute7, _attribute8)

#else

/* Use the macros below as follows: __mm_SEGMENT_ATTRIBUTES_x(Cacheable, MMIO, Protected, ...)
 * or: __mm_SEGMENT_ATTRIBUTES_n(<NUM>, Cacheable, MMIO, Protected (list of <NUM> attributes)
 */

#define __mm_SEGMENT_ATTRIBUTES_0(_attributes, ...)
#define __mm_SEGMENT_ATTRIBUTES_1(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes)
#define __mm_SEGMENT_ATTRIBUTES_2(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_1(__VA_ARGS__, )
#define __mm_SEGMENT_ATTRIBUTES_3(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_2(__VA_ARGS__)
#define __mm_SEGMENT_ATTRIBUTES_4(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_3(__VA_ARGS__)
#define __mm_SEGMENT_ATTRIBUTES_5(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_4(__VA_ARGS__)
#define __mm_SEGMENT_ATTRIBUTES_6(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_5(__VA_ARGS__)
#define __mm_SEGMENT_ATTRIBUTES_7(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_6(__VA_ARGS__)
#define __mm_SEGMENT_ATTRIBUTES_8(_attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_7(__VA_ARGS__)
#define __mm_SEGMENT_ATTRIBUTES_n(nr, _attributes, ...)	__mm_SEGMENT_ATTRIBUTE_NAME(_attributes) | __mm_SEGMENT_ATTRIBUTES_ ## _nr __VA_ARGS__

#endif

#define __mm_segment_add_attributes_mask(_segment, _attributes_mask)			((_segment)->seg_attributes.attributes |= (_attributes_mask))
#define __mm_segment_del_attributes_mask(_segment, _attributes_mask)			((_segment)->seg_attributes.attributes &= ~(_attributes_mask))
#define __mm_segment_has_attributes_mask(_segment, _attributes_mask)			((_segment)->seg_attributes.attributes & (_attributes_mask))
#define __mm_segment_test_and_attributes_mask(_segment, _attributes_mask)	((_segment)->seg_attributes.attributes & (_attributes_mask))
#define __mm_segment_test_or_attributes_mask(_segment, _attributes_mask)	((_segment)->seg_attributes.attributes | (_attributes_mask))

#define __mm_segment_attributes_add_attributes_mask(_segment_attributes, _attributes_mask)		((_segment_attributes).attributes |= (_attributes_mask))
#define __mm_segment_attributes_del_attributes_mask(_segment_attributes, _attributes_mask)		((_segment_attributes).attributes &= ~(_attributes_mask))
#define __mm_segment_attributes_has_attributes_mask(_segment_attributes, _attributes_mask)		((_segment_attributes).attributes & (_attributes_mask))
#define __mm_segment_attributes_test_and_attributes_mask(_segment_attributes, _attributes_mask)	((_segment_attributes).attributes & (_attributes_mask))
#define __mm_segment_attributes_test_or_attributes_mask(_segment_attributes, _attributes_mask)	((_segment_attributes).attributes | (_attributes_mask))

#define __mm_segment_add_attributes(_segment, _attributes_struct)			((_segment)->seg_attributes.attributes |= (_attributes_struct).attributes)
#define __mm_segment_del_attributes(_segment, _attributes_struct)			((_segment)->seg_attributes.attributes &= ~(_attributes_struct).attributes)
#define __mm_segment_has_attributes(_segment, _attributes_struct)			((_segment)->seg_attributes.attributes & (_attributes_struct).attributes)
#define __mm_segment_test_and_attributes(_segment, _attributes_struct)	((_segment)->seg_attributes.attributes & (_attributes_struct).attributes)
#define __mm_segment_test_or_attributes(_segment, _attributes_struct)	((_segment)->seg_attributes.attributes | (_attributes_struct).attributes)

#define __mm_segment_attributes_add_attributes(_segment_attributes, _attributes_struct)		((_segment_attributes).attributes |= (_attributes_struct).attributes)
#define __mm_segment_attributes_del_attributes(_segment_attributes, _attributes_struct)		((_segment_attributes).attributes &= ~(_attributes_struct).attributes)
#define __mm_segment_attributes_has_attributes(_segment_attributes, _attributes_struct)		((_segment_attributes).attributes & (_attributes_struct).attributes)
#define __mm_segment_attributes_test_and_attributes(_segment_attributes, _attributes_struct)	((_segment_attributes).attributes & (_attributes_struct).attributes)
#define __mm_segment_attributes_test_or_attributes(_segment_attributes, _attributes_struct)	((_segment_attributes).attributes | (_attributes_struct).attributes)

#define __mm_segment_to_page_attributes(_segattribs)	__mm_to_page_attributes((__mm_page_attributes_t)((_segattribs).attributes))

typedef struct mm_memory_segment mm_memory_segment_t;
typedef struct mm_virtpage	mm_virtpage_t;

/*
 * struct mm_segment - memory management's memory segment abstraction
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: Page segment is a subdivision of the machine page allowing finer
 * allocation of memory over the machine pages. Each segment status (allocated/freed) is kept
 * as part of its (mm_physpage_t) page metadata.
 *
 */

typedef struct mm_memory_segment {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* mm_memory_segment : object (mm_memory_segment is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	struct {
		struct { compound_virtual_address_t		base,	end; } virtual;
		struct { compound_physical_address_t	base,	end; } physical;
		struct { compound_device_address_t		base,	end; } device;
		struct { compound_bus_address_t			base,	end; } bus;
		struct { compound_dma_address_t			base, end; } DMA;
	} seg_address;

	unsigned long seg_size;
	unsigned long seg_alignment;

	physical_memory_zone_t	*	physmemzone;
	mm_physpage_t				*  backend_pageblock_descriptor;
	mm_virtpage_t				*  backend_virtpage_descriptor;
	void							*	backend_memory;

	const memory_allocator_t	*	memory_allocator;

	mm_memory_segment_permissions_t	seg_permissions;		/* Segment access control (R/W/X) */
	mm_memory_segment_attributes_t	seg_attributes;		/* Cache and memory access attributes */

} mm_memory_segment_t;

#define __mm_to_memory_segment(_segment) (upcast(mm_memory_segment_t,__class_MemorySegment,(_segment)))
#define __mm_is_memory_segment(_segment) (dynamic_cast(mm_memory_segment_t,__class_MemorySegment,(_segment)) != NULL)

/*
 * structure ‘__oca_memory_segment_construction_arguments_t’ -
 *   Arguments passed to the memory segment constructor or initializer.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct __oca_memory_segment_construction_arguments {

	__oca_object_construction_arguments_t	oca;

	physical_memory_zone_t	*	physmemzone;

	const memory_allocator_t 	*	memory_allocator;

	unsigned long	seg_size;
	unsigned long	seg_alignment;

	mm_memory_segment_permissions_t	permissions;
	mm_memory_segment_attributes_t	attributes;

} __oca_memory_segment_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const mm_memory_segment_t *const __class_MemorySegment;
/* --------------------------------------------------------------------------------------------------- */

static inline const void* 	mm_memory_segment_type_of (const void* memory_segment);
static inline const char* 	mm_memory_segment_typename_of (const void* memory_segment);

#define mm_memory_segment_name(_segment)							(object_name(_segment))
#define mm_memory_segment_refcounter(_segment)					(object_reference_counter(_segment))
#define mm_memory_segment_type(_segment)							mm_memory_segment_type_of(_segment)
#define mm_memory_segment_typename(_segment)						mm_memory_segment_typename_of(_segment)
#define mm_memory_segment_size(_segment)							(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->seg_size)
#define mm_memory_segment_alignment(_segment)					(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->seg_alignment)
#define mm_memory_segment_physmemzone(_segment)					(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->physmemzone)
#define mm_memory_segment_mem_allocator(_segment)				(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->memory_allocator)
#define mm_memory_segment_backend_memory(_segment)				(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->backend_memory)
#define mm_memory_segment_backend_pageblock(_segment)			(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->backend_pageblock_descriptor)
#define mm_memory_segment_permissions(_segment)					(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->permissions)
#define mm_memory_segment_attributes(_segment)					(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->attributes)
#define mm_memory_segment_next_segment(_segment)				(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->seg_next)
#define mm_memory_segment_previous_segment(_segment)			(upcast(mm_memory_segment_t,__class_MemorySegment,_segment)->seg_previous)
#define mm_memory_segment_physical_base_address(_segment)	((upcast(mm_memory_segment_t,__class_MemorySegment,_segment))->seg_address.physical.base)
#define mm_memory_segment_physical_end_address(_segment)		((upcast(mm_memory_segment_t,__class_MemorySegment,_segment))->seg_address.physical.end)
#define mm_memory_segment_virtual_base_address(_segment)		((upcast(mm_memory_segment_t,__class_MemorySegment,_segment))->seg_address.virtual.base)
#define mm_memory_segment_virtual_end_address(_segment)		((upcast(mm_memory_segment_t,__class_MemorySegment,_segment))->seg_address.virtual.end)

typedef struct __mm_memory_segment_entry {
	mm_memory_segment_t								*	mse_segment;
	list_entry_t(__mm_memory_segment_entry)		mse_seglentry;
} __mm_memory_segment_entry_t;

typedef struct __mm_memory_segment_list {
	list_head_t(__mm_memory_segment_entry)	msl_segments;
	unsigned int									msl_nr_segments;
} __mm_memory_segments_list_t;

static inline void mm_memory_segments_list_init (__mm_memory_segments_list_t* segslist);
static inline bool mm_memory_segments_list_is_empty (const __mm_memory_segments_list_t* segslist);
static inline void mm_memory_segment_add_to_list (__mm_memory_segments_list_t* list, __mm_memory_segment_entry_t* segment);
static inline void mm_memory_segment_remove_from_list (__mm_memory_segments_list_t* list, __mm_memory_segment_entry_t* segment);

#define for_each_memory_segment(_segslist, _seg_entry)						\
	list_foreach(_seg_entry, &(_segslist)->msl_segments, mse_seglentry)

#define for_each_memory_segment_safe(_segslist, _seg_entry, _seg_next)						\
	list_foreach_safe(_seg_entry, &(_segslist)->msl_segments, mse_seglentry, _seg_next)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline mm_memory_segment_t * mm_memory_segment_allocate
	(physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name, unsigned long seg_size, unsigned long seg_alignment,
	 mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes);

static inline mm_memory_segment_t * mm_memory_segment_initialize
	(mm_memory_segment_t* memseg, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name,
	 unsigned long seg_size, unsigned long seg_alignment, mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes);

static inline void mm_memory_segment_free (mm_memory_segment_t* memseg);
static inline void mm_memory_segment_deinit (mm_memory_segment_t* memseg);

static inline bool mm_memory_segment_check_access		(const mm_memory_segment_t * memory_segment, mm_memory_segment_permissions_t permissions);
static inline bool mm_memory_segment_check_attributes	(const mm_memory_segment_t * memory_segment, mm_memory_segment_attributes_t attributes);

static inline __mm_memory_segments_list_t * __mm_memory_segment_mklist
	(const mm_memory_segment_t** segs_tab, unsigned int nr_segs, const memory_allocator_t* A);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * function name : mm_map_memory_segment
 * description   : map a given memory segment @segment into the virtual address space of of the address
 *                 space @addrspace.
 *********************************************************************************************************/

extern status_t mm_map_memory_segment (mm_memory_segment_t* segment, address_space_t* addrspace);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * function name : mm_unmap_memory_segment
 * description   : remove a given virtual address mapping of the given memory segment @segment from the address
 *                 space @addrspace.
 ****************************************************************************************************************/

extern status_t mm_unmap_memory_segment (mm_memory_segment_t* segment, address_space_t* addrspace);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * function name : mm_map_memory_segment_into_page_table
 * description   : this is the same as `mm_map_memory_segment' but installs the mapping into a specific page
 *                 table @page_table instead of into an address space.
 ***************************************************************************************************************/

extern status_t mm_map_memory_segment_into_page_table (mm_memory_segment_t* segment, mm_page_table_t* page_table);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * function name : mm_unmap_memory_segment_from_page_table
 * description   : this is the same as `mm_unmap_memory_segment' but removes the mapping from a specific page
 *                 table @page_table instead of from an address space.
 ***************************************************************************************************************/

extern status_t mm_unmap_memory_segment_from_page_table (mm_memory_segment_t* segment, mm_page_table_t* page_table);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * function name : mm_map_memory_segments_list
 * description   : map a given memory segment @segment into the virtual address space of of the address
 *                 space @addrspace.
 *********************************************************************************************************/

extern status_t mm_map_memory_segments_list (__mm_memory_segments_list_t* segments_list, address_space_t* addrspace);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * function name : mm_unmap_memory_segments_list
 * description   : remove a given virtual address mapping of the given memory segment @segment from the address
 *                 space @addrspace.
 ****************************************************************************************************************/

extern status_t mm_unmap_memory_segments_list (__mm_memory_segments_list_t* segments_list, address_space_t* addrspace);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * function name : mm_map_memory_segments_list_into_page_table
 * description   : this is the same as `mm_map_memory_segment' but installs the mapping into a specific page
 *                 table @page_table instead of into an address space.
 ***************************************************************************************************************/

extern status_t mm_map_memory_segments_list_into_page_table (__mm_memory_segments_list_t* segments_list, mm_page_table_t* page_table);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * function name : mm_unmap_memory_segments_list_from_page_table
 * description   : this is the same as `mm_unmap_memory_segment' but removes the mapping from a specific page
 *                 table @page_table instead of from an address space.
 ***************************************************************************************************************/

extern status_t mm_unmap_memory_segments_list_from_page_table (__mm_memory_segments_list_t* segments_list, mm_page_table_t* page_table);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                      _    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Memory segments public function definitions (public) ░░░▒▒▓█  |                     //
 //  V                                                                        V   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mm_memory_segment_allocate
 * Description   : Allocate a new memory segment of size @seg_size with the given virtual address base @seg_base.
 ******************************************************************************************************************/

static inline mm_memory_segment_t *
mm_memory_segment_allocate (physical_memory_zone_t* physmemzone,	const memory_allocator_t* A, const char* name,
									 unsigned long seg_size, unsigned long seg_alignment, mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes)
{
	debug_printf_function_trace("physmemzone=%p,allocator=%p,name=%p,seg_size=%lu,seg_alignment=%p,permissions=0x%lx,attributes=0x%lx",
		physmemzone, A, name, seg_size, seg_alignment, permissions, attributes);

	function_precondition ( physmemzone != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( seg_size > 0 );
	function_precondition ( seg_alignment > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_segment_construction_arguments_t msca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physmemzone		= physmemzone,
		.memory_allocator	= A,
		.seg_size			= seg_size,
		.seg_alignment		= seg_alignment,
		.permissions		= permissions,
		.attributes			= attributes,
	};

	mm_memory_segment_t *const memseg = new (__class_MemorySegment, A, &status, &msca);

	return ( likely ( memseg != NULL && status == SUCCESS ) ) ? memseg : _MkError(status);
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : mm_memory_segment_initialize
 * Description   : Initialize a memory segment @memseg over the given physical address and map it to.
 **************************************************************************************************************/

static inline mm_memory_segment_t *
mm_memory_segment_initialize (mm_memory_segment_t* memseg, physical_memory_zone_t* physmemzone,	const memory_allocator_t* A,
										const char* name, unsigned long seg_size, unsigned long seg_alignment,
										mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes)
{
	debug_printf_function_trace("memseg=%p,physmemzone=%p,allocator=%p,name=%p,seg_size=%lu,seg_alignment=%lu,permissions=0x%lx,attributes=0x%lx",
		memseg, physmemzone, A, name, seg_size, seg_alignment, permissions, attributes);

	function_precondition ( memseg != NULL );
	function_precondition ( seg_size > 0 );
	function_precondition ( seg_alignment > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_segment_construction_arguments_t msca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physmemzone		= physmemzone,
		.memory_allocator	= A,
		.seg_size			= seg_size,
		.seg_alignment		= seg_alignment,
		.permissions		= permissions,
		.attributes			= attributes,
	};

	mm_memory_segment_t *const _memseg = init (memseg, __class_MemorySegment, &status, &msca);

	return ( likely ( _memseg != NULL && status == SUCCESS ) ) ? _memseg : _MkError(status);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mm_memory_segment_free / mm_memory_segment_deinit
 * Description   : Free a segment and release all of its associated resources such as pages and MMU mappings.
 ******************************************************************************************************************/

extern void
mm_memory_segment_free (mm_memory_segment_t* memseg)
{
	function_precondition ( memseg != NULL );
	delete(memseg);
}

extern void
mm_memory_segment_deinit (mm_memory_segment_t* memseg)
{
	deinit(memseg);
}

static inline const void* 	mm_memory_segment_type_of (const void *const memory_segment) { return object_type_of(memory_segment); }
static inline const char* 	mm_memory_segment_typename_of (const void *const memory_segment) { return object_typename_of(memory_segment); }

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                               _           ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Segments list manipulation functions (public) ░░░▒▒▓█  |                            //
 //  V                                                                 V          ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bool
mm_memory_segment_check_access (const mm_memory_segment_t * segment, mm_memory_segment_permissions_t permissions)
{
	function_precondition ( segment != NULL );
	return __mm_segment_test_and_permissions(segment, permissions);
}

static inline bool
mm_memory_segment_check_attributes (const mm_memory_segment_t * segment, mm_memory_segment_attributes_t attributes)
{
	function_precondition ( segment != NULL );
	return __mm_segment_test_and_attributes(segment, attributes);
}

static inline void
mm_memory_segment_add_to_list (__mm_memory_segments_list_t* list, __mm_memory_segment_entry_t* segment)
{
	function_precondition ( list != NULL );
	function_precondition ( segment != NULL );
	list_append(&list->msl_segments, segment, mse_seglentry);
	list->msl_nr_segments++;
}

static inline void
mm_memory_segment_remove_from_list (__mm_memory_segments_list_t* list, __mm_memory_segment_entry_t* segment)
{
	function_precondition ( list != NULL );
	function_precondition ( segment != NULL );
	list->msl_nr_segments--;
	list_remove(&list->msl_segments, segment, mse_seglentry);
}

static inline void mm_memory_segments_list_init (__mm_memory_segments_list_t* segslist)
{
	function_precondition ( segslist != NULL );
	list_init(&segslist->msl_segments);
	segslist->msl_nr_segments = 0;
}

static inline bool mm_memory_segments_list_is_empty (const __mm_memory_segments_list_t* segslist)
{
	function_precondition ( segslist != NULL );
	return list_is_empty(&segslist->msl_segments);
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : __mm_memory_segment_mklist
 * Description   : Initialize a segment list from a table of pointers to memory segments.
 ***********************************************************************************************/

static inline __mm_memory_segments_list_t *
__mm_memory_segment_mklist (const mm_memory_segment_t** segs_tab, unsigned int nr_segs, const memory_allocator_t* A)
{
	debug_printf_function_trace("segs_tab=%p,nr_segs=%u,A=%p", segs_tab, nr_segs, A);

	function_precondition ( segs_tab != NULL );
	function_precondition ( A != NULL );

	__mm_memory_segments_list_t *const segslist = A->allocate(A, sizeof(*segslist));

	if ( unlikely ( segslist == NULL ) )
		return NULL;

	list_init(&segslist->msl_segments);

	if ( nr_segs > 0 ) {

		__mm_memory_segment_entry_t *const segentry = A->allocate(A, nr_segs * sizeof(*segentry));

		if ( unlikely ( segentry == NULL ) ) {
			A->free(A, segslist);
			return NULL;
		}

		/* Segments list init */
		for ( unsigned int seg_i = 0; seg_i < nr_segs; ++seg_i ) {
			assert ( segs_tab[seg_i] != NULL );
			segentry[seg_i].mse_segment = (void *) segs_tab[seg_i];
			list_append(&segslist->msl_segments, &segentry[seg_i], mse_seglentry);
		}

		segslist->msl_nr_segments = nr_segs;
	}

	return segslist;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_SEGMENT_H__ */
