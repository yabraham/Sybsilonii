
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    priority-queue.c                                                                **
 **  Description: Priority-based FIFO (First-In First-Out) data access.                           **
 **               This priotity queue container is a concurrent non-blocking and wait-free data   **
 **               structure implementation and thus designed for simultaneous multithreaded       **
 **               environments.                                                                   **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/containers/priority-queue.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	priority_queue_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		priority_queue_destructor	(void *const self);

static const void*	priority_queue_container_insert	(container_t *const C, const void *const e);
static const void*	priority_queue_container_remove	(container_t *const C, const void *const e);
static const_string	priority_queue_container_name		(const container_t *const C);
static const_string	priority_queue_container_rename	(container_t *const C, const_string name);
static size_t			priority_queue_container_size		(const container_t *const C);

/* Initialize priority queue (both static and dynamic) */
static priority_queue_t* priority_queue_init
	(void* priority_queue, const memory_allocator_t* A, size_t size_hint, priorityq_resize_config_t resize_conf);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _PriorityQContainerClass_ = {
	._baseclass_ = {
		.name				= "priority_queue",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= priority_queue_constructor,
			.destruct	= priority_queue_destructor,
			.size			= sizeof(priority_queue_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_PriorityQContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= priority_queue_container_insert,
	.remove				= priority_queue_container_remove,
	.name					= priority_queue_container_name,
	.rename				= priority_queue_container_rename,
	.size					= priority_queue_container_size,
};

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : priority_queue_init
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Initialize both static and dynamic priority queue @priority_queue to a well-defined state.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @qp (priority_queue) - The priority queue to initialize.
 *                 @A (allocator)       - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint           - The estimated size to pass to the deque backing store.
 *                 @resize_conf         - The resizing policy to pass to the deque backing store.
 * Return        : The initialized priority queue or NULL in case of insufficient allocator's space.
 *********************************************************************************************************************/

static priority_queue_t*
priority_queue_init (void* qp, const memory_allocator_t *const A, size_t size_hint, priorityq_resize_config_t resize_conf)
{
	debug_printf_function_trace("priority_queue=%p,A=%p,size_hint=%lu,resize_conf=%lu", qp, A, size_hint, resize_conf);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	priority_queue_t *const priority_queue = qp;

	debug_printf_trace("priority_queue->num_priority_levels=%lu", priority_queue->num_priority_levels);

	function_precondition ( priority_queue != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->reallocate != NULL );
	function_precondition ( A->free != NULL );

	for ( unsigned long idx = 0; idx < priority_queue->num_priority_levels; ++idx ) {

		deque **const qv = priority_queue_dynamic_cast(priority_queue);
#define FORMATTED_NAME_LEN	64
		char* formatted_name = kmemallocate(FORMATTED_NAME_LEN);
		if ( unlikely ( formatted_name == NULL ) )
			break;
		snprintf(formatted_name, FORMATTED_NAME_LEN, "priority_queue-level-%lu", idx);
		qv[idx] = deque_allocate(formatted_name, A, size_hint, (deque_resize_config_t) resize_conf);
#undef FORMATTED_NAME_LEN

		if ( unlikely ( qv[idx] == NULL ) ) {
			/* roll back changes and abort operation returning failure status to the caller: */
			for ( unsigned long i = idx; i > 0; --i )
				deque_delete(qv[i]);
			deque_delete(qv[0]);
			return NULL;
		}
	}

	return priority_queue;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : dynamic_priority_adjust_to_n_levels
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Increase or decrease the number of priority levels available in a dynamic priority queue.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @priority_queue - The dynamic priority queue whose number of priority level is to be
 *                 increased or decreased based on @newnpriolvls.
 *                 @newnpriolvls   - The new number of priority levels.
 *                 @oldnpriolvlsp  - (Optional - can be NULL) the old number of priority levels.
 * Return        : The priority_queue @priority_queue or NULL in case of an error (out of memory).
 ************************************************************************************************************/

extern dynamic_priority_queue_t*
dynamic_priority_queue_adjust_to_n_levels (dynamic_priority_queue_t *const dyn_priority_queue, unsigned int newnpriolvls,
														 unsigned int* oldnpriolvlsp)
{
   debug_printf_function_trace("priority_queue=%p,newnpriolvls=%u,oldnpriolvlsp=%p",
		(void*)dyn_priority_queue, newnpriolvls, oldnpriolvlsp);

   function_precondition ( dyn_priority_queue != NULL );
   function_precondition ( dyn_priority_queue->qv != NULL );
   function_precondition ( dyn_priority_queue->A != NULL );
   function_precondition ( dyn_priority_queue->A->reallocate != NULL );
   function_precondition ( newnpriolvls > 0 );

	const unsigned int oldnpriolvls = dyn_priority_queue->num_priority_levels;
	const unsigned int redundant_levels = oldnpriolvls > newnpriolvls ? oldnpriolvls - newnpriolvls : 0;

	if ( oldnpriolvlsp )
		*oldnpriolvlsp = oldnpriolvls;

	if ( unlikely ( newnpriolvls == oldnpriolvls ) )
		return dyn_priority_queue;

	const memory_allocator_t *const A = dyn_priority_queue->A;
	deque ** redundant_qv = NULL;

	/* keep the references to redundant priority queues so it'll be possible to release the resources
	 * taken by them back to the system in case, and after, the number of queues in the priority
	 * queue has been reduced */
	if ( redundant_levels > 0 ) {

		redundant_qv = A->allocate(A, redundant_levels * sizeof(*redundant_qv));

		if ( unlikely ( redundant_qv == NULL ) )
			return NULL;

		for ( unsigned int i = 0; i < redundant_levels; ++i )
			redundant_qv[i] = dyn_priority_queue->qv[newnpriolvls + i];
	}

	deque **const qv = A->reallocate(A, dyn_priority_queue->qv, sizeof(*dyn_priority_queue->qv) * newnpriolvls);

	if ( unlikely ( qv == NULL ) ) {
		A->free(A, redundant_qv);
		return NULL;
	}

	dyn_priority_queue->num_priority_levels = newnpriolvls;
	dyn_priority_queue->qv = qv;

	/* get rid of redundant priority queues */
	assert ( (redundant_levels > 0 && redundant_qv != NULL) || redundant_levels == 0 );
	for ( unsigned int i = 0; i < redundant_levels; ++i )
		deque_delete(redundant_qv[i]);

	A->free(A, redundant_qv);

	if ( newnpriolvls <= dyn_priority_queue->highest_priority.level ) {
		dyn_priority_queue->highest_priority.queue = dyn_priority_queue->qv[newnpriolvls - 1];
		dyn_priority_queue->highest_priority.level = newnpriolvls - 1;
	}

	return dyn_priority_queue;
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
 * Function Name : priority_queue_constructor (priority_queue::constructor)
 * Description   : This is the constructor function for the container class priority_queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class priority_queue to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed priority queue.
 *                 @parent - The parent of the constructed priority_queue or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the priority queue.
 * Return        : A pointer to the newly initialized priority_queue container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed priority_queue, therefore the memory for the priority queue (@self)
 *                 itself should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
priority_queue_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const __oca_dynamic_priority_queue_construction_arguments_t *const creation_arguments =
		(__oca_dynamic_priority_queue_construction_arguments_t *) vargs;

	const memory_allocator_t *const A = static_cast(container_t*,self)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );
	assert ( A->free != NULL );

	unsigned long priority_levels = creation_arguments->nr_priority_levels;
	size_t size_hint = creation_arguments->size_hint;
	priorityq_resize_config_t resize_conf = creation_arguments->resize_config;

	dynamic_priority_queue_t *const self_priority_queue = self;

	self_priority_queue->A							  = A;
	self_priority_queue->num_priority_levels	  = priority_levels;
	self_priority_queue->qv							  = A->allocate(A, priority_levels * sizeof(*self_priority_queue->qv));
	self_priority_queue->highest_priority.queue = NULL;

	debug_printf_trace("priority_queue->qv=%p", self_priority_queue->qv);

	if ( unlikely ( self_priority_queue->qv == NULL ) )
		return NULL;

	if ( unlikely ( priority_queue_init(self_priority_queue, A, size_hint, resize_conf) == NULL ) ) {
		A->free(A, self_priority_queue->qv), self_priority_queue->qv = NULL;
		A->free(A, self_priority_queue);
		return NULL;
	}

	return self_priority_queue;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : priority_queue_destructor (priority_queue::destructor)
 * Description   : This is the destructor function for the class priority_queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the priority_queue class to be destroyed.
 * Return        : A pointer to a constructed priority_queue (priority_queue whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
priority_queue_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	dynamic_priority_queue_t *const self_priority_queue = self;

	function_precondition ( self_priority_queue != NULL );
	function_precondition ( self_priority_queue->A != NULL );
	function_precondition ( self_priority_queue->A->free != NULL );

	const memory_allocator_t *const A = self_priority_queue->A;
	assert ( A != NULL );

	for ( unsigned long level = self_priority_queue->num_priority_levels; level > 0; --level )
		deque_delete(priority_queue_dynamic_cast((priority_queue_t*)self_priority_queue)[level - 1]);

	A->free(A, self_priority_queue->qv), self_priority_queue->qv = NULL;
}

static const void*
priority_queue_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	priority_queue_t *const priority_queue = static_cast(priority_queue_t*,C);
	assert ( 0 ); /* TODO: Implement in full (insert not just into priority 0) */
	return priority_queue_insert(priority_queue, 0, e);
}

static const void*
priority_queue_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	priority_queue_t *const priority_queue = static_cast(priority_queue_t*,C);
	return priority_queue_remove(priority_queue);
}

static const_string
priority_queue_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const priority_queue_t *const priority_queue = static_cast(priority_queue_t*,C);
	return priority_queue_name(priority_queue);
}

static const_string
priority_queue_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	priority_queue_t *const priority_queue = static_cast(priority_queue_t*,C);
	return priority_queue_rename(priority_queue, name);
}

static size_t
priority_queue_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const priority_queue_t *const priority_queue = static_cast(priority_queue_t*,C);
	return priority_queue_size(priority_queue);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
