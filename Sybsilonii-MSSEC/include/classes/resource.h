
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    resource.h                                                                      **
 **  Description: This is the abstract base class of all other resource classes.                  **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_RESOURCE_H__ )
#define __SYBSILONII_HAL_CLASSES_RESOURCE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <error-handling/error.h>
#include <assertion.h>
#include <runtime-type-system.h>
#include <locks.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct resource resource_t;

/*
 * struct resource_t - the fundamental resource type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the resource
 * @lock: A lock to ensure exclusive access to the resource.
 * @driver: The driver that controls this resource.
 * @bus: The bus this resource belongs to.
 * @suspend: A method that puts the resource into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the resource into a normal mode.
 */

typedef struct resource {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* resource : object (resource is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	mutex_lock_t			lock;

	/* information and status
	 * ------------------------------------------------------------------------------------- */
	resource_t			*	siblings, * childs;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const activate)			(resource_t *const resource);
	status_t			(*const shutdown)			(resource_t *const resource);
	status_t			(*const suspend)			(resource_t *const resource);
	status_t			(*const resume)			(resource_t *const resource);

} resource_t;

#define __hal_to_resource(_obj) 		(upcast(resource_t,__class_Resource,(_obj)))
#define __object_is_resource(_obj)	(dynamic_cast(object_t,__class_Resource,(_obj)) != NULL)

typedef struct __oca_resource_construction_arguments {
	__oca_object_construction_arguments_t	oca;	/* object constructor's arguments */
} __oca_resource_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const resource_t *const __class_Resource;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline resource_t* resource_allocate
	(const_string name, const void *const resource_class, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline resource_t* resource_initialize
	(void *const resource, const_string name, const void *const resource_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object*	resource_type_of	(const void *const resource);
static inline const_string		resource_name		(const void *const resource);
static inline const reference_counter_t*	resource_refcounter		(const void *const resource);
static inline const object*	resource_parent		(const void *const resource);
static inline void*				resource_context_pointer	(const void *const resource);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resource_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new resource object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new resource object.
 * Return        : The newly created resource object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline resource_t*
resource_allocate (const_string name, const void *const resource_class, const memory_allocator_t *const A,
						 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("resource_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		resource_class, name, A, status, parent, cookie);

	function_precondition ( resource_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Resource, resource_class) );

	__oca_resource_construction_arguments_t rca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (resource_class, A, status, &rca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resource_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a resource object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new resource object.
 * Return        : The newly created resource object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline resource_t*
resource_initialize (void *const resource, const_string name, const void *const resource_class,
							status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("resource=%p,name=%p,resource_class=%p,status=%p,parent=%p,cookie=%p",
		resource, name, resource_class, status, parent, cookie);

	function_precondition ( resource != NULL );
	function_precondition ( resource_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Resource, resource_class) );

	__oca_resource_construction_arguments_t rca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (resource, resource_class, status, &rca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resource_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a resource object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @resource - The resource object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
resource_delete (void *const resource)
{
	debug_printf_function_trace("resource=%p", resource);
	object_delete(resource);
}

static inline const object*
resource_type_of (const void *const restrict resource)
{
	return object_type_of(resource);
}

static inline const_string
resource_name (const void *const restrict resource)
{
	return object_name(resource);
}

static inline const reference_counter_t*
resource_refcounter (const void *const restrict resource)
{
	return object_reference_counter(resource);
}

static inline const object*
resource_parent (const void *const restrict resource)
{
	return object_parent(resource);
}

static inline void*
resource_context_pointer (const void *const restrict resource)
{
	return object_context_pointer(resource);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_RESOURCE_H__ */
