
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_shift_right.h                                                 **
 **  Description: Vector {x} >> {y} primitives.                                                   **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_SHIFT_RIGHT_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_SHIFT_RIGHT_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int8,2) (a,b,c)
#	define vector_primitive_shift_right_int16l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int16,2) (a,b,c)
#	define vector_primitive_shift_right_int32l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int32,2) (a,b,c)
#	define vector_primitive_shift_right_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int8,4) (a,b,c)
#	define vector_primitive_shift_right_int16l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int16,4) (a,b,c)
#	define vector_primitive_shift_right_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int8,8) (a,b,c)
#	define vector_primitive_shift_right_uint8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,uint8,2) (a,b,c)
#	define vector_primitive_shift_right_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,2) (a,b,c)
#	define vector_primitive_shift_right_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,2) (a,b,c)
#	define vector_primitive_shift_right_uint8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,uint8,4) (a,b,c)
#	define vector_primitive_shift_right_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,4) (a,b,c)
#	define vector_primitive_shift_right_uint8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int8,2) (a,b,c)
#	define vector_primitive_shift_right_int16l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int16,2) (a,b,c)
#	define vector_primitive_shift_right_int32l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int32,2) (a,b,c)
#	define vector_primitive_shift_right_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int8,4) (a,b,c)
#	define vector_primitive_shift_right_int16l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int16,4) (a,b,c)
#	define vector_primitive_shift_right_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int8,8) (a,b,c)
#	define vector_primitive_shift_right_uint8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,2) (a,b,c)
#	define vector_primitive_shift_right_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,2) (a,b,c)
#	define vector_primitive_shift_right_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,2) (a,b,c)
#	define vector_primitive_shift_right_uint8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,4) (a,b,c)
#	define vector_primitive_shift_right_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,4) (a,b,c)
#	define vector_primitive_shift_right_uint8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int8,16) (a,b,c)
#	define vector_primitive_shift_right_int16l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int16,8) (a,b,c)
#	define vector_primitive_shift_right_int32l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int32,4) (a,b,c)
#	define vector_primitive_shift_right_int64l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int64,2) (a,b,c)
#	define vector_primitive_shift_right_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint8,16) (a,b,c)
#	define vector_primitive_shift_right_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,8) (a,b,c)
#	define vector_primitive_shift_right_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,4) (a,b,c)
#	define vector_primitive_shift_right_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int8,16) (a,b,c)
#	define vector_primitive_shift_right_int16l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int16,8) (a,b,c)
#	define vector_primitive_shift_right_int32l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int32,4) (a,b,c)
#	define vector_primitive_shift_right_int64l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int64,2) (a,b,c)
#	define vector_primitive_shift_right_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,16) (a,b,c)
#	define vector_primitive_shift_right_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,8) (a,b,c)
#	define vector_primitive_shift_right_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,4) (a,b,c)
#	define vector_primitive_shift_right_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int8,32) (a,b,c)
#	define vector_primitive_shift_right_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int16,16) (a,b,c)
#	define vector_primitive_shift_right_int32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int32,8) (a,b,c)
#	define vector_primitive_shift_right_int64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int64,4) (a,b,c)
#	define vector_primitive_shift_right_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint8,32) (a,b,c)
#	define vector_primitive_shift_right_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,16) (a,b,c)
#	define vector_primitive_shift_right_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,8) (a,b,c)
#	define vector_primitive_shift_right_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int8,32) (a,b,c)
#	define vector_primitive_shift_right_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int16,16) (a,b,c)
#	define vector_primitive_shift_right_int32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int32,8) (a,b,c)
#	define vector_primitive_shift_right_int64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int64,4) (a,b,c)
#	define vector_primitive_shift_right_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,32) (a,b,c)
#	define vector_primitive_shift_right_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,16) (a,b,c)
#	define vector_primitive_shift_right_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,8) (a,b,c)
#	define vector_primitive_shift_right_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_512BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int8,64) (a,b,c)
#	define vector_primitive_shift_right_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int16,32) (a,b,c)
#	define vector_primitive_shift_right_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int32,16) (a,b,c)
#	define vector_primitive_shift_right_int64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_right,int64,8) (a,b,c)
#	define vector_primitive_shift_right_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint8,64) (a,b,c)
#	define vector_primitive_shift_right_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,32) (a,b,c)
#	define vector_primitive_shift_right_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,16) (a,b,c)
#	define vector_primitive_shift_right_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_512BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int8,64) (a,b,c)
#	define vector_primitive_shift_right_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int16,32) (a,b,c)
#	define vector_primitive_shift_right_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int32,16) (a,b,c)
#	define vector_primitive_shift_right_int64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_right,int64,8) (a,b,c)
#	define vector_primitive_shift_right_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,64) (a,b,c)
#	define vector_primitive_shift_right_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,32) (a,b,c)
#	define vector_primitive_shift_right_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,16) (a,b,c)
#	define vector_primitive_shift_right_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_1024BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int8,128) (a,b,c)
#	define vector_primitive_shift_right_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int16,64) (a,b,c)
#	define vector_primitive_shift_right_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int32,32) (a,b,c)
#	define vector_primitive_shift_right_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int64,16) (a,b,c)
#	define vector_primitive_shift_right_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint8,128) (a,b,c)
#	define vector_primitive_shift_right_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,64) (a,b,c)
#	define vector_primitive_shift_right_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,32) (a,b,c)
#	define vector_primitive_shift_right_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_1024BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int8,128) (a,b,c)
#	define vector_primitive_shift_right_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int16,64) (a,b,c)
#	define vector_primitive_shift_right_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int32,32) (a,b,c)
#	define vector_primitive_shift_right_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int64,16) (a,b,c)
#	define vector_primitive_shift_right_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,128) (a,b,c)
#	define vector_primitive_shift_right_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,64) (a,b,c)
#	define vector_primitive_shift_right_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,32) (a,b,c)
#	define vector_primitive_shift_right_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_2048BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int8,256) (a,b,c)
#	define vector_primitive_shift_right_int16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int16,128) (a,b,c)
#	define vector_primitive_shift_right_int32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int32,64) (a,b,c)
#	define vector_primitive_shift_right_int64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int64,32) (a,b,c)
#	define vector_primitive_shift_right_uint8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint8,256) (a,b,c)
#	define vector_primitive_shift_right_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,128) (a,b,c)
#	define vector_primitive_shift_right_uint32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,64) (a,b,c)
#	define vector_primitive_shift_right_uint64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_2048BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int8,256) (a,b,c)
#	define vector_primitive_shift_right_int16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int16,128) (a,b,c)
#	define vector_primitive_shift_right_int32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int32,64) (a,b,c)
#	define vector_primitive_shift_right_int64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int64,32) (a,b,c)
#	define vector_primitive_shift_right_uint8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,256) (a,b,c)
#	define vector_primitive_shift_right_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,128) (a,b,c)
#	define vector_primitive_shift_right_uint32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,64) (a,b,c)
#	define vector_primitive_shift_right_uint64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_4096BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int8,512) (a,b,c)
#	define vector_primitive_shift_right_int16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int16,256) (a,b,c)
#	define vector_primitive_shift_right_int32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int32,128) (a,b,c)
#	define vector_primitive_shift_right_int64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,int64,64) (a,b,c)
#	define vector_primitive_shift_right_uint8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint8,512) (a,b,c)
#	define vector_primitive_shift_right_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint16,256) (a,b,c)
#	define vector_primitive_shift_right_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint32,128) (a,b,c)
#	define vector_primitive_shift_right_uint64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_right,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_RIGHT_4096BIT_INTRINSICS__)
#	define vector_primitive_shift_right_int8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int8,512) (a,b,c)
#	define vector_primitive_shift_right_int16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int16,256) (a,b,c)
#	define vector_primitive_shift_right_int32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int32,128) (a,b,c)
#	define vector_primitive_shift_right_int64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,int64,64) (a,b,c)
#	define vector_primitive_shift_right_uint8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint8,512) (a,b,c)
#	define vector_primitive_shift_right_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint16,256) (a,b,c)
#	define vector_primitive_shift_right_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint32,128) (a,b,c)
#	define vector_primitive_shift_right_uint64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_right,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_shift_right_l1(vector,shiftvec,results,offset,tag)										\
	(results)->tag[offset] = (((vector)->tag[offset]) >> ((shiftvec)->tag[offset]))

#define vector_primitive_shift_right_l2(vector,shiftvec,results,offset,tag)											\
	{																																			\
		(results)->tag[offset] = (((vector)->tag[offset]) >> ((shiftvec)->tag[offset]));								\
		(results)->tag[(offset) + 1] = (((vector)->tag[(offset) + 1]) >> (((shiftvec)->tag[(offset) + 1])));	\
	}

#define vector_primitive_shift_right_l4(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l2(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_right_l2(vector,shiftvec,results,((offset) + 2),tag);		\
	}

#define vector_primitive_shift_right_l8(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l4(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_right_l4(vector,shiftvec,results,((offset) + 4),tag);		\
	}

#define vector_primitive_shift_right_l16(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l8(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_right_l8(vector,shiftvec,results,((offset) + 8),tag);		\
	}

#define vector_primitive_shift_right_l32(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l16(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_right_l16(vector,shiftvec,results,((offset) + 16),tag);	\
	}

#define vector_primitive_shift_right_l64(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l32(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_right_l32(vector,shiftvec,results,((offset) + 32),tag);	\
	}

#define vector_primitive_shift_right_l128(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l64(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_right_l64(vector,shiftvec,results,((offset) + 64),tag);	\
	}

#define vector_primitive_shift_right_l256(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l128(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_right_l128(vector,shiftvec,results,((offset) + 128),tag);	\
	}

#define vector_primitive_shift_right_l512(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_right_l256(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_right_l256(vector,shiftvec,results,((offset) + 256),tag);	\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_INSTRUCTIONS__
#	define vector_primitive_shift_right_int8l2(vector,shiftvec,results)		vector_primitive_shift_right_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_int16l2(vector,shiftvec,results)		vector_primitive_shift_right_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_int32l2(vector,shiftvec,results)		vector_primitive_shift_right_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_uint8l2(vector,shiftvec,results)		vector_primitive_shift_right_l2(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_right_uint16l2(vector,shiftvec,results)	vector_primitive_shift_right_l2(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_right_uint32l2(vector,shiftvec,results)	vector_primitive_shift_right_l2(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_right_int8l4(vector,shiftvec,results)		vector_primitive_shift_right_l4(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_int16l4(vector,shiftvec,results)		vector_primitive_shift_right_l4(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_uint8l4(vector,shiftvec,results)		vector_primitive_shift_right_l4(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_right_uint16l4(vector,shiftvec,results)	vector_primitive_shift_right_l4(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_right_int8l8(vector,shiftvec,results)		vector_primitive_shift_right_l8(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_uint8l8(vector,shiftvec,results)		vector_primitive_shift_right_l8(vector,shiftvec,results,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_INSTRUCTIONS__

#	define vector_primitive_shift_right_int8l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int8l8((vector_typename(int8,8)*)(vector),(vector_typename(int8,8)*)(shiftvec),								\
			(vector_typename(int8,8)*)(results));																															\
		vector_primitive_shift_right_int8l8((((vector_typename(int8,8)*)(vector)) + 1),(((vector_typename(int8,8)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint8l16_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint8l8((vector_typename(uint8,8)*)(vector),(vector_typename(uint8,8)*)(shiftvec),							\
			(vector_typename(uint8,8)*)(results));																															\
		vector_primitive_shift_right_uint8l8((((vector_typename(uint8,8)*)(vector)) + 1),(((vector_typename(uint8,8)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int16l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int16l4((vector_typename(int16,4)*)(vector),(vector_typename(int16,4)*)(shiftvec),							\
			(vector_typename(int16,4)*)(results));																															\
		vector_primitive_shift_right_int16l4((((vector_typename(int16,4)*)(vector)) + 1),(((vector_typename(int16,4)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint16l8_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint16l4((vector_typename(uint16,4)*)(vector),(vector_typename(uint16,4)*)(shiftvec),						\
			(vector_typename(uint16,4)*)(results));																														\
		vector_primitive_shift_right_uint16l4((((vector_typename(uint16,4)*)(vector)) + 1),(((vector_typename(uint16,4)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int32l4_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int32l2((vector_typename(int32,2)*)(vector),(vector_typename(int32,2)*)(shiftvec),							\
			(vector_typename(int32,2)*)(results));																															\
		vector_primitive_shift_right_int32l2((((vector_typename(int32,2)*)(vector)) + 1),(((vector_typename(int32,2)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint32l4_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint32l2((vector_typename(uint32,2)*)(vector),(vector_typename(uint32,2)*)(shiftvec),						\
			(vector_typename(uint32,2)*)(results));																														\
		vector_primitive_shift_right_uint32l2((((vector_typename(uint32,2)*)(vector)) + 1),(((vector_typename(uint32,2)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int64l2_macro(vector,shiftvec,results)		vector_primitive_shift_right_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_right_uint64l2_macro(vector,shiftvec,results)	vector_primitive_shift_right_l2(vector,shiftvec,results,0,u)

#	define vector_primitive_shift_right_int8l16(vector,shiftvec,results)		vector_primitive_shift_right_int8l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint8l16(vector,shiftvec,results)	vector_primitive_shift_right_uint8l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int16l8(vector,shiftvec,results)		vector_primitive_shift_right_int16l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint16l8(vector,shiftvec,results)	vector_primitive_shift_right_uint16l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int32l4(vector,shiftvec,results)		vector_primitive_shift_right_int32l4_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint32l4(vector,shiftvec,results)	vector_primitive_shift_right_uint32l4_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int64l2(vector,shiftvec,results)		vector_primitive_shift_right_int64l2_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint64l2(vector,shiftvec,results)	vector_primitive_shift_right_uint64l2_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_INSTRUCTIONS__

#	define vector_primitive_shift_right_int8l32_macro(vector,shiftvec,results)																				\
	{																																									\
	vector_primitive_shift_right_int8l16((vector_typename(int8,16)*)(vector),(vector_typename(int8,16)*)(shiftvec),							\
			(vector_typename(int8,16)*)(results));																														\
		vector_primitive_shift_right_int8l16((((vector_typename(int8,16)*)(vector)) + 1),(((vector_typename(int8,16)*)(shiftvec)) + 1),	\
			(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint8l32_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint8l16((vector_typename(uint8,16)*)(vector),(vector_typename(uint8,16)*)(shiftvec),						\
			(vector_typename(uint8,16)*)(results));																														\
		vector_primitive_shift_right_uint8l16((((vector_typename(uint8,16)*)(vector)) + 1),(((vector_typename(uint8,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int16l16_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_int16l8((vector_typename(int16,8)*)(vector),(vector_typename(int16,8)*)(shiftvec),							\
			(vector_typename(int16,8)*)(results));																															\
		vector_primitive_shift_right_int16l8((((vector_typename(int16,8)*)(vector)) + 1),(((vector_typename(int16,8)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint16l16_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint16l8((vector_typename(uint16,8)*)(vector),(vector_typename(uint16,8)*)(shiftvec),						\
			(vector_typename(uint16,8)*)(results));																														\
		vector_primitive_shift_right_uint16l8((((vector_typename(uint16,8)*)(vector)) + 1),(((vector_typename(uint16,8)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int32l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int32l4((vector_typename(int32,4)*)(vector),(vector_typename(int32,4)*)(shiftvec),							\
			(vector_typename(int32,4)*)(results));																															\
		vector_primitive_shift_right_int32l4((((vector_typename(int32,4)*)(vector)) + 1),(((vector_typename(int32,4)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint32l8_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint32l4((vector_typename(uint32,4)*)(vector),(vector_typename(uint32,4)*)(shiftvec),						\
			(vector_typename(uint32,4)*)(results));																														\
		vector_primitive_shift_right_uint32l4((((vector_typename(uint32,4)*)(vector)) + 1),(((vector_typename(uint32,4)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int64l4_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int64l2((vector_typename(int64,2)*)(vector),(vector_typename(int64,2)*)(shiftvec),							\
			(vector_typename(int64,2)*)(results));																															\
		vector_primitive_shift_right_int64l2((((vector_typename(int64,2)*)(vector)) + 1),(((vector_typename(int64,2)*)(shiftvec)) + 1),		\
			(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint64l4_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_right_uint64l2((vector_typename(uint64,2)*)(vector),(vector_typename(uint64,2)*)(shiftvec),						\
			(vector_typename(uint64,2)*)(results));																														\
		vector_primitive_shift_right_uint64l2((((vector_typename(uint64,2)*)(vector)) + 1),(((vector_typename(uint64,2)*)(shiftvec)) + 1),	\
			(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int8l32(vector,shiftvec,results)		vector_primitive_shift_right_int8l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint8l32(vector,shiftvec,results)	vector_primitive_shift_right_uint8l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int16l16(vector,shiftvec,results)	vector_primitive_shift_right_int16l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint16l16(vector,shiftvec,results)	vector_primitive_shift_right_uint16l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int32l8(vector,shiftvec,results)		vector_primitive_shift_right_int32l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint32l8(vector,shiftvec,results)	vector_primitive_shift_right_uint32l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int64l4(vector,shiftvec,results)		vector_primitive_shift_right_int64l4_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint64l4(vector,shiftvec,results)	vector_primitive_shift_right_uint64l4_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_512BIT_INSTRUCTIONS__

#	define vector_primitive_shift_right_int8l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_int8l32((vector_typename(int8,32)*)(vector),(vector_typename(int8,32)*)(shiftvec),								\
			(vector_typename(int8,32)*)(results));																																\
		vector_primitive_shift_right_int8l32((((vector_typename(int8,32)*)(vector)) + 1),(((vector_typename(int8,32)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint8l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint8l32((vector_typename(uint8,32)*)(vector),(vector_typename(uint8,32)*)(shiftvec),							\
			(vector_typename(uint8,32)*)(results));																															\
		vector_primitive_shift_right_uint8l32((((vector_typename(uint8,32)*)(vector)) + 1),(((vector_typename(uint8,32)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int16l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int16l16((vector_typename(int16,16)*)(vector),(vector_typename(int16,16)*)(shiftvec),							\
			(vector_typename(int16,16)*)(results));																															\
		vector_primitive_shift_right_int16l16((((vector_typename(int16,16)*)(vector)) + 1),(((vector_typename(int16,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint16l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint16l16((vector_typename(uint16,16)*)(vector),(vector_typename(uint16,16)*)(shiftvec),						\
			(vector_typename(uint16,16)*)(results));																															\
		vector_primitive_shift_right_uint16l16((((vector_typename(uint16,16)*)(vector)) + 1),(((vector_typename(uint16,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int32l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int32l8((vector_typename(int32,8)*)(vector),(vector_typename(int32,8)*)(shiftvec),								\
			(vector_typename(int32,8)*)(results));																																\
		vector_primitive_shift_right_int32l8((((vector_typename(int32,8)*)(vector)) + 1),(((vector_typename(int32,8)*)(shiftvec)) + 1),			\
			(((vector_typename(int32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint32l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint32l8((vector_typename(uint32,8)*)(vector),(vector_typename(uint32,8)*)(shiftvec),							\
			(vector_typename(uint32,8)*)(results));																															\
		vector_primitive_shift_right_uint32l8((((vector_typename(uint32,8)*)(vector)) + 1),(((vector_typename(uint32,8)*)(shiftvec)) + 1),		\
			(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int64l8_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_int64l4((vector_typename(int64,4)*)(vector),(vector_typename(int64,4)*)(shiftvec),								\
			(vector_typename(int64,4)*)(results));																																\
		vector_primitive_shift_right_int64l4((((vector_typename(int64,4)*)(vector)) + 1),(((vector_typename(int64,4)*)(shiftvec)) + 1),			\
			(((vector_typename(int64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint64l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint64l4((vector_typename(uint64,4)*)(vector),(vector_typename(uint64,4)*)(shiftvec),							\
			(vector_typename(uint64,4)*)(results));																															\
		vector_primitive_shift_right_uint64l4((((vector_typename(uint64,4)*)(vector)) + 1),(((vector_typename(uint64,4)*)(shiftvec)) + 1),		\
			(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int8l64(vector,shiftvec,results)		vector_primitive_shift_right_int8l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint8l64(vector,shiftvec,results)	vector_primitive_shift_right_uint8l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int16l32(vector,shiftvec,results)	vector_primitive_shift_right_int16l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint16l32(vector,shiftvec,results)	vector_primitive_shift_right_uint16l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int32l16(vector,shiftvec,results)	vector_primitive_shift_right_int32l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint32l16(vector,shiftvec,results)	vector_primitive_shift_right_uint32l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int64l8(vector,shiftvec,results)		vector_primitive_shift_right_int64l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint64l8(vector,shiftvec,results)	vector_primitive_shift_right_uint64l8_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_1024BIT_INSTRUCTIONS__

#	define vector_primitive_shift_right_int8l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int8l64((vector_typename(int8,64)*)(vector),(vector_typename(int8,64)*)(shiftvec),								\
			(vector_typename(int8,64)*)(results));																																\
		vector_primitive_shift_right_int8l64((((vector_typename(int8,64)*)(vector)) + 1),(((vector_typename(int8,64)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint8l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint8l64((vector_typename(uint8,64)*)(vector),(vector_typename(uint8,64)*)(shiftvec),							\
			(vector_typename(uint8,64)*)(results));																															\
		vector_primitive_shift_right_uint8l64((((vector_typename(uint8,64)*)(vector)) + 1),(((vector_typename(uint8,64)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int16l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int16l32((vector_typename(int16,32)*)(vector),(vector_typename(int16,32)*)(shiftvec),							\
			(vector_typename(int16,32)*)(results));																															\
		vector_primitive_shift_right_int16l32((((vector_typename(int16,32)*)(vector)) + 1),(((vector_typename(int16,32)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint16l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint16l32((vector_typename(uint16,32)*)(vector),(vector_typename(uint16,32)*)(shiftvec),						\
			(vector_typename(uint16,32)*)(results));																															\
		vector_primitive_shift_right_uint16l32((((vector_typename(uint16,32)*)(vector)) + 1),(((vector_typename(uint16,32)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int32l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int32l16((vector_typename(int32,16)*)(vector),(vector_typename(int32,16)*)(shiftvec),							\
			(vector_typename(int32,16)*)(results));																															\
		vector_primitive_shift_right_int32l16((((vector_typename(int32,16)*)(vector)) + 1),(((vector_typename(int32,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint32l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint32l16((vector_typename(uint32,16)*)(vector),(vector_typename(uint32,16)*)(shiftvec),						\
			(vector_typename(uint32,16)*)(results));																															\
		vector_primitive_shift_right_uint32l16((((vector_typename(uint32,16)*)(vector)) + 1),(((vector_typename(uint32,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int64l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int64l8((vector_typename(int64,8)*)(vector),(vector_typename(int64,8)*)(shiftvec),								\
			(vector_typename(int64,8)*)(results));																																\
		vector_primitive_shift_right_int64l8((((vector_typename(int64,8)*)(vector)) + 1),(((vector_typename(int64,8)*)(shiftvec)) + 1),			\
			(((vector_typename(int64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint64l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint64l8((vector_typename(uint64,8)*)(vector),(vector_typename(uint64,8)*)(shiftvec),							\
			(vector_typename(uint64,8)*)(results));																															\
		vector_primitive_shift_right_uint64l8((((vector_typename(uint64,8)*)(vector)) + 1),(((vector_typename(uint64,8)*)(shiftvec)) + 1),		\
			(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int8l128(vector,shiftvec,results)	vector_primitive_shift_right_int8l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint8l128(vector,shiftvec,results)	vector_primitive_shift_right_uint8l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int16l64(vector,shiftvec,results)	vector_primitive_shift_right_int16l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint16l64(vector,shiftvec,results)	vector_primitive_shift_right_uint16l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int32l32(vector,shiftvec,results)	vector_primitive_shift_right_int32l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint32l32(vector,shiftvec,results)	vector_primitive_shift_right_uint32l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int64l16(vector,shiftvec,results)	vector_primitive_shift_right_int64l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint64l16(vector,shiftvec,results)	vector_primitive_shift_right_uint64l16_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_2048BIT_INSTRUCTIONS__

#	define vector_primitive_shift_right_int8l256_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int8l128((vector_typename(int8,128)*)(vector),(vector_typename(int8,128)*)(shiftvec),							\
			(vector_typename(int8,128)*)(results));																															\
		vector_primitive_shift_right_int8l128((((vector_typename(int8,128)*)(vector)) + 1),(((vector_typename(int8,128)*)(shiftvec)) + 1),		\
			(((vector_typename(int8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint8l256_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint8l128((vector_typename(uint8,128)*)(vector),(vector_typename(uint8,128)*)(shiftvec),						\
			(vector_typename(uint8,128)*)(results));																															\
		vector_primitive_shift_right_uint8l128((((vector_typename(uint8,128)*)(vector)) + 1),(((vector_typename(uint8,128)*)(shiftvec)) + 1),	\
			(((vector_typename(uint8,128)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int16l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int16l64((vector_typename(int16,64)*)(vector),(vector_typename(int16,64)*)(shiftvec),							\
			(vector_typename(int16,64)*)(results));																															\
		vector_primitive_shift_right_int16l64((((vector_typename(int16,64)*)(vector)) + 1),(((vector_typename(int16,64)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint16l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint16l64((vector_typename(uint16,64)*)(vector),(vector_typename(uint16,64)*)(shiftvec),						\
			(vector_typename(uint16,64)*)(results));																															\
		vector_primitive_shift_right_uint16l64((((vector_typename(uint16,64)*)(vector)) + 1),(((vector_typename(uint16,64)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int32l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int32l32((vector_typename(int32,32)*)(vector),(vector_typename(int32,32)*)(shiftvec),							\
			(vector_typename(int32,32)*)(results));																															\
		vector_primitive_shift_right_int32l32((((vector_typename(int32,32)*)(vector)) + 1),(((vector_typename(int32,32)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint32l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint32l32((vector_typename(uint32,32)*)(vector),(vector_typename(uint32,32)*)(shiftvec),						\
			(vector_typename(uint32,32)*)(results));																															\
		vector_primitive_shift_right_uint32l32((((vector_typename(uint32,32)*)(vector)) + 1),(((vector_typename(uint32,32)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int64l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_int64l16((vector_typename(int64,16)*)vector,(vector_typename(int64,16)*)(shiftvec),								\
			(vector_typename(int64,16)*)(results));																															\
		vector_primitive_shift_right_int64l16((((vector_typename(int64,16)*)(vector)) + 1),(((vector_typename(int64,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint64l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_right_uint64l16((vector_typename(uint64,16)*)(vector),(vector_typename(uint64,16)*)(shiftvec),						\
			(vector_typename(uint64,16)*)(results));																															\
		vector_primitive_shift_right_uint64l16((((vector_typename(uint64,16)*)(vector)) + 1),(((vector_typename(uint64,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint64,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int8l256(vector,shiftvec,results)	vector_primitive_shift_right_int8l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint8l256(vector,shiftvec,results)	vector_primitive_shift_right_uint8l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int16l128(vector,shiftvec,results)	vector_primitive_shift_right_int16l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint16l128(vector,shiftvec,results)	vector_primitive_shift_right_uint16l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int32l64(vector,shiftvec,results)	vector_primitive_shift_right_int32l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint32l64(vector,shiftvec,results)	vector_primitive_shift_right_uint32l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int64l32(vector,shiftvec,results)	vector_primitive_shift_right_int64l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint64l32(vector,shiftvec,results)	vector_primitive_shift_right_uint64l32_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_RIGHT_4096BIT_INSTRUCTIONS__

#	define vector_primitive_shift_right_int8l512_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_int8l256((vector_typename(int8,256)*)(vector),(vector_typename(int8,256)*)(shiftvec),								\
			(vector_typename(int8,256)*)(results));																																\
		vector_primitive_shift_right_int8l256((((vector_typename(int8,256)*)(vector)) + 1),(((vector_typename(int8,256)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint8l512_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_uint8l256((vector_typename(uint8,256)*)(vector),(vector_typename(uint8,256)*)(shiftvec),							\
			(vector_typename(uint8,256)*)(results));																																\
		vector_primitive_shift_right_uint8l256((((vector_typename(uint8,256)*)(vector)) + 1),(((vector_typename(uint8,256)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,256)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int16l256_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_int16l128((vector_typename(int16,128)*)(vector),(vector_typename(int16,128)*)(shiftvec),							\
			(vector_typename(int16,128)*)(results));																																\
		vector_primitive_shift_right_int16l128((((vector_typename(int16,128)*)(vector)) + 1),(((vector_typename(int16,128)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint16l256_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_uint16l128((vector_typename(uint16,128)*)(vector),(vector_typename(uint16,128)*)(shiftvec),						\
			(vector_typename(uint16,128)*)(results));																																\
		vector_primitive_shift_right_uint16l128((((vector_typename(uint16,128)*)(vector)) + 1),(((vector_typename(uint16,128)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,128)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int32l128_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_int32l64((vector_typename(int32,64)*)(vector),(vector_typename(int32,64)*)(shiftvec),								\
			(vector_typename(int32,64)*)(results));																																\
		vector_primitive_shift_right_int32l64((((vector_typename(int32,64)*)(vector)) + 1),(((vector_typename(int32,64)*)(shiftvec)) + 1),			\
			(((vector_typename(int32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint32l128_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_uint32l64((vector_typename(uint32,64)*)(vector),(vector_typename(uint32,64)*)(shiftvec),							\
			(vector_typename(uint32,64)*)(results));																																\
		vector_primitive_shift_right_uint32l64((((vector_typename(uint32,64)*)(vector)) + 1),(((vector_typename(uint32,64)*)(shiftvec)) + 1),		\
			(((vector_typename(uint32,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int64l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_int64l32((vector_typename(int64,32)*)(vector),(vector_typename(int64,32)*)(shiftvec),								\
			(vector_typename(int64,32)*)(results));																																\
		vector_primitive_shift_right_int64l32((((vector_typename(int64,32)*)(vector)) + 1),(((vector_typename(int64,32)*)(shiftvec)) + 1),			\
			(((vector_typename(int64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_uint64l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_right_uint64l32((vector_typename(uint64,32)*)(vector),(vector_typename(uint64,32)*)(shiftvec),							\
			(vector_typename(uint64,32)*)(results));																																\
		vector_primitive_shift_right_uint64l32((((vector_typename(uint64,32)*)(vector)) + 1),(((vector_typename(uint64,32)*)(shiftvec)) + 1),		\
			(((vector_typename(uint64,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_right_int8l512(vector,shiftvec,results)	vector_primitive_shift_right_int8l512_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint8l512(vector,shiftvec,results)	vector_primitive_shift_right_uint8l512_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int16l256(vector,shiftvec,results)	vector_primitive_shift_right_int16l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint16l256(vector,shiftvec,results)	vector_primitive_shift_right_uint16l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int32l128(vector,shiftvec,results)	vector_primitive_shift_right_int32l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint32l128(vector,shiftvec,results)	vector_primitive_shift_right_uint32l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_int64l64(vector,shiftvec,results)	vector_primitive_shift_right_int64l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_right_uint64l64(vector,shiftvec,results)	vector_primitive_shift_right_uint64l64_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_RIGHT_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_shift_right_charl2		vector_primitive_shift_right_int8l2
#define vector_primitive_shift_right_ucharl2		vector_primitive_shift_right_uint8l2
#define vector_primitive_shift_right_shortl2		vector_primitive_shift_right_int8l2
#define vector_primitive_shift_right_ushortl2	vector_primitive_shift_right_uint8l2
#define vector_primitive_shift_right_intl2		vector_primitive_shift_right_int32l2
#define vector_primitive_shift_right_uintl2		vector_primitive_shift_right_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_right_longl2	vector_primitive_shift_right_int64l2
#	define vector_primitive_shift_right_ulongl2	vector_primitive_shift_right_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl2	vector_primitive_shift_right_int32l2
#	define vector_primitive_shift_right_ulongl2	vector_primitive_shift_right_uint32l2
#endif

#define vector_primitive_shift_right_charl4		vector_primitive_shift_right_int8l4
#define vector_primitive_shift_right_ucharl4		vector_primitive_shift_right_uint8l4
#define vector_primitive_shift_right_shortl4		vector_primitive_shift_right_int16l4
#define vector_primitive_shift_right_ushortl4	vector_primitive_shift_right_uint16l4
#define vector_primitive_shift_right_intl4		vector_primitive_shift_right_int32l4
#define vector_primitive_shift_right_uintl4		vector_primitive_shift_right_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_right_longl4	vector_primitive_shift_right_int64l4
#	define vector_primitive_shift_right_ulongl4	vector_primitive_shift_right_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl4	vector_primitive_shift_right_int32l4
#	define vector_primitive_shift_right_ulongl4	vector_primitive_shift_right_uint32l4
#endif

#define vector_primitive_shift_right_charl8		vector_primitive_shift_right_int8l8
#define vector_primitive_shift_right_ucharl8		vector_primitive_shift_right_uint8l8
#define vector_primitive_shift_right_shortl8		vector_primitive_shift_right_int16l8
#define vector_primitive_shift_right_ushortl8	vector_primitive_shift_right_uint16l8
#define vector_primitive_shift_right_intl8		vector_primitive_shift_right_int32l8
#define vector_primitive_shift_right_uintl8		vector_primitive_shift_right_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_right_longl8	vector_primitive_shift_right_int64l8
#	define vector_primitive_shift_right_ulongl8	vector_primitive_shift_right_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl8	vector_primitive_shift_right_int32l8
#	define vector_primitive_shift_right_ulongl8	vector_primitive_shift_right_uint32l8
#endif

#define vector_primitive_shift_right_charl16		vector_primitive_shift_right_int8l16
#define vector_primitive_shift_right_ucharl16	vector_primitive_shift_right_uint8l16
#define vector_primitive_shift_right_shortl16	vector_primitive_shift_right_int16l16
#define vector_primitive_shift_right_ushortl16	vector_primitive_shift_right_uint16l16
#define vector_primitive_shift_right_intl16		vector_primitive_shift_right_int32l16
#define vector_primitive_shift_right_uintl16		vector_primitive_shift_right_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_right_longl16	vector_primitive_shift_right_int64l16
#	define vector_primitive_shift_right_ulongl16	vector_primitive_shift_right_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl16	vector_primitive_shift_right_int32l16
#	define vector_primitive_shift_right_ulongl16	vector_primitive_shift_right_uint32l16
#endif

#define vector_primitive_shift_right_charl32		vector_primitive_shift_right_int8l32
#define vector_primitive_shift_right_ucharl32	vector_primitive_shift_right_uint8l32
#define vector_primitive_shift_right_shortl32	vector_primitive_shift_right_int16l32
#define vector_primitive_shift_right_ushortl32	vector_primitive_shift_right_uint16l32
#define vector_primitive_shift_right_intl32		vector_primitive_shift_right_int32l32
#define vector_primitive_shift_right_uintl32		vector_primitive_shift_right_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_right_longl32	vector_primitive_shift_right_int64l32
#	define vector_primitive_shift_right_ulongl32	vector_primitive_shift_right_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl32	vector_primitive_shift_right_int32l32
#	define vector_primitive_shift_right_ulongl32	vector_primitive_shift_right_uint32l32
#endif

#define vector_primitive_shift_right_charl64		vector_primitive_shift_right_int8l64
#define vector_primitive_shift_right_ucharl64	vector_primitive_shift_right_uint8l64
#define vector_primitive_shift_right_shortl64	vector_primitive_shift_right_int16l64
#define vector_primitive_shift_right_ushortl64	vector_primitive_shift_right_uint16l64
#define vector_primitive_shift_right_intl64		vector_primitive_shift_right_int32l64
#define vector_primitive_shift_right_uintl64		vector_primitive_shift_right_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_right_longl64	vector_primitive_shift_right_int64l64
#	define vector_primitive_shift_right_ulongl64	vector_primitive_shift_right_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl64	vector_primitive_shift_right_int32l64
#	define vector_primitive_shift_right_ulongl64	vector_primitive_shift_right_uint32l64
#endif

#define vector_primitive_shift_right_charl128		vector_primitive_shift_right_int8l128
#define vector_primitive_shift_right_ucharl128		vector_primitive_shift_right_uint8l128
#define vector_primitive_shift_right_shortl128		vector_primitive_shift_right_int16l128
#define vector_primitive_shift_right_ushortl128		vector_primitive_shift_right_uint16l128
#define vector_primitive_shift_right_intl128			vector_primitive_shift_right_int32l128
#define vector_primitive_shift_right_uintl128		vector_primitive_shift_right_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_right_longl128		vector_primitive_shift_right_int32l128
#	define vector_primitive_shift_right_ulongl128	vector_primitive_shift_right_uint32l128
#endif

#define vector_primitive_shift_right_charl256		vector_primitive_shift_right_int8l256
#define vector_primitive_shift_right_ucharl256		vector_primitive_shift_right_uint8l256
#define vector_primitive_shift_right_shortl256		vector_primitive_shift_right_int16l256
#define vector_primitive_shift_right_ushortl256		vector_primitive_shift_right_uint16l256

#define vector_primitive_shift_right_charl64			vector_primitive_shift_right_int8l64
#define vector_primitive_shift_right_ucharl64		vector_primitive_shift_right_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define shrv_s8l2		vector_primitive_shift_right_int8l2
#define shrv_s16l2	vector_primitive_shift_right_int16l2
#define shrv_s32l2	vector_primitive_shift_right_int32l2
#define shrv_s8l4		vector_primitive_shift_right_int8l4
#define shrv_s16l4	vector_primitive_shift_right_int16l4
#define shrv_s8l8		vector_primitive_shift_right_int8l8
#define shrv_u8l2		vector_primitive_shift_right_uint8l2
#define shrv_u16l2	vector_primitive_shift_right_uint16l2
#define shrv_u32l2	vector_primitive_shift_right_uint32l2
#define shrv_u8l4		vector_primitive_shift_right_uint8l4
#define shrv_u16l4	vector_primitive_shift_right_uint16l4
#define shrv_u8l8		vector_primitive_shift_right_uint8l8

#define shrv_s8l16	vector_primitive_shift_right_int8l16
#define shrv_s16l8	vector_primitive_shift_right_int16l8
#define shrv_s32l4	vector_primitive_shift_right_int32l4
#define shrv_s64l2	vector_primitive_shift_right_int64l2
#define shrv_u8l16	vector_primitive_shift_right_uint8l16
#define shrv_u16l8	vector_primitive_shift_right_uint16l8
#define shrv_u32l4	vector_primitive_shift_right_uint32l4
#define shrv_u64l2	vector_primitive_shift_right_uint64l2

#define shrv_s8l32	vector_primitive_shift_right_int8l32
#define shrv_u8l32	vector_primitive_shift_right_uint8l32
#define shrv_s16l16	vector_primitive_shift_right_int16l16
#define shrv_u16l16	vector_primitive_shift_right_uint16l16
#define shrv_s32l8	vector_primitive_shift_right_int32l8
#define shrv_u32l8	vector_primitive_shift_right_uint32l8
#define shrv_s64l4	vector_primitive_shift_right_int64l4
#define shrv_u64l4	vector_primitive_shift_right_uint64l4

#define shrv_s8l64	vector_primitive_shift_right_int8l64
#define shrv_u8l64	vector_primitive_shift_right_uint8l64
#define shrv_s16l32	vector_primitive_shift_right_int16l32
#define shrv_u16l32	vector_primitive_shift_right_uint16l32
#define shrv_s32l16	vector_primitive_shift_right_int32l16
#define shrv_u32l16	vector_primitive_shift_right_uint32l16
#define shrv_s64l8	vector_primitive_shift_right_int64l8
#define shrv_u64l8	vector_primitive_shift_right_uint64l8

#define shrv_s8l128	vector_primitive_shift_right_int8l128
#define shrv_u8l128	vector_primitive_shift_right_uint8l128
#define shrv_s16l64	vector_primitive_shift_right_int16l64
#define shrv_u16l64	vector_primitive_shift_right_uint16l64
#define shrv_s32l32	vector_primitive_shift_right_int32l32
#define shrv_u32l32	vector_primitive_shift_right_uint32l32
#define shrv_s64l16	vector_primitive_shift_right_int64l16
#define shrv_u64l16	vector_primitive_shift_right_uint64l16

#define shrv_s8l256	vector_primitive_shift_right_int8l256
#define shrv_u8l256	vector_primitive_shift_right_uint8l256
#define shrv_s16l128	vector_primitive_shift_right_int16l128
#define shrv_u16l128	vector_primitive_shift_right_uint16l128
#define shrv_s32l64	vector_primitive_shift_right_int32l64
#define shrv_u32l64	vector_primitive_shift_right_uint32l64
#define shrv_s64l32	vector_primitive_shift_right_int64l32
#define shrv_u64l32	vector_primitive_shift_right_uint64l32

#define shrv_s8l512	vector_primitive_shift_right_int8l512
#define shrv_u8l512	vector_primitive_shift_right_uint8l512
#define shrv_s16l256	vector_primitive_shift_right_int16l256
#define shrv_u16l256	vector_primitive_shift_right_uint16l256
#define shrv_s32l128	vector_primitive_shift_right_int32l128
#define shrv_u32l128	vector_primitive_shift_right_uint32l128
#define shrv_s64l64	vector_primitive_shift_right_int64l64
#define shrv_u64l64	vector_primitive_shift_right_uint64l64

#define shrv_charl2			vector_primitive_shift_right_charl2
#define shrv_ucharl2			vector_primitive_shift_right_ucharl2
#define shrv_shortl2			vector_primitive_shift_right_shortl2
#define shrv_ushortl2		vector_primitive_shift_right_ushortl2
#define shrv_intl2			vector_primitive_shift_right_intl2
#define shrv_uintl2			vector_primitive_shift_right_uintl2
#define shrv_longl2			vector_primitive_shift_right_longl2
#define shrv_ulongl2			vector_primitive_shift_right_ulongl2
#define shrv_longlongl2		vector_primitive_shift_right_longlongl2
#define shrv_ulonglongl2	vector_primitive_shift_right_ulonglongl2

#define shrv_charl4			vector_primitive_shift_right_charl4
#define shrv_ucharl4			vector_primitive_shift_right_ucharl4
#define shrv_shortl4			vector_primitive_shift_right_shortl4
#define shrv_ushortl4		vector_primitive_shift_right_ushortl4
#define shrv_intl4			vector_primitive_shift_right_intl4
#define shrv_uintl4			vector_primitive_shift_right_uintl4
#define shrv_longl4			vector_primitive_shift_right_longl4
#define shrv_ulongl4			vector_primitive_shift_right_ulongl4
#define shrv_longlongl4		vector_primitive_shift_right_longlongl4
#define shrv_ulonglongl4	vector_primitive_shift_right_ulonglongl4

#define shrv_charl8			vector_primitive_shift_right_charl8
#define shrv_ucharl8			vector_primitive_shift_right_ucharl8
#define shrv_shortl8			vector_primitive_shift_right_shortl8
#define shrv_ushortl8		vector_primitive_shift_right_ushortl8
#define shrv_intl8			vector_primitive_shift_right_intl8
#define shrv_uintl8			vector_primitive_shift_right_uintl8
#define shrv_longl8			vector_primitive_shift_right_longl8
#define shrv_ulongl8			vector_primitive_shift_right_ulongl8
#define shrv_longlongl8		vector_primitive_shift_right_longlongl8
#define shrv_ulonglongl8	vector_primitive_shift_right_ulonglongl8

#define shrv_charl16			vector_primitive_shift_right_charl16
#define shrv_ucharl16		vector_primitive_shift_right_ucharl16
#define shrv_short16			vector_primitive_shift_right_shortl16
#define shrv_ushort16		vector_primitive_shift_right_ushortl16
#define shrv_intl16			vector_primitive_shift_right_intl16
#define shrv_uintl16			vector_primitive_shift_right_uintl16
#define shrv_longl16			vector_primitive_shift_right_longl16
#define shrv_ulongl16		vector_primitive_shift_right_ulongl16
#define shrv_longlongl16	vector_primitive_shift_right_longlongl16
#define shrv_ulonglongl16	vector_primitive_shift_right_ulonglongl16

#define shrv_charl32			vector_primitive_shift_right_charl32
#define shrv_ucharl32		vector_primitive_shift_right_ucharl32
#define shrv_shortl32		vector_primitive_shift_right_shortl32
#define shrv_ushortl32		vector_primitive_shift_right_ushortl32
#define shrv_intl32			vector_primitive_shift_right_intl32
#define shrv_uintl32			vector_primitive_shift_right_uintl32
#define shrv_longl32			vector_primitive_shift_right_longl32
#define shrv_ulongl32		vector_primitive_shift_right_ulongl32
#define shrv_longlongl32	vector_primitive_shift_right_longlongl32
#define shrv_ulonglongl32	vector_primitive_shift_right_ulonglongl32

#define shrv_charl64			vector_primitive_shift_right_charl64
#define shrv_ucharl64		vector_primitive_shift_right_ucharl64
#define shrv_shortl64		vector_primitive_shift_right_shortl64
#define shrv_ushortl64		vector_primitive_shift_right_ushortl64
#define shrv_intl64			vector_primitive_shift_right_intl64
#define shrv_uintl64			vector_primitive_shift_right_uintl64
#define shrv_longl64			vector_primitive_shift_right_longl64
#define shrv_ulongl64		vector_primitive_shift_right_ulongl64
#define shrv_longlongl64	vector_primitive_shift_right_longlongl64
#define shrv_ulonglongl64	vector_primitive_shift_right_ulonglongl64

#define shrv_charl128		vector_primitive_shift_right_charl128
#define shrv_ucharl128		vector_primitive_shift_right_ucharl128
#define shrv_shortl128		vector_primitive_shift_right_shortl128
#define shrv_ushortl128		vector_primitive_shift_right_ushortl128
#define shrv_intl128			vector_primitive_shift_right_intl128
#define shrv_uintl128		vector_primitive_shift_right_uintl128
#define shrv_longl128		vector_primitive_shift_right_longl128
#define shrv_ulongl128		vector_primitive_shift_right_ulongl128

#define shrv_charl256		vector_primitive_shift_right_charl256
#define shrv_ucharl256		vector_primitive_shift_right_ucharl256
#define shrv_shortl256		vector_primitive_shift_right_shortl256
#define shrv_ushortl256		vector_primitive_shift_right_ushortl256

#define shrv_charl512		vector_primitive_shift_right_charl512
#define shrv_ucharl512		vector_primitive_shift_right_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : shrvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized bitwise shift right function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vector   - The vector to shift to the right by @shiftvec bits.
 *                 @shiftvec - The vector that holds the number of bits to shift per vector element.
 * Return        : @results  - The vector to hold the results of the @vector >> @shiftvec operation.
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl8(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl8(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl4(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl4(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl2(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl2(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl16(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl16(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl8(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl8(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl4(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl4(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl32(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl32(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl16(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl16(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl8(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl8(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl64(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl64(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl32(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl32(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl16(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl16(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl128(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl128(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl64(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl64(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl32(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl32(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl256(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl256(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl128(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl128(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl64(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl64(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
shrvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shrv_charl512(vector, shiftvec, results); }

static inline void
shrvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shrv_ucharl512(vector, shiftvec, results); }

static inline void
shrvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shrv_shortl256(vector, shiftvec, results); }

static inline void
shrvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shrv_ushortl256(vector, shiftvec, results); }

static inline void
shrvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shrv_intl128(vector, shiftvec, results); }

static inline void
shrvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shrv_uintl128(vector, shiftvec, results); }

#endif

static inline void
shrvl (const vector_typeof(long)* vector, const vector_typeof(long)* shiftvec, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_shift_left_l1(vector,shiftvec,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shrv_longl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shrv_longl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shrv_longl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shrv_longl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shrv_longl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shrv_longl64(vector, shiftvec, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	shrv_longl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shrv_longl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shrv_longl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shrv_longl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shrv_longl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shrv_longl64(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shrv_longl128(vector, shiftvec, results);
#	endif
#endif
}

static inline void
shrvul (const vector_typeof(ulong)* vector, const vector_typeof(ulong)* shiftvec, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_shift_left_l1(vector,shiftvec,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shrv_ulongl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shrv_ulongl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shrv_ulongl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shrv_ulongl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shrv_ulongl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shrv_ulongl64(vector, shiftvec, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	shrv_ulongl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shrv_ulongl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shrv_ulongl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shrv_ulongl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shrv_ulongl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shrv_ulongl64(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shrv_ulongl128(vector, shiftvec, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_SHIFT_RIGHT_H__ */
