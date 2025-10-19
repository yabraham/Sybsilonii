
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    map.h                                                                           **
 **  Description: This is the header file of the map data structure.                              **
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
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_MAP_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_MAP_H__ __FILE__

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

typedef struct map map_t;

typedef Bplus_tree_leaf_t map_leaf_t;
typedef Bplus_tree_node_t map_node_t;
typedef Bplus_tree_element_t map_element_t;

typedef Bplus_tree_key_t map_key_t;

typedef int		(*map_key_comparator_fn_t)	(const void* key1, const void* key2);
typedef void	(*map_traversal_fn_t)		(void *const e, const void* parameters);

#define __lib_to_map_key(_key)	((map_key_t*)(_key))

typedef struct map {
	const associative_container_t _baseclass_;	/* queue : associative_container (queue is an associative_container) */
	Bplus_tree_t Tree;
} map_t;

#if 0
#	define __map_t(_base_type)	\
			\
	typedef struct map_ ## _base_type {							\
		const associative_container_t _baseclass_;			\
		__Bplus_tree_t(_base_type) Tree;							\
	} map_ ## _base_type ## _t;
#else
#	define __map_t(_type)	map_t
#endif

#define __lib_to_map_container(_obj)		(upcast(map_t,__class_MapContainer,(_obj)))
#define __object_is_map_container(_obj)	(dynamic_cast(map_t,__class_MapContainer,(_obj)) != NULL)

typedef struct __oca_map_container_construction_arguments {
	__oca_associative_container_construction_arguments_t	acca;
	map_key_comparator_fn_t											key_comparator_fn;
} __oca_map_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const associative_container_t *const __class_MapContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline map_t* map_allocate (const_string name, const memory_allocator_t* A, map_key_comparator_fn_t key_comparator,
											 void* parent, void* cookie OPTIONAL);

static inline map_t* map_initialize	(map_t* map, const_string name, const memory_allocator_t* A, map_key_comparator_fn_t key_comparator,
												 void* parent, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : map_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a map container and release associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The map container to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void _map_delete (map_t* M);
static inline void map_deinitialize (map_t* M);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : map_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert an element associated with a key into the map container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M   - The map container to add the new element to.
 *                 @key - The key to associate with the new element.
 *                 @e   - The new element to add.
 * Return        : The pushed element @e on success or NULL on out of memory condition.
 *******************************************************************************************************/

static inline void* __map_insert (map_t* M, map_key_t* key, void* e);
#define map_insert(_M, _Key, _E) __map_insert((_M), (map_key_t*) (long) (_Key), _E)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : map_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove an element from the given map container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M   - The map container to remove the node from.
 *                 @key - The key associated with element to be removed.
 * Return        : The element that was removed or NULL in case the element was not found.
 *******************************************************************************************************/

static inline void* __map_remove (map_t* M, map_key_t* key);
#define map_remove(_M, _Key) __map_remove((_M), (map_key_t*) (_Key))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : map_search / map_search_range
 * -----------------------------------------------------------------------------------------------------
 * Description   : Search the given map container for a given element / elements identified by a key /
 *                 range of keys.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M   - The map container to search for the element.
 * Parameters    : @key - The identifing key of the element.
 * Return        : A pointer to the element found or NULL if the element could not be found.
 *******************************************************************************************************/

static inline void* __map_search (const map_t* M, map_key_t* key);
#define map_search(_M, _Key) __map_search((_M), (map_key_t*) (_Key))

#define __map_at(_M, _key) __map_search((_M), (_key))
#define map_at(_M, _key) map_search((_M), (_key))

static inline size_t __map_search_range (const map_t* M, map_key_t* lower_key, map_key_t* upper_key, void** E, unsigned long max_length);
#define map_search_range(_M, _Lower_Key, _Upper_Key, _OutTable, _MaxLength) __map_search_range((_M), (map_key_t*) (_LowerKey), (map_key_t*) (_Upper_Key), (_OutTable), (_MaxLength))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : map_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given map container has any element (empty or not).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @M    - The map container to check for emptiness.
 * Return        : true  - The map_t has no element.
 *                 false - The map_t has at least one element.
 *******************************************************************************************************/

static inline bool map_is_empty (const map_t* M);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : map_allocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an already allocated map container where M[key]=element.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @M              - A pointer to the map container to initialize.
 *               : @name           - The name of the new map container to initialize in the containers namespace.
 *                 @allocator      - The memory allocator to use for allocation and re-allocation.
 *                 @key_comparator - The callback function that determines the order among of elements in the map.
 * Return        : The newly created Bplus_tree_t or NULL in case of insufficient allocator's space.
 ******************************************************************************************************************/

static inline map_t*
map_allocate (const_string name, const memory_allocator_t *const A, map_key_comparator_fn_t key_comparator_fn,
				  void *const parent, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,key_comparator_fn=%p,parnet=%p,cookie=%p",
										 name, A, key_comparator_fn, parent, cookie);

	function_precondition ( key_comparator_fn != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_map_container_construction_arguments_t mcca = {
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

	map_t* map = new (__class_MapContainer, A, &status, &mcca);

	return unlikely ( map == NULL ) ? _MkError(status) : map;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : map_initialize
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an already allocated map container where M[key]=element.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @M              - A pointer to the map container to initialize.
 *               : @name           - The name of the new map container to initialize in the containers namespace.
 *                 @allocator      - The memory allocator to use for allocation and re-allocation.
 *                 @key_comparator - The callback function that determines the order among of elements in the map.
 * Return        : The newly created Bplus_tree_t or NULL in case of insufficient allocator's space.
 ******************************************************************************************************************/

static inline map_t*
map_initialize (map_t* map, const_string name, const memory_allocator_t *const A, map_key_comparator_fn_t key_comparator_fn,
					 void *const parent, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("map=%p,name=%p,A=%p,key_comparator_fn=%p,parnet=%p,cookie=%p",
										 map, name, A, key_comparator_fn, parent, cookie);

	function_precondition ( key_comparator_fn != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_map_container_construction_arguments_t mcca = {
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

	map = init (map, __class_MapContainer, &status, &mcca);

	return unlikely ( map == NULL ) ? _MkError(status) : map;
}

static inline void
_map_delete (map_t* M)
{
	debug_printf_function_trace("M=%p", M);
	delete(M);
}

static inline void
map_deinitialize (map_t* M)
{
	debug_printf_function_trace("M=%p", M);
	deinit(M);
}

static inline void*
__map_insert (map_t* M, map_key_t* key, void* e)
{
	debug_printf_function_trace("M=%p,key=%p", M, key);
	function_precondition ( M != NULL );
	return Bplus_tree_insert (&M->Tree, key, e);
}

static inline void*
__map_remove (map_t* M, map_key_t* key)
{
	debug_printf_function_trace("M=%p,key=%p", M, key);
	function_precondition ( M != NULL );
	return Bplus_tree_remove(&M->Tree, key);
}

static inline void*
__map_search (const map_t* M, map_key_t* key)
{
	debug_printf_function_trace("M=%p,key=%p", M, key);
	function_precondition ( M != NULL );
	return Bplus_tree_search (&M->Tree, key);
}

static inline size_t
__map_search_range (const map_t *const M, map_key_t* lower_key, map_key_t* upper_key, void** E, unsigned long max_length)
{
	debug_printf_function_trace("M=%p,lower_key=%p,upper_key=%p,E=%p,max_length=%lu", M, lower_key, upper_key, E, max_length);
	function_precondition ( M != NULL );
	return Bplus_tree_search_range (&M->Tree, lower_key, upper_key, E, max_length);
}

static inline bool
map_is_empty (const map_t *const M)
{
	debug_printf_function_trace("M=%p", M);
	function_precondition ( M != NULL );
	return Bplus_tree_is_empty(&M->Tree);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_map_element_inorder / for_each_map_element_preorder
 * Description : Iterate through the given map container advancing / receding to the next / previous
 *               element on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @M    - The map container to iterate over.
 *             : @lIt  - A leaf to act as an iterator.
 *             : @elem - The elements array stored in the leaf @lIt.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_map_element_inorder(M, lIt, index, elem)									\
	for_each_Bplus_tree_element_inorder((&(M)->Tree), (lIt), (index), (elem))

#define for_each_map_element_preorder(M, lIt, index, elem)									\
	for_each_Bplus_tree_element_preorder((&(M)->Tree), (lIt), (index), (elem))

#define for_each_map_element_reference_inorder(M, lIt, index, elem_ref)						\
	for_each_Bplus_tree_element_reference_inorder(&(M)->Tree, lIt, index, elem_ref)

#define for_each_map_element_reference_preorder(M, lIt, index, elem_ref)					\
	for_each_Bplus_tree_element_reference_preorder(&(M)->Tree, lIt, index, elem_ref)

#define for_each_map_element_and_key_inorder(M, lIt, index, elem, key, _key_t)		\
	for_each_Bplus_tree_element_and_key_inorder((&(M)->Tree), (lIt), (index), (elem), (key), _key_t)		\

#define for_each_map_element_and_key_preorder(M, lIt, index, elem, key, _key_t)									\
	for_each_Bplus_tree_element_and_key_preorder((&(M)->Tree), (lIt), (index), (elem), (key), _key_t)		\

#define __def_map_strings_comparator						__def_Bplus_tree_strings_comparator
#define __def_map_case_sensitive_strings_comparator	__def_Bplus_tree_case_sensitive_strings_comparator
#define __def_map_case_insensitive_strings_comparator	__def_Bplus_tree_case_insensitive_strings_comparator

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_MAP_H__ */
