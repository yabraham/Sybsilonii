
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/driver_address_space.c                                        **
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
#include <driver/address_space.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_page_descriptor.h>
#include <kernel/kernel_address_space.h>
#include <driver/address_space.h>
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

static void*	driver_address_space_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		driver_address_space_destructor	(void *const self);

static status_t driver_address_space_initiate	(void *const self);
static status_t driver_address_space_terminate	(void *const self);

static driver_address_space_t* driver_address_space_init
	(driver_address_space_t *const as, const __oca_driver_address_space_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const address_space_t _ProgramAddressSpaceClass_;

const program_address_space_t _DriverlandAddressSpaceClass_ = {
	._baseclass_._baseclass_ = {
		._baseclass_ = {
			.name				= "driver_address_space",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= driver_address_space_constructor,
				.destruct	= driver_address_space_destructor,
				.size			= sizeof(driver_address_space_t),
				.alignment	= alignof(driver_address_space_t),
				.base			= (type_descriptor_t *) &_ProgramAddressSpaceClass_,
				.Type			= &_DriverlandAddressSpaceClass_,
			},
			.initiate		= driver_address_space_initiate,
			.terminate		= driver_address_space_terminate,
		},
	},
	.pas_type = __mm_prog_addrspace_type_DRIVER,
};

/* ---------------------------------------------------------------------------------------------------- */
const program_address_space_t *const __class_DriverlandAddressSpace = &_DriverlandAddressSpaceClass_;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : driver_address_space_constructor (driver_address_space::constructor)
 * Description   : This is the constructor function for the class driver_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the driver_address_space class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed driver_address_space.
 *                 @parent - The parent of the constructed driver_address_space or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the driver_address_space.
 * Return        : A pointer to the newly initialized driver_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed driver_address_spaces, therefore the memory for the driver_address_space (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
driver_address_space_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	driver_address_space_t *const self_driver_address_space = self;
	const __oca_driver_address_space_construction_arguments_t *const creation_arguments = (__oca_driver_address_space_construction_arguments_t *) vargs;

	/* construction of the driver_address_space's part of the object */
	return driver_address_space_init (self_driver_address_space, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : driver_address_space_destructor (driver_address_space::destructor)
 * Description   : This is the destructor function for the class driver_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the driver_address_space class to be destroyed.
 * Return        : A pointer to a constructed driver_address_space (driver_address_space whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
driver_address_space_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(program_address_space_t*,self) != &_DriverlandAddressSpaceClass_ );
	function_precondition ( dynamic_cast(driver_address_space_t,__class_DriverlandAddressSpace,self) != NULL );
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : driver_address_space_initiate (driver_address_space::initiate)
 * Description   : This is method starts up (initiate) any logic and mechanisms that required by an
 *                 object of a driver address space class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the driver_address_space class to be initiated.
 * Return        : A pointer to a constructed driver_address_space (driver_address_space whose constructor
 *                 was called successfully)
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The initiator does -NOT- construct the object or allocated memory for it but rather
 *                 expectes the passed object to be well constructed. Call either new or init on the object
 *                 for properly allocating and initializing the object respectively.
 ************************************************************************************************************/

static status_t
driver_address_space_initiate (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(program_address_space_t*,self) != &_DriverlandAddressSpaceClass_ );
	function_precondition ( dynamic_cast(void*,__class_DriverlandAddressSpace,self) != NULL );

	function_precondition ( typeid(self) == __class_DriverlandAddressSpace );
	function_precondition ( dynamic_cast(void*,__class_DriverlandAddressSpace,self) != NULL );

	return SUCCESS;	/* program_address_space_t::initiate() already called mm_map_address_space(self) */
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : driver_address_space_terminate (driver_address_space::terminate)
 * Description   : This is method calls any logic and mechanisms that required in order to shut down (terminate)
 *                 an object of a driver address space class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the driver_address_space class to be terminated.
 * Return        : A pointer to a constructed driver_address_space (driver_address_space whose constructor
 *                 was called successfully)
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The terminator does -NOT- destroy the object or release memory back to the system but rather
 *                 expectes the passed object to be well constructed. Call either delete or deinit on the object
 *                 for properly releasing and de-initializing the object respectively _after_ the call to the
 *                 terminate method.
 ****************************************************************************************************************/

static status_t
driver_address_space_terminate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(program_address_space_t*,self) != &_DriverlandAddressSpaceClass_ );
	function_precondition ( dynamic_cast(void*,__class_DriverlandAddressSpace,self) != NULL );
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static driver_address_space_t*
driver_address_space_init (driver_address_space_t *const das, const __oca_driver_address_space_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("das=%p,creation_arguments=%p", das, creation_arguments);

	function_precondition ( das != NULL );
	function_precondition ( typeid(das) == __class_DriverlandAddressSpace );
	function_precondition ( creation_arguments != NULL );

	function_precondition ( mm_program_addrspace_segments(das) != NULL );
	function_precondition ( mm_program_addrspace_nr_segments(das) > 0 );

	address_space_t *const addrspace = __mm_to_addrspace(das);

	__mm_addrspace_add_permissions(addrspace, mm_addrspace_access_Driver);
	__mm_addrspace_del_permissions(addrspace, mm_addrspace_access_Kernel | mm_addrspace_access_System | mm_addrspace_access_Userland);

	__mm_addrspace_segment_t* segs_iter = NULL;

	list_foreach(segs_iter, &__mm_to_addrspace(das)->as_segments.msl_segments, mse_seglentry) {
		mm_memory_segment_t *const segment = segs_iter->mse_segment;
		function_postcondition ( typeid(segment) == __class_ProgramMemorySegment );
		__mm_segment_add_permissions_mask(segment, mm_segment_access_Driver);
		__mm_segment_del_permissions_mask(segment, mm_segment_access_Kernel | mm_segment_access_System | mm_segment_access_Userland);
	}

	function_postcondition_loop (
		list_foreach(segs_iter, &__mm_to_addrspace(das)->as_segments.msl_segments, mse_seglentry),
			typeid(segs_iter->mse_segment) == __class_ProgramMemorySegment &&
			__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_Driver)		&&
			!__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_Kernel)	&&
			!__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_System)	&&
			!__mm_segment_has_permissions_mask(segs_iter->mse_segment, mm_segment_access_Userland)
	);

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		/* _____________________________________________________________________________________________________________
		 * Map the kernel's shared code and data into the driver's address space. */

		assert ( __sys_kernel_exceptions_data_segment != NULL );
		assert ( __sys_kernel_interrupts_data_segment != NULL );
		assert ( __sys_kernel_syscalls_data_segment != NULL );

		debug_printf_trace("Mapping the kernel exception code [%p, %p] and data [%p, %p] into driver address space ‘%s’ (%p)...",
			mm_memory_segment_virtual_base_address(__sys_kernel_exceptions_text_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_exceptions_text_segment),
			mm_memory_segment_virtual_base_address(__sys_kernel_exceptions_data_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_exceptions_data_segment),
			mm_addrspace_name(addrspace), addrspace);

		assert ( __sys_kernel_exceptions_text_segment != NULL );
		assert ( __sys_kernel_exceptions_data_segment != NULL );

		/* Map the kernel exception handling mechanism into the driver thread's address space. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_exceptions_text_segment), status, );
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_exceptions_data_segment), status, );

		debug_printf_trace("Mapping the kernel interupt handling code [%p, %p] and data [%p, %p] into driver address space ‘%s’ (%p)...",
			mm_memory_segment_virtual_base_address(__sys_kernel_interrupts_text_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_interrupts_text_segment),
			mm_memory_segment_virtual_base_address(__sys_kernel_interrupts_data_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_interrupts_data_segment),
			mm_addrspace_name(addrspace), addrspace);

		assert ( __sys_kernel_interrupts_text_segment != NULL );
		assert ( __sys_kernel_interrupts_data_segment != NULL );

		/* Map the kernel interrupt handling mechanism into the driver thread's address space. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_interrupts_text_segment), status, );
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_interrupts_data_segment), status, );

		debug_printf_trace("Mapping the kernel system call handling code [%p, %p] and data [%p, %p] into user address space ‘%s’ (%p)...",
			mm_memory_segment_virtual_base_address(__sys_kernel_syscalls_text_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_syscalls_text_segment),
			mm_memory_segment_virtual_base_address(__sys_kernel_syscalls_data_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_syscalls_data_segment),
			mm_addrspace_name(addrspace), addrspace);

		assert ( __sys_kernel_syscalls_text_segment != NULL );
		assert ( __sys_kernel_syscalls_data_segment != NULL );

		/* Map the kernel system call handlers into the driver thread's address space. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_syscalls_text_segment), status, );
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_syscalls_data_segment), status, );

		assert ( __sys_kernel_core_text_segment != NULL );
		assert ( __sys_kernel_core_data_segment != NULL );

		debug_printf_trace("Mapping the kernel core functionality (.core) text [%p, %p] and data [%p, %p] into driver address space ‘%s’ (%p)...",
			mm_memory_segment_virtual_base_address(__sys_kernel_core_text_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_core_text_segment),
			mm_memory_segment_virtual_base_address(__sys_kernel_core_data_segment),
			mm_memory_segment_virtual_end_address(__sys_kernel_core_data_segment),
			mm_addrspace_name(addrspace), addrspace);

		/* Map the kernel core functionality (core) into the driver thread's address space. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_core_text_segment), status, );
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, __sys_kernel_core_data_segment), status, );

		/* Map the kernel driver interface logic (.kcore) into the driver thread's address space. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segments_list(addrspace, &__sys_kernel_core_segments_for_drivers), status, );

		/* Map the kernel driver interface logic (.kdrviface) into the driver thread's address space. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segments_list(addrspace, &__sys_kernel_library_segments_for_drivers), status, );

		/* Add the system devices tree segment. */
		BREAK_ON_FUNCTION_ERROR ( address_space_add_segment(addrspace, &__sys_system_devices_tree.memory_segment), status, );

		debug_printf_trace("SUCCESS: Completed mapping of the driver address space ‘%s’ (%p).", mm_addrspace_name(addrspace), addrspace);

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Error occured during mapping of the driver address space ‘%s’ (%p) -- %s",
								 mm_addrspace_name(addrspace), addrspace, _error_description(status));
		return _MkError(status);
	}

	status = __arch_driver_address_space_init(das);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Error occured during architecture-specific initialization of the driver address space ‘%s’ (%p) -- %s",
								 mm_addrspace_name(addrspace), addrspace, _error_description(status));
		return _MkError(status);
	}

	function_postcondition (  __mm_addrspace_has_permissions(__mm_to_addrspace(das), mm_addrspace_access_Driver) );
	function_postcondition ( !__mm_addrspace_has_permissions(__mm_to_addrspace(das), mm_addrspace_access_Kernel) );
	function_postcondition ( !__mm_addrspace_has_permissions(__mm_to_addrspace(das), mm_addrspace_access_System) );
	function_postcondition ( !__mm_addrspace_has_permissions(__mm_to_addrspace(das), mm_addrspace_access_Userland) );

	return das;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
