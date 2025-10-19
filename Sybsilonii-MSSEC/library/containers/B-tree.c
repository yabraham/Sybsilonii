
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    B-tree.c                                                                        **
 **  Description: This is the header for the implementation of a B-tree self-balancing tree data  **
 **               structure invented by Rudolf Bayer and Edward M. McCreight. The B-tree is very  **
 **               similar to the binary search tree but can have more than two child nodes.       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   See also :                                                                                  **
 **   - "Bayer, Rudolf; McCreight, E. (July 1970), Organization and Maintenance of Large          **
 **     Ordered Indices, Mathematical and Information Sciences Report No. 20, Boeing Scientific   **
 **     Research Laboratories."                                                                   **
 **   - "Bayer, Rudolf (1971), Binary B-Trees for Virtual Memory, Proceedings of 1971 ACM-        **
 **      SIGFIDET Workshop on Data Description, Access and Control, San Diego, California.        **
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

#include <assertion.h>
#include <library/containers/B-tree.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct B_tree_t B_tree_t;

typedef struct B_tree {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const associative_container_t	_baseclass_;	/* B_tree : associative_container (B_tree is an associative_container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	memory_allocator					A;							/* the memory allocator for the B_tree */
	B_tree_comparator_func_t 		key_comparator_fn;	/* the comparing callback */
	size_t								size;						/* the total number of elements in the B_tree */

} B_tree_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	B_tree_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		B_tree_destructor		(void *const self);

static const void*	B_tree_container_insert	(container_t *const C, const void *const e);
static const void*	B_tree_container_remove	(container_t *const C);
static const_string	B_tree_container_name	(const container_t *const C);
static const_string	B_tree_container_rename	(const container_t *const C, const_string name);
static size_t			B_tree_container_size	(const container_t *const C);

static inline B_tree* B_tree_init (B_tree *const T, const_string name, memory_allocator A, B_tree_comparator_func_t comparator);

#ifndef NDEBUG
static size_t B_tree_container_capacity (const container_t *const C);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const ordered_container_t _Ordered_Container_Type_;

const associative_container_t _B_Tree_Container_Type = {
	._baseclass_ = {
		.name				= "B-tree",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= B_tree_constructor,
			.destruct	= B_tree_destructor,
			.size			= sizeof(B_tree_t),
			.alignment	= alignof(B_tree_t),
			.base			= (type_descriptor_t*) &_AssociativeContainerAbstractClass_,
			.Type			= &_B_Tree_Container_Type,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= B_tree_container_insert,
	.remove				= B_tree_container_remove,
	.name					= B_tree_container_name,
	.rename				= B_tree_container_rename,
	.size					= B_tree_container_size,
#ifdef NDEBUG
	.capacity			= B_tree_container_capacity,
#endif
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern B_tree*
B_tree_allocate (const_string name, memory_allocator A, B_tree_comparator_func_t key_comparator)
{
	debug_printf_function_trace("name=%p,A=%p", name, A);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	return new (BTree_Container_T, A, name, NULL, NULL, A, key_comparator);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : B_tree_init
 * Description   : Initialize a newly allocated B_tree and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new B_tree.
 ******************************************************************************************/

static B_tree*
B_tree_init (B_tree *const T, const __oca_B_tree_container_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("T=%p,creation_arguments=%p", T, creation_arguments);

	function_precondition ( T != NULL );
	function_precondition ( creation_arguments != NULL );

	const memory_allocator_t *const A = static_cast(associative_container_t*,T)->A;

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	B_tree_key_compare_func_t	key_comparator_fn = creation_arguments->key_comparator_fn;
	bool								can_key_dups 		= creation_arguments->allow_key_duplicates;

	function_precondition ( key_comparator_fn != NULL );

	debug_printf_trace("the initial memory for B-tree ‘%s’ (@%p) was successfully allocated with allocator ‘%s’ (@%p).",
		B_tree_name(T), T, memory_allocator_name(A), A);

	T->key_comparator_fn = comparator;
	T->A = A;
	T->size = 0UL;

	return T;
}

extern void
B_tree_delete (B_tree *const T)
{
	debug_printf_function_trace("T=%p", T);
	delete(T);
}

extern const_string
B_tree_name (const B_tree *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	const object_t *const B_tree_object = static_cast(object_t*,T);
	return object_name(B_tree_object);
}

extern size_t
B_tree_size (const B_tree *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	return T->size;
}

extern bool
B_tree_is_empty (const B_tree *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	return unlikely ( T->size == 0 ) ? true : false;
}

extern const_string
B_tree_rename (B_tree *const T, const_string name)
{
	debug_printf_function_trace("T=%p,name=%p", T, name);

	function_precondition ( T != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const B_tree_object = static_cast(object*,T);
	return object_rename(B_tree_object, name);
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
 * Function Name : B_tree_constructor (B_tree::constructor)
 * Description   : This is the constructor function for the container class B_tree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class B_tree to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed B_tree.
 *                 @parent - The parent of the constructed B_tree or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the B_tree.
 * Return        : A pointer to the newly initialized B_tree container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed B_tree, therefore the memory for the B_tree (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
B_tree_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	assert ( A != NULL );
	assert ( A->allocate != NULL );
	assert ( key_comparator != NULL );

	B_tree *const self_B_tree = self;

	const __oca_B_tree_container_construction_arguments_t *const creation_arguments =
		(__oca_B_tree_container_construction_arguments_t *) vargs;

	/* construction of the B_tree's part of the object */
	return B_tree_init (self_B_tree, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_destructor (B_tree::destructor)
 * Description   : This is the destructor function for the class B_tree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the B_tree class to be destroyed.
 * Return        : A pointer to a constructed B_tree (B_tree whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
B_tree_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

static const void*
B_tree_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	return NULL;
}

static const void*
B_tree_container_remove (container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
B_tree_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
B_tree_container_rename (const container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	return NULL;
}

static size_t
B_tree_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}

#ifndef NDEBUG
static size_t
B_tree_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
