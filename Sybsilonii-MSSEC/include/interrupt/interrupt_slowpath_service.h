
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt_slowpath_service.h                                                    **
 **  Description: This is the interrupt_slowpath_service abstract data type.                      **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_INTERRUPT_SLOWPATH_SERVICE_H__ )
#define __SYBSILONII_HAL_CLASSES_INTERRUPT_SLOWPATH_SERVICE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_percpu_memory.h>
#include <types/cpumask.h>
#include <classes/service.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct interrupt_slowpath_service interrupt_slowpath_service_t;
typedef struct interrupt_slowpath_service_thread interrupt_slowpath_service_thread_t;

/* Interrupt handler - aka Interrupt Service Routine (ISR)
 */
typedef status_t (* interrupt_slowpath_service_handler_t) (interrupt_slowpath_service_t* interrupt_slowpath_service, interrupt_t* interrupt, void* argument);

/*
 * struct interrupt_slowpath_service - the fundamental interrupt_slowpath_service type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the interrupt_slowpath_service.
 * @lock: A lock to ensure exclusive access to the device.
 * @driver: The (interrupt_slowpath_service controller) driver that controls this interrupt_slowpath_service.
 * @device: The device this interrupt_slowpath_service is attached to (i.e. the device triggering the interrupt_slowpath_service).
 */

typedef struct interrupt_slowpath_service {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const service_t _baseclass_;		/* interrupt_slowpath_service : service (interrupt_slowpath_service is a service) */

	/* allocation and maintenance
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;		/* the allocator for devices attached to the interrupt_slowpath_service */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	interrupt_slowpath_service_thread_t		*	irq_handler_thread;		/* thread context for the interrupt_slowpath_service */

	interrupt_slowpath_service_handler_t		irq_handler_function;	/* the interrupt_slowpath_service service routine (ISR) */
	void												*	irq_fn_argument;			/* argument to @irq_handler_function - @irq_handler_function(@irq_fn_argument) */

	declare_static_cpumask(cpu_affinity_cpumask, __sys_max_CPUs);	/* cpu affinity bitmask */
	declare_static_cpumask(cpu_allowed_cpumask, __sys_max_CPUs);	/* bitmask of allowed cpus to dispatch to (execute on) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* implementation-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} interrupt_slowpath_service_t;

#define __hal_to_interrupt_slowpath_service(_int)		(upcast(interrupt_slowpath_service_t,__class_InterruptSlowpathService,(_int)))
#define __object_is_interrupt_slowpath_service(_obj)	(dynamic_cast(interrupt_slowpath_service_t,__class_InterruptSlowpathService,(_obj)) != NULL)

typedef struct __oca_interrupt_slowpath_service_construction_arguments {
	__oca_service_construction_arguments_t		sca;
	interrupt_slowpath_service_handler_t		fn_handler;
	void												*	fn_argument;
	const cpumask_t								*	cpumask;
} __oca_interrupt_slowpath_service_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_slowpath_service_t *const __class_InterruptSlowpathService;
/* ------------------------------------------------------------------------------------------------- */

__declare_static_percpu_type(interrupt_slowpath_service_t*) percpu_interrupt_slowpath_service_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_slowpath_service_t* interrupt_slowpath_service_allocate
	(interrupt_slowpath_service_handler_t fn_handler, void* fn_argument, const_string name, const cpumask_t* cpumask OPTIONAL,
	 const memory_allocator_t* A, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline interrupt_slowpath_service_t* interrupt_slowpath_service_initialize
	(interrupt_slowpath_service_t* interrupt_slowpath_service, const_string name, const cpumask_t* cpumask OPTIONAL,
	 interrupt_slowpath_service_handler_t fn_handler, void* fn_argument, void *const parent OPTIONAL, void* cookie OPTIONAL);

static inline const object* interrupt_slowpath_service_type_of (const void *const interrupt_slowpath_service);
static inline const_string interrupt_slowpath_service_name (const void *const interrupt_slowpath_service);
static inline const reference_counter_t* interrupt_slowpath_service_refcounter (const void *const interrupt_slowpath_service);
static inline const object* interrupt_slowpath_service_parent (const void *const interrupt_slowpath_service);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : interrupt_slowpath_service_allocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a new interrupt_slowpath_service descriptor and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_slowpath_service descriptor.
 * Return        : The newly created interrupt_slowpath_service descriptor or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline interrupt_slowpath_service_t *
interrupt_slowpath_service_allocate (interrupt_slowpath_service_handler_t fn_handler, void* fn_argument, const_string name,
												 const cpumask_t* cpumask, const memory_allocator_t *const A, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("fn_handler=%p,fn_argument=%p,name=%p,cpumask=%p,allocator=%p,parent=%p,cookie=%p",
										 fn_handler, fn_argument, name, cpumask, A, parent, cookie);

	function_precondition ( fn_handler != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( cpumask != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_slowpath_service_construction_arguments_t issca = {
		.sca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
		.cpumask = cpumask,
		.fn_handler = fn_handler,
		.fn_argument = fn_argument,
	};

	return new (__class_Interrupt, A, &status, &issca);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : interrupt_slowpath_service_initialize
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Initialize a interrupt_slowpath_service descriptor and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_slowpath_service descriptor.
 * Return        : The newly created interrupt_slowpath_service descriptor or NULL in case of insufficient allocator's space.
 ************************************************************************************************************/

static inline interrupt_slowpath_service_t *
interrupt_slowpath_service_initialize (interrupt_slowpath_service_t *const interrupt_slowpath_service, const_string name, const cpumask_t *const cpumask,
													interrupt_slowpath_service_handler_t fn_handler, void* fn_argument, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("interrupt_slowpath_service=%p,name=%p,cpumask=%p,fn_handler=%p,fn_argument=%p,parent=%p,cookie=%p",
										 interrupt_slowpath_service, name, cpumask, fn_handler, fn_argument, parent, cookie);

	function_precondition ( interrupt_slowpath_service != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( cpumask != NULL );
	function_precondition ( fn_handler != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_slowpath_service_construction_arguments_t issca = {
		.sca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
		.cpumask = cpumask,
		.fn_handler = fn_handler,
		.fn_argument = fn_argument,
	};

	return init (interrupt_slowpath_service, __class_InterruptSlowpathService, &status, &issca);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : interrupt_slowpath_service_delete
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Destroy a interrupt_slowpath_service descriptor and release all associated resources back to the system.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt_slowpath_service - The interrupt_slowpath_service descriptor to delete.
 * Return        : None.
 ***********************************************************************************************************/

static inline void
interrupt_slowpath_service_delete (void *const interrupt_slowpath_service)
{
	debug_printf_function_trace("interrupt_slowpath_service=%p", interrupt_slowpath_service);
	object_delete(interrupt_slowpath_service);
}

static inline const object*
interrupt_slowpath_service_type_of (const void *const interrupt_slowpath_service)
{
	return object_type_of(interrupt_slowpath_service);
}

static inline const_string
interrupt_slowpath_service_name (const void *const interrupt_slowpath_service)
{
	return object_name(interrupt_slowpath_service);
}

static inline const reference_counter_t*
interrupt_slowpath_service_refcounter (const void *const interrupt_slowpath_service)
{
	return object_reference_counter(interrupt_slowpath_service);
}

static inline const object*
interrupt_slowpath_service_parent (const void *const interrupt_slowpath_service)
{
	return object_parent(interrupt_slowpath_service);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_INTERRUPT_SLOWPATH_SERVICE_H__ */
