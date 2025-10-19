
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_shift_left.h                                                  **
 **  Description: Vector {x} << {y} primitives.                                                   **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_SHIFT_LEFT_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_SHIFT_LEFT_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_64BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int8,2) (a,b,c)
#	define vector_primitive_shift_left_int16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int16,2) (a,b,c)
#	define vector_primitive_shift_left_int32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int32,2) (a,b,c)
#	define vector_primitive_shift_left_int8l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int8,4) (a,b,c)
#	define vector_primitive_shift_left_int16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int16,4) (a,b,c)
#	define vector_primitive_shift_left_int8l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int8,8) (a,b,c)
#	define vector_primitive_shift_left_uint8l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,2) (a,b,c)
#	define vector_primitive_shift_left_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,2) (a,b,c)
#	define vector_primitive_shift_left_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint32,2) (a,b,c)
#	define vector_primitive_shift_left_uint8l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,4) (a,b,c)
#	define vector_primitive_shift_left_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,4) (a,b,c)
#	define vector_primitive_shift_left_uint8l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_64BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int8,2) (a,b,c)
#	define vector_primitive_shift_left_int16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int16,2) (a,b,c)
#	define vector_primitive_shift_left_int32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int32,2) (a,b,c)
#	define vector_primitive_shift_left_int8l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int8,4) (a,b,c)
#	define vector_primitive_shift_left_int16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int16,4) (a,b,c)
#	define vector_primitive_shift_left_int8l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int8,8) (a,b,c)
#	define vector_primitive_shift_left_uint8l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,2) (a,b,c)
#	define vector_primitive_shift_left_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,2) (a,b,c)
#	define vector_primitive_shift_left_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,2) (a,b,c)
#	define vector_primitive_shift_left_uint8l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,4) (a,b,c)
#	define vector_primitive_shift_left_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,4) (a,b,c)
#	define vector_primitive_shift_left_uint8l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_128BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int8,16) (a,b,c)
#	define vector_primitive_shift_left_int16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int16,8) (a,b,c)
#	define vector_primitive_shift_left_int32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int32,4) (a,b,c)
#	define vector_primitive_shift_left_int64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int64,2) (a,b,c)
#	define vector_primitive_shift_left_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,16) (a,b,c)
#	define vector_primitive_shift_left_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,8) (a,b,c)
#	define vector_primitive_shift_left_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint32,4) (a,b,c)
#	define vector_primitive_shift_left_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_128BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int8,16) (a,b,c)
#	define vector_primitive_shift_left_int16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int16,8) (a,b,c)
#	define vector_primitive_shift_left_int32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int32,4) (a,b,c)
#	define vector_primitive_shift_left_int64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int64,2) (a,b,c)
#	define vector_primitive_shift_left_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,16) (a,b,c)
#	define vector_primitive_shift_left_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,8) (a,b,c)
#	define vector_primitive_shift_left_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,4) (a,b,c)
#	define vector_primitive_shift_left_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_256BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int8,32) (a,b,c)
#	define vector_primitive_shift_left_int16l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int16,16) (a,b,c)
#	define vector_primitive_shift_left_int32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int32,8) (a,b,c)
#	define vector_primitive_shift_left_int64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int64,4) (a,b,c)
#	define vector_primitive_shift_left_uint8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,uint8,32) (a,b,c)
#	define vector_primitive_shift_left_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,16) (a,b,c)
#	define vector_primitive_shift_left_uint32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,uint32,8) (a,b,c)
#	define vector_primitive_shift_left_uint64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_256BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int8,32) (a,b,c)
#	define vector_primitive_shift_left_int16l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int16,16) (a,b,c)
#	define vector_primitive_shift_left_int32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int32,8) (a,b,c)
#	define vector_primitive_shift_left_int64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int64,4) (a,b,c)
#	define vector_primitive_shift_left_uint8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,32) (a,b,c)
#	define vector_primitive_shift_left_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,16) (a,b,c)
#	define vector_primitive_shift_left_uint32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,8) (a,b,c)
#	define vector_primitive_shift_left_uint64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_512BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int8,64) (a,b,c)
#	define vector_primitive_shift_left_int16l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int16,32) (a,b,c)
#	define vector_primitive_shift_left_int32l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int32,16) (a,b,c)
#	define vector_primitive_shift_left_int64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int64,8) (a,b,c)
#	define vector_primitive_shift_left_uint8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,uint8,64) (a,b,c)
#	define vector_primitive_shift_left_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,32) (a,b,c)
#	define vector_primitive_shift_left_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint32,16) (a,b,c)
#	define vector_primitive_shift_left_uint64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_512BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int8,64) (a,b,c)
#	define vector_primitive_shift_left_int16l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int16,32) (a,b,c)
#	define vector_primitive_shift_left_int32l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int32,16) (a,b,c)
#	define vector_primitive_shift_left_int64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int64,8) (a,b,c)
#	define vector_primitive_shift_left_uint8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,64) (a,b,c)
#	define vector_primitive_shift_left_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,32) (a,b,c)
#	define vector_primitive_shift_left_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,16) (a,b,c)
#	define vector_primitive_shift_left_uint64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_1024BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l128(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int8,128) (a,b,c)
#	define vector_primitive_shift_left_int16l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int16,64) (a,b,c)
#	define vector_primitive_shift_left_int32l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int32,32) (a,b,c)
#	define vector_primitive_shift_left_int64l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int64,16) (a,b,c)
#	define vector_primitive_shift_left_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,128) (a,b,c)
#	define vector_primitive_shift_left_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,64) (a,b,c)
#	define vector_primitive_shift_left_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint32,32) (a,b,c)
#	define vector_primitive_shift_left_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_1024BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l128(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int8,128) (a,b,c)
#	define vector_primitive_shift_left_int16l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int16,64) (a,b,c)
#	define vector_primitive_shift_left_int32l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int32,32) (a,b,c)
#	define vector_primitive_shift_left_int64l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int64,16) (a,b,c)
#	define vector_primitive_shift_left_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,128) (a,b,c)
#	define vector_primitive_shift_left_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,64) (a,b,c)
#	define vector_primitive_shift_left_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,32) (a,b,c)
#	define vector_primitive_shift_left_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_2048BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l256(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int8,256) (a,b,c)
#	define vector_primitive_shift_left_int16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int16,128) (a,b,c)
#	define vector_primitive_shift_left_int32l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int32,64) (a,b,c)
#	define vector_primitive_shift_left_int64l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int64,32) (a,b,c)
#	define vector_primitive_shift_left_uint8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,256) (a,b,c)
#	define vector_primitive_shift_left_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,128) (a,b,c)
#	define vector_primitive_shift_left_uint32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint32,64) (a,b,c)
#	define vector_primitive_shift_left_uint64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_2048BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l256(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int8,256) (a,b,c)
#	define vector_primitive_shift_left_int16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int16,128) (a,b,c)
#	define vector_primitive_shift_left_int32l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int32,64) (a,b,c)
#	define vector_primitive_shift_left_int64l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int64,32) (a,b,c)
#	define vector_primitive_shift_left_uint8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,256) (a,b,c)
#	define vector_primitive_shift_left_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,128) (a,b,c)
#	define vector_primitive_shift_left_uint32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,64) (a,b,c)
#	define vector_primitive_shift_left_uint64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_4096BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l512(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int8,512) (a,b,c)
#	define vector_primitive_shift_left_int16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int16,256) (a,b,c)
#	define vector_primitive_shift_left_int32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,int32,128) (a,b,c)
#	define vector_primitive_shift_left_int64l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_shift_left,int64,64) (a,b,c)
#	define vector_primitive_shift_left_uint8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint8,512) (a,b,c)
#	define vector_primitive_shift_left_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint16,256) (a,b,c)
#	define vector_primitive_shift_left_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint32,128) (a,b,c)
#	define vector_primitive_shift_left_uint64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_shift_left,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_SHIFT_LEFT_4096BIT_INTRINSICS__)
#	define vector_primitive_shift_left_int8l512(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int8,512) (a,b,c)
#	define vector_primitive_shift_left_int16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int16,256) (a,b,c)
#	define vector_primitive_shift_left_int32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,int32,128) (a,b,c)
#	define vector_primitive_shift_left_int64l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_shift_left,int64,64) (a,b,c)
#	define vector_primitive_shift_left_uint8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint8,512) (a,b,c)
#	define vector_primitive_shift_left_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint16,256) (a,b,c)
#	define vector_primitive_shift_left_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint32,128) (a,b,c)
#	define vector_primitive_shift_left_uint64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_shift_left,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_SHIFT_LEFT_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_SHIFT_LEFT_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_shift_left_l1(vector,shiftvec,results,offset,tag)										\
	(results)->tag[offset] = (((vector)->tag[offset]) << ((shiftvec)->tag[offset]))

#define vector_primitive_shift_left_l2(vector,shiftvec,results,offset,tag)												\
	{																																			\
		(results)->tag[offset] = (((vector)->tag[offset]) << ((shiftvec)->tag[offset]));								\
		(results)->tag[(offset) + 1] = (((vector)->tag[(offset) + 1]) << (((shiftvec)->tag[(offset) + 1])));	\
	}

#define vector_primitive_shift_left_l4(vector,shiftvec,results,offset,tag)					\
	{																												\
		vector_primitive_shift_left_l2(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_left_l2(vector,shiftvec,results,((offset) + 2),tag);		\
	}

#define vector_primitive_shift_left_l8(vector,shiftvec,results,offset,tag)					\
	{																												\
		vector_primitive_shift_left_l4(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_left_l4(vector,shiftvec,results,((offset) + 4),tag);		\
	}

#define vector_primitive_shift_left_l16(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_left_l8(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_left_l8(vector,shiftvec,results,((offset) + 8),tag);		\
	}

#define vector_primitive_shift_left_l32(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_left_l16(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_left_l16(vector,shiftvec,results,((offset) + 16),tag);		\
	}

#define vector_primitive_shift_left_l64(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_left_l32(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_left_l32(vector,shiftvec,results,((offset) + 32),tag);		\
	}

#define vector_primitive_shift_left_l128(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_left_l64(vector,shiftvec,results,offset,tag);					\
		vector_primitive_shift_left_l64(vector,shiftvec,results,((offset) + 64),tag);		\
	}

#define vector_primitive_shift_left_l256(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_left_l128(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_left_l128(vector,shiftvec,results,((offset) + 128),tag);	\
	}

#define vector_primitive_shift_left_l512(vector,shiftvec,results,offset,tag)				\
	{																												\
		vector_primitive_shift_left_l256(vector,shiftvec,results,offset,tag);				\
		vector_primitive_shift_left_l256(vector,shiftvec,results,((offset) + 256),tag);	\
	}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_64BIT_INSTRUCTIONS__
#	define vector_primitive_shift_left_int8l2(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_int16l2(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_int32l2(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_uint8l2(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_left_uint16l2(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_left_uint32l2(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_left_int8l4(vector,shiftvec,results)	vector_primitive_shift_left_l4(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_int16l4(vector,shiftvec,results)	vector_primitive_shift_left_l4(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_uint8l4(vector,shiftvec,results)	vector_primitive_shift_left_l4(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_left_uint16l4(vector,shiftvec,results)	vector_primitive_shift_left_l4(vector,shiftvec,results,0,u)
#	define vector_primitive_shift_left_int8l8(vector,shiftvec,results)	vector_primitive_shift_left_l8(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_uint8l8(vector,shiftvec,results)	vector_primitive_shift_left_l8(vector,shiftvec,results,0,u)
#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_128BIT_INSTRUCTIONS__

#	define vector_primitive_shift_left_int8l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int8l8((vector_typename(int8,8)*)(vector),(vector_typename(int8,8)*)(shiftvec),									\
			(vector_typename(int8,8)*)(results));																															\
		vector_primitive_shift_left_int8l8((((vector_typename(int8,8)*)(vector)) + 1),(((vector_typename(int8,8)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint8l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint8l8((vector_typename(uint8,8)*)(vector),(vector_typename(uint8,8)*)(shiftvec),								\
			(vector_typename(uint8,8)*)(results));																															\
		vector_primitive_shift_left_uint8l8((((vector_typename(uint8,8)*)(vector)) + 1),(((vector_typename(uint8,8)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int16l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int16l4((vector_typename(int16,4)*)(vector),(vector_typename(int16,4)*)(shiftvec),								\
			(vector_typename(int16,4)*)(results));																															\
		vector_primitive_shift_left_int16l4((((vector_typename(int16,4)*)(vector)) + 1),(((vector_typename(int16,4)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint16l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint16l4((vector_typename(uint16,4)*)(vector),(vector_typename(uint16,4)*)(shiftvec),							\
			(vector_typename(uint16,4)*)(results));																														\
		vector_primitive_shift_left_uint16l4((((vector_typename(uint16,4)*)(vector)) + 1),(((vector_typename(uint16,4)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int32l4_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int32l2((vector_typename(int32,2)*)(vector),(vector_typename(int32,2)*)(shiftvec),								\
			(vector_typename(int32,2)*)(results));																															\
		vector_primitive_shift_left_int32l2((((vector_typename(int32,2)*)(vector)) + 1),(((vector_typename(int32,2)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint32l4_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint32l2((vector_typename(uint32,2)*)(vector),(vector_typename(uint32,2)*)(shiftvec),							\
			(vector_typename(uint32,2)*)(results));																														\
		vector_primitive_shift_left_uint32l2((((vector_typename(uint32,2)*)(vector)) + 1),(((vector_typename(uint32,2)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int64l2_macro(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,i)
#	define vector_primitive_shift_left_uint64l2_macro(vector,shiftvec,results)	vector_primitive_shift_left_l2(vector,shiftvec,results,0,u)

#	define vector_primitive_shift_left_int8l16(vector,shiftvec,results)	vector_primitive_shift_left_int8l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint8l16(vector,shiftvec,results)	vector_primitive_shift_left_uint8l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int16l8(vector,shiftvec,results)	vector_primitive_shift_left_int16l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint16l8(vector,shiftvec,results)	vector_primitive_shift_left_uint16l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int32l4(vector,shiftvec,results)	vector_primitive_shift_left_int32l4_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint32l4(vector,shiftvec,results)	vector_primitive_shift_left_uint32l4_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int64l2(vector,shiftvec,results)	vector_primitive_shift_left_int64l2_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint64l2(vector,shiftvec,results)	vector_primitive_shift_left_uint64l2_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_256BIT_INSTRUCTIONS__

#	define vector_primitive_shift_left_int8l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int8l16((vector_typename(int8,16)*)(vector),(vector_typename(int8,16)*)(shiftvec),								\
			(vector_typename(int8,16)*)(results));																															\
		vector_primitive_shift_left_int8l16((((vector_typename(int8,16)*)(vector)) + 1),(((vector_typename(int8,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint8l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint8l16((vector_typename(uint8,16)*)(vector),(vector_typename(uint8,16)*)(shiftvec),							\
			(vector_typename(uint8,16)*)(results));																														\
		vector_primitive_shift_left_uint8l16((((vector_typename(uint8,16)*)(vector)) + 1),(((vector_typename(uint8,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint8,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int16l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int16l8((vector_typename(int16,8)*)(vector),(vector_typename(int16,8)*)(shiftvec),								\
			(vector_typename(int16,8)*)(results));																															\
		vector_primitive_shift_left_int16l8((((vector_typename(int16,8)*)(vector)) + 1),(((vector_typename(int16,8)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint16l16_macro(vector,shiftvec,results)																				\
	{																																									\
		vector_primitive_shift_left_uint16l8((vector_typename(uint16,8)*)(vector),(vector_typename(uint16,8)*)(shiftvec),							\
			(vector_typename(uint16,8)*)(results));																														\
		vector_primitive_shift_left_uint16l8((((vector_typename(uint16,8)*)(vector)) + 1),(((vector_typename(uint16,8)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int32l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int32l4((vector_typename(int32,4)*)(vector),(vector_typename(int32,4)*)(shiftvec),								\
			(vector_typename(int32,4)*)(results));																															\
		vector_primitive_shift_left_int32l4((((vector_typename(int32,4)*)(vector)) + 1),(((vector_typename(int32,4)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint32l8_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint32l4((vector_typename(uint32,4)*)(vector),(vector_typename(uint32,4)*)(shiftvec),							\
			(vector_typename(uint32,4)*)(results));																														\
		vector_primitive_shift_left_uint32l4((((vector_typename(uint32,4)*)(vector)) + 1),(((vector_typename(uint32,4)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int64l4_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int64l2((vector_typename(int64,2)*)(vector),(vector_typename(int64,2)*)(shiftvec),								\
			(vector_typename(int64,2)*)(results));																															\
		vector_primitive_shift_left_int64l2((((vector_typename(int64,2)*)(vector)) + 1),(((vector_typename(int64,2)*)(shiftvec)) + 1),		\
			(((vector_typename(int64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint64l4_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint64l2((vector_typename(uint64,2)*)(vector),(vector_typename(uint64,2)*)(shiftvec),							\
			(vector_typename(uint64,2)*)(results));																														\
		vector_primitive_shift_left_uint64l2((((vector_typename(uint64,2)*)(vector)) + 1),(((vector_typename(uint64,2)*)(shiftvec)) + 1),	\
			(((vector_typename(uint64,2)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int8l32(vector,shiftvec,results)		vector_primitive_shift_left_int8l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint8l32(vector,shiftvec,results)		vector_primitive_shift_left_uint8l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int16l16(vector,shiftvec,results)		vector_primitive_shift_left_int16l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint16l16(vector,shiftvec,results)	vector_primitive_shift_left_uint16l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int32l8(vector,shiftvec,results)		vector_primitive_shift_left_int32l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint32l8(vector,shiftvec,results)		vector_primitive_shift_left_uint32l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int64l4(vector,shiftvec,results)		vector_primitive_shift_left_int64l4_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint64l4(vector,shiftvec,results)		vector_primitive_shift_left_uint64l4_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_512BIT_INSTRUCTIONS__

#	define vector_primitive_shift_left_int8l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int8l32((vector_typename(int8,32)*)(vector),(vector_typename(int8,32)*)(shiftvec),									\
			(vector_typename(int8,32)*)(results));																																\
		vector_primitive_shift_left_int8l32((((vector_typename(int8,32)*)(vector)) + 1),(((vector_typename(int8,32)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint8l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_uint8l32((vector_typename(uint8,32)*)(vector),(vector_typename(uint8,32)*)(shiftvec),								\
			(vector_typename(uint8,32)*)(results));																															\
		vector_primitive_shift_left_uint8l32((((vector_typename(uint8,32)*)(vector)) + 1),(((vector_typename(uint8,32)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int16l32_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int16l16((vector_typename(int16,16)*)(vector),(vector_typename(int16,16)*)(shiftvec),								\
			(vector_typename(int16,16)*)(results));																															\
		vector_primitive_shift_left_int16l16((((vector_typename(int16,16)*)(vector)) + 1),(((vector_typename(int16,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint16l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint16l16((vector_typename(uint16,16)*)(vector),(vector_typename(uint16,16)*)(shiftvec),							\
			(vector_typename(uint16,16)*)(results));																															\
		vector_primitive_shift_left_uint16l16((((vector_typename(uint16,16)*)(vector)) + 1),(((vector_typename(uint16,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int32l16_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int32l8((vector_typename(int32,8)*)(vector),(vector_typename(int32,8)*)(shiftvec),									\
			(vector_typename(int32,8)*)(results));																																\
		vector_primitive_shift_left_int32l8((((vector_typename(int32,8)*)(vector)) + 1),(((vector_typename(int32,8)*)(shiftvec)) + 1),			\
			(((vector_typename(int32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint32l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint32l8((vector_typename(uint32,8)*)(vector),(vector_typename(uint32,8)*)(shiftvec),								\
			(vector_typename(uint32,8)*)(results));																															\
		vector_primitive_shift_left_uint32l8((((vector_typename(uint32,8)*)(vector)) + 1),(((vector_typename(uint32,8)*)(shiftvec)) + 1),		\
			(((vector_typename(uint32,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int64l8_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int64l4((vector_typename(int64,4)*)(vector),(vector_typename(int64,4)*)(shiftvec),									\
			(vector_typename(int64,4)*)(results));																																\
		vector_primitive_shift_left_int64l4((((vector_typename(int64,4)*)(vector)) + 1),(((vector_typename(int64,4)*)(shiftvec)) + 1),			\
			(((vector_typename(int64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint64l8_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_uint64l4((vector_typename(uint64,4)*)(vector),(vector_typename(uint64,4)*)(shiftvec),								\
			(vector_typename(uint64,4)*)(results));																															\
		vector_primitive_shift_left_uint64l4((((vector_typename(uint64,4)*)(vector)) + 1),(((vector_typename(uint64,4)*)(shiftvec)) + 1),		\
			(((vector_typename(uint64,4)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int8l64(vector,shiftvec,results)		vector_primitive_shift_left_int8l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint8l64(vector,shiftvec,results)		vector_primitive_shift_left_uint8l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int16l32(vector,shiftvec,results)		vector_primitive_shift_left_int16l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint16l32(vector,shiftvec,results)	vector_primitive_shift_left_uint16l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int32l16(vector,shiftvec,results)		vector_primitive_shift_left_int32l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint32l16(vector,shiftvec,results)	vector_primitive_shift_left_uint32l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int64l8(vector,shiftvec,results)		vector_primitive_shift_left_int64l8_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint64l8(vector,shiftvec,results)		vector_primitive_shift_left_uint64l8_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_1024BIT_INSTRUCTIONS__

#	define vector_primitive_shift_left_int8l128_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int8l64((vector_typename(int8,64)*)(vector),(vector_typename(int8,64)*)(shiftvec),									\
			(vector_typename(int8,64)*)(results));																																\
		vector_primitive_shift_left_int8l64((((vector_typename(int8,64)*)(vector)) + 1),(((vector_typename(int8,64)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint8l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint8l64((vector_typename(uint8,64)*)(vector),(vector_typename(uint8,64)*)(shiftvec),								\
			(vector_typename(uint8,64)*)(results));																															\
		vector_primitive_shift_left_uint8l64((((vector_typename(uint8,64)*)(vector)) + 1),(((vector_typename(uint8,64)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,64)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int16l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int16l32((vector_typename(int16,32)*)(vector),(vector_typename(int16,32)*)(shiftvec),								\
			(vector_typename(int16,32)*)(results));																															\
		vector_primitive_shift_left_int16l32((((vector_typename(int16,32)*)(vector)) + 1),(((vector_typename(int16,32)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint16l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint16l32((vector_typename(uint16,32)*)(vector),(vector_typename(uint16,32)*)(shiftvec),							\
			(vector_typename(uint16,32)*)(results));																															\
		vector_primitive_shift_left_uint16l32((((vector_typename(uint16,32)*)(vector)) + 1),(((vector_typename(uint16,32)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,32)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int32l32_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int32l16((vector_typename(int32,16)*)(vector),(vector_typename(int32,16)*)(shiftvec),								\
			(vector_typename(int32,16)*)(results));																															\
		vector_primitive_shift_left_int32l16((((vector_typename(int32,16)*)(vector)) + 1),(((vector_typename(int32,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint32l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint32l16((vector_typename(uint32,16)*)(vector),(vector_typename(uint32,16)*)(shiftvec),							\
			(vector_typename(uint32,16)*)(results));																															\
		vector_primitive_shift_left_uint32l16((((vector_typename(uint32,16)*)(vector)) + 1),(((vector_typename(uint32,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,16)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int64l16_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int64l8((vector_typename(int64,8)*)(vector),(vector_typename(int64,8)*)(shiftvec),									\
			(vector_typename(int64,8)*)(results));																																\
		vector_primitive_shift_left_int64l8((((vector_typename(int64,8)*)(vector)) + 1),(((vector_typename(int64,8)*)(shiftvec)) + 1),			\
			(((vector_typename(int64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_uint64l16_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint64l8((vector_typename(uint64,8)*)(vector),(vector_typename(uint64,8)*)(shiftvec),								\
			(vector_typename(uint64,8)*)(results));																															\
		vector_primitive_shift_left_uint64l8((((vector_typename(uint64,8)*)(vector)) + 1),(((vector_typename(uint64,8)*)(shiftvec)) + 1),		\
			(((vector_typename(uint64,8)*)(results)) + 1));	\
	}

#	define vector_primitive_shift_left_int8l128(vector,shiftvec,results)		vector_primitive_shift_left_int8l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint8l128(vector,shiftvec,results)	vector_primitive_shift_left_uint8l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int16l64(vector,shiftvec,results)		vector_primitive_shift_left_int16l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint16l64(vector,shiftvec,results)	vector_primitive_shift_left_uint16l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int32l32(vector,shiftvec,results)		vector_primitive_shift_left_int32l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint32l32(vector,shiftvec,results)	vector_primitive_shift_left_uint32l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int64l16(vector,shiftvec,results)		vector_primitive_shift_left_int64l16_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint64l16(vector,shiftvec,results)	vector_primitive_shift_left_uint64l16_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_2048BIT_INSTRUCTIONS__

#	define vector_primitive_shift_left_int8l256_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int8l128((vector_typename(int8,128)*)(vector),(vector_typename(int8,128)*)(shiftvec),								\
			(vector_typename(int8,128)*)(results));																															\
		vector_primitive_shift_left_int8l128((((vector_typename(int8,128)*)(vector)) + 1),(((vector_typename(int8,128)*)(shiftvec)) + 1),		\
			(((vector_typename(int8,128)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_uint8l256_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint8l128((vector_typename(uint8,128)*)(vector),(vector_typename(uint8,128)*)(shiftvec),							\
			(vector_typename(uint8,128)*)(results));																															\
		vector_primitive_shift_left_uint8l128((((vector_typename(uint8,128)*)(vector)) + 1),(((vector_typename(uint8,128)*)(shiftvec)) + 1),	\
			(((vector_typename(uint8,128)*)(results)) + 1));																												\
	}

#	define vector_primitive_shift_left_int16l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_int16l64((vector_typename(int16,64)*)(vector),(vector_typename(int16,64)*)(shiftvec),								\
			(vector_typename(int16,64)*)(results));																															\
		vector_primitive_shift_left_int16l64((((vector_typename(int16,64)*)(vector)) + 1),(((vector_typename(int16,64)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,64)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_uint16l128_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint16l64((vector_typename(uint16,64)*)(vector),(vector_typename(uint16,64)*)(shiftvec),							\
			(vector_typename(uint16,64)*)(results));																															\
		vector_primitive_shift_left_uint16l64((((vector_typename(uint16,64)*)(vector)) + 1),(((vector_typename(uint16,64)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,64)*)(results)) + 1));																												\
	}

#	define vector_primitive_shift_left_int32l64_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int32l32((vector_typename(int32,32)*)(vector),(vector_typename(int32,32)*)(shiftvec),								\
			(vector_typename(int32,32)*)(results));																															\
		vector_primitive_shift_left_int32l32((((vector_typename(int32,32)*)(vector)) + 1),(((vector_typename(int32,32)*)(shiftvec)) + 1),		\
			(((vector_typename(int32,32)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_uint32l64_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint32l32((vector_typename(uint32,32)*)(vector),(vector_typename(uint32,32)*)(shiftvec),							\
			(vector_typename(uint32,32)*)(results));																															\
		vector_primitive_shift_left_uint32l32((((vector_typename(uint32,32)*)(vector)) + 1),(((vector_typename(uint32,32)*)(shiftvec)) + 1),	\
			(((vector_typename(uint32,32)*)(results)) + 1));																												\
	}

#	define vector_primitive_shift_left_int64l32_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_int64l16((vector_typename(int64,16)*)vector,(vector_typename(int64,16)*)(shiftvec),								\
			(vector_typename(int64,16)*)(results));																															\
		vector_primitive_shift_left_int64l16((((vector_typename(int64,16)*)(vector)) + 1),(((vector_typename(int64,16)*)(shiftvec)) + 1),		\
			(((vector_typename(int64,16)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_uint64l32_macro(vector,shiftvec,results)																					\
	{																																									\
		vector_primitive_shift_left_uint64l16((vector_typename(uint64,16)*)(vector),(vector_typename(uint64,16)*)(shiftvec),							\
			(vector_typename(uint64,16)*)(results));																															\
		vector_primitive_shift_left_uint64l16((((vector_typename(uint64,16)*)(vector)) + 1),(((vector_typename(uint64,16)*)(shiftvec)) + 1),	\
			(((vector_typename(uint64,16)*)(results)) + 1));																												\
	}

#	define vector_primitive_shift_left_int8l256(vector,shiftvec,results)		vector_primitive_shift_left_int8l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint8l256(vector,shiftvec,results)	vector_primitive_shift_left_uint8l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int16l128(vector,shiftvec,results)	vector_primitive_shift_left_int16l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint16l128(vector,shiftvec,results)	vector_primitive_shift_left_uint16l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int32l64(vector,shiftvec,results)		vector_primitive_shift_left_int32l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint32l64(vector,shiftvec,results)	vector_primitive_shift_left_uint32l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int64l32(vector,shiftvec,results)		vector_primitive_shift_left_int64l32_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint64l32(vector,shiftvec,results)	vector_primitive_shift_left_uint64l32_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_SHIFT_LEFT_4096BIT_INSTRUCTIONS__

#	define vector_primitive_shift_left_int8l512_macro(vector,shiftvec,results)																							\
	{																																															\
		vector_primitive_shift_left_int8l256((vector_typename(int8,256)*)(vector),(vector_typename(int8,256)*)(shiftvec),									\
			(vector_typename(int8,256)*)(results));																																\
		vector_primitive_shift_left_int8l256((((vector_typename(int8,256)*)(vector)) + 1),(((vector_typename(int8,256)*)(shiftvec)) + 1),			\
			(((vector_typename(int8,256)*)(results)) + 1));																														\
	}

#	define vector_primitive_shift_left_uint8l512_macro(vector,shiftvec,results)																						\
	{																																															\
		vector_primitive_shift_left_uint8l256((vector_typename(uint8,256)*)(vector),(vector_typename(uint8,256)*)(shiftvec),								\
			(vector_typename(uint8,256)*)(results));																																\
		vector_primitive_shift_left_uint8l256((((vector_typename(uint8,256)*)(vector)) + 1),(((vector_typename(uint8,256)*)(shiftvec)) + 1),		\
			(((vector_typename(uint8,256)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_int16l256_macro(vector,shiftvec,results)																						\
	{																																															\
		vector_primitive_shift_left_int16l128((vector_typename(int16,128)*)(vector),(vector_typename(int16,128)*)(shiftvec),								\
			(vector_typename(int16,128)*)(results));																																\
		vector_primitive_shift_left_int16l128((((vector_typename(int16,128)*)(vector)) + 1),(((vector_typename(int16,128)*)(shiftvec)) + 1),		\
			(((vector_typename(int16,128)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_uint16l256_macro(vector,shiftvec,results)																						\
	{																																															\
		vector_primitive_shift_left_uint16l128((vector_typename(uint16,128)*)(vector),(vector_typename(uint16,128)*)(shiftvec),							\
			(vector_typename(uint16,128)*)(results));																																\
		vector_primitive_shift_left_uint16l128((((vector_typename(uint16,128)*)(vector)) + 1),(((vector_typename(uint16,128)*)(shiftvec)) + 1),	\
			(((vector_typename(uint16,128)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_int32l128_macro(vector,shiftvec,results)																						\
	{																																															\
		vector_primitive_shift_left_int32l64((vector_typename(int32,64)*)(vector),(vector_typename(int32,64)*)(shiftvec),									\
			(vector_typename(int32,64)*)(results));																																\
		vector_primitive_shift_left_int32l64((((vector_typename(int32,64)*)(vector)) + 1),(((vector_typename(int32,64)*)(shiftvec)) + 1),			\
			(((vector_typename(int32,64)*)(results)) + 1));																														\
	}

#	define vector_primitive_shift_left_uint32l128_macro(vector,shiftvec,results)																						\
	{																																									\
		vector_primitive_shift_left_uint32l64((vector_typename(uint32,64)*)(vector),(vector_typename(uint32,64)*)(shiftvec),								\
			(vector_typename(uint32,64)*)(results));																																\
		vector_primitive_shift_left_uint32l64((((vector_typename(uint32,64)*)(vector)) + 1),(((vector_typename(uint32,64)*)(shiftvec)) + 1),		\
			(((vector_typename(uint32,64)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_int64l64_macro(vector,shiftvec,results)																							\
	{																																															\
		vector_primitive_shift_left_int64l32((vector_typename(int64,32)*)(vector),(vector_typename(int64,32)*)(shiftvec),									\
			(vector_typename(int64,32)*)(results));																																\
		vector_primitive_shift_left_int64l32((((vector_typename(int64,32)*)(vector)) + 1),(((vector_typename(int64,32)*)(shiftvec)) + 1),			\
			(((vector_typename(int64,32)*)(results)) + 1));																														\
	}

#	define vector_primitive_shift_left_uint64l64_macro(vector,shiftvec,results)																						\
	{																																															\
		vector_primitive_shift_left_uint64l32((vector_typename(uint64,32)*)(vector),(vector_typename(uint64,32)*)(shiftvec),								\
			(vector_typename(uint64,32)*)(results));																																\
		vector_primitive_shift_left_uint64l32((((vector_typename(uint64,32)*)(vector)) + 1),(((vector_typename(uint64,32)*)(shiftvec)) + 1),		\
			(((vector_typename(uint64,32)*)(results)) + 1));																													\
	}

#	define vector_primitive_shift_left_int8l512(vector,shiftvec,results)		vector_primitive_shift_left_int8l512_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint8l512(vector,shiftvec,results)	vector_primitive_shift_left_uint8l512_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int16l256(vector,shiftvec,results)	vector_primitive_shift_left_int16l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint16l256(vector,shiftvec,results)	vector_primitive_shift_left_uint16l256_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int32l128(vector,shiftvec,results)	vector_primitive_shift_left_int32l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint32l128(vector,shiftvec,results)	vector_primitive_shift_left_uint32l128_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_int64l64(vector,shiftvec,results)		vector_primitive_shift_left_int64l64_macro(vector,shiftvec,results)
#	define vector_primitive_shift_left_uint64l64(vector,shiftvec,results)	vector_primitive_shift_left_uint64l64_macro(vector,shiftvec,results)

#endif /* !__ARCH_HAS_VECTORIZED_SHIFT_LEFT_4096BIT_INSTRUCTIONS__ */

#define vector_primitive_shift_left_charl2		vector_primitive_shift_left_int8l2
#define vector_primitive_shift_left_ucharl2		vector_primitive_shift_left_uint8l2
#define vector_primitive_shift_left_shortl2		vector_primitive_shift_left_int8l2
#define vector_primitive_shift_left_ushortl2		vector_primitive_shift_left_uint8l2
#define vector_primitive_shift_left_intl2			vector_primitive_shift_left_int32l2
#define vector_primitive_shift_left_uintl2		vector_primitive_shift_left_uint32l2
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_left_longl2		vector_primitive_shift_left_int64l2
#	define vector_primitive_shift_left_ulongl2	vector_primitive_shift_left_uint64l2
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl2		vector_primitive_shift_left_int32l2
#	define vector_primitive_shift_left_ulongl2	vector_primitive_shift_left_uint32l2
#endif

#define vector_primitive_shift_left_charl4		vector_primitive_shift_left_int8l4
#define vector_primitive_shift_left_ucharl4		vector_primitive_shift_left_uint8l4
#define vector_primitive_shift_left_shortl4		vector_primitive_shift_left_int16l4
#define vector_primitive_shift_left_ushortl4		vector_primitive_shift_left_uint16l4
#define vector_primitive_shift_left_intl4			vector_primitive_shift_left_int32l4
#define vector_primitive_shift_left_uintl4		vector_primitive_shift_left_uint32l4
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_left_longl4		vector_primitive_shift_left_int64l4
#	define vector_primitive_shift_left_ulongl4	vector_primitive_shift_left_uint64l4
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl4		vector_primitive_shift_left_int32l4
#	define vector_primitive_shift_left_ulongl4	vector_primitive_shift_left_uint32l4
#endif

#define vector_primitive_shift_left_charl8		vector_primitive_shift_left_int8l8
#define vector_primitive_shift_left_ucharl8		vector_primitive_shift_left_uint8l8
#define vector_primitive_shift_left_shortl8		vector_primitive_shift_left_int16l8
#define vector_primitive_shift_left_ushortl8		vector_primitive_shift_left_uint16l8
#define vector_primitive_shift_left_intl8			vector_primitive_shift_left_int32l8
#define vector_primitive_shift_left_uintl8		vector_primitive_shift_left_uint32l8
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_left_longl8		vector_primitive_shift_left_int64l8
#	define vector_primitive_shift_left_ulongl8	vector_primitive_shift_left_uint64l8
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl8		vector_primitive_shift_left_int32l8
#	define vector_primitive_shift_left_ulongl8	vector_primitive_shift_left_uint32l8
#endif

#define vector_primitive_shift_left_charl16		vector_primitive_shift_left_int8l16
#define vector_primitive_shift_left_ucharl16		vector_primitive_shift_left_uint8l16
#define vector_primitive_shift_left_shortl16		vector_primitive_shift_left_int16l16
#define vector_primitive_shift_left_ushortl16	vector_primitive_shift_left_uint16l16
#define vector_primitive_shift_left_intl16		vector_primitive_shift_left_int32l16
#define vector_primitive_shift_left_uintl16		vector_primitive_shift_left_uint32l16
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_left_longl16	vector_primitive_shift_left_int64l16
#	define vector_primitive_shift_left_ulongl16	vector_primitive_shift_left_uint64l16
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl16	vector_primitive_shift_left_int32l16
#	define vector_primitive_shift_left_ulongl16	vector_primitive_shift_left_uint32l16
#endif

#define vector_primitive_shift_left_charl32		vector_primitive_shift_left_int8l32
#define vector_primitive_shift_left_ucharl32		vector_primitive_shift_left_uint8l32
#define vector_primitive_shift_left_shortl32		vector_primitive_shift_left_int16l32
#define vector_primitive_shift_left_ushortl32	vector_primitive_shift_left_uint16l32
#define vector_primitive_shift_left_intl32		vector_primitive_shift_left_int32l32
#define vector_primitive_shift_left_uintl32		vector_primitive_shift_left_uint32l32
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_left_longl32	vector_primitive_shift_left_int64l32
#	define vector_primitive_shift_left_ulongl32	vector_primitive_shift_left_uint64l32
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl32	vector_primitive_shift_left_int32l32
#	define vector_primitive_shift_left_ulongl32	vector_primitive_shift_left_uint32l32
#endif

#define vector_primitive_shift_left_charl64		vector_primitive_shift_left_int8l64
#define vector_primitive_shift_left_ucharl64		vector_primitive_shift_left_uint8l64
#define vector_primitive_shift_left_shortl64		vector_primitive_shift_left_int16l64
#define vector_primitive_shift_left_ushortl64	vector_primitive_shift_left_uint16l64
#define vector_primitive_shift_left_intl64		vector_primitive_shift_left_int32l64
#define vector_primitive_shift_left_uintl64		vector_primitive_shift_left_uint32l64
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_shift_left_longl64	vector_primitive_shift_left_int64l64
#	define vector_primitive_shift_left_ulongl64	vector_primitive_shift_left_uint64l64
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl64	vector_primitive_shift_left_int32l64
#	define vector_primitive_shift_left_ulongl64	vector_primitive_shift_left_uint32l64
#endif

#define vector_primitive_shift_left_charl128		vector_primitive_shift_left_int8l128
#define vector_primitive_shift_left_ucharl128	vector_primitive_shift_left_uint8l128
#define vector_primitive_shift_left_shortl128	vector_primitive_shift_left_int16l128
#define vector_primitive_shift_left_ushortl128	vector_primitive_shift_left_uint16l128
#define vector_primitive_shift_left_intl128		vector_primitive_shift_left_int32l128
#define vector_primitive_shift_left_uintl128		vector_primitive_shift_left_uint32l128
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	define vector_primitive_shift_left_longl128	vector_primitive_shift_left_int32l128
#	define vector_primitive_shift_left_ulongl128	vector_primitive_shift_left_uint32l128
#endif

#define vector_primitive_shift_left_charl256		vector_primitive_shift_left_int8l256
#define vector_primitive_shift_left_ucharl256	vector_primitive_shift_left_uint8l256
#define vector_primitive_shift_left_shortl256	vector_primitive_shift_left_int16l256
#define vector_primitive_shift_left_ushortl256	vector_primitive_shift_left_uint16l256

#define vector_primitive_shift_left_charl64		vector_primitive_shift_left_int8l64
#define vector_primitive_shift_left_ucharl64		vector_primitive_shift_left_uint8l64

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define shlv_s8l2		vector_primitive_shift_left_int8l2
#define shlv_s16l2	vector_primitive_shift_left_int16l2
#define shlv_s32l2	vector_primitive_shift_left_int32l2
#define shlv_s8l4		vector_primitive_shift_left_int8l4
#define shlv_s16l4	vector_primitive_shift_left_int16l4
#define shlv_s8l8		vector_primitive_shift_left_int8l8
#define shlv_u8l2		vector_primitive_shift_left_uint8l2
#define shlv_u16l2	vector_primitive_shift_left_uint16l2
#define shlv_u32l2	vector_primitive_shift_left_uint32l2
#define shlv_u8l4		vector_primitive_shift_left_uint8l4
#define shlv_u16l4	vector_primitive_shift_left_uint16l4
#define shlv_u8l8		vector_primitive_shift_left_uint8l8

#define shlv_s8l16	vector_primitive_shift_left_int8l16
#define shlv_s16l8	vector_primitive_shift_left_int16l8
#define shlv_s32l4	vector_primitive_shift_left_int32l4
#define shlv_s64l2	vector_primitive_shift_left_int64l2
#define shlv_u8l16	vector_primitive_shift_left_uint8l16
#define shlv_u16l8	vector_primitive_shift_left_uint16l8
#define shlv_u32l4	vector_primitive_shift_left_uint32l4
#define shlv_u64l2	vector_primitive_shift_left_uint64l2

#define shlv_s8l32	vector_primitive_shift_left_int8l32
#define shlv_u8l32	vector_primitive_shift_left_uint8l32
#define shlv_s16l16	vector_primitive_shift_left_int16l16
#define shlv_u16l16	vector_primitive_shift_left_uint16l16
#define shlv_s32l8	vector_primitive_shift_left_int32l8
#define shlv_u32l8	vector_primitive_shift_left_uint32l8
#define shlv_s64l4	vector_primitive_shift_left_int64l4
#define shlv_u64l4	vector_primitive_shift_left_uint64l4

#define shlv_s8l64	vector_primitive_shift_left_int8l64
#define shlv_u8l64	vector_primitive_shift_left_uint8l64
#define shlv_s16l32	vector_primitive_shift_left_int16l32
#define shlv_u16l32	vector_primitive_shift_left_uint16l32
#define shlv_s32l16	vector_primitive_shift_left_int32l16
#define shlv_u32l16	vector_primitive_shift_left_uint32l16
#define shlv_s64l8	vector_primitive_shift_left_int64l8
#define shlv_u64l8	vector_primitive_shift_left_uint64l8

#define shlv_s8l128	vector_primitive_shift_left_int8l128
#define shlv_u8l128	vector_primitive_shift_left_uint8l128
#define shlv_s16l64	vector_primitive_shift_left_int16l64
#define shlv_u16l64	vector_primitive_shift_left_uint16l64
#define shlv_s32l32	vector_primitive_shift_left_int32l32
#define shlv_u32l32	vector_primitive_shift_left_uint32l32
#define shlv_s64l16	vector_primitive_shift_left_int64l16
#define shlv_u64l16	vector_primitive_shift_left_uint64l16

#define shlv_s8l256	vector_primitive_shift_left_int8l256
#define shlv_u8l256	vector_primitive_shift_left_uint8l256
#define shlv_s16l128	vector_primitive_shift_left_int16l128
#define shlv_u16l128	vector_primitive_shift_left_uint16l128
#define shlv_s32l64	vector_primitive_shift_left_int32l64
#define shlv_u32l64	vector_primitive_shift_left_uint32l64
#define shlv_s64l32	vector_primitive_shift_left_int64l32
#define shlv_u64l32	vector_primitive_shift_left_uint64l32

#define shlv_s8l512	vector_primitive_shift_left_int8l512
#define shlv_u8l512	vector_primitive_shift_left_uint8l512
#define shlv_s16l256	vector_primitive_shift_left_int16l256
#define shlv_u16l256	vector_primitive_shift_left_uint16l256
#define shlv_s32l128	vector_primitive_shift_left_int32l128
#define shlv_u32l128	vector_primitive_shift_left_uint32l128
#define shlv_s64l64	vector_primitive_shift_left_int64l64
#define shlv_u64l64	vector_primitive_shift_left_uint64l64

#define shlv_charl2			vector_primitive_shift_left_charl2
#define shlv_ucharl2			vector_primitive_shift_left_ucharl2
#define shlv_shortl2			vector_primitive_shift_left_shortl2
#define shlv_ushortl2		vector_primitive_shift_left_ushortl2
#define shlv_intl2			vector_primitive_shift_left_intl2
#define shlv_uintl2			vector_primitive_shift_left_uintl2
#define shlv_longl2			vector_primitive_shift_left_longl2
#define shlv_ulongl2			vector_primitive_shift_left_ulongl2
#define shlv_longlongl2		vector_primitive_shift_left_longlongl2
#define shlv_ulonglongl2	vector_primitive_shift_left_ulonglongl2

#define shlv_charl4			vector_primitive_shift_left_charl4
#define shlv_ucharl4			vector_primitive_shift_left_ucharl4
#define shlv_shortl4			vector_primitive_shift_left_shortl4
#define shlv_ushortl4		vector_primitive_shift_left_ushortl4
#define shlv_intl4			vector_primitive_shift_left_intl4
#define shlv_uintl4			vector_primitive_shift_left_uintl4
#define shlv_longl4			vector_primitive_shift_left_longl4
#define shlv_ulongl4			vector_primitive_shift_left_ulongl4
#define shlv_longlongl4		vector_primitive_shift_left_longlongl4
#define shlv_ulonglongl4	vector_primitive_shift_left_ulonglongl4

#define shlv_charl8			vector_primitive_shift_left_charl8
#define shlv_ucharl8			vector_primitive_shift_left_ucharl8
#define shlv_shortl8			vector_primitive_shift_left_shortl8
#define shlv_ushortl8		vector_primitive_shift_left_ushortl8
#define shlv_intl8			vector_primitive_shift_left_intl8
#define shlv_uintl8			vector_primitive_shift_left_uintl8
#define shlv_longl8			vector_primitive_shift_left_longl8
#define shlv_ulongl8			vector_primitive_shift_left_ulongl8
#define shlv_longlongl8		vector_primitive_shift_left_longlongl8
#define shlv_ulonglongl8	vector_primitive_shift_left_ulonglongl8

#define shlv_charl16			vector_primitive_shift_left_charl16
#define shlv_ucharl16		vector_primitive_shift_left_ucharl16
#define shlv_short16			vector_primitive_shift_left_shortl16
#define shlv_ushort16		vector_primitive_shift_left_ushortl16
#define shlv_intl16			vector_primitive_shift_left_intl16
#define shlv_uintl16			vector_primitive_shift_left_uintl16
#define shlv_longl16			vector_primitive_shift_left_longl16
#define shlv_ulongl16		vector_primitive_shift_left_ulongl16
#define shlv_longlongl16	vector_primitive_shift_left_longlongl16
#define shlv_ulonglongl16	vector_primitive_shift_left_ulonglongl16

#define shlv_charl32			vector_primitive_shift_left_charl32
#define shlv_ucharl32		vector_primitive_shift_left_ucharl32
#define shlv_shortl32		vector_primitive_shift_left_shortl32
#define shlv_ushortl32		vector_primitive_shift_left_ushortl32
#define shlv_intl32			vector_primitive_shift_left_intl32
#define shlv_uintl32			vector_primitive_shift_left_uintl32
#define shlv_longl32			vector_primitive_shift_left_longl32
#define shlv_ulongl32		vector_primitive_shift_left_ulongl32
#define shlv_longlongl32	vector_primitive_shift_left_longlongl32
#define shlv_ulonglongl32	vector_primitive_shift_left_ulonglongl32

#define shlv_charl64			vector_primitive_shift_left_charl64
#define shlv_ucharl64		vector_primitive_shift_left_ucharl64
#define shlv_shortl64		vector_primitive_shift_left_shortl64
#define shlv_ushortl64		vector_primitive_shift_left_ushortl64
#define shlv_intl64			vector_primitive_shift_left_intl64
#define shlv_uintl64			vector_primitive_shift_left_uintl64
#define shlv_longl64			vector_primitive_shift_left_longl64
#define shlv_ulongl64		vector_primitive_shift_left_ulongl64
#define shlv_longlongl64	vector_primitive_shift_left_longlongl64
#define shlv_ulonglongl64	vector_primitive_shift_left_ulonglongl64

#define shlv_charl128		vector_primitive_shift_left_charl128
#define shlv_ucharl128		vector_primitive_shift_left_ucharl128
#define shlv_shortl128		vector_primitive_shift_left_shortl128
#define shlv_ushortl128		vector_primitive_shift_left_ushortl128
#define shlv_intl128			vector_primitive_shift_left_intl128
#define shlv_uintl128		vector_primitive_shift_left_uintl128
#define shlv_longl128		vector_primitive_shift_left_longl128
#define shlv_ulongl128		vector_primitive_shift_left_ulongl128

#define shlv_charl256		vector_primitive_shift_left_charl256
#define shlv_ucharl256		vector_primitive_shift_left_ucharl256
#define shlv_shortl256		vector_primitive_shift_left_shortl256
#define shlv_ushortl256		vector_primitive_shift_left_ushortl256

#define shlv_charl512		vector_primitive_shift_left_charl512
#define shlv_ucharl512		vector_primitive_shift_left_ucharl512

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : shlvX
 * -----------------------------------------------------------------------------------------------------
 * Description   : Generic vectorized bitwise shift left function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @vector   - The vector to shift to the left by @shiftvec bits.
 *                 @shiftvec - The vector that holds the number of bits to shift per vector element.
 * Return        : @results  - The vector to hold the results of the @vector << @shiftvec operation.
 *******************************************************************************************************/

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl8(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl8(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl4(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl4(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl2(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl2(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128

static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl16(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl16(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl8(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl8(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl4(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl4(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256

static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl32(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl32(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl16(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl16(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl8(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl8(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512

static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl64(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl64(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl32(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl32(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl16(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl16(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024

static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl128(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl128(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl64(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl64(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl32(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl32(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048

static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl256(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl256(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl128(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl128(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl64(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl64(vector, shiftvec, results); }

#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096

static inline void
shlvc (const vector_typeof(char)* vector, const vector_typeof(char)* shiftvec, vector_typeof(char)* results)
	{ shlv_charl512(vector, shiftvec, results); }

static inline void
shlvuc (const vector_typeof(uchar)* vector, const vector_typeof(uchar)* shiftvec, vector_typeof(uchar)* results)
	{ shlv_ucharl512(vector, shiftvec, results); }

static inline void
shlvs (const vector_typeof(short)* vector, const vector_typeof(short)* shiftvec, vector_typeof(short)* results)
	{ shlv_shortl256(vector, shiftvec, results); }

static inline void
shlvus (const vector_typeof(ushort)* vector, const vector_typeof(ushort)* shiftvec, vector_typeof(ushort)* results)
	{ shlv_ushortl256(vector, shiftvec, results); }

static inline void
shlvi (const vector_typeof(int)* vector, const vector_typeof(int)* shiftvec, vector_typeof(int)* results)
	{ shlv_intl128(vector, shiftvec, results); }

static inline void
shlvui (const vector_typeof(uint)* vector, const vector_typeof(uint)* shiftvec, vector_typeof(uint)* results)
	{ shlv_uintl128(vector, shiftvec, results); }

#endif

static inline void
shlvl (const vector_typeof(long)* vector, const vector_typeof(long)* shiftvec, vector_typeof(long)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_shift_left_l1(vector,shiftvec,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shlv_longl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shlv_longl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shlv_longl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shlv_longl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shlv_longl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shlv_longl64(vector, shiftvec, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	shlv_longl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shlv_longl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shlv_longl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shlv_longl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shlv_longl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shlv_longl64(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shlv_longl128(vector, shiftvec, results);
#	endif
#endif
}

static inline void
shlvul (const vector_typeof(ulong)* vector, const vector_typeof(ulong)* shiftvec, vector_typeof(ulong)* results)
{
#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	vector_primitive_shift_left_l1(vector,shiftvec,results,0,i)
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shlv_ulongl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shlv_ulongl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shlv_ulongl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shlv_ulongl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shlv_ulongl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shlv_ulongl64(vector, shiftvec, results);
#	endif
#elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#	if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
	shlv_ulongl2(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
	shlv_ulongl4(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
	shlv_ulongl8(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
	shlv_ulongl16(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
	shlv_ulongl32(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
	shlv_ulongl64(vector, shiftvec, results);
#	elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
	shlv_ulongl128(vector, shiftvec, results);
#	endif
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_SHIFT_LEFT_H__ */
