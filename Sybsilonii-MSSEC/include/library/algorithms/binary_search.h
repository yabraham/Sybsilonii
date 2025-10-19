
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    binary_search.h                                                                 **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_LIBRARY_BINARY_SEARCH_H__ )
#define __SYBSILONII_LIBRARY_BINARY_SEARCH_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <compiler/optimizations.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <types.h>

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : binary_search
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Search an ordered array for a specific element by dividing the array into two
 *                 subarrays and then repeatedly dividing the subarrays into two until the element is
 *                 either found or no more elements are left in which case the element is missing.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @Key          - The key to search for in the array @Elements.
 *                 @Elements     - The array of @nr_elements @size-d elements to search the key in.
 *                 @nr_elements  - The number of elements in the array @Elements.
 *                 @element_size - The size of each element in the array @Elements.
 *                 @compare_fn   - The comparator function used to compare the elements in a pursue to find
 *                                 the required element (@Key).
 *                 @compare_fn_param - A parameter to pass to the @compare function when called.
 * Return        : Pointer to the element that match the key @Key or NULL if no element found.
 ************************************************************************************************************/

extern void*
binary_search (const void *const Key, const void *const Elements, size_t nr_elements, size_t element_size,
					int (*compare_fn)(const void* key, const void* element, void* param), void *compare_fn_param);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : binary_search_range
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Search an ordered array for a specific element by dividing the array into two
 *                 subarrays and then repeatedly dividing the subarrays into two until the element is
 *                 either found or no more elements are left in which case the element is missing.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @Key          - The key to search for in the array @Elements.
 *                 @Elements     - Pointer to the array of @nr_elements @size-d elements to search the key in.
 *                 @nr_elements  - The number of elements in the array @Elements.
 *                 @element_size - The size of each element in the array @Elements.
 *                 @compare_fn   - The comparator function used to compare the elements in a pursue to find
 *                                 the required element (@K).
 *                 @compare_fn_param - A parameter to pass to the @compare function when called.
 * Return        : @out_found_range - The range [start:end] of all the elements matching the key @Key or NULL
 *                 if no element found.
 *                 A pointer to the first element to match or NULL if no element found.
 ***************************************************************************************************************/

extern void*
binary_search_range (const void *const Key, const void *const Elements, size_t nr_elements, size_t element_size,
							range_t *const out_found_range, int (*compare_fn)(const void* key, const void* element, void* param),
							void *compare_fn_param);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_BINARY_SEARCH_H__ */
