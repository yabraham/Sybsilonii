
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    IO_operation_descriptor.h                                                       **
 **  Description: Header file for the HAL I/O operation descriptor.                               **
 **                                                                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  I/O operation descriptor is a handler describing an active on-going I/O activity.            **
 **  The I/O operation descriptor is shared between participating device drivers that are membe-  **
 **  -rs of a driver stack of a specific I/O operation.                                           **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_HAL_PRIMITIVES_IO_OPERATION_DESCRIPTOR_H__ )
#define __SYBSILONII_HAL_PRIMITIVES_IO_OPERATION_DESCRIPTOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <runtime-type-system.h>
#include <primitives/IO_memory_descriptor.h>
#include <error-handling/error.h>
#include <assertion.h>
#include <locks.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct IO_operation_descriptor IO_operation_descriptor_t;

/*
 * struct IO_operation_descriptor_t - the HAL IO operation descriptor structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the resource
 * @lock: A lock to ensure exclusive access to the resource.
 * @driver: The driver that controls this resource.
 * @bus: The bus this resource belongs to.
 * @suspend: A method that puts the resource into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the resource into a normal mode.
 */

typedef struct IO_operation_descriptor {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object_t _baseclass_;		/* IO_operation_descriptor : object (IO_operation_descriptor is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	mutex_lock_t			lock;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const shutdown)			(IO_operation_descriptor_t *const iood);
	status_t			(*const suspend)			(IO_operation_descriptor_t *const iood);
	status_t			(*const resume)			(IO_operation_descriptor_t *const iood);

} IO_operation_descriptor_t;

typedef struct __oca_IO_operation_descriptor_construction_arguments {
	__oca_resource_construction_arguments_t	rca;
} __oca_IO_operation_descriptor_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const IO_operation_descriptor_t *const __class_IO_Operation_Descriptor;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline IO_operation_descriptor_t* IO_operation_descriptor_allocate
	(const_string name, const void *const iood_class, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline IO_operation_descriptor_t* IO_operation_descriptor_initialize
	(void *const iood, const_string name, const void *const iood_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object*					IO_operation_descriptor_type_of				(const void *const iood);
static inline const_string						IO_operation_descriptor_name					(const void *const iood);
static inline const reference_counter_t*	IO_operation_descriptor_refcounter			(const void *const iood);
static inline const object*					IO_operation_descriptor_parent				(const void *const iood);
static inline void*								IO_operation_descriptor_context_pointer	(const void *const iood);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_operation_descriptor_allocate
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Create a new IO_operation_descriptor object and allocate required IO_operation_descriptors.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new IO_operation_descriptor object.
 * Return        : The newly created IO_operation_descriptor object or NULL in case of insufficient allocator's space.
 **********************************************************************************************************************/

static inline IO_operation_descriptor_t*
IO_operation_descriptor_allocate (const_string name, const void *const iood_class, const memory_allocator_t *const A,
											 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("iood_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		iood_class, name, A, status, parent, cookie);

	function_precondition ( iood_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_IO_Operation_Descriptor, iood_class) );

	__oca_IO_operation_descriptor_construction_arguments_t ioodca = {
		.rca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (iood_class, A, status, &ioodca);
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_operation_descriptor_initialize
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Initialize a IO_operation_descriptor object and allocate required IO_operation_descriptors.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new IO_operation_descriptor object.
 * Return        : The newly created IO_operation_descriptor object or NULL in case of insufficient allocator's space.
 **********************************************************************************************************************/

static inline IO_operation_descriptor_t*
IO_operation_descriptor_initialize (void *const iood, const_string name, const void *const iood_class,
												status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("iood=%p,name=%p,iood_class=%p,status=%p,parent=%p,cookie=%p",
		iood, name, iood_class, status, parent, cookie);

	function_precondition ( iood != NULL );
	function_precondition ( iood_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_IO_Operation_Descriptor, iood_class) );

	__oca_IO_operation_descriptor_construction_arguments_t ioodca = {
		.rca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (iood, iood_class, status, &ioodca);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : IO_operation_descriptor_delete
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Destroy a IO_operation_descriptor object and release all associated resources back to the system.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @iood - The IO_operation_descriptor object to delete.
 * Return        : None.
 *********************************************************************************************************************/

static inline void
IO_operation_descriptor_delete (void *const iood)
{
	debug_printf_function_trace("iood=%p", iood);
	object_delete(iood);
}

static inline const object*
IO_operation_descriptor_type_of (const void *const restrict iood)
{
	return object_type_of(iood);
}

static inline const_string
IO_operation_descriptor_name (const void *const restrict iood)
{
	return object_name(iood);
}

static inline const reference_counter_t*
IO_operation_descriptor_refcounter (const void *const restrict iood)
{
	return object_reference_counter(iood);
}

static inline const object*
IO_operation_descriptor_parent (const void *const restrict iood)
{
	return object_parent(iood);
}

static inline void*
IO_operation_descriptor_context_pointer (const void *const restrict iood)
{
	return object_context_pointer(iood);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_PRIMITIVES_IO_OPERATION_DESCRIPTOR_H__ */
