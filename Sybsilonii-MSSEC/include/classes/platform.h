
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    platform.h                                                                      **
 **  Description: This is the abstract base class of all other platform classes.                  **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_PLATFORM_H__ )
#define __SYBSILONII_HAL_CLASSES_PLATFORM_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/machine.h>
#include <classes/memory.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct platform platform_t;

/*
 * struct platform - the fundamental platform type structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct platform {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object_t _baseclass_;		/* platform : object (platform is an object) */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

} platform_t;

#define __hal_to_platform(_obj) 	(upcast(platform_t,__class_Platform,(_obj)))
#define __object_is_platform(_obj)	(dynamic_cast(object_t,__class_Platform,(_obj)) != NULL)

typedef struct __oca_platform_construction_arguments {
	__oca_object_construction_arguments_t	oca;	/* object constructor's arguments */
} __oca_platform_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const platform_t *const __class_Platform;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline platform_t* platform_allocate
	(const void *const platform_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline platform_t* platform_initialize
	(void *const platform, const_string name, const void *const platform_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* platform_type_of (const void *const platform);
static inline const_string platform_name (const void *const platform);
static inline const reference_counter_t* platform_refcounter (const void *const platform);
static inline const object* platform_parent (const void *const platform);
static inline void* platform_context_pointer (const void *const platform);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : platform_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new platform object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new platform object.
 * Return        : The newly created platform object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline platform_t*
platform_allocate (const void *const platform_class, const_string name, const memory_allocator_t *const A,
						 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("platform_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		platform_class, name, A, status, parent, cookie);

	function_precondition ( platform_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Platform, platform_class) );

	__oca_platform_construction_arguments_t pca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (platform_class, A, status, &pca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : platform_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a platform object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new platform object.
 * Return        : The newly created platform object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline platform_t*
platform_initialize (void *const platform, const_string name, const void *const platform_class,
							status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("platform=%p,name=%p,platform_class=%p,status=%p,parent=%p,cookie=%p",
		platform, name, platform_class, status, parent, cookie);

	function_precondition ( platform != NULL );
	function_precondition ( platform_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Platform, platform_class) );

	__oca_platform_construction_arguments_t pca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (platform, platform_class, status, &pca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : platform_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a platform object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @platform - The platform object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
platform_delete (void *const platform)
{
	debug_printf_function_trace("platform=%p", platform);
	object_delete(platform);
}

static inline const object*
platform_type_of (const void *const platform)
{
	return object_type_of(platform);
}

static inline const_string
platform_name (const void *const platform)
{
	return object_name(platform);
}

static inline const reference_counter_t*
platform_refcounter (const void *const platform)
{
	return object_reference_counter(platform);
}

static inline const object*
platform_parent (const void *const platform)
{
	return object_parent(platform);
}

static inline void*
platform_context_pointer (const void *const platform)
{
	return object_context_pointer(platform);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_PLATFORM_H__ */
