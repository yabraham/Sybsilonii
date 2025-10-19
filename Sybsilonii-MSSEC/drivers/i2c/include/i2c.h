
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    i2c.h                                                                           **
 **  Description: This is the header file for I2C bus.                                            **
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
#if !defined ( __SYBSILONII_HAL_BUS_I2C_H__ )
#define __SYBSILONII_HAL_BUS_I2C_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <classes/device-driver.h>
#include <classes/bus.h>
#include <classes/interrupt.h>
#include <memory-management/address_space.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct i2c_bus i2c_bus_t;
typedef struct i2c_device i2c_device_t;

typedef struct i2c_bus {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const bus_t _baseclass_;		/* i2c_bus : object (i2c_bus is a bus) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} i2c_bus_t;

#define __hal_to_i2c_bus(_obj)		(upcast(i2c_bus_t,__class_I2C_Bus,(_obj)))
#define __object_is_i2c_bus(_obj)	(dynamic_cast(i2c_bus_t,__class_I2C_Bus,(_obj)) != NULL)

typedef struct __oca_i2c_bus_construction_arguments {
	__oca_bus_construction_arguments_t  bca;
} __oca_i2c_bus_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const bus_t *const __class_I2CBus;
/* ------------------------------------------------------------------------------------------------- */

/*
 * struct i2c_device_t - the fundamental i2c_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the i2c_device
 * @lock: A lock to ensure exclusive access to the i2c_device.
 * @driver: The driver that controls this i2c_device.
 * @bus: The bus this i2c_device belongs to.
 * @suspend: A method that puts the i2c_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the i2c_device into a normal mode.
 */

typedef struct i2c_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* i2c_device : i2c_device (i2c_device is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	device_driver_t	*	driver; 		/* the driver this device belongs to */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} i2c_device_t;

#define __hal_to_i2c_device(_obj)		(upcast(i2c_device_t,__class_I2C_Device,(_obj)))
#define __object_is_i2c_device(_obj)	(dynamic_cast(i2c_device_t,__class_I2C_Device,(_obj)) != NULL)

typedef struct __oca_i2c_device_construction_arguments {
	__oca_device_construction_arguments_t  dca;
} __oca_i2c_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_I2C_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline i2c_bus_t* i2c_bus_allocate
	(const void *const i2c_bus_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline i2c_bus_t* i2c_bus_initialize
	(void *const i2c_bus, const_string name, const void *const i2c_bus_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* i2c_bus_type_of  (const void *const i2c_bus);
static inline const_string i2c_bus_name (const void *const i2c_bus);
static inline const reference_counter_t* i2c_bus_refcounter (const void *const i2c_bus);
static inline const object* i2c_bus_parent (const void *const i2c_bus);
static inline void* i2c_bus_context_pointer (const void *const i2c_bus);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : i2c_bus_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new i2c bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new i2c bus object.
 * Return        : The newly created i2c bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline i2c_bus_t*
i2c_bus_allocate (const void *const i2c_bus_class, const_string name, const memory_allocator_t *const A,
						status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("i2c_bus_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		i2c_bus_class, name, A, status, parent, cookie);

	function_precondition ( i2c_bus_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_I2CBus, i2c_bus_class) );

	return new (i2c_bus_class, A, status, name, parent, cookie);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : i2c_bus_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a i2c bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new i2c bus object.
 * Return        : The newly created i2c bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline i2c_bus_t*
i2c_bus_initialize (void *const i2c_bus, const_string name, const void *const i2c_bus_class, status_t *const status OPTIONAL,
						  const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("i2c_bus=%p,name=%p,i2c_bus_class=%p,status=%p,parent=%p,cookie=%p",
		i2c_bus, name, i2c_bus_class, status, parent, cookie);

	function_precondition ( i2c_bus != NULL );
	function_precondition ( i2c_bus_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_I2CBus, i2c_bus_class) );

	return init (i2c_bus, i2c_bus_class, status, name, parent, cookie);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : i2c_bus_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a i2c bus object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @i2c_bus - The i2c_bus object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
i2c_bus_delete (void *const i2c_bus)
{
	debug_printf_function_trace("i2c_bus=%p", i2c_bus);
	object_delete(i2c_bus);
}

static inline const object*
i2c_bus_type_of (const void *const i2c_bus)
{
	return object_type_of(i2c_bus);
}

static inline const_string
i2c_bus_name (const void *const i2c_bus)
{
	return object_name(i2c_bus);
}

static inline const reference_counter_t*
i2c_bus_refcounter (const void *const i2c_bus)
{
	return object_reference_counter(i2c_bus);
}

static inline const object*
i2c_bus_parent (const void *const i2c_bus)
{
	return object_parent(i2c_bus);
}

static inline void*
i2c_bus_context_pointer (const void *const i2c_bus)
{
	return object_context_pointer(i2c_bus);
}

/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct i2c_device_t - the fundamental i2c_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the i2c_device
 * @lock: A lock to ensure exclusive access to the i2c_device.
 * @driver: The driver that controls this i2c_device.
 * @bus: The bus this i2c_device belongs to.
 * @suspend: A method that puts the i2c_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the i2c_device into a normal mode.
 */

typedef struct i2c_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* i2c_device : i2c_device (i2c_device is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */
} i2c_device_t;

/* ------------------------------------------------------------------------------------------------- */
extern const i2c_device_t *const __class_I2CDevice;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline i2c_device_t* i2c_device_allocate
	(const void *const i2c_device_class, const_string name, const memory_allocator_t *const A, status_t* status OPTIONAL,
	 const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline i2c_device_t* i2c_device_initialize
	(void *const i2c_device, const_string name, const void *const i2c_device_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object*					i2c_device_type_of			(const void *const i2c_device);
static inline const_string						i2c_device_name				(const void *const i2c_device);
static inline const reference_counter_t*	i2c_device_refcounter		(const void *const i2c_device);
static inline const object*					i2c_device_parent				(const void *const i2c_device);
static inline void*								i2c_device_context_pointer	(const void *const i2c_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline i2c_device_t*
i2c_device_allocate (const void *const i2c_device_class, const_string name, const memory_allocator_t *const A,
							status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("i2c_device_class=%p,name=%p,status=%p,A=%p,parent=%p,cookie=%p",
		i2c_device_class, name, status, A, parent, cookie);

	function_precondition ( i2c_device_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_I2CDevice, i2c_device_class) );

	return new (i2c_device_class, A, status, name, parent, cookie);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : i2c_device_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a I2C device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new I2C device object.
 * Return        : The newly created I2C device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline i2c_device_t*
i2c_device_initialize (void *const i2c_device, const_string name, const void *const i2c_device_class,
							  status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("i2c_device=%p,i2c_device_class=%p,name=%p,status=%p,parent=%p,cookie=%p",
		i2c_device, i2c_device_class, name, status, parent, cookie);

	function_precondition ( i2c_device != NULL );
	function_precondition ( i2c_device_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_I2CDevice, i2c_device_class) );

	return init (i2c_device, i2c_device_class, status, name, parent, cookie);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : i2c_device_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a I2C device object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @i2c_device - The i2c_device object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
i2c_device_delete (void *const i2c_device)
{
	debug_printf_function_trace("i2c_device=%p", i2c_device);
	object_delete(i2c_device);
}

static inline const object*
i2c_device_type_of (const void *const i2c_device)
{
	return object_type_of(i2c_device);
}

static inline const_string
i2c_device_name (const void *const i2c_device)
{
	return object_name(i2c_device);
}

static inline const reference_counter_t*
i2c_device_refcounter (const void *const i2c_device)
{
	return object_reference_counter(i2c_device);
}

static inline const object*
i2c_device_parent (const void *const i2c_device)
{
	return object_parent(i2c_device);
}

static inline void*
i2c_device_context_pointer (const void *const i2c_device)
{
	return object_context_pointer(i2c_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_BUS_I2C_H__ */
