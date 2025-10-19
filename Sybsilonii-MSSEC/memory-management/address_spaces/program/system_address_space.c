
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/system_address_space.c                                        **
 **  Description: The memory allocator facility abstract class.                                   **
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
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space kernel!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <system.h>
#include <resource.h>
#include <assertion.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/program/system_address_space.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_page_descriptor.h>
#include <utilities/function_macros.h>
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

static void*	system_address_space_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		system_address_space_destructor	(void *const self);

static status_t system_address_space_initiate	(void *const self);
static status_t system_address_space_terminate	(void *const self);

static system_address_space_t* system_address_space_init
	(system_address_space_t *const as, const __oca_system_address_space_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const address_space_t _ProgramAddressSpaceClass_;

const program_address_space_t _SystemAddressSpaceClass_ = {
	._baseclass_._baseclass_ = {
		._baseclass_ = {
			.name				= "system_address_space",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= system_address_space_constructor,
				.destruct	= system_address_space_destructor,
				.size			= sizeof(system_address_space_t),
				.alignment	= alignof(system_address_space_t),
				.base			= (type_descriptor_t *) &_ProgramAddressSpaceClass_,
				.Type			= &_SystemAddressSpaceClass_,
			},
			.initiate		= system_address_space_initiate,
			.terminate		= system_address_space_terminate,
		},
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const program_address_space_t *const __class_SystemAddressSpace = &_SystemAddressSpaceClass_;
/* ---------------------------------------------------------------------------------------------------- */

  /////////////////////////////////////////////////////////////////////////////////////////////////n
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : system_address_space_constructor (system_address_space::constructor)
 * Description   : This is the constructor function for the class system_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the system_address_space class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed system_address_space.
 *                 @parent - The parent of the constructed system_address_space or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the system_address_space.
 * Return        : A pointer to the newly initialized system_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed system_address_spaces, therefore the memory for the system_address_space (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
system_address_space_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	system_address_space_t *const self_system_address_space = self;
	const __oca_system_address_space_construction_arguments_t *const creation_arguments = ( __oca_system_address_space_construction_arguments_t *) vargs;

	/* construction of the system_address_space's part of the object */
	return system_address_space_init (self_system_address_space, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : system_address_space_destructor (system_address_space::destructor)
 * Description   : This is the destructor function for the class system_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the system_address_space class to be destroyed.
 * Return        : A pointer to a constructed system_address_space (system_address_space whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
system_address_space_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(program_address_space_t*,self) != &_SystemAddressSpaceClass_ );
	function_precondition ( dynamic_cast(address_space_t,__class_SystemAddressSpace,self) != NULL );
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : system_address_space_initiate (system_address_space::initiate)
 * Description   : This is method starts up (initiate) any logic and mechanisms that required by an
 *                 object of a system address space class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the system_address_space class to be initiated.
 * Return        : A pointer to a constructed system_address_space (system_address_space whose constructor
 *                 was called successfully)
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The initiator does -NOT- construct the object or allocated memory for it but rather
 *                 expectes the passed object to be well constructed. Call either new or init on the object
 *                 for properly allocating and initializing the object respectively.
 ************************************************************************************************************/

static status_t
system_address_space_initiate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( typeid(self) == __class_SystemAddressSpace );
	function_precondition ( dynamic_cast(void*,__class_SystemAddressSpace,self) != NULL );
	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : system_address_space_terminate (system_address_space::terminate)
 * Description   : This is method calls any logic and mechanisms that required in order to shut down (terminate)
 *                 an object of a system address space class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the system_address_space class to be terminated.
 * Return        : A pointer to a constructed system_address_space (system_address_space whose constructor
 *                 was called successfully)
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The terminator does -NOT- destroy the object or release memory back to the system but rather
 *                 expectes the passed object to be well constructed. Call either delete or deinit on the object
 *                 for properly releasing and de-initializing the object respectively _after_ the call to the
 *                 terminate method.
 ****************************************************************************************************************/

static status_t
system_address_space_terminate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( typeid(self) == __class_SystemAddressSpace );
	function_precondition ( dynamic_cast(void*,__class_SystemAddressSpace,self) != NULL );
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static system_address_space_t*
system_address_space_init (system_address_space_t *const sas, const __oca_system_address_space_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("sas=%p,creation_arguments=%p", sas, creation_arguments);

	function_precondition ( sas != NULL );
	function_precondition ( typeid(sas) == __class_SystemAddressSpace );
	function_precondition ( creation_arguments != NULL );

	function_precondition ( mm_program_addrspace_segments(sas) != NULL );
	function_precondition ( mm_program_addrspace_nr_segments(sas) > 0 );

	address_space_t *const addrspace = __mm_to_addrspace(sas);

	__mm_addrspace_add_permissions(addrspace, mm_addrspace_access_System);
	__mm_addrspace_del_permissions(addrspace, mm_addrspace_access_Kernel | mm_addrspace_access_Driver | mm_addrspace_access_Userland);

	__mm_addrspace_segment_t* segs_iter = NULL;

	list_foreach(segs_iter, &__mm_to_addrspace(sas)->as_segments.msl_segments, mse_seglentry) {
		mm_memory_segment_t *const segment = segs_iter->mse_segment;
		function_postcondition ( typeid(segment) == __class_ProgramMemorySegment );
		__mm_segment_add_permissions_mask(segment, mm_segment_access_System);
		__mm_segment_del_permissions_mask(segment, mm_segment_access_Kernel | mm_segment_access_Driver | mm_segment_access_Userland);
	}

	status_t status = __arch_system_address_space_init(sas);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	function_postcondition ( __mm_addrspace_has_permissions(__mm_to_addrspace(sas), mm_addrspace_access_System) );
	function_postcondition ( !__mm_addrspace_has_permissions(__mm_to_addrspace(sas), mm_addrspace_access_Kernel | mm_addrspace_access_Driver | mm_addrspace_access_Userland) );

	function_postcondition_loop (
		list_foreach(segs_iter, &__mm_to_addrspace(sas)->as_segments.msl_segments, mse_seglentry),
			typeid(segs_iter->mse_segment) == __class_ProgramMemorySegment &&
			__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_System)		&&
			!__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_Kernel)	&&
			!__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_Driver)	&&
			!__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_Userland)
	);

	return sas;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
