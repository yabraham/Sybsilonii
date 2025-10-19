
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    associative_container_type_descriptor.c                                         **
 **  Description: This is the implementation of the associative (i.e. ordered) container class's  **
 **               methods (the constructor and destructor, etc.)                                  **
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

#include <library/associative_container.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	associative_container_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		associative_container_destructor		(void *const self);

static associative_container_t* associative_container_init
	 (associative_container_t* C, status_t* status, const __oca_associative_container_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object_t _Object_Type_;

const object _AssociativeContainerAbstractClass_ = {
	.name				= "associative_container_abstract_class",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= associative_container_constructor,
		.destruct	= associative_container_destructor,
		.size			= sizeof(associative_container_t),
		.alignment	= alignof(associative_container_t),
		.base			= (type_descriptor_t *) &_Object_Type_,
		.Type			= &_AssociativeContainerAbstractClass_,
	},
};

const object *const __class_abstract_AssociativeContainer = &_AssociativeContainerAbstractClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : associative_container_constructor (associative_container::constructor)
 * Description   : This is the constructor function for the class associative_container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the associative_container class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed associative_container.
 *                 @parent - The parent of the constructed associative_container or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the associative_container.
 * Return        : A pointer to the newly initialized associative_container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed associative_containers, therefore the memory for the associative_container
 *                (@self) should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
associative_container_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	associative_container_t *const self_associative_container = self;

	const __oca_associative_container_construction_arguments_t *const creation_arguments =
		(__oca_associative_container_construction_arguments_t *) vargs;

	function_precondition ( creation_arguments != NULL );

	/* construction of the associative_container's part of the object */
	return associative_container_init (self_associative_container, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : associative_container_destructor (associative_container::destructor)
 * Description   : This is the destructor function for the class associative_container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the associative_container class to be destroyed.
 * Return        : A pointer to a constructed associative_container (associative_container whose
 *                 constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
associative_container_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(object*,self) != &_AssociativeContainerAbstractClass_ );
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
 * Function Name : associative_container_init
 * Description   : Initialize a newly allocated associative_container and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new associative_container.
 ******************************************************************************************/

static associative_container_t *
associative_container_init (associative_container_t *const C, status_t *const status,
									 const __oca_associative_container_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("C=%p,status=%p,creation_arguments=%p", C, status, creation_arguments);

	function_precondition ( C != NULL );
	function_precondition ( creation_arguments != NULL );

	const memory_allocator_t *const A = creation_arguments->memory_allocator;

	debug_printf_trace("A=%p", A);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	C->A = A;

	if ( status != NULL )
		*status = SUCCESS;

	return C;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
