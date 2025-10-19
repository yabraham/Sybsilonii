
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dynamic_list.c                                                                  **
 **  Description: The implementation of some of the dynamic_list container's methods.             **
 **               This dynamic list container is a concurrent non-blocking and wait-free data     **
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
#include <library/containers/list.h>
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

static void*	dynamic_list_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		dynamic_list_destructor	(void *const self);

static dynamic_list_t* dynamic_list_init
	(dynamic_list_t *const L, const __oca_dynamic_list_construction_arguments_t *const creation_arguments);

static const void*	dynamic_list_container_insert	(container_t *const C, const void *const e);
static const void*	dynamic_list_container_remove	(container_t *const C, const void *const e);
static const_string	dynamic_list_container_name		(const container_t *const C);
static const_string	dynamic_list_container_rename	(container_t *const C, const_string name);
static size_t			dynamic_list_container_size		(const container_t *const C);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t dynamic_list_container_capacity (const container_t *const C);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _UnrolledListContainerClass_ = {
	._baseclass_ = {
		.name				= "dynamic_list",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= dynamic_list_constructor,
			.destruct	= dynamic_list_destructor,
			.size			= sizeof(dynamic_list_t),
			.alignment	= sizeof(dynamic_list_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_UnrolledListContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= dynamic_list_container_insert,
	.remove				= dynamic_list_container_remove,
	.name					= dynamic_list_container_name,
	.rename				= dynamic_list_container_rename,
	.size					= dynamic_list_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= dynamic_list_container_capacity,
#endif
};

const container_t *const __class_UnrolledListContainer = &_UnrolledListContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : dynamic_list_init
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Initialize a newly allocated linked rink dynamic_list and acquire memory for the first link.
 * ---------------------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the first link.
 *****************************************************************************************************************/

static dynamic_list_t*
dynamic_list_init (dynamic_list_t *const L, const __oca_dynamic_list_construction_arguments_t *const creation_arguments)
{
   debug_printf_function_trace("L=%p,creation_arguments=%p", L, creation_arguments);

	function_precondition ( L != NULL );
	function_precondition ( creation_arguments != NULL );

	const container_t *const C = __lib_to_container(L);

	function_precondition ( C != NULL );
	function_precondition ( C->A != NULL );
	function_precondition ( C->A->allocate != NULL );

	L->A		= C->A;
	L->size	= 0;

	dynamic_list_link_t *const link = dynamic_list_link_allocate(L, NULL);

	if ( unlikely ( link == NULL ) )
		return NULL;

	link->prev = static_cast(dynamic_list_link_t*,&L->Head);
	link->next = static_cast(dynamic_list_link_t*,&L->Tail);

	L->Head.prev = static_cast(dynamic_list_link_t*,&L->Tail);
	L->Tail.prev = L->Head.next = link;
	L->Tail.next = static_cast(dynamic_list_link_t*,&L->Head);

	return L;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_constructor (dynamic_list::constructor)
 * Description   : This is the constructor function for the container class dynamic_list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class dynamic_list to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed dynamic_list.
 *                 @parent - The parent of the constructed dynamic_list or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the dynamic_list.
 * Return        : A pointer to the newly initialized dynamic_list container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed dynamic_list, therefore the memory for the dynamic_list (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
dynamic_list_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	dynamic_list_t *const self_dynamic_list = self;

	const __oca_dynamic_list_construction_arguments_t *const creation_arguments =
		(__oca_dynamic_list_construction_arguments_t *) vargs;

	/* construction of the dynamic_list's part of the object */
	return dynamic_list_init (self_dynamic_list, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_list_destructor (dynamic_list::destructor)
 * Description   : This is the destructor function for the class dynamic_list.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the dynamic_list class to be destroyed.
 * Return        : A pointer to a constructed dynamic_list (dynamic_list whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
dynamic_list_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	dynamic_list_t *const self_dynamic_list = self;

	function_precondition ( self_dynamic_list != NULL );
	function_precondition ( self_dynamic_list->A != NULL );
	function_precondition ( self_dynamic_list->A->free != NULL );

	register dynamic_list_link_t* link = self_dynamic_list->Head.next;

	while ( likely ( link != (dynamic_list_link_t*)(&(self_dynamic_list->Tail)) ) ) {
		register dynamic_list_link_t *const chained_link = link->next;
		dynamic_list_link_delete(link);
		link = chained_link;
	}

	function_postcondition ( self_dynamic_list->size == 0 );
}

static const void*
dynamic_list_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	dynamic_list_t *const list = static_cast(dynamic_list_t*,C);
	return dynamic_list_push(list, e);
}

static const void*
dynamic_list_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return NULL;
}

static const_string
dynamic_list_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const dynamic_list_t *const list = static_cast(dynamic_list_t*,C);
	return dynamic_list_name(list);
}

static const_string
dynamic_list_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	dynamic_list_t *const list = static_cast(dynamic_list_t*,C);
	return dynamic_list_rename(list, name);
}

static size_t
dynamic_list_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	const dynamic_list_t *const list = static_cast(dynamic_list_t*,C);
	return dynamic_list_size(list);
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
dynamic_list_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
