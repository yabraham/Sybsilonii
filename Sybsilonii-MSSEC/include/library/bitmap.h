
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitmap.h                                                                        **
 **  Description: The bitmap data structure for bit data access with utility functions.           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   Bitmap is a simple bits array data structure that compactly stores bits and can exploit     **
 **   bit-level parallelism in hardware and vectorized parallelism (ILP) to perform operations    **
 **   efficiently. The bitmap is implemented using an an array of words and can be used as        **
 **   a mapping from some domain to bits, that is, values which are zero or one.                  **
 **   If the number of bits of the bitmap does not divide evently by the number of bits that      **
 **   are comprise the bitmap (depended on the word-length) there will be some internal           **
 **   fragmentation but in most situations it will be rather negligible.                          **
 **   Each bit in the bitmap is manipulated the usual way with bitwise primitive such as OR,      **
 **   AND, NOT and XOR.                                                                           **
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
 * LERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_BITMAP_H__ )
#define __SYBSILONII_LIBRARY_BITMAP_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <runtime-type-system.h>
#include <memory_allocator.h>
#include <string.h>
#include <limits.h>
#include <utilities/function_macros.h>
#include <vectorization/vector_types.h>
#include <vectorization/vector_primitives.h>
#include <utilities/bits_manipulation.h>
#include <utilities/round_up_down.h>
#include <utilities/bitsop_doz_max_min.h>
#include <utilities/bitsop_ffs_fls.h>
#include <utilities/bitsop_ffz_flz.h>
#include <system/byte_ordering.h>
#include <atomic.h>
#include <assertion.h>
#include <error-handling/error.h>
#include <debug/debug_trace_print.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef BITS_IN_LONG
#	define BITS_IN_LONG	(sizeof(long) * BITS_IN_BYTE)
#endif /* BITS_IN_LONG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct bitmap {
	unsigned long							bitlen;
	union {
		const memory_allocator_t	*	dynsel;
		const memory_allocator_t	*	A;
	};
} bitmap_t;

typedef struct static_bitmap {
	unsigned long						bitlen;
	const memory_allocator_t	*	dynsel;
	unsigned long						va[];
} static_bitmap_t;

typedef struct dynamic_bitmap {
	unsigned long						bitlen;
	const memory_allocator_t	*	A;
	unsigned long					*	vp;
} dynamic_bitmap_t;

_Static_assert(sizeof(static_bitmap_t) == sizeof(bitmap_t), "Expected the layout of static_bitmap_t and bitmap_t to be the same.");
_Static_assert(sizeof(dynamic_bitmap_t) - sizeof(void*) == sizeof(bitmap_t), "Expected the layout of static_bitmap_t and bitmap_t to be the same.");

#define declare_static_bitmap(_bitmap,_nbits)													\
	struct {																									\
		const unsigned long			bitlen;															\
		const memory_allocator_t*	dynsel;															\
		unsigned long 					va [divide_round_up((_nbits), BITS_IN_LONG)];		\
	} _bitmap

#define declare_static_bitmap_aligned(_bitmap,_nbits,_align)								\
	struct {																									\
		const unsigned long			bitlen;															\
		const memory_allocator_t*	dynsel;															\
		unsigned long 					va [divide_round_up((_nbits), BITS_IN_LONG)];		\
	} _align _bitmap

#define declare_static_bitmap_variable(_bitmap)													\
	struct {																									\
		const unsigned long			bitlen;															\
		const memory_allocator_t*	dynsel;															\
		unsigned long 					va [];															\
	} _bitmap

#define declare_static_bitmap_variable_aligned(_bitmap,_align)								\
	struct {																									\
		const unsigned long			bitlen;															\
		const memory_allocator_t*	dynsel;															\
		unsigned long 					va [];															\
	} _align _bitmap

#define define_static_bitmap(_bitmap,_nbits)							\
	declare_static_bitmap((_bitmap),(_nbits)) =						\
		{ .bitlen = (_nbits), .dynsel = NULL, .va = { 0 }, }

#ifndef numoflongs_of_bitlen
#	define numoflongs_of_bitlen(_nbits)	(divide_round_up((_nbits), BITS_IN_LONG))
#endif /* numoflongs */
#ifndef numofbytes_of_bitlen
#	define numofbytes_of_bitlen(_nbits)	(divide_round_up((_nbits), BITS_IN_BYTE))
#endif /* numofbytes */

#define bitmap_numofbits(_bitmap)	((_bitmap)->bitlen)
#define bitmap_numofbytes(_bitmap)	(numofbytes_of_bitlen(bitmap_numofbits(_bitmap)))
#define bitmap_numoflongs(_bitmap)	(numoflongs_of_bitlen(bitmap_numofbits(_bitmap)))
#define bitmap_sizeof_inxv(_bitmap)	(bitmap_numoflongs(_bitmap) * sizeof(long))
#define bitmap_sizeof(_bitmap)		(sizeof(*(_bitmap)) + bitmap_sizeof_inxv(_bitmap))

#define static_bitmap_required_memory(_nbits)	\
	(sizeof(static_bitmap_t) + (numoflongs_of_bitlen((_nbits)) * sizeof(long)))

#define dynamic_bitmap_required_memory(_nbits)	\
	(sizeof(dynamic_bitmap_t) + (numoflongs_of_bitlen((_nbits)) * sizeof(long)))

#define bitmap_static_cast(_bitmap) 																					\
	(static_cast(bitmap_t*,(_bitmap))->dynsel == NULL ?															\
		static_cast(static_bitmap_t*,(_bitmap))->va : static_cast(dynamic_bitmap_t*,(_bitmap))->vp)

#define bitmap_test_bit_end(_bitmap,_bit)	\
	((_bit) >= bitmap_numofbits(_bitmap))

#define ACCEPTED_SIZE_BYTES(_T)	\
	(sizeof(_T) == 2 || sizeof(_T) == 4 || sizeof(_T) == 8 || sizeof(_T) == 16 || sizeof(_T) == 32 ||	\
	 sizeof(_T) == 64 || sizeof(_T) == 128)
#define ACCEPTED_SIZE_BITS(_nbits)	\
	((_nbits) == 8 || (_nbits) == 16 || (_nbits) == 32 || (_nbits) == 64 || (_nbits) == 128)	|| (_nbits) == 256 ||	\
	((_nbits) == 512 || (_nbits) == 1024 || (_nbits) == 2048 || (_nbits) == 4096 || (_nbits) == 8192)

_Static_assert(ACCEPTED_SIZE_BYTES(long), "Expected the number of bytes in the target architecture word length (long) to be a power of 2.");
_Static_assert(ACCEPTED_SIZE_BITS(BITS_IN_LONG), "Expected the number of bits in the target architecture word length (long) to be a power of 2.");
_Static_assert(ACCEPTED_SIZE_BYTES(vector_typeof(ulong)), "Expected the sizeof(vector_typeof(ulong)) to be a power of 2.");

#undef ACCEPTED_SIZE_BYTES
#undef ACCEPTED_SIZE_BITS

#define bitmap_NOTFOUND(_bitmap)	bitmap_numofbits(_bitmap)
#define bitmap_TOOSMALL(_bitmap)	(-1)

#define bitmap_bit_block_idx(_bit)	((_bit) & (BITS_IN_LONG - 1))
#define bitmap_bit(_bit)				(1LU << bitmap_bit_block_idx(_bit))

#define bitmap_first_long_mask(sbit)	(~0UL << ((sbit) & (BITS_IN_LONG - 1)))
#define bitmap_last_long_mask(_nbits)	(~0UL >> (-(_nbits) & (BITS_IN_LONG - 1)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * _______________________________________________________________________________________________________
 * Allocation and deallocation of dynamic bitmaps and other dynamic bitmap-related functions:
 */
static inline dynamic_bitmap_t* dynamic_bitmap_init (dynamic_bitmap_t* bitmap, unsigned long nr_bits, const memory_allocator_t* allocator);
static inline dynamic_bitmap_t* dynamic_bitmap_init_at (dynamic_bitmap_t* bitmap, unsigned long nr_bits, unsigned long* mem);
static inline dynamic_bitmap_t* dynamic_bitmap_allocate (const memory_allocator_t* A, const unsigned long bitlen);

static inline void dynamic_bitmap_delete (dynamic_bitmap_t* bitmap);
static inline void dynamic_bitmap_deinit (dynamic_bitmap_t* bitmap);

static inline dynamic_bitmap_t* dynamic_bitmap_resize (dynamic_bitmap_t* bitmap, unsigned long new_nr_bits);

static inline const memory_allocator_t* dynamic_bitmap_allocator (const dynamic_bitmap_t* bitmap);

/* be sure to use the following only with static bitmaps (i.e. the v member is an array and -not- a pointer) */
#define static_bitmap_init(_bitmap)																			\
	{																													\
		* ((memory_allocator_t**) &((_bitmap)->dynsel)) = NULL;										\
		*((unsigned long*) &((_bitmap)->bitlen)) = sizeof((_bitmap)->va) * BITS_IN_BYTE;		\
	}

#define static_bitmap_init_at(_mem,_nbits)							\
	{																				\
		* ((memory_allocator_t**) &((_mem)->dynsel)) = NULL;		\
		* ((unsigned long*) &((_mem)->bitlen)) = (_nbits);			\
	}

static inline dynamic_bitmap_t*
dynamic_bitmap_init (dynamic_bitmap_t *const bitmap, unsigned long nr_bits, const memory_allocator_t *const A)
{
	function_precondition ( bitmap != NULL );
	function_precondition ( A != NULL );
	function_precondition ( nr_bits > 0 );

	bitmap->vp		= A->allocate(A, numofbytes_of_bitlen(nr_bits));
	bitmap->bitlen	= nr_bits;
	bitmap->A		= A;

	return likely ( bitmap->vp != NULL ) ? bitmap : NULL;
}

static inline dynamic_bitmap_t*
dynamic_bitmap_init_at (dynamic_bitmap_t *const bitmap, unsigned long nr_bits, unsigned long *const mem)
{
	function_precondition ( bitmap != NULL );

	static const memory_allocator_t null_allocator;

	bitmap->vp		= mem;
	bitmap->bitlen	= nr_bits;
	bitmap->A		= &null_allocator;

	return bitmap;
}

static inline dynamic_bitmap_t*
dynamic_bitmap_resize (dynamic_bitmap_t* bitmap, unsigned long new_nr_bits)
{
	function_precondition ( bitmap != NULL );
	function_precondition ( bitmap->A != NULL );
	function_precondition ( bitmap->A->reallocate != NULL );

	if ( bitmap_numofbytes(bitmap) == numofbytes_of_bitlen(new_nr_bits) )
		return bitmap;

	const memory_allocator_t *const A = bitmap->A;

	unsigned long * vp = A->reallocate(A, bitmap->vp, numofbytes_of_bitlen(new_nr_bits));

	if ( unlikely ( vp == NULL ) )
		return NULL;

	bitmap->vp		= vp;
	bitmap->bitlen	= new_nr_bits;

	return bitmap;
}

/*
 * _______________________________________________________________________________________________________
 * Bitmap utility and manipulation functions:
 */

static inline unsigned long bitmap_length (const void* bitmap);

static inline void bitmap_copy (void* dst_bitmap, const void* src_bitmap);
static inline void bitmap_copy_from_bitmask (void* dst_bitmap, const unsigned long* src_bitmask, unsigned long len);

static inline bool bitmap_test_equal (const void* bitmap1, const void* bitmap2);
static inline bool bitmap_test_similar (const void* bitmap1, const void* bitmap2);
static inline bool bitmap_test_cleared (const void* bitmap);
static inline bool bitmap_test_fullyset (const void* bitmap);
static inline bool bitmap_test_powerof2 (const void* bitmap);
static inline bool bitmap_test_all_1s_or_0 (const void* bitmap);

static inline bool bitmap_test_intersects (const void* bitmap1, const void* bitmap2);
static inline bool bitmap_test_subset (const void* bitmap1, const void* bitmap2);

static inline int bitmap_test_bit_set (const void* bitmap, unsigned long bit);
static inline int bitmap_test_bit_cleared (const void* bitmap, unsigned long bit);

static inline int bitmap_test_nr_bits_set (const void* bitmap, unsigned long bit, unsigned long length);
static inline int bitmap_test_nr_bits_cleared (const void* bitmap, unsigned long bit, unsigned long length);

static inline int bitmap_test_bit_range_set (const void* bitmap, unsigned long start_bit, unsigned long end_bit);
static inline int bitmap_test_bit_range_cleared (const void* bitmap, unsigned long start_bit, unsigned long end_bit);

static inline void bitmap_set_all_bits (void* bitmap);
#define bitmap_set(_bitmap) bitmap_set_all_bits(_bitmap)
#define bitmap_fill(_bitmap) bitmap_set_all_bits(_bitmap)
static inline void bitmap_clear_all_bits (void* bitmap);
#define bitmap_reset(_bitmap) bitmap_clear_all_bits(_bitmap)

static inline status_t bitmap_set_bit (void* bitmap, unsigned long bit);
static inline status_t bitmap_clear_bit (void* bitmap, unsigned long bit);

static inline int bitmap_atomic_set_bit (void* bitmap, unsigned long bit);
static inline int bitmap_atomic_clear_bit (void* bitmap, unsigned long bit);

static inline int bitmap_test_and_set_bit (void* bitmap, unsigned long bit);
static inline int bitmap_test_and_clear_bit (void* bitmap, unsigned long bit);

static inline int bitmap_atomic_test_and_set_bit (void* bitmap, unsigned long bit);
static inline int bitmap_atomic_test_and_clear_bit (void* bitmap, unsigned long bit);

static inline status_t bitmap_set_nr_bits (void* bitmap, unsigned long bit, unsigned long len);
static inline status_t bitmap_clear_nr_bits (void* bitmap, unsigned long bit, unsigned long len);
static inline status_t bitmap_set_bit_range (void* bitmap, unsigned long start_bit, unsigned long end_bit);
static inline status_t bitmap_clear_bit_range (void* bitmap, unsigned long start_bit, unsigned long end_bit);

static inline int bitmap_atomic_test_and_set_nr_bits (void* bitmap, unsigned long bit, unsigned long len);
static inline int bitmap_atomic_test_and_clear_nr_bits (void* bitmap, unsigned long bit, unsigned long len);
static inline int bitmap_atomic_test_and_set_bit_range (void* bitmap, unsigned long start_bit, unsigned long end_bit);
static inline int bitmap_atomic_test_and_clear_bit_range (void* bitmap, unsigned long start_bit, unsigned long end_bit);

static inline unsigned long bitmap_ffs (const void *const bitmap);
static inline unsigned long bitmap_fls (const void *const bitmap);
static inline unsigned long bitmap_ffz (const void *const bitmap);
static inline unsigned long bitmap_flz (const void *const bitmap);

static inline unsigned long bitmap_ffs_from_bit (const void *const bitmap, unsigned long bit);
static inline unsigned long bitmap_ffs_up_to_bit (const void *const bitmap, unsigned long bit);

//static inline unsigned long bitmap_fls_from_bit (const void *const bitmap, unsigned long bit);
static inline unsigned long bitmap_fls_up_to_bit (const void *const bitmap, unsigned long bit);

static inline unsigned long bitmap_ffz_from_bit (const void *const bitmap, unsigned long bit);
static inline unsigned long bitmap_ffz_up_to_bit (const void *const bitmap, unsigned long bit);

//static inline unsigned long bitmap_fls_from_bit (const void *const bitmap, unsigned long bit);
static inline unsigned long bitmap_flz_up_to_bit (const void *const bitmap, unsigned long bit);

static inline unsigned long bitmap_ffs_in_range (const void *const bitmap, unsigned long start_bit, unsigned long end_bit);
static inline unsigned long bitmap_fls_in_range (const void *const bitmap, unsigned long start_bit, unsigned long end_bit);
static inline unsigned long bitmap_ffz_in_range (const void *const bitmap, unsigned long start_bit, unsigned long end_bit);
static inline unsigned long bitmap_flz_in_range (const void *const bitmap, unsigned long start_bit, unsigned long end_bit);

static inline unsigned long bitmap_find_1s_block (const void* bitmap, unsigned long start_bit, unsigned long bitblklen);
static inline unsigned long bitmap_find_0s_block (const void* bitmap, unsigned long start_bit, unsigned long bitblklen);

static inline void bitmap_invert (const void* bitmap, void* result_bitmap);
#define bitmap_complement(_bitmap, _result_bitmap) bitmap_invert((_bitmap), (_result_bitmap))
static inline void bitmap_and (const void* bitmap1, const void* bitmap2, void* result_bitmap);
static inline void bitmap_or (const void* bitmap1, const void* bitmap2, void* result_bitmap);
static inline void bitmap_xor (const void* bitmap1, const void* bitmap2, void* result_bitmap);

static inline void bitmap_shift_left (const void* bitmap, void* result_bitmap, unsigned long n);
static inline void bitmap_shift_right (const void* bitmap, void* result_bitmap, unsigned long n);

static inline void bitmap_rotate_left (const void* bitmap, void* result_bitmap, unsigned long n);
static inline void bitmap_rotate_right (const void* bitmap, void* result_bitmap, unsigned long n);

static inline void bitmap_flip_bits (const void* bitmap, void* result_bitmap);
static inline void bitmap_turnoff_rightmost_1bit (const void* bitmap, void* result_bitmap);
static inline void bitmap_turnoff_rightmost_string_1bit (const void* bitmap, void* result_bitmap);
static inline void bitmap_turnon_rightmost_0bit (const void* bitmap, void* result_bitmap);
static inline void bitmap_isolate_rightmost_1bit (const void* bitmap, void* result_bitmap);
static inline void bitmap_isolate_rightmost_0bit (const void* bitmap, void* result_bitmap);
static inline void bitmap_form_mask_trail_0s (const void* bitmap, void* result_bitmap);
static inline void bitmap_form_mask_rightmost_1bit_trail_0s (const void* bitmap, void* result_bitmap);
static inline void bitmap_propagate_rightmost_1bit (const void* bitmap, void* result_bitmap);

static inline void bitmap_translate_to_little_endian (const void* bitmap, void* result_bitmap);
static inline void bitmap_translate_to_big_endian (const void* bitmap, void* result_bitmap);
static inline void bitmap_translate_le_to_cpu_endianess (const void* bitmap, void* result_bitmap);
static inline void bitmap_translate_be_to_cpu_endianess (const void* bitmap, void* result_bitmap);

static inline void bitmap_copy_from_u16_array (void* bitmap, const uint16_t* array, size_t array_len);
static inline void bitmap_copy_to_u16_array (const void* bitmap, uint16_t* array, size_t array_len);
static inline void bitmap_copy_from_u32_array (void* bitmap, const uint32_t* array, size_t array_len);
static inline void bitmap_copy_to_u32_array (const void* bitmap, uint32_t* array, size_t array_len);

static inline void bitmap_fold (const void* bitmap, void* result_bitmap);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : dynamic_bitmap_allocate
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Create a new dynamic_bitmap container / link block for sequential forward and backward data access.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new dynamic_bitmap to create in the containers namespace.
 *                 @allocator  - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dynamic_bitmap or NULL in case of insufficient allocator's space.
 *********************************************************************************************************************/

static inline dynamic_bitmap_t*
dynamic_bitmap_allocate (const memory_allocator_t *const A, const unsigned long bitlen)
{
	debug_printf_function_trace("A=%p,bitlen=%lu", A, bitlen);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( bitlen > 0 );

	dynamic_bitmap_t *const	bitmap = A->allocate(A, sizeof(*bitmap));

	if ( unlikely ( bitmap == NULL ) )
		return NULL;

	const unsigned long size = numofbytes_of_bitlen(bitlen);

	bitmap->A		= A;
	bitmap->vp		= A->allocate(A, size);
	bitmap->bitlen	= bitlen;

	if ( unlikely ( bitmap->vp == NULL ) )
		return NULL;

	memset(bitmap->vp, 0, size);

	return bitmap;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_bitmap_delete
 * Description   : Delete a dynamic_bitmap container / link and release associated resources.
 * Parameters    : @B - The dynamic_bitmap to delete.
 *******************************************************************************************************/

static inline void
dynamic_bitmap_delete (dynamic_bitmap_t *const bitmap)
{
	debug_printf_function_trace("bitmap=%p", bitmap);

	function_precondition ( bitmap != NULL );
	function_precondition ( bitmap->A != NULL );
	function_precondition ( bitmap->A->free != NULL );

	const memory_allocator_t *const A = bitmap->A;

	A->free(A, bitmap->vp), bitmap->vp = NULL;
	A->free(A, bitmap);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dynamic_bitmap_deinit
 * Description   : Undo ‘dynamic_bitmap_init’
 * Parameters    : @B - The dynamic_bitmap to deinitialize.
 *******************************************************************************************************/

static inline void
dynamic_bitmap_deinit (dynamic_bitmap_t *const bitmap)
{
	debug_printf_function_trace("bitmap=%p", bitmap);
	const memory_allocator_t *const A = bitmap->A;
	A->free(A, bitmap->vp), bitmap->vp = NULL;
}

/*******************************************************************************************************
 * Function Name : dynamic_bitmap_allocator
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the memory allocator of the given dynamic_bitmap.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @B - The dynamic_bitmap whose number of elements is requested.
 * Return        : The number of elements in the given dynamic_bitmap.
 *******************************************************************************************************/

static inline const memory_allocator_t *
dynamic_bitmap_allocator (const dynamic_bitmap_t *const bitmap)
{
	debug_printf_function_trace("bitmap=%p", bitmap);
	function_precondition ( bitmap != NULL );
	return bitmap->A;
}

/*******************************************************************************************************
 * Function Name : bitmap_length
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the bit length of the given bitmap @B.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @B - The_bitmap whose number of elements is requested.
 * Return        : The number of elements in the given bitmap.
 *******************************************************************************************************/

static inline unsigned long
bitmap_length (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);
	function_precondition ( _bitmap != NULL );
	const bitmap_t *const bitmap = _bitmap;
	return bitmap->bitlen;
}

static inline bool
__bitmap_test_equal (const bitmap_t *const bitmap1, const bitmap_t *const bitmap2, unsigned int nbits)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p,nbits=%u", bitmap1, bitmap2, nbits);

	function_precondition ( bitmap1 != NULL );
	function_precondition ( bitmap2 != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */
	function_precondition ( nbits > 0 );

	const unsigned long	*	bitmap1v	= bitmap_static_cast(bitmap1);
	const unsigned long	*	bitmap2v	= bitmap_static_cast(bitmap2);
	const unsigned int		nr_longs	= nbits / BITS_IN_LONG;				/* converted to shift right by (good) optimizers */

	for ( unsigned int idx = 0; idx < nr_longs; ++idx )
		if ( bitmap1v[idx] != bitmap2v[idx] )
			return false;

	if ( bitmap_bit_block_idx(nbits))
		if ( (bitmap1v[nr_longs] ^ bitmap2v[nr_longs]) & bitmap_last_long_mask(nbits) )
			return false;

	return true;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_test_{equal|similar}
 * Description   : Check two bitmaps for equality (equal bits) and similarity (equal bits -and- equal lengths).
 *********************************************************************************************************************/

static inline bool
bitmap_test_equal (const void *const bp1, const void *const bp2)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p", bp1, bp2);

	const bitmap_t *const bitmap1 = bp1;
	const bitmap_t *const bitmap2 = bp2;

	function_precondition ( bitmap1 != NULL );
	function_precondition ( bitmap2 != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bitmap1->bitlen != bitmap2->bitlen )
		return 0;

	return __bitmap_test_equal(bitmap1, bitmap2, bitmap1->bitlen);
}

static inline bool
bitmap_test_similar (const void *const bp1, const void *const bp2)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p", bp1, bp2);

	const bitmap_t *const bitmap1 = bp1;
	const bitmap_t *const bitmap2 = bp2;

	function_precondition ( bitmap1 != NULL );
	function_precondition ( bitmap2 != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	return __bitmap_test_equal(bitmap1, bitmap2, min(bitmap_numofbits(bitmap1), bitmap_numofbits(bitmap2)));
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_test_bit_{set|cleared}
 * Description    : Check whether the bit @bit is turned on / off in the bitmap @bitmap.
 *********************************************************************************************************************/

static inline int
bitmap_test_bit_set (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */

	if ( idx >= bitmap_numoflongs(bitmap) )
		return -1;

	return (bitmapv[idx] & (1UL << (bit - idx * BITS_IN_LONG))) != 0;
}

static inline int
bitmap_test_bit_cleared (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */

	if ( idx >= bitmap_numoflongs(bitmap) )
		return -1;

	return (bitmapv[idx] & (1UL << (bit - idx * BITS_IN_LONG))) == 0;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_test_bit_range_{set|cleared}
 * Description    : Check whether the bits in the range [@sbit,@ebit] are turned on / off in the bitmap @bitmap.
 *********************************************************************************************************************/

static inline int
bitmap_test_bit_range_set (const void *const _bitmap, const unsigned long start_bit, const unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);
	function_precondition ( end_bit >= start_bit );
	return bitmap_test_nr_bits_set (_bitmap, start_bit, end_bit - start_bit + 1);
}

static inline int
bitmap_test_bit_range_cleared (const void *const _bitmap, const unsigned long start_bit, const unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);
	function_precondition ( end_bit >= start_bit );
	return bitmap_test_nr_bits_cleared (_bitmap, start_bit, end_bit - start_bit + 1);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_test_{cleared|fullyset}
 * Description    : Check whether a bitmap is fully cleared (all bits are 0's) / fully set (all bits are 1's).
 *********************************************************************************************************************/

static inline bool
bitmap_test_cleared (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		if ( bitmapv[idx] != 0 )
			return 0;

	return 1;
}

static inline bool
bitmap_test_fullyset (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		if ( bitmapv[idx] != ~0UL )
			return 0;

	return 1;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_{set|cleared}_all_bits
 * Description    : Set or clear all bits of a given bitmap (changed all bits to 1 and 0 respectively)
 *********************************************************************************************************************/

static inline void
bitmap_set_all_bits (void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	/* For performance purposes but esp. for ease of implementation set all of the bitmap's array elements
	 * and not just the bits in the range [0..bitlen).
	 * (The bitmap is an array of longs of size >= round_up(bitlen/BITS_IN_LONG) and so writing beyond bitlen
	 * should be perfectly fine.) */
	memset(bitmap_static_cast(bitmap), ~0, bitmap_sizeof_inxv(bitmap));
}

static inline void
bitmap_clear_all_bits (void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	/* For performance purposes but esp. for ease of implementation clear all of the bitmap's array elements
	 * and not just the bits in the range [0..bitlen).
	 * (The bitmap is an array of longs of size >= round_up(bitlen/BITS_IN_LONG) and so writing beyond bitlen
	 * should be perfectly fine.) */
	memset(bitmap_static_cast(bitmap), 0, bitmap_sizeof_inxv(bitmap));
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_{set|clear}_bit
 * Description   : Set or clear a single bit of a given bitmap (changed the bit to 1 or 0 respectively)
 *********************************************************************************************************************/

static inline status_t
bitmap_set_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return __sys_Status_ERROR_Out_Of_Bounds;

	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	bitmapv[idx] |= 1UL << (bit - idx * BITS_IN_LONG);

	return SUCCESS;
}

static inline status_t
bitmap_clear_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return __sys_Status_ERROR_Out_Of_Bounds;

	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	bitmapv[idx] &= ~(1UL << (bit - idx * BITS_IN_LONG));

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_atomic_{set|clear}_bit
 * Description    : Atomically set / clear a bit @bit in @bitmap.
 *********************************************************************************************************************/

static inline int
bitmap_atomic_set_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return -1;

	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	return atomic_set_bit(&bitmapv[idx], bit - idx * BITS_IN_LONG);	/* bit - idx * BITS_IN_LONG = bit - int(bit / BITS_IN_LONG) * BITS_IN_LONG >= 0 */
}

static inline int
bitmap_atomic_clear_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return -1;

	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	return atomic_clear_bit(&bitmapv[idx], bit - idx * BITS_IN_LONG); /* bit - idx * BITS_IN_LONG = bit - int(bit / BITS_IN_LONG) * BITS_IN_LONG >= 0 */
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_test_and_{set|clear}_bit
 * Description    : Test if a given bit @bit in @bitmap is set / cleared and set / clear it
 *********************************************************************************************************************/

static inline int
bitmap_test_and_set_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);
	if ( bitmap_test_bit_cleared(_bitmap, bit) ) return ( bitmap_set_bit(_bitmap, bit) == SUCCESS ) ? 1 : 0;
	return 0;
}

static inline int
bitmap_test_and_clear_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);
	if ( bitmap_test_bit_set(_bitmap, bit) ) return ( bitmap_clear_bit(_bitmap, bit) == SUCCESS ) ? 1 : 0;
	return 0;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_atomic_test_and_{set|clear}_bit
 * Description    : Atomically test if a given bit @bit in @bitmap is set / cleared and set / clear it
 *********************************************************************************************************************/

static inline int
bitmap_atomic_test_and_set_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return -1;

	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	return atomic_test_and_set_bit(&bitmapv[idx], bit - idx * BITS_IN_LONG);	/* bit - idx * BITS_IN_LONG = bit - int(bit / BITS_IN_LONG) * BITS_IN_LONG >= 0 */
}

static inline int
bitmap_atomic_test_and_clear_bit (void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return -1;

	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	return atomic_test_and_clear_bit(&bitmapv[idx], bit - idx * BITS_IN_LONG); /* bit - idx * BITS_IN_LONG = bit - int(bit / BITS_IN_LONG) * BITS_IN_LONG >= 0 */
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_{set|clear}_bit_range
 * Description    : Set or clear a range [@start_bit,@end_bit] of bits of a given bitmap.
 *********************************************************************************************************************/

static inline status_t
bitmap_set_bit_range (void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);
	function_precondition ( end_bit >= start_bit );
	return bitmap_set_nr_bits (_bitmap, start_bit, end_bit - start_bit + 1);
}

static inline status_t
bitmap_clear_bit_range (void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);
	function_precondition ( end_bit >= start_bit );
	return bitmap_clear_nr_bits (_bitmap, start_bit, end_bit - start_bit + 1);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_atomic_test_and_{set|clear}_bit_range
 * Description    : Set or clear a range [@start_bit,@end_bit] of bits of a given bitmap atomically.
 *********************************************************************************************************************/

static inline int
bitmap_atomic_test_and_set_bit_range (void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);
	function_precondition ( end_bit >= start_bit );
	return bitmap_atomic_test_and_set_nr_bits (_bitmap, start_bit, end_bit - start_bit + 1);
}

static inline int
bitmap_atomic_test_and_clear_bit_range (void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);
	function_precondition ( end_bit >= start_bit );
	return bitmap_atomic_test_and_clear_nr_bits (_bitmap, start_bit, end_bit - start_bit + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_rotate_left
 * Description   : Rotate a @_bitmap bitmap left by @n bits and store the result into @result_bp.
 *******************************************************************************************************/

static inline void
bitmap_rotate_left (const void *const _bitmap, void *const result_bp, const unsigned long n)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p,n=%lu", _bitmap, result_bp, n);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = rotate_left_n(bitmapv[idx], n);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_rotate_right
 * Description   : Rotate a @_bitmap bitmap right by @n bits and store the result into @result_bp.
 *******************************************************************************************************/

static inline void
bitmap_rotate_right (const void *const _bitmap, void *const result_bp, const unsigned long n)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p,n=%lu", _bitmap, result_bp, n);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = rotate_right_n(bitmapv[idx], n);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_flip_bits
 * Description   : Reverse the bits in a bitmap.
 *******************************************************************************************************/

static inline void
bitmap_flip_bits (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = flip_bits(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_turnoff_rightmost_1bit
 * Description   : Turns the right most 1bit off producing a zero if none (e.g. 0110_0110 => 0110_0100).
 *******************************************************************************************************/

static inline void
bitmap_turnoff_rightmost_1bit (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = turnoff_rightmost_1bit(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_turnon_rightmost_0bit
 * Description   : Turn the right-most 0bit on (e.g. 1010_0111 => 1010_1111).
 *******************************************************************************************************/

static inline void
bitmap_turnon_rightmost_0bit (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = turnon_rightmost_0bit(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_isolate_rightmost_1bit
 * Description   : Isolate the right most 1 bit producing zero if none (e.g. 1100_1100 => 0000_0100).
 *******************************************************************************************************/

static inline void
bitmap_isolate_rightmost_1bit (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = isolate_rightmost_1bit(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_isolate_rightmost_0bit
 * Description   : Isolate the right most 0 bit producing zero if none (e.g. 1100_1111 => 0001_0000).
 *******************************************************************************************************/

static inline void
bitmap_isolate_rightmost_0bit (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = isolate_rightmost_0bit(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_form_mask_trail_0s
 * Description   : Form a mask which identifies the trailing zeros producing all ones if the
 *                 parameter is zero (e.g. 0101_1000 => 0000_0111).
 *******************************************************************************************************/

static inline void
bitmap_form_mask_trail_0s (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = form_mask_trail_0s(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_form_mask_rightmost_1bit_trail_0s
 * Description   : Form a mask which identifies the trailing zeros producing all ones if the
 *                 parameter is zero (e.g. 0101_1000 => 0000_0111).
 *******************************************************************************************************/

static inline void
bitmap_form_mask_rightmost_1bit_trail_0s (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = form_mask_rightmost_1bit_trail_0s(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_propagate_rightmost_1bit_8bit
 * Description   : Propagate the rightmost 1bit, producing all ones if the parameter is zero
 *                 (e.g. 0101_1000 => 0101_1111).
 *******************************************************************************************************/

static inline void
bitmap_propagate_rightmost_1bit (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = propagate_rightmost_1bit(bitmapv[idx]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_turnoff_rightmost_string_1bit
 * Description   : Turn off contiguous rightmost string of 1bits (e.g. 0101_1000 => 0100_0000).
 *******************************************************************************************************/

static inline void
bitmap_turnoff_rightmost_string_1bit (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = turnoff_rightmost_string_1bit(bitmapv[idx]);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_translate_to_little_endian
 * Description   : Rearranging the bytes of a given bitmap to a little-endian byte order.
 *********************************************************************************************************/

static inline void
bitmap_translate_to_little_endian (const void* _bitmap, void* _result_bitmap)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, _result_bitmap);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= _result_bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

#ifdef __ARCH_64BIT__
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = cpu_to_le64(bitmapv[idx]);
#else
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = cpu_to_le32(bitmapv[idx]);
#endif /* __ARCH_64BIT__ */
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_translate_to_big_endian
 * Description   : Rearranging the bytes of a given bitmap to a big-endian byte order.
 *********************************************************************************************************/

static inline void
bitmap_translate_to_big_endian (const void* _bitmap, void* _result_bitmap)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, _result_bitmap);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= _result_bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

#ifdef __ARCH_64BIT__
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = cpu_to_be64(bitmapv[idx]);
#else
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = cpu_to_be32(bitmapv[idx]);
#endif /* __ARCH_64BIT__ */
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : bitmap_translate_le_to_cpu_endianess
 * Description   : Rearranging the bytes of a given bitmap from little-endian to a the host CPU's byte order.
 *************************************************************************************************************/

static inline void
bitmap_translate_le_to_cpu_endianess (const void* _bitmap, void* _result_bitmap)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, _result_bitmap);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= _result_bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

#ifdef __ARCH_64BIT__
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = le64_to_cpu(bitmapv[idx]);
#else
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = le32_to_cpu(bitmapv[idx]);
#endif /* __ARCH_64BIT__ */
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : bitmap_translate_be_to_cpu_endianess
 * Description   : Rearranging the bytes of a given bitmap from big-endian to a the host CPU's byte order.
 *************************************************************************************************************/

static inline void
bitmap_translate_be_to_cpu_endianess (const void* _bitmap, void* _result_bitmap)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, _result_bitmap);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= _result_bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

#ifdef __ARCH_64BIT__
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = be64_to_cpu(bitmapv[idx]);
#else
	for ( unsigned long idx = 0; idx < size; ++idx )
		obmpv[idx] = be32_to_cpu(bitmapv[idx]);
#endif /* __ARCH_64BIT__ */
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_copy_from_u16_array
 * Description   : Copy an array of 16bit into a bitmap.
 *********************************************************************************************************/

static inline void
bitmap_copy_from_u16_array (void* _bitmap, const uint16_t* array, size_t array_len)
{
	debug_printf_function_trace("bitmap=%p,array=%p,array_len=%zu", _bitmap, array, array_len);

	bitmap_t *const bitmap = _bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( array != NULL );
	function_precondition ( bitmap != (void*) array );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	unsigned long			*		bitmapv		= bitmap_static_cast(bitmap);
	const unsigned long			nr_shorts	= divide_round_up(bitmap->bitlen, 16);

	if ( array_len == 0 )
		array_len = nr_shorts;

	unsigned int idx;

#ifdef __ARCH_64BIT__
	for ( idx = 0; idx < nr_shorts; idx += 4 ) {
		bitmapv[idx / 4] = (unsigned long) array[idx];
		if ( array_len > idx + 1 ) {
			bitmapv[idx / 4] |= ((unsigned long) array[idx + 1]) << 16;
			if ( array_len > idx + 2 ) {
				bitmapv[idx / 4] |= ((unsigned long) array[idx + 2]) << 32;
				if ( array_len > idx + 3 )
					bitmapv[idx / 4] |= ((unsigned long) array[idx + 3]) << 48;
			}
		}
	}

	if ( idx - nr_shorts > 0 ) {
		bitmapv[idx / 4] = (unsigned long) array[idx];
		if ( array_len > idx + 1 ) {
			bitmapv[idx / 4] |= ((unsigned long) array[idx + 1]) << 16;
			if ( array_len > idx + 2 ) {
				bitmapv[idx / 4] |= ((unsigned long) array[idx + 2]) << 32;
				if ( array_len > idx + 2 )
					bitmapv[idx / 4] |= ((unsigned long) array[idx + 3]) << 48;
			}
		}
	}
#elif defined(__ARCH_32BIT__)
	for ( idx = 0; idx < nr_shorts; idx += 2 ) {
		bitmapv[idx / 2] = (unsigned long) array[idx];
		if ( array_len > idx + 1 )
			bitmapv[idx / 2] |= ((unsigned long) array[idx + 1]) << 16;
	}

	if ( idx - nr_shorts > 0 ) {
		bitmapv[idx / 2] = (unsigned long) array[idx];
		if ( array_len > idx + 1 )
			bitmapv[idx / 2] |= ((unsigned long) array[idx + 1]) << 16;
	}
#else
#	error bitmap_copy_from_u16_array: Could not determine the correct implementation for the target architecture!
#endif /* __ARCH_64BIT__ */

	bitmapv[nr_shorts - 1] &= bitmap_last_long_mask(bitmap->bitlen);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_copy_from_u32_array
 * Description   : Copy an array of 32bit words into a bitmap.
 *********************************************************************************************************/

static inline void
bitmap_copy_from_u32_array (void* _bitmap, const uint32_t* array, size_t array_len)
{
	debug_printf_function_trace("bitmap=%p,array=%p,array_len=%zu", _bitmap, array, array_len);

	bitmap_t *const bitmap = _bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( array != NULL );
	function_precondition ( bitmap != (void*) array );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	unsigned long			*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		nr_words	= divide_round_up(bitmap->bitlen, 32);

	if ( array_len == 0 )
		array_len = nr_words;

	unsigned int idx;

#ifdef __ARCH_64BIT__
	for ( idx = 0; idx < nr_words; idx += 2 ) {
		bitmapv[idx / 2] = (unsigned long) array[idx];
		if ( array_len > idx + 1 )
			bitmapv[idx / 2] |= ((unsigned long) array[idx + 1]) << 32;
	}

	if ( idx - nr_words > 0 ) {
		bitmapv[idx / 2] = (unsigned long) array[idx];
		if ( array_len > idx + 1 )
			bitmapv[idx / 2] |= ((unsigned long) array[idx + 1]) << 32;
	}
#elif defined(__ARCH_32BIT__)
	for ( idx = 0; idx < nr_words; ++idx )
		bitmapv[idx] = (unsigned long) array[idx];
#else
#	error bitmap_copy_from_u32_array: Could not determine the correct implementation for the target architecture!
#endif /* __ARCH_64BIT__ */

	bitmapv[nr_words - 1] &= bitmap_last_long_mask(bitmap->bitlen);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_copy_to_u16_array
 * Description   : Copy a bitmap into an array of 16bit.
 *********************************************************************************************************/

static inline void
bitmap_copy_to_u16_array (const void* _bitmap, uint16_t* array, size_t array_len)
{
	debug_printf_function_trace("bitmap=%p,array=%p,array_len=%zu", _bitmap, array, array_len);

	const bitmap_t *const bitmap = _bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( array != NULL );
	function_precondition ( bitmap != (void*) array );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv		= bitmap_static_cast(bitmap);
	const unsigned long		nr_shorts	= divide_round_up(bitmap->bitlen, 16);

	if ( array_len == 0 )
		array_len = nr_shorts;

	unsigned int idx;

#ifdef __ARCH_64BIT__
	for ( idx = 0; idx < nr_shorts; idx += 4 ) {
		array[idx] = (uint16_t) (bitmapv[idx / 4] & ((1UL << 16) - 1));
		if ( array_len > idx + 1 ) {
			array[idx + 1] |= (uint16_t) ((bitmapv[idx / 4] >> 16) & ((1UL << 16) - 1));
			if ( array_len > idx + 2 ) {
				array[idx + 2] |= (uint16_t) ((bitmapv[idx / 4] >> 32) & ((1UL << 16) - 1));
				if ( array_len > idx + 3 )
					array[idx + 3] |= (uint16_t) ((bitmapv[idx / 4] >> 48) & ((1UL << 16) - 1));
			}
		}
	}

	if ( idx - nr_shorts > 0 ) {
		array[idx] = (uint16_t) bitmapv[idx / 4];
		if ( array_len > idx + 1 ) {
			array[idx + 1] |= (uint16_t) ((bitmapv[idx / 4] >> 16) & ((1UL << 16) - 1));
			if ( array_len > idx + 2 ) {
				array[idx + 2] |= (uint16_t) ((bitmapv[idx / 4] >> 32) & ((1UL << 16) - 1));
				if ( array_len > idx + 2 )
					array[idx + 3] |= (uint16_t) ((bitmapv[idx / 4] >> 48) & ((1UL << 16) - 1));
			}
		}
	}
#elif defined(__ARCH_32BIT__)
	for ( idx = 0; idx < nr_shorts; idx += 2 ) {
		array[idx] = (uint16_t) (bitmapv[idx / 2] & ((1UL << 16) - 1));
		if ( array_len > idx + 1 )
			array[idx + 1] |= (uint16_t) ((bitmapv[idx / 2] >> 16) & ((1UL << 16) - 1));
	}

	if ( idx - nr_shorts > 0 ) {
		array[idx] = (uint16_t) (bitmapv[idx / 2] & ((1UL << 16) - 1));
		if ( array_len > idx + 1 )
			array[idx + 1] |= (uint16_t) ((bitmapv[idx / 2] >> 16) & ((1UL << 16) - 1));
	}
#else
#	error bitmap_copy_to_u16_array: Could not determine the correct implementation for the target architecture!
#endif /* __ARCH_64BIT__ */

	array[nr_shorts - 1] &= (uint16_t) ((1UL << 16) - 1) >> (-(bitmap->bitlen) & 15);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_copy_to_u32_array
 * Description   : Copy a bitmap into an array of 32bit.
 *********************************************************************************************************/

static inline void
bitmap_copy_to_u32_array (const void* _bitmap, uint32_t* array, size_t array_len)
{
	debug_printf_function_trace("bitmap=%p,array=%p,array_len=%zu", _bitmap, array, array_len);

	const bitmap_t *const bitmap = _bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( array != NULL );
	function_precondition ( bitmap != (void*) array );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		nr_words	= divide_round_up(bitmap->bitlen, 32);

	if ( array_len == 0 )
		array_len = nr_words;

	unsigned int idx;

#ifdef __ARCH_64BIT__
	for ( idx = 0; idx < nr_words; idx += 2 ) {
		array[idx] = (uint32_t) (bitmapv[idx / 2] & ((1UL << 32) - 1));
		if ( array_len > idx + 1 )
			array[idx + 1] |= (uint32_t) ((bitmapv[idx / 2] >> 32) & ((1UL << 32) - 1));
	}

	if ( idx - nr_words > 0 ) {
		array[idx] = (uint32_t) bitmapv[idx / 2];
		if ( array_len > idx + 1 )
			array[idx + 1] |= (uint32_t) ((bitmapv[idx / 2] >> 32) & ((1UL << 32) - 1));
	}
#elif defined(__ARCH_32BIT__)
	for ( idx = 0; idx < nr_words; ++idx )
		array[idx] = (uint32_t) bitmapv[idx];
#else
#	error bitmap_copy_to_u32_array: Could not determine the correct implementation for the target architecture!
#endif /* __ARCH_64BIT__ */

	array[nr_words - 1] &= (uint32_t) (UINT_MAX >> (-(bitmap->bitlen) & 31));
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : bitmap_fold
 * -------------------------------------------------------------------------------------------------------
 * Description   : Fold larger bitmap into smaller one.
 *                 For each set bit @bitmap, set the same bit in modulu the bit length of @result_bitmap
 *                 in @result_bitmap. Clear all the other bits in @result_bitmap.
 *********************************************************************************************************/

static inline void
bitmap_fold (const void* _bitmap, void* _result_bitmap)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, _result_bitmap);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= _result_bitmap;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
	function_precondition ( bitmap != result_bitmap );	/* no in-place manipulation */
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);
	const unsigned long		nbits		= bitmap_numofbits(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);

	bitmap_reset(obmpv);

	for ( unsigned int idx = 0; idx < size; ++idx )
		for ( unsigned long bit = ffs(obmpv[idx]); bit < nbits; bit = bitmap_ffs_from_bit(bitmapv, bit) )
			bitmap_set_bit(&obmpv[idx], bit % nbits);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_test_powerof2
 * Description   : Test whether the given bitmap is power of 2.
 *******************************************************************************************************/

static inline bool
bitmap_test_powerof2 (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	return test_powerof2((bitmap_static_cast(bitmap))[0]);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_test_all_1s_or_0_8bit
 * Description   : Test whether the given bitmap has all ones in it or it's zero.
 *******************************************************************************************************/

static inline bool
bitmap_test_all_1s_or_0 (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		if ( ! test_all_1s_or_0(bitmapv[idx]) )
			return false;

	return true;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_test_intersects
 * Description   : Test whether the two given bitmaps intersect (overlap).
 *******************************************************************************************************/

static inline bool
bitmap_test_intersects (const void* _bitmap1, const void* _bitmap2)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p", _bitmap1, _bitmap2);

	const bitmap_t *const bitmap1 = static_cast(const bitmap_t*,_bitmap1);
	const bitmap_t *const bitmap2 = static_cast(const bitmap_t*,_bitmap2);

	function_precondition ( _bitmap1 != NULL );
	function_precondition ( _bitmap2 != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmap1v	= bitmap_static_cast(bitmap1);
	const unsigned long	*	bitmap2v	= bitmap_static_cast(bitmap2);
	const unsigned int		nbits		= bitmap1->bitlen;
	const unsigned int		nr_longs	= nbits / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */

	for ( unsigned long idx = 0; idx < nr_longs; ++idx )
		if ( bitmap1v[idx] & bitmap2v[idx] )
			return false;

	if ( bitmap_bit_block_idx(nbits))
		if ( (bitmap1v[nr_longs] & bitmap2v[nr_longs]) & bitmap_last_long_mask(nbits) )
			return false;

	return true;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_test_subset
 * Description   : Test whether @bitmap2 is a subset of @bitmap1.
 *******************************************************************************************************/

static inline bool
bitmap_test_subset (const void* _bitmap1, const void* _bitmap2)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p", _bitmap1, _bitmap2);

	const bitmap_t *const bitmap1 = static_cast(const bitmap_t*,_bitmap1);
	const bitmap_t *const bitmap2 = static_cast(const bitmap_t*,_bitmap2);

	function_precondition ( _bitmap1 != NULL );
	function_precondition ( _bitmap2 != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmap1v	= bitmap_static_cast(bitmap1);
	const unsigned long	*	bitmap2v	= bitmap_static_cast(bitmap2);
	const unsigned int		nbits		= bitmap1->bitlen;
	const unsigned int		nr_longs	= nbits / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */

	for ( unsigned int idx = 0; idx < nbits; ++idx )
		if ( bitmap1v[idx] & ~bitmap2v[idx] )
			return false;

	if ( bitmap_bit_block_idx(nbits) )
		if ( (bitmap1v[nr_longs] & ~bitmap2v[nr_longs]) & bitmap_last_long_mask(nbits) )
			return false;

	return true;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_copy
 * -----------------------------------------------------------------------------------------------------
 * Description   : Copy the bitmask of a bitmap into the bitmask's of a destination bitmap;
 * Notes         : Copying is stop at the minimum length of the two bitmaps.
 *******************************************************************************************************/

static inline void
bitmap_copy (void *const _dst_bitmap, const void *const _src_bitmap)
{
	debug_printf_function_trace("dst_bitmap=%p,src_bitmap=%p", _dst_bitmap, _src_bitmap);

	const bitmap_t *const dst_bitmap = _dst_bitmap;
	const bitmap_t *const src_bitmap = _src_bitmap;

	function_precondition ( dst_bitmap != NULL );
	function_precondition ( src_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (src_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,src_bitmap)->vp != NULL )
									|| src_bitmap->dynsel == NULL );
	function_precondition ( (dst_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,dst_bitmap)->vp != NULL )
									|| dst_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(src_bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(dst_bitmap);
	const unsigned long		size		= min(bitmap_numoflongs(src_bitmap), bitmap_numoflongs(dst_bitmap));

	for ( unsigned int idx = 0; idx < size; ++idx )
		obmpv[idx] = bitmapv[idx];
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_copy_from_bitmask
 * -----------------------------------------------------------------------------------------------------
 * Description   : Copy the bitmask of a bitmap into the bitmask's of a destination bitmap;
 * Notes         : Copying is stop at the minimum length of the two bitmaps.
 *******************************************************************************************************/

static inline void
bitmap_copy_from_bitmask (void* _dst_bitmap, const unsigned long* src_bitmask, unsigned long len)
{
	debug_printf_function_trace("dst_bitmap=%p,src_bitmask=%p,len=%d", _dst_bitmap, src_bitmask, len);

	const bitmap_t *const dst_bitmap = _dst_bitmap;

	function_precondition ( dst_bitmap != NULL );
	function_precondition ( src_bitmask != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (dst_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,dst_bitmap)->vp != NULL )
									|| dst_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	unsigned long*	obmpv	= bitmap_static_cast(dst_bitmap);

	for ( unsigned int idx = 0; idx < len; ++idx )
		obmpv[idx] = src_bitmask[idx];
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_test_nr_bits_{set|cleared}
 * Description    : Check whether the bits in the range [@bit,@bit+@len) are turned on / off in the bitmap @bitmap.
 *********************************************************************************************************************/

static inline int
bitmap_test_nr_bits_set (const void *const _bitmap, unsigned long bit, unsigned long len)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu,len=%lu", _bitmap, bit, len);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long				idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */

	if ( idx >= bitmap_numoflongs(bitmap) )
		return -1;

	assert ( (bit - (idx * BITS_IN_LONG)) <= bit );
	bit -= idx * BITS_IN_LONG;
	assert ( bit < BITS_IN_LONG );

	if ( bit + len >= BITS_IN_LONG ) {

		const unsigned long mask = ~0UL << bit;
		if ( (bitmapv[idx] & mask) != mask )
			return 0;

		assert ( len >= BITS_IN_LONG - bit );
		len -= BITS_IN_LONG - bit;

		while ( len >= BITS_IN_LONG ) {
			assert ( (idx + 1) < bitmap_numoflongs(bitmap) );
			if ( bitmapv[++idx] != ~0UL )
				return 0;
			assert ( idx > 0 );
			assert ( len - BITS_IN_LONG < len );
			len -= BITS_IN_LONG;
		}

		bit = 0;
		assert ( idx > 0 );
	}

	assert ( idx < bitmap_numoflongs(bitmap) );

	const unsigned long mask = ((1UL << len) - 1) << bit;
	return (bitmapv[idx] & mask) == mask;
}

static inline int
bitmap_test_nr_bits_cleared (const void *const _bitmap, unsigned long bit, unsigned long len)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu,len=%lu", _bitmap, bit, len);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long				idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */

	if ( idx >= bitmap_numofbits(bitmap) )
		return -1;

	assert ( (bit - (idx * BITS_IN_LONG)) <= bit );
	bit -= idx * BITS_IN_LONG;
	assert ( bit < BITS_IN_LONG );

	if ( bit + len >= BITS_IN_LONG ) {
		if ( (bitmapv[idx] & (~0UL << bit)) != 0 )
			return 0;
		len -= BITS_IN_LONG - bit;
		while ( len >= BITS_IN_LONG ) {
			assert ( (idx + 1) < bitmap_numoflongs(bitmap) );
			if ( bitmapv[++idx] != 0 )
				return 0;
			assert ( idx > 0 );
			assert ( len - BITS_IN_LONG < len );
			len -= BITS_IN_LONG;
		}
		bit = 0;
		idx++;
		assert ( idx > 0 );
	}

	assert ( idx < bitmap_numoflongs(bitmap) );

	return (bitmapv[idx] & (((1UL << len) - 1) << bit)) == 0;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_{set|clear}_nr_bits
 * Description    : Set or clear a range [@bit,@bit+@len) of bits of a given bitmap.
 *********************************************************************************************************************/

static inline status_t
bitmap_set_nr_bits (void *const _bitmap, unsigned long bit, unsigned long len)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu,len=%lu", _bitmap, bit, len);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	unsigned long			idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	if ( idx >= bitmap_numoflongs(bitmap) )
		return __sys_Status_ERROR_Out_Of_Bounds;

	assert ( (bit - (idx * BITS_IN_LONG)) <= bit );
	bit -= idx * BITS_IN_LONG;
	assert ( bit < BITS_IN_LONG);

	if ( bit + len >= BITS_IN_LONG ) {
		bitmapv[idx] |= ~0UL << bit;
		assert ( len >= BITS_IN_LONG - bit );
		len -= BITS_IN_LONG - bit;
		while ( len >= BITS_IN_LONG ) {
			assert ( (idx + 1) < bitmap_numoflongs(bitmap) );
			bitmapv[++idx] |= ~0UL;
			assert ( idx > 0 );
			assert ( len >= BITS_IN_LONG );
			len -= BITS_IN_LONG;
		}
		bit = 0;
		idx++;
		assert ( idx > 0 );
	}

	if ( idx < bitmap_numoflongs(bitmap) )
		bitmapv[idx] |= ((1UL << len) - 1) << bit;

	return SUCCESS;
}

static inline status_t
bitmap_clear_nr_bits (void *const _bitmap, unsigned long bit, unsigned long len)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu,len=%lu", _bitmap, bit, len);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	unsigned long 			idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const bitmapv	= bitmap_static_cast(bitmap);

	if ( idx >= bitmap_numoflongs(bitmap) )
		return __sys_Status_ERROR_Out_Of_Bounds;

	assert ( bit - idx * BITS_IN_LONG <= bit );
	bit -= idx * BITS_IN_LONG;
	assert ( bit < BITS_IN_LONG );

	if ( bit + len >= BITS_IN_LONG ) {
		bitmapv[idx] &= ~(~0UL << bit);
		assert ( len >= BITS_IN_LONG - bit );
		len -= BITS_IN_LONG - bit;
		while ( len >= BITS_IN_LONG ) {
			assert ( (idx + 1) < bitmap_numoflongs(bitmap) );
			bitmapv[++idx] = 0UL;
			assert ( idx > 0 );
			assert ( len >= BITS_IN_LONG );
			len -= BITS_IN_LONG;
		}
		bit = 0;
		idx++;
		assert ( idx > 0 );
	}

	if ( idx < bitmap_numoflongs(bitmap) )
		bitmapv[idx] &= ~(((1UL << len) - 1) << bit);

	return SUCCESS;
}

/* ________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function Names : bitmap_atomic_test_and_{set|clear}_nr_bits
 * Description    : Atomically test if a given bitlength starting from @bit in @bitmap is set / cleared and set / clear it.
 **************************************************************************************************************************/

static inline int
bitmap_atomic_test_and_set_nr_bits (void* _bitmap, const unsigned long bit, unsigned long len)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	if ( len == 1 )
		return bitmap_atomic_test_and_set_bit(_bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bit >= bitmap->bitlen )
		return -1;

#if 0
	const unsigned long	idx		= bit / BITS_IN_LONG;			/* converted to shift right by (good) optimizers */
	unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	assert ( idx < bitmap_numoflongs(bitmap) );

	assert ( bit - idx * nbits <= bit );
	bit -= idx * nbits;
	assert ( bit < nbits );

	while ( len >= nbits ) {
		unsigned long mask = ~0UL << bit;
		unsigned long expected_mask = ~0UL << bit;
		assert ( idx < bitmap_numoflongs(bitmap) );
		atomic_exchange(&bitmapv[idx], &mask);
	}

	assert ( idx < bitmap_numoflongs(bitmap) );

	const unsigned long mask = ((1UL << len) - 1) << bit;
	return atomic_test_and_set_bit(&bitmapv[idx], bit - idx * nbits);
#endif
	return 0;
}

static inline int
bitmap_atomic_test_and_clear_nr_bits (void* _bitmap, const unsigned long bit, unsigned long len)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	if ( len == 1 )
		return bitmap_atomic_test_and_clear_bit(_bitmap, bit);

	return 0;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : bitmap_invert
 * Description   : Invert the bits in a given bitmap (changed 1 bits to zero and vice versa)
 * -------------------------------------------------------------------------------------------------------------------
 * Notes         : Pass properly aligned multiple of long sized bitmap for best performance.
 *********************************************************************************************************************/

static inline void
bitmap_invert (const void *const _bitmap, void *const result_bp)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p", _bitmap, result_bp);

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );
	assert ( bitmap_numoflongs(result_bitmap) >= bitmap_numoflongs(bitmap) );

	const vector_typeof(ulong)*	bitmapv	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap);
	vector_typeof(ulong)* 			obmpv		= (vector_typeof(ulong)*) bitmap_static_cast(result_bitmap);

	for ( unsigned long size = bitmap_numoflongs(bitmap); size > 0; --size, ++bitmapv, ++obmpv )
		notvul(bitmapv, obmpv);

	const unsigned long reminder = bitmap_sizeof_inxv(bitmap) & (sizeof(*bitmapv) - 1);

	if ( reminder > 0 ) {
		vector_typeof(ulong) extended_reminder, extended_results;
		memset(&extended_reminder, 0, sizeof(extended_reminder));
		memmove(&extended_reminder, bitmapv, reminder);
		notvul(&extended_reminder, &extended_results);
		memmove(obmpv, &extended_results, reminder);
	}
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : bitmap_and
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Perform bitwise AND operation on the bits of two bitmaps.
 * Notes         : Pass properly aligned multiple of long sized bitmap for best performance.
 *********************************************************************************************************************/

static inline void
bitmap_and (const void *const bp1, const void *const bp2, void *const result_bp)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p,result_bitmap=%p", bp2, bp2, result_bp);

	const bitmap_t *const	bitmap1			= bp1;
	const bitmap_t *const	bitmap2			= bp2;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap1 != NULL );
	function_precondition ( bitmap2 != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const vector_typeof(ulong)*	bitmap1v	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap1);
	const vector_typeof(ulong)*	bitmap2v	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap2);
	vector_typeof(ulong)*			obmpv		= (vector_typeof(ulong)*) bitmap_static_cast(result_bitmap);

	const unsigned long min_size = min(bitmap_sizeof_inxv(bitmap1), bitmap_sizeof_inxv(bitmap2));

	assert ( result_bitmap->bitlen >= min_size );

	for ( unsigned long size = min_size / sizeof(*bitmap1v); size > 0; --size, ++bitmap1v, ++bitmap2v, ++obmpv )
		andvul(bitmap1v, bitmap2v, obmpv);

	const unsigned long reminder = min_size & (sizeof(*bitmap1v) - 1);

	if ( reminder > 0 ) {

		vector_typeof(ulong) extended_reminder1, extended_reminder2;
		vector_typeof(ulong) extended_results;

		memset(&extended_reminder1, 0, sizeof(extended_reminder1));
		memset(&extended_reminder2, 0, sizeof(extended_reminder2));

		memmove(&extended_reminder1, bitmap1v, reminder);
		memmove(&extended_reminder2, bitmap2v, reminder);

		andvul(&extended_reminder1, &extended_reminder2, &extended_results);
		memmove(obmpv, &extended_results, reminder);
	}
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : bitmap_or
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Perform bitwise OR operation on the bits of two bitmaps.
 * Notes         : Pass properly aligned multiple of long sized bitmap for best performance.
 *********************************************************************************************************************/

static inline void
bitmap_or (const void *const bp1, const void *const bp2, void *const result_bp)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p,result_bitmap=%p", bp1, bp2, result_bp);

	const bitmap_t *const	bitmap1			= bp1;
	const bitmap_t *const	bitmap2			= bp2;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap1 != NULL );
	function_precondition ( bitmap2 != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const vector_typeof(ulong)*	bitmap1v	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap1);
	const vector_typeof(ulong)*	bitmap2v	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap2);
	vector_typeof(ulong)*			obmpv		= (vector_typeof(ulong)*) bitmap_static_cast(result_bitmap);

	const unsigned long min_size = min(bitmap_sizeof_inxv(bitmap1), bitmap_sizeof_inxv(bitmap2));

	assert ( result_bitmap->bitlen >= min_size );

	for ( unsigned long size = min_size / sizeof(*bitmap1v); size > 0; --size, ++bitmap1v, ++bitmap2v, ++obmpv )
		orvul(bitmap1v, bitmap2v, obmpv);

	const unsigned long reminder = min_size & (sizeof(*bitmap1v) - 1);

	if ( reminder > 0 ) {

		vector_typeof(ulong) extended_reminder1, extended_reminder2;
		vector_typeof(ulong) extended_results;

		memset(&extended_reminder1, 0, sizeof(extended_reminder1));
		memset(&extended_reminder2, 0, sizeof(extended_reminder2));

		memmove(&extended_reminder1, bitmap1v, reminder);
		memmove(&extended_reminder2, bitmap2v, reminder);

		orvul(&extended_reminder1, &extended_reminder2, &extended_results);
		memmove(obmpv, &extended_results, reminder);
	}
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : bitmap_xor
 * -------------------------------------------------------------------------------------------------------------------
 * Description   : Perform bitwise XOR operation on the bits of two bitmaps.
 * Notes         : Pass properly aligned multiple of long sized bitmap for best performance.
 *********************************************************************************************************************/

static inline void
bitmap_xor (const void *const bp1, const void *const bp2, void *const result_bp)
{
	debug_printf_function_trace("bitmap1=%p,bitmap2=%p,result_bitmap=%p", bp1, bp2, result_bp);

	const bitmap_t *const	bitmap1			= bp1;
	const bitmap_t *const	bitmap2			= bp2;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap1 != NULL );
	function_precondition ( bitmap2 != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap1->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap1)->vp != NULL )
									|| bitmap1->dynsel == NULL );
	function_precondition ( (bitmap2->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap2)->vp != NULL )
									|| bitmap2->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const vector_typeof(ulong)*	bitmap1v	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap1);
	const vector_typeof(ulong)*	bitmap2v	= (vector_typeof(ulong)*) bitmap_static_cast(bitmap2);
	vector_typeof(ulong)*			obmpv		= (vector_typeof(ulong)*) bitmap_static_cast(result_bitmap);

	const unsigned long min_size = min(bitmap_sizeof_inxv(bitmap1), bitmap_sizeof_inxv(bitmap2));

	assert ( result_bitmap->bitlen >= min_size );

	for ( unsigned long size = min_size / sizeof(*bitmap1v); size > 0; --size, ++bitmap1v, ++bitmap2v, ++obmpv )
		xorvul(bitmap1v, bitmap2v, obmpv);

	const unsigned long reminder = min_size & (sizeof(*bitmap1v) - 1);

	if ( reminder > 0 ) {

		vector_typeof(ulong) extended_reminder1, extended_reminder2;
		vector_typeof(ulong) extended_results;

		memset(&extended_reminder1, 0, sizeof(extended_reminder1));
		memset(&extended_reminder2, 0, sizeof(extended_reminder2));

		memmove(&extended_reminder1, bitmap1v, reminder);
		memmove(&extended_reminder2, bitmap2v, reminder);

		xorvul(&extended_reminder1, &extended_reminder2, &extended_results);
		memmove(obmpv, &extended_results, reminder);
	}
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_{ffs|fls}
 * -------------------------------------------------------------------------------------------------------------------
 * Description    : Find the first / last bit that is set (one) in a given bitmap variable.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters     : @_bitmap - The bitmap variable to find the first / last bit 1 of.
 * Return         : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 *********************************************************************************************************************/

static inline unsigned long
bitmap_ffs (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		if ( bitmapv[idx] )
			return idx * BITS_IN_LONG + ffsl(bitmapv[idx]);

	return bitmap_numofbits(bitmap);
}

static inline unsigned long
bitmap_fls (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	for ( unsigned long idx = size; idx > 0; --idx )
		if ( bitmapv[idx - 1] )
			return (idx - 1) * BITS_IN_LONG + flsl(bitmapv[idx - 1]);

	return bitmap_numofbits(bitmap);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Names : bitmap_{ffz|flz}
 * -------------------------------------------------------------------------------------------------------------------
 * Description    : Find the first / last bit that is cleared (zero) in a given bitmap variable.
 * -------------------------------------------------------------------------------------------------------------------
 * Parameters     : @_bitmap - The bitmap variable to find the first / last bit 0 of.
 * Return         : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 *********************************************************************************************************************/

static inline unsigned long
bitmap_ffz (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	for ( unsigned long idx = 0; idx < size; ++idx )
		if ( bitmapv[idx] != ~0UL )
			return idx * BITS_IN_LONG + ffzl(bitmapv[idx]);

	return bitmap_numofbits(bitmap);
}

static inline unsigned long
bitmap_flz (const void *const _bitmap)
{
	debug_printf_function_trace("bitmap=%p", _bitmap);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	for ( unsigned long idx = size; idx > 0; --idx )
		if ( bitmapv[idx - 1] != ~0UL )
			return (idx - 1) * BITS_IN_LONG + flzl(bitmapv[idx - 1]);

	return bitmap_numofbits(bitmap);
}

/* _________________________________________________________________________________________________________*/
/***********************************************************************************************************
 * Function Name : bitmap_ffs_from_bit
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is set (one) in a given bitmap variable from a given bit @bit.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @_bitmap - The bitmap variable to find the first / last bit 1 of.
 *                 @bit     - The bit to start the search from.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***********************************************************************************************************/

static inline unsigned long
bitmap_ffs_from_bit (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( unlikely ( bit >= bitmap_numofbits(bitmap) ) )
		return bitmap_numofbits(bitmap);

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	unsigned long idx = bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */
	assert ( idx < size );
	unsigned long value = bitmapv[idx] & (~0UL << (bit - idx * BITS_IN_LONG));

	while ( ++idx < size && value == 0 )
		value = bitmapv[idx];

	assert ( idx > 0 && idx <= size );

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
		:	(idx - 1) * BITS_IN_LONG + ffsl(value);
}

/* _________________________________________________________________________________________________________*/
/***********************************************************************************************************
 * Function Name : bitmap_ffs_up_to_bit
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is set (one) in a given bitmap variable up to (and including) a
 *                 given bit @bit.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @_bitmap - The bitmap variable to find the first / last bit 1 of.
 *                 @bit     - The bit to start the search from.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***********************************************************************************************************/

static inline unsigned long
bitmap_ffs_up_to_bit (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	unsigned long 			value 	= 0;
	const unsigned long	end_idx	= bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */

	if ( unlikely ( end_idx >= size ) )
		return bitmap_numofbits(bitmap);

	for ( unsigned long idx = 0; idx < end_idx; ++idx )
		if ( (value = bitmapv[idx]) != 0 )
			return idx * BITS_IN_LONG + ffsl(value);

	assert ( end_idx < size );

	value = bitmapv[end_idx] & ((((1UL << (bit - end_idx * BITS_IN_LONG)) - 1) << 1) + 1);

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
		:	end_idx * BITS_IN_LONG + ffsl(value);
}

/* _________________________________________________________________________________________________________*/
/***********************************************************************************************************
 * Function Name : bitmap_fls_{from|up_to}_bit
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is set (one) in a given bitmap variable from / up to (and
 *                 including) a given bit.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @_bitmap - The bitmap variable to find the first / last bit 1 of.
 *                 @bit     - The bit to search until reached (inclusive).
 * ---------------------------------------------------------------------------------------------------------
 * Return        : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***********************************************************************************************************/

static inline unsigned long
bitmap_fls_up_to_bit (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	unsigned long idx = bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */

	if ( unlikely ( idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );

	unsigned long value = bitmapv[idx] & ((((1UL << (bit - idx * BITS_IN_LONG)) - 1) << 1) + 1);

	while ( idx > 0 && value == 0 )
		value = bitmapv[--idx];

	assert ( /*idx >= 0 &&*/ idx < size );

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
		:	idx * BITS_IN_LONG + flsl(value);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : bitmap_ffz_from_bit
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is cleared (zero) in a given bitmap variable from a given bit @bit.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @_bitmap - The bitmap variable to find the first / last bit 0 of.
 *                 @bit     - The bit to start the search from.
 * -------------------------------------------------------------------------------------------------------------
 * Return        : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***************************************************************************************************************/

static inline unsigned long
bitmap_ffz_from_bit (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	unsigned long idx = bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */

	if ( unlikely ( idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );

	unsigned long value = bitmapv[idx] | ((1UL << (bit - idx * BITS_IN_LONG)) - 1);

	while ( ++idx < size && value == ~0UL )
		value = bitmapv[idx];

	assert ( idx > 0 && idx <= size );

	return ( value == ~0UL ) ?
			bitmap_numofbits(bitmap)
		:	(idx - 1) * BITS_IN_LONG + ffzl(value);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : bitmap_ffz_up_to_bit
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is cleared (zero) in a given bitmap variable up to (and including) a
 *                 given bit @bit.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @_bitmap - The bitmap variable to find the first / last bit 0 of.
 *                 @bit     - The bit to search until reached (inclusive).
 * -------------------------------------------------------------------------------------------------------------
 * Return        : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***************************************************************************************************************/

static inline unsigned long
bitmap_ffz_up_to_bit (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	unsigned long			value		= 0;
	const unsigned long	end_idx	= bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */

	if ( unlikely ( end_idx >= size ) )
		return bitmap_numofbits(bitmap);

	for ( unsigned long idx = 0; idx < end_idx; ++idx )
		if ( (value = bitmapv[idx]) != ~0UL )
			return idx * BITS_IN_LONG + ffzl(value);

	assert ( end_idx < size );

	value = bitmapv[end_idx] | ((~0UL << (bit - end_idx * BITS_IN_LONG)) << 1);

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
		:	end_idx * BITS_IN_LONG + ffzl(value);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : bitmap_flz_up_to_bit
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is cleared (zero) in a given bitmap variable from a given bit @bit.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @_bitmap - The bitmap variable to find the first / last bit 0 of.
 *                 @bit     - The bit to search until reached (inclusive).
 * -------------------------------------------------------------------------------------------------------------
 * Return        : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***************************************************************************************************************/


static inline unsigned long
bitmap_flz_up_to_bit (const void *const _bitmap, const unsigned long bit)
{
	debug_printf_function_trace("bitmap=%p,bit=%lu", _bitmap, bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	unsigned long idx = bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */

	if ( unlikely ( idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );

	unsigned long value = bitmapv[idx] | ((~0UL << (bit - idx * BITS_IN_LONG)) << 1);

	while ( idx > 0 && value == 0 )
		value = bitmapv[--idx];

	assert ( /*idx >= 0 &&*/ idx < size );

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
		:	idx * BITS_IN_LONG + flzl(value);
}

/* _________________________________________________________________________________________________________*/
/***********************************************************************************************************
 * Function Names : bitmap_{ffs|fls}_in_range
 * ---------------------------------------------------------------------------------------------------------
 * Description    : Find the first / last bit that is set (one) in a given bitmap variable in a given
 *                  range of bits [@start_bit,@end_bit].
 * ---------------------------------------------------------------------------------------------------------
 * Parameters     : @_bitmap - The bitmap variable to find the first / last bit 1 of.
 * Return         : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***********************************************************************************************************/

static inline unsigned long
bitmap_ffs_in_range (const void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	if ( unlikely ( start_bit > end_bit ) )
		return bitmap_numofbits(bitmap);

	end_bit = min(end_bit, size * BITS_IN_LONG - 1);

	assert ( end_bit / BITS_IN_LONG < size );

	unsigned long 			idx		= start_bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */
	const unsigned long	end_idx	= end_bit / BITS_IN_LONG;		/* converted to shift right by (good) optimizers */

	if ( unlikely ( idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );
	assert ( end_idx < size );

	unsigned long value = bitmapv[idx] & (~0UL << (start_bit - idx * BITS_IN_LONG));

	if ( end_idx == idx ) {
		value &= (((1UL << (end_bit - idx * BITS_IN_LONG)) - 1) << 1) + 1;
		return ( value == 0 ) ? bitmap_numofbits(bitmap) : idx * BITS_IN_LONG + ffsl(value);
	}

	while ( ++idx < end_idx && value == 0 )
		value = bitmapv[idx];

	assert ( idx > 0 && idx <= size );

	if ( value )
		return (idx - 1) * BITS_IN_LONG + ffsl(value);

	assert ( end_idx < size );

	value = bitmapv[end_idx] & ((((1UL << (end_bit - end_idx * BITS_IN_LONG)) - 1) << 1) + 1);

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
		:	end_idx * BITS_IN_LONG + ffsl(value);
}

static inline unsigned long
bitmap_fls_in_range (const void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	if ( unlikely ( start_bit > end_bit ) )
		return bitmap_numofbits(bitmap);

	end_bit = min(end_bit, size * BITS_IN_LONG - 1);

	assert ( end_bit / BITS_IN_LONG < size );

	const unsigned long 	start_idx	= start_bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */
	unsigned long			idx			= end_bit / BITS_IN_LONG;		/* converted to shift right by (good) optimizers */

	if ( unlikely ( start_idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );

	unsigned long value = bitmapv[idx] & ((((1UL << (end_bit - idx * BITS_IN_LONG)) - 1) << 1) + 1);

	if ( start_idx == idx ) {
		value &= ~0UL << (start_bit - idx * BITS_IN_LONG);
		return ( value == 0 ) ? bitmap_numofbits(bitmap) : idx * BITS_IN_LONG + ffsl(value);
	}

	while ( idx > start_idx && value == 0 )
		value = bitmapv[--idx];

	assert ( /*idx >= 0 &&*/ idx <= size );

	if ( value )
		return idx * BITS_IN_LONG + flsl(value);

	assert ( start_idx < size );

	value = bitmapv[start_idx] & ~0UL << (start_bit - idx * BITS_IN_LONG);

	return ( value == 0 ) ?
			bitmap_numofbits(bitmap)
 		:	start_idx * BITS_IN_LONG + flsl(value);
}

/* _________________________________________________________________________________________________________*/
/***********************************************************************************************************
 * Function Names : bitmap_{ffz|flz}_in_range
 * ---------------------------------------------------------------------------------------------------------
 * Description    : Find the first / last bit that is cleared (zero) in a given bitmap variable in a given
 *                  range of bits [@start_bit,@end_bit].
 * ---------------------------------------------------------------------------------------------------------
 * Parameters     : @_bitmap - The bitmap variable to find the first / last bit 0 of.
 * Return         : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ***********************************************************************************************************/

static inline unsigned long
bitmap_ffz_in_range (const void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	if ( unlikely ( start_bit > end_bit ) )
		return bitmap_numofbits(bitmap);

	end_bit = min(end_bit, size * BITS_IN_LONG - 1);

	assert ( end_bit / BITS_IN_LONG < size );

	unsigned long 			idx		= start_bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */
	const unsigned long	end_idx	= end_bit / BITS_IN_LONG;		/* converted to shift right by (good) optimizers */

	if ( unlikely ( idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );
	assert ( end_idx < size );

	unsigned long value = bitmapv[idx] | ((1UL << (start_bit - idx * BITS_IN_LONG)) - 1);

  	if ( end_idx == idx ) {
		value |= ~((1UL << (end_bit - idx * BITS_IN_LONG)) - 1);
		return ( ~value == 0 ) ? bitmap_numofbits(bitmap) : idx * BITS_IN_LONG + ffzl(value);
	}

	while ( ++idx < end_idx && value == ~0UL )
		value = bitmapv[idx];

	assert ( idx > 0 && idx <= size );

	if ( value != ~0UL )
		return (idx - 1) * BITS_IN_LONG + ffzl(value);

	assert ( end_idx < size );

	value = bitmapv[end_idx] | ~((1UL << (end_bit - end_idx * BITS_IN_LONG)) - 1);

	return ( value == ~0UL ) ?
			bitmap_numofbits(bitmap)
		:	end_idx * BITS_IN_LONG + ffzl(value);
}

static inline unsigned long
bitmap_flz_in_range (const void *const _bitmap, unsigned long start_bit, unsigned long end_bit)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,end_bit=%lu", _bitmap, start_bit, end_bit);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long			size		= bitmap_numoflongs(bitmap);
	const unsigned long *const	bitmapv	= bitmap_static_cast(bitmap);

	if ( unlikely ( start_bit > end_bit ) )
		return bitmap_numofbits(bitmap);

	end_bit = min(end_bit, size * BITS_IN_LONG - 1);

	assert ( end_bit / BITS_IN_LONG < size );

	const unsigned long 	start_idx	= start_bit / BITS_IN_LONG;	/* converted to shift right by (good) optimizers */
	unsigned long			idx			= end_bit / BITS_IN_LONG;		/* converted to shift right by (good) optimizers */

	if ( unlikely ( start_idx >= size ) )
		return bitmap_numofbits(bitmap);

	assert ( idx < size );

	unsigned long value = bitmapv[idx] | ~((1UL << (end_bit - idx * BITS_IN_LONG)) - 1);

	if ( start_idx == idx ) {
		value |= ((1UL << (start_bit - idx * BITS_IN_LONG)) - 1);
		return ( ~value == 0 ) ? bitmap_numofbits(bitmap) : idx * BITS_IN_LONG + flzl(value);
	}

	while ( idx > start_idx && value == ~0UL )
		value = bitmapv[--idx];

	assert ( /*idx >= 0 &&*/ idx <= size );

	if ( value != ~0UL )
		return idx * BITS_IN_LONG + flzl(value);

	assert ( start_idx < size );

	value = bitmapv[start_idx] | ((1UL << (start_bit - idx * BITS_IN_LONG)) - 1);

	return ( value == ~0UL ) ?
			bitmap_numofbits(bitmap)
 		:	start_idx * BITS_IN_LONG + flzl(value);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Names : bitmap_find_{1|0}s_block
 * Description    : Find a block (contiguous series) of one / zero bits in the given bitmap starting at @start_bit.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters     : @_bitmap - The bitmap variable to find the first block of bit 1 / bit 0 of.
 * Return         : The bit position (0-based) or bitmap_numofbits(@_bitmap) if not found or out-of-bounds.
 ******************************************************************************************************************/

static inline unsigned long
bitmap_find_1s_block (const void* _bitmap, const unsigned long start_bit, const unsigned long bitblklen)
{
	debug_printf_function_trace("bitmap=%p,start_bit=%lu,bitblklen=%lu", _bitmap, start_bit, bitblklen);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
	function_precondition ( bitblklen > 0 );

#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bitblklen > bitmap_numofbits(bitmap) )
		return bitmap_numofbits(bitmap);	/* signal an error */

	unsigned long bit_sidx = start_bit;

	for (
			bit_sidx = bitmap_ffs_from_bit(bitmap, bit_sidx);
			bit_sidx < bitmap_numofbits(bitmap);
			bit_sidx = bitmap_ffs_from_bit(bitmap, bit_sidx + 1) )
	{
		if ( bitmap_test_nr_bits_set(bitmap, bit_sidx, bitblklen) ) return bit_sidx;
		if ( (bit_sidx + bitblklen) >= bitmap_numofbits(bitmap) ) break;
		bit_sidx = bit_sidx + bitblklen - 1;	/* bitblklen >= 1 */
	}

	return bitmap_numofbits(bitmap); /* signal an that bitblklen of 1s could not be found */
}

static inline unsigned long
bitmap_find_0s_block (const void* _bitmap, const unsigned long start_bit, const unsigned long bitblklen)
{
	debug_printf_function_trace("bitmap=%p,bitblklen=%lu", _bitmap, bitblklen);

	const bitmap_t *const bitmap = static_cast(const bitmap_t*,_bitmap);

	function_precondition ( bitmap != NULL );
	function_precondition ( bitblklen > 0 );

#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	if ( bitblklen > bitmap_numofbits(bitmap) )
		return bitmap_numofbits(bitmap);	/* signal an error */

	unsigned long bit_sidx = start_bit;

	for (
			bit_sidx = bitmap_ffz_from_bit(bitmap, bit_sidx);
			bit_sidx < bitmap_numofbits(bitmap);
			bit_sidx = bitmap_ffz_from_bit(bitmap, bit_sidx + 1) )
	{
		if ( bitmap_test_nr_bits_cleared(bitmap, bit_sidx, bitblklen) ) return bit_sidx;
		if ( (bit_sidx + bitblklen) >= bitmap_numofbits(bitmap) ) break;
		bit_sidx = bit_sidx + bitblklen - 1;	/* bitblklen >= 1 */
	}

	return bitmap_numofbits(bitmap); /* signal an that bitblklen of 0s could not be found */
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_shift_left
 * Description   : Shift a @_bitmap bitmap left by @n bits and store the result into @result_bp.
 *******************************************************************************************************/

static inline void
bitmap_shift_left (const void *const _bitmap, void *const result_bp, const unsigned long n)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p,n=%lu", _bitmap, result_bp, n);

	if ( unlikely ( n == 0 ) )
		return;

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	assert ( result_bitmap->bitlen >= bitmap->bitlen );

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	const unsigned int first_idx = n / (sizeof(*bitmapv) * BITS_IN_BYTE);

	if ( first_idx >= size ) {
		for ( unsigned int i = 0; i < size; ++i )
			obmpv[i] = 0;
		return;
	}

	for ( unsigned int i = 0; i < size - first_idx; ++i )
		obmpv[i] = bitmapv[first_idx + i];
	for ( unsigned int i = size - first_idx; i <= size; ++i )
		obmpv[i] = 0;

	const unsigned int offset = n & ((sizeof(*bitmapv) * BITS_IN_BYTE) - 1);

	if ( offset > 0 ) {
		obmpv[0] <<= offset;
		const unsigned int shift_n = sizeof(*bitmapv) * BITS_IN_BYTE - offset;
		for ( unsigned int i = 1; i < size; ++i ) {
			obmpv[i - 1] |= obmpv[i] >> shift_n;
			obmpv[i] <<= offset;
		}
	}
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bitmap_shift_right
 * Description   : Shift a @_bitmap bitmap right by @n bits and store the result into @result_bp.
 *******************************************************************************************************/

static inline void
bitmap_shift_right (const void *const _bitmap, void *const result_bp, const unsigned long n)
{
	debug_printf_function_trace("bitmap=%p,result_bitmap=%p,n=%lu", _bitmap, result_bp, n);

	if ( unlikely ( n == 0 ) )
		return;

	const bitmap_t *const	bitmap			= _bitmap;
	bitmap_t *const			result_bitmap	= result_bp;

	function_precondition ( bitmap != NULL );
	function_precondition ( result_bitmap != NULL );
#ifndef SKIP_BITMAP_NULL_CHECK
	function_precondition ( (bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,bitmap)->vp != NULL )
									|| bitmap->dynsel == NULL );
	function_precondition ( (result_bitmap->dynsel != NULL && static_cast(dynamic_bitmap_t*,result_bitmap)->vp != NULL )
									|| result_bitmap->dynsel == NULL );
#endif	/* SKIP_BITMAP_NULL_CHECK */

	const unsigned long	*	bitmapv	= bitmap_static_cast(bitmap);
	unsigned long			*	obmpv		= bitmap_static_cast(result_bitmap);
	const unsigned long		size		= bitmap_numoflongs(bitmap);

	const unsigned int first_idx = n / (sizeof(*bitmapv) * BITS_IN_BYTE);

	if ( first_idx >= size ) {
		for ( unsigned int i = 0; i < size; ++i )
			obmpv[i] = 0;
		return;
	}

	for ( unsigned int i = 1; i <= size - first_idx; ++i )
		obmpv[size - i] = bitmapv[size - i - first_idx];
	for ( unsigned int i = 0; i < first_idx; ++i )
		obmpv[i] = 0;

	const unsigned int offset = n & ((sizeof(*bitmapv) * BITS_IN_BYTE) - 1);

	if ( offset > 0 ) {
		obmpv[size - 1] >>= offset;
		const unsigned int shift_n = sizeof(*bitmapv) * BITS_IN_BYTE - offset;
		for ( unsigned int i = size - 1; i > 0; --i ) {
			obmpv[i] |= obmpv[i - 1] << shift_n;
			obmpv[i - 1] >>= offset;
		}
	}
}

#define for_each_long_in_bitmap(_bitmap,_bitsarray)														\
	for ( unsigned long __size = bitmap_numoflongs(_bitmap), (_bitsarray) = 0;						\
			(__size > 0) && (((_bitsarray) = (bitmap_static_cast(_bitmap))[--__size]), 1); )

#define for_each_long_in_bitmap_reverse(_bitmap,_bitsarray)													\
	for ( unsigned long __idx = 0, __size = bitmap_numoflongs(_bitmap), __bitsarray = 0;			\
			(__idx < __size) && (((_bitsarray) = (bitmap_static_cast(_bitmap))[__idx++]), 1); )

#define for_each_long_in_static_bitmap(_bitmap,_bitsarray)													\
	for ( unsigned long __size = bitmap_numoflongs(_bitmap), (_bitsarray) = 0;							\
			(__size > 0) && (((_bitsarray) = (_bitmap)->va[--__size]), 1); )

#define for_each_long_in_static_bitmap_reverse(_bitmap,_bitsarray)										\
	for ( unsigned long __idx = 0, __size = bitmap_numoflongs(_bitmap), __bitsarray = 0;			\
			(__idx < __size) && (((_bitsarray) = (_bitmap)->va[__idx++]), 1); )

#define for_each_long_in_dynamic_bitmap(_bitmap,_bitsarray)													\
	for ( unsigned long __size = bitmap_numoflongs(_bitmap), (_bitsarray) = 0;							\
			(__size > 0) && (((_bitsarray) = (_bitmap)->vp[--__size]), 1); )

#define for_each_long_in_dynamic_bitmap_reverse(_bitmap,_bitsarray)										\
	for ( unsigned long __idx = 0, __size = bitmap_numoflongs(_bitmap), __bitsarray = 0;			\
			(__idx < __size) && (((_bitsarray) = (_bitmap)->vp[__idx++]), 1); )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_BITMAP_H__ */
