
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    stack.h                                                                         **
 **  Description: The stack container for LIFO (last-in first-out) data access.                   **
 **               This stack container is a concurrent non-blocking and wait-free data structure  **
 **               implementation and thus designed for simultaneous multithreaded environments    **
 **               as well as single threaded ones.                                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  A stack is an abstract data type that serves as a collection of elements, with two principal **
 **  operations: push, which adds an element to the collection, and pop, which removes the most   **
 **  recently added element that was not yet removed. The order in which elements come off a      **
 **  stack gives rise to its alternative name, LIFO (for last in, first out). Additionally, a     **
 **  peek operation may give access to the top without modifying the stack.                       **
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
 *     notice, this stack of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this stack of conditions and the following disclaimer in the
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

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_STACK_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_STACK_H__ __FILE__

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

typedef struct stack stack;

typedef enum {
	Stack_Resize_Fixed		= 1,	/* fixed sized stack (no resizing) */
	Stack_Resize_Chained,			/* chained fixed size blocks */
	Stack_Resize_Uniform,			/* single block that gets reallocated on resize */
	Stack_Resize_Fibonacci,			/* imply Stack_Resize_Chained */
	Stack_Resize_Invalid,
	Stack_Resize_Valid = Stack_Resize_Fixed,
} stack_resize_config_t;

typedef struct stack {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;					/* stack : container (stack is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;					/* the memory allocator for the stack */
	fixed_blocks_chain_t			*	B, * TopB;		/* chained blocks of the stack and the topmost block */
	const void						**	TopESlot;		/* the top element of the stack (the first to be popped) */
	size_t								size;				/* the total number of elements in the stack */
	stack_resize_config_t			resize_config;	/* the dynamic nature of the stack, or how to resize the stack */

} stack_t;

#define __lib_to_stack_container(_obj)		(upcast(stack_t,__class_StackContainer,(_obj)))
#define __object_is_stack_container(_obj)	(dynamic_cast(stack_t,__class_StackContainer,(_obj)) != NULL)

typedef struct __oca_stack_container_construction_arguments {
	__oca_container_construction_arguments_t	cca;
	size_t												size_hint;
	stack_resize_config_t							resize_config;
} __oca_stack_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_StackContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline stack* stack_allocate
	(const_string name, const memory_allocator_t *const A, size_t size_hint, stack_resize_config_t resize_conf, void* parent OPTIONAL);

static inline stack* stack_initialize
	(stack *const stack, const_string name, const memory_allocator_t *const A,
	 size_t size_hint, stack_resize_config_t resize_conf, void* parent OPTIONAL);

static inline void stack_deinitialize (stack *const stack);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_top
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is on the top of the given stack
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack whose top element is requested
 * Return        : A pointer to the element on top of the given stack.
 *                 NULL if the stack is empty.
 *******************************************************************************************************/

extern void* stack_top (const stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_push
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element to the top of the stack (PUSH)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack to push the new element to.
 *                 @E - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern void* stack_push (stack *const S, const void *const e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_pop
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is on the top of the given stack (POP)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack to remove the top element from.
 * Return        : The element that was on the top of the given stack.
 *                 NULL in case the given stack is empty
 *******************************************************************************************************/

extern void* stack_pop (stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_stack_popped_element
 * Description : Pop elements from the given stack in succession advancing to the next element on each
 *               iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @S - The stack to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_stack_popped_element(S, It) \
	for ( (It) = stack_pop(S); (It) != NULL; (It) = stack_pop(S) )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_flush
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all elements of the given stack and release their associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack whose elements are to be completely removed
 * Return        : None.
 *******************************************************************************************************/

extern void stack_flush (stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given stack
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack to get the name of.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given stack
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

static inline const_string
stack_name (const stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	function_precondition ( S != NULL );
	const object_t *const stack_object = static_cast(object_t*,S);
	return object_name(stack_object);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given stack
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
stack_rename (stack *const S, const_string name)
{
	debug_printf_function_trace("S=%p,name=%p", S, name);

	function_precondition ( S != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	object *const stack_object = static_cast(object*,S);
	return object_rename(stack_object, name);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements in the given stack
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack whose number of elements is requested
 * Return        : The number of elements in the given stack.
 *******************************************************************************************************/

extern size_t stack_size (const stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_num_of_free_slots
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given stack without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack whose number of availabilty is requested
 * Return        : The number of free element slots in the given stack.
 *******************************************************************************************************/

extern size_t stack_num_of_free_slots (const stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_is_empty
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given stack has any member (empty or not)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @stack - The stack to check for emptiness
 * Return        : true  - The stack has no member
 *                 false - The stack has at least one member
 *******************************************************************************************************/

extern bool stack_is_empty (const stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef NDEBUG

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_capacity
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements that can be stored in the given stack without the need
 *                 to allocate more memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack whose capacity is requested
 * Return        : The capacity (number of free element slots) in the given stack.
 *******************************************************************************************************/

extern size_t stack_debug_capacity (const stack *const S);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* !NDEBUG */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new stack container for last-in first-out data access
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new stack to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint   - The expected number of elements to be stored.
 *                 @resize_conf - The sequence to follow when resizing the stack.
 * Return        : The newly created stack or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline stack*
stack_allocate (const_string name, const memory_allocator_t *const A, size_t size_hint, stack_resize_config_t resize_conf,
					 void *const parent OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,size_hint=%lu,resize_conf=%d,parent=%p",
		name, A, size_hint, resize_conf, parent);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif
	}

	if ( unlikely ( resize_conf < Stack_Resize_Valid || resize_conf >= Stack_Resize_Invalid ) )
		resize_conf = Stack_Resize_Fibonacci;

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_stack_container_construction_arguments_t scca = {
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

	return new (__class_StackContainer, A, &status, &scca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize an existing stack container for last-in first-out data access
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name        - The name of the new stack to create in the containers namespace
 *                 @allocator   - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint   - The expected number of elements to be stored.
 *                 @resize_conf - The sequence to follow when resizing the stack.
 * Return        : The newly created stack or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline stack*
stack_initialize (stack *const stack, const_string name, const memory_allocator_t *const A,
						size_t size_hint, stack_resize_config_t resize_conf, void* parent OPTIONAL)
{
	debug_printf_function_trace("stack=%p,name=%p,A=%p,size_hint=%lu,resize_conf=%d,parent=%p",
		stack, name, A, size_hint, resize_conf, parent);

	function_precondition ( stack != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif
	}

	if ( unlikely ( resize_conf < Stack_Resize_Valid || resize_conf >= Stack_Resize_Invalid ) )
		resize_conf = Stack_Resize_Fibonacci;

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_stack_container_construction_arguments_t scca = {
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

	return init (stack, __class_StackContainer, &status, &scca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : stack_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a stack container and release associated resources
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @S - The stack to delete
 * Return        : None.
 *******************************************************************************************************/

static inline void
stack_delete (stack *const S)
{
	debug_printf_function_trace("S=%p", S);
	object_delete(S);
}

static inline void
stack_deinitialize (stack *const stack)
{
	debug_printf_function_trace("stack=%p", stack);
	function_precondition ( stack != NULL );
	deinit(stack);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_STACK_H__ */
