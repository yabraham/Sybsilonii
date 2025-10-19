
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    status_information_stackable.h                                                  **
 **  Description: Header file for stackale error handler.                                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_STATUS_INFORMATION_STACKABLE_H__ )
#define __SYBSILONII_STATUS_INFORMATION_STACKABLE_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <types/wchar.h>
#include <error-handling/status_information.h>
#include <library/containers/stack.h>
#include <assertion.h>
#include <debugging/function_invariants.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct stack stack;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct function_status_stackable {
	function_status_information_t		function;	 /* Must be the very first element (i.e. @ zero offset) */
	stack								 	*	stack;
	const memory_allocator_t		*	allocator;
} function_status_stackable_t;

typedef const function_status_stackable_t* status_stack_t;

#define define_function_stackable_status(_allocator,_hint)										\
																													\
	function_status_stackable_t *const ___impl_function_status_stack___ =					\
		_allocator->allocate((_allocator), sizeof(*___impl_function_status_stack___));	\
																													\
	if ( unlikely ( ___impl_function_status_stack___ == NULL ) )								\
		return __sys_Status_ERROR_Out_Of_Memory;														\
																													\
	__status_stack_init(___impl_function_status_stack___, (_allocator));						\
																													\
	___impl_function_status_stack___->function.status.traits.function	= 1;					\
	___impl_function_status_stack___->function.status.traits.warning	= 1;					\
	___impl_function_status_stack___->function.status.traits.stack		= 1;					\
	___impl_function_status_stack___->function.function_name				= __func__;			\
	___impl_function_status_stack___->stack = stack_allocate(__func__, (_allocator), (_hint), Stack_Resize_Chained, NULL);	\
																													\
	if ( unlikely ( ___impl_function_status_stack___->stack == NULL ) ) {					\
		_allocator->free((_allocator), ___impl_function_status_stack___);						\
		return __sys_Status_ERROR_Out_Of_Memory;														\
	}

#define function_status_stack_push(_status)									\
	__status_stack_push(___impl_function_status_stack___, (_status))

#define function_status_stack_reference																								\
	(stack_is_empty(___impl_function_status_stack___->stack) ? SUCCESS : ___impl_function_status_stack___)		\

#define function_status_stack_delete(_status) \
	__status_stack_delete(_RmStatus(_status))

#define for_each_status_in_stack(_status_stack, _status)																												\
	for ( assert ( (_status_stack != NULL) && static_cast(function_status_information_t,_RmStatus(_status_stack))->status.traits.stack ),	\
			(_status) = __status_stack_pop(static_cast(function_status_stackable_t*,_RmStatus(_status_stack)));										\
			(_status) != NULL;																																					\
			(_status) = __status_stack_pop(static_cast(function_status_stackable_t*,_RmStatus(_status_stack))) )

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void __status_stack_init (function_status_stackable_t* status_stack, const memory_allocator_t* allocator);
static inline bool __status_stack_push (function_status_stackable_t* status_stack, status_t status);
static inline status_t __status_stack_top (const function_status_stackable_t* status_stack);
static inline status_t __status_stack_pop (function_status_stackable_t* status_stack);
static inline void __status_stack_deinit (const void* status_stack);
static inline void __status_stack_delete (const void* status_stack);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __status_stack_init
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a status stack descriptor.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @status_stack - The status stack to initialize.
 *                 @status       - The memory allocator used to allocate status objects.
 *******************************************************************************************************/

static inline void
__status_stack_init (function_status_stackable_t* status_stack, const memory_allocator_t* allocator)
{
	debug_printf_function_trace("status_stack=%p,allocator=%p", status_stack, allocator);

	function_precondition ( status_stack != NULL );

	status_stack->stack = NULL;
	status_stack->allocator = allocator;
	status_stack->function.status.traits.stack = 1;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __status_stack_push
 * -----------------------------------------------------------------------------------------------------
 * Description   : Push an status information to the function's status stack.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @status_stack - The (pointer to) status stack of the function.
 *                 @status       - The status information to push.
 * Return        : true if the status was pushed successfully, false if no memory is available.
 *******************************************************************************************************/

static inline bool
__status_stack_push (function_status_stackable_t* status_stack, status_t status)
{
	debug_printf_function_trace("status_stack=%p,status=%p", status_stack, status);

	function_precondition ( status_stack != NULL );
	function_precondition ( status_stack->stack != NULL );

	if ( status_stack->function.status.description == NULL )
		status_stack->function.status.description = _status_description(status);

//	if ( _status_is_error(status) )
//		status_stack->function.status.traits.warning = 0;

	return stack_push(status_stack->stack, status) != NULL;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __status_stack_top
 * --------------------------------------------------------------------------------------------------------
 * Description   : Return the status information that is at the top of the stack with removing it.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @status_stack - The (pointer to) status stack of the function.
 * Return        : An status descriptor that is at the top, or NULL in case no status is exist in the stack.
 **********************************************************************************************************/

static inline status_t
__status_stack_top (const function_status_stackable_t* status_stack)
{
	debug_printf_function_trace("status_stack=%p", status_stack);

	function_precondition ( status_stack != NULL );
	function_precondition ( status_stack->stack != NULL );

	return stack_top(status_stack->stack);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __status_stack_pop
 * -----------------------------------------------------------------------------------------------------
 * Description   : Pop an status status from the function's status stack.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @status_stack - The (pointer to) status stack of the function.
 * Return        : An status descriptor that was popped, or NULL in case no status is exist in the stack.
 *******************************************************************************************************/

static inline status_t
__status_stack_pop (function_status_stackable_t* status_stack)
{
	debug_printf_function_trace("status_stack=%p", status_stack);

	function_precondition ( status_stack != NULL );
	function_precondition ( status_stack->stack != NULL );

	status_t popped_status = stack_pop(status_stack->stack);

	if ( status_stack->function.status.description == popped_status->description )
		status_stack->function.status.description =
			static_cast(status_information_t*, stack_top(status_stack->stack))->description;

	return popped_status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __status_stack_deinit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete an status stack and release all its associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @status_stack - The (pointer to) status stack to de-initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void
__status_stack_deinit (const void* _status_stack)
{
	debug_printf_function_trace("status_stack=%p", _status_stack);

	if ( _status_stack == NULL || _status_stack == SUCCESS )
		return;

	function_status_stackable_t *const status_stack = static_cast(function_status_stackable_t*,_status_stack);

	function_precondition ( status_stack != NULL );
	function_precondition ( status_stack->function.status.traits.stack );

	stack_delete(status_stack->stack), status_stack->stack = NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __status_stack_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete an status stack and release all its associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @status_stack - The (pointer to) status stack to de-initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void
__status_stack_delete (const void* _status_stack)
{
	debug_printf_function_trace("status_stack=%p", _status_stack);

	function_status_stackable_t *const status_stack = static_cast(function_status_stackable_t*,_status_stack);

	function_precondition ( status_stack != NULL );
	function_precondition ( status_stack->function.status.traits.stack );

	const memory_allocator_t *const A = status_stack->allocator;

	__status_stack_deinit(_status_stack);

	A->free(A, status_stack);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_STATUS_INFORMATION_STACKABLE_H__ */
