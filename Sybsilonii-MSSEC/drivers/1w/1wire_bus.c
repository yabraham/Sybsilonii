
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    1wire_bus.c                                                                     **
 **  Description: This is the implementation of the onewire_bus class's methods (the constructor **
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

static void*	onewire_bus_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		onewire_bus_destructor	(void *const self);

static onewire_bus_t* onewire_bus_init		(onewire_bus_t* onewire_bus, const __oca_onewire_bus_construction_arguments_t* creation_arguments);
static onewire_bus_t* onewire_bus_deinit	(onewire_bus_t* onewire_bus);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const bus_t _BusClass_;

const bus_t _OneWireBusClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "1wire_bus",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= onewire_bus_constructor,
			.destruct	= onewire_bus_destructor,
			.size			= sizeof(onewire_bus_t),
			.alignment	= alignof(onewire_bus_t),
			.base			= (type_descriptor_t *) &_BusClass_,
			.Type			= &_OneWireBusClass_,
		},
	},
};

const bus_t *const __class_OneWire_Bus = &_OneWireBusClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_bus_constructor (onewire_bus::constructor)
 * Description   : This is the constructor function for the onewire_bus class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class onewire_bus to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed onewire_bus.
 *                 @parent - The parent of the constructed onewire_bus or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the onewire_bus.
 * Return        : A pointer to the newly initialized onewire_bus.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed onewire_bus, therefore the memory for the onewire_bus (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
onewire_bus_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	onewire_bus_t *const self_onewire_bus = self;

	const __oca_onewire_bus_construction_arguments_t *const creation_arguments =
		(__oca_onewire_bus_construction_arguments_t *) vargs;

	/* construction of the onewire_bus's part of the object */
	return onewire_bus_init (self_onewire_bus, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_bus_destructor (onewire_bus::destructor)
 * Description   : This is the destructor function for the class onewire_bus.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the onewire_bus class to be destroyed.
 * Return        : A pointer to a constructed onewire_bus (onewire_bus whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
onewire_bus_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	onewire_bus_t *const self_onewire_bus = self;

	/* onewire_bus destruction */
	onewire_bus_deinit (self_onewire_bus);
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
 * Function Name : onewire_bus_init
 * Description   : Initialize a newly allocated onewire_bus and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new onewire_bus.
 ******************************************************************************************/

static onewire_bus_t*
onewire_bus_init (onewire_bus_t *const onewire_bus, const __oca_onewire_bus_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("onewire_bus=%p,creation_arguments=%p", onewire_bus, creation_arguments);
	function_precondition ( onewire_bus != NULL );
	function_precondition ( creation_arguments != NULL );
	return onewire_bus;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : onewire_bus_deinit
 * Description   : Release all the resources acquried by a onewire_bus back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static onewire_bus_t*
onewire_bus_deinit (onewire_bus_t *const onewire_bus)
{
	debug_printf_function_trace("onewire_bus=%p", onewire_bus);
	function_precondition ( onewire_bus != NULL );
	return onewire_bus;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
