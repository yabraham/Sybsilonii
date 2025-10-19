
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/cpu_errata_mask.h                                                       **
 **  Description: Bitmask representation of known CPU errata (bugs).                              **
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

#if !defined ( __SYBSILONII_SYSTEM_MACHINE_CPU_ERRATA_H__ )
#define __SYBSILONII_SYSTEM_MACHINE_CPU_ERRATA_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <library/bitmap.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef static_bitmap_t cpu_errata_mask_t;
typedef dynamic_bitmap_t dynamic_cpu_errata_mask_t;

#define declare_static_cpu_errata_mask(_name,_nr_errata)	declare_static_bitmap((_name), (_nr_errata))
#define define_static_cpu_errata_mask(_name,_nr_errata)	define_static_bitmap((_name), (_nr_errata))

#define cpu_errata_mask_numof_features(name)	(*((const unsigned long*)(name)))
#define cpu_errata_mask_numoflongs(nbits) 	(((nbits) + (sizeof(long) * BITS_IN_BYTE) - 1) / (sizeof(long) * BITS_IN_BYTE))
#define cpu_errata_mask_numofbytes(nbits)		(sizeof(long) * bitmap_numoflongs(nbits))
#define cpu_errata_mask_sizeof(name)			(bitmap_numofbytes(bitmap_numof_features(name)))

/*
 * Allocation and deallocation of dynamic cpu_errata_masks and other dynamic cpu_errata_mask-related macros:
 */
#define dynamic_cpu_errata_mask_allocate(_allocator,bitlen)		dynamic_bitmap_allocate((_allocator),(bitlen))
#define dynamic_cpu_errata_mask_delete(_errata_mask)				dynamic_bitmap_delete(_errata_mask)
#define dynamic_cpu_errata_mask_length(_errata_mask)				dynamic_bitmap_length(_errata_mask)
#define dynamic_cpu_errata_mask_allocator(_errata_mask)			dynamic_bitmap_allocator(_errata_mask)

#define static_cpu_errata_mask_init(_errata_mask)	static_bitmap_init(_errata_mask)
#define cpu_errata_mask_clear_all(_errata_mask)		bitmap_clear_all_bits(_errata_mask)

#define cpu_errata_mask_copy(_dst_cpu_errata_mask,_src_cpu_errata_mask)					\
	bitmap_copy((_dst_cpu_errata_mask), (_src_cpu_errata_mask))
#define cpu_errata_mask_copy_from_bitmask(_dst_cpu_errata_mask,_src_bitmask,_len)	\
	bitmap_copy_from_bitmask((_dst_cpu_errata_mask), (_src_bitmap), (_len))

#define cpu_errata_mask_test_equal(_errata_mask1,_errata_mask2)		\
	bitmap_test_equal ((_errata_mask1), (_errata_mask2))
#define cpu_errata_mask_test_similar(_errata_mask1,_errata_mask2)		\
	bitmap_test_similar ((_errata_mask1), (_errata_mask2))

#define cpu_errata_mask_test_cleared(_errata_mask)			bitmap_test_cleared (_errata_mask)
#define cpu_errata_mask_test_fullyset(_errata_mask)		bitmap_test_fullyset (_errata_mask)
#define cpu_errata_mask_test_powerof2(_errata_mask)		bitmap_test_powerof2 (_errata_mask)
#define cpu_errata_mask_test_all_1s_or_0(_errata_mask)	bitmap_test_all_1s_or0 (_errata_mask)

#define cpu_errata_mask_test_erratum_set(_errata_mask,_erratum)		\
	bitmap_test_bit_set((_errata_mask), (_erratum))
#define cpu_errata_mask_test_erratum_cleared(_errata_mask,_erratum)	\
	bitmap_test_bit_cleared((_errata_mask), (_erratum))

#define cpu_errata_mask_set_erratum(_errata_mask,_erratum)		\
	bitmap_set_bit ((_errata_mask), (_erratum))
#define cpu_errata_mask_clear_erratum(_errata_mask,_erratum)	\
	bitmap_clear_bit ((_errata_mask), (_erratum))

#define cpu_errata_mask_ffs(_errata_mask)	bitmap_ffs(_errata_mask)
#define cpu_errata_mask_fls(_errata_mask)	bitmap_fls(_errata_mask)
#define cpu_errata_mask_ffz(_errata_mask)	bitmap_ffz(_errata_mask)
#define cpu_errata_mask_flz(_errata_mask)	bitmap_flz(_errata_mask)

#define cpu_errata_mask_ffs_from_idx(_errata_mask,_idx)	bitmap_ffs_from_bit((_errata_mask),(_idx))
#define cpu_errata_mask_ffs_up_to_idx(_errata_mask,_idx)	bitmap_ffs_up_to_bit((_errata_mask),(_idx))

#define cpu_errata_mask_fls_from_idx(_errata_mask,_idx)	bitmap_fls_from_bit((_errata_mask),(_idx))
#define cpu_errata_mask_fls_up_to_idx(_errata_mask,_idx)	bitmap_fls_up_to_bit((_errata_mask),(_idx))

#define cpu_errata_mask_ffz_from_idx(_errata_mask,_idx)	bitmap_ffz_from_bit((_errata_mask),(_idx))
#define cpu_errata_mask_ffz_up_to_idx(_errata_mask,_idx)	bitmap_ffz_up_to_bit((_errata_mask),(_idx))

#define cpu_errata_mask_flz_from_idx(_errata_mask,_idx)	bitmap_flz_from_bit((_errata_mask),(_idx))
#define cpu_errata_mask_flz_up_to_idx(_errata_mask,_idx)	bitmap_flz_up_to_bit((_errata_mask),(_idx))

#define cpu_errata_mask_invert(_errata_mask,_results)	bitmap_invert((_errata_mask), (_results))
#define cpu_errata_mask_and(_errata_mask,_results)		bitmap_and((_errata_mask), (_results))
#define cpu_errata_mask_or(_errata_mask,_results)		bitmap_or((_errata_mask),( _results))
#define cpu_errata_mask_xor(_errata_mask,_results)		bitmap_xor((_errata_mask),( _results))

#define for_each_cpu_erratum_in_mask(_erratum,_mask)													\
	for (	(_erratum) = cpu_errata_mask_ffs(&(_mask));													\
			(_erratum) < cpu_errata_mask_numof_features(&(_mask));									\
			(_erratum) = cpu_errata_mask_ffs_from_idx(&(_mask), (_erratum) + 1) )

#define for_each_cpu_erratum_not_in_mask(_erratum,_mask)												\
	for (	(_erratum) = cpu_errata_mask_ffz(&(_mask));													\
			(_erratum) < cpu_errata_mask_numof_features(&(_mask));									\
			(_erratum) = cpu_errata_mask_ffz_from_idx(&(_mask), (_erratum) + 1) )

#define for_each_cpu_erratum_in_mask_backwards(_erratum,_mask)										\
	for (	(_erratum) = cpu_errata_mask_fls(&(_mask) + 1);												\
			((_erratum)--) > 0 && (_erratum) < cpu_errata_mask_numof_features(&(_mask));		\
			(_erratum) = cpu_errata_mask_fls_up_to_idx(&(_mask), (_erratum)) )

#define for_each_cpu_erratum_not_in_mask_backwards(_erratum,_mask)								\
	for (	(_erratum) = cpu_errata_mask_flz(&(_mask) + 1);												\
			((_erratum)--) > 0 && (_erratum) < cpu_errata_mask_numof_features(&(_mask));		\
			(_erratum) = cpu_errata_mask_flz_up_to_idx(&(_mask), (_erratum)) )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_MACHINE_CPU_ERRATA_H__ */
