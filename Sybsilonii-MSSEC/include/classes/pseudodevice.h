
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pseudodevice.h                                                                  **
 **  Description: This is the abstract base class of all other pseudo_device classes.             **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_PSEUDODEVICE_H__ )
#define __SYBSILONII_HAL_CLASSES_PSEUDODEVICE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system.h>
#include <classes/device-driver.h>
#include <synchronization.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct pseudo_device pseudo_device_t;
typedef struct device_driver device_driver_t;
typedef struct bus bus_t;

/*
 * struct pseudo_device - the fundamental pseudo_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the pseudo_device
 * @lock: A lock to ensure exclusive access to the pseudo_device.
 * @driver: The driver that controls this pseudo_device.
 * @bus: The bus this pseudo_device belongs to.
 * @suspend: A method that puts the pseudo_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the pseudo_device into a normal mode.
 */

typedef struct pseudo_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* pseudo_device : object (pseudo_device is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	device_driver_t	*	driver;		/* the driver that allocated this device and controls it (the hardware) */
	bus_t					*	bus;			/* the bus this device is attached to */

	/* information and status
	 * ------------------------------------------------------------------------------------- */
	bool				is_online		: 1;		/* is available? */
	bool				is_disabled		: 1;		/* active by non-participating? */

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const add)				(device_t *const device);	/* manually add this device to the bus */
	status_t			(*const remove)			(device_t *const device);	/* remove the device from the bus */

} pseudo_device_t;

#define __hal_to_pseudodevice(_obj) 	(upcast(pseudo_device_t,__class_Pseudodevice,(_obj)))
#define __object_is_pseudodevice(_obj)	(dynamic_cast(object_t,__class_Pseudodevice,(_obj)) != NULL)

typedef struct __oca_pseudo_device_construction_arguments {
	__oca_object_construction_arguments_t	oca;	/* object constructor's arguments */
} __oca_pseudo_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const pseudo_device_t *const __class_Pseudodevice;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline pseudo_device_t* pseudo_device_allocate
	(const void *const pseudo_device_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline pseudo_device_t* pseudo_device_initialize
	(void *const pseudo_device, const_string name, const void *const pseudo_device_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* pseudo_device_type_of (const void *const pseudo_device);
static inline const_string pseudo_device_name (const void *const pseudo_device);
static inline const reference_counter_t* pseudo_device_refcounter (const void *const pseudo_device);
static inline const object* pseudo_device_parent (const void *const pseudo_device);
static inline void* pseudo_device_context_pointer (const void *const pseudo_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : pseudo_device_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new pseudo_device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new pseudo_device object.
 * Return        : The newly created pseudo_device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline pseudo_device_t*
pseudo_device_allocate (const void *const pseudo_device_class, const_string name, const memory_allocator_t *const A,
							  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("pseudo_device_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		pseudo_device_class, name, A, status, parent, cookie);

	function_precondition ( pseudo_device_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Pseudodevice, pseudo_device_class) );

	__oca_pseudo_device_construction_arguments_t pdca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (pseudo_device_class, A, status, &pdca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : pseudo_device_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pseudo_device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new pseudo_device object.
 * Return        : The newly created pseudo_device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline pseudo_device_t*
pseudo_device_initialize (void *const pseudo_device, const_string name, const void *const pseudo_device_class,
								 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("pseudo_device=%p,name=%p,pseudo_device_class=%p,status=%p,parent=%p,cookie=%p",
		pseudo_device, name, pseudo_device_class, status, parent, cookie);

	function_precondition ( pseudo_device != NULL );
	function_precondition ( pseudo_device_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Pseudodevice, pseudo_device_class) );

	__oca_pseudo_device_construction_arguments_t pdca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (pseudo_device, pseudo_device_class, status, &pdca);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : pseudo_device_delete
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Destroy a pseudo_device object and release all associated resources back to the system.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @pseudo_device - The pseudo_device object to delete.
 * Return        : None.
 ***********************************************************************************************************/

static inline void
pseudo_device_delete (void *const pseudo_device)
{
	debug_printf_function_trace("pseudo_device=%p", pseudo_device);
	object_delete(pseudo_device);
}

static inline const object*
pseudo_device_type_of (const void *const pseudo_device)
{
	return object_type_of(pseudo_device);
}

static inline const_string
pseudo_device_name (const void *const pseudo_device)
{
	return object_name(pseudo_device);
}

static inline const reference_counter_t*
pseudo_device_refcounter (const void *const pseudo_device)
{
	return object_reference_counter(pseudo_device);
}

static inline const object*
pseudo_device_parent (const void *const pseudo_device)
{
	return object_parent(pseudo_device);
}

static inline void*
pseudo_device_context_pointer (const void *const pseudo_device)
{
	return object_context_pointer(pseudo_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_PSEUDODEVICE_H__ */
