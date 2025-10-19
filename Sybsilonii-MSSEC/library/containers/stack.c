
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    stack.c                                                                         **
 **  Description: The implementation of the stack container for LIFO (Last-In First-Out) data     **
 **               access. This stack container is a concurrent non-blocking and wait-free data    **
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
#  error This is a Sybsilon kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/fixed_blocks_chain.h>
#include <library/containers/stack.h>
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

static void*	stack_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		stack_destructor	(void *const self);

static const void*	stack_container_insert	(container_t *const C, const void *const e);
static const void*	stack_container_remove	(container_t *const C, const void *const e);
static const_string	stack_container_name		(const container_t *const C);
static const_string	stack_container_rename	(container_t *const C, const_string name);
static size_t			stack_container_size		(const container_t *const C);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t stack_container_capacity (const container_t *const C);
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static inline stack* resize_stack (stack *const S);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                          _                                                                  //
 //  |  Data Definition (private) |                                                                 //
 //  V                            V                                                                 //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _StackContainerClass_ = {
	._baseclass_ = {
		.name				= "stack",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= stack_constructor,
			.destruct	= stack_destructor,
			.size			= sizeof(stack_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_StackContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= stack_container_insert,
	.remove				= stack_container_remove,
	.name					= stack_container_name,
	.rename				= stack_container_rename,
	.size					= stack_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= stack_container_capacity,
#endif
};

const container_t *const __class_StackContainer = &_StackContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern stack*
stack_init (stack *const S, const_string name, const memory_allocator_t *const A, size_t size_hint,
				stack_resize_config_t resize_conf)
{
	debug_printf_function_trace("S=%p,name=%p,A=%p,size_hint=%lu,resize_conf=%d",
		S, name, A, size_hint, resize_conf);

	function_precondition ( S != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( size_hint > 0 );
	function_precondition ( resize_conf >= Stack_Resize_Valid && resize_conf < Stack_Resize_Invalid );

	fixed_blocks_chain_t *const B = allocate_fixed_blocks_chain(A, size_hint);

	if ( unlikely ( B == NULL ) )
		return NULL;

	debug_printf_trace("the initial memory for stack ‘%s’ (@%p) was successfully allocated with allocator ‘%s’ (@%p).",
		stack_name(S), S, memory_allocator_name(A), A);

	assert ( B->E != NULL );
	assert ( B->T != NULL );
	assert ( B->T - B->E > 0 );

	S->TopB 		= S->B = B;
	S->TopESlot = B->E;

	S->A = A;

	S->size				= 0UL;
	S->resize_config	= resize_conf;

	return S;
}

extern void
stack_flush (stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	function_precondition ( S->B != NULL );
	S->TopB 		= S->B;
	S->TopESlot = S->B->E;
	S->size 		= 0UL;
}

extern size_t
stack_size (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	return S->size;
}

extern size_t
stack_available_slots (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	function_precondition ( S->TopB != NULL );
	assert ( S->TopB->T - S->TopESlot >= 0 );
	return unlikely ( S->size == 0 ) ? S->TopB->T - S->TopB->E : S->TopB->T - S->TopESlot;
}

extern bool
stack_is_empty (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	return unlikely ( S->size == 0 ) ? true : false;
}

extern void*
stack_top (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );
	function_precondition ( S->TopB != NULL );
	function_precondition ( S->TopESlot != NULL );

   if ( likely ( S->size > 0 ) ) {
		assert ( S->TopESlot != S->TopB->E );
      return (void*) S->TopESlot[-1];
	}

	function_postcondition ( S->size == 0 );

	return NULL;
}

extern void*
stack_push (stack *const S, const void *const e)
{
	debug_printf_function_trace("S=%p,e=%p", S, e);

	function_precondition ( S != NULL );
	function_precondition ( S->TopB != NULL );
	function_precondition ( S->TopB->E != NULL );
	function_precondition ( S->TopESlot != NULL );

	if ( unlikely ( S->TopESlot == S->TopB->T ) ) {
		assert ( (S->resize_config == Stack_Resize_Uniform && S->B == S->TopB) || S->resize_config != Stack_Resize_Uniform );
		if ( S->resize_config == Stack_Resize_Fixed || unlikely ( resize_stack(S) == NULL ) )
			return NULL;	/* Out-of-memory condition or fixed-sized size should be differentiated with S->resize_config == Stack_Resize_Fixed */
		assert ( (S->resize_config == Stack_Resize_Uniform && S->B == S->TopB) || S->resize_config != Stack_Resize_Uniform );
	}

	assert ( S->TopESlot != NULL );
	assert ( S->TopESlot != S->TopB->T );
	*S->TopESlot++ = e;

	S->size++;
	assert ( S->size > 0 );

	return (void*) e;
}

extern void*
stack_pop (stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );
	function_precondition ( S->TopB != NULL );
	function_precondition ( S->TopB->E != NULL );
	function_precondition ( S->TopESlot != NULL );

	if ( unlikely ( S->size == 0 ) )
		return NULL;

	assert ( S->TopESlot != S->TopB->E );
	const void *const e = *(--S->TopESlot);

	if ( unlikely ( S->TopESlot == S->TopB->E ) ) {
		fixed_blocks_chain_t *const B = S->TopB;
		if ( likely ( atomic_pointer_read(&B->PB) != NULL ) ) {
			fixed_blocks_chain_t *const parent_block = atomic_pointer_read(&B->PB);
			atomic_pointer_write(&parent_block->CB, NULL);
			S->TopB = parent_block;
			delete_fixed_blocks_chain(B);
			S->TopESlot = parent_block->T;
		} else {
			assert ( B == S->B );
			S->TopESlot = B->T;
		}
	}

	assert ( S->TopESlot != S->TopB->E );

	assert ( S->size > 0 );
	S->size--;

	return (void*) e;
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
 * Function Name : resize_stack
 * Description   : Resize a given stack according to the stack's configuration.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new stack block.
 ******************************************************************************************/

static inline stack*
resize_stack (stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );
	function_precondition ( S->A != NULL );
	function_precondition ( S->TopB != NULL );
	function_precondition ( atomic_pointer_read(&S->TopB->CB) == NULL );
	function_precondition ( S->resize_config != Stack_Resize_Fixed );

	const size_t B_size = S->TopB->T - S->TopB->E;

	assert ( B_size > 0 );

	if ( S->resize_config == Stack_Resize_Uniform ) {

		const size_t diff = S->TopESlot - S->TopB->E;

		fixed_blocks_chain_t *const new_block = reallocate_fixed_blocks_chain(S->TopB, B_size << 1);

		if ( unlikely ( new_block == NULL ) )
			return NULL;

		S->TopB		= S->B	= new_block;
		S->TopESlot	= new_block->E + diff;

		return S;
	}

	size_t B_PB_size = 0;
	const fixed_blocks_chain_t *const PB = atomic_pointer_read(&S->TopB->PB);

	if ( S->resize_config == Stack_Resize_Fibonacci && PB != NULL )
		B_PB_size = PB->T -PB->E;

	fixed_blocks_chain_t *const new_block = allocate_fixed_blocks_chain(S->A, B_size + B_PB_size);

	if ( unlikely ( new_block == NULL ) )
		return NULL;

	atomic_pointer_write(&new_block->PB, S->TopB);
	atomic_pointer_write(&S->TopB->CB, new_block);

	S->TopB			= new_block;
	S->TopESlot		= new_block->E;

	return S;
}

#ifndef NDEBUG
extern size_t
stack_debug_capacity (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	assert ( S->TopB->T - S->TopB->E > 0 );
	return S->TopB->T - S->TopB->E;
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
 * Function Name : stack_constructor (stack::constructor)
 * Description   : This is the constructor function for the container class stack.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class stack to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed stack.
 *                 @parent - The parent of the constructed stack or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the stack.
 * Return        : A pointer to the newly initialized stack container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed stack, therefore the memory for the stack (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
stack_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const __oca_stack_container_construction_arguments_t *const creation_arguments =
		(__oca_stack_container_construction_arguments_t *) vargs;

	const memory_allocator_t *const A = static_cast(container_t*,self)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	size_t size_hint = creation_arguments->size_hint;
	stack_resize_config_t resize_conf = creation_arguments->resize_config;

	if ( unlikely ( size_hint <= 0 ) )
		size_hint = 1;

	if ( unlikely ( resize_conf < Stack_Resize_Valid || resize_conf >= Stack_Resize_Invalid ) )
		resize_conf = Stack_Resize_Chained;

	stack *const self_stack = self;
	/* construction of the stack's part of the object */
	return stack_init (self_stack, stack_name(self_stack), A, size_hint, resize_conf);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_destructor (stack::destructor)
 * Description   : This is the destructor function for the class stack.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the stack class to be destroyed.
 * Return        : A pointer to a constructed stack (stack whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
stack_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	stack *const self_stack = self;

	function_precondition ( self_stack != NULL );
	function_precondition ( self_stack->A != NULL );
	function_precondition ( self_stack->A->free != NULL );

	fixed_blocks_chain_t* B = self_stack->B;

	while ( likely ( B != NULL ) ) {
		fixed_blocks_chain_t *const chained_block = atomic_pointer_read(&B->CB);
		delete_fixed_blocks_chain(B);
		B = chained_block;
	}
}

static const void*
stack_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	stack_t *const stack = static_cast(stack_t*,C);
	return stack_push(stack, e);
}

static const void*
stack_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e%p", C, e);
	function_precondition ( C != NULL );
	stack_t *const stack = static_cast(stack_t*,C);
	return stack_pop(stack);
}

static const_string
stack_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const stack_t *const stack = static_cast(stack_t*,C);
	return stack_name(stack);
}

static const_string
stack_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	stack_t *const stack = static_cast(stack_t*,C);
	return stack_rename(stack, name);
}

static size_t
stack_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const stack_t *const stack = static_cast(stack_t*,C);
	return stack_size(stack);
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
stack_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
