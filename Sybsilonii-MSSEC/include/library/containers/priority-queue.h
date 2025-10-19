
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    priority-queue.h                                                                **
 **  Description: The priority queue data structure.                                              **
 **               This priority queue container is a concurrent non-blocking and wait-free data   **
 **               structure implementation and thus designed for simultaneous multithreaded       **
 **               environments as well as single threaded ones.                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   A priority queue is an associative (ordered) queue with the important feature that each     **
 **   stored element in the queue is associated with a priority level.                            **
 **   When an element is to be removed from the queue, the one with the highest priority will be  **
 **   removed first. That is, the items are (conceptually) stored in the queue in priority order  **
 **   instead of in insertion order.                                                              **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_PRIORITY_QUEUE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_PRIORITY_QUEUE_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory_allocator.h>
#include <library/containers/deque.h>
#include <utilities/function_macros.h>
#include <assertion.h>
#include <debug/debug_trace_print.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct priority_queue priority_queue;

typedef enum {
	PriorityQ_Resize_Chained	= Deque_Resize_Chained,
	PriorityQ_Resize_Uniform	= Deque_Resize_Uniform,
	PriorityQ_Resize_Fibonacci	= Deque_Resize_Fibonacci,
	PriorityQ_Resize_Valid		= Deque_Resize_Valid,
	PriorityQ_Resize_Invalid	= Deque_Resize_Invalid,
} priorityq_resize_config_t;

typedef struct priority_queue {
	const container_t _baseclass_;
	const memory_allocator_t	*	dynsel;
	unsigned long						num_priority_levels;
	struct {
		deque					*	queue;
		unsigned long			level;
	} highest_priority;
	deque						*	qv[1];
} priority_queue_t;

typedef priority_queue_t static_priority_queue_t;

#define define_static_priority_queue(_name,_nr_priolvls)																				\
	struct {																																			\
		const container_t _baseclass_;																										\
		const memory_allocator_t	*	dynsel;																								\
		const unsigned long				num_priority_levels;																				\
		struct {																																		\
			deque					*	queue;																										\
			unsigned long			level;																										\
		} highest_priority;																														\
		deque						*	qv[nr_priolvls];																							\
	} _name = { ._baseclass_= *__class_PriorityQContainer, .dynsel = NULL, .num_priority_levels = _nrpriolvls,		\
		.highest_priority = { .queue = NULL }, .qv = { 0 }, }

typedef struct dynamic_priority_queue {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;	/* priority_queue : container (priority_queue is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	const memory_allocator_t	*	A;
	unsigned long						num_priority_levels;

	struct {
		deque					*		queue;
		unsigned long				level;
	} highest_priority;

	deque	**		qv;

} dynamic_priority_queue_t;

#define __lib_to_dynamic_priority_queue(_obj)		(upcast(dynamic_priority_queue_t,__class_PriorityQContainer,(_obj)))
#define __object_is_dynamic_priority_queue(_obj)	(dynamic_cast(dynamic_priority_queue_t,__class_PriorityQContainer,(_obj)) != NULL)

typedef struct __oca_dynamic_priority_queue_construction_arguments {
	__oca_container_construction_arguments_t	cca;
	unsigned int										nr_priority_levels;
	size_t												size_hint;
	priorityq_resize_config_t						resize_config;
} __oca_dynamic_priority_queue_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_PriorityQContainer;
/* ---------------------------------------------------------------------------------------------------- */

typedef struct {
	void				*	e;
	unsigned int		prio;
} priorityq_container_element_t;

#define priority_queue_dynamic_cast(var) \
	((var)->dynsel == NULL ? ((priority_queue_t*)(var))->qv : ((dynamic_priority_queue_t*)(var))->qv)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Allocation and deallocation of dynamic priority queues and other dynamic priority queue-related functions:
 */

static inline dynamic_priority_queue_t* dynamic_priority_queue_allocate
	(const_string name, const memory_allocator_t* A, unsigned int nr_priority_levels, size_t size_hint,
	 priorityq_resize_config_t resize_conf, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline dynamic_priority_queue_t*
dynamic_priority_queue_initialize (dynamic_priority_queue_t* dynprioq, const_string name, const memory_allocator_t *const A, unsigned int nr_priority_levels,
											  size_t size_hint, priorityq_resize_config_t resize_conf, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline const memory_allocator_t* dynamic_priority_queue_allocator (const dynamic_priority_queue_t *const priority_queue);

extern dynamic_priority_queue_t* dynamic_priority_queue_adjust_to_n_levels
	(dynamic_priority_queue_t *const priority_queue, unsigned int newnpriolvls, unsigned int* oldnpriolvls);


/* Delete priority queue (either static or dynamic) and release allocated resources back to the system */
static inline void priority_queue_delete (void* priority_queue);

/*
 * Priority queue utility and manipulation functions:
 */

static inline const void* priority_queue_insert (void* priority_queue, unsigned int priority, const void* e);
static inline const void* priority_queue_insert_front (void* priority_queue, unsigned int priority, const void* e);
static inline const void* priority_queue_remove (void* priority_queue);
static inline const void* priority_queue_top (const void* priority_queue);
static inline unsigned long priority_queue_num_priority_levels (const void* priority_queue);
static inline unsigned long priority_queue_size (const void* priority_queue);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : dynamic_priority_queue_allocate
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Create a new dynamic priority queue container.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @A (allocator)       - The memory allocator to use for allocation and re-allocation.
 *                 @num_priority_levels - The number of initial priorities (can be dynamically increased and decreased).
 *                 @size_hint           - The expected number of elements to be stored.
 *                 @resize_conf         - The sequence to follow when resizing the stack.
 * Return        : The newly created dynamic priority queue or NULL in case of insufficient allocator's space.
 *********************************************************************************************************************/

static inline dynamic_priority_queue_t*
dynamic_priority_queue_allocate (const_string name, const memory_allocator_t *const A, unsigned int nr_priority_levels,
											size_t size_hint, priorityq_resize_config_t resize_conf, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,nr_priority_levels=%u,size_hint=%lu,resize_conf=%lu,parent=%p,cookie=%p",
		name, A, nr_priority_levels, size_hint, resize_conf, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->reallocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( nr_priority_levels > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dynamic_priority_queue_construction_arguments_t dpqca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
		},
		.nr_priority_levels = nr_priority_levels,
		.size_hint 			  = size_hint,
		.resize_config		  = resize_conf,
	};

	return new (__class_PriorityQContainer, A, &status, &dpqca);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : dynamic_priority_queue_initialize
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Initialize an existing dynamic priority queue container.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @A (allocator)     - The memory allocator to use for allocation and re-allocation.
 *                 @num_priority_levels - The number of initial priorities (can be dynamically increased and decreased).
 *                 @size_hint         - The expected number of elements to be stored.
 *                 @resize_conf       - The sequence to follow when resizing the stack.
 * Return        : The newly created dynamic priority queue or NULL in case of insufficient allocator's space.
 *********************************************************************************************************************/

static inline dynamic_priority_queue_t*
dynamic_priority_queue_initialize (dynamic_priority_queue_t* dynprioq, const_string name, const memory_allocator_t *const A, unsigned int nr_priority_levels,
											  size_t size_hint, priorityq_resize_config_t resize_conf, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("dynprioq=%p,name=%p,A=%p,nr_priority_levels=%u,size_hint=%lu,resize_conf=%lu,parent=%p,cookie=%p",
		dynprioq, name, A, nr_priority_levels, size_hint, resize_conf, parent, cookie);

	function_precondition ( dynprioq != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->reallocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( nr_priority_levels > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dynamic_priority_queue_construction_arguments_t dpqca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.memory_allocator = A,
		},
		.nr_priority_levels = nr_priority_levels,
		.size_hint			  = size_hint,
		.resize_config		  = resize_conf,
	};

	return init (dynprioq, __class_PriorityQContainer, &status, &dpqca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_queue_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a both static and dynamic priority queue container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @qp - The static or dynamic priority queue to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
priority_queue_delete (void *const qp)
{
   debug_printf_function_trace("priority_queue=%p", qp);

	priority_queue_t *const priority_queue = qp;

	if ( priority_queue->dynsel == NULL ) /* is static? */
   	for ( unsigned int level = priority_queue->num_priority_levels; level > 0; --level )
   	   deque_delete(priority_queue_dynamic_cast(priority_queue)[level - 1]);
	else /* dynamic */
		object_delete(qp);
}

/*******************************************************************************************************
 * Function Name : dynamic_priority_queue_allocator
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the memory allocator of the given dynamic priority queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @B - The dynamic priority queue whose number of elements is requested.
 * Return        : The number of elements in the given dynamic priority queue.
 *******************************************************************************************************/

static inline const memory_allocator_t *
dynamic_priority_queue_allocator (const dynamic_priority_queue_t *const dyn_priority_queue)
{
   debug_printf_function_trace("priority_queue=%p", (void*)dyn_priority_queue);
   function_precondition ( dyn_priority_queue != NULL );
	return dyn_priority_queue->A;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_queue_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given priority queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @qp - The priority queue to query.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given priority queue @qp.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed).
 ********************************************************************************************************/

static inline const_string
priority_queue_name (const void *const qp)
{
	debug_printf_function_trace("priority_queue=%p", (void*)qp);
	function_precondition ( qp != NULL );
	const object_t *const priority_queue_object = static_cast(object_t*,qp);
	return object_name(priority_queue_object);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_queue_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given priority queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @qp - The priority queue whose name is to be changed.
 * Return        : A pointer to the new name character string or NULL if the there isn't sufficient
 *                 memory available.
 ********************************************************************************************************/

static inline const_string
priority_queue_rename (priority_queue_t *const qp, const_string name)
{
   debug_printf_function_trace("priority_queue=%p,name=%p", (void*)qp, name);

   function_precondition ( qp != NULL );
   function_precondition ( name != NULL && *name != '\0' );

   object *const priority_queue_object = static_cast(object*,qp);
   return object_rename(priority_queue_object, name);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : priority_queue_insert
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Insert an element @e with priority @priority into the priority queue @priority_queue.
 **************************************************************************************************************/

static inline const void*
priority_queue_insert (void* qp, unsigned int priority, const void* e)
{
   debug_printf_function_trace("priority_queue=%p,priority=%u,e=%p", qp, priority, e);

	priority_queue_t *const priority_queue = qp;

	function_precondition ( priority_queue != NULL );
	function_precondition ( priority < priority_queue->num_priority_levels );

	deque *const queue = priority_queue_dynamic_cast(priority_queue)[priority];
	assert ( queue != NULL );

	if ( priority_queue->highest_priority.queue == NULL || priority < priority_queue->highest_priority.level ) {
		priority_queue->highest_priority.queue = queue;
		priority_queue->highest_priority.level = priority;
	}

	return deque_insert_back(queue, e);
}

static inline const void*
priority_queue_insert_front (void* qp, unsigned int priority, const void* e)
{
   debug_printf_function_trace("priority_queue=%p,priority=%u,e=%p", qp, priority, e);

	priority_queue_t *const priority_queue = qp;

	function_precondition ( priority_queue != NULL );
	function_precondition ( priority < priority_queue->num_priority_levels );

	deque *const queue = priority_queue_dynamic_cast(priority_queue)[priority];
	assert ( queue != NULL );

	if ( priority < priority_queue->highest_priority.level ) {
		priority_queue->highest_priority.queue = queue;
		priority_queue->highest_priority.level = priority;
	}

	return deque_insert_front(queue, e);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_queue_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove an element with the highest priority from priority queue @priority_queue.
 ********************************************************************************************************/

static inline const void*
priority_queue_remove (void* qp)
{
   debug_printf_function_trace("priority_queue=%p", qp);

	priority_queue_t *const priority_queue = qp;
	function_precondition ( priority_queue != NULL );

	if ( priority_queue->highest_priority.queue == NULL )
		return NULL;

	assert ( !deque_is_empty(priority_queue->highest_priority.queue) );

	const void *const e = deque_remove_front(priority_queue->highest_priority.queue);

	if ( deque_is_empty(priority_queue->highest_priority.queue) ) {

		/* did we reach the lowest-priority queue? */
		if ( priority_queue->highest_priority.level >= priority_queue->num_priority_levels - 1 ) {
			priority_queue->highest_priority.queue = NULL;
		} else {
			const unsigned int new_highest_priority = priority_queue->highest_priority.level + 1;
			assert ( new_highest_priority < priority_queue->num_priority_levels );
			priority_queue->highest_priority.queue = priority_queue_dynamic_cast(priority_queue)[new_highest_priority];
			priority_queue->highest_priority.level = new_highest_priority;
		}
	}

	return e;
}

/* ________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function Name : priority_queue_top
 * ------------------------------------------------------------------------------------------------------------------------
 * Description   : Return the element with the highest priority (without removing) in the priority queue @priority_queue.
 **************************************************************************************************************************/

static inline const void*
priority_queue_top (const void* qp)
{
   debug_printf_function_trace("priority_queue=%p", qp);

	const priority_queue_t *const priority_queue = qp;
	function_precondition ( priority_queue != NULL );

	if ( priority_queue->highest_priority.queue == NULL )
		return NULL;

	assert ( !deque_is_empty(priority_queue->highest_priority.queue) );

	return deque_front(priority_queue->highest_priority.queue);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : priority_queue_get_queue_of
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Return the queue of the a priority (@priority) of the @priority_queue.
 *********************************************************************************************************************/

static inline const deque*
priority_queue_get_queue_of (const void* qp, unsigned int priority)
{
   debug_printf_function_trace("priority_queue=%p", qp);

	const priority_queue_t *const priority_queue = qp;
	function_precondition ( priority_queue != NULL );

	if ( priority >= priority_queue->num_priority_levels )
		return NULL;

	return priority_queue_dynamic_cast(priority_queue)[priority];
}

static inline unsigned long
priority_queue_num_priority_levels (const void* qp)
{
   debug_printf_function_trace("priority_queue=%p", qp);
	const priority_queue_t *const priority_queue = qp;
   function_precondition ( priority_queue != NULL );
	return priority_queue->num_priority_levels;
}

/*******************************************************************************************************
 * Function Name : priority_queue_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given priority queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @qp - The dynamic priority queue whose number of elements is requested.
 * Return        : The number of elements in the given dynamic priority queue @qp.
 *******************************************************************************************************/

static inline unsigned long
priority_queue_size (const void* qp)
{
   debug_printf_function_trace("priority_queue=%p", qp);

	const priority_queue_t *const priority_queue = qp;
   function_precondition ( priority_queue != NULL );

	deque **const qv = priority_queue_dynamic_cast(priority_queue);

	size_t n_elements = 0UL;
	for ( unsigned int idx = 0; idx < priority_queue->num_priority_levels; ++idx )
		n_elements += deque_size(qv[idx]);

	return n_elements;
}

#define for_each_in_priority_queue(priority_queue,queue)								\
	for ( unsigned int idx = 0;																\
			idx < (priority_queue)->num_priority_levels;									\
			(queue) = (priority_queue_dynamic_cast(priority_queue))[++idx] )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_PRIORITY_QUEUE_H__ */
