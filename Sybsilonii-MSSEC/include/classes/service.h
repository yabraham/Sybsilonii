
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    service.h                                                                       **
 **  Description: This is the abstract base class of all other service classes.                   **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_SERVICE_H__ )
#define __SYBSILONII_HAL_CLASSES_SERVICE_H__ __FILE__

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

typedef struct service service_t;

/*
 * struct service_t - the fundamental service type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the service
 * @lock: A lock to ensure exclusive access to the service.
 * @driver: The driver that controls this service.
 * @bus: The bus this service belongs to.
 * @suspend: A method that puts the service into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the service into a normal mode.
 */

typedef struct service {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* service : object (service is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t			(*const activate)			(service_t *const service);
	status_t			(*const shutdown)			(service_t *const service);
	status_t			(*const suspend)			(service_t *const service);
	status_t			(*const resume)			(service_t *const service);

} service_t;

#define __hal_to_service(_obj) 		(upcast(service_t,__class_Service,(_obj)))
#define __object_is_service(_obj)	(dynamic_cast(object_t,__class_Service,(_obj)) != NULL)

typedef struct service_config service_config_t;

typedef struct __oca_service_construction_arguments {
	__oca_object_construction_arguments_t		oca;	/* object constructor's arguments */
	const service_config_t 						*	config;
} __oca_service_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const service_t *const __class_Service;
/* ------------------------------------------------------------------------------------------------- */

typedef struct service_config {
	__oca_object_construction_arguments_t	oca;
} service_config_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline service_t* service_allocate
	(const void *const service_class, const_string name, const memory_allocator_t *const A, const service_config_t* config OPTIONAL,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline service_t* service_initialize
	(void* service, const void *const service_class, const_string name, const service_config_t* config OPTIONAL,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object*	service_type_of	(const void *const service);
static inline const_string		service_name		(const void *const service);
static inline const reference_counter_t*	service_refcounter		(const void *const service);
static inline const object*	service_parent		(const void *const service);
static inline void*				service_context_pointer	(const void *const service);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : service_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new service object and allocate required services.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new service object.
 * Return        : The newly created service object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline service_t*
service_allocate (const void *const service_class, const_string name, const memory_allocator_t *const A, const service_config_t *const config,
					   void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("service_class=%p,name=%p,A=%p,config=%p,parent=%p,cookie=%p",
										 service_class, name, A, config, parent, cookie);

	function_precondition ( service_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Service, service_class) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_service_construction_arguments_t sca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.config = config,
	};

	return new (service_class, A, &status, &sca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : service_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a service object and allocate required services.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new service object.
 * Return        : The newly created service object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline service_t*
service_initialize (void *const service, const void *const service_class, const_string name, const service_config_t *const config,
						  void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("service=%p,service_class=%p,name=%p,config=%p,parent=%p,cookie=%p",
										 service, service_class, name, config, parent, cookie);

	function_precondition ( service != NULL );
	function_precondition ( service_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Service, service_class) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_service_construction_arguments_t sca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.config = config,
	};

	return init (service, service_class, &status, &sca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : service_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a service object and release all associated services back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @service - The service object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
service_delete (void *const service)
{
	debug_printf_function_trace("service=%p", service);
	object_delete(service);
}

static inline const object*
service_type_of (const void *const service)
{
	return object_type_of(service);
}

static inline const_string
service_name (const void *const service)
{
	return object_name(service);
}

static inline const reference_counter_t*
service_refcounter (const void *const service)
{
	return object_reference_counter(service);
}

static inline const object*
service_parent (const void *const service)
{
	return object_parent(service);
}

static inline void*
service_context_pointer (const void *const service)
{
	return object_context_pointer(service);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_SERVICE_H__ */
