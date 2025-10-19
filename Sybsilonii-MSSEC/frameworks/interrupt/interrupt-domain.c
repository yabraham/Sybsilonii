
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt-domain.c                                                              **
 **  Description: This is the implementation of the interrupt class's methods (the constructor    **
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

#include <system.h>
#include <classes/interrupt.h>
#include <classes/threads/interrupt_thread_class.h>
#include <interrupt/interrupt-domain.h>
#include <devices/interrupt_controller.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/*
 * ---------------------------------------------------------------------------------------
 * Default interrupt thread stack size
 */
#ifdef CONFIG_INTERRUPT_THREAD_STACK_SIZE_NR_PAGES
#	define STACK_NR_PAGES		CONFIG_INTERRUPT_THREAD_STACK_SIZE_NR_PAGES
#else /* !CONFIG_INTERRUPT_THREAD_STACK_SIZE_NR_PAGES */
#	define STACK_NR_PAGES		1
#endif /* CONFIG_INTERRUPT_THREAD_STACK_SIZE_NR_PAGES */

/*
 * ---------------------------------------------------------------------------------------
 * Default interrupt thread stack alignment
 */
#ifdef CONFIG_INTERRUPT_THREAD_STACK_ALIGNMENT_NR_PAGES
#	define STACK_ALIGNMENT		(PAGE_SIZE * CONFIG_INTERRUPT_THREAD_STACK_ALIGNMENT_NR_PAGES)
#else /* !CONFIG_INTERRUPT_THREAD_STACK_ALIGNMENT_NR_PAGES */
#	define STACK_ALIGNMENT		PAGE_SIZE
#endif /* CONFIG_INTERRUPT_THREAD_STACK_ALIGNMENT_NR_PAGES */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	interrupt_domain_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		interrupt_domain_destructor	(void *const self);

static interrupt_domain_t* interrupt_domain_init
	(interrupt_domain_t *const intr_domain, const __oca_interrupt_domain_construction_arguments_t* creation_arguments);

static void interrupt_domain_deinit	(interrupt_domain_t *const intr_domain);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static interrupt_thread_t * __create_interrupt_thread
	(const char* name, thread_entry_function_t function, void *const context,
	 const memory_allocator_t* memory_allocator, machine_stack_descriptor_t stack_desc, interrupt_priority_t priority);

static interrupt_thread_t * create_interrupt_thread
	(const char* name, thread_entry_function_t function, void *const context, interrupt_priority_t priority);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const interrupt_domain_t _InterruptDomainClass_ = {
	._baseclass_ = {
		.name				= "interrupt-domain",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= interrupt_domain_constructor,
			.destruct	= interrupt_domain_destructor,
			.size			= sizeof(interrupt_domain_t),
			.alignment	= alignof(interrupt_domain_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_InterruptDomainClass_,
		},
	},
};

const interrupt_domain_t *const __class_InterruptDomain = &_InterruptDomainClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrdom_allocate_interrupt
 * Description   : Allocate a logical IRQ in the given interrupt domain and program it and perform
 *                 any necessary set up in the interrupt domain's associated interrupt controller.
 ****************************************************************************************************/

extern interrupt_t*
__intrdom_allocate_interrupt (interrupt_domain_t *const intr_domain, const hwirq_num_t hwirqnum, const irq_type_t type, const interrupt_priority_t priority,
										const cpumask_t *const cpumask, interrupt_handler_t fn_handler, void* fn_argument OPTIONAL,
										interrupt_slowpath_service_t *const slowpath_handler OPTIONAL, const_string name)
{
	debug_printf_function_trace("intr_domain=%p,hwirqnum=%u,type=0x%x,priority=%u,cpumask=%p,fn_handler=%p,fn_argument=%p,slowpath_handler=%p,name=%p",
										 intr_domain, hwirqnum, type, priority, cpumask, fn_handler, fn_argument, slowpath_handler, name);

	function_precondition ( __object_is_interrupt_domain(intr_domain) );
	function_precondition ( __object_is_interrupt_controllers_domain(intr_domain->irqdom_interrupt_controllers) );

	if ( ! (type >= IRQ_Type_first_valid && type <= IRQ_Type_last_valid) )
		return _MkError(__sys_Status_ERROR_Invalid_Argument);

#define _INTR_THREAD_NAME "interrupt_thread_handler"

	const unsigned int maxlen = strnlen(name, 64) + sizeof(_INTR_THREAD_NAME);
	char* thread_name = kmemallocate(maxlen);

	if ( thread_name != NULL )
		snprintf(thread_name, maxlen, "%s/%s", name, _INTR_THREAD_NAME);
	else
		thread_name = _INTR_THREAD_NAME;

	const memory_allocator_t *const allocator =
		( memory_allocator_of(intr_domain) != NULL ) ? memory_allocator_of(intr_domain) : __sys_kmem;

	interrupt_controllers_domain_t *const intr_ctrlsdom = intr_domain->irqdom_interrupt_controllers;
	interrupt_mapping_t *const				  intr_mapping	 = &intr_domain->irqdom_interrupt_mapping;
	dynamic_table_t *const					  intr_table	 = &intr_domain->irqdom_interrupts_table;

	interrupt_t* interrupt = NULL;
	interrupt_thread_t* intr_thread = NULL;
	irqnum_t irqnum;

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		/* Create a mapping between the hardware IRQ and a logical IRQ. */
		_fnerr_QUIT_ON_ERROR ( interrupt_mapping_create_mapping(intr_mapping, hwirqnum, &irqnum),
									  break, status, error_stage );

		/* (Try to) reserve the logical IRQ number in the interrupts domain space. */
		_fnerr_QUIT_ON_ERROR ( __intrdom_reserve_interrupt(intr_domain, irqnum),
									  break, status, error_stage );

		/* Allocate an interrupt descriptor. */
		_fnerr_QUIT_ON_ERROR ( (interrupt = interrupt_allocate(irqnum, type, cpumask, fn_handler, fn_argument, name,
																				 allocator, slowpath_handler, /*parent*/intr_domain, /*cookie*/(void*)(long)hwirqnum)),
									  break, status, error_stage );

		/* Wire the interrupt at the hardware level (interrupt controllers domain) */
		_fnerr_QUIT_ON_ERROR ( __intrctrldom_allocate_interrupt(intr_ctrlsdom, hwirqnum, interrupt),
									  break, status, error_stage );

		extern status_t __sys_interrupt_handler_thread_entry (void* context);

		/* Create an interrupt thread for its handler. */
		_fnerr_QUIT_ON_ERROR ( (intr_thread = create_interrupt_thread(thread_name, __sys_interrupt_handler_thread_entry, interrupt, priority)),
									  break, status, error_stage );

		/* Add the interrupt to interrupts domain table. */
		_fnerr_QUIT_ON_ERROR ( dynamic_table_insert_element_at(intr_table, irqnum, interrupt),
									  break, status, error_stage );

		status = SUCCESS;

	} while ( 0 );

	/* Rollback in case of an error.
	 */
	if ( unlikely ( status != SUCCESS ) ) {

		debug_printf_trace("ERROR: Could not allocate an interrupt %u (‘%s’) mapped to hwirq %u managed by the controller ‘%s’ in the interrupts domain ‘%s’: %s",
								 irqnum, name, hwirqnum, interrupt_controller_name(intr_ctrlsdom),
								 interrupt_domain_name(intr_domain), _error_description(status));

		_fnerr_ROLLBACK_ON_ERROR_7 (error_stage,
			dynamic_table_remove_element_at(intr_table, irqnum),
			delete(intr_thread),
			__intrctrldom_free_interrupt(intr_ctrlsdom, interrupt),
			delete(interrupt),
			__intrdom_remove_interrupt(intr_domain, irqnum),
			interrupt_mapping_delete_mapping(intr_mapping, irqnum),
			kmemfree(thread_name)
		)

		return _MkError(status);
	}

	interrupt->irq_domain 			= intr_domain;
	interrupt->irq_handler_thread = intr_thread;
	interrupt->irq_hwirq				= hwirqnum;

	function_postcondition ( interrupt_domain_of(interrupt) == intr_domain );
	function_postcondition ( interrupt_number_of(interrupt) == irqnum );
	function_postcondition ( interrupt_hardware_number_of(interrupt) == hwirqnum );

	debug_printf_trace("Allocated an interrupt %u (‘%s’) managed by the controller ‘%s’ in the interrupts domain ‘%s’ mapped to hwirq %u.",
							 irqnum, interrupt_name(interrupt), interrupt_controller_name(intr_ctrlsdom), interrupt_domain_name(intr_domain), hwirqnum);

	return interrupt;
}

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrdom_free_interrupt
 * Description   : Free a logical IRQ in the given interrupt domain and program it and perform
 *                 any necessary set up in the interrupt domain's associated interrupt controller.
 ****************************************************************************************************/

extern status_t
__intrdom_free_interrupt (interrupt_domain_t *const intr_domain, irqnum_t irq)
{
	debug_printf_function_trace("intr_domain=%p,irq=%ld", intr_domain, irq);

	function_precondition ( intr_domain != NULL );
	function_precondition ( intr_domain->irqdom_free != NULL );

	status_t status = __intrdom_remove_interrupt(intr_domain, irq);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not free the interrupt %u from interrupts domain ‘%s’: %s",
								 irq, interrupt_domain_name(intr_domain), _error_description(status));
		return status;
	}

	status = intr_domain->irqdom_free(intr_domain, irq);

	return SUCCESS;
}

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrdom_return_interrupt
 * Description   : Return the interrupt descriptor that is associated with the given logical IRQ in
 *                 the given interrupt domain.
 ****************************************************************************************************/

extern interrupt_t*
__intrdom_return_interrupt (const interrupt_domain_t *const intr_domain, const irqnum_t irqnum)
{
	debug_printf_function_trace("intr_domain=%p,irqnum=%u", intr_domain, irqnum);

	function_precondition ( __object_is_interrupt_domain(intr_domain) );
	function_precondition ( __object_is_dynamic_table(&intr_domain->irqdom_interrupts_table) );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "No such logical interrupt in this interrupt domain");
	define_function_error(Status_Code_ERROR_Function_Specific_1, "There is no interrupt descriptor in this domain that is associated with the logical interrupt");

	if ( irqnum < intr_domain->irqdom_irq_base || irqnum > intr_domain->irqdom_irq_end )
		return _MkError(function_error_reference(Status_Code_ERROR_Function_Specific_0));

	if ( ! bitmap_test_bit_cleared(&intr_domain->irqdom_interrupts_freestore, irqnum) )
		return _MkError (function_error_reference(Status_Code_ERROR_Function_Specific_1));

	return dynamic_table_get_element_at(&intr_domain->irqdom_interrupts_table, irqnum);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __intrdom_reserve_interrupt
 * Description   : Reserve an IRQ or a range of IRQs in the given interrupt domain.
 * Notes         : The difference between ‘__intrdom_reserve_interrupt’ and ‘__intrdom_allocate_interrupt’
 *                 functions is that __intrdom_reserve_interrupt function just set the associated IRQ in
 *                 the IRQs freestore so that future reservations or allocations will fail _without_ allocating
 *                 and setting it up in the associated interrupt controller.
 ***************************************************************************************************************/

extern status_t
__intrdom_reserve_interrupt (interrupt_domain_t *const intr_domain, irqnum_t irq)
{
	debug_printf_function_trace("intr_domain=%p,irq=%ld", intr_domain, irq);

	function_precondition ( intr_domain != NULL );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The interrupt has already been reserved");

	if ( ! (intr_domain->irqdom_irq_base <= irq && irq <= intr_domain->irqdom_irq_end) )	/* not in range? */
		return __sys_Status_ERROR_Out_Of_Range;

	return bitmap_atomic_test_and_clear_bit(&intr_domain->irqdom_interrupts_freestore, irq)
				? SUCCESS : function_error_reference(Status_Code_ERROR_Function_Specific_0);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __intrdom_remove_interrupt
 * Description   : The opposite of what ‘__intrdom_reserve_interrupt’ is doing: Dismiss an interrupt from the domain.
 *********************************************************************************************************************/

extern status_t
__intrdom_remove_interrupt (interrupt_domain_t *const intr_domain, const irqnum_t irq)
{
	debug_printf_function_trace("intr_domain=%p,irq=%ld", intr_domain, irq);

	function_precondition ( intr_domain != NULL );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The interrupt has not been reserved");

	if ( ! (intr_domain->irqdom_irq_base <= irq && irq <= intr_domain->irqdom_irq_end) )	/* not in range? */
		return __sys_Status_ERROR_Out_Of_Range;

	return bitmap_atomic_test_and_set_bit(&intr_domain->irqdom_interrupts_freestore, irq)
				? SUCCESS : function_error_reference(Status_Code_ERROR_Function_Specific_0);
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
 * Function Name : interrupt_domain_init
 * Description   : Initialize a newly allocated interrupt and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new interrupt.
 ******************************************************************************************/

static interrupt_domain_t*
interrupt_domain_init (interrupt_domain_t *const intr_domain, const __oca_interrupt_domain_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("intr_domain=%p,creation_arguments=%p", intr_domain, creation_arguments);

	function_precondition ( intr_domain != NULL );
	function_precondition ( creation_arguments != NULL );

	const irqnum_t			irq_base = creation_arguments->irq_base;
	const unsigned int	nr_irqs  = creation_arguments->nr_irqs;

	const size_t parent_namelen = strnlen(object_name(intr_domain), 64);
	size_t namelen = parent_namelen + 100;

	char* table_name = kmemallocate(namelen + sizeof("/interrupts-table"));
	char* mapping_name = kmemallocate(namelen + sizeof("/interrupts-mapping"));

	if ( likely ( table_name == NULL || mapping_name == NULL ) ) {
		kmemfree(mapping_name);
		kmemfree(table_name);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	strncpy(table_name, object_name(intr_domain), parent_namelen + 1);
	strncat(table_name, "/interrupts-table", namelen - parent_namelen);

	strncpy(mapping_name, object_name(intr_domain), parent_namelen + 1);
	strncat(mapping_name, "/interrupts-mapping", namelen - parent_namelen);

	const memory_allocator_t *const allocator =
		( memory_allocator_of(intr_domain) != NULL ) ? memory_allocator_of(intr_domain) : __sys_kmem;

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		/* Allocate the interrupt descriptors table.
		 */
		_fnerr_QUIT_ON_ERROR ( dynamic_table_initialize(&intr_domain->irqdom_interrupts_table, table_name, allocator, nr_irqs),
									  break, status, error_stage );

		/* Allocate the interrupt freestore bitmap.
		 */
		_fnerr_QUIT_ON_ERROR ( dynamic_bitmap_init(&intr_domain->irqdom_interrupts_freestore, nr_irqs, allocator),
									  break, status, error_stage );

		/* Allocate the interrupt map.
		 */
		_fnerr_QUIT_ON_ERROR ( interrupt_mapping_initialize(&intr_domain->irqdom_interrupt_mapping, mapping_name, irq_base, nr_irqs,
																			 /*parent*/ intr_domain, /*cookie*/ NULL),
									  break, status, error_stage );

		status = SUCCESS;

	} while ( 0 );

	/* Rollback in case of an error.
	 */
	if ( unlikely ( status != SUCCESS ) ) {

		_fnerr_ROLLBACK_ON_ERROR_3 (error_stage,
			interrupt_mapping_deinitialize(&intr_domain->irqdom_interrupt_mapping),
			dynamic_bitmap_deinit(&intr_domain->irqdom_interrupts_freestore),
			dynamic_table_deinitialize(&intr_domain->irqdom_interrupts_table)
		)

		kmemfree(mapping_name);
		kmemfree(table_name);

		return _MkError(status);
	}

	intr_domain->irqdom_irq_base = irq_base;
	intr_domain->irqdom_irq_end  = irq_base + nr_irqs - 1;

	bitmap_set_all_bits(&intr_domain->irqdom_interrupts_freestore);	/* mark all irqs as free */

	function_postcondition ( bitmap_test_bit_range_set(&intr_domain->irqdom_interrupts_freestore, 0, nr_irqs - 1) );

	return intr_domain;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : interrupt_domain_deinit
 * Description   : Release all the resources acquried by a interrupt back to the system.
 ******************************************************************************************/

static inline void
interrupt_domain_deinit (interrupt_domain_t *const intr_domain)
{
	debug_printf_function_trace("intr_domain=%p", intr_domain);
	function_precondition ( intr_domain != NULL );
	deinit(&intr_domain->irqdom_interrupt_mapping);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __create_interrupt_thread
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create an interrupt thread and add it to the CPU runqueue. The caller or the CPU thread
 *                 scheduler are responsible for actually executing it. However, it is discourage for
 *                 the caller to directly execute the thread. This is best left to the CPU scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new thread. If NULL a default name will be given.
 *                 @function   - The thread entry function that will be called on thread execution.
 *                 @context    - The argument that will be passed as parameter to @function as if called
 *                               directly as @function(@context).
 *                 @stack      - The stack descriptor that describe the runtime stack to be assigned to
 *                               the new thread. If NULL a stack will be created for it.
 *                 @priority   - The priority of the new thread.
 *                 @parent_obj - The parent object of the new thread (can be NULL).
 * Return        : An interrupt thread object is successfull, otherwise NULL.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Refrain from directly execute the new thread. The thread will be executed by the
 *                 CPU thread scheduler whenever it decides (considering its priority.) according to
 *                 the scheduler's policy.
 *******************************************************************************************************/

static interrupt_thread_t *
__create_interrupt_thread (const char* name, thread_entry_function_t function, void *const context,
									const memory_allocator_t* memory_allocator, machine_stack_descriptor_t stack_desc, interrupt_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,context=%p,memory_allocator=%p,stack_desc=%p,priority=%d",
										 name, function, context, memory_allocator, &stack_desc, priority);

	function_precondition ( function != NULL );
	function_precondition ( stack_desc.stack_pointer != NULL );
	function_precondition ( stack_desc.stack_size > 0 );

	if ( name == NULL || name[0] == '\0' ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (the interrupt thread's name must be valid)");
		return _MkError(function_error_reference(Status_Code_ERROR_Invalid_Argument));
	}

	/* Create a new interrupt thread from the threads pool cache. */
	interrupt_thread_t *const intr_thread =
		interrupt_thread_allocate (name, memory_allocator, downcast(kernel_address_space_t,__class_KernelAddressSpace,__sys_kernel_addrspace),
											/*parent object*/ __sys_current_cpu, /*cookie*/ NULL, /*entry point*/ function, /*context*/ context,
											/*stack desc*/ stack_desc, /*priority*/ priority);

	if ( unlikely ( intr_thread == NULL || _isError(intr_thread) ) ) {
		delete(intr_thread);
		return (intr_thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : _MkError(intr_thread);
	}

	assert ( upcast(thread_t,__class_Thread,intr_thread)->address_space == (program_address_space_t *) __sys_kernel_addrspace );

	function_postcondition ( typeid(intr_thread) == __class_InterruptThread );

	return intr_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : create_interrupt_thread
 * Description   : A shorter version of the `__create_interrupt_thread' with some defaults parameters.
 * Return        : A kernel thread object is successfull, otherwise NULL.
 *******************************************************************************************************/

static interrupt_thread_t *
create_interrupt_thread (const char* name, thread_entry_function_t function, void *const context, interrupt_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,context=%p,priority=%d", name, function, context, priority);

	mm_page_t *const stack = __mm_page_zallocate_pageblk(__sys_mm_physmemzone_normal, STACK_NR_PAGES);

	if ( unlikely ( stack == NULL || _isError(stack) ) )
		return (stack == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : stack;

	const machine_stack_descriptor_t stack_desc = {
		.stack_pointer				= mm_page_virtual_address(stack),
		.stack_physical_address	= mm_page_physical_address(stack),
		.stack_size					= STACK_NR_PAGES * PAGE_SIZE,
		.stack_page_descriptor	= stack,
	};

	return __create_interrupt_thread(name, function, context, __sys_kmem, stack_desc, priority);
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
 * Function Name : interrupt_domain_constructor (interrupt::constructor)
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
interrupt_domain_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	interrupt_domain_t *const self_interrupt = self;

	const __oca_interrupt_domain_construction_arguments_t *const creation_arguments =
		(__oca_interrupt_domain_construction_arguments_t *) vargs;

	/* construction of the interrupt domain's part of the object */
	return interrupt_domain_init (self_interrupt, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_domain_destructor (interrupt::destructor)
 * Description   : This is the destructor function for the class interrupt.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the interrupt class to be destroyed.
 * Return        : A pointer to a constructed interrupt (interrupt whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
interrupt_domain_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	interrupt_domain_t *const self_interrupt_domain = self;

	/* interrupt domain destruction */
	interrupt_domain_deinit (self_interrupt_domain);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
