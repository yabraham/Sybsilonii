
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    parallel_stack.c                                                                **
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
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/fixed_blocks_chain.h>
#include <library/containers/parallel_stack.h>
#include <synchronization/memory_barriers.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <atomic.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#	define CACHE_LINE_SIZE CONFIG_MACHINE_CACHE_LINE_SIZE
#endif /* CONFIG_MACHINE_CACHE_LINE_SIZE */

/* TODO: Remove the following */
#define CONFIG_NR_VCPUS		1

#ifdef CONFIG_NR_VCPUS
#	define PENDING_OPS_TABLE_CAPACITY CONFIG_NR_VCPUS
#else
#	define PENDING_OPS_TABLE_CAPACITY 2
#endif /* CONFIG_NR_VCPUS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum stack_push_status {
	Stack_Status_Pushed_OK			= 1,
	Stack_Status_PUSH_Overflow,
} stack_push_status_t;

typedef enum stack_pop_status {
	Stack_Status_Popped_OK			= 1,
	Stack_Status_POP_Underflow,
} stack_pop_status_t;

typedef enum stack_operation {
	Stack_Operation_PUSH				= 1,
	Stack_Operation_POP
} stack_operation_t;

typedef enum stack_pending_op_status {
	Stack_Pending_Op_Status_Initializing	= 0,
	Stack_Pending_Op_Status_Inactive			= 1,
	Stack_Pending_Op_Status_Active,
} stack_pending_op_status_t;

typedef struct stack_push_operation_desc {
	atomic_type(stack_pending_op_status_t)		status;
	const void										*	e;
} stack_push_operation_desc_t;

struct stack_pop_operation_desc {
	atomic_type(stack_pending_op_status_t)		status;
} stack_pop_operation_desc_t;

typedef struct stack {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t	_;	/* stack : container (stack is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	memory_allocator									A;					/* the memory allocator for the stack */
	atomic_type(fixed_blocks_chain_t		*)		B, TopB;			/* chained blocks of the stack and the topmost block */
	atomic_type(const void					**)	TopESlot;		/* the top element of the stack (the first to be popped) */
	atomic_counter_t									size;				/* the total number of elements in the stack */
	stack_resize_config_t							resize_config;	/* how to resize the stack */

	/* outstanding (uncommitted) PUSH/POP operations entering at chronological order into the operation
	 * pending buffer (the `pending_ops_desc_table' table)
	 * ------------------------------------------------------------------------------------- */
	stack_push_operation_desc_t	pending_push_ops_tbl	[PENDING_OPS_TABLE_CAPACITY];
	stack_pop_operation_desc_t		pending_pop_ops_tbl	[PENDING_OPS_TABLE_CAPACITY];
	atomic_counter_t					n_pending_operations;
	atomic_counter_t					n_pending_push_ops, n_pending_pop_ops;
	atomic_type(const void	**)	ToS;	/* Top of Stack for pending ops */

} stack_t;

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

static inline stack* stack_init (stack *const S, const_string name, memory_allocator A, size_t size_hint,
	stack_resize_config_t resize_conf);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t stack_container_capacity (const container_t *const C);
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

static stack_push_status_t	try_pushing	(stack *const S, const void *const e, unsigned long op_idx);
static stack_pop_status_t	try_popping	(stack *const S, const void **const e, unsigned long op_idx);

static stack* expand_stack (stack *const S);
static bool contract_stack (stack *const S);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

const container_t _ParallelStackContainerClass_ = {
	._baseclass_ = {
		.name				= "parallel-stack",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= stack_constructor,
			.destruct	= stack_destructor,
			.size			= sizeof(stack_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_ParallelStackContainerClass_,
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

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : stack_init
 * Description   : Initialize a newly allocated stack and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new stack.
 ******************************************************************************************/

static inline stack*
stack_init (stack *const S, const_string name, memory_allocator A, size_t size_hint, stack_resize_config_t resize_conf)
{
	debug_printf_function_trace("S=%p,name=%p,A=%p,size_hint=%lu,resize_conf=%d",
		S, name, A, size_hint, resize_conf);

	function_precondition ( S != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( size_hint > 0 );
	function_precondition ( resize_conf >= 1 && resize_conf < Stack_Resize_Invalid );

	fixed_blocks_chain_t *const B = allocate_fixed_blocks_chain(A, size_hint);

	if ( unlikely ( B == NULL ) )
		return NULL;

	debug_printf_trace("the initial memory for stack ‘%s’ (@%p) was successfully allocated with allocator ‘%s’ (@%p).",
							stack_name(S), S, memory_allocator_name(A), A);

	assert ( B->E != NULL );
	assert ( B->T != NULL );
	assert ( B->T - B->E > 0 );

	/* S->TopB = S->B = B; */
	atomic_pointer_write(&S->B, B);
	atomic_pointer_write(&S->TopB, B);
	atomic_pointer_write(&S->TopESlot, B->E);

	S->A = A;
	S->resize_config = resize_conf;

	for ( size_t idx = 0; idx < array_capacity(S->pending_push_ops_tbl); ++idx ) {
		atomic_write_int(&S->pending_push_ops_tbl[idx].status, Stack_Pending_Op_Status_Inactive);
		atomic_write_int(&S->pending_pop_ops_tbl[idx].status, Stack_Pending_Op_Status_Inactive);
		S->pending_push_ops_tbl[idx].e = NULL;
	}

	atomic_counter_reset(&S->n_pending_operations);
	atomic_counter_reset(&S->n_pending_push_ops);
	atomic_counter_reset(&S->n_pending_pop_ops);

	atomic_const_pointer_copy(&S->ToS, &S->TopESlot);
	atomic_counter_reset(&S->size);

	return S;
}

extern void*
stack_top (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );

   if ( likely ( atomic_counter_read(&S->size) > 0 ) ) {

		while ( atomic_counter_read(&S->n_pending_operations) == ~0UL );

		const void						**	TopESlot	= atomic_const_pointer_read(&S->TopESlot);
		const fixed_blocks_chain_t	*	TopB		= atomic_const_pointer_read(&S->TopB);

		function_precondition ( TopESlot!= NULL );
		function_precondition ( TopB != NULL );

		if ( TopESlot == TopB->E ) {
			TopB = atomic_const_pointer_read(&TopB->PB);
			TopESlot = TopB->T;
		}

		assert ( TopB != NULL );
		assert ( TopESlot != NULL );
		assert ( TopESlot[-1] != NULL );

		debug_printf_function_output_trace("S=%p", "Top=%p", S, TopESlot[-1]);
      return (void*)TopESlot[-1];
	}

	return NULL;
}

extern void*
stack_push (stack *const S, const void *const e)
{
	debug_printf_function_trace("S=%p,e=%p", S, e);

	function_precondition ( S != NULL );

	while ( atomic_counter_read(&S->n_pending_operations) == ~0UL );

	unsigned long n_pending_push_ops;
	while ( (n_pending_push_ops = 1 + atomic_counter_increment(&S->n_pending_push_ops)) > array_capacity(S->pending_push_ops_tbl) )
		compare_and_swap_counter(&S->n_pending_push_ops, n_pending_push_ops, array_capacity(S->pending_push_ops_tbl));

	unsigned long n_pending_operations = 1 + atomic_counter_increment(&S->n_pending_operations);
	function_precondition ( n_pending_operations > 0 );

	assert ( n_pending_push_ops > 0 );
	assert ( n_pending_push_ops <= array_capacity(S->pending_push_ops_tbl) );

	const unsigned long op_idx = n_pending_push_ops - 1;

	atomic_write_int(&S->pending_push_ops_tbl[op_idx].status, Stack_Pending_Op_Status_Initializing);
	memory_barrier(memory,write);

	S->pending_push_ops_tbl[op_idx].e = e;

	memory_barrier(memory,write);
	atomic_write_int(&S->pending_push_ops_tbl[op_idx].status, Stack_Pending_Op_Status_Active);

	const void*				ret_value = e;
	stack_push_status_t	status;

	while ( unlikely ( (status = try_pushing(S, e, op_idx)) != Stack_Status_Pushed_OK ) ) {

		bool exit_loop = false;

		switch ( status ) {

		case Stack_Status_PUSH_Overflow:
			if ( unlikely ( expand_stack(S) == NULL ) ) {
				ret_value = NULL;
				exit_loop = true;
			}
			break;

		case Stack_Status_Pushed_OK: /* make a pedantic compiler happy... */
		default:
			exit_loop = true;
			break;

		}

		if ( exit_loop )
			break;

	} /* while */

	memory_barrier(memory,write);
	atomic_write_int(&S->pending_push_ops_tbl[op_idx].status, Stack_Pending_Op_Status_Inactive);

	if ( compare_and_swap_counter(&S->n_pending_operations, 1, ~0UL) ) {
		atomic_pointer_copy(&S->ToS, &S->TopESlot);
		memory_barrier(memory,write);
		atomic_counter_reset(&S->n_pending_push_ops);
		atomic_counter_reset(&S->n_pending_pop_ops);
		memory_barrier(memory,write);
		atomic_counter_reset(&S->n_pending_operations);
	} else {
		n_pending_operations = atomic_counter_decrement(&S->n_pending_operations);
		assert ( n_pending_operations > 0 );
	}

	return (void*) ret_value;
}

extern void*
stack_pop (stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );

	while ( atomic_counter_read(&S->n_pending_operations) == ~0UL );

	unsigned long n_pending_pop_ops;
	while ( (n_pending_pop_ops = 1 + atomic_counter_increment(&S->n_pending_pop_ops)) > array_capacity(S->pending_pop_ops_tbl) )
		compare_and_swap_counter(&S->n_pending_pop_ops, n_pending_pop_ops, array_capacity(S->pending_pop_ops_tbl));

	unsigned long n_pending_operations = 1 + atomic_counter_increment(&S->n_pending_operations);
	function_precondition ( n_pending_operations > 0 );

	assert ( n_pending_pop_ops > 0 );
	assert ( n_pending_pop_ops <= array_capacity(S->pending_pop_ops_tbl) );

	const unsigned long op_idx	= n_pending_pop_ops - 1;

	memory_barrier(memory,write);
	atomic_write_int(&S->pending_pop_ops_tbl[op_idx].status, Stack_Pending_Op_Status_Active);

	const void*				e 			= NULL;
	stack_pop_status_t	status;

	while ( unlikely ( (status = try_popping(S, &e, op_idx)) != Stack_Status_Popped_OK ) ) {

		bool exit_loop = false;

		switch ( status ) {

		case Stack_Status_POP_Underflow:
			if ( atomic_counter_read(&S->size) == 0 ) {	/* stack is empty so nothing to pop */
				exit_loop = true;
				break;
			}
			/* otherwise, the current stack's block has no elements left so delete it */
			contract_stack(S);
			/* and then retry */
			break;

		case Stack_Status_Popped_OK: /* make a pedantic compiler happy... */
		default:
			exit_loop = true;
			break;

		}

		if ( exit_loop )
			break;

	} /* while */

	memory_barrier(memory,write);
	atomic_write_int(&S->pending_pop_ops_tbl[op_idx].status, Stack_Pending_Op_Status_Inactive);

	if ( compare_and_swap_counter(&S->n_pending_operations, 1, ~0UL) ) {
		atomic_pointer_copy(&S->ToS, &S->TopESlot);
		memory_barrier(memory,write);
		atomic_counter_reset(&S->n_pending_push_ops);
		atomic_counter_reset(&S->n_pending_pop_ops);
		memory_barrier(memory,write);
		atomic_counter_reset(&S->n_pending_operations);
	} else {
		n_pending_operations = atomic_counter_decrement(&S->n_pending_operations);
		assert ( n_pending_operations > 0 );
	}

	return (void*)e;
}

extern void
stack_flush (stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );

	const fixed_blocks_chain_t *const B = atomic_pointer_read(&S->B);
	function_precondition ( B != NULL );

	atomic_pointer_write(&S->TopB, B);
	atomic_pointer_write(&S->TopESlot, B->E);

	atomic_counter_reset(&S->size);
}

extern size_t
stack_size (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	return atomic_counter_read(&S->size);
}

extern size_t
stack_num_of_free_slots (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );

	while ( atomic_counter_read(&S->n_pending_operations) == ~0UL );

	const void **const TopESlot = atomic_const_pointer_read(&S->TopESlot);
	const fixed_blocks_chain_t *const TopB = atomic_const_pointer_read(&S->TopB);

	function_precondition ( TopESlot != NULL );
	function_precondition ( TopB != NULL );

	assert ( TopB->T - TopESlot >= 0 );
	size_t free_slots = TopB->T - TopESlot;

	debug_printf_function_output_trace("S=%p", "free_slots=%lu", S, free_slots);

	return free_slots;
}

extern bool
stack_is_empty (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	debug_printf_function_output_trace("S=%p", "size=%lu", S, atomic_counter_read(&S->size));
	return unlikely ( atomic_counter_read(&S->size) == 0 ) ? true : false;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : try_pushing
 * Description   : Attempt pushing an element into the top of the stack while considering other threads
 *                 that might try to push or pop at that time.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack to push the new element to.
 *                 @E - The new element to push.
 * Return        : true on successfully pushing the element, false otherwrite.
 * -----------------------------------------------------------------------------------------------------
 * Notes         :
 *******************************************************************************************************/

static inline stack_push_status_t
try_pushing (stack *const S, const void *const e, const unsigned long op_idx)
{
	debug_printf_function_trace("S=%p,e=%p,op_idx=%lu", S, e, op_idx);

	function_precondition ( S != NULL );
	function_precondition ( op_idx < array_capacity(S->pending_push_ops_tbl) );

	volatile const void ** const			ToS 		= atomic_pointer_read(&S->ToS);
	const fixed_blocks_chain_t *const	TopB		= atomic_pointer_read(&S->TopB);
	const void ** const 						TopESlot	= atomic_pointer_read(&S->TopESlot);

	function_precondition ( ToS != NULL );
	function_precondition ( TopB != NULL );
	function_precondition ( TopESlot != NULL );

	const unsigned long free_slots = TopB->T - TopESlot;

	if ( free_slots <= op_idx ) {
		debug_printf_function_output_trace("S=%p,free_slots=%lu,op_idx=%lu", "Stack_Status_PUSH_Overflow",
			S, free_slots, op_idx);
		return Stack_Status_PUSH_Overflow;
	}

	ToS[op_idx] = e;

	atomic_pointer_increment(&S->TopESlot);
	const size_t size = 1 + atomic_counter_increment(&S->size);
	assert ( size > 0 );

	debug_printf_function_output_trace("S=%p,size=%lu,free_slots=%lu", "Stack_Status_Pushed_OK",
		S, size, free_slots - 1);

	return Stack_Status_Pushed_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : try_popping
 * Description   : Attempt popping an element from the top of the stack while considering other threads
 *                 that might try to push or pop at that time.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack to remove the top element from.
 * Return        : The element that was on the top of the given stack will be placed in @e or NULL in
 *                 case the given stack is empty.  Function will return true if it successfully popped
 *                 the top element, false otherwrite.
 * -----------------------------------------------------------------------------------------------------
 * Notes         :
 *******************************************************************************************************/

static inline stack_pop_status_t
try_popping (stack *const S, const void **const e, const unsigned long op_idx)
{
	debug_printf_function_trace("S=%p,e=%p,op_idx=%lu", S, e, op_idx);

	function_precondition ( S != NULL );
	function_precondition ( e != NULL );
	function_precondition ( op_idx < array_capacity(S->pending_pop_ops_tbl) );

	const void ** const						ToS		= atomic_pointer_read(&S->ToS);
	const fixed_blocks_chain_t *const	TopB		= atomic_pointer_read(&S->TopB);
	const void ** const 						TopESlot	= atomic_pointer_read(&S->TopESlot);

	function_precondition ( ToS != NULL );
	function_precondition ( TopB != NULL );
	function_precondition ( TopESlot != NULL );

//	const size_t n_block_elements = ToS - TopB->E;
	const size_t n_block_elements = TopESlot - TopB->E;

	if ( n_block_elements <= op_idx ) {
		*e = NULL;
		debug_printf_function_output_trace("S=%p,size=%lu,n_block_elements=%lu,op_idx=%lu", "Stack_Status_POP_Underflow",
			S, atomic_counter_read(&S->size), n_block_elements, op_idx);
		return Stack_Status_POP_Underflow;
	}

	if ( op_idx < atomic_counter_read(&S->n_pending_push_ops) ) {	/* popping of pending push if possible */
		const stack_push_operation_desc_t *const c_op = &S->pending_push_ops_tbl[op_idx];
		stack_pending_op_status_t op_status;
		while ( (op_status = atomic_read_int(&c_op->status)) == Stack_Pending_Op_Status_Initializing );
		assert ( op_status != Stack_Pending_Op_Status_Inactive );
		*e = c_op->e;
	} else {
		assert ( ToS - TopB->E > 0 );
		*e = *((ToS - 1) - op_idx);
	}

	atomic_pointer_decrement(&S->TopESlot);

	const size_t size = atomic_counter_decrement(&S->size);
	assert ( size > 0 );

	debug_printf_function_output_trace("S=%p,size=%lu", "Stack_Status_Popped_OK", S, size - 1);

	return Stack_Status_Popped_OK;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : expand_stack
 * Description   : Expand (increase the capacity) of a given stack according to the stack's configuration.
 * --------------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new stack block.
 **********************************************************************************************************/

static stack*
expand_stack (stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );
	function_precondition ( S->A != NULL );

	function_precondition ( (S->resize_config == Stack_Resize_Uniform && atomic_pointer_equal(&S->B, &S->TopB))
		|| S->resize_config != Stack_Resize_Uniform );

	fixed_blocks_chain_t *const TopB = atomic_pointer_read(&S->TopB);

	function_precondition ( TopB != NULL );
	function_precondition ( TopB->E != NULL );
	function_precondition ( TopB->T != NULL );
	function_precondition ( atomic_pointer_read(&TopB->CB) == NULL );

	const size_t B_size = TopB->T - TopB->E;
	assert ( B_size > 0 );

	if ( S->resize_config == Stack_Resize_Uniform ) {

		const size_t diff = (const void**)atomic_pointer_read(&S->TopESlot) - TopB->E;
		fixed_blocks_chain_t *const new_block = reallocate_fixed_blocks_chain(TopB, B_size << 1);

		if ( unlikely ( new_block == NULL ) )
			return NULL;

		atomic_pointer_write(&S->B, new_block);
		atomic_pointer_write(&S->TopB, new_block);

		atomic_pointer_write(&S->TopESlot, new_block->E + diff);

		return S;
	}

	size_t B_PB_size = 0;
	const fixed_blocks_chain_t *const PB = atomic_pointer_read(&TopB->PB);

	if ( S->resize_config == Stack_Resize_Fibonacci && PB != NULL )
		B_PB_size = PB->T - PB->E;

	fixed_blocks_chain_t *const new_block = allocate_fixed_blocks_chain(S->A, B_size + B_PB_size);

	if ( unlikely ( new_block == NULL ) )
		return NULL;

	atomic_pointer_write(&new_block->PB, TopB);
	atomic_pointer_write(&TopB->CB, new_block);
	memory_barrier(memory,write);

	atomic_pointer_write(&S->TopB, new_block);
	atomic_pointer_write(&S->TopESlot, new_block->E);
	atomic_const_pointer_copy(&S->ToS, &S->TopESlot);

	debug_printf_function_output_trace("S=%p", "free_slots=%lu,ToS=%p",
		S, stack_num_of_free_slots(S), atomic_const_pointer_read(&S->ToS));

	return S;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : contract_stack
 * Description   : Decrease a given stack according to the stack's configuration releasing the last
 *                 attached fixed block of the stack.
 * --------------------------------------------------------------------------------------------------------
 * Notes         :
 **********************************************************************************************************/

static bool
contract_stack (stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );

	function_precondition ( (S->resize_config == Stack_Resize_Uniform && atomic_pointer_equal(&S->B, &S->TopB))
		|| S->resize_config != Stack_Resize_Uniform );

	const void ** const				TopESlot	= atomic_pointer_read(&S->TopESlot);
	fixed_blocks_chain_t *const	ToS		= (fixed_blocks_chain_t*) atomic_pointer_read(&S->ToS);
	fixed_blocks_chain_t *const	TopB		= (fixed_blocks_chain_t*) atomic_pointer_read(&S->TopB);

	function_precondition ( TopESlot != NULL );
	function_precondition ( ToS != NULL );
	function_precondition ( TopB != NULL );

	/* check if new elements were pushed while trying to contract the stack */
	if ( (/*n_elements =*/ TopESlot - TopB->E) > 0 )
		return false;

	/* it's a bug trying to delete a block with element(s) attached to it */
	assert ( (/*n_elements =*/ TopESlot - TopB->E) == 0 );
	assert ( ToS == (fixed_blocks_chain_t*) TopESlot );
	assert ( TopESlot == TopB->E );

	fixed_blocks_chain_t *const parent_block = atomic_pointer_read(&TopB->PB);

	if ( likely ( parent_block != NULL ) ) {

		/* TopB shall never point to NULL so only one thread should succeed at this - */
		if ( !atomic_pointer_compare_exchange(&parent_block->CB, TopB, NULL) )
			return false;

		memory_barrier(memory,write);

		atomic_pointer_write(&S->TopB, parent_block);
		atomic_pointer_write(&S->TopESlot, parent_block->T);
		memory_barrier(memory,write);

		delete_fixed_blocks_chain(TopB);	/* TODO: Check if possible to delete or there are dangling pointers */

	} else {
		assert ( TopB == atomic_pointer_read(&S->B) );
		if ( !atomic_pointer_compare_exchange(&S->TopESlot, TopESlot, TopB->T) )
			return false;
	}

	atomic_pointer_copy(&S->ToS, &S->TopESlot);

	return true;
}

#ifndef NDEBUG
extern size_t
stack_debug_capacity (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);

	function_precondition ( S != NULL );
	const fixed_blocks_chain_t *const TopB = atomic_const_pointer_read(&S->TopB);
	function_precondition ( TopB != NULL );

	assert ( TopB->T - TopB->E > 0 );

	return TopB->T - TopB->E;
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

	memory_allocator A = static_cast(container_t*,self)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	const __oca_stack_container_construction_arguments_t *const creation_arguments =
		(__oca_stack_container_construction_arguments_t *) vargs;

	size_t size_hint = creation_arguments->size_hint;
	stack_resize_config_t resize_conf = creation_arguments->resize_config;

	if ( unlikely ( size_hint <= 0 ) )
		size_hint = 1;

	if ( unlikely ( resize_conf <= 0 || resize_conf >= Stack_Resize_Invalid ) )
		resize_conf = Stack_Resize_Fibonacci;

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
	function_precondition ( static_cast(container_t*,self) !=  &_Stack_Container_Type_ );
	function_precondition ( self_stack->A != NULL );
	function_precondition ( self_stack->A->free != NULL );

	register fixed_blocks_chain_t* B = atomic_pointer_read(&self_stack->B);

	while ( likely ( B != NULL ) ) {
		register fixed_blocks_chain_t *const chained_block = atomic_pointer_read(&B->CB);
		delete_fixed_blocks_chain(B);
		B = chained_block;
	}

	debug_printf_trace("the chained blocks of stack ‘%s’ at %p were successfully deleted with allocator ‘%s’ (@%p).",
		stack_name(self_stack), self_stack, memory_allocator_name(self_stack->A), self_stack->A);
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
	return 0;
}
#endif /* CONFIG_CONTAINERS_COLLECT_STATISTICS */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
