
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    container.h                                                                     **
 **  Description: This is the abstract base class of all other container classes.                 **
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
#if !defined ( __SYBSILONII_CONTAINER_H__ )
#define __SYBSILONII_CONTAINER_H__ __FILE__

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

typedef struct container container_t;

typedef struct container {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/* container : object (container is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	const memory_allocator_t	*	A;		/* the allocator for the container's elements */

	/* methods
	 * ------------------------------------------------------------------------------------- */
	const void*				(*const insert)	(container_t *const C, const void *const e);
	const void*				(*const remove)	(container_t *const C, const void *const e);
	const_string			(*const name)		(const container_t *const C);
	const_string			(*const rename)	(container_t *const C, const_string name);
	size_t					(*const size)		(const container_t *const C);
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	size_t					(*const capacity)	(const container_t *const C);
#endif

} container_t;

#define __lib_to_container(_obj)		(upcast(container_t,__class_abstract_Container,(_obj)))
#define __object_is_container(_obj)	(dynamic_cast(container_t,__class_abstract_Container,(_obj)) != NULL)

typedef struct __oca_container_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	const memory_allocator_t					*	memory_allocator;
} __oca_container_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_abstract_Container;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const object*			container_type_of		(const void *const container);
static inline const_string				container_name			(const void *const container);
static inline const memory_allocator_t*	container_allocator	(const void *const container);
static inline const reference_counter_t*	container_refcounter	(const void *const container);
static inline const object*	container_parent		(const void *const container);
static inline void*				container_context_pointer	(const void *const container);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const object*
container_type_of (const void *const container)
{
	return object_type_of(container);
}

static inline const_string
container_name (const void *const container)
{
	return object_name(container);
}

static inline const reference_counter_t*
container_refcounter (const void *const container)
{
	return object_reference_counter(container);
}

static inline const object*
container_parent (const void *const container)
{
	return object_parent(container);
}

static inline void*
container_context_pointer (const void *const container)
{
	return object_context_pointer(container);
}

static inline const memory_allocator_t *
container_allocator (const void *const container)
{
	function_precondition ( container != NULL );
	const container_t *const C = static_cast(container_t*,container);
	return C->A;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_CONTAINER_H__ */
