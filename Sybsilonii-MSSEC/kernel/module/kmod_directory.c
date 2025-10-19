
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    module/kmod_directory.c                                                         **
 **  Description: Kernel modules directory querying and manipulating.                             **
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
#include <library/containers/map.h>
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

static void*	kmod_module_directory_constructor (void *const self, status_t *const status, va_list* vargs);
static void		kmod_module_directory_destructor (void *const self);

static __kmod_kernel_modules_directory_t* kmoddir_init
	(__kmod_kernel_modules_directory_t *const module, const __oca_kmod_modules_directory_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object_t _kmod_KernelModulesDirectoryClass_ = {
	.name				= "__class_kmod_Modules_Directory",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= kmod_module_directory_constructor,
		.destruct	= kmod_module_directory_destructor,
		.size			= sizeof(_kmod_KernelModulesDirectoryClass_),
		.base			= (type_descriptor_t *) &_Object_Type_,
		.Type			= &_kmod_KernelModulesDirectoryClass_,
	},
};

const object *const __class_kmod_Modules_Directory = &_kmod_KernelModulesDirectoryClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __kmoddir_insert_module
 * Description   : Insert a reference to the kernel module @kmod into the directory @kmoddir
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @kmod - The module to add into the directory.
 *               : @kmoddir - The directory into which the module @kmod is to be added.
 * Return        : Status object (SUCCESS if all went well).
 ************************************************************************************************************************/

extern status_t
__kmoddir_insert_module (__kmod_kernel_module_t *const kmod, __kmod_kernel_modules_directory_t *const kmoddir)
{
	debug_printf_function_trace("kmod=%p,kmoddir=%p", kmod, kmoddir);

	function_precondition ( __kmod_is_kernel_module(kmod) );
	function_precondition ( __kmod_is_modules_directory(kmoddir) );

	void *status = map_insert(&kmoddir->modules, object_name(kmod), kmod);

	if ( _isErrorOrNull(status) )
		return ( status != NULL ) ? _GetStatus(status) : __sys_Status_ERROR_General_Fault;

	return SUCCESS;
}

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __kmoddir_remove_module
 * Description   : Remove a reference to the kernel module @kmod from the directory @kmoddir
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @kmod - The module to remove from the directory.
 *               : @kmoddir - The directory from which the module @kmod is to be removed.
 * Return        : Status object (SUCCESS if all went well).
 ************************************************************************************************************************/

extern status_t
__kmoddir_remove_module (__kmod_kernel_module_t *const kmod, __kmod_kernel_modules_directory_t *const kmoddir)
{
	debug_printf_function_trace("kmod=%p,kmoddir=%p", kmod, kmoddir);

	function_precondition ( __kmod_is_kernel_module(kmod) );
	function_precondition ( __kmod_is_modules_directory(kmoddir) );

	void *status = map_remove(&kmoddir->modules, object_name(kmod));

	if ( _isErrorOrNull(status) )
		return ( status != NULL ) ? _GetStatus(status) : __sys_Status_ERROR_General_Fault;

	return SUCCESS;
}

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : kmoddir_lookup_module_by_name
 * Description   : Return a reference to the kernel module (kmod) name @name in the kernel modules directory @kmoddir.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @sym_name - The module name to search for.
 *               : @kmoddir - The modules directory to look for the module name @name.
 * Return        : Pointer to the module named @sym_name if found, otherwise NULL.
 ************************************************************************************************************************/

extern __kmod_kernel_module_t*
__kmoddir_lookup_module_by_name (const char* kmod_name, const __kmod_kernel_modules_directory_t* kmoddir)
{
	debug_printf_function_trace("kmod_name=%p,kmoddir=%p", kmod_name, kmoddir);

	function_precondition ( kmod_name != NULL );
	function_precondition ( kmod_name[0] != '\0' );
	function_precondition ( __kmod_is_modules_directory(kmoddir) );

	return map_search(&kmoddir->modules, kmod_name);

#if 0
	for ( unsigned long module_i = 0; module_i < kmoddir->nr_modules; ++module_i)
		if ( strncmp((char*)kmoddir->modstab[module_i].kmod_name, kmod_name, sizeof(kmoddir->modstab[module_i].kmod_name) - 1) == 0 ) {
//			void *const objimage = (char *) kmoddir->module_objects + kmoddir->modstab[module_i].kmod_image_offset;
			debug_printf_trace("Found the kernel module ‘%s’ at offset %lu located at %p.",
									 kmoddir[module_i].kmod_name, kmoddir[module_i].kmod_image_offset, objimage);
			return objimage;
		}
#endif

	return NULL;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : kmoddir_lookup_module_by_address
 * Description   : Return a reference to the kernel module (kmod) in the kernel modules directory its address.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @kmod_address - The address associated with the module to search for.
 *               : @kmoddir     - The modules directory to look for the module.
 * Return        : Pointer to the module at address @kmod_address if found, otherwise NULL.
 ******************************************************************************************************************/

extern __kmod_kernel_module_t*
__kmoddir_lookup_module_by_address (virt_addr_t kmod_address, const __kmod_kernel_modules_directory_t* kmoddir)
{
	debug_printf_function_trace("kmod_address=%p,kmoddir=%p", kmod_address, kmoddir);
	function_precondition ( __kmod_is_modules_directory(kmoddir) );
	return NULL;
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
 * Function Name : kmod_module_directory_constructor (__kmod_kernel_modules_directory_t::constructor)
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
kmod_module_directory_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__kmod_kernel_modules_directory_t *const self_kmoddir = self;

	const __oca_kmod_modules_directory_construction_arguments_t *const creation_arguments =
		(__oca_kmod_modules_directory_construction_arguments_t *) vargs;

	/* construction of the objfmt_elf's part of the object */
	return kmoddir_init (self_kmoddir, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kmod_module_directory_constructor (__kmod_kernel_modules_directory_t::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
kmod_module_directory_destructor (void *const self)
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

static __kmod_kernel_modules_directory_t*
kmoddir_init (__kmod_kernel_modules_directory_t *const kmoddir, const __oca_kmod_modules_directory_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("kmoddir=%p,creation_arguments=%p", kmoddir, creation_arguments);

	function_precondition ( kmoddir != NULL );
	function_precondition ( creation_arguments != NULL );

	void *status = map_initialize(&kmoddir->modules, object_name(kmoddir), __sys_kmem,
											__def_map_strings_comparator, /*parent*/ kmoddir, /*cookie*/ NULL);

	if ( _isErrorOrNull(status) )
		return ( status != NULL ) ? status : _MkError(__sys_Status_ERROR_Out_Of_Memory);

	kmoddir->modstab = creation_arguments->raw_modstab;
	kmoddir->nr_modules = creation_arguments->nr_modules;

	return kmoddir;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
