
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt-mapping.c                                                             **
 **  Description: Mapping between hierarchical hardware IRQ (hwirq) and flatten logical IRQ.      **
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

#include <interrupt/interrupt-mapping.h>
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

static void*	interrupt_mapping_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		interrupt_mapping_destructor	(void *const self);

static interrupt_mapping_t* interrupt_mapping_init
	(interrupt_mapping_t *const intr_mapping, status_t* status, const __oca_interrupt_mapping_construction_arguments_t* creation_arguments);

static void interrupt_mapping_deinit (interrupt_mapping_t *const intr_mapping);

static int logical_irq_number_comparator_fn (const void* lintr1, const void* lintr2);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const interrupt_mapping_t _InterruptMappingClass_ = {
	._baseclass_ = {
		.name				= "interrupt-mapping",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= interrupt_mapping_constructor,
			.destruct	= interrupt_mapping_destructor,
			.size			= sizeof(interrupt_mapping_t),
			.alignment	= alignof(interrupt_mapping_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_InterruptMappingClass_,
		},
	},
};

const interrupt_mapping_t *const __class_InterruptMapping = &_InterruptMappingClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_mapping_create_mapping
 * Description   : Create a map tuple <hwirq, swirq> in the given interrupt map @intrmap.
 *******************************************************************************************************/

extern status_t
interrupt_mapping_create_mapping (interrupt_mapping_t* intr_mapping, const hwirq_num_t hwirq, irqnum_t *OUT out_irq)
{
	debug_printf_function_trace("intr_mapping=%p,hwirq=%lu,out_irq=%p", intr_mapping, hwirq, out_irq);

	function_precondition ( intr_mapping != NULL );

	const memory_allocator_t *const A = memory_allocator_or_default_of(intr_mapping);

	assert ( A != NULL );
	assert ( A->allocate != NULL );
	assert ( A->free != NULL );

	interrupt_mapping_entry_t* ime = A->allocate(A, sizeof(*ime));

	if ( unlikely ( ime == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	define_function_error(Status_Code_ERROR_Function_Specific_0, "No available slot in the logical interrupt freestore of the interrupt map");

	irqnum_t irq_bit;

	do {

		irq_bit = bitmap_ffs(&intr_mapping->irqmap_irqs_freestore);

		if ( unlikely ( bitmap_test_bit_end(&intr_mapping->irqmap_irqs_freestore, irq_bit) ) )
			return function_error_reference(Status_Code_ERROR_Function_Specific_0);

	} while ( unlikely ( ! bitmap_atomic_test_and_clear_bit(&intr_mapping->irqmap_irqs_freestore, irq_bit ) ) );

	ime->ime_hwirq_num = hwirq;
	ime->ime_irq_num = intr_mapping->irqmap_irq_base + irq_bit;

	if ( unlikely ( map_insert(&intr_mapping->irqmap_map, ime->ime_irq_num, ime) == NULL ) ) {
		debug_printf_trace("FAILURE: Could not add the interrupt mapping of <hwirq:%lu-irq:%lu> in the interrupt mapping base ‘%s’ at %p: %s.",
								 hwirq, ime->ime_irq_num, object_name(intr_mapping), intr_mapping, _error_description(__sys_Status_ERROR_Out_Of_Memory));
		bitmap_atomic_set_bit(&intr_mapping->irqmap_irqs_freestore, irq_bit);
		A->free(A, ime);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	*out_irq = ime->ime_irq_num;

	debug_printf_trace("Created the interrupt mapping of <hwirq:%lu,irq:%lu> in the interrupt mapping base ‘%s’ at %p.",
							 hwirq, *out_irq, object_name(intr_mapping), intr_mapping);

	debug_printf_function_output_trace("intr_mapping=%p,hwirq=%lu", "out_irq=%lu",
												  intr_mapping, hwirq, *out_irq);

	return SUCCESS;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : interrupt_mapping_delete_mapping
 * Description   : Remove a map tuple from the given interrupt map @intrmap that has @irq as its logical interrupt number.
 **************************************************************************************************************************/

extern status_t
interrupt_mapping_delete_mapping (interrupt_mapping_t* intr_mapping, irqnum_t irq)
{
	debug_printf_function_trace("intr_mapping=%p,irq=%lu", intr_mapping, irq);

	function_precondition ( intr_mapping != NULL );

	const memory_allocator_t *const A = memory_allocator_or_default_of(intr_mapping);

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "The logical interrupt is not allocated in the interrupt map");

	if ( unlikely ( ! bitmap_atomic_test_and_set_bit(&intr_mapping->irqmap_irqs_freestore, irq) ) )
		return function_error_reference(Status_Code_ERROR_Function_Specific_0);

	interrupt_mapping_entry_t *const ime = map_remove(&intr_mapping->irqmap_map, (void*) (long) irq);

	if ( unlikely ( ime == NULL ) ) {
		debug_printf_trace("FAILURE: Could not delete the interrupt mapping %lu from the interrupt mapping base ‘%s’ at %p: %s.",
								 irq, object_name(intr_mapping), intr_mapping, _error_description(__sys_Status_ERROR_Entry_Not_Found));
		return __sys_Status_ERROR_Entry_Not_Found;
	}

	debug_printf_trace("Deleted the interrupt mapping <hwirq:%lu-irq:%lu> from the interrupt mapping ‘%s’ at %p.",
							 ime->ime_hwirq_num, ime->ime_irq_num, object_name(intr_mapping), intr_mapping);

	A->free(A, ime);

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
 * Function Name : interrupt_mapping_init
 * Description   : Initialize a newly allocated interrupt and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new interrupt.
 ******************************************************************************************/

static interrupt_mapping_t*
interrupt_mapping_init (interrupt_mapping_t *const intr_mapping, status_t *const status,
								const __oca_interrupt_mapping_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("intr_mapping=%p,status=%p,creation_arguments=%p", intr_mapping, status, creation_arguments);

	function_precondition ( intr_mapping != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( creation_arguments->nr_irqs > 0 );

	const unsigned long irq_base	= creation_arguments->irq_base;
	const unsigned int nr_irqs		= creation_arguments->nr_irqs;

	dynamic_bitmap_t *const freelist = dynamic_bitmap_init(&intr_mapping->irqmap_irqs_freestore, nr_irqs,
																			 memory_allocator_or_default_of(intr_mapping));

	if ( unlikely ( freelist == NULL ) ) {
		if ( status ) *status = __sys_Status_ERROR_Out_Of_Memory;
		return NULL;
	}

	map_t* map = map_initialize(&intr_mapping->irqmap_map, "interrupt-mapping", memory_allocator_or_default_of(intr_mapping),
										 logical_irq_number_comparator_fn, /*parent*/ intr_mapping, /*cookie*/ NULL);

	if ( unlikely ( map == NULL || _isError(map) ) ) {
		dynamic_bitmap_deinit(&intr_mapping->irqmap_irqs_freestore);
		if ( status ) *status = _status_of_Error(status);
		return NULL;
	}

	intr_mapping->irqmap_irq_base = irq_base;
	bitmap_set_all_bits(&intr_mapping->irqmap_irqs_freestore);

	function_postcondition ( bitmap_test_bit_range_set(&intr_mapping->irqmap_irqs_freestore, 0, nr_irqs - 1) );

	return intr_mapping;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : interrupt_mapping_deinit
 * Description   : Release all the resources acquried by a interrupt back to the system.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static void
interrupt_mapping_deinit (interrupt_mapping_t *const intr_mapping)
{
	debug_printf_function_trace("intr_mapping=%p", intr_mapping);

	function_precondition ( intr_mapping != NULL );

	const memory_allocator_t *const A = memory_allocator_or_default_of(intr_mapping);

	assert ( A != NULL );
	assert ( A->free != NULL );

	unsigned long index;
	map_leaf_t* map_iter;
	void** ppime;

	for_each_map_element_reference_inorder (&intr_mapping->irqmap_map, map_iter, index, ppime) {
		interrupt_mapping_entry_t *const ime = *ppime;
		assert ( ime == map_iter->node.elements[index] );
		*ppime = NULL;
		A->free(A, ime);
	}
}

static int logical_irq_number_comparator_fn (const void* _lintr1, const void* _lintr2)
{
	const irqnum_t lintr1 = (irqnum_t) (long) _lintr1;
	const irqnum_t lintr2 = (irqnum_t) (long) _lintr2;
	return (int) (lintr1 - lintr2);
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
 * Function Name : interrupt_mapping_constructor (interrupt::constructor)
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
interrupt_mapping_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	interrupt_mapping_t *const self_interrupt = self;

	const __oca_interrupt_mapping_construction_arguments_t *const creation_arguments =
		(__oca_interrupt_mapping_construction_arguments_t *) vargs;

	/* construction of the interrupt's part of the object */
	return interrupt_mapping_init (self_interrupt, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_mapping_destructor (interrupt::destructor)
 * Description   : This is the destructor function for the class interrupt.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the interrupt class to be destroyed.
 * Return        : A pointer to a constructed interrupt (interrupt whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
interrupt_mapping_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	interrupt_mapping_t *const self_interrupt = self;

	/* interrupt destruction */
	interrupt_mapping_deinit (self_interrupt);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
