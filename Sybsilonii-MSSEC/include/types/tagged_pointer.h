
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tagged_pointer.h                                                                **
 **  Description: Implementation of a tagged pointer.                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Tagged pointer is a special pointer that encodes a machine pointer (address reference) as    **
 **  well as extra information comprise a few bits within the same machine word called a tag      **
 **  taking advantage of pointer alignment required by hardware (for either functionality or per- **
 **  formance reasons.)  The zero bits as per the alignment are used to encode that extra inform- **
 **  ation (the `tag'.)                                                                           **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYSTEM_TYPES_TAGGED_POINTER_H__ )
#define __SYBSILONII_SYSTEM_TYPES_TAGGED_POINTER_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <utilities/alignment.h>
#include <debugging/function_invariants.h>
#include <compiler/stdkeywords.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef union tagged_pointer {
	void				*	pointer;
	unsigned long		word;
} tagged_pointer_t;

#define tag_pointer_type_align(type,alignment) 		\
	union {														\
		alignas(alignment) type*			pointer;		\
		alignas(alignment) unsigned long	word;			\
	}

#define tag_pointer_type(type)	 	\
	union {									\
		type*				pointer;			\
		unsigned long	word;				\
	}

#define taggedptr_nullptr	{ .pointer = NULL }
#define taggedptr_initializer(p)	{ .pointer = (p) }

static inline void	taggedptr_init (void* p);
static inline void	taggedptr_initref (void* p, void* ref);
static inline void*	taggedptr_tag_pointer (void* p, int tag);
static inline void*	taggedptr_get_pointer (const void* p);
static inline void*	taggedptr_set_pointer (void* p, void* ptr);
static inline int		taggedptr_get_tag (const void* p);
static inline bool	taggedptr_is_tagged (const void* p);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_init
 * Description   : Initialize a tagged pointer.
 *******************************************************************************************************/

static inline void taggedptr_init (void *const p)
{
	function_precondition ( p != NULL );
	tagged_pointer_t *const tp = p;
	tp->pointer = NULL;
}

static inline void taggedptr_initref (void *const p, void *const ref)
{
	function_precondition ( p != NULL );
	function_precondition ( is_pointer_aligned_to(ref, alignof(void*)) );
	tagged_pointer_t *const tp = p;
	tp->pointer = ref;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_get_pointer
 * Description   : Return the machine pointer part of a tagged pointer.
 *******************************************************************************************************/

static inline void* taggedptr_get_pointer (const void* p)
{
	function_precondition ( p != NULL );

	const tagged_pointer_t *const tp = p;
	const unsigned long mask = ~(alignof(void*) - 1);

	return (void*) (tp->word & mask);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_set_pointer
 * Description   : Assign an address (pointer) to a tagged pointer.
 *******************************************************************************************************/

static inline void* taggedptr_set_pointer (void *const p, void *const ptr)
{
	function_precondition ( p != NULL );
	function_precondition ( is_pointer_aligned_to(ptr, alignof(void*)) );

	tagged_pointer_t *const tp = p;
	tp->pointer = ptr;

	return tp->pointer;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_get_tag
 * Description   : Return the tag part of a tagged pointer.
 *******************************************************************************************************/

static inline int taggedptr_get_tag (const void* p)
{
	function_precondition ( p != NULL );

	const tagged_pointer_t *const tp = p;
	const unsigned long mask = alignof(void*) - 1;

	return tp->word & mask;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_tag_pointer
 * Description   : Create a tagged pointer.
 *******************************************************************************************************/

static inline void* taggedptr_tag_pointer (void* p, int tag)
{
	function_precondition ( p != NULL );

	tagged_pointer_t *const tp = p;
	const unsigned long mask = alignof(void*) - 1;

	tp->word |= tag & mask;

	return tp->pointer;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_clear_tag
 * Description   : Reset the tag part of a tagged pointer to 0.
 *******************************************************************************************************/

static inline void* taggedptr_clear_tag (void* p)
{
	function_precondition ( p != NULL );

	tagged_pointer_t *const tp = p;
	const unsigned long mask = alignof(void*) - 1;

	tp->word &= ~mask;

	return tp->pointer;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : taggedptr_is_tagged
 * Description   : Check whether a tagged pointer is tagged (true) or not (false).
 *******************************************************************************************************/

static inline bool taggedptr_is_tagged (const void* p)
{
	function_precondition ( p != NULL );

	const tagged_pointer_t *const tp = p;
	const unsigned long mask = alignof(void*) - 1;

	return (tp->word & mask) != 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_TYPES_TAGGED_POINTER_H__ */
