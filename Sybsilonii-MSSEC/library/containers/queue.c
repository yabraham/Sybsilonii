
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    queue.c                                                                         **
 **  Description: The implementation of the queue container for FIFO (first-in first-out) data    **
 **               access. This queue container is a concurrent non-blocking and wait-free data    **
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
#include <library/fixed_blocks_chain.h>
#include <library/containers/queue.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE_SIZE CONFIG_MACHINE_CACHE_LINE_SIZE
#endif /* CONFIG_MACHINE_CACHE_LINE_SIZE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	queue_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		queue_destructor	(void *const self);

static const void*	queue_container_insert	(container_t *const C, const void *const e);
static const void*	queue_container_remove	(container_t *const C, const void *const e);
static const_string	queue_container_name		(const container_t *const C);
static const_string	queue_container_rename	(container_t *const C, const_string name);
static size_t			queue_container_size		(const container_t *const C);

static queue* queue_init (queue* Q, const memory_allocator_t* A, size_t size_hint, queue_resize_config_t resize_conf);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t queue_container_capacity (const container_t *const C);
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _QueueContainerClass_ = {
	._baseclass_ = {
		.name				= "queue",
		._baseclass_	= { /* override the derived superclass object's methods and member variables */
			.construct	= queue_constructor,
			.destruct	= queue_destructor,
			.size			= sizeof(queue_t),
			.alignment	= alignof(queue_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_QueueContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= queue_container_insert,
	.remove				= queue_container_remove,
	.name					= queue_container_name,
	.rename				= queue_container_rename,
	.size					= queue_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= queue_container_capacity,
#endif
};

const container_t *const __class_QueueContainer = &_QueueContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static queue* expand_queue (queue *const Q);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void*
queue_insert (queue *const Q, const void *const e)
{
	debug_printf_function_trace("Q=%p,e=%p", Q, e);

	function_precondition ( Q != NULL );
	function_precondition ( Q->B != NULL );
	function_precondition ( Q->TailB != NULL );
	function_precondition ( Q->TailB->T != NULL );
	function_precondition ( Q->TailESlot != NULL );
	function_precondition (	  (Q->resize_config == Queue_Resize_Uniform && Q->HeadB == Q->TailB)
									|| Q->resize_config != Queue_Resize_Uniform );

	if ( unlikely ( Q->TailESlot == Q->TailB->T ) ) {
		/* First try to recycle previously removed slots in @Q. */
		if ( likely ( Q->HeadESlot != Q->B->E ) ) {
			Q->TailESlot = Q->B->E;
			Q->TailB		 = Q->B;
		} else if ( Q->resize_config == Queue_Resize_Fixed || unlikely ( expand_queue(Q) == NULL ) )
			return NULL;	/* Out-of-memory condition or fixed-sized queue should be differentiated with Q->resize_config == Queue_Resize_Fixed */
	} else if ( unlikely ( Q->TailESlot == Q->HeadESlot && atomic_counter_read(&Q->size) > 0 ) ) {	/* avoid overruns */
		if ( Q->resize_config == Queue_Resize_Fixed || unlikely ( expand_queue(Q) == NULL ) )
			return NULL;	/* Out-of-memory condition or fixed-sized queue should be differentiated with Q->resize_config == Queue_Resize_Fixed */
	}

	assert ( Q->TailESlot != NULL );
	assert ( Q->TailESlot != Q->TailB->T );

	*Q->TailESlot++ = e;

	atomic_counter_increment(&Q->size);
	assert ( atomic_counter_read(&Q->size) > 0 );

	fixed_blocks_chain_t *const QB = atomic_pointer_read(&Q->B);

	if ( QB != Q->HeadB && Q->TailB != QB ) {
		fixed_blocks_chain_t *const QB_next = atomic_pointer_read(&QB->CB);
		delete_fixed_blocks_chain(QB);
		Q->B = QB_next;
	}

	return (void *) e;
}

extern void*
queue_remove (queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->B != NULL );
	function_precondition ( Q->HeadB != NULL );
	function_precondition ( Q->HeadB->T != NULL );
	function_precondition ( Q->HeadESlot != NULL );
	function_precondition (	  (Q->resize_config == Queue_Resize_Uniform && Q->HeadB == Q->TailB)
									|| Q->resize_config != Queue_Resize_Uniform );

	if ( unlikely ( atomic_counter_read(&Q->size) == 0 ) )
		return NULL;

	function_precondition ( Q->HeadESlot != Q->HeadB->T );

	const void *const e = *Q->HeadESlot++;

	if ( unlikely ( Q->HeadESlot == Q->HeadB->T ) ) {
		fixed_blocks_chain_t *const chained_block = atomic_pointer_read(&Q->HeadB->CB);
		Q->HeadESlot = chained_block->E;
		Q->HeadB = chained_block;
	}

	assert ( atomic_counter_read(&Q->size) > 0 );
	atomic_counter_decrement(&Q->size);

	fixed_blocks_chain_t *const QB = atomic_pointer_read(&Q->B);
	if ( QB != Q->HeadB && Q->TailB != QB ) {
		fixed_blocks_chain_t *const QB_next = atomic_pointer_read(&QB->CB);
		delete_fixed_blocks_chain(QB);
		Q->B = QB_next;
	}

	return (void *) e;
}

extern void*
queue_front (const queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->B != NULL );
	function_precondition ( Q->HeadB != NULL );
	function_precondition (   (Q->resize_config == Queue_Resize_Uniform && Q->HeadB == Q->TailB)
									|| Q->resize_config != Queue_Resize_Uniform );

	if ( unlikely ( atomic_counter_read(&Q->size) == 0 ) )
		return NULL;

	if ( unlikely ( Q->HeadESlot == Q->HeadB->T ) ) {
		const fixed_blocks_chain_t *const B = atomic_pointer_read(&Q->HeadB->CB);
		if ( B == NULL ) {
			function_postcondition ( atomic_counter_read(&Q->size) == 0 );
			return NULL;
		}
		return (void*) *B->E;
	}

	function_postcondition ( Q->HeadESlot != NULL );
	function_postcondition ( atomic_counter_read(&Q->size) > 0 );

	return (void *) *Q->HeadESlot;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_flush.
 * Description   : Remove all elements of the given queue and release their associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The queue whose elements are to be completely removed.
 * Return        : None.
 *******************************************************************************************************/

extern void
queue_flush (queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->B != NULL );
	function_precondition ( Q->HeadB != NULL );
	function_precondition (   (Q->resize_config == Queue_Resize_Uniform && Q->HeadB == Q->TailB)
									|| Q->resize_config != Queue_Resize_Uniform );

	Q->B			 = Q->TailB		 = Q->HeadB;
	Q->HeadESlot = Q->TailESlot = Q->HeadB->E;

	atomic_counter_reset(&Q->size);
}

extern inline size_t
queue_size (const queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	return atomic_counter_read(&Q->size);
}

extern bool
queue_is_empty (const queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	return unlikely ( atomic_counter_read(&Q->size) == 0 ) ? true : false;
}

#ifndef NDEBUG
extern size_t
queue_debug_capacity (const queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	assert ( Q->TailB->T - Q->TailB->E > 0 );
	return Q->TailB->T - Q->TailB->E;
}
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : expand_queue
 * Description   : Resize a given queue according to the queue's configuration.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new queue block.
 ******************************************************************************************/

static queue*
expand_queue (queue *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->A != NULL );
	function_precondition ( Q->B != NULL );
	function_precondition ( Q->TailB != NULL );
	function_precondition ( atomic_pointer_read(&Q->TailB->CB) != NULL );
	function_precondition ( Q->resize_config != Queue_Resize_Fixed );
	function_precondition (   (Q->resize_config == Queue_Resize_Uniform && Q->HeadB == Q->TailB)
									|| Q->resize_config != Queue_Resize_Uniform );

	const size_t B_size = Q->TailB->T - Q->TailB->E;

	assert ( B_size > 0 );

	if ( Q->resize_config == Queue_Resize_Uniform ) {

		const size_t diff_front = Q->HeadESlot - Q->HeadB->E;
		const size_t diff_back = Q->TailESlot - Q->TailB->E;

		fixed_blocks_chain_t *const new_block = reallocate_fixed_blocks_chain(Q->TailB, B_size << 1);

		if ( unlikely ( new_block == NULL ) )
			return NULL;

		Q->B			 = Q->TailB = Q->HeadB = new_block;
		Q->HeadESlot = new_block->E + diff_front;
		Q->TailESlot = new_block->E + diff_back;

		atomic_pointer_write(&Q->HeadB->PB, Q->TailB);
		atomic_pointer_write(&Q->TailB->CB, Q->HeadB);

		return Q;
	}

	size_t B_PB_size = 0UL;
	const fixed_blocks_chain_t *const PB = atomic_pointer_read(&Q->TailB->PB);

	if ( Q->resize_config == Queue_Resize_Fibonacci && PB != NULL )
		B_PB_size = PB->T - PB->E;

	fixed_blocks_chain_t *const new_block = allocate_fixed_blocks_chain(Q->A, B_size + B_PB_size);

	if ( unlikely ( new_block == NULL ) )
		return NULL;

	atomic_pointer_write(&new_block->PB, Q->TailB);
	atomic_pointer_write(&new_block->CB, Q->B);

	atomic_pointer_write(&Q->TailB->CB, new_block);
	atomic_pointer_write(&Q->HeadB->PB, new_block);

	Q->TailB		 = new_block;
	Q->TailESlot = new_block->E;

	return Q;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : queue_init
 * Description   : Initialize a newly allocated queue and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new queue.
 ******************************************************************************************/

static inline queue*
queue_init (queue *const Q, const memory_allocator_t *const A, size_t size_hint, queue_resize_config_t resize_conf)
{
	debug_printf_function_trace("Q=%p,A=%p,size_hint=%lu,resize_conf=%d", Q, A, size_hint, resize_conf);

	function_precondition ( Q != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( size_hint > 0 );
	function_precondition ( resize_conf >= Queue_Resize_Valid && resize_conf < Queue_Resize_Invalid );

	fixed_blocks_chain_t *const B = allocate_fixed_blocks_chain(A, size_hint);

	if ( unlikely ( B == NULL ) )
		return NULL;

	debug_printf_trace("the initial memory for queue ‘%s’ (%p) was successfully allocated with allocator ‘%s’ (%p).",
		queue_name(Q), Q, memory_allocator_name(A), A);

	assert ( B->E != NULL );
	assert ( B->T != NULL );
	assert ( B->T - B->E > 0 );

	Q->B			 = Q->TailB		 = Q->HeadB	= B;
	Q->HeadESlot = Q->TailESlot = B->E;

	atomic_pointer_write(&Q->HeadB->PB, Q->TailB);
	atomic_pointer_write(&Q->TailB->CB, Q->HeadB);
	atomic_counter_reset(&Q->size);

	Q->A = A;
	Q->resize_config = resize_conf;

	function_postcondition ( Q != NULL );
	function_postcondition ( Q->B != NULL );
	function_postcondition ( Q->HeadB == Q->B );
	function_postcondition ( Q->TailB == Q->B );
	function_postcondition ( Q->HeadESlot == Q->HeadB->E );
	function_postcondition ( Q->TailESlot == Q->HeadB->E );
	function_postcondition ( Q->A != NULL );
	function_postcondition ( Q->A->allocate != NULL );
	function_postcondition ( Q->A->free != NULL );
	function_postcondition ( Q->resize_config >= Queue_Resize_Valid && Q->resize_config < Queue_Resize_Invalid );

	return Q;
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
 * Function Name : queue_constructor (queue::constructor)
 * Description   : This is the constructor function for the container class queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class queue to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed queue.
 *                 @parent - The parent of the constructed queue or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the queue.
 * Return        : A pointer to the newly initialized queue container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed queue, therefore the memory for the queue (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
queue_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const __oca_queue_container_construction_arguments_t *const creation_arguments =
		(__oca_queue_container_construction_arguments_t *) vargs;

	const memory_allocator_t *const A = static_cast(container_t*,self)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	size_t size_hint = creation_arguments->size_hint;
	queue_resize_config_t resize_conf = creation_arguments->resize_config;

	function_precondition ( size_hint > 0 );
	function_precondition ( resize_conf >= Queue_Resize_Valid && resize_conf < Queue_Resize_Invalid );

	queue *const self_queue = self;
	/* construction of the queue's part of the object */
	return queue_init (self_queue, A, size_hint, resize_conf);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : queue_destructor (queue::destructor)
 * Description   : This is the destructor function for the class queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the queue class to be destroyed.
 * Return        : A pointer to a constructed queue (queue whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
queue_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	queue *const self_queue = self;

	function_precondition ( self_queue != NULL );
	function_precondition ( self_queue->A != NULL );
	function_precondition ( self_queue->A->free != NULL );

	fixed_blocks_chain_t* B = self_queue->HeadB;

	while ( likely ( B != NULL ) ) {
		fixed_blocks_chain_t *const chained_block = atomic_pointer_read(&B->CB);
		delete_fixed_blocks_chain(B);
		B = chained_block;
		if ( B == self_queue->HeadB )
			break;
	}
}

static const void*
queue_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	queue_t *const queue = static_cast(queue_t*,C);
	return queue_insert(queue, e);
}

static const void*
queue_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	queue_t *const queue = static_cast(queue_t*,C);
	return queue_remove(queue);
}

static const_string
queue_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const queue_t *const queue = static_cast(queue_t*,C);
	return queue_name(queue);
}

static const_string
queue_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	queue_t *const queue = static_cast(queue_t*,C);
	return queue_rename(queue, name);
}

static size_t
queue_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const queue_t *const queue = static_cast(queue_t*,C);
	return queue_size(queue);
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
queue_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
