
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_cmpeq.h                                                       **
 **  Description: Vector cmpeq (x,y) primitives.                                                  **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_CMPEQ_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_CMPEQ_H__ __FILE__

#include <types.h>
#include <vectorization/vector_utility_macros.h>
#include <architecture/primitives.h>
#include <utilities/round_up_down.h>
#include <debugging/function_invariants.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_64BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int8,2) (a,b,c)
#	define vector_primitive_cmpeq_int16l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int16,2) (a,b,c)
#	define vector_primitive_cmpeq_int32l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int32,2) (a,b,c)
#	define vector_primitive_cmpeq_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int8,4) (a,b,c)
#	define vector_primitive_cmpeq_int16l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int16,4) (a,b,c)
#	define vector_primitive_cmpeq_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int8,8) (a,b,c)
#	define vector_primitive_cmpeq_uint8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,2) (a,b,c)
#	define vector_primitive_cmpeq_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,2) (a,b,c)
#	define vector_primitive_cmpeq_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,2) (a,b,c)
#	define vector_primitive_cmpeq_uint8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,4) (a,b,c)
#	define vector_primitive_cmpeq_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,4) (a,b,c)
#	define vector_primitive_cmpeq_uint8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_64BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,2) (a,b,c)
#	define vector_primitive_cmpeq_int16l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,2) (a,b,c)
#	define vector_primitive_cmpeq_int32l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,2) (a,b,c)
#	define vector_primitive_cmpeq_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,4) (a,b,c)
#	define vector_primitive_cmpeq_int16l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,4) (a,b,c)
#	define vector_primitive_cmpeq_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,8) (a,b,c)
#	define vector_primitive_cmpeq_uint8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,2) (a,b,c)
#	define vector_primitive_cmpeq_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,2) (a,b,c)
#	define vector_primitive_cmpeq_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,2) (a,b,c)
#	define vector_primitive_cmpeq_uint8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,4) (a,b,c)
#	define vector_primitive_cmpeq_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,4) (a,b,c)
#	define vector_primitive_cmpeq_uint8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_128BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int8,16) (a,b,c)
#	define vector_primitive_cmpeq_int16l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int16,8) (a,b,c)
#	define vector_primitive_cmpeq_int32l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int32,4) (a,b,c)
#	define vector_primitive_cmpeq_int64l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int64,2) (a,b,c)
#	define vector_primitive_cmpeq_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,16) (a,b,c)
#	define vector_primitive_cmpeq_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,8) (a,b,c)
#	define vector_primitive_cmpeq_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,4) (a,b,c)
#	define vector_primitive_cmpeq_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_128BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,16) (a,b,c)
#	define vector_primitive_cmpeq_int16l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,8) (a,b,c)
#	define vector_primitive_cmpeq_int32l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,4) (a,b,c)
#	define vector_primitive_cmpeq_int64l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int64,2) (a,b,c)
#	define vector_primitive_cmpeq_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,16) (a,b,c)
#	define vector_primitive_cmpeq_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,8) (a,b,c)
#	define vector_primitive_cmpeq_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,4) (a,b,c)
#	define vector_primitive_cmpeq_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_256BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int8,32) (a,b,c)
#	define vector_primitive_cmpeq_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int16,16) (a,b,c)
#	define vector_primitive_cmpeq_int32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int32,8) (a,b,c)
#	define vector_primitive_cmpeq_int64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int64,4) (a,b,c)
#	define vector_primitive_cmpeq_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,32) (a,b,c)
#	define vector_primitive_cmpeq_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,16) (a,b,c)
#	define vector_primitive_cmpeq_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,8) (a,b,c)
#	define vector_primitive_cmpeq_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_256BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,32) (a,b,c)
#	define vector_primitive_cmpeq_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,16) (a,b,c)
#	define vector_primitive_cmpeq_int32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,8) (a,b,c)
#	define vector_primitive_cmpeq_int64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int64,4) (a,b,c)
#	define vector_primitive_cmpeq_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,32) (a,b,c)
#	define vector_primitive_cmpeq_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,16) (a,b,c)
#	define vector_primitive_cmpeq_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,8) (a,b,c)
#	define vector_primitive_cmpeq_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_512BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int8,64) (a,b,c)
#	define vector_primitive_cmpeq_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int16,32) (a,b,c)
#	define vector_primitive_cmpeq_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int32,16) (a,b,c)
#	define vector_primitive_cmpeq_int64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmpeq,int64,8) (a,b,c)
#	define vector_primitive_cmpeq_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,64) (a,b,c)
#	define vector_primitive_cmpeq_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,32) (a,b,c)
#	define vector_primitive_cmpeq_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,16) (a,b,c)
#	define vector_primitive_cmpeq_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_512BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,64) (a,b,c)
#	define vector_primitive_cmpeq_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,32) (a,b,c)
#	define vector_primitive_cmpeq_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,16) (a,b,c)
#	define vector_primitive_cmpeq_int64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmpeq,int64,8) (a,b,c)
#	define vector_primitive_cmpeq_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,64) (a,b,c)
#	define vector_primitive_cmpeq_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,32) (a,b,c)
#	define vector_primitive_cmpeq_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,16) (a,b,c)
#	define vector_primitive_cmpeq_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_512BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_1024BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int8,128) (a,b,c)
#	define vector_primitive_cmpeq_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int16,64) (a,b,c)
#	define vector_primitive_cmpeq_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int32,32) (a,b,c)
#	define vector_primitive_cmpeq_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int64,16) (a,b,c)
#	define vector_primitive_cmpeq_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,128) (a,b,c)
#	define vector_primitive_cmpeq_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,64) (a,b,c)
#	define vector_primitive_cmpeq_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,32) (a,b,c)
#	define vector_primitive_cmpeq_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_1024BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,128) (a,b,c)
#	define vector_primitive_cmpeq_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,64) (a,b,c)
#	define vector_primitive_cmpeq_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,32) (a,b,c)
#	define vector_primitive_cmpeq_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int64,16) (a,b,c)
#	define vector_primitive_cmpeq_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,128) (a,b,c)
#	define vector_primitive_cmpeq_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,64) (a,b,c)
#	define vector_primitive_cmpeq_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,32) (a,b,c)
#	define vector_primitive_cmpeq_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_1024BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_2048BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int8,256) (a,b,c)
#	define vector_primitive_cmpeq_int16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int16,128) (a,b,c)
#	define vector_primitive_cmpeq_int32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int32,64) (a,b,c)
#	define vector_primitive_cmpeq_int64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int64,32) (a,b,c)
#	define vector_primitive_cmpeq_uint8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,256) (a,b,c)
#	define vector_primitive_cmpeq_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,128) (a,b,c)
#	define vector_primitive_cmpeq_uint32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,64) (a,b,c)
#	define vector_primitive_cmpeq_uint64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_2048BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,256) (a,b,c)
#	define vector_primitive_cmpeq_int16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,128) (a,b,c)
#	define vector_primitive_cmpeq_int32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,64) (a,b,c)
#	define vector_primitive_cmpeq_int64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int64,32) (a,b,c)
#	define vector_primitive_cmpeq_uint8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,256) (a,b,c)
#	define vector_primitive_cmpeq_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,128) (a,b,c)
#	define vector_primitive_cmpeq_uint32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,64) (a,b,c)
#	define vector_primitive_cmpeq_uint64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_2048BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPEQ_4096BIT_INSTRUCTIONS__
#	define vector_primitive_cmpeq_int8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int8,512) (a,b,c)
#	define vector_primitive_cmpeq_int16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int16,256) (a,b,c)
#	define vector_primitive_cmpeq_int32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int32,128) (a,b,c)
#	define vector_primitive_cmpeq_int64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,int64,64) (a,b,c)
#	define vector_primitive_cmpeq_uint8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint8,512) (a,b,c)
#	define vector_primitive_cmpeq_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint16,256) (a,b,c)
#	define vector_primitive_cmpeq_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint32,128) (a,b,c)
#	define vector_primitive_cmpeq_uint64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmpeq,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_CMPEQ_4096BIT_INTRINSICS__)
#	define vector_primitive_cmpeq_int8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int8,512) (a,b,c)
#	define vector_primitive_cmpeq_int16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int16,256) (a,b,c)
#	define vector_primitive_cmpeq_int32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int32,128) (a,b,c)
#	define vector_primitive_cmpeq_int64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,int64,64) (a,b,c)
#	define vector_primitive_cmpeq_uint8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint8,512) (a,b,c)
#	define vector_primitive_cmpeq_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint16,256) (a,b,c)
#	define vector_primitive_cmpeq_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint32,128) (a,b,c)
#	define vector_primitive_cmpeq_uint64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmpeq,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPEQ_4096BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_CMPEQ_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define generic_cmpeq_l1(v1,v2,type,index,shift,tag)												\
	(((type)(((v1)->tag[index]) == ((v2)->tag[index]))) << (shift))

#define generic_cmpeq_l2(v1,v2,type,index,shift,tag)												\
	(((type)(((v1)->tag[index]) == ((v2)->tag[index])) << (shift)) |							\
	((type)(((v1)->tag[(index) + 1]) == ((v2)->tag[(index) + 1])) << ((shift) + 1)))

#define generic_cmpeq_l4(v1,v2,type,index,shift,tag)																					\
	generic_cmpeq_l2(v1,v2,type,index,shift,tag) | generic_cmpeq_l2(v1,v2,type,((index) + 2),((shift) + 2),tag)

#define generic_cmpeq_l8(v1,v2,type,index,shift,tag)																					\
	generic_cmpeq_l4(v1,v2,type,index,shift,tag) | generic_cmpeq_l4(v1,v2,type,((index) + 4),((shift) + 4),tag)

#define generic_cmpeq_l16(v1,v2,type,index,shift,tag)																					\
	generic_cmpeq_l8(v1,v2,type,index,shift,tag) | generic_cmpeq_l8(v1,v2,type,((index) + 8),((shift) + 8),tag)

#define generic_cmpeq_l32(v1,v2,type,index,shift,tag)																					\
	generic_cmpeq_l16(v1,v2,type,index,shift,tag) | generic_cmpeq_l16(v1,v2,type,((index) + 16),((shift) + 16),tag)

#define generic_cmpeq_l64(v1,v2,type,index,shift,tag)																					\
	generic_cmpeq_l32(v1,v2,type,index,shift,tag) | generic_cmpeq_l32(v1,v2,type,((index) + 32),((shift) + 32),tag)

#define vector_primitive_cmpeq_l1(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |= generic_cmpeq_l1(v1,v2,type,index,shift,tag)

#define vector_primitive_cmpeq_l2(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |= generic_cmpeq_l2(v1,v2,type,index,shift,tag)

#define vector_primitive_cmpeq_l4(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |=  generic_cmpeq_l4(v1,v2,type,index,shift,tag)

#define vector_primitive_cmpeq_l8(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |=  generic_cmpeq_l8(v1,v2,type,index,shift,tag)

#define vector_primitive_cmpeq_l16(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |=  generic_cmpeq_l16(v1,v2,type,index,shift,tag)

#define vector_primitive_cmpeq_l32(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |=  generic_cmpeq_l32(v1,v2,type,index,shift,tag)

#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_l64(v1,v2,type,results_bitmap,index,shift,tag)	\
		(results_bitmap)[0] |=  generic_cmpeq_l64(v1,v2,type,index,shift,tag)
#else
#	define vector_primitive_cmpeq_l64(v1,v2,type,results_bitmap,index,shift,tag)					\
	{																														\
		(results_bitmap)[0] |=  generic_cmpeq_l32(v1,v2,type,index,shift,tag);						\
		(results_bitmap)[1] |=  generic_cmpeq_l32(v1,v2,type,((index) + 32),shift,tag);			\
	}
#endif

#define vector_primitive_cmpeq_l128(vec1,vec2,type,results_bitmap,index,shift,tag)						\
	{																																\
		vector_primitive_cmpeq_l64(vec1,vec2,type,results_bitmap,index,shift,tag);							\
		vector_primitive_cmpeq_l64(vec1,vec2,type,((results_bitmap) + 2),((index) + 32),shift,tag);	\
	}

#define vector_primitive_cmpeq_l256(vec1,vec2,type,results_bitmap,index,shift,tag)						\
	{																																\
		vector_primitive_cmpeq_l128(vec1,vec2,type,results_bitmap,index,shift,tag);						\
		vector_primitive_cmpeq_l128(vec1,vec2,type,((results_bitmap) + 4),((index) + 64),shift,tag);	\
	}

#define vector_primitive_cmpeq_l512(vec1,vec2,type,results_bitmap,index,shift,tag)							\
	{																																	\
		vector_primitive_cmpeq_l256(vec1,vec2,type,results_bitmap,index,shift,tag);							\
		vector_primitive_cmpeq_l256(vec1,vec2,type,((results_bitmap) + 6),((index) + 128),shift,tag);	\
	}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_64BIT_INSTRUCTIONS__

#	define vector_primitive_cmpeq_int8l2(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#	define vector_primitive_cmpeq_int16l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#	define vector_primitive_cmpeq_int32l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#	define vector_primitive_cmpeq_uint8l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#	define vector_primitive_cmpeq_uint16l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#	define vector_primitive_cmpeq_uint32l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#	define vector_primitive_cmpeq_int8l4(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#	define vector_primitive_cmpeq_int16l4(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#	define vector_primitive_cmpeq_uint8l4(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#	define vector_primitive_cmpeq_uint16l4(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#	define vector_primitive_cmpeq_int8l8(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#	define vector_primitive_cmpeq_uint8l8(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_128BIT_INSTRUCTIONS__

#	ifndef __ARCH_HAS_VECTORIZED_CMPEQ_64BIT_INSTRUCTIONS__

#		define vector_primitive_cmpeq_int8l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l16(vec1,vec2,uint16_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint8l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l16(vec1,vec2,uint16_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int16l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint16l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int32l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint32l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#	else

#		define vector_primitive_cmpeq_int8l16_macro(vec1,vec2,results_bitmap)																\
		{																																							\
			vector_primitive_cmpeq_int8l8((vector_typename(int8,8)*)(vec1),(vector_typename(int8,8)*)(vec2),						\
				(uint8_t*)(results_bitmap));																												\
			vector_primitive_cmpeq_int8l8((((vector_typename(int8,8)*)(vec1)) + 1),(((vector_typename(int8,8)*)(vec2)) + 1),	\
				(((uint8_t*)(results_bitmap)) + 1));																									\
		}

#		define vector_primitive_cmpeq_uint8l16_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_uint8l8((vector_typename(uint8,8)*)(vec1),(vector_typename(uint8,8)*)(vec2),						\
				(uint8_t*)(results_bitmap));																													\
			vector_primitive_cmpeq_uint8l8((((vector_typename(uint8,8)*)(vec1)) + 1),(((vector_typename(uint8,8)*)(vec2)) + 1),	\
				((uint8_t*)(results_bitmap) + 1));																											\
		}

#		define vector_primitive_cmpeq_int16l8_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_int16l4((vector_typename(int16,4)*)(vec1),(vector_typename(int16,4)*)(vec2),							\
				results_bitmap);																																		\
			vector_primitive_cmpeq_int16l4((((vector_typename(int16,4)*)(vec1)) + 1),(((vector_typename(int16,4)*)(vec2)) + 1),		\
				(results_bitmap) + 1);																																\
		}

#		define vector_primitive_cmpeq_uint16l8_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint16l4((vector_typename(uint16,4)*)(vec1),(vector_typename(uint16,4)*)(vec2),						\
				results_bitmap);																																		\
			vector_primitive_cmpeq_uint16l4((((vector_typename(uint16,4)*)(vec1)) + 1),(((vector_typename(uint16,4)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																																\
		}

#		define vector_primitive_cmpeq_int32l4_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int32l2((vector_typename(int32,2)*)(vec1),(vector_typename(int32,2)*)(vec2),						\
				results_bitmap);																																	\
			vector_primitive_cmpeq_int32l2((((vector_typename(int32,2)*)(vec1)) + 1),(((vector_typename(int32,2)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																															\
		}

#		define vector_primitive_cmpeq_uint32l4_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint32l2((vector_typename(uint32,2)*)(vec1),(vector_typename(uint32,2)*)(vec2),						\
				results_bitmap);																																		\
			vector_primitive_cmpeq_uint32l2((((vector_typename(uint32,2)*)(vec1)) + 1),(((vector_typename(uint32,2)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																																\
		}

#		define vector_primitive_cmpeq_int64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2((vec1),(vec2),uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l2((vec1),(vec2),uint8_t,results_bitmap,0,0,u)

#	endif

#define vector_primitive_cmpeq_int8l16(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int8l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint8l16(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint8l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_int16l8(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int16l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint16l8(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint16l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_int32l4(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int32l4_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint32l4(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint32l4_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_int64l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int64l2_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint64l2(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint64l2_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_256BIT_INSTRUCTIONS__

#	ifndef __ARCH_HAS_VECTORIZED_CMPEQ_128BIT_INSTRUCTIONS__

#		define vector_primitive_cmpeq_int8l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l32(vec1,vec2,uint32_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint8l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l32(vec1,vec2,uint32_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int16l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l16(vec1,vec2,uint16_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint16l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l16(vec1,vec2,uint16_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int32l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint32l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int64l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint64l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l4(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#	else

#		define vector_primitive_cmpeq_int8l32_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int8l16((vector_typename(int8,16)*)(vec1),(vector_typename(int8,16)*)(vec2),						\
				(uint16_t*)(results_bitmap));																													\
			vector_primitive_cmpeq_int8l16((((vector_typename(int8,16)*)(vec1)) + 1),(((vector_typename(int8,16)*)(vec2)) + 1),	\
				(((uint16_t*)(results_bitmap)) + 1));																										\
		}

#		define vector_primitive_cmpeq_uint8l32_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint8l16((vector_typename(uint8,16)*)(vec1),(vector_typename(uint8,16)*)(vec2),						\
				(uint16_t*)(results_bitmap));																														\
			vector_primitive_cmpeq_uint8l16((((vector_typename(uint8,16)*)(vec1)) + 1),(((vector_typename(uint8,16)*)(vec2)) + 1),	\
				(((uint16_t*)(results_bitmap)) + 1))
		}

#		define vector_primitive_cmpeq_int16l16_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int16l8((vector_typename(int16,8)*)(vec1),(vector_typename(int16,8)*)(vec2),						\
				(uint8_t*)(results_bitmap));																													\
			vector_primitive_cmpeq_int16l8((((vector_typename(int16,8)*)(vec1)) + 1),(((vector_typename(int16,8)*)(vec2)) + 1),	\
				(((uint8_t*)(results_bitmap)) + 1));																										\
		}

#		define vector_primitive_cmpeq_uint16l16_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint16l8((vector_typename(uint16,8)*)(vec1),(vector_typename(uint16,8)*)(vec2),						\
				(uint8_t*)(results_bitmap));																														\
			vector_primitive_cmpeq_uint16l8((((vector_typename(uint16,8)*)(vec1)) + 1),(((vector_typename(uint16,8)*)(vec2)) + 1),	\
				(((uint8_t*)(results_bitmap)) + 1));																											\
		}

#		define vector_primitive_cmpeq_int32l8_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int32l4((vector_typename(int32,4)*)(vec1),(vector_typename(int32,4)*)(vec2),						\
				results_bitmap);																																	\
			vector_primitive_cmpeq_int32l4((((vector_typename(int32,4)*)(vec1)) + 1),(((vector_typename(int32,4)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																															\
		}

#		define vector_primitive_cmpeq_uint32l8_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint32l4((vector_typename(uint32,4)*)(vec1),(vector_typename(uint32,4)*)(vec2),						\
				results_bitmap);																																		\
			vector_primitive_cmpeq_uint32l4((((vector_typename(uint32,4)*)(vec1)) + 1),(((vector_typename(uint32,4)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																																\
		}

#		define vector_primitive_cmpeq_int64l4_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int64l2((vector_typename(int64,2)*)(vec1),(vector_typename(int64,2)*)(vec2),						\
				results_bitmap);																																	\
			vector_primitive_cmpeq_int64l2((((vector_typename(int64,2)*)(vec1)) + 1),(((vector_typename(int64,2)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																															\
		}

#		define vector_primitive_cmpeq_uint64l4_macro((vec1),(vec2),results_bitmap)																	\
		{																																									\
			vector_primitive_cmpeq_uint64l2((vector_typename(uint64,2)*)(vec1),(vector_typename(uint64,2)*)(vec2),						\
				results_bitmap);																																		\
			vector_primitive_cmpeq_uint64l2((((vector_typename(uint64,2)*)(vec1)) + 1),(((vector_typename(uint64,2)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																																\
		}

#	endif

#define vector_primitive_cmpeq_int8l32(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int8l32_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint8l32(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint8l32_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_int16l16(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int16l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint16l16(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint16l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_int32l8(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int32l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint32l8(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint32l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_int64l4(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int64l4_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmpeq_uint64l4(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint64l4_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_512BIT_INSTRUCTIONS__

#	ifndef __ARCH_HAS_VECTORIZED_CMPEQ_256BIT_INSTRUCTIONS__

#		define vector_primitive_cmpeq_int8l64_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l64(vec1,vec2,uint64_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint8l64_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l64(vec1,vec2,uint64_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int16l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l32(vec1,vec2,uint32_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint16l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l32(vec1,vec2,uint32_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int32l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l16(vec1,vec2,uint16_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint32l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l16(vec1,vec2,uint16_t,results_bitmap,0,0,u)
#		define vector_primitive_cmpeq_int64l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmpeq_uint64l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#	else

#		define vector_primitive_cmpeq_int8l64_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int8l32((vector_typename(int8,32)*)(vec1),(vector_typename(int8,32)*)(vec2),						\
				(uint32_t*)(results_bitmap));																													\
			vector_primitive_cmpeq_int8l32((((vector_typename(int8,32)*)(vec1)) + 1),(((vector_typename(int8,32)*)(vec2)) + 1),	\
				(((uint32_t*)(results_bitmap)) + 1));																										\
		}

#		define vector_primitive_cmpeq_uint8l64_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint8l32((vector_typename(uint8,32)*)(vec1),(vector_typename(uint8,32)*)(vec2),						\
				(uint32_t*)(results_bitmap));																														\
			vector_primitive_cmpeq_uint8l32((((vector_typename(uint8,32)*)(vec1)) + 1),(((vector_typename(uint8,32)*)(vec2)) + 1),	\
				(((uint32_t*)(results_bitmap)) + 1));																											\
		}

#		define vector_primitive_cmpeq_int16l32_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_int16l16((vector_typename(int16,16)*)(vec1),(vector_typename(int16,16)*)(vec2),						\
				(uint16_t*)(results_bitmap));																														\
			vector_primitive_cmpeq_int16l16((((vector_typename(int16,16)*)(vec1)) + 1),(((vector_typename(int16,16)*)(vec2)) + 1),	\
				(((uint16_t*)(results_bitmap)) + 1));																											\
		}

#		define vector_primitive_cmpeq_uint16l32_macro(vec1,vec2,results_bitmap)																			\
		{																																										\
			vector_primitive_cmpeq_uint16l16((vector_typename(uint16,16)*)(vec1),(vector_typename(uint16,16)*)(vec2),						\
				(uint16_t*)(results_bitmap));																															\
			vector_primitive_cmpeq_uint16l16((((vector_typename(uint16,16)*)(vec1)) + 1),(((vector_typename(uint16,16)*)(vec2)) + 1),	\
				(((uint16_t*)(results_bitmap)) + 1));																												\
		}

#		define vector_primitive_cmpeq_int32l16_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int32l8((vector_typename(int32,8)*)(vec1),(vector_typename(int32,8)*)(vec2),						\
				(uint8_t*)(results_bitmap));																													\
			vector_primitive_cmpeq_int32l8((((vector_typename(int32,8)*)(vec1)) + 1),(((vector_typename(int32,8)*)(vec2)) + 1),	\
				(((uint8_t*)(results_bitmap)) + 1));																										\
		}

#		define vector_primitive_cmpeq_uint32l16_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint32l8((vector_typename(uint32,8)*)(vec1),(vector_typename(uint32,8)*)(vec2),						\
				(uint8_t*)(results_bitmap));																														\
			vector_primitive_cmpeq_uint32l8((((vector_typename(uint32,8)*)(vec1)) + 1),(((vector_typename(uint32,8)*)(vec2)) + 1),	\
				(((uint8_t*)(results_bitmap)) + 1));																											\
		}

#		define vector_primitive_cmpeq_int64l8_macro(vec1,vec2,results_bitmap)																	\
		{																																								\
			vector_primitive_cmpeq_int64l4((vector_typename(int64,4)*)(vec1),(vector_typename(int64,4)*)(vec2),						\
				results_bitmap);																																	\
			vector_primitive_cmpeq_int64l4((((vector_typename(int64,4)*)(vec1)) + 1),(((vector_typename(int64,4)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																															\
		}

#		define vector_primitive_cmpeq_uint64l8_macro(vec1,vec2,results_bitmap)																		\
		{																																									\
			vector_primitive_cmpeq_uint64l4((vector_typename(uint64,4)*)(vec1),(vector_typename(uint64,4)*)(vec2),						\
				results_bitmap);																																		\
			vector_primitive_cmpeq_uint64l4((((vector_typename(uint64,4)*)(vec1)) + 1),(((vector_typename(uint64,4)*)(vec2)) + 1),	\
				(results_bitmap) + 1);																																\
		}

#	endif

#	define vector_primitive_cmpeq_int8l64(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int8l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint8l64(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint8l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int16l32(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int16l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint16l32(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint16l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int32l16(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int32l16_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint32l16(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint32l16_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int64l8(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int64l8_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint64l8(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint64l8_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_1024BIT_INSTRUCTIONS__

#	define vector_primitive_cmpeq_int8l128_macro(vec1,vec2,results_bitmap)																	\
	{																																								\
		vector_primitive_cmpeq_int8l64((vector_typename(int8,64)*)(vec1),(vector_typename(int8,64)*)(vec2),						\
			(uint64_t*)(results_bitmap));																													\
		vector_primitive_cmpeq_int8l64((((vector_typename(int8,64)*)(vec1)) + 1),(((vector_typename(int8,64)*)(vec2)) + 1),	\
			(((uint64_t*)(results_bitmap)) + 1));																										\
	}

#	define vector_primitive_cmpeq_uint8l128_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_uint8l64((vector_typename(uint8,64)*)(vec1),(vector_typename(uint8,64)*)(vec2),						\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_uint8l64((((vector_typename(uint8,64)*)(vec1)) + 1),(((vector_typename(uint8,64)*)(vec2)) + 1),	\
			(((uint64_t*)(results_bitmap)) + 1));																											\
	}

#	define vector_primitive_cmpeq_int16l64_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_int16l32((vector_typename(int16,32)*)(vec1),(vector_typename(int16,32)*)(vec2),						\
			(uint32_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_int16l32((((vector_typename(int16,32)*)(vec1)) + 1),(((vector_typename(int16,32)*)(vec2)) + 1),	\
			(((uint32_t*)(results_bitmap)) + 1));																											\
	}

#	define vector_primitive_cmpeq_uint16l64_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint16l32((vector_typename(uint16,32)*)(vec1),(vector_typename(uint16,32)*)(vec2),						\
			(uint32_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint16l32((((vector_typename(uint16,32)*)(vec1)) + 1),(((vector_typename(uint16,32)*)(vec2)) + 1),	\
			(((uint32_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int32l32_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_int32l16((vector_typename(int32,16)*)(vec1),(vector_typename(int32,16)*)(vec2),						\
			(uint16_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_int32l16((((vector_typename(int32,16)*)(vec1)) + 1),(((vector_typename(int32,16)*)(vec2)) + 1),	\
			(((uint16_t*)(results_bitmap)) + 1));																											\
	}

#	define vector_primitive_cmpeq_uint32l32_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint32l16((vector_typename(uint32,16)*)(vec1),(vector_typename(uint32,16)*)(vec2),						\
			(uint16_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint32l16((((vector_typename(uint32,16)*)(vec1)) + 1),(((vector_typename(uint32,16)*)(vec2)) + 1),	\
			(((uint16_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int64l16_macro(vec1,vec2,results_bitmap)																	\
	{																																								\
		vector_primitive_cmpeq_int64l8((vector_typename(int64,8)*)(vec1),(vector_typename(int64,8)*)(vec2),						\
			(uint8_t*)(results_bitmap));																													\
		vector_primitive_cmpeq_int64l8((((vector_typename(int64,8)*)(vec1)) + 1),(((vector_typename(int64,8)*)(vec2)) + 1),	\
			(((uint8_t*)(results_bitmap)) + 1));																										\
	}

#	define vector_primitive_cmpeq_uint64l16_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_uint64l8((vector_typename(uint64,8)*)(vec1),(vector_typename(uint64,8)*)(vec2),						\
			(uint8_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_uint64l8((((vector_typename(uint64,8)*)(vec1)) + 1),(((vector_typename(uint64,8)*)(vec2)) + 1),	\
			(((uint8_t*)(results_bitmap)) + 1));																											\
	}

#	define vector_primitive_cmpeq_int8l128(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int8l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint8l128(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint8l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int16l64(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int16l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint16l64(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint16l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int32l32(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int32l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint32l32(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint32l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int64l16(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_int64l16_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint64l16(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint64l16_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_2048BIT_INSTRUCTIONS__

#	define vector_primitive_cmpeq_int8l256_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_int8l128((vector_typename(int8,128)*)(vec1),(vector_typename(int8,128)*)(vec2),							\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_int8l128((((vector_typename(int8,128)*)(vec1)) + 1),(((vector_typename(int8,128)*)(vec2)) + 1),		\
			((uint64_t*)(results_bitmap)) + 2);																													\
	}

#	define vector_primitive_cmpeq_uint8l256_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint8l128((vector_typename(uint8,128)*)(vec1),(vector_typename(uint8,128)*)(vec2),						\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint8l128((((vector_typename(uint8,128)*)(vec1)) + 1),(((vector_typename(uint8,128)*)(vec2)) + 1),	\
			((uint64_t*)(results_bitmap)) + 2);																													\
	}

#	define vector_primitive_cmpeq_int16l128_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_int16l64((vector_typename(int16,64)*)(vec1),(vector_typename(int16,64)*)(vec2),							\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_int16l64((((vector_typename(int16,64)*)(vec1)) + 1),(((vector_typename(int16,64)*)(vec2)) + 1),		\
			(((uint64_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_uint16l128_macro(vec1,vec2,results_bitmap)																		\
	{																																										\
		vector_primitive_cmpeq_uint16l64((vector_typename(uint16,64)*)(vec1),(vector_typename(uint16,64)*)(vec2),						\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint16l64((((vector_typename(uint16,64)*)(vec1)) + 1),(((vector_typename(uint16,64)*)(vec2)) + 1),	\
			(((uint64_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int32l64_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_int32l32((vector_typename(int32,32)*)(vec1),(vector_typename(int32,32)*)(vec2),							\
			(uint32_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_int32l32((((vector_typename(int32,32)*)(vec1)) + 1),(((vector_typename(int32,32)*)(vec2)) + 1),		\
			(((uint32_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_uint32l64_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint32l32((vector_typename(uint32,32)*)(vec1),(vector_typename(uint32,32)*)(vec2),						\
			(uint32_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint32l32((((vector_typename(uint32,32)*)(vec1)) + 1),(((vector_typename(uint32,32)*)(vec2)) + 1),	\
			(((uint32_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int64l32_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_int64l16((vector_typename(int64,16)*)(vec1),(vector_typename(int64,16)*)(vec2),							\
			(uint16_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_int64l16((((vector_typename(int64,16)*)(vec1)) + 1),(((vector_typename(int64,16)*)(vec2)) + 1),		\
			(((uint16_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_uint64l32_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint64l16((vector_typename(uint64,16)*)(vec1),(vector_typename(uint64,16)*)(vec2),						\
			(uint16_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint64l16((((vector_typename(uint64,16)*)(vec1)) + 1),(((vector_typename(uint64,16)*)(vec2)) + 1),	\
			(((uint16_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int8l256(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int8l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint8l256(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint8l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int16l128(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int16l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint16l128(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint16l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int32l64(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int32l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint32l64(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint32l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int64l32(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int64l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint64l32(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint64l32_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPEQ_4096BIT_INSTRUCTIONS__

#	define vector_primitive_cmpeq_int8l512_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_int8l256((vector_typename(int8,256)*)(vec1),(vector_typename(int8,256)*)(vec2),						\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_int8l256((((vector_typename(int8,256)*)(vec1)) + 1),(((vector_typename(int8,256)*)(vec2)) + 1),	\
			((uint64_t*)(results_bitmap)) + 4);																												\
	}

#	define vector_primitive_cmpeq_uint8l512_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint8l256((vector_typename(uint8,256)*)(vec1),(vector_typename(uint8,256)*)(vec2),						\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint8l256((((vector_typename(uint8,256)*)(vec1)) + 1),(((vector_typename(uint8,256)*)(vec2)) + 1),	\
			((uint64_t*)(results_bitmap)) + 4);																													\
	}

#	define vector_primitive_cmpeq_int16l256_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_int16l128((vector_typename(int16,128)*)(vec1),(vector_typename(int16,128)*)(vec2),						\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_int16l128((((vector_typename(int16,128)*)(vec1)) + 1),(((vector_typename(int16,128)*)(vec2)) + 1),	\
			((uint64_t*)(results_bitmap)) + 2);																													\
	}

#	define vector_primitive_cmpeq_uint16l256_macro(vec1,vec2,results_bitmap)																			\
	{																																											\
		vector_primitive_cmpeq_uint16l128((vector_typename(uint16,128)*)(vec1),(vector_typename(uint16,128)*)(vec2),						\
			(uint64_t*)(results_bitmap));																																\
		vector_primitive_cmpeq_uint16l128((((vector_typename(uint16,128)*)(vec1)) + 1),(((vector_typename(uint16,128)*)(vec2)) + 1),	\
			((uint64_t*)(results_bitmap)) + 2);																														\
	}

#	define vector_primitive_cmpeq_int32l128_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_int32l64((vector_typename(int32,64)*)(vec1),(vector_typename(int32,64)*)(vec2),						\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_int32l64((((vector_typename(int32,64)*)(vec1)) + 1),(((vector_typename(int32,64)*)(vec2)) + 1),	\
			(((uint64_t*)(results_bitmap)) + 1));																											\
	}

#	define vector_primitive_cmpeq_uint32l128_macro(vec1,vec2,results_bitmap)																		\
	{																																										\
		vector_primitive_cmpeq_uint32l64((vector_typename(uint32,64)*)(vec1),(vector_typename(uint32,64)*)(vec2),						\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint32l64((((vector_typename(uint32,64)*)(vec1)) + 1),(((vector_typename(uint32,64)*)(vec2)) + 1),	\
			(((uint64_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int64l64_macro(vec1,vec2,results_bitmap)																		\
	{																																									\
		vector_primitive_cmpeq_int64l32((vector_typename(int64,32)*)(vec1),(vector_typename(int64,32)*)(vec2),						\
			(uint32_t*)(results_bitmap));																														\
		vector_primitive_cmpeq_int64l32((((vector_typename(int64,32)*)(vec1)) + 1),(((vector_typename(int64,32)*)(vec2)) + 1),	\
			(((uint32_t*)(results_bitmap)) + 1));																											\
	}

#	define vector_primitive_cmpeq_uint64l64_macro(vec1,vec2,results_bitmap)																			\
	{																																										\
		vector_primitive_cmpeq_uint64l32((vector_typename(uint64,32)*)(vec1),(vector_typename(uint64,32)*)(vec2),						\
			(uint32_t*)(results_bitmap));																															\
		vector_primitive_cmpeq_uint64l32((((vector_typename(uint64,32)*)(vec1)) + 1),(((vector_typename(uint64,32)*)(vec2)) + 1),	\
			(((uint32_t*)(results_bitmap)) + 1));																												\
	}

#	define vector_primitive_cmpeq_int8l512(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int8l512_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint8l512(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint8l512_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int16l256(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int16l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint16l256(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint16l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int32l128(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int32l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint32l128(vec1,vec2,results_bitmap)	vector_primitive_cmpeq_uint32l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_int64l64(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_int64l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmpeq_uint64l64(vec1,vec2,results_bitmap)		vector_primitive_cmpeq_uint64l64_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPEQ_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_cmpeq_charl2			vector_primitive_cmpeq_int8l2
#define vector_primitive_cmpeq_ucharl2			vector_primitive_cmpeq_uint8l2
#define vector_primitive_cmpeq_shortl2			vector_primitive_cmpeq_int16l2
#define vector_primitive_cmpeq_ushortl2		vector_primitive_cmpeq_uint16l2
#define vector_primitive_cmpeq_intl2			vector_primitive_cmpeq_int32l2
#define vector_primitive_cmpeq_uintl2			vector_primitive_cmpeq_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_longl2		vector_primitive_cmpeq_int64l2
#	define vector_primitive_cmpeq_ulongl2		vector_primitive_cmpeq_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl2		vector_primitive_cmpeq_int32l2
#	define vector_primitive_cmpeq_ulongl2		vector_primitive_cmpeq_uint32l2
#endif

#define vector_primitive_cmpeq_charl4			vector_primitive_cmpeq_int8l4
#define vector_primitive_cmpeq_ucharl4			vector_primitive_cmpeq_uint8l4
#define vector_primitive_cmpeq_shortl4			vector_primitive_cmpeq_int16l4
#define vector_primitive_cmpeq_ushortl4		vector_primitive_cmpeq_uint16l4
#define vector_primitive_cmpeq_intl4			vector_primitive_cmpeq_int32l4
#define vector_primitive_cmpeq_uintl4			vector_primitive_cmpeq_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_longl4		vector_primitive_cmpeq_int64l4
#	define vector_primitive_cmpeq_ulongl4		vector_primitive_cmpeq_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl4		vector_primitive_cmpeq_int32l4
#	define vector_primitive_cmpeq_ulongl4		vector_primitive_cmpeq_uint32l4
#endif

#define vector_primitive_cmpeq_charl8			vector_primitive_cmpeq_int8l8
#define vector_primitive_cmpeq_ucharl8			vector_primitive_cmpeq_uint8l8
#define vector_primitive_cmpeq_shortl8			vector_primitive_cmpeq_int16l8
#define vector_primitive_cmpeq_ushortl8		vector_primitive_cmpeq_uint16l8
#define vector_primitive_cmpeq_intl8			vector_primitive_cmpeq_int32l8
#define vector_primitive_cmpeq_uintl8			vector_primitive_cmpeq_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_longl8		vector_primitive_cmpeq_int64l8
#	define vector_primitive_cmpeq_ulongl8		vector_primitive_cmpeq_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl8		vector_primitive_cmpeq_int32l8
#	define vector_primitive_cmpeq_ulongl8		vector_primitive_cmpeq_uint32l8
#endif

#define vector_primitive_cmpeq_charl16			vector_primitive_cmpeq_int8l16
#define vector_primitive_cmpeq_ucharl16		vector_primitive_cmpeq_uint8l16
#define vector_primitive_cmpeq_shortl16		vector_primitive_cmpeq_int16l16
#define vector_primitive_cmpeq_ushortl16		vector_primitive_cmpeq_uint16l16
#define vector_primitive_cmpeq_intl16			vector_primitive_cmpeq_int32l16
#define vector_primitive_cmpeq_uintl16			vector_primitive_cmpeq_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_longl16		vector_primitive_cmpeq_int64l16
#	define vector_primitive_cmpeq_ulongl16		vector_primitive_cmpeq_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl16		vector_primitive_cmpeq_int32l16
#	define vector_primitive_cmpeq_ulongl16		vector_primitive_cmpeq_uint32l16
#endif

#define vector_primitive_cmpeq_charl32			vector_primitive_cmpeq_int8l32
#define vector_primitive_cmpeq_ucharl32		vector_primitive_cmpeq_uint8l32
#define vector_primitive_cmpeq_shortl32		vector_primitive_cmpeq_int16l32
#define vector_primitive_cmpeq_ushortl32		vector_primitive_cmpeq_uint16l32
#define vector_primitive_cmpeq_intl32			vector_primitive_cmpeq_int32l32
#define vector_primitive_cmpeq_uintl32			vector_primitive_cmpeq_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_longl32		vector_primitive_cmpeq_int64l32
#	define vector_primitive_cmpeq_ulongl32		vector_primitive_cmpeq_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl32		vector_primitive_cmpeq_int32l32
#	define vector_primitive_cmpeq_ulongl32		vector_primitive_cmpeq_uint32l32
#endif

#define vector_primitive_cmpeq_charl64			vector_primitive_cmpeq_int8l64
#define vector_primitive_cmpeq_ucharl64		vector_primitive_cmpeq_uint8l64
#define vector_primitive_cmpeq_shortl64		vector_primitive_cmpeq_int16l64
#define vector_primitive_cmpeq_ushortl64		vector_primitive_cmpeq_uint16l64
#define vector_primitive_cmpeq_intl64			vector_primitive_cmpeq_int32l64
#define vector_primitive_cmpeq_uintl64			vector_primitive_cmpeq_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmpeq_longl64		vector_primitive_cmpeq_int64l64
#	define vector_primitive_cmpeq_ulongl64		vector_primitive_cmpeq_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl64		vector_primitive_cmpeq_int32l64
#	define vector_primitive_cmpeq_ulongl64		vector_primitive_cmpeq_uint32l64
#endif

#define vector_primitive_cmpeq_charl128		vector_primitive_cmpeq_int8l128
#define vector_primitive_cmpeq_ucharl128		vector_primitive_cmpeq_uint8l128
#define vector_primitive_cmpeq_shortl128		vector_primitive_cmpeq_int16l128
#define vector_primitive_cmpeq_ushortl128		vector_primitive_cmpeq_uint16l128
#define vector_primitive_cmpeq_intl128			vector_primitive_cmpeq_int32l128
#define vector_primitive_cmpeq_uintl128		vector_primitive_cmpeq_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_cmpeq_longl128		vector_primitive_cmpeq_int32l128
#	define vector_primitive_cmpeq_ulongl128	vector_primitive_cmpeq_uint32l128
#endif

#define vector_primitive_cmpeq_charl256		vector_primitive_cmpeq_int8l256
#define vector_primitive_cmpeq_ucharl256		vector_primitive_cmpeq_uint8l256
#define vector_primitive_cmpeq_shortl256		vector_primitive_cmpeq_int16l256
#define vector_primitive_cmpeq_ushortl256		vector_primitive_cmpeq_uint16l256

#define vector_primitive_cmpeq_charl64			vector_primitive_cmpeq_int8l64
#define vector_primitive_cmpeq_ucharl64		vector_primitive_cmpeq_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define cmpeqv_s8l2		vector_primitive_cmpeq_int8l2
#define cmpeqv_s16l2		vector_primitive_cmpeq_int16l2
#define cmpeqv_s32l2		vector_primitive_cmpeq_int32l2
#define cmpeqv_s8l4		vector_primitive_cmpeq_int8l4
#define cmpeqv_s16l4		vector_primitive_cmpeq_int16l4
#define cmpeqv_s8l8		vector_primitive_cmpeq_int8l8
#define cmpeqv_u8l2		vector_primitive_cmpeq_uint8l2
#define cmpeqv_u16l2		vector_primitive_cmpeq_uint16l2
#define cmpeqv_u32l2		vector_primitive_cmpeq_uint32l2
#define cmpeqv_u8l4		vector_primitive_cmpeq_uint8l4
#define cmpeqv_u16l4		vector_primitive_cmpeq_uint16l4
#define cmpeqv_u8l8		vector_primitive_cmpeq_uint8l8

#define cmpeqv_s8l16		vector_primitive_cmpeq_int8l16
#define cmpeqv_s16l8		vector_primitive_cmpeq_int16l8
#define cmpeqv_s32l4		vector_primitive_cmpeq_int32l4
#define cmpeqv_s64l2		vector_primitive_cmpeq_int64l2
#define cmpeqv_u8l16		vector_primitive_cmpeq_uint8l16
#define cmpeqv_u16l8		vector_primitive_cmpeq_uint16l8
#define cmpeqv_u32l4		vector_primitive_cmpeq_uint32l4
#define cmpeqv_u64l2		vector_primitive_cmpeq_uint64l2

#define cmpeqv_s8l32		vector_primitive_cmpeq_int8l32
#define cmpeqv_u8l32		vector_primitive_cmpeq_uint8l32
#define cmpeqv_s16l16	vector_primitive_cmpeq_int16l16
#define cmpeqv_u16l16	vector_primitive_cmpeq_uint16l16
#define cmpeqv_s32l8		vector_primitive_cmpeq_int32l8
#define cmpeqv_u32l8		vector_primitive_cmpeq_uint32l8
#define cmpeqv_s64l4		vector_primitive_cmpeq_int64l4
#define cmpeqv_u64l4		vector_primitive_cmpeq_uint64l4

#define cmpeqv_s8l64		vector_primitive_cmpeq_int8l64
#define cmpeqv_u8l64		vector_primitive_cmpeq_uint8l64
#define cmpeqv_s16l32	vector_primitive_cmpeq_int16l32
#define cmpeqv_u16l32	vector_primitive_cmpeq_uint16l32
#define cmpeqv_s32l16	vector_primitive_cmpeq_int32l16
#define cmpeqv_u32l16	vector_primitive_cmpeq_uint32l16
#define cmpeqv_s64l8		vector_primitive_cmpeq_int64l8
#define cmpeqv_u64l8		vector_primitive_cmpeq_uint64l8

#define cmpeqv_s8l128	vector_primitive_cmpeq_int8l128
#define cmpeqv_u8l128	vector_primitive_cmpeq_uint8l128
#define cmpeqv_s16l64	vector_primitive_cmpeq_int16l64
#define cmpeqv_u16l64	vector_primitive_cmpeq_uint16l64
#define cmpeqv_s32l32	vector_primitive_cmpeq_int32l32
#define cmpeqv_u32l32	vector_primitive_cmpeq_uint32l32
#define cmpeqv_s64l16	vector_primitive_cmpeq_int64l16
#define cmpeqv_u64l16	vector_primitive_cmpeq_uint64l16

#define cmpeqv_s8l256	vector_primitive_cmpeq_int8l256
#define cmpeqv_u8l256	vector_primitive_cmpeq_uint8l256
#define cmpeqv_s16l128	vector_primitive_cmpeq_int16l128
#define cmpeqv_u16l128	vector_primitive_cmpeq_uint16l128
#define cmpeqv_s32l64	vector_primitive_cmpeq_int32l64
#define cmpeqv_u32l64	vector_primitive_cmpeq_uint32l64
#define cmpeqv_s64l32	vector_primitive_cmpeq_int64l32
#define cmpeqv_u64l32	vector_primitive_cmpeq_uint64l32

#define cmpeqv_s8l512	vector_primitive_cmpeq_int8l512
#define cmpeqv_u8l512	vector_primitive_cmpeq_uint8l512
#define cmpeqv_s16l256	vector_primitive_cmpeq_int16l256
#define cmpeqv_u16l256	vector_primitive_cmpeq_uint16l256
#define cmpeqv_s32l128	vector_primitive_cmpeq_int32l128
#define cmpeqv_u32l128	vector_primitive_cmpeq_uint32l128
#define cmpeqv_s64l64	vector_primitive_cmpeq_int64l64
#define cmpeqv_u64l64	vector_primitive_cmpeq_uint64l64

#define cmpeqv_charl2			vector_primitive_cmpeq_charl2
#define cmpeqv_ucharl2			vector_primitive_cmpeq_ucharl2
#define cmpeqv_shortl2			vector_primitive_cmpeq_shortl2
#define cmpeqv_ushortl2			vector_primitive_cmpeq_ushortl2
#define cmpeqv_intl2				vector_primitive_cmpeq_intl2
#define cmpeqv_uintl2			vector_primitive_cmpeq_uintl2
#define cmpeqv_longl2			vector_primitive_cmpeq_longl2
#define cmpeqv_ulongl2			vector_primitive_cmpeq_ulongl2
#define cmpeqv_longlongl2		vector_primitive_cmpeq_longlongl2
#define cmpeqv_ulonglongl2		vector_primitive_cmpeq_ulonglongl2

#define cmpeqv_charl4			vector_primitive_cmpeq_charl4
#define cmpeqv_ucharl4			vector_primitive_cmpeq_ucharl4
#define cmpeqv_shortl4			vector_primitive_cmpeq_shortl4
#define cmpeqv_ushortl4			vector_primitive_cmpeq_ushortl4
#define cmpeqv_intl4				vector_primitive_cmpeq_intl4
#define cmpeqv_uintl4			vector_primitive_cmpeq_uintl4
#define cmpeqv_longl4			vector_primitive_cmpeq_longl4
#define cmpeqv_ulongl4			vector_primitive_cmpeq_ulongl4
#define cmpeqv_longlongl4		vector_primitive_cmpeq_longlongl4
#define cmpeqv_ulonglongl4		vector_primitive_cmpeq_ulonglongl4

#define cmpeqv_charl8			vector_primitive_cmpeq_charl8
#define cmpeqv_ucharl8			vector_primitive_cmpeq_ucharl8
#define cmpeqv_shortl8			vector_primitive_cmpeq_shortl8
#define cmpeqv_ushortl8			vector_primitive_cmpeq_ushortl8
#define cmpeqv_intl8				vector_primitive_cmpeq_intl8
#define cmpeqv_uintl8			vector_primitive_cmpeq_uintl8
#define cmpeqv_longl8			vector_primitive_cmpeq_longl8
#define cmpeqv_ulongl8			vector_primitive_cmpeq_ulongl8
#define cmpeqv_longlongl8		vector_primitive_cmpeq_longlongl8
#define cmpeqv_ulonglongl8		vector_primitive_cmpeq_ulonglongl8

#define cmpeqv_charl16			vector_primitive_cmpeq_charl16
#define cmpeqv_ucharl16			vector_primitive_cmpeq_ucharl16
#define cmpeqv_shortl16			vector_primitive_cmpeq_shortl16
#define cmpeqv_ushortl16		vector_primitive_cmpeq_ushortl16
#define cmpeqv_intl16			vector_primitive_cmpeq_intl16
#define cmpeqv_uintl16			vector_primitive_cmpeq_uintl16
#define cmpeqv_longl16			vector_primitive_cmpeq_longl16
#define cmpeqv_ulongl16			vector_primitive_cmpeq_ulongl16
#define cmpeqv_longlongl16		vector_primitive_cmpeq_longlongl16
#define cmpeqv_ulonglongl16	vector_primitive_cmpeq_ulonglongl16

#define cmpeqv_charl32			vector_primitive_cmpeq_charl32
#define cmpeqv_ucharl32			vector_primitive_cmpeq_ucharl32
#define cmpeqv_shortl32			vector_primitive_cmpeq_shortl32
#define cmpeqv_ushortl32		vector_primitive_cmpeq_ushortl32
#define cmpeqv_intl32			vector_primitive_cmpeq_intl32
#define cmpeqv_uintl32			vector_primitive_cmpeq_uintl32
#define cmpeqv_longl32			vector_primitive_cmpeq_longl32
#define cmpeqv_ulongl32			vector_primitive_cmpeq_ulongl32
#define cmpeqv_longlongl32		vector_primitive_cmpeq_longlongl32
#define cmpeqv_ulonglongl32	vector_primitive_cmpeq_ulonglongl32

#define cmpeqv_charl64			vector_primitive_cmpeq_charl64
#define cmpeqv_ucharl64			vector_primitive_cmpeq_ucharl64
#define cmpeqv_shortl64			vector_primitive_cmpeq_shortl64
#define cmpeqv_ushortl64		vector_primitive_cmpeq_ushortl64
#define cmpeqv_intl64			vector_primitive_cmpeq_intl64
#define cmpeqv_uintl64			vector_primitive_cmpeq_uintl64
#define cmpeqv_longl64			vector_primitive_cmpeq_longl64
#define cmpeqv_ulongl64			vector_primitive_cmpeq_ulongl64
#define cmpeqv_longlongl64		vector_primitive_cmpeq_longlongl64
#define cmpeqv_ulonglongl64	vector_primitive_cmpeq_ulonglongl64

#define cmpeqv_charl128			vector_primitive_cmpeq_charl128
#define cmpeqv_ucharl128		vector_primitive_cmpeq_ucharl128
#define cmpeqv_shortl128		vector_primitive_cmpeq_shortl128
#define cmpeqv_ushortl128		vector_primitive_cmpeq_ushortl128
#define cmpeqv_intl128			vector_primitive_cmpeq_intl128
#define cmpeqv_uintl128			vector_primitive_cmpeq_uintl128
#define cmpeqv_longl128			vector_primitive_cmpeq_longl128
#define cmpeqv_ulongl128		vector_primitive_cmpeq_ulongl128

#define cmpeqv_charl256			vector_primitive_cmpeq_charl256
#define cmpeqv_ucharl256		vector_primitive_cmpeq_ucharl256
#define cmpeqv_shortl256		vector_primitive_cmpeq_shortl256
#define cmpeqv_ushortl256		vector_primitive_cmpeq_ushortl256

#define cmpeqv_charl512			vector_primitive_cmpeq_charl512
#define cmpeqv_ucharl512		vector_primitive_cmpeq_ucharl512

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_CMPEQ_H__ */
