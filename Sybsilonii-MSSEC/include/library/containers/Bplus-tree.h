
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    Bplus-tree.h                                                                    **
 **  Description: This is the header for an implementation of the B+ tree self-balancing tree     **
 **               data structure (which is a B-tree with values only at the leaf nodes) invented  **
 **               by Rudolf Bayer and Edward M. McCreight.                                        **
 **                                                                                               **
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
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBPLUS_TREEITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  Complexity /  Average   Worst case
 * ---------------------------------------------------------
 *  Space         O(n)      O(n)
 *  Search        O(log n)  O(log n)
 *  Insert        O(log n)  O(log n)
 *  Remove        O(log n)  O(log n)
 *  Delete        O(log n)  O(log n)
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_B_PLUS_TREE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_B_PLUS_TREE_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory_allocator.h>
#include <library/associative_container.h>
#include <utilities/function_macros.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE_SIZE CONFIG_MACHINE_CACHE_LINE_SIZE
#endif /* CONFIG_MACHINE_CACHE_LINE_SIZE */

#ifndef B_PLUS_TREE_ORDER
#	ifndef CACHE_LINE_SIZE
#		error Compile-time assertion: Either define the B+ tree bucket size (B_PLUS_TREE_ORDER) or define CACHE_LINE_SIZE.
#	else /* CACHE_LINE_SIZE */
#		ifdef ARCH_64BIT
#			define B_PLUS_TREE_ORDER (CACHE_LINE_SIZE / 8)
#		else
#			define B_PLUS_TREE_ORDER (CACHE_LINE_SIZE / 4)
#		endif
#		if B_PLUS_TREE_ORDER < 3
#			undef B_PLUS_TREE_ORDER
#			define B_PLUS_TREE_ORDER 3
#		endif
#	endif
#endif /* B_PLUS_TREE_ORDER */

#if B_PLUS_TREE_ORDER < 3
#	error Compile-time assertion failed: The B+ tree bucket size (B_PLUS_TREE_ORDER) must be at least 3.
#endif

enum {
	__lib_Bplus_tree_status_X_DuplicateKeysNotAllowed	= 1,	/* Key duplicates are not allowed when T.allow_key_duplicates is false */
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct Bplus_tree Bplus_tree_t;
typedef struct Bplus_tree_leaf Bplus_tree_leaf_t;
typedef struct Bplus_tree_node Bplus_tree_node_t;
typedef struct Bplus_tree_element Bplus_tree_element_t;

typedef void* Bplus_tree_key_t;

typedef int		(*Bplus_tree_key_compare_func_t)	(const void* key1, const void* key2);
typedef void	(*Bplus_tree_traversal_func_t)	(void* e, const void* parameters);

typedef struct Bplus_tree {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const alignas(CACHE_LINE_SIZE) associative_container_t _baseclass_;	/* Bplus_tree_t : associative_container (Bplus_tree_t is an ordered container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t			*	A;								/* the memory allocator for the B+ tree */
	Bplus_tree_node_t						*	root;							/* The root of the B+ tree */
	Bplus_tree_leaf_t						*	head, * tail;				/* The two end point leaf nodes of the B+ tree */
	Bplus_tree_key_compare_func_t			key_comparator_fn;		/* the comparing callback for keys passed by the user */
	bool											allow_key_duplicates;	/* is more than one instance of the same key allowed? i.e. act as a set or a bag? */
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	unsigned long								n_nodes, n_leaves;		/* the total number of nodes and leaves in the B+ tree */
	unsigned int								height;						/* The height of the tree */
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

} Bplus_tree_t;

#define __lib_to_Bplus_tree(_obj)		(upcast(Bplus_tree_t,__class_BplusTreeContainer,(_obj)))
#define __object_is_Bplus_tree(_obj)	(dynamic_cast(Bplus_tree_t,__class_BplusTreeContainer,(_obj)) != NULL)

typedef struct __oca_Bplus_tree_container_construction_arguments {
	__oca_associative_container_construction_arguments_t	acca;
	Bplus_tree_key_compare_func_t									key_comparator_fn;
	bool																	allow_key_duplicates;
} __oca_Bplus_tree_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const Bplus_tree_t *const __class_BplusTreeContainer;
/* ---------------------------------------------------------------------------------------------------- */

typedef struct Bplus_tree_node {

	Bplus_tree_key_t alignas(CACHE_LINE_SIZE) keys		[B_PLUS_TREE_ORDER];			/* the keys determine the order */

	union {
		Bplus_tree_node_t		*	buckets	[B_PLUS_TREE_ORDER + 1];	/* referenced only when is_leaf == false */
		struct {																		/* referenced only when is_leaf == true */
			void					*	elements [B_PLUS_TREE_ORDER];			/* references to the stored elements (payload) */
			Bplus_tree_leaf_t	*	right;		/* doubly linked list for rapid in-order traversal of elements */
		};
	};

	struct {
		Bplus_tree_node_t		*	ptr;			/* The parent of the node */
		unsigned char				index;		/* (caching) the index of the node in its parent's buckets[] table */
	} parent;

	bool								is_leaf;		/* selector to discriminate between an internal node (Bplus_tree_node_t::buckets)
                                             and a terminating leaf (Bplus_tree_node_t::elements) */
	unsigned long					length;		/* the number of occupied slots in @keys[], @elements[] and one less in @buckets[] */

} Bplus_tree_node_t;

typedef struct Bplus_tree_leaf {
	Bplus_tree_node_t 	node;		/* leaf : node (leaf is a node) */
	Bplus_tree_leaf_t	*	left;		/* doubly linked list for rapid pre-order traversal of elements */
} Bplus_tree_leaf_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : Bplus_tree_initialize
 * ----------------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an already allocated B+ tree binary search tree.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @bptree         - A pointer to the B+ tree to initialize.
 *               : @name           - The name of the new Bplus_tree_t to create in the containers namespace
 *                 @allocator      - The memory allocator to use for allocation and re-allocation.
 *                 @allow_key_dups - `true' if key duplicates are allowed, `false' otherwise.
 *                 @key_comparator - The callback function that determines the order among of elements in the B+ tree.
 *                 OPTIONAL @parent - The parent object of the interval Bplus tree.
 *                 OPTIONAL @cookie - A pointer to user-supplied data to be associated with the object.
 * Return        : The newly created Bplus_tree_t or NULL in case of insufficient allocator's space.
 ***********************************************************************************************************************/

static inline Bplus_tree_t *
Bplus_tree_initialize (Bplus_tree_t *const bptree, const_string name, const memory_allocator_t *const A,
							  Bplus_tree_key_compare_func_t key_comparator_fn,  bool allow_key_dups, void *const parent, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("bptree=%p,name=%p,A=%p,key_comparator_fn=%p,allow_key_dups=%d,parent=%p,cookie=%p",
		bptree, name, A, key_comparator_fn, allow_key_dups, parent, cookie);

	function_precondition ( bptree != NULL );
	function_precondition ( name != NULL );
	function_precondition ( A != NULL );
	function_precondition ( key_comparator_fn != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_Bplus_tree_container_construction_arguments_t Bptcca = {
		.acca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
		},
		.key_comparator_fn = key_comparator_fn,
		.allow_key_duplicates = allow_key_dups,
	};

	return init (bptree, __class_BplusTreeContainer, &status, &Bptcca);
}

static inline void
Bplus_tree_deinitialize (Bplus_tree_t *const bptree)
{
	debug_printf_function_trace("bptree=%p", bptree);
	function_precondition ( bptree != NULL );
	deinit(bptree);
}

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : Bplus_tree_allocate
 * ----------------------------------------------------------------------------------------------------------------------
 * Description   : Create a new B+ tree binary search tree ordered container.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name           - The name of the new Bplus_tree_t to create in the containers namespace
 *                 @allocator      - The memory allocator to use for allocation and re-allocation.
 *                 @allow_key_dups - `true' if key duplicates are allowed, `false' otherwise.
 *                 @key_comparator - The callback function that determines the order among of elements in the B+ tree.
 *                 OPTIONAL @parent - The parent object of the interval Bplus tree.
 *                 OPTIONAL @cookie - A pointer to user-supplied data to be associated with the object.
 * Return        : The newly created Bplus_tree_t or NULL in case of insufficient allocator's space.
 ***********************************************************************************************************************/

static inline Bplus_tree_t*
Bplus_tree_allocate (const_string name, const memory_allocator_t *const A, Bplus_tree_key_compare_func_t key_comparator_fn,
							bool allow_key_dups, void *const parent, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,key_comparator_fn=%p,allow_key_dups=%d,parent=%p,cookie=%p",
		name, A, key_comparator_fn, allow_key_dups, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_Bplus_tree_container_construction_arguments_t Bptcca = {
		.acca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
		},
		.key_comparator_fn = key_comparator_fn,
		.allow_key_duplicates = allow_key_dups,
	};

	return new (__class_BplusTreeContainer, A, &status, &Bptcca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a B+ tree container and release associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B+ tree to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
Bplus_tree_delete (Bplus_tree_t *const T)
{
	debug_printf_function_trace("T=%p", (void*)T);
	object_delete(T);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_root
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the root element of the tree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B+ tree whose root element is requested
 * Return        : A pointer to the root element of the tree
 *                 NULL if the B+ tree is empty.
 *******************************************************************************************************/

extern void* Bplus_tree_root (const Bplus_tree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   :
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B+ tree to add the new element to.
 *                 @E - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern void* Bplus_tree_insert (Bplus_tree_t* T, const Bplus_tree_key_t key, void* e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove an element from the given B+ tree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The B+ tree to remove the node from.
 *                 @key - The key associated with element to be removed.
 * Return        : The element that was removed or NULL in case the element was not found.
 *******************************************************************************************************/

extern void* Bplus_tree_remove (Bplus_tree_t* T, const Bplus_tree_key_t key);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_search / Bplus_tree_search_range
 * -----------------------------------------------------------------------------------------------------
 * Description   : Search the given binary search tree for a given element / elements identified by a
 *                 key / range of keys.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The B+ tree to search for the element.
 * Parameters    : @key - The identifing key of the element.
 * Return        : A pointer to the element found or NULL if the element could not be found.
 *******************************************************************************************************/

extern void* Bplus_tree_search (const Bplus_tree_t* T, const Bplus_tree_key_t key);
extern size_t Bplus_tree_search_range (const Bplus_tree_t* T, Bplus_tree_key_t lower_key, Bplus_tree_key_t upper_key, void** E, size_t max_size);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given B+ tree has any member (empty or not)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B+ tree to check for emptiness
 * Return        : true  - The Bplus_tree_t has no member
 *                 false - The Bplus_tree_t has at least one member
 *******************************************************************************************************/

static inline bool Bplus_tree_is_empty (const Bplus_tree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_head_key_and_element / Bplus_tree_tail_key_and_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given B+ tree's head / tail keys and elements.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The B+ tree to return its head / tail keys and elements.
 * Return        : The head / tail keys and elements of the B+ tree @T.
 *******************************************************************************************************/

static inline void* Bplus_tree_head_key_and_element (const Bplus_tree_t *const T, Bplus_tree_key_t* out_key, void** out_element);
static inline void* Bplus_tree_tail_key_and_element (const Bplus_tree_t *const T, Bplus_tree_key_t* out_key, void** out_element);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_Bplus_tree_leaf_inorder / for_each_Bplus_tree_leaf_preorder
 * Description : Iterate through the given B+ tree leaves advancing / receding to the next / previous
 *               sibling leaf on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @T      - The B+ tree to iterate over its leaves.
 *             : @lIt    - A leaf to act as an iterator.
 *             : @E      - The elements array stored in the leaf @lIt.
 *             : @length - The number of elements in @E.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_Bplus_tree_leaf_inorder(T, lIt)														\
	for ( (lIt) = (T)->head; (lIt) != NULL; (lIt) = ((Bplus_tree_node_t*)(lIt))->right )

#define for_each_Bplus_tree_leaf_preorder(T, lIt) 														\
	for ( (lIt) = (T)->tail; (lIt) != NULL; (lIt) = ((Bplus_tree_leaf_t*)(lIt))->left )

#define for_each_Bplus_tree_element_inorder(T, lIt, index, elem)																						\
	for_each_Bplus_tree_leaf_inorder((T), (lIt))																												\
		for ( (index) = 0;																																			\
				(index) < ((Bplus_tree_node_t*)(lIt))->length && ((elem) = ((Bplus_tree_node_t*)(lIt))->elements[index]) != NULL;		\
				++(index) )

#define for_each_Bplus_tree_element_preorder(T, lIt, elem, index)													\
	for_each_Bplus_tree_leaf_preorder((T), (lIt))																		\
		for ( (index) = ((Bplus_tree_node_t*)(lIt))->length;															\
				(index) > 0 && ((elem) = ((Bplus_tree_node_t*)(lIt))->elements[(index) - 1]) != NULL;		\
				--(index) )

#define for_each_Bplus_tree_element_reference_inorder(T, lIt, index, elem_ref)													\
	for_each_Bplus_tree_leaf_inorder((T), (lIt))																								\
		for ( (index) = 0;																															\
				(index) < ((Bplus_tree_node_t*)(lIt))->length && ((Bplus_tree_node_t*)(lIt))->elements[index] != NULL		\
					&& (elem_ref = &((Bplus_tree_node_t*)(lIt))->elements[index]);														\
				++(index) )

#define for_each_Bplus_tree_element_reference_preorder(T, lIt, index, elem_ref)													\
	for_each_Bplus_tree_leaf_preorder((T), (lIt))																							\
		for ( (index) = 0;																															\
				(index) < ((Bplus_tree_node_t*)(lIt))->length && ((Bplus_tree_node_t*)(lIt))->elements[index] != NULL		\
					&& (elem_ref = &((Bplus_tree_node_t*)(lIt))->elements[index]);														\
				++(index) )

#define for_each_Bplus_tree_element_and_key_inorder(T, lIt, index, elem, key, _key_t)																						\
	for_each_Bplus_tree_leaf_inorder((T), (lIt))																																			\
		for ( (index) = 0, (((Bplus_tree_node_t*)(lIt))->length > 0) ? (key) = (_key_t) ((Bplus_tree_node_t*)(lIt))->keys[index] : (_key_t) NULL;			\
				(index) < ((Bplus_tree_node_t*)(lIt))->length && ((elem) = ((Bplus_tree_node_t*)(lIt))->elements[index]) != NULL;									\
				++(index), ((index) < ((Bplus_tree_node_t*)(lIt))->length) ? (key) = (_key_t) ((Bplus_tree_node_t*)(lIt))->keys[index] : (_key_t)NULL )

#define for_each_Bplus_tree_element_and_key_preorder(T, lIt, index, elem, key, _key_t)																									\
	for_each_Bplus_tree_leaf_preorder((T), (lIt))																																					\
		for ( (index) = ((Bplus_tree_node_t*)(lIt))->length, ((index) > 0) ? (key) = (_key_t) ((Bplus_tree_node_t*)(lIt))->keys[index - 1] : (_key_t) NULL;		\
				(index) > 0 && ((elem) = ((Bplus_tree_node_t*)(lIt))->elements[(index) - 1]) != NULL;																					\
				--(index), ((index) > 0) ? (key) = (_key_t) ((Bplus_tree_node_t*)(lIt))->keys[index - 1] : (_key_t) NULL )

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_head_key / Bplus_tree_tail_key
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given B+ tree's head / tail keys
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The B+ tree to return its head / tail keys.
 * Return        : The head / tail keys of the B+ tree @T.
 *******************************************************************************************************/

static inline Bplus_tree_key_t
Bplus_tree_head_key (const Bplus_tree_t *const T)
{
	const Bplus_tree_node_t *const head_leaf = (Bplus_tree_node_t *) T->head;
	if ( head_leaf == NULL || head_leaf->length == 0 ) return NULL;
	assert ( head_leaf->is_leaf );
	return head_leaf->keys[0];
}

static inline Bplus_tree_key_t
Bplus_tree_tail_key (const Bplus_tree_t *const T)
{
	const Bplus_tree_node_t *const tail_leaf = (Bplus_tree_node_t *) T->tail;
	if ( tail_leaf == NULL || tail_leaf->length == 0 ) return NULL;
	assert ( tail_leaf->is_leaf );
	return tail_leaf->keys[tail_leaf->length - 1];
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_head_element / Bplus_tree_tail_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given B+ tree's head / tail element
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The B+ tree to return its head / tail element.
 * Return        : The head / tail element of the B+ tree @T.
 *******************************************************************************************************/

static inline void*
Bplus_tree_head_element (const Bplus_tree_t *const T)
{
	const Bplus_tree_node_t *const head_leaf = (Bplus_tree_node_t *) T->head;
	if ( head_leaf == NULL || head_leaf->length == 0 ) return NULL;
	assert ( head_leaf->is_leaf );
	return head_leaf->elements[0];
}

static inline void*
Bplus_tree_tail_element (const Bplus_tree_t *const T)
{
	const Bplus_tree_node_t *const tail_leaf = (Bplus_tree_node_t *) T->tail;
	if ( tail_leaf == NULL || tail_leaf->length == 0 ) return NULL;
	assert ( tail_leaf->is_leaf );
	return tail_leaf->elements[tail_leaf->length - 1];
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_head_key_and_element / Bplus_tree_tail_key_and_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the given B+ tree's head / tail keys and elements.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The B+ tree to return its head / tail keys and elements.
 * Return        : The head / tail keys and elements of the B+ tree @T.
 *******************************************************************************************************/

static inline void*
Bplus_tree_head_key_and_element (const Bplus_tree_t *const T, Bplus_tree_key_t* out_key, void** out_element)
{
	const Bplus_tree_node_t *const head_leaf = (Bplus_tree_node_t *) T->head;

	assert ( head_leaf->is_leaf );

	if ( head_leaf == NULL || head_leaf->length == 0 )
		return NULL;

	*out_key = head_leaf->keys[0];
	*out_element = head_leaf->elements[0];

	return *out_element;
}

static inline void*
Bplus_tree_tail_key_and_element (const Bplus_tree_t *const T, Bplus_tree_key_t* out_key, void** out_element)
{
	const Bplus_tree_node_t *const tail_leaf = (Bplus_tree_node_t *) T->tail;

	assert ( tail_leaf->is_leaf );

	if ( tail_leaf == NULL || tail_leaf->length == 0 )
		return NULL;

	*out_key = tail_leaf->keys[tail_leaf->length - 1];
	*out_element = tail_leaf->elements[tail_leaf->length - 1];

	return *out_element;
}

/* ___________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************
 * Function Name : interval_Bplus_tree_is_empty
 * Description   : Return true if the given B+ tree has no elements stored or false otherwise.
 ******************************************************************************************/

static inline bool
Bplus_tree_is_empty (const Bplus_tree_t *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	return unlikely ( __lib_to_Bplus_tree(T)->root->length == 0 ) ? true : false;
}

extern int __def_Bplus_tree_longs_comparator (const void* key1, const void* key2);
extern int __def_Bplus_tree_unsigned_longs_comparator (const void* key1, const void* key2);

extern int __def_Bplus_tree_strings_comparator (const void* key1, const void* key2);
extern int __def_Bplus_tree_case_sensitive_strings_comparator (const void* key1, const void* key2);
extern int __def_Bplus_tree_case_insensitive_strings_comparator (const void* key1, const void* key2);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_B_PLUS_TREE_H__ */
