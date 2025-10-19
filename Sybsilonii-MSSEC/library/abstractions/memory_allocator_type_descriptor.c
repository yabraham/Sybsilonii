
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory_allocator_t_descriptor.c                                              **
 **  Description: This is the implementation of the memory allocator class's methods (the constr- **
 **               -uctor and destructor, etc.)                                                    **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	memory_allocator_t_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		memory_allocator_t_destructor		(void *const self);

static memory_allocator_t* memory_allocator_t_init
	(memory_allocator_t* obj, status_t* status, const __oca_memory_allocator_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _MemoryAllocatorClass_ = {
	.name				= "memory_allocator_class",
	._baseclass_	= { /* override the derived superclass object's methods and member variables */
		.construct	= memory_allocator_t_constructor,
		.destruct	= memory_allocator_t_destructor,
		.size			= sizeof(memory_allocator_t),
		.alignment	= alignof(memory_allocator_t),
		.base			= (type_descriptor_t *) &_Object_Type_,
		.Type			= &_MemoryAllocatorClass_,
	},
};

const object_t *const __class_MemoryAllocator = &_MemoryAllocatorClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_allocator_t_constructor (memory_allocator_t::constructor)
 * Description   : This is the constructor function for the class memory_allocator_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the memory_allocator_t class to be initialized (constructed).
 *                 @status - Status memory_allocator_t to receive the status memory_allocator_t of the memory_allocator_t construction.
 *                 @name   - The name to give to the constructed memory_allocator_t.
 *                 @parent - The parent of the constructed memory_allocator_t or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the memory_allocator_t.
 * Return        : A pointer to the newly initialized memory_allocator_t.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed memory_allocator_ts, therefore the memory for the memory_allocator_t (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
memory_allocator_t_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	memory_allocator_t *const self_memory_allocator_t = self;

	const __oca_memory_allocator_construction_arguments_t *const creation_arguments =
		(__oca_memory_allocator_construction_arguments_t *) vargs;

	function_precondition ( creation_arguments != NULL );

	/* construct the memory_allocator_t (initialize) */
	return memory_allocator_t_init (self_memory_allocator_t, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_allocator_t_destructor (memory_allocator_t::destructor)
 * Description   : This is the destructor function for the class memory_allocator_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the memory_allocator_t class to be destroyed.
 * Return        : A pointer to a constructed memory_allocator_t (memory_allocator_t whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
memory_allocator_t_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : memory_allocator_t_init
 * Description   : Initialize a newly allocated memory_allocator_t and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for creating the new memory_allocator_t.
 ******************************************************************************************/

static memory_allocator_t *
memory_allocator_t_init (memory_allocator_t *const allocator, status_t *const status,
								 const __oca_memory_allocator_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("memory_allocator_t=%p,status=%p,creation_arguments=%p", allocator, status, creation_arguments);

	function_precondition ( allocator != NULL );
	function_precondition ( creation_arguments != NULL );

	if ( status != NULL )
		*status = SUCCESS;

	return allocator;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
