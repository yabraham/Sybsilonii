
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memalloc_aligned.h                                                              **
 **  Description: Enforce an aligned memory allocation using any allocator.                       **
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

#if !defined ( __SYBSILONII_SYS_LIBRARY_MEMALLOC_ALIGNED_H__ )
#define __SYBSILONII_SYS_LIBRARY_MEMALLOC_ALIGNED_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <compiler/optimizations.h>
#include <types.h>
#include <assertion.h>
#include <memory_allocator.h>
#include <debugging.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

static inline void*	memallocate				(size_t size, const memory_allocator_t* A);
static inline void	memfree					(void* p, const memory_allocator_t* A);
static inline void*	memallocate_aligned	(size_t size, unsigned long alignment, const memory_allocator_t* A);
static inline void	memfree_aligned		(void* p, const memory_allocator_t* A);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate memory area using the memory allocator @A.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size      - The required size of the memory.
 *                 @A         - The memory allocator to use to satisfy the memory request.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

static inline void*
memallocate (size_t size, const memory_allocator_t *const A)
{
	debug_printf_function_trace("size=%zu,allocator=%p", size, A);

	function_precondition ( size > 0 );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	return A->allocate(A, size);
}


/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : memfree
 * -------------------------------------------------------------------------------------------------------
 * Description   : Release the memory area previously allocated with memalloc @A back to the system.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @p - The reference (pointer) to the memory area to free that was previously returned
 *                      by memallocate_aligned().
 *                 @A - The memory allocator to use to free the memory.
 * Return        : None.
 *********************************************************************************************************/

static inline void
memfree (void* p, const memory_allocator_t *const A)
{
	debug_printf_function_trace("p=%p,allocator=%p", p, A);
	if ( p == NULL ) return;
	function_precondition ( A != NULL );
	function_precondition ( A->free != NULL );
	A->free(A, p);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : memallocate_aligned
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate memory area that is at least as aligned as requested with @alignment using
 *                 the memory allocator @A.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size      - The required size of the memory.
 *                 @alignment - The required alignment of the memory area.
 *                 @A         - The memory allocator to use to satisfy the memory request.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

static inline void*
memallocate_aligned (size_t size, unsigned long alignment, const memory_allocator_t *const A)
{
	debug_printf_function_trace("size=%zu,alignment=%lu,allocator=%p", size, alignment, A);

	function_precondition ( size > 0 );
	function_precondition ( alignment > 0 );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	function_precondition ( !__check_for_addition_overflow(size, sizeof(void*)) );
	function_precondition ( !__check_for_addition_overflow(size + sizeof(void*), alignment) );

	char *const ptr = A->allocate(A, size + sizeof(void*) + alignment - 1);

	if ( unlikely ( ptr == NULL ) )
		return NULL;

	char *p = (char*) (((unsigned long)((char*)ptr + sizeof(void*) + alignment - 1ULL)) & (~(alignment - 1ULL)));
	*((char**)p - 1) = ptr;

	return p;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : memfree_aligned
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Release the memory area previously allocated with memallocate_aligned back to the system.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @p - The reference (pointer) to the memory area to free that was previously returned
 *                      by memalloc_aligned().
 *                 @A - The memory allocator to use to free the memory.
 * Return        : None.
 ************************************************************************************************************/

static inline void
memfree_aligned (void* p, const memory_allocator_t *const A)
{
	debug_printf_function_trace("p=%p,allocator=%p", p, A);
	if ( p == NULL ) return;
	function_precondition ( A != NULL );
	function_precondition ( A->free != NULL );
	A->free(A, *((void**)p - 1));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_LIBRARY_MEMALLOC_ALIGNED_H__ */
