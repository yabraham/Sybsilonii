
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory.h                                                                        **
 **  Description: This is the abstract base class of all other memory device classes.             **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_MEMORY_H__ )
#define __SYBSILONII_HAL_CLASSES_MEMORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <cache.h>
#include <classes/device.h>
#include <memory-management/mm_physical_memory_map.h>
#include <assertion.h>

/* ------------------------------------------------------------------------------------------------- */

#ifndef __mm_memory_class_Alignment
#	ifndef __cacheline_aligned
#		error Either define the CPU object class alignment (__mm_memory_class_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mm_memory_class_Alignment	__cacheline_aligned
#endif /* __mm_memory_class_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct memory memory_t;
typedef struct physical_memory_zone physical_memory_zone_t;

/*
 * struct memory_t - the fundamental memory_device type structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct memory {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object_t __mm_memory_class_Alignment _baseclass_;		/* memory : object (memory is an object) */


	/* information and status
	 * ------------------------------------------------------------------------------------- */

	size_t								size;							/* Total size in bytes */
	Physical_MemoryMap_table_t	*	physmemmap;					/* The physical memory map of the system */
	unsigned long						nr_physmemmap_entries;	/* The number of entries pointed to by @physmemmap */
	physical_memory_zone_t		*	physmemzones;				/* The physical memory zones created over this memory */
	unsigned long						nr_physmemzones;			/* The number of zones pointed to by @physmemzones */

} memory_t;

#define __hal_to_memory(_obj) 	(upcast(memory_t,__class_Memory,(_obj)))
#define __object_is_memory(_obj)	(dynamic_cast(object_t,__class_Memory,(_obj)) != NULL)

typedef struct __oca_memory_construction_arguments {
	__oca_object_construction_arguments_t	oca;	/* object constructor's arguments */
} __oca_memory_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const memory_t *const __class_Memory;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline memory_t* memory_class_allocate
	(const void *const memory_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline memory_t* memory_class_initialize
	(void *const memory, const_string name, const void *const memory_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* memory_class_type_of (const void *const memory);
static inline const_string memory_class_name (const void *const memory);
static inline const reference_counter_t* memory_class_refcounter (const void *const memory);
static inline const object* memory_class_parent (const void *const memory);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_class_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new memory object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new memory object.
 * Return        : The newly created memory object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline memory_t*
memory_class_allocate (const void *const memory_class, const_string name, const memory_allocator_t *const A,
							  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("memory_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		memory_class, name, A, status, parent, cookie);

	function_precondition ( memory_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Memory, memory_class) );

	__oca_memory_construction_arguments_t mca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (memory_class, A, status, &mca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_class_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a memory object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new memory object.
 * Return        : The newly created memory object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline memory_t*
memory_class_initialize (void *const memory, const_string name, const void *const memory_class,
								 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("memory=%p,name=%p,memory_class=%p,status=%p,parent=%p,cookie=%p",
		memory, name, memory_class, status, parent, cookie);

	function_precondition ( memory != NULL );
	function_precondition ( memory_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Memory, memory_class) );

	__oca_memory_construction_arguments_t mca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (memory, memory_class, status, &mca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memory_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a memory object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @memory - The memory object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
memory_class_delete (void *const memory)
{
	debug_printf_function_trace("memory=%p", memory);
	object_delete(memory);
}

static inline const object*
memory_class_type_of (const void *const memory)
{
	return object_type_of(memory);
}

static inline const_string
memory_class_name (const void *const memory)
{
	return object_name(memory);
}

static inline const reference_counter_t*
memory_class_refcounter (const void *const memory)
{
	return object_reference_counter(memory);
}

static inline const object*
memory_class_parent (const void *const memory)
{
	return object_parent(memory);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_MEMORY_H__ */
