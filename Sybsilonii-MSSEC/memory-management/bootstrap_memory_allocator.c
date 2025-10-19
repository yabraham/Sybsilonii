
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/bootstrap_memory_allocator.c                                  **
 **  Description: This is the implementation of the dynamic bootstrap physical memory allocator   **
 **               providing physical memory allocation services during bootstrap on a first-fit   **
 **               basis.                                                                          **
 ** _____________________________________________________________________________________________ **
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
#include <memory-management/bootstrap_memory_allocator.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/translation.h>
#include <kernel/kernel_address_space.h>
#include <utilities/function_macros.h>
#include <utilities/alignment.h>
#include <debug/debug_trace_print.h>
#include <debug/debug_conditional.h>
#include <debugging.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t reserve_bootmem_pages_at_ppn (bootmemory_allocator_t *const bootmemalloc, mm_ppn_t ppn, const unsigned long nr_pages, phys_addr_t *const p, bool map);
static status_t reserve_bootmem_pages_any (bootmemory_allocator_t* bootmemalloc, mm_ppn_t ppn, unsigned long nr_pages, phys_addr_t* p, bool map);
static status_t release_bootmem_pages (bootmemory_allocator_t *const bootmemalloc, mm_ppn_t ppn, unsigned long nr_pages, bool unmap);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bootmemory_allocator_init
 * -------------------------------------------------------------------------------------------------------
 * Description   : Initialize the physical memory area to be managed by the @bootmemalloc physical memory
 *                 allocator and prepare it for memory allocations and deallocations of @max_size
 *                 bytes of memory by the boot code.
 *********************************************************************************************************/

extern status_t
bootmemory_allocator_initialize (bootmemory_allocator_t *const bootmemalloc, const size_t max_size,
											const phys_addr_t freelist_physaddr)
{
	debug_printf_function_trace("bootmemalloc=%p,max_size=%zu,freelist_physaddr=%pa", bootmemalloc, max_size, freelist_physaddr);

	function_precondition ( bootmemalloc != NULL );
	function_precondition ( max_size > 0 );

	bootmemalloc->next_alloc_offset	= 0;
	bootmemalloc->mem_size				= 0;
	bootmemalloc->nr_pages				= 0;

	/* Calculate the number of pages required to handle @max_size of bytes in system memory */
	const unsigned long nr_pages = divide_round_down(max_size, PAGE_SIZE);

	/* Place the free list bitmap at @base_physaddr and prepare it for use */
	void *const freelist_virtaddr = mm_align_up_to_page(mm_phys_to_virt_addr(freelist_physaddr));

	debug_printf_trace("freelist_virtaddr=%p.", freelist_virtaddr);
	dynamic_bitmap_init_at(&bootmemalloc->pages_freelist_bitmap, nr_pages, freelist_virtaddr);

	const size_t mem_size = bitmap_sizeof_inxv(&bootmemalloc->pages_freelist_bitmap);
	const mm_page_permissions_t permissions = __mm_to_page_permissions(mm_page_access_Readable | mm_page_access_Writable);
	const mm_page_attributes_t attribs = __mm_to_page_attributes(mm_page_attribute_Cacheable);

	address_space_t *const kern_addrspace = upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace);
	assert ( kern_addrspace != NULL );

	debug_printf_trace("mapping the freelist (physaddr=%pa,size=%zu,virtaddr=%p,permission=0x%lx,attributes=0x%lx) into (addrspace=%p)... ",
		freelist_physaddr, mem_size, freelist_virtaddr, permissions, attribs, kern_addrspace);

	status_t status = mm_map_virtual_address(kern_addrspace, freelist_virtaddr, freelist_physaddr, mem_size, permissions, attribs, NULL);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	ON_DEBUG(debug_printf_trace("nr_pages=%zu, sizeof(bitmap)=%lu, bitmap_numoflongs(bitmap)=%lu.",
		nr_pages, bitmap_sizeof_inxv(&bootmemalloc->pages_freelist_bitmap), bitmap_numoflongs(&bootmemalloc->pages_freelist_bitmap)));

	bitmap_clear_all_bits(&bootmemalloc->pages_freelist_bitmap);	/* mark all pages initially as allocated (cleared) */

	const unsigned long bootmem_nr_pages = divide_round_up(bitmap_sizeof_inxv(&bootmemalloc->pages_freelist_bitmap), PAGE_SIZE);

	bootmemalloc->freelist_ppn = mm_ppn_of_physaddr(freelist_physaddr);
	bootmemalloc->freelist_nr_pages = bootmem_nr_pages;

	ON_DEBUG(debug_printf_trace("freelist_ppn=%lu, freelist_nr_pages=%zu.", bootmemalloc->freelist_ppn, bootmemalloc->freelist_nr_pages));

#ifdef FUNCTION_TRACE
	debug_printf_trace("physical_memory: initialized bootstrap memory allocator at %p (%zu bytes).",
		bootmemalloc, bootmemory_self_size(bootmemalloc));
	debug_printf_trace("physical_memory: reserved %zu page(s) (total of %zu bytes) at %p (phys %pa) "
		"for the allocator's freelist.", bootmem_nr_pages, bootmem_nr_pages * PAGE_SIZE, freelist_virtaddr, freelist_physaddr);
	debug_printf_trace("physical_memory: initialized the free list bitmap to %zu bits (%zu bytes).",
		bitmap_numofbits(&bootmemalloc->pages_freelist_bitmap), bitmap_sizeof_inxv(&bootmemalloc->pages_freelist_bitmap));
#	ifdef DEBUG_VERBOSE
	debugv_printf_trace("physical_memory: %s: ", "pages_freelist_bitmap");
	for_each_long_in_dynamic_bitmap(&bootmemalloc->pages_freelist_bitmap, chunk)
		debug_printf("%16.16lx_", chunk);
	debugv_printf("%s", "\b. \n");
#	endif /* DEBUG_VERBOSE */
#endif /* FUNCTION_TRACE */

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : bootmemory_allocator_add_region
 * ----------------------------------------------------------------------------------------------------
 * Description   : Associate a memory region with the physical memory and add it to the physical
 *                 memory as a free memory readily available for boot-time allocations.
 * ----------------------------------------------------------------------------------------------------
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 ******************************************************************************************************/

extern status_t
bootmemory_allocator_add_region (bootmemory_allocator_t *const bootmemalloc, const phys_addr_t physmem_baseaddr, const size_t size)
{
	debug_printf_function_trace("bootmemalloc=%p,physmem_baseaddr=%pa,size=%zu", bootmemalloc, physmem_baseaddr, size);

	function_precondition ( bootmemalloc != NULL );
	function_precondition ( size > 0 );

	/* Calculate the number of pages required to handle the given memory region @[physmemaddr..(@physmemaddr+size)] */
	const unsigned long nr_pages = divide_round_down(size, PAGE_SIZE);
	const mm_ppn_t ppn = mm_ppn_of_physaddr(physmem_baseaddr);

	if ( unlikely (bootmemalloc->pages_freelist_bitmap.bitlen <= ppn) ) {
		debug_printf_trace("ERROR: bootmemalloc->pages_freelist_bitmap.bitlen=%zu <= ppn=%lu (0x%lx).",
			bootmemalloc->pages_freelist_bitmap.bitlen, ppn, ppn);
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (bootmemalloc->pages_freelist_bitmap.bitlen <= ppn)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}
	if ( unlikely (bootmemalloc->pages_freelist_bitmap.bitlen < nr_pages) ) {
		debug_printf_trace("ERROR: bootmemalloc->pages_freelist_bitmap.bitlen=%zu < nr_pages=%zu.",
			bootmemalloc->pages_freelist_bitmap.bitlen, nr_pages);
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (bootmemalloc->pages_freelist_bitmap.bitlen < nr_pages)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	bitmap_set_nr_bits(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages);

	/* Ensure the bootmemory allocator's freelist is kept out of reach! */
	/* reserve the bootstrap memory allocator's own memory at [@base_physaddr,@base_physaddr + bootmemory_self_size] */
	bitmap_clear_nr_bits(&bootmemalloc->pages_freelist_bitmap, bootmemalloc->freelist_ppn, bootmemalloc->freelist_nr_pages);

	assert ( bitmap_test_nr_bits_cleared(&bootmemalloc->pages_freelist_bitmap,
		bootmemalloc->freelist_ppn, bootmemalloc->freelist_nr_pages) );

	assert ( (bootmemalloc->nr_pages + nr_pages) > bootmemalloc->nr_pages );
	bootmemalloc->nr_pages += nr_pages;

	assert ( (bootmemalloc->mem_size + size) > bootmemalloc->mem_size );
	bootmemalloc->mem_size += size;

	debug_printf_trace("physical_memory: physical memory region [%pah..%pah] (size %zu bytes) was added successfully.",
		physmem_baseaddr, physmem_baseaddr + size - 1, size);
	debug_printf_trace("physical_memory: added %zu new pages for a total of %zu pages and size of %zu bytes.",
		nr_pages, bootmemalloc->nr_pages, bootmemalloc->mem_size);

	debugv_printf_trace("physical_memory: pages_freelist_bitmap (%zu bits | size %zu bytes): ",
		bitmap_numofbits(&bootmemalloc->pages_freelist_bitmap), bitmap_sizeof_inxv(&bootmemalloc->pages_freelist_bitmap));
//	ON_DEBUG_VERBOSE(for_each_long_in_bitmap(&bootmemalloc->pages_freelist_bitmap, chunk)
//		debug_printf("%*.*llx. \n", 2 * sizeof(long), 2 * sizeof(long), chunk));

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : bootmemory_allocator_remove_region
 * ----------------------------------------------------------------------------------------------------
 * Description   : Remove a memory region from the available physical memory and disassociate it
 *                 from physical memory.
 * ----------------------------------------------------------------------------------------------------
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 ******************************************************************************************************/

extern status_t
bootmemory_allocator_remove_region (bootmemory_allocator_t *const bootmemalloc, phys_addr_t physmemaddr, size_t size)
{
	debug_printf_function_trace("bootmemalloc=%p,physmemaddr=%pa,size=%zu", bootmemalloc, physmemaddr, size);

	function_precondition ( bootmemalloc != NULL );
	function_precondition ( size > 0 );

	/* Calculate the number of pages_freelist_bitmap required to handle the given memory region @[physmemaddr..(@physmemaddr+size)] */
	const unsigned long nr_pages = divide_round_up(size, PAGE_SIZE);
	const mm_ppn_t ppn = mm_ppn_of_physaddr(physmemaddr);

	if ( unlikely ( __ulong_check_for_multiplication_overflow(nr_pages, PAGE_SIZE) ) )
		return __sys_Status_ERROR_Overflow;

	size = nr_pages * PAGE_SIZE;

	if ( unlikely (bootmemalloc->pages_freelist_bitmap.bitlen <= ppn) ) {
		debug_printf_trace("ERROR: bootmemalloc->pages_freelist_bitmap.bitlen=%zu <= ppn=%lu (0x%lx).",
			bootmemalloc->pages_freelist_bitmap.bitlen, ppn, ppn);
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (bootmemalloc->pages_freelist_bitmap.bitlen <= ppn)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}
	if ( unlikely (bootmemalloc->pages_freelist_bitmap.bitlen < nr_pages) ) {
		debug_printf_trace("ERROR: bootmemalloc->pages_freelist_bitmap.bitlen=%zu < nr_pages=%zu.",
			bootmemalloc->pages_freelist_bitmap.bitlen, nr_pages);
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (bootmemalloc->pages_freelist_bitmap.bitlen < nr_pages)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	bitmap_clear_nr_bits(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages);

	if ( bootmemalloc->nr_pages <= nr_pages )
		return __sys_Status_ERROR_Out_Of_Memory;

	assert ( (bootmemalloc->nr_pages - nr_pages) < bootmemalloc->nr_pages );
	bootmemalloc->nr_pages -= nr_pages;

	assert ( (bootmemalloc->mem_size - size) < bootmemalloc->mem_size );
	bootmemalloc->mem_size -= size;

	debug_printf_trace("physical_memory: physical memory region [%pah..%pah] (size %zu bytes) was removed successfully from bootstrap memory allocator %p.",
		physmemaddr, physmemaddr + size - 1, size, bootmemalloc);

#if defined(FUNCTION_TRACE) && defined(DEBUG_VERBOSE)
	debug_printf_trace("physical_memory: pages_freelist_bitmap (%zu bits | size %zu bytes): ",
		bootmemalloc->pages_freelist_bitmap.bitlen, bitmap_sizeof_inxv(&bootmemalloc->pages_freelist_bitmap));
	for_each_long_in_dynamic_bitmap(&bootmemalloc->pages_freelist_bitmap, chunk)
		debug_printf("%*.*llx_\n", 2 * sizeof(long), 2 * sizeof(long), chunk);
	debug_printf("\b. \n", "");
#endif /* FUNCTION_TRACE && DEBUG_VERBOSE */

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : bootmemory_allocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Allocate memory from the physical memory area.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @align        - The required alignment of the memory block.
 *                 @map          - Whether or not to map the memory allocated to the kernel address space.
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 *************************************************************************************************************/

extern void *
bootmemory_allocate (bootmemory_allocator_t *const bootmemalloc, size_t size, unsigned int align, bool map)
{
	debug_printf_function_trace("bootmemalloc=%p,size=%zu,align=%u,map=%d", bootmemalloc, size, align, map);

	function_precondition ( size > 0 );
	function_precondition ( bootmemalloc != NULL );

	const unsigned long alloc_offset_phys = bootmemalloc->next_alloc_offset;
	mm_ppn_t next_alloc_ppn = mm_ppn_of_physaddr(alloc_offset_phys);

	assert ( !__ulong_check_for_subtraction_underflow(PAGE_SIZE, alloc_offset_phys - (alloc_offset_phys & ~PAGE_MASK)) );
	const unsigned long avail_block_sz = PAGE_SIZE - (alloc_offset_phys - (alloc_offset_phys & ~PAGE_MASK));

	phys_addr_t p = 0;

	debug_printf_trace("allocation physical offset is 0x%lx (of which %zu bytes are available).",
		alloc_offset_phys, avail_block_sz);

	if ( align <= 0 ) align = 1;
	size += align - 1;

	/*
	 * Check for partial page availability (alloc_offset_phys & PAGE_MASK designates an already reserved page.)
	 */

	if ( alloc_offset_phys & PAGE_MASK ) {
		if ( avail_block_sz >= size ) {
			assert ( ! __check_for_addition_overflow(bootmemalloc->next_alloc_offset, size) );
			bootmemalloc->next_alloc_offset += size;

			const phys_addr_t pa	= (phys_addr_t) align_up_to(alloc_offset_phys, align);
			void *const va			= mm_phys_to_virt_addr(pa);

			debug_printf_trace("allocated partial physical memory of size %zu bytes at (phys=%pa,virt=%p).", size, pa, va);

			return va;

		} else {
			const unsigned long freesz = size - avail_block_sz;	/* size > avail_block_sz -> size - avail_block_sz > 0 */
			const unsigned long nr_pages = divide_round_up(freesz, PAGE_SIZE);

			if ( ((next_alloc_ppn + 1 + nr_pages) < bootmemalloc->nr_pages) &&
					(reserve_bootmem_pages_at_ppn(bootmemalloc, next_alloc_ppn + 1, nr_pages, &p, map) == SUCCESS) )
			{
				bootmemalloc->next_alloc_offset = p + freesz;

				const phys_addr_t pa	= (phys_addr_t) align_up_to(alloc_offset_phys, align);
				void *const			va	= mm_phys_to_virt_addr(pa);

				debug_printf_trace("allocated physical memory of size %zu bytes at (phys=%pa,virt=%p).", size, pa, va);

				return va;
			}
		}
	} /* alloc_offset_phys & PAGE_MASK */

	/*
	 * ... Otherwise (try to) allocate new pages to satisfy the request.
	 */

	const unsigned long nr_pages = divide_round_up(size, PAGE_SIZE);

	assert ( !__check_for_addition_overflow(next_alloc_ppn, nr_pages) );

	/* if we reached the end of the freelist start searching from the beginning */
	if ( (next_alloc_ppn + nr_pages) >= bootmemalloc->nr_pages ) {
		debug_printf_trace("rewinding last free pages (nr_pages=%zu,next_alloc_ppn=%lu,physemalloc->nr_pages=%lu) to 0.",
			nr_pages, next_alloc_ppn, bootmemalloc->nr_pages);
		next_alloc_ppn = 0;
	}

	debug_printf_trace("trying to allocate new pages for a memory request: size=%zu, alignment=%u, nr_pages=%zu, next_alloc_ppn=%lu.",
		size, align, nr_pages, next_alloc_ppn);

	if ( reserve_bootmem_pages_any(bootmemalloc, next_alloc_ppn, nr_pages, &p, map) == SUCCESS ) {

		bootmemalloc->next_alloc_offset = p + size;

		const phys_addr_t pa	= (phys_addr_t) align_up_to(p, align);
		void *const va = mm_phys_to_virt_addr(pa);

		debug_printf_trace("allocated physical memory of size %zu bytes at (phys=%pa,virt=%p).", size, pa, va);

		return va;
	}

	debug_printf_trace("error: could not find free physical memory to satisfy allocation of %zu bytes.", size);

	return NULL;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : bootmemory_zallocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Allocate memory from the physical memory area and zero its content.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @align        - The required alignment of the memory block.
 *                 @map          - Whether or not to map the memory allocated to the kernel address space.
 * Notes         : The physical memory should have been initialized and ready for use before calling
 *                 this function.
 *************************************************************************************************************/

extern void *
bootmemory_zallocate (bootmemory_allocator_t *const bootmemalloc, const size_t size, const unsigned int align, bool map)
{
	debug_printf_function_trace("bootmemalloc=%p,size=%zu,align=%u,map=%d", bootmemalloc, size, align, map);

	function_precondition ( size > 0 );
	function_precondition ( bootmemalloc != NULL );

	void *const p = bootmemory_allocate(bootmemalloc, size, align, map);

	if ( unlikely ( p == NULL ) )
		return NULL;

	memset(p, 0, size);

	return p;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bootmemory_reallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 bootmemory_allocate or bootmemory_zallocate.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @p            - The memory of which size is to be changed.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @align        - The required alignment of the memory block.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 *******************************************************************************************************/

extern void *
bootmemory_reallocate (bootmemory_allocator_t *const bootmemalloc, void *const p, const size_t new_size, unsigned int align, bool map)
{
	debug_printf_function_trace("bootmemalloc=%p,p=%p,size=%zu,align=%u,map=%d", bootmemalloc, p, new_size, align, map);
	function_precondition ( new_size > 0 );
	function_precondition ( bootmemalloc != NULL );
	if ( align <= 0 ) align = 1;
	return NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bootmemory_free
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by bootmemory_allocate, bootmemory_zallocate
 *                 or bootmemory_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @p            - The memory to be released back to the system.
 *                 @size         - The size of the memory to release.
 *                 @unmap        - Whether or not to unmap the memory from the kernel address space.
 * Return        : None.
 *******************************************************************************************************/

extern void
bootmemory_free (bootmemory_allocator_t *const bootmemalloc, void *const p, const size_t size, bool unmap)
{
	debug_printf_function_trace("bootmemalloc=%p,p=%p,size=%zu,unmap=%d", bootmemalloc, p, size, unmap);

	function_precondition ( bootmemalloc != NULL );

	if ( p == NULL || size <= 0 )
		return;

	const phys_addr_t phys = mm_virt_to_phys_addr(p);

	if ( phys & PAGE_MASK )	/* we only release page-size allocations */
		return;

	const mm_ppn_t 		ppn		= mm_ppn_of_physaddr(phys);
	const unsigned long	nr_pages	= divide_round_up(size, PAGE_SIZE);

	debug_printf_trace("releasing reserved memory at (virt=%p,phys=%pa) of size %zu bytes (%zu pages)...",
		p, phys, size, nr_pages);

	release_bootmem_pages(bootmemalloc, ppn, nr_pages, unmap);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : bootmemory_reserve
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Reserve specific physical pages from allocation.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to satisfy the request.
 *                 @ppn          - The required Physical Page Number (ppn) from which to reserve.
 *                 @count        - The number of pages to reserve.
 *                 @physaddr     - Receive the physical address of the page(s) requested.
 *                 @map          - Whether or not to map the memory allocated to the kernel address space.
 ***********************************************************************************************************/

extern status_t
bootmemory_reserve (bootmemory_allocator_t* bootmemalloc, const mm_ppn_t ppn, const unsigned long count,
						  phys_addr_t *const physaddr, bool map)
{
	return reserve_bootmem_pages_at_ppn(bootmemalloc, ppn, count, physaddr, map);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : reserve_bootmem_pages_at_ppn
 * Description   : Reserve a number of pages (@nr_pages) in the bootstrap memory allocator @bootmemalloc at a
 *                 specific page frame number @ppn.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to allocate with.
 *                 @ppn          - The page frame number to allocate from.
 *                 @nr_pages     - The number of pages to allocate.
 *                 @p            - Pointer to receive the physical base address of the pages allocated.
 *                 @map          - Whether or not to map the memory allocated to the kernel address space.
 * Return        : Return the physical address of the page reserved (@p).
 ***************************************************************************************************************/

static status_t
reserve_bootmem_pages_at_ppn (bootmemory_allocator_t *const bootmemalloc, const mm_ppn_t ppn,
										const unsigned long nr_pages, phys_addr_t *const p, bool map)
{
	debug_printf_function_trace("bootmemalloc=%p,ppn=%lu,nr_pages=%zu,p=%p,map=%d", bootmemalloc, ppn, nr_pages, p, map);

	function_precondition ( bootmemalloc != NULL );
	function_precondition ( nr_pages > 0 );
	function_precondition ( p != NULL );

	if ( (ppn + nr_pages) >= bootmemalloc->nr_pages )
		return __sys_Status_ERROR_Out_Of_Memory;

	if ( bitmap_test_nr_bits_set(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages) ) {

		const phys_addr_t physaddr = mm_physaddr_of_ppn(ppn);

		bitmap_clear_nr_bits(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages);
		*p = physaddr;

		const mm_page_permissions_t permissions	= __mm_to_page_permissions(mm_page_access_Readable | mm_page_access_Writable);
		const mm_page_attributes_t attribs			= __mm_to_page_attributes(mm_page_attribute_Cacheable);

		if ( unlikely ( __ulong_check_for_multiplication_overflow(nr_pages, PAGE_SIZE) ) )
			return __sys_Status_ERROR_Overflow;

		address_space_t *const kern_addrspace = upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace);

		assert ( kern_addrspace != NULL );

		if ( map ) {

			debug_printf_trace("mapping the freelist (physaddr=%pa,size=%zu,virtaddr=%p,permission=0x%lx,attributes=0x%lx) into (addrspace=%p)... ",
				physaddr, nr_pages * PAGE_SIZE, kern_addrspace, permissions, attribs);

			status_t status = mm_map_physical_address(kern_addrspace, physaddr, nr_pages * PAGE_SIZE, permissions, attribs, NULL);

			if ( unlikely(  status != SUCCESS ) )  {
				bitmap_set_nr_bits(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages);
				debug_printf_trace("could not reserve %zu pages to the kernel address space.", nr_pages);
				define_function_error(Status_Code_ERROR_Address_Mapping, "Could not map reserved physical pages into the kernel address space");
				return function_error_reference(Status_Code_ERROR_Address_Mapping);
			}
		}

		debug_printf_trace("reserved %zu pages (%zu bytes) of physical memory at (ppn=%lu,phys=%pa,virt=%p).",
			nr_pages, nr_pages * PAGE_SIZE, ppn, *p, mm_phys_to_virt_addr(*p));

		return SUCCESS;
	}

	return __sys_Status_ERROR_Out_Of_Memory;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : reserve_bootmem_pages_any
 * Description   : Reserve a number of pages (@nr_pages) in the bootstrap memory allocator @bootmemalloc in any
 *                 available pages starting from a given page frame number (ppn).
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @bootmemalloc - The bootstrap memory allocator to allocate with.
 *                 @ppn_from     - The page frame number to start the search from.
 *                 @nr_pages     - The number of pages to allocate.
 *                 @p            - Pointer to receive the physical base address of the pages allocated.
 * Return        : Return the physical address of the page reserved (@p).
 ***************************************************************************************************************/

static status_t
reserve_bootmem_pages_any (bootmemory_allocator_t *const bootmemalloc, const mm_ppn_t ppn_from,
									const unsigned long nr_pages, phys_addr_t *const p, bool map)
{
	debug_printf_function_trace("bootmemalloc=%p,ppn_from=%lu,nr_pages=%zu,p=%p,map=%d",
		bootmemalloc, ppn_from, nr_pages, p, map);

	function_precondition ( bootmemalloc != NULL );
	function_precondition ( nr_pages > 0 );
	function_precondition ( p != NULL );

	if ( (ppn_from + nr_pages) >= bootmemalloc->nr_pages )
		return __sys_Status_ERROR_Out_Of_Memory;

	for (
		unsigned long bit_sidx = bitmap_ffs_from_bit(&bootmemalloc->pages_freelist_bitmap, ppn_from);
		bit_sidx < bitmap_numofbits(&bootmemalloc->pages_freelist_bitmap);
		bit_sidx = bitmap_ffs_from_bit(&bootmemalloc->pages_freelist_bitmap, bit_sidx + 1) )
	{
		if ( (bit_sidx + nr_pages) >= bootmemalloc->nr_pages ) break;
		if ( reserve_bootmem_pages_at_ppn(bootmemalloc, bit_sidx, nr_pages, p, map) == SUCCESS ) return SUCCESS;
		bit_sidx = bit_sidx + nr_pages - 1;	/* nr_pages >= 1 -> nr_pages - 1 >= 0 */
	}

	return __sys_Status_ERROR_Out_Of_Memory;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : release_bootmem_pages
 * Description   : Release a number of pages (@nr_pages) from a bootstrap memory allocator @bootmemalloc
 *                 starting from a given page frame number (ppn) that were previously reserved by the
                   reserve_bootmem_pages function.
 ***************************************************************************************************************/

static status_t
release_bootmem_pages (bootmemory_allocator_t *const bootmemalloc, const mm_ppn_t ppn, const unsigned long nr_pages, bool unmap)
{
	debug_printf_function_trace("bootmemalloc=%p,ppn=%lu,nr_pages=%zu,unmap=%d", bootmemalloc, ppn, nr_pages, unmap);

	function_precondition ( bootmemalloc != NULL );
	function_precondition ( nr_pages > 0 );

	if ( (ppn + nr_pages) >= bootmemalloc->nr_pages )
		return __sys_Status_ERROR_Out_Of_Memory;

	if ( unlikely ( !bitmap_test_nr_bits_cleared(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages) ) ) {
		debug_printf_trace("ERROR: Trying to release memory pages (phys=%pa,virt=%p,nr_pages=%zu) which is(are) already freed.\n",
			mm_physaddr_of_ppn(ppn), mm_virtaddr_of_ppn(ppn), nr_pages);
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Attempt to release already freed page(s)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	bitmap_set_nr_bits(&bootmemalloc->pages_freelist_bitmap, ppn, nr_pages);

	if ( unmap ) {
		if ( unlikely ( __ulong_check_for_multiplication_overflow(ppn, PAGE_SIZE) ) )
			return __sys_Status_ERROR_Overflow;

		const phys_addr_t physaddr = ppn * PAGE_SIZE;
		status_t status = mm_unmap_physical_address(__sys_kernel_addrspace, physaddr, nr_pages * PAGE_SIZE);

		if ( unlikely(status != SUCCESS) )  {
			define_function_error(Status_Code_ERROR_Address_Mapping, "Could not unmap physical page(s) from the kernel address space");
			return function_error_reference(Status_Code_ERROR_Address_Mapping);
		}
	}

	debug_printf_trace("released %zu pages (%zu bytes) of physical memory at (ppn=%lu,phys=%pa,virt=%p).",
		nr_pages, nr_pages * PAGE_SIZE, ppn, mm_physaddr_of_ppn(ppn), mm_virtaddr_of_ppn(ppn));

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
