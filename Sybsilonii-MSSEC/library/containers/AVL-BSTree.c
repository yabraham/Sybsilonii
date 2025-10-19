
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    AVL-BSTree.c                                                                    **
 **  Description: This is the implementation file of the AVL (Georgy Adelson-Velsky and Evgenii   **
 **               Landis') self-balanced binary search tree.                                      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  See also :                                                                                   **
 **  - Georgy Adelson-Velsky, G.; Evgenii Landis (1962).                                          **
 **     "An algorithm for the organization of information".                                       **
 **     Proceedings of the USSR Academy of Sciences (in Russian) 146: 263-266.                    **
 **     English translation by Myron J. Ricci in Soviet Math. Doklady, 3:1259-1263, 1962.         **
 **  - Robert Sedgewick, Algorithms, Addison-Wesley, 1983, ISBN 0-201-06672-6, page 199,          **
 **     chapter 15: Balanced Trees.                                                               **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <library/containers/AVL-BSTree.h>
#include <library/containers/stack.h>
#include <library/containers/queue.h>
#include <assertion.h>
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

typedef struct avl_bstree avl_bstree_t;
typedef struct avl_bstree_node avl_bstree_node_t;

typedef struct avl_bstree {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const associative_container_t			_;				/* avl_bstree_t : associative_container (avl_bstree_t is an ordered container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	avl_bstree_node_t						*	Root;						/* the root node of the tree */
	const memory_allocator_t			*	A;							/* the memory allocator for the tree */
	avl_bstree_comparator_func_t			key_comparator;		/* the compare function for the avl_bstree_t */
	size_t										size;						/* the total number of elements in the tree */

} avl_bstree_t;

typedef struct avl_bstree_node {
	avl_bstree_node_t		* 		left_child;
	avl_bstree_node_t		* 		right_child;
	const void				*		e;					/* element */
	avl_bstree_t			*		T;					/* the associcated binary search tree */
} avl_bstree_node_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	avl_bstree_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		avl_bstree_destructor	(void *const self);

static void*			avl_bstree_container_insert	(associative_container_t* C, void* key, void* e);
static void*			avl_bstree_container_remove	(associative_container_t* C, void* key);
static const_string	avl_bstree_container_name		(const associative_container_t* C);
static const_string	avl_bstree_container_rename	(associative_container_t* C, const_string name);
static size_t			avl_bstree_container_size		(const associative_container_t* C);

static inline avl_bstree_t* avl_bstree_init
	(avl_bstree_t *const avl_bstree, const memory_allocator_t* A, avl_bstree_comparator_func_t comparator);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t avl_bstree_container_capacity (const associative_container_t *const C);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                        _                  ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description definitions (private) ░░░▒▒▓█  |                                   //
 //  V                                                          V                 ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _AssociativeContainerAbstractClass_;

const associative_container_t _AVLBSTreeContainerClass_ = {
	._baseclass_ = {
		.name				= "AVL-BStree",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= avl_bstree_constructor,
			.destruct	= avl_bstree_destructor,
			.size			= sizeof(avl_bstree_t),
			.base			= (type_descriptor_t *) &_AssociativeContainerAbstractClass_,
			.Type			= &_AVLBSTreeContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= avl_bstree_container_insert,
	.remove				= avl_bstree_container_remove,
	.name					= avl_bstree_container_name,
	.rename				= avl_bstree_container_rename,
	.size					= avl_bstree_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= avl_bstree_container_capacity,
#endif
};

const associative_container_t *const __class_AVLBSTreeContainer = &_AVLBSTreeContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                _                                                            //
 //  |  Public Function Implementation  |                                                           //
 //  V                                  V                                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern avl_bstree_t*
avl_bstree_allocate (const_string name, const memory_allocator_t *const A, avl_bstree_comparator_func_t comparator)
{
	debug_printf_function_trace("name=%p,A=%p,comparator=%p", name, A, comparator);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( comparator != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	avl_bstree_t *const T = A->allocate(A, sizeof(*T));

	if ( unlikely ( T == NULL ) )
		return NULL;

	return NULL;
//	return new (__class_AVLBSTreeContainer, A, NULL, name, NULL, NULL, A, comparator);
}

extern avl_bstree_node_t*
avl_bstree_node_allocate (avl_bstree_t* const T, const void *const e)
{
	debug_printf_function_trace("T=%p,e=%p", T, e);

	if ( unlikely ( T == NULL ) )
		return NULL;

	assert ( T->A != NULL );
	assert ( T->A->allocate != NULL );

	avl_bstree_node_t *const avl_bstree_node = T->A->allocate(T->A, sizeof(*avl_bstree_node));

	if ( unlikely ( avl_bstree_node == NULL ) )
		return NULL;

	avl_bstree_node->e = e;
	avl_bstree_node->left_child = avl_bstree_node->right_child = NULL;
	avl_bstree_node->T = T;

	return avl_bstree_node;
}

extern void
avl_bstree_delete (avl_bstree_t *const T)
{
	debug_printf_function_trace("T=%p", T);

	if ( unlikely ( T == NULL ) )
		return;

	assert ( T->A != NULL );
	assert ( T->A->free != NULL );

	const memory_allocator_t *const A = T->A;
	A->free(A, T);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : avl_bstree_insert
 * Description   : Add an element into the given AVL tree data structure.
 ******************************************************************************************/

extern void*
avl_bstree_insert (avl_bstree_t *const T, const avl_bstree_key_t *const key, const void *const e)
{
	debug_printf_function_trace("T=%p", T, key, e);
	function_precondition ( T != NULL );
	return NULL;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : Bplus_tree_remove
 * Description   : Remove an element from the given AVL tree data structure.
 ******************************************************************************************/

extern void*
avl_bstree_remove (avl_bstree_t *const T, const avl_bstree_key_t *const key)
{
	debug_printf_function_trace("T=%p,key=%p", T, key);
	function_precondition ( T != NULL );
	return NULL;
}

extern const_string
avl_bstree_name (const avl_bstree_t *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	const object_t *const avl_bstree_object = static_cast(object_t*,T);
	return object_name(avl_bstree_object);
}

extern size_t
avl_bstree_size (const avl_bstree_t *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	return T->size;
}

extern bool
avl_bstree_is_empty (const avl_bstree_t *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	return unlikely ( T->size == 0 ) ? true : false;
}

extern const_string
avl_bstree_rename (avl_bstree_t *const T, const_string name)
{
	debug_printf_function_trace("T=%p,name=%p", T, name);

	function_precondition ( T != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const avl_bstree_object = static_cast(object*,T);
	return object_rename(avl_bstree_object, name);
}

extern const void*
search_avl_bstree_t (const avl_bstree_t *const avl_bstree, const void *const key)
{
	function_precondition ( avl_bstree != NULL );
	function_precondition ( avl_bstree->key_comparator != NULL );
	function_precondition ( key != NULL );

	const avl_bstree_comparator_func_t compare		= avl_bstree->key_comparator;
	const avl_bstree_node_t* curr_avl_bstree_node	= avl_bstree->Root;

	while ( likely ( curr_avl_bstree_node != NULL ) ) {
		if ( compare(key, curr_avl_bstree_node->e) < 0 )
			curr_avl_bstree_node = curr_avl_bstree_node->left_child;
		else if ( compare(key, curr_avl_bstree_node->e) > 0 )
			curr_avl_bstree_node = curr_avl_bstree_node->right_child;
		else
			return curr_avl_bstree_node->e;
	}

	return NULL;
}

const void*
avl_bstree_node_remove (avl_bstree_node_t *const node, const avl_bstree_key_t *const key)
{
	debug_printf_function_trace("node=%p", node);

	if ( unlikely ( node == NULL ) )
		return NULL;

	assert ( node->T != NULL );

	avl_bstree_t *const avl_bstree = node->T;

	assert ( avl_bstree->A != NULL );
	assert ( avl_bstree->A->free != NULL );

	const void *const e = node->e;
	avl_bstree->A->free(avl_bstree->A, node);

	return e;
}

/*
 * Depth-first search (DFS) - Iterative
 * _________________________________________________________________________
 */

extern avl_bstree_t*
avl_bstree_traverse_dfs_inorder (avl_bstree_t *const avl_bstree, avl_bstree_traversal_func_t callback, void* callback_parameters)
{
	function_precondition ( avl_bstree != NULL );
	function_precondition ( avl_bstree->Root != NULL );
	function_precondition ( callback != NULL );

	stack *const stack = stack_allocate(__func__, avl_bstree->A, avl_bstree->size, Stack_Resize_Chained, avl_bstree);

	if ( unlikely ( stack == NULL ) )
		return NULL;

	stack_push(stack, avl_bstree->Root);
	const avl_bstree_node_t* curr_avl_bstree_node = avl_bstree->Root;

	while ( likely ( !avl_bstree_is_empty(avl_bstree) ) ) {

		while ( curr_avl_bstree_node != NULL ) {
			if ( curr_avl_bstree_node->left_child != NULL )
				stack_push(stack, curr_avl_bstree_node->left_child);
			curr_avl_bstree_node = curr_avl_bstree_node->left_child;
		}

		curr_avl_bstree_node = stack_pop(stack);
		assert ( curr_avl_bstree_node != NULL );

		callback(curr_avl_bstree_node, callback_parameters);

		if ( curr_avl_bstree_node->right_child != NULL )
			stack_push(stack, curr_avl_bstree_node->right_child);
		curr_avl_bstree_node = curr_avl_bstree_node->right_child;
	}

	stack_delete(stack);

	return avl_bstree;
}

extern avl_bstree_t*
avl_bstree_traverse_dfs_preorder (avl_bstree_t *const avl_bstree, avl_bstree_traversal_func_t callback, void* callback_parameters)
{
	function_precondition ( avl_bstree != NULL );
	function_precondition ( avl_bstree->Root != NULL );
	function_precondition ( callback != NULL );

	stack *const stack = stack_allocate(__func__, avl_bstree->A, avl_bstree->size, Stack_Resize_Chained, avl_bstree);

	if ( unlikely ( stack == NULL ) )
		return NULL;

	stack_push(stack, avl_bstree->Root);
	const avl_bstree_node_t* curr_avl_bstree_node = avl_bstree->Root;

	while ( likely ( !stack_is_empty(stack) ) ) {

		while ( curr_avl_bstree_node != NULL ) {
			callback(curr_avl_bstree_node, callback_parameters);
			if ( curr_avl_bstree_node->left_child != NULL )
				stack_push(stack, curr_avl_bstree_node->left_child);
			curr_avl_bstree_node = curr_avl_bstree_node->left_child;
		}

		curr_avl_bstree_node = stack_pop(stack);
		assert ( curr_avl_bstree_node != NULL );

		if ( curr_avl_bstree_node->right_child != NULL )
			stack_push(stack, curr_avl_bstree_node->right_child);
		curr_avl_bstree_node = curr_avl_bstree_node->right_child;
	}

	stack_delete(stack);

	return avl_bstree;
}

extern avl_bstree_t*
avl_bstree_traverse_dfs_postorder (avl_bstree_t *const avl_bstree, avl_bstree_traversal_func_t callback, void* callback_parameters)
{
	return NULL;
}

/*
 * Breadth-first search (BFS) - Iterative
 * _________________________________________________________________________
 */

extern avl_bstree_t*
avl_bstree_traverse_bfs (avl_bstree_t *const avl_bstree, avl_bstree_traversal_func_t callback, void* callback_parameters)
{
	function_precondition ( avl_bstree != NULL );
	function_precondition ( avl_bstree->Root != NULL );
	function_precondition ( callback != NULL );

	queue* queue = queue_allocate(__func__, avl_bstree->A, avl_bstree->size, Queue_Resize_Chained, avl_bstree);

	if ( unlikely ( queue == NULL ) )
		return NULL;

	queue_insert(queue, avl_bstree);

	while ( likely ( !queue_is_empty(queue) ) )  {

		const avl_bstree_node_t* curr_avl_bstree_node = queue_remove(queue);
		assert ( curr_avl_bstree_node != NULL );

		callback(curr_avl_bstree_node, callback_parameters);

		if ( curr_avl_bstree_node->left_child != NULL )
			queue_insert(queue, curr_avl_bstree_node->left_child);
		if ( curr_avl_bstree_node->right_child != NULL )
			queue_insert(queue, curr_avl_bstree_node->right_child);
	}

	queue_delete(queue);

	return avl_bstree;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : avl_bstree_init
 * Description   : Initialize a newly allocated AVL binary search tree.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new avl_bstree.
 ******************************************************************************************/

static inline avl_bstree_t*
avl_bstree_init (avl_bstree_t *const T, const memory_allocator_t *const A, avl_bstree_comparator_func_t comparator)
{
	debug_printf_function_trace("T=%p,A=%p,comparator=%p", T, A, comparator);

	function_precondition ( T != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( comparator != NULL );

	avl_bstree_node_t *const root_node = A->allocate(A, sizeof(*root_node));

	if ( unlikely ( root_node == NULL ) )
		return NULL;

	debug_printf_trace("the root node for avl_bstree ‘%s’ (@%p) was successfully allocated at %p with allocator ‘%s’ (@%p).",
							avl_bstree_name(T), T, root_node, memory_allocator_name(A), A);

	T->Root				= root_node;
	T->A 					= A;
	T->key_comparator	= comparator;
	T->size				= 0UL;

	return T;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : avl_bstree_deinit
 * Description   : Reverse work done by the avl_bstree_init function.
 ******************************************************************************************/

static inline void
avl_bstree_deinit (avl_bstree_t *const T)
{
	debug_printf_function_trace("T=%p", T);

	function_precondition ( T != NULL );
	function_precondition ( T->A != NULL );
	function_precondition ( T->A->free != NULL );

//	debug_printf_trace("deleting the root node for avl_bstree ‘%s’ (@%p) at %p with allocator ‘%s’ (@%p).",
//							avl_bstree_name(T), T, root_node, memory_allocator_name(A), A);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_constructor (avl_bstree::constructor)
 * Description   : This is the constructor function for the container class avl_bstree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class avl_bstree_t to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed avl_bstree.
 *                 @parent - The parent of the constructed avl_bstree_t or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the avl_bstree.
 * Return        : A pointer to the newly initialized B+ tree container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed avl_bstree, therefore the memory for the avl_bstree (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
avl_bstree_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const memory_allocator_t *const A = static_cast(associative_container_t*,self)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	avl_bstree_comparator_func_t	key_comparator = va_arg(*vargs, avl_bstree_comparator_func_t);

	assert ( key_comparator != NULL );

	avl_bstree_t *const self_avl_bstree = self;
	/* construction of the avl_bstree's part of the object */
	return avl_bstree_init (self_avl_bstree, A, key_comparator);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_destructor (avl_bstree::destructor)
 * Description   : This is the destructor function for the class avl_bstree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the avl_bstree_t class to be destroyed.
 * Return        : A pointer to a constructed B+ tree (avl_bstree_t whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
avl_bstree_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	avl_bstree_deinit(self);
}

static void *
avl_bstree_container_insert (associative_container_t *const C, void* key, void* e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	avl_bstree_t *const tree = static_cast(avl_bstree_t*,C);
	return avl_bstree_insert(tree, key, e);
}

static void *
avl_bstree_container_remove (associative_container_t *const C, void* key)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	avl_bstree_t *const tree = static_cast(avl_bstree_t*,C);
	return avl_bstree_remove(tree, key);
}

static const_string
avl_bstree_container_name (const associative_container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const avl_bstree_t *const tree = static_cast(avl_bstree_t*,C);
	return avl_bstree_name(tree);
}

static const_string
avl_bstree_container_rename (associative_container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	avl_bstree_t *const tree = static_cast(avl_bstree_t*,C);
	return avl_bstree_rename(tree, name);
}

static size_t
avl_bstree_container_size (const associative_container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const avl_bstree_t *const tree = static_cast(avl_bstree_t*,C);
	return avl_bstree_size(tree);
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
avl_bstree_container_capacity (const associative_container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
//	const avl_bstree_t *const tree = static_cast(avl_bstree_t*,C);
	return 0;
//	return tree->total_size;
}
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
