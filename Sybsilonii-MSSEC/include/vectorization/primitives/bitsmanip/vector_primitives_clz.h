
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_clz.h                                                         **
 **  Description: Vector clz (x,y) primitives.                                                    **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) clz ANSI C stclzard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution clz use in source clz binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions clz the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions clz the following disclaimer in the
 *     documentation clz/or other materials provided with the distribution.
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_CLZ_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_CLZ_H__ __FILE__

#include <types.h>
#include <vectorization/vector_utility_macros.h>
#include <architecture/primitives.h>
#include <utilities/bitsop_clz_ctz.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_VECTORIZED_CLZ_64BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int8,2) (a,b)
#	define vector_primitive_clz_int16l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int16,2) (a,b)
#	define vector_primitive_clz_int32l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int32,2) (a,b)
#	define vector_primitive_clz_int8l4(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int8,4) (a,b)
#	define vector_primitive_clz_int16l4(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int16,4) (a,b)
#	define vector_primitive_clz_int8l8(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int8,8) (a,b)
#	define vector_primitive_clz_uint8l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,2) (a,b)
#	define vector_primitive_clz_uint16l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,2) (a,b)
#	define vector_primitive_clz_uint32l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint32,2) (a,b)
#	define vector_primitive_clz_uint8l4(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,4) (a,b)
#	define vector_primitive_clz_uint16l4(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,4) (a,b)
#	define vector_primitive_clz_uint8l8(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_64BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int8,2) (a,b)
#	define vector_primitive_clz_int16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int16,2) (a,b)
#	define vector_primitive_clz_int32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int32,2) (a,b)
#	define vector_primitive_clz_int8l4(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int8,4) (a,b)
#	define vector_primitive_clz_int16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int16,4) (a,b)
#	define vector_primitive_clz_int8l8(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int8,8) (a,b)
#	define vector_primitive_clz_uint8l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,2) (a,b)
#	define vector_primitive_clz_uint16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,2) (a,b)
#	define vector_primitive_clz_uint32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint32,2) (a,b)
#	define vector_primitive_clz_uint8l4(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,4) (a,b)
#	define vector_primitive_clz_uint16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,4) (a,b)
#	define vector_primitive_clz_uint8l8(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CLZ_128BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l16(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int8,16) (a,b)
#	define vector_primitive_clz_int16l8(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int16,8) (a,b)
#	define vector_primitive_clz_int32l4(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int32,4) (a,b)
#	define vector_primitive_clz_int64l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int64,2) (a,b)
#	define vector_primitive_clz_uint8l16(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,16) (a,b)
#	define vector_primitive_clz_uint16l8(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,8) (a,b)
#	define vector_primitive_clz_uint32l4(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint32,4) (a,b)
#	define vector_primitive_clz_uint64l2(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_128BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int8,16) (a,b)
#	define vector_primitive_clz_int16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int16,8) (a,b)
#	define vector_primitive_clz_int32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int32,4) (a,b)
#	define vector_primitive_clz_int64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int64,2) (a,b)
#	define vector_primitive_clz_uint8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,16) (a,b)
#	define vector_primitive_clz_uint16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,8) (a,b)
#	define vector_primitive_clz_uint32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint32,4) (a,b)
#	define vector_primitive_clz_uint64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CLZ_256BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l32(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int8,32) (a,b)
#	define vector_primitive_clz_int16l16(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int16,16) (a,b)
#	define vector_primitive_clz_int32l8(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int32,8) (a,b)
#	define vector_primitive_clz_int64l4(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int64,4) (a,b)
#	define vector_primitive_clz_uint8l32(a,b)		__arch_vector_primitive_name(vector_primitive_clz,uint8,32) (a,b)
#	define vector_primitive_clz_uint16l16(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,16) (a,b)
#	define vector_primitive_clz_uint32l8(a,b)		__arch_vector_primitive_name(vector_primitive_clz,uint32,8) (a,b)
#	define vector_primitive_clz_uint64l4(a,b)		__arch_vector_primitive_name(vector_primitive_clz,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_256BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l32(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int8,32) (a,b)
#	define vector_primitive_clz_int16l16(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int16,16) (a,b)
#	define vector_primitive_clz_int32l8(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int32,8) (a,b)
#	define vector_primitive_clz_int64l4(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int64,4) (a,b)
#	define vector_primitive_clz_uint8l32(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,uint8,32) (a,b)
#	define vector_primitive_clz_uint16l16(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,16) (a,b)
#	define vector_primitive_clz_uint32l8(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,uint32,8) (a,b)
#	define vector_primitive_clz_uint64l4(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CLZ_512BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l64(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int8,64) (a,b)
#	define vector_primitive_clz_int16l32(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int16,32) (a,b)
#	define vector_primitive_clz_int32l16(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int32,16) (a,b)
#	define vector_primitive_clz_int64l8(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int64,8) (a,b)
#	define vector_primitive_clz_uint8l64(a,b)		__arch_vector_primitive_name(vector_primitive_clz,uint8,64) (a,b)
#	define vector_primitive_clz_uint16l32(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,32) (a,b)
#	define vector_primitive_clz_uint32l16(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint32,16) (a,b)
#	define vector_primitive_clz_uint64l8(a,b)		__arch_vector_primitive_name(vector_primitive_clz,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_512BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l64(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int8,64) (a,b)
#	define vector_primitive_clz_int16l32(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int16,32) (a,b)
#	define vector_primitive_clz_int32l16(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int32,16) (a,b)
#	define vector_primitive_clz_int64l8(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int64,8) (a,b)
#	define vector_primitive_clz_uint8l64(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,uint8,64) (a,b)
#	define vector_primitive_clz_uint16l32(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,32) (a,b)
#	define vector_primitive_clz_uint32l16(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint32,16) (a,b)
#	define vector_primitive_clz_uint64l8(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_512BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CLZ_1024BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l128(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int8,128) (a,b)
#	define vector_primitive_clz_int16l64(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int16,64) (a,b)
#	define vector_primitive_clz_int32l32(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int32,32) (a,b)
#	define vector_primitive_clz_int64l16(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int64,16) (a,b)
#	define vector_primitive_clz_uint8l128(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,128) (a,b)
#	define vector_primitive_clz_uint16l64(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,64) (a,b)
#	define vector_primitive_clz_uint32l32(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint32,32) (a,b)
#	define vector_primitive_clz_uint64l16(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_1024BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l128(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int8,128) (a,b)
#	define vector_primitive_clz_int16l64(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int16,64) (a,b)
#	define vector_primitive_clz_int32l32(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int32,32) (a,b)
#	define vector_primitive_clz_int64l16(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int64,16) (a,b)
#	define vector_primitive_clz_uint8l128(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,128) (a,b)
#	define vector_primitive_clz_uint16l64(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,64) (a,b)
#	define vector_primitive_clz_uint32l32(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint32,32) (a,b)
#	define vector_primitive_clz_uint64l16(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_1024BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CLZ_2048BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l256(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int8,256) (a,b)
#	define vector_primitive_clz_int16l128(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int16,128) (a,b)
#	define vector_primitive_clz_int32l64(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int32,64) (a,b)
#	define vector_primitive_clz_int64l32(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int64,32) (a,b)
#	define vector_primitive_clz_uint8l256(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,256) (a,b)
#	define vector_primitive_clz_uint16l128(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,128) (a,b)
#	define vector_primitive_clz_uint32l64(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint32,64) (a,b)
#	define vector_primitive_clz_uint64l32(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_2048BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l256(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int8,256) (a,b)
#	define vector_primitive_clz_int16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int16,128) (a,b)
#	define vector_primitive_clz_int32l64(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int32,64) (a,b)
#	define vector_primitive_clz_int64l32(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int64,32) (a,b)
#	define vector_primitive_clz_uint8l256(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,256) (a,b)
#	define vector_primitive_clz_uint16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,128) (a,b)
#	define vector_primitive_clz_uint32l64(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint32,64) (a,b)
#	define vector_primitive_clz_uint64l32(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_2048BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CLZ_4096BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l512(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int8,512) (a,b)
#	define vector_primitive_clz_int16l256(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int16,256) (a,b)
#	define vector_primitive_clz_int32l128(a,b)	__arch_vector_primitive_name(vector_primitive_clz,int32,128) (a,b)
#	define vector_primitive_clz_int64l64(a,b)		__arch_vector_primitive_name(vector_primitive_clz,int64,64) (a,b)
#	define vector_primitive_clz_uint8l512(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint8,512) (a,b)
#	define vector_primitive_clz_uint16l256(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint16,256) (a,b)
#	define vector_primitive_clz_uint32l128(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint32,128) (a,b)
#	define vector_primitive_clz_uint64l64(a,b)	__arch_vector_primitive_name(vector_primitive_clz,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CLZ_4096BIT_INTRINSICS__)
#	define vector_primitive_clz_int8l512(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int8,512) (a,b)
#	define vector_primitive_clz_int16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int16,256) (a,b)
#	define vector_primitive_clz_int32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,int32,128) (a,b)
#	define vector_primitive_clz_int64l64(a,b)		__compiler_vector_primitive_name(vector_primitive_clz,int64,64) (a,b)
#	define vector_primitive_clz_uint8l512(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint8,512) (a,b)
#	define vector_primitive_clz_uint16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint16,256) (a,b)
#	define vector_primitive_clz_uint32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint32,128) (a,b)
#	define vector_primitive_clz_uint64l64(a,b)	__compiler_vector_primitive_name(vector_primitive_clz,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CLZ_4096BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CLZ_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_clz_l1(vector,results,func,offset,tag)					\
	(results)->tag[offset] = func((vector)->tag[offset])

#define vector_primitive_clz_l2(vector,results,func,offset,tag)					\
	{																									\
		(results)->tag[offset] = func((vector)->tag[offset]);							\
		(results)->tag[(offset) + 1] = func((vector)->tag[(offset) + 1]);			\
	}

#define vector_primitive_clz_l4(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l2(vector,results,func,offset,tag);						\
		vector_primitive_clz_l2(vector,results,func,((offset) + 2),tag);			\
	}

#define vector_primitive_clz_l8(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l4(vector,results,func,offset,tag);						\
		vector_primitive_clz_l4(vector,results,func,((offset) + 4),tag);			\
	}

#define vector_primitive_clz_l16(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l8(vector,results,func,offset,tag);						\
		vector_primitive_clz_l8(vector,results,func,((offset) + 8),tag);			\
	}

#define vector_primitive_clz_l32(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l16(vector,results,func,offset,tag);					\
		vector_primitive_clz_l16(vector,results,func,((offset) + 16),tag);		\
	}

#define vector_primitive_clz_l64(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l32(vector,results,func,offset,tag);					\
		vector_primitive_clz_l32(vector,results,func,((offset) + 32),tag);		\
	}

#define vector_primitive_clz_l128(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l64(vector,results,func,offset,tag);					\
		vector_primitive_clz_l64(vector,results,func,((offset) + 64),tag);		\
	}

#define vector_primitive_clz_l256(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l128(vector,results,func,offset,tag);					\
		vector_primitive_clz_l128(vector,results,func,((offset) + 128),tag);		\
	}

#define vector_primitive_clz_l512(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_clz_l256(vector,results,func,offset,tag);					\
		vector_primitive_clz_l256(vector,results,func,((offset) + 256),tag);		\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_64BIT_INSTRUCTIONS__
#	define vector_primitive_clz_int8l2(vector,results)		vector_primitive_clz_l2(vector,results,clzi,0,i)
#	define vector_primitive_clz_int16l2(vector,results)	vector_primitive_clz_l2(vector,results,clzi,0,i)
#	define vector_primitive_clz_int32l2(vector,results)	vector_primitive_clz_l2(vector,results,clzi,0,i)
#	define vector_primitive_clz_uint8l2(vector,results)	vector_primitive_clz_l2(vector,results,clzi,0,u)
#	define vector_primitive_clz_uint16l2(vector,results)	vector_primitive_clz_l2(vector,results,clzi,0,u)
#	define vector_primitive_clz_uint32l2(vector,results)	vector_primitive_clz_l2(vector,results,clzi,0,u)
#	define vector_primitive_clz_int8l4(vector,results)		vector_primitive_clz_l4(vector,results,clzi,0,i)
#	define vector_primitive_clz_int16l4(vector,results)	vector_primitive_clz_l4(vector,results,clzi,0,i)
#	define vector_primitive_clz_uint8l4(vector,results)	vector_primitive_clz_l4(vector,results,clzi,0,u)
#	define vector_primitive_clz_uint16l4(vector,results)	vector_primitive_clz_l4(vector,results,clzi,0,u)
#	define vector_primitive_clz_int8l8(vector,results)		vector_primitive_clz_l8(vector,results,clzi,0,i)
#	define vector_primitive_clz_uint8l8(vector,results)	vector_primitive_clz_l8(vector,results,clzi,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_CLZ_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_128BIT_INSTRUCTIONS__

#	define vector_primitive_clz_int8l16_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int8l8((vector_typename(int8,8)*)(vector),(vector_typename(int8,8)*)(results));							\
		vector_primitive_clz_int8l8((((vector_typename(int8,8)*)(vector)) + 1),(((vector_typename(int8,8)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint8l16_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_uint8l8((vector_typename(uint8,8)*)(vector),(vector_typename(uint8,8)*)(results));						\
		vector_primitive_clz_uint8l8((((vector_typename(uint8,8)*)(vector)) + 1),(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int16l8_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int16l4((vector_typename(int16,4)*)(vector),(vector_typename(int16,4)*)(results));						\
		vector_primitive_clz_int16l4((((vector_typename(int16,4)*)(vector)) + 1),(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint16l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint16l4((vector_typename(uint16,4)*)(vector),(vector_typename(uint16,4)*)(results));						\
		vector_primitive_clz_uint16l4((((vector_typename(uint16,4)*)(vector)) + 1),(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int32l4_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int32l2((vector_typename(int32,2)*)(vector),(vector_typename(int32,2)*)(results));						\
		vector_primitive_clz_int32l2((((vector_typename(int32,2)*)(vector)) + 1),(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint32l4_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint32l2((vector_typename(uint32,2)*)(vector),(vector_typename(uint32,2)*)(results));						\
		vector_primitive_clz_uint32l2((((vector_typename(uint32,2)*)(vector)) + 1),(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int64l2_macro(vector,results)	vector_primitive_clz_l2(vector,results,clzll,0,i)
#	define vector_primitive_clz_uint64l2_macro(vector,results)	vector_primitive_clz_l2(vector,results,clzll,0,u)

#	define vector_primitive_clz_int8l16(vector,results)	vector_primitive_clz_int8l16_macro(vector,results)
#	define vector_primitive_clz_uint8l16(vector,results)	vector_primitive_clz_uint8l16_macro(vector,results)
#	define vector_primitive_clz_int16l8(vector,results)	vector_primitive_clz_int16l8_macro(vector,results)
#	define vector_primitive_clz_uint16l8(vector,results)	vector_primitive_clz_uint16l8_macro(vector,results)
#	define vector_primitive_clz_int32l4(vector,results)	vector_primitive_clz_int32l4_macro(vector,results)
#	define vector_primitive_clz_uint32l4(vector,results)	vector_primitive_clz_uint32l4_macro(vector,results)
#	define vector_primitive_clz_int64l2(vector,results)	vector_primitive_clz_int64l2_macro(vector,results)
#	define vector_primitive_clz_uint64l2(vector,results)	vector_primitive_clz_uint64l2_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CLZ_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_256BIT_INSTRUCTIONS__

#	define vector_primitive_clz_int8l32_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int8l16((vector_typename(int8,16)*)(vector),(vector_typename(int8,16)*)(results));						\
		vector_primitive_clz_int8l16((((vector_typename(int8,16)*)(vector)) + 1),(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint8l32_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint8l16((vector_typename(uint8,16)*)(vector),(vector_typename(uint8,16)*)(results));						\
		vector_primitive_clz_uint8l16((((vector_typename(uint8,16)*)(vector)) + 1),(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int16l16_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int16l8((vector_typename(int16,8)*)(vector),(vector_typename(int16,8)*)(results));						\
		vector_primitive_clz_int16l8((((vector_typename(int16,8)*)(vector)) + 1),(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint16l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint16l8((vector_typename(uint16,8)*)(vector),(vector_typename(uint16,8)*)(results));						\
		vector_primitive_clz_uint16l8((((vector_typename(uint16,8)*)(vector)) + 1),(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int32l8_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int32l4((vector_typename(int32,4)*)(vector),(vector_typename(int32,4)*)(results));						\
		vector_primitive_clz_int32l4((((vector_typename(int32,4)*)(vector)) + 1),(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint32l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint32l4((vector_typename(uint32,4)*)(vector),(vector_typename(uint32,4)*)(results));						\
		vector_primitive_clz_uint32l4((((vector_typename(uint32,4)*)(vector)) + 1),(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int64l4_macro(vector,results)																						\
	{																																									\
		vector_primitive_clz_int64l2((vector_typename(int64,2)*)(vector),(vector_typename(int64,2)*)(results));						\
		vector_primitive_clz_int64l2((((vector_typename(int64,2)*)(vector)) + 1),(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint64l4_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint64l2((vector_typename(uint64,2)*)(vector),(vector_typename(uint64,2)*)(results));						\
		vector_primitive_clz_uint64l2((((vector_typename(uint64,2)*)(vector)) + 1),(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int8l32(vector,results)	vector_primitive_clz_int8l32_macro(vector,results)
#	define vector_primitive_clz_uint8l32(vector,results)	vector_primitive_clz_uint8l32_macro(vector,results)
#	define vector_primitive_clz_int16l16(vector,results)	vector_primitive_clz_int16l16_macro(vector,results)
#	define vector_primitive_clz_uint16l16(vector,results)	vector_primitive_clz_uint16l16_macro(vector,results)
#	define vector_primitive_clz_int32l8(vector,results)	vector_primitive_clz_int32l8_macro(vector,results)
#	define vector_primitive_clz_uint32l8(vector,results)	vector_primitive_clz_uint32l8_macro(vector,results)
#	define vector_primitive_clz_int64l4(vector,results)	vector_primitive_clz_int64l4_macro(vector,results)
#	define vector_primitive_clz_uint64l4(vector,results)	vector_primitive_clz_uint64l4_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CLZ_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_512BIT_INSTRUCTIONS__

#	define vector_primitive_clz_int8l64_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int8l32((vector_typename(int8,32)*)(vector),(vector_typename(int8,32)*)(results));							\
		vector_primitive_clz_int8l32((((vector_typename(int8,32)*)(vector)) + 1),(((vector_typename(int8,32)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint8l64_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint8l32((vector_typename(uint8,32)*)(vector),(vector_typename(uint8,32)*)(results));						\
		vector_primitive_clz_uint8l32((((vector_typename(uint8,32)*)(vector)) + 1),(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int16l32_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int16l16((vector_typename(int16,16)*)(vector),(vector_typename(int16,16)*)(results));						\
		vector_primitive_clz_int16l16((((vector_typename(int16,16)*)(vector)) + 1),(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint16l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint16l16((vector_typename(uint16,16)*)(vector),(vector_typename(uint16,16)*)(results));						\
		vector_primitive_clz_uint16l16((((vector_typename(uint16,16)*)(vector)) + 1),(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int32l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int32l8((vector_typename(int32,8)*)(vector),(vector_typename(int32,8)*)(results));							\
		vector_primitive_clz_int32l8((((vector_typename(int32,8)*)(vector)) + 1),(((vector_typename(int32,8)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint32l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint32l8((vector_typename(uint32,8)*)(vector),(vector_typename(uint32,8)*)(results));						\
		vector_primitive_clz_uint32l8((((vector_typename(uint32,8)*)(vector)) + 1),(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int64l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int64l4((vector_typename(int64,4)*)(vector),(vector_typename(int64,4)*)(results));							\
		vector_primitive_clz_int64l4((((vector_typename(int64,4)*)(vector)) + 1),(((vector_typename(int64,4)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint64l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint64l4((vector_typename(uint64,4)*)(vector),(vector_typename(uint64,4)*)(results));						\
		vector_primitive_clz_uint64l4((((vector_typename(uint64,4)*)(vector)) + 1),(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int8l64(vector,results)	vector_primitive_clz_int8l64_macro(vector,results)
#	define vector_primitive_clz_uint8l64(vector,results)	vector_primitive_clz_uint8l64_macro(vector,results)
#	define vector_primitive_clz_int16l32(vector,results)	vector_primitive_clz_int16l32_macro(vector,results)
#	define vector_primitive_clz_uint16l32(vector,results)	vector_primitive_clz_uint16l32_macro(vector,results)
#	define vector_primitive_clz_int32l16(vector,results)	vector_primitive_clz_int32l16_macro(vector,results)
#	define vector_primitive_clz_uint32l16(vector,results)	vector_primitive_clz_uint32l16_macro(vector,results)
#	define vector_primitive_clz_int64l8(vector,results)	vector_primitive_clz_int64l8_macro(vector,results)
#	define vector_primitive_clz_uint64l8(vector,results)	vector_primitive_clz_uint64l8_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CLZ_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_1024BIT_INSTRUCTIONS__

#	define vector_primitive_clz_int8l128_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int8l64((vector_typename(int8,64)*)(vector),(vector_typename(int8,64)*)(results));							\
		vector_primitive_clz_int8l64((((vector_typename(int8,64)*)(vector)) + 1),(((vector_typename(int8,64)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint8l128_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint8l64((vector_typename(uint8,64)*)(vector),(vector_typename(uint8,64)*)(results));						\
		vector_primitive_clz_uint8l64((((vector_typename(uint8,64)*)(vector)) + 1),(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int16l64_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int16l32((vector_typename(int16,32)*)(vector),(vector_typename(int16,32)*)(results));						\
		vector_primitive_clz_int16l32((((vector_typename(int16,32)*)(vector)) + 1),(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint16l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint16l32((vector_typename(uint16,32)*)(vector),(vector_typename(uint16,32)*)(results));						\
		vector_primitive_clz_uint16l32((((vector_typename(uint16,32)*)(vector)) + 1),(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int32l32_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int32l16((vector_typename(int32,16)*)(vector),(vector_typename(int32,16)*)(results));						\
		vector_primitive_clz_int32l16((((vector_typename(int32,16)*)(vector)) + 1),(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint32l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint32l16((vector_typename(uint32,16)*)(vector),(vector_typename(uint32,16)*)(results));						\
		vector_primitive_clz_uint32l16((((vector_typename(uint32,16)*)(vector)) + 1),(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int64l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_int64l8((vector_typename(int64,8)*)(vector),(vector_typename(int64,8)*)(results));							\
		vector_primitive_clz_int64l8((((vector_typename(int64,8)*)(vector)) + 1),(((vector_typename(int64,8)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint64l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_clz_uint64l8((vector_typename(uint64,8)*)(vector),(vector_typename(uint64,8)*)(results));						\
		vector_primitive_clz_uint64l8((((vector_typename(uint64,8)*)(vector)) + 1),(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int8l128(vector,results)	vector_primitive_clz_int8l128_macro(vector,results)
#	define vector_primitive_clz_uint8l128(vector,results)	vector_primitive_clz_uint8l128_macro(vector,results)
#	define vector_primitive_clz_int16l64(vector,results)	vector_primitive_clz_int16l64_macro(vector,results)
#	define vector_primitive_clz_uint16l64(vector,results)	vector_primitive_clz_uint16l64_macro(vector,results)
#	define vector_primitive_clz_int32l32(vector,results)	vector_primitive_clz_int32l32_macro(vector,results)
#	define vector_primitive_clz_uint32l32(vector,results)	vector_primitive_clz_uint32l32_macro(vector,results)
#	define vector_primitive_clz_int64l16(vector,results)	vector_primitive_clz_int64l16_macro(vector,results)
#	define vector_primitive_clz_uint64l16(vector,results)	vector_primitive_clz_uint64l16_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CLZ_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_2048BIT_INSTRUCTIONS__

#	define vector_primitive_clz_int8l256_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int8l128((vector_typename(int8,128)*)(vector),(vector_typename(int8,128)*)(results));							\
		vector_primitive_clz_int8l128((((vector_typename(int8,128)*)(vector)) + 1),(((vector_typename(int8,128)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint8l256_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint8l128((vector_typename(uint8,128)*)(vector),(vector_typename(uint8,128)*)(results));						\
		vector_primitive_clz_uint8l128((((vector_typename(uint8,128)*)(vector)) + 1),(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int16l128_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int16l64((vector_typename(int16,64)*)(vector),(vector_typename(int16,64)*)(results));							\
		vector_primitive_clz_int16l64((((vector_typename(int16,64)*)(vector)) + 1),(((vector_typename(int16,64)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint16l128_macro(vector,results)																							\
	{																																											\
		vector_primitive_clz_uint16l64((vector_typename(uint16,64)*)(vector),(vector_typename(uint16,64)*)(results));						\
		vector_primitive_clz_uint16l64((((vector_typename(uint16,64)*)(vector)) + 1),(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int32l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int32l32((vector_typename(int32,32)*)(vector),(vector_typename(int32,32)*)(results));							\
		vector_primitive_clz_int32l32((((vector_typename(int32,32)*)(vector)) + 1),(((vector_typename(int32,32)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint32l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint32l32((vector_typename(uint32,32)*)(vector),(vector_typename(uint32,32)*)(results));						\
		vector_primitive_clz_uint32l32((((vector_typename(uint32,32)*)(vector)) + 1),(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int64l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int64l16((vector_typename(int64,16)*)(vector),(vector_typename(int64,16)*)(results));							\
		vector_primitive_clz_int64l16((((vector_typename(int64,16)*)(vector)) + 1),(((vector_typename(int64,16)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint64l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint64l16((vector_typename(uint64,16)*)(vector),(vector_typename(uint64,16)*)(results));						\
		vector_primitive_clz_uint64l16((((vector_typename(uint64,16)*)(vector)) + 1),(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int8l256(vector,results)		vector_primitive_clz_int8l256_macro(vector,results)
#	define vector_primitive_clz_uint8l256(vector,results)		vector_primitive_clz_uint8l256_macro(vector,results)
#	define vector_primitive_clz_int16l128(vector,results)		vector_primitive_clz_int16l128_macro(vector,results)
#	define vector_primitive_clz_uint16l128(vector,results)	vector_primitive_clz_uint16l128_macro(vector,results)
#	define vector_primitive_clz_int32l64(vector,results)		vector_primitive_clz_int32l64_macro(vector,results)
#	define vector_primitive_clz_uint32l64(vector,results)		vector_primitive_clz_uint32l64_macro(vector,results)
#	define vector_primitive_clz_int64l32(vector,results)		vector_primitive_clz_int64l32_macro(vector,results)
#	define vector_primitive_clz_uint64l32(vector,results)		vector_primitive_clz_uint64l32_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CLZ_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CLZ_4096BIT_INSTRUCTIONS__

#	define vector_primitive_clz_int8l512_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int8l256((vector_typename(int8,256)*)(vector),(vector_typename(int8,256)*)(results));							\
		vector_primitive_clz_int8l256((((vector_typename(int8,256)*)(vector)) + 1),(((vector_typename(int8,256)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint8l512_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint8l256((vector_typename(uint8,256)*)(vector),(vector_typename(uint8,256)*)(results));						\
		vector_primitive_clz_uint8l256((((vector_typename(uint8,256)*)(vector)) + 1),(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int16l256_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int16l128((vector_typename(int16,128)*)(vector),(vector_typename(int16,128)*)(results));						\
		vector_primitive_clz_int16l128((((vector_typename(int16,128)*)(vector)) + 1),(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_uint16l256_macro(vector,results)																								\
	{																																												\
		vector_primitive_clz_uint16l128((vector_typename(uint16,128)*)(vector),(vector_typename(uint16,128)*)(results));						\
		vector_primitive_clz_uint16l128((((vector_typename(uint16,128)*)(vector)) + 1),(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int32l128_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int32l64((vector_typename(int32,64)*)(vector),(vector_typename(int32,64)*)(results));							\
		vector_primitive_clz_int32l64((((vector_typename(int32,64)*)(vector)) + 1),(((vector_typename(int32,64)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint32l128_macro(vector,results)																							\
	{																																											\
		vector_primitive_clz_uint32l64((vector_typename(uint32,64)*)(vector),(vector_typename(uint32,64)*)(results));						\
		vector_primitive_clz_uint32l64((((vector_typename(uint32,64)*)(vector)) + 1),(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int64l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_int64l32((vector_typename(int64,32)*)(vector),(vector_typename(int64,32)*)(results));							\
		vector_primitive_clz_int64l32((((vector_typename(int64,32)*)(vector)) + 1),(((vector_typename(int64,32)*)(results)) + 1));		\
	}

#	define vector_primitive_clz_uint64l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_clz_uint64l32((vector_typename(uint64,32)*)(vector),(vector_typename(uint64,32)*)(results));						\
		vector_primitive_clz_uint64l32((((vector_typename(uint64,32)*)(vector)) + 1),(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_clz_int8l512(vector,results)		vector_primitive_clz_int8l512_macro(vector,results)
#	define vector_primitive_clz_uint8l512(vector,results)		vector_primitive_clz_uint8l512_macro(vector,results)
#	define vector_primitive_clz_int16l256(vector,results)		vector_primitive_clz_int16l256_macro(vector,results)
#	define vector_primitive_clz_uint16l256(vector,results)	vector_primitive_clz_uint16l256_macro(vector,results)
#	define vector_primitive_clz_int32l128(vector,results)		vector_primitive_clz_int32l128_macro(vector,results)
#	define vector_primitive_clz_uint32l128(vector,results)	vector_primitive_clz_uint32l128_macro(vector,results)
#	define vector_primitive_clz_int64l64(vector,results)		vector_primitive_clz_int64l64_macro(vector,results)
#	define vector_primitive_clz_uint64l64(vector,results)		vector_primitive_clz_uint64l64_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CLZ_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_clz_charl2			vector_primitive_clz_int8l2
#define vector_primitive_clz_ucharl2		vector_primitive_clz_uint8l2
#define vector_primitive_clz_shortl2		vector_primitive_clz_int16l2
#define vector_primitive_clz_ushortl2		vector_primitive_clz_uint16l2
#define vector_primitive_clz_intl2			vector_primitive_clz_int32l2
#define vector_primitive_clz_uintl2			vector_primitive_clz_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_clz_longl2		vector_primitive_clz_int64l2
#	define vector_primitive_clz_ulongl2		vector_primitive_clz_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl2		vector_primitive_clz_int32l2
#	define vector_primitive_clz_ulongl2		vector_primitive_clz_uint32l2
#endif

#define vector_primitive_clz_charl4			vector_primitive_clz_int8l4
#define vector_primitive_clz_ucharl4		vector_primitive_clz_uint8l4
#define vector_primitive_clz_shortl4		vector_primitive_clz_int16l4
#define vector_primitive_clz_ushortl4		vector_primitive_clz_uint16l4
#define vector_primitive_clz_intl4			vector_primitive_clz_int32l4
#define vector_primitive_clz_uintl4			vector_primitive_clz_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_clz_longl4		vector_primitive_clz_int64l4
#	define vector_primitive_clz_ulongl4		vector_primitive_clz_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl4		vector_primitive_clz_int32l4
#	define vector_primitive_clz_ulongl4		vector_primitive_clz_uint32l4
#endif

#define vector_primitive_clz_charl8			vector_primitive_clz_int8l8
#define vector_primitive_clz_ucharl8		vector_primitive_clz_uint8l8
#define vector_primitive_clz_shortl8		vector_primitive_clz_int16l8
#define vector_primitive_clz_ushortl8		vector_primitive_clz_uint16l8
#define vector_primitive_clz_intl8			vector_primitive_clz_int32l8
#define vector_primitive_clz_uintl8			vector_primitive_clz_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_clz_longl8		vector_primitive_clz_int64l8
#	define vector_primitive_clz_ulongl8		vector_primitive_clz_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl8		vector_primitive_clz_int32l8
#	define vector_primitive_clz_ulongl8		vector_primitive_clz_uint32l8
#endif

#define vector_primitive_clz_charl16		vector_primitive_clz_int8l16
#define vector_primitive_clz_ucharl16		vector_primitive_clz_uint8l16
#define vector_primitive_clz_shortl16		vector_primitive_clz_int16l16
#define vector_primitive_clz_ushortl16		vector_primitive_clz_uint16l16
#define vector_primitive_clz_intl16			vector_primitive_clz_int32l16
#define vector_primitive_clz_uintl16		vector_primitive_clz_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_clz_longl16		vector_primitive_clz_int64l16
#	define vector_primitive_clz_ulongl16	vector_primitive_clz_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl16		vector_primitive_clz_int32l16
#	define vector_primitive_clz_ulongl16	vector_primitive_clz_uint32l16
#endif

#define vector_primitive_clz_charl32		vector_primitive_clz_int8l32
#define vector_primitive_clz_ucharl32		vector_primitive_clz_uint8l32
#define vector_primitive_clz_shortl32		vector_primitive_clz_int16l32
#define vector_primitive_clz_ushortl32		vector_primitive_clz_uint16l32
#define vector_primitive_clz_intl32			vector_primitive_clz_int32l32
#define vector_primitive_clz_uintl32		vector_primitive_clz_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_clz_longl32		vector_primitive_clz_int64l32
#	define vector_primitive_clz_ulongl32	vector_primitive_clz_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl32		vector_primitive_clz_int32l32
#	define vector_primitive_clz_ulongl32	vector_primitive_clz_uint32l32
#endif

#define vector_primitive_clz_charl64		vector_primitive_clz_int8l64
#define vector_primitive_clz_ucharl64		vector_primitive_clz_uint8l64
#define vector_primitive_clz_shortl64		vector_primitive_clz_int16l64
#define vector_primitive_clz_ushortl64		vector_primitive_clz_uint16l64
#define vector_primitive_clz_intl64			vector_primitive_clz_int32l64
#define vector_primitive_clz_uintl64		vector_primitive_clz_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_clz_longl64		vector_primitive_clz_int64l64
#	define vector_primitive_clz_ulongl64	vector_primitive_clz_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl64		vector_primitive_clz_int32l64
#	define vector_primitive_clz_ulongl64	vector_primitive_clz_uint32l64
#endif

#define vector_primitive_clz_charl128		vector_primitive_clz_int8l128
#define vector_primitive_clz_ucharl128		vector_primitive_clz_uint8l128
#define vector_primitive_clz_shortl128		vector_primitive_clz_int16l128
#define vector_primitive_clz_ushortl128	vector_primitive_clz_uint16l128
#define vector_primitive_clz_intl128		vector_primitive_clz_int32l128
#define vector_primitive_clz_uintl128		vector_primitive_clz_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_clz_longl128	vector_primitive_clz_int32l128
#	define vector_primitive_clz_ulongl128	vector_primitive_clz_uint32l128
#endif

#define vector_primitive_clz_charl256		vector_primitive_clz_int8l256
#define vector_primitive_clz_ucharl256		vector_primitive_clz_uint8l256
#define vector_primitive_clz_shortl256		vector_primitive_clz_int16l256
#define vector_primitive_clz_ushortl256	vector_primitive_clz_uint16l256

#define vector_primitive_clz_charl64		vector_primitive_clz_int8l64
#define vector_primitive_clz_ucharl64		vector_primitive_clz_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define clzv_s8l2		vector_primitive_clz_int8l2
#define clzv_s16l2	vector_primitive_clz_int16l2
#define clzv_s32l2	vector_primitive_clz_int32l2
#define clzv_s8l4		vector_primitive_clz_int8l4
#define clzv_s16l4	vector_primitive_clz_int16l4
#define clzv_s8l8		vector_primitive_clz_int8l8
#define clzv_u8l2		vector_primitive_clz_uint8l2
#define clzv_u16l2	vector_primitive_clz_uint16l2
#define clzv_u32l2	vector_primitive_clz_uint32l2
#define clzv_u8l4		vector_primitive_clz_uint8l4
#define clzv_u16l4	vector_primitive_clz_uint16l4
#define clzv_u8l8		vector_primitive_clz_uint8l8

#define clzv_s8l16	vector_primitive_clz_int8l16
#define clzv_s16l8	vector_primitive_clz_int16l8
#define clzv_s32l4	vector_primitive_clz_int32l4
#define clzv_s64l2	vector_primitive_clz_int64l2
#define clzv_u8l16	vector_primitive_clz_uint8l16
#define clzv_u16l8	vector_primitive_clz_uint16l8
#define clzv_u32l4	vector_primitive_clz_uint32l4
#define clzv_u64l2	vector_primitive_clz_uint64l2

#define clzv_s8l32	vector_primitive_clz_int8l32
#define clzv_u8l32	vector_primitive_clz_uint8l32
#define clzv_s16l16	vector_primitive_clz_int16l16
#define clzv_u16l16	vector_primitive_clz_uint16l16
#define clzv_s32l8	vector_primitive_clz_int32l8
#define clzv_u32l8	vector_primitive_clz_uint32l8
#define clzv_s64l4	vector_primitive_clz_int64l4
#define clzv_u64l4	vector_primitive_clz_uint64l4

#define clzv_s8l64	vector_primitive_clz_int8l64
#define clzv_u8l64	vector_primitive_clz_uint8l64
#define clzv_s16l32	vector_primitive_clz_int16l32
#define clzv_u16l32	vector_primitive_clz_uint16l32
#define clzv_s32l16	vector_primitive_clz_int32l16
#define clzv_u32l16	vector_primitive_clz_uint32l16
#define clzv_s64l8	vector_primitive_clz_int64l8
#define clzv_u64l8	vector_primitive_clz_uint64l8

#define clzv_s8l128	vector_primitive_clz_int8l128
#define clzv_u8l128	vector_primitive_clz_uint8l128
#define clzv_s16l64	vector_primitive_clz_int16l64
#define clzv_u16l64	vector_primitive_clz_uint16l64
#define clzv_s32l32	vector_primitive_clz_int32l32
#define clzv_u32l32	vector_primitive_clz_uint32l32
#define clzv_s64l16	vector_primitive_clz_int64l16
#define clzv_u64l16	vector_primitive_clz_uint64l16

#define clzv_s8l256	vector_primitive_clz_int8l256
#define clzv_u8l256	vector_primitive_clz_uint8l256
#define clzv_s16l128	vector_primitive_clz_int16l128
#define clzv_u16l128	vector_primitive_clz_uint16l128
#define clzv_s32l64	vector_primitive_clz_int32l64
#define clzv_u32l64	vector_primitive_clz_uint32l64
#define clzv_s64l32	vector_primitive_clz_int64l32
#define clzv_u64l32	vector_primitive_clz_uint64l32

#define clzv_s8l512	vector_primitive_clz_int8l512
#define clzv_u8l512	vector_primitive_clz_uint8l512
#define clzv_s16l256	vector_primitive_clz_int16l256
#define clzv_u16l256	vector_primitive_clz_uint16l256
#define clzv_s32l128	vector_primitive_clz_int32l128
#define clzv_u32l128	vector_primitive_clz_uint32l128
#define clzv_s64l64	vector_primitive_clz_int64l64
#define clzv_u64l64	vector_primitive_clz_uint64l64

#define clzv_charl2			vector_primitive_clz_charl2
#define clzv_ucharl2			vector_primitive_clz_ucharl2
#define clzv_shortl2			vector_primitive_clz_shortl2
#define clzv_ushortl2		vector_primitive_clz_ushortl2
#define clzv_intl2			vector_primitive_clz_intl2
#define clzv_uintl2			vector_primitive_clz_uintl2
#define clzv_longl2			vector_primitive_clz_longl2
#define clzv_ulongl2			vector_primitive_clz_ulongl2
#define clzv_longlongl2		vector_primitive_clz_longlongl2
#define clzv_ulonglongl2	vector_primitive_clz_ulonglongl2

#define clzv_charl4			vector_primitive_clz_charl4
#define clzv_ucharl4			vector_primitive_clz_ucharl4
#define clzv_shortl4			vector_primitive_clz_shortl4
#define clzv_ushortl4		vector_primitive_clz_ushortl4
#define clzv_intl4			vector_primitive_clz_intl4
#define clzv_uintl4			vector_primitive_clz_uintl4
#define clzv_longl4			vector_primitive_clz_longl4
#define clzv_ulongl4			vector_primitive_clz_ulongl4
#define clzv_longlongl4		vector_primitive_clz_longlongl4
#define clzv_ulonglongl4	vector_primitive_clz_ulonglongl4

#define clzv_charl8			vector_primitive_clz_charl8
#define clzv_ucharl8			vector_primitive_clz_ucharl8
#define clzv_shortl8			vector_primitive_clz_shortl8
#define clzv_ushortl8		vector_primitive_clz_ushortl8
#define clzv_intl8			vector_primitive_clz_intl8
#define clzv_uintl8			vector_primitive_clz_uintl8
#define clzv_longl8			vector_primitive_clz_longl8
#define clzv_ulongl8			vector_primitive_clz_ulongl8
#define clzv_longlongl8		vector_primitive_clz_longlongl8
#define clzv_ulonglongl8	vector_primitive_clz_ulonglongl8

#define clzv_charl16			vector_primitive_clz_charl16
#define clzv_ucharl16		vector_primitive_clz_ucharl16
#define clzv_shortl16		vector_primitive_clz_shortl16
#define clzv_ushortl16		vector_primitive_clz_ushortl16
#define clzv_intl16			vector_primitive_clz_intl16
#define clzv_uintl16			vector_primitive_clz_uintl16
#define clzv_longl16			vector_primitive_clz_longl16
#define clzv_ulongl16		vector_primitive_clz_ulongl16
#define clzv_longlongl16	vector_primitive_clz_longlongl16
#define clzv_ulonglongl16	vector_primitive_clz_ulonglongl16

#define clzv_charl32			vector_primitive_clz_charl32
#define clzv_ucharl32		vector_primitive_clz_ucharl32
#define clzv_shortl32		vector_primitive_clz_shortl32
#define clzv_ushortl32		vector_primitive_clz_ushortl32
#define clzv_intl32			vector_primitive_clz_intl32
#define clzv_uintl32			vector_primitive_clz_uintl32
#define clzv_longl32			vector_primitive_clz_longl32
#define clzv_ulongl32		vector_primitive_clz_ulongl32
#define clzv_longlongl32	vector_primitive_clz_longlongl32
#define clzv_ulonglongl32	vector_primitive_clz_ulonglongl32

#define clzv_charl64			vector_primitive_clz_charl64
#define clzv_ucharl64		vector_primitive_clz_ucharl64
#define clzv_shortl64		vector_primitive_clz_shortl64
#define clzv_ushortl64		vector_primitive_clz_ushortl64
#define clzv_intl64			vector_primitive_clz_intl64
#define clzv_uintl64			vector_primitive_clz_uintl64
#define clzv_longl64			vector_primitive_clz_longl64
#define clzv_ulongl64		vector_primitive_clz_ulongl64
#define clzv_longlongl64	vector_primitive_clz_longlongl64
#define clzv_ulonglongl64	vector_primitive_clz_ulonglongl64

#define clzv_charl128		vector_primitive_clz_charl128
#define clzv_ucharl128		vector_primitive_clz_ucharl128
#define clzv_shortl128		vector_primitive_clz_shortl128
#define clzv_ushortl128		vector_primitive_clz_ushortl128
#define clzv_intl128			vector_primitive_clz_intl128
#define clzv_uintl128		vector_primitive_clz_uintl128
#define clzv_longl128		vector_primitive_clz_longl128
#define clzv_ulongl128		vector_primitive_clz_ulongl128

#define clzv_charl256		vector_primitive_clz_charl256
#define clzv_ucharl256		vector_primitive_clz_ucharl256
#define clzv_shortl256		vector_primitive_clz_shortl256
#define clzv_ushortl256		vector_primitive_clz_ushortl256

#define clzv_charl512		vector_primitive_clz_charl512
#define clzv_ucharl512		vector_primitive_clz_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : clzvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized CLZ (Count Leading Zeros) function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vector  - The vector to CLZ.
 * Return        : @results - The vector to hold the results of clz(vector).
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl8(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl8(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl4(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl4(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl2(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl2(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl16(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl16(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl8(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl8(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl4(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl4(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl32(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl32(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl16(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl16(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl8(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl8(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl64(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl64(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl32(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl32(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl16(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl16(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl128(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl128(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl64(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl64(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl32(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl32(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl256(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl256(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl128(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl128(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl64(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl64(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
clzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ clzv_charl512(vector, results); }

static inline void
clzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ clzv_ucharl512(vector, results); }

static inline void
clzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ clzv_shortl256(vector, results); }

static inline void
clzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ clzv_ushortl256(vector, results); }

static inline void
clzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ clzv_intl128(vector, results); }

static inline void
clzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ clzv_uintl128(vector, results); }

#endif

static inline void
clzvl (const vector_typeof(long)* vector, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_clz_l1(vector,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	clzv_longl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	clzv_longl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	clzv_longl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	clzv_longl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	clzv_longl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	clzv_longl64(vector, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	clzv_longl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	clzv_longl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	clzv_longl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	clzv_longl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	clzv_longl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	clzv_longl64(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	clzv_longl128(vector, results);
#	endif
#endif
}

static inline void
clzvul (const vector_typeof(ulong)* vector, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_clz_l1(vector,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	clzv_ulongl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	clzv_ulongl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	clzv_ulongl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	clzv_ulongl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	clzv_ulongl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	clzv_ulongl64(vector, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	clzv_ulongl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	clzv_ulongl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	clzv_ulongl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	clzv_ulongl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	clzv_ulongl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	clzv_ulongl64(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	clzv_ulongl128(vector, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_CLZ_H__ */
