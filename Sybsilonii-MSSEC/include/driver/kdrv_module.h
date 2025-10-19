
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kdrv_module.h                                                                   **
 **  Description: Header file for including all Sybsilonii-defined and the scheduling subsystem.  **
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

#if !defined ( __SYBSILONII_DRIVER_MODULE_H__ )
#define __SYBSILONII_DRIVER_MODULE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <module/kmod.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __kdrv_driver_module {
	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __kmod_kernel_module_t _baseclass_;		/*  __kdrv_driver_module : __kdrv_driver_module (__kdrv_driver_module is a __kmod_kernel_module) */
} __kdrv_driver_module_t;

typedef __kdrv_driver_module_t driver_module_t;

#define __kdrv_to_driver_module(_module) (upcast(__kdrv_driver_module_t,__class_kdrv_DriverModule,(_module)))
#define __kdrv_is_driver_module(_module) (dynamic_cast(__kdrv_driver_module_t,__class_kdrv_DriverModule,(_module)) != NULL)

typedef struct objfmt_elf_driver_module objfmt_elf_driver_module_t;

typedef struct __oca_kdrv_driver_module_construction_arguments {
	__oca_kmod_kernel_module_construction_arguments_t		kmca;
	objfmt_elf_driver_module_t									*	elfobjkdrv;
} __oca_kdrv_driver_module_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const __kdrv_driver_module_t *const __class_kdrv_DriverModule;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __kdrv_driver_module_t * __kdrv_driver_module_initialize (__kdrv_driver_module_t* kdrv, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);
static inline __kdrv_driver_module_t * __kdrv_driver_module_allocate (const memory_allocator_t* A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __kdrv_driver_module_initialize
 * Description   : Initialize a newly allocated kernel ELF module.
 * Notes         : Return NULL if there is not enough memory for the new module.
 ******************************************************************************************/

static inline __kdrv_driver_module_t *
__kdrv_driver_module_initialize (__kdrv_driver_module_t *const kdrv, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("kdrv=%p,name=%p,parent=%p,cookie=%p", kdrv, name, parent, cookie);

	function_precondition ( kdrv != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kdrv_driver_module_construction_arguments_t kddmca = {
		.kmca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	__kdrv_driver_module_t *const _kdrv = init (kdrv, __class_kdrv_DriverModule, &status, &kddmca);

	return ( likely ( status == SUCCESS ) ) ? _kdrv : _MkError(status);
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : __kdrv_driver_module_allocate
 * Description   : Allocate a new __kdrv_driver_module and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new __kdrv_driver_module.
 **********************************************************************************************/

static inline __kdrv_driver_module_t *
__kdrv_driver_module_allocate (const memory_allocator_t *const A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,name=%p,parent=%p,cookie=%p", A, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kdrv_driver_module_construction_arguments_t kddmca = {
		.kmca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	__kdrv_driver_module_t *const kdrv = new (__class_kdrv_DriverModule, A, &status, &kddmca);

	return ( likely ( status == SUCCESS ) ) ? kdrv : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DRIVER_MODULE_H__ */
