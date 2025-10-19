
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_objects_cache.h                                            **
 **  Description: This is the header file of the objects pool allocator and cache.                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_OBJECTS_CACHE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_OBJECTS_CACHE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <system/configuration.h>
#include <memory-management/mm_memory_pool_allocator.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __objspools_cache_Alignment
#	ifndef CACHE_LINE_SIZE
#		error Either define the memory pools cache alignment (__objspools_cache_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __objspools_cache_Alignment alignas(CACHE_LINE_SIZE)
#endif /* __objspools_cache_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct physical_memory_zone physical_memory_zone_t;

typedef struct objects_pool_cache_descriptor {
	const char						*	opd_label;				/* textual name of the object pool */
	const void						*	opd_type;				/* the type of objects stored in the pool */
	const memory_allocator_t	*	opd_mem_allocator;	/* memory allocator to satisfies requests for the metadata */
	unsigned int						opd_count;				/* number of initial objects */
} objects_pool_cache_descriptor_t;

#define mm_objpoolcache_desc_label(objpooldesc)					((objpool_desc)->opd_label)
#define mm_objpoolcache_desc_type(objpooldesc)					((objpool_desc)->opd_type)
#define mm_objpoolcache_desc_params_count(objpooldesc)		((objpool_desc)->opd_count)

typedef struct objects_pool_cache {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __objspools_cache_Alignment	_baseclass_;		/* objects_pool_cache : object (objects_pool_cache is an object) */

   /* attributes and traits
	 * ------------------------------------------------------------------------------------- */

	physical_memory_zone_t	*	physmemzone;	/* The associated physical memory zone */
	memory_pool_t					memory_pool;

} objects_pool_cache_t;

#define __mm_to_objects_pool_cache(_obj) (upcast(objects_pool_cache_t,__class_ObjectsPoolCache,(_obj)))
#define __mm_is_objects_pool_cache(_obj) (dynamic_cast(objects_pool_cache_t,__class_ObjectsPoolCache,(_obj)) != NULL)

/*
 * structure ‘__oca_objects_pool_cache_construction_arguments’ -
 *   Arguments passed to the memory scheduler's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_objects_pool_cache_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	physical_memory_zone_t						*	physical_memory_zone;
	const memory_allocator_t					*	memory_allocator;
	const void										*	object_type;
	unsigned int										nr_objects;
} __oca_objects_pool_cache_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_ObjectsPoolCache;
/* --------------------------------------------------------------------------------------------------- */

#define mm_objspoolcache_name(objpool_cache)						(object_name(objpool_cache))
#define mm_objspoolcache_freelist_full(objpool_cache)			((objpool_cache)->mpfl_Slabs_full)
#define mm_objspoolcache_freelist_partial(objpool_cache)		((objpool_cache)->mpfl_Slabs_partial)
#define mm_objspoolcache_freelist_empty(objpool_cache)		((objpool_cache)->mpfl_Slabs_empty)
#define mm_objspoolcache_freepointer(objpool_cache)			((objpool_cache)->free_object_pointer)
#define mm_objspoolcache_nr_objects(objpool_cache)				((objpool_cache)->nr_objects)
#define mm_objspoolcache_nr_min_objects(objpool_cache)		((objpool_cache)->nr_min_objects)
#define mm_objspoolcache_memory_pool(objpool_cache)			((objpool_cache)->memory_pool)
#define mm_objspoolcache_physmemzone(objpool_cache)			((objpool_cache)->physmemzone)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : objects_pool_cache_initialize
 * Description   : Initialize a memory pool @objpool_cache named @name with allocation unit of @element_size
 *                 with at least @nr_min_elements free elements at all times to keep.
 **************************************************************************************************************/

static inline status_t objects_pool_cache_initialize
	(objects_pool_cache_t* objpool_cache, physical_memory_zone_t* physmemzone, const memory_allocator_t* A,
	 const char* name, const void* type, unsigned int nr_objects);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : objects_pool_cache_delete
 * Description   : Destroy a memory pool @objpool_cache and release all associated resources back to the system.
 *****************************************************************************************************************/

static inline void objects_pool_cache_delete (objects_pool_cache_t* objpool_cache);
static inline void objects_pool_cache_deinitialize (objects_pool_cache_t* objpool_cache);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : objects_pool_cache_prime
 * Description   : Prime the memory pool @objpool_cachee by allocating its memory pools for @nr_elements
 *                 elements in the anticipation for future allocation requestes and thus reduce the
 *                 latency that occur during initial set up of the cache when allocations are first
 *                 requested.
 ***********************************************************************************************************/

static inline status_t objects_pool_cache_prime (objects_pool_cache_t* objpool_cache, unsigned long nr_elements);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_drain
 * Description   : Drain the memory pool by releasing all the empty freelist's slabs back to the
 *                 physical memory zone associated with the memory pool @objpool_cache.
 *******************************************************************************************************/

static inline status_t objects_pool_cache_drain (objects_pool_cache_t* objpool_cache);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate an object from the given object pool @objpool_cache.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @type - The type of the object to allocate.
 * Return        : A pointer to the newly allocate object or NULL if the request could not be satisfied
 *******************************************************************************************************/

static inline void* objects_pool_cache_allocate (objects_pool_cache_t* objpool_cache);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_allocate_bulk
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several objects from the objects pool @objpool_cache.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @elems_vec - An array that will receive the objects allocated from the pool.
 *                 @nr        - The number of object to allocate.
 * Return        : An array of objects pointers pointing to the allocated objects or NULL if the request
 *                 could not be satisfied
 *******************************************************************************************************/

static inline unsigned long objects_pool_cache_allocate_bulk (objects_pool_cache_t* objpool_cache, void ** elems_vec, unsigned long nr);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : objects_pool_cache_allocate_contiguous
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Allocate several objects from the objects pool @objpool_cache that adjacent to each other
 *                 (in other words form a contiguous block of memory).
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @nr - The number of objects to allocate (total size = sizeof(objpool_cache->type) * nr)
 * Return        : A pointer to the newly allocate object or NULL if the request could not be satisfied
 *************************************************************************************************************/

static inline void* objects_pool_cache_allocate_contiguous (objects_pool_cache_t* objpool_cache, unsigned long nr);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : objects_pool_cache_free
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Release the object previously allocated by the `objects_pool_cache_allocate' or the
 *                 `objects_pool_cache_reallocate' functions and return it back to the system, making it
 *                 available to other parts in the kernel.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @obj - The object to be released back to the system.
 * Return        : None.
 * ----------------------------------------------------------------------------------------------------------
 * Notes         :
 ************************************************************************************************************/

static inline void objects_pool_cache_free (objects_pool_cache_t* objpool_cache, void* obj);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
objects_pool_cache_initialize (objects_pool_cache_t *const objpool_cache, physical_memory_zone_t *const physmemzone,
										 const memory_allocator_t *const A, const char *const name, const void *const type,
										 const unsigned int nr_objects)
{
	debug_printf_function_trace("objpool_cache=%p,physmemzone=%p,name=%p,type=%p,nr_objects=%u",
										 objpool_cache, physmemzone, name, type, nr_objects);

	function_precondition ( objpool_cache != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( type != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_objects_pool_cache_construction_arguments_t opcca = {
		.oca = {
			.name = name,
			.parent = physmemzone,
			.cookie = NULL,
		},
		.physical_memory_zone = physmemzone,
		.memory_allocator		 = A,
		.object_type			 = type,
		.nr_objects				 = nr_objects,
	};

	return likely ( init (objpool_cache, __class_ObjectsPoolCache, &status, &opcca) != NULL ) ? SUCCESS : status;
}

static inline void
objects_pool_cache_delete ( objects_pool_cache_t *const objpool_cache )
{
	debug_printf_function_trace("objpool_cache=%p", objpool_cache);
	delete(objpool_cache);
}

static inline void
objects_pool_cache_deinitialize ( objects_pool_cache_t *const objpool_cache )
{
	debug_printf_function_trace("objpool_cache=%p", objpool_cache);
	deinit(objpool_cache);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_prime
 * -----------------------------------------------------------------------------------------------------
 * Description   : Prime the memory pool @objpool_cachee by allocating its memory pools for @nr_elements
 *                 elements in the anticipation for future allocation requestes and thus reduce the
 *                 latency that occur during initial set up of the cache when allocations are first
 *                 requested.
 *******************************************************************************************************/

static inline status_t
objects_pool_cache_prime ( objects_pool_cache_t* objpool_cache, unsigned long nr_elements )
{
	debug_printf_function_trace("objpool_cache=%p,nr_elements=%lu", objpool_cache, nr_elements);
	function_precondition ( objpool_cache != NULL );
	return memory_pool_prime(&objpool_cache->memory_pool, nr_elements);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_drain
 * -----------------------------------------------------------------------------------------------------
 * Description   : Drain the memory pool by releasing all the empty freelist's slabs back to the
 *                 physical memory zone associated with the memory pool @objpool_cache.
 *******************************************************************************************************/

static inline status_t
objects_pool_cache_drain ( objects_pool_cache_t* objpool_cache )
{
	debug_printf_function_trace("objpool_cache=%p", objpool_cache);
	function_precondition ( objpool_cache != NULL );
	return memory_pool_drain(&objpool_cache->memory_pool);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : objects_pool_cache_allocate
 * ------------------------------------------------------------------------------------------------------
 * Description   : Allocate an object from the given object pool @objpool_cache.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @type - The type of the object to allocate.
 * Return        : A pointer to the newly allocate object or NULL if the request could not be satisfied
 ********************************************************************************************************/

static inline void*
objects_pool_cache_allocate (objects_pool_cache_t* objpool_cache)
{
	debug_printf_function_trace("objpool_cache=%p", objpool_cache);
	function_precondition ( objpool_cache != NULL );
	return memory_pool_allocate(&objpool_cache->memory_pool);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : objects_pool_cache_allocate_bulk
 * ------------------------------------------------------------------------------------------------------
 * Description   : Allocate several objects from the objects pool @objpool_cache.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @elems_vec - An array that will receive the objects allocated from the pool.
 *                 @nr        - The number of object to allocate.
 * Return        : An array of objects pointers pointing to the allocated objects or NULL if the request
 *                 could not be satisfied
 ********************************************************************************************************/

static inline unsigned long
objects_pool_cache_allocate_bulk (objects_pool_cache_t* objpool_cache, void ** elems_vec, unsigned long nr)
{
	debug_printf_function_trace("objpool_cache=%p,elems_vec=%p,nr=%lu", objpool_cache, elems_vec, nr);
	function_precondition ( objpool_cache != NULL );
	return memory_pool_allocate_bulk(&objpool_cache->memory_pool, elems_vec, nr);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : objects_pool_cache_allocate_contiguous
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate several objects from the objects pool @objpool_cache that adjacent to each other
 *                 (in other words form a contiguous block of memory).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @nr - The number of objects to allocate (total size = sizeof(objpool_cache->type) * nr)
 * Return        : A pointer to the newly allocate object or NULL if the request could not be satisfied
 *******************************************************************************************************/

static inline void*
objects_pool_cache_allocate_contiguous (objects_pool_cache_t* objpool_cache, unsigned long nr)
{
	debug_printf_function_trace("objpool_cache=%p,nr=%lu", objpool_cache, nr);
	function_precondition ( objpool_cache != NULL );
	return memory_pool_allocate_contiguous(&objpool_cache->memory_pool, nr);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : objects_pool_cache_free
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Release the object previously allocated by the `objects_pool_cache_allocate' or the
 *                 `objects_pool_cache_reallocate' functions and return it back to the system, making it
 *                 available to other parts in the kernel.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @obj - The object to be released back to the system.
 * Return        : None.
 * -------------------------------------------------------------------------------------------------------------
 * Notes         :
 ***************************************************************************************************************/

static inline void
objects_pool_cache_free (objects_pool_cache_t* objpool_cache, void* obj)
{
	debug_printf_function_trace("objpool_cache=%p,obj=%p", objpool_cache, obj);
	function_precondition ( objpool_cache != NULL );
	memory_pool_free(&objpool_cache->memory_pool, obj);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_OBJECTS_CACHE_H__ */
