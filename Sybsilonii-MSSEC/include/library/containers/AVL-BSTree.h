
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    AVL-BSTree.h                                                                    **
 **  Description: This is the header for the implementation of AVL (Georgy Adelson-Velsky and     **
 **               Evgenii Landis') self-balanced binary search tree.                              **
 **                                                                                               **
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
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_AVL_BSTREE_H__)
#define __SYBSILONII_LIBRARY_CONTAINER_AVL_BSTREE_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <compiler/optimizations.h>
#include <utilities/function_macros.h>
#include <memory_allocator.h>
#include <library/associative_container.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct avl_bstree avl_bstree_t;
typedef struct avl_bstree_node avl_bstree_node_t;
typedef void avl_bstree_key_t;

typedef int		(*avl_bstree_comparator_func_t) (const void* e1, const void*  e2);	/* avl_bstree is an ordered data structure */
typedef void	(*avl_bstree_traversal_func_t) (const void* e, const void* parameters);

extern const associative_container_t *const __class_AVL_BSTreeContainer;

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_allocate / avl_bstree_node_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new AVL binary search tree container / node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new avl_bstree to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created avl_bstree or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

extern avl_bstree_t* avl_bstree_allocate (const_string name, const memory_allocator_t* A, avl_bstree_comparator_func_t comparator);
extern avl_bstree_node_t* avl_bstree_node_allocate (avl_bstree_t* avl_bstree, const void* e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a avl_bstree container and release associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree to delete.
 * Return        : None.
 *******************************************************************************************************/

extern void avl_bstree_delete (avl_bstree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_search
 * -----------------------------------------------------------------------------------------------------
 * Description   : Search the given binary search tree for a given element identified by a key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The binary search tree to search for the element.
 * Parameters    : @key - The identifing key of the element.
 * Return        : A pointer to the element found or NULL if the element could not be found.
 *******************************************************************************************************/

const void* avl_bstree_search (const avl_bstree_t* avl_bstree, const void* key);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given avl_bstree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree to delete
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given avl_bstree
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

extern const_string avl_bstree_name (const avl_bstree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given avl_bstree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree whose number of elements is requested
 * Return        : The number of elements in the given avl_bstree.
 *******************************************************************************************************/

extern size_t avl_bstree_size (const avl_bstree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_available_slots
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given avl_bstree without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree whose number of availabilty is requested
 * Return        : The number of free element slots in the given avl_bstree.
 *******************************************************************************************************/

extern size_t avl_bstree_available_slots (const avl_bstree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given avl_bstree has any member (empty or not)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @avl_bstree - The avl_bstree to check for emptiness
 * Return        : true  - The avl_bstree has no member
 *                 false - The avl_bstree has at least one member
 *******************************************************************************************************/

extern bool avl_bstree_is_empty (const avl_bstree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given avl_bstree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

extern const_string avl_bstree_rename (avl_bstree_t* T, const_string name);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstreeop
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the root element of the tree
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree whose root element is requested
 * Return        : A pointer to the root element of the tree
 *                 NULL if the avl_bstree is empty.
 *******************************************************************************************************/

extern const void* avl_bstree_root (const avl_bstree_t* T);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   :
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The avl_bstree to push the new element to.
 *                 @e - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern void* avl_bstree_insert (avl_bstree_t* T, const avl_bstree_key_t* key, const void* e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   :
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T    - The binary search tree to remove the node from.
 *                 @node - The node to remove.
 * Return        : The node that was removed or NULL in case the node was not found.
 *******************************************************************************************************/

extern void* avl_bstree_remove (avl_bstree_t* node, const avl_bstree_key_t* key);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : avl_bstree_search
 * -----------------------------------------------------------------------------------------------------
 * Description   : Search the given binary search tree for a given element identified by a key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T   - The binary search tree to search for the element.
 * Parameters    : @key - The identifing key of the element.
 * Return        : A pointer to the element found or NULL if the element could not be found.
 *******************************************************************************************************/

const void* avl_bstree_search (const avl_bstree_t* avl_bstree, const void* key);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : avl_bstreeraverse_dfs_inorder / _preorder / _postorder
 * -----------------------------------------------------------------------------------------------------
 * Description   : Traverse the given binary search tree in an in-order (left node -> parent -> right node),
 *                 in a pre-order (parent -> left node -> right node), or in a post-order (left node ->
 *                 right node -> parent).
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @T                   - The avl_bstree to traverse.
 *                 @callback            - The function to call on each node visit.
 *                 @callback_parameters - The parameters pointer to be passed to the @callback function.
 * Return        : The avl_bstree tree (@T) or NULL if not enough memory is available to perform the operation.
 ***********************************************************************************************************/

extern avl_bstree_t* avl_bstree_traverse_dfs_inorder (avl_bstree_t*  T, avl_bstree_traversal_func_t callback, void* callback_parameters);
extern avl_bstree_t* avl_bstree_traverse_dfs_preorder (avl_bstree_t*  T, avl_bstree_traversal_func_t callback, void* callback_parameters);
extern avl_bstree_t* avl_bstree_traverse_dfs_postorder (avl_bstree_t*  T, avl_bstree_traversal_func_t callback, void* callback_parameters);
extern avl_bstree_t* avl_bstree_traverse_bfs (avl_bstree_t*  T, avl_bstree_traversal_func_t callback, void* callback_parameters);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_AVL_BSTREE_H__ */
