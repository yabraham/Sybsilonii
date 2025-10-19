
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bus.h                                                                           **
 **  Description: This is the abstract base class of all other bus classes.                       **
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
#if !defined ( __SYBSILONII_HAL_CLASS_BUS_H__ )
#define __SYBSILONII_HAL_CLASS_BUS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <classes/address_domain.h>
#include <memory-management/address_space.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct device device_t;
typedef struct bus bus_t;

/*
 * struct bus - the fundamental bus type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the bus.
 * @lock: A lock to ensure exclusive access to the bus.
 * @driver: The driver that controls this bus.
 * @probe_devices: A method that probes and enumerates all the devices on the bus.
 * @add_device: A method that adds a device to the collection of devices attached to the bus.
 * @remove_device: A method that removes a device from the.
 * @activate: Enable and optionally power on the bus.
 * @shutdown: Disable and optionally power down the bus.
 * @suspend: A method that puts the bus into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the bus into a normal mode.
 */

typedef struct bus {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* bus : device (bus is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	const memory_allocator_t	*	A;		/* the allocator for devices attached to the bus */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	device_driver_t	*	driver;
	mutex_lock_t			lock;

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	status_t	(*const read_8bit) 	(bus_t* bus, bus_addr_t from, uint8_t* buff);
	status_t	(*const write_8bit)  (bus_t* bus, bus_addr_t to, const uint8_t* buff);

	status_t	(*const read_16bit)	(bus_t* bus, bus_addr_t from, uint16_t* buff);
	status_t	(*const write_16bit) (bus_t* bus, bus_addr_t to, const uint16_t* buff);

	status_t	(*const read_32bit)	(bus_t* bus, bus_addr_t from, uint32_t* buff);
	status_t	(*const write_32bit) (bus_t* bus, bus_addr_t to, const uint32_t* buff);

	status_t	(*const read_64bit)	(bus_t* bus, bus_addr_t from, uint64_t* buff);
	status_t	(*const write_64bit) (bus_t* bus, bus_addr_t to, const uint64_t* buff);

	status_t	(*const read_string)	 (bus_t* bus, bus_addr_t from, uint8_t* buff, size_t len);
	status_t	(*const write_string) (bus_t* bus, bus_addr_t to, const uint8_t* buff, size_t len);

	bus_t*	(*const probe_devices)	(bus_t *const bus);
	bus_t*	(*const add_device)		(bus_t *const bus, const device_t *const device);
	bus_t*	(*const remove_device)	(bus_t *const bus, const device_t *const device);

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t	(*const activate)	(bus_t *const bus);
	status_t	(*const shutdown)	(bus_t *const bus);
	status_t	(*const suspend)	(bus_t *const bus);
	status_t	(*const resume)	(bus_t *const bus);

} bus_t;

#define __hal_to_bus(_obj) 	(upcast(cpu_t,__class_Bus,(_obj)))
#define __object_is_bus(_obj)	(dynamic_cast(object_t,__class_Bus,(_obj)) != NULL)

typedef struct __oca_bus_construction_arguments {
__oca_device_construction_arguments_t	dca;
} __oca_bus_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const bus_t *const __class_Bus;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bus_t* bus_allocate
	(const void *const bus_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline bus_t* bus_initialize
	(void *const bus, const_string name, const void *const bus_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* bus_type_of (const void *const bus);
static inline const_string bus_name (const void *const bus);
static inline const reference_counter_t* bus_refcounter (const void *const bus);
static inline const object* bus_parent (const void *const bus);
static inline void* bus_context_pointer (const void *const bus);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bus_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new bus object.
 * Return        : The newly created bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline bus_t*
bus_allocate (const void *const bus_class, const_string name, const memory_allocator_t *const A,
				  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("bus_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		bus_class, name, A, status, parent, cookie);

	function_precondition ( bus_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Bus, bus_class) );

	__oca_bus_construction_arguments_t bca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (bus_class, A, status, &bca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bus_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new bus object.
 * Return        : The newly created bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline bus_t*
bus_initialize (void *const bus, const_string name, const void *const bus_class,
					 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("bus=%p,name=%p,bus_class=%p,status=%p,parent=%p,cookie=%p",
		bus, name, bus_class, status, parent, cookie);

	function_precondition ( bus != NULL );
	function_precondition ( bus_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Bus, bus_class) );

	__oca_bus_construction_arguments_t bca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (bus, bus_class, status, &bca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bus_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a bus object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @bus - The bus object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
bus_delete (void *const bus)
{
	debug_printf_function_trace("bus=%p", bus);
	object_delete(bus);
}

static inline const object*
bus_type_of (const void *const bus)
{
	return object_type_of(bus);
}

static inline const_string
bus_name (const void *const bus)
{
	return object_name(bus);
}

static inline const reference_counter_t*
bus_refcounter (const void *const bus)
{
	return object_reference_counter(bus);
}

static inline const object*
bus_parent (const void *const bus)
{
	return object_parent(bus);
}

static inline void*
bus_context_pointer (const void *const bus)
{
	return object_context_pointer(bus);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASS_BUS_H__ */
