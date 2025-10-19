
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_objects_cache.c                                            **
 **  Description: This is the implementation of the objects pool allocator and cache.             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <system.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/mm_objects_cache.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description function prototypes (private) ░░░▒▒▓█  |                           //
 //  V                                                                  V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* objects_pool_cache_constructor (void * self, status_t * status, va_list * vargs);
static void objects_pool_cache_destructor (void * self);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _ObjectsPoolCacheClass_ = {
	.name				= "ObjectsPoolCacheClass",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= objects_pool_cache_constructor,
		.destruct	= objects_pool_cache_destructor,
		.size			= sizeof(objects_pool_cache_t),
		.alignment	= alignof(objects_pool_cache_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_ObjectsPoolCacheClass_,
	},
};

const object *const __class_ObjectsPoolCache = &_ObjectsPoolCacheClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t objects_pool_cache_init
	(objects_pool_cache_t* objpool, physical_memory_zone_t* physmemzone, const memory_allocator_t* A,
	 const object* type, unsigned int nr_objects);

static void objects_pool_cache_deinit (objects_pool_cache_t* objpool_cache);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Names : objects_pool_cache_init
 * ----------------------------------------------------------------------------------------------------------------------
 * Description    : Initialize the object pool @objpool_cache and allocates pages for it from the physical memory zone
 *                  associated with the object pool (@physmemzone).
 ************************************************************************************************************************/

static status_t
objects_pool_cache_init (objects_pool_cache_t *const objpool_cache, physical_memory_zone_t *const physmemzone, const memory_allocator_t *const A,
								 const object *const type, const unsigned int nr_objects)
{
	debug_printf_function_trace("objpool_cache=%p,physmemzone=%p,A=%p,type=%p,nr_objects=%u,", objpool_cache, physmemzone, A, type, nr_objects);

	function_precondition ( objpool_cache != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( type != NULL );

	debug_printf_trace("Initializing object pool ‘%s’ (%p): Type: ‘%s’ (%p) | nr_objects=%u...",
							 mm_objspoolcache_name(objpool_cache), objpool_cache, object_name(type), type, nr_objects);

	/* Set up a memory pool for the objects of @type. */
	status_t status =
		memory_pool_initialize(&objpool_cache->memory_pool, NULL, physmemzone, A,
									  object_name(type), object_size(type), object_alignment(type), nr_objects);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not initialize object pool ‘%s’ (%p) of type ‘%s’ (%p): %s",
								 mm_objspoolcache_name(objpool_cache), objpool_cache, object_name(type), type, _error_description(status));
		return status;
	}

	if ( nr_objects > 0 )
		status = memory_pool_prime(&objpool_cache->memory_pool, nr_objects);

#ifdef FUNCTION_TRACE
	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not initialize object pool ‘%s’ (%p) of type ‘%s’ (%p): %s",
								 mm_objspoolcache_name(objpool_cache), objpool_cache, object_name(type), type, _error_description(status));
	} else {
		debug_printf_trace("Object pool ‘%s’ (%p) - Type: ‘%s’ (%p) - has been initialized successfully.",
								 mm_objspoolcache_name(objpool_cache), objpool_cache, object_name(type), type);
	}
#endif /* FUNCTION_TRACE */

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_deinit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by objpool_cache_allocate, objpool_cache_zallocate
 *                 or objpool_cache_reallocate and return it back to the system, making it available to
 *                 other parts in the kernel.
 *******************************************************************************************************/

static void
objects_pool_cache_deinit (objects_pool_cache_t* objpool_cache)
{
	debug_printf_function_trace("objpool_cache=%p", objpool_cache);

	if ( unlikely ( objpool_cache == NULL ) )
		return;

	memory_pool_delete(&objpool_cache->memory_pool);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_constructor (objects_pool_cache_t::constructor)
 * Description   : This is the constructor function for the class objects_pool_cache_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the objects_pool_cache_t class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed objects_pool_cache.
 *                 @parent - The parent of the constructed objects_pool_cache or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the objects_pool_cache.
 * Return        : A pointer to the newly initialized objects_pool_cache.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed objects_pool_cache, therefore the memory for the objects_pool_cache (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
objects_pool_cache_constructor (void *const self, status_t *const statusp, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, statusp, vargs);

	function_precondition ( self != NULL );

	objects_pool_cache_t *const self_objects_pool_cache = self;

	const __oca_objects_pool_cache_construction_arguments_t *const opcca =
		(__oca_objects_pool_cache_construction_arguments_t *) vargs;

	physical_memory_zone_t *const physmemzone	= opcca->physical_memory_zone;
	const memory_allocator_t *const A			= opcca->memory_allocator;
	const object *const type						= opcca->object_type;
	const unsigned int nr_objects					= opcca->nr_objects;

	/* construction of the objects_pool_cache's part of the object */
	status_t status = objects_pool_cache_init (self_objects_pool_cache, physmemzone, A, type, nr_objects);

	if ( statusp != NULL )
		*statusp = status;

	return likely ( status == SUCCESS ) ? self_objects_pool_cache : NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_destructor (objects_pool_cache_t::destructor)
 * Description   : This is the destructor function for the class objects_pool_cache_t.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the objects_pool_cache class to be destroyed.
 *******************************************************************************************************/

static void
objects_pool_cache_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	function_precondition ( static_cast(object*,self) != &_ObjectsPoolCacheClass_ );

	objects_pool_cache_t *const objpool_cache = static_cast(objects_pool_cache_t*,self);
	objects_pool_cache_deinit (objpool_cache);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
