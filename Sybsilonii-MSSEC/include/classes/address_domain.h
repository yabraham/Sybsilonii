
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bus_address_domain.h                                                            **
 **  Description: This is the abstract base class of all other bus_address_domain classes.        **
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
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUS_ADDRESS_DOMAININESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_HAL_CLASS_BUS_ADDRESS_DOMAIN_H__ )
#define __SYBSILONII_HAL_CLASS_BUS_ADDRESS_DOMAIN_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system/object.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct bus bus_t;
typedef struct bus_address_domain bus_address_domain_t;

/*
 * struct bus_address_domain - the fundamental bus_address_domain type structure
 * -------------------------------------------------------------------------------------------------
 * @mmbus_address_domain: The set of all memory-mapped I/O address spaces allocated to the bus_address_domain.
 * @lock: A lock to ensure exclusive access to the bus_address_domain.
 * @driver: The driver that controls this bus_address_domain.
 * @probe_devices: A method that probes and enumerates all the devices on the bus_address_domain.
 * @add_device: A method that adds a device to the collection of devices attached to the bus_address_domain.
 * @remove_device: A method that removes a device from the.
 * @activate: Enable and optionally power on the bus_address_domain.
 * @shutdown: Disable and optionally power down the bus_address_domain.
 * @suspend: A method that puts the bus_address_domain into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the bus_address_domain into a normal mode.
 */

typedef struct bus_address_domain {
	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;	/* bus_address_domain : object (bus_address_domain is an object) */
} bus_address_domain_t;

#define __hal_to_bus_address_domain(_obj)		(upcast(bus_address_domain_t,__class_BusAddressDomain,(_obj)))
#define __object_is_bus_address_domain(_obj)	(dynamic_cast(bus_address_domain_t,__class_BusAddressDomain,(_obj)) != NULL)

typedef struct __oca_bus_address_domain_construction_arguments {
__oca_object_construction_arguments_t	oca;
} __oca_bus_address_domain_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_BusAddressDomain;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bus_address_domain_t* bus_address_domain_allocate
	(const void *const bus_address_domain_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline bus_address_domain_t* bus_address_domain_initialize
	(void *const bus_address_domain, const_string name, const void *const bus_address_domain_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* bus_address_domain_type_of (const void *const bus_address_domain);
static inline const_string bus_address_domain_name (const void *const bus_address_domain);
static inline const reference_counter_t* bus_address_domain_refcounter (const void *const bus_address_domain);
static inline const object* bus_address_domain_parent (const void *const bus_address_domain);
static inline void* bus_address_domain_context_pointer (const void *const bus_address_domain);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bus_address_domain_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new bus_address_domain object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new bus_address_domain object.
 * Return        : The newly created bus_address_domain object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline bus_address_domain_t*
bus_address_domain_allocate (const void *const bus_address_domain_class, const_string name, const memory_allocator_t *const A,
				  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("bus_address_domain_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		bus_address_domain_class, name, A, status, parent, cookie);

	function_precondition ( bus_address_domain_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_BusAddressDomain, bus_address_domain_class) );

	__oca_bus_address_domain_construction_arguments_t adca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (bus_address_domain_class, A, status, &adca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bus_address_domain_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a bus_address_domain object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new bus_address_domain object.
 * Return        : The newly created bus_address_domain object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline bus_address_domain_t*
bus_address_domain_initialize (void *const bus_address_domain, const_string name, const void *const bus_address_domain_class,
					 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("bus_address_domain=%p,name=%p,bus_address_domain_class=%p,status=%p,parent=%p,cookie=%p",
		bus_address_domain, name, bus_address_domain_class, status, parent, cookie);

	function_precondition ( bus_address_domain != NULL );
	function_precondition ( bus_address_domain_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_BusAddressDomain, bus_address_domain_class) );

	__oca_bus_address_domain_construction_arguments_t adca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (bus_address_domain, bus_address_domain_class, status, &adca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bus_address_domain_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a bus_address_domain object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @bus_address_domain - The bus_address_domain object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
bus_address_domain_delete (void *const bus_address_domain)
{
	debug_printf_function_trace("bus_address_domain=%p", bus_address_domain);
	object_delete(bus_address_domain);
}

static inline const object*
bus_address_domain_type_of (const void *const bus_address_domain)
{
	return object_type_of(bus_address_domain);
}

static inline const_string
bus_address_domain_name (const void *const bus_address_domain)
{
	return object_name(bus_address_domain);
}

static inline const reference_counter_t*
bus_address_domain_refcounter (const void *const bus_address_domain)
{
	return object_reference_counter(bus_address_domain);
}

static inline const object*
bus_address_domain_parent (const void *const bus_address_domain)
{
	return object_parent(bus_address_domain);
}

static inline void*
bus_address_domain_context_pointer (const void *const bus_address_domain)
{
	return object_context_pointer(bus_address_domain);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASS_BUS_ADDRESS_DOMAIN_H__ */
