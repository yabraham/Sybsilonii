
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt-controllers-domain.h                                                  **
 **  Description: This is the definition of interrupt controllers domain which aggregates multip- **
 **               -le interrupt controllers for uniform and coherent interrupt management.        **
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
 **     device (a physical interrupt source in the IC).                                           **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_INTERRUPT_CONTROLLERS_DOMAIN_H__ )
#define __SYBSILONII_HAL_CLASSES_INTERRUPT_CONTROLLERS_DOMAIN_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/interrupt.h>
#include <devices/interrupt_controller.h>
#include <interrupt/interrupt-mapping.h>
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
typedef struct interrupt_controllers_domain interrupt_controllers_domain_t;
typedef struct interrupt_controller interrupt_controller_t;
typedef struct device_driver device_driver_t;

/*
 * struct interrupt_controllers_domain - the fundamental interrupt_controllers_domain type structure
 * -------------------------------------------------------------------------------------------------
 *
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the interrupt_controllers_domain.
 * @lock: A lock to ensure exclusive access to the device.
 * @driver: The (interrupt_controllers_domain controller) driver that controls this interrupt_controllers_domain.
 * @device: The device this interrupt_controllers_domain is attached to (i.e. the device triggering the interrupt_controllers_domain).
 */

typedef struct interrupt_controllers_domain {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* interrupt_controllers_domain : resource (interrupt_controllers_domain is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	dynamic_table_t	icdom_interrupt_controllers;	/* the hardware interrupt number to interrupt controller member of the domain */
	dynamic_bitmap_t	icdom_interrupts_freestore;	/* bitmap of free (1) and allocated (0) hardware interrupts managed by this controller domain */
	dynamic_bitmap_t	icdom_member_interrupts;		/* bitmap of managed (1) or unmanaged (0) hardware interrupts managed by this controller domain */

} interrupt_controllers_domain_t;

#define __hal_to_interrupt_controllers_domain(_obj)		(upcast(interrupt_controllers_domain_t,__class_InterruptControllersDomain,(_obj)))
#define __object_is_interrupt_controllers_domain(_obj)	(dynamic_cast(interrupt_controllers_domain_t,__class_InterruptControllersDomain,(_obj)) != NULL)

typedef struct __oca_interrupt_controller_domain_construction_arguments {
	__oca_object_construction_arguments_t	oca;
									 unsigned int	nr_hwirqs;
} __oca_interrupt_controller_domain_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_controllers_domain_t *const __class_InterruptControllersDomain;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_controllers_domain_t* interrupt_controllers_domain_allocate
	(const_string name, const memory_allocator_t *const A, unsigned int nr_hwirqs, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline interrupt_controllers_domain_t* interrupt_controllers_domain_initialize
	(interrupt_controllers_domain_t* interrupt_controllers_domain, const_string name, unsigned int nr_hwirqs, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline const_string interrupt_controllers_domain_name (const void* interrupt_controllers_domain);

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrctrldom_add_interrupt_controller
 * Description   : Add the interrupt controller @intr_ctrl to the domain @intrctrl_domain.
 ****************************************************************************************************/

extern status_t __intrctrldom_add_interrupt_controller (interrupt_controllers_domain_t* intrctrl_domain, interrupt_controller_t* intr_ctrl);

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __intrctrldom_remove_interrupt_controller
 * Description   : Remove the interrupt controller @intr_ctrl from the domain @intrctrl_domain.
 ****************************************************************************************************/

extern status_t __intrctrldom_remove_interrupt_controller (interrupt_controllers_domain_t* intrctrl_domain, interrupt_controller_t* intr_ctrl);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __intrctrldom_allocate_interrupt
 * Description   : Allocate an hardware interrupt (hwirq) in the given domain @intrctrl_domain.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @hwirqnum        - The required hardware interrupt (IRQ) number (line).
 *                 @interrupt       - The interrupt descriptor to be updated according to the workings
 *                                    of the associated interrupt controller of hw IRQ @hwirqnum.
 ******************************************************************************************************/

extern status_t __intrctrldom_allocate_interrupt (interrupt_controllers_domain_t* intrctrl_domain, hwirq_num_t hwirq, interrupt_t *INOUT interrupt);

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __intrctrldom_free_interrupt
 * Description   : Free a hardware interrupt (hwirq) from the given domain @intrctrl_domain.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @intrctrl_domain - The interrupt controllers domain.
 *                 @interrupt       - Interrupt descriptor to be removed and updated according to the
 *                                    workings of the associated interrupt controller of hw IRQ @hwirqnum.
 **********************************************************************************************************/

extern status_t __intrctrldom_free_interrupt (interrupt_controllers_domain_t* intrctrl_domain, interrupt_t *INOUT interrupt);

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

extern interrupt_controller_t* __intrctrldom_return_controller (const interrupt_controllers_domain_t* intrctrl_domain, hwirq_num_t hwirqnum);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_controllers_domain_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new interrupt_controllers_domain object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_controllers_domain object.
 * Return        : The newly created interrupt_controllers_domain object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline interrupt_controllers_domain_t *
interrupt_controllers_domain_allocate (const_string name, const memory_allocator_t *const A, unsigned int nr_hwirqs,
													void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,nr_hwirqs=%u,parent=%p,cookie=%p", name, A, nr_hwirqs, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_controller_domain_construction_arguments_t icdca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.nr_hwirqs = nr_hwirqs,
	};

	interrupt_controllers_domain_t *const interrupt_controllers_domain = new (__class_InterruptControllersDomain, A, &status, &icdca);

	return likely ( interrupt_controllers_domain != NULL ) ? interrupt_controllers_domain : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_controllers_domain_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a interrupt_controllers_domain object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_controllers_domain object.
 * Return        : The newly created interrupt_controllers_domain object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline interrupt_controllers_domain_t *
interrupt_controllers_domain_initialize (interrupt_controllers_domain_t* interrupt_controllers_domain, const_string name, unsigned int nr_hwirqs,
													  void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p,name=%p,nr_hwirqs=%u,parent=%p,cookie=%p",
										 interrupt_controllers_domain, name, nr_hwirqs, parent, cookie);

	function_precondition ( interrupt_controllers_domain != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_controller_domain_construction_arguments_t icdca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.nr_hwirqs = nr_hwirqs,
	};

	interrupt_controllers_domain = init (interrupt_controllers_domain, __class_InterruptControllersDomain, &status, &icdca);

	return likely ( interrupt_controllers_domain != NULL ) ? interrupt_controllers_domain : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_controllers_domain_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a interrupt_controllers_domain object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt_controllers_domain - The interrupt_controllers_domain object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
interrupt_controllers_domain_delete (void *const interrupt_controllers_domain)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p", interrupt_controllers_domain);
	delete(interrupt_controllers_domain);
}

static inline void
interrupt_controllers_domain_deinitialize (void *const interrupt_controllers_domain)
{
	debug_printf_function_trace("interrupt_controllers_domain=%p", interrupt_controllers_domain);
	deinit(interrupt_controllers_domain);
}

static inline const_string
interrupt_controllers_domain_name (const void *const interrupt_controllers_domain)
{
	return object_name(interrupt_controllers_domain);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_INTERRUPT_CONTROLLERS_DOMAIN_H__ */
