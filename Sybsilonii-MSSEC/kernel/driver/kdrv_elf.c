
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    driver/kdrv_elf.c                                                               **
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
#include <library/formats/elf.h>
#include <driver/kdrv_elf.h>
#include <system/physmemzones.h>
#include <kernel/kernel_symbols_table.h>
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

static void*	kdrv_elf_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		kdrv_elf_destructor	(void *const self);

static __kdrv_elf_driver_module_t* kdrv_elf_init
	(__kdrv_elf_driver_module_t* kdrv, const __oca_kdrv_elf_driver_module_construction_arguments_t* oca_elfobjkdrv);

static void*	objfmt_elf_kdrv_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		objfmt_elf_kdrv_destructor		(void *const self);

static objfmt_elf_driver_module_t* objfmt_elf_kdrv_init
	(objfmt_elf_driver_module_t* kdrv_elf, const __oca_objfmt_elf_driver_module_construction_arguments_t* oca_elfobjkdrv);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const __kdrv_driver_module_t _kdrv_DriverModuleClass_;
extern const __kmod_elf_kernel_module_t _kmod_ELF_KernelModuleClass_;

/* NOTE: The order of the array's elements here is important!
 * The order in which the base ‘classes’ below are specified determine
 * the order in which their constructors and destructors are called.
 * For implementation details follow the allocators and initializers
 * code in subdirectory ‘library/runtime-type-system/’.
 */
static type_descriptor_t *const _kdrv_ELF_DriverModuleClass_Bases_[] = {
	(type_descriptor_t *) &_kdrv_DriverModuleClass_,
	(type_descriptor_t *) &_kmod_ELF_KernelModuleClass_,
};

const __kdrv_elf_driver_module_t _kdrv_ELF_DriverModuleClass_ = {
	._baseclass_._baseclass_._baseclass_ = {
		.name				= "__class_kdrv_ELF_DriverModule",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= kdrv_elf_constructor,
			.destruct	= kdrv_elf_destructor,
			.size			= sizeof(_kdrv_ELF_DriverModuleClass_),
			.base			= (type_descriptor_t *) _kdrv_ELF_DriverModuleClass_Bases_,
			.nr_bases	= array_capacity(_kdrv_ELF_DriverModuleClass_Bases_),
			.Type			= &_kdrv_ELF_DriverModuleClass_,
		},
	},
};

const __kdrv_elf_driver_module_t *const __class_kdrv_ELF_DriverModule = &_kdrv_ELF_DriverModuleClass_;

extern const objfmt_elf_t _objfmt_ELF_KernelModuleClass_;

const objfmt_elf_t _objfmt_ELF_DriverModuleClass_ = {
	._baseclass_ = {
		.name				= "__class_objfmt_ELF_DriverModule",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= objfmt_elf_kdrv_constructor,
			.destruct	= objfmt_elf_kdrv_destructor,
			.size			= sizeof(_objfmt_ELF_DriverModuleClass_),
			.base			= (type_descriptor_t *) &_objfmt_ELF_KernelModuleClass_,
			.Type			= &_objfmt_ELF_DriverModuleClass_,
		},
	},
};

const objfmt_elf_t *const __class_objfmt_ELF_DriverModule = &_objfmt_ELF_DriverModuleClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : objfmt_elf_create_driver_module_from_memory_image
 * Description   : Create an ELF object from a given memory image and relocate its symbols and references
 *                 to their absolute effective addresses based on its load location.
 *********************************************************************************************************/

extern objfmt_elf_driver_module_t *
objfmt_elf_create_driver_module_from_memory_image (void *const elfobjimage, const size_t elfobjsize, const memory_allocator_t *const memory_allocator)
{
	debug_printf_function_trace("elfobjimage=%p,elfobjsize=%zu,memory_allocator=%p", elfobjimage, elfobjsize, memory_allocator);

	function_precondition ( elfobjimage != NULL );
	function_precondition ( elfobjsize > 0 );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	debug_printf_trace("Constructing a driver module from the ELF object memory image at %p with memory allocator ‘%s’ (%p)... ",
							 elfobjimage, memory_allocator_name(memory_allocator), memory_allocator);

	objfmt_elf_driver_module_t* elfobjkdrv = objfmt_elf_driver_module_allocate("elfobjkdriver", memory_allocator, &status, NULL, NULL);

	if ( unlikely ( elfobjkdrv == NULL ) ) {
		debug_printf_trace("ERROR: Could not construct an ELF driver object from the image in memory at %p: %s.",
								 elfobjimage, _error_description(status));
		return _MkError(status);
	}

	elfobjkdrv = (objfmt_elf_driver_module_t *)
		objfmt_elf_initialize_kernel_module_from_memory_image(elfobjimage, elfobjsize, (void *) elfobjkdrv, memory_allocator);

	if ( unlikely ( _isError(elfobjkdrv) ) )
		return _MkError(elfobjkdrv);

	do {

		objfmt_elf_kernel_module_t* elfobjkmod = __objfmt_elf_to_kernel_module(elfobjkdrv);

		debug_printf_trace("Loading additional modules and drivers required for linking the driver ELF object %p...", elfobjkmod);

		/* (Try to) Satisfy this module's dependency on external kernel modules by loading its prerequisite modules.
		 */
		if ( (status = objfmt_elf_ld_load_prerequisite_modules(elfobjkmod)) != SUCCESS )
			break;

		objfmt_elf_t* elfobj = __objfmt_to_elf(elfobjkdrv);

		debug_printf_trace("Starting link procedure for the driver ELF object %p...", elfobjkmod);

		__objfmt_elf_ld_linking_op_descriptor_t *const ldd =
			__objfmt_elf_ld_start_object_linking_list(elfobj, &__sys_kernel_exported_driver_symbols_tables, memory_allocator);

		if ( _isErrorOrNull(ldd) ) {
			status = _GetStatus(ldd);
			break;
		}

		assert ( ldd->ldd_memory_size > 0 );

		const unsigned int nr_backend_pages = divide_round_up(ldd->ldd_memory_size, PAGE_SIZE);

		debug_printf_trace("Allocating %u physpages for relocating driver ELF object at %p.", nr_backend_pages, elfobj->elf_image);

		mm_physpage_t *const backend_phypageblk = __physpage_allocate(__sys_mm_physmemzone_normal, nr_backend_pages);

		if ( unlikely ( backend_phypageblk == NULL ) ) {
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		debug_printf_trace("Allocated %u physpages at vaddr %p for relocating driver ELF object at %p.",
			mm_physpageblock_length(backend_phypageblk), mm_physpage_virtual_address(backend_phypageblk), elfobj->elf_image);

		const unsigned long baseaddr = (unsigned long) mm_physpage_virtual_address(backend_phypageblk);

		debug_printf_trace("Relocating the driver ELF object %p to final base address %p...", elfobjkmod, baseaddr);

		if ( (status = objfmt_elf_ld_link_object(ldd, baseaddr)) != SUCCESS ) {
			__physpage_free(backend_phypageblk);
			break;
		}

		debug_printf_trace("Finalizing the creation of the driver ELF object %p...", elfobjkmod);

		if ( (status = objfmt_elf_finalize_object_creation(elfobj, memory_allocator)) != SUCCESS ) {
			__physpage_free(backend_phypageblk);
			break;
		}

		status = SUCCESS;

	} while (0);

	if ( status != SUCCESS ) {
		delete(elfobjkdrv);
		return _MkError(status);
	}

	debug_printf_trace("Successfully created the device driver module %p from the ELF object memory image at %p.", elfobjkdrv, elfobjimage);

	return elfobjkdrv;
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
 * Function Name : kdrv_elf_constructor (objfmt_elf::constructor)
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
kdrv_elf_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__kdrv_elf_driver_module_t *const self_kdrv = self;

	const __oca_kdrv_elf_driver_module_construction_arguments_t *const oca_elfobjkdrv =
		(__oca_kdrv_elf_driver_module_construction_arguments_t *) vargs;

	/* construction of the objfmt_elf's part of the object */
	return kdrv_elf_init (self_kdrv, oca_elfobjkdrv);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kdrv_elf_destructor (objfmt_elf::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
kdrv_elf_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objfmt_elf_kdrv_constructor (objfmt_elf::constructor)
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
objfmt_elf_kdrv_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	objfmt_elf_driver_module_t *const self_kdrv = self;

	const __oca_objfmt_elf_driver_module_construction_arguments_t *const creation_arguments =
		(__oca_objfmt_elf_driver_module_construction_arguments_t *) vargs;

	/* construction of the objfmt_elf's part of the object */
	return objfmt_elf_kdrv_init (self_kdrv, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objfmt_elf_kdrv_destructor (objfmt_elf::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
objfmt_elf_kdrv_destructor (void *const self)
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
 * Function Name : kdrv_elf_init
 * Description   : Initialize a newly allocated objfmt_elf and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new objfmt_elf.
 ******************************************************************************************/

static __kdrv_elf_driver_module_t*
kdrv_elf_init (__kdrv_elf_driver_module_t *const kdrv_elf, const __oca_kdrv_elf_driver_module_construction_arguments_t *const oca_elfobjkdrv)
{
	debug_printf_function_trace("kdrv_elf=%p,oca_elfobjkdrv=%p", kdrv_elf, oca_elfobjkdrv);

	function_precondition ( kdrv_elf != NULL );
	function_precondition ( oca_elfobjkdrv != NULL );
	function_precondition ( __objfmt_is_elf_driver_module(oca_elfobjkdrv->elfobjkdrv) );

	debug_printf_trace("oca_elfobjkdrv->elfobjkdrv=%p.", oca_elfobjkdrv->elfobjkdrv);

	kdrv_elf->kdrv_elfobj = oca_elfobjkdrv->elfobjkdrv;

	__kmod_kernel_module_t *const kmod = __kmod_to_kernel_module(kdrv_elf);
	objfmt_elf_t *const elfobj = __objfmt_to_elf(kdrv_elf->kdrv_elfobj);

	const __objfmt_elf_section_entry_t* section = NULL;

	/* Override the Symbols Directory to point to the Drivers Symbols Directory
	 * instead of the global Kernel Symbols Directory.
	 */
	__objfmt_elf_for_each_section (&elfobj->elf_symbol_tables_list, section)
		kmod->kmod_symbols_table->st_symbols_directory = &__sys_drivers_symbols_directory;

	return kdrv_elf;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : objfmt_elf_kdrv_init
 * Description   : Initialize a newly allocated objfmt_elf and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new objfmt_elf.
 ******************************************************************************************/

static objfmt_elf_driver_module_t*
objfmt_elf_kdrv_init (objfmt_elf_driver_module_t *const kdrv_elf, const __oca_objfmt_elf_driver_module_construction_arguments_t *const oca_elfobjkdrv)
{
	debug_printf_function_trace("kdrv_elf=%p", kdrv_elf);

	function_precondition ( kdrv_elf != NULL );
	function_precondition ( oca_elfobjkdrv != NULL );

	return kdrv_elf;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
