
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    deque.c                                                                         **
 **  Description: The implementation of the double-ended queue container for a queue that can be  **
 **               accessed from both the back and front.                                          **
 **               This dequeue container is a concurrent non-blocking and wait-free data          **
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
#include <assertion.h>
#include <library/fixed_blocks_chain.h>
#include <library/containers/deque.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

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

static void*	deque_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		deque_destructor	(void *const self);

static const void*	deque_container_insert	(container_t *const C, const void *const e);
static const void*	deque_container_remove	(container_t *const C, const void *const e);
static const_string	deque_container_name		(const container_t *const C);
static const_string	deque_container_rename	(container_t *const C, const_string name);
static size_t			deque_container_size		(const container_t *const C);

static deque* deque_init (deque *const Q, const __oca_deque_container_construction_arguments_t* creation_arguments);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t deque_container_capacity (const container_t *const C);
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static inline deque* resize_deque (deque *const Q);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _DequeContainerClass_ = {
	._baseclass_ = {
		.name				= "deque",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= deque_constructor,
			.destruct	= deque_destructor,
			.size			= sizeof(deque_t),
			.alignment	= alignof(deque_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_DequeContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= deque_container_insert,
	.remove				= deque_container_remove,
	.name					= deque_container_name,
	.rename				= deque_container_rename,
	.size					= deque_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= deque_container_capacity,
#endif
};

const container_t *const __class_DequeContainer;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : deque_init
 * Description   : Initialize a newly allocated deque and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new deque.
 ******************************************************************************************/

static deque*
deque_init (deque *const Q, const __oca_deque_container_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("Q=%p,creation_arguments=%p", Q, creation_arguments);

	function_precondition ( Q != NULL );
	function_precondition ( creation_arguments != NULL );

	const memory_allocator_t *const A = static_cast(container_t*,Q)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	size_t size_hint = creation_arguments->size_hint;
	deque_resize_config_t resize_conf = creation_arguments->resize_config;

	function_precondition ( size_hint > 0 );
	function_precondition ( resize_conf >= Deque_Resize_Valid && resize_conf < Deque_Resize_Invalid );

	debug_printf_trace("Q=%p,name=%p,A=%p,size_hint=%lu,resize_conf=%d", Q, object_name(Q), A, size_hint, resize_conf);

	fixed_blocks_chain_t *const B = allocate_fixed_blocks_chain(A, size_hint);

	if ( unlikely ( B == NULL || deque_name == NULL ) ) {
		delete_fixed_blocks_chain(B);
		return NULL;
	}

	assert ( B->E != NULL );
	assert ( B->T != NULL );
	assert ( B->T - B->E > 0 );

	Q->HeadB		 = Q->TailB		 = B;
	Q->HeadESlot = Q->TailESlot = B->E;

	Q->A = A;

	atomic_counter_reset(&Q->size);
	Q->resize_config = resize_conf;

	return Q;
}

extern const void*
deque_front (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );

	if ( likely ( Q->HeadESlot != Q->TailESlot ) ) {
		assert ( Q->HeadB != NULL );
		if ( unlikely ( Q->HeadESlot == Q->HeadB->T ) ) {
			if ( atomic_pointer_read(&Q->HeadB->CB) == NULL ) {
				assert ( atomic_counter_read(&Q->size) == 0 );
				return NULL;
			}
			const fixed_blocks_chain_t *const CB = atomic_pointer_read(&Q->HeadB->CB);
			return *CB->E;
		}
		return *Q->HeadESlot;
	}

	function_postcondition ( atomic_counter_read(&Q->size) == 0 );

	return NULL;
}

extern const void*
deque_back (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );

	if ( likely ( Q->TailESlot != Q->HeadESlot ) ) {
		assert ( Q->TailB != NULL );
		if ( unlikely ( Q->TailESlot == Q->TailB->T ) ) {
			if ( atomic_pointer_read(&Q->TailB->CB) == NULL ) {
				assert ( atomic_counter_read(&Q->size) == 0 );
				return NULL;
			}
			const fixed_blocks_chain_t *const CB = atomic_pointer_read(&Q->TailB->CB);
			return *CB->E;
		}
		return *Q->TailESlot;
	}

	assert ( atomic_counter_read(&Q->size) == 0 );
	return NULL;
}

extern const void*
deque_insert_front (deque *const Q, const void *const e)
{
	debug_printf_function_trace("Q=%p,e=%p", Q, e);

	function_precondition ( Q != NULL );
	function_precondition ( Q->TailB != NULL );
	function_precondition ( Q->TailB->T != NULL );
	function_precondition ( Q->TailESlot != NULL );

	/* TODO: IMPLEMENT */
	assert ( 0 );

	return NULL;
}

extern const void*
deque_insert_back (deque *const Q, const void *const e)
{
	debug_printf_function_trace("Q=%p,e=%p", Q, e);

	function_precondition ( Q != NULL );
	function_precondition ( Q->TailB != NULL );
	function_precondition ( Q->TailB->T != NULL );
	function_precondition ( Q->TailESlot != NULL );

	if ( unlikely ( Q->TailESlot == Q->TailB->T ) ) {
		assert ( (Q->resize_config == Deque_Resize_Uniform && Q->HeadB == Q->TailB) || Q->resize_config != Deque_Resize_Uniform );
		if ( Q->resize_config == Deque_Resize_Fixed || unlikely ( resize_deque(Q) == NULL ) )
			return NULL;	/* Out-of-memory condition or fixed-sized deque should be differentiated with Q->resize_config == Deque_Resize_Fixed */
		assert ( (Q->resize_config == Deque_Resize_Uniform && Q->HeadB == Q->TailB) || Q->resize_config != Deque_Resize_Uniform );
	}

	assert ( Q->TailESlot != NULL );
	assert ( Q->TailESlot != Q->TailB->T );

	*Q->TailESlot++ = e;

	atomic_counter_increment(&Q->size);
	assert ( atomic_counter_read(&Q->size) > 0 );

	return e;
}

extern const void*
deque_remove_front (deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->HeadB != NULL );
	function_precondition ( Q->HeadB->T != NULL );
	function_precondition ( Q->HeadESlot != NULL );

	if ( unlikely ( Q->HeadESlot == Q->TailESlot ) )
		return NULL;

	if ( unlikely ( Q->HeadESlot == Q->HeadB->T ) ) {
		fixed_blocks_chain_t *const chained_block = atomic_pointer_read(&Q->HeadB->CB);
		if ( unlikely ( chained_block != NULL ) ) {
			chained_block->PB = Q->HeadB->PB;
			delete_fixed_blocks_chain(Q->HeadB);
			Q->HeadB = chained_block;
			Q->HeadESlot = chained_block->E;
		} else {
			Q->HeadESlot = Q->TailESlot;
			return NULL;
		}
	}

	assert ( Q->HeadESlot != Q->HeadB->T );
	const void *const e = *Q->HeadESlot++;

	assert ( atomic_counter_read(&Q->size) > 0 );
	atomic_counter_decrement(&Q->size);

	return e;
}

extern const void*
deque_remove_back (deque *const Q)
{
	/* TODO: IMPLEMENT */
	assert ( 0 );
	return NULL;
}

extern void
deque_flush (deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->HeadB != NULL );

	Q->TailB			= Q->HeadB;
	Q->HeadESlot	= Q->TailESlot = Q->HeadB->E;

	atomic_counter_reset(&Q->size);
}

extern size_t
deque_size (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	return atomic_counter_read(&Q->size);
}

extern size_t
deque_available_slots (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	function_precondition ( Q->TailB != NULL );
	function_precondition ( Q->TailB->T - Q->TailESlot >= 0 );
	return unlikely ( atomic_counter_read(&Q->size) == 0 ) ? Q->TailB->T - Q->TailB->E : Q->TailB->T - Q->TailESlot;
}

extern bool
deque_is_empty (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	return unlikely ( atomic_counter_read(&Q->size) == 0 ) ? true : false;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : resize_deque
 * Description   : Resize a given deque according to the deque's configuration.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new deque block.
 ******************************************************************************************/

static inline deque*
resize_deque (deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);

	function_precondition ( Q != NULL );
	function_precondition ( Q->A != NULL );
	function_precondition ( Q->TailB != NULL );
	function_precondition ( atomic_pointer_read(&Q->TailB->CB) == NULL );
	function_precondition ( Q->resize_config != Deque_Resize_Fixed );

	register const size_t B_size = Q->TailB->T - Q->TailB->E;

	assert ( B_size > 0 );

	if ( Q->resize_config == Deque_Resize_Uniform ) {

		const size_t diff_front = Q->HeadESlot - Q->TailB->E;
		const size_t diff_back = Q->TailESlot - Q->TailB->E;

		register fixed_blocks_chain_t *const new_block = reallocate_fixed_blocks_chain(Q->TailB, B_size << 1);

		if ( unlikely ( new_block == NULL ) )
			return NULL;

		Q->TailB			= Q->HeadB	= new_block;
		Q->HeadESlot	= new_block->E + diff_front;
		Q->TailESlot	= new_block->E + diff_back;

		return Q;
	}

	size_t B_PB_size = 0UL;
	const fixed_blocks_chain_t *const PB = atomic_pointer_read(&Q->TailB->PB);

	if ( Q->resize_config == Deque_Resize_Fibonacci && PB != NULL )
		B_PB_size = PB->T - PB->E;

	register fixed_blocks_chain_t *const new_block = allocate_fixed_blocks_chain(Q->A, B_size + B_PB_size);

	if ( unlikely ( new_block == NULL ) )
		return NULL;

	atomic_pointer_write(&new_block->PB, Q->TailB);
	atomic_pointer_write(&Q->TailB->CB, new_block);

	Q->TailB			= new_block;
	Q->TailESlot	= new_block->E;

	return Q;
}

#ifndef NDEBUG
extern size_t
deque_debug_capacity (const deque *const Q)
{
	debug_printf_function_trace("Q=%p", Q);
	function_precondition ( Q != NULL );
	function_precondition ( Q->HeadB->T - Q->HeadB->E > 0 );
	function_precondition ( Q->TailB->T - Q->TailB->E > 0 );
	return (Q->HeadB->T - Q->HeadB->E) + (Q->TailB->T - Q->TailB->E);
}
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_constructor (deque::constructor)
 * Description   : This is the constructor function for the container class deque.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class deque to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed deque.
 *                 @parent - The parent of the constructed deque or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the deque.
 * Return        : A pointer to the newly initialized deque container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed deque, therefore the memory for the deque (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
deque_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	deque *const self_deque = self;

	const __oca_deque_container_construction_arguments_t *const creation_arguments =
		(__oca_deque_container_construction_arguments_t *) vargs;

	/* construction of the deque's part of the object */
	return deque_init (self_deque, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deque_destructor (deque::destructor)
 * Description   : This is the destructor function for the class deque.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the deque class to be destroyed.
 * Return        : A pointer to a constructed deque (deque whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
deque_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	deque *const self_deque = self;
	register fixed_blocks_chain_t* B = self_deque->HeadB;

	while ( likely ( B != NULL ) ) {
		register fixed_blocks_chain_t *const chained_block = atomic_pointer_read(&B->CB);
		delete_fixed_blocks_chain(B);
		B = chained_block;
	}
}

static const void*
deque_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	return NULL;
}

static const void*
deque_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
deque_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
deque_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	return NULL;
}

static size_t
deque_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
deque_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
