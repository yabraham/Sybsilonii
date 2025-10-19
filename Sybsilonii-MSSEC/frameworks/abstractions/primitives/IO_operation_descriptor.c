
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    IO_operation_descriptor.c                                                       **
 **  Description: This is the implementation of the HAL I/O operation descriptor.                 **
 **  ___________________________________________________________________________________________  **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <primitives/IO_operation_descriptor.h>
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

static void*	IO_operation_descriptor_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		IO_operation_descriptor_destructor	(void *const self);

static IO_operation_descriptor_t* IO_operation_descriptor_init
	(IO_operation_descriptor_t *const iood, const __oca_IO_operation_descriptor_construction_arguments_t* ioodca);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const resource_t _Resource_Type_;

const IO_operation_descriptor_t _IO_OperationDescriptorClass_ = {
	._baseclass_ = {
		.name				= "IO_operation_descriptor",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= IO_operation_descriptor_constructor,
			.destruct	= IO_operation_descriptor_destructor,
			.size			= sizeof(IO_operation_descriptor_t),
			.alignment	= alignof(IO_operation_descriptor_t),
			.base			= (type_descriptor_t *) &_Resource_Type_,
			.Type			= &_IO_OperationDescriptorClass_,
		},
	},
};

const IO_operation_descriptor_t *const __class_IO_Operation_Descriptor = &_IO_OperationDescriptorClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_operation_descriptor_constructor (IO_operation_descriptor::constructor)
 * Description   : This is the constructor function for the IO_operation_descriptor class.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class IO_operation_descriptor to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed IO_operation_descriptor.
 *                 @parent - The parent of the constructed IO_operation_descriptor or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the IO_operation_descriptor.
 * Return        : A pointer to the newly initialized IO_operation_descriptor.
 * --------------------------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated IO_operation_descriptor and make it a
 *                 constructed IO_operation_descriptor, therefore the IO_operation_descriptor for the
 *                 IO_operation_descriptor (@self) itself should have already been allocated before the constructor
 *                 is called!
 **********************************************************************************************************************/

static void*
IO_operation_descriptor_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	IO_operation_descriptor_t *const self_IO_operation_descriptor = self;

	const __oca_IO_operation_descriptor_construction_arguments_t *const creation_arguments =
		(__oca_IO_operation_descriptor_construction_arguments_t *) vargs;

	/* construction of the IO_operation_descriptor's part of the object */
	return IO_operation_descriptor_init (self_IO_operation_descriptor, creation_arguments);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : IO_operation_descriptor_destructor (IO_operation_descriptor::destructor)
 * Description   : This is the destructor function for the class IO_operation_descriptor.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the IO_operation_descriptor class to be destroyed.
 * Return        : A pointer to a constructed IO_operation_descriptor (IO_operation_descriptor whose constructor
 *                 was called successfully)
 * ---------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any IO_operation_descriptor allocated for it (@self) by the
 *                 user rather only its own resources are released back to the system.
 *****************************************************************************************************************/

static void
IO_operation_descriptor_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : IO_operation_descriptor_init
 * Description   : Initialize a newly allocated IO_operation_descriptor and acquire IO_operation_descriptor.
 * ---------------------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough IO_operation_descriptor for the new IO_operation_descriptor.
 *****************************************************************************************************************/

static IO_operation_descriptor_t *
IO_operation_descriptor_init (IO_operation_descriptor_t *const iood, const __oca_IO_operation_descriptor_construction_arguments_t *const ioodca)
{
	debug_printf_function_trace("iood=%p,ioodca=%p", iood, ioodca);
	function_precondition ( iood != NULL );
	function_precondition ( ioodca != NULL );
	return iood;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
