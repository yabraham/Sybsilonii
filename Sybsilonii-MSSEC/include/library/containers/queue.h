
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    queue.h                                                                         **
 **  Description: The queue container for FIFO (first-in first-out) data access.                  **
 **               This queue container is a concurrent non-blocking and wait-free data structure  **
 **               implementation and thus designed for simultaneous multithreaded environments    **
 **               as well as single threaded ones.                                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Queue is an abstract data type or container in which the entities in the container are kept  **
 **  in order and the principal operations on the collection are the addition of entities to the  **
 **  rear terminal position, known as push, and removal of entities from the front terminal       **
 **  position, known as pop. This makes the queue a First-In-First-Out (FIFO) data structure. In  **
 **  a FIFO data structure, the first element added to the queue will be the first one to be      **
 **  removed.                                                                                     **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_QUEUE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_QUEUE_H__ __FILE__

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

typedef struct queue queue;

typedef enum {
	Queue_Resize_Fixed		= 1,	/* fixed sized queue (no resizing) */
	Queue_Resize_Chained,			/* chained fixed size blocks */
	Queue_Resize_Uniform,			/* single block that gets reallocated on resize */
	Queue_Resize_Fibonacci,			/* imply Queue_Resize_Chained */
	Queue_Resize_Invalid,
	Queue_Resize_Valid = Queue_Resize_Fixed,	/* NOTE: Don't switch the order of ‘Queue_Resize_Valid’ and ‘Queue_Resize_Valid’ ! */
} queue_resize_config_t;

typedef struct queue {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;		/* queue : container (queue is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*		A;									/* the memory allocator for the queue */
	fixed_blocks_chain_t			*		B, * HeadB, * TailB;			/* chained blocks of the queue and pointer to the back block */
	const void 						**		HeadESlot, ** TailESlot;	/* the block slots where the front and back of the queue are located */
	atomic_counter_t						size;								/* the total number of elements in the queue */
	queue_resize_config_t				resize_config;					/* the dynamic nature of the queue, or how to resize the queue */

} queue_t;

#define __lib_to_queue_container(_obj)		(upcast(queue_t,__class_QueueContainer,(_obj)))
#define __object_is_queue_container(_obj)	(dynamic_cast(queue_t,__class_QueueContainer,(_obj)) != NULL)

typedef struct __oca_queue_container_construction_arguments {
	__oca_container_construction_arguments_t	cca;
												size_t	size_hint;
							queue_resize_config_t	resize_config;
} __oca_queue_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_QueueContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new queue container for last-in first-out data access.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new queue to create in the containers namespace.
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint   - The expected number of elements to be stored.
 *                 @resize_conf - The sequence to follow when resizing the stack.
 * Return        : The newly created queue or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline queue*
queue_allocate (const_string name, const memory_allocator_t *const A, size_t size_hint, queue_resize_config_t resize_conf, void *const parent);

static inline queue*
queue_initialize (queue_t *const queue, const_string name, const memory_allocator_t *const A,
						size_t size_hint, queue_resize_config_t resize_conf, void *const parent);

static inline void queue_deinitialize (queue_t *const queue);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a queue container and release associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
queue_delete (queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	object_delete(Q);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_front
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is at the front of the given queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue whose front element is requested.
 * Return        : A pointer to the element on front of the given queue or NULL if the queue is empty.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The returned element is -not- removed from the queue. For that see queue_remove().
 *******************************************************************************************************/

extern void* queue_front (const queue *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element at the back of the queue (ENQUEUE).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue to insert the new element to.
 *                 @E - The new element to insert.
 * Return        : The inserted element @E on success or NULL on error.
 *******************************************************************************************************/

extern void* queue_insert (queue *const Q, const void *const e);
#define queue_enqueue(Q, e) queue_insert((Q), (e))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is at the front of the given queue (DEQUEUE).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue to remove the front element from.
 * Return        : The element that was on the front of the given queue
 *                 NULL in case the given queue is empty
 *******************************************************************************************************/

extern void* queue_remove (queue *const Q);
#define queue_dequeue(Q) queue_remove(Q)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_flush.
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all elements of the given queue and release their associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue whose elements are to be completely removed.
 * Return        : None.
 *******************************************************************************************************/

extern void queue_flush (queue *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue to delete.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given queue.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed).
 *******************************************************************************************************/

static inline const_string
queue_name (const queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	const object_t *const queue_object = static_cast(object_t*,Q);
	return object_name(queue_object);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
queue_rename (queue *const Q, const_string name)
{
	debug_printf_function_trace("Q=%p,name=%p", Q, name);

	function_precondition ( Q != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const queue_object = static_cast(object*,Q);
	return object_rename(queue_object, name);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue whose number of elements is requested.
 * Return        : The number of elements in the given queue.
 *******************************************************************************************************/

extern size_t queue_size (const queue *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given queue has any member (empty or not).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @queue - The queue to check for emptiness.
 * Return        : true  - The queue has no member.
 *                 false - The queue has at least one member.
 *******************************************************************************************************/

extern bool queue_is_empty (const queue *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : for_each_queue_removed_element
 * Description : Remove elements from the given queue in succession advancing to the next element on
 *               each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @Q - The queue to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_queue_removed_element(Q, It) 										\
	for ( (It) = queue_remove(Q); (It) != NULL; (It) = queue_remove(Q) )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_queue_element_forward / for_each_queue_element_backward
 * Description : Iterate through the given queue advancing / receding to the next / previous element's
 *               on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @L - The queue to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_queue_element_forward(Q, It, element)																						\
	for ( (It) = (void*)(Q)->B->E, (element) = ((It) != (void*)(Q)->B->T && (It) != NULL) ? *(It) : NULL; 					\
			((It) == ((void*)(Q)->B->T)) ? ((It) = (void*)((fixed_blocks_chain_t*)atomic_pointer_read(&((Q)->B->CB))),		\
				(It) != NULL && ((It) = (void*)((fixed_blocks_chain_t*)(It))->E)) : (It) != NULL,									\
					(element) = ((It) != (void*)(Q)->TailESlot && (It) != NULL) ? *(It) : NULL, (element) != NULL;				\
			(It) = (void*)(((char*)(It)) + sizeof(void*)) )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef NDEBUG

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_capacity
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given queue without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue whose capacity is requested
 * Return        : The capacity (number of free element slots) in the given queue.
 *******************************************************************************************************/

extern size_t queue_debug_capacity (const queue *const Q);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* !NDEBUG */

static inline queue*
queue_allocate (const_string name, const memory_allocator_t *const A, size_t size_hint, queue_resize_config_t resize_conf,
					 void *const parent)
{
	debug_printf_function_trace("name=%p,A=%p,size_hint=%lu,resize_conf=%d,parent=%p",
		name, A, size_hint, resize_conf, parent);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif /* CACHE_LINE_SIZE */
	}

	if ( unlikely ( resize_conf <= 0 || resize_conf >= Queue_Resize_Invalid ) )
		resize_conf = Queue_Resize_Chained;

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_queue_container_construction_arguments_t qcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.size_hint = size_hint,
		.resize_config = resize_conf,
	};

	return new (__class_QueueContainer, A, &status, &qcca);
}

static inline queue*
queue_initialize (queue_t *const queue, const_string name, const memory_allocator_t *const A,
						size_t size_hint, queue_resize_config_t resize_conf, void *const parent)
{
	debug_printf_function_trace("queue=%p,name=%p,A=%p,size_hint=%u,resize_conf=%u,parent=%p",
		queue, name, A, size_hint, resize_conf, parent);

	function_precondition ( queue != NULL );
	function_precondition ( name != NULL );
	function_precondition ( A != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_queue_container_construction_arguments_t qcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.size_hint = size_hint,
		.resize_config = resize_conf,
	};

	return init (queue, __class_QueueContainer, &status, &qcca);
}

static inline void
queue_deinitialize (queue_t *const queue)
{
	debug_printf_function_trace("queue=%p", queue);
	function_precondition ( queue != NULL );
	deinit (queue);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_QUEUE_H__ */

