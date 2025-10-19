
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_or.h                                                          **
 **  Description: Vector bitwise or (x,y) primitives.                                             **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_OR_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_OR_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_OR_64BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int8,2) (a,b,c)
#	define vector_primitive_or_int16l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int16,2) (a,b,c)
#	define vector_primitive_or_int32l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int32,2) (a,b,c)
#	define vector_primitive_or_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int8,4) (a,b,c)
#	define vector_primitive_or_int16l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int16,4) (a,b,c)
#	define vector_primitive_or_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int8,8) (a,b,c)
#	define vector_primitive_or_uint8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,uint8,2) (a,b,c)
#	define vector_primitive_or_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,2) (a,b,c)
#	define vector_primitive_or_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,2) (a,b,c)
#	define vector_primitive_or_uint8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,uint8,4) (a,b,c)
#	define vector_primitive_or_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,4) (a,b,c)
#	define vector_primitive_or_uint8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_64BIT_INTRINSICS__)
#	define vector_primitive_or_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int8,2) (a,b,c)
#	define vector_primitive_or_int16l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int16,2) (a,b,c)
#	define vector_primitive_or_int32l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int32,2) (a,b,c)
#	define vector_primitive_or_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int8,4) (a,b,c)
#	define vector_primitive_or_int16l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int16,4) (a,b,c)
#	define vector_primitive_or_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int8,8) (a,b,c)
#	define vector_primitive_or_uint8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,uint8,2) (a,b,c)
#	define vector_primitive_or_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,2) (a,b,c)
#	define vector_primitive_or_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,2) (a,b,c)
#	define vector_primitive_or_uint8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,uint8,4) (a,b,c)
#	define vector_primitive_or_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,4) (a,b,c)
#	define vector_primitive_or_uint8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_OR_128BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int8,16) (a,b,c)
#	define vector_primitive_or_int16l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int16,8) (a,b,c)
#	define vector_primitive_or_int32l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int32,4) (a,b,c)
#	define vector_primitive_or_int64l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int64,2) (a,b,c)
#	define vector_primitive_or_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint8,16) (a,b,c)
#	define vector_primitive_or_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,8) (a,b,c)
#	define vector_primitive_or_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,4) (a,b,c)
#	define vector_primitive_or_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_128BIT_INTRINSICS__)
#	define vector_primitive_or_int8l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int8,16) (a,b,c)
#	define vector_primitive_or_int16l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int16,8) (a,b,c)
#	define vector_primitive_or_int32l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int32,4) (a,b,c)
#	define vector_primitive_or_int64l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int64,2) (a,b,c)
#	define vector_primitive_or_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint8,16) (a,b,c)
#	define vector_primitive_or_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,8) (a,b,c)
#	define vector_primitive_or_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,4) (a,b,c)
#	define vector_primitive_or_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_OR_256BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int8,32) (a,b,c)
#	define vector_primitive_or_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int16,16) (a,b,c)
#	define vector_primitive_or_int32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int32,8) (a,b,c)
#	define vector_primitive_or_int64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int64,4) (a,b,c)
#	define vector_primitive_or_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint8,32) (a,b,c)
#	define vector_primitive_or_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,16) (a,b,c)
#	define vector_primitive_or_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,8) (a,b,c)
#	define vector_primitive_or_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_256BIT_INTRINSICS__)
#	define vector_primitive_or_int8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int8,32) (a,b,c)
#	define vector_primitive_or_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int16,16) (a,b,c)
#	define vector_primitive_or_int32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int32,8) (a,b,c)
#	define vector_primitive_or_int64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int64,4) (a,b,c)
#	define vector_primitive_or_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint8,32) (a,b,c)
#	define vector_primitive_or_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,16) (a,b,c)
#	define vector_primitive_or_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,8) (a,b,c)
#	define vector_primitive_or_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_OR_512BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int8,64) (a,b,c)
#	define vector_primitive_or_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int16,32) (a,b,c)
#	define vector_primitive_or_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int32,16) (a,b,c)
#	define vector_primitive_or_int64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_or,int64,8) (a,b,c)
#	define vector_primitive_or_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint8,64) (a,b,c)
#	define vector_primitive_or_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,32) (a,b,c)
#	define vector_primitive_or_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,16) (a,b,c)
#	define vector_primitive_or_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_512BIT_INTRINSICS__)
#	define vector_primitive_or_int8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int8,64) (a,b,c)
#	define vector_primitive_or_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int16,32) (a,b,c)
#	define vector_primitive_or_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int32,16) (a,b,c)
#	define vector_primitive_or_int64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_or,int64,8) (a,b,c)
#	define vector_primitive_or_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint8,64) (a,b,c)
#	define vector_primitive_or_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,32) (a,b,c)
#	define vector_primitive_or_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,16) (a,b,c)
#	define vector_primitive_or_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_OR_1024BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int8,128) (a,b,c)
#	define vector_primitive_or_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int16,64) (a,b,c)
#	define vector_primitive_or_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int32,32) (a,b,c)
#	define vector_primitive_or_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int64,16) (a,b,c)
#	define vector_primitive_or_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint8,128) (a,b,c)
#	define vector_primitive_or_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,64) (a,b,c)
#	define vector_primitive_or_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,32) (a,b,c)
#	define vector_primitive_or_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_1024BIT_INTRINSICS__)
#	define vector_primitive_or_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int8,128) (a,b,c)
#	define vector_primitive_or_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int16,64) (a,b,c)
#	define vector_primitive_or_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int32,32) (a,b,c)
#	define vector_primitive_or_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int64,16) (a,b,c)
#	define vector_primitive_or_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint8,128) (a,b,c)
#	define vector_primitive_or_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,64) (a,b,c)
#	define vector_primitive_or_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,32) (a,b,c)
#	define vector_primitive_or_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_OR_2048BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int8,256) (a,b,c)
#	define vector_primitive_or_int16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int16,128) (a,b,c)
#	define vector_primitive_or_int32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int32,64) (a,b,c)
#	define vector_primitive_or_int64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int64,32) (a,b,c)
#	define vector_primitive_or_uint8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint8,256) (a,b,c)
#	define vector_primitive_or_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,128) (a,b,c)
#	define vector_primitive_or_uint32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,64) (a,b,c)
#	define vector_primitive_or_uint64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_2048BIT_INTRINSICS__)
#	define vector_primitive_or_int8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int8,256) (a,b,c)
#	define vector_primitive_or_int16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int16,128) (a,b,c)
#	define vector_primitive_or_int32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int32,64) (a,b,c)
#	define vector_primitive_or_int64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int64,32) (a,b,c)
#	define vector_primitive_or_uint8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint8,256) (a,b,c)
#	define vector_primitive_or_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,128) (a,b,c)
#	define vector_primitive_or_uint32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,64) (a,b,c)
#	define vector_primitive_or_uint64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_OR_4096BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int8,512) (a,b,c)
#	define vector_primitive_or_int16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int16,256) (a,b,c)
#	define vector_primitive_or_int32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int32,128) (a,b,c)
#	define vector_primitive_or_int64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,int64,64) (a,b,c)
#	define vector_primitive_or_uint8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint8,512) (a,b,c)
#	define vector_primitive_or_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint16,256) (a,b,c)
#	define vector_primitive_or_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint32,128) (a,b,c)
#	define vector_primitive_or_uint64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_or,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_OR_4096BIT_INTRINSICS__)
#	define vector_primitive_or_int8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int8,512) (a,b,c)
#	define vector_primitive_or_int16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int16,256) (a,b,c)
#	define vector_primitive_or_int32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int32,128) (a,b,c)
#	define vector_primitive_or_int64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,int64,64) (a,b,c)
#	define vector_primitive_or_uint8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint8,512) (a,b,c)
#	define vector_primitive_or_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint16,256) (a,b,c)
#	define vector_primitive_or_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint32,128) (a,b,c)
#	define vector_primitive_or_uint64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_or,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_OR_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_OR_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_or_l1(vec1,vec2,results,offset,tag)											\
	(results)->tag[offset] = (((vec1)->tag[offset]) | ((vec2)->tag[offset]))

#define vector_primitive_or_l2(vec1,vec2,results,offset,tag)													\
	{																																\
		(results)->tag[offset] = (((vec1)->tag[offset]) | ((vec2)->tag[offset]));							\
		(results)->tag[(offset) + 1] = (((vec1)->tag[(offset) + 1]) | ((vec2)->tag[(offset) + 1]));	\
	}

#define vector_primitive_or_l4(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l2(vec1,vec2,results,offset,tag);					\
		vector_primitive_or_l2(vec1,vec2,results,((offset) + 2),tag);		\
	}

#define vector_primitive_or_l8(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l4(vec1,vec2,results,offset,tag);					\
		vector_primitive_or_l4(vec1,vec2,results,((offset) + 4),tag);		\
	}

#define vector_primitive_or_l16(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l8(vec1,vec2,results,offset,tag);					\
		vector_primitive_or_l8(vec1,vec2,results,((offset) + 8),tag);		\
	}

#define vector_primitive_or_l32(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l16(vec1,vec2,results,offset,tag);				\
		vector_primitive_or_l16(vec1,vec2,results,((offset) + 16),tag);	\
	}

#define vector_primitive_or_l64(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l32(vec1,vec2,results,offset,tag);				\
		vector_primitive_or_l32(vec1,vec2,results,((offset) + 32),tag);	\
	}

#define vector_primitive_or_l128(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l64(vec1,vec2,results,offset,tag);				\
		vector_primitive_or_l64(vec1,vec2,results,((offset) + 64),tag);	\
	}

#define vector_primitive_or_l256(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l128(vec1,vec2,results,offset,tag);				\
		vector_primitive_or_l128(vec1,vec2,results,((offset) + 128),tag);	\
	}

#define vector_primitive_or_l512(vec1,vec2,results,offset,tag)				\
	{																							\
		vector_primitive_or_l256(vec1,vec2,results,offset,tag);				\
		vector_primitive_or_l256(vec1,vec2,results,((offset) + 256),tag);	\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_64BIT_INSTRUCTIONS__
#	define vector_primitive_or_int8l2(vec1,vec2,results)		vector_primitive_or_l2(vec1,vec2,results,0,i)
#	define vector_primitive_or_int16l2(vec1,vec2,results)		vector_primitive_or_l2(vec1,vec2,results,0,i)
#	define vector_primitive_or_int32l2(vec1,vec2,results)		vector_primitive_or_l2(vec1,vec2,results,0,i)
#	define vector_primitive_or_uint8l2(vec1,vec2,results)		vector_primitive_or_l2(vec1,vec2,results,0,u)
#	define vector_primitive_or_uint16l2(vec1,vec2,results)	vector_primitive_or_l2(vec1,vec2,results,0,u)
#	define vector_primitive_or_uint32l2(vec1,vec2,results)	vector_primitive_or_l2(vec1,vec2,results,0,u)
#	define vector_primitive_or_int8l4(vec1,vec2,results)		vector_primitive_or_l4(vec1,vec2,results,0,i)
#	define vector_primitive_or_int16l4(vec1,vec2,results)		vector_primitive_or_l4(vec1,vec2,results,0,i)
#	define vector_primitive_or_uint8l4(vec1,vec2,results)		vector_primitive_or_l4(vec1,vec2,results,0,u)
#	define vector_primitive_or_uint16l4(vec1,vec2,results)	vector_primitive_or_l4(vec1,vec2,results,0,u)
#	define vector_primitive_or_int8l8(vec1,vec2,results)		vector_primitive_or_l8(vec1,vec2,results,0,i)
#	define vector_primitive_or_uint8l8(vec1,vec2,results)		vector_primitive_or_l8(vec1,vec2,results,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_OR_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_128BIT_INSTRUCTIONS__

#	define vector_primitive_or_int8l16_macro(vec1,vec2,results)																					\
	{																																								\
		vector_primitive_or_int8l8((vector_typename(int8,8)*)(vec1),(vector_typename(int8,8)*)(vec2),								\
			(vector_typename(int8,8)*)(results));																										\
		vector_primitive_or_int8l8((((vector_typename(int8,8)*)(vec1)) + 1),(((vector_typename(int8,8)*)(vec2)) + 1),			\
			(((vector_typename(int8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint8l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint8l8((vector_typename(uint8,8)*)(vec1),(vector_typename(uint8,8)*)(vec2),							\
			(vector_typename(uint8,8)*)(results));																										\
		vector_primitive_or_uint8l8((((vector_typename(uint8,8)*)(vec1)) + 1),(((vector_typename(uint8,8)*)(vec2)) + 1),		\
			(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int16l8_macro(vec1,vec2,results)																					\
	{																																								\
		vector_primitive_or_int16l4((vector_typename(int16,4)*)(vec1),(vector_typename(int16,4)*)(vec2),							\
			(vector_typename(int16,4)*)(results));																										\
		vector_primitive_or_int16l4((((vector_typename(int16,4)*)(vec1)) + 1),(((vector_typename(int16,4)*)(vec2)) + 1),		\
			(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint16l8_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint16l4((vector_typename(uint16,4)*)(vec1),(vector_typename(uint16,4)*)(vec2),						\
			(vector_typename(uint16,4)*)(results));																									\
		vector_primitive_or_uint16l4((((vector_typename(uint16,4)*)(vec1)) + 1),(((vector_typename(uint16,4)*)(vec2)) + 1),	\
			(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int32l4_macro(vec1,vec2,results)																					\
	{																																								\
		vector_primitive_or_int32l2((vector_typename(int32,2)*)(vec1),(vector_typename(int32,2)*)(vec2),							\
			(vector_typename(int32,2)*)(results));																										\
		vector_primitive_or_int32l2((((vector_typename(int32,2)*)(vec1)) + 1),(((vector_typename(int32,2)*)(vec2)) + 1),		\
			(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint32l4_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint32l2((vector_typename(uint32,2)*)(vec1),(vector_typename(uint32,2)*)(vec2),						\
			(vector_typename(uint32,2)*)(results));																									\
		vector_primitive_or_uint32l2((((vector_typename(uint32,2)*)(vec1)) + 1),(((vector_typename(uint32,2)*)(vec2)) + 1),	\
			(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int64l2_macro(vec1,vec2,results)	vector_primitive_or_l2(vec1,vec2,results,0,i)
#	define vector_primitive_or_uint64l2_macro(vec1,vec2,results)	vector_primitive_or_l2(vec1,vec2,results,0,u)

#	define vector_primitive_or_int8l16(vec1,vec2,results)		vector_primitive_or_int8l16_macro(vec1,vec2,results)
#	define vector_primitive_or_uint8l16(vec1,vec2,results)	vector_primitive_or_uint8l16_macro(vec1,vec2,results)
#	define vector_primitive_or_int16l8(vec1,vec2,results)		vector_primitive_or_int16l8_macro(vec1,vec2,results)
#	define vector_primitive_or_uint16l8(vec1,vec2,results)	vector_primitive_or_uint16l8_macro(vec1,vec2,results)
#	define vector_primitive_or_int32l4(vec1,vec2,results)		vector_primitive_or_int32l4_macro(vec1,vec2,results)
#	define vector_primitive_or_uint32l4(vec1,vec2,results)	vector_primitive_or_uint32l4_macro(vec1,vec2,results)
#	define vector_primitive_or_int64l2(vec1,vec2,results)		vector_primitive_or_int64l2_macro(vec1,vec2,results)
#	define vector_primitive_or_uint64l2(vec1,vec2,results)	vector_primitive_or_uint64l2_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_OR_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_256BIT_INSTRUCTIONS__

#	define vector_primitive_or_int8l32_macro(vec1,vec2,results)																					\
	{																																								\
		vector_primitive_or_int8l16((vector_typename(int8,16)*)(vec1),(vector_typename(int8,16)*)(vec2),							\
			(vector_typename(int8,16)*)(results));																										\
		vector_primitive_or_int8l16((((vector_typename(int8,16)*)(vec1)) + 1),(((vector_typename(int8,16)*)(vec2)) + 1),		\
			(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint8l32_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint8l16((vector_typename(uint8,16)*)(vec1),(vector_typename(uint8,16)*)(vec2),						\
			(vector_typename(uint8,16)*)(results));																									\
		vector_primitive_or_uint8l16((((vector_typename(uint8,16)*)(vec1)) + 1),(((vector_typename(uint8,16)*)(vec2)) + 1),	\
			(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int16l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_int16l8((vector_typename(int16,8)*)(vec1),(vector_typename(int16,8)*)(vec2),							\
			(vector_typename(int16,8)*)(results));																										\
		vector_primitive_or_int16l8((((vector_typename(int16,8)*)(vec1)) + 1),(((vector_typename(int16,8)*)(vec2)) + 1),		\
			(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint16l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint16l8((vector_typename(uint16,8)*)(vec1),(vector_typename(uint16,8)*)(vec2),						\
			(vector_typename(uint16,8)*)(results));																									\
		vector_primitive_or_uint16l8((((vector_typename(uint16,8)*)(vec1)) + 1),(((vector_typename(uint16,8)*)(vec2)) + 1),	\
			(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int32l8_macro(vec1,vec2,results)																					\
	{																																								\
		vector_primitive_or_int32l4((vector_typename(int32,4)*)(vec1),(vector_typename(int32,4)*)(vec2),							\
			(vector_typename(int32,4)*)(results));																										\
		vector_primitive_or_int32l4((((vector_typename(int32,4)*)(vec1)) + 1),(((vector_typename(int32,4)*)(vec2)) + 1),		\
			(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint32l8_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint32l4((vector_typename(uint32,4)*)(vec1),(vector_typename(uint32,4)*)(vec2),						\
			(vector_typename(uint32,4)*)(results));																									\
		vector_primitive_or_uint32l4((((vector_typename(uint32,4)*)(vec1)) + 1),(((vector_typename(uint32,4)*)(vec2)) + 1),	\
			(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int64l4_macro(vec1,vec2,results)																					\
	{																																								\
		vector_primitive_or_int64l2((vector_typename(int64,2)*)(vec1),(vector_typename(int64,2)*)(vec2),							\
			(vector_typename(int64,2)*)(results));																										\
		vector_primitive_or_int64l2((((vector_typename(int64,2)*)(vec1)) + 1),(((vector_typename(int64,2)*)(vec2)) + 1),		\
			(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint64l4_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_or_uint64l2((vector_typename(uint64,2)*)(vec1),(vector_typename(uint64,2)*)(vec2),						\
			(vector_typename(uint64,2)*)(results));																									\
		vector_primitive_or_uint64l2((((vector_typename(uint64,2)*)(vec1)) + 1),(((vector_typename(uint64,2)*)(vec2)) + 1),	\
			(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int8l32(vec1,vec2,results)		vector_primitive_or_int8l32_macro(vec1,vec2,results)
#	define vector_primitive_or_uint8l32(vec1,vec2,results)	vector_primitive_or_uint8l32_macro(vec1,vec2,results)
#	define vector_primitive_or_int16l16(vec1,vec2,results)	vector_primitive_or_int16l16_macro(vec1,vec2,results)
#	define vector_primitive_or_uint16l16(vec1,vec2,results)	vector_primitive_or_uint16l16_macro(vec1,vec2,results)
#	define vector_primitive_or_int32l8(vec1,vec2,results)		vector_primitive_or_int32l8_macro(vec1,vec2,results)
#	define vector_primitive_or_uint32l8(vec1,vec2,results)	vector_primitive_or_uint32l8_macro(vec1,vec2,results)
#	define vector_primitive_or_int64l4(vec1,vec2,results)		vector_primitive_or_int64l4_macro(vec1,vec2,results)
#	define vector_primitive_or_uint64l4(vec1,vec2,results)	vector_primitive_or_uint64l4_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_OR_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_512BIT_INSTRUCTIONS__

#	define vector_primitive_or_int8l64_macro(vec1,vec2,results)																						\
	{																																									\
		vector_primitive_or_int8l32((vector_typename(int8,32)*)(vec1),(vector_typename(int8,32)*)(vec2),								\
			(vector_typename(int8,32)*)(results));																											\
		vector_primitive_or_int8l32((((vector_typename(int8,32)*)(vec1)) + 1),(((vector_typename(int8,32)*)(vec2)) + 1),			\
			(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint8l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint8l32((vector_typename(uint8,32)*)(vec1),(vector_typename(uint8,32)*)(vec2),							\
			(vector_typename(uint8,32)*)(results));																										\
		vector_primitive_or_uint8l32((((vector_typename(uint8,32)*)(vec1)) + 1),(((vector_typename(uint8,32)*)(vec2)) + 1),		\
			(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int16l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int16l16((vector_typename(int16,16)*)(vec1),(vector_typename(int16,16)*)(vec2),							\
			(vector_typename(int16,16)*)(results));																										\
		vector_primitive_or_int16l16((((vector_typename(int16,16)*)(vec1)) + 1),(((vector_typename(int16,16)*)(vec2)) + 1),		\
			(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint16l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint16l16((vector_typename(uint16,16)*)(vec1),(vector_typename(uint16,16)*)(vec2),						\
			(vector_typename(uint16,16)*)(results));																										\
		vector_primitive_or_uint16l16((((vector_typename(uint16,16)*)(vec1)) + 1),(((vector_typename(uint16,16)*)(vec2)) + 1),	\
			(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int32l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int32l8((vector_typename(int32,8)*)(vec1),(vector_typename(int32,8)*)(vec2),								\
			(vector_typename(int32,8)*)(results));																											\
		vector_primitive_or_int32l8((((vector_typename(int32,8)*)(vec1)) + 1),(((vector_typename(int32,8)*)(vec2)) + 1),			\
			(((vector_typename(int32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint32l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint32l8((vector_typename(uint32,8)*)(vec1),(vector_typename(uint32,8)*)(vec2),							\
			(vector_typename(uint32,8)*)(results));																										\
		vector_primitive_or_uint32l8((((vector_typename(uint32,8)*)(vec1)) + 1),(((vector_typename(uint32,8)*)(vec2)) + 1),		\
			(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int64l8_macro(vec1,vec2,results)																						\
	{																																									\
		vector_primitive_or_int64l4((vector_typename(int64,4)*)(vec1),(vector_typename(int64,4)*)(vec2),								\
			(vector_typename(int64,4)*)(results));																											\
		vector_primitive_or_int64l4((((vector_typename(int64,4)*)(vec1)) + 1),(((vector_typename(int64,4)*)(vec2)) + 1),			\
			(((vector_typename(int64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint64l8_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint64l4((vector_typename(uint64,4)*)(vec1),(vector_typename(uint64,4)*)(vec2),							\
			(vector_typename(uint64,4)*)(results));																										\
		vector_primitive_or_uint64l4((((vector_typename(uint64,4)*)(vec1)) + 1),(((vector_typename(uint64,4)*)(vec2)) + 1),		\
			(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int8l64(vec1,vec2,results)		vector_primitive_or_int8l64_macro(vec1,vec2,results)
#	define vector_primitive_or_uint8l64(vec1,vec2,results)	vector_primitive_or_uint8l64_macro(vec1,vec2,results)
#	define vector_primitive_or_int16l32(vec1,vec2,results)	vector_primitive_or_int16l32_macro(vec1,vec2,results)
#	define vector_primitive_or_uint16l32(vec1,vec2,results)	vector_primitive_or_uint16l32_macro(vec1,vec2,results)
#	define vector_primitive_or_int32l16(vec1,vec2,results)	vector_primitive_or_int32l16_macro(vec1,vec2,results)
#	define vector_primitive_or_uint32l16(vec1,vec2,results)	vector_primitive_or_uint32l16_macro(vec1,vec2,results)
#	define vector_primitive_or_int64l8(vec1,vec2,results)		vector_primitive_or_int64l8_macro(vec1,vec2,results)
#	define vector_primitive_or_uint64l8(vec1,vec2,results)	vector_primitive_or_uint64l8_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_OR_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_1024BIT_INSTRUCTIONS__

#	define vector_primitive_or_int8l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int8l64((vector_typename(int8,64)*)(vec1),(vector_typename(int8,64)*)(vec2),								\
			(vector_typename(int8,64)*)(results));																											\
		vector_primitive_or_int8l64((((vector_typename(int8,64)*)(vec1)) + 1),(((vector_typename(int8,64)*)(vec2)) + 1),			\
			(((vector_typename(int8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint8l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint8l64((vector_typename(uint8,64)*)(vec1),(vector_typename(uint8,64)*)(vec2),							\
			(vector_typename(uint8,64)*)(results));																										\
		vector_primitive_or_uint8l64((((vector_typename(uint8,64)*)(vec1)) + 1),(((vector_typename(uint8,64)*)(vec2)) + 1),		\
			(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int16l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int16l32((vector_typename(int16,32)*)(vec1),(vector_typename(int16,32)*)(vec2),							\
			(vector_typename(int16,32)*)(results));																										\
		vector_primitive_or_int16l32((((vector_typename(int16,32)*)(vec1)) + 1),(((vector_typename(int16,32)*)(vec2)) + 1),		\
			(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint16l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint16l32((vector_typename(uint16,32)*)(vec1),(vector_typename(uint16,32)*)(vec2),						\
			(vector_typename(uint16,32)*)(results));																										\
		vector_primitive_or_uint16l32((((vector_typename(uint16,32)*)(vec1)) + 1),(((vector_typename(uint16,32)*)(vec2)) + 1),	\
			(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int32l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int32l16((vector_typename(int32,16)*)(vec1),(vector_typename(int32,16)*)(vec2),							\
			(vector_typename(int32,16)*)(results));																										\
		vector_primitive_or_int32l16((((vector_typename(int32,16)*)(vec1)) + 1),(((vector_typename(int32,16)*)(vec2)) + 1),		\
			(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint32l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint32l16((vector_typename(uint32,16)*)(vec1),(vector_typename(uint32,16)*)(vec2),						\
			(vector_typename(uint32,16)*)(results));																										\
		vector_primitive_or_uint32l16((((vector_typename(uint32,16)*)(vec1)) + 1),(((vector_typename(uint32,16)*)(vec2)) + 1),	\
			(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int64l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int64l8((vector_typename(int64,8)*)(vec1),(vector_typename(int64,8)*)(vec2),								\
			(vector_typename(int64,8)*)(results));																											\
		vector_primitive_or_int64l8((((vector_typename(int64,8)*)(vec1)) + 1),(((vector_typename(int64,8)*)(vec2)) + 1),			\
			(((vector_typename(int64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint64l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint64l8((vector_typename(uint64,8)*)(vec1),(vector_typename(uint64,8)*)(vec2),							\
			(vector_typename(uint64,8)*)(results));																										\
		vector_primitive_or_uint64l8((((vector_typename(uint64,8)*)(vec1)) + 1),(((vector_typename(uint64,8)*)(vec2)) + 1),		\
			(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int8l128(vec1,vec2,results)	vector_primitive_or_int8l128_macro(vec1,vec2,results)
#	define vector_primitive_or_uint8l128(vec1,vec2,results)	vector_primitive_or_uint8l128_macro(vec1,vec2,results)
#	define vector_primitive_or_int16l64(vec1,vec2,results)	vector_primitive_or_int16l64_macro(vec1,vec2,results)
#	define vector_primitive_or_uint16l64(vec1,vec2,results)	vector_primitive_or_uint16l64_macro(vec1,vec2,results)
#	define vector_primitive_or_int32l32(vec1,vec2,results)	vector_primitive_or_int32l32_macro(vec1,vec2,results)
#	define vector_primitive_or_uint32l32(vec1,vec2,results)	vector_primitive_or_uint32l32_macro(vec1,vec2,results)
#	define vector_primitive_or_int64l16(vec1,vec2,results)	vector_primitive_or_int64l16_macro(vec1,vec2,results)
#	define vector_primitive_or_uint64l16(vec1,vec2,results)	vector_primitive_or_uint64l16_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_OR_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_2048BIT_INSTRUCTIONS__

#	define vector_primitive_or_int8l256_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int8l128((vector_typename(int8,128)*)(vec1),(vector_typename(int8,128)*)(vec2),							\
			(vector_typename(int8,128)*)(results));																										\
		vector_primitive_or_int8l128((((vector_typename(int8,128)*)(vec1)) + 1),(((vector_typename(int8,128)*)(vec2)) + 1),		\
			(((vector_typename(int8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint8l256_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint8l128((vector_typename(uint8,128)*)(vec1),(vector_typename(uint8,128)*)(vec2),						\
			(vector_typename(uint8,128)*)(results));																										\
		vector_primitive_or_uint8l128((((vector_typename(uint8,128)*)(vec1)) + 1),(((vector_typename(uint8,128)*)(vec2)) + 1),	\
			(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int16l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int16l64((vector_typename(int16,64)*)(vec1),(vector_typename(int16,64)*)(vec2),							\
			(vector_typename(int16,64)*)(results));																										\
		vector_primitive_or_int16l64((((vector_typename(int16,64)*)(vec1)) + 1),(((vector_typename(int16,64)*)(vec2)) + 1),		\
			(((vector_typename(int16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint16l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint16l64((vector_typename(uint16,64)*)(vec1),(vector_typename(uint16,64)*)(vec2),						\
			(vector_typename(uint16,64)*)(results));																										\
		vector_primitive_or_uint16l64((((vector_typename(uint16,64)*)(vec1)) + 1),(((vector_typename(uint16,64)*)(vec2)) + 1),	\
			(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int32l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int32l32((vector_typename(int32,32)*)(vec1),(vector_typename(int32,32)*)(vec2),							\
			(vector_typename(int32,32)*)(results));																										\
		vector_primitive_or_int32l32((((vector_typename(int32,32)*)(vec1)) + 1),(((vector_typename(int32,32)*)(vec2)) + 1),		\
			(((vector_typename(int32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint32l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint32l32((vector_typename(uint32,32)*)(vec1),(vector_typename(uint32,32)*)(vec2),						\
			(vector_typename(uint32,32)*)(results));																										\
		vector_primitive_or_uint32l32((((vector_typename(uint32,32)*)(vec1)) + 1),(((vector_typename(uint32,32)*)(vec2)) + 1),	\
			(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int64l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_int64l16((vector_typename(int64,16)*)vec1,(vector_typename(int64,16)*)(vec2),								\
			(vector_typename(int64,16)*)(results));																										\
		vector_primitive_or_int64l16((((vector_typename(int64,16)*)(vec1)) + 1),(((vector_typename(int64,16)*)(vec2)) + 1),		\
			(((vector_typename(int64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint64l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_or_uint64l16((vector_typename(uint64,16)*)(vec1),(vector_typename(uint64,16)*)(vec2),						\
			(vector_typename(uint64,16)*)(results));																										\
		vector_primitive_or_uint64l16((((vector_typename(uint64,16)*)(vec1)) + 1),(((vector_typename(uint64,16)*)(vec2)) + 1),	\
			(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int8l256(vec1,vec2,results)	vector_primitive_or_int8l256_macro(vec1,vec2,results)
#	define vector_primitive_or_uint8l256(vec1,vec2,results)	vector_primitive_or_uint8l256_macro(vec1,vec2,results)
#	define vector_primitive_or_int16l128(vec1,vec2,results)	vector_primitive_or_int16l128_macro(vec1,vec2,results)
#	define vector_primitive_or_uint16l128(vec1,vec2,results)	vector_primitive_or_uint16l128_macro(vec1,vec2,results)
#	define vector_primitive_or_int32l64(vec1,vec2,results)	vector_primitive_or_int32l64_macro(vec1,vec2,results)
#	define vector_primitive_or_uint32l64(vec1,vec2,results)	vector_primitive_or_uint32l64_macro(vec1,vec2,results)
#	define vector_primitive_or_int64l32(vec1,vec2,results)	vector_primitive_or_int64l32_macro(vec1,vec2,results)
#	define vector_primitive_or_uint64l32(vec1,vec2,results)	vector_primitive_or_uint64l32_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_OR_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_OR_4096BIT_INSTRUCTIONS__

#	define vector_primitive_or_int8l512_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_int8l256((vector_typename(int8,256)*)(vec1),(vector_typename(int8,256)*)(vec2),								\
			(vector_typename(int8,256)*)(results));																											\
		vector_primitive_or_int8l256((((vector_typename(int8,256)*)(vec1)) + 1),(((vector_typename(int8,256)*)(vec2)) + 1),			\
			(((vector_typename(int8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint8l512_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_uint8l256((vector_typename(uint8,256)*)(vec1),(vector_typename(uint8,256)*)(vec2),							\
			(vector_typename(uint8,256)*)(results));																											\
		vector_primitive_or_uint8l256((((vector_typename(uint8,256)*)(vec1)) + 1),(((vector_typename(uint8,256)*)(vec2)) + 1),		\
			(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int16l256_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_int16l128((vector_typename(int16,128)*)(vec1),(vector_typename(int16,128)*)(vec2),							\
			(vector_typename(int16,128)*)(results));																											\
		vector_primitive_or_int16l128((((vector_typename(int16,128)*)(vec1)) + 1),(((vector_typename(int16,128)*)(vec2)) + 1),		\
			(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint16l256_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_uint16l128((vector_typename(uint16,128)*)(vec1),(vector_typename(uint16,128)*)(vec2),						\
			(vector_typename(uint16,128)*)(results));																											\
		vector_primitive_or_uint16l128((((vector_typename(uint16,128)*)(vec1)) + 1),(((vector_typename(uint16,128)*)(vec2)) + 1),	\
			(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int32l128_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_int32l64((vector_typename(int32,64)*)(vec1),(vector_typename(int32,64)*)(vec2),								\
			(vector_typename(int32,64)*)(results));																											\
		vector_primitive_or_int32l64((((vector_typename(int32,64)*)(vec1)) + 1),(((vector_typename(int32,64)*)(vec2)) + 1),			\
			(((vector_typename(int32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint32l128_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_uint32l64((vector_typename(uint32,64)*)(vec1),(vector_typename(uint32,64)*)(vec2),							\
			(vector_typename(uint32,64)*)(results));																											\
		vector_primitive_or_uint32l64((((vector_typename(uint32,64)*)(vec1)) + 1),(((vector_typename(uint32,64)*)(vec2)) + 1),		\
			(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int64l64_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_int64l32((vector_typename(int64,32)*)(vec1),(vector_typename(int64,32)*)(vec2),								\
			(vector_typename(int64,32)*)(results));																											\
		vector_primitive_or_int64l32((((vector_typename(int64,32)*)(vec1)) + 1),(((vector_typename(int64,32)*)(vec2)) + 1),			\
			(((vector_typename(int64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_uint64l64_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_or_uint64l32((vector_typename(uint64,32)*)(vec1),(vector_typename(uint64,32)*)(vec2),							\
			(vector_typename(uint64,32)*)(results));																											\
		vector_primitive_or_uint64l32((((vector_typename(uint64,32)*)(vec1)) + 1),(((vector_typename(uint64,32)*)(vec2)) + 1),		\
			(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_or_int8l512(vec1,vec2,results)	vector_primitive_or_int8l512_macro(vec1,vec2,results)
#	define vector_primitive_or_uint8l512(vec1,vec2,results)	vector_primitive_or_uint8l512_macro(vec1,vec2,results)
#	define vector_primitive_or_int16l256(vec1,vec2,results)	vector_primitive_or_int16l256_macro(vec1,vec2,results)
#	define vector_primitive_or_uint16l256(vec1,vec2,results)	vector_primitive_or_uint16l256_macro(vec1,vec2,results)
#	define vector_primitive_or_int32l128(vec1,vec2,results)	vector_primitive_or_int32l128_macro(vec1,vec2,results)
#	define vector_primitive_or_uint32l128(vec1,vec2,results)	vector_primitive_or_uint32l128_macro(vec1,vec2,results)
#	define vector_primitive_or_int64l64(vec1,vec2,results)	vector_primitive_or_int64l64_macro(vec1,vec2,results)
#	define vector_primitive_or_uint64l64(vec1,vec2,results)	vector_primitive_or_uint64l64_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_OR_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_or_charl2			vector_primitive_or_int8l2
#define vector_primitive_or_ucharl2			vector_primitive_or_uint8l2
#define vector_primitive_or_shortl2			vector_primitive_or_int16l2
#define vector_primitive_or_ushortl2		vector_primitive_or_uint16l2
#define vector_primitive_or_intl2			vector_primitive_or_int32l2
#define vector_primitive_or_uintl2			vector_primitive_or_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_or_longl2		vector_primitive_or_int64l2
#	define vector_primitive_or_ulongl2		vector_primitive_or_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl2		vector_primitive_or_int32l2
#	define vector_primitive_or_ulongl2		vector_primitive_or_uint32l2
#endif

#define vector_primitive_or_charl4			vector_primitive_or_int8l4
#define vector_primitive_or_ucharl4			vector_primitive_or_uint8l4
#define vector_primitive_or_shortl4			vector_primitive_or_int16l4
#define vector_primitive_or_ushortl4		vector_primitive_or_uint16l4
#define vector_primitive_or_intl4			vector_primitive_or_int32l4
#define vector_primitive_or_uintl4			vector_primitive_or_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_or_longl4		vector_primitive_or_int64l4
#	define vector_primitive_or_ulongl4		vector_primitive_or_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl4		vector_primitive_or_int32l4
#	define vector_primitive_or_ulongl4		vector_primitive_or_uint32l4
#endif

#define vector_primitive_or_charl8			vector_primitive_or_int8l8
#define vector_primitive_or_ucharl8			vector_primitive_or_uint8l8
#define vector_primitive_or_shortl8			vector_primitive_or_int16l8
#define vector_primitive_or_ushortl8		vector_primitive_or_uint16l8
#define vector_primitive_or_intl8			vector_primitive_or_int32l8
#define vector_primitive_or_uintl8			vector_primitive_or_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_or_longl8		vector_primitive_or_int64l8
#	define vector_primitive_or_ulongl8		vector_primitive_or_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl8		vector_primitive_or_int32l8
#	define vector_primitive_or_ulongl8		vector_primitive_or_uint32l8
#endif

#define vector_primitive_or_charl16			vector_primitive_or_int8l16
#define vector_primitive_or_ucharl16		vector_primitive_or_uint8l16
#define vector_primitive_or_shortl16		vector_primitive_or_int16l16
#define vector_primitive_or_ushortl16		vector_primitive_or_uint16l16
#define vector_primitive_or_intl16			vector_primitive_or_int32l16
#define vector_primitive_or_uintl16			vector_primitive_or_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_or_longl16		vector_primitive_or_int64l16
#	define vector_primitive_or_ulongl16		vector_primitive_or_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl16		vector_primitive_or_int32l16
#	define vector_primitive_or_ulongl16		vector_primitive_or_uint32l16
#endif

#define vector_primitive_or_charl32			vector_primitive_or_int8l32
#define vector_primitive_or_ucharl32		vector_primitive_or_uint8l32
#define vector_primitive_or_shortl32		vector_primitive_or_int16l32
#define vector_primitive_or_ushortl32		vector_primitive_or_uint16l32
#define vector_primitive_or_intl32			vector_primitive_or_int32l32
#define vector_primitive_or_uintl32			vector_primitive_or_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_or_longl32		vector_primitive_or_int64l32
#	define vector_primitive_or_ulongl32	vector_primitive_or_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl32		vector_primitive_or_int32l32
#	define vector_primitive_or_ulongl32	vector_primitive_or_uint32l32
#endif

#define vector_primitive_or_charl64			vector_primitive_or_int8l64
#define vector_primitive_or_ucharl64		vector_primitive_or_uint8l64
#define vector_primitive_or_shortl64		vector_primitive_or_int16l64
#define vector_primitive_or_ushortl64		vector_primitive_or_uint16l64
#define vector_primitive_or_intl64			vector_primitive_or_int32l64
#define vector_primitive_or_uintl64			vector_primitive_or_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_or_longl64		vector_primitive_or_int64l64
#	define vector_primitive_or_ulongl64		vector_primitive_or_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl64		vector_primitive_or_int32l64
#	define vector_primitive_or_ulongl64		vector_primitive_or_uint32l64
#endif

#define vector_primitive_or_charl128		vector_primitive_or_int8l128
#define vector_primitive_or_ucharl128		vector_primitive_or_uint8l128
#define vector_primitive_or_shortl128		vector_primitive_or_int16l128
#define vector_primitive_or_ushortl128		vector_primitive_or_uint16l128
#define vector_primitive_or_intl128			vector_primitive_or_int32l128
#define vector_primitive_or_uintl128		vector_primitive_or_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_or_longl128		vector_primitive_or_int32l128
#	define vector_primitive_or_ulongl128	vector_primitive_or_uint32l128
#endif

#define vector_primitive_or_charl256		vector_primitive_or_int8l256
#define vector_primitive_or_ucharl256		vector_primitive_or_uint8l256
#define vector_primitive_or_shortl256		vector_primitive_or_int16l256
#define vector_primitive_or_ushortl256		vector_primitive_or_uint16l256

#define vector_primitive_or_charl64			vector_primitive_or_int8l64
#define vector_primitive_or_ucharl64		vector_primitive_or_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define orv_s8l2		vector_primitive_or_int8l2
#define orv_s16l2		vector_primitive_or_int16l2
#define orv_s32l2		vector_primitive_or_int32l2
#define orv_s8l4		vector_primitive_or_int8l4
#define orv_s16l4		vector_primitive_or_int16l4
#define orv_s8l8		vector_primitive_or_int8l8
#define orv_u8l2		vector_primitive_or_uint8l2
#define orv_u16l2		vector_primitive_or_uint16l2
#define orv_u32l2		vector_primitive_or_uint32l2
#define orv_u8l4		vector_primitive_or_uint8l4
#define orv_u16l4		vector_primitive_or_uint16l4
#define orv_u8l8		vector_primitive_or_uint8l8

#define orv_s8l16		vector_primitive_or_int8l16
#define orv_s16l8		vector_primitive_or_int16l8
#define orv_s32l4		vector_primitive_or_int32l4
#define orv_s64l2		vector_primitive_or_int64l2
#define orv_u8l16		vector_primitive_or_uint8l16
#define orv_u16l8		vector_primitive_or_uint16l8
#define orv_u32l4		vector_primitive_or_uint32l4
#define orv_u64l2		vector_primitive_or_uint64l2

#define orv_s8l32		vector_primitive_or_int8l32
#define orv_u8l32		vector_primitive_or_uint8l32
#define orv_s16l16	vector_primitive_or_int16l16
#define orv_u16l16	vector_primitive_or_uint16l16
#define orv_s32l8		vector_primitive_or_int32l8
#define orv_u32l8		vector_primitive_or_uint32l8
#define orv_s64l4		vector_primitive_or_int64l4
#define orv_u64l4		vector_primitive_or_uint64l4

#define orv_s8l64		vector_primitive_or_int8l64
#define orv_u8l64		vector_primitive_or_uint8l64
#define orv_s16l32	vector_primitive_or_int16l32
#define orv_u16l32	vector_primitive_or_uint16l32
#define orv_s32l16	vector_primitive_or_int32l16
#define orv_u32l16	vector_primitive_or_uint32l16
#define orv_s64l8		vector_primitive_or_int64l8
#define orv_u64l8		vector_primitive_or_uint64l8

#define orv_s8l128	vector_primitive_or_int8l128
#define orv_u8l128	vector_primitive_or_uint8l128
#define orv_s16l64	vector_primitive_or_int16l64
#define orv_u16l64	vector_primitive_or_uint16l64
#define orv_s32l32	vector_primitive_or_int32l32
#define orv_u32l32	vector_primitive_or_uint32l32
#define orv_s64l16	vector_primitive_or_int64l16
#define orv_u64l16	vector_primitive_or_uint64l16

#define orv_s8l256	vector_primitive_or_int8l256
#define orv_u8l256	vector_primitive_or_uint8l256
#define orv_s16l128	vector_primitive_or_int16l128
#define orv_u16l128	vector_primitive_or_uint16l128
#define orv_s32l64	vector_primitive_or_int32l64
#define orv_u32l64	vector_primitive_or_uint32l64
#define orv_s64l32	vector_primitive_or_int64l32
#define orv_u64l32	vector_primitive_or_uint64l32

#define orv_s8l512	vector_primitive_or_int8l512
#define orv_u8l512	vector_primitive_or_uint8l512
#define orv_s16l256	vector_primitive_or_int16l256
#define orv_u16l256	vector_primitive_or_uint16l256
#define orv_s32l128	vector_primitive_or_int32l128
#define orv_u32l128	vector_primitive_or_uint32l128
#define orv_s64l64	vector_primitive_or_int64l64
#define orv_u64l64	vector_primitive_or_uint64l64

#define orv_charl2			vector_primitive_or_charl2
#define orv_ucharl2			vector_primitive_or_ucharl2
#define orv_shortl2			vector_primitive_or_shortl2
#define orv_ushortl2			vector_primitive_or_ushortl2
#define orv_intl2				vector_primitive_or_intl2
#define orv_uintl2			vector_primitive_or_uintl2
#define orv_longl2			vector_primitive_or_longl2
#define orv_ulongl2			vector_primitive_or_ulongl2
#define orv_longlongl2		vector_primitive_or_longlongl2
#define orv_ulonglongl2		vector_primitive_or_ulonglongl2

#define orv_charl4			vector_primitive_or_charl4
#define orv_ucharl4			vector_primitive_or_ucharl4
#define orv_shortl4			vector_primitive_or_shortl4
#define orv_ushortl4			vector_primitive_or_ushortl4
#define orv_intl4				vector_primitive_or_intl4
#define orv_uintl4			vector_primitive_or_uintl4
#define orv_longl4			vector_primitive_or_longl4
#define orv_ulongl4			vector_primitive_or_ulongl4
#define orv_longlongl4		vector_primitive_or_longlongl4
#define orv_ulonglongl4		vector_primitive_or_ulonglongl4

#define orv_charl8			vector_primitive_or_charl8
#define orv_ucharl8			vector_primitive_or_ucharl8
#define orv_shortl8			vector_primitive_or_shortl8
#define orv_ushortl8			vector_primitive_or_ushortl8
#define orv_intl8				vector_primitive_or_intl8
#define orv_uintl8			vector_primitive_or_uintl8
#define orv_longl8			vector_primitive_or_longl8
#define orv_ulongl8			vector_primitive_or_ulongl8
#define orv_longlongl8		vector_primitive_or_longlongl8
#define orv_ulonglongl8		vector_primitive_or_ulonglongl8

#define orv_charl16			vector_primitive_or_charl16
#define orv_ucharl16			vector_primitive_or_ucharl16
#define orv_shortl16			vector_primitive_or_shortl16
#define orv_ushortl16		vector_primitive_or_ushortl16
#define orv_intl16			vector_primitive_or_intl16
#define orv_uintl16			vector_primitive_or_uintl16
#define orv_longl16			vector_primitive_or_longl16
#define orv_ulongl16			vector_primitive_or_ulongl16
#define orv_longlongl16		vector_primitive_or_longlongl16
#define orv_ulonglongl16	vector_primitive_or_ulonglongl16

#define orv_charl32			vector_primitive_or_charl32
#define orv_ucharl32			vector_primitive_or_ucharl32
#define orv_shortl32			vector_primitive_or_shortl32
#define orv_ushortl32		vector_primitive_or_ushortl32
#define orv_intl32			vector_primitive_or_intl32
#define orv_uintl32			vector_primitive_or_uintl32
#define orv_longl32			vector_primitive_or_longl32
#define orv_ulongl32			vector_primitive_or_ulongl32
#define orv_longlongl32		vector_primitive_or_longlongl32
#define orv_ulonglongl32	vector_primitive_or_ulonglongl32

#define orv_charl64			vector_primitive_or_charl64
#define orv_ucharl64			vector_primitive_or_ucharl64
#define orv_shortl64			vector_primitive_or_shortl64
#define orv_ushortl64		vector_primitive_or_ushortl64
#define orv_intl64			vector_primitive_or_intl64
#define orv_uintl64			vector_primitive_or_uintl64
#define orv_longl64			vector_primitive_or_longl64
#define orv_ulongl64			vector_primitive_or_ulongl64
#define orv_longlongl64		vector_primitive_or_longlongl64
#define orv_ulonglongl64	vector_primitive_or_ulonglongl64

#define orv_charl128			vector_primitive_or_charl128
#define orv_ucharl128		vector_primitive_or_ucharl128
#define orv_shortl128		vector_primitive_or_shortl128
#define orv_ushortl128		vector_primitive_or_ushortl128
#define orv_intl128			vector_primitive_or_intl128
#define orv_uintl128			vector_primitive_or_uintl128
#define orv_longl128			vector_primitive_or_longl128
#define orv_ulongl128		vector_primitive_or_ulongl128

#define orv_charl256			vector_primitive_or_charl256
#define orv_ucharl256		vector_primitive_or_ucharl256
#define orv_shortl256		vector_primitive_or_shortl256
#define orv_ushortl256		vector_primitive_or_ushortl256

#define orv_charl512			vector_primitive_or_charl512
#define orv_ucharl512		vector_primitive_or_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : orvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized bitwise OR function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vec1, @vec2 - The two vectors to OR.
 * Return        : @results     - The vector to hold the results of the @vec1 OR @vec2 operation.
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl8(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl8(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl4(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl4(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl2(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl2(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl16(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl16(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl8(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl8(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl4(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl4(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl32(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl32(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl16(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl16(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl8(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl8(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl64(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl64(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl32(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl32(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl16(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl16(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl128(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl128(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl64(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl64(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl32(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl32(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl256(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl256(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl128(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl128(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl64(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl64(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
orvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ orv_charl512(vec1, vec2, results); }

static inline void
orvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ orv_ucharl512(vec1, vec2, results); }

static inline void
orvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ orv_shortl256(vec1, vec2, results); }

static inline void
orvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ orv_ushortl256(vec1, vec2, results); }

static inline void
orvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ orv_intl128(vec1, vec2, results); }

static inline void
orvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ orv_uintl128(vec1, vec2, results); }

#endif

static inline void
orvl (const vector_typeof(long)* vec1, const vector_typeof(long)* vec2, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_or_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	orv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	orv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	orv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	orv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	orv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	orv_longl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	orv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	orv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	orv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	orv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	orv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	orv_longl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	orv_longl128(vec1, vec2, results);
#	endif
#endif
}

static inline void
orvul (const vector_typeof(ulong)* vec1, const vector_typeof(ulong)* vec2, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_or_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	orv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	orv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	orv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	orv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	orv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	orv_ulongl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	orv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	orv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	orv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	orv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	orv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	orv_ulongl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	orv_ulongl128(vec1, vec2, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_OR_H__ */
