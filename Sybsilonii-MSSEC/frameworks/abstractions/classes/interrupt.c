
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt.c                                                                     **
 **  Description: This is the implementation of the interrupt class's methods (the constructor    **
 **               and destructor, etc.)                                                           **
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

#include <classes/interrupt.h>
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

static void*	interrupt_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		interrupt_destructor		(void *const self);

static interrupt_t* interrupt_init
	(interrupt_t *const interrupt, status_t* status, const __oca_interrupt_construction_arguments_t* creation_arguments);

static interrupt_t* interrupt_deinit (interrupt_t *const interrupt);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ResourceClass_;

const interrupt_t _InterruptClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "interrupt",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= interrupt_constructor,
			.destruct	= interrupt_destructor,
			.size			= sizeof(interrupt_t),
			.alignment	= alignof(interrupt_t),
			.base			= (type_descriptor_t *) &_ResourceClass_,
			.Type			= &_InterruptClass_,
		},
	},
};

const interrupt_t *const __class_Interrupt = &_InterruptClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_constructor (interrupt::constructor)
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
interrupt_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	interrupt_t *const self_interrupt = self;

	const __oca_interrupt_construction_arguments_t *const creation_arguments =
		(__oca_interrupt_construction_arguments_t *) vargs;

	/* construction of the interrupt's part of the object */
	return interrupt_init (self_interrupt, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_destructor (interrupt::destructor)
 * Description   : This is the destructor function for the class interrupt.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the interrupt class to be destroyed.
 * Return        : A pointer to a constructed interrupt (interrupt whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
interrupt_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	interrupt_t *const self_interrupt = self;

	/* interrupt destruction */
	interrupt_deinit (self_interrupt);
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

static interrupt_t*
interrupt_init	(interrupt_t* interrupt, status_t *const status, const __oca_interrupt_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("interrupt=%p,status=%p,creation_arguments=%p", interrupt, status, creation_arguments);

	function_precondition ( interrupt != NULL );
	function_precondition ( creation_arguments != NULL );

	irqnum_t						  			irq_num			  = creation_arguments->irq_num;
	irq_type_t					  			irq_type			  = creation_arguments->irq_type;
	const cpumask_t					*	cpumask			  = creation_arguments->cpumask;
	interrupt_handler_t					handler_fn		  = creation_arguments->handler_fn;
	void*								  		fn_argument		  = creation_arguments->fn_argument;
	interrupt_slowpath_service_t	*	slowpath_handler = creation_arguments->slowpath_handler;

	debug_printf_trace("interrupt=%p,irq_num=%u,irq_type=%d,cpumask=%p,handler_fn=%p,fn_argument=%p,slowpath_handler=%p",
							 interrupt, irq_num, irq_type, cpumask, handler_fn, fn_argument, slowpath_handler);

	function_precondition ( handler_fn != NULL );
	function_precondition ( cpumask != NULL );

	interrupt->irq_irqnum = irq_num;
	interrupt->irq_type = irq_type;

	interrupt->irq_handler_function = handler_fn;
	interrupt->irq_fn_argument		  = fn_argument;
	interrupt->irq_slowpath_handler = slowpath_handler;

	static_cpumask_init(&interrupt->cpu_affinity_cpumask);
	static_cpumask_init(&interrupt->cpu_allowed_cpumask);

	cpumask_copy(&interrupt->cpu_affinity_cpumask, cpumask);

	/* disallow thread assignment to any cpu before initialization is completed;
	 * thread will assigned to cpu set in later stage. */
	cpumask_clear_all_idxs(&interrupt->cpu_affinity_cpumask);
	cpumask_clear_all_idxs(&interrupt->cpu_allowed_cpumask);

//	cpumask_copy(&interrupt->cpu_affinity_cpumask, cpumask);

	function_postcondition ( interrupt != NULL );
	function_postcondition ( interrupt->irq_handler_function != NULL );

	return interrupt;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : interrupt_deinit
 * Description   : Release all the resources acquried by a interrupt back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static interrupt_t*
interrupt_deinit (interrupt_t *const interrupt)
{
	debug_printf_function_trace("interrupt=%p", interrupt);
	function_precondition ( interrupt != NULL );
	return interrupt;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
