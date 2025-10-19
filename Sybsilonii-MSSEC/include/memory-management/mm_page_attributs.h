
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_page_attributes.h                                          **
 **  Description: Bitmask representation of physical page attributes.                             **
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

#if !defined ( __SYBSILONII_SYSTEM_MEMORY_MANAGEMENT_PAGE_ATTRIBUTES_H__ )
#define __SYBSILONII_SYSTEM_MEMORY_MANAGEMENT_PAGE_ATTRIBUTES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <library/bitmap.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef static_bitmap_t mm_page_attributes_mask_t;
typedef dynamic_bitmap_t dynamic_mm_page_attributes_mask_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define declare_static_mm_page_attributes_mask(_name,_nr_capabilities)	declare_static_bitmap((_name), (_nr_capabilities))
#define define_static_mm_page_attributes_mask(_name,_nr_capabilities)	define_static_bitmap((_name), (_nr_capabilities))

#define mm_page_attributes_mask_numof_features(name)	(*((const unsigned long*)(name)))
#define mm_page_attributes_mask_numoflongs(nbits) 		(((nbits) + (sizeof(long) * BITS_IN_BYTE) - 1) / (sizeof(long) * BITS_IN_BYTE))
#define mm_page_attributes_mask_numofbytes(nbits)		(sizeof(long) * bitmap_numoflongs(nbits))
#define mm_page_attributes_mask_sizeof(name)				(bitmap_numofbytes(bitmap_numof_features(name)))

/*
 * Allocation and deallocation of dynamic mm_page_attributes_masks and other dynamic mm_page_attributes_mask-related macros:
 */
#define dynamic_mm_page_attributes_mask_allocate(_allocator,bitlen)		dynamic_bitmap_allocate((_allocator),(bitlen))
#define dynamic_mm_page_attributes_mask_delete(_capabilities_mask)		dynamic_bitmap_delete(_capabilities_mask)
#define dynamic_mm_page_attributes_mask_length(_capabilities_mask)		dynamic_bitmap_length(_capabilities_mask)
#define dynamic_mm_page_attributes_mask_allocator(_capabilities_mask)	dynamic_bitmap_allocator(_capabilities_mask)

#define static_mm_page_attributes_mask_init(_capabilities_mask)	static_bitmap_init(_capabilities_mask)
#define mm_page_attributes_mask_clear_all(_capabilities_mask)		bitmap_clear_all_bits(_capabilities_mask)

#define mm_page_attributes_mask_copy(_dst_mm_page_attributes_mask,_src_mm_page_attributes_mask)			\
	bitmap_copy((_dst_mm_page_attributes_mask), (_src_mm_page_attributes_mask))
#define mm_page_attributes_mask_copy_from_bitmask(_dst_mm_page_attributes_mask,_src_bitmask,_len)	\
	bitmap_copy_from_bitmask((_dst_mm_page_attributes_mask), (_src_bitmap), (_len))

#define mm_page_attributes_mask_test_equal(_capabilities_mask1,_capabilities_mask2)		\
	bitmap_test_equal ((_capabilities_mask1), (_capabilities_mask2))
#define mm_page_attributes_mask_test_similar(_capabilities_mask1,_capabilities_mask2)		\
	bitmap_test_similar ((_capabilities_mask1), (_capabilities_mask2))

#define mm_page_attributes_mask_test_cleared(_capabilities_mask)		bitmap_test_cleared (_capabilities_mask)
#define mm_page_attributes_mask_test_fullyset(_capabilities_mask)	bitmap_test_fullyset (_capabilities_mask)
#define mm_page_attributes_mask_test_powerof2(_capabilities_mask)	bitmap_test_powerof2 (_capabilities_mask)
#define mm_page_attributes_mask_test_all_1s_or_0(_capabilities_mask)	bitmap_test_all_1s_or0 (_capabilities_mask)

#define mm_page_attributes_mask_test_capability_set(_capabilities_mask,_capability)		\
	bitmap_test_bit_set((_capabilities_mask), (_capability))
#define mm_page_attributes_mask_test_capability_cleared(_capabilities_mask,_capability)	\
	bitmap_test_bit_cleared((_capabilities_mask), (_capability))

#define mm_page_attributes_mask_set_capability(_capabilities_mask,_capability)		\
	bitmap_set_bit ((_capabilities_mask), (_capability))
#define mm_page_attributes_mask_clear_capability(_capabilities_mask,_capability)	\
	bitmap_clear_bit ((_capabilities_mask), (_capability))

#define mm_page_attributes_mask_ffs(_capabilities_mask)	bitmap_ffs(_capabilities_mask)
#define mm_page_attributes_mask_fls(_capabilities_mask)	bitmap_fls(_capabilities_mask)
#define mm_page_attributes_mask_ffz(_capabilities_mask)	bitmap_ffz(_capabilities_mask)
#define mm_page_attributes_mask_flz(_capabilities_mask)	bitmap_flz(_capabilities_mask)

#define mm_page_attributes_mask_ffs_from_idx(_capabilities_mask,_idx)	bitmap_ffs_from_bit((_capabilities_mask),(_idx))
#define mm_page_attributes_mask_ffs_up_to_idx(_capabilities_mask,_idx)	bitmap_ffs_up_to_bit((_capabilities_mask),(_idx))

#define mm_page_attributes_mask_fls_from_idx(_capabilities_mask,_idx)	bitmap_fls_from_bit((_capabilities_mask),(_idx))
#define mm_page_attributes_mask_fls_up_to_idx(_capabilities_mask,_idx)	bitmap_fls_up_to_bit((_capabilities_mask),(_idx))

#define mm_page_attributes_mask_ffz_from_idx(_capabilities_mask,_idx)	bitmap_ffz_from_bit((_capabilities_mask),(_idx))
#define mm_page_attributes_mask_ffz_up_to_idx(_capabilities_mask,_idx)	bitmap_ffz_up_to_bit((_capabilities_mask),(_idx))

#define mm_page_attributes_mask_flz_from_idx(_capabilities_mask,_idx)	bitmap_flz_from_bit((_capabilities_mask),(_idx))
#define mm_page_attributes_mask_flz_up_to_idx(_capabilities_mask,_idx)	bitmap_flz_up_to_bit((_capabilities_mask),(_idx))

#define mm_page_attributes_mask_invert(_capabilities_mask,_results)	bitmap_invert((_capabilities_mask), (_results))
#define mm_page_attributes_mask_and(_capabilities_mask,_results)		bitmap_and((_capabilities_mask), (_results))
#define mm_page_attributes_mask_or(_capabilities_mask,_results)		bitmap_or((_capabilities_mask),( _results))
#define mm_page_attributes_mask_xor(_capabilities_mask,_results)		bitmap_xor((_capabilities_mask),( _results))

#define for_each_cpu_capability_in_mask(_capability,_mask)															\
	for (	(_capability) = mm_page_attributes_mask_ffs(&(_mask));														\
			(_capability) < mm_page_attributes_mask_numof_features(&(_mask));										\
			(_capability) = mm_page_attributes_mask_ffs_from_idx(&(_mask), (_capability) + 1) )

#define for_each_cpu_capability_not_in_mask(_capability,_mask)														\
	for (	(_capability) = mm_page_attributes_mask_ffz(&(_mask));														\
			(_capability) < mm_page_attributes_mask_numof_features(&(_mask));										\
			(_capability) = mm_page_attributes_mask_ffz_from_idx(&(_mask), (_capability) + 1) )

#define for_each_cpu_capability_in_mask_backwards(_capability,_mask)												\
	for (	(_capability) = mm_page_attributes_mask_fls(&(_mask) + 1);													\
			((_capability)--) > 0 && (_capability) < mm_page_attributes_mask_numof_features(&(_mask));		\
			(_capability) = mm_page_attributes_mask_fls_up_to_idx(&(_mask), (_capability)) )

#define for_each_cpu_capability_not_in_mask_backwards(_capability,_mask)										\
	for (	(_capability) = mm_page_attributes_mask_flz(&(_mask) + 1);													\
			((_capability)--) > 0 && (_capability) < mm_page_attributes_mask_numof_features(&(_mask));		\
			(_capability) = mm_page_attributes_mask_flz_up_to_idx(&(_mask), (_capability)) )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_MEMORY_MANAGEMENT_PAGE_ATTRIBUTES_H__ */
