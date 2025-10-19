
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/segments/mm_program_segment.c                                 **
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
#include <memory-management/segments/mm_program_memory_segment.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <error-handling/error.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	program_memory_segment_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		program_memory_segment_destructor	(void *const self);

static mm_program_memory_segment_t * program_memory_segment_init
	(mm_program_memory_segment_t* memseg, const __oca_program_memory_segment_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const mm_memory_segment_t _MemorySegmentClass_;

const mm_program_memory_segment_t _ProgramMemorySegmentClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "mm_program_memory_segment",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= program_memory_segment_constructor,
			.destruct	= program_memory_segment_destructor,
			.size			= sizeof(mm_program_memory_segment_t),
			.alignment	= alignof(mm_program_memory_segment_t),
			.base			= (type_descriptor_t *) &_MemorySegmentClass_,
			.Type			= &_ProgramMemorySegmentClass_,
		},
	},
};

const mm_program_memory_segment_t *const __class_ProgramMemorySegment = &_ProgramMemorySegmentClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : program_memory_segment_constructor (program_memory_segment::constructor)
 * Description   : This is the constructor function for the class program_memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the program_memory_segment class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed program_memory_segment.
 *                 @parent - The parent of the constructed program_memory_segment or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the program_memory_segment.
 * Return        : A pointer to the newly initialized program_memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed program_memory_segments, therefore the memory for the program_memory_segment (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
program_memory_segment_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	mm_program_memory_segment_t *const self_memory_segment = self;
	const __oca_program_memory_segment_construction_arguments_t *const creation_arguments = (__oca_program_memory_segment_construction_arguments_t *) vargs;

	ON_DEBUG ( const mm_memory_segment_t *const _memseg = upcast(mm_memory_segment_t,__class_MemorySegment,self_memory_segment) );
	function_precondition ( _memseg->backend_memory == NULL );	/* base class should have skipped memory allocation. */

	/* construction of the program_memory_segment's part of the object */
	mm_program_memory_segment_t *const memseg = program_memory_segment_init(self_memory_segment, creation_arguments);

	if ( unlikely ( memseg == NULL || _isError(memseg) ) )
		if ( status != NULL )
			*status = _status_of_Error(memseg);

	return memseg;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : program_memory_segment_destructor (program_memory_segment::destructor)
 * Description   : This is the destructor function for the class program_memory_segment.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the program_memory_segment class to be destroyed.
 * Return        : A pointer to a constructed program_memory_segment (program_memory_segment whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
program_memory_segment_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(mm_program_memory_segment_t*,self) != &_ProgramMemorySegmentClass_ );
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
 * Function Name : program_memory_segment_init
 * Description   : Initialize a memory segment @memseg over the given program address and map it to .
 **************************************************************************************************************/

static mm_program_memory_segment_t *
program_memory_segment_init (mm_program_memory_segment_t *const memseg, const __oca_program_memory_segment_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("memseg=%p,creation_arguments=%p", memseg, creation_arguments);

	function_precondition ( memseg != NULL );
	function_precondition ( creation_arguments != NULL );

	ON_DEBUG ( mm_memory_segment_t *const _memseg = upcast(mm_memory_segment_t,__class_MemorySegment,memseg) );

	function_precondition ( _memseg->backend_memory == NULL );	/* base class should have skipped memory allocation. */
	function_precondition ( _memseg->backend_pageblock_descriptor == NULL );	/* base class should have skipped memory allocation. */

	memseg->address_space = NULL;

	return memseg;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
