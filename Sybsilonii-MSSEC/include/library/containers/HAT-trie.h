
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    HAT-trie.c                                                                      **
 **  Description: Implementation of HAT trie with associated data and bi-directional cursors.     **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The HAT-Trie is a type of radix trie that uses array nodes to collect individual key and va- **
 **  lue pairs under radix nodes and hash buckets into an associative array.                      **
 **  The HAT-trie, a cache-conscious trie-based data structure is formed by carefully combining   **
 **  existing components. The HAT-trie is very efficient trie-based data structure for managing   **
 **  variable-length strings in-memory while maintaining sort order.                              **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  (Based on the implementation by Karl Malbrain, malbrain@yahoo.com and adapted from the ideas **
 **  of Douglas Baskins of HP and Dr. Askitis.)                                                   **
 **  The ASKITIS benchmarking option was implemented with assistance from Dr. Nikolas Askitis     **
 **  (www.naskitis.com).                                                                          **
 **  The design paper "HAT-trie: a cache-conscious trie-based data structure for strings" by      **
 **  Nikolas Askitis and Ranjan Sinha, 2005, January 2007.                                        **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*
 *	Copyright © Author Karl Malbrain, malbrain@yahoo.com
 * Copyright © 2020-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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
 *  Complexity /  Average   Worst case
 * ---------------------------------------------------------
 *  Space         O(n)      O(n)
 *  Search        O(log n)  O(log n)
 *  Insert        O(log n)  O(log n)
 *  Remove        O(log n)  O(log n)
 *  Delete        O(log n)  O(log n)
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_LIBRARY_CONTAINER_HAT_TRIE_H__ )
#define __SYBSILONII_LIBRARY_CONTAINER_HAT_TRIE_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory_allocator.h>
#include <library/associative_container.h>
#include <utilities/function_macros.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef unsigned long HAT_Trie_slot_t;
typedef struct HAT_Trie_seg HAT_Trie_seg_t;

typedef struct HAT_Trie_sort {
	unsigned char	*	key;		/* pointer to key string */
	void				*	slot;		/* user data area */
} HAT_Trie_sort_t;

typedef struct _HAT_Trie_internal _HAT_Trie_internal_t;

typedef struct HAT_Trie {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const associative_container_t _baseclass_;	/* HAT_Trie : associative_container (HAT_Trie is an associative container) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	_HAT_Trie_internal_t	*	Trie;

} HAT_Trie_t;

#define __lib_to_hat_trie(_obj)		(upcast(HAT_Trie_t,__class_HAT_Trie_Container,(_obj)))
#define __object_is_hat_trie(_obj)	(dynamic_cast(HAT_Trie_t,__class_HAT_Trie_Container,(_obj)) != NULL)

typedef struct __oca_HAT_Trie_construction_arguments {
	__oca_associative_container_construction_arguments_t	acca;
	size_t																boot, aux;
} __oca_HAT_Trie_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const associative_container_t *const __class_HAT_Trie_Container;
/* ------------------------------------------------------------------------------------------------- */

typedef struct HAT_Trie_cursor {
	unsigned int		count;		/* number of bucket keys */
	unsigned int		idx;			/* current bucket index */
	short					top;			/* current stack top */
	short					aux;			/* number of aux bytes per key */
	unsigned int		rootlvl;		/* number of root levels */
	unsigned int		maxroot;		/* count of root array slots */
	unsigned int		rootscan;	/* triple root scan index */
	HAT_Trie_slot_t	next [256];	/* radix node stack */
	unsigned char		scan [256];	/* radix node scan index stack */
	HAT_Trie_sort_t	keys[];		/* sorted array for bucket */
} HAT_Trie_cursor_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_allocate
 * Description   : Allocate new HAT Trie container and initialize it.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot - The number of radix levels to boot into root.
 *                 @aux - The number of bytes to set aside as auxilliary to each key.
 * Return        : Newly created HAT Trie container or NULL on error.
 *******************************************************************************************************/

static inline HAT_Trie_t *
HAT_Trie_allocate (const_string name, const memory_allocator_t* memory_allocator, int boot, int aux)
{
	debug_printf_function_trace("name=%p,memory_allocator=%p,boot=%d,aux=%d",
		name, memory_allocator, boot, aux);

	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );
	function_precondition ( memory_allocator->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_HAT_Trie_construction_arguments_t htca = {
		.acca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = memory_allocator,
		},
		.boot = boot,
		.aux = aux,
	};

	HAT_Trie_t *const hat_trie = new (__class_HAT_Trie_Container, memory_allocator, &status, &htca);

	return ( status == SUCCESS ) ? hat_trie : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_initialize
 * Description   : Initialize an existing (i.e. allocated) HAT Trie container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot - The number of radix levels to boot into root.
 *                 @aux - The number of bytes to set aside as auxilliary to each key.
 * Return        : Freshly initialized HAT Trie container or NULL on error.
 *******************************************************************************************************/

static inline HAT_Trie_t *
HAT_Trie_initialize (HAT_Trie_t* hat_trie, const_string name, const memory_allocator_t* memory_allocator, int boot, int aux)
{
	debug_printf_function_trace("hat_trie=%p,name=%p,memory_allocator=%p,boot=%d,aux=%d",
		hat_trie, name, memory_allocator, boot, aux);

	function_precondition ( hat_trie != NULL );
	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );
	function_precondition ( memory_allocator->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_HAT_Trie_construction_arguments_t htca = {
		.acca = {
			.oca = {
				.name = name,
				.parent = NULL,
				.cookie = NULL,
			},
			.memory_allocator = memory_allocator,
		},
		.boot = boot,
		.aux = aux,
	};

	init (hat_trie, __class_HAT_Trie_Container, &status, &htca);

	return ( status == SUCCESS ) ? hat_trie : _MkError(status);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : HAT_Trie_delete
 * Description   : Delete a HAT Trie container that was previously allocated with HAT_Trie_allocate
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container to delete.
 * Return        : None.
 *********************************************************************************************************/

extern void HAT_Trie_delete (HAT_Trie_t* hat_trie);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_deinitialize
 * Description   : Release internal resources of HAT Trie container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container to deinitialize.
 * Return        : None.
 *******************************************************************************************************/

extern void HAT_Trie_deinitialize (HAT_Trie_t* hat_trie);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_insert_string
 * Description   : Add a (NULL-terminated) string to the HAT Trie data structure.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie to add the string to.
 *                 @string   - The string to add.
 * Return        : Pointer to the cell associated with the @string or NULL if not found.
 * -----------------------------------------------------------------------------------------------------
 * NOTES         : Unlike the original insertion algorithm, this expects @string to be NULL-terminated!
 *******************************************************************************************************/

extern void * HAT_Trie_insert_string (HAT_Trie_t* hat_trie, const unsigned char* string);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_lookup_string
 * Description   : Look up a given string in the HAT Trie container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie to search for the string.
 *                 @string   - The string to search for.
 * Return        : Pointer to the cell associated with the @string or NULL if not found.
 *******************************************************************************************************/

extern void * HAT_Trie_lookup_string (HAT_Trie_t *hat_trie, const unsigned char* string);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_allocate
 * Description   : Allocate a new sort cursor into a given HAT Trie container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie that will be associated with the new cursor.
 * Return        : Pointer to the new cell associated with the HAT Trie container @hat_trie.
 *******************************************************************************************************/

extern void * HAT_Trie_cursor_allocate (const HAT_Trie_t* hat_trie);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : HAT_Trie_cursor_key
 * Description   : Return the key associated with the cursor's current location.
 - --------------------------------------------------------------------------------------------------------------
 * Parameters    : @cursor     - The cursor whose key is to return.
 *                 @out_string - The buffer which will be filled with the string at the cursor current location.
 *                 @max_length - The capacity in characters (maximum allowable length of) the buffer @out_string.
 * Return        : The associated key of the cursor's current location.
 ****************************************************************************************************************/

extern unsigned int HAT_Trie_cursor_key (HAT_Trie_cursor_t* cursor, unsigned char *OUT out_string, unsigned int max_length);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_first
 * Description   : Set the cursor to the first key in its associated HAT Trie containr.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie to set the cursor of.
 *                 @cursor   - The cursor to set.
 *                 @buff     -
 *                 @max      -
 * Return        : Newly created HAT Trie container or NULL on error.
 *******************************************************************************************************/

extern void * HAT_Trie_cursor_first (HAT_Trie_t* hat_trie, HAT_Trie_cursor_t* cursor, unsigned char* out_string, unsigned int max_length);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_last
 * Description   : Advance cursor to last key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor to advance.
 * Return        : True if successful otherwise false (if tree is empty).
 *******************************************************************************************************/

extern bool HAT_Trie_cursor_last (HAT_Trie_cursor_t* cursor);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_next
 * Description   : Advance cursor to next key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor to advance.
 * Return        : True if successful otherwise false.
 *******************************************************************************************************/

extern bool HAT_Trie_cursor_next (HAT_Trie_cursor_t* cursor);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_previous
 * Description   : Advance cursor to previous key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor to advance.
 * Return        : True if successful otherwise false.
 *******************************************************************************************************/

extern bool HAT_Trie_cursor_previous (HAT_Trie_cursor_t* cursor);

static inline void * HAT_Trie_data_pointer (const HAT_Trie_cursor_t* cursor);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_data_pointer
 * Description   : Return user area slot address at given cursor location.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor whose data is to be returned.
 * Return        : User area slot address at @cursor location.
 *******************************************************************************************************/

static inline void *
HAT_Trie_data_pointer (const HAT_Trie_cursor_t *const cursor)
{
	return cursor->keys[cursor->idx].slot;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_CONTAINER_HAT_TRIE_H__ */
