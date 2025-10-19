
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    library/algorithms/binary_search.c                                              **
 **  Description: This is the implementation of binary search algorithm for single matching key   **
 **               and range of matching keys.                                                     **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/algorithms/binary_search.h>
#include <compiler/optimizations.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : binary_search
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Search an ordered array for a specific element by dividing the array into two subarrays
 *                 and then repeatedly dividing the subarrays into two until the element is either found or
 *                 no more elements are left in which case the element is missing.
 * ------------------------------------------------------------------------------------------------------------
 * Parameters    : @Key          - The key to search for in the array @Elements.
 *                 @Elements     - Pointer to the array of @nr_elements_@size-d elements to search the key in.
 *                 @nr_elements  - The number of elements in the array @Elements.
 *                 @element_size - The size of each element in the array @Elements.
 *                 @compare_fn   - The comparator function used to compare the elements in a pursue to find
 *                                 the required element (@Key).
 *                 @compare_fn_param - A parameter to pass to the @compare function when called.
 * ------------------------------------------------------------------------------------------------------------
 * Return        : Pointer to the element that match the key @Key or NULL if no element found.
 **************************************************************************************************************/

extern void*
binary_search (const void *const Key, const void *const Elements, size_t nr_elements, size_t element_size,
					register int (*compare_fn)(const void*, const void*, void*), void *compare_fn_param)
{
	debug_printf_function_trace("Key=%p,Elements=%p,nr_elements=%zu,element_size=%zu,compare_fn=%p,compare_fn_param=%p",
		Key, Elements, nr_elements, element_size, compare_fn, compare_fn_param);

	function_precondition ( Key != NULL );
	function_precondition ( Elements != NULL );
	function_precondition ( compare_fn != NULL );
	function_precondition ( element_size > 0 );

	const char *const byte_E = Elements;

	register unsigned long left_i		= 0;
	register unsigned long right_i	= nr_elements;

	while ( right_i > left_i ) {

		register const unsigned long	middle_i	= left_i + ((right_i - left_i) >> 1);
		const void *const					e			= byte_E + middle_i * element_size;

		const int result = compare_fn(Key, e, compare_fn_param);

		if ( result < 0 )
			right_i = middle_i;
		else if ( result > 0 )
			left_i = middle_i + 1;
		else {
			function_postcondition ( e != NULL );
			function_postcondition ( (char *) e >= byte_E && (char *) e < (byte_E + nr_elements * element_size) );
			return (char *) e;
		}
	}

	return NULL;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : binary_search_range
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Search an ordered array for a specific element by dividing the array into two subarrays
 *                 and then repeatedly dividing the subarrays into two until the element is either found or
 *                 no more elements are left in which case the element is missing.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @Key          - The key to search for in the array @Elements.
 *                 @Elements     - Pointer to the array of @nr_elements @size-d elements to search the key in.
 *                 @nr_elements  - The number of elements in the array pointed by @Elements.
 *                 @element_size - The size of each element in the array @Elements.
 *                 @compare_fn   - The comparator function used to compare the elements in a pursue to find
 *                                 the required element (@Key).
 *                 @compare_fn_param - A parameter to pass to the @compare function when called.
 * -----------------------------------------------------------------------------------------------------------
 * Return        : @out_found_range - The range [start:end] of all the elements matching the key @Key or NULL
 *                 if no element found.
 *                 A pointer to the first element to match or NULL if no element found.
 *************************************************************************************************************/

extern void*
binary_search_range (const void *const Key, const void *const Elements, size_t nr_elements, size_t element_size,
							range_t *const out_found_range, register int (*compare_fn)(const void*, const void*, void*),
							void *compare_fn_param)
{
	debug_printf_function_trace("Key=%p,Elements=%p,nr_Elements=%zu,Element_size=%zu,out_found_range=%p,compare_fn=%p,compare_fn_param=%p",
		Key, Elements, nr_elements, element_size, out_found_range, compare_fn, compare_fn_param);

	function_precondition ( Key != NULL );
	function_precondition ( Elements != NULL );
	function_precondition ( compare_fn != NULL );
	function_precondition ( element_size > 0 );
	function_precondition ( out_found_range != NULL );

	const void *const end_E	= (char *) Elements + nr_elements * element_size;
	const void *const e		= binary_search(Key, Elements, nr_elements, element_size, compare_fn, compare_fn_param);

	if ( e == NULL || e == end_E )
		return NULL;

	out_found_range->base_p	= e;
	out_found_range->end_p	= e;

	while ( out_found_range->base_p > Elements && compare_fn(Key, (char *) out_found_range->base_p - element_size, compare_fn_param) == 0 )
		out_found_range->base_p = (char *) out_found_range->base_p - element_size;

	while ( out_found_range->end_p < end_E && compare_fn(Key, (char *) out_found_range->end_p + element_size, compare_fn_param) == 0 )
		out_found_range->end_p = (char *) out_found_range->end_p + element_size;

	function_postcondition ( e != NULL );
	function_postcondition ( (char *) e >= (char *) Elements && (char *) e < ((char *) Elements + nr_elements * element_size) );
	function_postcondition ( (char *) out_found_range->base_p >= (char *) Elements
									 && (char *) out_found_range->base_p < ((char *) Elements + nr_elements * element_size) );
	function_postcondition ( (char *) out_found_range->end_p >= (char *) Elements
									 && (char *) out_found_range->end_p < ((char *) Elements + nr_elements * element_size) );

	return (void *) e;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
