
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    multimap.h                                                                      **
 **  Description: This is the header file of the multimap data structure.                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   Multimap is an associative array (aka dictionary) and is an abstract data type composed of  **
 **   a collection of (key, value) tuples, such that each possible key appears at most once in    **
 **   the collection but can be associated with multiple values.                                  **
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
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBPLUS_TREEITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
**  Complexity /  Average   Worst case
** ---------------------------------------------------------
**  Space         O(n)      O(n)
**  Search        O(log n)  O(log n)
**  Insert        O(log n)  O(log n)
**  Remove        O(log n)  O(log n)
**  Delete        O(log n)  O(log n)
**/

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_MULTIMAP_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_MULTIMAP_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory_allocator.h>
#include <library/containers/Bplus-tree.h>
#include <utilities/function_macros.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct multimap multimap_t;

typedef Bplus_tree_leaf_t multimap_leaf_t;
typedef Bplus_tree_node_t multimap_node_t;
typedef Bplus_tree_element_t multimap_element_t;

typedef Bplus_tree_key_t multimap_key_t;

typedef int		(*multimap_key_comparator_fn_t)	(const void* key1, const void* key2);
typedef void	(*multimap_traversal_fn_t)			(void *const e, const void* parameters);

#define __lib_to_multimap_key(_key)	((multimap_key_t*)(_key))

typedef struct multimap {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const associative_container_t _baseclass_;			/* multimap : associative_container (multimap is an associative_container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	Bplus_tree_t						Tree;

} multimap_t;

#define __lib_to_multimap_container(_obj)		(upcast(multimap_t,__class_MultimapContainer,(_obj)))
#define __object_is_multimap_container(_obj)	(dynamic_cast(multimap_t,__class_MultimapContainer,(_obj)) != NULL)

typedef struct __oca_multimap_container_construction_arguments {
	__oca_associative_container_construction_arguments_t	acca;
	multimap_key_comparator_fn_t									key_comparator_fn;
} __oca_multimap_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const associative_container_t *const __class_MultimapContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline multimap_t*
multimap_allocate (const_string name, const memory_allocator_t *const A, multimap_key_comparator_fn_t key_comparator_fn,
						 void *const parent, void *const cookie OPTIONAL);

static inline multimap_t*
multimap_initialize (multimap_t* multimap, const_string name, const memory_allocator_t *const A, multimap_key_comparator_fn_t key_comparator_fn,
							void *const parent, void *const cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_head_key_and_element / multimap_tail_key_and_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given multimap's head / tail keys and elements.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M - The multimap to return its head / tail keys and elements.
 * Return        : The head / tail keys and elements of the multimap @M.
 *******************************************************************************************************/

static inline void* multimap_head_key_and_element (const multimap_t *const M, const multimap_key_t** out_key, void** out_element);
static inline void* multimap_tail_key_and_element (const multimap_t *const M, const multimap_key_t** out_key, void** out_element);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : multimap_allocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an already allocated multimap container where M[key]=element.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @M              - A pointer to the multimap container to initialize.
 *               : @name           - The name of the new multimap container to initialize in the containers namespace.
 *                 @allocator      - The memory allocator to use for allocation and re-allocation.
 *                 @key_comparator - The callback function that determines the order among of elements in the multimap.
 * Return        : The newly created Bplus_tree_t or NULL in case of insufficient allocator's space.
 ******************************************************************************************************************/

static inline multimap_t*
multimap_allocate (const_string name, const memory_allocator_t *const A, multimap_key_comparator_fn_t key_comparator_fn,
						 void *const parent, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,key_comparator_fn=%p,parnet=%p,cookie=%p",
		name, A, key_comparator_fn, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_multimap_container_construction_arguments_t mcca = {
		.acca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
		},
		.key_comparator_fn = key_comparator_fn,
	};

	multimap_t* multimap = new (__class_MultimapContainer, A, &status, &mcca);

	return unlikely ( multimap == NULL ) ? _MkError(status) : multimap;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : multimap_initialize
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an already allocated multimap container where M[key]=element.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @M              - A pointer to the multimap container to initialize.
 *               : @name           - The name of the new multimap container to initialize in the containers namespace.
 *                 @allocator      - The memory allocator to use for allocation and re-allocation.
 *                 @key_comparator - The callback function that determines the order among of elements in the multimap.
 * Return        : The newly created Bplus_tree_t or NULL in case of insufficient allocator's space.
 ******************************************************************************************************************/

static inline multimap_t*
multimap_initialize (multimap_t* multimap, const_string name, const memory_allocator_t *const A, multimap_key_comparator_fn_t key_comparator_fn,
							void *const parent, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("multimap=%p,name=%p,A=%p,key_comparator_fn=%p,parnet=%p,cookie=%p",
										 multimap, name, A, key_comparator_fn, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_multimap_container_construction_arguments_t mcca = {
		.acca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
		},
		.key_comparator_fn = key_comparator_fn,
	};

	multimap = init (multimap, __class_MultimapContainer, &status, &mcca);

	return unlikely ( multimap == NULL ) ? _MkError(status) : multimap;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a multimap container and release associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The multimap container to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
multimap_delete (multimap_t* M)
{
	debug_printf_function_trace("M=%p", M);
	delete(M);
}

static inline void
multimap_deinitialize (multimap_t* M)
{
	debug_printf_function_trace("M=%p", M);
	deinit(M);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert an element associated with a key into the multimap container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M   - The multimap container to add the new element to.
 *                 @key - The key to associate with the new element.
 *                 @e   - The new element to add.
 * Return        : The pushed element @e on success or NULL on out of memory condition.
 *******************************************************************************************************/

static inline void*
multimap_insert (multimap_t* M, multimap_key_t* key, void* e)
{
	debug_printf_function_trace("M=%p,key=%p", M, key);

	function_precondition ( M != NULL );
	function_precondition ( key != NULL );

	return Bplus_tree_insert (&M->Tree, key, e);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove an element from the given multimap container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M   - The multimap container to remove the node from.
 *                 @key - The key associated with element to be removed.
 * Return        : The element that was removed or NULL in case the element was not found.
 *******************************************************************************************************/

static inline void*
multimap_remove (multimap_t* M, multimap_key_t* key)
{
	debug_printf_function_trace("M=%p,key=%p", M, key);

	function_precondition ( M != NULL );
	function_precondition ( key != NULL );

	return Bplus_tree_remove(&M->Tree, key);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_search / multimap_search_range
 * -----------------------------------------------------------------------------------------------------
 * Description   : Search the given multimap container for a given element / elements identified by a key /
 *                 range of keys.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M   - The multimap container to search for the element.
 * Parameters    : @key - The identifing key of the element.
 * Return        : A pointer to the element found or NULL if the element could not be found.
 *******************************************************************************************************/

static inline void*
multimap_search (const multimap_t* M, multimap_key_t* key)
{
	debug_printf_function_trace("M=%p,key=%p", M, key);
	function_precondition ( M != NULL );
	return Bplus_tree_search (&M->Tree, key);
}

static inline size_t
multimap_search_range (const multimap_t *const M, multimap_key_t* lower_key, multimap_key_t* upper_key, void** E, unsigned long max_length)
{
	debug_printf_function_trace("M=%p,lower_key=%p,upper_key=%p,E=%p,max_length=%lu", M, lower_key, upper_key, E, max_length);
	function_precondition ( M != NULL );
	return Bplus_tree_search_range (&M->Tree, lower_key, upper_key, E, max_length);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_multimap_element_inorder / for_each_multimap_element_preorder
 * Description : Iterate through the given multimap container advancing / receding to the next / previous
 *               element on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @M    - The multimap container to iterate over.
 *             : @lIt  - A leaf to act as an iterator.
 *             : @elem - The elements array stored in the leaf @lIt.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_multimap_element_inorder(M, lIt, index, elem)									\
	for_each_Bplus_tree_element_inorder((&(M)->Tree), (lIt), (index), (elem))

#define for_each_multimap_element_preorder(M, lIt, index, elem)									\
	for_each_Bplus_tree_element_preorder((&(M)->Tree), (lIt), (index), (elem))

#define for_each_multimap_element_and_key_inorder(M, lIt, index, elem, key, _key_t)								\
	for_each_Bplus_tree_element_and_key_inorder((&(M)->Tree), (lIt), (index), (elem), (key), _key_t)		\

#define for_each_multimap_element_and_key_preorder(M, lIt, index, elem, key, _key_t)							\
	for_each_Bplus_tree_element_and_key_preorder((&(M)->Tree), (lIt), (index), (elem), (key), _key_t)		\

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_head_key / multimap_tail_key
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given multimap's head / tail keys
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M - The multimap to return its head / tail keys.
 * Return        : The head / tail keys of the multimap @M.
 *******************************************************************************************************/

static inline const multimap_key_t*
multimap_head_key (const multimap_t *const M)
{
	return Bplus_tree_head_key(&M->Tree);
}

static inline const multimap_key_t*
multimap_tail_key (const multimap_t *const M)
{
	return Bplus_tree_tail_key(&M->Tree);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_head_element / multimap_tail_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given multimap's head / tail element
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M - The multimap to return its head / tail element.
 * Return        : The head / tail element of the multimap @M.
 *******************************************************************************************************/

static inline void*
multimap_head_element (const multimap_t *const M)
{
	return Bplus_tree_head_element(&M->Tree);
}

static inline void*
multimap_tail_element (const multimap_t *const M)
{
	return Bplus_tree_tail_element(&M->Tree);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_head_key_and_element / multimap_tail_key_and_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given multimap's head / tail keys and elements.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M - The multimap to return its head / tail keys and elements.
 * Return        : The head / tail keys and elements of the multimap @M.
 *******************************************************************************************************/

static inline void*
multimap_head_key_and_element (const multimap_t *const M, const multimap_key_t** out_key, void** out_element)
{
	const multimap_node_t *const head_leaf = (multimap_node_t *) M->Tree.head;

	assert ( head_leaf->is_leaf );

	if ( head_leaf == NULL || head_leaf->length == 0 )
		return NULL;

	*out_key = head_leaf->keys[0];
	*out_element = head_leaf->elements[0];

	return *out_element;
}

static inline void*
multimap_tail_key_and_element (const multimap_t *const M, const multimap_key_t** out_key, void** out_element)
{
	const multimap_node_t *const tail_leaf = (multimap_node_t *) M->Tree.tail;

	assert ( tail_leaf->is_leaf );

	if ( tail_leaf == NULL || tail_leaf->length == 0 )
		return NULL;

	*out_key = tail_leaf->keys[tail_leaf->length - 1];
	*out_element = tail_leaf->elements[tail_leaf->length - 1];

	return *out_element;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : multimap_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given multimap container has any element (empty or not).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M    - The multimap container to check for emptiness.
 * Return        : true  - The multimap_t has no element.
 *                 false - The multimap_t has at least one element.
 *******************************************************************************************************/

static inline bool
multimap_is_empty (const multimap_t *const M)
{
	debug_printf_function_trace("M=%p", M);
	function_precondition ( M != NULL );
	return Bplus_tree_is_empty(&M->Tree);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_MULTIMAP_H__ */
