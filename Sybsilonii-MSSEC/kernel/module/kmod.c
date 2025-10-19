
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kmod.c                                                                          **
 **  Description: This is the implementation of the processor class's methods (the constructor    **
 **               and destructor, etc.)                                                           **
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <module/kmod.h>
#include <assertion.h>
#include <compiler.h>
#include <debugging.h>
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

static void*	kmod_kernel_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		kmod_kernel_destructor	(void *const self);

static __kmod_kernel_module_t* kmod_kernel_init
	(__kmod_kernel_module_t *const module, const __oca_kmod_kernel_module_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const __kmod_kernel_module_t _kmod_KernelModuleClass_ = {
	._baseclass_ = {
		.name				= "__class_kmod_KernelModule",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= kmod_kernel_constructor,
			.destruct	= kmod_kernel_destructor,
			.size			= sizeof(_kmod_KernelModuleClass_),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_kmod_KernelModuleClass_,
		},
	},
};

const __kmod_kernel_module_t *const __class_kmod_KernelModule = &_kmod_KernelModuleClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __kmod_map_kernel_module
 * Description   : Map a given kernel module @kmod into the address space @addrspace.
 *********************************************************************************************************/

extern status_t
__kmod_map_kernel_module (__kmod_kernel_module_t *const kmod, address_space_t *const addrspace)
{
	debug_printf_function_trace("kmod=%p,addrspace=%p", kmod, addrspace);

	function_precondition ( kmod != NULL );
	function_precondition ( addrspace != NULL );

	return SUCCESS;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __kmod_unmap_kernel_module
 * Description   : Unmap a given kernel module @kmod from the address space @addrspace.
 *********************************************************************************************************/

extern status_t
__kmod_unmap_kernel_module (__kmod_kernel_module_t *const kmod, address_space_t *const addrspace)
{
	debug_printf_function_trace("kmod=%p,addrspace=%p", kmod, addrspace);

	function_precondition ( kmod != NULL );
	function_precondition ( addrspace != NULL );

	return SUCCESS;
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
 * Function Name : kmod_kernel_constructor (__kmod_kernel_module_t::constructor)
 * Description   : This is the constructor function for the objfmt_elf class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class objfmt_elf to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed objfmt_elf.
 *                 @parent - The parent of the constructed objfmt_elf or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the objfmt_elf.
 * Return        : A pointer to the newly initialized objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed objfmt_elf, therefore the memory for the objfmt_elf (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
kmod_kernel_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__kmod_kernel_module_t *const self_kmod = self;

	const __oca_kmod_kernel_module_construction_arguments_t *const creation_arguments =
		(__oca_kmod_kernel_module_construction_arguments_t *) vargs;

	/* construction of the objfmt_elf's part of the object */
	return kmod_kernel_init (self_kmod, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kmod_kernel_destructor (__kmod_kernel_module_t::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
kmod_kernel_destructor (void *const self)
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

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : init
 * Description   : Initialize a newly allocated objfmt_elf and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new objfmt_elf.
 ******************************************************************************************/

static __kmod_kernel_module_t*
kmod_kernel_init (__kmod_kernel_module_t *const kmod, const __oca_kmod_kernel_module_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("kmod=%p,creation_arguments=%p", kmod, creation_arguments);

	function_precondition ( kmod != NULL );
	function_precondition ( creation_arguments != NULL );

	return kmod;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
