
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    terminal.c                                                                      **
 **  Description: This is the implementation of the terminal class's methods (the constructor     **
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

#include <devices/terminal.h>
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

static void*	terminal_device_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		terminal_device_destructor		(void *const self);

static inline terminal_device_t* terminal_device_init (terminal_device_t *const terminal_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const device_t _DeviceClass_;

const terminal_device_t __class_TerminalDevice_ = {
	._baseclass_._baseclass_ = {
		.name				= "terminal_device",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= terminal_device_constructor,
			.destruct	= terminal_device_destructor,
			.size			= sizeof(terminal_device_t),
			.base			= (type_descriptor_t *) &_DeviceClass_,
			.Type			= &__class_TerminalDevice_,
		},
	},
};

const terminal_device_t *const __class_TerminalDevice = &__class_TerminalDevice_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : terminal_device_constructor (terminal_device::constructor)
 * Description   : This is the constructor function for the terminal_device class.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class terminal_device to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed terminal_device.
 *                 @parent - The parent of the constructed terminal_device or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the terminal_device.
 * Return        : A pointer to the newly initialized terminal_device.
 * ---------------------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated terminal_device and make it a
 *                 constructed terminal_device, therefore the terminal_device for the terminal_device
 *                 (@self) itself should have already been allocated before the constructor is called!
 *****************************************************************************************************************/

static void*
terminal_device_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	terminal_device_t *const self_terminal_device = self;
	/* construction of the terminal_device's part of the object */
	return terminal_device_init (self_terminal_device);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : terminal_device_destructor (terminal_device::destructor)
 * Description   : This is the destructor function for the class terminal_device.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the terminal_device class to be destroyed.
 * Return        : A pointer to a constructed terminal_device (terminal_device whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any terminal_device allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
terminal_device_destructor (void *const self)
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
 * Function Name : terminal_device_init
 * Description   : Initialize a newly allocated terminal_device and acquire terminal_device.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough terminal_device for the new terminal_device.
 ******************************************************************************************/

static inline terminal_device_t*
terminal_device_init (terminal_device_t *const terminal_device)
{
	debug_printf_function_trace("terminal_device=%p", (void*)terminal_device);
	function_precondition ( terminal_device != NULL );
	return terminal_device;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
