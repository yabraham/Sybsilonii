
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_percpu_memory_allocator.c                                  **
 **  Description: This is the implementation of the per-CPU memory allocator.                     **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <string.h>
#include <system.h>
#include <memory-management/mm_dynamic_percpu_memory_allocator.h>
#include <architecture/memory-management.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <machine/processor.h>
#include <utilities/ilog2.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if 0

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description function prototypes (private) ░░░▒▒▓█  |                           //
 //  V                                                                  V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* percpu_memory_constructor (void *const self, status_t *const status, va_list * vargs);
static void percpu_memory_destructor (void *const self);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _PerCPUMemoryClass_ = {
	.name				= "PerCPUMemoryClass",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= percpu_memory_constructor,
		.destruct	= percpu_memory_destructor,
		.size			= sizeof(percpu_memory_t),
		.alignment	= alignof(percpu_memory_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_PerCPUMemoryClass_,
	},
};

const object *const __class_PerCPUMemory = &_PerCPUMemoryClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t percpu_memory_init (percpu_memory_t* percpu_mem, physical_memory_zone_t* physmemzone);
static void percpu_memory_deinit (percpu_memory_t* percpu_mem);

static inline mm_percpu_memory_descriptor_t __mm_percpu_memory_allocate_fastpath
	(percpu_memory_t* percpu_mem, unsigned int nr_slices, int alignment, cpuidx_t cpuidx);

static inline mm_percpu_memory_descriptor_t __mm_percpu_memory_allocate_slowpath
	(percpu_memory_t* percpu_mem, unsigned int nr_slices, int alignment, cpuidx_t cpuidx);

static mm_percpu_memory_chunk_t* allocate_chunk (percpu_memory_t* percpu_mem);

static mm_percpu_memory_descriptor_t allocate_slices_from_freelist
	(mm_percpumem_chunks_freelist_t* freelist, percpu_memory_t* percpu_mem, unsigned int nr_slices, int alignment, cpuidx_t cpuidx);

static inline bool freelist_is_empty (const mm_percpumem_chunks_freelist_t* freelist);

static inline void add_chunk_to_freelist
	(mm_percpumem_chunks_freelist_t* chunk, mm_percpumem_chunks_freelist_t* previous, mm_percpumem_chunks_freelist_t* next);

static inline void add_chunk_to_freelist_head (mm_percpu_memory_chunk_t* chunk, mm_percpumem_chunks_freelist_t* freelist);
static inline void add_chunk_to_freelist_tail (mm_percpu_memory_chunk_t* chunk, mm_percpumem_chunks_freelist_t* freelist);
static inline void remove_chunk_from_freelist (mm_percpu_memory_chunk_t* chunk);
static inline void delete_chunk (mm_percpumem_chunk_desc_t* chunk);

static inline mm_percpu_memory_chunk_t* freelist_head_chunk (const mm_percpumem_chunks_freelist_t* freelist);
static inline mm_percpu_memory_chunk_t* freelist_tail_chunk (const mm_percpumem_chunks_freelist_t* freelist);
static inline bool freelist_is_empty (const mm_percpumem_chunks_freelist_t* freelist);

static inline mm_percpu_memory_chunk_t* get_chunk (const void* p, const percpu_memory_t* percpu_mem);

static inline void move_chunk_to_freelist_head (mm_percpu_memory_chunk_t* chunk, percpu_memory_t* percpu_mem);
static inline void move_chunk_to_freelist_tail (mm_percpu_memory_chunk_t* chunk, percpu_memory_t* percpu_mem);

#ifdef FUNCTION_TRACE
static inline void __debug_printf_small_chunk_bitmap (const bitmap_t* bitmap, const char* varname);
#endif /* FUNCTION_TRACE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : percpu_memory_allocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Allocate memory from a memory pool @percpu_mem.
 ******************************************************************************************************************/

extern mm_percpu_memory_descriptor_t
percpu_memory_allocate (percpu_memory_t *const percpu_mem, size_t size, int alignment)
{
	debug_printf_function_trace("percpu_mem=%p,size=%zu,alignment=%d", percpu_mem, size, alignment);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( size > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );

	const unsigned int nr_slices = divide_round_up(size, sizeof(mm_percpu_memory_slice_t));
	cpuidx_t cpuidx = __sys_current_cpu_index;	/* TODO: REMOVE */

	mm_percpu_memory_descriptor_t desc =
		__mm_percpu_memory_allocate_fastpath(percpu_mem, nr_slices, alignment, cpuidx);

	return likely (mm_is_valid_pcpu_descriptor(desc)) ? desc
				: __mm_percpu_memory_allocate_slowpath(percpu_mem, nr_slices, alignment, cpuidx);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : percpu_memory_free
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Release memory from a memory pool @percpu_mem previously allocated with percpu_memory_allocate.
 ******************************************************************************************************************/

extern void
percpu_memory_free (percpu_memory_t *const percpu_mem, void *const p)
{
	debug_printf_function_trace("percpu_mem=%p,p=%p", percpu_mem, p);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );

	if ( unlikely ( p == NULL ) )
		return;

	debug_printf_trace("Freeing the per-CPU block slice at %p of percpu_mem ‘%s’ (%p) is %p.", p, mm_percpu_memory_name(percpu_mem), percpu_mem);

#if 0
	percpu_memory_chunk_header_t *const chunk_header = get_chunk_header(p, percpu_mem);
	ON_DEBUG(const void *const old_freelist_ptr = __mm_percpu(percpu_mem->free_element_pointer, cpuidx));

	function_precondition ( chunk_header->percpu_memory == percpu_mem );
	function_precondition ( mm_page_is_valid(chunk_header->page_descriptor, percpu_mem->physmemzone) );
	function_precondition ( chunk_header->nr_free_elements < percpu_mem->chunk_elements_capacity );

	if ( likely ( chunk_header->percpu_memory->element_size >= sizeof(void*) ) ) {
		__mm_percpu_memory_element_t *const element = p;
		element->next = percpu_variable(percpu_mem->free_element_pointer);
		assert ( is_pointer_aligned_to(element, percpu_mem->element_alignment) );
		assert ( is_pointer_aligned_to(element->next, percpu_mem->element_alignment) );
	} else {
		percpu_memory_small_chunk_header_t *const small_chunk_header = (percpu_memory_small_chunk_header_t *) chunk_header;
		assert ( (char *)p >= (char *)small_chunk_header + sizeof(*small_chunk_header) );
		const unsigned int element_bit = (char *)p - ((char *)small_chunk_header + sizeof(*small_chunk_header));
		bitmap_set_bit(&small_chunk_header->free_elements_bitmap, element_bit);
	}

	__mm_percpu(percpu_mem->free_element_pointer, cpuidx) = p;
	chunk_header->free_element_pointer = p;

	chunk_header->nr_free_elements++;

	assert ( is_pointer_aligned_to(__mm_percpu(percpu_mem->free_element_pointer, cpuidx), percpu_mem->element_alignment) );
	assert ( is_pointer_aligned_to(chunk_header->free_element_pointer, percpu_mem->element_alignment) );

	move_chunk_to_freelist_head(chunk_header, percpu_mem);

	debug_printf_trace("The total # of free elements in chunk %p is %lu and chunk capacity is %lu (%u%% utilization / %u%% free)",
		chunk_header->page_descriptor, chunk_header->nr_free_elements, percpu_mem->chunk_elements_capacity,
		100 - ((chunk_header->nr_free_elements * 100) / percpu_mem->chunk_elements_capacity),
		((chunk_header->nr_free_elements * 100) / percpu_mem->chunk_elements_capacity));

	/* non-atomic comparison here is not critical as an error is not an issue,
	 * because draining the freelists will correct the value.
	 */
	if ( unlikely ( chunk_header->nr_free_elements >= percpu_mem->chunk_elements_capacity ) ) {

		mm_percpu_memory_page_t *const chunk = chunk_header->page_descriptor;
		debug_printf_trace("Chunk (%p,ppn=%lu,physaddr=%pa,virtaddr=%p) of percpu_mem ‘%s’ (%p) is completely free -> Releasing the page back to the backend physical page allocator...",
			chunk, mm_page_ppn(chunk), mm_page_physaddr(chunk), mm_page_virtaddr(chunk), mm_percpu_memory_name(percpu_mem), percpu_mem);

		mm_percpu_memory_page_t* head = freelist_head_chunk(&percpu_mem->pcpufl_Chunks_partial_Q50P);
		if ( unlikely ( head == NULL ) )
			head = freelist_head_chunk(&percpu_mem->pcpufl_Chunks_partial_Q75P);
		if ( unlikely ( head == NULL ) )
			head = freelist_head_chunk(&percpu_mem->pcpufl_Chunks_partial_Q25P);

		if ( unlikely ( head == NULL ) )
			head = freelist_tail_chunk(&percpu_mem->pcpufl_Chunks_empty);

		if ( unlikely ( head == chunk ) )
			head = NULL;	/* no more chunks available */

		if ( likely ( atomic_pointer_compare_exchange(&percpu_variable(percpu_mem->pcpufl_active_chunk), chunk, head) ) ) {
			if ( likely ( head != NULL ) ) {
				const percpu_memory_chunk_header_t *const head_chunk_header = mm_page_virtaddr(head);
				assert ( head_chunk_header != NULL );
				__mm_percpu(percpu_mem->free_element_pointer, cpuidx) = head_chunk_header->free_element_pointer;
				assert ( is_pointer_aligned_to(__mm_percpu(percpu_mem->free_element_pointer, cpuidx), percpu_mem->element_alignment) );
			} else {
				__mm_percpu(percpu_mem->free_element_pointer, cpuidx) = NULL;
			}
		}

		delete_chunk(chunk);
	}

	/*
	 * Scan the empty freelists and release unneeded empty pages back to the physical memory zone.
	 * Reducing it so it's cable of holding at least $nr_minimum_elements elements but not more
	 * than ($nr_minimum_elements + single_chunk_capacity).
	 */
	percpu_memory_drain(percpu_mem);

#ifdef CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS
	atomic_counter_increment(&__mm_percpu(percpu_mem->statistics, cpuidx).nr_free_elements);
#endif /* CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS */

	function_postcondition ( freelist_is_empty(&percpu_mem->pcpufl_Chunks_empty) );
#ifdef DEBUG
	function_postcondition ( (__mm_percpu(percpu_mem->free_element_pointer, cpuidx) != NULL && ((percpu_mem->element_size >= sizeof(void*)
		&& ((__mm_percpu_memory_element_t *) __mm_percpu(percpu_mem->free_element_pointer, cpuidx))->next == old_freelist_ptr)
		|| (percpu_mem->element_size < sizeof(void*)))) || __mm_percpu(percpu_mem->free_element_pointer, cpuidx) == NULL );
#endif /* DEBUG */

	debug_printf_trace("Free SUCCESS: the updated free_element_pointer of cpuidx %u of percpu_mem ‘%s’ (%p) was changed to %p.",
		cpuidx, mm_percpu_memory_name(percpu_mem), percpu_mem, __mm_percpu(percpu_mem->free_element_pointer, cpuidx));
#ifdef FUNCTION_TRACE
	if ( __mm_percpu(percpu_mem->free_element_pointer, cpuidx) != NULL && percpu_mem->element_size >= sizeof(void*) )
		debug_printf_trace("the next free_element_pointer of cpuidx %u of percpu_mem ‘%s’ (%p) is %p.",
			cpuidx, mm_percpu_memory_name(percpu_mem), percpu_mem,
			((__mm_percpu_memory_element_t *) __mm_percpu(percpu_mem->free_element_pointer, cpuidx))->next);
#endif /* FUNCTION_TRACE */

#ifdef CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS
	debug_printf_trace("The total # of free elements in percpu_mem ‘%s’ (%p) of cpuidx %u is %lu.",
		mm_percpu_memory_name(percpu_mem), percpu_mem, cpuidx, __mm_percpu(percpu_mem->statistics, cpuidx).nr_free_elements);
#endif /* CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS */
#endif
}

#if 0
/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_prime
 * -----------------------------------------------------------------------------------------------------
 * Description   : Same as percpu_memory_prime but with at least @nr_elements free elements.
 *******************************************************************************************************/

extern status_t
percpu_memory_prime (percpu_memory_t* percpu_mem, const unsigned long nr_elements)
{
	debug_printf_function_trace("percpu_mem=%p,nr_elements=%lu", percpu_mem, nr_elements);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( nr_elements > 0 );
	function_precondition ( percpu_mem->physmemzone != NULL );

	const unsigned int element_size = percpu_mem->element_size;

	debug_printf_trace("Priming the memory pool ‘%s’ (%p) with %'zu new elements of %'lu bytes... ",
		mm_percpu_memory_name(percpu_mem), percpu_mem, nr_elements, element_size);

	mm_percpu_memory_chunkset_t chunkset;
	mm_percpu_memory_chunkset_t *const new_chunks = allocate_chunks_set(percpu_mem, element_size, nr_elements, &chunkset);

	if ( unlikely ( new_chunks == NULL ) ) {
		debug_printf_trace("ERROR: the backend memory has no more free space for priming the memory pool ‘%s’ (%p).",
			mm_percpu_memory_name(percpu_mem), percpu_mem);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	init_chunks_freelist(percpu_mem, new_chunks, cpuidx);
	add_chunkset_to_freelist_tail(new_chunks, &percpu_mem->pcpufl_Chunks_empty, percpu_mem);

	if ( __mm_percpu(percpu_mem->free_element_pointer, cpuidx) == NULL ) {
		percpu_memory_chunk_header_t *const first_chunkhdr = mm_page_virtaddr(mm_pageset_head_page(new_chunks));
		__mm_percpu(percpu_mem->free_element_pointer, cpuidx) = first_chunkhdr->free_element_pointer;
		debug_printf_trace("free_element_pointer[cpuidx=%u]=%p.",
			cpuidx, __mm_percpu(percpu_mem->free_element_pointer, cpuidx));
		assert ( is_pointer_aligned_to(__mm_percpu(percpu_mem->free_element_pointer, cpuidx), percpu_mem->element_alignment) );
	}

	function_postcondition ( !freelist_is_empty(&percpu_mem->pcpufl_Chunks_empty) );

	debug_printf_trace("SUCCESS: The memory pool ‘%s’ (%p) was primed successfully with %zu new elements of %lu bytes.",
		mm_percpu_memory_name(percpu_mem), percpu_mem, nr_elements, element_size);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_drain
 * -----------------------------------------------------------------------------------------------------
 * Description   : Drain the memory pool by releasing all the empty freelist's chunks back to the
 *                 physical memory zone associated with the memory pool @percpu_mem.
 *******************************************************************************************************/

extern status_t
percpu_memory_drain (percpu_memory_t *const percpu_mem)
{
	debug_printf_function_trace("percpu_mem=%p", percpu_mem);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );

	const unsigned long chunk_capacity = percpu_mem->chunk_elements_capacity;

	cpuidx_t cpuidx;
	atomic_counter_t nr_free_elements;
	unsigned long nr_total_free_elements = 0;

#ifdef CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS
	for_each_percpu_variable(nr_free_elements, percpu_mem->statistics, cpuidx, nr_free_elements)
		nr_total_free_elements += atomic_counter_read(&nr_free_elements);
#endif /* CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS */

	if ( nr_total_free_elements <= percpu_mem->nr_minimum_elements /*+ chunk_capacity*/ )
		return SUCCESS;

	debug_printf_trace("The total # of free elements in percpu_mem ‘%s’ (%p) is %lu -> Draining the pool...",
		mm_percpu_memory_name(percpu_mem), percpu_mem, nr_total_free_elements);

	/*
	 * Scan the empty freelist and release the pages back to the physical memory zone.
	 * This reduces its memory footprint and ensuring it's cable of holding at least $nr_minimum_elements elements
	 * but not more than ($nr_minimum_elements + single_chunk_capacity).
	 */

	mm_percpu_memory_page_t* empty_chunk, * chunk_save;

	for_each_chunk_in_freelist_mutable (empty_chunk, chunk_save, &percpu_mem->pcpufl_Chunks_empty) {

		assert ( empty_chunk != NULL );
		assert ( mm_page_is_valid(empty_chunk, percpu_mem->physmemzone) );

		debug_printf_trace("draining empty chunk %p of percpu_mem ‘%s’ (%p)...",
			empty_chunk, mm_percpu_memory_name(percpu_mem), percpu_mem);

		percpu_memory_chunk_header_t *const empty_chunk_header = mm_page_virtaddr(empty_chunk);
		assert ( empty_chunk_header != NULL );

		/* The following test should have been assert()ed but in order to keep __mm_percpu_memory_allocate_fastpath()
		 * fast, __mm_percpu_memory_allocate_fastpath() does not move partially allocated chunks into the
		 * partial freelists (pcpufl_Chunks_partial_QxxP).*/
		if ( empty_chunk_header->nr_free_elements < chunk_capacity ) {
			move_chunk_to_freelist_head(empty_chunk_header, percpu_mem);
			continue;
		}

		delete_chunk(empty_chunk);
	}

	function_postcondition ( freelist_is_empty(&percpu_mem->pcpufl_Chunks_empty) );

	return SUCCESS;
}
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : percpu_memory_init
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Initialize the memory pool @percpu_mem and allocates pages for it from the physical memory zone
 *                  associated with the memory pool (@physmemzone).
 ******************************************************************************************************************/

static status_t
percpu_memory_init (percpu_memory_t *const percpu_mem, physical_memory_zone_t *const physmemzone)
{
	debug_printf_function_trace("percpu_mem=%p,physmemzone=%p", percpu_mem, physmemzone);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( physmemzone != NULL );

	debug_printf_trace("Initializing per-CPU memory ‘%s’ (%p) from physical memory zone ‘%s’ (%p)...",
		mm_percpu_memory_name(percpu_mem), percpu_mem, physmemzone);

	percpu_mem->physmemzone = physmemzone;

	mm_physpage_pagelist_init(&percpu_mem->pcpufl_Chunks_available);
	mm_physpage_pagelist_init(&percpu_mem->pcpufl_Chunks_full);

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx)
		__mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx) = NULL;

#ifdef CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS
	for_each_cpu_index_in_system(cpuidx)
		atomic_counter_init(&__mm_percpu(percpu_mem->statistics, cpuidx).nr_free_slices);
#endif /* CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS */

	function_postcondition ( freelist_is_empty(&percpu_mem->pcpufl_Chunks_available) );
	function_postcondition ( freelist_is_empty(&percpu_mem->pcpufl_Chunks_full) );

	debug_printf_trace("Per-CPU memory ‘%s’ (%p) with block capacity of %lu slices (%zu bytes) - has been initialized successfully.",
		mm_percpu_memory_name(percpu_mem), percpu_mem, sizeof(mm_percpu_memory_block_t) / sizeof(mm_percpu_memory_slice_t));

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_deinit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by percpu_mem_allocate, percpu_mem_zallocate
 *                 or percpu_mem_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 *******************************************************************************************************/

static void
percpu_memory_deinit (percpu_memory_t* percpu_mem)
{
	debug_printf_function_trace("percpu_mem=%p", percpu_mem);

	if ( unlikely ( percpu_mem == NULL ) )
		return;

	function_precondition ( percpu_mem->physmemzone != NULL );

	mm_percpumem_chunk_desc_t* chunk, * chunk_save;

	for_each_chunk_in_freelist_mutable (chunk, chunk_save, &percpu_mem->pcpufl_Chunks_available)
		delete_chunk(chunk);
	for_each_chunk_in_freelist_mutable (chunk, chunk_save, &percpu_mem->pcpufl_Chunks_full)
		delete_chunk(chunk);

//	percpu_memory_drain(percpu_mem);

	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx)
		__mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx) = NULL;

#if defined(CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS)
	function_postcondition_loop (
		for_each_cpu_index_in_system(cpuidx),
			atomic_counter_read(&__mm_percpu(percpu_mem->statistics, cpuidx).nr_free_slices) == 0 );
#endif /* CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS */

	function_postcondition ( freelist_is_empty(&percpu_mem->pcpufl_Chunks_available) );
	function_postcondition ( freelist_is_empty(&percpu_mem->pcpufl_Chunks_full) );
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __mm_percpu_memory_allocate_fastpath
 * --------------------------------------------------------------------------------------------------------
 * Description   : This is the fast path to memory allocation from pool @percpu_mem: Just return the element
 *                 that is currently free or scan the active chunk for a properly aligned (@align) element.
 **********************************************************************************************************/

static inline mm_percpu_memory_descriptor_t
__mm_percpu_memory_allocate_fastpath (percpu_memory_t *const percpu_mem, unsigned int nr_slices, int alignment, cpuidx_t cpuidx)
{
	debug_printf_function_trace("percpu_mem=%p,nr_slices=%zu,alignment=%d,cpuidx=%u",
		percpu_mem, nr_slices, alignment, cpuidx);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );
	function_precondition ( nr_slices > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	mm_percpu_memory_chunk_t *const active_chunk =
		(mm_percpu_memory_chunk_t *) __mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx);

	if ( unlikely ( active_chunk == NULL ) )
		return mm_pcpu_memory_desc_initializer(NULL);	/* will be handled by the slowpath code (`__mm_percpu_memory_allocate_slowpath') */

	mm_percpu_memory_chunk_header_t *const chunk_header = &active_chunk->header;
	assert ( chunk_header != NULL );

	const unsigned int alloced_slice_idx = bitmap_ff_1s_block(&chunk_header->free_slices_bitmap, nr_slices);
	assert ( alloced_slice_idx < bitmap_numofbits(&chunk_header->free_slices_bitmap) );

	bitmap_clear_nr_bits(&chunk_header->free_slices_bitmap, alloced_slice_idx, nr_slices);

#ifdef CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS
	assert ( atomic_counter_read(&__mm_percpu(percpu_mem->statistics, cpuidx).nr_free_elements) >= 1 );
	atomic_counter_decrement(&__mm_percpu(percpu_mem->statistics, cpuidx).nr_free_elements);
#endif /* CONFIG_MM_PERCPU_MEMORY_COLLECT_STATISTICS */

	debug_printf_trace("Allocation SUCCESS: Allocated slices idx=[%lu,%lu] of chunk=%p from per-CPU memory ‘%s’ (%p)",
		alloced_slice_idx, alloced_slice_idx + nr_slices - 1, active_chunk, mm_percpu_memory_name(percpu_mem), percpu_mem);

	mm_percpu_memory_descriptor_t desc = {
		.pcpu_block		= active_chunk->percpu_blocks,
		.slice_index	= alloced_slice_idx,
		.nr_slices		= nr_slices,
	};

	return desc;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __mm_percpu_memory_allocate_slowpath
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate element from the given memory pool @percpu_mem possibly requesting page memory
 *                 from the backend page allocator if more memory is needed to satisfy the request.
 *******************************************************************************************************/

static mm_percpu_memory_descriptor_t
__mm_percpu_memory_allocate_slowpath (percpu_memory_t *const percpu_mem, unsigned int nr_slices, int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("percpu_mem=%p,nr_slices=%u,align=%d,cpuidx=%u",
		percpu_mem, nr_slices, alignment, cpuidx);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );
	function_precondition ( nr_slices > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	debug_printf_trace("Slowpath Allocation: allocating new element from percpu_mem ‘%s’ (%p)...",
		mm_percpu_memory_name(percpu_mem), percpu_mem);

	mm_percpu_memory_descriptor_t desc =
		allocate_slices_from_freelist(&percpu_mem->pcpufl_Chunks_available, percpu_mem, nr_slices, alignment, cpuidx);

	if ( likely ( mm_is_valid_pcpu_descriptor(desc) ) ) {
//		function_postcondition ( is_pointer_aligned_to(p, align) );
		return desc;
	}

	/*
	 * Allocate new page(s) from the page allocator, initialize them as chunks and add them to the empty freelist.
	 */

	debug_printf_trace("allocating new chunk for percpu_memory ‘%s’ (%p)... ", mm_percpu_memory_name(percpu_mem), percpu_mem);

	mm_percpu_memory_chunk_t *const new_chunk = allocate_chunk(percpu_mem);

	if ( unlikely ( new_chunk == NULL ) ) {
		debug_printf_trace("ERROR: the backend memory allocator has no more free space memory to allocate new chunk for percpu_memory ‘%s’ (%p).",
			mm_percpu_memory_name(percpu_mem), percpu_mem);
		return mm_pcpu_memory_desc_initializer(NULL);	/* memory is probably exhausted */
	}

	add_chunk_to_freelist_tail(new_chunk, &percpu_mem->pcpufl_Chunks_available);
	__mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx) = new_chunk;

	debug_printf_trace("Slowpath Completed: pcpufl_active_chunk[cpuidx=%u]=%p", cpuidx, __mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx));

	function_postcondition ( percpu_mem->pcpufl_Chunks_available.next != NULL );
	function_postcondition ( percpu_mem->pcpufl_Chunks_available.previous != NULL );
	function_postcondition ( __mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx) != NULL );

	return __mm_percpu_memory_allocate_fastpath(percpu_mem, nr_slices, alignment, cpuidx);

}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_chunk
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a per-CPU memory chunk by allocating several physical pages from the
 *                 backend page allocator and add them into a pageset.
 *******************************************************************************************************/

static inline mm_percpu_memory_chunk_t*
allocate_chunk (percpu_memory_t *const percpu_mem)
{
	debug_printf_function_trace("percpu_mem=%p", percpu_mem);

	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );

	const unsigned long nr_pages = divide_round_up(sizeof(mm_percpu_memory_chunk_t), __sys_PAGE_SIZE);

	debug_printf_trace("allocating %lu new page(s) for new chunk of percpu_mem ‘%s’ (%p)... ",
		nr_pages, mm_percpu_memory_name(percpu_mem), percpu_mem);

	cpuidx_t cpuidx;
	mm_physpageblk_t pgblk;

	/* Request page memory from the backend memory page allocator for the new chunks set. */
	void* ret = __physpage_allocate_pageblk_for_cpu(percpu_mem->physmemzone, nr_pages, &pgblk, cpuidx);

	if ( unlikely ( ret == NULL ) )
		return NULL;

	mm_percpu_memory_chunk_t *const chunk = mm_pageblock_virtaddr(&pgblk);
	assert ( chunk != NULL );

	mm_percpu_memory_chunk_header_t *const chunk_header = &chunk->header;

	chunk_header->backend_pageblk_descriptor = pgblk;
	chunk_header->percpu_memory = percpu_mem;
	static_bitmap_init(&chunk_header->free_slices_bitmap);
	bitmap_set_all_bits(&chunk_header->free_slices_bitmap);
	chunk_header->nr_free_slices = 0;

	debug_printf_trace("COMPLETED: Successfully allocated %u virtual pages for per-CPU chunk of percpu_mem ‘%s’ (%p). ",
		nr_pages, mm_percpu_memory_name(percpu_mem), percpu_mem);

//	function_postcondition ( mm_pageblock_nr_pages(mm_percpumemory_chunkset_head(chunkset)) >= pageblk_len );
//	function_postcondition ( mm_pageblock_nr_pages(mm_percpu_memory_chunkset_tail(chunkset)) >= pageblk_len );
//	function_postcondition ( mm_pageset_nr_pages(chunkset) == nr_pages );

	return chunk;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_chunk_to_freelist
 * Description   : Add a given @chunk to the freelist between its @previous and @next chunks.
 *******************************************************************************************************/

static inline void
add_chunk_to_freelist (mm_percpumem_chunks_freelist_t *const chunk,
							  mm_percpumem_chunks_freelist_t *const previous, mm_percpumem_chunks_freelist_t *const next)
{
	function_precondition ( chunk != NULL );
	function_precondition ( previous != NULL );
	function_precondition ( next != NULL );

	mm_virtpage_pagelist_add(chunk, previous, next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_chunk_to_freelist_head
 * Description   : Add a given @chunk to the head of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_chunk_to_freelist_head (mm_percpu_memory_chunk_t *const chunk, mm_percpumem_chunks_freelist_t *const freelist)
{
	function_precondition ( chunk != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( chunk->header.backend_page != NULL );

	add_chunk_to_freelist(&chunk->header.backend_page->list, freelist, freelist->next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_chunk_to_freelist_tail
 * Description   : Add a given @chunk to the tail of freelist @freelist.
 *******************************************************************************************************/

static inline void
add_chunk_to_freelist_tail (mm_percpu_memory_chunk_t *const chunk, mm_percpumem_chunks_freelist_t *const freelist)
{
	function_precondition ( chunk != NULL );
	function_precondition ( freelist != NULL );
	function_precondition ( chunk->header.backend_page != NULL );

	add_chunk_to_freelist(&chunk->header.backend_page->list, freelist->previous, freelist);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : delete_chunk
 * Description   : Remove a chunk from its associated freelist and release its page back to the physical
 *                 page allocator.
 *******************************************************************************************************/

static inline void
delete_chunk (mm_percpu_memory_page_t *const page)
{
	debug_printf_function_trace("chunk=%p", page);

	function_precondition ( page != NULL );

	mm_percpu_memory_chunk_t *const chunk = mm_virtpage_virtaddr(page);
	assert ( chunk != NULL );

#ifdef FUNCTION_TRACE
	percpu_memory_t *const percpu_mem = chunk->header.percpu_memory;
	debug_printf_trace("Releasing chunk %p (page=%p) of percpu_memory ‘%s’ (%p) back to physmemory zone ‘%s’ (%p)...",
		chunk, page, mm_percpu_memory_name(percpu_mem), percpu_mem,
		mm_physmemzone_name(percpu_mem->physmemzone), percpu_mem->physmemzone);
#endif /* FUNCTION_TRACE */

	remove_chunk_from_freelist(chunk);
	virtpage_free(NULL, __sys_kernel_addrspace, page);

//	const unsigned long nr = min(percpu_mem->nr_free_elements, percpu_mem->chunk_elements_capacity);
//	percpu_mem->nr_free_elements -= nr;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : get_chunk_header
 * Description   : Return the chunk header of a chunk associated with a memory pool element @p.
 *******************************************************************************************************/

static inline mm_percpu_memory_chunk_t*
get_chunk (const void* p, const percpu_memory_t *const percpu_mem)
{
	function_precondition ( p != NULL );

	mm_percpu_memory_chunk_t *const chunk = mm_align_down_to_page(p);

	function_postcondition ( chunk != NULL);
	function_postcondition ( percpu_mem != NULL && chunk->header.percpu_memory == percpu_mem );

	debug_printf_trace("chunk=%p,chunk_header=%p::[percpu_memory=%p(‘%s’)]",
		chunk, &chunk->header, chunk->header.percpu_memory, mm_percpu_memory_name(chunk->header.percpu_memory));

	return chunk;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : move_chunk_to_freelist_head
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Move a chunk given its header @chunk_header to the available chunks freelist of the per-CPU
 *                  memory @percpu_mem at the head of that list.
 ******************************************************************************************************************/

static inline void
move_chunk_to_freelist_head (mm_percpu_memory_chunk_t *const chunk, percpu_memory_t *const percpu_mem)
{
	debug_printf_function_trace("chunk=%p,percpu_mem=%p", chunk, percpu_mem);

	function_precondition ( chunk != NULL );
	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );
	function_precondition ( chunk->header.percpu_memory == percpu_mem );

	mm_percpumem_chunks_freelist_t *const freelist = &percpu_mem->pcpufl_Chunks_available;
	assert ( freelist != NULL );

	remove_chunk_from_freelist(chunk);
	add_chunk_to_freelist_head(chunk, freelist);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : move_chunk_to_freelist_tail
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Move a chunk given its header @chunk_header to the available chunks freelist of the per-CPU
 *                  memory @percpu_mem at the tail of that list.
 ******************************************************************************************************************/

static inline void
move_chunk_to_freelist_tail (mm_percpu_memory_chunk_t *const chunk, percpu_memory_t *const percpu_mem)
{
	debug_printf_function_trace("chunk=%p,percpu_mem=%p", chunk, percpu_mem);

	function_precondition ( chunk != NULL );
	function_precondition ( percpu_mem != NULL );

	mm_percpumem_chunks_freelist_t *const freelist = &percpu_mem->pcpufl_Chunks_available;
	assert ( freelist != NULL );

	remove_chunk_from_freelist(chunk);
	add_chunk_to_freelist_tail(chunk, freelist);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : allocate_slices_from_freelist
 * ----------------------------------------------------------------------------------------------------------------
 * Description    : Allocate a per-CPU memory slice from @percpu_mem from the given freelist @freelist aligned
 *                  at @alignment boundary.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @freelist   - The freelist to try to allocate from.
 *                 @percpu_mem - The associated per-CPU memory from which to allocate.
 *                 @size       - The size in bytes of the required memory.
 *                 @alignment  - The alignment requirement of the allocation request (must be > 0).
 * Return        : A pointer to the allocated memory pool's element or NULL if the allocation cannot be satisifed
 *                 (either because the freelist is completely full or a block of alignment requirement @alignment
 *                 cannot be found.)
 ******************************************************************************************************************/


static mm_percpu_memory_descriptor_t
allocate_slices_from_freelist (mm_percpumem_chunks_freelist_t *const freelist, percpu_memory_t *const percpu_mem,
										 unsigned int nr_slices, int alignment, const cpuidx_t cpuidx)
{
	debug_printf_function_trace("freelist=%p,percpu_mem=%p,nr_slices=%u,alignment=%d,cpuidx=%u",
		freelist, nr_slices, percpu_mem, alignment, cpuidx);

	function_precondition ( freelist != NULL );
	function_precondition ( percpu_mem != NULL );
	function_precondition ( percpu_mem->physmemzone != NULL );
	function_precondition ( nr_slices > 0 );
	function_precondition ( alignment > 0 && is_power_of_2(alignment) );
	function_precondition ( cpuidx < __sys_max_CPUs );

	mm_percpu_memory_page_t* page, * page_save;

	for_each_chunk_in_freelist_mutable (page, page_save, freelist) {

		mm_percpu_memory_chunk_t *const chunk = mm_virtpage_virtaddr(page);

		assert ( chunk != NULL );
		assert ( chunk->header.percpu_memory == percpu_mem );

		mm_percpu_memory_descriptor_t desc =
			__mm_percpu_memory_allocate_fastpath(percpu_mem, nr_slices, alignment, cpuidx);

		if ( likely ( mm_is_valid_pcpu_descriptor(desc) ) ) {
			move_chunk_to_freelist_tail(chunk, percpu_mem);
			__mm_percpu(percpu_mem->pcpufl_active_chunk, cpuidx) = chunk;
			return desc;
		}
	}

	return mm_pcpu_memory_desc_initializer(NULL);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_head_chunk
 * Description   : Return the chunk that is at the head of freelist @freelist.
 *******************************************************************************************************/

static inline mm_percpu_memory_chunk_t*
freelist_head_chunk (const mm_percpumem_chunks_freelist_t *const freelist)
{
	function_precondition ( freelist != NULL );
	return freelist_is_empty(freelist) ? NULL : mm_virtpage_virtaddr(mm_percpumem_chunklist_head(freelist));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_tail_chunk
 * Description   : Return the chunk that is at the head of freelist @freelist.
 *******************************************************************************************************/

static inline mm_percpu_memory_chunk_t*
freelist_tail_chunk (const mm_percpumem_chunks_freelist_t *const freelist)
{
	function_precondition ( freelist != NULL );
	return freelist_is_empty(freelist) ? NULL : mm_virtpage_virtaddr(mm_percpumem_chunklist_tail(freelist));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : freelist_is_empty
 * Description   : Check whether or not the given freelist @freelist is empty.
 *******************************************************************************************************/

static inline bool
freelist_is_empty(const mm_percpumem_chunks_freelist_t* freelist)
{
	function_precondition ( freelist != NULL );
	return freelist->next == freelist;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : remove_chunk_from_freelist
 * Description   : Remove a given @chunk from its associated freelist.
 *******************************************************************************************************/

static inline void
remove_chunk_from_freelist (mm_percpu_memory_chunk_t *const chunk)
{
	function_precondition ( chunk != NULL );
	function_precondition ( chunk->header.backend_page != NULL );
	mm_virtpage_pagelist_remove(&chunk->header.backend_page->list);
}

#ifdef FUNCTION_TRACE
static inline void
__debug_printf_small_chunk_bitmap(const bitmap_t* bitmap, const char* varname)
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

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_constructor (percpu_memory_t::constructor)
 * Description   : This is the constructor function for the class percpu_memory_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the percpu_memory_t class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed percpu_memory.
 *                 @parent - The parent of the constructed percpu_memory or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the percpu_memory.
 * Return        : A pointer to the newly initialized percpu_memory.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed percpu_memorys, therefore the memory for the percpu_memory (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
percpu_memory_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );

	percpu_memory_t *const self_percpu_memory = self;

	const __oca_mm_percpu_memory_construction_arguments_t *const creation_arguments =
		(__oca_mm_percpu_memory_construction_arguments_t *) vargs;

	physical_memory_zone_t *const physmemzone = creation->physical_memory_zone;

	/* construction of the percpu_memory's part of the object */
	status_t status = percpu_memory_init (self_percpu_memory, physmemzone);

	if ( statusp != NULL )
		*statusp = status;

	if ( unlikely ( status != SUCCESS ) )
		return NULL;

	return self_percpu_memory;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : percpu_memory_destructor (percpu_memory_t::destructor)
 * Description   : This is the destructor function for the class percpu_memory_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the percpu_memory class to be destroyed.
 *******************************************************************************************************/

static void
percpu_memory_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(object*,self) != &_PerCPUMemoryClass_ );

	percpu_memory_t *const percpu_mem = static_cast(percpu_memory_t*,self);
	percpu_memory_deinit (percpu_mem);
}

#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
