
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    architectures/x86/interrupt.c                                                   **
 **  Description: x86 architecture-specific x86 interrupt definition.                             **
 ** _____________________________________________________________________________________________ **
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
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <assertion.h>
#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/interrupts/interrupt_handlers.h>
#include <architecture/kernel/tables.h>
#include <memory-management/mm_percpu_memory.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	__arch_x86_interrupt_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		__arch_x86_interrupt_destructor	(void *const self);

static __arch_x86_interrupt_t* __arch_x86_interrupt_init
	(__arch_x86_interrupt_t *const interrupt, status_t* status, const __arch_x86_oca_interrupt_construction_arguments_t* creation_arguments);

static __arch_x86_interrupt_t* __arch_x86_interrupt_deinit	(__arch_x86_interrupt_t *const interrupt);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const interrupt_t _InterruptClass_;

const __arch_x86_interrupt_t __arch_x86_class_Interrupt_ = {
	._baseclass_._baseclass_._baseclass_ = {
		.name				= "arch_x86_interrupt",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= __arch_x86_interrupt_constructor,
			.destruct	= __arch_x86_interrupt_destructor,
			.size			= sizeof(__arch_x86_interrupt_t),
			.base			= (type_descriptor_t *) &_InterruptClass_,
			.Type			= &__arch_x86_class_Interrupt_,
		},
	},
};

const __arch_x86_interrupt_t *const __arch_x86_class_Interrupt = &__arch_x86_class_Interrupt_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_interrupt_constructor (__arch_x86_interrupt::constructor)
 * Description   : This is the constructor function for the interrupt class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class interrupt to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed interrupt.
 *                 @parent - The parent of the constructed interrupt or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the interrupt.
 * Return        : A pointer to the newly initialized interrupt.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed interrupt, therefore the memory for the interrupt (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__arch_x86_interrupt_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_interrupt_t *const self_interrupt = self;

	const __arch_x86_oca_interrupt_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_interrupt_construction_arguments_t *) vargs;

	/* construction of the interrupt's part of the object */
	return __arch_x86_interrupt_init (self_interrupt, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_interrupt_destructor (__arch_x86_interrupt::destructor)
 * Description   : This is the destructor function for the class interrupt.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the interrupt class to be destroyed.
 * Return        : A pointer to a constructed interrupt (interrupt whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
__arch_x86_interrupt_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	__arch_x86_interrupt_t *const self_interrupt = self;

	/* interrupt destruction */
	__arch_x86_interrupt_deinit (self_interrupt);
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
 * Function Name : interrupt_init
 * Description   : Initialize a newly allocated interrupt and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new interrupt.
 ******************************************************************************************/

static __arch_x86_interrupt_t*
__arch_x86_interrupt_init (__arch_x86_interrupt_t *const interrupt, status_t *const status,
									const __arch_x86_oca_interrupt_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("interrupt=%p,status=%p,creation_arguments=%p", interrupt, status, creation_arguments);

	function_precondition ( interrupt != NULL );
	function_precondition ( creation_arguments != NULL );

	return interrupt;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : interrupt_deinit
 * Description   : Release all the resources acquried by a interrupt back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static __arch_x86_interrupt_t*
__arch_x86_interrupt_deinit (__arch_x86_interrupt_t *const interrupt)
{
	debug_printf_function_trace("interrupt=%p", interrupt);
	function_precondition ( interrupt != NULL );
	return interrupt;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
