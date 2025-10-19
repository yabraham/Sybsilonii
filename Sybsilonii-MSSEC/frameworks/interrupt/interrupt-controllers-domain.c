
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt-controllers-domain.c                                                  **
 **  Description: This is the definition of interrupt controllers domain which aggregates multip- **
 **               -le interrupt controllers for uniform and coherent interrupt management.        **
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

#include <classes/interrupt.h>
#include <interrupt/interrupt-controllers-domain.h>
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

static void*	interrupt_controllers_domain_constructor	(void* self, status_t* status, va_list* vargs);
static void		interrupt_controllers_domain_destructor	(void* self);

static interrupt_controllers_domain_t* interrupt_controllers_domain_init
	(interrupt_controllers_domain_t* intrctrl_domain, const __oca_interrupt_controller_domain_construction_arguments_t* creation_arguments);

static void interrupt_controllers_domain_deinit	(interrupt_controllers_domain_t* intrctrl_domain);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const interrupt_controllers_domain_t _InterruptControllersDomainClass_ = {
	._baseclass_ = {
		.name				= "interrupt-controllers-domain",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= interrupt_controllers_domain_constructor,
			.destruct	= interrupt_controllers_domain_destructor,
			.size			= sizeof(interrupt_controllers_domain_t),
			.alignment	= alignof(interrupt_controllers_domain_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_InterruptControllersDomainClass_,
		},
	},
};

const interrupt_controllers_domain_t *const __class_InterruptControllersDomain = &_InterruptControllersDomainClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrctrldom_add_interrupt_controller
 * Description   : Add the interrupt controller @intr_ctrl to the domain @intrctrl_domain.
 ****************************************************************************************************/

extern status_t
__intrctrldom_add_interrupt_controller (interrupt_controllers_domain_t *const intrctrl_domain, interrupt_controller_t *const intr_ctrl)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p,intr_ctrl=%p", intrctrl_domain, intr_ctrl);

	function_precondition ( __object_is_interrupt_controllers_domain(intrctrl_domain) );
	function_precondition ( __object_is_interrupt_controller(intr_ctrl) );

	debug_printf_trace("Adding the interrupt controller %s (%p) as a member in interrupt controllers domain %s (%p)... ",
							 interrupt_controller_name(intr_ctrl), intr_ctrl, interrupt_controllers_domain_name(intrctrl_domain), intrctrl_domain);

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The interrupt controller is already a member of a different domain");
	define_function_error(Status_Code_ERROR_Function_Specific_1, "No hardware interrupt slots available");

	if ( intr_ctrl->irqctrl_nr_hwirqs == 0 )
		return __sys_Status_ERROR_Invalid_Argument;

	if ( intr_ctrl->irqctrl_domain != NULL )
		return function_error_reference(Status_Code_ERROR_Function_Specific_0);

	const hwirq_num_t	base_irq = intr_ctrl->irqctrl_base_hwirq;
	const hwirq_num_t	end_irq	= intr_ctrl->irqctrl_base_hwirq + intr_ctrl->irqctrl_nr_hwirqs - 1;

	debug_printf_trace("The interrupt controller %s (%p) provides hwirqs in the range [%u, %u].",
							 interrupt_controller_name(intr_ctrl), intr_ctrl, base_irq, end_irq);

	assert ( end_irq < (hwirq_num_t)~0 );

	if ( end_irq >= bitmap_numofbits(&intrctrl_domain->icdom_member_interrupts) ) {
		if ( unlikely ( dynamic_bitmap_resize(&intrctrl_domain->icdom_member_interrupts, end_irq + 1) == NULL ) )
			return __sys_Status_ERROR_Out_Of_Memory;
		if ( unlikely ( dynamic_bitmap_resize(&intrctrl_domain->icdom_interrupts_freestore, end_irq + 1) == NULL ) )
			return __sys_Status_ERROR_Out_Of_Memory;
	}

	hwirq_num_t irq = base_irq;

	while ( irq <= end_irq ) {
		if ( ! bitmap_test_and_set_bit(&intrctrl_domain->icdom_member_interrupts, irq) ) break;
		if ( ! bitmap_test_and_set_bit(&intrctrl_domain->icdom_interrupts_freestore, irq) ) break;
		irq++;
	}

	if ( irq <= end_irq ) {	/* error occured...? */
		/* ... then rollback. */
		do {
			bitmap_clear_bit(&intrctrl_domain->icdom_member_interrupts, irq);
			bitmap_clear_bit(&intrctrl_domain->icdom_interrupts_freestore, irq);
		} while ( irq > 0 && --irq >= base_irq );
		return function_error_reference(Status_Code_ERROR_Function_Specific_1);
	}

	assert ( bitmap_test_nr_bits_set(&intrctrl_domain->icdom_member_interrupts,
												intr_ctrl->irqctrl_base_hwirq, intr_ctrl->irqctrl_nr_hwirqs) );
	assert ( bitmap_test_nr_bits_set(&intrctrl_domain->icdom_interrupts_freestore,
												intr_ctrl->irqctrl_base_hwirq, intr_ctrl->irqctrl_nr_hwirqs) );

	for ( irq = base_irq; irq <= end_irq ; ++irq )
		if ( unlikely ( dynamic_table_insert_element_at(&intrctrl_domain->icdom_interrupt_controllers,
																		irq, intr_ctrl) == NULL ) ) break;

	if ( irq <= end_irq ) {	/* error occured...? */
		/* ... then rollback. */
		do {
			bitmap_clear_bit(&intrctrl_domain->icdom_member_interrupts, irq);
			bitmap_clear_bit(&intrctrl_domain->icdom_interrupts_freestore, irq);
		} while ( irq > 0 && --irq >= base_irq );
		return function_error_reference(Status_Code_ERROR_Function_Specific_1);
	}

	intr_ctrl->irqctrl_domain = intrctrl_domain;

	debug_printf_trace("Added the interrupt controller ‘%s’ to the controllers domain ‘%s’ for hwirqs [%u, %u] (%lu IRQs).",
							 interrupt_controller_name(intr_ctrl), interrupt_controllers_domain_name(intrctrl_domain), base_irq, end_irq, end_irq - base_irq + 1);

	return SUCCESS;
}

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrctrldom_remove_interrupt_controller
 * Description   : Remove the interrupt controller @intr_ctrl from the domain @intrctrl_domain.
 ****************************************************************************************************/

extern status_t
__intrctrldom_remove_interrupt_controller (interrupt_controllers_domain_t *const intrctrl_domain, interrupt_controller_t *const intr_ctrl)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p,intr_ctrl=%p", intrctrl_domain, intr_ctrl);

	function_precondition ( __object_is_interrupt_controllers_domain(intrctrl_domain) );
	function_precondition ( __object_is_interrupt_controller(intr_ctrl) );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The interrupt controller is not a member of the domain");

	if ( intr_ctrl->irqctrl_nr_hwirqs == 0 )
		return __sys_Status_ERROR_Invalid_Argument;

	if ( intr_ctrl->irqctrl_domain != intrctrl_domain )
		return function_error_reference(Status_Code_ERROR_Function_Specific_0);

	const hwirq_num_t	base_irq = intr_ctrl->irqctrl_base_hwirq;
	const hwirq_num_t	end_irq	= intr_ctrl->irqctrl_base_hwirq + intr_ctrl->irqctrl_nr_hwirqs - 1;

	assert ( end_irq < (hwirq_num_t)~0 );

	for ( hwirq_num_t irq = base_irq; irq <= end_irq; ++irq ) {
		bitmap_clear_bit(&intrctrl_domain->icdom_member_interrupts, irq);
		bitmap_clear_bit(&intrctrl_domain->icdom_interrupts_freestore, irq);
	}

	/* Check for the opportunity to reduce the bitmap and free some memory. */
	if ( base_irq > 0 && end_irq == bitmap_numofbits(&intrctrl_domain->icdom_interrupts_freestore) - 1 ) {
		dynamic_bitmap_resize(&intrctrl_domain->icdom_member_interrupts, base_irq);
		dynamic_bitmap_resize(&intrctrl_domain->icdom_interrupts_freestore, base_irq);
	}

	intr_ctrl->irqctrl_domain = NULL;

	debug_printf_trace("Removed the interrupt controller ‘%s’ from the controllers domain ‘%s’ for hwirqs [%u, %u] (%lu IRQs).",
							 interrupt_controller_name(intr_ctrl), interrupt_controllers_domain_name(intrctrl_domain), base_irq, end_irq, end_irq - base_irq + 1);

	return SUCCESS;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __intrctrldom_return_controller
 * Description   : Return the interrupt controller associated with a given hardware interrupt (hwirq) in
 *                 the given interrupt controllers domain @intrctrl_domain.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @hwirq           - The hardware interrupt vector whose controller is to be return.
 * Return        : The interrupt controller of the hardware interrupt @hwirq.
 **********************************************************************************************************/

extern interrupt_controller_t*
__intrctrldom_return_controller (const interrupt_controllers_domain_t *const intrctrl_domain, const hwirq_num_t hwirqnum)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p,hwirqnum=%u", intrctrl_domain, hwirqnum);

	function_precondition ( __object_is_interrupt_controllers_domain(intrctrl_domain) );

	define_function_error(Status_Code_ERROR_Function_Specific_0,
								 "There is no interrupt controller associated with the given hardware interrupt");

	if ( ! bitmap_test_bit_cleared(&intrctrl_domain->icdom_member_interrupts, hwirqnum) )
		return _MkError(function_error_reference(Status_Code_ERROR_Function_Specific_0));

	return dynamic_table_get_element_at(&intrctrl_domain->icdom_interrupt_controllers, hwirqnum);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __intrctrldom_allocate_interrupt
 * Description   : Allocate an hardware interrupt (hwirq) in the given domain @intrctrl_domain.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @hwirqnum        - The required hardware interrupt (IRQ) number (line).
 *                 @interrupt       - The interrupt descriptor to be updated according to the workings
 *                                    of the associated interrupt controller of hw IRQ @hwirqnum.
 *******************************************************************************************************/

extern status_t
__intrctrldom_allocate_interrupt (interrupt_controllers_domain_t *const intrctrl_domain, const hwirq_num_t hwirqnum,
											 interrupt_t *const INOUT interrupt)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p,hwirqnum=%u,interrupt=%p", intrctrl_domain, hwirqnum, interrupt);

	function_precondition ( __object_is_interrupt_controllers_domain(intrctrl_domain) );
	function_precondition ( __object_is_interrupt(interrupt) );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The hardware interrupt line is not managed by this domain");
	define_function_error(Status_Code_ERROR_Function_Specific_1, "The hardware interrupt line has already been allocated");

#define __print_error_to_console(_status)	\
		debug_printf_trace("ERROR: Failed to allocate an interrupt ‘%s’ (%p) mapped to hwirq %u from the controllers domain ‘%s’ (%p): %s.",		\
								 interrupt_name(interrupt), interrupt, hwirqnum, interrupt_controllers_domain_name(intrctrl_domain), intrctrl_domain,	\
								 _error_description(_status))

	if ( ! bitmap_test_bit_set(&intrctrl_domain->icdom_member_interrupts, hwirqnum) ) {
		__print_error_to_console(function_error_reference(Status_Code_ERROR_Function_Specific_0));
		return function_error_reference(Status_Code_ERROR_Function_Specific_0);
	}

	if ( ! bitmap_atomic_test_and_clear_bit(&intrctrl_domain->icdom_interrupts_freestore, hwirqnum) ) {
		__print_error_to_console(function_error_reference(Status_Code_ERROR_Function_Specific_1));
		return function_error_reference(Status_Code_ERROR_Function_Specific_1);
	}

#undef __print_error_to_console

	interrupt_controller_t *const intr_ctrl =
		dynamic_table_get_element_at(&intrctrl_domain->icdom_interrupt_controllers, hwirqnum);

	assert ( intr_ctrl != NULL );
	assert ( __object_is_interrupt_controller(intr_ctrl) );
	assert ( intr_ctrl->irqctrl_allocate_vector != NULL );

	/* Allocate the hardware IRQ vector at the associated interrupt controller. */
	status_t status = intr_ctrl->irqctrl_allocate_vector(intr_ctrl, hwirqnum, interrupt);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not allocate an interrupt ‘%s’ (%p) in the controllers domain ‘%s’ mapped to hwirqs %u: %s.",
								 interrupt_name(interrupt), interrupt, interrupt_controllers_domain_name(intrctrl_domain), hwirqnum, _error_description(status));
		bitmap_atomic_set_bit(&intrctrl_domain->icdom_interrupts_freestore, hwirqnum);
		return status;
	}

	interrupt->irq_interrupt_controller = intr_ctrl;
	interrupt->irq_hwirq = hwirqnum;

	if ( unlikely ( dynamic_table_insert_element_at(&intr_ctrl->irqctrl_interrupt_descriptors, hwirqnum, interrupt) == NULL ) ) {
		/* Free the hardware IRQ vector at the associated interrupt controller. */
		intr_ctrl->irqctrl_free_vector(intr_ctrl, interrupt);
		bitmap_atomic_set_bit(&intrctrl_domain->icdom_interrupts_freestore, hwirqnum);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	function_postcondition ( interrupt->irq_hwirq >= intr_ctrl->irqctrl_base_hwirq );
	function_postcondition ( dynamic_table_get_element_at(&intr_ctrl->irqctrl_interrupt_descriptors, hwirqnum) == interrupt );

	debug_printf_trace("Allocated the interrupt ‘%s’ (%p) in the controllers domain ‘%s’ mapped to hwirqs %u.",
							 interrupt_name(interrupt), interrupt, interrupt_controllers_domain_name(intrctrl_domain), hwirqnum);

	return SUCCESS;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __intrctrldom_free_interrupt
 * Description   : Free a hardware interrupt (hwirq) from the given domain @intrctrl_domain.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @interrupt       - The interrupt descriptor to be removed and updated according to the
 *                                    workings of the associated interrupt controller of hw IRQ @hwirqnum.
 **********************************************************************************************************/

extern status_t
__intrctrldom_free_interrupt (interrupt_controllers_domain_t* intrctrl_domain, interrupt_t *const INOUT interrupt)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p,interrupt=%p", intrctrl_domain, interrupt);

	function_precondition ( __object_is_interrupt_controllers_domain(intrctrl_domain) );
	function_precondition ( __object_is_interrupt(interrupt) );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The hardware interrupt line is not managed by this domain");
	define_function_error(Status_Code_ERROR_Function_Specific_1, "The hardware interrupt line is already free");

	const hwirq_num_t hwirqnum = interrupt->irq_hwirq;

#define __print_error_to_console(_status)	\
		debug_printf_trace("ERROR: Failed to free the interrupt ‘%s’ (%p) mapped to hwirq %u in the controllers domain ‘%s’ (%p): %s.",				\
								 interrupt_name(interrupt), interrupt, hwirqnum, interrupt_controllers_domain_name(intrctrl_domain), intrctrl_domain,	\
								 _error_description(_status))

	if ( ! bitmap_test_bit_set(&intrctrl_domain->icdom_member_interrupts, hwirqnum) ) {
		__print_error_to_console(function_error_reference(Status_Code_ERROR_Function_Specific_0));
		return function_error_reference(Status_Code_ERROR_Function_Specific_0);
	}

	if ( ! bitmap_atomic_test_and_set_bit(&intrctrl_domain->icdom_interrupts_freestore, hwirqnum) ) {
		__print_error_to_console(function_error_reference(Status_Code_ERROR_Function_Specific_1));
		return function_error_reference(Status_Code_ERROR_Function_Specific_1);
	}

#undef __print_error_to_console

	interrupt_controller_t *const intr_ctrl =
		dynamic_table_get_element_at(&intrctrl_domain->icdom_interrupt_controllers, hwirqnum);

	assert ( intr_ctrl != NULL );
	assert ( __object_is_interrupt_controller(intr_ctrl) );
	assert ( intr_ctrl->irqctrl_free_vector != NULL );

	/* Free the hardware IRQ vector at the associated interrupt controller.
	 */

	status_t status = intr_ctrl->irqctrl_free_vector(intr_ctrl, interrupt);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not remove the interrupt ‘%s’ (%p) mapped to hwirq %u from the controllers domain ‘%s’: %s",
								 interrupt_name(interrupt), interrupt, hwirqnum, interrupt_controllers_domain_name(intrctrl_domain), _error_description(status));
		bitmap_atomic_clear_bit(&intrctrl_domain->icdom_interrupts_freestore, hwirqnum);
		return status;
	}

	debug_printf_trace("Removed the interrupt ‘%s’ (%p) mapped to hwirq %u from the controllers domain ‘%s’.",
							 interrupt_name(interrupt), interrupt, hwirqnum, interrupt_controllers_domain_name(intrctrl_domain));

	return SUCCESS;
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
 * Function Name : interrupt_controllers_domain_init
 * Description   : Initialize a newly allocated interrupt and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new interrupt.
 ******************************************************************************************/

static interrupt_controllers_domain_t*
interrupt_controllers_domain_init (interrupt_controllers_domain_t *const intrctrl_domain,
											  const __oca_interrupt_controller_domain_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("intrctrl_domain=%p,creation_arguments=%p", intrctrl_domain, creation_arguments);

	function_precondition ( intrctrl_domain != NULL );
	function_precondition ( creation_arguments != NULL );

	unsigned int nr_hwirqs = creation_arguments->nr_hwirqs;
	const size_t parent_namelen = strnlen(object_name(intrctrl_domain), 64);
	size_t namelen = parent_namelen + 100;

	char* table_name = kmemallocate(namelen + sizeof("/interrupts-table"));

	if ( likely ( table_name == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	strncpy(table_name, object_name(intrctrl_domain), parent_namelen + 1);
	strncat(table_name, "/interrupt-controllers-domain-table", namelen - parent_namelen);

	const memory_allocator_t *const allocator =
		( memory_allocator_of(intrctrl_domain) != NULL ) ? memory_allocator_of(intrctrl_domain) : __sys_kmem;

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		/* Allocate the interrupt descriptors table:
		 */

		_fnerr_QUIT_ON_ERROR ( dynamic_table_initialize(&intrctrl_domain->icdom_interrupt_controllers, table_name, allocator, nr_hwirqs),
									  break, status, error_stage );

		/* Allocate the bitmap of available interrupt controllers:
		 */
		_fnerr_QUIT_ON_ERROR ( dynamic_bitmap_init(&intrctrl_domain->icdom_member_interrupts, nr_hwirqs, allocator),
									  break, status, error_stage );
		_fnerr_QUIT_ON_ERROR ( dynamic_bitmap_init(&intrctrl_domain->icdom_interrupts_freestore, nr_hwirqs, allocator),
									  break, status, error_stage );

		status = SUCCESS;

	} while ( 0 );

	/* Rollback in case of an error.
	 */
	if ( unlikely ( status != SUCCESS ) ) {

		_fnerr_ROLLBACK_ON_ERROR_3 (error_stage,
			dynamic_bitmap_deinit(&intrctrl_domain->icdom_interrupts_freestore),
			dynamic_bitmap_deinit(&intrctrl_domain->icdom_member_interrupts),
			dynamic_table_deinitialize(&intrctrl_domain->icdom_interrupt_controllers)
		)

		kmemfree(table_name);

		return _MkError(status);
	}

	/* mark all slots as unavailable until at least one controller is added. */
	bitmap_clear_all_bits(&intrctrl_domain->icdom_member_interrupts);
	bitmap_clear_all_bits(&intrctrl_domain->icdom_interrupts_freestore);

	return intrctrl_domain;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : interrupt_controllers_domain_deinit
 * Description   : Release all the resources acquried by a interrupt back to the system.
 ******************************************************************************************/

static inline void
interrupt_controllers_domain_deinit (interrupt_controllers_domain_t *const intrctrl_domain)
{
	debug_printf_function_trace("intrctrl_domain=%p", intrctrl_domain);

	function_precondition ( intrctrl_domain != NULL );

	dynamic_table_deinitialize(&intrctrl_domain->icdom_interrupt_controllers);
	dynamic_bitmap_deinit(&intrctrl_domain->icdom_member_interrupts);
	dynamic_bitmap_deinit(&intrctrl_domain->icdom_interrupts_freestore);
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
 * Function Name : interrupt_controllers_domain_constructor (interrupt::constructor)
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
interrupt_controllers_domain_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	interrupt_controllers_domain_t *const self_interrupt = self;

	const __oca_interrupt_controller_domain_construction_arguments_t *const creation_arguments =
		(__oca_interrupt_controller_domain_construction_arguments_t *) vargs;

	/* construction of the interrupt domain's part of the object */
	return interrupt_controllers_domain_init (self_interrupt, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_controllers_domain_destructor (interrupt::destructor)
 * Description   : This is the destructor function for the class interrupt.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the interrupt class to be destroyed.
 * Return        : A pointer to a constructed interrupt (interrupt whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
interrupt_controllers_domain_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	interrupt_controllers_domain_t *const self_interrupt_controllers_domain = self;

	/* interrupt domain destruction */
	interrupt_controllers_domain_deinit (self_interrupt_controllers_domain);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
