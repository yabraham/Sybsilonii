
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/program_address_space.c                                       **
 **  Description: The definition of an address space of an executable program.                    **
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
#include <string.h>
#include <system.h>
#include <resource.h>
#include <assertion.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <memory-management/mm_page_descriptor.h>
#include <utilities/ilog2.h>
#include <utilities/function_macros.h>
#include <error-handling/error.h>
#include <syslogger.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	program_address_space_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		program_address_space_destructor	(void *const self);

static status_t program_address_space_initiate	(void *const self);
static status_t program_address_space_terminate	(void *const self);

static program_address_space_t* program_address_space_init
	(program_address_space_t *const pas, const __oca_program_address_space_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const address_space_t _AddressSpaceClass_;

const program_address_space_t _ProgramAddressSpaceClass_ = {
	._baseclass_._baseclass_._baseclass_ = {
		.name				= "program_address_space",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= program_address_space_constructor,
			.destruct	= program_address_space_destructor,
			.size			= sizeof(program_address_space_t),
			.alignment	= alignof(program_address_space_t),
			.base			= (type_descriptor_t *) &_AddressSpaceClass_,
			.Type			= &_ProgramAddressSpaceClass_,
		},
		.initiate		= program_address_space_initiate,
		.terminate		= program_address_space_terminate,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const program_address_space_t *const __class_ProgramAddressSpace = &_ProgramAddressSpaceClass_;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static program_address_space_t *
program_address_space_init (program_address_space_t *const pas, const __oca_program_address_space_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("pas=%p,creation_arguments=%p", pas, creation_arguments);

	function_precondition ( pas != NULL );

	const __mm_prog_addrspace_type_t	type = creation_arguments->type;
	const asid_t							asid = creation_arguments->asid;

	function_precondition ( type > __mm_prog_addrspace_type_first_valid );
	function_precondition ( type < __mm_prog_addrspace_type_last_valid );

	address_space_t *const addrspace = __mm_to_addrspace(pas);

	function_precondition ( addrspace->as_page_tables.pgtab_allocator != NULL );

	debug_printf_trace("initializing program address space ‘%s’ (%p) of type %u ASID %u... ",
							 mm_addrspace_name(addrspace), addrspace, type, asid);

	mm_page_table_attributes_t pgtbl_attributes = __mm_to_page_table_attributes(mm_page_table_attribute_Cacheable);
	mm_page_table_permissions_t pgtbl_permissions = __mm_to_page_table_permissions(mm_page_table_access_None);

	if ( __mm_addrspace_has_permissions(addrspace, mm_addrspace_access_Readable) )
		__mm_page_table_add_permissions(pgtbl_permissions, mm_page_table_access_Readable);
	if ( __mm_addrspace_has_permissions(addrspace, mm_addrspace_access_Writable) )
		__mm_page_table_add_permissions(pgtbl_permissions, mm_page_table_access_Writable);

	pas->pas_segptrstab = NULL;

	const unsigned int nr_segs = mm_addrspace_nr_segments(pas);

	if ( nr_segs > 0 ) {
		pas->pas_segptrstab = kmemzallocate(nr_segs * sizeof(pas->pas_segptrstab[0]));
		if ( unlikely ( pas->pas_segptrstab == NULL ) )
			return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	/* allocate initial page tables */
	mm_page_table_t *const page_table =
		mm_page_table_initialize(&addrspace->as_page_tables, addrspace->as_page_tables.pgtab_allocator,
										 pgtbl_attributes, pgtbl_permissions);

	if ( unlikely ( page_table == NULL || _isError(page_table) ) ) {
		kmemfree(pas->pas_segptrstab);
		pas->pas_segptrstab = NULL;
		return ( page_table == NULL ) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : page_table;
	}

	pas->pas_type = type;
	__mm_to_program_asid_addrspace(pas)->pas_asid = asid;

	debug_printf_trace("initialization of program address space %p of type %u ASID %u completed successfully. ", addrspace, type, asid);

	return pas;
}

  /////////////////////////////////////////////////////////////////////////////////////////////////n
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : program_address_space_constructor (program_address_space::constructor)
 * Description   : This is the constructor function for the class program_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the program_address_space class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed program_address_space.
 *                 @parent - The parent of the constructed program_address_space or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the program_address_space.
 * Return        : A pointer to the newly initialized program_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed program_address_spaces, therefore the memory for the program_address_space (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
program_address_space_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	program_address_space_t *const self_program_address_space = self;
	const __oca_program_address_space_construction_arguments_t *const creation_arguments = (__oca_program_address_space_construction_arguments_t *) vargs;

	/* construction of the program_address_space's part of the object */
	program_address_space_t *const pas = program_address_space_init (self_program_address_space, creation_arguments);

	if ( unlikely ( pas == NULL || _isError(pas) ) )
		if ( status )
			*status = (pas == NULL) ? __sys_Status_ERROR_Out_Of_Memory : _status_of_Error(pas);

	return _RmError(pas);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : program_address_space_destructor (program_address_space::destructor)
 * Description   : This is the destructor function for the class program_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the program_address_space class to be destroyed.
 * Return        : A pointer to a constructed program_address_space (program_address_space whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
program_address_space_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(program_address_space_t*,self) != &_ProgramAddressSpaceClass_ );
	function_precondition ( dynamic_cast(program_address_space_t,__class_ProgramAddressSpace,self) != NULL );
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : program_address_space_initiate (program_address_space::initiate)
 * Description   : This is method starts up (initiate) any logic and mechanisms that required by an
 *                 object of a program address space class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the program_address_space class to be initiated.
 * Return        : A pointer to a constructed program_address_space (program_address_space whose constructor
 *                 was called successfully)
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The initiator does -NOT- construct the object or allocated memory for it but rather
 *                 expectes the passed object to be well constructed. Call either new or init on the object
 *                 for properly allocating and initializing the object respectively.
 ************************************************************************************************************/

static status_t
program_address_space_initiate (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(program_address_space_t*,self) != &_ProgramAddressSpaceClass_ );
	function_precondition ( dynamic_cast(void*,__class_ProgramAddressSpace,self) != NULL );

	address_space_t *const addrspace = __mm_to_addrspace(self);

	debug_printf_trace("Mapping the address space ‘%s’ (%p)... ", mm_addrspace_name(addrspace), addrspace);

	return mm_map_address_space(addrspace);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : program_address_space_terminate (program_address_space::terminate)
 * Description   : This is method calls any logic and mechanisms that required in order to shut down (terminate)
 *                 an object of a program address space class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the program_address_space class to be terminated.
 * Return        : A pointer to a constructed program_address_space (program_address_space whose constructor
 *                 was called successfully)
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The terminator does -NOT- destroy the object or release memory back to the system but rather
 *                 expectes the passed object to be well constructed. Call either delete or deinit on the object
 *                 for properly releasing and de-initializing the object respectively _after_ the call to the
 *                 terminate method.
 ****************************************************************************************************************/

static status_t
program_address_space_terminate (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(program_address_space_t*,self) != &_ProgramAddressSpaceClass_ );
	function_precondition ( dynamic_cast(void*,__class_ProgramAddressSpace,self) != NULL );

	address_space_t *const addrspace = __mm_to_addrspace(self);

	debug_printf_trace("Unmapping the address space ‘%s’ (%p)... ", mm_addrspace_name(addrspace), addrspace);

	return mm_unmap_address_space(addrspace);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
