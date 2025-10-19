
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    1wire_device.c                                                                  **
 **  Description: This is the implementation of the onewire_device class's methods (the constru- **
 **               ctor and destructor, etc.)                                                      **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <bus/1wire.h>
#include <debug/debug_trace_print.h>
#include <utilities/function_macros.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	onewire_device_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		onewire_device_destructor		(void *const self);

static onewire_device_t* onewire_device_init		(onewire_device_t* onewire_device, const __oca_onewire_device_construction_arguments_t* creation_arguments);
static onewire_device_t* onewire_device_deinit	(onewire_device_t* onewire_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const device_t _DeviceClass_;

const device_t _OneWireDeviceClass_ = {
	._baseclass_ = {
		.name				= "onewire_device",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= onewire_device_constructor,
			.destruct	= onewire_device_destructor,
			.size			= sizeof(onewire_device_t),
			.alignment	= alignof(onewire_device_t),
			.base			= (type_descriptor_t *) &_DeviceClass_,
			.Type			= &_OneWireDeviceClass_,
		},
	},
};

const device_t *const __class_OneWire_Device = &_OneWireDeviceClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_device_constructor (onewire_device::constructor)
 * Description   : This is the constructor function for the onewire_device class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class onewire_device to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed onewire_device.
 *                 @parent - The parent of the constructed onewire_device or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the onewire_device.
 * Return        : A pointer to the newly initialized onewire_device.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed onewire_device, therefore the memory for the onewire_device (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
onewire_device_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	onewire_device_t *const self_onewire_device = self;

	const __oca_onewire_device_construction_arguments_t *const creation_arguments =
		(__oca_onewire_device_construction_arguments_t *) vargs;

	/* construction of the onewire_device's part of the object */
	return onewire_device_init (self_onewire_device, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_device_destructor (onewire_device::destructor)
 * Description   : This is the destructor function for the class onewire_device.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the onewire_device class to be destroyed.
 * Return        : A pointer to a constructed onewire_device (onewire_device whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
onewire_device_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	onewire_device_t *const self_onewire_device = self;

	/* onewire_device destruction */
	onewire_device_deinit (self_onewire_device);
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
 * Function Name : onewire_device_init
 * Description   : Initialize a newly allocated onewire_device and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new onewire_device.
 ******************************************************************************************/

static onewire_device_t*
onewire_device_init (onewire_device_t *const onewire_device, const __oca_onewire_device_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("onewire_device=%p,creation_arguments=%p", onewire_device, creation_arguments);
	function_precondition ( onewire_device != NULL );
	function_precondition ( creation_arguments != NULL );
	return onewire_device;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : onewire_device_deinit
 * Description   : Release all the resources acquried by a onewire_device back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static onewire_device_t*
onewire_device_deinit (onewire_device_t *const onewire_device)
{
	debug_printf_function_trace("onewire_device=%p", onewire_device);
	function_precondition ( onewire_device != NULL );
	return onewire_device;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
