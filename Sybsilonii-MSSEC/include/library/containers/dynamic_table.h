
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dynamic_table.h                                                                 **
 **  Description: Dynamic table is a dynamically resizable array data structure.                  **
 **               This dynamic table container is a concurrent non-blocking and wait-free data    **
 **               structure implementation and thus designed for simultaneous multithreaded       **
 **               environments as well as single threaded ones.                                   **
 **                                                                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Dynamic array is a growable array, resizable array and mutable array data structure that     **
 **  allows elements to be added or removed.                                                      **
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
**  Space         O(1)      O(1)
**  Search        O(n/2)    O(n)
**  Insert        O(n/2)    O(n)
**  Remove        O(1)      O(1)
**  Delete        O(1)      O(1)
**/

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_DYANMIC_TABLE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_DYANMIC_TABLE_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory_allocator.h>
#include <library/fixed_blocks_chain.h>
#include <library/container.h>
#include <compiler/optimizations.h>
#include <utilities/function_macros.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MACHINE_CACHE_LINE_SIZE
#define CACHE_LINE_SIZE CONFIG_MACHINE_CACHE_LINE_SIZE
#endif /* CONFIG_MACHINE_CACHE_LINE_SIZE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct dynamic_table dynamic_table_t;
typedef struct dynamic_table dynamic_table;

typedef struct dynamic_table {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const container_t _baseclass_;		/* dynamic_table : container (dynamic_table is a container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;		/* the memory allocator for the dynamic table */
	fixed_blocks_chain_t			*	B;		/* chained blocks of the dynamic_table and the topmost block */

} dynamic_table_t;

#define __lib_to_dynamic_table(_obj)		(upcast(dynamic_table_t,__class_DynamicTableContainer,(_obj)))
#define __object_is_dynamic_table(_obj)	(dynamic_cast(dynamic_table_t,__class_DynamicTableContainer,(_obj)) != NULL)

typedef struct __oca_dynamic_table_container_construction_arguments {
	__oca_container_construction_arguments_t	cca;
	size_t												size_hint;
} __oca_dynamic_table_container_construction_arguments_t;

/* ---------------------------------------------------------------------------------------------------- */
extern const container_t *const __class_DynamicTableContainer;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline dynamic_table* dynamic_table_allocate (const_string name, const memory_allocator_t* A, size_t size_hint);
static inline dynamic_table* dynamic_table_initialize (dynamic_table *const T, const_string name, const memory_allocator_t* A, size_t size_hint);

static inline void dynamic_table_delete (dynamic_table *const T);
static inline void dynamic_table_deinitialize (dynamic_table *const T);

static inline const_string dynamic_table_name (const dynamic_table *const T);
static inline size_t dynamic_table_capacity (const dynamic_table *const T);
static inline const_string dynamic_table_rename (dynamic_table *const T, const_string name);

static inline dynamic_table* dynamic_table_resize (dynamic_table *const T, size_t new_size);

static inline void* dynamic_table_get_element_at (const dynamic_table *const T, unsigned long index);
static inline void* dynamic_table_insert_element_at (dynamic_table *const T, unsigned long index, const void *const e);
static inline void* dynamic_table_remove_element_at (dynamic_table *const T, unsigned long index);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new dynamic table container for last-in first-out data access
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new dynamic table to create in the containers namespace
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 *                 @size_hint  - The expected number of elements to be stored.
 * Return        : The newly created dynamic table or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline dynamic_table*
dynamic_table_allocate (const_string name, const memory_allocator_t *const A, size_t size_hint)
{
	debug_printf_function_trace("name=%p,A=%p,size_hint=%lu", name, A, size_hint);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif
	}

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dynamic_table_container_construction_arguments_t dtcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.size_hint = size_hint,
	};

	return new (__class_DynamicTableContainer, A, &status, &dtcca);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : dynamic_table_initialize
 * Description   : Initialize a newly allocated dynamic_table and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new dynamic_table.
 ******************************************************************************************/

static inline dynamic_table*
dynamic_table_initialize (dynamic_table *const T, const_string name, const memory_allocator_t *const A, size_t size_hint)
{
	debug_printf_function_trace("T=%p,name=%p,A=%p,size_hint=%lu", T, name, A, size_hint);

	function_precondition ( T != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	if ( unlikely ( size_hint <= 0 ) ) {
#ifdef CACHE_LINE_SIZE
		size_hint = CACHE_LINE_SIZE / sizeof(void*);
#else
		size_hint = 1;
#endif
	}

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dynamic_table_container_construction_arguments_t dtcca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = A,
		},
		.size_hint = size_hint,
	};

	return init (T, __class_DynamicTableContainer, &status, &dtcca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_delete
 * Description   : Delete a dynamic table container and release associated resources
 * Parameters    : @T - The dynamic table to delete
 *******************************************************************************************************/

static inline void
dynamic_table_delete (dynamic_table *const T)
{
   debug_printf_function_trace("T=%p", T);
	delete(T);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_deinitialize
 * Description   : Undo ‘dynamic_table_initialize’.
 * Parameters    : @T - The dynamic table to delete
 *******************************************************************************************************/

static inline void
dynamic_table_deinitialize (dynamic_table *const T)
{
   debug_printf_function_trace("T=%p", T);
	deinit(T);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_static_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a statically allocated dynamic table object @T.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The dynamic table to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
dynamic_table_static_delete (dynamic_table *const T)
{
   debug_printf_function_trace("T=%p", T);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_get_element_at
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the element that is at the given index
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T     - The dynamic table whose element is requested
 *                 @index - The index of the element to return.
 * Return        : A pointer to the element that is at the requested index NULL if the given dynamic
 *                 table cannot be refered to at the given index.
 *******************************************************************************************************/

static inline void*
dynamic_table_get_element_at (const dynamic_table *const T, unsigned long index)
{
	debug_printf_function_trace("T=%p,index=%lu", T, index);

	function_precondition ( T != NULL );
	function_precondition ( T->B != NULL );
	function_precondition ( T->B->E != NULL );

	debug_printf_function_output_trace("T=%p,index=%lu", "T->B->E=%p,T->B->T=%p", T, index, T->B->E, T->B->T);
	assert ( T->B->E + index < T->B->T );
	debug_printf_function_output_trace("T=%p,index=%lu", "e=%p", T, index, T->B->E[index]);

	return (void *) T->B->E[index];
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_insert_element_at
 * -----------------------------------------------------------------------------------------------------
 * Description   : Place a given an element (pointer) at a given index.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T     - The dynamic table to put the element at.
 *                 @e     - A pointer to the element to put at @index.
 *                 @index - The index where the element is to be placed.
 * Return        : A pointer to the element that was inserted or NULL if the given dynamic table cannot
 *                 be resized to accommodate the new element.
 * -----------------------------------------------------------------------------------------------------
 *  Notes        : In favor of gradual table growth over potentially abrupt requests for large memory
 *                 chunks the dynamic table is only growing by a fixed factor (given as parameter at
 *                 the time of the dynamic table creation) with no concern for the given @index.  This
 *                 also prevents sudden unbounded dynamic growth when @index range is not constrained.
 *                 To resize the table to a specific size use the dynamic_table_resize(size>0) function.
 *******************************************************************************************************/

static inline void*
dynamic_table_insert_element_at (dynamic_table *const T, unsigned long index, const void *const e)
{
	debug_printf_function_trace("T=%p,index=%lu,e=%p", T, index, e);

	function_precondition ( T != NULL );
	function_precondition ( T->B != NULL );
	function_precondition ( T->B->E != NULL );

	debug_printf_function_output_trace("T=%p,e=%p,index=%lu", "T->B->E=%p,T->B->T=%p",
													T, e, index, T->B->E, T->B->T);

	function_precondition ( T->B->T >= T->B->E );

	if ( unlikely ( index >= (unsigned long)(T->B->T - T->B->E) ) ) {
		if ( unlikely ( dynamic_table_resize(T, 0) == NULL ) ) return NULL;
		assert ( index < (unsigned long)(T->B->T - T->B->E) );
	}

	debug_printf_function_output_trace("T=%p,e=%p,index=%lu", "e=%p",
													T, e, index, e);

	return (void *) (T->B->E[index] = e);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_remove_element_at
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove an element (pointer) at a given index.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T     - The dynamic table to put the element at.
 *                 @index - The index where the element is to be removed.
 * Return        : A pointer to the element that was inserted or NULL if the given dynamic table cannot
 *                 be resized to accommodate the new element.
 * -----------------------------------------------------------------------------------------------------
 *  Notes        : In favor of gradual table growth over potentially abrupt requests for large memory
 *                 chunks the dynamic table is only growing by a fixed factor (given as parameter at
 *                 the time of the dynamic table creation) with no concern for the given @index.  This
 *                 also prevents sudden unbounded dynamic growth when @index range is not constrained.
 *                 To resize the table to a specific size use the dynamic_table_resize(size>0) function.
 *******************************************************************************************************/

static inline void*
dynamic_table_remove_element_at (dynamic_table *const T, unsigned long index)
{
   debug_printf_function_trace("T=%p,index=%lu", T, index);

	function_precondition ( T != NULL );
	function_precondition ( T->B != NULL );
	function_precondition ( T->B->E != NULL );

	if ( unlikely ( index >= (unsigned long) (T->B->T - T->B->E) ) )
		return NULL;

	function_precondition ( T->B->T >= T->B->E );

   debug_printf_function_output_trace("T=%p,e=%p,index=%lu", "T->B->E=%p,T->B->T=%p",
													T, NULL, index, T->B->E, T->B->T);

	void *const e = (void *) T->B->E[index];
	T->B->E[index] = NULL; /* Remove the element */

	return e;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_table_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given dynamic table
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The dynamic table to delete
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given dynamic table
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed)
 *******************************************************************************************************/

static inline const_string
dynamic_table_name (const dynamic_table *const T)
{
	debug_printf_function_trace("T=%p", T);
	function_precondition ( T != NULL );
	const object_t *const dynamic_table_object = static_cast(object_t*,T);
	return object_name(dynamic_table_object);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : dynamic_table_capacity
 * ----------------------------------------------------------------------------------------
 * Description   : Return the number of slots (table rows) that the given table contains.
 * ----------------------------------------------------------------------------------------
 * Notes         :
 ******************************************************************************************/

static inline size_t
dynamic_table_capacity (const dynamic_table *const T)
{
	debug_printf_function_trace("T=%p", T);

	function_precondition ( T != NULL );
	function_precondition ( T->B != NULL );
	function_postcondition ( T->B->T - T->B->E > 0 );

	return T->B->T - T->B->E;
}

/*******************************************************************************************************
 * Function Name : dynamic_table_rename
 * -----------------------------------------------------------------------------------------------------
 * Description   : Rename the given dynamic table
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @T - The dynamic table whose name is to be changed.
 * Return        : A pointer to the new name character string
 *                 NULL if the there is no sufficient memory
 *******************************************************************************************************/

static inline const_string
dynamic_table_rename (dynamic_table *const T, const_string name)
{
	debug_printf_function_trace("T=%p,name=%p", T, name);

	function_precondition ( T != NULL );
	function_precondition ( name != NULL && *name != '\0' );

	object *const dynamic_table_object = static_cast(object*,T);
	return object_rename(dynamic_table_object, name);
}

/* _____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : dynamic_table_resize
 * ----------------------------------------------------------------------------------------------
 * Description   : Resize a given dynamic_table according to the dynamic_table's configuration.
 * ----------------------------------------------------------------------------------------------
 * Parameters    : @T        - The dynamic table to resize.
 *                 @new_size - Set to zero to increase by the grow factor or to the required
 *                             size in units of number of elements (not bytes.)
 * ----------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory to resize the dynamic table.
 ************************************************************************************************/

static inline dynamic_table*
dynamic_table_resize (dynamic_table *const T, size_t new_size)
{
	debug_printf_function_trace("T=%p", T);

	function_precondition ( T != NULL );
	function_precondition ( T->A != NULL );
	function_precondition ( T->B != NULL );

	register const size_t B_size = T->B->T - T->B->E;

	assert ( B_size > 0 );

	const unsigned int grow_size = (B_size * 3) / 2 + 1;
	fixed_blocks_chain_t *const new_block = reallocate_fixed_blocks_chain(T->B, (new_size == 0) ? grow_size : new_size);

	if ( unlikely ( new_block == NULL ) )
		return NULL;

	debug_printf_trace("resized the table @%p to %lu elements (%lu bytes) from %lu (%lu bytes).",
							  T, new_block->T - new_block->E, (new_block->T - new_block->E) * sizeof(new_block->E[0]),
							B_size, B_size * sizeof(new_block->E[0]));

	T->B = new_block;

	return T;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_DYANMIC_TABLE_H__ */
