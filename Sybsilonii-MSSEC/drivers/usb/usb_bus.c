
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    usb_bus.c                                                                       **
 **  Description: This is the implementation of the usb_bus class's methods (the constructor and  **
 **               destructor, etc.)                                                               **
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

#include <interconnects/usb.h>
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

static void*	usb_bus_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		usb_bus_destructor	(void *const self);

static inline usb_bus_t* usb_bus_init		(usb_bus_t *const usb_bus);
static inline usb_bus_t* usb_bus_deinit	(usb_bus_t *const usb_bus);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const bus_t _BusClass_;

const usb_bus_t _USBBusClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "usb_bus",
		._baseclass_= { /* override the derived superclass object's methods and member variables */
			.construct	= usb_bus_constructor,
			.destruct	= usb_bus_destructor,
			.size			= sizeof(usb_bus_t),
			.base			= (type_descriptor_t *) &_BusClass_,
			.Type			= &_USBBusClass_,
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : usb_bus_constructor (usb_bus::constructor)
 * Description   : This is the constructor function for the usb_bus class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class usb_bus to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed usb_bus.
 *                 @parent - The parent of the constructed usb_bus or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the usb_bus.
 * Return        : A pointer to the newly initialized usb_bus.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed usb_bus, therefore the memory for the usb_bus (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
usb_bus_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	usb_bus_t *const self_usb_bus = self;
	/* construction of the usb_bus's part of the object */
	return usb_bus_init (self_usb_bus);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : usb_bus_destructor (usb_bus::destructor)
 * Description   : This is the destructor function for the class usb_bus.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the usb_bus class to be destroyed.
 * Return        : A pointer to a constructed usb_bus (usb_bus whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
usb_bus_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	usb_bus_t *const self_usb_bus = self;

	/* usb_bus destruction */
	usb_bus_deinit (self_usb_bus);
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
 * Function Name : usb_bus_init
 * Description   : Initialize a newly allocated usb_bus and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new usb_bus.
 ******************************************************************************************/

static inline usb_bus_t*
usb_bus_init (usb_bus_t *const usb_bus)
{
	debug_printf_function_trace("usb_bus=%p", (void*)usb_bus);
	function_precondition ( usb_bus != NULL );
	return usb_bus;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : usb_bus_deinit
 * Description   : Release all the resources acquried by a usb_bus back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static inline usb_bus_t*
usb_bus_deinit (usb_bus_t *const usb_bus)
{
	debug_printf_function_trace("usb_bus=%p", (void*)usb_bus);
	function_precondition ( usb_bus != NULL );
	return usb_bus;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
