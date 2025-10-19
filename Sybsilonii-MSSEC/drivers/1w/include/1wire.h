
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    onewire.h                                                                       **
 **  Description: This is the HAL base class of the OneWire bus.                                  **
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
#if !defined ( __SYBSILONII_HAL_BUS_ONEWIRE_H__ )
#define __SYBSILONII_HAL_BUS_ONEWIRE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/bus.h>
#include <classes/device.h>
#include <memory-management/address_space.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct onewire_bus onewire_bus_t;
typedef struct onewire_device onewire_device_t;

typedef struct onewire_bus {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const bus_t _baseclass_;		/* onewire : bus (onewire is a bus) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	address_space_t		mmio_address_space[6];
	device_driver_t	*	driver;

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned char	number;     	/* bus number */
	unsigned char	primary;			/* number of primary bridge */
	unsigned char	subordinate;	/* number of subordinate bridge */

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	onewire_bus_t*			(*const probe_devices)	(onewire_bus_t *const onewire_bus);
	onewire_bus_t*			(*const add_device)		(onewire_bus_t *const onewire_bus, const device_t *const device);
	onewire_bus_t*			(*const remove_device)	(onewire_bus_t *const onewire_bus, const device_t *const device);

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t		(*const activate)		(onewire_bus_t *const onewire_bus);
	status_t		(*const shutdown)		(onewire_bus_t *const onewire_bus);
	status_t		(*const suspend)		(onewire_bus_t *const onewire_bus);
	status_t		(*const resume)		(onewire_bus_t *const onewire_bus);

} onewire_bus_t;

#define __hal_to_onewire_bus(_obj)		(upcast(onewire_bus_t,__class_OneWire_Bus,(_obj)))
#define __object_is_onewire_bus(_obj)	(dynamic_cast(onewire_bus_t,__class_OneWire_Bus,(_obj)) != NULL)

typedef struct __oca_onewire_bus_construction_arguments {
	__oca_bus_construction_arguments_t  bca;
} __oca_onewire_bus_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const bus_t *const __class_OneWire_Bus;
/* ------------------------------------------------------------------------------------------------- */

/*
 * struct onewire_device_t - the fundamental onewire_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the onewire_device
 * @lock: A lock to ensure exclusive access to the onewire_device.
 * @driver: The driver that controls this onewire_device.
 * @bus: The bus this onewire_device belongs to.
 * @suspend: A method that puts the onewire_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the onewire_device into a normal mode.
 */

typedef struct onewire_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* onewire_device : onewire_device (onewire_device is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	device_driver_t	*	driver; 		/* the driver this device belongs to */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	/* device state */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} onewire_device_t;

#define __hal_to_onewire_device(_obj)		(upcast(onewire_device_t,__class_OneWire_Device,(_obj)))
#define __object_is_onewire_device(_obj)	(dynamic_cast(onewire_device_t,__class_OneWire_Device,(_obj)) != NULL)

typedef struct __oca_onewire_device_construction_arguments {
	__oca_device_construction_arguments_t  dca;
} __oca_onewire_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_OneWire_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline onewire_bus_t* onewire_bus_allocate
	(const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline onewire_bus_t* onewire_bus_initialize
	(onewire_bus_t *const onewire_bus, const_string name,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline onewire_device_t* onewire_device_allocate
	(const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline onewire_device_t* onewire_device_initialize
	(onewire_device_t *const onewire_device, const_string name,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_bus_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new OneWire bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new OneWire bus object.
 * Return        : The newly created OneWire bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline onewire_bus_t*
onewire_bus_allocate (const_string name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
							 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,status=%p,A=%p,parent=%p,cookie=%p", name, status, A, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_onewire_bus_construction_arguments_t _1wire_bca = {
		.bca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	return new (__class_OneWire_Bus, A, status, &_1wire_bca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_bus_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a OneWire bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new OneWire bus object.
 * Return        : The newly created OneWire bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline onewire_bus_t*
onewire_bus_initialize (onewire_bus_t *const onewire_bus, const_string name, status_t *const status OPTIONAL,
								void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("onewire_bus=%p,status=%p,A=%p,parent=%p,cookie=%p", onewire_bus, name, status, A, parent, cookie);

	function_precondition ( onewire_bus != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_onewire_bus_construction_arguments_t _1wire_bca = {
		.bca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	return init (onewire_bus, __class_OneWire_Bus, status, &_1wire_bca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_device_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new OneWire device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new OneWire device object.
 * Return        : The newly created OneWire device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline onewire_device_t*
onewire_device_allocate (const_string name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
								 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,status=%p,A=%p,parent=%p,cookie=%p", name, status, A, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_onewire_device_construction_arguments_t _1wire_dca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (__class_OneWire_Bus, A, status, &_1wire_dca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : onewire_device_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a OneWire device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new OneWire device object.
 * Return        : The newly created OneWire device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline onewire_device_t*
onewire_device_initialize (onewire_device_t *const onewire_device, const_string name, status_t *const status OPTIONAL,
									void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("onewire_device=%p,status=%p,A=%p,parent=%p,cookie=%p", onewire_device, name, status, A, parent, cookie);

	function_precondition ( onewire_device != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_onewire_device_construction_arguments_t _1wire_dca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (onewire_device, __class_OneWire_Device, status, &_1wire_dca);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_BUS_ONEWIRE_H__ */
