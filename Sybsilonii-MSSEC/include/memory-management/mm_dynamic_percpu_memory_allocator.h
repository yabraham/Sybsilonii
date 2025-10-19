
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_percpu_memory_allocator.h                                  **
 **  Description: Memory allocator for CPU-local memory (aka interleaved memory allocator).       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  In multiprocessor systems accessing memory shared between the processors could be significa- **
 **  ntly more costly if the corresponding cache line is not available in that processor’s cache  **
 **  because not only the cacheline needed to be brought from main memory the cacheline can also  **
 **  bounce between the CPUs L1 caches a phenomenon known as `false sharing'.                     **
 **  The use of per-CPU memory allocator attempts to minimize these effects and even remove them  **
 **  entirely by better managing of cache lines by allowing each CPU to have its own copy of the  **
 **  memory object and allowing faster sharing between CPU-local versions of different memory     **
 **  objects.                                                                                     **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PERCPU_MEMORY_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PERCPU_MEMORY_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <cache.h>
#include <library/bitmap.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <system/configuration.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __sys_max_CPUs
#	ifdef CONFIG_SYSTEM_NR_CPUS
#		define __sys_max_CPUs CONFIG_SYSTEM_NR_CPUS
#	else
#		error ERROR: CONFIG_SYSTEM_NR_CPUS must be defined to use the per-CPU memory allocator!
#	endif /* CONFIG_SYSTEM_NR_CPUS */
#endif /* __sys_max_CPUs */

#ifndef __mm_percpu_memory_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the per-CPU memory alignment (__mm_percpu_memory_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mm_percpu_memory_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __mm_percpu_memory_Alignment */

#define __mm_PERCPU_BLOCK_PAGE_SHIFT	0
#define __mm_PERCPU_BLOCK_NR_PAGES		(1U << __mm_PERCPU_BLOCK_PAGE_SHIFT)

#define BLOCK_NR_SLICES	((__mm_PERCPU_BLOCK_NR_PAGES * __sys_PAGE_SIZE) / sizeof(mm_percpu_memory_slice_t))
#define FREE_BITMAP_LEN	(sizeof(mm_percpu_memory_block_t) / sizeof(mm_percpu_memory_slice_t))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef mm_physpage_t				mm_percpumem_chunk_desc_t;
typedef mm_physpage_pagelist_t	mm_percpumem_chunks_freelist_t;
typedef mm_physpage_pageset_t		mm_percpumem_chunkset_t;
typedef struct mm_percpu_memory_descriptor  mm_percpu_memory_descriptor_t;

static inline void* mm_percpu_memory (const mm_percpu_memory_descriptor_t *const desc, cpuidx_t cpuidx);

typedef struct mm_percpu_memory_slice {
	unsigned long data;
} mm_percpu_memory_slice_t;

typedef struct mm_percpu_memory_block {
	mm_percpu_memory_slice_t __cacheline_aligned slices[BLOCK_NR_SLICES];
} mm_percpu_memory_block_t;

typedef struct percpu_memory percpu_memory_t;

typedef struct mm_percpu_memory_chunk_header {
	declare_static_bitmap_aligned(free_slices_bitmap, FREE_BITMAP_LEN, __cacheline_aligned);	/* b1 - free, b0 - alloc'ed */
	percpu_memory_t				*	percpu_memory;
	mm_physpageblk_t				*	backend_pageblk_descriptor;
	unsigned long						nr_free_slices;
} mm_percpu_memory_chunk_header_t;

typedef struct mm_percpu_memory_chunk {
	mm_percpu_memory_chunk_header_t	__cacheline_aligned	header;
	mm_percpu_memory_block_t			__cacheline_aligned	percpu_blocks[];	/* [0, __sys_max_CPUs) */
} mm_percpu_memory_chunk_t;

#undef BLOCK_NR_SLICES
#undef FREE_BITMAP_LEN

/*
 * struct percpu_memory - Allocatable collection of per-CPU and CPU-local memory areas.
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: The per-CPU memory provides memory allocation services of fixed-size memory blocks.
 * PARAMETERS:
 * @address_space: The address space that is associated with the page.
 * @refcounter: The number of active references to the object.
 * @construct: Method that is called to initialize the page.
 * @destruct: Method that is called before the page is returned back to the system.
 */

typedef struct percpu_memory {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __mm_percpu_memory_Alignment	_baseclass_;		/* memory_pool : object (memory_pool is an object) */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	__define_static_percpu_variable(mm_percpu_memory_chunk_t*) pcpufl_active_chunk;

	physical_memory_zone_t	*	physmemzone;	/* The associated physical memory zone from which pages are allocated
															 * from and released to */

	mm_percpumem_chunks_freelist_t	pcpufl_Chunks_full;			/* Chunks with no free slices to allocate from */
	mm_percpumem_chunks_freelist_t	pcpufl_Chunks_available;	/* Chunks which have free slices */

#if defined(CONFIG_MM_MEMPOOL_COLLECT_STATISTICS)
	/* Statistics */
	__define_static_percpu_variable(struct {
		atomic_counter_t nr_allocated_slices;			/* Total number of allocated (used) slices */
		atomic_counter_t nr_free_slices;					/* Total number of free (allocatable) slices */
		atomic_counter_t nr_successful_allocations;	/* Number of times allocation requests were satisfied */
		atomic_counter_t nr_failed_allocations;		/* Number of times requested could not be satisifed */
	}) statistics;
#endif /* CONFIG_MM_MEMPOOL_COLLECT_STATISTICS */

} percpu_memory_t;

#define __mm_to_percpu_memory(_obj) (upcast(percpu_memory_t,__class_PerCPUMemory,(_obj)))
#define __mm_is_percpu_memory(_obj) (dynamic_cast(percpu_memory_t,__class_PerCPUMemory,(_obj)) != NULL)

/*
 * structure ‘__oca_mm_percpu_memory_construction_arguments’ -
 *   Arguments passed to the Per-CPU memory allocator's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_mm_percpu_memory_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	physical_memory_zone_t						*	physical_memory_zone;
} __oca_mm_percpu_memory_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_PerCPUMemory;
/* --------------------------------------------------------------------------------------------------- */

#define mm_percpu_memory_name(percpu_mem)					(object_name(percpu_mem))
#define mm_percpu_memory_backend_mempool(percpu_mem)	((percpu_mem)->backend_mempool)

typedef struct mm_percpu_memory_descriptor {
	/* The effective address for per-CPU memory at @cpu_index is: &percpu_block[@cpu_index].slice[@slice_index] */
	mm_percpu_memory_block_t	*	percpu_block;
	unsigned int						slice_index;
	unsigned int						nr_slices;
	/* The following is to allow generic percpu usage through the `__mm_percpu' and `mm_percpu' macros
	 * which uses C _Generic keyword. According to the C11 std. the compiler should not evaluate
	 * the generic type selectors but unfortunately GCC does so the following member fields, matching
	 * the member fields of a static percpu memory (`__declare_static_*' and `__define_static_*'),
	 * allow me to use _Generic because GCC sees that all of the generic type selector of the percpu
	 * macros above have these fields. (See the file `include/memory-management/mm_percpu_memory.h').
	 */
	struct {
		unsigned char					data;
	} percpu_instances[1];
} mm_percpu_memory_descriptor_t;

#define mm_pcpu_memory_pointer(_desc,_cpuidx)	(&mm_pcpu_memory((_desc),(_cpuidx)))
#define mm_is_valid_pcpu_descriptor(_desc)		((_desc).percpu_block != NULL)
#define mm_pcpu_memory_desc_initializer(_addr)	((mm_percpu_memory_descriptor_t) { .percpu_block = (_addr), })

static inline void*
mm_percpu_memory (const mm_percpu_memory_descriptor_t *const desc, cpuidx_t cpuidx)
{
	return &desc->percpu_block[cpuidx].slices[desc->slice_index];
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_create
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a memory pools cache @percpu_mem named @name that allocates defined
 *                 sized allocations from the physical memory zone @physmemzone.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mempool_desc - The description of the sizes of each memory pool in the cache.
 *                 @nr_mempool_descs - The number of descriptors pointed to by @mempool_desc.
 *******************************************************************************************************/

static inline status_t percpu_memory_create
	(percpu_memory_t* percpu_mem, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_initialize
 * Description   : Initialize a memory pools cache @percpu_mem named @name.
 *******************************************************************************************************/

static inline status_t percpu_memory_initialize
	(percpu_memory_t* percpu_mem, physical_memory_zone_t* physmemzone, const char* name);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : percpu_memory_allocate / percpu_memory_zallocate
 * ------------------------------------------------------------------------------------------------------
 * Description   : Allocate per-CPU memory -- that is a block of memory replicated n times where n is the
 *                 potential number of CPUs (CONFIG_SYSTEM_NR_CPUS) in the system -- from the kernel's
 *                 page memory store and clear its content to zero (for kmemzalloc)
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @percpu_memory - The per-CPU memory pool to allocate from.
 *                 @size          - The required size of the memory.
 *                 @alignment     - The required alignment constraints of the memory.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied.
 ********************************************************************************************************/

extern mm_percpu_memory_descriptor_t percpu_memory_allocate (percpu_memory_t* percpu_mempool, size_t size, int alignment);
static inline mm_percpu_memory_descriptor_t percpu_memory_zallocate (percpu_memory_t* percpu_mempool, size_t size, int alignment);

#if 0

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_allocate_bulk / percpu_memory_zallocate_bulk
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several elements from the memory pool @mempool and optionally clear its
 *                 content in case of percpu_memory_zallocate_bulk.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @elems_vec - An array that will receive the elements allocated from the pool.
 *                 @nrp - The number of elements to allocate.
 * Return        : An array of elements pointing to the allocated memory or NULL if the request could
 *                 not be satisfied
 *******************************************************************************************************/

extern unsigned long percpu_memory_allocate_bulk (percpu_memory_t* mempool, void ** elems_vec, unsigned long nr);
static inline unsigned long percpu_memory_zallocate_bulk (percpu_memory_t* mempool, void ** elems_vec, unsigned long nr);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_allocate_contiguous / percpu_memory_zallocate_contiguous
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several elements from the memory pool @mempool that adjacent to each other
 *                 (in other words form a contiguous block of memory).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @nr - The number of elements to allocate (total size = mempool->element_size * nr)
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* percpu_memory_allocate_contiguous (percpu_memory_t* mempool, unsigned long nr);
static inline void* percpu_memory_zallocate_contiguous (percpu_memory_t* mempool, unsigned long nr);


static inline void* mm_percpu_reference(mm_percpu_variable_t* var)
	{ return var->pointer; }
static inline void mm_percpu_put_reference(mm_percpu_variable_t* var) {}
#endif

#define for_each_chunk_in_freelist_forward(_page, _pagelist)		\
	for_each_page_in_pagelist_forward(_page, freelist, _pagelist)

#define for_each_chunk_in_freelist_forward_mutable(_page, _pagesav, _pagelist)		\
	for_each_page_in_pagelist_forward_mutable(_page, _pagesav, freelist, _pagelist)

#define for_each_chunk_in_pagelist_backward(_page, _pagelist)	\
	for_each_page_in_pagelist_backward(_page, freelist, _pagelist)

#define for_each_chunk_in_freelist_backward_mutable(_page, _pagesav, _pagelist)		\
	for_each_page_in_pagelist_backward_mutable(_page, _pagesav, freelist, _pagelist)

#define for_each_chunk_in_freelist(_page, _pagelist)		\
	for_each_chunk_in_freelist_forward(_page, _pagelist)

#define for_each_chunk_in_freelist_mutable(_page, _pagesav, _pagelist)			\
	for_each_chunk_in_freelist_forward_mutable(_page, _pagesav, _pagelist)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
percpu_memory_create (percpu_memory_t* percpu_mem, physical_memory_zone_t* physmemzone, const memory_allocator_t* A,
							 const char *const name)
{
	debug_printf_function_trace("percpu_mem=%p,physmemzone=%p,A=%p,name=%p", percpu_mem, physmemzone, A, name);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( physmemzone != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_mm_percpu_memory_construction_arguments_t pcmca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
	};

	return new (__class_PerCPUMemory, A, &status, &pcmca) != NULL ? SUCCESS : status;
}

static inline status_t
percpu_memory_initialize (percpu_memory_t *const percpu_mem, physical_memory_zone_t *const physmemzone, const char *const name)
{
	debug_printf_function_trace("percpu_mem=%p,physmemzone=%p,name=%p",
		percpu_mem, physmemzone, name);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( physmemzone != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_mm_percpu_memory_construction_arguments_t pcmca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
	};

	return init (percpu_mem, __class_PerCPUMemory, &status, &pcmca) != NULL ?  SUCCESS : status;
}

static inline mm_percpu_memory_descriptor_t
percpu_memory_zallocate (percpu_memory_t *const percpu_mem, size_t size, int alignment)
{
	debug_printf_function_trace("percpu_mem=%p,size=%zu,alignment=%d",
		percpu_mem, size, alignment);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( size > 0 );

	const mm_percpu_memory_descriptor_t desc = percpu_memory_allocate(percpu_mem, size, alignment);

	if ( likely (mm_is_valid_pcpu_descriptor(desc)) )
		memset(desc.percpu_block, 0, size);

	return desc;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PERCPU_MEMORY_ALLOCATOR_H__ */
