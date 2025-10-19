
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_divide.h                                                      **
 **  Description: Vector div(x,y) primitives.                                                     **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_DIVIDE_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_DIVIDE_H__ __FILE__

#include <types.h>
#include <vectorization/vector_utility_macros.h>
#include <architecture/primitives.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_64BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int8,2) (a,b,c)
#	define vector_primitive_divide_int16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int16,2) (a,b,c)
#	define vector_primitive_divide_int32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int32,2) (a,b,c)
#	define vector_primitive_divide_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int8,4) (a,b,c)
#	define vector_primitive_divide_int16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int16,4) (a,b,c)
#	define vector_primitive_divide_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int8,8) (a,b,c)
#	define vector_primitive_divide_uint8l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,2) (a,b,c)
#	define vector_primitive_divide_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,2) (a,b,c)
#	define vector_primitive_divide_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint32,2) (a,b,c)
#	define vector_primitive_divide_uint8l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,4) (a,b,c)
#	define vector_primitive_divide_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,4) (a,b,c)
#	define vector_primitive_divide_uint8l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_64BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int8,2) (a,b,c)
#	define vector_primitive_divide_int16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int16,2) (a,b,c)
#	define vector_primitive_divide_int32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int32,2) (a,b,c)
#	define vector_primitive_divide_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int8,4) (a,b,c)
#	define vector_primitive_divide_int16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int16,4) (a,b,c)
#	define vector_primitive_divide_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int8,8) (a,b,c)
#	define vector_primitive_divide_uint8l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,2) (a,b,c)
#	define vector_primitive_divide_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,2) (a,b,c)
#	define vector_primitive_divide_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint32,2) (a,b,c)
#	define vector_primitive_divide_uint8l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,4) (a,b,c)
#	define vector_primitive_divide_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,4) (a,b,c)
#	define vector_primitive_divide_uint8l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_128BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int8,16) (a,b,c)
#	define vector_primitive_divide_int16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int16,8) (a,b,c)
#	define vector_primitive_divide_int32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int32,4) (a,b,c)
#	define vector_primitive_divide_int64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int64,2) (a,b,c)
#	define vector_primitive_divide_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,16) (a,b,c)
#	define vector_primitive_divide_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,8) (a,b,c)
#	define vector_primitive_divide_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint32,4) (a,b,c)
#	define vector_primitive_divide_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_128BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int8,16) (a,b,c)
#	define vector_primitive_divide_int16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int16,8) (a,b,c)
#	define vector_primitive_divide_int32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int32,4) (a,b,c)
#	define vector_primitive_divide_int64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int64,2) (a,b,c)
#	define vector_primitive_divide_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,16) (a,b,c)
#	define vector_primitive_divide_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,8) (a,b,c)
#	define vector_primitive_divide_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint32,4) (a,b,c)
#	define vector_primitive_divide_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_256BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int8,32) (a,b,c)
#	define vector_primitive_divide_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int16,16) (a,b,c)
#	define vector_primitive_divide_int32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int32,8) (a,b,c)
#	define vector_primitive_divide_int64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int64,4) (a,b,c)
#	define vector_primitive_divide_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,32) (a,b,c)
#	define vector_primitive_divide_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,16) (a,b,c)
#	define vector_primitive_divide_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint32,8) (a,b,c)
#	define vector_primitive_divide_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_256BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int8,32) (a,b,c)
#	define vector_primitive_divide_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int16,16) (a,b,c)
#	define vector_primitive_divide_int32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int32,8) (a,b,c)
#	define vector_primitive_divide_int64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int64,4) (a,b,c)
#	define vector_primitive_divide_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,32) (a,b,c)
#	define vector_primitive_divide_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,16) (a,b,c)
#	define vector_primitive_divide_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint32,8) (a,b,c)
#	define vector_primitive_divide_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_512BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int8,64) (a,b,c)
#	define vector_primitive_divide_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int16,32) (a,b,c)
#	define vector_primitive_divide_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int32,16) (a,b,c)
#	define vector_primitive_divide_int64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int64,8) (a,b,c)
#	define vector_primitive_divide_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,64) (a,b,c)
#	define vector_primitive_divide_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,32) (a,b,c)
#	define vector_primitive_divide_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint32,16) (a,b,c)
#	define vector_primitive_divide_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_512BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int8,64) (a,b,c)
#	define vector_primitive_divide_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int16,32) (a,b,c)
#	define vector_primitive_divide_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int32,16) (a,b,c)
#	define vector_primitive_divide_int64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int64,8) (a,b,c)
#	define vector_primitive_divide_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,64) (a,b,c)
#	define vector_primitive_divide_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,32) (a,b,c)
#	define vector_primitive_divide_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint32,16) (a,b,c)
#	define vector_primitive_divide_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_1024BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int8,128) (a,b,c)
#	define vector_primitive_divide_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int16,64) (a,b,c)
#	define vector_primitive_divide_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int32,32) (a,b,c)
#	define vector_primitive_divide_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,int64,16) (a,b,c)
#	define vector_primitive_divide_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint8,128) (a,b,c)
#	define vector_primitive_divide_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,64) (a,b,c)
#	define vector_primitive_divide_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint32,32) (a,b,c)
#	define vector_primitive_divide_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_1024BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int8,128) (a,b,c)
#	define vector_primitive_divide_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int16,64) (a,b,c)
#	define vector_primitive_divide_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int32,32) (a,b,c)
#	define vector_primitive_divide_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,int64,16) (a,b,c)
#	define vector_primitive_divide_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint8,128) (a,b,c)
#	define vector_primitive_divide_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,64) (a,b,c)
#	define vector_primitive_divide_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint32,32) (a,b,c)
#	define vector_primitive_divide_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_2048BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int8,256) (a,b,c)
#	define vector_primitive_divide_int16l128(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int16,128) (a,b,c)
#	define vector_primitive_divide_int32l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int32,64) (a,b,c)
#	define vector_primitive_divide_int64l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int64,32) (a,b,c)
#	define vector_primitive_divide_uint8l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,uint8,256) (a,b,c)
#	define vector_primitive_divide_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,128) (a,b,c)
#	define vector_primitive_divide_uint32l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,uint32,64) (a,b,c)
#	define vector_primitive_divide_uint64l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_2048BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int8,256) (a,b,c)
#	define vector_primitive_divide_int16l128(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int16,128) (a,b,c)
#	define vector_primitive_divide_int32l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int32,64) (a,b,c)
#	define vector_primitive_divide_int64l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int64,32) (a,b,c)
#	define vector_primitive_divide_uint8l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,uint8,256) (a,b,c)
#	define vector_primitive_divide_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,128) (a,b,c)
#	define vector_primitive_divide_uint32l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,uint32,64) (a,b,c)
#	define vector_primitive_divide_uint64l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DIVIDE_4096BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l512(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int8,512) (a,b,c)
#	define vector_primitive_divide_int16l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int16,256) (a,b,c)
#	define vector_primitive_divide_int32l128(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int32,128) (a,b,c)
#	define vector_primitive_divide_int64l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,int64,64) (a,b,c)
#	define vector_primitive_divide_uint8l512(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,uint8,512) (a,b,c)
#	define vector_primitive_divide_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint16,256) (a,b,c)
#	define vector_primitive_divide_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_divide,uint32,128) (a,b,c)
#	define vector_primitive_divide_uint64l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_divide,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DIVIDE_4096BIT_INTRINSICS__)
#	define vector_primitive_divide_int8l512(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int8,512) (a,b,c)
#	define vector_primitive_divide_int16l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int16,256) (a,b,c)
#	define vector_primitive_divide_int32l128(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int32,128) (a,b,c)
#	define vector_primitive_divide_int64l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,int64,64) (a,b,c)
#	define vector_primitive_divide_uint8l512(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,uint8,512) (a,b,c)
#	define vector_primitive_divide_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint16,256) (a,b,c)
#	define vector_primitive_divide_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_divide,uint32,128) (a,b,c)
#	define vector_primitive_divide_uint64l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_divide,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DIVIDE_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DIVIDE_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_divide_l1(vec1,vec2,results,offset,tag)											\
	(results)->tag[offset] = ((vec1)->tag[offset]) / ((vec2)->tag[offset])

#define vector_primitive_divide_l2(vec1,vec2,results,offset,tag)												\
	{																																\
		(results)->tag[offset] = ((vec1)->tag[offset]) / ((vec2)->tag[offset]);								\
		(results)->tag[(offset) + 1] = ((vec1)->tag[(offset) + 1]) / ((vec2)->tag[(offset) + 1]);		\
	}

#define vector_primitive_divide_l4(vec1,vec2,results,offset,tag)					\
	{																									\
		vector_primitive_divide_l2(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l2(vec1,vec2,results,((offset) + 2),tag);			\
	}

#define vector_primitive_divide_l8(vec1,vec2,results,offset,tag)					\
	{																									\
		vector_primitive_divide_l4(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l4(vec1,vec2,results,((offset) + 4),tag);			\
	}

#define vector_primitive_divide_l16(vec1,vec2,results,offset,tag)					\
	{																									\
		vector_primitive_divide_l8(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l8(vec1,vec2,results,((offset) + 8),tag);			\
	}

#define vector_primitive_divide_l32(vec1,vec2,results,offset,tag)					\
	{																									\
		vector_primitive_divide_l16(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l16(vec1,vec2,results,((offset) + 16),tag);		\
	}

#define vector_primitive_divide_l64(vec1,vec2,results,offset,tag)					\
	{																									\
		vector_primitive_divide_l32(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l32(vec1,vec2,results,((offset) + 32),tag);		\
	}

#define vector_primitive_divide_l128(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_divide_l64(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l64(vec1,vec2,results,((offset) + 64),tag);		\
	}

#define vector_primitive_divide_l256(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_divide_l128(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l128(vec1,vec2,results,((offset) + 128),tag);	\
	}

#define vector_primitive_divide_l512(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_divide_l256(vec1,vec2,results,offset,tag);					\
		vector_primitive_divide_l256(vec1,vec2,results,((offset) + 256),tag);	\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_64BIT_INSTRUCTIONS__
#	define vector_primitive_divide_int8l2(vec1,vec2,results)		vector_primitive_divide_l2(vec1,vec2,results,0,i)
#	define vector_primitive_divide_int16l2(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,i)
#	define vector_primitive_divide_int32l2(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,i)
#	define vector_primitive_divide_uint8l2(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,u)
#	define vector_primitive_divide_uint16l2(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,u)
#	define vector_primitive_divide_uint32l2(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,u)
#	define vector_primitive_divide_int8l4(vec1,vec2,results)		vector_primitive_divide_l4(vec1,vec2,results,0,i)
#	define vector_primitive_divide_int16l4(vec1,vec2,results)	vector_primitive_divide_l4(vec1,vec2,results,0,i)
#	define vector_primitive_divide_uint8l4(vec1,vec2,results)	vector_primitive_divide_l4(vec1,vec2,results,0,u)
#	define vector_primitive_divide_uint16l4(vec1,vec2,results)	vector_primitive_divide_l4(vec1,vec2,results,0,u)
#	define vector_primitive_divide_int8l8(vec1,vec2,results)		vector_primitive_divide_l8(vec1,vec2,results,0,i)
#	define vector_primitive_divide_uint8l8(vec1,vec2,results)	vector_primitive_divide_l8(vec1,vec2,results,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_128BIT_INSTRUCTIONS__

#	define vector_primitive_divide_int8l16_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int8l8((vector_typename(int8,8)*)(vec1),(vector_typename(int8,8)*)(vec2),								\
			(vector_typename(int8,8)*)(results));																											\
		vector_primitive_divide_int8l8((((vector_typename(int8,8)*)(vec1)) + 1),(((vector_typename(int8,8)*)(vec2)) + 1),			\
			(((vector_typename(int8,8)*)(results)) + 1));																								\
	}

#	define vector_primitive_divide_uint8l16_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint8l8((vector_typename(uint8,8)*)(vec1),(vector_typename(uint8,8)*)(vec2),							\
			(vector_typename(uint8,8)*)(results));																											\
		vector_primitive_divide_uint8l8((((vector_typename(uint8,8)*)(vec1)) + 1),(((vector_typename(uint8,8)*)(vec2)) + 1),		\
			(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int16l8_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int16l4((vector_typename(int16,4)*)(vec1),(vector_typename(int16,4)*)(vec2),							\
			(vector_typename(int16,4)*)(results));																											\
		vector_primitive_divide_int16l4((((vector_typename(int16,4)*)(vec1)) + 1),(((vector_typename(int16,4)*)(vec2)) + 1),		\
			(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint16l8_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint16l4((vector_typename(uint16,4)*)(vec1),(vector_typename(uint16,4)*)(vec2),						\
			(vector_typename(uint16,4)*)(results));																										\
		vector_primitive_divide_uint16l4((((vector_typename(uint16,4)*)(vec1)) + 1),(((vector_typename(uint16,4)*)(vec2)) + 1),	\
			(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int32l4_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int32l2((vector_typename(int32,2)*)(vec1),(vector_typename(int32,2)*)(vec2),							\
			(vector_typename(int32,2)*)(results));																											\
		vector_primitive_divide_int32l2((((vector_typename(int32,2)*)(vec1)) + 1),(((vector_typename(int32,2)*)(vec2)) + 1),		\
			(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint32l4_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint32l2((vector_typename(uint32,2)*)(vec1),(vector_typename(uint32,2)*)(vec2),						\
			(vector_typename(uint32,2)*)(results));																										\
		vector_primitive_divide_uint32l2((((vector_typename(uint32,2)*)(vec1)) + 1),(((vector_typename(uint32,2)*)(vec2)) + 1),	\
			(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int64l2_macro(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,i)
#	define vector_primitive_divide_uint64l2_macro(vec1,vec2,results)	vector_primitive_divide_l2(vec1,vec2,results,0,u)

#	define vector_primitive_divide_int8l16(vec1,vec2,results)	vector_primitive_divide_int8l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint8l16(vec1,vec2,results)	vector_primitive_divide_uint8l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_int16l8(vec1,vec2,results)	vector_primitive_divide_int16l8_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint16l8(vec1,vec2,results)	vector_primitive_divide_uint16l8_macro(vec1,vec2,results)
#	define vector_primitive_divide_int32l4(vec1,vec2,results)	vector_primitive_divide_int32l4_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint32l4(vec1,vec2,results)	vector_primitive_divide_uint32l4_macro(vec1,vec2,results)
#	define vector_primitive_divide_int64l2(vec1,vec2,results)	vector_primitive_divide_int64l2_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint64l2(vec1,vec2,results)	vector_primitive_divide_uint64l2_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_256BIT_INSTRUCTIONS__

#	define vector_primitive_divide_int8l32_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int8l16((vector_typename(int8,16)*)(vec1),(vector_typename(int8,16)*)(vec2),							\
			(vector_typename(int8,16)*)(results));																											\
		vector_primitive_divide_int8l16((((vector_typename(int8,16)*)(vec1)) + 1),(((vector_typename(int8,16)*)(vec2)) + 1),		\
			(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint8l32_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint8l16((vector_typename(uint8,16)*)(vec1),(vector_typename(uint8,16)*)(vec2),						\
			(vector_typename(uint8,16)*)(results));																										\
		vector_primitive_divide_uint8l16((((vector_typename(uint8,16)*)(vec1)) + 1),(((vector_typename(uint8,16)*)(vec2)) + 1),	\
			(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int16l16_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int16l8((vector_typename(int16,8)*)(vec1),(vector_typename(int16,8)*)(vec2),							\
			(vector_typename(int16,8)*)(results));																											\
		vector_primitive_divide_int16l8((((vector_typename(int16,8)*)(vec1)) + 1),(((vector_typename(int16,8)*)(vec2)) + 1),		\
			(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint16l16_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint16l8((vector_typename(uint16,8)*)(vec1),(vector_typename(uint16,8)*)(vec2),						\
			(vector_typename(uint16,8)*)(results));																										\
		vector_primitive_divide_uint16l8((((vector_typename(uint16,8)*)(vec1)) + 1),(((vector_typename(uint16,8)*)(vec2)) + 1),	\
			(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int32l8_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int32l4((vector_typename(int32,4)*)(vec1),(vector_typename(int32,4)*)(vec2),							\
			(vector_typename(int32,4)*)(results));																											\
		vector_primitive_divide_int32l4((((vector_typename(int32,4)*)(vec1)) + 1),(((vector_typename(int32,4)*)(vec2)) + 1),		\
			(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint32l8_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint32l4((vector_typename(uint32,4)*)(vec1),(vector_typename(uint32,4)*)(vec2),						\
			(vector_typename(uint32,4)*)(results));																										\
		vector_primitive_divide_uint32l4((((vector_typename(uint32,4)*)(vec1)) + 1),(((vector_typename(uint32,4)*)(vec2)) + 1),	\
			(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int64l4_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_int64l2((vector_typename(int64,2)*)(vec1),(vector_typename(int64,2)*)(vec2),							\
			(vector_typename(int64,2)*)(results));																											\
		vector_primitive_divide_int64l2((((vector_typename(int64,2)*)(vec1)) + 1),(((vector_typename(int64,2)*)(vec2)) + 1),		\
			(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint64l4_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_divide_uint64l2((vector_typename(uint64,2)*)(vec1),(vector_typename(uint64,2)*)(vec2),						\
			(vector_typename(uint64,2)*)(results));																										\
		vector_primitive_divide_uint64l2((((vector_typename(uint64,2)*)(vec1)) + 1),(((vector_typename(uint64,2)*)(vec2)) + 1),	\
			(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int8l32(vec1,vec2,results)	vector_primitive_divide_int8l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint8l32(vec1,vec2,results)	vector_primitive_divide_uint8l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_int16l16(vec1,vec2,results)	vector_primitive_divide_int16l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint16l16(vec1,vec2,results)	vector_primitive_divide_uint16l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_int32l8(vec1,vec2,results)	vector_primitive_divide_int32l8_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint32l8(vec1,vec2,results)	vector_primitive_divide_uint32l8_macro(vec1,vec2,results)
#	define vector_primitive_divide_int64l4(vec1,vec2,results)	vector_primitive_divide_int64l4_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint64l4(vec1,vec2,results)	vector_primitive_divide_uint64l4_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_512BIT_INSTRUCTIONS__

#	define vector_primitive_divide_int8l64_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int8l32((vector_typename(int8,32)*)(vec1),(vector_typename(int8,32)*)(vec2),								\
			(vector_typename(int8,32)*)(results));																												\
		vector_primitive_divide_int8l32((((vector_typename(int8,32)*)(vec1)) + 1),(((vector_typename(int8,32)*)(vec2)) + 1),			\
			(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint8l64_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint8l32((vector_typename(uint8,32)*)(vec1),(vector_typename(uint8,32)*)(vec2),							\
			(vector_typename(uint8,32)*)(results));																											\
		vector_primitive_divide_uint8l32((((vector_typename(uint8,32)*)(vec1)) + 1),(((vector_typename(uint8,32)*)(vec2)) + 1),		\
			(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int16l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int16l16((vector_typename(int16,16)*)(vec1),(vector_typename(int16,16)*)(vec2),							\
			(vector_typename(int16,16)*)(results));																											\
		vector_primitive_divide_int16l16((((vector_typename(int16,16)*)(vec1)) + 1),(((vector_typename(int16,16)*)(vec2)) + 1),		\
			(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint16l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint16l16((vector_typename(uint16,16)*)(vec1),(vector_typename(uint16,16)*)(vec2),						\
			(vector_typename(uint16,16)*)(results));																											\
		vector_primitive_divide_uint16l16((((vector_typename(uint16,16)*)(vec1)) + 1),(((vector_typename(uint16,16)*)(vec2)) + 1),	\
			(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int32l16_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int32l8((vector_typename(int32,8)*)(vec1),(vector_typename(int32,8)*)(vec2),								\
			(vector_typename(int32,8)*)(results));																												\
		vector_primitive_divide_int32l8((((vector_typename(int32,8)*)(vec1)) + 1),(((vector_typename(int32,8)*)(vec2)) + 1),			\
			(((vector_typename(int32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint32l16_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint32l8((vector_typename(uint32,8)*)(vec1),(vector_typename(uint32,8)*)(vec2),							\
			(vector_typename(uint32,8)*)(results));																											\
		vector_primitive_divide_uint32l8((((vector_typename(uint32,8)*)(vec1)) + 1),(((vector_typename(uint32,8)*)(vec2)) + 1),		\
			(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int64l8_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int64l4((vector_typename(int64,4)*)(vec1),(vector_typename(int64,4)*)(vec2),								\
			(vector_typename(int64,4)*)(results));																												\
		vector_primitive_divide_int64l4((((vector_typename(int64,4)*)(vec1)) + 1),(((vector_typename(int64,4)*)(vec2)) + 1),			\
			(((vector_typename(int64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint64l8_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint64l4((vector_typename(uint64,4)*)(vec1),(vector_typename(uint64,4)*)(vec2),							\
			(vector_typename(uint64,4)*)(results));																											\
		vector_primitive_divide_uint64l4((((vector_typename(uint64,4)*)(vec1)) + 1),(((vector_typename(uint64,4)*)(vec2)) + 1),		\
			(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int8l64(vec1,vec2,results)	vector_primitive_divide_int8l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint8l64(vec1,vec2,results)	vector_primitive_divide_uint8l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_int16l32(vec1,vec2,results)	vector_primitive_divide_int16l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint16l32(vec1,vec2,results)	vector_primitive_divide_uint16l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_int32l16(vec1,vec2,results)	vector_primitive_divide_int32l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint32l16(vec1,vec2,results)	vector_primitive_divide_uint32l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_int64l8(vec1,vec2,results)	vector_primitive_divide_int64l8_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint64l8(vec1,vec2,results)	vector_primitive_divide_uint64l8_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_1024BIT_INSTRUCTIONS__

#	define vector_primitive_divide_int8l128_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int8l64((vector_typename(int8,64)*)(vec1),(vector_typename(int8,64)*)(vec2),								\
			(vector_typename(int8,64)*)(results));																												\
		vector_primitive_divide_int8l64((((vector_typename(int8,64)*)(vec1)) + 1),(((vector_typename(int8,64)*)(vec2)) + 1),			\
			(((vector_typename(int8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint8l128_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint8l64((vector_typename(uint8,64)*)(vec1),(vector_typename(uint8,64)*)(vec2),							\
			(vector_typename(uint8,64)*)(results));																											\
		vector_primitive_divide_uint8l64((((vector_typename(uint8,64)*)(vec1)) + 1),(((vector_typename(uint8,64)*)(vec2)) + 1),		\
			(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int16l64_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int16l32((vector_typename(int16,32)*)(vec1),(vector_typename(int16,32)*)(vec2),							\
			(vector_typename(int16,32)*)(results));																											\
		vector_primitive_divide_int16l32((((vector_typename(int16,32)*)(vec1)) + 1),(((vector_typename(int16,32)*)(vec2)) + 1),		\
			(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint16l64_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint16l32((vector_typename(uint16,32)*)(vec1),(vector_typename(uint16,32)*)(vec2),						\
			(vector_typename(uint16,32)*)(results));																											\
		vector_primitive_divide_uint16l32((((vector_typename(uint16,32)*)(vec1)) + 1),(((vector_typename(uint16,32)*)(vec2)) + 1),	\
			(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int32l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int32l16((vector_typename(int32,16)*)(vec1),(vector_typename(int32,16)*)(vec2),							\
			(vector_typename(int32,16)*)(results));																											\
		vector_primitive_divide_int32l16((((vector_typename(int32,16)*)(vec1)) + 1),(((vector_typename(int32,16)*)(vec2)) + 1),		\
			(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint32l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint32l16((vector_typename(uint32,16)*)(vec1),(vector_typename(uint32,16)*)(vec2),						\
			(vector_typename(uint32,16)*)(results));																											\
		vector_primitive_divide_uint32l16((((vector_typename(uint32,16)*)(vec1)) + 1),(((vector_typename(uint32,16)*)(vec2)) + 1),	\
			(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int64l16_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int64l8((vector_typename(int64,8)*)(vec1),(vector_typename(int64,8)*)(vec2),								\
			(vector_typename(int64,8)*)(results));																												\
		vector_primitive_divide_int64l8((((vector_typename(int64,8)*)(vec1)) + 1),(((vector_typename(int64,8)*)(vec2)) + 1),			\
			(((vector_typename(int64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint64l16_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint64l8((vector_typename(uint64,8)*)(vec1),(vector_typename(uint64,8)*)(vec2),							\
			(vector_typename(uint64,8)*)(results));																											\
		vector_primitive_divide_uint64l8((((vector_typename(uint64,8)*)(vec1)) + 1),(((vector_typename(uint64,8)*)(vec2)) + 1),		\
			(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int8l128(vec1,vec2,results)	vector_primitive_divide_int8l128_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint8l128(vec1,vec2,results)	vector_primitive_divide_uint8l128_macro(vec1,vec2,results)
#	define vector_primitive_divide_int16l64(vec1,vec2,results)	vector_primitive_divide_int16l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint16l64(vec1,vec2,results)	vector_primitive_divide_uint16l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_int32l32(vec1,vec2,results)	vector_primitive_divide_int32l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint32l32(vec1,vec2,results)	vector_primitive_divide_uint32l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_int64l16(vec1,vec2,results)	vector_primitive_divide_int64l16_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint64l16(vec1,vec2,results)	vector_primitive_divide_uint64l16_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_2048BIT_INSTRUCTIONS__

#	define vector_primitive_divide_int8l256_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int8l128((vector_typename(int8,128)*)(vec1),(vector_typename(int8,128)*)(vec2),							\
			(vector_typename(int8,128)*)(results));																											\
		vector_primitive_divide_int8l128((((vector_typename(int8,128)*)(vec1)) + 1),(((vector_typename(int8,128)*)(vec2)) + 1),		\
			(((vector_typename(int8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint8l256_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint8l128((vector_typename(uint8,128)*)(vec1),(vector_typename(uint8,128)*)(vec2),						\
			(vector_typename(uint8,128)*)(results));																											\
		vector_primitive_divide_uint8l128((((vector_typename(uint8,128)*)(vec1)) + 1),(((vector_typename(uint8,128)*)(vec2)) + 1),	\
			(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int16l128_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int16l64((vector_typename(int16,64)*)(vec1),(vector_typename(int16,64)*)(vec2),							\
			(vector_typename(int16,64)*)(results));																											\
		vector_primitive_divide_int16l64((((vector_typename(int16,64)*)(vec1)) + 1),(((vector_typename(int16,64)*)(vec2)) + 1),		\
			(((vector_typename(int16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint16l128_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_divide_uint16l64((vector_typename(uint16,64)*)(vec1),(vector_typename(uint16,64)*)(vec2),						\
			(vector_typename(uint16,64)*)(results));																											\
		vector_primitive_divide_uint16l64((((vector_typename(uint16,64)*)(vec1)) + 1),(((vector_typename(uint16,64)*)(vec2)) + 1),	\
			(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int32l64_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int32l32((vector_typename(int32,32)*)(vec1),(vector_typename(int32,32)*)(vec2),							\
			(vector_typename(int32,32)*)(results));																											\
		vector_primitive_divide_int32l32((((vector_typename(int32,32)*)(vec1)) + 1),(((vector_typename(int32,32)*)(vec2)) + 1),		\
			(((vector_typename(int32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint32l64_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint32l32((vector_typename(uint32,32)*)(vec1),(vector_typename(uint32,32)*)(vec2),						\
			(vector_typename(uint32,32)*)(results));																											\
		vector_primitive_divide_uint32l32((((vector_typename(uint32,32)*)(vec1)) + 1),(((vector_typename(uint32,32)*)(vec2)) + 1),	\
			(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int64l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_int64l16((vector_typename(int64,16)*)vec1,(vector_typename(int64,16)*)(vec2),								\
			(vector_typename(int64,16)*)(results));																											\
		vector_primitive_divide_int64l16((((vector_typename(int64,16)*)(vec1)) + 1),(((vector_typename(int64,16)*)(vec2)) + 1),		\
			(((vector_typename(int64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint64l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_divide_uint64l16((vector_typename(uint64,16)*)(vec1),(vector_typename(uint64,16)*)(vec2),						\
			(vector_typename(uint64,16)*)(results));																											\
		vector_primitive_divide_uint64l16((((vector_typename(uint64,16)*)(vec1)) + 1),(((vector_typename(uint64,16)*)(vec2)) + 1),	\
			(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int8l256(vec1,vec2,results)		vector_primitive_divide_int8l256_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint8l256(vec1,vec2,results)		vector_primitive_divide_uint8l256_macro(vec1,vec2,results)
#	define vector_primitive_divide_int16l128(vec1,vec2,results)		vector_primitive_divide_int16l128_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint16l128(vec1,vec2,results)	vector_primitive_divide_uint16l128_macro(vec1,vec2,results)
#	define vector_primitive_divide_int32l64(vec1,vec2,results)		vector_primitive_divide_int32l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint32l64(vec1,vec2,results)		vector_primitive_divide_uint32l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_int64l32(vec1,vec2,results)		vector_primitive_divide_int64l32_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint64l32(vec1,vec2,results)		vector_primitive_divide_uint64l32_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DIVIDE_4096BIT_INSTRUCTIONS__

#	define vector_primitive_divide_int8l512_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_divide_int8l256((vector_typename(int8,256)*)(vec1),(vector_typename(int8,256)*)(vec2),								\
			(vector_typename(int8,256)*)(results));																												\
		vector_primitive_divide_int8l256((((vector_typename(int8,256)*)(vec1)) + 1),(((vector_typename(int8,256)*)(vec2)) + 1),			\
			(((vector_typename(int8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint8l512_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_divide_uint8l256((vector_typename(uint8,256)*)(vec1),(vector_typename(uint8,256)*)(vec2),							\
			(vector_typename(uint8,256)*)(results));																												\
		vector_primitive_divide_uint8l256((((vector_typename(uint8,256)*)(vec1)) + 1),(((vector_typename(uint8,256)*)(vec2)) + 1),		\
			(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int16l256_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_divide_int16l128((vector_typename(int16,128)*)(vec1),(vector_typename(int16,128)*)(vec2),							\
			(vector_typename(int16,128)*)(results));																												\
		vector_primitive_divide_int16l128((((vector_typename(int16,128)*)(vec1)) + 1),(((vector_typename(int16,128)*)(vec2)) + 1),		\
			(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint16l256_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_divide_uint16l128((vector_typename(uint16,128)*)(vec1),(vector_typename(uint16,128)*)(vec2),						\
			(vector_typename(uint16,128)*)(results));																												\
		vector_primitive_divide_uint16l128((((vector_typename(uint16,128)*)(vec1)) + 1),(((vector_typename(uint16,128)*)(vec2)) + 1),	\
			(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int32l128_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_divide_int32l64((vector_typename(int32,64)*)(vec1),(vector_typename(int32,64)*)(vec2),								\
			(vector_typename(int32,64)*)(results));																												\
		vector_primitive_divide_int32l64((((vector_typename(int32,64)*)(vec1)) + 1),(((vector_typename(int32,64)*)(vec2)) + 1),			\
			(((vector_typename(int32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint32l128_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_divide_uint32l64((vector_typename(uint32,64)*)(vec1),(vector_typename(uint32,64)*)(vec2),							\
			(vector_typename(uint32,64)*)(results));																												\
		vector_primitive_divide_uint32l64((((vector_typename(uint32,64)*)(vec1)) + 1),(((vector_typename(uint32,64)*)(vec2)) + 1),		\
			(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int64l64_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_divide_int64l32((vector_typename(int64,32)*)(vec1),(vector_typename(int64,32)*)(vec2),								\
			(vector_typename(int64,32)*)(results));																												\
		vector_primitive_divide_int64l32((((vector_typename(int64,32)*)(vec1)) + 1),(((vector_typename(int64,32)*)(vec2)) + 1),			\
			(((vector_typename(int64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_uint64l64_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_divide_uint64l32((vector_typename(uint64,32)*)(vec1),(vector_typename(uint64,32)*)(vec2),							\
			(vector_typename(uint64,32)*)(results));																												\
		vector_primitive_divide_uint64l32((((vector_typename(uint64,32)*)(vec1)) + 1),(((vector_typename(uint64,32)*)(vec2)) + 1),		\
			(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_divide_int8l512(vec1,vec2,results)		vector_primitive_divide_int8l512_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint8l512(vec1,vec2,results)		vector_primitive_divide_uint8l512_macro(vec1,vec2,results)
#	define vector_primitive_divide_int16l256(vec1,vec2,results)		vector_primitive_divide_int16l256_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint16l256(vec1,vec2,results)	vector_primitive_divide_uint16l256_macro(vec1,vec2,results)
#	define vector_primitive_divide_int32l128(vec1,vec2,results)		vector_primitive_divide_int32l128_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint32l128(vec1,vec2,results)	vector_primitive_divide_uint32l128_macro(vec1,vec2,results)
#	define vector_primitive_divide_int64l64(vec1,vec2,results)		vector_primitive_divide_int64l64_macro(vec1,vec2,results)
#	define vector_primitive_divide_uint64l64(vec1,vec2,results)		vector_primitive_divide_uint64l64_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DIVIDE_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_divide_charl2			vector_primitive_divide_int8l2
#define vector_primitive_divide_ucharl2		vector_primitive_divide_uint8l2
#define vector_primitive_divide_shortl2		vector_primitive_divide_int16l2
#define vector_primitive_divide_ushortl2		vector_primitive_divide_uint16l2
#define vector_primitive_divide_intl2			vector_primitive_divide_int32l2
#define vector_primitive_divide_uintl2			vector_primitive_divide_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_divide_longl2		vector_primitive_divide_int64l2
#	define vector_primitive_divide_ulongl2		vector_primitive_divide_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl2		vector_primitive_divide_int32l2
#	define vector_primitive_divide_ulongl2		vector_primitive_divide_uint32l2
#endif

#define vector_primitive_divide_charl4			vector_primitive_divide_int8l4
#define vector_primitive_divide_ucharl4		vector_primitive_divide_uint8l4
#define vector_primitive_divide_shortl4		vector_primitive_divide_int16l4
#define vector_primitive_divide_ushortl4		vector_primitive_divide_uint16l4
#define vector_primitive_divide_intl4			vector_primitive_divide_int32l4
#define vector_primitive_divide_uintl4			vector_primitive_divide_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_divide_longl4		vector_primitive_divide_int64l4
#	define vector_primitive_divide_ulongl4		vector_primitive_divide_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl4		vector_primitive_divide_int32l4
#	define vector_primitive_divide_ulongl4		vector_primitive_divide_uint32l4
#endif

#define vector_primitive_divide_charl8			vector_primitive_divide_int8l8
#define vector_primitive_divide_ucharl8		vector_primitive_divide_uint8l8
#define vector_primitive_divide_shortl8		vector_primitive_divide_int16l8
#define vector_primitive_divide_ushortl8		vector_primitive_divide_uint16l8
#define vector_primitive_divide_intl8			vector_primitive_divide_int32l8
#define vector_primitive_divide_uintl8			vector_primitive_divide_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_divide_longl8		vector_primitive_divide_int64l8
#	define vector_primitive_divide_ulongl8		vector_primitive_divide_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl8		vector_primitive_divide_int32l8
#	define vector_primitive_divide_ulongl8		vector_primitive_divide_uint32l8
#endif

#define vector_primitive_divide_charl16		vector_primitive_divide_int8l16
#define vector_primitive_divide_ucharl16		vector_primitive_divide_uint8l16
#define vector_primitive_divide_shortl16		vector_primitive_divide_int16l16
#define vector_primitive_divide_ushortl16		vector_primitive_divide_uint16l16
#define vector_primitive_divide_intl16			vector_primitive_divide_int32l16
#define vector_primitive_divide_uintl16		vector_primitive_divide_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_divide_longl16		vector_primitive_divide_int64l16
#	define vector_primitive_divide_ulongl16	vector_primitive_divide_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl16		vector_primitive_divide_int32l16
#	define vector_primitive_divide_ulongl16	vector_primitive_divide_uint32l16
#endif

#define vector_primitive_divide_charl32		vector_primitive_divide_int8l32
#define vector_primitive_divide_ucharl32		vector_primitive_divide_uint8l32
#define vector_primitive_divide_shortl32		vector_primitive_divide_int16l32
#define vector_primitive_divide_ushortl32		vector_primitive_divide_uint16l32
#define vector_primitive_divide_intl32			vector_primitive_divide_int32l32
#define vector_primitive_divide_uintl32		vector_primitive_divide_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_divide_longl32		vector_primitive_divide_int64l32
#	define vector_primitive_divide_ulongl32	vector_primitive_divide_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl32		vector_primitive_divide_int32l32
#	define vector_primitive_divide_ulongl32	vector_primitive_divide_uint32l32
#endif

#define vector_primitive_divide_charl64		vector_primitive_divide_int8l64
#define vector_primitive_divide_ucharl64		vector_primitive_divide_uint8l64
#define vector_primitive_divide_shortl64		vector_primitive_divide_int16l64
#define vector_primitive_divide_ushortl64		vector_primitive_divide_uint16l64
#define vector_primitive_divide_intl64			vector_primitive_divide_int32l64
#define vector_primitive_divide_uintl64		vector_primitive_divide_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_divide_longl64		vector_primitive_divide_int64l64
#	define vector_primitive_divide_ulongl64	vector_primitive_divide_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl64		vector_primitive_divide_int32l64
#	define vector_primitive_divide_ulongl64	vector_primitive_divide_uint32l64
#endif

#define vector_primitive_divide_charl128		vector_primitive_divide_int8l128
#define vector_primitive_divide_ucharl128		vector_primitive_divide_uint8l128
#define vector_primitive_divide_shortl128		vector_primitive_divide_int16l128
#define vector_primitive_divide_ushortl128	vector_primitive_divide_uint16l128
#define vector_primitive_divide_intl128		vector_primitive_divide_int32l128
#define vector_primitive_divide_uintl128		vector_primitive_divide_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_divide_longl128	vector_primitive_divide_int32l128
#	define vector_primitive_divide_ulongl128	vector_primitive_divide_uint32l128
#endif

#define vector_primitive_divide_charl256		vector_primitive_divide_int8l256
#define vector_primitive_divide_ucharl256		vector_primitive_divide_uint8l256
#define vector_primitive_divide_shortl256		vector_primitive_divide_int16l256
#define vector_primitive_divide_ushortl256	vector_primitive_divide_uint16l256

#define vector_primitive_divide_charl64		vector_primitive_divide_int8l64
#define vector_primitive_divide_ucharl64		vector_primitive_divide_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define divv_s8l2		vector_primitive_divide_int8l2
#define divv_s16l2	vector_primitive_divide_int16l2
#define divv_s32l2	vector_primitive_divide_int32l2
#define divv_s8l4		vector_primitive_divide_int8l4
#define divv_s16l4	vector_primitive_divide_int16l4
#define divv_s8l8		vector_primitive_divide_int8l8
#define divv_u8l2		vector_primitive_divide_uint8l2
#define divv_u16l2	vector_primitive_divide_uint16l2
#define divv_u32l2	vector_primitive_divide_uint32l2
#define divv_u8l4		vector_primitive_divide_uint8l4
#define divv_u16l4	vector_primitive_divide_uint16l4
#define divv_u8l8		vector_primitive_divide_uint8l8

#define divv_s8l16	vector_primitive_divide_int8l16
#define divv_s16l8	vector_primitive_divide_int16l8
#define divv_s32l4	vector_primitive_divide_int32l4
#define divv_s64l2	vector_primitive_divide_int64l2
#define divv_u8l16	vector_primitive_divide_uint8l16
#define divv_u16l8	vector_primitive_divide_uint16l8
#define divv_u32l4	vector_primitive_divide_uint32l4
#define divv_u64l2	vector_primitive_divide_uint64l2

#define divv_s8l32	vector_primitive_divide_int8l32
#define divv_u8l32	vector_primitive_divide_uint8l32
#define divv_s16l16	vector_primitive_divide_int16l16
#define divv_u16l16	vector_primitive_divide_uint16l16
#define divv_s32l8	vector_primitive_divide_int32l8
#define divv_u32l8	vector_primitive_divide_uint32l8
#define divv_s64l4	vector_primitive_divide_int64l4
#define divv_u64l4	vector_primitive_divide_uint64l4

#define divv_s8l64	vector_primitive_divide_int8l64
#define divv_u8l64	vector_primitive_divide_uint8l64
#define divv_s16l32	vector_primitive_divide_int16l32
#define divv_u16l32	vector_primitive_divide_uint16l32
#define divv_s32l16	vector_primitive_divide_int32l16
#define divv_u32l16	vector_primitive_divide_uint32l16
#define divv_s64l8	vector_primitive_divide_int64l8
#define divv_u64l8	vector_primitive_divide_uint64l8

#define divv_s8l128	vector_primitive_divide_int8l128
#define divv_u8l128	vector_primitive_divide_uint8l128
#define divv_s16l64	vector_primitive_divide_int16l64
#define divv_u16l64	vector_primitive_divide_uint16l64
#define divv_s32l32	vector_primitive_divide_int32l32
#define divv_u32l32	vector_primitive_divide_uint32l32
#define divv_s64l16	vector_primitive_divide_int64l16
#define divv_u64l16	vector_primitive_divide_uint64l16

#define divv_s8l256	vector_primitive_divide_int8l256
#define divv_u8l256	vector_primitive_divide_uint8l256
#define divv_s16l128	vector_primitive_divide_int16l128
#define divv_u16l128	vector_primitive_divide_uint16l128
#define divv_s32l64	vector_primitive_divide_int32l64
#define divv_u32l64	vector_primitive_divide_uint32l64
#define divv_s64l32	vector_primitive_divide_int64l32
#define divv_u64l32	vector_primitive_divide_uint64l32

#define divv_s8l512	vector_primitive_divide_int8l512
#define divv_u8l512	vector_primitive_divide_uint8l512
#define divv_s16l256	vector_primitive_divide_int16l256
#define divv_u16l256	vector_primitive_divide_uint16l256
#define divv_s32l128	vector_primitive_divide_int32l128
#define divv_u32l128	vector_primitive_divide_uint32l128
#define divv_s64l64	vector_primitive_divide_int64l64
#define divv_u64l64	vector_primitive_divide_uint64l64

#define divv_charl2			vector_primitive_divide_charl2
#define divv_ucharl2			vector_primitive_divide_ucharl2
#define divv_shortl2			vector_primitive_divide_shortl2
#define divv_ushortl2		vector_primitive_divide_ushortl2
#define divv_intl2			vector_primitive_divide_intl2
#define divv_uintl2			vector_primitive_divide_uintl2
#define divv_longl2			vector_primitive_divide_longl2
#define divv_ulongl2			vector_primitive_divide_ulongl2
#define divv_longlongl2		vector_primitive_divide_longlongl2
#define divv_ulonglongl2	vector_primitive_divide_ulonglongl2

#define divv_charl4			vector_primitive_divide_charl4
#define divv_ucharl4			vector_primitive_divide_ucharl4
#define divv_shortl4			vector_primitive_divide_shortl4
#define divv_ushortl4		vector_primitive_divide_ushortl4
#define divv_intl4			vector_primitive_divide_intl4
#define divv_uintl4			vector_primitive_divide_uintl4
#define divv_longl4			vector_primitive_divide_longl4
#define divv_ulongl4			vector_primitive_divide_ulongl4
#define divv_longlongl4		vector_primitive_divide_longlongl4
#define divv_ulonglongl4	vector_primitive_divide_ulonglongl4

#define divv_charl8			vector_primitive_divide_charl8
#define divv_ucharl8			vector_primitive_divide_ucharl8
#define divv_shortl8			vector_primitive_divide_shortl8
#define divv_ushortl8		vector_primitive_divide_ushortl8
#define divv_intl8			vector_primitive_divide_intl8
#define divv_uintl8			vector_primitive_divide_uintl8
#define divv_longl8			vector_primitive_divide_longl8
#define divv_ulongl8			vector_primitive_divide_ulongl8
#define divv_longlongl8		vector_primitive_divide_longlongl8
#define divv_ulonglongl8	vector_primitive_divide_ulonglongl8

#define divv_charl16			vector_primitive_divide_charl16
#define divv_ucharl16		vector_primitive_divide_ucharl16
#define divv_shortl16		vector_primitive_divide_shortl16
#define divv_ushortl16		vector_primitive_divide_ushortl16
#define divv_intl16			vector_primitive_divide_intl16
#define divv_uintl16			vector_primitive_divide_uintl16
#define divv_longl16			vector_primitive_divide_longl16
#define divv_ulongl16		vector_primitive_divide_ulongl16
#define divv_longlongl16	vector_primitive_divide_longlongl16
#define divv_ulonglongl16	vector_primitive_divide_ulonglongl16

#define divv_charl32			vector_primitive_divide_charl32
#define divv_ucharl32		vector_primitive_divide_ucharl32
#define divv_shortl32		vector_primitive_divide_shortl32
#define divv_ushortl32		vector_primitive_divide_ushortl32
#define divv_intl32			vector_primitive_divide_intl32
#define divv_uintl32			vector_primitive_divide_uintl32
#define divv_longl32			vector_primitive_divide_longl32
#define divv_ulongl32		vector_primitive_divide_ulongl32
#define divv_longlongl32	vector_primitive_divide_longlongl32
#define divv_ulonglongl32	vector_primitive_divide_ulonglongl32

#define divv_charl64			vector_primitive_divide_charl64
#define divv_ucharl64		vector_primitive_divide_ucharl64
#define divv_shortl64		vector_primitive_divide_shortl64
#define divv_ushortl64		vector_primitive_divide_ushortl64
#define divv_intl64			vector_primitive_divide_intl64
#define divv_uintl64			vector_primitive_divide_uintl64
#define divv_longl64			vector_primitive_divide_longl64
#define divv_ulongl64		vector_primitive_divide_ulongl64
#define divv_longlongl64	vector_primitive_divide_longlongl64
#define divv_ulonglongl64	vector_primitive_divide_ulonglongl64

#define divv_charl128		vector_primitive_divide_charl128
#define divv_ucharl128		vector_primitive_divide_ucharl128
#define divv_shortl128		vector_primitive_divide_shortl128
#define divv_ushortl128		vector_primitive_divide_ushortl128
#define divv_intl128			vector_primitive_divide_intl128
#define divv_uintl128		vector_primitive_divide_uintl128
#define divv_longl128		vector_primitive_divide_longl128
#define divv_ulongl128		vector_primitive_divide_ulongl128

#define divv_charl256		vector_primitive_divide_charl256
#define divv_ucharl256		vector_primitive_divide_ucharl256
#define divv_shortl256		vector_primitive_divide_shortl256
#define divv_ushortl256		vector_primitive_divide_ushortl256

#define divv_charl512		vector_primitive_divide_charl512
#define divv_ucharl512		vector_primitive_divide_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : divvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized division function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vec1, @vec2 - The two vectors to divide.
 * Return        : @results     - The vector to hold the division results of @vec1 / @vec2.
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl8(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl8(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl4(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl4(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl2(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl2(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl16(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl16(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl8(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl8(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl4(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl4(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl32(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl32(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl16(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl16(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl8(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl8(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl64(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl64(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl32(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl32(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl16(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl16(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl128(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl128(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl64(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl64(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl32(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl32(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl256(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl256(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl128(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl128(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl64(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl64(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
divvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ divv_charl512(vec1, vec2, results); }

static inline void
divvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ divv_ucharl512(vec1, vec2, results); }

static inline void
divvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ divv_shortl256(vec1, vec2, results); }

static inline void
divvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ divv_ushortl256(vec1, vec2, results); }

static inline void
divvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ divv_intl128(vec1, vec2, results); }

static inline void
divvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ divv_uintl128(vec1, vec2, results); }

#endif

static inline void
divvl (const vector_typeof(long)* vec1, const vector_typeof(long)* vec2, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_div_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	divv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	divv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	divv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	divv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	divv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	divv_longl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	divv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	divv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	divv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	divv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	divv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	divv_longl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	divv_longl128(vec1, vec2, results);
#	endif
#endif
}

static inline void
divvul (const vector_typeof(ulong)* vec1, const vector_typeof(ulong)* vec2, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_div_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	divv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	divv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	divv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	divv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	divv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	divv_ulongl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	divv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	divv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	divv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	divv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	divv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	divv_ulongl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	divv_ulongl128(vec1, vec2, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_DIVIDE_H__ */
