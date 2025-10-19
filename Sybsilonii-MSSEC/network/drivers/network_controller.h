
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    network_controller.h                                                            **
 **  Description: This is the abstract base class for network interface controllers (NICs) such   **
 **               as Ethernet and Token-Ring.                                                     **
 **                                                                                               **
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
#if !defined ( __SYBSILONII_HAL_DEVICE_NETWORK_CONTROLLER_H__ )
#define __SYBSILONII_HAL_DEVICE_NETWORK_CONTROLLER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct network_controller - the fundamental network_controller type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the network_controller
 * @lock: A lock to ensure exclusive access to the network_controller.
 * @driver: The driver that controls this network_controller.
 * @bus: The bus this network_controller belongs to.
 * @suspend: A method that puts the network_controller into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the network_controller into a normal mode.
 */

typedef struct network_controller {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * --------------------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* network_controller : device (network_controller is a device) */

	/* member variables
	 * --------------------------------------------------------------------------------------------------- */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * --------------------------------------------------------------------------------------------------- */
} network_controller_t;

#define __ooc_to_network_controller(_obj)	(upcast(network_controller_t,__class_NetworkController,(_obj)) != NULL)
#define __ooc_is_network_controller(_obj)	(dynamic_cast(network_controller_t,__class_NetworkController,(_obj)) != NULL)

typedef struct __oca_network_controller_construction_arguments {
	__oca_device_construction_arguments_t	dca;
} __oca_network_controller_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const network_controller_t *const __class_NetworkController;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline network_controller_t* network_controller_allocate
	(const void *const network_controller_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline network_controller_t* network_controller_initialize
	(void *const network_controller, const_string name, const void *const network_controller_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline network_controller_t* create_network_controller
	(const_string name, const void *const network_controller_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_network_controller (network_controller_t * network_controller);
extern network_controller_t* init_network_controller (network_controller_t *const network_controller);

static inline const object* network_controller_type_of (const void *const network_controller);
static inline const_string network_controller_name (const void *const network_controller);
static inline const reference_counter_t* network_controller_refcounter (const void *const network_controller);
static inline const object* network_controller_parent (const void *const network_controller);
static inline void* network_controller_context_pointer (const void *const network_controller);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline network_controller_t*
network_controller_allocate (const void *const network_controller_class, const_string name, const memory_allocator_t *const A,
									  status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_NetworkController, network_controller_class) );

	__oca_network_controller_construction_arguments_t ncca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (network_controller_class, A, status, &ncca);
}

static inline network_controller_t*
network_controller_initialize (void *const network_controller, const_string name, const void *const network_controller_class,
										 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_NetworkController, network_controller_class) );

	__oca_network_controller_construction_arguments_t ncca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (network_controller, network_controller_class, status, &ncca);
}

static inline network_controller_t*
create_network_controller (const_string name, const void *const network_controller_class, const memory_allocator_t *const A,
									status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return network_controller_allocate(name, network_controller_class, A, status, parent, cookie);
}

static inline void
delete_network_controller (network_controller_t * network_controller)
{
	object_delete(network_controller);
}

static inline const object*
network_controller_type_of (const void *const network_controller)
{
	return object_type_of(network_controller);
}

static inline const_string
network_controller_name (const void *const network_controller)
{
	return object_name(network_controller);
}

static inline const reference_counter_t*
network_controller_refcounter (const void *const network_controller)
{
	return object_reference_counter(network_controller);
}

static inline const object*
network_controller_parent (const void *const network_controller)
{
	return object_parent(network_controller);
}

static inline void*
network_controller_context_pointer (const void *const network_controller)
{
	return object_context_pointer(network_controller);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_NETWORK_CONTROLLER_H__ */
