
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine.h                                                                       **
 **  Description: This is the abstract base class of all other machine classes.                   **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_MACHINE_H__ )
#define __SYBSILONII_HAL_CLASSES_MACHINE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system.h>
#include <assertion.h>
#include <classes/interrupt.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct machine machine_t;

/*
 * struct machine - the fundamental machine type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the machine
 * @lock: A lock to ensure exclusive access to the machine.
 * @driver: The driver that controls this machine.
 * @bus: The bus this machine belongs to.
 * @suspend: A method that puts the machine into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the machine into a normal mode.
 */

typedef struct machine {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* machine : object (machine is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	mutex_lock_t				lock;

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned long				nr_lCPUs;			/* The number of HW logical CPUs (SMT). */

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const probe)				(machine_t *const machine);
	status_t			(*const remove)			(machine_t *const machine);

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const activate)			(machine_t *const machine);
	status_t			(*const shutdown)			(machine_t *const machine);
	status_t			(*const suspend)			(machine_t *const machine);
	status_t			(*const resume)			(machine_t *const machine);

} machine_t;

#define __hal_to_machine(_obj) 		(upcast(machine_t,__class_Machine,(_obj)))
#define __object_is_machine(_obj)	(dynamic_cast(object_t,__class_Machine,(_obj)) != NULL)

typedef struct __oca_machine_construction_arguments {
	__oca_object_construction_arguments_t	oca;	/* object constructor's arguments */
} __oca_machine_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const machine_t *const __class_Machine;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline machine_t* machine_allocate
	(const void *const machine_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline machine_t* machine_initialize
	(void *const machine, const_string name, const void *const machine_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* machine_type_of (const void *const machine);
static inline const_string machine_name (const void *const machine);
static inline const reference_counter_t* machine_refcounter (const void *const machine);
static inline const object* machine_parent (const void *const machine);
static inline void* machine_context_pointer	(const void *const machine);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : machine_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new machine object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new machine object.
 * Return        : The newly created machine object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline machine_t*
machine_allocate (const void *const machine_class, const_string name, const memory_allocator_t *const A,
						status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("machine_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		machine_class, name, A, status, parent, cookie);

	function_precondition ( machine_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Machine, machine_class) );

	__oca_machine_construction_arguments_t mca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (machine_class, A, status, &mca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : machine_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a machine object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new machine object.
 * Return        : The newly created machine object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline machine_t*
machine_initialize (void *const machine, const_string name, const void *const machine_class,
						  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("machine=%p,name=%p,machine_class=%p,status=%p,parent=%p,cookie=%p",
		machine, name, machine_class, status, parent, cookie);

	function_precondition ( machine != NULL );
	function_precondition ( machine_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Machine, machine_class) );

	__oca_machine_construction_arguments_t mca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (machine, machine_class, status, &mca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : machine_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a machine object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @machine - The machine object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
machine_delete (void *const machine)
{
	debug_printf_function_trace("machine=%p", machine);
	object_delete(machine);
}

static inline const object*
machine_type_of (const void *const machine)
{
	return object_type_of(machine);
}

static inline const_string
machine_name (const void *const machine)
{
	return object_name(machine);
}

static inline const reference_counter_t*
machine_refcounter (const void *const machine)
{
	return object_reference_counter(machine);
}

static inline const object*
machine_parent (const void *const machine)
{
	return object_parent(machine);
}

static inline void*
machine_context_pointer (const void *const machine)
{
	return object_context_pointer(machine);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_MACHINE_H__ */
