
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt.h                                                                     **
 **  Description: This is the interrupt abstract data type.                                       **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_INTERRUPT_H__ )
#define __SYBSILONII_HAL_CLASSES_INTERRUPT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_percpu_memory.h>
#include <machine/interrupt_handling.h>
#include <types/cpumask.h>
#include <classes/resource.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct interrupt interrupt_t;
typedef struct interrupt_controller interrupt_controller_t;
typedef struct interrupt_domain interrupt_domain_t;
typedef struct interrupt_thread interrupt_thread_t;
typedef struct interrupt_slowpath_service interrupt_slowpath_service_t;
typedef struct device_driver device_driver_t;
typedef struct device device_t;
typedef struct bus bus_t;

/* Interrupt handler - aka Interrupt Service Routine (ISR)
 */
typedef __interrupt_return_t (* interrupt_handler_fastpath_t) (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);
typedef status_t				  (* interrupt_handler_slowpath_t) (interrupt_t* interrupt, void* argument);

typedef interrupt_handler_fastpath_t interrupt_handler_t;

typedef enum {
	IRQ_Type_Polled					 = 0,				/* not interrupt-driven */
	IRQ_Type_Level_Sensitive		 = (1 << 0),	/* triggered by high level until acknowledged */
	IRQ_Type_LevelHigh_Sensitive	 = (1 << 1),	/* triggered by high level until acknowledged */
	IRQ_Type_LevelLow_Sensitive	 = (1 << 2),	/* triggered by low level until acknowledged */
	IRQ_Type_Edge_Triggered			 = (1 << 3),	/* triggered on the rising edge of the irq */
	IRQ_Type_EdgeRising_Triggered	 = (1 << 4),	/* triggered on the rising edge of the irq */
	IRQ_Type_EdgeFalling_Triggered = (1 << 5),	/* triggered on the falling edge of the irq */
	IRQ_Type_EdgeDual_Triggered	 = (IRQ_Type_EdgeRising_Triggered | IRQ_Type_EdgeFalling_Triggered),
	IRQ_Type_Protected,
	IRQ_Type_Reserved,
	IRQ_Type_first_valid	= 0,
	IRQ_Type_last_valid	= IRQ_Type_Reserved - 1,
} irq_type_t;

typedef enum {
	Interrupt_Priority_Highest		= 0,
	Interrupt_Priority_High			= 10,
	Interrupt_Priority_Standard	= 128,
	Interrupt_Priority_Low			= 200,
	Interrupt_Priority_Lowest		= 255,
} interrupt_priority_t;

/*
 * struct interrupt - the fundamental interrupt type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the interrupt.
 * @lock: A lock to ensure exclusive access to the device.
 * @driver: The (interrupt controller) driver that controls this interrupt.
 * @device: The device this interrupt is attached to (i.e. the device triggering the interrupt).
 */

typedef struct interrupt {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const resource_t _baseclass_;		/* interrupt : resource (interrupt is a resource) */

	/* allocation and maintenance
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;		/* the allocator for devices attached to the interrupt */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	device_t							*	irq_device;						/* the device this interrupt belongs to */
	device_driver_t				*	irq_managing_driver;			/* the driver handling the interrupt */
	interrupt_domain_t			*	irq_domain;						/* the domain this interrupt is a member of */
	interrupt_controller_t		*	irq_interrupt_controller;	/* the interrupt controller handling the associated irq */
	interrupt_thread_t			*	irq_handler_thread;			/* thread context for the interrupt */

	irqnum_t					irq_irqnum;		/* the OS-allocated domain-local logical interrupt number */
	hwirq_num_t				irq_hwirq;		/* the hardware IRQ number */
	irq_type_t				irq_type;		/* the nature of the interrupt (level-sensitive vs. edge-triggered) */
	unsigned long long	irq_count;		/* the total number of times the interrupt was triggered */

	declare_static_cpumask(cpu_affinity_cpumask, __sys_max_CPUs);	/* cpu affinity bitmask */
	declare_static_cpumask(cpu_allowed_cpumask, __sys_max_CPUs);	/* bitmask of allowed cpus to dispatch to (execute on) */

	interrupt_handler_t		irq_handler_function;	/* the interrupt service routine (ISR) */
	void						*	irq_fn_argument;			/* argument to @irq_handler_function - @irq_handler_function(@irq_fn_argument) */

	interrupt_slowpath_service_t	*	irq_slowpath_handler;	/* optional standard CPU scheduled processing handling */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* implementation-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} interrupt_t;

#define __hal_to_interrupt(_int)		(upcast(interrupt_t,__class_Interrupt,(_int)))
#define __object_is_interrupt(_obj)	(dynamic_cast(interrupt_t,__class_Interrupt,(_obj)) != NULL)

typedef struct __oca_interrupt_construction_arguments {
	__oca_resource_construction_arguments_t		rca;								/* resource constructor's arguments */
	irqnum_t								  					irq_num;							/* hardware Interrupt ReQuest (IRQ) number */
	irq_type_t			  									irq_type;						/* type of interrupt (level, edge, etc.) */
	const cpumask_t									*	cpumask OPTIONAL;				/* affinity of the interrupt for CPUs (OPTIONAL - can be NULL) */
	interrupt_handler_t									handler_fn;						/* interrupt handler function */
	void													*	fn_argument OPTIONAL;		/* argument passed to @handler_fn when called (OPTIONAL - can be NULL) */
	interrupt_slowpath_service_t					*	slowpath_handler OPTIONAL;	/* slowpath handler (OPTIONAL - can be NULL) */
} __oca_interrupt_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_t *const __class_Interrupt;
/* ------------------------------------------------------------------------------------------------- */

__declare_static_percpu_type(interrupt_t*) percpu_interrupt_t;

#define interrupt_interrupt_controller_of(_intr)	((_intr)->irq_interrupt_controller)
#define interrupt_domain_of(_intr)						((_intr)->irq_domain)
#define interrupt_device_of(_intr)						((_intr)->irq_device)
#define interrupt_driver_of(_intr)						((_intr)->irq_managing_driver)
#define interrupt_number_of(_intr)						((_intr)->irq_irqnum)
#define interrupt_hardware_number_of(_intr)			((_intr)->irq_hwirq)
#define interrupt_irqtype_of(_intr)						((_intr)->irq_type)
#define interrupt_counter_of(_intr)						((_intr)->irq_count)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_t* interrupt_allocate
	(irqnum_t irq, irq_type_t type, const cpumask_t* cpumask, interrupt_handler_t fn_handler, void* fn_argument, const_string name,
	 const memory_allocator_t* A, interrupt_slowpath_service_t* slowpath_handler OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline interrupt_t* interrupt_initialize
	(interrupt_t *const interrupt, irqnum_t irq, irq_type_t type, const cpumask_t* cpumask, interrupt_handler_t fn_handler, void* fn_argument,
	 const_string name, interrupt_slowpath_service_t* slowpath_handler OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* interrupt_type_of (const void *const interrupt);
static inline const_string interrupt_name (const void *const interrupt);
static inline const reference_counter_t* interrupt_refcounter (const void *const interrupt);
static inline const object* interrupt_parent (const void *const interrupt);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : interrupt_allocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a new interrupt descriptor and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt descriptor.
 * Return        : The newly created interrupt descriptor or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline interrupt_t *
interrupt_allocate (const irqnum_t irq, irq_type_t type, const cpumask_t *const cpumask, interrupt_handler_t fn_handler, void* fn_argument,
						  const_string name, const memory_allocator_t *const A, interrupt_slowpath_service_t* slowpath_handler,
						  void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("irq=%lu,type=%lu,cpumask=%p,fn_handler=%p,fn_argument=%p,name=%p,A=%p,slowpath_handler=%p,parent=%p,cookie=%p",
										 irq, type, cpumask, fn_handler, fn_argument, name, A, slowpath_handler, parent, cookie);

	function_precondition ( fn_handler != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( cpumask != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_construction_arguments_t ica = {
		.rca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
		.irq_num				= irq,					/* hardware Interrupt ReQuest (IRQ) number */
		.irq_type			= type,					/* type of interrupt (level, edge, etc.) */
		.cpumask				= cpumask,				/* affinity of the interrupt for CPUs (OPTIONAL - can be NULL) */
		.handler_fn			= fn_handler,			/* interrupt handler function */
		.fn_argument		= fn_argument,			/* argument passed to @handler_fn when called (OPTIONAL - can be NULL) */
		.slowpath_handler	= slowpath_handler,	/* slowpath handler (OPTIONAL - can be NULL) */
	};

	return new (__class_Interrupt, A, &status, &ica);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : interrupt_initialize
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Initialize a interrupt descriptor and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt descriptor.
 * Return        : The newly created interrupt descriptor or NULL in case of insufficient allocator's space.
 ************************************************************************************************************/

static inline interrupt_t *
interrupt_initialize (interrupt_t* interrupt, const irqnum_t irq, const irq_type_t type, const cpumask_t *const cpumask,
							 interrupt_handler_t fn_handler, void* fn_argument, const_string name, interrupt_slowpath_service_t *const slowpath_handler,
							 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("interrupt=%p,irq=%lu,type=%lu,cpumask=%p,fn_handler=%p,fn_argument=%p,name=%p,slowpath_handler=%p,parent=%p,cookie=%p",
										 interrupt, irq, type, cpumask, fn_handler, fn_argument, name, slowpath_handler, parent, cookie);

	function_precondition ( interrupt != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( cpumask != NULL );
	function_precondition ( fn_handler != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_construction_arguments_t ica = {
		.rca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
		.irq_num				= irq,					/* hardware Interrupt ReQuest (IRQ) number */
		.irq_type			= type,					/* type of interrupt (level, edge, etc.) */
		.cpumask				= cpumask,				/* affinity of the interrupt for CPUs (OPTIONAL - can be NULL) */
		.handler_fn			= fn_handler,			/* interrupt handler function */
		.fn_argument		= fn_argument,			/* argument passed to @handler_fn when called (OPTIONAL - can be NULL) */
		.slowpath_handler	= slowpath_handler,	/* slowpath handler (OPTIONAL - can be NULL) */
	};

	return init (interrupt, __class_Interrupt, &status, &ica);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : interrupt_delete
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Destroy a interrupt descriptor and release all associated resources back to the system.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt - The interrupt descriptor to delete.
 * Return        : None.
 ***********************************************************************************************************/

static inline void
interrupt_delete (void *const interrupt)
{
	debug_printf_function_trace("interrupt=%p", interrupt);
	object_delete(interrupt);
}

static inline const object*
interrupt_type_of (const void *const interrupt)
{
	return object_type_of(interrupt);
}

static inline const_string
interrupt_name (const void *const interrupt)
{
	return object_name(interrupt);
}

static inline const reference_counter_t*
interrupt_refcounter (const void *const interrupt)
{
	return object_reference_counter(interrupt);
}

static inline const object*
interrupt_parent (const void *const interrupt)
{
	return object_parent(interrupt);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_INTERRUPT_H__ */
