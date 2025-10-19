
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architectures/x86/machine/apics/apic_mask.h                                     **
 **  Description: Bitmask of APIC units in a system.                                              **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_APICMASK_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_APICMASK_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <library/bitmap.h>

typedef static_bitmap_t __x86_apic_mask_t;
typedef dynamic_bitmap_t __x86_dynamic_apic_mask_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                    _                      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public utility preprocessor macros ░░░▒▒▓█  |                                       //
 //  V                                                      V                     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define declare_static_x86_apic_mask(name,napics)	declare_static_bitmap((name), (napics))
#define define_static_x86_apic_mask(name,napics)	define_static_bitmap((name), (napics))

#define __x86_apic_mask_numofbits(name)		(*((const unsigned long*)(name)))
#define __x86_apic_mask_numoflongs(nbits) 	(((nbits) + (sizeof(long) * BITS_IN_BYTE) - 1) / (sizeof(long) * BITS_IN_BYTE))
#define __x86_apic_mask_numofbytes(nbits)	(sizeof(long) * bitmap_numoflongs(nbits))
#define __x86_apic_mask_sizeof(name)			(bitmap_numofbytes(bitmap_numofbits(name)))

/*
 * Allocation and deallocation of dynamic __x86_apic_masks and other dynamic __x86_apic_mask-related macros:
 */
#define __x86_dynamic_apic_mask_allocate(allocator,bitlen)	dynamic_bitmap_allocate((allocator),(bitlen))
#define __x86_dynamic_apic_mask_delete(apic_mask)		dynamic_bitmap_delete(apic_mask)
#define __x86_dynamic_apic_mask_length(apic_mask)		dynamic_bitmap_length(apic_mask)
#define __x86_dynamic_apic_mask_allocator(apic_mask)	dynamic_bitmap_allocator(apic_mask)
#define __x86_static_apic_mask_init(apic_mask)			static_bitmap_init(apic_mask)

#define __x86_apic_mask_copy(dst_apic_mask,src_apic_mask)			bitmap_copy((dst_apic_mask), (src_apic_mask))
#define __x86_apic_mask_copy_from_bitmask(dst_apic_mask,src_bitmask,len) bitmap_copy_from_bitmask((dst_apic_mask), (src_bitmap), (len))

#define __x86_apic_mask_test_equal(apic_mask1,apic_mask2)	bitmap_test_equal ((apic_mask1), (apic_mask2))
#define __x86_apic_mask_test_similar(apic_mask1,apic_mask2)	bitmap_test_similar ((apic_mask1), (apic_mask2))
#define __x86_apic_mask_test_cleared(apic_mask)					bitmap_test_cleared (apic_mask)
#define __x86_apic_mask_test_fullyset(apic_mask)				bitmap_test_fullyset (apic_mask)
#define __x86_apic_mask_test_powerof2(apic_mask)				bitmap_test_powerof2 (apic_mask)
#define __x86_apic_mask_test_all_1s_or_0(apic_mask)			bitmap_test_all_1s_or0 (apic_mask)

#define __x86_apic_mask_test_index_set(apic_mask,idx)			bitmap_test_bit_set((apic_mask),(idx))
#define __x86_apic_mask_test_index_cleared(apic_mask,idx)	bitmap_test_bit_cleared((apic_mask),(idx))

#define __x86_apic_mask_set_idx(apic_mask,idx)					bitmap_set_bit ((apic_mask),(idx))
#define __x86_apic_mask_clear_idx(apic_mask,idx)				bitmap_clear_bit ((apic_mask),(idx))

#define __x86_apic_mask_set_all_idxs(apic_mask)					bitmap_set_all_bits (apic_mask)
#define __x86_apic_mask_clear_all_idxs(apic_mask)				bitmap_clear_allbits (apic_mask)

#define __x86_apic_mask_set_idx_range(apic_mask,sidx,eidx)		bitmap_set_bit_range ((apic_mask),(sidx),(eidx))
#define __x86_apic_mask_clear_idx_range(apic_mask,sidx,eidx)	bitmap_clear_bit_range ((apic_mask),(sidx),(eidx))

#define __x86_apic_mask_set_idx_length(apic_mask,idx,len)		bitmap_set_bit_length ((apic_mask),(idx),(len))
#define __x86_apic_mask_clear_idx_length(apic_mask,idx,len)		bitmap_clear_bit_length ((apic_mask),(idx),(len))

#define __x86_apic_mask_ffs(apic_mask)	bitmap_ffs(apic_mask)
#define __x86_apic_mask_fls(apic_mask)	bitmap_fls(apic_mask)
#define __x86_apic_mask_ffz(apic_mask)	bitmap_ffz(apic_mask)
#define __x86_apic_mask_flz(apic_mask)	bitmap_flz(apic_mask)

#define __x86_apic_mask_ffs_from_idx(apic_mask,idx)	bitmap_ffs_from_bit((apic_mask),(idx))
#define __x86_apic_mask_ffs_up_to_idx(apic_mask,idx)	bitmap_ffs_up_to_bit((apic_mask),(idx))

#define __x86_apic_mask_fls_from_idx(apic_mask,idx)	bitmap_fls_from_bit((apic_mask),(idx))
#define __x86_apic_mask_fls_up_to_idx(apic_mask,idx)	bitmap_fls_up_to_bit((apic_mask),(idx))

#define __x86_apic_mask_ffz_from_idx(apic_mask,idx)	bitmap_ffz_from_bit((apic_mask),(idx))
#define __x86_apic_mask_ffz_up_to_idx(apic_mask,idx)	bitmap_ffz_up_to_bit((apic_mask),(idx))

#define __x86_apic_mask_flz_from_idx(apic_mask,idx)	bitmap_flz_from_bit((apic_mask),(idx))
#define __x86_apic_mask_flz_up_to_idx(apic_mask,idx)	bitmap_flz_up_to_bit((apic_mask),(idx))

#define __x86_apic_mask_invert(apic_mask,results)		bitmap_invert((apic_mask),(results))
#define __x86_apic_mask_and(apic_mask,results)			bitmap_and((apic_mask),(results))
#define __x86_apic_mask_or(apic_mask,results)			bitmap_or((apic_mask),(results))
#define __x86_apic_mask_xor(apic_mask,results)			bitmap_xor((apic_mask),(results))

#define __x86_apic_mask_rotate_left_n(apic_mask,results,num)	bitmap_rotate_left_n((apic_mask),(results),(num))
#define __x86_apic_mask_rotate_right_n(apic_mask,results,num)	bitmap_rotate_right_n((apic_mask),(results),(num))

#define __x86_apic_mask_flip_idxs(apic_mask,results)								bitmap_flip_bits((apic_mask),(results))
#define __x86_apic_mask_turnoff_rightmost_1idx(apic_mask,results)				bitmap_turnoff_rightmost_1bit((apic_mask),(results))
#define __x86_apic_mask_turnoff_rightmost_string_1idx(apic_mask,results)	bitmap_turnoff_rightmost_string_1bit((apic_mask),(results))

#define __x86_apic_mask_turnon_rightmost_0idx(apic_mask,results)		bitmap_turnon_rightmost_0bit((apic_mask),(results))
#define __x86_apic_mask_isolate_rightmost_1idx(apic_mask,results)		bitmap_isolate_rightmost_1bit((apic_mask),(results))
#define __x86_apic_mask_isolate_rightmost_0idx(apic_mask,results)		bitmap_isolate_rightmost_0bit((apic_mask),(results))
#define __x86_apic_mask_form_mask_trail_0s(apic_mask,results)			bitmap_form_mask_trail_0s((apic_mask),(results))

#define __x86_apic_mask_form_mask_rightmost_1idx_trail_0s(apic_mask,results)	bitmap_form_mask_rightmost_1bit_trail_0s((apic_mask),(results))
#define __x86_apic_mask_propagate_rightmost_1idx(apic_mask,results)				bitmap_propagate_rightmost_1bit((apic_mask),(results))

#define __x86_apic_mask_first_apic(apic_mask)			(bitmap_ffs(apic_mask))
#define __x86_apic_mask_last_apic(apic_mask)				(bitmap_fls(apic_mask))
#define __x86_apic_mask_next_apic(apic_mask,idx)		(bitmap_ffs_from_idx(&(apic_mask), (apic_idx) + 1))
#define __x86_apic_mask_previous_apic(apic_mask,idx)	(bitmap_fls_up_to_idx(&(apic_mask), (apic_idx) - 1))

#define for_each_apic_in_mask(apic,apic_idx,mask)																											\
	for (	(apic_idx) = __x86_apic_mask_ffs(&(mask)),																										\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? __sys_apics[(apic_idx)]) : NULL;								\
			(apic_idx) < __x86_apic_mask_numofbits(&(mask));																								\
			(apic_idx) = __x86_apic_mask_ffs_from_idx(&(mask), (apic_idx) + 1),																		\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? atomic_pointer_read(&__sys_apics[(apic_idx)]) : NULL )

#define for_each_apic_in_mask_backwards(apic,apic_idx,mask)																								\
	for (	(apic_idx) = __x86_apic_mask_fls(&(mask)),																										\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? atomic_pointer_read(&__sys_apics[(apic_idx)]) : NULL;	\
			((apic_idx)--) > 0 && (apic_idx) < __x86_apic_mask_numofbits(&(mask));																	\
			(apic_idx) = __x86_apic_mask_fls_up_to_idx(&(mask), (apic_idx)),																			\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? atomic_pointer_read(&__sys_apics[(apic_idx)]) : NULL )

#define for_each_apic_in_table(apic,apics_tbl,apic_idx,mask)																\
	for (	(apic_idx) = __x86_apic_mask_ffs(&(mask)),																			\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL;		\
			(apic_idx) < __x86_apic_mask_numofbits(&(mask));																	\
			(apic_idx) = __x86_apic_mask_ffs_from_idx(&(mask), (apic_idx) + 1),											\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL )	\

#define for_each_apic_not_in_table(apic,apics_tbl,apic_idx,mask)															\
	for (	(apic_idx) = __x86_apic_mask_ffz(&(mask)),																			\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL;		\
			(apic_idx) < __x86_apic_mask_numofbits(&(mask));																	\
			(apic_idx) = __x86_apic_mask_ffz_from_idx(&(mask), (apic_idx) + 1),											\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL )	\

#define for_each_apic_in_table_backwards(apic,apics_tbl,apic_idx,mask)													\
	for (	(apic_idx) = __x86_apic_mask_fls(&(mask)),																			\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL;		\
			((apic_idx)--) > 0 && (apic_idx) < __x86_apic_mask_numofbits(&(mask));										\
			(apic_idx) = __x86_apic_mask_fls_up_to_idx(&(mask), (apic_idx)),												\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL )	\

#define for_each_apic_not_in_table_backwards(apic,apics_tbl,apic_idx,mask)												\
	for (	(apic_idx) = __x86_apic_mask_flz(&(mask)),																			\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL;		\
			((apic_idx)--) > 0 && (apic_idx) < __x86_apic_mask_numofbits(&(mask));										\
			(apic_idx) = __x86_apic_mask_flz_up_to_idx(&(mask), (apic_idx)),												\
				(apic) = ((apic_idx) < __x86_apic_mask_numofbits(&(mask))) ? (apics_tbl)[(apic_idx)] : NULL )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_APICMASK_H__ */
