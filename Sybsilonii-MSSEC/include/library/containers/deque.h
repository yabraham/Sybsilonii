
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    deque.h                                                                         **
 **  Description: The double-ended deque container.                                               **
 **               This dequeue container is a concurrent non-blocking and wait-free data          **
 **               structure implementation and thus designed for simultaneous multithreaded       **
 **               environments as well as single threaded ones.                                   **
 **                                                                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Dequeue is an abstract data type that generalizes a queue, for which elements can be added   **
 **  to or removed from either the front (head) or back (tail).                                   **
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
**  Search        O(n/2)    O(n)
**  Insert        O(1)      O(1)
**  Remove        O(1)      O(1)
**  Delete        O(1)      O(1)
**/

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_DEQUE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_DEQUE_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/container.h>
#include <library/fixed_blocks_chain.h>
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

typedef struct deque deque;

typedef enum {
	Deque_Resize_Fixed		= 1,	/* fixed sized deque (no resizing) */
	Deque_Resize_Chained,			/* chained fixed size blocks */
	Deque_Resize_Uniform,			/* single block that gets reallocated on resize */
	Deque_Resize_Fibonacci,			/* imply Deque_Resize_Chained */
	Deque_Resize_Invalid,
	Deque_Resize_Valid = Deque_Resize_Fixed,
} deque_resize_config_t;

typedef struct deque {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;									/* deque : container (deque is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;									/* the memory allocator for the deque */
	fixed_blocks_chain_t			*	HeadB, * TailB;				/* chained blocks of the deque's front */
	const void						**	HeadESlot, ** TailESlot;	/* the front and back elements of the deque */
	atomic_counter_t					size;								/* the total number of elements in the deque */
	deque_resize_config_t			resize_config;					/* how to resize the deque */

} deque_t;

#define __lib_to_dequeue(_obj)		(upcast(deque_t,__class_DequeContainer,(_obj)))
#define __object_is_dequeue(_obj)	(dynamic_cast(deque_t,__class_DequeContainer,(_obj)) != NULL)

typedef struct __oca_deque_container_construction_arguments {
	__oca_container_construction_arguments_t	cca;
	size_t												size_hint;
	deque_resize_config_t							resize_config;
} __oca_deque_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_DequeContainer;
/* ---------------------------------------------------------------------------------------------------- */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new deque container for first-in first-out data access
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new deque to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint   - The expected number of elements to be stored.
 *                 @resize_conf - The sequence to follow when resizing the deque.
 * Return        : The newly created deque or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline deque*
deque_allocate (const_string name, const memory_allocator_t *const A, size_t size_hint, deque_resize_config_t resize_conf)
{
	debug_printf_function_trace("name=%p,A=%p,size_hint=%lu,resize_conf=%d", name, A, size_hint, resize_conf);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif
	}

	if ( unlikely ( resize_conf <= Deque_Resize_Valid || resize_conf >= Deque_Resize_Invalid ) )
		resize_conf = Deque_Resize_Chained;

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_deque_container_construction_arguments_t dcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.size_hint = size_hint,
		.resize_config = resize_conf,
	};

	return new (__class_DequeContainer, A, &status, &dcca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize an existing deque container for first-in first-out data access.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new deque to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint   - The expected number of elements to be stored.
 *                 @resize_conf - The sequence to follow when resizing the deque.
 * Return        : The newly created deque or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline deque*
deque_initialize (deque *const deque, const_string name, const memory_allocator_t *const A, size_t size_hint, deque_resize_config_t resize_conf)
{
	debug_printf_function_trace("deque=%p,name=%p,A=%p,size_hint=%lu,resize_conf=%d", deque, name, A, size_hint, resize_conf);

	function_precondition ( deque != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif
	}

	if ( unlikely ( resize_conf <= Deque_Resize_Valid || resize_conf >= Deque_Resize_Invalid ) )
		resize_conf = Deque_Resize_Chained;

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_deque_container_construction_arguments_t dcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.size_hint = size_hint,
		.resize_config = resize_conf,
	};

	return init (deque, __class_DequeContainer, &status, &dcca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a deque container and release associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque to delete
 * Return        : None.
 *******************************************************************************************************/

static inline void
deque_delete (deque *const Q)
{
	debug_printf_function_trace("Q=%p", (void*)Q);
	object_delete(Q);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_front
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is at the front of the given deque
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose front element is requested
 * Return        : A pointer to the element at front of the given deque
 *                 NULL if the deque is empty
 *******************************************************************************************************/

extern const void* deque_front (const deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_back
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is at the back of the given deque
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose front element is requested
 * Return        : A pointer to the element at front of the given deque
 *                 NULL if the deque is empty
 *******************************************************************************************************/

extern const void* deque_back (const deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_insert_front / deque_insert_back
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element at the front / back of the deque (PREPEND / APPEND)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque to add the new element at the front / back.
 *                 @E - The new element to insert
 * Return        : The inserted element @E on success or NULL on error
 *******************************************************************************************************/

extern const void* deque_insert_front (deque *const Q, const void *const e);
extern const void* deque_insert_back (deque *const Q, const void *const e);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : deque_remove_front / deque_remove_back
 * --------------------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is at the front / back of the given deque (REMOVE_HEAD / REMOVE_TAIL)
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque to remove the front / back element from
 * Return        : The element that was at the front of the given deque
 *                 NULL in case the given deque is empty
 ***************************************************************************************************************/

extern const void* deque_remove_front (deque *const Q);
extern const void* deque_remove_back (deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given deque
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque to delete
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given deque
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

static inline const_string
deque_name (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", (void*)Q);
	function_precondition ( Q != NULL );
	const object_t *const deque_object = static_cast(object_t*,Q);
	return object_name(deque_object);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given deque
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
deque_rename (deque *const Q, const_string name)
{
	debug_printf_function_trace("Q=%p,name=%p", (void*)Q, name);

	function_precondition ( Q != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const deque_object = static_cast(object*,Q);
	return object_rename(deque_object, name);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_flush
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all elements of the given deque and release their associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose elements are to be completely removed
 * Return        : None.
 *******************************************************************************************************/

extern void deque_flush (deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given deque
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose number of elements is requested
 * Return        : The number of elements in the given deque.
 *******************************************************************************************************/

extern size_t deque_size (const deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_available_slots
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given deque without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose availability is requested
 * Return        : The number of free element slots in the given deque.
 *******************************************************************************************************/

extern size_t deque_available_slots (const deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given deque has any member (empty or not)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @deque - The deque to check for emptiness
 * Return        : true  - The deque has no member
 *                 false - The deque has at least one member
 *******************************************************************************************************/

extern bool deque_is_empty (const deque *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_deque_removed_element_forward / for_each_deque_removed_element_backward
 * Description : Iterate through the given deque advancing / receding to the next / previous element
 *               on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @Q - The deque to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_deque_removed_element_forward(Q, It) \
	for ( (It) = deque_remove_front(Q); (It) != NULL; (It) = deque_remove_front(Q) )

#define for_each_deque_removed_element_backward(Q, It) \
	for ( (It) = deque_remove_back(Q); (It) != NULL; (It) = deque_remove_back(Q) )

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_capacity
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given deque without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The deque whose capacity is requested
 * Return        : The capacity (number of free element slots) in the given deque.
 *******************************************************************************************************/
extern size_t deque_debug_capacity (const deque *const Q);
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_DEQUE_H__ */
