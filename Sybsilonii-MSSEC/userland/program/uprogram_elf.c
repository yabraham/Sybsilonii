
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    userland/uprogram/uprogram_elf.c                                                **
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
#include <userland/program/uprogram_elf.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_memory_pool_allocator.h>
#include <memory-management/mm_objects_cache.h>
#include <system/physmemzones.h>
#include <kernel/kernel_objects_pools.h>
#include <utilities/string_manipulation.h>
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

static void*	userland_program_elf_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		userland_program_elf_destructor	(void *const self);

static __uprog_elf_userland_program_t*
	userland_program_elf_init (__uprog_elf_userland_program_t *const uprog, objfmt_elf_userland_program_t* elfobjuprog);

static void*	objfmt_elf_uprogram_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		objfmt_elf_uprogram_destructor	(void *const self);

static inline objfmt_elf_userland_program_t*
	objfmt_elf_uprogram_init (objfmt_elf_userland_program_t* elfobjuprog, const __oca_objfmt_elf_userland_program_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const objfmt_elf_t _objfmt_ELF_Class_;

extern const __uprog_userland_program_t _uprog_UserlandProgramClass_;

const __uprog_elf_userland_program_t _uprog_ELF_UserlandProgramClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "__class_uprog_ELF_UserlandProgram",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= userland_program_elf_constructor,
			.destruct	= userland_program_elf_destructor,
			.size			= sizeof(_uprog_ELF_UserlandProgramClass_),
			.base			= (type_descriptor_t *) &_uprog_UserlandProgramClass_,
			.Type			= &_uprog_ELF_UserlandProgramClass_,
		},
	},
};

const __uprog_elf_userland_program_t *const __class_uprog_ELF_UserlandProgram = &_uprog_ELF_UserlandProgramClass_;

const objfmt_elf_userland_program_t _objfmt_ELF_UserlandProgramClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "objfmt_elf_user_program",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= objfmt_elf_uprogram_constructor,
			.destruct	= objfmt_elf_uprogram_destructor,
			.size			= sizeof(_objfmt_ELF_UserlandProgramClass_),
			.base			= (type_descriptor_t *) &_objfmt_ELF_Class_,
			.Type			= &_objfmt_ELF_UserlandProgramClass_,
		},
	},
};

const objfmt_elf_userland_program_t *const __class_objfmt_ELF_UserlandProgram = &_objfmt_ELF_UserlandProgramClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : objfmt_elf_create_userland_program_from_memory_image
 * Description   : Create an ELF object from a given memory image and relocate its symbols and references
 *                 to their absolute effective addresses based on its load location.
 *********************************************************************************************************/

extern objfmt_elf_userland_program_t *
objfmt_elf_create_userland_program_from_memory_image (void *const elfobjimage, const size_t elfobjsize, const memory_allocator_t *const A, void* parent, void* cookie)
{
	debug_printf_function_trace("elfobjimage=%p,elfobjsize=%zu,A=%p,parent=%p,cookie=%p", elfobjimage, elfobjsize, A, parent, cookie);

	function_precondition ( elfobjimage != NULL );
	function_precondition ( elfobjsize > 0 );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	debug_printf_trace("Constructing a userland program from the ELF object memory image at %p with memory allocator ‘%s’ (%p)... ",
							 elfobjimage, memory_allocator_name(A), A);

	/* First verify that the memory image pointed to by @elfobjimage is indeed a valid ELF object.
	 * Check the headers and compatibility to the running kernel (ABI, OS, etc.) */
	if ( (status = objfmt_elf_verify_memory_image(elfobjimage)) != SUCCESS )
		return _MkError(status);

	const objfmt_elf_shdr_t* modhdr_shdr = NULL;

	/* Look up basic information about the ELF program encoded in its .header section.
	 */

	if ( objfmt_elf_find_section_header(elfobjimage, ".header", sizeof(".header") - 1, (objfmt_elf_shdr_t**) &modhdr_shdr) != SUCCESS ) {
		define_function_error(__objfmt_elf_Status_ERROR_Header_Section_Not_Found, "Could not find the ELF object header section (.header)");
		debug_printf_trace("ERROR: Could not construct an ELF object from the memory image at %p: %s.",
								 elfobjimage, _error_description(function_error_reference(__objfmt_elf_Status_ERROR_Header_Section_Not_Found)));
		return _MkError(function_error_reference(__objfmt_elf_Status_ERROR_Header_Section_Not_Found));
	}

	objfmt_elf_userland_program_t *const elfobjuprog =
		objfmt_elf_userland_program_allocate("elfobj.uprog", A, parent, cookie);

	if ( unlikely ( elfobjuprog == NULL ) ) {
		debug_printf_trace("ERROR: Could not construct an ELF object from the memory image at %p: %s.",
								 elfobjimage, _error_description(__sys_Status_ERROR_Out_Of_Memory));
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	/* Create an ELF userland program from the memory image at @elfobjimage which supposed
	 * to be an ELF formatted executable file for the host architecture.
	 */

	objfmt_elf_t *const elfobj =
		objfmt_elf_initialize_object_from_memory_image(elfobjimage, elfobjsize, __objfmt_to_elf(elfobjuprog), A);

	if ( unlikely ( elfobj == NULL || _isError(elfobj) ) ) {
		delete(elfobjuprog);
		return (elfobj == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : elfobj;
	}

	assert ( elfobj != NULL );
	assert ( elfobj->elf_image == elfobjimage );

	elfobjuprog->elf_uprogram_header = (void *) ((char *) elfobjimage + modhdr_shdr->sh_offset);

	assert ( elfobjuprog->elf_uprogram_header != NULL );
	assert ( elfobjuprog->elf_uprogram_header->program_name != NULL );
	assert ( elfobjuprog->elf_uprogram_header->program_name[0] != '\0' );

	objfmt_elf_shdr_t* shdr;

	if ( objfmt_elf_find_section_header(elfobjimage, ".description", sizeof(".description") - 1, &shdr) == SUCCESS ) {
		elfobjuprog->elf_uprog_description = limit_string_length((char*)shdr->sh_addr, 32);
		elfobjuprog->elf_uprog_description = skip_leading_spaces((char*)elfobjuprog->elf_uprog_description, 64);
		remove_nonprint_chars((char*)elfobjuprog->elf_uprog_description, 64);
		eat_trailing_spaces((char*)elfobjuprog->elf_uprog_description, 64);
	}

	if ( objfmt_elf_find_section_header(elfobjimage, ".copyright", sizeof(".copyright") - 1, &shdr) == SUCCESS ) {
		elfobjuprog->elf_uprog_copyright = limit_string_length((char*)shdr->sh_addr, 64);
		elfobjuprog->elf_uprog_copyright = skip_leading_spaces((char*)elfobjuprog->elf_uprog_copyright, 64);
		remove_nonprint_chars((char*)elfobjuprog->elf_uprog_copyright, 64);
		eat_trailing_spaces((char*)elfobjuprog->elf_uprog_copyright, 64);
	}

	if ( objfmt_elf_find_section_header(elfobjimage, ".license", sizeof(".license") - 1, &shdr) == SUCCESS )
		elfobjuprog->elf_uprog_license = (char *) shdr->sh_addr;

	debug_printf_trace("The ELF headers of the ELF object %p is located at %p.", elfobjimage, elfobj->elf_ehdr);
	debug_printf_trace("The section headers of the ELF object %p is located at %p.", elfobjimage, elfobj->elf_shdrstab);
	debug_printf_trace("The userland program's header of the ELF object %p is located at %p.", elfobjimage, elfobjuprog->elf_uprogram_header);

	debug_printf_trace("Successfully constructed the ELF object at %p from the memory image at %p.", elfobj, elfobjimage);

	function_postcondition ( elfobj->elf_image == elfobjimage );

	return elfobjuprog;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __uprog_elf_userland_program_create_from_memory_image
 * Description   : Create an userland ELF program object from a given memory image and relocate its symbols
 *                 and references to their absolute effective addresses based on its load location.
 ************************************************************************************************************/

extern __uprog_elf_userland_program_t *
__uprog_elf_userland_program_create_from_memory_image (void* elfobjimage, const size_t elfobjsize, const memory_allocator_t *const A, void* parent, void* cookie)
{
	debug_printf_function_trace("elfobjimage=%p,elfobjsize=%zu,A=%p,parent=%p,cookie=%p", elfobjimage, elfobjsize, A, parent, cookie);

	function_precondition ( elfobjimage != NULL );
	function_precondition ( elfobjsize > 0 );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	/* Create an ELF object from the memory image @elfobjimage.
	 */

	objfmt_elf_userland_program_t *const elfobjuprog =
		objfmt_elf_create_userland_program_from_memory_image(elfobjimage, elfobjsize, A, parent, cookie);

	if ( unlikely ( elfobjuprog == NULL || _isError(elfobjuprog) ) )
		return (elfobjuprog == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : (__uprog_elf_userland_program_t *) elfobjuprog;

	/* Create a userland program (and its address space) from the ELF object @elfobj.
	 */

	const __uprog_userland_program_header_t *const uproghdr = (void *) elfobjuprog->elf_uprogram_header;

	assert ( elfobjuprog->elf_uprogram_header != NULL );

	__uprog_elf_userland_program_t *const elfuprog =
		__uprog_elf_userland_program_allocate(A, (char *) uproghdr->program_name, elfobjuprog, parent, cookie);

	if ( unlikely ( elfuprog == NULL || _isError(elfuprog) ) )
		return (elfuprog == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : elfuprog;

	object_rename(elfuprog, (char *) uproghdr->program_name);

	function_postcondition ( __objfmt_to_elf(elfobjuprog) != NULL );
	function_postcondition ( __objfmt_to_elf(elfobjuprog)->elf_ehdr != NULL );

	return elfuprog;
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
 * Function Name : userland_program_elf_constructor (userland_program_elf::constructor)
 * Description   : This is the constructor function for the uprog_elf class.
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
userland_program_elf_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const __oca_uprog_elf_userland_program_construction_arguments_t *const creation_arguments =
		(__oca_uprog_elf_userland_program_construction_arguments_t *) vargs;

	objfmt_elf_userland_program_t *const elfobjuprog = creation_arguments->uprog_elfobj;

	/* construction of the objfmt_elf's part of the object */
	return userland_program_elf_init (self, elfobjuprog);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : userland_program_elf_destructor (userland_program_elf::destructor)
 * Description   : This is the destructor function for the class uprog_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
userland_program_elf_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objfmt_elf_uprogram_constructor (objfmt_elf_uprogram::constructor)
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
objfmt_elf_uprogram_constructor (void *const self, status_t *const status, va_list * vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const __oca_objfmt_elf_userland_program_construction_arguments_t *const creation_arguments =
		(__oca_objfmt_elf_userland_program_construction_arguments_t *) vargs;

	/* construction of the objfmt_elf's part of the object */
	return objfmt_elf_uprogram_init (self, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objfmt_elf_uprogram_destructor (objfmt_elf_uprogram::destructor)
 * Description   : This is the destructor function for the class objfmt_elf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objfmt_elf class to be destroyed.
 * Return        : A pointer to a constructed objfmt_elf (objfmt_elf whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
objfmt_elf_uprogram_destructor (void *const self)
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
 * Function Name : objfmt_elf_uprogram_init
 * Description   : Initialize a newly allocated objfmt_elf and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new objfmt_elf.
 ******************************************************************************************/

static inline objfmt_elf_userland_program_t*
objfmt_elf_uprogram_init (objfmt_elf_userland_program_t* elfobjuprog,
								  const __oca_objfmt_elf_userland_program_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("elfobjuprog=%p,creation_arguments=%p", elfobjuprog, creation_arguments);

	function_precondition ( elfobjuprog != NULL );
	function_precondition ( creation_arguments != NULL );

	return elfobjuprog;
}

static __uprog_elf_userland_program_t *
userland_program_elf_init (__uprog_elf_userland_program_t *const uprog_elf, objfmt_elf_userland_program_t *const elfobjuprog)
{
	debug_printf_function_trace("uprog_elf=%p,elfobjuprog=%p", uprog_elf, elfobjuprog);

	function_precondition ( uprog_elf != NULL );
	function_precondition ( elfobjuprog != NULL );
	function_precondition ( __objfmt_to_elf(elfobjuprog)->elf_ehdr != NULL );

	uprog_elf->uprog_elfobj = elfobjuprog;

	objfmt_elf_t *const elfobj = __objfmt_to_elf(elfobjuprog);
	assert ( elfobj != NULL );

	__uprog_userland_program_t *const uprogram = __uprog_to_userland_program(uprog_elf);
	assert ( uprogram != NULL );

	uprogram->uprog_segments_list = &__objfmt_elf_segslist_to_memory_segments_list(elfobj->elf_segments_list);

	uprogram->uprog_program_entry = (userland_program_entry_method_t) __objfmt_to_elf(elfobjuprog)->elf_ehdr->e_entry;
	uprogram->uprog_program_exit = (userland_program_exit_method_t) NULL;

	return uprog_elf;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
