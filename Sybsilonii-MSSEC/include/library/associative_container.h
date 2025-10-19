
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    associative_container.h                                                         **
 **  Description: This is the abstract base class of all other associative (ordered) container    **
 **               classes such as BSTs.                                                           **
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
#if !defined ( __SYBSILONII_ASSOCIATIVE_CONTAINER_H__ )
#define __SYBSILONII_ASSOCIATIVE_CONTAINER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <runtime-type-system.h>
#include <utilities/function_macros.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct associative_container associative_container_t;

typedef struct associative_container {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */

	const object _baseclass_;		/* associative_container : object (associative_container is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	const memory_allocator_t	*	A;		/* the allocator for the associative_container's elements */

	/* methods
	 * ------------------------------------------------------------------------------------- */

	void *					(*const insert)	(associative_container_t* C, void* key, void* e);
	void *					(*const remove)	(associative_container_t* C, void* key);
	const_string			(*const name)		(const associative_container_t* C);
	const_string			(*const rename)	(associative_container_t* C, const_string name);
	size_t					(*const size)		(const associative_container_t* C);
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	size_t					(*const capacity)	(const associative_container_t* C);
#endif

} associative_container_t;

#define __lib_to_associative_container(_obj)		(upcast(associative_container_t,__class_abstract_AssociativeContainer,(_obj)))
#define __object_is_associative_container(_obj)	(dynamic_cast(associative_container_t,__class_abstract_AssociativeContainer,(_obj)) != NULL)

typedef struct __oca_associative_container_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	const memory_allocator_t					*	memory_allocator;
} __oca_associative_container_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_abstract_AssociativeContainer;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void*	associative_container_insert (associative_container_t* C, void* key, void* element);
static inline void*	associative_container_remove (associative_container_t* C, void* key);

static inline const object*			associative_container_type_of		(const void* associative_container);
static inline const_string				associative_container_name			(const void* associative_container);
static inline const memory_allocator_t*	associative_container_allocator	(const void* associative_container);
static inline const reference_counter_t*	associative_container_refcounter	(const void* associative_container);
static inline const object*	associative_container_parent		(const void* associative_container);
static inline void* 				associative_container_context_pointer	(const void* associative_container);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void *
associative_container_insert (associative_container_t* C, void* key, void* element)
{
	function_precondition ( C != NULL );
	function_precondition ( upcast(associative_container_t,__class_abstract_AssociativeContainer,C) != NULL );
	function_precondition ( C->insert != NULL );
	return C->insert(C, key, element);
}

static inline void *
associative_container_remove (associative_container_t* C, void* key)
{
	function_precondition ( C != NULL );
	function_precondition ( upcast(associative_container_t,__class_abstract_AssociativeContainer,C) != NULL );
	function_precondition ( C->remove != NULL );
	return C->remove(C, key);
}

static inline const object*
associative_container_type_of (const void *const associative_container)
{
	return object_type_of(associative_container);
}

static inline const_string
associative_container_name (const void *const associative_container)
{
	return object_name(associative_container);
}

static inline const reference_counter_t*
associative_container_refcounter (const void *const associative_container)
{
	return object_reference_counter(associative_container);
}

static inline const object*
associative_container_parent (const void *const associative_container)
{
	return object_parent(associative_container);
}

static inline void*
associative_container_context_pointer (const void *const associative_container)
{
	return object_context_pointer(associative_container);
}

static inline const memory_allocator_t *
associative_container_allocator (const void *const associative_container)
{
	function_precondition ( associative_container != NULL );
	const associative_container_t *const C = static_cast(associative_container_t*,associative_container);
	return C->A;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ASSOCIATIVE_CONTAINER_H__ */
