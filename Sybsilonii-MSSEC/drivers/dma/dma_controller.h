
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dma_controller.h                                                                **
 **  Description: This is the dma_controller abstract data type.                                  **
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
#if !defined ( __SYBSILONII_HAL_DEVICE_DMA_CONTROLLER_H__ )
#define __SYBSILONII_HAL_DEVICE_DMA_CONTROLLER_H__ __FILE__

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

typedef struct dma_controller dma_controller_t;
typedef struct device_driver device_driver_t;
typedef struct device device_t;
typedef struct bus bus_t;

/*
 * struct dma_controller - the fundamental dma_controller type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the dma_controller
 * @lock: A lock to ensure exclusive access to the dma_controller.
 * @driver: The driver that controls this dma_controller.
 * @bus: The bus this dma_controller belongs to.
 * @suspend: A method that puts the dma_controller into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the dma_controller into a normal mode.
 */

typedef struct dma_controller {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* dma_controller : device (dma_controller is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;		/* the allocator for devices attached to the dma_controller */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	device_driver_t	*	driver;	/* the driver handling the dma_controller */
	device_t				*	device;	/* the device this dma_controller belongs to */

	unsigned long			vec_num;	/* the dma_controller vector number */
	size_t					counter;	/* the number of times the dma_controller was triggered */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	dma_controller_t*			(*const probe)		(device_t *const device);
	dma_controller_t*			(*const add)		(dma_controller_t *const dma_controller, const device_t *const device);
	dma_controller_t*			(*const remove)	(dma_controller_t *const dma_controller, const device_t *const device);

	/* Masking (disable) and unmasking (enable) of the dma_controller */
	status_t			(*const mask)		(dma_controller_t *const dma_controller);
	status_t			(*const unmask)	(dma_controller_t *const dma_controller);

} dma_controller_t;

/* ------------------------------------------------------------------------------------------------- */
extern const dma_controller_t *const __class_DMAController;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline dma_controller_t* dma_controller_allocate
	(const void *const dma_controller_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline dma_controller_t* dma_controller_initialize
	(void *const dma_controller, const_string name, const void *const dma_controller_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline dma_controller_t* create_dma_controller
	(const_string name, const void *const dma_controller_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_dma_controller (dma_controller_t * dma_controller);
extern dma_controller_t* init_dma_controller (dma_controller_t *const dma_controller);

static inline const object* dma_controller_type_of (const void *const dma_controller);
static inline const_string dma_controller_name (const void *const dma_controller);
static inline const reference_counter_t* dma_controller_refcounter (const void *const dma_controller);
static inline const object* dma_controller_parent (const void *const dma_controller);
static inline void* dma_controller_context_pointer (const void *const dma_controller);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline dma_controller_t*
dma_controller_allocate (const void *const dma_controller_class, const_string name, const memory_allocator_t *const A,
								 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_DMAController, dma_controller_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return new (dma_controller_class, A, status, &oca);
}

static inline dma_controller_t*
dma_controller_initialize (void *const dma_controller, const_string name, const void *const dma_controller_class,
									status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_DMAController, dma_controller_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return init (dma_controller, dma_controller_class, status, &oca);
}

static inline dma_controller_t*
create_dma_controller (const_string name, const void *const dma_controller_class, const memory_allocator_t *const A,
							  status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return dma_controller_allocate(name, dma_controller_class, A, status, parent, cookie);
}

static inline void
delete_dma_controller (dma_controller_t * dma)
{
	object_delete(dma);
}

static inline const object*
dma_controller_type_of (const void *const dma_controller)
{
	return object_type_of(dma_controller);
}

static inline const_string
dma_controller_name (const void *const dma_controller)
{
	return object_name(dma_controller);
}

static inline const reference_counter_t*
dma_controller_refcounter (const void *const dma_controller)
{
	return object_reference_counter(dma_controller);
}

static inline const object*
dma_controller_parent (const void *const dma_controller)
{
	return object_parent(dma_controller);
}

static inline void*
dma_controller_context_pointer (const void *const dma_controller)
{
	return object_context_pointer(dma_controller);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_DMA_CONTROLLER_H__ */
