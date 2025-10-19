
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    Bplus-tree.c                                                                    **
 **  Description: This is an implementation of the B+ tree self-balancing tree data structure     **
 **               (a B-tree with values only at the leaf nodes) invented by Rudolf Bayer and      **
 **               Edward M. McCreight.                                                            **
 ** ____________________________________________________________________________________________  **
 **                                                                                               **
 **  A B+ tree is an N-ary tree with a variable number of children per node.                      **
 **  The B+ tree consists of a root, internal nodes and leaves. The root may be either a leaf or  **
 **  a node with two or more children                                                             **
 **  B+-tree differ from that of B-tree in that in B+-tree only leaf nodes contain the actual key **
 **  values. The non-leaf nodes of the B+-tree are router nodes: Entities of the same type as the **
 **  key values but, unlike in the B-tree, are only used to guide the search in the tree and does **
 **  not store key-value tuple of their own.                                                      **
 **                                                                                               **
 **   See also :                                                                                  **
 **   - "Bayer, Rudolf; McCreight, E. (July 1970), Organization and Maintenance of Large          **
 **     Ordered Indices, Mathematical and Information Sciences Report No. 20, Boeing Scientific   **
 **     Research Laboratories."                                                                   **
 **   - "Bayer, Rudolf (1971), Binary B-Trees for Virtual Memory, Proceedings of 1971 ACM-        **
 **      SIGFIDET Workshop on Data Description, Access and Control, San Diego, California.        **
 ** ____________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

/* --------------------------------------------------------------------------------------------------- */

#include <library/containers/Bplus-tree.h>
#include <utilities/function_macros.h>
#include <utilities/bits_n_bytes_arithmetics.h>
#include <system/configuration.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	Bplus_tree_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		Bplus_tree_destructor	(void *const self);

static void*			Bplus_tree_container_insert	(associative_container_t* C, void* key, void* e);
static void*			Bplus_tree_container_remove	(associative_container_t* C, void* key);

static inline Bplus_tree_t* Bplus_tree_init
	(Bplus_tree_t* T, const __oca_Bplus_tree_container_construction_arguments_t* creation_arguments);

/* _______________________________________________________________________________________________________________________________________
 * Node and leaf utility helper methods */

static inline Bplus_tree_node_t*		allocate_node	(const Bplus_tree_t * tree);
static inline Bplus_tree_node_t*		init_node		(Bplus_tree_node_t * node, bool is_leaf);
static inline void						delete_node		(const Bplus_tree_t * tree, Bplus_tree_node_t * node);

static inline Bplus_tree_leaf_t*		allocate_leaf	(const Bplus_tree_t * tree);
static inline Bplus_tree_leaf_t*		init_leaf		(Bplus_tree_leaf_t * leaf);
static inline void						delete_leaf		(const Bplus_tree_t * tree, Bplus_tree_leaf_t * leaf);

/* _______________________________________________________________________________________________________________________________________
 * Search helper methods */

static inline Bplus_tree_leaf_t*		search_leaf_by_key			(const Bplus_tree_t * tree, const Bplus_tree_key_t key);
static inline void*						search_element_by_key		(const Bplus_tree_t * tree, const Bplus_tree_key_t key);
static unsigned long						search_elements_by_dupkey	(const Bplus_tree_t * tree, const Bplus_tree_key_t key,
																					 void** const elements_tab, size_t max_size);
/* _______________________________________________________________________________________________________________________________________
 * Insert helper methods */

static void*						insert_element_into_leaf (Bplus_tree_t * tree, const Bplus_tree_key_t key, void* e, Bplus_tree_leaf_t * leaf,
																		  unsigned long* out_index);
static Bplus_tree_node_t*		insert_bucket_into_node	(const Bplus_tree_t * tree, Bplus_tree_node_t * bucket,
																		 const Bplus_tree_key_t key, Bplus_tree_node_t * node);
static Bplus_tree_node_t*		insert_node_into_parent	(Bplus_tree_t * tree, Bplus_tree_node_t * node, const Bplus_tree_key_t key,
																		 Bplus_tree_node_t * parent);

/* _______________________________________________________________________________________________________________________________________
 * Remove helper methods */

static Bplus_tree_node_t*		remove_bucket_from_node	 (const Bplus_tree_t * tree, Bplus_tree_node_t * bucket);
static void*						remove_element_from_leaf (const Bplus_tree_t * tree, const Bplus_tree_key_t key, Bplus_tree_leaf_t * leaf);
static Bplus_tree_leaf_t*		remove_leaf_from_node_at (Bplus_tree_t * tree, Bplus_tree_node_t * parent_node, unsigned long index);

static Bplus_tree_node_t*		allocate_parent_for_sibling_nodes (Bplus_tree_t * tree, Bplus_tree_node_t * left_node,
																					  const Bplus_tree_key_t key, Bplus_tree_node_t * right_node);

static Bplus_tree_node_t*		redistribute_buckets_between_nodes (const Bplus_tree_t * tree, Bplus_tree_node_t * node,
																						Bplus_tree_node_t * sibling_node);
static Bplus_tree_leaf_t*		redistribute_elements_between_leaves (const Bplus_tree_t * tree, Bplus_tree_leaf_t * leaf,
																						  Bplus_tree_leaf_t * leaf_sibling);

/* _______________________________________________________________________________________________________________________________________
 * Node splitting helper methods */

static inline Bplus_tree_node_t*		split_node		(Bplus_tree_t * tree, Bplus_tree_node_t * node, Bplus_tree_key_t * middle_key);
static inline Bplus_tree_leaf_t*		split_leaf		(Bplus_tree_t * tree, Bplus_tree_leaf_t * leaf);

/* _______________________________________________________________________________________________________________________________________
 * Node merging helper methods */

static inline Bplus_tree_node_t*		merge_nodes		(Bplus_tree_t * tree, Bplus_tree_node_t * target, Bplus_tree_node_t * sibling,
																 	 const Bplus_tree_key_t key);
static inline Bplus_tree_leaf_t*		merge_leaves	(Bplus_tree_t * tree, Bplus_tree_leaf_t * target, Bplus_tree_leaf_t * sibling);

static Bplus_tree_key_t search_key_range (const Bplus_tree_t *const tree, const Bplus_tree_key_t key, const Bplus_tree_node_t *const node,
														range_t *const found_range);

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */

#define minimum_allowable_node_length_of(tree) (((array_capacity((tree)->root->keys)) >> 1) + 1)

#define search_key_slot(tree, node, key, index)											\
	for ( (index) = 0; (index) < (node)->length; ++(index) ) {						\
		if ( (tree)->key_comparator_fn((key), (node)->keys[(index)]) <= 0 )		\
			break;																					\
	}
#define search_available_key_slot(tree, node, key, index)							\
	for ( (index) = 0; (index) < (node)->length; ++(index) ) {						\
		if ( (tree)->key_comparator_fn((key), (node)->keys[(index)]) <= 0 )		\
			break;																					\
	}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                        _                  ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description definitions (private) ░░░▒▒▓█  |                                   //
 //  V                                                          V                 ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _AssociativeContainerAbstractClass_;

const Bplus_tree_t _BplusTreeContainerClass_ = {
	._baseclass_ = {
		._baseclass_ = {
			.name				= "B+tree",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= Bplus_tree_constructor,
				.destruct	= Bplus_tree_destructor,
				.size			= sizeof(Bplus_tree_t),
				.base			= (type_descriptor_t*) &_AssociativeContainerAbstractClass_,
				.Type			= &_BplusTreeContainerClass_,
			},
		}, /* override the derived superclass container's methods */
		.insert 				= Bplus_tree_container_insert,
		.remove				= Bplus_tree_container_remove,
	},
};

const Bplus_tree_t *const __class_BplusTreeContainer = &_BplusTreeContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : Bplus_tree_init
 * Description   : Initialize a newly allocated Bplus_tree_t and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new Bplus_tree.
 ******************************************************************************************/

static inline Bplus_tree_t*
Bplus_tree_init (Bplus_tree_t *const T, const __oca_Bplus_tree_container_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("T=%p,creation_arguments=%p", T, creation_arguments);

	function_precondition ( T != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( creation_arguments->key_comparator_fn != NULL );

	const memory_allocator_t *const A = static_cast(associative_container_t*,T)->A;

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	Bplus_tree_key_compare_func_t	key_comparator_fn = creation_arguments->key_comparator_fn;
	bool									can_key_dups 		= creation_arguments->allow_key_duplicates;

	function_precondition ( key_comparator_fn != NULL );

	T->key_comparator_fn	= key_comparator_fn;
	T->A 						= A;

	Bplus_tree_node_t *const root = (Bplus_tree_node_t*) allocate_leaf(T);

	if ( unlikely ( root == NULL ) ) {
		debug_printf_trace("ERROR: Could not initialize the B+ tree ‘%s’ (%p)%s%s",
								 object_name(T), T, (root != NULL) ? ": " : "", (root != NULL) ? _error_description(root) : "");
		return NULL;
	}

	debug_printf_trace("the initial memory for B+ tree ‘%s’ (%p) was successfully allocated with allocator ‘%s’ (%p).",
							 object_name(T), T, memory_allocator_name(A), A);

	T->root	= root;
	T->head	= static_cast(Bplus_tree_leaf_t*,root);
	T->tail	= NULL;

	T->allow_key_duplicates = can_key_dups;

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	T->height			= 1UL;	/* number of edges in T */
	T->n_nodes			= 0UL;	/* number of nodes in T */
	T->n_leaves			= 1UL;	/* number of leaves in T (the tree starts with a leaf root) */
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

	debug_printf_trace("the root node for B+ tree ‘%s’ (%p) is at %p.", object_name(T), T, T->root);
	debug_printf_trace("the B+ tree ‘%s’ (%p) has been initialized successfully.", object_name(T), T);

	return T;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : Bplus_tree_deinit
 * Description   : Reverse work done by the Bpls_tree_init function.
 ******************************************************************************************/

static inline void
Bplus_tree_deinit (Bplus_tree_t *const T)
{
	debug_printf_function_trace("T=%p", T);

	function_precondition ( T != NULL );
	function_precondition ( T->A != NULL );
	function_precondition ( T->A->free != NULL );

//	debug_printf_trace("deleting the initial memory allocated for the B+ tree ‘%s’ (%p) at %p with allocator ‘%s’ (%p).",
//							avl_bstree_name(T), T, root_node, memory_allocator_name(A), A);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : Bplus_tree_insert
 * Description   : Add the element @e associated with key @key into the given B+ tree @T.
 ******************************************************************************************/

extern void *
Bplus_tree_insert (Bplus_tree_t* T, const Bplus_tree_key_t key, void* e)
{
	debug_printf_function_trace("T=%p,key=%p,e=%p", T, key, e);

	function_precondition ( T != NULL );
	function_precondition ( T->key_comparator_fn != NULL );

	Bplus_tree_leaf_t *const leaf			= search_leaf_by_key(T, key);
	Bplus_tree_node_t *const leaf_node	= static_cast(Bplus_tree_node_t*,leaf);

	assert ( leaf_node != NULL );
	assert ( leaf_node->is_leaf );

	unsigned long index;

	/* if there is enough space in the designated leaf then just add it to the leaf and exit */
	if ( leaf_node->length < array_capacity(leaf_node->keys) ) {
		void* result = insert_element_into_leaf(T, key, e, leaf, &index);
		if ( unlikely ( result == NULL || _isError(result) ) ) {
			debug_printf_trace("ERROR: Could not insert the element %p (key=%p) into the B+ tree ‘%s’ (%p)%s%s",
									 e, key, object_name(T), T, (result != NULL) ? ": " : "", (result != NULL) ? _error_description(result) : "");
			return (result == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : result;
		}
		return &leaf[index];
	}

	/* Otherwise the leaf has to be split and the tree rebalanced:
	 */

	search_key_slot(T, leaf_node, key, index);
	assert ( index <= leaf_node->length );

	Bplus_tree_leaf_t *const new_leaf		= split_leaf(T, leaf);
	Bplus_tree_node_t *const new_leaf_node	= static_cast(Bplus_tree_node_t*,new_leaf);

	if ( unlikely ( _isErrorOrNull ( new_leaf ) ) ) {
		debug_printf_trace("ERROR: Could not split the leaf node %p of the B+ tree ‘%s’ (%p)%s%s",
								 leaf, object_name(T), T, (new_leaf != NULL) ? ": " : "", (new_leaf != NULL) ? _error_description(new_leaf) : "");
		return new_leaf;
	}

	Bplus_tree_leaf_t *const leaf_selector =
		(index > (array_capacity(leaf_node->keys) >> 1)) ? new_leaf : leaf;

	void* result = insert_element_into_leaf(T, key, e, leaf_selector, &index);

	if ( unlikely ( result == NULL || _isError(result) ) ) {
		debug_printf_trace("ERROR: Could not insert the element %p (key=%p) into the B+ tree ‘%s’ (%p)%s%s",
								 e, key, object_name(T), T, (result != NULL) ? ": " : "", (result != NULL) ? _error_description(result) : "");
		delete_leaf(T, new_leaf);
		return (result == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : result;
	}

	assert ( new_leaf_node->parent.ptr == leaf_node->parent.ptr );

/* TODO: FIX TAIL UPDATE */

//	const Bplus_tree_leaf_t* tail_leaf = new_leaf;

//	while ( static_cast(Bplus_tree_node_t*,tail_leaf)->right != NULL )
//		tail_leaf = static_cast(Bplus_tree_node_t*,tail_leaf)->right;

	T->tail = new_leaf;

	if ( leaf_node->parent.ptr == NULL ) {
		assert ( leaf_node == T->root );
		void *const result = allocate_parent_for_sibling_nodes(T, leaf_node, new_leaf_node->keys[0], new_leaf_node);
		if ( unlikely ( result == NULL || _isError(result) ) ) {
			debug_printf_trace("ERROR: Could not allocate new parent node for B+ tree ‘%s’ (%p)%s%s",
									 object_name(T), T, (result != NULL) ? ": " : "", (result != NULL) ? _error_description(result) : "");
			return likely ( result != NULL ) ? leaf : NULL;
		}
		return leaf;
	}

	if ( unlikely ( insert_node_into_parent(T, new_leaf_node, new_leaf_node->keys[0], new_leaf_node->parent.ptr) == NULL ) ) {
		debug_printf_trace("ERROR: Could not insert the element %p into the B+ tree ‘%s’ (%p)%s%s.",
								 e, object_name(T), T,  (result != NULL) ? ": " : "", (result != NULL) ? _error_description(result) : "");
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	assert ( T->root != NULL );
	assert ( T->root->parent.ptr == NULL );

	return &leaf_selector[index];
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : Bplus_tree_remove
 * Description   : Remove an element from the given B+ tree data structure.
 ******************************************************************************************/

extern void*
Bplus_tree_remove (Bplus_tree_t* T, const Bplus_tree_key_t key)
{
	debug_printf_function_trace("T=%p,key=%p", T, key);

	function_precondition ( T != NULL );
	function_precondition ( T->A != NULL );
	function_precondition ( T->A->free != NULL );
	function_precondition ( T->root != NULL );

	Bplus_tree_leaf_t *const leaf			= search_leaf_by_key(T, key);
	Bplus_tree_node_t *const leaf_node	= static_cast(Bplus_tree_node_t*,leaf);

	assert ( leaf != NULL );

	const void *const e = remove_element_from_leaf(T, key, leaf);

	if ( e == NULL )
		return NULL;

	if ( leaf_node->length >= minimum_allowable_node_length_of(T) || leaf_node == T->root )
		return (void*) e;

	assert ( leaf_node->parent.ptr != NULL );
	assert ( !leaf_node->parent.ptr->is_leaf );
	assert ( leaf_node->parent.ptr->buckets != NULL );
	assert ( leaf_node->parent.ptr->buckets[leaf_node->parent.index] == leaf_node );

	const unsigned long leaf_node_i		= leaf_node->parent.index;
	const unsigned long leaf_sibling_i	= (leaf_node_i >= leaf_node->parent.ptr->length) ? leaf_node_i - 1 : leaf_node_i + 1;

	Bplus_tree_node_t *const leaf_sibling_node = leaf_node->parent.ptr->buckets[leaf_sibling_i];

	assert ( leaf_sibling_node != NULL );
	assert ( leaf_sibling_node->parent.ptr != NULL && leaf_sibling_node->parent.ptr == leaf_node->parent.ptr );

	if ( leaf_sibling_node != NULL && (leaf_node->length + leaf_sibling_node->length) > array_capacity(leaf_node->keys) ) {
		Bplus_tree_leaf_t *const leaf_sibling = static_cast(Bplus_tree_leaf_t*,leaf_sibling_node);
		redistribute_elements_between_leaves(T, leaf, leaf_sibling);
		return (void*) e;
	}

	remove_leaf_from_node_at(T, leaf_node->parent.ptr, leaf_node_i);

	return (void*) e;
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : Bplus_tree_search
 * Description   : Search the given B+ tree for a specific key and return the associated element.
 ************************************************************************************************/

extern void*
Bplus_tree_search (const Bplus_tree_t *const T, const Bplus_tree_key_t key)
{
	debug_printf_function_trace("T=%p,key=%p", T, key);
	function_precondition ( T != NULL );
	function_precondition ( T->key_comparator_fn != NULL );
	return search_element_by_key (T, key);
	search_elements_by_dupkey (T, key, NULL, 0);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : Bplus_tree_search_range
 * Description   : Search the given B+ tree for a range of keys and return the associated elements.
 ****************************************************************************************************/

extern unsigned long
Bplus_tree_search_range (const Bplus_tree_t *const T, Bplus_tree_key_t lower_key, Bplus_tree_key_t upper_key,
								 void** E, unsigned long max_length)
{
	debug_printf_function_trace("T=%p,lower_key=%p,upper_key=%p,E=%p,max_length=%lu",
										T, lower_key, upper_key, E, max_length);

	function_precondition ( T != NULL );
	function_precondition ( T->key_comparator_fn != NULL );
	function_precondition ( E != NULL );

	bool open_interval = false;
	if ( T->key_comparator_fn(lower_key, upper_key) > 0 ) {
		open_interval = true;
		const Bplus_tree_key_t saved_lower_key = lower_key;
		lower_key = upper_key;
		upper_key = saved_lower_key;
	}

	const Bplus_tree_leaf_t *const l_leaf			= search_leaf_by_key(T, lower_key);
	const Bplus_tree_node_t *const l_leaf_node	= static_cast(Bplus_tree_node_t*,l_leaf);
	const Bplus_tree_leaf_t *const u_leaf			= search_leaf_by_key(T, upper_key);
	const Bplus_tree_node_t *const u_leaf_node	= static_cast(Bplus_tree_node_t*,u_leaf);

	assert ( l_leaf != NULL );
	assert ( u_leaf != NULL );

	/* Completely out of range? */
	if (	  T->key_comparator_fn(upper_key, l_leaf_node->keys[0]) < 0
		  || T->key_comparator_fn(lower_key, u_leaf_node->keys[u_leaf_node->length - 1]) > 0 )
		return 0;

	unsigned long lower_i = 0;

	while ( lower_i < l_leaf_node->length ) {
		if ( T->key_comparator_fn(lower_key, l_leaf_node->keys[lower_i]) <= 0 ) break;
		lower_i++;
	}

	if ( lower_i == l_leaf_node->length )
		return 0;

	unsigned long upper_i = 0;

	while ( upper_i < u_leaf_node->length ) {
		if ( T->key_comparator_fn(upper_key, u_leaf_node->keys[upper_i]) <= 0 ) break;
		upper_i++;
	}

	if ( upper_i == u_leaf_node->length )
		upper_i = u_leaf_node->length - 1;

	unsigned long index_E = 0;

	if ( open_interval ) {
		for ( const Bplus_tree_leaf_t* leaf_p = T->head;
				leaf_p != l_leaf && index_E < max_length;
				leaf_p = static_cast(Bplus_tree_node_t*,leaf_p)->right )
		{
			assert ( (leaf_p != T->tail && static_cast(Bplus_tree_node_t*,leaf_p)->right != NULL) || leaf_p == T->tail );
			const Bplus_tree_node_t *const leaf_p_node = static_cast(Bplus_tree_node_t*,leaf_p);
			for ( unsigned long index = 0, end_length = min(leaf_p_node->length, max_length - index_E); index < end_length; ++index )
				E[index_E++] = leaf_p_node->elements[index];
		}
		for ( unsigned long index = 0, end_length = min(lower_i + 1, max_length - index_E); index < end_length; ++index )
			E[index_E++] = l_leaf_node->elements[index];
		for ( unsigned long index = upper_i, end_length = min(u_leaf_node->length, index + max_length - index_E); index < end_length; ++index )
			E[index_E++] = u_leaf_node->elements[index];
		for ( const Bplus_tree_leaf_t* leaf_p = u_leaf_node->right;
				index_E < max_length && leaf_p != NULL; /* instead of != T->tail so the tail node is included */
				leaf_p = static_cast(Bplus_tree_node_t*,leaf_p)->right )
		{
			assert ( (leaf_p != T->tail && static_cast(Bplus_tree_node_t*,leaf_p)->right != NULL) || leaf_p == T->tail );
			const Bplus_tree_node_t *const leaf_p_node = static_cast(Bplus_tree_node_t*,leaf_p);
			for ( unsigned long index = 0, end_length = min(leaf_p_node->length, max_length - index_E); index < end_length; ++index )
				E[index_E++] = leaf_p_node->elements[index];
		}
	} else {
		for ( unsigned long index = lower_i,
					end_length = min(u_leaf != l_leaf ? l_leaf_node->length : upper_i + 1, index + max_length - index_E);
				index < end_length;
				++index )
		{
			E[index_E++] = l_leaf_node->elements[index];
		}
		if ( u_leaf != l_leaf ) {
			for ( const Bplus_tree_leaf_t* leaf_p = l_leaf_node->right;
					leaf_p != u_leaf && index_E < max_length && leaf_p != NULL; /* instead of != T->tail so the tail node is included */
					leaf_p = static_cast(Bplus_tree_node_t*,leaf_p)->right )
			{
				assert ( (leaf_p != T->tail && static_cast(Bplus_tree_node_t*,leaf_p)->right != NULL) || leaf_p == T->tail );
				const Bplus_tree_node_t *const leaf_p_node = static_cast(Bplus_tree_node_t*,leaf_p);
				for ( unsigned long index = 0, end_length = min(leaf_p_node->length, max_length - index_E); index < end_length; ++index )
					E[index_E++] = leaf_p_node->elements[index];
			}
			for ( unsigned long index = 0, end_length = min(upper_i + 1, max_length - index_E); index < end_length; ++index )
				E[index_E++] = u_leaf_node->elements[index];
		}
	}

	return index_E;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                           _                                                 //
 //  |  Node and Leaf Utility Functions (private)  |                                                //
 //  V                                             V                                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : allocate_node / allocate_leaf
 * Description   : Allocate a new B+ tree node / leaf.
 * ---------------------------------------------------------------------------------------------------
 * Parameters    : @tree - The tree from which to allocate a new node / leaf.
 * Return        : A pointer to a new (uninitialized) node / leaf.
 * ---------------------------------------------------------------------------------------------------
 * Notes         : The node / leaf returned is -not- initialized; use init_node/leaf to
 *                 properly initialize the node / leaf before use.
 *****************************************************************************************************/

static inline Bplus_tree_node_t*
allocate_node (const Bplus_tree_t *const tree)
{
	debug_printf_function_trace("tree=%p", tree);

	function_precondition ( tree != NULL );
	function_precondition ( tree->A != NULL );
	function_precondition ( tree->A->allocate != NULL );

	Bplus_tree_node_t *const node = tree->A->allocate(tree->A, sizeof(*node));

	if ( unlikely ( node == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate new node for B+ tree ‘%s’ (%p)%s%s",
								 object_name(tree), tree, (node != NULL) ? ": " : "", (node != NULL) ? _error_description(node) : "");
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	return init_node (node, false);
}

static inline Bplus_tree_leaf_t*
allocate_leaf (const Bplus_tree_t *const tree)
{
	debug_printf_function_trace("tree=%p", tree);

	function_precondition ( tree != NULL );

	const memory_allocator_t *const A = tree->A;
	assert ( A != NULL );

	Bplus_tree_leaf_t *const leaf = A->allocate(A, sizeof(*leaf));

	if ( unlikely ( leaf == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate new leaf node for B+ tree ‘%s’ (%p)%s%s",
								 object_name(tree), tree, (leaf != NULL) ? ": " : "", (leaf != NULL) ? _error_description(leaf) : "");
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	return init_leaf (leaf);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : init_node / init_leaf
 * Description   : Initialize an allocated tree node / leaf and prepare it to be attached to the tree.
 * ---------------------------------------------------------------------------------------------------
 * Parameters    : @node / @leaf - The node / leaf to be initialized.
 *                 @is_leaf      - Whether or not to initialize the given @node to be a leaf.
 * Return        : A pointer to a initialized @node / @leaf.
 * ---------------------------------------------------------------------------------------------------
 * Notes         : The memory pointed to be @node / @leaf should already been allocated.
 *****************************************************************************************************/

static inline Bplus_tree_node_t*
init_node (Bplus_tree_node_t *const node, bool is_leaf)
{
	debug_printf_function_trace("node=%p,is_leaf=%d", node, is_leaf);

	function_precondition ( node != NULL );

	node->is_leaf			= is_leaf;
	node->length			= 0;
	node->parent.ptr		= NULL;
	node->parent.index	= 0;

	return node;
}

static inline Bplus_tree_leaf_t*
init_leaf (Bplus_tree_leaf_t *const leaf)
{
	debug_printf_function_trace("leaf=%p", leaf);
	function_precondition ( leaf != NULL );

	Bplus_tree_node_t *const leaf_node = static_cast(Bplus_tree_node_t*,leaf);

	init_node(leaf_node, true);
	leaf->left = leaf_node->right = NULL;

	assert ( leaf_node->is_leaf );

	return leaf;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : delete_node / delete_leaf
 * Description   : Release resources associated with a given tree's node / leaf and the memory allocated
 *                 for the node / leaf itself.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @node / @leaf - The node / leaf to delete.
 *                 @tree         - The tree from which to delete the given node / leaf.
 * Return        : None.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The memory pointed to by the node / leaf is no longer valid after the function returns.
 *********************************************************************************************************/

static inline void
delete_node (const Bplus_tree_t *const tree, Bplus_tree_node_t *const node)
{
	debug_printf_function_trace("tree=%p,node=%p", tree, node);

	if ( unlikely ( node == NULL ) )
		return;

	function_precondition ( tree != NULL );
	function_precondition ( tree->A != NULL );
	function_precondition ( tree->A->free != NULL );
	function_precondition ( !node->is_leaf );

	node->parent.ptr = NULL;
	tree->A->free(tree->A, node);
}

static inline void
delete_leaf (const Bplus_tree_t *const tree, Bplus_tree_leaf_t *const leaf)
{
	debug_printf_function_trace("tree=%p,leaf=%p", tree, leaf);

	if ( unlikely ( leaf == NULL ) )
		return;

	function_precondition ( tree != NULL );
	function_precondition ( tree->A != NULL );
	function_precondition ( tree->A->free != NULL );

	const Bplus_tree_node_t *const leaf_node = static_cast(Bplus_tree_node_t*,leaf);

	function_precondition ( leaf_node->is_leaf );

	if ( leaf->left != NULL )
		static_cast(Bplus_tree_node_t*,leaf->left)->right = leaf_node->right;

	if ( leaf_node->right != NULL )
		leaf_node->right->left = leaf->left;

	tree->A->free(tree->A, leaf);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                                               //
 //  |  Node and Leaf Insertion Functions (private)  |                                              //
 //  V                                               V                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : insert_element_into_leaf
 * Description   : Add a new element into a B+ tree leaf.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree  - The B+ tree to add the new element to.
 *                 @key   - The associated key of the element to add.
 *                 @e     - Reference (pointer) to the element to add.
 *                 @leaf  - The B+ tree leaf into which to attach the element to.
 * Return        : A pointer to the elemented added (@e) or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *                 You should verify that the leaf the new element should be added to has a free slot for
 *                 it before calling this function.
 *********************************************************************************************************/

static void *
insert_element_into_leaf (Bplus_tree_t *const tree, const Bplus_tree_key_t key, void* e, Bplus_tree_leaf_t* leaf,
								  unsigned long *const out_index)
{
	debug_printf_function_trace("tree=%p,key=%p,e=%p,leaf=%p,out_index=%p", tree, key, e, leaf, out_index);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( leaf != NULL );
	function_precondition ( out_index != NULL );

	Bplus_tree_node_t *const leaf_node = static_cast(Bplus_tree_node_t*,leaf);

	function_precondition ( leaf_node->is_leaf );
	function_precondition ( leaf_node->length < array_capacity(leaf_node->keys) );

	unsigned long index = 0;
	search_available_key_slot(tree, leaf_node, key, index);

	assert ( index < array_capacity(leaf_node->keys) );
	assert ( index <= leaf_node->length );

	debug_printf_trace("Adding the element %p associated with key %p to leaf node (p=%p,length=%lu) of B+ tree ‘%s’ (%p)...",
							 e, key, leaf_node, leaf_node->length, object_name(tree), tree);

	if ( leaf_node->length > 0 && index < leaf_node->length && !tree->allow_key_duplicates && tree->key_comparator_fn(key, leaf_node->keys[index]) == 0 ) {
		define_function_error(__lib_Bplus_tree_status_X_DuplicateKeysNotAllowed, "The key is already exist (duplicates are not allowed)");
		return _MkError(function_error_reference(__lib_Bplus_tree_status_X_DuplicateKeysNotAllowed));
	}

	/* index <= leaf_node->length < array_capacity(leaf_node->keys) = array_capacity(leaf_node->elements) --> */
	/* --> max_index + 1 <= leaf_node->length < array_capacity(leaf_node->keys) = array_capacity(leaf_node->elements) -->
		--> (*) max_index + 1 < array_capacity(leaf_node->keys) = array_capacity(leaf_node->elements) -->
		--> max_index + 1 < array_capacity(leaf_node->elements) -->
		--> (*) max_index + 1 < array_capacity(leaf_node->elements) */

	memmove(
		&leaf_node->keys[index + 1],
		&leaf_node->keys[index],
		(leaf_node->length - index) * sizeof(leaf_node->keys[0]));

	memmove(
		&leaf_node->elements[index + 1],
		&leaf_node->elements[index],
		(leaf_node->length - index) * sizeof(leaf_node->elements[0]));

	leaf_node->keys[index]		= key;
	leaf_node->elements[index]	= e;

	leaf_node->length++;
	assert ( leaf_node->length > 0 );

	debug_printf_trace("Added the element (element=%p,key=%p) to leaf node (p=%p,index=%lu,length=%lu) of B+ tree (p=%p,name=‘%s’).",
							 e, key, leaf_node, index, leaf_node->length, tree, object_name(tree));

	*out_index = index;
	return (void *) e;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : insert_bucket_into_node
 * Description   : Add a new bucket <keys,nodes> tuple into a B+ tree node.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree   - The B+ tree to add the new bucket to.
 *                 @bucket - Reference (pointer) to the bucket to add.
 *                 @key    - The associated key of the bucket to add.
 *                 @node   - The B+ tree node to which the bucket will be attached.
 * Return        : A pointer to the bucket added (@bucket) or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *                 You should verify that the node the bucket should be added to has a free bucket for it
 *                 before calling this function.
 *********************************************************************************************************/

static Bplus_tree_node_t *
insert_bucket_into_node (const Bplus_tree_t *const tree, Bplus_tree_node_t* bucket, const Bplus_tree_key_t key, Bplus_tree_node_t* node)
{
	debug_printf_function_trace("tree=%p,bucket=%p,key=%p,node=%p", tree, bucket, key, node);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( bucket != NULL );
	function_precondition ( node != NULL );
	function_precondition ( !node->is_leaf );
	function_precondition ( node->length < array_capacity(node->keys) );

	unsigned long index = 0;
	search_available_key_slot(tree, node, key, index);

	assert ( index < array_capacity(node->keys) );
	assert ( index <= node->length );
	assert ( (node->length > index && index + 1 < array_capacity(node->keys)) || node->length == index );
	assert ( (node->length > index && index + 2 < array_capacity(node->buckets)) || node->length == index );


	debug_printf_trace("Adding the node %p with associated key %p to bucket node (p=%p,length=%lu) of B+ tree ‘%s’ (%p)...",
							 node, key, bucket, bucket->length, object_name(tree), tree);

	if ( !tree->allow_key_duplicates && key == node->keys[index] ) {
		define_function_error(__lib_Bplus_tree_status_X_DuplicateKeysNotAllowed, "The key is already exist (duplicates are not allowed)");
		return _MkError(function_error_reference(__lib_Bplus_tree_status_X_DuplicateKeysNotAllowed));
	}

	/* index < node->length < array_capacity(node->keys) = array_capacity(node->bucket) - 1 --> */
	/* --> max_index + 1 = node->length < array_capacity(node->keys) = array_capacity(node->bucket) - 1 -->
		--> (*) max_index + 1 < array_capacity(node->keys) = array_capacity(node->bucket) - 1 -->
		--> max_index + 1 < array_capacity(node->bucket) - 1 -->
		--> (*) max_index + 2 < array_capacity(node->bucket) */

	memmove(&node->keys[index + 1], &node->keys[index], (node->length - index) * sizeof(node->keys[0]));
	memmove(&node->buckets[index + 2], &node->buckets[index + 1], (node->length - index) * sizeof(node->buckets[0]));

	node->keys[index]				= key;
	node->buckets[index + 1]	= bucket;

	bucket->parent.ptr	= node;
	bucket->parent.index	= index + 1;
	assert ( bucket->parent.index > 0 );

	node->length++;
	assert ( node->length > 0 );

	for ( unsigned char i = index + 2; i <= node->length; ++i )
		node->buckets[i]->parent.index = i;

	function_postcondition ( node->buckets[bucket->parent.index] == bucket );
	function_postcondition ( node->length <= array_capacity(node->keys) );

	debug_printf_trace("Added the node (p=%p,bucket=%p,key=%p) to node (p=%p,index=%lu,length=%lu) of B+ tree (p=%p,name=‘%s’).",
							 node, bucket, key, node, index, node->length, tree, object_name(tree));

	return bucket;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : insert_node_into_parent
 * Description   : Add a node into a parent node recursively (but implemented iteratively) splitting
 *                 parent nodes until one with enough slots (buckets and keys) is found or splitting the
 *                 root and turn it into two (internal) node and generating a new root for the tree.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree   - The B+ tree to add the new element to.
 *                 @node   - The B+ tree node to add.
 *                 @key    - The associated key of the node to add.
 *                 @parent - The parent node which the node @node should be added to.
 * Return        : A pointer to the parent node (@parent) or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *                 You should verify that the leaf the new element should be added to has a free slot for
 *                 it before calling this function.
 *********************************************************************************************************/

static Bplus_tree_node_t *
insert_node_into_parent (Bplus_tree_t *const tree, Bplus_tree_node_t* node, Bplus_tree_key_t key, Bplus_tree_node_t* parent)
{
	debug_printf_function_trace("tree=%p,node=%p,key=%p,parent=%p", tree, node, key, parent);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( node != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( !parent->is_leaf );

	void* result = NULL;

	Bplus_tree_node_t* left_parent	= parent;
	Bplus_tree_node_t* right_parent	= NULL;

	while ( parent != NULL && parent->length >= array_capacity(parent->keys) ) {

		unsigned long index;
		search_key_slot(tree, parent, key, index);
		assert ( index <= parent->length );

		Bplus_tree_key_t middle_key;
		Bplus_tree_node_t *const new_parent = split_node(tree, parent, &middle_key);

		if ( unlikely ( (new_parent == NULL || _isError(new_parent)) ) )
			return (new_parent == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : new_parent;

		assert ( new_parent->parent.ptr == parent->parent.ptr );

		Bplus_tree_node_t *const parent_selector =
			 (index > (array_capacity(parent->keys) >> 1)) ? new_parent : parent;

		if ( unlikely ( (result = insert_bucket_into_node(tree, node, key, parent_selector)) == NULL || _isError(result) ) )
			return (result == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : result;

		left_parent 	= parent;
		node				= right_parent	= new_parent;
		parent			= parent->parent.ptr;
		key				= middle_key;
	}

	if ( parent == NULL )
		return allocate_parent_for_sibling_nodes(tree, left_parent, key, right_parent);
	else if ( unlikely ( (result = insert_bucket_into_node(tree, node, key, parent)) == NULL || _isError(result) ) )
		return (result == NULL) ? _MkError(__sys_Status_ERROR_General_Fault) : result;

	function_postcondition ( parent != NULL );
	function_postcondition ( parent->length <= array_capacity(parent->keys) );
	function_postcondition ( !parent->is_leaf );

	return parent;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                           _                                                 //
 //  |  Node and Leaf Removal Functions (private)  |                                                //
 //  V                                             V                                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : remove_bucket_from_node / remove_element_from_leaf
 * Description   : Remove a bucket / element from a given node / leaf a node.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree         - The B+ tree to remove the bucket / element from.
 *                 @node / @leaf - The node / leaf in which the bucket / element is placed.
 *                 @index        - The index of the bucket / element to remove.
 * Return        : A pointer to the bucket / element removed.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *********************************************************************************************************/

static inline Bplus_tree_node_t *
remove_bucket_from_node (const Bplus_tree_t *const tree, Bplus_tree_node_t *const bucket)
{
	debug_printf_function_trace("tree=%p,bucket=%p", tree, bucket);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( bucket != NULL );
	function_precondition ( bucket->parent.ptr != NULL );

	Bplus_tree_node_t* const parent = bucket->parent.ptr;
	const unsigned long index = bucket->parent.index;

	function_precondition ( parent->buckets[index] == bucket );

	if ( index < parent->length ) {
		/* node->length - max_index = node->length - node->length = 0 */
		assert ( parent->length > index );
		assert ( parent->length >= index + 1 );
		assert ( parent->length - index <= array_capacity(parent->buckets) );
		if ( index >= 1 )
			memmove(&parent->keys[index - 1], &parent->keys[index], (parent->length - index) * sizeof(parent->keys[0]));
		memmove(&parent->buckets[index], &parent->buckets[index + 1], (parent->length - index) * sizeof(parent->buckets[0]));
		function_postcondition ( parent->buckets[bucket->parent.index] != bucket );
	}

	assert ( parent->length > 0 );
	parent->length--;

	for ( unsigned long i = index; i <= parent->length; ++i )
		parent->buckets[i]->parent.index = i;

	return bucket;
}

static inline void *
remove_element_from_leaf (const Bplus_tree_t *const tree, const Bplus_tree_key_t key, Bplus_tree_leaf_t* leaf)
{
	debug_printf_function_trace("tree=%p,key=%p,leaf=%p", tree, key, leaf);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( leaf != NULL );

	Bplus_tree_node_t *const leaf_node	= static_cast(Bplus_tree_node_t*,leaf);

	function_precondition ( leaf_node->is_leaf );

	unsigned long index = 0;

	while ( index < leaf_node->length ) {
		if ( tree->key_comparator_fn(key, leaf_node->keys[index]) == 0 ) break;
		index++;
	}

	if ( index == leaf_node->length )
		return NULL;

	assert ( index < leaf_node->length );
	assert ( index + 1 <= leaf_node->length );

	const void* const e = leaf_node->elements[index];

	/* node->length - max_index - 1 =
		 = node->length - (node->length - 1) - 1 =
		 = node->length - node->length + 1 - 1 = 0 */

	memmove(
		&leaf_node->keys[index],
		&leaf_node->keys[index + 1],
		(leaf_node->length - index - 1) * sizeof(leaf_node->keys[0]));

	memmove(
		&leaf_node->elements[index],
		&leaf_node->elements[index + 1],
		(leaf_node->length - index - 1) * sizeof(leaf_node->elements[0]));

	assert ( leaf_node->length > 0 );
	leaf_node->length--;

	debug_printf_function_output_trace("tree=%p,key=%p,leaf=%p", "index=%lu,e=%p,leaf_node->length=%u",
												  tree, key, leaf, index, e, leaf_node->length);

	return (void*) e;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : remove_leaf_from_node_at
 * Description   : Remove a leaf from a given node at a specific bucket's index.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree  - The B+ tree whose leaf node is to be removed.
 *                 @node  - The B+ tree node to remove the leaf from.
 *                 @index - The index into the @node's buckets of the leaf to be removed.
 * Return        : A pointer to the removed @leaf or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *********************************************************************************************************/

static inline Bplus_tree_leaf_t *
remove_leaf_from_node_at (Bplus_tree_t *const tree, Bplus_tree_node_t *const parent_node, unsigned long index)
{
	debug_printf_function_trace("tree=%p,parent_node=%p,index=%lu", tree, parent_node, index);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( parent_node != NULL );
	function_precondition ( !parent_node->is_leaf );
	function_precondition ( parent_node->length > 0 );
	function_precondition ( index <= parent_node->length );

	if ( index >= parent_node->length ) index = parent_node->length - 1;	/* rightmost? */
	unsigned long sibling_i = index + 1;
	assert ( sibling_i > 0 );

	Bplus_tree_node_t *const leaf_node	= parent_node->buckets[index];
	Bplus_tree_leaf_t *const leaf			= static_cast(Bplus_tree_leaf_t*,leaf_node);

	assert ( leaf_node != NULL );
	assert ( leaf_node->is_leaf );
	assert ( leaf_node->parent.ptr != NULL && leaf_node->parent.ptr == parent_node );

	Bplus_tree_node_t* sibling_node	= parent_node->buckets[sibling_i];
	Bplus_tree_leaf_t* sibling_leaf	= static_cast(Bplus_tree_leaf_t*,sibling_node);

	assert ( sibling_node != NULL );
	assert ( sibling_node != leaf_node );
	assert ( sibling_node->is_leaf );
	assert ( sibling_node->parent.ptr != NULL && sibling_node->parent.ptr == leaf_node->parent.ptr );

	assert ( (leaf_node->length + sibling_node->length) <= array_capacity(leaf_node->keys) );

	/* merge the sibling leaf @sibling_leaf into its sibling @leaf and removing it from the B+ tree */

	remove_bucket_from_node(tree, sibling_node);
	merge_leaves(tree, leaf, sibling_leaf);

	/* merge the rest of the B+ tree nodes up the tree as required */

	Bplus_tree_node_t* node = parent_node;

	for ( ; node->parent.ptr != NULL && node->length < (minimum_allowable_node_length_of(tree) - 1); node = node->parent.ptr ) {

		assert ( node != NULL );
		assert ( node->parent.ptr->buckets[node->parent.index] == node );

		index				= node->parent.index;
		sibling_i		= (index >= node->parent.ptr->length) ? index - 1 : index + 1;	/* rightmost? */
		sibling_node	= node->parent.ptr->buckets[sibling_i];

		assert ( sibling_node != NULL );
		assert ( sibling_node != node );
		assert ( sibling_node->parent.ptr != NULL && sibling_node->parent.ptr == node->parent.ptr );
		assert ( !sibling_node->is_leaf );

		/* handle situations where the buckets left can be divided between the node and its sibling */
		if ( (node->length + sibling_node->length) >= array_capacity(node->keys) ) {
			redistribute_buckets_between_nodes(tree, node, sibling_node);
			break;
		}

		if ( index > sibling_i ) {
			Bplus_tree_node_t *const p = node;
			node = sibling_node;
			sibling_node = p;
			index = sibling_i;
		}

		const Bplus_tree_key_t key = sibling_node->parent.ptr->keys[index];

		remove_bucket_from_node(tree, sibling_node);
		merge_nodes(tree, node, sibling_node, key);
		assert ( node->length >= minimum_allowable_node_length_of(tree) );
	}

	assert ( node != NULL );

	/* handle situations where the root of the B+ tree has been reached */
	if ( node == tree->root && node->length == 0 ) {

		assert ( !tree->root->is_leaf );
		assert ( tree->root->buckets[0] != NULL );

		Bplus_tree_node_t *const new_root = tree->root->buckets[0];
		if ( new_root->is_leaf )
			static_cast(Bplus_tree_leaf_t*,new_root)->left = new_root->right = NULL;

		new_root->parent.ptr = NULL;
		tree->A->free(tree->A, tree->root);
		node = tree->root = new_root;
	}

	assert ( leaf_node->length >= 1 );
	assert ( (node != tree->root && node->length >= (minimum_allowable_node_length_of(tree) - 1))
				|| (node == tree->root && node->length >= 1) );

	return leaf;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                          _                                                  //
 //  |  Node and Leaf Search Functions (private)  |                                                 //
 //  V                                            V                                                 //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : search_leaf_by_key / search_element_by_key
 * Description   : Return a leaf containing a given key / an element associated with a given key.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @tree - The B+ tree to search for the leaf / element.
 *                 @key  - The key associated with the required leaf / element.
 * Return        : A pointer to the required leaf / element or NULL if the leaf / element could not be found.
 * ----------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 ************************************************************************************************************/

static inline Bplus_tree_leaf_t*
search_leaf_by_key (const Bplus_tree_t *const tree, const Bplus_tree_key_t key)
{
	debug_printf_function_trace("tree=%p,key=%p", tree, key);

	function_precondition ( tree != NULL );
	function_precondition ( tree->root != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );

	unsigned long index = 0;
	const Bplus_tree_node_t* node = tree->root;

	while ( !node->is_leaf ) {

		assert ( node->length <= array_capacity(node->keys) );

		search_key_slot(tree, node, key, index);
		assert ( index <= node->length );

		node = node->buckets[index];
		assert ( node != NULL );
	}

	debug_printf_function_output_trace("tree=%p,key=%p", "leaf=%p,index=%lu,length=%lu", tree, key, node, index, node->length);

	function_postcondition ( node != NULL );
	function_postcondition ( node->is_leaf );

	return static_cast(Bplus_tree_leaf_t*,node);
}

static inline void*
search_element_by_key (const Bplus_tree_t *const tree, const Bplus_tree_key_t key)
{
	debug_printf_function_trace("tree=%p,key=%p", tree, key);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );

	const Bplus_tree_node_t *const leaf_node = static_cast(Bplus_tree_node_t*,search_leaf_by_key(tree, key));

	assert ( leaf_node != NULL );
	assert ( leaf_node->is_leaf );

	unsigned long index = 0;

	while ( index < leaf_node->length ) {
		if ( tree->key_comparator_fn(key, leaf_node->keys[index]) == 0 ) break;
		index++;
	}

	if ( index == leaf_node->length )
		return NULL;

	debug_printf_function_output_trace("tree=%p,key=%p", "element=%p,index=%lu,length=%lu", tree, key, leaf_node->elements[index], index, leaf_node->length);

	return leaf_node->elements[index];
}

static unsigned long
search_elements_by_dupkey (const Bplus_tree_t *const tree, const Bplus_tree_key_t key, void ** elements_tab, size_t max_length)
{
	debug_printf_function_trace("tree=%p,key=%p,elements_tab=%p,max_length=%lu", tree, key, elements_tab, max_length);

	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( elements_tab != NULL );
	function_precondition ( max_length > 0 );

	unsigned long index = 0;
	const Bplus_tree_leaf_t* leaf = search_leaf_by_key(tree, key);

	while ( leaf != NULL ) {

		const Bplus_tree_node_t *const leaf_node = static_cast(Bplus_tree_node_t*,leaf);
		assert ( leaf_node->is_leaf );

		range_t index_range;
		if ( search_key_range(tree, key, leaf_node, &index_range) == NULL )
			break;

		for ( ; index_range.lower_i <= index_range.upper_i && index < max_length; ++index_range.lower_i )
			elements_tab[index++] = leaf_node->elements[index_range.lower_i];

		leaf = leaf_node->right;
	}

	function_postcondition ( index <= max_length );

	return index;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : allocate_parent_for_sibling_nodes
 * Description   : Allocate a new parent for two sibling nodes @left and @right separated by key @key.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree       - The B+ tree to which to add the new parent node.
 *                 @left_node  - The left node whose parent will be replaced (created).
 *                 @key        - The key to be placed between the two nodes.
 *                 @right_node - The right node whose parent will be replaced (created).
 * Return        : A pointer to the new parent node or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *********************************************************************************************************/

static inline Bplus_tree_node_t *
allocate_parent_for_sibling_nodes (Bplus_tree_t *const tree, Bplus_tree_node_t* left_node,
											  const Bplus_tree_key_t key, Bplus_tree_node_t* right_node)
{
	debug_printf_function_trace("tree=%p,left_node=%p,key=%p,right_node=%p",
		tree, left_node, key, right_node);

	function_precondition ( tree != NULL );
	function_precondition ( left_node != NULL );
	function_precondition ( right_node != NULL );

	Bplus_tree_node_t *const parent = allocate_node(tree);

	if ( unlikely ( parent == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate a new node for parenting a new sibling node of B+ tree %p.", tree);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	assert ( !parent->is_leaf );

	parent->keys[0]		= key;
	parent->buckets[0]	= left_node;
	parent->buckets[1]	= right_node;
	parent->parent.ptr	= NULL;
	parent->length			= 1;

	left_node->parent.index		= 0;
	right_node->parent.index	= 1;

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	tree->n_nodes++;
	assert ( tree->n_nodes > 0 );
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

	debug_printf_trace("parent->keys[0]=%p,parent->buckets[0]=%p,parent->buckets[1]=%p",
							parent->keys[0], parent->buckets[0], parent->buckets[1]);
	debug_printf_trace("The B+ tree (%p) was allocated a new root %p (the previous one was %p).",
							tree, parent, tree->root);

	return tree->root = right_node->parent.ptr = left_node->parent.ptr = parent;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : split_node / split_leaf
 * Description   : Split a given B+ tree node / leaf into two (the other is allocated anew).
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree         - The B+ tree whose node / leaf is to be split.
 *                 @node / @leaf - The B+ tree node / leaf to partition into two.
 * Return        : A pointer to the new node / leaf allocated and @middle_key with the middle key of the
 *                 original node or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *                 The node / leaf [0...,where_i,...n) is split into two - [0...where_i-1] [where_i,...n)
 *********************************************************************************************************/

static inline Bplus_tree_node_t*
split_node (Bplus_tree_t *const tree, Bplus_tree_node_t* node, Bplus_tree_key_t* middle_key)
{
	debug_printf_function_trace("tree=%p,node=%p,middle_key=%p", tree, node, middle_key);

	function_precondition ( tree != NULL );
	function_precondition ( node != NULL );
	function_precondition ( node->length <= array_capacity(node->keys) );

	Bplus_tree_node_t *const new_node = allocate_node(tree);

	if ( unlikely ( new_node == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate a new node for splitting an existing node of B+ tree %p.", tree);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	/* [k0..middle_key..kn] => [k0..middle_key) , [middle_key..kn] */
	const unsigned long where_i = node->length >> 1;

	*middle_key = node->keys[where_i];

	assert ( node->length > where_i );
	assert ( (node->length - where_i) >= 1 );

	new_node->length	= node->length - where_i - 1;	/* (excluding the middle key) node->length > where_i */
	node->length		= where_i;

	assert ( new_node->length < array_capacity(new_node->keys) );
	assert ( new_node->length + 1 <= array_capacity(new_node->buckets) );

	memmove(new_node->keys, &node->keys[where_i + 1], new_node->length * sizeof(new_node->keys[0]));
	memmove(new_node->buckets, &node->buckets[where_i + 1], (new_node->length + 1) * sizeof(new_node->buckets[0]));

	new_node->parent.ptr = node->parent.ptr;

	for ( unsigned long i = 0; i <= new_node->length; ++i ) {
		assert ( new_node->buckets[i] != NULL );
		new_node->buckets[i]->parent.ptr		= new_node;
		new_node->buckets[i]->parent.index	= i;
		assert ( new_node->buckets[i]->parent.ptr->buckets[i] == new_node->buckets[i] );
	}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	tree->n_nodes++;
	assert ( tree->n_nodes > 0 );
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

	function_postcondition ( node->length > 0 );
	function_postcondition ( node->length <= array_capacity(node->keys) );
	function_postcondition ( new_node->length <= array_capacity(new_node->keys) );

	return new_node;
}

static inline Bplus_tree_leaf_t*
split_leaf (Bplus_tree_t *const tree, Bplus_tree_leaf_t *const leaf)
{
	debug_printf_function_trace("tree=%p,leaf=%p", tree, leaf);

	function_precondition ( tree != NULL );
	function_precondition ( leaf != NULL );

	Bplus_tree_node_t *const leaf_node	= static_cast(Bplus_tree_node_t*,leaf);

	function_precondition ( leaf_node->length > 0 );
	function_precondition ( leaf_node->length <= array_capacity(leaf_node->keys) );

	Bplus_tree_leaf_t *const new_leaf = allocate_leaf(tree);

	if ( unlikely ( new_leaf == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate a new leaf node for splitting an existing leaf node of B+ tree %p.", tree);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	Bplus_tree_node_t *const new_leaf_node = static_cast(Bplus_tree_node_t*,new_leaf);

	/* [k0..middle_key..kn] => [k0..middle_key) , [middle_key..kn] */
	const unsigned long where_i = leaf_node->length >> 1;

	new_leaf_node->length	= leaf_node->length - where_i;
	leaf_node->length			= where_i;

	assert ( new_leaf_node->length < array_capacity(new_leaf_node->keys) );
	assert ( where_i + new_leaf_node->length <= array_capacity(new_leaf_node->keys) );

	memmove(new_leaf_node->keys, &leaf_node->keys[where_i], new_leaf_node->length * sizeof(new_leaf_node->keys[0]));
	memmove(new_leaf_node->elements, &leaf_node->elements[where_i], new_leaf_node->length * sizeof(new_leaf_node->elements[0]));

	new_leaf_node->parent.ptr		= leaf_node->parent.ptr;
	new_leaf_node->parent.index	= leaf_node->parent.index + 1;

	assert ( new_leaf_node->parent.index > 0 );
//	assert ( (new_leaf_node->parent.ptr != NULL && new_leaf_node->parent.index <= leaf_node->parent.ptr->length) || new_leaf_node->parent.ptr == NULL );

	/* update the leaves linked-list for rapid in-order and pre-order element traversal */
	new_leaf_node->right	= leaf_node->right;
	new_leaf->left			= leaf;
	leaf_node->right		= new_leaf;

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	tree->n_leaves++;
	assert ( tree->n_leaves > 0 );
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

	function_postcondition ( leaf_node->length > 0 );
	function_postcondition ( leaf_node->length <= array_capacity(leaf_node->keys) );
	function_postcondition ( new_leaf_node->length <= array_capacity(new_leaf_node->keys) );

	return new_leaf;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : merge_nodes / merge_leaves
 * Description   : Merge two given B+ tree nodes / leaves into one (the other is deleted).
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree    - The B+ tree whose nodes / leaves are to be merged.
 *                 @target  - The target node / leaf of the merge.
 *                 @sibling - The sibling node / leaf to be merged into @target node /leaf.
 * Return        : A pointer to the target node / leaf @target merged with @sibling or NULL in case of
 *                 a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *                 The node / leaf [0...,where_i,...n) is split into two - [0...where_i-1] [where_i,...n)
 *********************************************************************************************************/

static inline Bplus_tree_node_t*
merge_nodes (Bplus_tree_t *const tree, Bplus_tree_node_t *const target, Bplus_tree_node_t *const sibling, const Bplus_tree_key_t key)
{
	debug_printf_function_trace("tree=%p,target=%p,sibling=%p,key=%p", tree, target, sibling, key);

	function_precondition ( tree != NULL );
	function_precondition ( target != NULL );
	function_precondition ( sibling != NULL );
	function_precondition ( target != sibling );
	function_precondition ( target->parent.ptr == sibling->parent.ptr );
	function_precondition ( !target->is_leaf );
	function_precondition ( !sibling->is_leaf );
	function_precondition ( (target->length + sibling->length) < array_capacity(target->keys) );

	target->keys[target->length] = key;

	target->length++;
	assert ( target->length > 0 );

	const unsigned long where_i = target->length;

	assert ( where_i < array_capacity(target->keys) );
	assert ( where_i + 1 <= array_capacity(target->buckets) );
	assert ( target->length <= array_capacity(target->keys) );
	assert ( target->length + 1 <= array_capacity(target->buckets) );
	assert ( sibling->length <= array_capacity(sibling->keys) );
	assert ( sibling->length + 1 <= array_capacity(sibling->buckets) );
	assert ( where_i < array_capacity(sibling->keys) );
	assert ( where_i + 1 <= array_capacity(sibling->buckets) );
	assert ( sibling->length > where_i );
	assert ( where_i + sibling->length <= array_capacity(target->keys) );
	assert ( where_i + sibling->length + 1 <= array_capacity(target->buckets) );

	memmove(&target->keys[where_i], sibling->keys, sibling->length * sizeof(sibling->keys[0]));
	memmove(&target->buckets[where_i], sibling->buckets, (sibling->length + 1) * sizeof(sibling->buckets[0]));

	target->length += sibling->length;
	sibling->length = 0;

	for ( unsigned char i = where_i; i <= target->length; ++i ) {
		assert ( target->buckets[i] != NULL );
		target->buckets[i]->parent.ptr	= target;
		target->buckets[i]->parent.index	= i;
		assert ( target->buckets[i]->parent.ptr->buckets[i] == target->buckets[i] );
	}

	delete_node(tree, sibling);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	assert ( tree->n_nodes > 0 );
	tree->n_nodes--;
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

	function_postcondition ( target->length <= array_capacity(target->keys) );

	return target;
}

static inline Bplus_tree_leaf_t*
merge_leaves (Bplus_tree_t *const tree, Bplus_tree_leaf_t *const target, Bplus_tree_leaf_t *const sibling)
{
	debug_printf_function_trace("tree=%p,target=%p,sibling=%p", tree, target, sibling);

	function_precondition ( tree != NULL );
	function_precondition ( target != NULL );
	function_precondition ( sibling != NULL );
	function_precondition ( target != sibling );

	Bplus_tree_node_t *const target_node	= static_cast(Bplus_tree_node_t*,target);
	Bplus_tree_node_t *const sibling_node	= static_cast(Bplus_tree_node_t*,sibling);

	function_precondition ( target_node->parent.ptr == sibling_node->parent.ptr );
	function_precondition ( target_node->is_leaf );
	function_precondition ( sibling_node->is_leaf );
	function_precondition ( (target_node->length + sibling_node->length) <= array_capacity(target_node->keys) );

	const unsigned long where_i = target_node->length;

	assert ( where_i < array_capacity(target_node->keys) );
	assert ( target_node->length <= array_capacity(target_node->keys) );
	assert ( sibling_node->length <= array_capacity(sibling_node->keys) );
	assert ( where_i < array_capacity(sibling_node->keys) );
	assert ( where_i <= sibling_node->length );
	assert ( where_i + sibling_node->length <= array_capacity(target_node->keys) );

	memmove(&target_node->keys[where_i], sibling_node->keys, sibling_node->length * sizeof(sibling_node->keys[0]));
	memmove(&target_node->elements[where_i], sibling_node->elements, sibling_node->length * sizeof(sibling_node->elements[0]));

	assert ( target_node->length + sibling_node->length <= array_capacity(target_node->keys) );

	target_node->length += sibling_node->length;
	sibling_node->length = 0;

	/* update the leaves linked-list for rapid in-order and pre-order element traversal */
	if ( sibling_node->right != NULL )
		sibling_node->right->left	= target;
	target_node->right			= sibling_node->right;

	delete_leaf(tree, sibling);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	assert ( tree->n_leaves > 0 );
	tree->n_leaves--;
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

	function_postcondition ( target_node->length <= array_capacity(target_node->keys) );

	return target;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : redistribute_buckets_between_nodes / redistribute_elements_between_leaves
 * Description   : Reorganize sibling nodes / leaves and distribute buckets /leaves between two.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @tree         - The B+ tree to which to reorganize the two nodes.
 *                 @node / @leaf - The node / leaf to borrow buckets / elements from its @sibling.
 *                 @sibling      - The sibling node / leaf that pass buckets / elements to @node / @leaf.
 * Return        : A pointer to the node / leaf or NULL in case of a failure.
 * -------------------------------------------------------------------------------------------------------
 * Notes         : The B+ tree invariants are checked to ensure they are preserved.
 *********************************************************************************************************/

static inline Bplus_tree_node_t*
redistribute_buckets_between_nodes (const Bplus_tree_t *const tree, Bplus_tree_node_t *const node, Bplus_tree_node_t *const sibling_node)
{
	debug_printf_function_trace("tree=%p,node=%p,sibling_node=%p", tree, node, sibling_node);

	function_precondition ( tree != NULL );
	function_precondition ( node != NULL );
	function_precondition ( sibling_node != NULL );
	function_precondition ( node != sibling_node );
	function_precondition ( node->parent.ptr == sibling_node->parent.ptr );
	function_precondition ( !node->is_leaf );
	function_precondition ( !sibling_node->is_leaf );

	const unsigned long node_i		= node->parent.index;
	const unsigned long sibling_i	= sibling_node->parent.index;

	function_precondition ( node->length < array_capacity(node->keys) );
	function_precondition ( sibling_node->length <= array_capacity(sibling_node->keys) );
	function_precondition ( node->length > 0 || sibling_node->length > 0 );

	function_precondition ( node_i <= node->parent.ptr->length );
	function_precondition ( sibling_i <= sibling_node->parent.ptr->length );

	if ( node_i > sibling_i ) {		/* the node is the rightmost node (and so has its sibling on its left hand) */

		const unsigned long length = (node->length == 0) ? 1 : node->length;

		assert ( length > 0 );
		assert ( length - 1 < array_capacity(node->keys) );

		memmove(&node->keys[1], node->keys, (length - 1) * sizeof(node->keys[0]));
		memmove(&node->buckets[1], node->buckets, length * sizeof(node->buckets[0]));

		node->buckets[0]					= sibling_node->buckets[sibling_node->length];
		node->buckets[0]->parent.ptr	= node;

		node->keys[0] = sibling_node->parent.ptr->keys[sibling_i];
		node->parent.ptr->keys[sibling_i] = sibling_node->keys[sibling_node->length - 1];

		for ( unsigned long i = 0; i <= length; ++i )
			node->buckets[i]->parent.index = i;

	} else { /* ( sibling_i > leaf_i ) */ 	/* the node has its sibling on its right hand */

		assert ( sibling_i > 0 );

		assert ( node->length < array_capacity(node->keys) );
		assert ( node->length + 1 <= array_capacity(node->buckets) );

		node->buckets[node->length + 1]						= sibling_node->buckets[0];
		node->buckets[node->length + 1]->parent.ptr		= node;
		node->buckets[node->length + 1]->parent.index	= node->length + 1;

		assert ( node->buckets[node->length + 1]->parent.index > 0 );
		assert ( node_i < array_capacity(node->parent.ptr->keys) );

		node->keys[node->length] = sibling_node->parent.ptr->keys[sibling_i - 1];
		node->parent.ptr->keys[node_i] = sibling_node->keys[0];

		const unsigned long length = (sibling_node->length == 0) ? 1 : sibling_node->length;

		assert ( length > 0 );
		assert ( length - 1 < array_capacity(sibling_node->keys) );

		memmove(sibling_node->keys, &sibling_node->keys[1], (length - 1) * sizeof(sibling_node->keys[0]));
		memmove(sibling_node->buckets, &sibling_node->buckets[1], length * sizeof(sibling_node->buckets[0]));

		for ( unsigned long i = 0; i <= length; ++i )
			sibling_node->buckets[i]->parent.index = i;
	}

	node->length++;
	assert ( node->length > 0 );
	assert ( sibling_node->length > 0 );
	sibling_node->length--;

	function_postcondition ( node->length <= array_capacity(node->keys) );
	function_postcondition ( sibling_node->length <= array_capacity(sibling_node->keys) );

	return node;
}

static inline Bplus_tree_leaf_t*
redistribute_elements_between_leaves (const Bplus_tree_t *const tree, Bplus_tree_leaf_t *const leaf, Bplus_tree_leaf_t *const leaf_sibling)
{
	debug_printf_function_trace("tree=%p,leaf=%p,leaf_sibling=%p", tree, leaf, leaf_sibling);

	function_precondition ( tree != NULL );
	function_precondition ( leaf != NULL );
	function_precondition ( leaf_sibling != NULL );
	function_precondition ( leaf != leaf_sibling );

	Bplus_tree_node_t *const leaf_node		= static_cast(Bplus_tree_node_t*,leaf);
	Bplus_tree_node_t *const sibling_node	= static_cast(Bplus_tree_node_t*,leaf_sibling);

	function_precondition ( leaf_node->length < array_capacity(leaf_node->keys) );
	function_precondition ( sibling_node->length <= array_capacity(sibling_node->keys) );
	function_precondition ( leaf_node->length > 0 || sibling_node->length > 0 );

	function_precondition ( leaf_node->parent.ptr != NULL );
	function_precondition ( leaf_node->parent.ptr == sibling_node->parent.ptr );
	function_precondition ( leaf_node->is_leaf );
	function_precondition ( sibling_node->is_leaf );

	const unsigned long leaf_i				= leaf_node->parent.index;
	const unsigned long leaf_sibling_i	= sibling_node->parent.index;

	function_precondition ( leaf_i <= leaf_node->parent.ptr->length );
	function_precondition ( leaf_sibling_i <= sibling_node->parent.ptr->length );
	function_precondition ( leaf_node->parent.ptr->buckets[leaf_i] == leaf_node );
	function_precondition ( sibling_node->parent.ptr->buckets[leaf_sibling_i] == sibling_node );

	if ( leaf_i > leaf_sibling_i ) {		/* the leaf is the rightmost leaf (and so has its sibling on its left hand) */

		assert ( leaf_node->length < array_capacity(leaf_node->keys) );

		memmove(&leaf_node->keys[1], leaf_node->keys, leaf_node->length * sizeof(leaf_node->keys[0]));
		memmove(&leaf_node->elements[1], leaf_node->elements, leaf_node->length * sizeof(leaf_node->elements[0]));

		assert ( sibling_node->length > 0 );

		leaf_node->keys[0] = sibling_node->keys[sibling_node->length - 1];
		leaf_node->elements[0] = sibling_node->elements[sibling_node->length - 1];

		leaf_node->parent.ptr->keys[leaf_i - 1] = leaf_node->keys[0];

	} else { /* ( leaf_sibling_i > leaf_i ) */ 	/* the leaf has its sibling on its right hand */

		assert ( leaf_node->length < array_capacity(leaf_node->keys) );

		leaf_node->keys[leaf_node->length] = sibling_node->keys[0];
		leaf_node->elements[leaf_node->length] = sibling_node->elements[0];

		assert ( sibling_node->length > 0 );
		assert ( sibling_node->length < array_capacity(leaf_node->keys) );

		memmove(sibling_node->keys, &sibling_node->keys[1], (sibling_node->length - 1) * sizeof(sibling_node->keys[0]));
		memmove(sibling_node->elements, &sibling_node->elements[1], (sibling_node->length - 1) * sizeof(sibling_node->elements[0]));

		leaf_node->parent.ptr->keys[leaf_i] = sibling_node->keys[1];
	}

	leaf_node->length++;
	assert ( leaf_node->length > 0 );
	assert ( sibling_node->length > 0 );
	sibling_node->length--;

	function_postcondition ( leaf_node->length <= array_capacity(leaf_node->keys) );
	function_postcondition ( sibling_node->length <= array_capacity(sibling_node->keys) );

	return leaf;
}

static Bplus_tree_key_t
search_key_range (const Bplus_tree_t *const tree, const Bplus_tree_key_t key, const Bplus_tree_node_t *const node,
						range_t *const found_range)
{
	function_precondition ( tree != NULL );
	function_precondition ( tree->key_comparator_fn != NULL );
	function_precondition ( node != NULL );
	function_precondition ( found_range != NULL );

	unsigned long index = 0;

	while ( index < node->length ) {
		if ( tree->key_comparator_fn(key, node->keys[index]) == 0 ) break;
		index++;
	}

	if ( index == node->length )
		return NULL;

	found_range->lower_i = index;
	found_range->upper_i = index;

	while ( found_range->lower_i >= 1 && tree->key_comparator_fn(key, node->keys[found_range->lower_i - 1]) == 0 ) {
		assert ( found_range->lower_i > 0 );
		found_range->lower_i--;
	}

	while (		found_range->upper_i < (node->length - 1UL)
				&& tree->key_comparator_fn(key, node->keys[found_range->upper_i + 1]) == 0 )
	{
		found_range->upper_i++;
		assert ( found_range->upper_i > 0 );
	}

	return node->keys[found_range->lower_i];
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

extern int
__def_Bplus_tree_longs_comparator (const void* str1, const void* str2)
{
	const long num1 = (long) str1;
	const long num2 = (long) str1;
	return num1 - num2;
}

extern int
__def_Bplus_tree_unsigned_longs_comparator (const void* str1, const void* str2)
{
	const unsigned long num1 = (unsigned long) str1;
	const unsigned long num2 = (unsigned long) str1;
	return (num1 > num2) ? 1 : (num1 < num2) ? -1 : 0;
}

extern int
__def_Bplus_tree_strings_comparator	(const void* str1, const void* str2)
{
	return strncmp(str1, str2, 255);
}

extern int
__def_Bplus_tree_case_sensitive_strings_comparator (const void* str1, const void* str2)
{
	return strncmp(str1, str2, 255);
}

extern int
__def_Bplus_tree_case_insensitive_strings_comparator (const void* str1, const void* str2)
{
	return strncasecmp(str1, str2, 255);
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
 * Function Name : Bplus_tree_constructor (Bplus_tree::constructor)
 * Description   : This is the constructor function for the container class Bplus_tree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class Bplus_tree_t to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed Bplus_tree.
 *                 @parent - The parent of the constructed Bplus_tree_t or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the Bplus_tree.
 * Return        : A pointer to the newly initialized B+ tree container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed Bplus_tree, therefore the memory for the Bplus_tree (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
Bplus_tree_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	Bplus_tree_t *const self_Bplus_tree = self;

	const __oca_Bplus_tree_container_construction_arguments_t *const creation_arguments =
		(__oca_Bplus_tree_container_construction_arguments_t *) vargs;

	/* construction of the Bplus_tree's part of the object */
	return Bplus_tree_init (self_Bplus_tree, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : Bplus_tree_destructor (Bplus_tree::destructor)
 * Description   : This is the destructor function for the class Bplus_tree.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the Bplus_tree_t class to be destroyed.
 * Return        : A pointer to a constructed B+ tree (Bplus_tree_t whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
Bplus_tree_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	Bplus_tree_deinit(self);
}

static void *
Bplus_tree_container_insert (associative_container_t* C, void* key, void* e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	Bplus_tree_t *const tree = static_cast(Bplus_tree_t*,C);
	return Bplus_tree_insert(tree, (void*)key, (void*)e);
}

static void *
Bplus_tree_container_remove (associative_container_t* C, void* key)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	Bplus_tree_t *const tree = static_cast(Bplus_tree_t*,C);
	return Bplus_tree_remove(tree, (void*)key);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
