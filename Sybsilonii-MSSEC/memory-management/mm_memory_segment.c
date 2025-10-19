
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mm_memory_segment.c                                                             **
 **  Description: The memory segment artifact describing a virtually or physically contiguous     **
 **               region of memory.                                                               **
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
#include <memory-management/mm_memory_segment.h>
#include <memallocate_aligned.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description function prototypes (private) ░░░▒▒▓█  |                           //
 //  V                                                                  V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	memory_segment_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		memory_segment_destructor	(void *const self);

static mm_memory_segment_t * memory_segment_init (mm_memory_segment_t* memseg, const __oca_memory_segment_construction_arguments_t* msca);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const mm_memory_segment_t _MemorySegmentClass_ = {
	._baseclass_ = {
		.name				= "mm_memory_segment",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= memory_segment_constructor,
			.destruct	= memory_segment_destructor,
			.size			= sizeof(mm_memory_segment_t),
			.alignment	= alignof(mm_memory_segment_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_MemorySegmentClass_,
		},
	},
};

const mm_memory_segment_t *const __class_MemorySegment = &_MemorySegmentClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : mm_map_memory_segment
 * Description   : Map a given memory segment @segment into the virtual address space of of the address space @addrspace.
 *************************************************************************************************************************/

extern status_t
mm_map_memory_segment (mm_memory_segment_t* segment, address_space_t* addrspace)
{
	debug_printf_function_trace("segment=%p,addrspace=%p", segment, addrspace);

	function_precondition ( addrspace != NULL );
	function_precondition ( segment != NULL );

	if ( segment->seg_size == 0 )
		return SUCCESS;

	debug_printf_trace("Mapping memory segment ‘%s’ at viraddr [0x%lx, 0x%lx] size %'zu bytes into physaddr [%pa, %pa] permissions 0x%lx, attributes 0x%lx of address space ‘%s’ (%p)... ",
		mm_memory_segment_name(segment), segment->seg_address.virtual.base.pointer, segment->seg_address.virtual.end,
		segment->seg_size, segment->seg_address.physical.base.address, segment->seg_address.physical.end,
		segment->seg_permissions, segment->seg_attributes, object_name(addrspace), addrspace);

	status_t status = mm_map_virtual_address(addrspace,
														  segment->seg_address.virtual.base.pointer,		/* segment's location in the virtual address space */
														  segment->seg_address.physical.base.address,	/* segment's location in physical memory */
														  segment->seg_size,										/* segment's address space size */
														  __mm_segment_to_page_permissions(segment->seg_permissions)	/* access permissions */,
														  __mm_segment_to_page_attributes(segment->seg_attributes) 		/* special attributes */, NULL);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: memory segment ‘%s’ could not be mapped into virtual address [0x%lx, 0x%lx] size %'zu bytes, permissions 0x%lx, attributes 0x%lx of address space ‘%s’ (%p): %s ! ",
			mm_memory_segment_name(segment), segment->seg_address.virtual.base.pointer, segment->seg_address.virtual.end,
			segment->seg_size, segment->seg_permissions, segment->seg_attributes, object_name(addrspace), addrspace, _error_description(status));
		return status;
	}

	debug_printf_trace("SUCCESS: memory segment ‘%s’ was mapped successfully into virtual address [0x%lx, 0x%lx] size %'zu bytes, permissions 0x%lx, attributes 0x%lx of address space ‘%s’ (%p).",
		mm_memory_segment_name(segment), segment->seg_address.virtual.base.pointer, segment->seg_address.virtual.end,
		segment->seg_size, segment->seg_permissions, segment->seg_attributes, object_name(addrspace), addrspace);

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************************
 * Function Name : mm_unmap_memory_segment
 * Description   : Remove a given virtual address mapping of the given memory segment @segment from the address space @addrspace.
 *********************************************************************************************************************************/

extern status_t
mm_unmap_memory_segment (mm_memory_segment_t* segment, address_space_t* addrspace)
{
	debug_printf_function_trace("segment=%p,addrspace=%p", segment, addrspace);

	function_precondition ( addrspace != NULL );
	function_precondition ( segment != NULL );

	if ( segment->seg_size == 0 )
		return SUCCESS;

	return mm_unmap_virtual_address(addrspace, segment->seg_address.virtual.base.pointer, segment->seg_size);
}

/* ________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************************
 * Function Name : mm_remap_memory_segment
 * Description   : Re-apply a given virtual address mapping of the given memory segment @segment from the address space @addrspace.
 ***********************************************************************************************************************************/

extern status_t
mm_remap_memory_segment (mm_memory_segment_t* segment, address_space_t* addrspace)
{
	debug_printf_function_trace("segment=%p,addrspace=%p", segment, addrspace);

	function_precondition ( addrspace != NULL );
	function_precondition ( segment != NULL );

	if ( segment->seg_size == 0 )
		return SUCCESS;

	mm_unmap_memory_segment(segment, addrspace);
	return mm_map_memory_segment(segment, addrspace);
}

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************************
 * Function Name : mm_map_memory_segment_into_page_table
 * Description   : This is the same as `mm_map_memory_segment' but installs the mapping into a specific page table @page_table
 *                 instead of into an address space.
 ******************************************************************************************************************************/

extern status_t
mm_map_memory_segment_into_page_table (mm_memory_segment_t* segment, mm_page_table_t* page_table)
{
	debug_printf_function_trace("segment=%p,page_table=%p", segment, page_table);

	function_precondition ( page_table != NULL );
	function_precondition ( segment != NULL );

	if ( segment->seg_size == 0 )
		return SUCCESS;

	return mm_map_virtual_address_into_page_table(page_table, segment->seg_address.virtual.base.pointer, segment->seg_address.physical.base.address, segment->seg_size,
																 __mm_segment_to_page_permissions(segment->seg_permissions), __mm_segment_to_page_attributes(segment->seg_attributes), NULL);
}

/* ____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************************
 * Function Name : mm_unmap_memory_segment_from_page_table
 * Description   : This is the same as `mm_unmap_memory_segment' but removes the mapping from a specific page table @page_table
 *                 instead of from an address space.
 *******************************************************************************************************************************/

extern status_t
mm_unmap_memory_segment_from_page_table (mm_memory_segment_t* segment, mm_page_table_t* page_table)
{
	debug_printf_function_trace("segment=%p,page_table=%p", segment, page_table);

	function_precondition ( page_table != NULL );
	function_precondition ( segment != NULL );

	if ( segment->seg_size == 0 )
		return SUCCESS;

	return mm_unmap_virtual_address_from_page_table(page_table, segment->seg_address.virtual.base.pointer, segment->seg_size);
}

/* _____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************************
 * Function Name : mm_remap_memory_segment_into_page_table
 * Description   : Re-apply a given virtual address mapping of the given memory segment @segment into the given page table.
 ********************************************************************************************************************************/

extern status_t
mm_remap_memory_segment_into_page_table (mm_memory_segment_t* segment, mm_page_table_t* page_table)
{
	debug_printf_function_trace("segment=%p,page_table=%p", segment, page_table);

	function_precondition ( page_table != NULL );
	function_precondition ( segment != NULL );

	if ( segment->seg_size == 0 )
		return SUCCESS;

	mm_unmap_memory_segment_from_page_table(segment, page_table);
	return mm_map_memory_segment_into_page_table(segment, page_table);
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : mm_map_memory_segments_list
 * Description   : Map a given memory segments_list into the virtual address space of of the address space @addrspace.
 *************************************************************************************************************************/

extern status_t
mm_map_memory_segments_list (__mm_memory_segments_list_t* segments_list, address_space_t* addrspace)
{
	debug_printf_function_trace("segments_list=%p,addrspace=%p", segments_list, addrspace);

	function_precondition ( addrspace != NULL );
	function_precondition ( segments_list != NULL );
	function_precondition ( segments_list->msl_nr_segments > 0 );

	debug_printf_trace("mapping the memory segments list %p into the address space ‘%s’ (%p)... ", segments_list, object_name(addrspace), addrspace);

	status_t overall_status = SUCCESS;//, status;
	__mm_memory_segment_entry_t* seg_iter;

	for_each_memory_segment(segments_list, seg_iter) {
		function_precondition ( seg_iter != NULL );
#if 1
		mm_map_memory_segment(seg_iter->mse_segment, addrspace);
#else
		if ( unlikely ( (status = mm_map_memory_segment(seg_iter->mse_segment, addrspace)) != SUCCESS ) )
			overall_status = status;
#endif
	}

	if ( unlikely ( overall_status != SUCCESS ) ) {
		debug_printf_trace("ERROR: memory segments list %p could not be mapped completely into address space ‘%s’ (%p): %s ! ",
								 segments_list, object_name(addrspace), addrspace, _error_description(overall_status));
		return overall_status;
	}

	debug_printf_trace("SUCCESS: memory segments list %p was mapped successfully into the address space ‘%s’ (%p).", segments_list, object_name(addrspace), addrspace);

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************************
 * Function Name : mm_unmap_memory_segments_list
 * Description   : Remove a given virtual address mapping of the given memory segments list from the address space @addrspace.
 *********************************************************************************************************************************/

extern status_t
mm_unmap_memory_segments_list (__mm_memory_segments_list_t* segments_list, address_space_t* addrspace)
{
	debug_printf_function_trace("segments_list=%p,addrspace=%p", segments_list, addrspace);

	function_precondition ( addrspace != NULL );
	function_precondition ( segments_list != NULL );
	function_precondition ( segments_list->msl_nr_segments > 0 );

	debug_printf_trace("unmapping the memory segments list %p from the address space ‘%s’ (%p)... ", segments_list, object_name(addrspace), addrspace);

	status_t overall_status = SUCCESS, status;
	__mm_memory_segment_entry_t* seg_iter;

	for_each_memory_segment(segments_list, seg_iter) {
		function_precondition ( seg_iter != NULL );
		if ( unlikely ( (status = mm_unmap_memory_segment(seg_iter->mse_segment, addrspace)) != SUCCESS ) )
			overall_status = status;
	}

	if ( unlikely ( overall_status != SUCCESS ) ) {
		debug_printf_trace("ERROR: memory segments list %p could not be unmapped completely from address space ‘%s’ (%p): %s ! ",
			segments_list, object_name(addrspace), addrspace, _error_description(status));
		return overall_status;
	}

	debug_printf_trace("SUCCESS: memory segments list %p was unmapped successfully from the address space ‘%s’ (%p).", segments_list, object_name(addrspace), addrspace);

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : mm_remap_memory_segments_list
 * Description   : Re-map a given memory segments_list into the virtual address space of of the address space @addrspace.
 *************************************************************************************************************************/

extern status_t
mm_remap_memory_segments_list (__mm_memory_segments_list_t* segments_list, address_space_t* addrspace)
{
	debug_printf_function_trace("segments_list=%p,addrspace=%p", segments_list, addrspace);

	function_precondition ( addrspace != NULL );
	function_precondition ( segments_list != NULL );
	function_precondition ( segments_list->msl_nr_segments > 0 );

	mm_unmap_memory_segments_list(segments_list, addrspace);
	return mm_map_memory_segments_list(segments_list, addrspace);
}

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************************
 * Function Name : mm_map_memory_segments_list_into_page_table
 * Description   : This is the same as `mm_map_memory_segment' but installs the mapping into a specific page table @page_table
 *                 instead of into an address space.
 ******************************************************************************************************************************/

extern status_t
mm_map_memory_segments_list_into_page_table (__mm_memory_segments_list_t* segments_list, mm_page_table_t* page_table)
{
	debug_printf_function_trace("segments_list=%p,page_table=%p", segments_list, page_table);

	function_precondition ( page_table != NULL );
	function_precondition ( segments_list != NULL );
	function_precondition ( segments_list->msl_nr_segments > 0 );

	debug_printf_trace("mapping the memory segments list %p into the page table %p... ", segments_list, page_table);

	status_t status = SUCCESS;
	__mm_memory_segment_entry_t* seg_iter;

	for_each_memory_segment(segments_list, seg_iter) {
		function_precondition ( seg_iter != NULL );
		if ( unlikely ( (status = mm_map_memory_segment_into_page_table(seg_iter->mse_segment, page_table)) != SUCCESS ) )
			break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: memory segments list %p could not be mapped completely into the page table %p: %s ! ",
								 segments_list, page_table, _error_description(status));
		return status;
	}

	debug_printf_trace("SUCCESS: memory segments list %p was mapped successfully into the page table %p.", segments_list, page_table);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************************
 * Function Name : mm_unmap_memory_segment_from_page_table
 * Description   : This is the same as `mm_unmap_memory_segment' but removes the mapping from a specific page table @page_table
 *                 instead of from an address space.
 *******************************************************************************************************************************/

extern status_t
mm_unmap_memory_segments_list_from_page_table (__mm_memory_segments_list_t* segments_list, mm_page_table_t* page_table)
{
	debug_printf_function_trace("segments_list=%p,page_table=%p", segments_list, page_table);

	function_precondition ( page_table != NULL );
	function_precondition ( segments_list != NULL );
	function_precondition ( segments_list->msl_nr_segments > 0 );

	debug_printf_trace("unmapping the memory segments list %p from the page table %p... ", segments_list, page_table);

	status_t status = SUCCESS;
	__mm_memory_segment_entry_t* seg_iter;

	for_each_memory_segment(segments_list, seg_iter) {
		function_precondition ( seg_iter != NULL );
		if ( unlikely ( (status = mm_unmap_memory_segment_from_page_table(seg_iter->mse_segment, page_table)) != SUCCESS ) )
			break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: memory segments list %p could not be unmapped completely from the page table %p: %s ! ",
								 segments_list, page_table, _error_description(status));
		return status;
	}

	debug_printf_trace("SUCCESS: memory segments list %p was unmapped successfully from the page table %p.", segments_list, page_table);

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************************
 * Function Name : mm_remap_memory_segments_list_into_page_table
 * Description   : Re-map a given memory segments_list into the virtual address space of of the address space @addrspace.
 *************************************************************************************************************************/

extern status_t
mm_remap_memory_segments_list_into_page_table (__mm_memory_segments_list_t* segments_list, mm_page_table_t* page_table)
{
	debug_printf_function_trace("segments_list=%p,page_table=%p", segments_list, page_table);

	function_precondition ( page_table != NULL );
	function_precondition ( segments_list != NULL );
	function_precondition ( segments_list->msl_nr_segments > 0 );

	mm_unmap_memory_segments_list_from_page_table(segments_list, page_table);
	return mm_map_memory_segments_list_into_page_table(segments_list, page_table);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : memory_segment_init
 * Description   : Initialize a memory segment @memseg over the given physical address and map it to .
 **************************************************************************************************************/

static mm_memory_segment_t *
memory_segment_init (mm_memory_segment_t* memseg, const __oca_memory_segment_construction_arguments_t *const msca)
{
	debug_printf_function_trace("memseg=%p,msca=%p", memseg, msca);

	function_precondition ( memseg != NULL );
	function_precondition ( msca != NULL );

	debug_printf_trace("memseg=%p,allocator=%p,seg_size=%lu,seg_alignment=%lu,permissions=0x%lx,attributes=0x%lx",
							 memseg, msca->memory_allocator, msca->seg_size, msca->seg_alignment, msca->permissions, msca->attributes);

	function_precondition ( msca->seg_size > 0 );
	function_precondition ( msca->seg_alignment > 0 );

	memseg->physmemzone							= msca->physmemzone;
	memseg->memory_allocator					= msca->memory_allocator;
	memseg->backend_memory						= NULL;
	memseg->backend_pageblock_descriptor	= NULL;
	memseg->seg_size								= msca->seg_size;
	memseg->seg_alignment						= msca->seg_alignment;
	memseg->seg_permissions						= msca->permissions;
	memseg->seg_attributes						= msca->attributes;

	return memseg;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_segment_constructor (memory_segment::constructor)
 * Description   : This is the constructor function for the class memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the memory_segment class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed memory_segment.
 *                 @parent - The parent of the constructed memory_segment or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the memory_segment.
 * Return        : A pointer to the newly initialized memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed memory_segments, therefore the memory for the memory_segment (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
memory_segment_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	mm_memory_segment_t *const self_memory_segment = self;
	const __oca_memory_segment_construction_arguments_t *const msca = (__oca_memory_segment_construction_arguments_t *) vargs;

	function_precondition ( msca != NULL );

	/* construction of the memory_segment's part of the object */
	mm_memory_segment_t *const memseg = memory_segment_init (self_memory_segment, msca);

	if ( unlikely ( _isError(memseg) ) && status != NULL )
		*status = _status_of_Error(memseg);

	return memseg;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_segment_destructor (memory_segment::destructor)
 * Description   : This is the destructor function for the class memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the memory_segment class to be destroyed.
 * Return        : A pointer to a constructed memory_segment (memory_segment whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
memory_segment_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(mm_memory_segment_t*,self) != &_MemorySegmentClass_ );

	mm_memory_segment_t *const memseg = static_cast(mm_memory_segment_t*,self);

	function_precondition ( memseg->memory_allocator != NULL);
	function_precondition ( memseg->memory_allocator->free != NULL);

	if ( memseg->backend_memory != NULL )
		memfree_aligned(memseg->backend_memory, memseg->memory_allocator);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
