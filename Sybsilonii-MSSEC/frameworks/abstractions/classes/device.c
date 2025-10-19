
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device.c                                                                        **
 **  Description: This is the implementation of the device class's methods (the constructor and   **
 **               destructor, etc.)                                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <classes/device.h>
#include <memory-management/address_spaces/device_address_space.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	device_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		device_destructor		(void *const self);

static device_t* device_init (device_t* device, status_t* status, const __oca_device_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const device_t _DeviceClass_ = {
	._baseclass_ = {
		.name				= "device",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= device_constructor,
			.destruct	= device_destructor,
			.size			= sizeof(device_t),
			.alignment	= alignof(device_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_DeviceClass_,
		},
	},
};

const device_t *const __class_Device = &_DeviceClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_constructor (device::constructor)
 * Description   : This is the constructor function for the device class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class device to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed device.
 *                 @parent - The parent of the constructed device or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the device.
 * Return        : A pointer to the newly initialized device.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed device, therefore the memory for the device (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
device_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	device_t *const self_device = self;

	const __oca_device_construction_arguments_t *const creation_arguments =
		(__oca_device_construction_arguments_t *) vargs;

	/* construction of the device's part of the object */
	return device_init (self_device, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_destructor (device::destructor)
 * Description   : This is the destructor function for the class device.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the device class to be destroyed.
 * Return        : A pointer to a constructed device (device whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
device_destructor (void *const self)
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
 * Function Name : device_init
 * Description   : Initialize a newly allocated device and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new device.
 ******************************************************************************************/

static device_t *
device_init (device_t *const device, status_t *const status, const __oca_device_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("device=%p,status=%p,creation_arguments=%p", device, status, creation_arguments);

	function_precondition ( device != NULL );
	function_precondition ( __ooc_is_object(device) );
	function_precondition ( creation_arguments != NULL );
	function_precondition (   (creation_arguments->dev_mmio_segtab != NULL && creation_arguments->dev_nr_mmio_segs > 0)
									|| creation_arguments->dev_nr_mmio_segs == 0 );

	mm_device_memory_segment_t *const dev_mmio_segtab	= creation_arguments->dev_mmio_segtab;
	unsigned int							 dev_nr_mmio_segs	= creation_arguments->dev_nr_mmio_segs;

	debug_printf_trace("device=%p,dev_mmio_segtab=%p,dev_nr_mmio_segs=%u", device, dev_mmio_segtab, dev_nr_mmio_segs);

	if ( dev_mmio_segtab != NULL && dev_nr_mmio_segs > 0 ) {

		assert_loop (
			for ( unsigned int seg_i = 0; seg_i < dev_nr_mmio_segs; ++seg_i ),
				typeid(&dev_mmio_segtab[seg_i]) == __class_DeviceMemorySegment );

		const memory_allocator_t *const A = (memory_allocator_of(device) != NULL) ? memory_allocator_of(device) : __sys_kmem;

		device_address_space_t *const dev_addrspace =
			device_address_space_initialize(&device->dev_addrspace, A, dev_mmio_segtab, dev_nr_mmio_segs,
													  object_name(device), device /*parent*/, NULL /*cookie*/);

		if ( unlikely ( dev_addrspace == NULL || _isError(dev_addrspace) ) ) {
			if ( status != NULL )
				*status = __sys_Status_ERROR_Out_Of_Memory;
			return (dev_addrspace == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : (device_t *) dev_addrspace;
		}
	}

	return device;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
