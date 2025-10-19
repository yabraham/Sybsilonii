
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    module/kmodules_directory.h                                                     **
 **  Description: Kernel modules directory querying and manipulating.                             **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_MODULE_KERNEL_KMOD_DIRECTORY_H__ )
#define __SYBSILONII_MODULE_KERNEL_KMOD_DIRECTORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <module/kmod_header.h>
#include <module/kmod_module.h>
#include <module/kmodules_directory.h>
#include <library/containers/map.h>
#include <library/formats/elf.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <kernel/kernel_address_space.h>
#include <compiler/stdkeywords.h>
#include <utilities/function_macros.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef kernel_modules_directory_entry_t __kmod_kernel_modules_directory_entry_t;

typedef struct __kmod_kernel_modules_directory {
	const object __cacheline_aligned							_baseclass_;	/* kernel_modules_directory : object (kernel_modules_directory is an object) */
	const __kmod_kernel_modules_directory_entry_t	*	modstab;
	unsigned long													nr_modules;
	__map_t(__kmod_kernel_module_t)							modules;
} __kmod_kernel_modules_directory_t;

#define __kmod_to_modules_directory(_obj)	(upcast(object_t,__class_kmod_Modules_Directory,(_obj)) != NULL)
#define __kmod_is_modules_directory(_obj)	(dynamic_cast(object_t,__class_kmod_Modules_Directory,(_obj)) != NULL)

typedef struct __oca_kmod_modules_directory_construction_arguments_t {
	__oca_object_construction_arguments_t					oca;
	const __kmod_kernel_modules_directory_entry_t	*	raw_modstab;
	unsigned long													nr_modules;
} __oca_kmod_modules_directory_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_kmod_Modules_Directory;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_modules_directory_init
 * Description   : Initialize the kernel modules directory @kmoddir.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @kmoddir - The kernel modules directory to initialize.
 *               : @name     - The name to assign to the modules directory @kmoddir.
 *               : @symstab  - The associated modules table.
 *               : @addrs    - The associated module addresses table.
 * Return        : Pointer to the module named @sym_name if found, otherwise NULL.
 *******************************************************************************************************/

static inline __kmod_kernel_modules_directory_t* __kmod_kernel_modules_directory_allocate
	(const_string name, const memory_allocator_t *const A, const __kmod_kernel_modules_directory_entry_t* modstab, unsigned long nr_mods);

static inline __kmod_kernel_modules_directory_t* __kmod_kernel_modules_directory_init
	(__kmod_kernel_modules_directory_t* kmoddir, const char* name, const __kmod_kernel_modules_directory_entry_t* modstab, unsigned long nr_mods);

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __kmoddir_insert_module
 * Description   : Insert a reference to the kernel module @kmod into the directory @kmoddir
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @kmod - The module to add into the directory.
 *               : @kmoddir - The directory into which the module @kmod is to be added.
 * Return        : Status object (SUCCESS if all went well).
 ************************************************************************************************************************/

extern status_t __kmoddir_insert_module (__kmod_kernel_module_t* kmod, __kmod_kernel_modules_directory_t* kmoddir);

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __kmoddir_remove_module
 * Description   : Remove a reference to the kernel module @kmod from the directory @kmoddir
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @kmod - The module to remove from the directory.
 *               : @kmoddir - The directory from which the module @kmod is to be removed.
 * Return        : Status object (SUCCESS if all went well).
 ************************************************************************************************************************/

extern status_t __kmoddir_remove_module (__kmod_kernel_module_t* kmod, __kmod_kernel_modules_directory_t* kmoddir);

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __kmoddir_lookup_module_by_name
 * Description   : Return a reference to the kernel module (kmod) name @name in the kernel modules directory @kmoddir.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @sym_name - The module name to search for.
 *               : @kmoddir - The modules directory to look for the module name @name.
 * Return        : Pointer to the module named @sym_name if found, otherwise NULL.
 ************************************************************************************************************************/

extern __kmod_kernel_module_t* __kmoddir_lookup_module_by_name (const char* kmod_name, const __kmod_kernel_modules_directory_t* kmoddir);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __kmoddir_lookup_module_by_address
 * Description   : Return a reference to the kernel module (kmod) in the kernel modules directory its address.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @kmod_address - The address associated with the module to search for.
 *               : @kmoddir     - The modules directory to look for the module.
 * Return        : Pointer to the module at address @kmod_address if found, otherwise NULL.
 ******************************************************************************************************************/

extern __kmod_kernel_module_t* __kmoddir_lookup_module_by_address (virt_addr_t kmod_address, const __kmod_kernel_modules_directory_t* kmoddir);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __kmod_kernel_modules_directory_allocate
 * --------------------------------------------------------------------------------------------------------
 * Description   : Create a new kernel modules directory object and allocate required resources.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new directory.
 * Return        : The newly created directory object or NULL in case of insufficient allocator's space.
 *********************************************************************************************************/

static inline __kmod_kernel_modules_directory_t*
__kmod_kernel_modules_directory_allocate (const_string name, const memory_allocator_t *const A,
														const __kmod_kernel_modules_directory_entry_t* modstab, unsigned long nr_mods)
{
	debug_printf_function_trace("name=%p,A=%p,modstab=%p,nr_mods=%lu", name, A, modstab, nr_mods);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kmod_modules_directory_construction_arguments_t kmdca = {
		.oca = {
			.name = name,
			.parent = __sys_kernel_addrspace,
			.cookie = NULL,
		},
		.raw_modstab = modstab,
		.nr_modules = nr_mods,
	};

	__kmod_kernel_modules_directory_t *const kmoddir = new (__class_kmod_Modules_Directory, A, &status, &kmdca);

	if ( kmoddir == NULL )
		return _MkError(status);

	function_postcondition ( __ooc_check_upcast(__class_kmod_Modules_Directory, kmoddir) );

	return kmoddir;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __kmod_kernel_modules_directory_allocate
 * --------------------------------------------------------------------------------------------------------
 * Description   : Initialize a kernel modules directory object and allocate required resources.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @kmoddir - The kernel modules directory to initialize.
 * Return        : The newly created directory object or NULL in case of insufficient allocator's space.
 *********************************************************************************************************/

static inline __kmod_kernel_modules_directory_t*
__kmod_kernel_modules_directory_init (__kmod_kernel_modules_directory_t* kmoddir, const char* name,
												  const __kmod_kernel_modules_directory_entry_t* modstab, unsigned long nr_mods)
{
	debug_printf_function_trace("kmoddir=%p,name=%p,modstab=%p,nr_mods=%lu", kmoddir, name, modstab, nr_mods);

	function_precondition ( kmoddir != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kmod_modules_directory_construction_arguments_t kmdca = {
		.oca = {
			.name = name,
			.parent = __sys_kernel_addrspace,
			.cookie = NULL,
		},
		.raw_modstab = modstab,
		.nr_modules = nr_mods,
	};

	if ( init (kmoddir, __class_kmod_Modules_Directory, &status, &kmdca) == NULL )
		return _MkError(status);

	function_postcondition ( __ooc_check_upcast(__class_kmod_Modules_Directory, kmoddir) );

	return kmoddir;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MODULE_KERNEL_KMOD_DIRECTORY_H__ */
