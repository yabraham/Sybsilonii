
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    set.h                                                                           **
 **  Description: The set container.                                                              **
 **               This set container is a concurrent non-blocking and wait-free data structure    **
 **               implementation and thus designed for simultaneous multithreaded environments    **
 **               as well as single threaded ones.                                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  A set is an abstract data type that can store certain values, without any particular order,  **
 **  and no repeated values. It is a computer implementation of the mathematical concept of a     **
 **  finite set. Unlike most other collection types, rather than retrieving a specific element    **
 **  from a set, one typically tests a value for membership in a set.                             **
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
 *     notice, this set of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this set of conditions and the following disclaimer in the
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
**  Search        O(log n)  O(log n)
**  Insert        O(log n)  O(log n)
**  Remove        O(log n)  O(log n)
**  Delete        O(log n)  O(log n)
**/

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_SET_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_SET_H__ __FILE__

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

typedef struct set {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;				/* set : container (set is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator	*	A;				/* the memory allocator for the set */
	set_link_t						Head, Tail;	/* the head and tail links of the set */
	size_t							size;			/* the total number of elements in the set */

} set_t;

#define __lib_to_set_container(_obj)		(upcast(set_t,__class_SetContainer,(_obj)))
#define __object_is_set_container(_obj)	(dynamic_cast(set_t,__class_SetContainer,(_obj)) != NULL)

typedef struct __oca_set_container_construction_arguments {
	__oca_container_construction_arguments_t	cca;
	size_t												ring_size;
} __oca_set_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t __class_SetContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline set* set_allocate (const_string name, const memory_allocator_t* allocator);
static inline set* set_initialize (set* set, const_string name, const memory_allocator_t* allocator);

static inline set_link* set_link_allocate (set *const L, const void *const e);

static inline set* set_init (set *const L, const_string name, const memory_allocator_t* A);
static inline void set_deinit (set *const L);

static inline void set_delete (set *const L);
static inline void set_link_delete (set_link *const l);

static inline const_string set_name (const set const* L);
static inline unsigned long set_size (const set *const L);
static inline bool set_is_empty (const set *const L);

static inline const_string set_rename (set *const L, const_string name);

static inline const set_link* set_head (const set *const L);
static inline const set_link* set_tail (const set *const L);

static inline set_link* set_insert_after (set_link *const l, const void *const e);
static inline set_link* set_insert_before (set_link *const l, const void *const e);

static inline set_link* set_link_remove (set_link *const l);

static inline set_link* set_push (set *const L, const void *const e);
static inline set_link* set_pop (set *const L);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new set container for sequential forward and backward data access.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new set to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created set or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline set*
set_allocate (const_string name, const memory_allocator_t *const A)
{
	debug_printf_function_trace("name=%p,A=%p", name, (void*)A);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_set_container_construction_arguments_t scca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
	};

	return new (__class_SetContainer, A, &status, &scca);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : set_initialize
 * -------------------------------------------------------------------------------------------------------
 * Description   : Initialize an existing set container for sequential forward and backward data access.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new set to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created set or NULL in case of insufficient allocator's space.
 *********************************************************************************************************/

static inline set*
set_initialize (set* set, const_string name, const memory_allocator_t *const A)
{
	debug_printf_function_trace("set=%p,name=%p,A=%p", set, name, A);

	function_precondition ( set != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_set_container_construction_arguments_t scca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
	};

	return init (set, __class_SetContainer, &status, &scca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_link_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new set link for sequential forward and backward data access.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new set to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created set or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline set_link*
set_link_allocate (set *const L, const void *const e)
{
   debug_printf_function_trace("L=%p,e=%p", (void*)L, e);

	function_precondition ( L != NULL );
	function_precondition ( L->A != NULL );

	set_link *const l = L->A->allocate(sizeof(*l));

	if ( unlikely ( l == NULL ) )
		return NULL;

	l->e		= e;
	l->prev	= l->next = NULL;
	l->L		= L;

	return l;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_init
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a newly allocated linked rink set and acquire memory for the first link.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the first link.
 *******************************************************************************************************/

static inline set*
set_init (set *const L, const_string name, const memory_allocator_t *const A)
{
   debug_printf_function_trace("L=%p,name=%p,A=%p", (void*)L, (void*)name, (void*)A);

	function_precondition ( L != NULL );
	function_precondition ( A != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	L->Head.e		= L->Tail.e		= NULL;
	L->Head.prev	= L->Head.next	= &L->Tail;
	L->Tail.next	= L->Tail.prev	= &L->Head;
	L->Head.L		= L->Tail.L		= L;

	L->A		= A;
	L->size	= 0UL;

	return L;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_delete / set_link_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a set container / link and release associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The set to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
set_delete (set *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	object_delete(L);
}

static inline void
set_link_delete (set_link *const l)
{
   debug_printf_function_trace("l=%p", (void*)l);

	if ( unlikely ( l == NULL ) )
		return;

	assert ( l->L != NULL );
	assert ( l->L->A != NULL );

	const memory_allocator_t *const A = l->L->A;

	set_link_remove(l);

	l->L = NULL;
	l->e = NULL;

	A->free(l);
}

static inline void
set_deinit (set *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);

	function_precondition ( L != NULL );
	function_precondition ( L->A != NULL );
	function_precondition ( L->A->free != NULL );

	register set_link* link = L->Head.next;

	while ( likely ( link != &L->Tail ) ) {
		set_link *const chained_link = link->next;
		set_link_delete(link);
		link = chained_link;
	}

	function_postcondition ( L->size == 0 );

	L->Head.next	= L->Head.prev	= NULL;
	L->Tail.next	= L->Tail.prev	= NULL;
	L->A				= NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given set.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The set to delete.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given set.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed).
 *******************************************************************************************************/

static inline const_string
set_name (const set *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
   function_precondition ( L != NULL );
   const object_t *const set_object = static_cast(object_t*,L);
   return object_name(set_object);
}

/*******************************************************************************************************
 * Function Name : set_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given set.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The set whose number of elements is requested.
 * Return        : The number of elements in the given set.
 *******************************************************************************************************/

static inline size_t
set_size (const set *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	return L->size;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given set has any member (empty or not).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @set - The set to check for emptiness.
 * Return        : true  - The set has no member.
 *                 false - The set has at least one member.
 *******************************************************************************************************/

static inline bool
set_is_empty (const set *const L)
{
   debug_printf_function_trace("L=%p", (void*)L);
	function_precondition ( L != NULL );
	function_precondition ( (L->size == 0 && L->Head.next == &L->Tail && L->Tail.prev == &L->Head) || L->size > 0 );
	return L->size == 0 ? true : false;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given set.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The set whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
set_rename (set *const L, const_string name)
{
	debug_printf_function_trace("L=%p,name=%p", (void*)L, name);

	function_precondition ( L != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const set_object = static_cast(object*,L);
	return object_rename(set_object, name);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_add
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a new element into a set.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @l - The link to insert after / before.
 *                 @e - The new link to insert.
 * Return        : The inserted link @l on success or NULL in case there is not enough memory
 *******************************************************************************************************/

static inline set*
set_add (set *const S, const void *const e)
{
   debug_printf_function_trace("l=%p,e=%p", (void*)l, e);

	function_precondition ( l != NULL );
	function_precondition ( e != NULL );
	function_precondition ( l->L != NULL );	/* a link must be part of a set; by itself it has no meaning */

	set_link *const le = set_link_allocate(l->L, e);

	if ( unlikely ( le == NULL ) )
		return NULL;

	assert ( l->next != NULL );
	l->next->prev = le;

	le->next = l->next;
	le->prev	= l;
	l->next	= le;

	l->L->size++;
	assert ( l->L->size > 0 );

	return le;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove an element from a set.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @L - The link to remove.
 * Return        : The new link inserted.
 * -----------------------------------------------------------------------------------------------------
 *	Notes         : The memory allocated for the removed link is -NOT- reclaimed, use set_link_delete
 *	                to release the memory back to the system.
 *******************************************************************************************************/

static inline set*
set_remove (set *const L, const void *const e)
{
   debug_printf_function_trace("l=%p", (void*)l);

	function_precondition ( l != NULL );
	function_precondition ( l->L != NULL );

	assert ( l->L->size > 0 );
	l->L->size--;

	assert ( l->next != NULL );
	assert ( l->prev != NULL );

	l->next->prev = l->prev;
	l->prev->next = l->next;

	l->prev = l->next = NULL;

	return l;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : set_union / set_intersection / set_complement
 * -----------------------------------------------------------------------------------------------------
 * Description   : Produce the union / intersection / complement set of two given sets.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S1 - The first set.
 *                 @S2 - The second set.
 * Return        : A set that is the union / intersection / complement of the two given sets or NULL
 *                 in case the given set is empty
 *******************************************************************************************************/

static set* set_union (const set *const S1, const set *const S2);
static set* set_intersection (const set *const S1, const set *const S2);
static set* set_complement (const set *const S1, const set *const S2);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_set_link_forward / for_each_set_link_backward
 * Description : Iterate through the given set advancing / receding to the next / previous element's
 *               link on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The set to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_set_link_forward(L, It) \
	for ( (It) = (L)->Head.next; (It) != &(L)->Tail; (It) = (It)->next )

#define for_each_set_link_backward(L, It) \
	for ( (It) = (L)->Tail.prev; (It) != &(L)->Head; (It) = (It)->prev )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_set_link_forward_mutable / for_each_set_link_backward_mutable
 * Description : Iterate through the given set advancing / receding to the next / previous element's
 *               link on each iteration with the possibility to change the set (remove links) as the
 *               loop progresses.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The set to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_set_link_forward_mutable(L, It, ItTmp) \
	for ( (It) = (L)->Head.next, ((ItTmp) = (It) ? (It)->next : NULL); (It) != &(L)->Tail; (It) = (ItTmp), (ItTmp) = (ItTmp)->next )

#define for_each_set_link_backward_mutable(L, It, ItTmp) \
	for ( (It) = (L)->Tail.prev, ((ItTmp) = (It) ? (It)->prev : NULL); (It) != &(L)->Head; (It) = (ItTmp), (ItTmp) = (ItTmp)->prev )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_SET_H__ */

