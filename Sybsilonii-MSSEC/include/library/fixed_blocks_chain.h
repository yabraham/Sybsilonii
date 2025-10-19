
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    fixed_blocks_chain.h                                                            **
 **  Description: Data structure of blocks of fixed length linked together to form an arbitrarily **
 **               sized chain.                                                                    **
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
#if !defined ( __SYBSILONII_SYS_LIBRARY_FIXED_BLOCKS_CHAIN_H__ )
#define __SYBSILONII_SYS_LIBRARY_FIXED_BLOCKS_CHAIN_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <atomic.h>
#include <utilities/function_macros.h>
#include <memory-management/mm_memory_allocator.h>
#include <compiler/optimizations.h>
#include <assertion.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct fixed_blocks_chain fixed_blocks_chain_t;

typedef struct fixed_blocks_chain {
	const void								**	E, ** T;	/* table of elements in the block */
	atomic_type(fixed_blocks_chain_t	*)	CB, PB;	/* chained (next and previous) block references */
	const memory_allocator_t			*	A;			/* the memory allocator for the chained block */
} fixed_blocks_chain_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline fixed_blocks_chain_t* allocate_fixed_blocks_chain (const memory_allocator_t* A, size_t size);
static inline fixed_blocks_chain_t* reallocate_fixed_blocks_chain (fixed_blocks_chain_t *const blocks_chain, size_t new_size);
static inline fixed_blocks_chain_t* init_fixed_blocks_chain (fixed_blocks_chain_t *const B, const memory_allocator_t* A, size_t size);
static inline void delete_fixed_blocks_chain (fixed_blocks_chain_t *const B);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : allocate_fixed_blocks_chain
 * Description   : Create a new fixed blocks chain and reserve required resources.
 * Notes         : Return NULL if not there is not enough memory for allocation
 ******************************************************************************************/

static inline fixed_blocks_chain_t*
allocate_fixed_blocks_chain (const memory_allocator_t *const A, size_t size)
{
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( size > 0 );

	fixed_blocks_chain_t *const B = A->allocate(A, sizeof(*B));

	if ( unlikely ( B == NULL ) )
		return NULL;

	if ( unlikely ( init_fixed_blocks_chain(B, A, size) == NULL ) ) {
		A->free(A, B);
		return NULL;
	}

	return B;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : delete_fixed_blocks_chain
 * Description   : Delete a fixed blocks chain and release associated resources.
 ******************************************************************************************/

static inline void
delete_fixed_blocks_chain (fixed_blocks_chain_t *const B)
{
	if ( unlikely ( B == NULL ) )
		return;

	function_precondition ( B->A != NULL );
	function_precondition ( B->A->free != NULL );

	const memory_allocator_t *const A = B->A;
	fixed_blocks_chain_t* pointer;

	A->free(A, B->E), B->T = B->E = NULL;

	if ( (pointer = atomic_pointer_read(&B->PB)) != NULL ) do {
		/* Previous block's chained (next) pointer to point to this block's (B) next block. */
		atomic_pointer_write(&pointer->CB, atomic_pointer_read(&B->CB));
	} while ( (pointer != atomic_pointer_read(&B->PB)) ? pointer = atomic_pointer_read(&B->PB), 1 : 0 );

	if ( (pointer = atomic_pointer_read(&B->CB)) != NULL ) do {
		/* Next (chained) block's previous pointer to point to this block's (B) previous block. */
		atomic_pointer_write(&pointer->PB, atomic_pointer_read(&B->PB));
	} while ( (pointer != atomic_pointer_read(&B->CB)) ? pointer = atomic_pointer_read(&B->CB), 1 : 0 );

	atomic_pointer_write(&B->PB, NULL);
	atomic_pointer_write(&B->CB, NULL);

	B->A = NULL;

	A->free(A, B);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : init_fixed_blocks_chain
 * Description   : Initialize a newly allocated fixed blocks chain to standard values and
 *                 acquire memory for the first elements block.
 * Notes         : Return NULL if there is not enough memory for the first elements block
 ******************************************************************************************/

static inline fixed_blocks_chain_t*
init_fixed_blocks_chain (fixed_blocks_chain_t *const B, const memory_allocator_t *const A, size_t size)
{
	function_precondition ( B != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( size > 0 );

	const void ** const E = A->allocate(A, size * sizeof(*E));

	if ( unlikely ( E == NULL ) )
		return NULL;

	B->E = E;
	B->T = E + size;
	B->A = A;

	atomic_pointer_write(&B->PB, NULL);
	atomic_pointer_write(&B->CB, NULL);

	function_postcondition ( (size_t)(B->T - B->E) == size );

	return B;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : reallocate_fixed_blocks_chain
 * Description   : Allocate a new memory for a given block and potentionally relocate it
 *                 to the new memory area.
 * Notes         : Return NULL if there is not enough memory for the memory allocation.
 ******************************************************************************************/

static inline fixed_blocks_chain_t*
reallocate_fixed_blocks_chain (fixed_blocks_chain_t *const B, size_t new_size)
{
	function_precondition ( B != NULL );
	function_precondition ( B->E != NULL );
	function_precondition ( B->A != NULL );
	function_precondition ( B->A->reallocate != NULL );
	function_precondition ( new_size > 0 );

	const void ** const E = B->A->reallocate(B->A, B->E, new_size * sizeof(*E));

	if ( unlikely ( E == NULL ) )
		return NULL;

	B->E = E;
	B->T = E + new_size;

	atomic_pointer_write(&B->PB, NULL);
	atomic_pointer_write(&B->CB, NULL);

	function_postcondition ( (size_t)(B->T - B->E) == new_size );

	return B;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_LIBRARY_FIXED_BLOCKS_CHAIN_H__ */
