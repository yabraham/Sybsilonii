
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    map.c                                                                           **
 **  Description: The implementation of the map container which is an associative array where     **
 **               each element is associated with a key.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   Map is an associative array (aka dictionary) and is an abstract data type composed of a     **
 **   collection of (key, value) tuples, such that each possible key appears at most once in the  **
 **   collection but can be associated with multiple values.                                      **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <library/containers/map.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* map_constructor	(void *const self, status_t *const status, va_list * vargs);
static void  map_destructor	(void *const self);

static void* map_container_insert	(associative_container_t *const C, void* key, void* e);
static void* map_container_remove	(associative_container_t *const C, void* key);

static map_t* map_init (map_t *const M, const __oca_map_container_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _AssociativeContainerAbstractClass_;

const associative_container_t _MapContainerClass_ = {
	._baseclass_ = {
		.name				= "map",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= map_constructor,
			.destruct	= map_destructor,
			.size			= sizeof(map_t),
			.alignment	= alignof(map_t),
			.base			= (type_descriptor_t*) &_AssociativeContainerAbstractClass_,
			.Type			= &_MapContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert = map_container_insert,
	.remove = map_container_remove,
};

const associative_container_t *const __class_MapContainer = &_MapContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static map_t*
map_init (map_t *const M, const __oca_map_container_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("M=%p,creation_arguments=%p", M, creation_arguments);

	function_precondition ( M != NULL );
	function_precondition ( creation_arguments != NULL );

	const associative_container_t *const C = __lib_to_associative_container(M);
	function_precondition ( C != NULL );

	map_key_comparator_fn_t key_comparator	= creation_arguments->key_comparator_fn;
	function_precondition ( key_comparator != NULL );

	debug_printf_trace("M=%p,name=%p,A=%p,key_comparator=%p", M, object_name(M), C->A, key_comparator);

	const memory_allocator_t *const A = C->A;

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	Bplus_tree_t *const tree = Bplus_tree_initialize(&M->Tree, object_name(M), A, key_comparator, false, M, NULL);

	if ( unlikely ( tree == NULL ) )
		return NULL;

	debug_printf_trace("the initial memory for map ‘%s’ (@%p) was successfully initialized with allocator ‘%s’ (@%p).",
							 object_name(M), M, memory_allocator_name(A), A);

	return M;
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
 * Function Name : map_constructor (map::constructor)
 * Description   : This is the constructor function for the container class map.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class map to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed map.
 *                 @parent - The parent of the constructed map or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the map.
 * Return        : A pointer to the newly initialized map container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed map, therefore the memory for the map (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
map_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	map_t *const self_map = self;

	const __oca_map_container_construction_arguments_t *const creation_arguments =
		(__oca_map_container_construction_arguments_t *) vargs;

	/* construction of the map's part of the object */
	return map_init (self_map, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : map_destructor (map::destructor)
 * Description   : This is the destructor function for the class map.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the map class to be destroyed.
 * Return        : A pointer to a constructed map (map whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
map_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	if ( unlikely ( self == NULL ) ) return;
	deinit(&static_cast(map_t*,self)->Tree);
}

static void *
map_container_insert (associative_container_t *const C, void* key, void* e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	map_t *const tree = static_cast(map_t*,C);
	return map_insert(tree, (void*)key, (void*)e);
}

static void *
map_container_remove (associative_container_t *const C, void* key)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	map_t *const tree = static_cast(map_t*,C);
	return map_remove(tree, (void*)key);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
