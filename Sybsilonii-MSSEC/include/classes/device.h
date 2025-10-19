
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device.h                                                                        **
 **  Description: This is the abstract base class of all other device classes.                    **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_DEVICE_H__ )
#define __SYBSILONII_HAL_CLASSES_DEVICE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system.h>
#include <classes/device-driver.h>
#include <classes/interrupt.h>
#include <memory-management/address_spaces/device_address_space.h>
#include <synchronization.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct device device_t;
typedef struct device_driver device_driver_t;
typedef struct bus bus_t;

/*
 * struct device - the fundamental device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the device
 * @lock: A lock to ensure exclusive access to the device.
 * @driver: The driver that controls this device.
 * @bus: The bus this device belongs to.
 * @suspend: A method that puts the device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the device into a normal mode.
 */

typedef struct device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* device : object (device is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	device_address_space_t		dev_addrspace;		/* the memory-mapped registers space */
	device_driver_t			*	dev_driver;			/* the driver that allocated this device and controls it */
	bus_t							*	dev_bus;				/* the bus this device is attached to */

	/* system resources */
	interrupt_t						dev_interrupt;

	/* information and status
	 * ------------------------------------------------------------------------------------- */
	unsigned char	is_online		: 1;		/* is operational? */
	unsigned char	is_disabled		: 1;		/* is active by non-participating? */
	unsigned char	is_suspended	: 1;		/* is currently in low power mode? */

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const probe)			(device_t *const device);	/* probe the bus for this device */
	status_t			(*const add)			(device_t *const device);	/* manually add this device to the bus */
	status_t			(*const remove)		(device_t *const device);	/* remove the device from the bus */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const activate)		(device_t *const device);	/* activate (optionally powering on) the device */
	status_t			(*const shutdown)		(device_t *const device);	/* shut down (optionally powering off) the device */
	status_t			(*const suspend)		(device_t *const device);	/* put the device in low power mode (if possible) */
	status_t			(*const resume)		(device_t *const device);	/* restore original power mode */

} device_t;

#define __hal_to_device(_obj) (upcast(device_t,__class_Device,(_obj)))
#define __object_is_device(_obj)	(dynamic_cast(object_t,__class_Device,(_obj)) != NULL)

typedef struct __oca_device_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	mm_device_memory_segment_t					*	dev_mmio_segtab;
	unsigned int										dev_nr_mmio_segs;
} __oca_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline device_t * device_initialize
	(void *const device, const void* device_class, const_string name,
	 mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
	 status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline device_t * device_allocate
	(const void* device_class, const_string name, const memory_allocator_t* A,
	 mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
	 status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline const object* device_type_of (const void *const device);
static inline const_string device_name (const void *const device);
static inline const reference_counter_t*	device_refcounter (const void *const device);
static inline void* device_parent (const void *const device);
static inline void* device_context_pointer (const void *const device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new device object.
 * Return        : The newly created device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline device_t*
device_allocate (const void *const device_class, const_string name, const memory_allocator_t *const A,
					  mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
					  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("device_class=%p,name=%p,A=%p,dev_mmio_segtab[]=%p,dev_nr_mmio_segs=%u,status=%p,parent=%p,cookie=%p",
		device_class, name, A, dev_mmio_segtab, dev_nr_mmio_segs, status, parent, cookie);

	function_precondition ( device_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Device, device_class) );

	__oca_device_construction_arguments_t dca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.dev_mmio_segtab = dev_mmio_segtab,
		.dev_nr_mmio_segs = dev_nr_mmio_segs,
	};

	return new (device_class, A, status, &dca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new device object.
 * Return        : The newly created device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline device_t*
device_initialize (void *const device, const void *const device_class, const_string name,
						 mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
						 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("device=%p,device_class=%p,name=%p,dev_mmio_segtab[]=%p,dev_nr_mmio_segs=%u,status=%p,parent=%p,cookie=%p",
		device, device_class, name, dev_mmio_segtab, dev_nr_mmio_segs, status, parent, cookie);

	function_precondition ( device != NULL );
	function_precondition ( device_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Device, device_class) );

	__oca_device_construction_arguments_t dca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.dev_mmio_segtab = dev_mmio_segtab,
		.dev_nr_mmio_segs = dev_nr_mmio_segs,
	};

	return init (device, device_class, status, &dca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : device_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a device object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @device - The device object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
device_delete (void *const device)
{
	debug_printf_function_trace("device=%p", device);
	object_delete(device);
}

static inline const object*
device_type_of (const void *const device)
{
	return object_type_of(device);
}

static inline const_string
device_name (const void *const device)
{
	return object_name(device);
}

static inline const reference_counter_t*
device_refcounter (const void *const device)
{
	return object_reference_counter(device);
}

static inline void*
device_parent (const void *const device)
{
	return object_parent(device);
}

static inline void*
device_context_pointer (const void *const device)
{
	return object_context_pointer(device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_DEVICE_H__ */
