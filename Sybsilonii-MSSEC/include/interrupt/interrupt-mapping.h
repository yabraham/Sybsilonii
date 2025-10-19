
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt-mapping.h                                                             **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_INTERRUPT_MAPPING_H__ )
#define __SYBSILONII_HAL_CLASSES_INTERRUPT_MAPPING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <library/bitmap.h>
#include <library/containers/map.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct interrupt interrupt_t;
typedef struct interrupt_mapping interrupt_mapping_t;
typedef struct interrupt_controller interrupt_controller_t;

typedef struct interrupt_mapping_entry {
	interrupt_t	*	ime_interrupt;
	hwirq_num_t		ime_hwirq_num;
	irqnum_t			ime_irq_num;
} interrupt_mapping_entry_t;

/*
 * struct interrupt_mapping - the fundamental interrupt_mapping type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the interrupt_mapping.
 * @lock: A lock to ensure exclusive access to the device.
 * @driver: The (interrupt_mapping controller) driver that controls this interrupt_mapping.
 * @device: The device this interrupt_mapping is attached to (i.e. the device triggering the interrupt_mapping).
 */

typedef struct interrupt_mapping {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;	/* interrupt_mapping : object (interrupt_mapping is an object) */

	irqnum_t				irqmap_irq_base;			/* the logical interrupt vector number base */
	dynamic_bitmap_t	irqmap_irqs_freestore;	/* bitmap of free (1) logical irqs */
	map_t					irqmap_map;					/* mapping between logical and software IRQs */

} interrupt_mapping_t;

#define __hal_to_interrupt_mapping(_obj)		(upcast(interrupt_mapping_t,__class_InterruptMapping,(_obj)))
#define __object_is_interrupt_mapping(_obj)	(dynamic_cast(interrupt_mapping_t,__class_InterruptMapping,(_obj)) != NULL)

typedef struct __oca_interrupt_mapping_construction_arguments {
	__oca_object_construction_arguments_t	oca;
	unsigned long									irq_base;
	unsigned int									nr_irqs;
} __oca_interrupt_mapping_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_mapping_t *const __class_InterruptMapping;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_mapping_t* interrupt_mapping_allocate
	(const_string name, unsigned long irq_base, unsigned int nr_irqs, const memory_allocator_t* A,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline interrupt_mapping_t* interrupt_mapping_initialize
	(interrupt_mapping_t* interrupt_mapping, const_string name, unsigned long irq_base, unsigned int nr_irqs,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void interrupt_mapping_delete (void* interrupt_mapping);
static inline void interrupt_mapping_deinitialize (void* interrupt_mapping);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_mapping_create_mapping
 * Description   : Create a map tuple <hwirq, swirq> in the given interrupt map @intrmap.
 *******************************************************************************************************/

extern status_t interrupt_mapping_create_mapping (interrupt_mapping_t* intrmap, hwirq_num_t hwirq, irqnum_t *OUT out_irq);

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : interrupt_mapping_delete_mapping
 * Description   : Remove a map tuple from the given interrupt map @intrmap that has @irq as its logical interrupt number.
 **************************************************************************************************************************/

extern status_t interrupt_mapping_delete_mapping (interrupt_mapping_t* intrmap, irqnum_t irq);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : interrupt_mapping_allocate
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Create a new interrupt_mapping object and allocate required resources.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_mapping object.
 * Return        : The newly created interrupt_mapping object or NULL in case of insufficient allocator's space.
 *****************************************************************************************************************/

static inline interrupt_mapping_t *
interrupt_mapping_allocate (const_string name, const unsigned long irq_base, const unsigned int nr_irqs, const memory_allocator_t *const A,
									 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,irq_base=%lu,nr_irqs=%u,A=%p,parent=%p,cookie=%p",
										 name, irq_base, nr_irqs, A, parent, cookie);

	function_precondition ( nr_irqs > 0 );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_mapping_construction_arguments_t imca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.irq_base = irq_base,
		.nr_irqs = nr_irqs,
	};

	interrupt_mapping_t *const interrupt_mapping = new (__class_InterruptMapping, A, &status, &imca);

	return likely ( interrupt_mapping != NULL ) ? interrupt_mapping : _MkError(status);
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : interrupt_mapping_initialize
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Initialize a interrupt_mapping object and allocate required resources.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new interrupt_mapping object.
 * Return        : The newly created interrupt_mapping object or NULL in case of insufficient allocator's space.
 *****************************************************************************************************************/

static inline interrupt_mapping_t *
interrupt_mapping_initialize (interrupt_mapping_t* interrupt_mapping, const_string name, const unsigned long irq_base, const unsigned int nr_irqs,
										void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("interrupt_mapping=%p,name=%p,irq_base=%lu,nr_irqs=%u,parent=%p,cookie=%p",
										 interrupt_mapping, name, irq_base, nr_irqs, parent, cookie);

	function_precondition ( interrupt_mapping != NULL );
	function_precondition ( nr_irqs > 0 );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_interrupt_mapping_construction_arguments_t imca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.irq_base = irq_base,
		.nr_irqs = nr_irqs,
	};

	interrupt_mapping = init (interrupt_mapping, __class_InterruptMapping, &status, &imca);

	return likely ( interrupt_mapping != NULL ) ? interrupt_mapping : _MkError(status);
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : interrupt_mapping_delete
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Destroy a interrupt_mapping object and release all associated resources back to the system.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt_mapping - The interrupt_mapping object to delete.
 * Return        : None.
 *****************************************************************************************************************/

static inline void
interrupt_mapping_delete (void *const interrupt_mapping)
{
	debug_printf_function_trace("interrupt_mapping=%p", interrupt_mapping);
	delete(interrupt_mapping);
}

static inline void
interrupt_mapping_deinitialize (void *const interrupt_mapping)
{
	debug_printf_function_trace("interrupt_mapping=%p", interrupt_mapping);
	deinit(interrupt_mapping);
}

static inline const_string
interrupt_mapping_name (const void *const interrupt_mapping)
{
	return object_name(interrupt_mapping);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_INTERRUPT_MAPPING_H__ */
