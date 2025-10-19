
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_multiply.h                                                    **
 **  Description: Vector mul(x,y) primitives.                                                     **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_MULTIPLY_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_MULTIPLY_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_64BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int8,2) (a,b,c)
#	define vector_primitive_multiply_int16l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int16,2) (a,b,c)
#	define vector_primitive_multiply_int32l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int32,2) (a,b,c)
#	define vector_primitive_multiply_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int8,4) (a,b,c)
#	define vector_primitive_multiply_int16l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int16,4) (a,b,c)
#	define vector_primitive_multiply_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int8,8) (a,b,c)
#	define vector_primitive_multiply_uint8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,uint8,2) (a,b,c)
#	define vector_primitive_multiply_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,2) (a,b,c)
#	define vector_primitive_multiply_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,2) (a,b,c)
#	define vector_primitive_multiply_uint8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,uint8,4) (a,b,c)
#	define vector_primitive_multiply_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,4) (a,b,c)
#	define vector_primitive_multiply_uint8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_64BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int8,2) (a,b,c)
#	define vector_primitive_multiply_int16l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int16,2) (a,b,c)
#	define vector_primitive_multiply_int32l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int32,2) (a,b,c)
#	define vector_primitive_multiply_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int8,4) (a,b,c)
#	define vector_primitive_multiply_int16l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int16,4) (a,b,c)
#	define vector_primitive_multiply_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int8,8) (a,b,c)
#	define vector_primitive_multiply_uint8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,uint8,2) (a,b,c)
#	define vector_primitive_multiply_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,2) (a,b,c)
#	define vector_primitive_multiply_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,2) (a,b,c)
#	define vector_primitive_multiply_uint8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,uint8,4) (a,b,c)
#	define vector_primitive_multiply_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,4) (a,b,c)
#	define vector_primitive_multiply_uint8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_128BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int8,16) (a,b,c)
#	define vector_primitive_multiply_int16l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int16,8) (a,b,c)
#	define vector_primitive_multiply_int32l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int32,4) (a,b,c)
#	define vector_primitive_multiply_int64l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int64,2) (a,b,c)
#	define vector_primitive_multiply_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint8,16) (a,b,c)
#	define vector_primitive_multiply_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,8) (a,b,c)
#	define vector_primitive_multiply_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,4) (a,b,c)
#	define vector_primitive_multiply_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_128BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int8,16) (a,b,c)
#	define vector_primitive_multiply_int16l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int16,8) (a,b,c)
#	define vector_primitive_multiply_int32l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int32,4) (a,b,c)
#	define vector_primitive_multiply_int64l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int64,2) (a,b,c)
#	define vector_primitive_multiply_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint8,16) (a,b,c)
#	define vector_primitive_multiply_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,8) (a,b,c)
#	define vector_primitive_multiply_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,4) (a,b,c)
#	define vector_primitive_multiply_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_256BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int8,32) (a,b,c)
#	define vector_primitive_multiply_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int16,16) (a,b,c)
#	define vector_primitive_multiply_int32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int32,8) (a,b,c)
#	define vector_primitive_multiply_int64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int64,4) (a,b,c)
#	define vector_primitive_multiply_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint8,32) (a,b,c)
#	define vector_primitive_multiply_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,16) (a,b,c)
#	define vector_primitive_multiply_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,8) (a,b,c)
#	define vector_primitive_multiply_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_256BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int8,32) (a,b,c)
#	define vector_primitive_multiply_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int16,16) (a,b,c)
#	define vector_primitive_multiply_int32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int32,8) (a,b,c)
#	define vector_primitive_multiply_int64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int64,4) (a,b,c)
#	define vector_primitive_multiply_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint8,32) (a,b,c)
#	define vector_primitive_multiply_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,16) (a,b,c)
#	define vector_primitive_multiply_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,8) (a,b,c)
#	define vector_primitive_multiply_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_512BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int8,64) (a,b,c)
#	define vector_primitive_multiply_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int16,32) (a,b,c)
#	define vector_primitive_multiply_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int32,16) (a,b,c)
#	define vector_primitive_multiply_int64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_multiply,int64,8) (a,b,c)
#	define vector_primitive_multiply_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint8,64) (a,b,c)
#	define vector_primitive_multiply_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,32) (a,b,c)
#	define vector_primitive_multiply_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,16) (a,b,c)
#	define vector_primitive_multiply_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_512BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int8,64) (a,b,c)
#	define vector_primitive_multiply_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int16,32) (a,b,c)
#	define vector_primitive_multiply_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int32,16) (a,b,c)
#	define vector_primitive_multiply_int64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_multiply,int64,8) (a,b,c)
#	define vector_primitive_multiply_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint8,64) (a,b,c)
#	define vector_primitive_multiply_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,32) (a,b,c)
#	define vector_primitive_multiply_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,16) (a,b,c)
#	define vector_primitive_multiply_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_1024BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int8,128) (a,b,c)
#	define vector_primitive_multiply_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int16,64) (a,b,c)
#	define vector_primitive_multiply_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int32,32) (a,b,c)
#	define vector_primitive_multiply_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int64,16) (a,b,c)
#	define vector_primitive_multiply_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint8,128) (a,b,c)
#	define vector_primitive_multiply_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,64) (a,b,c)
#	define vector_primitive_multiply_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,32) (a,b,c)
#	define vector_primitive_multiply_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_1024BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int8,128) (a,b,c)
#	define vector_primitive_multiply_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int16,64) (a,b,c)
#	define vector_primitive_multiply_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int32,32) (a,b,c)
#	define vector_primitive_multiply_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int64,16) (a,b,c)
#	define vector_primitive_multiply_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint8,128) (a,b,c)
#	define vector_primitive_multiply_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,64) (a,b,c)
#	define vector_primitive_multiply_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,32) (a,b,c)
#	define vector_primitive_multiply_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_2048BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int8,256) (a,b,c)
#	define vector_primitive_multiply_int16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int16,128) (a,b,c)
#	define vector_primitive_multiply_int32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int32,64) (a,b,c)
#	define vector_primitive_multiply_int64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int64,32) (a,b,c)
#	define vector_primitive_multiply_uint8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint8,256) (a,b,c)
#	define vector_primitive_multiply_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,128) (a,b,c)
#	define vector_primitive_multiply_uint32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,64) (a,b,c)
#	define vector_primitive_multiply_uint64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_2048BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int8,256) (a,b,c)
#	define vector_primitive_multiply_int16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int16,128) (a,b,c)
#	define vector_primitive_multiply_int32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int32,64) (a,b,c)
#	define vector_primitive_multiply_int64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int64,32) (a,b,c)
#	define vector_primitive_multiply_uint8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint8,256) (a,b,c)
#	define vector_primitive_multiply_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,128) (a,b,c)
#	define vector_primitive_multiply_uint32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,64) (a,b,c)
#	define vector_primitive_multiply_uint64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_MULTIPLY_4096BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int8,512) (a,b,c)
#	define vector_primitive_multiply_int16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int16,256) (a,b,c)
#	define vector_primitive_multiply_int32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int32,128) (a,b,c)
#	define vector_primitive_multiply_int64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,int64,64) (a,b,c)
#	define vector_primitive_multiply_uint8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint8,512) (a,b,c)
#	define vector_primitive_multiply_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint16,256) (a,b,c)
#	define vector_primitive_multiply_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint32,128) (a,b,c)
#	define vector_primitive_multiply_uint64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_multiply,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_MULTIPLY_4096BIT_INTRINSICS__)
#	define vector_primitive_multiply_int8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int8,512) (a,b,c)
#	define vector_primitive_multiply_int16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int16,256) (a,b,c)
#	define vector_primitive_multiply_int32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int32,128) (a,b,c)
#	define vector_primitive_multiply_int64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,int64,64) (a,b,c)
#	define vector_primitive_multiply_uint8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint8,512) (a,b,c)
#	define vector_primitive_multiply_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint16,256) (a,b,c)
#	define vector_primitive_multiply_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint32,128) (a,b,c)
#	define vector_primitive_multiply_uint64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_multiply,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_MULTIPLY_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_MULTIPLY_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_multiply_l1(vec1,vec2,results,offset,tag)									\
	(results)->tag[offset] = ((vec1)->tag[offset]) * ((vec2)->tag[offset])

#define vector_primitive_multiply_l2(vec1,vec2,results,offset,tag)											\
	{																																\
		(results)->tag[offset] = ((vec1)->tag[offset]) * ((vec2)->tag[offset]);								\
		(results)->tag[(offset) + 1] = ((vec1)->tag[(offset) + 1]) * ((vec2)->tag[(offset) + 1]);		\
	}

#define vector_primitive_multiply_l4(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l2(vec1,vec2,results,offset,tag);					\
		vector_primitive_multiply_l2(vec1,vec2,results,((offset) + 2),tag);		\
	}

#define vector_primitive_multiply_l8(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l4(vec1,vec2,results,offset,tag);					\
		vector_primitive_multiply_l4(vec1,vec2,results,((offset) + 4),tag);		\
	}

#define vector_primitive_multiply_l16(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l8(vec1,vec2,results,offset,tag);					\
		vector_primitive_multiply_l8(vec1,vec2,results,((offset) + 8),tag);		\
	}

#define vector_primitive_multiply_l32(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l16(vec1,vec2,results,offset,tag);				\
		vector_primitive_multiply_l16(vec1,vec2,results,((offset) + 16),tag);	\
	}

#define vector_primitive_multiply_l64(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l32(vec1,vec2,results,offset,tag);				\
		vector_primitive_multiply_l32(vec1,vec2,results,((offset) + 32),tag);	\
	}

#define vector_primitive_multiply_l128(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l64(vec1,vec2,results,offset,tag);				\
		vector_primitive_multiply_l64(vec1,vec2,results,((offset) + 64),tag);	\
	}

#define vector_primitive_multiply_l256(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l128(vec1,vec2,results,offset,tag);				\
		vector_primitive_multiply_l128(vec1,vec2,results,((offset) + 128),tag);	\
	}

#define vector_primitive_multiply_l512(vec1,vec2,results,offset,tag)				\
	{																									\
		vector_primitive_multiply_l256(vec1,vec2,results,offset,tag);				\
		vector_primitive_multiply_l256(vec1,vec2,results,((offset) + 256),tag);	\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_64BIT_INSTRUCTIONS__
#	define vector_primitive_multiply_int8l2(vec1,vec2,results)		vector_primitive_multiply_l2(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_int16l2(vec1,vec2,results)		vector_primitive_multiply_l2(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_int32l2(vec1,vec2,results)		vector_primitive_multiply_l2(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_uint8l2(vec1,vec2,results)		vector_primitive_multiply_l2(vec1,vec2,results,0,u)
#	define vector_primitive_multiply_uint16l2(vec1,vec2,results)	vector_primitive_multiply_l2(vec1,vec2,results,0,u)
#	define vector_primitive_multiply_uint32l2(vec1,vec2,results)	vector_primitive_multiply_l2(vec1,vec2,results,0,u)
#	define vector_primitive_multiply_int8l4(vec1,vec2,results)		vector_primitive_multiply_l4(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_int16l4(vec1,vec2,results)		vector_primitive_multiply_l4(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_uint8l4(vec1,vec2,results)		vector_primitive_multiply_l4(vec1,vec2,results,0,u)
#	define vector_primitive_multiply_uint16l4(vec1,vec2,results)	vector_primitive_multiply_l4(vec1,vec2,results,0,u)
#	define vector_primitive_multiply_int8l8(vec1,vec2,results)		vector_primitive_multiply_l8(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_uint8l8(vec1,vec2,results)		vector_primitive_multiply_l8(vec1,vec2,results,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_128BIT_INSTRUCTIONS__

#	define vector_primitive_multiply_int8l16_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_multiply_int8l8((vector_typename(int8,8)*)(vec1),(vector_typename(int8,8)*)(vec2),								\
			(vector_typename(int8,8)*)(results));																												\
		vector_primitive_multiply_int8l8((((vector_typename(int8,8)*)(vec1)) + 1),(((vector_typename(int8,8)*)(vec2)) + 1),			\
			(((vector_typename(int8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint8l16_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint8l8((vector_typename(uint8,8)*)(vec1),(vector_typename(uint8,8)*)(vec2),							\
			(vector_typename(uint8,8)*)(results));																												\
		vector_primitive_multiply_uint8l8((((vector_typename(uint8,8)*)(vec1)) + 1),(((vector_typename(uint8,8)*)(vec2)) + 1),		\
			(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int16l8_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_multiply_int16l4((vector_typename(int16,4)*)(vec1),(vector_typename(int16,4)*)(vec2),							\
			(vector_typename(int16,4)*)(results));																												\
		vector_primitive_multiply_int16l4((((vector_typename(int16,4)*)(vec1)) + 1),(((vector_typename(int16,4)*)(vec2)) + 1),		\
			(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint16l8_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint16l4((vector_typename(uint16,4)*)(vec1),(vector_typename(uint16,4)*)(vec2),						\
			(vector_typename(uint16,4)*)(results));																											\
		vector_primitive_multiply_uint16l4((((vector_typename(uint16,4)*)(vec1)) + 1),(((vector_typename(uint16,4)*)(vec2)) + 1),	\
			(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int32l4_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_multiply_int32l2((vector_typename(int32,2)*)(vec1),(vector_typename(int32,2)*)(vec2),							\
			(vector_typename(int32,2)*)(results));																												\
		vector_primitive_multiply_int32l2((((vector_typename(int32,2)*)(vec1)) + 1),(((vector_typename(int32,2)*)(vec2)) + 1),		\
			(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint32l4_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint32l2((vector_typename(uint32,2)*)(vec1),(vector_typename(uint32,2)*)(vec2),						\
			(vector_typename(uint32,2)*)(results));																											\
		vector_primitive_multiply_uint32l2((((vector_typename(uint32,2)*)(vec1)) + 1),(((vector_typename(uint32,2)*)(vec2)) + 1),	\
			(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int64l2_macro(vec1,vec2,results)		vector_primitive_multiply_l2(vec1,vec2,results,0,i)
#	define vector_primitive_multiply_uint64l2_macro(vec1,vec2,results)	vector_primitive_multiply_l2(vec1,vec2,results,0,u)

#	define vector_primitive_multiply_int8l16(vec1,vec2,results)		vector_primitive_multiply_int8l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint8l16(vec1,vec2,results)	vector_primitive_multiply_uint8l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int16l8(vec1,vec2,results)		vector_primitive_multiply_int16l8_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint16l8(vec1,vec2,results)	vector_primitive_multiply_uint16l8_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int32l4(vec1,vec2,results)		vector_primitive_multiply_int32l4_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint32l4(vec1,vec2,results)	vector_primitive_multiply_uint32l4_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int64l2(vec1,vec2,results)		vector_primitive_multiply_int64l2_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint64l2(vec1,vec2,results)	vector_primitive_multiply_uint64l2_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_256BIT_INSTRUCTIONS__

#	define vector_primitive_multiply_int8l32_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_multiply_int8l16((vector_typename(int8,16)*)(vec1),(vector_typename(int8,16)*)(vec2),							\
			(vector_typename(int8,16)*)(results));																												\
		vector_primitive_multiply_int8l16((((vector_typename(int8,16)*)(vec1)) + 1),(((vector_typename(int8,16)*)(vec2)) + 1),		\
			(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint8l32_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint8l16((vector_typename(uint8,16)*)(vec1),(vector_typename(uint8,16)*)(vec2),						\
			(vector_typename(uint8,16)*)(results));																											\
		vector_primitive_multiply_uint8l16((((vector_typename(uint8,16)*)(vec1)) + 1),(((vector_typename(uint8,16)*)(vec2)) + 1),	\
			(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int16l16_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_int16l8((vector_typename(int16,8)*)(vec1),(vector_typename(int16,8)*)(vec2),							\
			(vector_typename(int16,8)*)(results));																												\
		vector_primitive_multiply_int16l8((((vector_typename(int16,8)*)(vec1)) + 1),(((vector_typename(int16,8)*)(vec2)) + 1),		\
			(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint16l16_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint16l8((vector_typename(uint16,8)*)(vec1),(vector_typename(uint16,8)*)(vec2),						\
			(vector_typename(uint16,8)*)(results));																											\
		vector_primitive_multiply_uint16l8((((vector_typename(uint16,8)*)(vec1)) + 1),(((vector_typename(uint16,8)*)(vec2)) + 1),	\
			(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int32l8_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_multiply_int32l4((vector_typename(int32,4)*)(vec1),(vector_typename(int32,4)*)(vec2),							\
			(vector_typename(int32,4)*)(results));																												\
		vector_primitive_multiply_int32l4((((vector_typename(int32,4)*)(vec1)) + 1),(((vector_typename(int32,4)*)(vec2)) + 1),		\
			(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint32l8_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint32l4((vector_typename(uint32,4)*)(vec1),(vector_typename(uint32,4)*)(vec2),						\
			(vector_typename(uint32,4)*)(results));																											\
		vector_primitive_multiply_uint32l4((((vector_typename(uint32,4)*)(vec1)) + 1),(((vector_typename(uint32,4)*)(vec2)) + 1),	\
			(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int64l4_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_multiply_int64l2((vector_typename(int64,2)*)(vec1),(vector_typename(int64,2)*)(vec2),							\
			(vector_typename(int64,2)*)(results));																												\
		vector_primitive_multiply_int64l2((((vector_typename(int64,2)*)(vec1)) + 1),(((vector_typename(int64,2)*)(vec2)) + 1),		\
			(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint64l4_macro(vec1,vec2,results)																				\
	{																																										\
		vector_primitive_multiply_uint64l2((vector_typename(uint64,2)*)(vec1),(vector_typename(uint64,2)*)(vec2),						\
			(vector_typename(uint64,2)*)(results));																											\
		vector_primitive_multiply_uint64l2((((vector_typename(uint64,2)*)(vec1)) + 1),(((vector_typename(uint64,2)*)(vec2)) + 1),	\
			(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int8l32(vec1,vec2,results)		vector_primitive_multiply_int8l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint8l32(vec1,vec2,results)	vector_primitive_multiply_uint8l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int16l16(vec1,vec2,results)	vector_primitive_multiply_int16l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint16l16(vec1,vec2,results)	vector_primitive_multiply_uint16l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int32l8(vec1,vec2,results)		vector_primitive_multiply_int32l8_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint32l8(vec1,vec2,results)	vector_primitive_multiply_uint32l8_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int64l4(vec1,vec2,results)		vector_primitive_multiply_int64l4_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint64l4(vec1,vec2,results)	vector_primitive_multiply_uint64l4_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_512BIT_INSTRUCTIONS__

#	define vector_primitive_multiply_int8l64_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_multiply_int8l32((vector_typename(int8,32)*)(vec1),(vector_typename(int8,32)*)(vec2),								\
			(vector_typename(int8,32)*)(results));																													\
		vector_primitive_multiply_int8l32((((vector_typename(int8,32)*)(vec1)) + 1),(((vector_typename(int8,32)*)(vec2)) + 1),			\
			(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint8l64_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint8l32((vector_typename(uint8,32)*)(vec1),(vector_typename(uint8,32)*)(vec2),							\
			(vector_typename(uint8,32)*)(results));																												\
		vector_primitive_multiply_uint8l32((((vector_typename(uint8,32)*)(vec1)) + 1),(((vector_typename(uint8,32)*)(vec2)) + 1),		\
			(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int16l32_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int16l16((vector_typename(int16,16)*)(vec1),(vector_typename(int16,16)*)(vec2),							\
			(vector_typename(int16,16)*)(results));																												\
		vector_primitive_multiply_int16l16((((vector_typename(int16,16)*)(vec1)) + 1),(((vector_typename(int16,16)*)(vec2)) + 1),		\
			(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint16l32_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint16l16((vector_typename(uint16,16)*)(vec1),(vector_typename(uint16,16)*)(vec2),						\
			(vector_typename(uint16,16)*)(results));																												\
		vector_primitive_multiply_uint16l16((((vector_typename(uint16,16)*)(vec1)) + 1),(((vector_typename(uint16,16)*)(vec2)) + 1),	\
			(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int32l16_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int32l8((vector_typename(int32,8)*)(vec1),(vector_typename(int32,8)*)(vec2),								\
			(vector_typename(int32,8)*)(results));																													\
		vector_primitive_multiply_int32l8((((vector_typename(int32,8)*)(vec1)) + 1),(((vector_typename(int32,8)*)(vec2)) + 1),			\
			(((vector_typename(int32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint32l16_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint32l8((vector_typename(uint32,8)*)(vec1),(vector_typename(uint32,8)*)(vec2),							\
			(vector_typename(uint32,8)*)(results));																												\
		vector_primitive_multiply_uint32l8((((vector_typename(uint32,8)*)(vec1)) + 1),(((vector_typename(uint32,8)*)(vec2)) + 1),		\
			(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int64l8_macro(vec1,vec2,results)																						\
	{																																											\
		vector_primitive_multiply_int64l4((vector_typename(int64,4)*)(vec1),(vector_typename(int64,4)*)(vec2),								\
			(vector_typename(int64,4)*)(results));																													\
		vector_primitive_multiply_int64l4((((vector_typename(int64,4)*)(vec1)) + 1),(((vector_typename(int64,4)*)(vec2)) + 1),			\
			(((vector_typename(int64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint64l8_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint64l4((vector_typename(uint64,4)*)(vec1),(vector_typename(uint64,4)*)(vec2),							\
			(vector_typename(uint64,4)*)(results));																												\
		vector_primitive_multiply_uint64l4((((vector_typename(uint64,4)*)(vec1)) + 1),(((vector_typename(uint64,4)*)(vec2)) + 1),		\
			(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int8l64(vec1,vec2,results)		vector_primitive_multiply_int8l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint8l64(vec1,vec2,results)	vector_primitive_multiply_uint8l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int16l32(vec1,vec2,results)	vector_primitive_multiply_int16l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint16l32(vec1,vec2,results)	vector_primitive_multiply_uint16l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int32l16(vec1,vec2,results)	vector_primitive_multiply_int32l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint32l16(vec1,vec2,results)	vector_primitive_multiply_uint32l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int64l8(vec1,vec2,results)		vector_primitive_multiply_int64l8_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint64l8(vec1,vec2,results)	vector_primitive_multiply_uint64l8_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_1024BIT_INSTRUCTIONS__

#	define vector_primitive_multiply_int8l128_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int8l64((vector_typename(int8,64)*)(vec1),(vector_typename(int8,64)*)(vec2),								\
			(vector_typename(int8,64)*)(results));																													\
		vector_primitive_multiply_int8l64((((vector_typename(int8,64)*)(vec1)) + 1),(((vector_typename(int8,64)*)(vec2)) + 1),			\
			(((vector_typename(int8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint8l128_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint8l64((vector_typename(uint8,64)*)(vec1),(vector_typename(uint8,64)*)(vec2),							\
			(vector_typename(uint8,64)*)(results));																												\
		vector_primitive_multiply_uint8l64((((vector_typename(uint8,64)*)(vec1)) + 1),(((vector_typename(uint8,64)*)(vec2)) + 1),		\
			(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int16l64_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int16l32((vector_typename(int16,32)*)(vec1),(vector_typename(int16,32)*)(vec2),							\
			(vector_typename(int16,32)*)(results));																												\
		vector_primitive_multiply_int16l32((((vector_typename(int16,32)*)(vec1)) + 1),(((vector_typename(int16,32)*)(vec2)) + 1),		\
			(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint16l64_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint16l32((vector_typename(uint16,32)*)(vec1),(vector_typename(uint16,32)*)(vec2),						\
			(vector_typename(uint16,32)*)(results));																												\
		vector_primitive_multiply_uint16l32((((vector_typename(uint16,32)*)(vec1)) + 1),(((vector_typename(uint16,32)*)(vec2)) + 1),	\
			(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int32l32_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int32l16((vector_typename(int32,16)*)(vec1),(vector_typename(int32,16)*)(vec2),							\
			(vector_typename(int32,16)*)(results));																												\
		vector_primitive_multiply_int32l16((((vector_typename(int32,16)*)(vec1)) + 1),(((vector_typename(int32,16)*)(vec2)) + 1),		\
			(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint32l32_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint32l16((vector_typename(uint32,16)*)(vec1),(vector_typename(uint32,16)*)(vec2),						\
			(vector_typename(uint32,16)*)(results));																												\
		vector_primitive_multiply_uint32l16((((vector_typename(uint32,16)*)(vec1)) + 1),(((vector_typename(uint32,16)*)(vec2)) + 1),	\
			(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int64l16_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int64l8((vector_typename(int64,8)*)(vec1),(vector_typename(int64,8)*)(vec2),								\
			(vector_typename(int64,8)*)(results));																													\
		vector_primitive_multiply_int64l8((((vector_typename(int64,8)*)(vec1)) + 1),(((vector_typename(int64,8)*)(vec2)) + 1),			\
			(((vector_typename(int64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint64l16_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint64l8((vector_typename(uint64,8)*)(vec1),(vector_typename(uint64,8)*)(vec2),							\
			(vector_typename(uint64,8)*)(results));																												\
		vector_primitive_multiply_uint64l8((((vector_typename(uint64,8)*)(vec1)) + 1),(((vector_typename(uint64,8)*)(vec2)) + 1),		\
			(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int8l128(vec1,vec2,results)	vector_primitive_multiply_int8l128_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint8l128(vec1,vec2,results)	vector_primitive_multiply_uint8l128_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int16l64(vec1,vec2,results)	vector_primitive_multiply_int16l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint16l64(vec1,vec2,results)	vector_primitive_multiply_uint16l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int32l32(vec1,vec2,results)	vector_primitive_multiply_int32l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint32l32(vec1,vec2,results)	vector_primitive_multiply_uint32l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int64l16(vec1,vec2,results)	vector_primitive_multiply_int64l16_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint64l16(vec1,vec2,results)	vector_primitive_multiply_uint64l16_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_2048BIT_INSTRUCTIONS__

#	define vector_primitive_multiply_int8l256_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int8l128((vector_typename(int8,128)*)(vec1),(vector_typename(int8,128)*)(vec2),							\
			(vector_typename(int8,128)*)(results));																												\
		vector_primitive_multiply_int8l128((((vector_typename(int8,128)*)(vec1)) + 1),(((vector_typename(int8,128)*)(vec2)) + 1),		\
			(((vector_typename(int8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint8l256_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint8l128((vector_typename(uint8,128)*)(vec1),(vector_typename(uint8,128)*)(vec2),						\
			(vector_typename(uint8,128)*)(results));																												\
		vector_primitive_multiply_uint8l128((((vector_typename(uint8,128)*)(vec1)) + 1),(((vector_typename(uint8,128)*)(vec2)) + 1),	\
			(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int16l128_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int16l64((vector_typename(int16,64)*)(vec1),(vector_typename(int16,64)*)(vec2),							\
			(vector_typename(int16,64)*)(results));																												\
		vector_primitive_multiply_int16l64((((vector_typename(int16,64)*)(vec1)) + 1),(((vector_typename(int16,64)*)(vec2)) + 1),		\
			(((vector_typename(int16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint16l128_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint16l64((vector_typename(uint16,64)*)(vec1),(vector_typename(uint16,64)*)(vec2),						\
			(vector_typename(uint16,64)*)(results));																												\
		vector_primitive_multiply_uint16l64((((vector_typename(uint16,64)*)(vec1)) + 1),(((vector_typename(uint16,64)*)(vec2)) + 1),	\
			(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int32l64_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int32l32((vector_typename(int32,32)*)(vec1),(vector_typename(int32,32)*)(vec2),							\
			(vector_typename(int32,32)*)(results));																												\
		vector_primitive_multiply_int32l32((((vector_typename(int32,32)*)(vec1)) + 1),(((vector_typename(int32,32)*)(vec2)) + 1),		\
			(((vector_typename(int32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint32l64_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint32l32((vector_typename(uint32,32)*)(vec1),(vector_typename(uint32,32)*)(vec2),						\
			(vector_typename(uint32,32)*)(results));																												\
		vector_primitive_multiply_uint32l32((((vector_typename(uint32,32)*)(vec1)) + 1),(((vector_typename(uint32,32)*)(vec2)) + 1),	\
			(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int64l32_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_int64l16((vector_typename(int64,16)*)vec1,(vector_typename(int64,16)*)(vec2),								\
			(vector_typename(int64,16)*)(results));																												\
		vector_primitive_multiply_int64l16((((vector_typename(int64,16)*)(vec1)) + 1),(((vector_typename(int64,16)*)(vec2)) + 1),		\
			(((vector_typename(int64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint64l32_macro(vec1,vec2,results)																					\
	{																																											\
		vector_primitive_multiply_uint64l16((vector_typename(uint64,16)*)(vec1),(vector_typename(uint64,16)*)(vec2),						\
			(vector_typename(uint64,16)*)(results));																												\
		vector_primitive_multiply_uint64l16((((vector_typename(uint64,16)*)(vec1)) + 1),(((vector_typename(uint64,16)*)(vec2)) + 1),	\
			(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int8l256(vec1,vec2,results)	vector_primitive_multiply_int8l256_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint8l256(vec1,vec2,results)	vector_primitive_multiply_uint8l256_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int16l128(vec1,vec2,results)	vector_primitive_multiply_int16l128_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint16l128(vec1,vec2,results)	vector_primitive_multiply_uint16l128_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int32l64(vec1,vec2,results)	vector_primitive_multiply_int32l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint32l64(vec1,vec2,results)	vector_primitive_multiply_uint32l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int64l32(vec1,vec2,results)	vector_primitive_multiply_int64l32_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint64l32(vec1,vec2,results)	vector_primitive_multiply_uint64l32_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_MULTIPLY_4096BIT_INSTRUCTIONS__

#	define vector_primitive_multiply_int8l512_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_int8l256((vector_typename(int8,256)*)(vec1),(vector_typename(int8,256)*)(vec2),								\
			(vector_typename(int8,256)*)(results));																													\
		vector_primitive_multiply_int8l256((((vector_typename(int8,256)*)(vec1)) + 1),(((vector_typename(int8,256)*)(vec2)) + 1),			\
			(((vector_typename(int8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint8l512_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_uint8l256((vector_typename(uint8,256)*)(vec1),(vector_typename(uint8,256)*)(vec2),							\
			(vector_typename(uint8,256)*)(results));																													\
		vector_primitive_multiply_uint8l256((((vector_typename(uint8,256)*)(vec1)) + 1),(((vector_typename(uint8,256)*)(vec2)) + 1),		\
			(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int16l256_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_int16l128((vector_typename(int16,128)*)(vec1),(vector_typename(int16,128)*)(vec2),							\
			(vector_typename(int16,128)*)(results));																													\
		vector_primitive_multiply_int16l128((((vector_typename(int16,128)*)(vec1)) + 1),(((vector_typename(int16,128)*)(vec2)) + 1),		\
			(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint16l256_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_uint16l128((vector_typename(uint16,128)*)(vec1),(vector_typename(uint16,128)*)(vec2),						\
			(vector_typename(uint16,128)*)(results));																													\
		vector_primitive_multiply_uint16l128((((vector_typename(uint16,128)*)(vec1)) + 1),(((vector_typename(uint16,128)*)(vec2)) + 1),	\
			(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int32l128_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_int32l64((vector_typename(int32,64)*)(vec1),(vector_typename(int32,64)*)(vec2),								\
			(vector_typename(int32,64)*)(results));																													\
		vector_primitive_multiply_int32l64((((vector_typename(int32,64)*)(vec1)) + 1),(((vector_typename(int32,64)*)(vec2)) + 1),			\
			(((vector_typename(int32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint32l128_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_uint32l64((vector_typename(uint32,64)*)(vec1),(vector_typename(uint32,64)*)(vec2),							\
			(vector_typename(uint32,64)*)(results));																													\
		vector_primitive_multiply_uint32l64((((vector_typename(uint32,64)*)(vec1)) + 1),(((vector_typename(uint32,64)*)(vec2)) + 1),		\
			(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int64l64_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_int64l32((vector_typename(int64,32)*)(vec1),(vector_typename(int64,32)*)(vec2),								\
			(vector_typename(int64,32)*)(results));																													\
		vector_primitive_multiply_int64l32((((vector_typename(int64,32)*)(vec1)) + 1),(((vector_typename(int64,32)*)(vec2)) + 1),			\
			(((vector_typename(int64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_uint64l64_macro(vec1,vec2,results)																						\
	{																																												\
		vector_primitive_multiply_uint64l32((vector_typename(uint64,32)*)(vec1),(vector_typename(uint64,32)*)(vec2),							\
			(vector_typename(uint64,32)*)(results));																													\
		vector_primitive_multiply_uint64l32((((vector_typename(uint64,32)*)(vec1)) + 1),(((vector_typename(uint64,32)*)(vec2)) + 1),		\
			(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_multiply_int8l512(vec1,vec2,results)	vector_primitive_multiply_int8l512_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint8l512(vec1,vec2,results)	vector_primitive_multiply_uint8l512_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int16l256(vec1,vec2,results)	vector_primitive_multiply_int16l256_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint16l256(vec1,vec2,results)	vector_primitive_multiply_uint16l256_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int32l128(vec1,vec2,results)	vector_primitive_multiply_int32l128_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint32l128(vec1,vec2,results)	vector_primitive_multiply_uint32l128_macro(vec1,vec2,results)
#	define vector_primitive_multiply_int64l64(vec1,vec2,results)	vector_primitive_multiply_int64l64_macro(vec1,vec2,results)
#	define vector_primitive_multiply_uint64l64(vec1,vec2,results)	vector_primitive_multiply_uint64l64_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_MULTIPLY_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_multiply_charl2			vector_primitive_multiply_int8l2
#define vector_primitive_multiply_ucharl2			vector_primitive_multiply_uint8l2
#define vector_primitive_multiply_shortl2			vector_primitive_multiply_int16l2
#define vector_primitive_multiply_ushortl2		vector_primitive_multiply_uint16l2
#define vector_primitive_multiply_intl2			vector_primitive_multiply_int32l2
#define vector_primitive_multiply_uintl2			vector_primitive_multiply_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_multiply_longl2		vector_primitive_multiply_int64l2
#	define vector_primitive_multiply_ulongl2		vector_primitive_multiply_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl2		vector_primitive_multiply_int32l2
#	define vector_primitive_multiply_ulongl2		vector_primitive_multiply_uint32l2
#endif

#define vector_primitive_multiply_charl4			vector_primitive_multiply_int8l4
#define vector_primitive_multiply_ucharl4			vector_primitive_multiply_uint8l4
#define vector_primitive_multiply_shortl4			vector_primitive_multiply_int16l4
#define vector_primitive_multiply_ushortl4		vector_primitive_multiply_uint16l4
#define vector_primitive_multiply_intl4			vector_primitive_multiply_int32l4
#define vector_primitive_multiply_uintl4			vector_primitive_multiply_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_multiply_longl4		vector_primitive_multiply_int64l4
#	define vector_primitive_multiply_ulongl4		vector_primitive_multiply_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl4		vector_primitive_multiply_int32l4
#	define vector_primitive_multiply_ulongl4		vector_primitive_multiply_uint32l4
#endif

#define vector_primitive_multiply_charl8			vector_primitive_multiply_int8l8
#define vector_primitive_multiply_ucharl8			vector_primitive_multiply_uint8l8
#define vector_primitive_multiply_shortl8			vector_primitive_multiply_int16l8
#define vector_primitive_multiply_ushortl8		vector_primitive_multiply_uint16l8
#define vector_primitive_multiply_intl8			vector_primitive_multiply_int32l8
#define vector_primitive_multiply_uintl8			vector_primitive_multiply_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_multiply_longl8		vector_primitive_multiply_int64l8
#	define vector_primitive_multiply_ulongl8		vector_primitive_multiply_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl8		vector_primitive_multiply_int32l8
#	define vector_primitive_multiply_ulongl8		vector_primitive_multiply_uint32l8
#endif

#define vector_primitive_multiply_charl16			vector_primitive_multiply_int8l16
#define vector_primitive_multiply_ucharl16		vector_primitive_multiply_uint8l16
#define vector_primitive_multiply_shortl16		vector_primitive_multiply_int16l16
#define vector_primitive_multiply_ushortl16		vector_primitive_multiply_uint16l16
#define vector_primitive_multiply_intl16			vector_primitive_multiply_int32l16
#define vector_primitive_multiply_uintl16			vector_primitive_multiply_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_multiply_longl16		vector_primitive_multiply_int64l16
#	define vector_primitive_multiply_ulongl16		vector_primitive_multiply_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl16		vector_primitive_multiply_int32l16
#	define vector_primitive_multiply_ulongl16		vector_primitive_multiply_uint32l16
#endif

#define vector_primitive_multiply_charl32			vector_primitive_multiply_int8l32
#define vector_primitive_multiply_ucharl32		vector_primitive_multiply_uint8l32
#define vector_primitive_multiply_shortl32		vector_primitive_multiply_int16l32
#define vector_primitive_multiply_ushortl32		vector_primitive_multiply_uint16l32
#define vector_primitive_multiply_intl32			vector_primitive_multiply_int32l32
#define vector_primitive_multiply_uintl32			vector_primitive_multiply_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_multiply_longl32		vector_primitive_multiply_int64l32
#	define vector_primitive_multiply_ulongl32		vector_primitive_multiply_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl32		vector_primitive_multiply_int32l32
#	define vector_primitive_multiply_ulongl32		vector_primitive_multiply_uint32l32
#endif

#define vector_primitive_multiply_charl64			vector_primitive_multiply_int8l64
#define vector_primitive_multiply_ucharl64		vector_primitive_multiply_uint8l64
#define vector_primitive_multiply_shortl64		vector_primitive_multiply_int16l64
#define vector_primitive_multiply_ushortl64		vector_primitive_multiply_uint16l64
#define vector_primitive_multiply_intl64			vector_primitive_multiply_int32l64
#define vector_primitive_multiply_uintl64			vector_primitive_multiply_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_multiply_longl64		vector_primitive_multiply_int64l64
#	define vector_primitive_multiply_ulongl64		vector_primitive_multiply_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl64		vector_primitive_multiply_int32l64
#	define vector_primitive_multiply_ulongl64		vector_primitive_multiply_uint32l64
#endif

#define vector_primitive_multiply_charl128		vector_primitive_multiply_int8l128
#define vector_primitive_multiply_ucharl128		vector_primitive_multiply_uint8l128
#define vector_primitive_multiply_shortl128		vector_primitive_multiply_int16l128
#define vector_primitive_multiply_ushortl128		vector_primitive_multiply_uint16l128
#define vector_primitive_multiply_intl128			vector_primitive_multiply_int32l128
#define vector_primitive_multiply_uintl128		vector_primitive_multiply_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_multiply_longl128	vector_primitive_multiply_int32l128
#	define vector_primitive_multiply_ulongl128	vector_primitive_multiply_uint32l128
#endif

#define vector_primitive_multiply_charl256		vector_primitive_multiply_int8l256
#define vector_primitive_multiply_ucharl256		vector_primitive_multiply_uint8l256
#define vector_primitive_multiply_shortl256		vector_primitive_multiply_int16l256
#define vector_primitive_multiply_ushortl256		vector_primitive_multiply_uint16l256

#define vector_primitive_multiply_charl64			vector_primitive_multiply_int8l64
#define vector_primitive_multiply_ucharl64		vector_primitive_multiply_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define mulv_s8l2		vector_primitive_multiply_int8l2
#define mulv_s16l2	vector_primitive_multiply_int16l2
#define mulv_s32l2	vector_primitive_multiply_int32l2
#define mulv_s8l4		vector_primitive_multiply_int8l4
#define mulv_s16l4	vector_primitive_multiply_int16l4
#define mulv_s8l8		vector_primitive_multiply_int8l8
#define mulv_u8l2		vector_primitive_multiply_uint8l2
#define mulv_u16l2	vector_primitive_multiply_uint16l2
#define mulv_u32l2	vector_primitive_multiply_uint32l2
#define mulv_u8l4		vector_primitive_multiply_uint8l4
#define mulv_u16l4	vector_primitive_multiply_uint16l4
#define mulv_u8l8		vector_primitive_multiply_uint8l8

#define mulv_s8l16	vector_primitive_multiply_int8l16
#define mulv_s16l8	vector_primitive_multiply_int16l8
#define mulv_s32l4	vector_primitive_multiply_int32l4
#define mulv_s64l2	vector_primitive_multiply_int64l2
#define mulv_u8l16	vector_primitive_multiply_uint8l16
#define mulv_u16l8	vector_primitive_multiply_uint16l8
#define mulv_u32l4	vector_primitive_multiply_uint32l4
#define mulv_u64l2	vector_primitive_multiply_uint64l2

#define mulv_s8l32	vector_primitive_multiply_int8l32
#define mulv_u8l32	vector_primitive_multiply_uint8l32
#define mulv_s16l16	vector_primitive_multiply_int16l16
#define mulv_u16l16	vector_primitive_multiply_uint16l16
#define mulv_s32l8	vector_primitive_multiply_int32l8
#define mulv_u32l8	vector_primitive_multiply_uint32l8
#define mulv_s64l4	vector_primitive_multiply_int64l4
#define mulv_u64l4	vector_primitive_multiply_uint64l4

#define mulv_s8l64	vector_primitive_multiply_int8l64
#define mulv_u8l64	vector_primitive_multiply_uint8l64
#define mulv_s16l32	vector_primitive_multiply_int16l32
#define mulv_u16l32	vector_primitive_multiply_uint16l32
#define mulv_s32l16	vector_primitive_multiply_int32l16
#define mulv_u32l16	vector_primitive_multiply_uint32l16
#define mulv_s64l8	vector_primitive_multiply_int64l8
#define mulv_u64l8	vector_primitive_multiply_uint64l8

#define mulv_s8l128	vector_primitive_multiply_int8l128
#define mulv_u8l128	vector_primitive_multiply_uint8l128
#define mulv_s16l64	vector_primitive_multiply_int16l64
#define mulv_u16l64	vector_primitive_multiply_uint16l64
#define mulv_s32l32	vector_primitive_multiply_int32l32
#define mulv_u32l32	vector_primitive_multiply_uint32l32
#define mulv_s64l16	vector_primitive_multiply_int64l16
#define mulv_u64l16	vector_primitive_multiply_uint64l16

#define mulv_s8l256	vector_primitive_multiply_int8l256
#define mulv_u8l256	vector_primitive_multiply_uint8l256
#define mulv_s16l128	vector_primitive_multiply_int16l128
#define mulv_u16l128	vector_primitive_multiply_uint16l128
#define mulv_s32l64	vector_primitive_multiply_int32l64
#define mulv_u32l64	vector_primitive_multiply_uint32l64
#define mulv_s64l32	vector_primitive_multiply_int64l32
#define mulv_u64l32	vector_primitive_multiply_uint64l32

#define mulv_s8l512	vector_primitive_multiply_int8l512
#define mulv_u8l512	vector_primitive_multiply_uint8l512
#define mulv_s16l256	vector_primitive_multiply_int16l256
#define mulv_u16l256	vector_primitive_multiply_uint16l256
#define mulv_s32l128	vector_primitive_multiply_int32l128
#define mulv_u32l128	vector_primitive_multiply_uint32l128
#define mulv_s64l64	vector_primitive_multiply_int64l64
#define mulv_u64l64	vector_primitive_multiply_uint64l64

#define mulv_charl2			vector_primitive_multiply_charl2
#define mulv_ucharl2			vector_primitive_multiply_ucharl2
#define mulv_shortl2			vector_primitive_multiply_shortl2
#define mulv_ushortl2		vector_primitive_multiply_ushortl2
#define mulv_intl2			vector_primitive_multiply_intl2
#define mulv_uintl2			vector_primitive_multiply_uintl2
#define mulv_longl2			vector_primitive_multiply_longl2
#define mulv_ulongl2			vector_primitive_multiply_ulongl2
#define mulv_longlongl2		vector_primitive_multiply_longlongl2
#define mulv_ulonglongl2	vector_primitive_multiply_ulonglongl2

#define mulv_charl4			vector_primitive_multiply_charl4
#define mulv_ucharl4			vector_primitive_multiply_ucharl4
#define mulv_shortl4			vector_primitive_multiply_shortl4
#define mulv_ushortl4		vector_primitive_multiply_ushortl4
#define mulv_intl4			vector_primitive_multiply_intl4
#define mulv_uintl4			vector_primitive_multiply_uintl4
#define mulv_longl4			vector_primitive_multiply_longl4
#define mulv_ulongl4			vector_primitive_multiply_ulongl4
#define mulv_longlongl4		vector_primitive_multiply_longlongl4
#define mulv_ulonglongl4	vector_primitive_multiply_ulonglongl4

#define mulv_charl8			vector_primitive_multiply_charl8
#define mulv_ucharl8			vector_primitive_multiply_ucharl8
#define mulv_shortl8			vector_primitive_multiply_shortl8
#define mulv_ushortl8		vector_primitive_multiply_ushortl8
#define mulv_intl8			vector_primitive_multiply_intl8
#define mulv_uintl8			vector_primitive_multiply_uintl8
#define mulv_longl8			vector_primitive_multiply_longl8
#define mulv_ulongl8			vector_primitive_multiply_ulongl8
#define mulv_longlongl8		vector_primitive_multiply_longlongl8
#define mulv_ulonglongl8	vector_primitive_multiply_ulonglongl8

#define mulv_charl16			vector_primitive_multiply_charl16
#define mulv_ucharl16		vector_primitive_multiply_ucharl16
#define mulv_shortl16		vector_primitive_multiply_shortl16
#define mulv_ushortl16		vector_primitive_multiply_ushortl16
#define mulv_intl16			vector_primitive_multiply_intl16
#define mulv_uintl16			vector_primitive_multiply_uintl16
#define mulv_longl16			vector_primitive_multiply_longl16
#define mulv_ulongl16		vector_primitive_multiply_ulongl16
#define mulv_longlongl16	vector_primitive_multiply_longlongl16
#define mulv_ulonglongl16	vector_primitive_multiply_ulonglongl16

#define mulv_charl32			vector_primitive_multiply_charl32
#define mulv_ucharl32		vector_primitive_multiply_ucharl32
#define mulv_shortl32		vector_primitive_multiply_shortl32
#define mulv_ushortl32		vector_primitive_multiply_ushortl32
#define mulv_intl32			vector_primitive_multiply_intl32
#define mulv_uintl32			vector_primitive_multiply_uintl32
#define mulv_longl32			vector_primitive_multiply_longl32
#define mulv_ulongl32		vector_primitive_multiply_ulongl32
#define mulv_longlongl32	vector_primitive_multiply_longlongl32
#define mulv_ulonglongl32	vector_primitive_multiply_ulonglongl32

#define mulv_charl64			vector_primitive_multiply_charl64
#define mulv_ucharl64		vector_primitive_multiply_ucharl64
#define mulv_shortl64		vector_primitive_multiply_shortl64
#define mulv_ushortl64		vector_primitive_multiply_ushortl64
#define mulv_intl64			vector_primitive_multiply_intl64
#define mulv_uintl64			vector_primitive_multiply_uintl64
#define mulv_longl64			vector_primitive_multiply_longl64
#define mulv_ulongl64		vector_primitive_multiply_ulongl64
#define mulv_longlongl64	vector_primitive_multiply_longlongl64
#define mulv_ulonglongl64	vector_primitive_multiply_ulonglongl64

#define mulv_charl128		vector_primitive_multiply_charl128
#define mulv_ucharl128		vector_primitive_multiply_ucharl128
#define mulv_shortl128		vector_primitive_multiply_shortl128
#define mulv_ushortl128		vector_primitive_multiply_ushortl128
#define mulv_intl128			vector_primitive_multiply_intl128
#define mulv_uintl128		vector_primitive_multiply_uintl128
#define mulv_longl128		vector_primitive_multiply_longl128
#define mulv_ulongl128		vector_primitive_multiply_ulongl128

#define mulv_charl256		vector_primitive_multiply_charl256
#define mulv_ucharl256		vector_primitive_multiply_ucharl256
#define mulv_shortl256		vector_primitive_multiply_shortl256
#define mulv_ushortl256		vector_primitive_multiply_ushortl256

#define mulv_charl512		vector_primitive_multiply_charl512
#define mulv_ucharl512		vector_primitive_multiply_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mulvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized multiplication function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vec1, @vec2 - The two vectors to multiply.
 * Return        : @results     - The vector to hold the results of @vec1 * @vec2.
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl8(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl8(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl4(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl4(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl2(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl2(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl16(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl16(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl8(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl8(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl4(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl4(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl32(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl32(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl16(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl16(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl8(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl8(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl64(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl64(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl32(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl32(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl16(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl16(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl128(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl128(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl64(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl64(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl32(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl32(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl256(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl256(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl128(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl128(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl64(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl64(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
mulvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ mulv_charl512(vec1, vec2, results); }

static inline void
mulvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ mulv_ucharl512(vec1, vec2, results); }

static inline void
mulvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ mulv_shortl256(vec1, vec2, results); }

static inline void
mulvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ mulv_ushortl256(vec1, vec2, results); }

static inline void
mulvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ mulv_intl128(vec1, vec2, results); }

static inline void
mulvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ mulv_uintl128(vec1, vec2, results); }

#endif

static inline void
mulvl (const vector_typeof(long)* vec1, const vector_typeof(long)* vec2, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_mul_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	mulv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	mulv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	mulv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	mulv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	mulv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	mulv_longl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	mulv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	mulv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	mulv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	mulv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	mulv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	mulv_longl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	mulv_longl128(vec1, vec2, results);
#	endif
#endif
}

static inline void
mulvul (const vector_typeof(ulong)* vec1, const vector_typeof(ulong)* vec2, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_mul_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	mulv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	mulv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	mulv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	mulv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	mulv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	mulv_ulongl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	mulv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	mulv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	mulv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	mulv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	mulv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	mulv_ulongl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	mulv_ulongl128(vec1, vec2, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_MULTIPLY_H__ */
