
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    type_trait.h                                                                    **
 **  Description: This is the type descriptor structure definition for supporting object-oriented **
 **               programming in ANSI-C in runtime.                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conform to the ISO/IEC 9899:2024 (C23) and ANSI C standard.            **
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
#if !defined ( __SYBSILONII_TYPE_TRAIT_H__ )
#define __SYBSILONII_TYPE_TRAIT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <string.h>
#include <stdarg.h>
#include <library/list.h>
#include <runtime-type-system/type_descriptor.h>
#include <memory-management/mm_memory_allocator.h>
#include <atomics/atomic_compare_exchange.h>
#include <atomics/atomic_pointer_primitives.h>
#include <synchronization/memory_barriers.h>
#include <utilities/function_macros.h>
#include <compiler/optimizations.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct type_trait - type trait
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: This is the superclass of all abstacted types defined in Sybsilonii.  It acts as both a recipe for
 * object instantiation and mechanism to identify and query objects during runtime.
 * PARAMETERS:
 * @next_trait:   The next trait in the chain (or the end of the list in case of NULL).
 * @prev_trait:   The previous trait in the chain (or the head of the chain in case of NULL).
 * @add_trait:    Add a trait into a type instance .
 * @remove_Trait: Remove a trait from a type instance.
 *
 */

typedef void * (*const __trait_ft_t) (void *const);

typedef struct type_trait {
	unsigned long					trait_key;
	size_t							trait_size;
	list_entry_t(type_trait)	trait_entry;
	unsigned char					trait_data [];
} type_trait_t;

#define __type_trait_of(_instancep, _member)	structof((_instancep), (_member), typeof(_instancep))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline type_trait_t * __type_trait_allocate (const void* trait, size_t size, unsigned long key, const memory_allocator_t* A);
static inline type_trait_t * __type_trait_add_trait (void* type, type_trait_t* trait);
static inline type_trait_t * __type_trait_remove_trait (void* type, type_trait_t* trait);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __type_trait_allocate
 * Description   : Allocate a trait instance.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @trait_data - The trait's data to be associated with the type trait object.
 *                 @size       - The size in bytes of the trait pointed to by @trait.
 *                 @A          - The memory allocator to use for the allocation.
 * Return        : On success the return is a new trait, otherwise _MkError(__sys_Status_ERROR_OutOfMemory)
 *******************************************************************************************************/

static inline type_trait_t *
__type_trait_allocate (const void* trait, const size_t size, unsigned long key, const memory_allocator_t *const A)
{
	function_precondition ( trait != NULL );
	function_precondition ( size > 0 );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	type_trait_t *const traitp = A->allocate(A, size + sizeof(*traitp));

	if ( unlikely ( traitp == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	traitp->trait_key = key;
	memcpy(traitp->trait_data, trait, traitp->trait_size = size);

	return traitp;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __type_trait_add_trait
 * Description   : Add a trait to an instance of a type (e.g. object)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @type  - Type instance (type_descriptor_t) to which the trait will be added.
 *                 @trait - The pointer to the trait to add.
 * Return        : On success the return is @trait, otherwise _MkError(__sys_Status_ERROR_XXXXX)
 *******************************************************************************************************/

static inline type_trait_t *
__type_trait_add_trait (void* type, type_trait_t* trait)
{
	function_precondition ( type != NULL );
	function_precondition ( trait != NULL );

	type_descriptor_t *const type_desc = type;
	list_append(&type_desc->traits, trait, trait_entry);

	function_postcondition ( trait != NULL );

	return trait;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __type_trait_remove_trait
 * Description   : Remove a trait from an instance of a type (e.g. object)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @type  - The type instance (type_descriptor_t) from which to remove the trait.
 *               : @trait - The trait to remove.
 * Return        : On success the return is @trait, otherwise _MkError(__sys_Status_ERROR_XXXXX)
 *******************************************************************************************************/

static inline type_trait_t *
__type_trait_remove_trait (void* type, type_trait_t* trait)
{
	function_precondition ( type != NULL );
	function_precondition ( trait != NULL );

	type_descriptor_t *const type_desc = type;
	list_remove(&type_desc->traits, trait, trait_entry);

	return trait;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TYPE_TRAIT_H__ */
