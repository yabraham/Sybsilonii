
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ring_buffer.c                                                                   **
 **  Description: The implementation of ring buffer container for a cyclic fixed-size buffer      **
 **               (aka circular-buffer) FIFO data access that never overflow nor underflow        **
 **               (automatically wraps back to the initial index upon overflow or the maximum     **
 **               index upon underflow and thus overwrite older elements.)                        **
 **               This ring buffer container is a concurrent non-blocking and wait-free data      **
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
#include <library/containers/ring_buffer.h>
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

static void*	ring_buffer_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		ring_buffer_destructor	(void *const self);

static const void*	ring_buffer_container_insert (container_t *const C, const void *const e);
static const void*	ring_buffer_container_remove (container_t *const C, const void *const e);
static const_string	ring_buffer_container_name		(const container_t *const C);
static const_string	ring_buffer_container_rename	(container_t *const C, const_string name);
static size_t			ring_buffer_container_size		(const container_t *const C);

static ring_buffer_t* ring_buffer_init (ring_buffer_t *const R, const_string name, const memory_allocator_t* A, size_t size);

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t ring_buffer_container_capacity (const container_t *const C);
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _ContainerAbstractClass_;

const container_t _RingBufferContainerClass_ = {
	._baseclass_ = {
		.name				= "ring_buffer",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= ring_buffer_constructor,
			.destruct	= ring_buffer_destructor,
			.size			= sizeof(ring_buffer_t),
			.base			= (type_descriptor_t *) &_ContainerAbstractClass_,
			.Type			= &_RingBufferContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= ring_buffer_container_insert,
	.remove				= ring_buffer_container_remove,
	.name					= ring_buffer_container_name,
	.rename				= ring_buffer_container_rename,
	.size					= ring_buffer_container_size,
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	.capacity			= ring_buffer_container_capacity,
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
 * Function Name : ring_buffer_init
 * Description   : Initialize a newly allocated ring buffer and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new ring buffer.
 ******************************************************************************************/

static ring_buffer_t*
ring_buffer_init (ring_buffer_t *const R, const_string name, const memory_allocator_t *const A, size_t size)
{
	debug_printf_function_trace("R=%p,name=%p,A=%p,size=%lu", R, name, A, size);

	function_precondition ( R != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( size > 0 );

	fixed_blocks_chain_t *const B = allocate_fixed_blocks_chain(A, size);
	string ring_buffer_name = strdup(name);

	if ( unlikely ( R == NULL || ring_buffer_name == NULL ) ) {
		strfree(ring_buffer_name);
		delete_fixed_blocks_chain(B);
		return NULL;
	}

	assert ( B->E != NULL );
	assert ( B->T != NULL );

	R->B 				= B;
	R->HeadESlot 	= R->TailESlot	= B->E;
	R->A				= A;
	R->size			= 0UL;

	return R;
}

extern const void*
ring_buffer_head (const ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);

	function_precondition ( R != NULL );

	if ( likely ( R->HeadESlot != NULL && R->size > 0 ) )
		return * R->HeadESlot;

	return NULL;
}

extern const void*
ring_buffer_tail (const ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);

	function_precondition ( R != NULL );

	if ( likely ( R->TailESlot != NULL && R->size > 0 ) )
		return *R->TailESlot;

	return NULL;
}

extern const void*
ring_buffer_insert (ring_buffer_t *const R, const void *const e)
{
	debug_printf_function_trace("R=%p,e=%p", R, e);

	function_precondition ( R != NULL );
	function_precondition ( R->B != NULL );
	function_precondition ( R->B->E != NULL );
	function_precondition ( R->B->T != NULL );
	function_precondition ( R->TailESlot != NULL );

	if ( unlikely ( R->TailESlot == R->HeadESlot && R->size != 0 ) ) /* full? */
		return NULL;

	fixed_blocks_chain_t *const B = R->B;

	assert ( R->TailESlot != B->T );
	*R->TailESlot++ = e;

	if ( unlikely ( R->TailESlot == B->T ) )
		R->TailESlot = B->E;	/* wrap around */

	const size_t B_size = B->T - B->E;

	if ( likely ( R->size < B_size ) )
		R->size++;

	assert ( R->size > 0 );
	assert ( R->TailESlot != B->T );

	return e;
}

extern const void*
ring_buffer_insert_overwrite (ring_buffer_t *const R, const void *const e)
{
	debug_printf_function_trace("R=%p,e=%p", R, e);

	function_precondition ( R != NULL );
	function_precondition ( R->B != NULL );
	function_precondition ( R->B->E != NULL );
	function_precondition ( R->B->T != NULL );
	function_precondition ( R->TailESlot != NULL );

	fixed_blocks_chain_t *const B = R->B;

	assert ( R->TailESlot != B->T );
	*R->TailESlot++ = e;

	if ( unlikely ( R->TailESlot == B->T ) )
		R->TailESlot = B->E;	/* wrap around */

	const size_t B_size = B->T - B->E;

	if ( likely ( R->size < B_size ) )
		R->size++;

	assert ( R->size > 0 );
	assert ( R->TailESlot != B->T );

	return e;
}

extern const void*
ring_buffer_remove (ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);

	function_precondition ( R != NULL );
	function_precondition ( R->B != NULL );
	function_precondition ( R->B->E != NULL );
	function_precondition ( R->B->T != NULL );
	function_precondition ( R->HeadESlot != NULL );

	if ( unlikely ( R->size == 0 ) )
		return NULL;

	fixed_blocks_chain_t *const B = R->B;

	assert ( R->HeadESlot != B->T );
	const void *const e = *R->HeadESlot;

	if ( likely ( R->HeadESlot != R->TailESlot ) ) {
		if ( unlikely ( R->HeadESlot + 1 == B->T ) )
			R->HeadESlot = B->E;	/* wrap around */
		else
			R->HeadESlot++;
	}

	assert ( R->size > 0 );
	R->size--;

	assert ( R->HeadESlot != B->T );

	return e;
}

extern void
ring_buffer_flush (ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);

	function_precondition ( R != NULL );
	function_precondition ( R->B != NULL );
	R->HeadESlot	= R->TailESlot = R->B->E;
	R->size			= 0UL;
}

extern size_t
ring_buffer_size (const ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);
	function_precondition ( R != NULL );
	return R->size;
}

extern bool
ring_buffer_is_empty (const ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);
	function_precondition ( R != NULL );
	function_precondition ( (R->size == 0 && R->HeadESlot == R->TailESlot) || R->size > 0 );
	return R->size == 0;
}

extern bool
ring_buffer_is_full (const ring_buffer_t *const R)
{
	debug_printf_function_trace("R=%p", R);
	function_precondition ( R != NULL );
	function_precondition ( (R->size == 0 && R->HeadESlot == R->TailESlot) || R->size > 0 );
	return R->size != 0 && R->HeadESlot == R->TailESlot;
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
 * Function Name : ring_buffer_constructor (ring_buffer::constructor)
 * Description   : This is the constructor function for the container class ring_buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class ring_buffer to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed ring_buffer.
 *                 @parent - The parent of the constructed ring_buffer or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the ring_buffer.
 * Return        : A pointer to the newly initialized ring_buffer container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed ring_buffer, therefore the memory for the ring_buffer (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
ring_buffer_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	const __oca_ring_buffer_container_construction_arguments_t *const creation_arguments =
		(__oca_ring_buffer_container_construction_arguments_t *) vargs;

	const memory_allocator_t *const A = static_cast(container_t*,self)->A;

	assert ( A != NULL );
	assert ( A->allocate != NULL );

	size_t size = creation_arguments->ring_size;

	function_precondition ( size > 0 );

	ring_buffer_t *const self_ring_buffer = self;
	/* construction of the ring_buffer's part of the object */
	return ring_buffer_init (self_ring_buffer, ring_buffer_name(self_ring_buffer), A, size);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_destructor (ring_buffer::destructor)
 * Description   : This is the destructor function for the class ring_buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the ring_buffer class to be destroyed.
 * Return        : A pointer to a constructed ring_buffer (ring_buffer whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
ring_buffer_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	ring_buffer_t *const self_ring_buffer = self;

	delete_fixed_blocks_chain(self_ring_buffer->B);
}

static const void*
ring_buffer_container_insert (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
	ring_buffer_t *const self_ring_buffer = upcast(ring_buffer_t,__class_abstract_Container,C);
	return ring_buffer_insert(self_ring_buffer, e);
}

static const void*
ring_buffer_container_remove (container_t *const C, const void *const e)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	ring_buffer_t *const self_ring_buffer = upcast(ring_buffer_t,__class_abstract_Container,C);
	return ring_buffer_remove(self_ring_buffer);
}

static const_string
ring_buffer_container_name (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return object_name(C);
}

static const_string
ring_buffer_container_rename (container_t *const C, const_string name)
{
	debug_printf_function_trace("C=%p,name=%p", C, name);
	function_precondition ( C != NULL );
	debug_printf_trace("name=%s", name);
	return object_rename(C, name);
}

static size_t
ring_buffer_container_size (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	ring_buffer_t *const self_ring_buffer = upcast(ring_buffer_t,__class_abstract_Container,C);
	return self_ring_buffer->size;
}

#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
static size_t
ring_buffer_container_capacity (const container_t *const C)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
	return 0UL;
}
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
