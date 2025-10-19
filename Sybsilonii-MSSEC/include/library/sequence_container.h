
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    sequence_container.h                                                            **
 **  Description: This is the abstract base class of all other sequence (unordered) container     **
 **               classes such as stacks and queues.                                              **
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
#if !defined ( __SYBSILONII_SEQUENCE_CONTAINER_H__ )
#define __SYBSILONII_SEQUENCE_CONTAINER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <assertion.h>
#include <utilities/function_macros.h>
#include <library/container.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct sequence_container {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */

	const object _baseclass_;		/* sequence_container : object (sequence_container is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	memory_allocator_t	*	A;		/* the allocator for the sequence_container's elements */
	/* methods
	 * ------------------------------------------------------------------------------------- */

	const void*				(*const insert)	(sequence_container_t *const C, const void *const e);
	const void*				(*const remove)	(sequence_container_t *const C);
	const_string			(*const name)		(const sequence_container_t *const C);
	const_string			(*const rename)	(sequence_container_t *const C, const_string name);
	size_t					(*const size)		(const sequence_container_t *const C);
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	size_t					(*const capacity)	(const sequence_container_t *const C);
#endif

} sequence_container_t;

#define __lib_to_sequence_container(_obj)		(upcast(sequence_container_t,__class_abstract_SequenceContainer,(_obj)))
#define __object_is_sequence_container(_obj)	(dynamic_cast(sequence_container_t,__class_abstract_SequenceContainer,(_obj)) != NULL)

typedef struct __oca_sequence_container_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	const memory_allocator_t	* memory_allocator;
} __oca_sequence_container_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object __class_abstract_SequenceContainer;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const object*			sequence_container_type_of		(const void *const sequence_container);
static inline const_string				sequence_container_name			(const void *const sequence_container);
static inline memory_allocator_t*	sequence_container_allocator	(const void *const sequence_container);
static inline const object*			sequence_container_parent		(const void *const sequence_container);
static inline void* 						sequence_container_context_pointer	(const void *const sequence_container);
static inline const reference_counter_t*	sequence_container_refcounter	(const void *const sequence_container);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const object*
sequence_container_type_of (const void *const sequence_container)
{
	return object_type_of(sequence_container);
}

static inline const_string
sequence_container_name (const void *const sequence_container)
{
	return object_name(sequence_container);
}

static inline const reference_counter_t*
sequence_container_refcounter (const void *const sequence_container)
{
	return object_reference_counter(sequence_container);
}

static inline const object*
sequence_container_parent (const void *const sequence_container)
{
	return object_parent(sequence_container);
}

static inline void*
sequence_container_context_pointer (const void *const sequence_container)
{
	return object_context_pointer(sequence_container);
}

static inline memory_allocator_t *
sequence_container_allocator (const void *const sequence_container)
{
	function_precondition ( sequence_container != NULL );
	const sequence_container_t *const C = static_cast(sequence_container_t*,sequence_container);
	return C->A;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SEQUENCE_CONTAINER_H__ */
