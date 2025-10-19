
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    library/formats/elf/elf_module.c                                                **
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
#include <module/kmod_elf.h>
#include <module/kmod_header.h>
#include <module/kmod_signature.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_memory_pool_allocator.h>
#include <memory-management/mm_objects_cache.h>
#include <system/physmemzones.h>
#include <kernel/kernel_objects_pools.h>
#include <utilities/string_manipulation.h>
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

static void*	kmod_elf_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		kmod_elf_destructor	(void *const self);

static __kmod_elf_kernel_module_t* kmod_elf_init
	(__kmod_elf_kernel_module_t* kmod, const __oca_kmod_elf_kernel_module_construction_arguments_t* oca_elfobjkmod);

static void*	objfmt_elf_kmod_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		objfmt_elf_kmod_destructor		(void *const self);

static objfmt_elf_kernel_module_t* objfmt_elf_kmod_init
	(objfmt_elf_kernel_module_t* kmod_elf, const __oca_kmod_elf_kernel_module_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const __kmod_kernel_module_t _kmod_KernelModuleClass_;

const __kmod_elf_kernel_module_t _kmod_ELF_KernelModuleClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "__class_kmod_ELF_KernelModule",
		._baseclass_	= { /* override the derived superclass object's methods and member variables */
			.construct	= kmod_elf_constructor,
			.destruct	= kmod_elf_destructor,
			.size			= sizeof(_kmod_ELF_KernelModuleClass_),
			.base			= (type_descriptor_t *) &_kmod_KernelModuleClass_,
			.Type			= &_kmod_ELF_KernelModuleClass_,
		},
	},
};

const __kmod_elf_kernel_module_t *const __class_kmod_ELF_KernelModule = &_kmod_ELF_KernelModuleClass_;

extern const objfmt_elf_t _objfmt_ELF_Class_;

const objfmt_elf_t _objfmt_ELF_KernelModuleClass_ = {
	._baseclass_ = {
		.name				= "__class_objfmt_ELF_KernelModule",
		._baseclass_	= { /* override the derived superclass object's methods and member variables */
			.construct	= objfmt_elf_kmod_constructor,
			.destruct	= objfmt_elf_kmod_destructor,
			.size			= sizeof(_objfmt_ELF_KernelModuleClass_),
			.base			= (type_descriptor_t *) &_objfmt_ELF_Class_,
			.Type			= &_objfmt_ELF_KernelModuleClass_,
		},
	},
};

const objfmt_elf_t *const __class_objfmt_ELF_KernelModule = &_objfmt_ELF_KernelModuleClass_;

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : objfmt_elf_initialize_kernel_module_from_memory_image
 * Description   : Initialize an ELF object from a given memory image and relocate its symbols and references
 *                 to their absolute effective addresses based on its load location.
 *************************************************************************************************************/

extern objfmt_elf_kernel_module_t *
objfmt_elf_initialize_kernel_module_from_memory_image (void *const elfobjimage, const size_t elfobjsize, objfmt_elf_kernel_module_t *const elfobjkmod,
																		 const memory_allocator_t* memory_allocator)
{
	debug_printf_function_trace("elfobjimage=%p,elfobjsize=%zu,elfobjkmod=%p,memory_allocator=%p",
										 elfobjimage, elfobjsize, elfobjkmod, memory_allocator);

	function_precondition ( elfobjimage != NULL );
	function_precondition ( elfobjsize > 0 );
	function_precondition ( elfobjkmod != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );

	debug_printf_trace("Constructing a kernel module from the ELF object memory image at %p size %zu bytes with memory allocator ‘%s’ (%p)... ",
							 elfobjimage, elfobjsize, memory_allocator_name(memory_allocator), memory_allocator);

	const objfmt_elf_shdr_t* modhdr_shdr = NULL;

	/* Create a ELF kernel module from the memory image at @elfobjimage which supposed
	 * to be an ELF formatted executable file.
	 */
	objfmt_elf_t *const elfobj =
		objfmt_elf_initialize_object_from_memory_image(elfobjimage, elfobjsize, __objfmt_to_elf(elfobjkmod),
																	  memory_allocator);

	if ( unlikely ( elfobj == NULL ) ) {
		delete(elfobjkmod);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	assert ( elfobj != NULL );

	/* Look up basic information about the ELF kernel object module encoded in its .header section.
	 */

	if ( objfmt_elf_find_section_header(elfobjimage, ".header", sizeof(".header") - 1, (objfmt_elf_shdr_t**) &modhdr_shdr) != SUCCESS ) {
		define_function_error(__objfmt_elf_Status_ERROR_Header_Section_Not_Found, "Could not find the ELF object header section (.header)");
		debug_printf_trace("ERROR: Could not construct an ELF object from the image in memory at %p: %s.",
								 elfobjimage, _error_description(function_error_reference(__objfmt_elf_Status_ERROR_Header_Section_Not_Found)));
		return _MkError(function_error_reference(__objfmt_elf_Status_ERROR_Header_Section_Not_Found));
	}

	elfobj->elf_image = elfobjimage;
	elfobjkmod->oekm_module_header = (void *) ((char *) elfobjimage + modhdr_shdr->sh_offset);
	elfobjkmod->oekm_kmod_depends = NULL;

	assert ( elfobj->elf_image == elfobjimage );
	assert ( elfobjkmod->oekm_module_header != NULL );
	assert ( elfobjkmod->oekm_module_header->module_name != NULL );
	assert ( elfobjkmod->oekm_module_header->module_name[0] != '\0' );

	object_rename(elfobjkmod, (char*)elfobjkmod->oekm_module_header->module_name);

	objfmt_elf_shdr_t* shdr;

	if ( objfmt_elf_find_section_header(elfobjimage, ".description", sizeof(".description") - 1, &shdr) == SUCCESS ) {
		elfobjkmod->oekm_kmod_description = limit_string_length((char*)shdr->sh_addr, 32);
		elfobjkmod->oekm_kmod_description = skip_leading_spaces((char*)elfobjkmod->oekm_kmod_description, 64);
		remove_nonprint_chars((char*)elfobjkmod->oekm_kmod_description, 64);
		eat_trailing_spaces((char*)elfobjkmod->oekm_kmod_description, 64);
	}

	if ( objfmt_elf_find_section_header(elfobjimage, ".copyright", sizeof(".copyright") - 1, &shdr) == SUCCESS ) {
		elfobjkmod->oekm_kmod_copyright = limit_string_length((char*)shdr->sh_addr, 64);
		elfobjkmod->oekm_kmod_copyright = skip_leading_spaces((char*)elfobjkmod->oekm_kmod_copyright, 64);
		remove_nonprint_chars((char*)elfobjkmod->oekm_kmod_copyright, 64);
		eat_trailing_spaces((char*)elfobjkmod->oekm_kmod_copyright, 64);
	}

	if ( objfmt_elf_find_section_header(elfobjimage, ".license", sizeof(".license") - 1, &shdr) == SUCCESS )
		elfobjkmod->oekm_kmod_license = (char *) shdr->sh_addr;

	debug_printf_trace("The ELF headers of the ELF object %p is located at %p.", elfobjimage, elfobj->elf_ehdr);
	debug_printf_trace("The section headers of the ELF object %p is located at %p.", elfobjimage, elfobj->elf_shdrstab);
	debug_printf_trace("The kernel module's header of the ELF object %p is located at %p.", elfobjimage, elfobjkmod->oekm_module_header);

	debug_printf_trace("Successfully constructed the kernel module object at %p from the memory image at %p.", elfobj, elfobjimage);

	return elfobjkmod;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : objfmt_elf_create_kernel_module_from_memory_image
 * Description   : Create an ELF object from a given memory image and relocate its symbols and references
 *                 to their absolute effective addresses based on its load location.
 *********************************************************************************************************/

extern objfmt_elf_kernel_module_t *
objfmt_elf_create_kernel_module_from_memory_image (void *const elfobjimage, const size_t elfobjsize, const memory_allocator_t *const memory_allocator)
{
	debug_printf_function_trace("elfobjimage=%p,elfobjsize=%zu,memory_allocator=%p",
		elfobjimage, elfobjsize, memory_allocator);

	function_precondition ( elfobjimage != NULL );
	function_precondition ( elfobjsize > 0 );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	debug_printf_trace("Creating a kernel module from the ELF object memory image at %p size %zu bytes with memory allocator ‘%s’ (%p)... ",
							 elfobjimage, elfobjsize, memory_allocator_name(memory_allocator), memory_allocator);

	/* Allocate an ELF kernel module.
	 */
	objfmt_elf_kernel_module_t* elfobjkmod = objfmt_elf_kernel_module_allocate("elfobjkmod", __sys_kmem, &status, NULL, NULL);

	if ( unlikely ( _isError(elfobjkmod) ) ) {
		debug_printf_trace("ERROR: Could not create an ELF kernel module object from the image in memory at %p: %s.",
								 elfobjimage, _error_description(status));
		return _MkError(elfobjkmod);
	}

	do {

		/* Construct an ELF kernel module @elfobjmod out of the ELF binary image @elfobjimage.
		 */
		elfobjkmod = objfmt_elf_initialize_kernel_module_from_memory_image(elfobjimage, elfobjsize, elfobjkmod, memory_allocator);

		if ( unlikely ( _isError(elfobjkmod) ) ) {
			status = _MkError(elfobjkmod);
			break;
		}

		debug_printf_trace("Loading additional modules required for linking the kernel module ELF object %p...", elfobjkmod);

		/* (Try to) Satisfy this module's dependency on external kernel modules by loading its prerequisite modules.
		 */
		if ( (status = objfmt_elf_ld_load_prerequisite_modules(elfobjkmod)) != SUCCESS )
			break;

		debug_printf_trace("Starting link procedure for the kernel module ELF object %p...", elfobjkmod);

		objfmt_elf_t *const elfobj = __objfmt_to_elf(elfobjkmod);

		__objfmt_elf_ld_linking_op_descriptor_t *const ldd =
			objfmt_elf_ld_start_object_linking(elfobj, &__sys_kernel_symbols_table, memory_allocator);

		if ( _isErrorOrNull(ldd) ) {
			status = _GetStatus(ldd);
			break;
		}

		assert ( ldd->ldd_memory_size > 0 );

		const unsigned int nr_backend_pages = divide_round_up(ldd->ldd_memory_size, PAGE_SIZE);

		debug_printf_trace("Allocating %u physpages for linking the ELF object at %p.", nr_backend_pages, elfobj);

		mm_physpage_t *const backend_phypageblk = __physpage_allocate(__sys_mm_physmemzone_normal, nr_backend_pages);

		if ( unlikely ( backend_phypageblk == NULL ) ) {
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		debug_printf_trace("Allocated %u physpages at vaddr %p for linking the ELF object at %p.",
			mm_physpageblock_length(backend_phypageblk), mm_physpage_virtual_address(backend_phypageblk), elfobj);

		const unsigned long baseaddr = (unsigned long) mm_physpage_virtual_address(backend_phypageblk);

		debug_printf_trace("Relocating the kernel module ELF object %p to final base address %p...", elfobjkmod, baseaddr);

		if ( (status = objfmt_elf_ld_link_object(ldd, baseaddr)) != SUCCESS ) {
			__physpage_free(backend_phypageblk);
			break;
		}

		debug_printf_trace("Finalizing the creation of the kernel module ELF object %p...", elfobjkmod);

		if ( (status = objfmt_elf_finalize_object_creation(elfobj, memory_allocator)) != SUCCESS ) {
			__physpage_free(backend_phypageblk);
			break;
		}

		status = SUCCESS;

	} while (0);

	if ( status != SUCCESS ) {
		delete(elfobjkmod);
		return _MkError(status);
	}

	debug_printf_trace("Successfully created the kernel module %p from the ELF object memory image at %p.", elfobjkmod, elfobjimage);

	return elfobjkmod;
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
 * Function Name : kmod_elf_constructor (objfmt_elf::constructor)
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
kmod_elf_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__kmod_elf_kernel_module_t *const self_kmod = self;

	const __oca_kmod_elf_kernel_module_construction_arguments_t *const oca_elfobjkmod =
		(__oca_kmod_elf_kernel_module_construction_arguments_t*) vargs;

	/* construction of the objfmt_elf's part of the object */
	return kmod_elf_init (self_kmod, oca_elfobjkmod);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kmod_elf_destructor (objfmt_elf::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
kmod_elf_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objfmt_elf_kmod_constructor (objfmt_elf::constructor)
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
objfmt_elf_kmod_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	objfmt_elf_kernel_module_t *const self_kmod = self;

	const __oca_kmod_elf_kernel_module_construction_arguments_t *const oca_elfobjkmod =
		(__oca_kmod_elf_kernel_module_construction_arguments_t*) vargs;

	/* construction of the objfmt_elf's part of the object */
	return objfmt_elf_kmod_init (self_kmod, oca_elfobjkmod);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objfmt_elf_kmod_destructor (objfmt_elf::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
objfmt_elf_kmod_destructor (void *const self)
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
 * Function Name : kmod_elf_init
 * Description   : Initialize a newly allocated objfmt_elf and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new objfmt_elf.
 ******************************************************************************************/

static __kmod_elf_kernel_module_t*
kmod_elf_init (__kmod_elf_kernel_module_t *const kmod_elf, const __oca_kmod_elf_kernel_module_construction_arguments_t *const oca_elfobjkmod)
{
	debug_printf_function_trace("kmod_elf=%p,oca_elfobjkmod=%p", kmod_elf, oca_elfobjkmod);

	function_precondition ( kmod_elf != NULL );
	function_precondition ( oca_elfobjkmod != NULL );
	function_precondition ( __objfmt_is_elf_kernel_module(oca_elfobjkmod->elfobjkmod) );

	objfmt_elf_kernel_module_t *const elfobjkmod = oca_elfobjkmod->elfobjkmod;

	debug_printf_trace("oca_elfobjkmod->elfobjkmod=%p.", oca_elfobjkmod->elfobjkmod);

	kmod_elf->kmod_elfobj = elfobjkmod;

	__kmod_kernel_module_t *const kmod = __kmod_to_kernel_module(kmod_elf);
	objfmt_elf_t *const elfobj = __objfmt_to_elf(elfobjkmod);

	const __objfmt_elf_section_entry_t* section = NULL;

	__objfmt_elf_for_each_section (&elfobj->elf_symbol_tables_list, section) {

		symbols_table_t *const kmodsymstab = kmemallocate(sizeof(*kmodsymstab));

		if ( unlikely ( kmodsymstab == NULL ) )
			break;

		assert ( section->oese_section_header != NULL );
		assert ( section->oese_section_header->sh_addr != 0 );
		assert ( section->oese_section_header->sh_link < elfobj->elf_ehdr->e_shnum );
		assert ( elfobj->elf_shdrstab[section->oese_section_header->sh_link].sh_addr != 0 );

		symbol_t *const ksymstab = (symbol_t *) section->oese_section_header->sh_addr;
		unsigned long nr_syms = section->oese_section_header->sh_size / sizeof(*ksymstab);
		char *const kstrstab = (char *) elfobj->elf_shdrstab[section->oese_section_header->sh_link].sh_addr;

		kmodsymstab->st_name					 = object_name(kmod_elf);
		kmodsymstab->st_symbols_table		 = ksymstab;
		kmodsymstab->st_symbols_directory = &__sys_kernel_symbols_directory;
		kmodsymstab->st_strings_table		 = kstrstab;
		kmodsymstab->st_nr_symbols			 = nr_syms;

		kmod->kmod_symbols_table = kmodsymstab;
	}

	return kmod_elf;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : objfmt_elf_kmod_init
 * Description   : Initialize a newly allocated objfmt_elf and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new objfmt_elf.
 ******************************************************************************************/

static objfmt_elf_kernel_module_t*
objfmt_elf_kmod_init (objfmt_elf_kernel_module_t *const kmod_elf, const __oca_kmod_elf_kernel_module_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("kmod_elf=%p,creation_arguments=%p", kmod_elf, creation_arguments);

	function_precondition ( kmod_elf != NULL );
	function_precondition ( creation_arguments != NULL );

	return kmod_elf;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
