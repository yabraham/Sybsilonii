
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    IO_memory_descriptor.h                                                          **
 **  Description: Header file for the HAL I/O memory and buffer memory descriptor.                **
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

#if !defined ( __SYBSILONII_HAL_PRIMITIVES_IO_MEMORY_DESCRIPTOR_H__ )
#define __SYBSILONII_HAL_PRIMITIVES_IO_MEMORY_DESCRIPTOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <system.h>
#include <error-handling/error.h>
#include <classes/resource.h>
#include <locks.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct IO_memory_descriptor IO_memory_descriptor_t;
typedef struct IO_buffer_memory_descriptor IO_buffer_memory_descriptor_t;

/*
 * struct IO_memory_descriptor_t - the HAL I/O memory descriptor structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the resource
 * @lock: A lock to ensure exclusive access to the resource.
 * @driver: The driver that controls this resource.
 * @bus: The bus this resource belongs to.
 * @suspend: A method that puts the resource into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the resource into a normal mode.
 */

typedef struct IO_memory_descriptor {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const resource_t _baseclass_;		/* IO_memory_descriptor : resource_t (IO_memory_descriptor is a resource) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	mutex_lock_t lock;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} IO_memory_descriptor_t;

#define __hal_to_memory_descriptor(_obj)		(upcast(IO_memory_descriptor_t,__class_IO_MemoryDescriptor,(_obj)))
#define __object_is_memory_descriptor(_obj)	(dynamic_cast(IO_memory_descriptor_t,__class_IO_MemoryDescriptor,(_obj)) != NULL)

typedef struct __oca_IO_memory_descriptor_construction_arguments {
	__oca_resource_construction_arguments_t	rca;
} __oca_IO_memory_descriptor_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const IO_memory_descriptor_t *const __class_IO_MemoryDescriptor;
/* ------------------------------------------------------------------------------------------------- */

/*
 * struct IO_buffer_memory_descriptor_t - the HAL I/O buffer memory descriptor structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the resource
 * @lock: A lock to ensure exclusive access to the resource.
 * @driver: The driver that controls this resource.
 * @bus: The bus this resource belongs to.
 * @suspend: A method that puts the resource into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the resource into a normal mode.
 */

typedef struct IO_buffer_memory_descriptor {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const IO_memory_descriptor_t _baseclass_;		/* IO_buffer_memory_descriptor : IO_memory_descriptor_t */
																/* (IO_buffer_memory_descriptor is an IO_memory_descriptor) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} IO_buffer_memory_descriptor_t;

#define __hal_to_buffer_memory_descriptor(_obj)		(upcast(IO_buffer_memory_descriptor_t,__class_IO_BufferMemoryDescriptor,(_obj)))
#define __object_is_buffer_memory_descriptor(_obj)	(dynamic_cast(IO_buffer_memory_descriptor_t,__class_IO_BufferMemoryDescriptor,(_obj)) != NULL)

typedef struct __oca_IO_buffer_memory_descriptor_construction_arguments {
	__oca_IO_memory_descriptor_construction_arguments_t	iomdca;
} __oca_IO_buffer_memory_descriptor_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const IO_buffer_memory_descriptor_t *const __class_IO_BufferMemoryDescriptor;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline IO_memory_descriptor_t* IO_memory_descriptor_allocate
	(const_string name, const memory_allocator_t *const A, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline IO_memory_descriptor_t* IO_memory_descriptor_initialize
	(void *const iomd, const_string name, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object*					IO_memory_descriptor_type_of				(const void *const iomd);
static inline const_string						IO_memory_descriptor_name					(const void *const iomd);
static inline const reference_counter_t*	IO_memory_descriptor_refcounter			(const void *const iomd);
static inline const object*					IO_memory_descriptor_parent				(const void *const iomd);
static inline void*								IO_memory_descriptor_context_pointer	(const void *const iomd);

static inline IO_buffer_memory_descriptor_t* IO_buffer_memory_descriptor_allocate
	(const_string name, const memory_allocator_t *const A, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline IO_buffer_memory_descriptor_t* IO_buffer_memory_descriptor_initialize
	(void *const iobmd, const_string name, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object*					IO_buffer_memory_descriptor_type_of				(const void *const iobmd);
static inline const_string						IO_buffer_memory_descriptor_name					(const void *const iobmd);
static inline const reference_counter_t*	IO_buffer_memory_descriptor_refcounter			(const void *const iobmd);
static inline const object*					IO_buffer_memory_descriptor_parent				(const void *const iobmd);
static inline void*								IO_buffer_memory_descriptor_context_pointer	(const void *const iobmd);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_memory_descriptor_allocate
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Create a new IO_memory_descriptor object and allocate required IO_memory_descriptors.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new IO_memory_descriptor object.
 * Return        : The newly created IO_memory_descriptor object or NULL in case of insufficient allocator's space.
 **********************************************************************************************************************/

static inline IO_memory_descriptor_t*
IO_memory_descriptor_allocate (const_string name, const memory_allocator_t *const A,
										 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,status=%p,parent=%p,cookie=%p", name, A, status, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_IO_memory_descriptor_construction_arguments_t iomdca = {
		.rca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (__class_IO_MemoryDescriptor, A, status, &iomdca);
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_memory_descriptor_initialize
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Initialize a IO_memory_descriptor object and allocate required IO_memory_descriptors.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new IO_memory_descriptor object.
 * Return        : The newly created IO_memory_descriptor object or NULL in case of insufficient allocator's space.
 **********************************************************************************************************************/

static inline IO_memory_descriptor_t*
IO_memory_descriptor_initialize (void *const iomd, const_string name,
											status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("iomd=%p,name=%p,status=%p,parent=%p,cookie=%p", iomd, name, status, parent, cookie);

	function_precondition ( iomd != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_IO_memory_descriptor_construction_arguments_t iomdca = {
		.rca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (iomd, __class_IO_MemoryDescriptor, status, &iomdca);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : IO_memory_descriptor_delete
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Destroy a IO_memory_descriptor object and release all associated resources back to the system.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @iomd - The IO_memory_descriptor object to delete.
 * Return        : None.
 *********************************************************************************************************************/

static inline void
IO_memory_descriptor_delete (void *const iomd)
{
	debug_printf_function_trace("iomd=%p", iomd);
	object_delete(iomd);
}

static inline const object*
IO_memory_descriptor_type_of (const void *const restrict iomd)
{
	return object_type_of(iomd);
}

static inline const_string
IO_memory_descriptor_name (const void *const restrict iomd)
{
	return object_name(iomd);
}

static inline const reference_counter_t*
IO_memory_descriptor_refcounter (const void *const restrict iomd)
{
	return object_reference_counter(iomd);
}

static inline const object*
IO_memory_descriptor_parent (const void *const restrict iomd)
{
	return object_parent(iomd);
}

static inline void*
IO_memory_descriptor_context_pointer (const void *const restrict iomd)
{
	return object_context_pointer(iomd);
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_buffer_memory_descriptor_allocate
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Create a new IO_buffer_memory_descriptor object and allocate required IO_buffer_memory_descriptors.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new IO_buffer_memory_descriptor object.
 * Return        : The newly created IO_buffer_memory_descriptor object or NULL in case of insufficient allocator's space.
 **********************************************************************************************************************/

static inline IO_buffer_memory_descriptor_t*
IO_buffer_memory_descriptor_allocate (const_string name, const memory_allocator_t *const A,
												  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,allocator=%p,status=%p,parent=%p,cookie=%p", name, A, status, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_IO_buffer_memory_descriptor_construction_arguments_t iobmdca = {
		.iomdca = {
			.rca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	return new (__class_IO_BufferMemoryDescriptor, A, status, &iobmdca);
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : IO_buffer_memory_descriptor_initialize
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Initialize a IO_buffer_memory_descriptor object and allocate required IO_buffer_memory_descriptors.
 * --------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new IO_buffer_memory_descriptor object.
 * Return        : The newly created IO_buffer_memory_descriptor object or NULL in case of insufficient allocator's space.
 **********************************************************************************************************************/

static inline IO_buffer_memory_descriptor_t*
IO_buffer_memory_descriptor_initialize (void *const iobmd, const_string name,
													 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("iobmd=%p,name=%p,status=%p,parent=%p,cookie=%p", iobmd, name, status, parent, cookie);

	function_precondition ( iobmd != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_IO_buffer_memory_descriptor_construction_arguments_t iobmdca = {
		.iomdca = {
			.rca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	return init (iobmd, __class_IO_BufferMemoryDescriptor, status, &iobmdca);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : IO_buffer_memory_descriptor_delete
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Destroy a IO_buffer_memory_descriptor object and release all associated resources back to the system.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @iobmd - The IO_buffer_memory_descriptor object to delete.
 * Return        : None.
 *********************************************************************************************************************/

static inline void
IO_buffer_memory_descriptor_delete (void *const iobmd)
{
	debug_printf_function_trace("iobmd=%p", iobmd);
	object_delete(iobmd);
}

static inline const object*
IO_buffer_memory_descriptor_type_of (const void *const restrict iobmd)
{
	return object_type_of(iobmd);
}

static inline const_string
IO_buffer_memory_descriptor_name (const void *const restrict iobmd)
{
	return object_name(iobmd);
}

static inline const reference_counter_t*
IO_buffer_memory_descriptor_refcounter (const void *const restrict iobmd)
{
	return object_reference_counter(iobmd);
}

static inline const object*
IO_buffer_memory_descriptor_parent (const void *const restrict iobmd)
{
	return object_parent(iobmd);
}

static inline void*
IO_buffer_memory_descriptor_context_pointer (const void *const restrict iobmd)
{
	return object_context_pointer(iobmd);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_PRIMITIVES_IO_MEMORY_DESCRIPTOR_H__ */
