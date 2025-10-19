
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/segments/mm_virtual_segment.c                                 **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/segments/mm_virtual_memory_segment.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	virtual_memory_segment_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		virtual_memory_segment_destructor	(void *const self);

static mm_virtual_memory_segment_t * virtual_memory_segment_init
	(mm_virtual_memory_segment_t* memseg, const __oca_virtual_memory_segment_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const mm_memory_segment_t _MemorySegmentClass_;

const mm_virtual_memory_segment_t _VirtualMemorySegmentClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "mm_virtual_memory_segment",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= virtual_memory_segment_constructor,
			.destruct	= virtual_memory_segment_destructor,
			.size			= sizeof(mm_virtual_memory_segment_t),
			.alignment	= alignof(mm_virtual_memory_segment_t),
			.base			= (type_descriptor_t *) &_MemorySegmentClass_,
			.Type			= &_VirtualMemorySegmentClass_,
		},
	},
};

const mm_virtual_memory_segment_t *const __class_VirtualMemorySegment = &_VirtualMemorySegmentClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : virtual_memory_segment_init
 * Description   : Initialize a memory segment @memseg over the given virtual address and map it to .
 **************************************************************************************************************/

static mm_virtual_memory_segment_t *
virtual_memory_segment_init (mm_virtual_memory_segment_t *const memseg, const __oca_virtual_memory_segment_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("memseg=%p,creation_arguments=%p", memseg, creation_arguments);

	function_precondition ( memseg != NULL );
	function_precondition ( creation_arguments != NULL );

	mm_memory_segment_t *const _memseg = upcast(mm_memory_segment_t,__class_MemorySegment,memseg);

	const virt_addr_t virt_base	= creation_arguments->virtual_base_address;
	const unsigned long seg_size	= _memseg->seg_address.virtual.end.address - _memseg->seg_address.virtual.base.address + 1;

	function_precondition ( seg_size > 0 );

// TODO: Change _memseg->backend_pageset to !empty or something similar */
//	function_precondition ( _memseg->backend_pageset != NULL );

	virt_addr_t virt_end = virt_base + seg_size - 1;

	_memseg->seg_address.virtual.base.address	= virt_base;
	_memseg->seg_address.virtual.end.address		= virt_end;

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
 * Function Name : virtual_memory_segment_constructor (virtual_memory_segment::constructor)
 * Description   : This is the constructor function for the class virtual_memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the virtual_memory_segment class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed virtual_memory_segment.
 *                 @parent - The parent of the constructed virtual_memory_segment or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the virtual_memory_segment.
 * Return        : A pointer to the newly initialized virtual_memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed virtual_memory_segments, therefore the memory for the virtual_memory_segment (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
virtual_memory_segment_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	mm_virtual_memory_segment_t *const self_memory_segment = self;
	const __oca_virtual_memory_segment_construction_arguments_t *const creation_arguments = (__oca_virtual_memory_segment_construction_arguments_t *) vargs;

	/* construction of the virtual_memory_segment's part of the object */
	mm_virtual_memory_segment_t *const memseg = virtual_memory_segment_init (self_memory_segment, creation_arguments);

	if ( unlikely ( _isError(memseg) ) && status != NULL )
		*status = _status_of_Error(memseg);

	return memseg;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : virtual_memory_segment_destructor (virtual_memory_segment::destructor)
 * Description   : This is the destructor function for the class virtual_memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the virtual_memory_segment class to be destroyed.
 * Return        : A pointer to a constructed virtual_memory_segment (virtual_memory_segment whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
virtual_memory_segment_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(mm_virtual_memory_segment_t*,self) != &_VirtualMemorySegmentClass_ );
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
