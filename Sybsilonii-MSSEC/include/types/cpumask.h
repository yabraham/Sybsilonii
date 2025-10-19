
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpumask.h                                                                       **
 **  Description: Bitmask of all available CPUs in a system.                                      **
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

#if !defined ( __SYBSILONII_SYSTEM_TYPES_CPUMASK_H__ )
#define __SYBSILONII_SYSTEM_TYPES_CPUMASK_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <library/bitmap.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef static_bitmap_t cpumask_t;
typedef dynamic_bitmap_t dynamic_cpumask_t;

typedef struct cpu cpu_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                    _                      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public utility preprocessor macros ░░░▒▒▓█  |                                       //
 //  V                                                      V                     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define declare_static_cpumask(name,ncpus)	declare_static_bitmap((name), (ncpus))
#define define_static_cpumask(name,ncpus)		define_static_bitmap((name), (ncpus))

#define cpumask_numofbits(name)		(*((const unsigned long*)(name)))
#define cpumask_numoflongs(nbits) 	(((nbits) + (sizeof(long) * BITS_IN_BYTE) - 1) / (sizeof(long) * BITS_IN_BYTE))
#define cpumask_numofbytes(nbits)	(sizeof(long) * bitmap_numoflongs(nbits))
#define cpumask_sizeof(name)			(bitmap_numofbytes(bitmap_numofbits(name)))

/*
 * Allocation and deallocation of dynamic cpumasks and other dynamic cpumask-related macros:
 */
#define dynamic_cpumask_allocate(allocator,bitlen)	dynamic_bitmap_allocate((allocator),(bitlen))
#define dynamic_cpumask_delete(cpu_mask)				dynamic_bitmap_delete(cpu_mask)
#define dynamic_cpumask_length(cpu_mask)				dynamic_bitmap_length(cpu_mask)
#define dynamic_cpumask_allocator(cpu_mask)			dynamic_bitmap_allocator(cpu_mask)
#define static_cpumask_init(cpu_mask)					static_bitmap_init(cpu_mask)

#define cpumask_copy(dst_cpumask,src_cpumask)		bitmap_copy((dst_cpumask), (src_cpumask))
#define cpumask_copy_from_bitmask(dst_cpumask,src_bitmask,len) bitmap_copy_from_bitmask((dst_cpumask), (src_bitmap), (len))

#define cpumask_test_equal(cpu_mask1,cpu_mask2)		bitmap_test_equal((cpu_mask1), (cpu_mask2))
#define cpumask_test_similar(cpu_mask1,cpu_mask2)	bitmap_test_similar((cpu_mask1), (cpu_mask2))
#define cpumask_test_cleared(cpu_mask)					bitmap_test_cleared(cpu_mask)
#define cpumask_test_fullyset(cpu_mask)				bitmap_test_fullyset(cpu_mask)
#define cpumask_test_powerof2(cpu_mask)				bitmap_test_powerof2(cpu_mask)
#define cpumask_test_all_1s_or_0(cpu_mask)			bitmap_test_all_1s_or0(cpu_mask)

#define cpumask_test_index_set(cpu_mask,idx)			bitmap_test_bit_set((cpu_mask),(idx))
#define cpumask_test_index_cleared(cpu_mask,idx)	bitmap_test_bit_cleared((cpu_mask),(idx))

#define cpumask_set_idx(cpu_mask,idx)					bitmap_set_bit((cpu_mask),(idx))
#define cpumask_clear_idx(cpu_mask,idx)				bitmap_clear_bit((cpu_mask),(idx))

#define cpumask_set_all_idxs(cpu_mask)					bitmap_set_all_bits(cpu_mask)
#define cpumask_clear_all_idxs(cpu_mask)				bitmap_clear_all_bits(cpu_mask)

#define cpumask_set_index_range(cpu_mask,sidx,eidx)		bitmap_set_bit_range((cpu_mask),(sidx),(eidx))
#define cpumask_clear_index_range(cpu_mask,sidx,eidx)		bitmap_clear_bit_range((cpu_mask),(sidx),(eidx))

#define cpumask_set_index_length(cpu_mask,idx,len)			bitmap_set_bit_length((cpu_mask),(idx),(len))
#define cpumask_clear_index_length(cpu_mask,idx,len)		bitmap_clear_bit_length((cpu_mask),(idx),(len))

#define cpumask_ffs(cpu_mask)	bitmap_ffs(cpu_mask)
#define cpumask_fls(cpu_mask)	bitmap_fls(cpu_mask)
#define cpumask_ffz(cpu_mask)	bitmap_ffz(cpu_mask)
#define cpumask_flz(cpu_mask)	bitmap_flz(cpu_mask)

#define cpumask_ffs_from_idx(cpu_mask,idx)	bitmap_ffs_from_bit((cpu_mask),(idx))
#define cpumask_ffs_up_to_idx(cpu_mask,idx)	bitmap_ffs_up_to_bit((cpu_mask),(idx))

#define cpumask_fls_from_idx(cpu_mask,idx)	bitmap_fls_from_bit((cpu_mask),(idx))
#define cpumask_fls_up_to_idx(cpu_mask,idx)	bitmap_fls_up_to_bit((cpu_mask),(idx))

#define cpumask_ffz_from_idx(cpu_mask,idx)	bitmap_ffz_from_bit((cpu_mask),(idx))
#define cpumask_ffz_up_to_idx(cpu_mask,idx)	bitmap_ffz_up_to_bit((cpu_mask),(idx))

#define cpumask_flz_from_idx(cpu_mask,idx)	bitmap_flz_from_bit((cpu_mask),(idx))
#define cpumask_flz_up_to_idx(cpu_mask,idx)	bitmap_flz_up_to_bit((cpu_mask),(idx))

#define cpumask_invert(cpu_mask,results)		bitmap_invert((cpu_mask),(results))
#define cpumask_and(cpu_mask,results)			bitmap_and((cpu_mask),(results))
#define cpumask_or(cpu_mask,results)			bitmap_or((cpu_mask),(results))
#define cpumask_xor(cpu_mask,results)			bitmap_xor((cpu_mask),(results))

#define cpumask_rotate_left_n(cpu_mask,results,num)	bitmap_rotate_left_n((cpu_mask),(results),(num))
#define cpumask_rotate_right_n(cpu_mask,results,num)	bitmap_rotate_right_n((cpu_mask),(results),(num))

#define cpumask_flip_idxs(cpu_mask,results)								bitmap_flip_bits((cpu_mask),(results))
#define cpumask_turnoff_rightmost_1idx(cpu_mask,results)				bitmap_turnoff_rightmost_1bit((cpu_mask),(results))
#define cpumask_turnoff_rightmost_string_1idx(cpu_mask,results)	bitmap_turnoff_rightmost_string_1bit((cpu_mask),(results))

#define cpumask_turnon_rightmost_0idx(cpu_mask,results)		bitmap_turnon_rightmost_0bit((cpu_mask),(results))
#define cpumask_isolate_rightmost_1idx(cpu_mask,results)		bitmap_isolate_rightmost_1bit((cpu_mask),(results))
#define cpumask_isolate_rightmost_0idx(cpu_mask,results)		bitmap_isolate_rightmost_0bit((cpu_mask),(results))
#define cpumask_form_mask_trail_0s(cpu_mask,results)			bitmap_form_mask_trail_0s((cpu_mask),(results))

#define cpumask_form_mask_rightmost_1idx_trail_0s(cpu_mask,results)	bitmap_form_mask_rightmost_1bit_trail_0s((cpu_mask),(results))
#define cpumask_propagate_rightmost_1idx(cpu_mask,results)				bitmap_propagate_rightmost_1bit((cpu_mask),(results))

#define cpumask_first_cpu(cpu_mask)				(bitmap_ffs(cpu_mask))
#define cpumask_last_cpu(cpu_mask)				(bitmap_fls(cpu_mask))
#define cpumask_next_cpu(cpu_mask,idx)			(bitmap_ffs_from_idx(&(cpu_mask), (cpu_idx) + 1))
#define cpumask_previous_cpu(cpu_mask,idx)	(bitmap_fls_up_to_idx(&(cpu_mask), (cpu_idx) - 1))

#define for_each_cpu_index_in_system(cpu_idx)																	\
	for (	(cpu_idx) = 0; (cpu_idx) < __sys_max_CPUs; ++(cpu_idx) )

#define for_each_cpu_index_in_mask(cpu_idx,mask)																\
	for (	(cpu_idx) = cpumask_ffs(&(mask));																		\
			(cpu_idx) < cpumask_numofbits(&(mask));																\
			(cpu_idx) = cpumask_ffs_from_idx(&(mask), (cpu_idx) + 1) )

#define for_each_cpu_index_not_in_mask(cpu_idx,mask)															\
	for (	(cpu_idx) = cpumask_ffz(&(mask));																		\
			(cpu_idx) < cpumask_numofbits(&(mask));																\
			(cpu_idx) = cpumask_ffz_from_idx(&(mask), (cpu_idx) + 1) )

#define for_each_cpu_index_in_mask_backwards(cpu_idx,mask)													\
	for (	(cpu_idx) = cpumask_fls(&(mask) + 1);																	\
			((cpu_idx)--) > 0 && (cpu_idx) < cpumask_numofbits(&(mask));									\
			(cpu_idx) = cpumask_fls_up_to_idx(&(mask), (cpu_idx)) )

#define for_each_cpu_index_not_in_mask_backwards(cpu_idx,mask)												\
	for (	(cpu_idx) = cpumask_flz(&(mask) + 1);																	\
			((cpu_idx)--) > 0 && (cpu_idx) < cpumask_numofbits(&(mask));									\
			(cpu_idx) = cpumask_flz_up_to_idx(&(mask), (cpu_idx)) )

#define for_each_cpu_in_mask_cast(cpu,cpu_idx,mask,cast_func)												\
	for (	(cpu_idx) = cpumask_ffs(&(mask)),																		\
				(cpu) = ((cpu_idx) < cpumask_numofbits(&(mask)))												\
					? cast_func(__mm_percpu(__sys_cpus, cpu_idx)) : NULL;										\
			(cpu_idx) < cpumask_numofbits(&(mask));																\
			(cpu_idx) = cpumask_ffs_from_idx(&(mask), (cpu_idx) + 1),										\
				(cpu) = ((cpu_idx) < cpumask_numofbits(&(mask)))												\
					? cast_func(__mm_percpu(__sys_cpus, cpu_idx)) : NULL )

#define for_each_cpu_in_mask(cpu,cpu_idx,mask)																	\
	for_each_cpu_in_mask_cast((cpu),(cpu_idx),(mask),(void*))

#define for_each_cpu_in_mask_backwards(cpu,cpu_idx,mask)														\
	for (	(cpu_idx) = cpumask_fls(&(mask)),																		\
				(cpu) = ((cpu_idx) < cpumask_numofbits(&(mask)))												\
					? (void*) __mm_percpu(__sys_cpus, cpu_idx) : NULL;											\
			((cpu_idx)--) > 0 && (cpu_idx) < cpumask_numofbits(&(mask));									\
			(cpu_idx) = cpumask_fls_up_to_idx(&(mask), (cpu_idx)),											\
				(cpu) = ((cpu_idx) < cpumask_numofbits(&(mask)))												\
					? (void*) __mm_percpu(__sys_cpus, cpu_idx) : NULL )

#define for_each_cpu_in_table(cpu,cpus_tbl,cpu_idx,mask)														\
	for (	(cpu_idx) = cpumask_ffs(&(mask)),																		\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL;		\
			(cpu_idx) < cpumask_numofbits(&(mask));																\
			(cpu_idx) = cpumask_ffs_from_idx(&(mask), (cpu_idx) + 1),										\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL )		\

#define for_each_cpu_not_in_table(cpu,cpus_tbl,cpu_idx,mask)												\
	for (	(cpu_idx) = cpumask_ffz(&(mask)),																		\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL;		\
			(cpu_idx) < cpumask_numofbits(&(mask));																\
			(cpu_idx) = cpumask_ffz_from_idx(&(mask), (cpu_idx) + 1),										\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL )		\

#define for_each_cpu_in_table_backwards(cpu,cpus_tbl,cpu_idx,mask)										\
	for (	(cpu_idx) = cpumask_fls(&(mask)),																		\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL;		\
			((cpu_idx)--) > 0 && (cpu_idx) < cpumask_numofbits(&(mask));									\
			(cpu_idx) = cpumask_fls_up_to_idx(&(mask), (cpu_idx)),											\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL )		\

#define for_each_cpu_not_in_table_backwards(cpu,cpus_tbl,cpu_idx,mask)									\
	for (	(cpu_idx) = cpumask_flz(&(mask)),																		\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL;		\
			((cpu_idx)--) > 0 && (cpu_idx) < cpumask_numofbits(&(mask));									\
			(cpu_idx) = cpumask_flz_up_to_idx(&(mask), (cpu_idx)),											\
				(cpu) = (cpu_idx) < cpumask_numofbits(&(mask)) ? (cpus_tbl)[(cpu_idx)] : NULL )		\

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_TYPES_CPUMASK_H__ */
