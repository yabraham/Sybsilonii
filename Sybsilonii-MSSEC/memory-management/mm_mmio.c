
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mm_mmio.c                                                                       **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_mmio.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/address_spaces/device_address_space.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Public functions implementation  |                                                          //
 //  V                                  V                                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : mm_mmio_map
 * ----------------------------------------------------------------------------------------------
 * Description   : Map an Memory-Mapped I/O address space into the CPU address space, bypassing
 *                 the cache hierarchy, so that direct access to the I/O device is possible via
 *                 the standard memory operations (e.g. load and store).
 ************************************************************************************************/

extern status_t
mm_mmio_map (device_address_t devaddr, size_t size, mm_page_permissions_t permissions,
				 virtual_address_t* out_virtaddr, address_space_t* addrspace)
{
	debug_printf_function_trace("devaddr=%pa,size=%zu,permissions=0x%lx,out_virtaddr=%p,addrspace=%p",
										 devaddr, size, permissions, out_virtaddr, addrspace);

	function_precondition ( size > 0 );
	function_precondition ( out_virtaddr != NULL );
	function_precondition ( addrspace != NULL );

	mm_page_attributes_t attributes = __mm_to_page_attributes(mm_page_attribute_MMIO | mm_page_attribute_Uncached);

#ifdef __ARCH_HAS_MMIO_MAP_SUPPORT__
	status_t status = __arch_mm_mmio_map(addrspace, devaddr, size, out_virtaddr, permissions, attributes);
#else
	status_t status = mm_map_physical_address(addrspace, devaddr, size, permissions, attributes, out_virtaddr);
#endif /* __ARCH_HAS_MMIO_MAP_CACHED_SUPPORT__ */

	return status;
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : mm_mmio_unmap
 * Description   : Remove a mapped Memory-Mapped I/O address space from the CPU address space.
 **********************************************************************************************/

extern void
mm_mmio_unmap (virtual_address_t virtaddr, size_t size, address_space_t* addrspace)
{
	debug_printf_function_trace("virtaddr=%p,size=%zu,addrspace=%p", virtaddr, size, addrspace);
	function_precondition ( size > 0 );
	function_precondition ( addrspace != NULL );
#ifdef __ARCH_HAS_MMIO_UNMAP_SUPPORT__
	__arch_mm_mmio_unmap(addrspace, virtaddr, size);
#else
	mm_unmap_virtual_address(addrspace, virtaddr, size);
#endif /* __ARCH_HAS_MMIO_MAP_CACHED_SUPPORT__ */
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : mm_mmio_device_map
 * --------------------------------------------------------------------------------------------------
 * Description   : Map a device memory-mapped I/O space (registers, internal memory, etc.) into the
 *                 CPU address space, either bypassing the cache hierarchy, so that direct access
 *                 to the I/O device is possible via the standard memory operations (e.g. load
 *                 and store) or programming a (hardware) cache coherency unit so that all loads
 *                 and stores will be coherent across all CPUs.
 ****************************************************************************************************/

extern status_t
mm_mmio_device_map (const device_address_space_t* src_addrspace, address_space_t* map_into_addrspace)
{
	debug_printf_function_trace("src_addrspace=%p,map_into_addrspace=%p", src_addrspace, map_into_addrspace);

	function_precondition ( src_addrspace != NULL );
	function_precondition ( map_into_addrspace != NULL );

	const unsigned int nr_segs = src_addrspace->das_nr_mmio_segs;

	for ( unsigned int seg_i = 0; seg_i < nr_segs; ++seg_i ) {

		mm_memory_segment_t *const seg = __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i]);

		virtual_address_t					virtaddr 	= seg->seg_address.virtual.base.pointer;
		const physical_address_t		devaddr	 	= seg->seg_address.physical.base.address;
		const size_t						size			= seg->seg_size;
		const mm_page_permissions_t	permissions	= __mm_segment_to_page_permissions(seg->seg_permissions);
		mm_page_attributes_t				attributes	= __mm_segment_to_page_attributes(seg->seg_attributes);

#ifdef __ARCH_HAS_MMIO_MAP_SUPPORT__
		status_t status = __arch_mm_mmio_map(map_into_addrspace, physaddr, size, &virtaddr, permissions, attributes);
#else
		__mm_page_add_attributes_mask(attributes, mm_page_attribute_MMIO | mm_page_attribute_Uncached);
		status_t status = mm_map_physical_address(map_into_addrspace, devaddr, size, permissions, attributes, &virtaddr);
#endif /* __ARCH_HAS_MMIO_MAP_CACHED_SUPPORT__ */

		if ( unlikely ( status != SUCCESS ) )
			return status;

		seg->seg_address.virtual.base.pointer	= virtaddr;
		seg->seg_address.virtual.end.pointer	= (uchar*) virtaddr + size - 1;
	}

#ifdef FUNCTION_TRACE
	for ( unsigned int seg_i = 0; seg_i < nr_segs; ++seg_i ) {
		debug_printf_trace("&das->mmio_seg[%u]=%p.", seg_i, src_addrspace->das_mmio_segtab[seg_i]);
		debug_printf_trace(" das->mmio_seg[%u].seg_address.physical.base=%pa.", seg_i, __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.physical.base.address);
		debug_printf_trace(" das->mmio_seg[%u].seg_address.physical.end=%pa.", seg_i, __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.physical.end.address);
		debug_printf_trace(" das->mmio_seg[%u].seg_size=%zu.", seg_i, __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_size);
		debug_printf_trace(" das->mmio_seg[%u].seg_address.virtual.base=%pa.", seg_i, __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.base.address);
		debug_printf_trace(" das->mmio_seg[%u].seg_address.virtual.end=%pa.", seg_i, __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.end.address);
	}
#endif /* FUNCTION_TRACE */

	function_postcondition_loop (
		for ( unsigned int seg_i = 0; seg_i < nr_segs; ++seg_i ),
			(__mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_size > 0)
			&& (__mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.physical.end.address == __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.physical.base.address + __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_size - 1)
			&& (__mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.end.pointer != NULL)
			&& (__mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.end.address == __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.base.address + __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_size - 1)
			&& (__mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.end.pointer == (uchar*)__mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_address.virtual.base.pointer + __mm_to_memory_segment(src_addrspace->das_mmio_segtab[seg_i])->seg_size - 1) );

	return SUCCESS;
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : mm_mmio_device_unmap
 * Description   : Remove a device memory-mapped I/O space from the CPU address space.
 **********************************************************************************************/

extern void
mm_mmio_device_unmap (device_address_space_t* device_address_space, address_space_t* unmap_from_addrspace)
{
	debug_printf_function_trace("device_address_space=%p,unmap_from_addrspace=%p", device_address_space, unmap_from_addrspace);

	function_precondition ( device_address_space != NULL );

	const unsigned int nr_segs = device_address_space->das_nr_mmio_segs;

	for ( unsigned int seg_i = 0; seg_i < nr_segs; ++seg_i ) {

		mm_memory_segment_t *const seg = __mm_to_memory_segment(device_address_space->das_mmio_segtab[seg_i]);

		const virtual_address_t	virtaddr = seg->seg_address.virtual.base.pointer;
		const size_t				size		= seg->seg_size;

#ifdef __ARCH_HAS_MMIO_UNMAP_SUPPORT__
		__arch_mm_mmio_unmap(device_address_space, virtaddr, size);
#else
		mm_unmap_virtual_address(__mm_to_addrspace(device_address_space), &virtaddr, size);
#endif /* __ARCH_HAS_MMIO_MAP_CACHED_SUPPORT__ */
	}
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
