
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt_controller.h                                                          **
 **  Description: This is the abstract base class for interrupt controllers.                      **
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
#if !defined ( __SYBSILONII_HAL_DEVICE_INTERRUPT_CONTROLLER_H__ )
#define __SYBSILONII_HAL_DEVICE_INTERRUPT_CONTROLLER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <classes/interrupt.h>
#include <library/containers/dynamic_table.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct interrupt interrupt_t;
typedef struct interrupt_controllers_domain interrupt_controllers_domain_t;

/*
 * struct interrupt_controller - the fundamental interrupt_controller type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the interrupt_controller
 * @lock: A lock to ensure exclusive access to the interrupt_controller.
 * @driver: The driver that controls this interrupt_controller.
 * @bus: The bus this interrupt_controller belongs to.
 * @suspend: A method that puts the interrupt_controller into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the interrupt_controller into a normal mode.
 */

typedef struct interrupt_controller {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* interrupt_controller : device (interrupt_controller is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	interrupt_controllers_domain_t	*	irqctrl_domain;

	hwirq_num_t		irqctrl_base_hwirq;
	unsigned int	irqctrl_nr_hwirqs;

	dynamic_table_t	irqctrl_interrupt_descriptors;	/* the hardware interrupt number to interrupt descriptor map */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* controller management and manipluation callbacks */
	status_t	(*const irqctrl_eoi)			(interrupt_controller_t* interrupt_controller);
	status_t	(*const irqctrl_activate)	(interrupt_controller_t* interrupt_controller);
	status_t	(*const irqctrl_shutdown)	(interrupt_controller_t* interrupt_controller);
	status_t	(*const irqctrl_suspend)	(interrupt_controller_t* interrupt_controller);
	status_t	(*const irqctrl_resume)		(interrupt_controller_t* interrupt_controller);

	/* Allocate and release interrupt vectors */
	status_t	(*const irqctrl_allocate_vector)	(interrupt_controller_t* interrupt_controller, hwirq_num_t hwirqnum, interrupt_t *INOUT interrupt);
	status_t	(*const irqctrl_free_vector)		(interrupt_controller_t* interrupt_controller, interrupt_t* interrupt);

	/* Masking (disable) and unmasking (enable) the interrupt @interrupt */
	status_t	(*const irqctrl_mask_irq)		(interrupt_controller_t* interrupt_controller, interrupt_t* interrupt);
	status_t	(*const irqctrl_unmask_irq)	(interrupt_controller_t* interrupt_controller, interrupt_t* interrupt);

	/* interrupt control and manipluation callbacks */
	status_t	(*const irqctrl_ack_irq)		(interrupt_controller_t* interrupt_controller, interrupt_t* interrupt);
	status_t	(*const irqctrl_set_affinity)	(interrupt_controller_t* interrupt_controller, interrupt_t* interrupt);
	status_t	(*const irqctrl_set_type)		(interrupt_controller_t* interrupt_controller, interrupt_t* interrupt);

} interrupt_controller_t;

#define __hal_to_interrupt_controller(_obj)		(upcast(interrupt_controller_t,__class_InterruptController,(_obj)))
#define __object_is_interrupt_controller(_obj)	(dynamic_cast(interrupt_controller_t,__class_InterruptController,(_obj)) != NULL)

typedef struct __oca_interrupt_controller_construction_arguments {
	__oca_device_construction_arguments_t	dca;
	hwirq_num_t										base_hwirq;
	unsigned int									nr_hwirqs;
} __oca_interrupt_controller_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_controller_t *const __class_InterruptController;
/* ------------------------------------------------------------------------------------------------- */

#define __intrctrl_AUTODETECT_BASE_HWIRQ	(~0u)
#define __intrctrl_AUTODETECT_NR_HWIRQS	0

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_controller_t* interrupt_controller_allocate
	(const void *const interrupt_controller_class, const_string name, const memory_allocator_t *const A,
	 hwirq_num_t base_hwirq, unsigned int nr_hwirqs, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline interrupt_controller_t* interrupt_controller_initialize
	(void *const interrupt_controller, const_string name, const void *const interrupt_controller_class,
	 hwirq_num_t base_hwirq, unsigned int nr_hwirqs, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_interrupt_controller (interrupt_controller_t * interrupt_controller);
extern interrupt_controller_t* init_interrupt_controller (interrupt_controller_t *const interrupt_controller);

static inline const object* interrupt_controller_type_of (const void *const interrupt_controller);
static inline const_string interrupt_controller_name (const void *const interrupt_controller);
static inline const reference_counter_t* interrupt_controller_refcounter (const void *const interrupt_controller);
static inline const object* interrupt_controller_parent (const void *const interrupt_controller);
static inline void* interrupt_controller_context_pointer (const void *const interrupt_controller);
static inline interrupt_controller_t* __to_interrupt_controller(const void *const intr_controller);

static inline status_t interrupt_controller_EOI (void* interrupt_controller);
static inline status_t interrupt_controller_acknowledge_interrupt (void* interrupt_controller, interrupt_t* interrupt);
static inline status_t interrupt_controller_set_type (void* interrupt_controller, interrupt_t* interrupt);
static inline status_t interrupt_controller_set_affinity (void* interrupt_controller, interrupt_t* interrupt);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : interrupt_controller_allocate_interrupt
 * Description   : Allocate an hardware interrupt (hwirq) in the given domain @intrctrl_domain.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @hwirqnum        - The required hardware interrupt (IRQ) number (line).
 *                 @interrupt       - The interrupt descriptor to be updated according to the workings
 *                                    of the associated interrupt controller of hw IRQ @hwirqnum.
 ******************************************************************************************************/

extern status_t interrupt_controller_allocate_interrupt (interrupt_controller_t* intrctrl_domain, hwirq_num_t hwirq, interrupt_t *INOUT interrupt);

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : interrupt_controller_free_interrupt
 * Description   : Free a hardware interrupt (hwirq) from the given domain @intrctrl_domain.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @interrupt       - Interrupt descriptor to be removed and updated according to the
 *                                    workings of the associated interrupt controller of hw IRQ @hwirqnum.
 **********************************************************************************************************/

extern status_t interrupt_controller_free_interrupt (interrupt_controller_t* intrctrl_domain, interrupt_t *INOUT interrupt);

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : interrupt_controller_return_interrupt
 * Description   : Return the interrupt descriptor that is associated with the given hardware IRQ
 *                 @hwirqnum managed by the interrupt controller @interrupt_controller.
 ****************************************************************************************************/

extern interrupt_t* __interrupt_controller_return_interrupt (const interrupt_controller_t* interrupt_controller, hwirq_num_t hwirqnum);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_controller_t*
interrupt_controller_allocate (const void *const interrupt_controller_class, const_string name, const memory_allocator_t *const A,
										 hwirq_num_t base_hwirq, unsigned int nr_hwirqs, status_t* status OPTIONAL,
										 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("class=%p,name=%p,config=%p,A=%p,base_hwirq=%u,nr_hwirqs=%u,status=%p,parent=%p,cookie=%p",
										 interrupt_controller_class, name, A, base_hwirq, nr_hwirqs, status, parent, cookie);

	function_precondition ( __ooc_check_upcast(__class_InterruptController, interrupt_controller_class) );


	__oca_interrupt_controller_construction_arguments_t icca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = NULL,
			.dev_nr_mmio_segs = 0,
		},
		.base_hwirq = base_hwirq,
		.nr_hwirqs = nr_hwirqs,
	};

	return new (interrupt_controller_class, A, status, &icca);
}

static inline interrupt_controller_t*
interrupt_controller_initialize (void *const interrupt_controller, const_string name, const void *const interrupt_controller_class,
											hwirq_num_t base_hwirq, unsigned int nr_hwirqs, status_t* status OPTIONAL,
											void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("interrupt_controller=%p,name=%p,class=%p,base_hwirq=%u,nr_hwirqs=%u,status=%p,parent=%p,cookie=%p",
										 interrupt_controller, name, interrupt_controller_class, base_hwirq, nr_hwirqs, status, parent, cookie);

	function_precondition ( __ooc_check_upcast(__class_InterruptController, interrupt_controller_class) );

	__oca_interrupt_controller_construction_arguments_t icca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = NULL,
			.dev_nr_mmio_segs = 0,
		},
		.base_hwirq = base_hwirq,
		.nr_hwirqs = nr_hwirqs,
	};

	return init (interrupt_controller, interrupt_controller_class, status, &icca);
}

static inline void
delete_interrupt_controller (interrupt_controller_t * interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	object_delete(interrupt_controller);
}

static inline const object*
interrupt_controller_type_of (const void *const interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return object_type_of(interrupt_controller);
}

static inline const_string
interrupt_controller_name (const void *const interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return object_name(interrupt_controller);
}

static inline const reference_counter_t*
interrupt_controller_refcounter (const void *const interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return object_reference_counter(interrupt_controller);
}

static inline const object*
interrupt_controller_parent (const void *const interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return object_parent(interrupt_controller);
}

static inline void*
interrupt_controller_context_pointer (const void *const interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return object_context_pointer(interrupt_controller);
}

static inline interrupt_controller_t*
__to_interrupt_controller (const void *const interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return upcast(interrupt_controller_t,__class_InterruptController,interrupt_controller);
}

static inline status_t
interrupt_controller_EOI (void* interrupt_controller)
{
	function_precondition ( _isValid(interrupt_controller) );
	return __to_interrupt_controller(interrupt_controller)->irqctrl_eoi(interrupt_controller);
}

static inline status_t
interrupt_controller_acknowledge_interrupt (void *const interrupt_controller, interrupt_t *const irq)
{
	function_precondition ( _isValid(interrupt_controller) );
	function_precondition ( _isValid(irq) );
	return __to_interrupt_controller(interrupt_controller)->irqctrl_ack_irq(interrupt_controller, irq);
}

static inline status_t
interrupt_controller_mask_interrupt (void *const interrupt_controller, interrupt_t *const irq)
{
	function_precondition ( _isValid(interrupt_controller) );
	function_precondition ( _isValid(irq) );
	return __to_interrupt_controller(interrupt_controller)->irqctrl_mask_irq(interrupt_controller, irq);
}

static inline status_t
interrupt_controller_unmask_interrupt (void *const interrupt_controller, interrupt_t *const irq)
{
	function_precondition ( _isValid(interrupt_controller) );
	function_precondition ( _isValid(irq) );
	return __to_interrupt_controller(interrupt_controller)->irqctrl_unmask_irq(interrupt_controller, irq);
}

static inline status_t
interrupt_controller_set_type (void* interrupt_controller, interrupt_t* irq)
{
	function_precondition ( _isValid(interrupt_controller) );
	function_precondition ( _isValid(irq) );
	return __to_interrupt_controller(interrupt_controller)->irqctrl_set_type(interrupt_controller, irq);
}

static inline status_t interrupt_controller_set_affinity (void* interrupt_controller, interrupt_t* irq)
{
	function_precondition ( _isValid(interrupt_controller) );
	function_precondition ( _isValid(irq) );
	return __to_interrupt_controller(interrupt_controller)->irqctrl_set_affinity(interrupt_controller, irq);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_INTERRUPT_CONTROLLER_H__ */
