
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cryptography_controller.h                                                       **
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
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS CRYPTOGRAPHYION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_HAL_DEVICE_CRYPTOGRAPHY_CONTROLLER_H__ )
#define __SYBSILONII_HAL_DEVICE_CRYPTOGRAPHY_CONTROLLER_H__ __FILE__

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
 * struct cryptography_controller - the fundamental cryptography_controller type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the cryptography_controller
 * @lock: A lock to ensure exclusive access to the cryptography_controller.
 * @driver: The driver that controls this cryptography_controller.
 * @bus: The bus this cryptography_controller belongs to.
 * @suspend: A method that puts the cryptography_controller into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the cryptography_controller into a normal mode.
 */

typedef struct cryptography_controller {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * --------------------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* cryptography_controller : device (cryptography_controller is a device) */

	/* member variables
	 * --------------------------------------------------------------------------------------------------- */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * --------------------------------------------------------------------------------------------------- */
} cryptography_controller_t;

/* ------------------------------------------------------------------------------------------------- */
extern const cryptography_controller_t *const __class_CryptographyControllerAbstact;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline cryptography_controller_t* cryptography_controller_allocate
	(const void *const cryptography_controller_class, const_string name, const memory_allocator_t* A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline cryptography_controller_t* cryptography_controller_initialize
	(void *const cryptography_controller, const_string name, const void *const cryptography_controller_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline cryptography_controller_t* create_cryptography_controller
	(const_string name, const void *const cryptography_controller_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_cryptography_controller (cryptography_controller_t * bridge);
extern cryptography_controller_t* init_cryptography_controller (cryptography_controller_t *const cryptography_controller);

static inline const object* cryptography_controller_type_of (const void *const cryptography_controller);
static inline const_string cryptography_controller_name (const void *const cryptography_controller);
static inline const reference_counter_t* cryptography_controller_refcounter (const void *const cryptography_controller);
static inline const object* cryptography_controller_parent (const void *const cryptography_controller);
static inline void* cryptography_controller_context_pointer (const void *const cryptography_controller);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline cryptography_controller_t*
cryptography_controller_allocate (const void *const cryptography_controller_class, const_string name, const memory_allocator_t *const A,
											 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_CryptographyControllerAbstact, cryptography_controller_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return new (cryptography_controller_class, A, status, &oca);
}

static inline cryptography_controller_t*
cryptography_controller_initialize (void *const cryptography_controller, const_string name, const void *const cryptography_controller_class,
												status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_CryptographyControllerAbstact, cryptography_controller_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return init (cryptography_controller, cryptography_controller_class, status, &oca);
}

static inline cryptography_controller_t*
create_cryptography_controller (const_string name, const void *const cryptography_controller_class, const memory_allocator_t *const A,
										  status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return cryptography_controller_allocate(name, cryptography_controller_class, A, status, parent, cookie);
}

static inline void
delete_cryptography_controller (cryptography_controller_t * cryptodev)
{
	object_delete(cryptodev);
}

static inline const object*
cryptography_controller_type_of (const void *const cryptography_controller)
{
	return object_type_of(cryptography_controller);
}

static inline const_string
cryptography_controller_name (const void *const cryptography_controller)
{
	return object_name(cryptography_controller);
}

static inline const reference_counter_t*
cryptography_controller_refcounter (const void *const cryptography_controller)
{
	return object_reference_counter(cryptography_controller);
}

static inline const object*
cryptography_controller_parent (const void *const cryptography_controller)
{
	return object_parent(cryptography_controller);
}

static inline void*
cryptography_controller_context_pointer (const void *const cryptography_controller)
{
	return object_context_pointer(cryptography_controller);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_CRYPTOGRAPHY_CONTROLLER_H__ */
