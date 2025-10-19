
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
 **  (Based on the implementation by Karl Malbrain, malbrain@cal.berkeley.edu and adapted from    **
 **  the ideas of Douglas Baskins of HP and Dr. Askitis.)                                         **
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
 *	Copyright © Author Karl Malbrain <malbrain@yahoo.com>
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

/* functions: */
/* hat_key:	return the key from the HAT trie at the current cursor location. */
/* hat_slot:	return the pointer to the associated data area for cursor. */

#include <string.h>
#include <endianness.h>
#include <library/containers/HAT-trie.h>
#include <debugging.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if defined(__ARCH_64BIT__)
#	define HAT_slot_size	8
#else /*	defines for 32 bit */
#	define HAT_slot_size	4
#endif

#define HAT_Trie_MASK (~(HAT_Trie_slot_t)0x07)
#define HAT_Trie_TYPE ((HAT_Trie_slot_t)0x07)

#define HAT_Trie_NODE_SIZE	16

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct _HAT_Trie_internal {
	void								**	reuse [32];				/* reuse hat blocks */
	int									counts [32];			/* hat block counters */
	HAT_Trie_seg_t 				*	seg;						/* current hat allocator */
	unsigned int						bootlvl;					/* cascaded radix nodes in root */
	unsigned int						aux;						/* auxilliary bytes per key */
	const memory_allocator_t	*	memory_allocator;		/* Memory allocator */
	HAT_Trie_slot_t					root[];					/* base root of hat array */
} _HAT_Trie_internal_t;

typedef struct HAT_Trie_pail {
	unsigned long		count;
	HAT_Trie_slot_t	array[];	/* hash array of pail arrays */
} HAT_Trie_pail_t;

typedef struct HAT_Trie_bucket {
	unsigned long		count;
	HAT_Trie_slot_t	slots[];
} HAT_Trie_bucket_t;

#define HAT_Trie_cache_line (CACHE_LINE_SIZE / 8)	/* allocation granularity. */
/*	allow room for 64K bucket slots and HAT_Trie_seg_t structure */
#define HAT_seg	(65536 * HAT_slot_size + 32)

typedef enum HAT_Trie_type {
	HAT_Trie_type_radix	= 0,	/* radix nodes */
	HAT_Trie_type_bucket	= 1,	/* bucket nodes */
	HAT_Trie_type_array	= 2,	/* linear array nodes */
	HAT_Trie_type_pail	= 3,	/* hashed linear array nodes */
	HAT_Trie_type_1		= 4,
	HAT_Trie_type_2		= 5,
	HAT_Trie_type_3		= 6,
	HAT_Trie_type_4		= 7,
	HAT_Trie_type_6		= 8,
	HAT_Trie_type_8		= 9,
	HAT_Trie_type_10		= 10,
	HAT_Trie_type_12		= 11,
	HAT_Trie_type_14		= 12,
	HAT_Trie_type_16		= 13,
	HAT_Trie_type_24		= 14,
	HAT_Trie_type_32		= 15,
} HAT_Trie_type_t;

static unsigned int HAT_Trie_size[32] = {
	HAT_slot_size * 128,			/* HAT_Trie_type_radix node size */
	sizeof(HAT_Trie_bucket_t),	/* HAT_Trie_type_bucket node size */
	 0,								/* HAT_Trie_type_array node size below */
	sizeof(HAT_Trie_pail_t),	/* HAT_Trie_type_pail node size */
	 1 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_1 array size */
	 2 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_2 array size */
	 3 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_3 array size */
	 4 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_4 array size */
	 6 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_6 array size */
	 8 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_8 array size */
	10 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_10 array size */
	12 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_12 array size */
	14 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_14 array size */
	16 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_16 array size */
	24 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_24 array size */
	32 * HAT_Trie_NODE_SIZE,	/* HAT_Trie_type_32 array size */
};

#define HAT_BucketSlots	2047
#define HAT_BucketMax	65536
#define HAT_PailMax		127
#define HAT_Max			HAT_Trie_type_32

typedef struct HAT_Trie_seg {
	void				*	seg;		/* next used allocator */
	unsigned int		next;		/* next available offset */
} HAT_Trie_seg_t;

typedef struct HAT_Trie_base {
	unsigned short	next;		/* next key array allocation */
	unsigned char	type;		/* type of base node */
	unsigned char	count;	/* next data area allocation */
	unsigned char	keys[];	/* keys byte array */
} HAT_Trie_base_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* HAT_Trie_constructor (void *const self, status_t *const status, va_list * vargs);
static void	 HAT_Trie_destructor	 (void *const self);

static HAT_Trie_t * HAT_Trie_init (HAT_Trie_t* hat_trie, status_t *OUT out_status, int boot, int aux);
static HAT_Trie_t * HAT_Trie_deinit (HAT_Trie_t* hat_trie);

static void* HAT_Trie_container_insert	(associative_container_t* C, void* key, void* e);
static void* HAT_Trie_container_remove	(associative_container_t* C, void* key);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void hat_trie_sort (HAT_Trie_cursor_t* cursor);

static void hat_trie_burst_array (_HAT_Trie_internal_t* hat_trie_internal, HAT_Trie_slot_t* parent);
static void hat_trie_burst_bucket (_HAT_Trie_internal_t* hat_trie_internal, HAT_Trie_slot_t* parent);

static int hat_trie_strip_array (HAT_Trie_cursor_t* cursor, HAT_Trie_slot_t node, HAT_Trie_sort_t* list);

static void * hat_trie_promote (_HAT_Trie_internal_t* hat_trie_internal, HAT_Trie_slot_t* parent, const unsigned char* buff, int amt, int pail);

static void* hat_trie_add_pail (_HAT_Trie_internal_t* hat_trie_internal, HAT_Trie_slot_t* parent, const unsigned char* buff, unsigned int amt);
static void * hat_trie_new_pail (_HAT_Trie_internal_t* hat_trie_internal, HAT_Trie_slot_t* parent, const unsigned char* buff, unsigned int amt);
static void hat_trie_burst_pail (_HAT_Trie_internal_t* hat_trie_internal, HAT_Trie_slot_t* parent);
static int hat_trie_strip_pail (HAT_Trie_cursor_t* cursor, HAT_Trie_slot_t node, HAT_Trie_sort_t* list);

static void hat_trie_sort (HAT_Trie_cursor_t* cursor);

static void* allocate_node (_HAT_Trie_internal_t* hat, unsigned int type);
static void free_node (_HAT_Trie_internal_t* hat_trie_internal, void* block, int type);

static void* add_array (_HAT_Trie_internal_t* hat, HAT_Trie_slot_t* parent, const unsigned char* string, unsigned int amt, int pail);
static void* new_array (_HAT_Trie_internal_t* hat, HAT_Trie_slot_t* parent, const unsigned char* string, unsigned int amt);

static unsigned int compute_hashcode (const unsigned char* string, unsigned int length);

static int keycmp (const unsigned char* str1, const unsigned char* str2, unsigned int len);
static void vecswap (int i, int j, int n, HAT_Trie_sort_t* x);
static int key_is_greater (HAT_Trie_cursor_t* cursor, const unsigned char* string, const unsigned int length);
static unsigned int _strlen (const unsigned char* string);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                        _                  ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description definitions (private) ░░░▒▒▓█  |                                   //
 //  V                                                          V                 ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _AssociativeContainerAbstractClass_;

const associative_container_t _HATTrieContainerClass_ = {
	._baseclass_ = {
		.name				= "HAT-Trie",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= HAT_Trie_constructor,
			.destruct	= HAT_Trie_destructor,
			.size			= sizeof(HAT_Trie_t),
			.alignment	= alignof(HAT_Trie_t),
			.base			= (type_descriptor_t*) &_AssociativeContainerAbstractClass_,
			.Type			= &_HATTrieContainerClass_,
		},
	}, /* override the derived superclass container's methods */
	.insert 				= HAT_Trie_container_insert,
	.remove				= HAT_Trie_container_remove,
};

const associative_container_t *const __class_HAT_Trie_Container = &_HATTrieContainerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : HAT_Trie_delete
 * Description   : Delete a HAT Trie data structure that was previously allocated with HAT_Trie_allocate
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie data structure to delete.
 * Return        : None.
 *********************************************************************************************************/

extern void
HAT_Trie_delete (HAT_Trie_t *const hat_trie)
{
	debug_printf_function_trace ("hat_trie=%p", hat_trie);

	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( hat_trie->Trie != NULL );

	const associative_container_t *const C = __lib_to_associative_container(hat_trie);

	function_precondition ( C->A != NULL );
	function_precondition ( C->A->allocate != NULL );

	_HAT_Trie_internal_t *const hat_trie_internal = hat_trie->Trie;

	const memory_allocator_t *const memory_allocator = C->A;
	HAT_Trie_seg_t* seg, * next = hat_trie_internal->seg;

	while ( (seg = next) != NULL ) {
		next = seg->seg;
		memory_allocator->free(memory_allocator, seg);
	}
}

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

extern void *
HAT_Trie_insert_string (HAT_Trie_t *const hat_trie, const unsigned char *const string)
{
	debug_printf_function_trace ("hat_trie=%p,string=%p", hat_trie, string);

	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( string != NULL );
	function_precondition ( hat_trie->Trie != NULL );

	_HAT_Trie_internal_t *const hat_trie_internal = hat_trie->Trie;

	const unsigned int length = _strlen(string);

	HAT_Trie_slot_t* table, node;
	HAT_Trie_base_t* base;
	HAT_Trie_pail_t* pail;

	unsigned short tst, count;
	unsigned int triple = 0;
	unsigned int len, code;
	unsigned int offset = 0;
	unsigned char ch;
	void* cell;

	for ( tst = 0; tst < hat_trie_internal->bootlvl; tst++ ) {
		assert ( !__uint_check_for_multiplication_overflow(triple, 128) );
		triple *= 128;
		if ( offset < length )
			triple += string[offset++];
	}

	HAT_Trie_slot_t* next = &hat_trie_internal->root[triple];
	HAT_Trie_slot_t* parent = NULL;
	HAT_Trie_bucket_t* bucket = NULL;

loop:
	while ( (node = *next) != 0 )
		switch ( node & HAT_Trie_TYPE ) {
		case HAT_Trie_type_array:
			base = (HAT_Trie_base_t *) (node & HAT_Trie_MASK);
			count = tst = 0;

			/* find slot == key */

			while ( tst < base->next ) {
				len = base->keys[tst++];	/* key length */

				if ( len > 0x7f )
					len += base->keys[tst++] << 7;

				if ( len == length - offset )
					if ( !keycmp(base->keys + tst, string + offset, length - offset) ) {
						if ( hat_trie_internal->aux )
							return (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux;
						else
							return (void *) 1;
					}

				tst += len;
				count++;
			} /* while */

			/* if parent node is a full bucket node, */
			/* burst it and loop to reprocess insert */

			if ( parent ) {

				assert ( bucket != NULL );

				if ( bucket->count++ < HAT_BucketMax )
					if ( (cell = add_array(hat_trie_internal, next, string + offset, length - offset, 1)) != NULL ) {
						if ( hat_trie_internal->aux )
							return cell;
						else
							return NULL;
					}

				hat_trie_burst_bucket (hat_trie_internal, parent);
				next = parent;
				parent = NULL;
				continue;
			}

		/* add new key to existing array or create new pail array node */

		if ( (cell = add_array(hat_trie_internal, next, string + offset, length - offset, 1)) != NULL ) {
			if ( hat_trie_internal->aux )
				return cell;
			else
				return NULL;
		}

		/*  burst full array node into HAT_Trie bucket node
		 *  and loop to reprocess the insert */

		hat_trie_burst_array(hat_trie_internal, next);
		continue;

		case HAT_Trie_type_pail:
	  		pail = (HAT_Trie_pail_t *) (node & HAT_Trie_MASK);

			/*  find slot == key */

			count = tst = 0;
			code = compute_hashcode(string + offset, length - offset) % HAT_PailMax;

			if ( (base = (HAT_Trie_base_t *) (pail->array[code] & HAT_Trie_MASK)) != NULL )
				while ( tst < base->next ) {
					len = base->keys[tst++];	/* key length */

					if ( len > 0x7f )
						len += base->keys[tst++] << 7;

					if ( len == length - offset )
						if ( !keycmp(base->keys + tst, string + offset, length - offset) ) {
							if ( hat_trie_internal->aux )
								return (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux;
							else
								return (void *) 1;
						}

				tst += len;
				count++;
			}

		  /* if parent node is a full bucket node, */
		  /* burst it and loop to reprocess insert */

			if ( parent ) {
				assert ( bucket != NULL );
				if ( bucket->count++ < HAT_BucketMax )
					if ( (cell = hat_trie_add_pail (hat_trie_internal, next, string + offset, length - offset)) != NULL ) {
						if ( hat_trie_internal->aux )
							return cell;
						else
							return NULL;
					}

				hat_trie_burst_bucket (hat_trie_internal, parent);
				next = parent;
				parent = NULL;

				continue;
			}

			if ( (cell = hat_trie_add_pail(hat_trie_internal, next, string + offset, length - offset)) != NULL ) {
				if ( hat_trie_internal->aux )
					return cell;
				else
					return NULL;
			}

			/* burst full pail node into HAT_Trie bucket node */
			/* and loop to reprocess the insert */

			hat_trie_burst_pail(hat_trie_internal, next);
			continue;

		case HAT_Trie_type_bucket:
			bucket = (HAT_Trie_bucket_t *) (node & HAT_Trie_MASK);
			code = compute_hashcode(string + offset, length - offset) % HAT_BucketSlots;
			parent = next;
			next = &bucket->slots[code];
			continue;

		case HAT_Trie_type_radix:
			table = (HAT_Trie_slot_t *) (node & HAT_Trie_MASK);

			if ( offset < length )
				ch = string[offset++];
			else
				ch = 0;

			next = &table[ch];
			continue;

		} /* switch */

	/* place new array node under HAT_Trie bucket */
	/* loop if bucket overflows */

	if ( parent )
		if ( bucket->count++ < HAT_BucketMax ) {

			if ( (cell = new_array(hat_trie_internal, next, string + offset, length - offset)) != NULL ) {
				if ( hat_trie_internal->aux )
					return cell;
				else
					return NULL;
			}

			hat_trie_burst_bucket(hat_trie_internal, parent);
			next = parent;
			parent = NULL;

			goto loop;
		}

	/* place new array node under HAT_Trie radix */
	cell = new_array(hat_trie_internal, next, string + offset, length - offset);

	return hat_trie_internal->aux ? cell : NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_lookup_string
 * Description   : Look up a given string in the HAT Trie data structure.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie to search for the string.
 *                 @string   - The string to search for.
 * Return        : Pointer to the cell associated with the @string or NULL if not found.
 *******************************************************************************************************/

extern void *
HAT_Trie_lookup_string (HAT_Trie_t *const hat_trie, const unsigned char *const string)
{
	debug_printf_function_trace ("hat_trie=%p,string=%p", hat_trie, string);

	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( string != NULL );
	function_precondition ( hat_trie->Trie != NULL );

	_HAT_Trie_internal_t *const hat_trie_internal = hat_trie->Trie;

	const unsigned int length = _strlen(string);

	HAT_Trie_slot_t next, *table;
	HAT_Trie_bucket_t* bucket;
	HAT_Trie_base_t* base;
	HAT_Trie_pail_t* pail;

	unsigned short tst, count;
	unsigned int triple = 0;
	unsigned int code, len;
	unsigned int offset = 0;
	unsigned char ch;

	for ( tst = 0; tst < hat_trie_internal->bootlvl; tst++ ) {
		assert ( !__uint_check_for_multiplication_overflow(triple, 128) );
		triple *= 128;
		if ( offset < length )
			triple += string[offset++];
	}

  next = hat_trie_internal->root[triple];

	while ( next )
		switch ( next & HAT_Trie_TYPE ) {
		case HAT_Trie_type_array:
			base = (HAT_Trie_base_t *) (next & HAT_Trie_MASK);
			count = tst = 0;

			/* find slot == key */

			while ( tst < base->next ) {
				len = base->keys[tst++];	/* key length */

				if ( len > 0x7f )
					len += base->keys[tst++] << 7;

				if ( len == length - offset )
					if ( !keycmp(base->keys + tst, string + offset, len) ) {
						if ( hat_trie_internal->aux )
							return (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux;
						else
							return (void *) 1;
					}
				tst += len;
				count++;
			}

			return NULL;

		case HAT_Trie_type_pail:
			pail = (HAT_Trie_pail_t *) (next & HAT_Trie_MASK);

			code = compute_hashcode(string + offset, length - offset) % HAT_PailMax;

			if ( (next = pail->array[code]) != 0 )
				continue;

			return NULL;

		case HAT_Trie_type_bucket:
			bucket = (HAT_Trie_bucket_t *) (next & HAT_Trie_MASK);

			code = compute_hashcode(string + offset, length - offset) % HAT_BucketSlots;

			if ( (next = bucket->slots[code]) != 0 )
				continue;

			return NULL;

		case HAT_Trie_type_radix:
			table = (HAT_Trie_slot_t *) (next & HAT_Trie_MASK);

			if ( offset < length )
				ch = string[offset++];
			else
				ch = 0;

			next = table[ch];
			continue;
		} /* switch */

	return NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_allocate
 * Description   : Allocate a new sort cursor into a given HAT Trie container.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie that will be associated with the new cursor.
 * Return        : Pointer to the new cell associated with the HAT Trie container @hat_trie.
 *******************************************************************************************************/

extern void *
HAT_Trie_cursor (const HAT_Trie_t *const hat_trie)
{
	debug_printf_function_trace ("hat_trie=%p", hat_trie);

	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( hat_trie->Trie != NULL );

	_HAT_Trie_internal_t *const hat_trie_internal = hat_trie->Trie;

	const associative_container_t *const C = __lib_to_associative_container(hat_trie);

	function_precondition ( C->A != NULL );
	function_precondition ( C->A->allocate != NULL );

	const memory_allocator_t *const memory_allocator = C->A;

	unsigned int size = sizeof(HAT_Trie_cursor_t) + HAT_BucketMax * sizeof(HAT_Trie_sort_t);

	HAT_Trie_cursor_t *const cursor = memory_allocator->allocate(memory_allocator, size);
	if ( unlikely ( cursor == NULL ) )
		return NULL;

	memset(cursor, 0, size);

	cursor->next[0] = (HAT_Trie_slot_t) hat_trie_internal->root;
	cursor->aux = hat_trie_internal->aux;
	cursor->maxroot = 1;

	assert ( !__uint_check_for_multiplication_overflow(cursor->maxroot, 128) );

	for ( cursor->rootlvl = 0; cursor->rootlvl < hat_trie_internal->bootlvl; cursor->rootlvl++ ) {
		assert ( !__uint_check_for_multiplication_overflow(cursor->maxroot, 128) );
		cursor->maxroot *= 128;
	}

	return cursor;
}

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

extern unsigned int
HAT_Trie_cursor_key (HAT_Trie_cursor_t *const cursor, unsigned char *const OUT out_string, unsigned int max_length)
{
	debug_printf_function_trace ("cursor=%p,out_string=%p,max_length=%u", cursor, out_string, max_length);

	function_precondition ( cursor != NULL );
	function_precondition ( out_string != NULL );

	int idx, scan, len;
	unsigned char* key, ch;
	unsigned int offset = 0;

	max_length--;	/* leave room for terminator */

	/* is cursor at EOF? */

	if ( cursor->top < 0 ) {
		if ( max_length )
			out_string[0] = 0;
		return 0;
	}

	/*	fill in from triple root and cascaded radix nodes */

	for ( scan = cursor->rootlvl; scan--; )
		if ( (ch = (cursor->rootscan >> scan * 7) & 0x7F) != 0 )
			if ( offset < max_length )
				out_string[offset++] = ch;

	for ( idx = 0; idx < cursor->top; ++idx )
		if ( offset < max_length && (ch = cursor->scan[idx]) != 0 ) /* skip slot zero */
			out_string[offset++] = ch;

	/*	pull rest of key from current entry in sorted array */

	key = cursor->keys[cursor->idx].key;
	len = *key++;

	while ( len-- && offset < max_length )
		out_string[offset++] = *key++;

	out_string[offset] = '\0';

	return offset;
}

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

extern void *
HAT_Trie_cursor_first (HAT_Trie_t *const hat_trie, HAT_Trie_cursor_t *const cursor, unsigned char* buff, unsigned int max)
{
	debug_printf_function_trace ("hat_trie=%p,cursor=%p,buff=%p,max=%u", hat_trie, cursor, buff, max);

	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( cursor != NULL );
	function_precondition ( buff != NULL );
	function_precondition ( hat_trie->Trie != NULL );

	const associative_container_t *const C = __lib_to_associative_container(hat_trie);

	function_precondition ( C->A != NULL );
	function_precondition ( C->A->allocate != NULL );

	const memory_allocator_t *const memory_allocator = C->A;

	HAT_Trie_slot_t* radix, *	root;
	HAT_Trie_slot_t next;

	unsigned int offset = 0;
	unsigned int idx;
	unsigned char ch;

	if ( max > 255 )
		max = 255;

	for ( idx = 0; idx < cursor->rootlvl; idx++ ) {
		assert ( !__uint_check_for_multiplication_overflow(cursor->rootscan, 128) );
		cursor->rootscan *= 128;
		if ( offset < max )
			cursor->rootscan += buff[offset++];
	}

	/*	find first root >= given key */

	root = (HAT_Trie_slot_t *) (cursor->next[0]);
	cursor->top = 0;

	if ( (next = root[cursor->rootscan]) != 0 ) {
		cursor->next[++cursor->top] = next;

loop:
		if ( (cursor->next[cursor->top] & HAT_Trie_TYPE) == HAT_Trie_type_radix ) {

			if ( max > offset )
				ch = buff[offset++];
			else
				ch = 0;

			radix = (HAT_Trie_slot_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);

			while ( ch < 128 )
				if ( radix[ch] ) {
					cursor->scan[cursor->top] = ch;
					cursor->next[++cursor->top] = radix[ch];
					goto loop;
				} else {
					max = 0;
					ch++;
				}

			/*	given key > every key */

			if ( HAT_Trie_cursor_next(cursor) )
				return cursor;

			memory_allocator->free(memory_allocator, cursor);

			return NULL;
		} /* if */

		hat_trie_sort(cursor);
		cursor->idx = 0;

		if ( key_is_greater(cursor, buff + offset, max - offset) )
			return cursor;

		memory_allocator->free(memory_allocator, cursor);

		return NULL;
	} /* if */

	/*	scan to next occupied root */

	cursor->top++;

	if ( HAT_Trie_cursor_next(cursor) )
		return cursor;

	memory_allocator->free(memory_allocator, cursor);

	return NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_last
 * Description   : Advance cursor to last key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor to advance.
 * Return        : True if successful otherwise false (if tree is empty).
 *******************************************************************************************************/

extern bool
HAT_Trie_last (HAT_Trie_cursor_t *const cursor)
{
	debug_printf_function_trace ("cursor=%p", cursor);

	function_precondition ( cursor != NULL );

	HAT_Trie_slot_t* radix, next, * root;

	unsigned char ch;

	/* find last root */
	/* or return if tree is empty */

	cursor->rootscan = cursor->maxroot;
	root = (HAT_Trie_slot_t *) (cursor->next[0]);
	cursor->top = 0;

	while ( cursor->rootscan )
		if ( (next = root[--cursor->rootscan]) != 0 ) break;
		else if ( !cursor->rootscan ) return false;

	cursor->next[++cursor->top] = next;

loop:
	if ( (cursor->next[cursor->top] & HAT_Trie_TYPE) == HAT_Trie_type_radix ) {

		radix = (HAT_Trie_slot_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);
		ch = 128;

		while ( ch-- )
			if ( radix[ch] ) {
				cursor->scan[cursor->top] = ch;
				cursor->next[++cursor->top] = radix[ch];
				goto loop;
			}
	}

	hat_trie_sort(cursor);
	cursor->idx = cursor->count - 1;

	return true;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_next
 * Description   : Advance cursor to next key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor to advance.
 * Return        : True if successful otherwise false.
 *******************************************************************************************************/

extern bool
HAT_Trie_cursor_next (HAT_Trie_cursor_t *const cursor)
{
	debug_printf_function_trace ("cursor=%p", cursor);

	function_precondition ( cursor != NULL );

	HAT_Trie_slot_t* radix;

	unsigned int idx, max;
	unsigned char ch;

	/* any keys left in current sorted array? */

	if ( ++cursor->idx < cursor->count )
		return true;

	/* move thru radix nodes */
	/*	slot zero is the triple root */

	while ( --cursor->top >= 0 ) {

		radix = (HAT_Trie_slot_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);

		if ( !cursor->top )
			max = cursor->maxroot;
		else
			max = 128;

		if ( cursor->top )
			idx = cursor->scan[cursor->top];
		else
			idx = cursor->rootscan;

		while ( ++idx < max )
			if ( radix[idx] ) {
				if ( cursor->top )
					cursor->scan[cursor->top] = idx;
				else
					cursor->rootscan = idx;

				cursor->next[++cursor->top] = radix[idx];
loop:
				if ( (cursor->next[cursor->top] & HAT_Trie_TYPE) == HAT_Trie_type_radix ) {

					radix = (HAT_Trie_slot_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);

					for ( ch = 0; ch < 128; ch++ )
						if ( radix[ch] ) {
							cursor->scan[cursor->top] = ch;
							cursor->next[++cursor->top] = radix[ch];
							goto loop;
						}
				}

				hat_trie_sort (cursor);
				cursor->idx = 0;

				return true;
			}
	} /* while */

	return false;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_cursor_previous
 * Description   : Advance cursor to previous key.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The cursor to advance.
 * Return        : True if successful otherwise false.
 *******************************************************************************************************/

extern bool
HAT_Trie_cursor_previous (HAT_Trie_cursor_t *const cursor)
{
	debug_printf_function_trace ("cursor=%p", cursor);

	function_precondition ( cursor != NULL );

	HAT_Trie_slot_t* radix;

	unsigned int idx;
	unsigned char ch;

	/* any keys left in current sorted array? */

	if ( cursor->idx )
		return cursor->idx--, true;

	/* move down thru radix nodes */
	/* slot zero is the triple root */

	while ( --cursor->top >= 0 ) {
		radix = (HAT_Trie_slot_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);

		if ( cursor->top )
			idx = cursor->scan[cursor->top];
		else
			idx = cursor->rootscan;

		while ( idx-- ) {
			if ( radix[idx] ) {
				if ( cursor->top )
					cursor->scan[cursor->top] = idx;
				else
					cursor->rootscan = idx;

				cursor->next[++cursor->top] = radix[idx];
loop:
				if ( (cursor->next[cursor->top] & HAT_Trie_TYPE) == HAT_Trie_type_radix ) {
					radix = (HAT_Trie_slot_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);

					for ( ch = 128; ch-- > 0; )
						if ( radix[ch] ) {
							cursor->scan[cursor->top] = ch;
							cursor->next[++cursor->top] = radix[ch];
							goto loop;
						}
				}

				hat_trie_sort (cursor);
				cursor->idx = cursor->count - 1;

				return true;
			} /* if */
		} /* while */
	} /* while */

	return false;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_add_pail
 * Description   : Add a new key to existing HAT Trie_pail node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to free the node.
 *                 @parent   - The node's parent node (slot).
 *                 @type     - Type of node: Radix, Bucket, Array, Pail.
 * Return        : The auxilliary area pointer, or NULL if it doesn't fit the PAIL array.
 *******************************************************************************************************/

static void *
hat_trie_add_pail (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent,
						 const unsigned char* buff, unsigned int amt)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p,buff=%p,amt=%u", hat_trie_internal, parent, buff, amt);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( buff != NULL );

	HAT_Trie_pail_t* pail = (HAT_Trie_pail_t *) (*parent & HAT_Trie_MASK);
	unsigned int slot = compute_hashcode(buff, amt) % HAT_PailMax;

	return pail->array[slot]
				? add_array(hat_trie_internal, &pail->array[slot], buff, amt, 0)
				: new_array(hat_trie_internal, &pail->array[slot], buff, amt);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_new_pail
 * Description   : Create a new HAT Trie pail node from a full HAT array node by bursting it.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to create a new pail node.
 *                 @buff     - The buffer in which to
 * Return        : The auxilliary area pointer, or NULL if it doesn't fit the PAIL array.
 *******************************************************************************************************/

static void *
hat_trie_new_pail (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent,
						 const unsigned char* buff, unsigned int amt)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p,buff=%p,amt=%u", hat_trie_internal, parent, buff, amt);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( buff != NULL );
	function_precondition ( hat_trie_internal->memory_allocator != NULL );

	const memory_allocator_t *const memory_allocator = hat_trie_internal->memory_allocator;

	function_precondition ( memory_allocator->allocate != NULL );

	HAT_Trie_base_t* base = (HAT_Trie_base_t *) (*parent & HAT_Trie_MASK);
	HAT_Trie_pail_t* pail;

	unsigned short tst = 0, len, count = 0;
	unsigned char* cell;
	unsigned int code;

	/* strip array node keys into HAT_Trie pail structure */

	pail = allocate_node(hat_trie_internal, HAT_Trie_type_pail);
	*parent = (HAT_Trie_slot_t) pail | HAT_Trie_type_pail;

	/*	burst array node into new PAIL node */

	while ( tst < base->next ) {
		len = base->keys[tst++];

		if ( len & 0x80 )
			len &= 0x7f, len += base->keys[tst++] << 7;

		code = compute_hashcode(base->keys + tst, len) % HAT_PailMax;

		if ( pail->array[code] ) {
			cell = add_array(hat_trie_internal, &pail->array[code], base->keys + tst, len, 0);
			if ( hat_trie_internal->aux )
				memcpy(cell, (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
		} else {
			cell = new_array(hat_trie_internal, &pail->array[code], base->keys + tst, len);
			if ( hat_trie_internal->aux )
				memcpy(cell, (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
		}

		tst += len;
		count++;
	}

	free_node(hat_trie_internal, base, base->type);

	return hat_trie_add_pail(hat_trie_internal, parent, buff, amt);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_promote
 * Description   : Promote full array nodes to next larger size.
 *                 If configured, overflow to HAT_Trie_pail node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to create a new pail node.
 *                 @parent   - The parent node of the array node.
 *                 @buff     - The buffer in which to
 * Return        : The auxilliary area pointer, or NULL if it doesn't fit the PAIL array.
 *******************************************************************************************************/

static void *
hat_trie_promote (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent,
						const unsigned char* buff, int amt, int pail)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p,buff=%p,amt=%u,pail=%d", hat_trie_internal, parent, buff, amt, pail);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( buff != NULL );

	HAT_Trie_base_t* base = (HAT_Trie_base_t *) (*parent & HAT_Trie_MASK);
	HAT_Trie_base_t* newbase;

	unsigned char* oldslots, *newslots;
	unsigned short tst, skip;
	unsigned int type, oldtype;

	if ( amt > 0x7f )
		skip = 2;
	else
		skip = 1;

	oldtype = type = base->type;
	oldslots = (unsigned char *) base + HAT_Trie_size[type];

	/* calculate new array node big enough to contain keys */
	/* and associated slots */

	if ( !hat_trie_internal->aux || base->count < 255 ) {
		do {
			if ( (base->count + 1) * hat_trie_internal->aux + base->next + amt + skip + sizeof(HAT_Trie_base_t) > HAT_Trie_size[type] )
				continue;
			else
				break;
		} while ( type++ < HAT_Max );
	} else {
		type = HAT_Max + 1;
	}

	/* see if new key fits into largest array */
	/* if not, promote to HAT_Trie pail as configured */

	if ( type > HAT_Max ) {
		if ( pail && HAT_PailMax )
			return hat_trie_new_pail (hat_trie_internal, parent, buff, amt);
		else
			return NULL;
	}

	/* promote node to next larger size */

	newbase = allocate_node(hat_trie_internal, type);
	*parent = (HAT_Trie_slot_t) newbase | HAT_Trie_type_array;
	newslots = (unsigned char *) newbase + HAT_Trie_size[type];

	/*	copy old node contents */

	memcpy(newbase->keys, base->keys, base->next);	/* copy keys in node */

	if ( hat_trie_internal->aux )
		memcpy(newslots - base->count * hat_trie_internal->aux,	/* copy user slots */
				 oldslots - base->count * hat_trie_internal->aux,
				 base->count * hat_trie_internal->aux);

	/* append new node */

	tst = base->next;
	newbase->keys[tst] = amt & 0x7f;

	if ( amt & 0x80 ) {
		newbase->keys[tst] |= 0x80;
		newbase->keys[tst + 1] = amt >> 7;
	}

	memcpy(newbase->keys + tst + skip, buff, amt);

	newbase->next	= tst + amt + skip;
	newbase->count	= base->count + 1;
	newbase->type	= type;

	free_node(hat_trie_internal, base, oldtype);

	return newslots - newbase->count * hat_trie_internal->aux;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : allocate_node
 * Description   : Allocate a new HAT node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to allocate the new node.
 *                 @type     - Type of node: Radix, Bucket, Array, Pail.
 * Return        : Pointer to the new or recycled block.
 *******************************************************************************************************/

static void *
allocate_node (_HAT_Trie_internal_t *const hat_trie_internal, unsigned int type)
{
	debug_printf_function_trace ("hat_trie_internal=%p,type=%u", hat_trie_internal, type);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( hat_trie_internal->memory_allocator != NULL );

	const memory_allocator_t *const memory_allocator = hat_trie_internal->memory_allocator;

	function_precondition ( memory_allocator->allocate != NULL );

	HAT_Trie_seg_t* seg;
	unsigned int round;
	void* block;

	unsigned int amt = HAT_Trie_size[type];
	hat_trie_internal->counts[type]++;

	if ( amt & (HAT_Trie_cache_line - 1) ) {
		amt |= HAT_Trie_cache_line - 1;
		amt += 1;
	}

	/*	see if free block is already available */

	if ( (block = hat_trie_internal->reuse[type]) != NULL ) {
		hat_trie_internal->reuse[type] = * (void **) block;
		memset(block, 0, amt);
		return block;
	}

	if ( hat_trie_internal->seg->next + amt > HAT_seg ) {
		if ( (seg = memory_allocator->allocate(memory_allocator, HAT_seg)) != NULL ) {
			seg->next = sizeof(*seg);
			seg->seg = hat_trie_internal->seg;
			hat_trie_internal->seg = seg;
			if ( (round = (HAT_Trie_slot_t) seg & (HAT_Trie_cache_line - 1)) != 0 )
				seg->next += HAT_Trie_cache_line - round;
		} else {
			return NULL;
		}
	}

	block = (unsigned char *) hat_trie_internal->seg + hat_trie_internal->seg->next;
	hat_trie_internal->seg->next += amt;
	memset(block, 0, amt);

	return block;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : free_node
 * Description   : Free a previously allocated HAT node by allocate_node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to free the node.
 *                 @type     - Type of node: Radix, Bucket, Array, Pail.
 * Return        : None.
 *******************************************************************************************************/

static void
free_node (_HAT_Trie_internal_t *const hat_trie_internal, void* block, int type)
{
	debug_printf_function_trace ("hat_trie_internal=%p,block=%p,type=%u", hat_trie_internal, block, type);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( block != NULL );

	* ((void **) (block)) = hat_trie_internal->reuse[type];
	hat_trie_internal->reuse[type] = (void **) block;
	hat_trie_internal->counts[type]--;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : new_array
 * Description   : Allocate a new HAT array node to contain new key guaranteed to fit.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to allocate the new array.
 *                 @parent   - The parent's node of the array.
 *                 @amt      - Type of node: Radix, Bucket, Array, Pail.
 * Return        : Pointer to the new array node.
 *******************************************************************************************************/

static void *
new_array (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent,
			  const unsigned char* buff, unsigned int amt)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p,buff=%p,amt=%u", hat_trie_internal, parent, buff, amt);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( buff != NULL );

	unsigned int type = HAT_Trie_type_1;
	HAT_Trie_base_t* base;
	unsigned short skip;

	if ( amt > 0x7f )
		skip = 2;
	else
		skip = 1;

	while ( hat_trie_internal->aux + amt + skip + sizeof(HAT_Trie_base_t) > HAT_Trie_size[type] )
		type++;

	/* new key doesn't fit into largest array */

	if ( type > HAT_Max )
		return NULL;

	base = allocate_node(hat_trie_internal, type);
	*parent = (HAT_Trie_slot_t) base | HAT_Trie_type_array;

	base->keys[0] = amt & 0x7f;

	if ( amt > 0x7f )
		base->keys[0] |= 0x80, base->keys[1] = amt >> 7;

	memcpy(base->keys + skip, buff, amt);

	base->next	= amt + skip;
	base->type	= type;
	base->count	= 1;

	return (unsigned char *) base + HAT_Trie_size[type] - hat_trie_internal->aux;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_array
 * Description   : Add to an existing HAT Trie array node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container in which to allocate the new array.
 *                 @parent   - The parent's node of the array.
 *                 @buff     -
 *                 @amt      -
 *                 @pail     -
 * Return        : The slot aqddress or NULL if it does not fit.
 *******************************************************************************************************/

static void *
add_array (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent,
			  const unsigned char* buff, unsigned int amt, int pail)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p,buff=%p,amt=%u,pail=%d",
		hat_trie_internal, parent, buff, amt, pail);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( buff != NULL );

	HAT_Trie_base_t* base;
	unsigned short skip;
	unsigned int type;

	if ( amt > 0x7f )
		skip = 2;
	else
		skip = 1;

	base = (HAT_Trie_base_t *) (*parent & HAT_Trie_MASK);
	type = base->type;

	/* add key to existing array */

	if ( !hat_trie_internal->aux || base->count < 255 )
		if ( (base->count + 1 ) * hat_trie_internal->aux + base->next + amt + skip + sizeof(HAT_Trie_base_t) <= HAT_Trie_size[type] ) {
			memcpy(base->keys + base->next + skip, buff, amt);
			base->keys[base->next] = amt & 0x7f;

			if ( amt > 0x7f )
				base->keys[base->next] |= 0x80, base->keys[base->next + 1] = amt >> 7;

			base->next += amt + skip;
			base->count++;

			return (unsigned char *) base + HAT_Trie_size[type] - base->count * hat_trie_internal->aux;
		}

	return hat_trie_promote(hat_trie_internal, parent, buff, amt, pail);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_burst_array
 * Description   : Burst a full array node into new bucket node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container associated with the array node to burst.
 *                 @parent   - The parent's node of the array node.
 * Return        : None.
 *******************************************************************************************************/

static void
hat_trie_burst_array (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p", hat_trie_internal, parent);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );

	HAT_Trie_bucket_t* bucket;
	HAT_Trie_base_t* base;

	unsigned short tst, len, type, count;
	unsigned char* cell;
	unsigned int code;

	base = (HAT_Trie_base_t *) (*parent & HAT_Trie_MASK);
	type = base->type;
	count = tst = 0;

	/* allocate new bucket node */

	bucket = allocate_node(hat_trie_internal, HAT_Trie_type_bucket);
	*parent = (HAT_Trie_slot_t) bucket | HAT_Trie_type_bucket;

	/* burst array node into new bucket node */

	while ( tst < base->next ) {
	  len = base->keys[tst++];
	  if ( len > 0x7f )
		len &= 0x7f, len += base->keys[tst++] << 7;

	  code = compute_hashcode(base->keys + tst, len) % HAT_BucketSlots;

	  if ( bucket->slots[code] ) {
		cell = add_array(hat_trie_internal, &bucket->slots[code], base->keys + tst, len, 1);
		if ( hat_trie_internal->aux )
		  memcpy(cell, (unsigned char *) base + HAT_Trie_size[type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
	  } else {
		cell = new_array(hat_trie_internal, &bucket->slots[code], base->keys + tst, len);
		if ( hat_trie_internal->aux )
		  memcpy(cell, (unsigned char *) base + HAT_Trie_size[type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
	  }

	  bucket->count++;
	  tst += len;
	  count++;
	}

	free_node(hat_trie_internal, base, type);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_burst_pail
 * Description   : Burst an overflowing HAT_Trie pail hash table into HAT_Trie bucket hash table.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container associated with the pail node to burst.
 *                 @parent   - The parent's node of the pail node.
 * Return        : None.
 *******************************************************************************************************/

static void
hat_trie_burst_pail (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p", hat_trie_internal, parent);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );

	HAT_Trie_pail_t* pail = (HAT_Trie_pail_t *) (*parent & HAT_Trie_MASK);
	HAT_Trie_bucket_t* bucket;
	HAT_Trie_base_t* base;

	unsigned short tst, len, count, idx;
	unsigned char* cell;
	unsigned int code;

	/* allocate new bucket node */

	bucket = allocate_node(hat_trie_internal, HAT_Trie_type_bucket);
	*parent = (HAT_Trie_slot_t) bucket | HAT_Trie_type_bucket;

	/* burst pail array into new bucket node */

	for ( idx = 0; idx < HAT_PailMax; idx++ ) {

		base = (HAT_Trie_base_t *) (pail->array[idx] & HAT_Trie_MASK);
		if ( !base )
			continue;

		count = tst = 0;

		while ( tst < base->next ) {
			len = base->keys[tst++];

			if ( len & 0x80 )
				len &= 0x7f, len += base->keys[tst++];

			code = compute_hashcode(base->keys + tst, len) % HAT_BucketSlots;

			if ( bucket->slots[code] ) {
				if ( (bucket->slots[code] & HAT_Trie_TYPE) == HAT_Trie_type_array ) {
					cell = add_array(hat_trie_internal, &bucket->slots[code], base->keys + tst, len, 1);
					if ( hat_trie_internal->aux )
						memcpy(cell, (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
				} else {
					cell = hat_trie_add_pail (hat_trie_internal, &bucket->slots[code], base->keys + tst, len);
					if ( hat_trie_internal->aux )
						memcpy(cell, (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
				}
			} else {
				cell = new_array(hat_trie_internal, &bucket->slots[code], base->keys + tst, len);
				if ( hat_trie_internal->aux )
					memcpy(cell, (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux, hat_trie_internal->aux);
			}

			bucket->count++;
			tst += len;
			count++;
		} /* while */

		free_node(hat_trie_internal, base, base->type);
	} /* for */

   free_node(hat_trie_internal, pail, HAT_Trie_type_pail);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_add_bucket
 * Description   : Add a key to HAT Trie bucket node.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container associated with the pail node to burst.
 *                 @parent   - The parent's node of the pail node.
 *                 @buff     -
 *                 @amt      -
 *                 @value    -
 * Return        : True on success otherwise false.
 *******************************************************************************************************/

static bool
hat_trie_add_bucket (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent,
							unsigned char* buff, unsigned int amt, unsigned char* value)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p,buff=%p,amt=%u,value=%p",
		hat_trie_internal, parent, buff, amt, value);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );
	function_precondition ( buff != NULL );
	function_precondition ( value != NULL );

	HAT_Trie_bucket_t* bucket;

	unsigned char* cell;
	unsigned int code;

	bucket = (HAT_Trie_bucket_t *) (*parent & HAT_Trie_MASK);
	code = compute_hashcode(buff, amt) % HAT_BucketSlots;

	if ( bucket->count++ < HAT_BucketMax ) {
		if ( !bucket->slots[code] ) {
			cell = new_array(hat_trie_internal, &bucket->slots[code], buff, amt);
			if ( hat_trie_internal->aux )
				memcpy(cell, value, hat_trie_internal->aux);
			return true;
		} else if ( (bucket->slots[code] & HAT_Trie_TYPE) == HAT_Trie_type_array ) {
			if ( (cell = add_array(hat_trie_internal, &bucket->slots[code], buff, amt, 1)) != NULL ) {
				memcpy(cell, value, hat_trie_internal->aux);
				return true;
			} else
				return false;
		} else if ( (cell = hat_trie_add_pail (hat_trie_internal, &bucket->slots[code], buff, amt)) != NULL ) {
			memcpy(cell, value, hat_trie_internal->aux);
			return true;
		} else
			return false;
	}

	return false;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hat_trie_add_radix
 * Description   : Burst a HAT_Trie bucket node into HAT_Trie radix entry moving key over one offset.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container associated with the pail node to burst.
 *                 @radix    -
 *                 @buff     -
 *                 @max      -
 *                 @value    -
 * Return        : None.
 *******************************************************************************************************/

static void
hat_trie_add_radix (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* radix,
						  unsigned char* buff, unsigned int max, unsigned char* value)
{
	debug_printf_function_trace ("hat_trie_internal=%p,radix=%p,buff=%p,max=%u,value=%p",
		hat_trie_internal, radix, buff, max, value);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( radix != NULL );
	function_precondition ( buff != NULL );
	function_precondition ( value != NULL );

	void* cell;
	unsigned char ch;

	/* shorten key by 1 byte */

	if ( max )
		ch = buff[0];
	else
		ch = 0;

	/* if radix slot is empty, create new HAT_Trie array node */

	if ( !radix[ch] ) {
		cell = new_array(hat_trie_internal, &radix[ch], buff + 1, max ? max - 1 : 0);
		if ( hat_trie_internal->aux )
			memcpy(cell, value, hat_trie_internal->aux);
		return;
	}

	/* otherwise, add to existing node */

	do switch ( radix[ch] & HAT_Trie_TYPE ) {

	case HAT_Trie_type_bucket:
	  if ( hat_trie_add_bucket (hat_trie_internal, &radix[ch], buff + 1, max - 1, value) )
		return;

	  hat_trie_burst_bucket (hat_trie_internal, &radix[ch]);
	  continue;

	case HAT_Trie_type_radix:
	  radix = (HAT_Trie_slot_t *) (radix[ch] & HAT_Trie_MASK);
	  hat_trie_add_radix (hat_trie_internal, radix, buff + 1, max - 1, value);
	  return;

	case HAT_Trie_type_array:
		if ( (cell = add_array(hat_trie_internal, &radix[ch], buff + 1, max - 1, 1)) != NULL ) {
			if ( hat_trie_internal->aux )
				memcpy(cell, value, hat_trie_internal->aux);
			return;
		}

		hat_trie_burst_array (hat_trie_internal, &radix[ch]);
		continue;

	case HAT_Trie_type_pail:
		if ( (cell = hat_trie_add_pail (hat_trie_internal, &radix[ch], buff + 1, max - 1)) != NULL ) {
			if ( hat_trie_internal->aux )
				memcpy(cell, value, hat_trie_internal->aux);
			return;
		}

	  hat_trie_burst_pail (hat_trie_internal, &radix[ch]);
	  continue;

	} while ( 1 );
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : hat_trie_burst_bucket
 * Description   : Decompose a full HAT_Trie bucket node into HAT_Trie radix node.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @hat_trie - The HAT Trie container associated with the pail node to burst.
 *                 @radix    -
 *                 @buff     -
 *                 @max      -
 *                 @value    -
 * Return        : None.
 **********************************************************************************************************/

static void
hat_trie_burst_bucket (_HAT_Trie_internal_t *const hat_trie_internal, HAT_Trie_slot_t* parent)
{
	debug_printf_function_trace ("hat_trie_internal=%p,parent=%p", hat_trie_internal, parent);

	function_precondition ( hat_trie_internal != NULL );
	function_precondition ( parent != NULL );

	HAT_Trie_pail_t* pail;
	HAT_Trie_bucket_t* bucket;
	HAT_Trie_slot_t* radix;
	HAT_Trie_base_t* base;
	unsigned int hash, idx;
	unsigned short tst, count;
	unsigned char len;

	bucket = (HAT_Trie_bucket_t *) (*parent & HAT_Trie_MASK);

	/* allocate new hat_trie_radix node */

	radix = allocate_node(hat_trie_internal, HAT_Trie_type_radix);
	*parent = (HAT_Trie_slot_t) radix | HAT_Trie_type_radix;

	for ( hash = 0; hash < HAT_BucketSlots; hash++ )
		if ( bucket->slots[hash] )
			switch ( bucket->slots[hash] & HAT_Trie_TYPE ) {
			case HAT_Trie_type_array:
				base = (HAT_Trie_base_t *) (bucket->slots[hash] & HAT_Trie_MASK);
				count = tst = 0;

				while ( tst < base->next ) {
					len = base->keys[tst++];
					if ( len > 0x7f )
						len &= 0x7f, len += base->keys[tst++] << 7;
					hat_trie_add_radix(hat_trie_internal, radix, base->keys + tst, len,
									  (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux);
					tst += len;
					count++;
				}

				free_node(hat_trie_internal, base, base->type);
				continue;

			case HAT_Trie_type_pail:
				pail = (HAT_Trie_pail_t *) (bucket->slots[hash] & HAT_Trie_MASK);

				for ( idx = 0; idx < HAT_PailMax; idx++ ) {
					base = (HAT_Trie_base_t *) (pail->array[idx] & HAT_Trie_MASK);

					if ( !base )
						continue;

	  				count = tst = 0;

					while ( tst < base->next ) {
						len = base->keys[tst++];

						if ( len > 0x7f )
							len &= 0x7f, len += base->keys[tst++] << 7;

						hat_trie_add_radix(hat_trie_internal, radix, base->keys + tst, len,
										  (unsigned char *) base + HAT_Trie_size[base->type] - (count + 1) * hat_trie_internal->aux);
						tst += len;
						count++;
					}

					free_node(hat_trie_internal, base, base->type);
				}

				free_node(hat_trie_internal, pail, HAT_Trie_type_pail);
			} /* switch */

	free_node(hat_trie_internal, bucket, HAT_Trie_type_bucket);
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : hat_trie_burst_bucket
 * Description   : Decompose a full HAT_Trie bucket node into HAT_Trie radix node.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @x -
 *                 @n - Number of elements.
 *                 @o -
 * Return        : None.
 **********************************************************************************************************/

static void
hat_trie_qsort (HAT_Trie_sort_t* x, int n, unsigned char o)
{
	debug_printf_function_trace ("x=%p,n=%d,o=%c", x, n, o);

	function_precondition ( x != NULL );

	HAT_Trie_sort_t swap;

	unsigned short skip, skipb, skipc, len;
	unsigned char pivot, chb, chc;
	int a, b, c, d, r;

	while ( n > 10 ) {
		a = n / 2;

		swap = x[0];
		x[0] = x[a];
		x[a] = swap;

		len = x[0].key[0];

		if ( len & 0x80 ) {
			len &= 0x7f;
			len += x[0].key[1];
			skip = 2;
		} else {
			skip = 1;
		}

		if ( len > o )
			pivot = x[0].key[o+skip];
		else
			pivot = 0;

		a = b = 1;
		c = d = n - 1;

		for ( ;; ) {
			while ( b <= c ) {
				len = x[b].key[0];

				if ( len & 0x80 ) {
					len &= 0x7f;
					len += x[b].key[1];
					skip = 2;
				} else {
					skip = 1;
				}

				if ( len > o )
					chb = x[b].key[o+skip];
				else
					chb = 0;
				if ( chb > pivot )
					break;
				if ( chb == pivot ) {
					swap = x[a];
					x[a++] = x[b];
					x[b] = swap;
				}
				b += 1;
			}

			while ( b <= c ) {
				len = x[c].key[0];

				if ( len & 0x80 ) {
					len &= 0x7f;
					len += x[c].key[1];
					skip = 2;
				} else {
					skip = 1;
				}

				if ( len > o )
					chc = x[c].key[o+skip];
				else
					chc = 0;

				if ( chc < pivot )
					break;

				if ( chc == pivot ) {
					swap = x[c];
					x[c] = x[d];
					x[d--] = swap;
				}
				c -= 1;
			}

			if ( b > c )
				break;

			swap = x[b];
			x[b++] = x[c];
			x[c--] = swap;
		}

		r = a < b-a ? a : b-a;
		vecswap(0, b-r, r, x);

		r = d-c < n-d-1 ? d-c : n-d-1;
		vecswap(b, n-r, r, x);

		if ( (r = d - c) != 0 )
			hat_trie_qsort(x + n - r, r, o);

		if ( (r = b - a) != 0 )
			hat_trie_qsort(x, r, o);

		len = x[r].key[0];

		if ( len & 0x80 ) {
			len &= 0x7f;
			len += x[r].key[1];
		}

		if ( len == o )
			return;

		n += a - d - 1;
		x += r;
		o += 1;
	}

	if ( n > 1 ) {
		a = 0;

		while ( ++a < n )
			for ( b = a; b > 0; b-- ) {
				chb = x[b-1].key[0];
				if ( chb & 0x80 ) {
					chb &= 0x7f;
					chb += x[b-1].key[1];
					skipb = 2;
				} else {
					skipb = 1;
				}

				chc = x[b].key[0];

				if ( chc & 0x80 ) {
					chc &= 0x7f;
					chc += x[b].key[1];
					skipc = 2;
				} else {
					skipc = 1;
				}

				r = o;
				d = 0;

				while ( r < chb && r < chc ) {
					d = x[b-1].key[r+skipb] - x[b].key[r+skipc];
					if ( d )
						break;
					else
						r++;
				}

				if ( d > 0 || (d == 0 && chb > chc) ) {
					swap = x[b];
					x[b] = x[b-1];
					x[b-1] = swap;
				}
			}
	}
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : hat_trie_strip_array
 * Description   : Strip out pointers from a HAT Trie array node to elements of the sorted array.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The HAT Trie cursor at which to strip an array node.
 *                 @slot   -
 *                 @list   -
 * Return        : None.
 **********************************************************************************************************/

static int
hat_trie_strip_array (HAT_Trie_cursor_t *const cursor, HAT_Trie_slot_t node, HAT_Trie_sort_t* list)
{
	debug_printf_function_trace ("cursor=%p,node=%lu,list=%p", cursor, node, list);

	function_precondition ( cursor != NULL );
	function_precondition ( list != NULL );

	HAT_Trie_base_t* base = (HAT_Trie_base_t *) (node & HAT_Trie_MASK);

	unsigned int size = HAT_Trie_size[base->type];
	unsigned short tst = 0;
	unsigned short count = 0;
	unsigned short len;

	while ( tst < base->next ) {

		list[count].slot = (unsigned char *) base + size - (count + 1) * cursor->aux;
		list[count].key = base->keys + tst;

		len = base->keys[tst++];

		if ( len & 0x80 ) {
			len &= 0x7f;
			len += base->keys[tst++] << 7;
		}

		tst += len;
		count++;
	}

  return count;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : hat_trie_strip_pail
 * Description   : Strip out pointers from a HAT Trie pail node.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The HAT Trie cursor at which to strip a pail node.
 *                 @slot   -
 *                 @list   -
 * Return        : None.
 **********************************************************************************************************/

static int
hat_trie_strip_pail (HAT_Trie_cursor_t *const cursor, HAT_Trie_slot_t node, HAT_Trie_sort_t* list)
{
	debug_printf_function_trace ("cursor=%p,node=%lu,list=%p", cursor, node, list);

	function_precondition ( cursor != NULL );
	function_precondition ( list != NULL );

	HAT_Trie_pail_t* pail = (HAT_Trie_pail_t *) (node & HAT_Trie_MASK);

	unsigned int total = 0;
	unsigned int idx;

	for ( idx = 0; idx < HAT_PailMax; idx++ )
		if ( pail->array[idx] )
			total += hat_trie_strip_array(cursor, pail->array[idx], list);

	return total;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : hat_trie_sort
 * Description   : Sort current bucket into cursor array -- Find and sort current node entry (either a
 *                 Bucket or an Array)
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @cursor - The HAT Trie cursor at which to strip a pail node.
 * Return        : None.
 **********************************************************************************************************/

static void
hat_trie_sort (HAT_Trie_cursor_t *const cursor)
{
	debug_printf_function_trace ("cursor=%p", cursor);

	function_precondition ( cursor != NULL );

	HAT_Trie_bucket_t* bucket;

	unsigned int idx;

	switch ( cursor->next[cursor->top] & HAT_Trie_TYPE ) {

	case HAT_Trie_type_array:
		cursor->count = hat_trie_strip_array(cursor, cursor->next[cursor->top], cursor->keys);
		break;

	case HAT_Trie_type_pail:
		cursor->count = hat_trie_strip_pail(cursor, cursor->next[cursor->top], cursor->keys);
		break;

	case HAT_Trie_type_bucket:
		bucket = (HAT_Trie_bucket_t *) (cursor->next[cursor->top] & HAT_Trie_MASK);
		cursor->count = 0;

		for ( idx = 0; idx < HAT_BucketSlots; idx++ )
			switch ( bucket->slots[idx] & HAT_Trie_TYPE ) {
			case HAT_Trie_type_array:
				cursor->count += hat_trie_strip_array(cursor, bucket->slots[idx], cursor->keys + cursor->count);
				continue;
			case HAT_Trie_type_pail:
				cursor->count += hat_trie_strip_pail(cursor, bucket->slots[idx], cursor->keys + cursor->count);
				continue;
			} /* switch */

		break;
	} /* switch */

	hat_trie_qsort(cursor->keys, cursor->count, 0);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : HAT_Trie_init
 * Description   : Initialize a newly allocated HAT_TRie and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new HAT Trie.
 ******************************************************************************************/

static HAT_Trie_t *
HAT_Trie_init (HAT_Trie_t *const hat_trie, status_t *const OUT out_status, int boot, int aux)
{
	debug_printf_function_trace ("hat_trie=%p,out_status=%p,boot=%d,aux=%d", hat_trie, out_status, boot, aux);

	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( hat_trie->Trie == NULL );	/* avoid memory leak */
	function_precondition ( out_status != NULL );

	const associative_container_t *const C = __lib_to_associative_container(hat_trie);

	function_precondition ( C->A != NULL );
	function_precondition ( C->A->allocate != NULL );

	const memory_allocator_t *const memory_allocator = C->A;

	_HAT_Trie_internal_t* hat_trie_internal = NULL;
	HAT_Trie_seg_t* seg = NULL;

	unsigned int amt, size = HAT_slot_size, round;
	int idx;

	for ( idx = 0; idx < boot; ++idx ) {
		if ( unlikely ( __uint_check_for_multiplication_overflow(size, 128) ) ) {
			*out_status = __sys_Status_ERROR_Overflow;
			return NULL;
		}
		size *= 128;
	}

	amt = sizeof(HAT_Trie_t) + size;

	if ( amt & (HAT_Trie_cache_line - 1) ) {
		amt |= HAT_Trie_cache_line - 1;
		amt++;
	}

	assert ( !__uint_check_for_addition_overflow(amt, HAT_seg) );

	if ( unlikely ( (seg = memory_allocator->allocate(memory_allocator, amt + HAT_seg)) == NULL ) )
		return NULL;

	seg->next = sizeof(*seg);
	seg->seg = NULL;

	if ( (round = (HAT_Trie_slot_t) seg & (HAT_Trie_cache_line - 1)) != 0 ) {
		assert ( !__uint_check_for_subtraction_underflow(HAT_Trie_cache_line, round) );
		assert ( !__uint_check_for_addition_overflow(seg->next, HAT_Trie_cache_line) );
		seg->next += HAT_Trie_cache_line - round;
	}

	assert ( !__ulong_check_for_addition_overflow((unsigned long)seg, HAT_seg) );

	hat_trie_internal = (_HAT_Trie_internal_t *) ((unsigned char *)seg + HAT_seg);

	memset(hat_trie_internal, 0, amt);

	hat_trie_internal->bootlvl = boot;
	hat_trie_internal->aux = aux;
	hat_trie_internal->seg = seg;

	hat_trie->Trie = hat_trie_internal;
	hat_trie->Trie->memory_allocator = memory_allocator;

	if ( !boot )
		*hat_trie_internal->root = (HAT_Trie_slot_t) allocate_node(hat_trie_internal, HAT_Trie_type_bucket) | HAT_Trie_type_bucket;

	function_postcondition ( hat_trie->Trie != NULL );

	return hat_trie;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : HAT_Trie_deinit
 * Description   : Reverse work done by the HAT_Trie_init function.
 ******************************************************************************************/

static HAT_Trie_t *
HAT_Trie_deinit (HAT_Trie_t *const hat_trie)
{
	debug_printf_function_trace ("hat_trie=%p", hat_trie);
	function_precondition ( __object_is_hat_trie(hat_trie) );
	function_precondition ( hat_trie->Trie != NULL );
	return hat_trie;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************
 * Function Name : keycmp
 * Description   : The callback comparator for the sorting algorithm (qsort).
 * -------------------------------------------------------------------------------------------
 * Return        : Relative lexically order index -- > 0 if @str1 is lexically after @str2
 *                                                   < 0 if @str1 is lexically before @str2
 *                                                   == 0 if @str1 is the same as @str2
 *********************************************************************************************/

static int keycmp (const unsigned char* str1, const unsigned char* str2, unsigned int len)
{
	function_precondition ( str1 != NULL );
	function_precondition ( str2 != NULL );

	while ( len & (HAT_slot_size - 1) )
		if ( len--, str1[len] != str2[len] )
			return 1;

	while ( len )
		if ( *(HAT_Trie_slot_t *) str1 != *(HAT_Trie_slot_t *) str2 ) {
			return 1;
		} else {
			str1 += HAT_slot_size;
			str2 += HAT_slot_size;
			len -= HAT_slot_size;
		}

	return 0;
}

/* ___________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************
 * Function Name : compute_hashcode
 * Description   : Compute the hash code for a given key.
 * --------------------------------------------------------------------
 * Parameters    : @string - The string to compute hash code for.
 * Return        : The hash code of @string.
 **********************************************************************/

static unsigned int compute_hashcode (const unsigned char* string, unsigned int length)
{
	debug_printf_function_trace ("string=%p,length=%u", string, length);

	function_precondition ( string != NULL );

	unsigned int hash = length;

	while ( length-- )
		hash += (hash << 5) + (hash >> 27) + *string++;

	return hash;
}

/* ________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************
 * Function Name : vecswap
 * Description   : Ternery quick sort of cursor's keys modelled after
 *                 R Sedgewick's "Quicksort with 3-way partitioning"
 * -------------------------------------------------------------------------
 * Parameters    : @i - The starting poisition.
 *                 @j - The end position.
 *                 @n - The number of elements to swap.
 *                 @x - The vector whose elements are to be swapped.
 * Return        : None.
 ***************************************************************************/

static void vecswap (int i, int j, int n, HAT_Trie_sort_t* x)
{
	function_precondition ( x != NULL );

	HAT_Trie_sort_t swap;

	while ( n-- ) {
		swap = x[i];
		x[i++] = x[j];
		x[j++] = swap;
	}
}

static int
key_is_greater (HAT_Trie_cursor_t *const cursor, const unsigned char* string, const unsigned int length)
{
	debug_printf_function_trace ("cursor=%p,string=%p,length=%u", cursor, string, length);

	function_precondition ( cursor != NULL );
	function_precondition ( string != NULL );

	unsigned char len;

	/*	find first key >= given key */

	for ( cursor->idx = 0; cursor->idx < cursor->count; ++cursor->idx ) {
		len = cursor->keys[cursor->idx].key[0];
		if ( memcmp(cursor->keys[cursor->idx].key + 1, string, len > length ? length : len) )
			continue;
		if ( len >= length )
			return 1;
	}

	/*	given key > every key in bucket */
	return HAT_Trie_cursor_next(cursor);
}

static unsigned int _strlen (const unsigned char* string)
{
	function_precondition ( string != NULL );
	unsigned int length = 0;
	while ( *string++ != '\0' ) length++;
	return length;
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
 * Function Name : HAT_Trie_constructor (HAT_Trie::constructor)
 * Description   : This is the constructor function for the container class HAT Trie.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class HAT_Trie to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed HAT_Trie.
 *                 @parent - The parent of the constructed HAT_Trie or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the HAT_Trie.
 * Return        : A pointer to the newly initialized HAT Trie container.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed HAT_Trie, therefore the memory for the HAT_Trie (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
HAT_Trie_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,vargs=%p", self, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	HAT_Trie_t *const self_HAT_Trie = self;
	const __oca_HAT_Trie_construction_arguments_t *const htca = (__oca_HAT_Trie_construction_arguments_t *) vargs;

	/* construction of the Bplus_tree's part of the object */
	return HAT_Trie_init (self_HAT_Trie, status, htca->boot, htca->aux);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : HAT_Trie_destructor (HAT_Trie::destructor)
 * Description   : This is the destructor function for the class HAT_Trie.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the HAT_Trie_t class to be destroyed.
 * Return        : A pointer to a constructed B+ tree (HAT_Trie_t whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
HAT_Trie_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	HAT_Trie_deinit(self);
}

static void *
HAT_Trie_container_insert (associative_container_t* C, void* key, void* e)
{
	debug_printf_function_trace("C=%p,e=%p", C, e);
	function_precondition ( C != NULL );
//	HAT_Trie_t *const trie = static_cast(HAT_Trie_t*,C);
//	return HAT_Trie_insert_string(tree, (void*)key, (void*)e);
	return NULL;
}

static void *
HAT_Trie_container_remove (associative_container_t* C, void* key)
{
	debug_printf_function_trace("C=%p", C);
	function_precondition ( C != NULL );
//	HAT_Trie_t *const trie = static_cast(HAT_Trie_t*,C);
//	return HAT_Trie_remove(trie, (void*)key);
	return NULL;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
