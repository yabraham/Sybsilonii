
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dynamic_list.h                                                                  **
 **  Description: The doubly linked ring dynamic_list data structure for sequential forward       **
 **               and backward data access.                                                       **
 **               This dynamic list container is a concurrent non-blocking and wait-free data     **
 **               structure implementation and thus designed for simultaneous multithreaded       **
 **               environments as well as single threaded ones.                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Unrolled linked list is a variation on the linked list which stores multiple elements in     **
 **  each node. It can dramatically increase cache performance, while decreasing the memory       **
 **  overhead associated with storing list metadata such as references.                           **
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

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_DYNAMIC_LIST_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_DYNAMIC_LIST_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/container.h>
#include <system/configuration.h>
#include <memory_allocator.h>
#include <utilities/function_macros.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE_SIZE CONFIG_MACHINE_CACHE_LINE_SIZE
#endif /* CONFIG_MACHINE_CACHE_LINE_SIZE */

#ifndef DYNAMIC_LIST_LINK_SIZE
#	ifndef CACHE_LINE_SIZE
#		error Compile-time assertion: Either define the list block size (DYNAMIC_LIST_LINK_SIZE) or define CACHE_LINE_SIZE.
#	else /* CACHE_LINE_SIZE */
#		define DYNAMIC_LIST_LINK_SIZE (CACHE_LINE_SIZE / sizeof(void*))
#	endif
#endif /* DYNAMIC_LIST_LINK_SIZE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct dynamic_list dynamic_list_t;
typedef struct dynamic_list_link dynamic_list_link_t;
typedef struct dynamic_list_terminator dynamic_list_terminator_t;

typedef struct dynamic_list_link {
	dynamic_list_link_t		*	next,	* prev;	/* next and previous links */
	const void					*	E [DYNAMIC_LIST_LINK_SIZE];	/* the reference to the elements */
	unsigned short					size;
	dynamic_list_t			*	L;					/* the dynamic list this link is part of */
} dynamic_list_link_t;

typedef struct dynamic_list_terminator {
	dynamic_list_link_t		*	next,	* prev;	/* next and previous links */
} dynamic_list_terminator_t;

typedef struct dynamic_list {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;					/* dynamic_list : container (dynamic_list is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;					/* the memory allocator for the dynamic_list */
	dynamic_list_terminator_t		Head, Tail;		/* the head and tail links of the list */
	size_t								size;				/* the total number of elements in the dynamic_list */

} dynamic_list_t;

#define __lib_to_dynamic_list(_obj)		(upcast(dynamic_list_t,__class_UnrolledListContainer,(_obj)))
#define __object_is_dynamic_list(_obj)	(dynamic_cast(dynamic_list_t,__class_UnrolledListContainer,(_obj)) != NULL)

typedef struct __oca_dynamic_list_construction_arguments {
	__oca_container_construction_arguments_t	cca;
} __oca_dynamic_list_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_UnrolledListContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline dynamic_list_t* dynamic_list_allocate (const_string name, const memory_allocator_t* allocator);
static inline dynamic_list_t* dynamic_list_initialize (dynamic_list_t* list, const_string name, const memory_allocator_t* allocator);

static inline dynamic_list_link_t* dynamic_list_link_allocate (dynamic_list_t* L, const void* e);

static inline void dynamic_list_delete (dynamic_list_t* L);
static inline void dynamic_list_deinitialize (dynamic_list_t* list);
static inline void dynamic_list_link_delete (dynamic_list_link_t* l);

static inline const_string dynamic_list_name (const dynamic_list_t* L);
static inline size_t dynamic_list_size (const dynamic_list_t* L);
static inline bool dynamic_list_is_empty (const dynamic_list_t* L);

static inline const_string dynamic_list_rename (dynamic_list_t* L, const_string name);

static inline const dynamic_list_link_t* dynamic_list_head (const dynamic_list_t* L);
static inline const dynamic_list_link_t* dynamic_list_tail (const dynamic_list_t* L);

static inline const void* dynamic_list_head_element (const dynamic_list_link_t* l);
static inline const void* dynamic_list_tail_element (const dynamic_list_link_t* l);

static inline dynamic_list_link_t* dynamic_list_insert_after (dynamic_list_link_t* l, const void* e);
static inline dynamic_list_link_t* dynamic_list_insert_before (dynamic_list_link_t* l, const void* e);

static inline dynamic_list_link_t* dynamic_list_link_remove (dynamic_list_link_t* l);

static inline dynamic_list_link_t* dynamic_list_push (dynamic_list_t* L, const void* e);
static inline dynamic_list_link_t* dynamic_list_pop (dynamic_list_t* L);

static inline size_t dynamic_list_link_size (dynamic_list_t* L);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_dynamic_list_link_forward / for_each_dynamic_list_link_backward
 * Description : Iterate through the given dynamic_list advancing / receding to the next / previous element's
 *               link on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The dynamic list to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_dynamic_list_link_forward(L, It) \
	for ( (It) = (L)->Head.next; (It) != (dynamic_list_link_t *) &((L)->Tail); (It) = (It)->next )

#define for_each_dynamic_list_link_backward(L, It) \
	for ( (It) = (L)->Tail.prev; (It) != (dynamic_list_link_t *) &((L)->Head); (It) = (It)->prev )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_dynamic_list_link_forward_mutable / for_each_dynamic_list_link_backward_mutable
 * Description : Iterate through the given dynamic_list advancing / receding to the next / previous element's
 *               link on each iteration with the possibility to change the dynamic_list (remove links) as the
 *               loop progresses.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The dynamic list to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_dynamic_list_link_forward_mutable(L, It, ItTmp) \
	for ( (It) = (L)->Head.next, ((ItTmp) = (It) ? (It)->next : NULL); (It) != (dynamic_list_link_t*)&((L)->Tail); (It) = (ItTmp), (ItTmp) = (ItTmp)->next )

#define for_each_dynamic_list_link_backward_mutable(L, It, ItTmp) \
	for ( (It) = (L)->Tail.prev, ((ItTmp) = (It) ? (It)->prev : NULL); (It) != (dynamic_list_link_t*)&((L)->Head); (It) = (ItTmp), (ItTmp) = (ItTmp)->prev )

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Macros Name : for_each_dynamic_link_element_forward / for_each_dynamic_link_element_backward
 * Description : Iterate through the given dynamic list link advancing / receding to the next / previous
 *               element's link on each iteration.
 * ------------------------------------------------------------------------------------------------------
 * Input       : @l - The dynamic list link to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_dynamic_link_element_forward(l, It, index) \
	for ( (index) = 0, (It) = (l)->E[index]; index < (l)->size; ++(index), (It) = (l)->E[index] )

#define for_each_dynamic_link_element_backward(l, It, index) \
	for ( (index) = 0, (It) = (l)->E[(l)->size > (index) + 1 ? (l)->size - (index) - 1 : 0]; \
			(index) < (l)->size; ++(index), (It) = (l)->E[(l)->size > (index) + 1? (l)->size - (index) - 1 : 0] )

#define for_each_dynamic_list_element_forward(L, It, elem, index) \
	for_each_dynamic_list_link_forward(L, It) 						\
		for_each_dynamic_link_element_forward(It, elem, index)

#define for_each_dynamic_list_element_backward(L, It, index) \
	for_each_dynamic_list_link_backward(L, It) 						\
		for_each_dynamic_link_element_backward(l, It, index)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : dynamic_list_allocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Create a new dynamic_list container for sequential forward and backward data access.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new dynamic_list to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dynamic_list or NULL in case of insufficient allocator's space.
 *****************************************************************************************************************/

static inline dynamic_list_t*
dynamic_list_allocate (const_string name, const memory_allocator_t *const A)
{
	debug_printf_function_trace("name=%p,A=%p", name, (void*)A);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dynamic_list_construction_arguments_t ulca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
	};

	return new (__class_UnrolledListContainer, A, &status, &ulca);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : dynamic_list_initialize
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an existing dynamic_list container for sequential forward and backward data access.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new dynamic_list to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dynamic_list or NULL in case of insufficient allocator's space.
 *****************************************************************************************************************/

static inline dynamic_list_t*
dynamic_list_initialize (dynamic_list_t *const list, const_string name, const memory_allocator_t *const A)
{
	debug_printf_function_trace("list=%p,name=%p,A=%p", list, name, A);

	function_precondition ( list != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dynamic_list_construction_arguments_t ulca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
	};

	return init (list, __class_UnrolledListContainer, &status, &ulca);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : dynamic_list_link_allocate
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Create a new dynamic_list link for sequential forward and backward data access.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new dynamic_list to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dynamic_list or NULL in case of insufficient allocator's space.
 *****************************************************************************************************************/

static inline dynamic_list_link_t*
dynamic_list_link_allocate (dynamic_list_t *const L, const void *const e)
{
   debug_printf_function_trace("L=%p,e=%p", (void*)L, e);

	function_precondition ( L != NULL );
	function_precondition ( L->A != NULL );

	dynamic_list_link_t *const l = L->A->allocate(L->A, sizeof(*l));

	if ( unlikely ( l == NULL ) )
		return NULL;

	l->E[0]	= e;
	l->prev	= l->next = NULL;
	l->L		= L;
	l->size	= e == NULL ? 0 : 1;

	return l;
}

static inline void
dynamic_list_deinitialize (dynamic_list_t* list)
{
   debug_printf_function_trace("L=%p", list);

	dynamic_list_link_t* It, * ItSafe;

	for_each_dynamic_list_link_backward_mutable (list, It, ItSafe)
		dynamic_list_link_remove(It);

	list->size	= 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_delete / dynamic_list_link_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a dynamic_list container / link and release associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
dynamic_list_delete (dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	object_delete(L);
}

static inline void
dynamic_list_link_delete (dynamic_list_link_t *const l)
{
   debug_printf_function_trace("l=%p", (void*)l);

	if ( unlikely ( l == NULL ) )
		return;

	assert ( l->L != NULL );
	assert ( l != (dynamic_list_link_t*)&(l->L->Head) && l != (dynamic_list_link_t*)&(l->L->Tail) );
	assert ( l->L->A != NULL );

	const memory_allocator_t *const A = l->L->A;

	dynamic_list_link_remove(l);

	l->L 		= NULL;
	l->size	= 0;

	A->free(A, l);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_head / dynamic_list_tail
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the link that is at the head / tail of the given dynamic_list
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list whose head / tail link is requested
 * Return        : A pointer to the link at the head / tail of the given dynamic_list
 *                 NULL if the dynamic_list is empty.
 *******************************************************************************************************/

static inline const dynamic_list_link_t*
dynamic_list_head (const dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return L->Head.next;
}

static inline const dynamic_list_link_t*
dynamic_list_tail (const dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return L->Tail.prev;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_head_element / dynamic_list_tail_element
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is at the head / tail of the given dynamic_list
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list whose head / tail element is requested
 * Return        : A pointer to the element at the head / tail of the given dynamic_list
 *                 NULL if the dynamic_list is empty.
 *******************************************************************************************************/

static inline const void*
dynamic_list_head_element (const dynamic_list_link_t *const l)
{
   debug_printf_function_trace("l=%p", (void*)l);

	function_precondition ( l != NULL );
	function_precondition ( l->L != NULL );
	function_precondition ( l != (dynamic_list_link_t*)&(l->L->Head) && l != (dynamic_list_link_t*)&(l->L->Tail) );

	return l->E[0];
}

static inline const void*
dynamic_list_tail_element (const dynamic_list_link_t *const l)
{
   debug_printf_function_trace("l=%p", (void*)l);

	function_precondition ( l != NULL );
	function_precondition ( l->L != NULL );
	function_precondition ( l != (dynamic_list_link_t*)&(l->L->Head) && l != (dynamic_list_link_t*)&(l->L->Tail) );
	function_precondition ( l->size > 0 && l->size <= (sizeof(l->E) / sizeof(l->E[0])) );

	return l->E[l->size - 1];
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_insert_after / dynamic_list_insert_before
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element after / before a specific link
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @l - The link to insert after / before.
 *                 @e - The new link to insert.
 * Return        : The inserted link @l on success or NULL in case there is not enough memory
 *******************************************************************************************************/

static inline dynamic_list_link_t*
dynamic_list_insert_after (dynamic_list_link_t *const l, const void *const e)
{
   debug_printf_function_trace("l=%p,e=%p", (void*)l, e);

	function_precondition ( l != NULL );
	function_precondition ( e != NULL );
	function_precondition ( l->L != NULL );	/* a link must be part of an dynamic_list; by itself it has no meaning */

	dynamic_list_link_t* le = l;

	if ( unlikely ( l->size >= (sizeof(l->E) / sizeof(l->E[0])) ) ) {

		if ( unlikely ( (le = dynamic_list_link_allocate(l->L, e)) == NULL ) )
			return NULL;

		assert ( l->next != NULL );
		l->next->prev = le;

		le->next = l->next;
		le->prev	= l;
		l->next	= le;

	} else {
		l->E[l->size++] = e;
		assert ( l->size > 0 );
	}

	l->L->size++;
	assert ( l->L->size > 0 );

	return le;
}

static inline dynamic_list_link_t*
dynamic_list_insert_before (dynamic_list_link_t *const l, const void *const e)
{
   debug_printf_function_trace("l=%p,e=%p", (void*)l, e);

	function_precondition ( l != NULL );
	function_precondition ( e != NULL );
	function_precondition ( l->L != NULL );	/* a link must be part of an dynamic_list; by itself it has no meaning */

	dynamic_list_link_t* le = l;

	if ( unlikely ( l->size >= (sizeof(l->E) / sizeof(l->E[0])) ) ) {

		if ( unlikely ( (le = dynamic_list_link_allocate(l->L, e)) == NULL ) )
			return NULL;

		assert ( l->prev != NULL );
		l->prev->next = le;

		le->next = l;
		le->prev = l->prev;
		l->prev = le;

	} else {
		l->E[l->size++] = e;
		assert ( l->size > 0 );
	}

	l->L->size++;
	assert ( l->L->size > 0 );

	return le;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : dynamic_list_link_remove
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Remove a link (disassociate it) from the dynamic_list.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @L - The link to remove.
 * Return        : The new link inserted.
 * -----------------------------------------------------------------------------------------------------------
 *	Notes         : The memory allocated for the removed link is -NOT- reclaimed, use dynamic_list_link_delete
 *	                to release the memory back to the system.
 *************************************************************************************************************/

static inline dynamic_list_link_t*
dynamic_list_link_remove (dynamic_list_link_t *const l)
{
   debug_printf_function_trace("l=%p", (void*)l);

	function_precondition ( l != NULL );
	function_precondition ( l->L != NULL );
	function_precondition ( l != (dynamic_list_link_t*)&(l->L->Head) && l != (dynamic_list_link_t*)&(l->L->Tail) );

	assert ( l->L->size >= l->size );
	l->L->size -= l->size;

	assert ( l->next != NULL );
	assert ( l->prev != NULL );

	l->next->prev = l->prev;
	l->prev->next = l->next;

	l->prev = l->next = NULL;

	return l;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_push
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element after the current last element.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list to push the element to.
 * Return        : The new link inserted.
 *******************************************************************************************************/

static inline dynamic_list_link_t*
dynamic_list_push (dynamic_list_t *const L, const void *const e)
{
   debug_printf_function_trace("L=%p,e=%p", (void*)L, e);
	function_precondition ( L != NULL );
	return dynamic_list_insert_after(L->Tail.prev, e);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_pop
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is at the tail.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list to pop the tail element from.
 * Return        : The link removed.
 *******************************************************************************************************/

static inline dynamic_list_link_t*
dynamic_list_pop (dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return dynamic_list_link_remove(L->Tail.prev);
}

static inline size_t
dynamic_list_link_size (dynamic_list_t *const L)
{
	return sizeof(L->Head.next->E) / sizeof(L->Head.next->E[0]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given dynamic_list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list to delete.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given dynamic_list.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed).
 *******************************************************************************************************/

static inline const_string
dynamic_list_name (const dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
   function_precondition ( L != NULL );
   const object_t *const dynamic_list_object = static_cast(object_t*,L);
   return object_name(dynamic_list_object);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given dynamic_list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
dynamic_list_rename (dynamic_list_t *const L, const_string name)
{
	debug_printf_function_trace("L=%p,name=%p", (void*)L, name);

	function_precondition ( L != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const dynamic_list_object = static_cast(object*,L);
	return object_rename(dynamic_list_object, name);
}

/*******************************************************************************************************
 * Function Name : dynamic_list_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given dynamic_list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The dynamic_list whose number of elements is requested.
 * Return        : The number of elements in the given dynamic_list.
 *******************************************************************************************************/

static inline size_t
dynamic_list_size (const dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return L->size;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given dynamic_list has any member (empty or not).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @dynamic_list - The dynamic_list to check for emptiness.
 * Return        : true  - The dynamic_list has no member.
 *                 false - The dynamic_list has at least one member.
 *******************************************************************************************************/

static inline bool
dynamic_list_is_empty (const dynamic_list_t *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return L->size == 0 ? true : false;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_DYNAMIC_LIST_H__ */

