
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/device_address_space.c                                        **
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
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <system.h>
#include <resource.h>
#include <assertion.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/device_address_space.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_page_descriptor.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////


static void*	device_address_space_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		device_address_space_destructor	(void *const self);

static inline device_address_space_t* device_address_space_init
	(device_address_space_t* das, const __oca_device_address_space_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const address_space_t _AddressSpaceClass_;

const address_space_t _DeviceAddressSpaceClass_ = {
	._baseclass_ = {
		.name				= "device_address_space",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= device_address_space_constructor,
			.destruct	= device_address_space_destructor,
			.size			= sizeof(device_address_space_t),
			.alignment	= alignof(device_address_space_t),
			.base			= (type_descriptor_t *) &_AddressSpaceClass_,
			.Type			= &_DeviceAddressSpaceClass_,
		},
	},
};

const address_space_t *const __class_DeviceAddressSpace = &_DeviceAddressSpaceClass_;

  /////////////////////////////////////////////////////////////////////////////////////////////////n
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_address_space_constructor (device_address_space::constructor)
 * Description   : This is the constructor function for the class device_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the device_address_space class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed device_address_space.
 *                 @parent - The parent of the constructed device_address_space or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the device_address_space.
 * Return        : A pointer to the newly initialized device_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed device_address_spaces, therefore the memory for the device_address_space (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
device_address_space_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	device_address_space_t *const self_device_address_space = self;
	const __oca_device_address_space_construction_arguments_t *const creation_arguments = (__oca_device_address_space_construction_arguments_t *) vargs;

	/* construction of the device_address_space's part of the object */
	return device_address_space_init (self_device_address_space, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_address_space_destructor (device_address_space::destructor)
 * Description   : This is the destructor function for the class device_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the device_address_space class to be destroyed.
 * Return        : A pointer to a constructed device_address_space (device_address_space whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
device_address_space_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(address_space_t*,self) != &_DeviceAddressSpaceClass_ );
	function_precondition ( dynamic_cast(address_space_t,__class_DeviceAddressSpace,self) != NULL );
}

static inline device_address_space_t *
device_address_space_init (device_address_space_t *const das, const __oca_device_address_space_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("das=%p,creation_arguments=%p", das, creation_arguments);

	function_precondition ( das != NULL );
	function_precondition ( typeid(das) == __class_DeviceAddressSpace );
	function_precondition ( mm_addrspace_nr_segments(das) > 0 );
	function_precondition ( creation_arguments != NULL );

	address_space_t *const as = __mm_to_addrspace(das);
	const unsigned int nr_segs = mm_addrspace_nr_segments(das);

	das->das_mmio_segtab = kmemallocate(nr_segs * sizeof(das->das_mmio_segtab[0]));

	if ( unlikely ( das->das_mmio_segtab == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	assert ( typeid(list_first(&as->as_segments.msl_segments)->mse_segment) == __class_DeviceMemorySegment );
	das->das_mmio_segtab[__ctrl_regspace]	= __mm_to_device_memory_segment(list_first(&as->as_segments.msl_segments)->mse_segment);

	if ( nr_segs > 1 ) {
		assert ( typeid(list_next(list_first(&as->as_segments.msl_segments), mse_seglentry)->mse_segment) == __class_DeviceMemorySegment );
		das->das_mmio_segtab[__data_regspace]	= __mm_to_device_memory_segment(list_next(list_first(&as->as_segments.msl_segments), mse_seglentry)->mse_segment);
	}

	das->das_nr_mmio_segs = as->as_segments.msl_nr_segments;

	return das;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
