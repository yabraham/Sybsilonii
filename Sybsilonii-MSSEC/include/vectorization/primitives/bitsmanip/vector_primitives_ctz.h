
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_ctz.h                                                         **
 **  Description: Vector ctz (x,y) primitives.                                                    **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_CTZ_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_CTZ_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_CTZ_64BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int8,2) (a,b)
#	define vector_primitive_ctz_int16l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int16,2) (a,b)
#	define vector_primitive_ctz_int32l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int32,2) (a,b)
#	define vector_primitive_ctz_int8l4(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int8,4) (a,b)
#	define vector_primitive_ctz_int16l4(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int16,4) (a,b)
#	define vector_primitive_ctz_int8l8(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int8,8) (a,b)
#	define vector_primitive_ctz_uint8l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,2) (a,b)
#	define vector_primitive_ctz_uint16l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,2) (a,b)
#	define vector_primitive_ctz_uint32l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint32,2) (a,b)
#	define vector_primitive_ctz_uint8l4(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,4) (a,b)
#	define vector_primitive_ctz_uint16l4(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,4) (a,b)
#	define vector_primitive_ctz_uint8l8(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_64BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int8,2) (a,b)
#	define vector_primitive_ctz_int16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int16,2) (a,b)
#	define vector_primitive_ctz_int32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int32,2) (a,b)
#	define vector_primitive_ctz_int8l4(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int8,4) (a,b)
#	define vector_primitive_ctz_int16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int16,4) (a,b)
#	define vector_primitive_ctz_int8l8(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int8,8) (a,b)
#	define vector_primitive_ctz_uint8l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,2) (a,b)
#	define vector_primitive_ctz_uint16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,2) (a,b)
#	define vector_primitive_ctz_uint32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint32,2) (a,b)
#	define vector_primitive_ctz_uint8l4(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,4) (a,b)
#	define vector_primitive_ctz_uint16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,4) (a,b)
#	define vector_primitive_ctz_uint8l8(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CTZ_128BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l16(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int8,16) (a,b)
#	define vector_primitive_ctz_int16l8(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int16,8) (a,b)
#	define vector_primitive_ctz_int32l4(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int32,4) (a,b)
#	define vector_primitive_ctz_int64l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int64,2) (a,b)
#	define vector_primitive_ctz_uint8l16(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,16) (a,b)
#	define vector_primitive_ctz_uint16l8(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,8) (a,b)
#	define vector_primitive_ctz_uint32l4(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint32,4) (a,b)
#	define vector_primitive_ctz_uint64l2(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_128BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int8,16) (a,b)
#	define vector_primitive_ctz_int16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int16,8) (a,b)
#	define vector_primitive_ctz_int32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int32,4) (a,b)
#	define vector_primitive_ctz_int64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int64,2) (a,b)
#	define vector_primitive_ctz_uint8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,16) (a,b)
#	define vector_primitive_ctz_uint16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,8) (a,b)
#	define vector_primitive_ctz_uint32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint32,4) (a,b)
#	define vector_primitive_ctz_uint64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CTZ_256BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l32(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int8,32) (a,b)
#	define vector_primitive_ctz_int16l16(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int16,16) (a,b)
#	define vector_primitive_ctz_int32l8(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int32,8) (a,b)
#	define vector_primitive_ctz_int64l4(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int64,4) (a,b)
#	define vector_primitive_ctz_uint8l32(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,uint8,32) (a,b)
#	define vector_primitive_ctz_uint16l16(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,16) (a,b)
#	define vector_primitive_ctz_uint32l8(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,uint32,8) (a,b)
#	define vector_primitive_ctz_uint64l4(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_256BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l32(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int8,32) (a,b)
#	define vector_primitive_ctz_int16l16(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int16,16) (a,b)
#	define vector_primitive_ctz_int32l8(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int32,8) (a,b)
#	define vector_primitive_ctz_int64l4(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int64,4) (a,b)
#	define vector_primitive_ctz_uint8l32(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,uint8,32) (a,b)
#	define vector_primitive_ctz_uint16l16(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,16) (a,b)
#	define vector_primitive_ctz_uint32l8(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,uint32,8) (a,b)
#	define vector_primitive_ctz_uint64l4(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CTZ_512BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l64(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int8,64) (a,b)
#	define vector_primitive_ctz_int16l32(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int16,32) (a,b)
#	define vector_primitive_ctz_int32l16(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int32,16) (a,b)
#	define vector_primitive_ctz_int64l8(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int64,8) (a,b)
#	define vector_primitive_ctz_uint8l64(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,uint8,64) (a,b)
#	define vector_primitive_ctz_uint16l32(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,32) (a,b)
#	define vector_primitive_ctz_uint32l16(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint32,16) (a,b)
#	define vector_primitive_ctz_uint64l8(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_512BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l64(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int8,64) (a,b)
#	define vector_primitive_ctz_int16l32(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int16,32) (a,b)
#	define vector_primitive_ctz_int32l16(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int32,16) (a,b)
#	define vector_primitive_ctz_int64l8(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int64,8) (a,b)
#	define vector_primitive_ctz_uint8l64(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,uint8,64) (a,b)
#	define vector_primitive_ctz_uint16l32(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,32) (a,b)
#	define vector_primitive_ctz_uint32l16(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint32,16) (a,b)
#	define vector_primitive_ctz_uint64l8(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_512BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CTZ_1024BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l128(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int8,128) (a,b)
#	define vector_primitive_ctz_int16l64(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int16,64) (a,b)
#	define vector_primitive_ctz_int32l32(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int32,32) (a,b)
#	define vector_primitive_ctz_int64l16(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int64,16) (a,b)
#	define vector_primitive_ctz_uint8l128(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,128) (a,b)
#	define vector_primitive_ctz_uint16l64(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,64) (a,b)
#	define vector_primitive_ctz_uint32l32(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint32,32) (a,b)
#	define vector_primitive_ctz_uint64l16(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_1024BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l128(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int8,128) (a,b)
#	define vector_primitive_ctz_int16l64(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int16,64) (a,b)
#	define vector_primitive_ctz_int32l32(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int32,32) (a,b)
#	define vector_primitive_ctz_int64l16(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int64,16) (a,b)
#	define vector_primitive_ctz_uint8l128(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,128) (a,b)
#	define vector_primitive_ctz_uint16l64(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,64) (a,b)
#	define vector_primitive_ctz_uint32l32(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint32,32) (a,b)
#	define vector_primitive_ctz_uint64l16(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_1024BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CTZ_2048BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l256(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int8,256) (a,b)
#	define vector_primitive_ctz_int16l128(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int16,128) (a,b)
#	define vector_primitive_ctz_int32l64(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int32,64) (a,b)
#	define vector_primitive_ctz_int64l32(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int64,32) (a,b)
#	define vector_primitive_ctz_uint8l256(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,256) (a,b)
#	define vector_primitive_ctz_uint16l128(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,128) (a,b)
#	define vector_primitive_ctz_uint32l64(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint32,64) (a,b)
#	define vector_primitive_ctz_uint64l32(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_2048BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l256(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int8,256) (a,b)
#	define vector_primitive_ctz_int16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int16,128) (a,b)
#	define vector_primitive_ctz_int32l64(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int32,64) (a,b)
#	define vector_primitive_ctz_int64l32(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int64,32) (a,b)
#	define vector_primitive_ctz_uint8l256(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,256) (a,b)
#	define vector_primitive_ctz_uint16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,128) (a,b)
#	define vector_primitive_ctz_uint32l64(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint32,64) (a,b)
#	define vector_primitive_ctz_uint64l32(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_2048BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CTZ_4096BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l512(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int8,512) (a,b)
#	define vector_primitive_ctz_int16l256(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int16,256) (a,b)
#	define vector_primitive_ctz_int32l128(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,int32,128) (a,b)
#	define vector_primitive_ctz_int64l64(a,b)		__arch_vector_primitive_name(vector_primitive_ctz,int64,64) (a,b)
#	define vector_primitive_ctz_uint8l512(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint8,512) (a,b)
#	define vector_primitive_ctz_uint16l256(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint16,256) (a,b)
#	define vector_primitive_ctz_uint32l128(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint32,128) (a,b)
#	define vector_primitive_ctz_uint64l64(a,b)	__arch_vector_primitive_name(vector_primitive_ctz,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CTZ_4096BIT_INTRINSICS__)
#	define vector_primitive_ctz_int8l512(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int8,512) (a,b)
#	define vector_primitive_ctz_int16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int16,256) (a,b)
#	define vector_primitive_ctz_int32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,int32,128) (a,b)
#	define vector_primitive_ctz_int64l64(a,b)		__compiler_vector_primitive_name(vector_primitive_ctz,int64,64) (a,b)
#	define vector_primitive_ctz_uint8l512(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint8,512) (a,b)
#	define vector_primitive_ctz_uint16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint16,256) (a,b)
#	define vector_primitive_ctz_uint32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint32,128) (a,b)
#	define vector_primitive_ctz_uint64l64(a,b)	__compiler_vector_primitive_name(vector_primitive_ctz,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_CTZ_4096BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CTZ_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_ctz_l1(vector,results,func,offset,tag)					\
	(results)->tag[offset] = func((vector)->tag[offset])

#define vector_primitive_ctz_l2(vector,results,func,offset,tag)					\
	{																									\
		(results)->tag[offset] = func((vector)->tag[offset]);							\
		(results)->tag[(offset) + 1] = func((vector)->tag[(offset) + 1]);			\
	}

#define vector_primitive_ctz_l4(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l2(vector,results,func,offset,tag);						\
		vector_primitive_ctz_l2(vector,results,func,((offset) + 2),tag);			\
	}

#define vector_primitive_ctz_l8(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l4(vector,results,func,offset,tag);						\
		vector_primitive_ctz_l4(vector,results,func,((offset) + 4),tag);			\
	}

#define vector_primitive_ctz_l16(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l8(vector,results,func,offset,tag);						\
		vector_primitive_ctz_l8(vector,results,func,((offset) + 8),tag);			\
	}

#define vector_primitive_ctz_l32(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l16(vector,results,func,offset,tag);					\
		vector_primitive_ctz_l16(vector,results,func,((offset) + 16),tag);		\
	}

#define vector_primitive_ctz_l64(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l32(vector,results,func,offset,tag);					\
		vector_primitive_ctz_l32(vector,results,func,((offset) + 32),tag);		\
	}

#define vector_primitive_ctz_l128(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l64(vector,results,func,offset,tag);					\
		vector_primitive_ctz_l64(vector,results,func,((offset) + 64),tag);		\
	}

#define vector_primitive_ctz_l256(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l128(vector,results,func,offset,tag);					\
		vector_primitive_ctz_l128(vector,results,func,((offset) + 128),tag);		\
	}

#define vector_primitive_ctz_l512(vector,results,func,offset,tag)					\
	{																									\
		vector_primitive_ctz_l256(vector,results,func,offset,tag);					\
		vector_primitive_ctz_l256(vector,results,func,((offset) + 256),tag);		\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_64BIT_INSTRUCTIONS__
#	define vector_primitive_ctz_int8l2(vector,results)		vector_primitive_ctz_l2(vector,results,ctzi,0,i)
#	define vector_primitive_ctz_int16l2(vector,results)	vector_primitive_ctz_l2(vector,results,ctzi,0,i)
#	define vector_primitive_ctz_int32l2(vector,results)	vector_primitive_ctz_l2(vector,results,ctzl,0,i)
#	define vector_primitive_ctz_uint8l2(vector,results)	vector_primitive_ctz_l2(vector,results,ctzi,0,u)
#	define vector_primitive_ctz_uint16l2(vector,results)	vector_primitive_ctz_l2(vector,results,ctzi,0,u)
#	define vector_primitive_ctz_uint32l2(vector,results)	vector_primitive_ctz_l2(vector,results,ctzl,0,u)
#	define vector_primitive_ctz_int8l4(vector,results)		vector_primitive_ctz_l4(vector,results,ctzi,0,i)
#	define vector_primitive_ctz_int16l4(vector,results)	vector_primitive_ctz_l4(vector,results,ctzi,0,i)
#	define vector_primitive_ctz_uint8l4(vector,results)	vector_primitive_ctz_l4(vector,results,ctzi,0,u)
#	define vector_primitive_ctz_uint16l4(vector,results)	vector_primitive_ctz_l4(vector,results,ctzi,0,u)
#	define vector_primitive_ctz_int8l8(vector,results)		vector_primitive_ctz_l8(vector,results,ctzi,0,i)
#	define vector_primitive_ctz_uint8l8(vector,results)	vector_primitive_ctz_l8(vector,results,ctzi,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_CTZ_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_128BIT_INSTRUCTIONS__

#	define vector_primitive_ctz_int8l16_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int8l8((vector_typename(int8,8)*)(vector),(vector_typename(int8,8)*)(results));							\
		vector_primitive_ctz_int8l8((((vector_typename(int8,8)*)(vector)) + 1),(((vector_typename(int8,8)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint8l16_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_uint8l8((vector_typename(uint8,8)*)(vector),(vector_typename(uint8,8)*)(results));						\
		vector_primitive_ctz_uint8l8((((vector_typename(uint8,8)*)(vector)) + 1),(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int16l8_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int16l4((vector_typename(int16,4)*)(vector),(vector_typename(int16,4)*)(results));						\
		vector_primitive_ctz_int16l4((((vector_typename(int16,4)*)(vector)) + 1),(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint16l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint16l4((vector_typename(uint16,4)*)(vector),(vector_typename(uint16,4)*)(results));						\
		vector_primitive_ctz_uint16l4((((vector_typename(uint16,4)*)(vector)) + 1),(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int32l4_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int32l2((vector_typename(int32,2)*)(vector),(vector_typename(int32,2)*)(results));							\
		vector_primitive_ctz_int32l2((((vector_typename(int32,2)*)(vector)) + 1),(((vector_typename(int32,2)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint32l4_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint32l2((vector_typename(uint32,2)*)(vector),(vector_typename(uint32,2)*)(results));						\
		vector_primitive_ctz_uint32l2((((vector_typename(uint32,2)*)(vector)) + 1),(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int64l2_macro(vector,results)	vector_primitive_ctz_l2(vector,results,ctzll,0,i)
#	define vector_primitive_ctz_uint64l2_macro(vector,results)	vector_primitive_ctz_l2(vector,results,ctzll,0,u)

#	define vector_primitive_ctz_int8l16(vector,results)	vector_primitive_ctz_int8l16_macro(vector,results)
#	define vector_primitive_ctz_uint8l16(vector,results)	vector_primitive_ctz_uint8l16_macro(vector,results)
#	define vector_primitive_ctz_int16l8(vector,results)	vector_primitive_ctz_int16l8_macro(vector,results)
#	define vector_primitive_ctz_uint16l8(vector,results)	vector_primitive_ctz_uint16l8_macro(vector,results)
#	define vector_primitive_ctz_int32l4(vector,results)	vector_primitive_ctz_int32l4_macro(vector,results)
#	define vector_primitive_ctz_uint32l4(vector,results)	vector_primitive_ctz_uint32l4_macro(vector,results)
#	define vector_primitive_ctz_int64l2(vector,results)	vector_primitive_ctz_int64l2_macro(vector,results)
#	define vector_primitive_ctz_uint64l2(vector,results)	vector_primitive_ctz_uint64l2_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CTZ_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_256BIT_INSTRUCTIONS__

#	define vector_primitive_ctz_int8l32_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int8l16((vector_typename(int8,16)*)(vector),(vector_typename(int8,16)*)(results));						\
		vector_primitive_ctz_int8l16((((vector_typename(int8,16)*)(vector)) + 1),(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint8l32_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint8l16((vector_typename(uint8,16)*)(vector),(vector_typename(uint8,16)*)(results));						\
		vector_primitive_ctz_uint8l16((((vector_typename(uint8,16)*)(vector)) + 1),(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int16l16_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int16l8((vector_typename(int16,8)*)(vector),(vector_typename(int16,8)*)(results));						\
		vector_primitive_ctz_int16l8((((vector_typename(int16,8)*)(vector)) + 1),(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint16l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint16l8((vector_typename(uint16,8)*)(vector),(vector_typename(uint16,8)*)(results));						\
		vector_primitive_ctz_uint16l8((((vector_typename(uint16,8)*)(vector)) + 1),(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int32l8_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int32l4((vector_typename(int32,4)*)(vector),(vector_typename(int32,4)*)(results));						\
		vector_primitive_ctz_int32l4((((vector_typename(int32,4)*)(vector)) + 1),(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint32l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint32l4((vector_typename(uint32,4)*)(vector),(vector_typename(uint32,4)*)(results));						\
		vector_primitive_ctz_uint32l4((((vector_typename(uint32,4)*)(vector)) + 1),(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int64l4_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int64l2((vector_typename(int64,2)*)(vector),(vector_typename(int64,2)*)(results));						\
		vector_primitive_ctz_int64l2((((vector_typename(int64,2)*)(vector)) + 1),(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint64l4_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint64l2((vector_typename(uint64,2)*)(vector),(vector_typename(uint64,2)*)(results));						\
		vector_primitive_ctz_uint64l2((((vector_typename(uint64,2)*)(vector)) + 1),(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int8l32(vector,results)	vector_primitive_ctz_int8l32_macro(vector,results)
#	define vector_primitive_ctz_uint8l32(vector,results)	vector_primitive_ctz_uint8l32_macro(vector,results)
#	define vector_primitive_ctz_int16l16(vector,results)	vector_primitive_ctz_int16l16_macro(vector,results)
#	define vector_primitive_ctz_uint16l16(vector,results)	vector_primitive_ctz_uint16l16_macro(vector,results)
#	define vector_primitive_ctz_int32l8(vector,results)	vector_primitive_ctz_int32l8_macro(vector,results)
#	define vector_primitive_ctz_uint32l8(vector,results)	vector_primitive_ctz_uint32l8_macro(vector,results)
#	define vector_primitive_ctz_int64l4(vector,results)	vector_primitive_ctz_int64l4_macro(vector,results)
#	define vector_primitive_ctz_uint64l4(vector,results)	vector_primitive_ctz_uint64l4_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CTZ_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_512BIT_INSTRUCTIONS__

#	define vector_primitive_ctz_int8l64_macro(vector,results)																						\
	{																																									\
		vector_primitive_ctz_int8l32((vector_typename(int8,32)*)(vector),(vector_typename(int8,32)*)(results));						\
		vector_primitive_ctz_int8l32((((vector_typename(int8,32)*)(vector)) + 1),(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint8l64_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint8l32((vector_typename(uint8,32)*)(vector),(vector_typename(uint8,32)*)(results));						\
		vector_primitive_ctz_uint8l32((((vector_typename(uint8,32)*)(vector)) + 1),(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int16l32_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int16l16((vector_typename(int16,16)*)(vector),(vector_typename(int16,16)*)(results));						\
		vector_primitive_ctz_int16l16((((vector_typename(int16,16)*)(vector)) + 1),(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint16l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint16l16((vector_typename(uint16,16)*)(vector),(vector_typename(uint16,16)*)(results));						\
		vector_primitive_ctz_uint16l16((((vector_typename(uint16,16)*)(vector)) + 1),(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int32l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int32l8((vector_typename(int32,8)*)(vector),(vector_typename(int32,8)*)(results));							\
		vector_primitive_ctz_int32l8((((vector_typename(int32,8)*)(vector)) + 1),(((vector_typename(int32,8)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint32l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint32l8((vector_typename(uint32,8)*)(vector),(vector_typename(uint32,8)*)(results));						\
		vector_primitive_ctz_uint32l8((((vector_typename(uint32,8)*)(vector)) + 1),(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int64l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int64l4((vector_typename(int64,4)*)(vector),(vector_typename(int64,4)*)(results));							\
		vector_primitive_ctz_int64l4((((vector_typename(int64,4)*)(vector)) + 1),(((vector_typename(int64,4)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint64l8_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint64l4((vector_typename(uint64,4)*)(vector),(vector_typename(uint64,4)*)(results));						\
		vector_primitive_ctz_uint64l4((((vector_typename(uint64,4)*)(vector)) + 1),(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int8l64(vector,results)	vector_primitive_ctz_int8l64_macro(vector,results)
#	define vector_primitive_ctz_uint8l64(vector,results)	vector_primitive_ctz_uint8l64_macro(vector,results)
#	define vector_primitive_ctz_int16l32(vector,results)	vector_primitive_ctz_int16l32_macro(vector,results)
#	define vector_primitive_ctz_uint16l32(vector,results)	vector_primitive_ctz_uint16l32_macro(vector,results)
#	define vector_primitive_ctz_int32l16(vector,results)	vector_primitive_ctz_int32l16_macro(vector,results)
#	define vector_primitive_ctz_uint32l16(vector,results)	vector_primitive_ctz_uint32l16_macro(vector,results)
#	define vector_primitive_ctz_int64l8(vector,results)	vector_primitive_ctz_int64l8_macro(vector,results)
#	define vector_primitive_ctz_uint64l8(vector,results)	vector_primitive_ctz_uint64l8_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CTZ_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_1024BIT_INSTRUCTIONS__

#	define vector_primitive_ctz_int8l128_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int8l64((vector_typename(int8,64)*)(vector),(vector_typename(int8,64)*)(results));							\
		vector_primitive_ctz_int8l64((((vector_typename(int8,64)*)(vector)) + 1),(((vector_typename(int8,64)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint8l128_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint8l64((vector_typename(uint8,64)*)(vector),(vector_typename(uint8,64)*)(results));						\
		vector_primitive_ctz_uint8l64((((vector_typename(uint8,64)*)(vector)) + 1),(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int16l64_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int16l32((vector_typename(int16,32)*)(vector),(vector_typename(int16,32)*)(results));						\
		vector_primitive_ctz_int16l32((((vector_typename(int16,32)*)(vector)) + 1),(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint16l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint16l32((vector_typename(uint16,32)*)(vector),(vector_typename(uint16,32)*)(results));						\
		vector_primitive_ctz_uint16l32((((vector_typename(uint16,32)*)(vector)) + 1),(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int32l32_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int32l16((vector_typename(int32,16)*)(vector),(vector_typename(int32,16)*)(results));						\
		vector_primitive_ctz_int32l16((((vector_typename(int32,16)*)(vector)) + 1),(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint32l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint32l16((vector_typename(uint32,16)*)(vector),(vector_typename(uint32,16)*)(results));						\
		vector_primitive_ctz_uint32l16((((vector_typename(uint32,16)*)(vector)) + 1),(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int64l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_int64l8((vector_typename(int64,8)*)(vector),(vector_typename(int64,8)*)(results));							\
		vector_primitive_ctz_int64l8((((vector_typename(int64,8)*)(vector)) + 1),(((vector_typename(int64,8)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint64l16_macro(vector,results)																							\
	{																																										\
		vector_primitive_ctz_uint64l8((vector_typename(uint64,8)*)(vector),(vector_typename(uint64,8)*)(results));						\
		vector_primitive_ctz_uint64l8((((vector_typename(uint64,8)*)(vector)) + 1),(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int8l128(vector,results)	vector_primitive_ctz_int8l128_macro(vector,results)
#	define vector_primitive_ctz_uint8l128(vector,results)	vector_primitive_ctz_uint8l128_macro(vector,results)
#	define vector_primitive_ctz_int16l64(vector,results)	vector_primitive_ctz_int16l64_macro(vector,results)
#	define vector_primitive_ctz_uint16l64(vector,results)	vector_primitive_ctz_uint16l64_macro(vector,results)
#	define vector_primitive_ctz_int32l32(vector,results)	vector_primitive_ctz_int32l32_macro(vector,results)
#	define vector_primitive_ctz_uint32l32(vector,results)	vector_primitive_ctz_uint32l32_macro(vector,results)
#	define vector_primitive_ctz_int64l16(vector,results)	vector_primitive_ctz_int64l16_macro(vector,results)
#	define vector_primitive_ctz_uint64l16(vector,results)	vector_primitive_ctz_uint64l16_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CTZ_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_2048BIT_INSTRUCTIONS__

#	define vector_primitive_ctz_int8l256_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int8l128((vector_typename(int8,128)*)(vector),(vector_typename(int8,128)*)(results));							\
		vector_primitive_ctz_int8l128((((vector_typename(int8,128)*)(vector)) + 1),(((vector_typename(int8,128)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint8l256_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint8l128((vector_typename(uint8,128)*)(vector),(vector_typename(uint8,128)*)(results));						\
		vector_primitive_ctz_uint8l128((((vector_typename(uint8,128)*)(vector)) + 1),(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int16l128_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int16l64((vector_typename(int16,64)*)(vector),(vector_typename(int16,64)*)(results));							\
		vector_primitive_ctz_int16l64((((vector_typename(int16,64)*)(vector)) + 1),(((vector_typename(int16,64)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint16l128_macro(vector,results)																							\
	{																																											\
		vector_primitive_ctz_uint16l64((vector_typename(uint16,64)*)(vector),(vector_typename(uint16,64)*)(results));						\
		vector_primitive_ctz_uint16l64((((vector_typename(uint16,64)*)(vector)) + 1),(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int32l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int32l32((vector_typename(int32,32)*)(vector),(vector_typename(int32,32)*)(results));							\
		vector_primitive_ctz_int32l32((((vector_typename(int32,32)*)(vector)) + 1),(((vector_typename(int32,32)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint32l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint32l32((vector_typename(uint32,32)*)(vector),(vector_typename(uint32,32)*)(results));						\
		vector_primitive_ctz_uint32l32((((vector_typename(uint32,32)*)(vector)) + 1),(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int64l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int64l16((vector_typename(int64,16)*)(vector),(vector_typename(int64,16)*)(results));							\
		vector_primitive_ctz_int64l16((((vector_typename(int64,16)*)(vector)) + 1),(((vector_typename(int64,16)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint64l32_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint64l16((vector_typename(uint64,16)*)(vector),(vector_typename(uint64,16)*)(results));						\
		vector_primitive_ctz_uint64l16((((vector_typename(uint64,16)*)(vector)) + 1),(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int8l256(vector,results)		vector_primitive_ctz_int8l256_macro(vector,results)
#	define vector_primitive_ctz_uint8l256(vector,results)		vector_primitive_ctz_uint8l256_macro(vector,results)
#	define vector_primitive_ctz_int16l128(vector,results)		vector_primitive_ctz_int16l128_macro(vector,results)
#	define vector_primitive_ctz_uint16l128(vector,results)	vector_primitive_ctz_uint16l128_macro(vector,results)
#	define vector_primitive_ctz_int32l64(vector,results)		vector_primitive_ctz_int32l64_macro(vector,results)
#	define vector_primitive_ctz_uint32l64(vector,results)		vector_primitive_ctz_uint32l64_macro(vector,results)
#	define vector_primitive_ctz_int64l32(vector,results)		vector_primitive_ctz_int64l32_macro(vector,results)
#	define vector_primitive_ctz_uint64l32(vector,results)		vector_primitive_ctz_uint64l32_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CTZ_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CTZ_4096BIT_INSTRUCTIONS__

#	define vector_primitive_ctz_int8l512_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int8l256((vector_typename(int8,256)*)(vector),(vector_typename(int8,256)*)(results));							\
		vector_primitive_ctz_int8l256((((vector_typename(int8,256)*)(vector)) + 1),(((vector_typename(int8,256)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint8l512_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint8l256((vector_typename(uint8,256)*)(vector),(vector_typename(uint8,256)*)(results));						\
		vector_primitive_ctz_uint8l256((((vector_typename(uint8,256)*)(vector)) + 1),(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int16l256_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int16l128((vector_typename(int16,128)*)(vector),(vector_typename(int16,128)*)(results));						\
		vector_primitive_ctz_int16l128((((vector_typename(int16,128)*)(vector)) + 1),(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_uint16l256_macro(vector,results)																								\
	{																																												\
		vector_primitive_ctz_uint16l128((vector_typename(uint16,128)*)(vector),(vector_typename(uint16,128)*)(results));						\
		vector_primitive_ctz_uint16l128((((vector_typename(uint16,128)*)(vector)) + 1),(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int32l128_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int32l64((vector_typename(int32,64)*)(vector),(vector_typename(int32,64)*)(results));							\
		vector_primitive_ctz_int32l64((((vector_typename(int32,64)*)(vector)) + 1),(((vector_typename(int32,64)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint32l128_macro(vector,results)																							\
	{																																											\
		vector_primitive_ctz_uint32l64((vector_typename(uint32,64)*)(vector),(vector_typename(uint32,64)*)(results));						\
		vector_primitive_ctz_uint32l64((((vector_typename(uint32,64)*)(vector)) + 1),(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int64l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_int64l32((vector_typename(int64,32)*)(vector),(vector_typename(int64,32)*)(results));							\
		vector_primitive_ctz_int64l32((((vector_typename(int64,32)*)(vector)) + 1),(((vector_typename(int64,32)*)(results)) + 1));		\
	}

#	define vector_primitive_ctz_uint64l64_macro(vector,results)																								\
	{																																											\
		vector_primitive_ctz_uint64l32((vector_typename(uint64,32)*)(vector),(vector_typename(uint64,32)*)(results));						\
		vector_primitive_ctz_uint64l32((((vector_typename(uint64,32)*)(vector)) + 1),(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_ctz_int8l512(vector,results)		vector_primitive_ctz_int8l512_macro(vector,results)
#	define vector_primitive_ctz_uint8l512(vector,results)		vector_primitive_ctz_uint8l512_macro(vector,results)
#	define vector_primitive_ctz_int16l256(vector,results)		vector_primitive_ctz_int16l256_macro(vector,results)
#	define vector_primitive_ctz_uint16l256(vector,results)	vector_primitive_ctz_uint16l256_macro(vector,results)
#	define vector_primitive_ctz_int32l128(vector,results)		vector_primitive_ctz_int32l128_macro(vector,results)
#	define vector_primitive_ctz_uint32l128(vector,results)	vector_primitive_ctz_uint32l128_macro(vector,results)
#	define vector_primitive_ctz_int64l64(vector,results)		vector_primitive_ctz_int64l64_macro(vector,results)
#	define vector_primitive_ctz_uint64l64(vector,results)		vector_primitive_ctz_uint64l64_macro(vector,results)

#endif /* !__ARCH_HAS_VECTORIZED_CTZ_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_ctz_charl2			vector_primitive_ctz_int8l2
#define vector_primitive_ctz_ucharl2		vector_primitive_ctz_uint8l2
#define vector_primitive_ctz_shortl2		vector_primitive_ctz_int16l2
#define vector_primitive_ctz_ushortl2		vector_primitive_ctz_uint16l2
#define vector_primitive_ctz_intl2			vector_primitive_ctz_int32l2
#define vector_primitive_ctz_uintl2			vector_primitive_ctz_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_ctz_longl2		vector_primitive_ctz_int64l2
#	define vector_primitive_ctz_ulongl2		vector_primitive_ctz_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl2		vector_primitive_ctz_int32l2
#	define vector_primitive_ctz_ulongl2		vector_primitive_ctz_uint32l2
#endif

#define vector_primitive_ctz_charl4			vector_primitive_ctz_int8l4
#define vector_primitive_ctz_ucharl4		vector_primitive_ctz_uint8l4
#define vector_primitive_ctz_shortl4		vector_primitive_ctz_int16l4
#define vector_primitive_ctz_ushortl4		vector_primitive_ctz_uint16l4
#define vector_primitive_ctz_intl4			vector_primitive_ctz_int32l4
#define vector_primitive_ctz_uintl4			vector_primitive_ctz_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_ctz_longl4		vector_primitive_ctz_int64l4
#	define vector_primitive_ctz_ulongl4		vector_primitive_ctz_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl4		vector_primitive_ctz_int32l4
#	define vector_primitive_ctz_ulongl4		vector_primitive_ctz_uint32l4
#endif

#define vector_primitive_ctz_charl8			vector_primitive_ctz_int8l8
#define vector_primitive_ctz_ucharl8		vector_primitive_ctz_uint8l8
#define vector_primitive_ctz_shortl8		vector_primitive_ctz_int16l8
#define vector_primitive_ctz_ushortl8		vector_primitive_ctz_uint16l8
#define vector_primitive_ctz_intl8			vector_primitive_ctz_int32l8
#define vector_primitive_ctz_uintl8			vector_primitive_ctz_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_ctz_longl8		vector_primitive_ctz_int64l8
#	define vector_primitive_ctz_ulongl8		vector_primitive_ctz_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl8		vector_primitive_ctz_int32l8
#	define vector_primitive_ctz_ulongl8		vector_primitive_ctz_uint32l8
#endif

#define vector_primitive_ctz_charl16		vector_primitive_ctz_int8l16
#define vector_primitive_ctz_ucharl16		vector_primitive_ctz_uint8l16
#define vector_primitive_ctz_shortl16		vector_primitive_ctz_int16l16
#define vector_primitive_ctz_ushortl16		vector_primitive_ctz_uint16l16
#define vector_primitive_ctz_intl16			vector_primitive_ctz_int32l16
#define vector_primitive_ctz_uintl16		vector_primitive_ctz_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_ctz_longl16		vector_primitive_ctz_int64l16
#	define vector_primitive_ctz_ulongl16	vector_primitive_ctz_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl16		vector_primitive_ctz_int32l16
#	define vector_primitive_ctz_ulongl16	vector_primitive_ctz_uint32l16
#endif

#define vector_primitive_ctz_charl32		vector_primitive_ctz_int8l32
#define vector_primitive_ctz_ucharl32		vector_primitive_ctz_uint8l32
#define vector_primitive_ctz_shortl32		vector_primitive_ctz_int16l32
#define vector_primitive_ctz_ushortl32		vector_primitive_ctz_uint16l32
#define vector_primitive_ctz_intl32			vector_primitive_ctz_int32l32
#define vector_primitive_ctz_uintl32		vector_primitive_ctz_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_ctz_longl32		vector_primitive_ctz_int64l32
#	define vector_primitive_ctz_ulongl32	vector_primitive_ctz_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl32		vector_primitive_ctz_int32l32
#	define vector_primitive_ctz_ulongl32	vector_primitive_ctz_uint32l32
#endif

#define vector_primitive_ctz_charl64		vector_primitive_ctz_int8l64
#define vector_primitive_ctz_ucharl64		vector_primitive_ctz_uint8l64
#define vector_primitive_ctz_shortl64		vector_primitive_ctz_int16l64
#define vector_primitive_ctz_ushortl64		vector_primitive_ctz_uint16l64
#define vector_primitive_ctz_intl64			vector_primitive_ctz_int32l64
#define vector_primitive_ctz_uintl64		vector_primitive_ctz_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_ctz_longl64		vector_primitive_ctz_int64l64
#	define vector_primitive_ctz_ulongl64	vector_primitive_ctz_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl64		vector_primitive_ctz_int32l64
#	define vector_primitive_ctz_ulongl64	vector_primitive_ctz_uint32l64
#endif

#define vector_primitive_ctz_charl128		vector_primitive_ctz_int8l128
#define vector_primitive_ctz_ucharl128		vector_primitive_ctz_uint8l128
#define vector_primitive_ctz_shortl128		vector_primitive_ctz_int16l128
#define vector_primitive_ctz_ushortl128	vector_primitive_ctz_uint16l128
#define vector_primitive_ctz_intl128		vector_primitive_ctz_int32l128
#define vector_primitive_ctz_uintl128		vector_primitive_ctz_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_ctz_longl128	vector_primitive_ctz_int32l128
#	define vector_primitive_ctz_ulongl128	vector_primitive_ctz_uint32l128
#endif

#define vector_primitive_ctz_charl256		vector_primitive_ctz_int8l256
#define vector_primitive_ctz_ucharl256		vector_primitive_ctz_uint8l256
#define vector_primitive_ctz_shortl256		vector_primitive_ctz_int16l256
#define vector_primitive_ctz_ushortl256	vector_primitive_ctz_uint16l256

#define vector_primitive_ctz_charl64		vector_primitive_ctz_int8l64
#define vector_primitive_ctz_ucharl64		vector_primitive_ctz_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define ctzv_s8l2		vector_primitive_ctz_int8l2
#define ctzv_s16l2	vector_primitive_ctz_int16l2
#define ctzv_s32l2	vector_primitive_ctz_int32l2
#define ctzv_s8l4		vector_primitive_ctz_int8l4
#define ctzv_s16l4	vector_primitive_ctz_int16l4
#define ctzv_s8l8		vector_primitive_ctz_int8l8
#define ctzv_u8l2		vector_primitive_ctz_uint8l2
#define ctzv_u16l2	vector_primitive_ctz_uint16l2
#define ctzv_u32l2	vector_primitive_ctz_uint32l2
#define ctzv_u8l4		vector_primitive_ctz_uint8l4
#define ctzv_u16l4	vector_primitive_ctz_uint16l4
#define ctzv_u8l8		vector_primitive_ctz_uint8l8

#define ctzv_s8l16	vector_primitive_ctz_int8l16
#define ctzv_s16l8	vector_primitive_ctz_int16l8
#define ctzv_s32l4	vector_primitive_ctz_int32l4
#define ctzv_s64l2	vector_primitive_ctz_int64l2
#define ctzv_u8l16	vector_primitive_ctz_uint8l16
#define ctzv_u16l8	vector_primitive_ctz_uint16l8
#define ctzv_u32l4	vector_primitive_ctz_uint32l4
#define ctzv_u64l2	vector_primitive_ctz_uint64l2

#define ctzv_s8l32	vector_primitive_ctz_int8l32
#define ctzv_u8l32	vector_primitive_ctz_uint8l32
#define ctzv_s16l16	vector_primitive_ctz_int16l16
#define ctzv_u16l16	vector_primitive_ctz_uint16l16
#define ctzv_s32l8	vector_primitive_ctz_int32l8
#define ctzv_u32l8	vector_primitive_ctz_uint32l8
#define ctzv_s64l4	vector_primitive_ctz_int64l4
#define ctzv_u64l4	vector_primitive_ctz_uint64l4

#define ctzv_s8l64	vector_primitive_ctz_int8l64
#define ctzv_u8l64	vector_primitive_ctz_uint8l64
#define ctzv_s16l32	vector_primitive_ctz_int16l32
#define ctzv_u16l32	vector_primitive_ctz_uint16l32
#define ctzv_s32l16	vector_primitive_ctz_int32l16
#define ctzv_u32l16	vector_primitive_ctz_uint32l16
#define ctzv_s64l8	vector_primitive_ctz_int64l8
#define ctzv_u64l8	vector_primitive_ctz_uint64l8

#define ctzv_s8l128	vector_primitive_ctz_int8l128
#define ctzv_u8l128	vector_primitive_ctz_uint8l128
#define ctzv_s16l64	vector_primitive_ctz_int16l64
#define ctzv_u16l64	vector_primitive_ctz_uint16l64
#define ctzv_s32l32	vector_primitive_ctz_int32l32
#define ctzv_u32l32	vector_primitive_ctz_uint32l32
#define ctzv_s64l16	vector_primitive_ctz_int64l16
#define ctzv_u64l16	vector_primitive_ctz_uint64l16

#define ctzv_s8l256	vector_primitive_ctz_int8l256
#define ctzv_u8l256	vector_primitive_ctz_uint8l256
#define ctzv_s16l128	vector_primitive_ctz_int16l128
#define ctzv_u16l128	vector_primitive_ctz_uint16l128
#define ctzv_s32l64	vector_primitive_ctz_int32l64
#define ctzv_u32l64	vector_primitive_ctz_uint32l64
#define ctzv_s64l32	vector_primitive_ctz_int64l32
#define ctzv_u64l32	vector_primitive_ctz_uint64l32

#define ctzv_s8l512	vector_primitive_ctz_int8l512
#define ctzv_u8l512	vector_primitive_ctz_uint8l512
#define ctzv_s16l256	vector_primitive_ctz_int16l256
#define ctzv_u16l256	vector_primitive_ctz_uint16l256
#define ctzv_s32l128	vector_primitive_ctz_int32l128
#define ctzv_u32l128	vector_primitive_ctz_uint32l128
#define ctzv_s64l64	vector_primitive_ctz_int64l64
#define ctzv_u64l64	vector_primitive_ctz_uint64l64

#define ctzv_charl2			vector_primitive_ctz_charl2
#define ctzv_ucharl2			vector_primitive_ctz_ucharl2
#define ctzv_shortl2			vector_primitive_ctz_shortl2
#define ctzv_ushortl2		vector_primitive_ctz_ushortl2
#define ctzv_intl2			vector_primitive_ctz_intl2
#define ctzv_uintl2			vector_primitive_ctz_uintl2
#define ctzv_longl2			vector_primitive_ctz_longl2
#define ctzv_ulongl2			vector_primitive_ctz_ulongl2
#define ctzv_longlongl2		vector_primitive_ctz_longlongl2
#define ctzv_ulonglongl2	vector_primitive_ctz_ulonglongl2

#define ctzv_charl4			vector_primitive_ctz_charl4
#define ctzv_ucharl4			vector_primitive_ctz_ucharl4
#define ctzv_shortl4			vector_primitive_ctz_shortl4
#define ctzv_ushortl4		vector_primitive_ctz_ushortl4
#define ctzv_intl4			vector_primitive_ctz_intl4
#define ctzv_uintl4			vector_primitive_ctz_uintl4
#define ctzv_longl4			vector_primitive_ctz_longl4
#define ctzv_ulongl4			vector_primitive_ctz_ulongl4
#define ctzv_longlongl4		vector_primitive_ctz_longlongl4
#define ctzv_ulonglongl4	vector_primitive_ctz_ulonglongl4

#define ctzv_charl8			vector_primitive_ctz_charl8
#define ctzv_ucharl8			vector_primitive_ctz_ucharl8
#define ctzv_shortl8			vector_primitive_ctz_shortl8
#define ctzv_ushortl8		vector_primitive_ctz_ushortl8
#define ctzv_intl8			vector_primitive_ctz_intl8
#define ctzv_uintl8			vector_primitive_ctz_uintl8
#define ctzv_longl8			vector_primitive_ctz_longl8
#define ctzv_ulongl8			vector_primitive_ctz_ulongl8
#define ctzv_longlongl8		vector_primitive_ctz_longlongl8
#define ctzv_ulonglongl8	vector_primitive_ctz_ulonglongl8

#define ctzv_charl16			vector_primitive_ctz_charl16
#define ctzv_ucharl16		vector_primitive_ctz_ucharl16
#define ctzv_shortl16		vector_primitive_ctz_shortl16
#define ctzv_ushortl16		vector_primitive_ctz_ushortl16
#define ctzv_intl16			vector_primitive_ctz_intl16
#define ctzv_uintl16			vector_primitive_ctz_uintl16
#define ctzv_longl16			vector_primitive_ctz_longl16
#define ctzv_ulongl16		vector_primitive_ctz_ulongl16
#define ctzv_longlongl16	vector_primitive_ctz_longlongl16
#define ctzv_ulonglongl16	vector_primitive_ctz_ulonglongl16

#define ctzv_charl32			vector_primitive_ctz_charl32
#define ctzv_ucharl32		vector_primitive_ctz_ucharl32
#define ctzv_shortl32		vector_primitive_ctz_shortl32
#define ctzv_ushortl32		vector_primitive_ctz_ushortl32
#define ctzv_intl32			vector_primitive_ctz_intl32
#define ctzv_uintl32			vector_primitive_ctz_uintl32
#define ctzv_longl32			vector_primitive_ctz_longl32
#define ctzv_ulongl32		vector_primitive_ctz_ulongl32
#define ctzv_longlongl32	vector_primitive_ctz_longlongl32
#define ctzv_ulonglongl32	vector_primitive_ctz_ulonglongl32

#define ctzv_charl64			vector_primitive_ctz_charl64
#define ctzv_ucharl64		vector_primitive_ctz_ucharl64
#define ctzv_shortl64		vector_primitive_ctz_shortl64
#define ctzv_ushortl64		vector_primitive_ctz_ushortl64
#define ctzv_intl64			vector_primitive_ctz_intl64
#define ctzv_uintl64			vector_primitive_ctz_uintl64
#define ctzv_longl64			vector_primitive_ctz_longl64
#define ctzv_ulongl64		vector_primitive_ctz_ulongl64
#define ctzv_longlongl64	vector_primitive_ctz_longlongl64
#define ctzv_ulonglongl64	vector_primitive_ctz_ulonglongl64

#define ctzv_charl128		vector_primitive_ctz_charl128
#define ctzv_ucharl128		vector_primitive_ctz_ucharl128
#define ctzv_shortl128		vector_primitive_ctz_shortl128
#define ctzv_ushortl128		vector_primitive_ctz_ushortl128
#define ctzv_intl128			vector_primitive_ctz_intl128
#define ctzv_uintl128		vector_primitive_ctz_uintl128
#define ctzv_longl128		vector_primitive_ctz_longl128
#define ctzv_ulongl128		vector_primitive_ctz_ulongl128

#define ctzv_charl256		vector_primitive_ctz_charl256
#define ctzv_ucharl256		vector_primitive_ctz_ucharl256
#define ctzv_shortl256		vector_primitive_ctz_shortl256
#define ctzv_ushortl256		vector_primitive_ctz_ushortl256

#define ctzv_charl512		vector_primitive_ctz_charl512
#define ctzv_ucharl512		vector_primitive_ctz_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ctzvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized CTZ (Count Trailing Zeros) function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vector  - The vector to CTZ.
 * Return        : @results - The vector to hold the results of ctz(vector).
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl8(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl8(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl4(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl4(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl2(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl2(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl16(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl16(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl8(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl8(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl4(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl4(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl32(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl32(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl16(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl16(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl8(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl8(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl64(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl64(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl32(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl32(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl16(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl16(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl128(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl128(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl64(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl64(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl32(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl32(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl256(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl256(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl128(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl128(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl64(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl64(vector, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
ctzvc (const vector_typeof(char)* vector, vector_typeof(char)* results)
	{ ctzv_charl512(vector, results); }

static inline void
ctzvuc (const vector_typeof(uchar)* vector, vector_typeof(uchar)* results)
	{ ctzv_ucharl512(vector, results); }

static inline void
ctzvs (const vector_typeof(short)* vector, vector_typeof(short)* results)
	{ ctzv_shortl256(vector, results); }

static inline void
ctzvus (const vector_typeof(ushort)* vector, vector_typeof(ushort)* results)
	{ ctzv_ushortl256(vector, results); }

static inline void
ctzvi (const vector_typeof(int)* vector, vector_typeof(int)* results)
	{ ctzv_intl128(vector, results); }

static inline void
ctzvui (const vector_typeof(uint)* vector, vector_typeof(uint)* results)
	{ ctzv_uintl128(vector, results); }

#endif

static inline void
ctzvl (const vector_typeof(long)* vector, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_ctz_l1(vector,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	ctzv_longl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	ctzv_longl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	ctzv_longl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	ctzv_longl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	ctzv_longl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	ctzv_longl64(vector, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	ctzv_longl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	ctzv_longl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	ctzv_longl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	ctzv_longl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	ctzv_longl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	ctzv_longl64(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	ctzv_longl128(vector, results);
#	endif
#endif
}

static inline void
ctzvul (const vector_typeof(ulong)* vector, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_ctz_l1(vector,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	ctzv_ulongl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	ctzv_ulongl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	ctzv_ulongl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	ctzv_ulongl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	ctzv_ulongl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	ctzv_ulongl64(vector, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	ctzv_ulongl2(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	ctzv_ulongl4(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	ctzv_ulongl8(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	ctzv_ulongl16(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	ctzv_ulongl32(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	ctzv_ulongl64(vector, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	ctzv_ulongl128(vector, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_CTZ_H__ */
