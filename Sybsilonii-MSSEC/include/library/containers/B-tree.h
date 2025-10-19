
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    B-tree.h                                                                        **
 **  Description: This is the header for the implementation of a B-tree self-balancing tree data  **
 **               structure invented by Rudolf Bayer and Edward M. McCreight. The B-tree is very  **
 **               similar to the binary search tree but can have more than two child nodes.       **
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
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUB_TREEITUTE GOODS OR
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
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_B_TREE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_B_TREE_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <utilities/function_macros.h>
#include <library/associative_container.h>
#include <memory_allocator.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct B_tree_t B_tree;
typedef struct B_tree_node_t B_tree_node;

typedef struct B_tree_leaf_node_t B_tree_leaf_node_t;
typedef struct B_tree_leaf_node_t B_tree_leaf_node;

typedef struct B_tree_internal_node_t B_tree_internal_node_t;
typedef struct B_tree_internal_node_t B_tree_internal_node;

typedef int (*B_tree_comparator_func_t) (const void* e1, const void *const e2);	/* B-tree is an ordered data structure */
typedef void (*B_tree_traversal_func_t) (const void* e, const void* parameters);

extern const associarive_container_t __class_B_TreeContainer;

#define __lib_to_B_tree(_obj)		(upcast(B_tree_t,__class_B_Container,(_obj)))
#define __object_is_B_tree(_obj)	(dynamic_cast(B_tree_t,__class_B_Container,(_obj)) != NULL)

typedef struct __oca_B_tree_container_construction_arguments {
	__oca_associative_container_construction_arguments_t	acca;
	B_tree_key_compare_func_t										key_comparator_fn;
	bool																	allow_key_duplicates;
} __oca_B_tree_container_construction_arguments_t;

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_allocate / B_tree_node_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new B-Tree binary search tree container / node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new B_tree to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created B_tree or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

extern B_tree* B_tree_allocate (const_string name, const memory_allocator_t* A, B_tree_comparator_func_t comparator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a B_tree container and release associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree to delete.
 * Return        : None.
 *******************************************************************************************************/

extern void B_tree_delete (B_tree *const T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_search
 * -----------------------------------------------------------------------------------------------------
 * Description   : Search the given binary search tree for a given element identified by a key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The binary search tree to search for the element.
 * Parameters    : @key - The identifing key of the element.
 * Return        : A pointer to the element found or NULL if the element could not be found.
 *******************************************************************************************************/

const void* B_tree_search (const B_tree *const B_tree, const void *const key);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given B_tree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree to delete
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given B_tree
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

extern const_string B_tree_name (const B_tree *const T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given B_tree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree whose number of elements is requested
 * Return        : The number of elements in the given B_tree.
 *******************************************************************************************************/

extern size_t B_tree_size (const B_tree *const T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_available_slots
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given B_tree without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree whose number of availabilty is requested
 * Return        : The number of free element slots in the given B_tree.
 *******************************************************************************************************/

extern size_t B_tree_available_slots (const B_tree *const T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given B_tree has any member (empty or not)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @B_tree - The B_tree to check for emptiness
 * Return        : true  - The B_tree has no member
 *                 false - The B_tree has at least one member
 *******************************************************************************************************/

extern bool B_tree_is_empty (const B_tree *const T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given B_tree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

extern const_string B_tree_rename (B_tree *const T, const_string name);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_treeop
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the root element of the tree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree whose root element is requested
 * Return        : A pointer to the root element of the tree
 *                 NULL if the B_tree is empty.
 *******************************************************************************************************/

extern const void* B_tree_root (const B_tree *const T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   :
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The B_tree to push the new element to.
 *                 @E - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern const void* B_tree_insert (B_tree *const T, const void *const e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : B_tree_node_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   :
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T    - The binary search tree to remove the node from.
 *                 @node - The node to remove.
 * Return        : The node that was removed or NULL in case the node was not found.
 *******************************************************************************************************/

extern const void* B_tree_node_remove (B_tree_node *const node);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : B_treeraverse_dfs_inorder / _preorder / _postorder
 * -----------------------------------------------------------------------------------------------------
 * Description   : Traverse the given binary search tree in an in-order (left node -> parent -> right node),
 *                 in a pre-order (parent -> left node -> right node), or in a post-order (left node ->
 *                 right node -> parent).
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @T                   - The B_tree to traverse.
 *                 @callback            - The function to call on each node visit.
 *                 @callback_parameters - The parameters pointer to be passed to the @callback function.
 * Return        : The B_tree tree (@T) or NULL if not enough memory is available to perform the operation.
 ***********************************************************************************************************/

extern B_tree* B_tree_traverse_dfs_inorder (B_tree *const T, B_tree_traversal_func_t callback, void* callback_parameters);
extern B_tree* B_tree_traverse_dfs_preorder (B_tree *const T, B_tree_traversal_func_t callback, void* callback_parameters);
extern B_tree* B_tree_traverse_dfs_postorder (B_tree *const T, B_tree_traversal_func_t callback, void* callback_parameters);
extern B_tree* B_tree_traverse_bfs (B_tree *const T, B_tree_traversal_func_t callback, void* callback_parameters);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_B_TREE_H__ */
