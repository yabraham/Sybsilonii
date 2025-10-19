
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    object.h                                                                        **
 **  Description: This is the abstract base class of all other object classes.                    **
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
#if !defined ( __SYBSILONII_OOC_OBJECT_H__ )
#define __SYBSILONII_OOC_OBJECT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <runtime-type-system/type_descriptor.h>
#include <runtime-type-system/initializers.h>
#include <reference_counter.h>
#include <types/string.h>
#include <string.h>
#include <assertion.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct object object_t;
typedef struct object object;

/*
 * struct object - the fundamental object class
 * -------------------------------------------------------------------------------------------------
 * @_: The type descriptor for the object defining its methods (e.g. constructor and destructor).
 * @name: The name of the object.
 * @reference_counter: The number of active references to the object.
 * @parent: The parent object (optional).
 * @cookie: An optional implementation-specific pointer to a user-defined data.
 *
 */

typedef struct object {

	/* type descriptor (fixed) must be the first member in the struct, i.e. at offset 0.
	 * ------------------------------------------------------------------------------------- */
	const type_descriptor_t _baseclass_;		/* object : type_descriptor (object is a type descriptor) */

	/* dynamically-linked methods
	 * ------------------------------------------------------------------------------------- */
	status_t	(*const initiate)	 (void* self);	/* called if object is the leaf of an object construction call tree */
	status_t	(*const terminate) (void* self);	/* called if object is the leaf of an object destruction call tree */

	/* object's state
	 * ------------------------------------------------------------------------------------- */
	const_string				name;
	reference_counter_t		reference_counter;
	void /*(object)*/		*	parent;

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	void						*	cookie;

} object_t;

#define __ooc_to_object(_obj)	(upcast(object_t,__class_Object,(_obj)) != NULL)
#define __ooc_is_object(_obj)	(dynamic_cast(object_t,__class_Object,(_obj)) != NULL)

typedef struct __oca_object_construction_arguments {
	const_string		name;
	void				*	parent;
	void				*	cookie;
} __oca_object_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __class_Object;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void object_delete (void *const object);

static inline const void* 	object_type_of (const void *const object);
static inline const char* 	object_typename_of (const void *const object);
static inline const_string	object_name (const void *const object);

static inline reference_counter_t* object_reference_counter (const void *const object);
static inline void object_reference_counter_init (const void *const object);

static inline unsigned long object_increment_reference_counter (void *const object);
static inline unsigned long object_decrement_reference_counter (void *const object);

static inline unsigned long reference_object (void *const object);
static inline unsigned long release_object (void *const object);

static inline void* object_parent (const void *const object);
static inline void* object_cookie (const void *const object);
#define object_context_pointer(obj)	object_cookie(obj)

extern status_t initiate (void *const object);
extern status_t terminate (void *const object);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void *
object_initialize (void *const _obj, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("obj=%p,name=%p,parent=%p,cookie=%p", _obj, name, parent, cookie);

	function_precondition ( _obj != NULL );
	function_precondition ( name != NULL );

	extern const object _Object_Type_;

	memset(_obj, 0, sizeof(_Object_Type_));
	memcpy(_obj, &_Object_Type_, sizeof(_Object_Type_));

	object* obj = _obj;

	obj->name = name;
	obj->parent = parent;
	obj->cookie = cookie;

	return obj;
}

static inline void
object_delete (void *const object)
{
	debug_printf_function_trace("object=%p", object);
	if ( unlikely ( object == NULL ) ) return;
	if ( unlikely ( object_decrement_reference_counter(object) >= 1 ) ) return;
	delete(object);
}

static inline const void *
object_type_of (const void *const object)
{
	function_precondition ( object != NULL );
	const type_descriptor_t *const tdp = (type_descriptor_t *) object;
	return tdp->Type;
}

static inline const char *
object_typename_of (const void *const object)
{
	function_precondition ( object != NULL );
	const type_descriptor_t *const tdp = (type_descriptor_t *) object;
	const object_t *const obj = (object_t *) tdp->Type;
	function_precondition ( obj != NULL );
	return obj->name;
}

static inline size_t
object_size (const void *const object)
{
	function_precondition ( object != NULL );
	const type_descriptor_t *const tdp = (type_descriptor_t *) object;
	return tdp->size;
}

static inline size_t
object_alignment (const void *const object)
{
	function_precondition ( object != NULL );
	const type_descriptor_t *const tdp = (type_descriptor_t *) object;
	return tdp->alignment;
}

static inline const_string
object_name (const void *const object)
{
	function_precondition ( object != NULL );
	const object_t *const obj = static_cast(object_t *, object);
	return obj->name;
}

static inline const_string
object_rename (void *const object, const_string name)
{
	function_precondition ( object != NULL );
	function_precondition ( name != NULL );
	function_precondition ( *name != '\0' );

	object_t *const obj = static_cast(object_t *, object);

	return obj->name = name;
}

static inline reference_counter_t *
object_reference_counter (const void *const object)
{
	function_precondition ( object != NULL );
	object_t *const obj = static_cast(object_t *, object);
	return &obj->reference_counter;
}

static inline void
object_reference_counter_init (const void *const object)
{
	function_precondition ( object != NULL );
	object_t *const obj = static_cast(object_t *, object);
	reference_counter_init(&obj->reference_counter);
}

static inline unsigned long
object_increment_reference_counter (void *const object)
{
	function_precondition ( object != NULL );
	object_t *const obj = static_cast(object_t *, object);
	return reference_counter_increment(&obj->reference_counter);
}

static inline unsigned long
object_decrement_reference_counter (void *const object)
{
	function_precondition ( object != NULL );
	object_t *const obj = static_cast(object_t *, object);
	return reference_counter_decrement(&obj->reference_counter);
}


static inline unsigned long
reference_object (void *const object)
{
	return object_increment_reference_counter(object);
}

static inline unsigned long
release_object (void *const object)
{
	return object_decrement_reference_counter(object);
}

static inline void *
object_parent (const void *const object)
{
	function_precondition ( object != NULL );
	const object_t *const obj = static_cast(object_t *, object);
	return obj->parent;
}

static inline void *
object_reparenting (void *const object, void *const new_parent OPTIONAL)
{
	function_precondition ( object != NULL );
	object_t *const obj = static_cast(object_t *, object);
	return obj->parent = new_parent;
}

static inline void *
object_cookie (const void *const object)
{
	function_precondition ( object != NULL );
	const object_t *const obj = static_cast(object_t *, object);
	return obj->cookie;
}

#include <memory-management/mm_memory_allocator.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_OOC_OBJECT_H__ */
