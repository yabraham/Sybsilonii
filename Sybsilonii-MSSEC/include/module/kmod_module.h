
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kmod_module.h                                                                   **
 **  Description: Header file defining the kernel module.                                         **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_KMODULE_KMOD_MODULE_H__ )
#define __SYBSILONII_KMODULE_KMOD_MODULE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <module/kmod_types.h>
#include <module/kmod_header.h>
#include <module/kmod_signature.h>
#include <symbols/ksymbols_directory.h>
#include <memory-management/address_space.h>
#include <error-handling/error.h>
#include <reference_counter.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct __kmod_kernel_module - The kernel representation of a kernel loadable module.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __kmod_kernel_module {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;	/* __kmod_kernel_module : object (__kmod_kernel_module is an object) */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	uint32_t										kmod_module_version;		/* module version */
	const	char								*	kmod_module_name;			/* textual name of the module */
	__kmod_kernel_module_signature_t		kmod_signature;			/* module digital signature (see `kmod_signature.h') */
	reference_counter_t						kmod_refcount;

	symbols_table_t	*	kmod_symbols_table;

	/* module methods
	 * ------------------------------------------------------------------------------------- */

	kmod_init_method_t	kmod_init;	/* Called after kernel module was loaded to memory to initialize it */
	kmod_entry_method_t	kmod_entry;	/* The module's main entry point called after module has been initialized */
	kmod_exit_method_t	kmod_exit;	/* Called just before the kernel module is about to be unloaded from memory */

} __kmod_kernel_module_t;

#define __kmod_to_kernel_module(_module) (upcast(__kmod_kernel_module_t,__class_kmod_KernelModule,(_module)))
#define __kmod_is_kernel_module(_module) (dynamic_cast(__kmod_kernel_module_t,__class_kmod_KernelModule,(_module)) != NULL)

typedef struct __oca_kmod_kernel_module_construction_arguments {
	__oca_object_construction_arguments_t	oca;
} __oca_kmod_kernel_module_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const __kmod_kernel_module_t *const __class_kmod_KernelModule;
/* --------------------------------------------------------------------------------------------------- */

#define __kmod_module_name(_module) object_name(_module)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __kmod_kernel_module_t * __kmod_kernel_module_initialize (__kmod_kernel_module_t* kmod, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);
static inline __kmod_kernel_module_t * __kmod_kernel_module_allocate (const memory_allocator_t* A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __kmod_[map|unmap]_kernel_module
 * Description   : Map / unmap a given kernel module @kmod into / from the address space @addrspace.
 *********************************************************************************************************/

extern status_t __kmod_map_kernel_module (__kmod_kernel_module_t* kmod, address_space_t* addrspace);
extern status_t __kmod_unmap_kernel_module (__kmod_kernel_module_t* kmod, address_space_t* addrspace);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __kmod_kernel_module_initialize
 * Description   : Initialize a newly allocated kernel ELF module.
 * Notes         : Return NULL if there is not enough memory for the new module.
 ******************************************************************************************/

static inline __kmod_kernel_module_t *
__kmod_kernel_module_initialize (__kmod_kernel_module_t *const kmod, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("kmod=%p,name=%p,parent=%p,cookie=%p", kmod, name, parent, cookie);

	function_precondition ( kmod != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kmod_kernel_module_construction_arguments_t kmca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	__kmod_kernel_module_t *const _kmod = init (kmod, __class_kmod_KernelModule, &status, &kmca);

	return ( likely ( status == SUCCESS ) ) ? _kmod : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __kmod_kernel_module_allocate
 * Description   : Allocate a new __kmod_kernel_module and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new __kmod_kernel_module.
 ******************************************************************************************/

static inline __kmod_kernel_module_t *
__kmod_kernel_module_allocate (const memory_allocator_t *const A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,name=%p,parent=%p,cookie=%p", A, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kmod_kernel_module_construction_arguments_t kmca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	__kmod_kernel_module_t *const kmod = new (__class_kmod_KernelModule, A, &status, &kmca);

	return ( likely ( status == SUCCESS ) ) ? kmod : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KMODULE_KMOD_MODULE_H__ */
