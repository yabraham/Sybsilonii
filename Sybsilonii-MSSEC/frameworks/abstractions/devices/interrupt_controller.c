
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt_controller.c                                                          **
 **  Description: This is the implementation of the interrupt_controller class's methods (the     **
 **               constructor and destructor, etc.)                                               **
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

#include <devices/interrupt_controller.h>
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

static void*	interrupt_controller_constructor	(void* self, status_t* status, va_list* vargs);
static void		interrupt_controller_destructor	(void* self);

static interrupt_controller_t* interrupt_controller_init
	(interrupt_controller_t* interrupt_controller, status_t* status, const __oca_interrupt_controller_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const device_t _DeviceClass_;

const interrupt_controller_t _InterruptControllerClass_ = {
	._baseclass_._baseclass_ = {
		.name				= "interrupt_controller",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= interrupt_controller_constructor,
			.destruct	= interrupt_controller_destructor,
			.size			= sizeof(interrupt_controller_t),
			.alignment	= alignof(interrupt_controller_t),
			.base			= (type_descriptor_t *) &_DeviceClass_,
			.Type			= &_InterruptControllerClass_,
		},
	},
};

const interrupt_controller_t *const __class_InterruptController = &_InterruptControllerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : interrupt_controller_init
 * Description   : Initialize a newly allocated interrupt_controller and acquire interrupt_controller.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough interrupt_controller for the new interrupt_controller.
 ******************************************************************************************/

static interrupt_controller_t*
interrupt_controller_init (interrupt_controller_t *const interrupt_controller, status_t* status,
									const __oca_interrupt_controller_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("interrupt_controller=%p,status=%p,creation_arguments=%p", interrupt_controller, status, creation_arguments);

	function_precondition ( interrupt_controller != NULL );
	function_precondition ( creation_arguments != NULL );

	const hwirq_num_t		base_hwirq = creation_arguments->base_hwirq;
	const unsigned int	nr_hwirqs  = creation_arguments->nr_hwirqs;

	debug_printf_trace("interrupt_controller=%p,base_hwirq=%lu,nr_hwirqs=%u", interrupt_controller, base_hwirq, nr_hwirqs);

	interrupt_controller->irqctrl_base_hwirq = base_hwirq;
	interrupt_controller->irqctrl_nr_hwirqs  = nr_hwirqs;
	interrupt_controller->irqctrl_domain	  = NULL;

	if ( interrupt_controller->irqctrl_nr_hwirqs > 0 ) {

		const size_t parent_namelen = strnlen(object_name(interrupt_controller), 64);
		size_t namelen = parent_namelen + 100;

		char* table_name = kmemallocate(namelen + sizeof("/interrupts-table"));

		if ( likely ( table_name == NULL ) )
			return _MkError(__sys_Status_ERROR_Out_Of_Memory);

		strncpy(table_name, object_name(interrupt_controller), parent_namelen + 1);
		strncat(table_name, "/interrupts-table", namelen - parent_namelen);

		const memory_allocator_t *const allocator =
			( memory_allocator_of(interrupt_controller) != NULL ) ? memory_allocator_of(interrupt_controller) : __sys_kmem;

		status_t status = __sys_Status_ERROR_General_Fault;
		_fnerr_HANDLING_INIT(error_stage);

		do {

			/* Allocate the interrupt descriptors table:
			 */

			_fnerr_QUIT_ON_ERROR ( dynamic_table_initialize(&interrupt_controller->irqctrl_interrupt_descriptors, table_name, allocator, nr_hwirqs),
										  break, status, error_stage );

			status = SUCCESS;

		} while ( 0 );

		/* Rollback in case of an error.
		 */
		if ( unlikely ( status != SUCCESS ) ) {

			_fnerr_ROLLBACK_ON_ERROR_1 (error_stage,
				dynamic_table_deinitialize(&interrupt_controller->irqctrl_interrupt_descriptors)
			)

			kmemfree(table_name);

			return _MkError(status);
		}

		function_postcondition ( __object_is_dynamic_table(&interrupt_controller->irqctrl_interrupt_descriptors) );

	} /* interrupt_controller->irqctrl_nr_hwirqs > 0 */

	return interrupt_controller;
}

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __interrupt_controller_return_interrupt
 * Description   : Return the interrupt descriptor that is associated with the given hardware IRQ
 *                 @hwirqnum managed by the interrupt controller @interrupt_controller.
 ****************************************************************************************************/

extern interrupt_t*
__interrupt_controller_return_interrupt (const interrupt_controller_t *const interrupt_controller, const hwirq_num_t hwirqnum)
{
	debug_printf_function_trace("interrupt_controller=%p,hwirqnum=%u", interrupt_controller, hwirqnum);

	function_precondition ( __object_is_interrupt_controller(interrupt_controller) );
	function_precondition ( __object_is_dynamic_table(&interrupt_controller->irqctrl_interrupt_descriptors) );

	define_function_error(Status_Code_ERROR_Function_Specific_0,
								 "The hardware interrupt is not managed by this interrupt controller");

	if ( hwirqnum < interrupt_controller->irqctrl_base_hwirq || hwirqnum > interrupt_controller->irqctrl_base_hwirq + interrupt_controller->irqctrl_nr_hwirqs )
		return _MkError (function_error_reference(Status_Code_ERROR_Function_Specific_0));

	return dynamic_table_get_element_at(&interrupt_controller->irqctrl_interrupt_descriptors, hwirqnum);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_controller_constructor (interrupt_controller::constructor)
 * Description   : This is the constructor function for the interrupt_controller class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class interrupt_controller to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed interrupt_controller.
 *                 @parent - The parent of the constructed interrupt_controller or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the interrupt_controller.
 * Return        : A pointer to the newly initialized interrupt_controller.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated interrupt_controller and make it a
 *                 constructed interrupt_controller, therefore the interrupt_controller for the interrupt_controller (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
interrupt_controller_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	interrupt_controller_t *const self_interrupt_controller = self;

	const __oca_interrupt_controller_construction_arguments_t *const creation_arguments =
		(__oca_interrupt_controller_construction_arguments_t *) vargs;

	function_precondition ( creation_arguments != NULL );

	/* construction of the interrupt_controller's part of the object */
	return interrupt_controller_init (self_interrupt_controller, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_controller_destructor (interrupt_controller::destructor)
 * Description   : This is the destructor function for the class interrupt_controller.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the interrupt_controller class to be destroyed.
 * Return        : A pointer to a constructed interrupt_controller (interrupt_controller whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any interrupt_controller allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
interrupt_controller_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
