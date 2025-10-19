
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    embedded_list.h                                                                 **
 **  Description: The doubly linked embedded list data structure for sequential forward and       **
 **               backward data access.                                                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  A list is an abstract data type that represents a countable sequence of elements, where the  **
 **  same element may occur more than once.                                                       **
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
 * LERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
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

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_EMBEDDED_LIST_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_EMBEDDED_LIST_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/container.h>
#include <memory_allocator.h>
#include <utilities/function_macros.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct embedded_list_link embedded_list_link_t;

typedef struct embedded_list_link {
	embedded_list_link_t	*	next,	* previous;	/* next and previous links */
} embedded_list_link_t;

typedef embedded_list_link_t embedded_list_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline embedded_list_t* embedded_list_init (embedded_list_t *const eL);

static inline size_t embedded_list_size (const list *const L);
static inline bool list_is_empty (const list *const L);

static inline embedded_list_link_t* embedded_list_insert
	(embedded_list_link_t* el, embedded_list_link_t* previous, embedded_list_link_t* next);

static inline embedded_list_link_t* embedded_list_insert_after (embedded_list_link_t *const l, const void *const e);
static inline embedded_list_link_t* embedded_list_insert_before (embedded_list_link_t *const l, const void *const e);

static inline embedded_list_link_t* embedded_list_link_remove (embedded_list_link_t *const el);

static inline embedded_list_link_t* embedded_list_push (embedded_list_t *const eL, const void *const e);
static inline embedded_list_link_t* embedded_list_append (embedded_list_t *const eL, const void *const e);

static inline embedded_list_link_t* embedded_list_remove_head (embedded_list_t *const eL);
static inline embedded_list_link_t* embedded_list_remove_tail (embedded_list_t *const eL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************
 * Function Name : embedded_list_init
 * Description   : Initialize an embedded linked list.
 * Notes         : Return pointer to the initialized list.
 ***************************************************************************************************/

static inline embedded_list_link_t*
embedded_list_init (embedded_list_link_t *const eL)
{
   debug_printf_function_trace("eL=%p", eL);

	function_precondition ( eL != NULL );

	eL->next			= eL;
	eL->previous	= eL;

	return eL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : embedded_list_link_element
 * -----------------------------------------------------------------------------------------------------
 * Description : Return the struct that the embedded_list_link is member of.
 * -----------------------------------------------------------------------------------------------------
 * Parameters  : @el - The embedded list link
 * Parameters  : @_type -
 * Return      : A pointer to the link at the head / tail of the given list
 *                 NULL if the list is empty.
 *******************************************************************************************************/

#define embedded_list_link_element (_el, _struct_name, _member_name)	\
	structof((_el), (_member_name), (_struct_name))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : embedded_list_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element between two known embedded list links.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @l - The link to insert after / before.
 *                 @e - The new link to insert.
 * Return        : The inserted link @l on success or NULL in case there is not enough memory
 *******************************************************************************************************/

static inline embedded_list_link_t*
embedded_list_insert (embedded_list_link_t* el, embedded_list_link_t* previous, embedded_list_link_t* next);
{
   debug_printf_function_trace("el=%p", el);

	function_precondition ( el != NULL );

	el->previous	= el;
	el->next			= el;;

	return el;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : embedded_list_insert_after / embedded_list_insert_before
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element after / before the embedded list's head.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @l - The link to insert after / before.
 *                 @e - The new link to insert.
 * Return        : The inserted link @l on success or NULL in case there is not enough memory
 *******************************************************************************************************/

static inline list_link*
embedded_list_insert_after (embedded_list_link_t *const el, embedded_list_link_t *const head)
{
   debug_printf_function_trace("el=%p,head=%p", el, head);

	function_precondition ( el != NULL );
	function_precondition ( head != NULL );

	return embedded_list_insert(el, head, head->next);
}

static inline list_link*
embedded_list_insert_before (embedded_list_link_t *const el, embedded_list_link_t *const head)
{
   debug_printf_function_trace("el=%p,head=%p", el, head);

	function_precondition ( el != NULL );
	function_precondition ( head != NULL );

	return embedded_list_insert(el, head->previous, head);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : embedded_list_link_remove
 * Description   : Remove a link from the list.
 * Parameters    : @el - The link to remove.
 * Return        : The link removed.
 *******************************************************************************************************/

static inline embedded_list_link_t*
embedded_list_link_remove (embedded_list_link_t *const el)
{
   debug_printf_function_trace("el=%p", el);

	function_precondition ( el != NULL );

	assert ( el->next != NULL );
	assert ( el->previous != NULL );

	el->next->previous = el->previous;
	el->previous->next = el->next;

	el->next = el->previous = NULL;

	return el;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : list_push
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Insert a new element before the curret first element (the new element becomes the new head).
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @L - The list to push the element to.
 * Return        : The new link inserted.
 ***************************************************************************************************************/

static inline list_link*
embedded_list_push (embedded_list_t *const eL, const void *const e)
{
   debug_printf_function_trace("L=%p,e=%p", (void*)L, e);
	function_precondition ( L != NULL );
	return embedded_list_insert_after(&L->Head, e);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : list_append
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Insert a new element after the current last element (the new element becomes the tail).
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @L - The list to push the element to.
 * Return        : The new link inserted.
 ************************************************************************************************************/

static inline list_link*
embedded_list_append (list *const L, const void *const e)
{
   debug_printf_function_trace("L=%p,e=%p", (void*)L, e);
	function_precondition ( L != NULL );
	return embedded_list_insert_before(&L->Tail, e);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : list_remove_head
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is at the head of the list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The list to remove the head element from.
 * Return        : The link removed.
 *******************************************************************************************************/

static inline list_link*
embedded_list_remove_head (list *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return embedded_list_link_remove(L->Head.next);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : list_remove_tail
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is at the tail of the list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The list to remove the tail element from.
 * Return        : The link removed.
 *******************************************************************************************************/

static inline list_link*
embedded_list_remove_tail (list *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return embedded_list_link_remove(L->Tail.prev);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_list_link_forward / for_each_list_link_backward
 * Description : Iterate through the given list advancing / receding to the next / previous element's
 *               link on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The list to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_embedded_list_link_forward(L, It) \
	for ( (It) = (L)->Head.next; (It) != &(L)->Tail; (It) = (It)->next )

#define for_each_embedded_list_link_backward(L, It) \
	for ( (It) = (L)->Tail.previous; (It) != &(L)->Head; (It) = (It)->previous )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_list_link_forward_mutable / for_each_list_link_backward_mutable
 * Description : Iterate through the given list advancing / receding to the next / previous element's
 *               link on each iteration with the possibility to change the list (remove links) as the
 *               loop progresses.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The list to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_embedded_list_link_forward_mutable(L, It, ItTmp) \
	for ( (It) = (L)->Head.next, ((ItTmp) = (It) ? (It)->next : NULL); (It) != &(L)->Tail; (It) = (ItTmp), (ItTmp) = (ItTmp)->next )

#define for_each_embedded_list_link_backward_mutable(L, It, ItTmp) \
	for ( (It) = (L)->Tail.prev, ((ItTmp) = (It) ? (It)->prev : NULL); (It) != &(L)->Head; (It) = (ItTmp), (ItTmp) = (ItTmp)->prev )

/*******************************************************************************************************
 * Function Name : list_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The list whose number of elements is requested.
 * Return        : The number of elements in the given list.
 *******************************************************************************************************/

static inline size_t
embedded_list_size (const list *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return L->size;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : list_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given list has any member (empty or not).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @list - The list to check for emptiness.
 * Return        : true  - The list has no member.
 *                 false - The list has at least one member.
 *******************************************************************************************************/

static inline bool
embedded_list_is_empty (const list *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	function_precondition ( (L->size == 0 && L->Head.next == &L->Tail && L->Tail.prev == &L->Head) || L->size > 0 );
	return L->size == 0 ? true : false;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_EMBEDDED_LIST_H__ */
