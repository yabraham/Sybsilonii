
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    clone.h                                                                         **
 **  Description: Cloning objects dervied from the object abstract class.                         **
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
#if !defined ( __SYBSILONII_OOC_CLONE_H__ )
#define __SYBSILONII_OOC_CLONE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <runtime-type-system.h>
#include <assertion.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void* object_clone (const void *const object);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void *
object_clone (const void *const object)
{
	debug_printf_function_trace("object=%p", object);

	function_precondition ( object != NULL );

	const type_descriptor_t *const tdp = static_cast(type_descriptor_t*,object);

	assert ( tdp != NULL );
	assert ( tdp->A != NULL );
	assert ( tdp->A->allocate != NULL );

	debug_printf_trace("cloning the object ‘%s’ of size %lu @ %p with allocator ‘%s’ (@%p)...",
		upcast(object_t,__class_Object,object)->name, tdp->size, object, memory_allocator_name(tdp->A), tdp->A);

	object_t *const cloned_object = tdp->A->allocate(tdp->A, tdp->size);

	if ( unlikely ( cloned_object == NULL ) )
		return NULL;

	debug_printf_trace("the object ‘%s’ (type ‘%s’ @ %p) at %p was successfully cloned at %p with allocator ‘%s’ (@%p).",
		upcast(object_t,__class_Object,object)->name, object_name(object_type_of(object)), object_type_of(object),
		object, cloned_object, memory_allocator_name(tdp->A), tdp->A);

	memcpy(cloned_object, object, tdp->size);

	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->construct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->destruct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->size >= tdp->size );
	function_postcondition ( static_cast(type_descriptor_t*,object)->Type != NULL );
	function_postcondition ( cloned_object->name != NULL );

	return cloned_object;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_OOC_CLONE_H__ */
