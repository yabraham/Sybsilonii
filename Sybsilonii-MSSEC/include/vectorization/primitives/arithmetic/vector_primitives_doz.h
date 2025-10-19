
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_doz.h                                                         **
 **  Description: Vector doz (x,y) primitives.                                                    **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_DOZ_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_DOZ_H__ __FILE__

#include <types.h>
#include <vectorization/vector_utility_macros.h>
#include <architecture/primitives.h>
#include <utilities/bitsop_doz_max_min.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_VECTORIZED_DOZ_64BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int8,2) (a,b,c)
#	define vector_primitive_doz_int16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int16,2) (a,b,c)
#	define vector_primitive_doz_int32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int32,2) (a,b,c)
#	define vector_primitive_doz_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int8,4) (a,b,c)
#	define vector_primitive_doz_int16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int16,4) (a,b,c)
#	define vector_primitive_doz_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int8,8) (a,b,c)
#	define vector_primitive_doz_uint8l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,2) (a,b,c)
#	define vector_primitive_doz_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,2) (a,b,c)
#	define vector_primitive_doz_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint32,2) (a,b,c)
#	define vector_primitive_doz_uint8l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,4) (a,b,c)
#	define vector_primitive_doz_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,4) (a,b,c)
#	define vector_primitive_doz_uint8l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_64BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int8,2) (a,b,c)
#	define vector_primitive_doz_int16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int16,2) (a,b,c)
#	define vector_primitive_doz_int32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int32,2) (a,b,c)
#	define vector_primitive_doz_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int8,4) (a,b,c)
#	define vector_primitive_doz_int16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int16,4) (a,b,c)
#	define vector_primitive_doz_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int8,8) (a,b,c)
#	define vector_primitive_doz_uint8l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,2) (a,b,c)
#	define vector_primitive_doz_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,2) (a,b,c)
#	define vector_primitive_doz_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint32,2) (a,b,c)
#	define vector_primitive_doz_uint8l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,4) (a,b,c)
#	define vector_primitive_doz_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,4) (a,b,c)
#	define vector_primitive_doz_uint8l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DOZ_128BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int8,16) (a,b,c)
#	define vector_primitive_doz_int16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int16,8) (a,b,c)
#	define vector_primitive_doz_int32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int32,4) (a,b,c)
#	define vector_primitive_doz_int64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int64,2) (a,b,c)
#	define vector_primitive_doz_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,16) (a,b,c)
#	define vector_primitive_doz_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,8) (a,b,c)
#	define vector_primitive_doz_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint32,4) (a,b,c)
#	define vector_primitive_doz_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_128BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int8,16) (a,b,c)
#	define vector_primitive_doz_int16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int16,8) (a,b,c)
#	define vector_primitive_doz_int32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int32,4) (a,b,c)
#	define vector_primitive_doz_int64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int64,2) (a,b,c)
#	define vector_primitive_doz_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,16) (a,b,c)
#	define vector_primitive_doz_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,8) (a,b,c)
#	define vector_primitive_doz_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint32,4) (a,b,c)
#	define vector_primitive_doz_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DOZ_256BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int8,32) (a,b,c)
#	define vector_primitive_doz_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int16,16) (a,b,c)
#	define vector_primitive_doz_int32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int32,8) (a,b,c)
#	define vector_primitive_doz_int64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int64,4) (a,b,c)
#	define vector_primitive_doz_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,32) (a,b,c)
#	define vector_primitive_doz_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,16) (a,b,c)
#	define vector_primitive_doz_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint32,8) (a,b,c)
#	define vector_primitive_doz_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_256BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int8,32) (a,b,c)
#	define vector_primitive_doz_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int16,16) (a,b,c)
#	define vector_primitive_doz_int32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int32,8) (a,b,c)
#	define vector_primitive_doz_int64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int64,4) (a,b,c)
#	define vector_primitive_doz_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,32) (a,b,c)
#	define vector_primitive_doz_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,16) (a,b,c)
#	define vector_primitive_doz_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint32,8) (a,b,c)
#	define vector_primitive_doz_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DOZ_512BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int8,64) (a,b,c)
#	define vector_primitive_doz_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int16,32) (a,b,c)
#	define vector_primitive_doz_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int32,16) (a,b,c)
#	define vector_primitive_doz_int64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int64,8) (a,b,c)
#	define vector_primitive_doz_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,64) (a,b,c)
#	define vector_primitive_doz_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,32) (a,b,c)
#	define vector_primitive_doz_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint32,16) (a,b,c)
#	define vector_primitive_doz_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_512BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int8,64) (a,b,c)
#	define vector_primitive_doz_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int16,32) (a,b,c)
#	define vector_primitive_doz_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int32,16) (a,b,c)
#	define vector_primitive_doz_int64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int64,8) (a,b,c)
#	define vector_primitive_doz_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,64) (a,b,c)
#	define vector_primitive_doz_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,32) (a,b,c)
#	define vector_primitive_doz_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint32,16) (a,b,c)
#	define vector_primitive_doz_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_512BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DOZ_1024BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int8,128) (a,b,c)
#	define vector_primitive_doz_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int16,64) (a,b,c)
#	define vector_primitive_doz_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int32,32) (a,b,c)
#	define vector_primitive_doz_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,int64,16) (a,b,c)
#	define vector_primitive_doz_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint8,128) (a,b,c)
#	define vector_primitive_doz_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,64) (a,b,c)
#	define vector_primitive_doz_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint32,32) (a,b,c)
#	define vector_primitive_doz_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_1024BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int8,128) (a,b,c)
#	define vector_primitive_doz_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int16,64) (a,b,c)
#	define vector_primitive_doz_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int32,32) (a,b,c)
#	define vector_primitive_doz_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,int64,16) (a,b,c)
#	define vector_primitive_doz_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint8,128) (a,b,c)
#	define vector_primitive_doz_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,64) (a,b,c)
#	define vector_primitive_doz_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint32,32) (a,b,c)
#	define vector_primitive_doz_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_1024BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DOZ_2048BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int8,256) (a,b,c)
#	define vector_primitive_doz_int16l128(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int16,128) (a,b,c)
#	define vector_primitive_doz_int32l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int32,64) (a,b,c)
#	define vector_primitive_doz_int64l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int64,32) (a,b,c)
#	define vector_primitive_doz_uint8l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,uint8,256) (a,b,c)
#	define vector_primitive_doz_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,128) (a,b,c)
#	define vector_primitive_doz_uint32l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,uint32,64) (a,b,c)
#	define vector_primitive_doz_uint64l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_2048BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int8,256) (a,b,c)
#	define vector_primitive_doz_int16l128(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int16,128) (a,b,c)
#	define vector_primitive_doz_int32l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int32,64) (a,b,c)
#	define vector_primitive_doz_int64l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int64,32) (a,b,c)
#	define vector_primitive_doz_uint8l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,uint8,256) (a,b,c)
#	define vector_primitive_doz_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,128) (a,b,c)
#	define vector_primitive_doz_uint32l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,uint32,64) (a,b,c)
#	define vector_primitive_doz_uint64l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_2048BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_DOZ_4096BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l512(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int8,512) (a,b,c)
#	define vector_primitive_doz_int16l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int16,256) (a,b,c)
#	define vector_primitive_doz_int32l128(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int32,128) (a,b,c)
#	define vector_primitive_doz_int64l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,int64,64) (a,b,c)
#	define vector_primitive_doz_uint8l512(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,uint8,512) (a,b,c)
#	define vector_primitive_doz_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint16,256) (a,b,c)
#	define vector_primitive_doz_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_doz,uint32,128) (a,b,c)
#	define vector_primitive_doz_uint64l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_doz,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_DOZ_2048BIT_INTRINSICS__)
#	define vector_primitive_doz_int8l512(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int8,512) (a,b,c)
#	define vector_primitive_doz_int16l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int16,256) (a,b,c)
#	define vector_primitive_doz_int32l128(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int32,128) (a,b,c)
#	define vector_primitive_doz_int64l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,int64,64) (a,b,c)
#	define vector_primitive_doz_uint8l512(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,uint8,512) (a,b,c)
#	define vector_primitive_doz_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint16,256) (a,b,c)
#	define vector_primitive_doz_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_doz,uint32,128) (a,b,c)
#	define vector_primitive_doz_uint64l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_doz,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_DOZ_4096BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_DOZ_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_doz_l1(vec1,vec2,results,func,offset,tag)										\
	(results)->tag[offset] = func((vec1)->tag[offset], (vec2)->tag[offset])

#define vector_primitive_doz_l2(vec1,vec2,results,func,offset,tag)											\
	{																																\
		(results)->tag[offset] = func((vec1)->tag[offset], (vec2)->tag[offset]);							\
		(results)->tag[(offset) + 1] = func((vec1)->tag[(offset) + 1], (vec2)->tag[(offset) + 1]);	\
	}

#define vector_primitive_doz_l4(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l2(vec1,vec2,results,func,offset,tag);						\
		vector_primitive_doz_l2(vec1,vec2,results,func,((offset) + 2),tag);			\
	}

#define vector_primitive_doz_l8(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l4(vec1,vec2,results,func,offset,tag);						\
		vector_primitive_doz_l4(vec1,vec2,results,func,((offset) + 4),tag);			\
	}

#define vector_primitive_doz_l16(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l8(vec1,vec2,results,func,offset,tag);						\
		vector_primitive_doz_l8(vec1,vec2,results,func,((offset) + 8),tag);			\
	}

#define vector_primitive_doz_l32(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l16(vec1,vec2,results,func,offset,tag);					\
		vector_primitive_doz_l16(vec1,vec2,results,func,((offset) + 16),tag);		\
	}

#define vector_primitive_doz_l64(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l32(vec1,vec2,results,func,offset,tag);					\
		vector_primitive_doz_l32(vec1,vec2,results,func,((offset) + 32),tag);		\
	}

#define vector_primitive_doz_l128(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l64(vec1,vec2,results,func,offset,tag);					\
		vector_primitive_doz_l64(vec1,vec2,results,func,((offset) + 64),tag);		\
	}

#define vector_primitive_doz_l256(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l128(vec1,vec2,results,func,offset,tag);					\
		vector_primitive_doz_l128(vec1,vec2,results,func,((offset) + 128),tag);		\
	}

#define vector_primitive_doz_l512(vec1,vec2,results,func,offset,tag)					\
	{																										\
		vector_primitive_doz_l256(vec1,vec2,results,func,offset,tag);					\
		vector_primitive_doz_l256(vec1,vec2,results,func,((offset) + 256),tag);		\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_64BIT_INSTRUCTIONS__
#	define vector_primitive_doz_int8l2(vec1,vec2,results)		vector_primitive_doz_l2(vec1,vec2,results,dozi,0,i)
#	define vector_primitive_doz_int16l2(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozi,0,i)
#	define vector_primitive_doz_int32l2(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozl,0,i)
#	define vector_primitive_doz_uint8l2(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozui,0,u)
#	define vector_primitive_doz_uint16l2(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozui,0,u)
#	define vector_primitive_doz_uint32l2(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozul,0,u)
#	define vector_primitive_doz_int8l4(vec1,vec2,results)		vector_primitive_doz_l4(vec1,vec2,results,dozi,0,i)
#	define vector_primitive_doz_int16l4(vec1,vec2,results)	vector_primitive_doz_l4(vec1,vec2,results,dozi,0,i)
#	define vector_primitive_doz_uint8l4(vec1,vec2,results)	vector_primitive_doz_l4(vec1,vec2,results,dozui,0,u)
#	define vector_primitive_doz_uint16l4(vec1,vec2,results)	vector_primitive_doz_l4(vec1,vec2,results,dozui,0,u)
#	define vector_primitive_doz_int8l8(vec1,vec2,results)		vector_primitive_doz_l8(vec1,vec2,results,dozi,0,i)
#	define vector_primitive_doz_uint8l8(vec1,vec2,results)	vector_primitive_doz_l8(vec1,vec2,results,dozui,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_DOZ_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_128BIT_INSTRUCTIONS__

#	define vector_primitive_doz_int8l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int8l8((vector_typename(int8,8)*)(vec1),(vector_typename(int8,8)*)(vec2),								\
			(vector_typename(int8,8)*)(results));																										\
		vector_primitive_doz_int8l8((((vector_typename(int8,8)*)(vec1)) + 1),(((vector_typename(int8,8)*)(vec2)) + 1),			\
			(((vector_typename(int8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint8l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint8l8((vector_typename(uint8,8)*)(vec1),(vector_typename(uint8,8)*)(vec2),							\
			(vector_typename(uint8,8)*)(results));																										\
		vector_primitive_doz_uint8l8((((vector_typename(uint8,8)*)(vec1)) + 1),(((vector_typename(uint8,8)*)(vec2)) + 1),		\
			(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int16l8_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int16l4((vector_typename(int16,4)*)(vec1),(vector_typename(int16,4)*)(vec2),							\
			(vector_typename(int16,4)*)(results));																										\
		vector_primitive_doz_int16l4((((vector_typename(int16,4)*)(vec1)) + 1),(((vector_typename(int16,4)*)(vec2)) + 1),		\
			(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint16l8_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint16l4((vector_typename(uint16,4)*)(vec1),(vector_typename(uint16,4)*)(vec2),						\
			(vector_typename(uint16,4)*)(results));																									\
		vector_primitive_doz_uint16l4((((vector_typename(uint16,4)*)(vec1)) + 1),(((vector_typename(uint16,4)*)(vec2)) + 1),	\
			(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int32l4_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int32l2((vector_typename(int32,2)*)(vec1),(vector_typename(int32,2)*)(vec2),							\
			(vector_typename(int32,2)*)(results));																										\
		vector_primitive_doz_int32l2((((vector_typename(int32,2)*)(vec1)) + 1),(((vector_typename(int32,2)*)(vec2)) + 1),		\
			(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint32l4_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint32l2((vector_typename(uint32,2)*)(vec1),(vector_typename(uint32,2)*)(vec2),						\
			(vector_typename(uint32,2)*)(results));																									\
		vector_primitive_doz_uint32l2((((vector_typename(uint32,2)*)(vec1)) + 1),(((vector_typename(uint32,2)*)(vec2)) + 1),	\
			(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int64l2_macro(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozll,0,i)
#	define vector_primitive_doz_uint64l2_macro(vec1,vec2,results)	vector_primitive_doz_l2(vec1,vec2,results,dozull,0,u)

#	define vector_primitive_doz_int8l16(vec1,vec2,results)	vector_primitive_doz_int8l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint8l16(vec1,vec2,results)	vector_primitive_doz_uint8l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_int16l8(vec1,vec2,results)	vector_primitive_doz_int16l8_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint16l8(vec1,vec2,results)	vector_primitive_doz_uint16l8_macro(vec1,vec2,results)
#	define vector_primitive_doz_int32l4(vec1,vec2,results)	vector_primitive_doz_int32l4_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint32l4(vec1,vec2,results)	vector_primitive_doz_uint32l4_macro(vec1,vec2,results)
#	define vector_primitive_doz_int64l2(vec1,vec2,results)	vector_primitive_doz_int64l2_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint64l2(vec1,vec2,results)	vector_primitive_doz_uint64l2_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DOZ_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_256BIT_INSTRUCTIONS__

#	define vector_primitive_doz_int8l32_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int8l16((vector_typename(int8,16)*)(vec1),(vector_typename(int8,16)*)(vec2),							\
			(vector_typename(int8,16)*)(results));																										\
		vector_primitive_doz_int8l16((((vector_typename(int8,16)*)(vec1)) + 1),(((vector_typename(int8,16)*)(vec2)) + 1),		\
			(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint8l32_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint8l16((vector_typename(uint8,16)*)(vec1),(vector_typename(uint8,16)*)(vec2),						\
			(vector_typename(uint8,16)*)(results));																									\
		vector_primitive_doz_uint8l16((((vector_typename(uint8,16)*)(vec1)) + 1),(((vector_typename(uint8,16)*)(vec2)) + 1),	\
			(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int16l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int16l8((vector_typename(int16,8)*)(vec1),(vector_typename(int16,8)*)(vec2),							\
			(vector_typename(int16,8)*)(results));																										\
		vector_primitive_doz_int16l8((((vector_typename(int16,8)*)(vec1)) + 1),(((vector_typename(int16,8)*)(vec2)) + 1),		\
			(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint16l16_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint16l8((vector_typename(uint16,8)*)(vec1),(vector_typename(uint16,8)*)(vec2),						\
			(vector_typename(uint16,8)*)(results));																									\
		vector_primitive_doz_uint16l8((((vector_typename(uint16,8)*)(vec1)) + 1),(((vector_typename(uint16,8)*)(vec2)) + 1),	\
			(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int32l8_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int32l4((vector_typename(int32,4)*)(vec1),(vector_typename(int32,4)*)(vec2),							\
			(vector_typename(int32,4)*)(results));																										\
		vector_primitive_doz_int32l4((((vector_typename(int32,4)*)(vec1)) + 1),(((vector_typename(int32,4)*)(vec2)) + 1),		\
			(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint32l8_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint32l4((vector_typename(uint32,4)*)(vec1),(vector_typename(uint32,4)*)(vec2),						\
			(vector_typename(uint32,4)*)(results));																									\
		vector_primitive_doz_uint32l4((((vector_typename(uint32,4)*)(vec1)) + 1),(((vector_typename(uint32,4)*)(vec2)) + 1),	\
			(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int64l4_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_int64l2((vector_typename(int64,2)*)(vec1),(vector_typename(int64,2)*)(vec2),							\
			(vector_typename(int64,2)*)(results));																										\
		vector_primitive_doz_int64l2((((vector_typename(int64,2)*)(vec1)) + 1),(((vector_typename(int64,2)*)(vec2)) + 1),		\
			(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint64l4_macro(vec1,vec2,results)																				\
	{																																								\
		vector_primitive_doz_uint64l2((vector_typename(uint64,2)*)(vec1),(vector_typename(uint64,2)*)(vec2),						\
			(vector_typename(uint64,2)*)(results));																									\
		vector_primitive_doz_uint64l2((((vector_typename(uint64,2)*)(vec1)) + 1),(((vector_typename(uint64,2)*)(vec2)) + 1),	\
			(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int8l32(vec1,vec2,results)	vector_primitive_doz_int8l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint8l32(vec1,vec2,results)	vector_primitive_doz_uint8l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_int16l16(vec1,vec2,results)	vector_primitive_doz_int16l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint16l16(vec1,vec2,results)	vector_primitive_doz_uint16l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_int32l8(vec1,vec2,results)	vector_primitive_doz_int32l8_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint32l8(vec1,vec2,results)	vector_primitive_doz_uint32l8_macro(vec1,vec2,results)
#	define vector_primitive_doz_int64l4(vec1,vec2,results)	vector_primitive_doz_int64l4_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint64l4(vec1,vec2,results)	vector_primitive_doz_uint64l4_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DOZ_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_512BIT_INSTRUCTIONS__

#	define vector_primitive_doz_int8l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int8l32((vector_typename(int8,32)*)(vec1),(vector_typename(int8,32)*)(vec2),								\
			(vector_typename(int8,32)*)(results));																											\
		vector_primitive_doz_int8l32((((vector_typename(int8,32)*)(vec1)) + 1),(((vector_typename(int8,32)*)(vec2)) + 1),			\
			(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint8l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint8l32((vector_typename(uint8,32)*)(vec1),(vector_typename(uint8,32)*)(vec2),							\
			(vector_typename(uint8,32)*)(results));																										\
		vector_primitive_doz_uint8l32((((vector_typename(uint8,32)*)(vec1)) + 1),(((vector_typename(uint8,32)*)(vec2)) + 1),		\
			(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int16l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int16l16((vector_typename(int16,16)*)(vec1),(vector_typename(int16,16)*)(vec2),							\
			(vector_typename(int16,16)*)(results));																										\
		vector_primitive_doz_int16l16((((vector_typename(int16,16)*)(vec1)) + 1),(((vector_typename(int16,16)*)(vec2)) + 1),		\
			(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint16l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint16l16((vector_typename(uint16,16)*)(vec1),(vector_typename(uint16,16)*)(vec2),						\
			(vector_typename(uint16,16)*)(results));																										\
		vector_primitive_doz_uint16l16((((vector_typename(uint16,16)*)(vec1)) + 1),(((vector_typename(uint16,16)*)(vec2)) + 1),	\
			(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int32l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int32l8((vector_typename(int32,8)*)(vec1),(vector_typename(int32,8)*)(vec2),								\
			(vector_typename(int32,8)*)(results));																											\
		vector_primitive_doz_int32l8((((vector_typename(int32,8)*)(vec1)) + 1),(((vector_typename(int32,8)*)(vec2)) + 1),			\
			(((vector_typename(int32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint32l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint32l8((vector_typename(uint32,8)*)(vec1),(vector_typename(uint32,8)*)(vec2),							\
			(vector_typename(uint32,8)*)(results));																										\
		vector_primitive_doz_uint32l8((((vector_typename(uint32,8)*)(vec1)) + 1),(((vector_typename(uint32,8)*)(vec2)) + 1),		\
			(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int64l8_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int64l4((vector_typename(int64,4)*)(vec1),(vector_typename(int64,4)*)(vec2),								\
			(vector_typename(int64,4)*)(results));																											\
		vector_primitive_doz_int64l4((((vector_typename(int64,4)*)(vec1)) + 1),(((vector_typename(int64,4)*)(vec2)) + 1),			\
			(((vector_typename(int64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint64l8_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint64l4((vector_typename(uint64,4)*)(vec1),(vector_typename(uint64,4)*)(vec2),							\
			(vector_typename(uint64,4)*)(results));																										\
		vector_primitive_doz_uint64l4((((vector_typename(uint64,4)*)(vec1)) + 1),(((vector_typename(uint64,4)*)(vec2)) + 1),		\
			(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int8l64(vec1,vec2,results)	vector_primitive_doz_int8l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint8l64(vec1,vec2,results)	vector_primitive_doz_uint8l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_int16l32(vec1,vec2,results)	vector_primitive_doz_int16l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint16l32(vec1,vec2,results)	vector_primitive_doz_uint16l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_int32l16(vec1,vec2,results)	vector_primitive_doz_int32l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint32l16(vec1,vec2,results)	vector_primitive_doz_uint32l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_int64l8(vec1,vec2,results)	vector_primitive_doz_int64l8_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint64l8(vec1,vec2,results)	vector_primitive_doz_uint64l8_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DOZ_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_1024BIT_INSTRUCTIONS__

#	define vector_primitive_doz_int8l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int8l64((vector_typename(int8,64)*)(vec1),(vector_typename(int8,64)*)(vec2),								\
			(vector_typename(int8,64)*)(results));																											\
		vector_primitive_doz_int8l64((((vector_typename(int8,64)*)(vec1)) + 1),(((vector_typename(int8,64)*)(vec2)) + 1),			\
			(((vector_typename(int8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint8l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint8l64((vector_typename(uint8,64)*)(vec1),(vector_typename(uint8,64)*)(vec2),							\
			(vector_typename(uint8,64)*)(results));																										\
		vector_primitive_doz_uint8l64((((vector_typename(uint8,64)*)(vec1)) + 1),(((vector_typename(uint8,64)*)(vec2)) + 1),		\
			(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int16l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int16l32((vector_typename(int16,32)*)(vec1),(vector_typename(int16,32)*)(vec2),							\
			(vector_typename(int16,32)*)(results));																										\
		vector_primitive_doz_int16l32((((vector_typename(int16,32)*)(vec1)) + 1),(((vector_typename(int16,32)*)(vec2)) + 1),		\
			(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint16l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint16l32((vector_typename(uint16,32)*)(vec1),(vector_typename(uint16,32)*)(vec2),						\
			(vector_typename(uint16,32)*)(results));																										\
		vector_primitive_doz_uint16l32((((vector_typename(uint16,32)*)(vec1)) + 1),(((vector_typename(uint16,32)*)(vec2)) + 1),	\
			(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int32l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int32l16((vector_typename(int32,16)*)(vec1),(vector_typename(int32,16)*)(vec2),							\
			(vector_typename(int32,16)*)(results));																										\
		vector_primitive_doz_int32l16((((vector_typename(int32,16)*)(vec1)) + 1),(((vector_typename(int32,16)*)(vec2)) + 1),		\
			(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint32l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint32l16((vector_typename(uint32,16)*)(vec1),(vector_typename(uint32,16)*)(vec2),						\
			(vector_typename(uint32,16)*)(results));																										\
		vector_primitive_doz_uint32l16((((vector_typename(uint32,16)*)(vec1)) + 1),(((vector_typename(uint32,16)*)(vec2)) + 1),	\
			(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int64l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int64l8((vector_typename(int64,8)*)(vec1),(vector_typename(int64,8)*)(vec2),								\
			(vector_typename(int64,8)*)(results));																											\
		vector_primitive_doz_int64l8((((vector_typename(int64,8)*)(vec1)) + 1),(((vector_typename(int64,8)*)(vec2)) + 1),			\
			(((vector_typename(int64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint64l16_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint64l8((vector_typename(uint64,8)*)(vec1),(vector_typename(uint64,8)*)(vec2),							\
			(vector_typename(uint64,8)*)(results));																										\
		vector_primitive_doz_uint64l8((((vector_typename(uint64,8)*)(vec1)) + 1),(((vector_typename(uint64,8)*)(vec2)) + 1),		\
			(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int8l128(vec1,vec2,results)	vector_primitive_doz_int8l128_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint8l128(vec1,vec2,results)	vector_primitive_doz_uint8l128_macro(vec1,vec2,results)
#	define vector_primitive_doz_int16l64(vec1,vec2,results)	vector_primitive_doz_int16l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint16l64(vec1,vec2,results)	vector_primitive_doz_uint16l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_int32l32(vec1,vec2,results)	vector_primitive_doz_int32l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint32l32(vec1,vec2,results)	vector_primitive_doz_uint32l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_int64l16(vec1,vec2,results)	vector_primitive_doz_int64l16_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint64l16(vec1,vec2,results)	vector_primitive_doz_uint64l16_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DOZ_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_2048BIT_INSTRUCTIONS__

#	define vector_primitive_doz_int8l256_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int8l128((vector_typename(int8,128)*)(vec1),(vector_typename(int8,128)*)(vec2),							\
			(vector_typename(int8,128)*)(results));																										\
		vector_primitive_doz_int8l128((((vector_typename(int8,128)*)(vec1)) + 1),(((vector_typename(int8,128)*)(vec2)) + 1),		\
			(((vector_typename(int8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint8l256_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint8l128((vector_typename(uint8,128)*)(vec1),(vector_typename(uint8,128)*)(vec2),						\
			(vector_typename(uint8,128)*)(results));																										\
		vector_primitive_doz_uint8l128((((vector_typename(uint8,128)*)(vec1)) + 1),(((vector_typename(uint8,128)*)(vec2)) + 1),	\
			(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int16l128_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int16l64((vector_typename(int16,64)*)(vec1),(vector_typename(int16,64)*)(vec2),							\
			(vector_typename(int16,64)*)(results));																										\
		vector_primitive_doz_int16l64((((vector_typename(int16,64)*)(vec1)) + 1),(((vector_typename(int16,64)*)(vec2)) + 1),		\
			(((vector_typename(int16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint16l128_macro(vec1,vec2,results)																				\
	{																																									\
		vector_primitive_doz_uint16l64((vector_typename(uint16,64)*)(vec1),(vector_typename(uint16,64)*)(vec2),						\
			(vector_typename(uint16,64)*)(results));																										\
		vector_primitive_doz_uint16l64((((vector_typename(uint16,64)*)(vec1)) + 1),(((vector_typename(uint16,64)*)(vec2)) + 1),	\
			(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int32l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int32l32((vector_typename(int32,32)*)(vec1),(vector_typename(int32,32)*)(vec2),							\
			(vector_typename(int32,32)*)(results));																										\
		vector_primitive_doz_int32l32((((vector_typename(int32,32)*)(vec1)) + 1),(((vector_typename(int32,32)*)(vec2)) + 1),		\
			(((vector_typename(int32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint32l64_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint32l32((vector_typename(uint32,32)*)(vec1),(vector_typename(uint32,32)*)(vec2),						\
			(vector_typename(uint32,32)*)(results));																										\
		vector_primitive_doz_uint32l32((((vector_typename(uint32,32)*)(vec1)) + 1),(((vector_typename(uint32,32)*)(vec2)) + 1),	\
			(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int64l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_int64l16((vector_typename(int64,16)*)(vec1),(vector_typename(int64,16)*)(vec2),							\
			(vector_typename(int64,16)*)(results));																										\
		vector_primitive_doz_int64l16((((vector_typename(int64,16)*)(vec1)) + 1),(((vector_typename(int64,16)*)(vec2)) + 1),		\
			(((vector_typename(int64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint64l32_macro(vec1,vec2,results)																					\
	{																																									\
		vector_primitive_doz_uint64l16((vector_typename(uint64,16)*)(vec1),(vector_typename(uint64,16)*)(vec2),						\
			(vector_typename(uint64,16)*)(results));																										\
		vector_primitive_doz_uint64l16((((vector_typename(uint64,16)*)(vec1)) + 1),(((vector_typename(uint64,16)*)(vec2)) + 1),	\
			(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int8l256(vec1,vec2,results)		vector_primitive_doz_int8l256_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint8l256(vec1,vec2,results)		vector_primitive_doz_uint8l256_macro(vec1,vec2,results)
#	define vector_primitive_doz_int16l128(vec1,vec2,results)		vector_primitive_doz_int16l128_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint16l128(vec1,vec2,results)	vector_primitive_doz_uint16l128_macro(vec1,vec2,results)
#	define vector_primitive_doz_int32l64(vec1,vec2,results)		vector_primitive_doz_int32l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint32l64(vec1,vec2,results)		vector_primitive_doz_uint32l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_int64l32(vec1,vec2,results)		vector_primitive_doz_int64l32_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint64l32(vec1,vec2,results)		vector_primitive_doz_uint64l32_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DOZ_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_DOZ_4096BIT_INSTRUCTIONS__

#	define vector_primitive_doz_int8l512_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_doz_int8l256((vector_typename(int8,256)*)(vec1),(vector_typename(int8,256)*)(vec2),								\
			(vector_typename(int8,256)*)(results));																											\
		vector_primitive_doz_int8l256((((vector_typename(int8,256)*)(vec1)) + 1),(((vector_typename(int8,256)*)(vec2)) + 1),			\
			(((vector_typename(int8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint8l512_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_doz_uint8l256((vector_typename(uint8,256)*)(vec1),(vector_typename(uint8,256)*)(vec2),							\
			(vector_typename(uint8,256)*)(results));																											\
		vector_primitive_doz_uint8l256((((vector_typename(uint8,256)*)(vec1)) + 1),(((vector_typename(uint8,256)*)(vec2)) + 1),		\
			(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int16l256_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_doz_int16l128((vector_typename(int16,128)*)(vec1),(vector_typename(int16,128)*)(vec2),							\
			(vector_typename(int16,128)*)(results));																											\
		vector_primitive_doz_int16l128((((vector_typename(int16,128)*)(vec1)) + 1),(((vector_typename(int16,128)*)(vec2)) + 1),		\
			(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint16l256_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_doz_uint16l128((vector_typename(uint16,128)*)(vec1),(vector_typename(uint16,128)*)(vec2),						\
			(vector_typename(uint16,128)*)(results));																											\
		vector_primitive_doz_uint16l128((((vector_typename(uint16,128)*)(vec1)) + 1),(((vector_typename(uint16,128)*)(vec2)) + 1),	\
			(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int32l128_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_doz_int32l64((vector_typename(int32,64)*)(vec1),(vector_typename(int32,64)*)(vec2),								\
			(vector_typename(int32,64)*)(results));																											\
		vector_primitive_doz_int32l64((((vector_typename(int32,64)*)(vec1)) + 1),(((vector_typename(int32,64)*)(vec2)) + 1),			\
			(((vector_typename(int32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint32l128_macro(vec1,vec2,results)																					\
	{																																										\
		vector_primitive_doz_uint32l64((vector_typename(uint32,64)*)(vec1),(vector_typename(uint32,64)*)(vec2),							\
			(vector_typename(uint32,64)*)(results));																											\
		vector_primitive_doz_uint32l64((((vector_typename(uint32,64)*)(vec1)) + 1),(((vector_typename(uint32,64)*)(vec2)) + 1),		\
			(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int64l64_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_doz_int64l32((vector_typename(int64,32)*)(vec1),(vector_typename(int64,32)*)(vec2),								\
			(vector_typename(int64,32)*)(results));																											\
		vector_primitive_doz_int64l32((((vector_typename(int64,32)*)(vec1)) + 1),(((vector_typename(int64,32)*)(vec2)) + 1),			\
			(((vector_typename(int64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_uint64l64_macro(vec1,vec2,results)																						\
	{																																										\
		vector_primitive_doz_uint64l32((vector_typename(uint64,32)*)(vec1),(vector_typename(uint64,32)*)(vec2),							\
			(vector_typename(uint64,32)*)(results));																											\
		vector_primitive_doz_uint64l32((((vector_typename(uint64,32)*)(vec1)) + 1),(((vector_typename(uint64,32)*)(vec2)) + 1),		\
			(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_doz_int8l512(vec1,vec2,results)		vector_primitive_doz_int8l512_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint8l512(vec1,vec2,results)		vector_primitive_doz_uint8l512_macro(vec1,vec2,results)
#	define vector_primitive_doz_int16l256(vec1,vec2,results)		vector_primitive_doz_int16l256_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint16l256(vec1,vec2,results)	vector_primitive_doz_uint16l256_macro(vec1,vec2,results)
#	define vector_primitive_doz_int32l128(vec1,vec2,results)		vector_primitive_doz_int32l128_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint32l128(vec1,vec2,results)	vector_primitive_doz_uint32l128_macro(vec1,vec2,results)
#	define vector_primitive_doz_int64l64(vec1,vec2,results)		vector_primitive_doz_int64l64_macro(vec1,vec2,results)
#	define vector_primitive_doz_uint64l64(vec1,vec2,results)		vector_primitive_doz_uint64l64_macro(vec1,vec2,results)

#endif /* !__ARCH_HAS_VECTORIZED_DOZ_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_doz_charl2			vector_primitive_doz_int8l2
#define vector_primitive_doz_ucharl2		vector_primitive_doz_uint8l2
#define vector_primitive_doz_shortl2		vector_primitive_doz_int16l2
#define vector_primitive_doz_ushortl2		vector_primitive_doz_uint16l2
#define vector_primitive_doz_intl2			vector_primitive_doz_int32l2
#define vector_primitive_doz_uintl2			vector_primitive_doz_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_doz_longl2		vector_primitive_doz_int64l2
#	define vector_primitive_doz_ulongl2		vector_primitive_doz_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl2		vector_primitive_doz_int32l2
#	define vector_primitive_doz_ulongl2		vector_primitive_doz_uint32l2
#endif

#define vector_primitive_doz_charl4			vector_primitive_doz_int8l4
#define vector_primitive_doz_ucharl4		vector_primitive_doz_uint8l4
#define vector_primitive_doz_shortl4		vector_primitive_doz_int16l4
#define vector_primitive_doz_ushortl4		vector_primitive_doz_uint16l4
#define vector_primitive_doz_intl4			vector_primitive_doz_int32l4
#define vector_primitive_doz_uintl4			vector_primitive_doz_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_doz_longl4		vector_primitive_doz_int64l4
#	define vector_primitive_doz_ulongl4		vector_primitive_doz_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl4		vector_primitive_doz_int32l4
#	define vector_primitive_doz_ulongl4		vector_primitive_doz_uint32l4
#endif

#define vector_primitive_doz_charl8			vector_primitive_doz_int8l8
#define vector_primitive_doz_ucharl8		vector_primitive_doz_uint8l8
#define vector_primitive_doz_shortl8		vector_primitive_doz_int16l8
#define vector_primitive_doz_ushortl8		vector_primitive_doz_uint16l8
#define vector_primitive_doz_intl8			vector_primitive_doz_int32l8
#define vector_primitive_doz_uintl8			vector_primitive_doz_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_doz_longl8		vector_primitive_doz_int64l8
#	define vector_primitive_doz_ulongl8		vector_primitive_doz_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl8		vector_primitive_doz_int32l8
#	define vector_primitive_doz_ulongl8		vector_primitive_doz_uint32l8
#endif

#define vector_primitive_doz_charl16		vector_primitive_doz_int8l16
#define vector_primitive_doz_ucharl16		vector_primitive_doz_uint8l16
#define vector_primitive_doz_shortl16		vector_primitive_doz_int16l16
#define vector_primitive_doz_ushortl16		vector_primitive_doz_uint16l16
#define vector_primitive_doz_intl16			vector_primitive_doz_int32l16
#define vector_primitive_doz_uintl16		vector_primitive_doz_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_doz_longl16		vector_primitive_doz_int64l16
#	define vector_primitive_doz_ulongl16	vector_primitive_doz_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl16		vector_primitive_doz_int32l16
#	define vector_primitive_doz_ulongl16	vector_primitive_doz_uint32l16
#endif

#define vector_primitive_doz_charl32		vector_primitive_doz_int8l32
#define vector_primitive_doz_ucharl32		vector_primitive_doz_uint8l32
#define vector_primitive_doz_shortl32		vector_primitive_doz_int16l32
#define vector_primitive_doz_ushortl32		vector_primitive_doz_uint16l32
#define vector_primitive_doz_intl32			vector_primitive_doz_int32l32
#define vector_primitive_doz_uintl32		vector_primitive_doz_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_doz_longl32		vector_primitive_doz_int64l32
#	define vector_primitive_doz_ulongl32	vector_primitive_doz_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl32		vector_primitive_doz_int32l32
#	define vector_primitive_doz_ulongl32	vector_primitive_doz_uint32l32
#endif

#define vector_primitive_doz_charl64		vector_primitive_doz_int8l64
#define vector_primitive_doz_ucharl64		vector_primitive_doz_uint8l64
#define vector_primitive_doz_shortl64		vector_primitive_doz_int16l64
#define vector_primitive_doz_ushortl64		vector_primitive_doz_uint16l64
#define vector_primitive_doz_intl64			vector_primitive_doz_int32l64
#define vector_primitive_doz_uintl64		vector_primitive_doz_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_doz_longl64		vector_primitive_doz_int64l64
#	define vector_primitive_doz_ulongl64	vector_primitive_doz_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl64		vector_primitive_doz_int32l64
#	define vector_primitive_doz_ulongl64	vector_primitive_doz_uint32l64
#endif

#define vector_primitive_doz_charl128		vector_primitive_doz_int8l128
#define vector_primitive_doz_ucharl128		vector_primitive_doz_uint8l128
#define vector_primitive_doz_shortl128		vector_primitive_doz_int16l128
#define vector_primitive_doz_ushortl128	vector_primitive_doz_uint16l128
#define vector_primitive_doz_intl128		vector_primitive_doz_int32l128
#define vector_primitive_doz_uintl128		vector_primitive_doz_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_doz_longl128	vector_primitive_doz_int32l128
#	define vector_primitive_doz_ulongl128	vector_primitive_doz_uint32l128
#endif

#define vector_primitive_doz_charl256		vector_primitive_doz_int8l256
#define vector_primitive_doz_ucharl256		vector_primitive_doz_uint8l256
#define vector_primitive_doz_shortl256		vector_primitive_doz_int16l256
#define vector_primitive_doz_ushortl256	vector_primitive_doz_uint16l256

#define vector_primitive_doz_charl64		vector_primitive_doz_int8l64
#define vector_primitive_doz_ucharl64		vector_primitive_doz_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define dozv_s8l2		vector_primitive_doz_int8l2
#define dozv_s16l2	vector_primitive_doz_int16l2
#define dozv_s32l2	vector_primitive_doz_int32l2
#define dozv_s8l4		vector_primitive_doz_int8l4
#define dozv_s16l4	vector_primitive_doz_int16l4
#define dozv_s8l8		vector_primitive_doz_int8l8
#define dozv_u8l2		vector_primitive_doz_uint8l2
#define dozv_u16l2	vector_primitive_doz_uint16l2
#define dozv_u32l2	vector_primitive_doz_uint32l2
#define dozv_u8l4		vector_primitive_doz_uint8l4
#define dozv_u16l4	vector_primitive_doz_uint16l4
#define dozv_u8l8		vector_primitive_doz_uint8l8

#define dozv_s8l16	vector_primitive_doz_int8l16
#define dozv_s16l8	vector_primitive_doz_int16l8
#define dozv_s32l4	vector_primitive_doz_int32l4
#define dozv_s64l2	vector_primitive_doz_int64l2
#define dozv_u8l16	vector_primitive_doz_uint8l16
#define dozv_u16l8	vector_primitive_doz_uint16l8
#define dozv_u32l4	vector_primitive_doz_uint32l4
#define dozv_u64l2	vector_primitive_doz_uint64l2

#define dozv_s8l32	vector_primitive_doz_int8l32
#define dozv_u8l32	vector_primitive_doz_uint8l32
#define dozv_s16l16	vector_primitive_doz_int16l16
#define dozv_u16l16	vector_primitive_doz_uint16l16
#define dozv_s32l8	vector_primitive_doz_int32l8
#define dozv_u32l8	vector_primitive_doz_uint32l8
#define dozv_s64l4	vector_primitive_doz_int64l4
#define dozv_u64l4	vector_primitive_doz_uint64l4

#define dozv_s8l64	vector_primitive_doz_int8l64
#define dozv_u8l64	vector_primitive_doz_uint8l64
#define dozv_s16l32	vector_primitive_doz_int16l32
#define dozv_u16l32	vector_primitive_doz_uint16l32
#define dozv_s32l16	vector_primitive_doz_int32l16
#define dozv_u32l16	vector_primitive_doz_uint32l16
#define dozv_s64l8	vector_primitive_doz_int64l8
#define dozv_u64l8	vector_primitive_doz_uint64l8

#define dozv_s8l128	vector_primitive_doz_int8l128
#define dozv_u8l128	vector_primitive_doz_uint8l128
#define dozv_s16l64	vector_primitive_doz_int16l64
#define dozv_u16l64	vector_primitive_doz_uint16l64
#define dozv_s32l32	vector_primitive_doz_int32l32
#define dozv_u32l32	vector_primitive_doz_uint32l32
#define dozv_s64l16	vector_primitive_doz_int64l16
#define dozv_u64l16	vector_primitive_doz_uint64l16

#define dozv_s8l256	vector_primitive_doz_int8l256
#define dozv_u8l256	vector_primitive_doz_uint8l256
#define dozv_s16l128	vector_primitive_doz_int16l128
#define dozv_u16l128	vector_primitive_doz_uint16l128
#define dozv_s32l64	vector_primitive_doz_int32l64
#define dozv_u32l64	vector_primitive_doz_uint32l64
#define dozv_s64l32	vector_primitive_doz_int64l32
#define dozv_u64l32	vector_primitive_doz_uint64l32

#define dozv_s8l512	vector_primitive_doz_int8l512
#define dozv_u8l512	vector_primitive_doz_uint8l512
#define dozv_s16l256	vector_primitive_doz_int16l256
#define dozv_u16l256	vector_primitive_doz_uint16l256
#define dozv_s32l128	vector_primitive_doz_int32l128
#define dozv_u32l128	vector_primitive_doz_uint32l128
#define dozv_s64l64	vector_primitive_doz_int64l64
#define dozv_u64l64	vector_primitive_doz_uint64l64

#define dozv_charl2			vector_primitive_doz_charl2
#define dozv_ucharl2			vector_primitive_doz_ucharl2
#define dozv_shortl2			vector_primitive_doz_shortl2
#define dozv_ushortl2		vector_primitive_doz_ushortl2
#define dozv_intl2			vector_primitive_doz_intl2
#define dozv_uintl2			vector_primitive_doz_uintl2
#define dozv_longl2			vector_primitive_doz_longl2
#define dozv_ulongl2			vector_primitive_doz_ulongl2
#define dozv_longlongl2		vector_primitive_doz_longlongl2
#define dozv_ulonglongl2	vector_primitive_doz_ulonglongl2

#define dozv_charl4			vector_primitive_doz_charl4
#define dozv_ucharl4			vector_primitive_doz_ucharl4
#define dozv_shortl4			vector_primitive_doz_shortl4
#define dozv_ushortl4		vector_primitive_doz_ushortl4
#define dozv_intl4			vector_primitive_doz_intl4
#define dozv_uintl4			vector_primitive_doz_uintl4
#define dozv_longl4			vector_primitive_doz_longl4
#define dozv_ulongl4			vector_primitive_doz_ulongl4
#define dozv_longlongl4		vector_primitive_doz_longlongl4
#define dozv_ulonglongl4	vector_primitive_doz_ulonglongl4

#define dozv_charl8			vector_primitive_doz_charl8
#define dozv_ucharl8			vector_primitive_doz_ucharl8
#define dozv_shortl8			vector_primitive_doz_shortl8
#define dozv_ushortl8		vector_primitive_doz_ushortl8
#define dozv_intl8			vector_primitive_doz_intl8
#define dozv_uintl8			vector_primitive_doz_uintl8
#define dozv_longl8			vector_primitive_doz_longl8
#define dozv_ulongl8			vector_primitive_doz_ulongl8
#define dozv_longlongl8		vector_primitive_doz_longlongl8
#define dozv_ulonglongl8	vector_primitive_doz_ulonglongl8

#define dozv_charl16			vector_primitive_doz_charl16
#define dozv_ucharl16		vector_primitive_doz_ucharl16
#define dozv_shortl16		vector_primitive_doz_shortl16
#define dozv_ushortl16		vector_primitive_doz_ushortl16
#define dozv_intl16			vector_primitive_doz_intl16
#define dozv_uintl16			vector_primitive_doz_uintl16
#define dozv_longl16			vector_primitive_doz_longl16
#define dozv_ulongl16		vector_primitive_doz_ulongl16
#define dozv_longlongl16	vector_primitive_doz_longlongl16
#define dozv_ulonglongl16	vector_primitive_doz_ulonglongl16

#define dozv_charl32			vector_primitive_doz_charl32
#define dozv_ucharl32		vector_primitive_doz_ucharl32
#define dozv_shortl32		vector_primitive_doz_shortl32
#define dozv_ushortl32		vector_primitive_doz_ushortl32
#define dozv_intl32			vector_primitive_doz_intl32
#define dozv_uintl32			vector_primitive_doz_uintl32
#define dozv_longl32			vector_primitive_doz_longl32
#define dozv_ulongl32		vector_primitive_doz_ulongl32
#define dozv_longlongl32	vector_primitive_doz_longlongl32
#define dozv_ulonglongl32	vector_primitive_doz_ulonglongl32

#define dozv_charl64			vector_primitive_doz_charl64
#define dozv_ucharl64		vector_primitive_doz_ucharl64
#define dozv_shortl64		vector_primitive_doz_shortl64
#define dozv_ushortl64		vector_primitive_doz_ushortl64
#define dozv_intl64			vector_primitive_doz_intl64
#define dozv_uintl64			vector_primitive_doz_uintl64
#define dozv_longl64			vector_primitive_doz_longl64
#define dozv_ulongl64		vector_primitive_doz_ulongl64
#define dozv_longlongl64	vector_primitive_doz_longlongl64
#define dozv_ulonglongl64	vector_primitive_doz_ulonglongl64

#define dozv_charl128		vector_primitive_doz_charl128
#define dozv_ucharl128		vector_primitive_doz_ucharl128
#define dozv_shortl128		vector_primitive_doz_shortl128
#define dozv_ushortl128		vector_primitive_doz_ushortl128
#define dozv_intl128			vector_primitive_doz_intl128
#define dozv_uintl128		vector_primitive_doz_uintl128
#define dozv_longl128		vector_primitive_doz_longl128
#define dozv_ulongl128		vector_primitive_doz_ulongl128

#define dozv_charl256		vector_primitive_doz_charl256
#define dozv_ucharl256		vector_primitive_doz_ucharl256
#define dozv_shortl256		vector_primitive_doz_shortl256
#define dozv_ushortl256		vector_primitive_doz_ushortl256

#define dozv_charl512		vector_primitive_doz_charl512
#define dozv_ucharl512		vector_primitive_doz_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dozvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized DOZ (Difference Or Zero) function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vec1, @vec2 - The two vectors to doz.
 * Return        : @results     - The vector to hold the results of doz(@vec1,@vec2).
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl8(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl8(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl4(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl4(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl2(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl2(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl16(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl16(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl8(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl8(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl4(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl4(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl32(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl32(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl16(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl16(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl8(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl8(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl64(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl64(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl32(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl32(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl16(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl16(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl128(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl128(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl64(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl64(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl32(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl32(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl256(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl256(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl128(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl128(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl64(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl64(vec1, vec2, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
dozvc (const vector_typeof(char)* vec1, const vector_typeof(char)* vec2, vector_typeof(char)* results)
	{ dozv_charl512(vec1, vec2, results); }

static inline void
dozvuc (const vector_typeof(uchar)* vec1, const vector_typeof(uchar)* vec2, vector_typeof(uchar)* results)
	{ dozv_ucharl512(vec1, vec2, results); }

static inline void
dozvs (const vector_typeof(short)* vec1, const vector_typeof(short)* vec2, vector_typeof(short)* results)
	{ dozv_shortl256(vec1, vec2, results); }

static inline void
dozvus (const vector_typeof(ushort)* vec1, const vector_typeof(ushort)* vec2, vector_typeof(ushort)* results)
	{ dozv_ushortl256(vec1, vec2, results); }

static inline void
dozvi (const vector_typeof(int)* vec1, const vector_typeof(int)* vec2, vector_typeof(int)* results)
	{ dozv_intl128(vec1, vec2, results); }

static inline void
dozvui (const vector_typeof(uint)* vec1, const vector_typeof(uint)* vec2, vector_typeof(uint)* results)
	{ dozv_uintl128(vec1, vec2, results); }

#endif

static inline void
dozvl (const vector_typeof(long)* vec1, const vector_typeof(long)* vec2, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_doz_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	dozv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	dozv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	dozv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	dozv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	dozv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	dozv_longl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	dozv_longl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	dozv_longl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	dozv_longl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	dozv_longl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	dozv_longl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	dozv_longl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	dozv_longl128(vec1, vec2, results);
#	endif
#endif
}

static inline void
dozvul (const vector_typeof(ulong)* vec1, const vector_typeof(ulong)* vec2, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_doz_l1(vec1,vec2,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	dozv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	dozv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	dozv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	dozv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	dozv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	dozv_ulongl64(vec1, vec2, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	dozv_ulongl2(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	dozv_ulongl4(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	dozv_ulongl8(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	dozv_ulongl16(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	dozv_ulongl32(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	dozv_ulongl64(vec1, vec2, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	dozv_ulongl128(vec1, vec2, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_DOZ_H__ */
