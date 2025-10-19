
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    watchdog.c                                                                      **
 **  Description: This is the implementation of the watchdog class's methods (the constructor     **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <devices/watchdog.h>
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

static void*	watchdog_device_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		watchdog_device_destructor		(void *const self);

static inline watchdog_device_t* watchdog_device_init (watchdog_device_t *const watchdog_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const device_t _DeviceClass_;

const watchdog_device_t _WatchdogDeviceClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "watchdog_device",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= watchdog_device_constructor,
			.destruct	= watchdog_device_destructor,
			.size			= sizeof(watchdog_device_t),
			.base			= (type_descriptor_t *) &_DeviceClass_,
			.Type			= &_WatchdogDeviceClass_,
		},
	},
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : watchdog_device_constructor (watchdog_device::constructor)
 * Description   : This is the constructor function for the watchdog_device class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class watchdog_device to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed watchdog_device.
 *                 @parent - The parent of the constructed watchdog_device or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the watchdog_device.
 * Return        : A pointer to the newly initialized watchdog_device.
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated watchdog_device and make it a
 *                 constructed watchdog_device, therefore the watchdog_device for the watchdog_device
 *                 (@self) itself should have already been allocated before the constructor is called!
 ****************************************************************************************************************/

static void*
watchdog_device_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	watchdog_device_t *const self_watchdog_device = self;
	/* construction of the watchdog_device's part of the object */
	return watchdog_device_init (self_watchdog_device);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : watchdog_device_destructor (watchdog_device::destructor)
 * Description   : This is the destructor function for the class watchdog_device.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the watchdog_device class to be destroyed.
 * Return        : A pointer to a constructed watchdog_device (watchdog_device whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any watchdog_device allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
watchdog_device_destructor (void *const self)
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
 * Function Name : watchdog_device_init
 * Description   : Initialize a newly allocated watchdog_device and acquire watchdog_device.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough watchdog_device for the new watchdog_device.
 ******************************************************************************************/

static inline watchdog_device_t*
watchdog_device_init (watchdog_device_t *const watchdog_device)
{
	debug_printf_function_trace("watchdog_device=%p", (void*)watchdog_device);
	function_precondition ( watchdog_device != NULL );
	return watchdog_device;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
