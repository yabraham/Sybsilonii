
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dynamic_table.c                                                                 **
 **  Description: Dynamic table is a dynamically resizable array data structure.                  **
 **               This dynamic table container is a concurrent non-blocking and wait-free data    **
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
#include <library/containers/dynamic_table.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	dynamic_table_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		dynamic_table_destructor	(void *const self);

static dynamic_table* dynamic_table_init
	(dynamic_table* T, const __oca_dynamic_table_container_construction_arguments_t* creation_arguments);

static const void*	dynamic_table_container_insert	(container_t *const C, const void *const e);
static const void*	dynamic_table_container_remove	(container_t *const C, const void *const e);
static const_string	dynamic_table_container_name		(const container_t *const C);
static const_string	dynamic_table_container_rename	(container_t *const C, const_string name);
static size_t			dynamic_table_container_size		(const container_t *const C);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t dynamic_table_container_capacity (const container_t *const C);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _DynamicTableContainerClass_ = {
	._baseclass_ = {
		.name				= "dynamic_table",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= dynamic_table_constructor,
			.destruct	= dynamic_table_destructor,
			.size			= sizeof(dynamic_table_t),
			.alignment	= alignof(dynamic_table_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_DynamicTableContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= dynamic_table_container_insert,
	.remove				= dynamic_table_container_remove,
	.name					= dynamic_table_container_name,
	.rename				= dynamic_table_container_rename,
	.size					= dynamic_table_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= dynamic_table_container_capacity,
#endif
};

const container_t *const __class_DynamicTableContainer = &_DynamicTableContainerClass_;

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : dynamic_table_init
 * Description   : Initialize a newly allocated dynamic_table and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new dynamic_table.
 ******************************************************************************************/

static dynamic_table *
dynamic_table_init (dynamic_table *const T, const __oca_dynamic_table_container_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("T=%p,creation_arguments=%p", T, creation_arguments);

	function_precondition ( T != NULL );
	function_precondition ( creation_arguments != NULL );

	const memory_allocator_t *const A = static_cast(container_t*,T)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	size_t size_hint = creation_arguments->size_hint;

	debug_printf_trace("T=%p,A=%p,size_hint=%lu", T, A, size_hint);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( size_hint > 0 );

	fixed_blocks_chain_t *const B = allocate_fixed_blocks_chain(A, size_hint);

	if ( unlikely ( B == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	debug_printf_trace("the memory for the dynamic table ‘%s’ (@%p) of size %lu was successfully allocated with allocator ‘%s’ (@%p).",
							 dynamic_table_name(T), T, size_hint, memory_allocator_name(A), A);

	assert ( B->E != NULL );
	assert ( B->T != NULL );
	assert ( B->T - B->E > 0 );

	T->B = B;
	T->A = A;

	return T;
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
 * Function Name : dynamic_table_constructor (dynamic_table::constructor)
 * Description   : This is the constructor function for the container class dynamic_table.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class dynamic_table to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed dynamic table.
 *                 @parent - The parent of the constructed dynamic table or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the dynamic table.
 * Return        : A pointer to the newly initialized dynamic table container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed dynamic_table, therefore the memory for the dynamic table (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static inline void*
dynamic_table_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	dynamic_table *const self_dynamic_table = self;

	const __oca_dynamic_table_container_construction_arguments_t *const creation_arguments =
		(__oca_dynamic_table_container_construction_arguments_t *) vargs;

	/* construction of the dynamic_table's part of the object */
	return dynamic_table_init(self_dynamic_table, creation_arguments);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : dynamic_table_destructor (dynamic_table::destructor)
 * Description   : This is the destructor function for the class dynamic_table.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the dynamic_table class to be destroyed.
 * Return        : A pointer to a constructed dynamic table (dynamic table whose constructor was called successfully)
 * ------------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************************/

static inline void
dynamic_table_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	dynamic_table *const self_dynamic_table = self;

	function_precondition ( self_dynamic_table != NULL );
	function_precondition ( self_dynamic_table->A != NULL );
	function_precondition ( self_dynamic_table->A->free != NULL );

	delete_fixed_blocks_chain(self_dynamic_table->B);
}

static const void*
dynamic_table_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	return NULL;
}

static const void*
dynamic_table_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
dynamic_table_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
dynamic_table_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	return NULL;
}

static size_t
dynamic_table_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
dynamic_table_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
