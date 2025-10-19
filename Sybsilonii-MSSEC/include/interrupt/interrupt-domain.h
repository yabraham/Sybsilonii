
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt-domain.h                                                              **
 **  Description: This is the definition of interrupt domain which aggregates multiple interrupt  **
 **               sources for uniform and coherent interrupt management.                          **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  An interrupt domain is a logical grouping of interrupt sources that is usually managed by    **
 **  an interrupt controller. It basically organizes the interrupts from different peripheral     **
 **  hardware components in how the are specifically handled, routed and mapped, prioritized and  **
 **  masked and unmasked.                                                                         **
 **  The interrupt domain ensures that the system can manage interrupts efficiently and, in case  **
 **  of multiprocessors, that they are also well balanced among the multiple processors.          **
 **                                                                                               **
 **  Interrupt domain has the following abstractions and tasks:                                   **
 **                                                                                               **
 **   ○ Interrupt Controller: Each interrupt domain is associated and managed by an interrupt     **
 **     controller represented by the interrupt_controller_t class.                               **
 **   ○ Interrupt Mapping and Routing: Each interrupt source (or interrupt line) is assigned a    **
 **     logical interrupt number (irqnum_t) and is associated with a specific hardware            **
 **     device (a physical interrupt source in the interrupt controller).                         **
 **   ○ Interrupt Prioritization: Each interrupt source (or interrupt line) is given a priority   **
 **     which affects the order in which concurrent interrupts are handled (which interrupt is    **
 **     services first) and their nesting (preemption of higher interrupts over lower ones while  **
 **     the latter one is still executing).                                                       **
 **   ○ Interrupt Masking: Within the interrupt domain some interrupts can be ignored temporarily **
 **     or permanently.                                                                           **
 ** _____________________________________________________________________________________________ **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_INTERRUPT_DOMAIN_H__ )
#define __SYBSILONII_HAL_CLASSES_INTERRUPT_DOMAIN_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/interrupt.h>
#include <interrupt/interrupt-mapping.h>
#include <interrupt/interrupt-controllers-domain.h>
#include <interrupt/interrupt_slowpath_service.h>
#include <library/containers/map.h>
#include <library/containers/dynamic_table.h>
#include <memory-management/mm_percpu_memory.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct interrupt interrupt_t;
typedef struct interrupt_domain interrupt_domain_t;
typedef struct interrupt_controller interrupt_controller_t;
typedef struct interrupt_controllers_domain interrupt_controllers_domain_t;
typedef struct device_driver device_driver_t;

/*
 * struct interrupt_domain - the fundamental interrupt_domain type structure
 * -------------------------------------------------------------------------------------------------
 *
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the interrupt_domain.
 * @lock: A lock to ensure exclusive access to the device.
 * @driver: The (interrupt_domain controller) driver that controls this interrupt_domain.
 * @device: The device this interrupt_domain is attached to (i.e. the device triggering the interrupt_domain).
 */

typedef struct interrupt_domain {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* interrupt_domain : resource (interrupt_domain is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	interrupt_mapping_t						irqdom_interrupt_mapping;		/* mapping between hardware IRQs and logical IRQs */
	interrupt_controllers_domain_t	*	irqdom_interrupt_controllers;	/* the interrupt controllers of the domain */

	irqnum_t	irqdom_irq_base;		/* the logical interrupt vector number base */
	irqnum_t	irqdom_irq_end;		/* the logical interrupt vector number end */

	dynamic_table_t	irqdom_interrupts_table;		/* table holding descriptor references to all member interrupts */
	dynamic_bitmap_t	irqdom_interrupts_freestore;	/* bitmap of all free and allocated interrupts */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	interrupt_t	*	(* irqdom_allocate)	(interrupt_domain_t* interrupt_domain, irqnum_t irq);
	status_t			(* irqdom_free)		(interrupt_domain_t* interrupt_domain, irqnum_t irq);

	/* Masking (disable) and unmasking (enable) of the interrupt_domain */
	status_t		(* irqdom_mask)	(interrupt_domain_t* interrupt_domain);
	status_t		(* irqdom_unmask)	(interrupt_domain_t* interrupt_domain);

} interrupt_domain_t;

#define __hal_to_interrupt_domain(_obj)		(upcast(interrupt_domain_t,__class_InterruptDomain,(_obj)))
#define __object_is_interrupt_domain(_obj)	(dynamic_cast(interrupt_domain_t,__class_InterruptDomain,(_obj)) != NULL)

typedef struct __oca_interrupt_domain_construction_arguments {
	__oca_object_construction_arguments_t	oca;
	irqnum_t											irq_base;
	unsigned int									nr_irqs;
} __oca_interrupt_domain_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_domain_t *const __class_InterruptDomain;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_domain_t* interrupt_domain_allocate
	(const_string name, const memory_allocator_t *const A, irqnum_t irq_base, unsigned int nr_irqs,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline interrupt_domain_t* interrupt_domain_initialize
	(interrupt_domain_t* interrupt_domain, const_string name, irqnum_t irq_base, unsigned int nr_irqs,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void interrupt_domain_deinitialize (interrupt_domain_t* interrupt_domain);

static inline const_string interrupt_domain_name (const void* interrupt_domain);

static inline interrupt_controllers_domain_t* __intrdom_get_controller_domain (const interrupt_domain_t* interrupt_domain);
static inline void __intrdom_set_controller_domain (interrupt_domain_t* interrupt_domain, interrupt_controllers_domain_t* intr_ctls_domain);

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrdom_allocate_interrupt
 * Description   : Allocate a logical IRQ in the given interrupt domain and program it and perform
 *                 any necessary set up in the interrupt domain's associated interrupt controller.
 ****************************************************************************************************/

extern interrupt_t* __intrdom_allocate_interrupt (interrupt_domain_t* intr_domain, irqnum_t irq, irq_type_t type, interrupt_priority_t priority,
																  const cpumask_t* cpu_mask, interrupt_handler_t fn_handler, void* fn_argument OPTIONAL,
																  interrupt_slowpath_service_t* slowpath_handler OPTIONAL,  const_string name);

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrdom_free_interrupt
 * Description   : Free a logical IRQ in the given interrupt domain and program it and perform
 *                 any necessary set up in the interrupt domain's associated interrupt controller.
 ****************************************************************************************************/

extern status_t __intrdom_free_interrupt (interrupt_domain_t* intr_domain, irqnum_t irq);

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrdom_return_interrupt
 * Description   : Return the interrupt descriptor that is associated with the given logical IRQ in
 *                 the given interrupt domain.
 ****************************************************************************************************/

extern interrupt_t* __intrdom_return_interrupt (const interrupt_domain_t* intr_domain, irqnum_t irqname);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __intrdom_reserve_interrupt
 * Description   : Reserve an IRQ or a range of IRQs in the given interrupt domain.
 * Notes         : The difference between ‘__intrdom_reserve_interrupt’ and ‘__intrdom_allocate_interrupt’
 *                 functions is that __intrdom_reserve_interrupt function just set the associated IRQ in
 *                 the IRQs freestore so that future reservations or allocations will fail _without_ allocating
 *                 and setting it up in the associated interrupt controller.
 ***************************************************************************************************************/

extern status_t __intrdom_reserve_interrupt (interrupt_domain_t* intr_domain, irqnum_t irq);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __intrdom_remove_interrupt
 * Description   : The opposite of what ‘__intrdom_reserve_interrupt’ is doing: Dismiss an interrupt from the domain.
 *********************************************************************************************************************/

extern status_t __intrdom_remove_interrupt (interrupt_domain_t* intr_domain, irqnum_t irq);

static inline status_t __intrdom_reserve_interrupts_range (interrupt_domain_t* intr_domain, irqnum_t irq_base, unsigned long nr_irqs);
static inline status_t __intrdom_remove_interrupts_range (interrupt_domain_t* intr_domain, irqnum_t irq_base, unsigned long nr_irqs);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_domain_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new interrupt_domain object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_domain object.
 * Return        : The newly created interrupt_domain object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline interrupt_domain_t *
interrupt_domain_allocate (const_string name, const memory_allocator_t *const A, irqnum_t irq_base, unsigned int nr_irqs,
									void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,irq_base=%u,nr_irqs=%u,parent=%p,cookie=%p",
										 name, A, irq_base, nr_irqs, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_domain_construction_arguments_t idca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.irq_base = irq_base,
		.nr_irqs = nr_irqs,
	};

	interrupt_domain_t *const interrupt_domain = new (__class_InterruptDomain, A, &status, &idca);

	return likely ( interrupt_domain != NULL ) ? interrupt_domain : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_domain_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a interrupt_domain object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_domain object.
 * Return        : The newly created interrupt_domain object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline interrupt_domain_t *
interrupt_domain_initialize (interrupt_domain_t* interrupt_domain, const_string name, irqnum_t irq_base, unsigned int nr_irqs,
									  void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("interrupt_domain=%p,name=%p,irq_base=%u,nr_irqs=%u,parent=%p,cookie=%p",
										 interrupt_domain, name, irq_base, nr_irqs, parent, cookie);

	function_precondition ( interrupt_domain != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_domain_construction_arguments_t idca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.irq_base = irq_base,
		.nr_irqs = nr_irqs,
	};

	interrupt_domain = init (interrupt_domain, __class_InterruptDomain, &status, &idca);

	return likely ( interrupt_domain != NULL ) ? interrupt_domain : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_domain_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a interrupt_domain object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt_domain - The interrupt_domain object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
interrupt_domain_delete (void *const interrupt_domain)
{
	debug_printf_function_trace("interrupt_domain=%p", interrupt_domain);
	delete(interrupt_domain);
}

static inline void
interrupt_domain_deinitialize (interrupt_domain_t* interrupt_domain)
{
	deinit(interrupt_domain);
}

static inline const_string
interrupt_domain_name (const void *const interrupt_domain)
{
	return object_name(interrupt_domain);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __intrdom_reserve_interrupts_range
 * Description   : Same as ‘__intrdom_reserve_interrupt’ but for several interrupts.
 ***************************************************************************************************************/

static inline status_t
__intrdom_reserve_interrupts_range (interrupt_domain_t *const intr_domain, irqnum_t irq_base, unsigned long nr_irqs)
{
	debug_printf_function_trace("intr_domain=%p,irq_base=%ld,nr_irqs=%lu", intr_domain, irq_base, nr_irqs);

	function_precondition ( intr_domain != NULL );
	function_precondition ( nr_irqs > 0 );

	define_function_error(Status_Code_ERROR_Function_Specific_0, "At least one interrupt in the set has already been reserved");

	if ( !(intr_domain->irqdom_irq_base <= irq_base && (irq_base + nr_irqs - 1) <= intr_domain->irqdom_irq_end) )	/* not in range? */
		return __sys_Status_ERROR_Out_Of_Range;

	assert ( irq_base >= intr_domain->irqdom_irq_base );

	const unsigned long bit_base = irq_base - intr_domain->irqdom_irq_base;

	return ( bitmap_atomic_test_and_set_nr_bits(&intr_domain->irqdom_interrupts_freestore, bit_base, nr_irqs) == 0 )
		? SUCCESS : function_error_reference (Status_Code_ERROR_Function_Specific_0);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __intrdom_remove_interrupts_range
 * Description   : Same as ‘__intrdom_remove_interrupt’ but for several interrupts.
 *******************************************************************************************************/

static inline status_t
__intrdom_remove_interrupts_range (interrupt_domain_t *const intr_domain, const irqnum_t irq_base, unsigned long nr_irqs)
{
	debug_printf_function_trace("intr_domain=%p,irq_base=%ld,nr_irqs=%lu", intr_domain, irq_base, nr_irqs);

	function_precondition ( intr_domain != NULL );
	function_precondition ( nr_irqs > 0 );

	if ( !(intr_domain->irqdom_irq_base <= irq_base && (irq_base + nr_irqs - 1) <= intr_domain->irqdom_irq_end) )	/* not in range? */
		return __sys_Status_ERROR_Out_Of_Range;

	assert ( irq_base >= intr_domain->irqdom_irq_base );

	const unsigned long bit_base = irq_base - intr_domain->irqdom_irq_base;

	bitmap_atomic_test_and_clear_nr_bits(&intr_domain->irqdom_interrupts_freestore, bit_base, nr_irqs);

	return SUCCESS;
}

static inline interrupt_controllers_domain_t*
__intrdom_get_controller_domain (const interrupt_domain_t* intr_domain)
{
	debug_printf_function_trace("intr_domain=%p", intr_domain);

	function_precondition ( __object_is_interrupt_domain(intr_domain) );
	function_precondition ( __object_is_interrupt_controllers_domain(intr_domain->irqdom_interrupt_controllers) );

	return intr_domain->irqdom_interrupt_controllers;

}

static inline void
__intrdom_set_controller_domain (interrupt_domain_t* intr_domain, interrupt_controllers_domain_t* intr_ctls_domain)
{
	debug_printf_function_trace("intr_domain=%p,intr_ctls_domain=%p", intr_domain, intr_ctls_domain);

	function_precondition ( __object_is_interrupt_domain(intr_domain) );
	function_precondition ( __object_is_interrupt_controllers_domain(intr_ctls_domain) );

	intr_domain->irqdom_interrupt_controllers = intr_ctls_domain;

	function_postcondition ( __object_is_interrupt_controllers_domain(intr_domain->irqdom_interrupt_controllers) );
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_INTERRUPT_DOMAIN_H__ */
