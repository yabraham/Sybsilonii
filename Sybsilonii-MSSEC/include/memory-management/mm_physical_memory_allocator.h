
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_physical_memory_allocator.h                                **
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
#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/mm_physical_page_descriptor.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __physmemalloc_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the physical memory allocator alignment (__physmemalloc_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __physmemalloc_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __physmemalloc_Alignment */

#ifdef CONFIG_MM_PHYSMEMORY_ALLOCATOR_FREELIST_MAX_ORDER
/* The no. of contiguous words equal to 1U << CONFIG_MM_PHYSMEMORY_ALLOCATOR_FREELIST_MAX_ORDER */
#	define __mm_PHYSMEM_ALLOCATOR_FREELIST_MAX_ORDER	CONFIG_MM_PHYSMEMORY_ALLOCATOR_FREELIST_MAX_ORDER
#else
/* The no. of contiguous words equal to 1U << __mm_PHYSMEMALLOC_FREELIST_ORDER */
#	define __mm_PHYSMEM_ALLOCATOR_FREELIST_MAX_ORDER	20
#endif /* CONFIG_MM_PHYSMEMORY_ALLOCATOR_FREELIST_ORDER */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct physical_memory_zone		physical_memory_zone_t;
typedef struct physmemory_allocator 	physmemory_allocator_t;
typedef mm_physpage_pagelist_t			mm_physmemoryalloc_freelist_t;

/*
 * struct physmemory_allocator_t - memory management's physical memory allocator.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct physmemory_allocator {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __physmemalloc_Alignment	_baseclass_;		/* physmemory_allocator : object (physmemory_allocator is an object) */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	/* Active pageblock per-CPU for each blocklength */
	__define_static_percpu_variable(struct {
		mm_physpageblk_t	*	pageblk_pointersv[__mm_PHYSMEM_ALLOCATOR_FREELIST_MAX_ORDER + 1];
	}) pmafl_active_pageblk;

	/* Page blocks which are available for allocations */
	mm_physmemoryalloc_freelist_t		pmafl_pageblks_available[__mm_PHYSMEM_ALLOCATOR_FREELIST_MAX_ORDER + 1];
	mm_physmemoryalloc_freelist_t		pmafl_pageblks_full;			/* Page blocks which are completely full */

	physical_memory_zone_t	*	physmemzone;	/* The associated physical memory zone from which pages are allocated
															 * from and released to */

#if defined(CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS)
	/* Statistics */
	__define_static_percpu_variable(struct {
		atomic_counter_t	nr_allocated_words;				/* Total number of allocated (used) words */
		atomic_counter_t	nr_free_words;						/* Total number of free (allocatable) words */
		atomic_counter_t	nr_successful_allocations;		/* Number of times allocation requests were satisfied */
		atomic_counter_t	nr_failed_allocations;			/* Number of times requested could not be satisifed */
	}) statistics;
#endif /* CONFIG_MM_PHYSMEMORY_ALLOCATOR_COLLECT_STATISTICS */

} physmemory_allocator_t;

#define __mm_to_physmemory_allocator(_obj) (upcast(physmemory_allocator_t,__class_PhysicalMemoryAllocator,(_obj)))
#define __mm_is_physmemory_allocator(_obj) (dynamic_cast(physmemory_allocator_t,__class_PhysicalMemoryAllocator,(_obj)) != NULL)

/*
 * structure ‘__oca_physmemory_allocator_construction_arguments’ -
 *   Arguments passed to the physical memory allocator's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_physmemory_allocator_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	physical_memory_zone_t						*	physical_memory_zone;
} __oca_physmemory_allocator_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_PhysicalMemoryAllocator;
/* --------------------------------------------------------------------------------------------------- */

#define mm_physmemory_allocator_name(physmemalloc)							(object_name(physmemalloc))
#define mm_physmemory_allocator_active_pageblk(physmemalloc,cpuidx)	__mm_percpu((physmemalloc)->pmafl_active_pageblk, (cpuidx))
#define mm_physmemory_allocator_physmemzone(physmemalloc)				((physmemalloc)->physmemzone)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemory_allocator_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a physical memory allocator physical address @base_physaddr to handle a
 *                 maximum of @max_size bytes of memory.
 *******************************************************************************************************/

static inline status_t physmemory_allocator_initialize
	(physmemory_allocator_t* physmemalloc, physical_memory_zone_t* physmemzone, const char* name);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemory_allocator_create
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate and initialize a physical memotry allocator @physmemalloc named @name to
 *                 handle physical memory allocation from physical memory zone @physmemzone.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @physmemalloc - A pointer to physical memory allocator object created.
 *                 @physmemzone  - The backend physical memory zone from which physical memory will be
 *                                 allocated.
 *                 @name         - The name to assign to the physical memory allocator object.
 *******************************************************************************************************/

static inline status_t physmemory_allocator_create
	(physmemory_allocator_t* physmemalloc, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemory_allocate / physmemory_zallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the kernel's virtual memory store and
 *                 clear its content to zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @physmemalloc - The physical memory allocator to satisfy the request.
 *                 @size         - The required size of the memory.
 *                 @alignment    - The required alignment of the memory block.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* physmemory_allocate (physmemory_allocator_t* physmemalloc, size_t size, unsigned int alignment);
static inline void* physmemory_zallocate (physmemory_allocator_t* physmemalloc, size_t size, unsigned int alignment);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemory_reallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 physmemory_allocate or physmemory_zallocate.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @physmemalloc - The physical memory allocator to satisfy the request.
 *                 @p            - The memory of which size is to be changed.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @alignment    - The required alignment of the memory block.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 *******************************************************************************************************/

extern void* physmemory_reallocate (physmemory_allocator_t* physmemalloc, void* p, size_t new_size, unsigned int alignment);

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
 * -----------------------------------------------------------------------------------------------------
 * Notes         :
 *******************************************************************************************************/

extern void physmemory_free (physmemory_allocator_t* physmemalloc, void* p);

#define mm_physmemalloc_pageblklist_head(_pgblklist)	mm_physpageblk_pagelist_head(_pgblklist, freelist)
#define mm_physmemalloc_pageblklist_tail(_pgblklist)	mm_physpageblk_pagelist_tail(_pgblklist, freelist)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
physmemory_allocator_initialize (physmemory_allocator_t *const physmemalloc, physical_memory_zone_t *const physmemzone,
											const char *const name)
{
	debug_printf_function_trace("physmemalloc=%p,physmemzone=%p,name=%p", physmemalloc, physmemzone, name);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( physmemzone != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physmemory_allocator_construction_arguments_t pmaca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
	};

	return likely ( init (physmemalloc, __class_PhysicalMemoryAllocator, &status, &pmaca) != NULL ) ? SUCCESS : status;
}

static inline status_t
physmemory_allocator_create (physmemory_allocator_t *const physmemalloc, physical_memory_zone_t *const physmemzone,
									  const memory_allocator_t* A, const char *const name)
{
	debug_printf_function_trace("physmemalloc=%p,physmemzone=%p,A=%p,name=%p", physmemalloc, physmemzone, A, name);

	function_precondition ( physmemalloc != NULL );
	function_precondition ( physmemzone != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physmemory_allocator_construction_arguments_t pmaca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
	};

	return likely ( new (__class_PhysicalMemoryAllocator, A, &status, &pmaca) != NULL ) ? SUCCESS : status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : physmemory_zallocate
 * ----------------------------------------------------------------------------------------------------
 * Description   : Allocate memory from the physical memory area and zero its content.
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 ******************************************************************************************************/

static inline void *
physmemory_zallocate (physmemory_allocator_t *const physmemalloc, const size_t size, const unsigned int alignment)
{
	debug_printf_function_trace("physmemalloc=%p,size=%zu,alignment=%u",
		physmemalloc, size, alignment);

	function_precondition ( size > 0 );
	function_precondition ( physmemalloc != NULL );

	void *const p = physmemory_allocate(physmemalloc, size, alignment);

	if ( unlikely ( p == NULL ) )
		return NULL;

	memset(p, 0, size);

	return p;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_ALLOCATOR_H__ */
