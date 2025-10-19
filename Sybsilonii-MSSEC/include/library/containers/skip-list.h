
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    skip-list.h                                                                     **
 **  Description: The skip list container.                                                        **
 **               This skip list container is a concurrent non-blocking and wait-free data        **
 **               structure implementation and thus designed for simultaneous multithreaded       **
 **               environments as well as single threaded ones.                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  A skip list is a data structure that allows fast search within an ordered sequence of        **
 **  elements. Fast search is made possible by maintaining a linked hierarchy of subsequences,    **
 **  with each successive subsequence skipping over fewer elements than the previous one.         **
 **  Searching starts in the sparsest subsequence until two consecutive elements have been found, **
 **  one smaller and one larger than or equal to the element searched for. Via the linked         **
 **  hierarchy, these two elements link to elements of the next sparsest subsequence, where       **
 **  searching is continued until finally we are searching in the full sequence.                  **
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
 *     notice, this skip_list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this skip_list of conditions and the following disclaimer in the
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
**  Search        O(n/2)    O(n)
**  Insert        O(1)      O(1)
**  Remove        O(1)      O(1)
**  Delete        O(1)      O(1)
**/

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_SKIP_LIST_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_SKIP_LIST_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/container.h>
#include <memory_allocator.h>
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

typedef struct skip_list_t skip_list;

typedef enum {
	Stack_Resize_Chained		= 1,	/* chained fixed size blocks */
	Stack_Resize_Uniform,			/* single block that gets reallocated on resize */
	Stack_Resize_Fibonacci,			/* imply Stack_Resize_Chained */
	Stack_Resize_Invalid,
} skip_list_resize_config_t;

extern const container_t __class_SkipListContainer;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new skip_list container for last-in first-out data access
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new skip_list to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint   - The expected number of elements to be stored.
 *                 @resize_conf - The sequence to follow when resizing the skip_list.
 * Return        : The newly created skip_list or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

extern skip_list* skip_list_allocate (const_string name, const memory_allocator_t* allocator, size_t size_hint,
	skip_list_resize_config_t resize_conf);

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : skip_list_init
 * ----------------------------------------------------------------------------------------
 * Description   : Initialize a newly allocated skip_list and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new skip_list.
 ******************************************************************************************/

extern skip_list* skip_list_init (skip_list *const S, const_string name, const memory_allocator* A, size_t size_hint,
	skip_list_resize_config_t resize_conf);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a skip_list container and release associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list to delete
 * Return        : None.
 *******************************************************************************************************/

extern void skip_list_delete (skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_flush
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all elements of the given skip_list and release their associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list whose elements are to be completely removed
 * Return        : None.
 *******************************************************************************************************/

extern void skip_list_flush (skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given skip_list
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list to delete
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given skip_list
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

extern const_string skip_list_name (const skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given skip_list
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list whose number of elements is requested
 * Return        : The number of elements in the given skip_list.
 *******************************************************************************************************/

extern size_t skip_list_size (const skip_list *const S);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : skip_list_available_slots
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given skip_list without the need
 *                 to allocate more memory.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list whose number of availabilty is requested
 * Return        : The number of free element slots in the given skip_list.
 ******************************************************************************************************************/

extern size_t skip_list_available_slots (const skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given skip_list has any member (empty or not)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @skip_list - The skip_list to check for emptiness
 * Return        : true  - The skip_list has no member
 *                 false - The skip_list has at least one member
 *******************************************************************************************************/

extern bool skip_list_is_empty (const skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given skip_list
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

extern const_string skip_list_rename (skip_list *const S, const_string name);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_top
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is on the top of the given skip_list
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list whose top element is requested
 * Return        : A pointer to the element on top of the given skip_list.
 *                 NULL if the skip_list is empty.
 *******************************************************************************************************/

extern const void* skip_list_top (const skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_push
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element to the top of the skip_list (PUSH)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list to push the new element to.
 *                 @E - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern const void* skip_list_push (skip_list *const S, const void *const e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : skip_list_pop
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is on the top of the given skip_list (POP)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list to remove the top element from.
 * Return        : The element that was on the top of the given skip_list.
 *                 NULL in case the given skip_list is empty
 *******************************************************************************************************/

extern const void* skip_list_pop (skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_skip_list_popped_element
 * Description : Pop elements from the given skip_list in succession advancing to the next element on each
 *               iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @S - The skip_list to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_skip_list_popped_element(S, It) \
	for ( (It) = skip_list_pop(S); (It) != NULL; (It) = skip_list_pop(S) )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef NDEBUG

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : skip_list_capacity
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given skip_list without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @S - The skip_list whose capacity is requested
 * Return        : The capacity (number of free element slots) in the given skip_list.
 *************************************************************************************************************/

extern size_t skip_list_debug_capacity (const skip_list *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* !NDEBUG */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_SKIP_LIST_H__ */
