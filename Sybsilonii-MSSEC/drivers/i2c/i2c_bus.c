
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    i2c_bus.c                                                                       **
 **  Description: This is the implementation of the i2c_bus class's methods (the constructor and  **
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

#include <types.h>
#include <classes/bus.h>
#include <classes/device.h>
#include <classes/device-driver.h>
#include <bus/i2c.h>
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

static void*	i2c_bus_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		i2c_bus_destructor	(void *const self);

static inline i2c_bus_t* i2c_bus_init		(i2c_bus_t *const i2c_bus);
static inline i2c_bus_t* i2c_bus_deinit	(i2c_bus_t *const i2c_bus);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const bus_t _BusClass_;

const i2c_bus_t _I2CBusClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "i2c_bus",
		._baseclass_= { /* override the derived superclass object's methods and member variables */
			.construct	= i2c_bus_constructor,
			.destruct	= i2c_bus_destructor,
			.size			= sizeof(i2c_bus_t),
			.base			= (type_descriptor_t *) &_BusClass_,
			.Type			= &_I2CBusClass_,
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
 * Function Name : i2c_bus_constructor (i2c_bus::constructor)
 * Description   : This is the constructor function for the i2c_bus class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class i2c_bus to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed i2c_bus.
 *                 @parent - The parent of the constructed i2c_bus or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the i2c_bus.
 * Return        : A pointer to the newly initialized i2c_bus.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed i2c_bus, therefore the memory for the i2c_bus (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
i2c_bus_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	i2c_bus_t *const self_i2c_bus = self;
	/* construction of the i2c_bus's part of the object */
	return i2c_bus_init (self_i2c_bus);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : i2c_bus_destructor (i2c_bus::destructor)
 * Description   : This is the destructor function for the class i2c_bus.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the i2c_bus class to be destroyed.
 * Return        : A pointer to a constructed i2c_bus (i2c_bus whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
i2c_bus_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	i2c_bus_t *const self_i2c_bus = self;

	/* i2c_bus destruction */
	i2c_bus_deinit (self_i2c_bus);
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
 * Function Name : i2c_bus_init
 * Description   : Initialize a newly allocated i2c_bus and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new i2c_bus.
 ******************************************************************************************/

static inline i2c_bus_t*
i2c_bus_init (i2c_bus_t *const i2c_bus)
{
	debug_printf_function_trace("i2c_bus=%p", (void*)i2c_bus);
	function_precondition ( i2c_bus != NULL );
	return i2c_bus;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : i2c_bus_deinit
 * Description   : Release all the resources acquried by a i2c_bus back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static inline i2c_bus_t*
i2c_bus_deinit (i2c_bus_t *const i2c_bus)
{
	debug_printf_function_trace("i2c_bus=%p", (void*)i2c_bus);
	function_precondition ( i2c_bus != NULL );
	return i2c_bus;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
