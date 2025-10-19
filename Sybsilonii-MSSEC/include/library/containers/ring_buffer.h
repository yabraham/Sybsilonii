
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ring_buffer.h                                                                   **
 **  Description: The ring buffer container for a cyclic fixed-size buffer (aka circular-buffer)  **
 **               FIFO data access that never overflow nor underflow (actually it wraps back to   **
 **               the initial index upon overflow or the maximum index upon underflow and thus    **
 **               overwrites older elements.)                                                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  A ring buffer, also konwn as circular queue, cyclic buffer or circular buffer is a data      **
 **  structure that uses a single, fixed-size buffer as if it were connected end-to-end.          **
 **  This structure lends itself easily to buffering data streams.                                **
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

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_CIRCULAR_BUFFER_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_CIRCULAR_BUFFER_H__ __FILE__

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

typedef struct ring_buffer {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;									/* ring_buffer : container (ring_buffer is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;									/* the memory allocator for the ring_buffer */
	fixed_blocks_chain_t			*	B;									/* chained blocks of the ring_buffer and pointer to the tail block */
	const void						**	HeadESlot, ** TailESlot;	/* block slots where the head and tail of the ring_buffer are located */
	size_t								size;								/* the total number of elements in the ring_buffer */

} ring_buffer_t;

#define __lib_to_ring_buffer_container(_obj)		(upcast(ring_buffer_t,__class_RingBufferContainer,(_obj)))
#define __object_is_ring_buffer_container(_obj)	(dynamic_cast(ring_buffer_t,__class_RingBufferContainer,(_obj)) != NULL)

typedef struct __oca_ring_buffer_container_construction_arguments {
	__oca_container_construction_arguments_t	cca;
												 size_t	ring_size;
} __oca_ring_buffer_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_RingBufferContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new ring buffer container for first-in first-out data access.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new ring buffer to create in the containers namespace
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 *                 @size       - The number of elements that is possible to store in the ring buffer.
 * Return        : The newly created ring buffer or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline ring_buffer_t*
ring_buffer_allocate (const_string name, const memory_allocator_t* A, size_t size, void* parent)
{
	debug_printf_function_trace("name=%p,A=%p,size=%lu,parent=%p", name, A, size, parent);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	if ( unlikely ( size <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size = CACHE_LINE_SIZE / sizeof(void*);
#else
		size = 1;
#endif
	}

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_ring_buffer_container_construction_arguments_t rbcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.ring_size = size,
	};

	return new (__class_RingBufferContainer, A, &status, &rbcca);
}

static inline ring_buffer_t*
ring_buffer_initialize (ring_buffer_t* ring_buffer, const_string name, const memory_allocator_t* A,
								size_t size, void* parent)
{
	debug_printf_function_trace("ring_buffer=%p,name=%p,A=%p,size=%u,parent=%p", ring_buffer, name, A, size, parent);

	function_precondition ( ring_buffer != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_ring_buffer_container_construction_arguments_t rbcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.ring_size = size,
	};

	return init (ring_buffer, __class_RingBufferContainer, &status, &rbcca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a ring buffer container and release associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer to delete
 * Return        : None.
 *******************************************************************************************************/

static inline void
ring_buffer_delete (ring_buffer_t* R)
{
	debug_printf_function_trace("R=%p", (void*)R);
	object_delete(R);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_is_empty / ring_buffer_is_full
 * -----------------------------------------------------------------------------------------------------
 * Description   : Check whether or not the given ring buffer has any member (empty) or whether it
 *                 has elements to its full extent (full).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ring_buffer - The ring buffer to check for emptiness or fullness
 * Return        : true  - The ring buffer has no member / is full
 *                 false - The ring buffer has at least one member / has some space left
 *******************************************************************************************************/

extern bool ring_buffer_is_empty (const ring_buffer_t* R);
extern bool ring_buffer_is_full (const ring_buffer_t* R);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_head / ring_buffer_tail
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is at the head / tail of the given ring buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer whose head / tail element is requested
 * Return        : A pointer to the element at the head / tail of the given ring buffer.
 *                 NULL if the ring buffer is empty.
 *******************************************************************************************************/

extern const void* ring_buffer_head (const ring_buffer_t* R);
extern const void* ring_buffer_tail (const ring_buffer_t* R);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_insert
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element at the current write pointer of the ring buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer to push the new element to.
 *                 @E - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern const void* ring_buffer_insert (ring_buffer_t* R, const void* e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_insert_overwrite
 * -----------------------------------------------------------------------------------------------------
 * Description   : Insert a new element at the current write pointer of the ring buffer overwriting
 *                 old elements if the ring @R is full.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer to push the new element to.
 *                 @E - The new element to push.
 * Return        : The pushed element @E on success or NULL on error
 *******************************************************************************************************/

extern const void* ring_buffer_insert_overwrite (ring_buffer_t* R, const void* e);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_remove
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove the element that is at the current reader pointer of the given ring buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer to remove the top element from.
 * Return        : The element that was on the top of the given ring buffer.
 *                 NULL in case the given ring buffer is empty
 *******************************************************************************************************/

extern const void* ring_buffer_remove (ring_buffer_t* R);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macros Name : for_each_ring_buffer_removed_element
 * Description : Remove elements from the given ring buffer in succession advancing to the next
 *               element on each iteration.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @Q - The ring buffer to iterate over.
 * Output      : None.
 *******************************************************************************************************/

#define for_each_ring_buffer_removed_element(R, It) \
	for ( (It) = ring_buffer_remove(R); (It) != NULL; (It) = ring_buffer_remove(R) )

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given ring buffer
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer to delete
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given ring buffer.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

static inline const_string
ring_buffer_name (const ring_buffer_t* R)
{
	debug_printf_function_trace("R=%p", (void*)R);
	function_precondition ( R != NULL );
	const object_t *const ring_buffer_object = static_cast(object_t*,R);
	return object_name(ring_buffer_object);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given ring buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
ring_buffer_rename (ring_buffer_t* R, const_string name)
{
	debug_printf_function_trace("R=%p,name=%p", (void*)R, name);

	function_precondition ( R != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const ring_buffer_object = static_cast(object*,R);

	return object_rename(ring_buffer_object, name);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ring_buffer_flush
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all elements of the given ring buffer and release their associated resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer whose elements are to be completely removed
 * Return        : None.
 *******************************************************************************************************/

extern void ring_buffer_flush (ring_buffer_t* R);

/*******************************************************************************************************
 * Function Name : ring_buffer_size
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the number of elements / free slots in the given ring buffer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @R - The ring buffer whose number of elements is requested
 * Return        : The number of elements in the given ring buffer.
 *******************************************************************************************************/

extern size_t ring_buffer_size (const ring_buffer_t* R);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_CIRCULAR_BUFFER_H__ */

