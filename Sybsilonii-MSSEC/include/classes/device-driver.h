
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device-driver.h                                                                 **
 **  Description: Device representation and handling.                                             **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_HAL_CLASSES_DEVICE_DRIVER_H__ )
#define __SYBSILONII_HAL_CLASSES_DEVICE_DRIVER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <error-handling/error.h>
#include <memory_allocator.h>
#include <runtime-type-system.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct device_driver device_driver_t;
typedef struct device device_t;
typedef struct bus bus_t;

/*
 * struct device_driver - the fundamental device driver representation structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the device
 * @lock: A lock to ensure exclusive access to the device.
 * @bus: The bus this device belongs to.
 * @suspend: A method that puts the device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the device into a normal mode.
 */

typedef struct device_driver {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* device_driver : object (device_driver is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	bus_t		*	bus;

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	status_t		(*const probe)			(device_driver_t *const device_driver);
	status_t		(*const remove)		(device_driver_t *const device_driver);

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t		(*const activate)		(device_driver_t *const device_driver);
	status_t		(*const shutdown)		(device_driver_t *const device_driver);
	status_t		(*const suspend)		(device_driver_t *const device_driver);
	status_t		(*const resume)		(device_driver_t *const device_driver);

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */
	void		*	cookie;

} device_driver_t;

#define __hal_to_device_driver(_obj) 		(upcast(device_driver_t,__class_DeviceDriver,(_obj)))
#define __object_is_device_driver(_obj)	(dynamic_cast(object_t,__class_DeviceDriver,(_obj)) != NULL)

typedef struct __oca_device_driver_construction_arguments {
	__oca_object_construction_arguments_t	oca;
} __oca_device_driver_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_driver_t *const __class_DeviceDriver;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline device_driver_t* device_driver_allocate
	(const void *const device_driver_class, const_string name, const memory_allocator_t *const A,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline device_driver_t* device_driver_initialize
	(void *const device_driver, const_string name, const void *const device_driver_class,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* device_driver_type_of (const void *const device_driver);
static inline const_string device_driver_name (const void *const device_driver);
static inline const reference_counter_t* device_driver_refcounter (const void *const device_driver);
static inline const object* device_driver_parent (const void *const device_driver);
static inline void* device_driver_context_pointer (const void *const device_driver);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_driver_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new device_driver object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new device_driver object.
 * Return        : The newly created device_driver object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline device_driver_t*
device_driver_allocate (const void *const device_driver_class, const_string name, const memory_allocator_t *const A,
								void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("device_driver_class=%p,name=%p,A=%p,parent=%p,cookie=%p",
		device_driver_class, name, A, parent, cookie);

	function_precondition ( device_driver_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_DeviceDriver, device_driver_class) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_device_driver_construction_arguments_t ddca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	device_driver_t *const driver = new (device_driver_class, A, &status, &ddca);

	return ( likely ( status == SUCCESS ) ) ? driver : _MkError(driver);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_driver_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a device_driver object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new device_driver object.
 * Return        : The newly created device_driver object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline device_driver_t*
device_driver_initialize (void *const device_driver, const_string name, const void *const device_driver_class,
								  void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("device_driver=%p,device_driver_class=%p,name=%p,parent=%p,cookie=%p",
		device_driver, name, device_driver_class, parent, cookie);

	function_precondition ( device_driver != NULL );
	function_precondition ( device_driver_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_DeviceDriver, device_driver_class) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_device_driver_construction_arguments_t ddca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	device_driver_t *const driver = init (device_driver, device_driver_class, &status, &ddca);

	return ( likely ( status == SUCCESS ) ) ? driver : _MkError(driver);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_driver_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a device_driver object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @device_driver - The device_driver object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
device_driver_delete (void *const device_driver)
{
	debug_printf_function_trace("device_driver=%p", device_driver);
	object_delete(device_driver);
}

static inline const object*
device_driver_type_of (const void *const device_driver)
{
	return object_type_of(device_driver);
}

static inline const_string
device_driver_name (const void *const device_driver)
{
	return object_name(device_driver);
}

static inline const reference_counter_t*
device_driver_refcounter (const void *const device_driver)
{
	return object_reference_counter(device_driver);
}

static inline const object*
device_driver_parent (const void *const device_driver)
{
	return object_parent(device_driver);
}

static inline void*
device_driver_context_pointer (const void *const device_driver)
{
	return object_context_pointer(device_driver);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_DEVICE_DRIVER_H__ */
