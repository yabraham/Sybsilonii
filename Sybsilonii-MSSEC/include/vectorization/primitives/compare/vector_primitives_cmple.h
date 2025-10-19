
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_cmple.h                                                       **
 **  Description: Vector cmple (x,y) primitives.                                                  **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_CMPLE_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_CMPLE_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_64BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int8,2) (a,b,c)
#	define vector_primitive_cmple_int16l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int16,2) (a,b,c)
#	define vector_primitive_cmple_int32l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int32,2) (a,b,c)
#	define vector_primitive_cmple_int8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int8,4) (a,b,c)
#	define vector_primitive_cmple_int16l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int16,4) (a,b,c)
#	define vector_primitive_cmple_int8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int8,8) (a,b,c)
#	define vector_primitive_cmple_uint8l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,uint8,2) (a,b,c)
#	define vector_primitive_cmple_uint16l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,2) (a,b,c)
#	define vector_primitive_cmple_uint32l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,2) (a,b,c)
#	define vector_primitive_cmple_uint8l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,uint8,4) (a,b,c)
#	define vector_primitive_cmple_uint16l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,4) (a,b,c)
#	define vector_primitive_cmple_uint8l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_64BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			64
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_64BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int8,2) (a,b,c)
#	define vector_primitive_cmple_int16l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int16,2) (a,b,c)
#	define vector_primitive_cmple_int32l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int32,2) (a,b,c)
#	define vector_primitive_cmple_int8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int8,4) (a,b,c)
#	define vector_primitive_cmple_int16l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int16,4) (a,b,c)
#	define vector_primitive_cmple_int8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int8,8) (a,b,c)
#	define vector_primitive_cmple_uint8l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,uint8,2) (a,b,c)
#	define vector_primitive_cmple_uint16l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,2) (a,b,c)
#	define vector_primitive_cmple_uint32l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,2) (a,b,c)
#	define vector_primitive_cmple_uint8l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,uint8,4) (a,b,c)
#	define vector_primitive_cmple_uint16l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,4) (a,b,c)
#	define vector_primitive_cmple_uint8l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,uint8,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_64BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			64
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_128BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l16(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int8,16) (a,b,c)
#	define vector_primitive_cmple_int16l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int16,8) (a,b,c)
#	define vector_primitive_cmple_int32l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int32,4) (a,b,c)
#	define vector_primitive_cmple_int64l2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int64,2) (a,b,c)
#	define vector_primitive_cmple_uint8l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint8,16) (a,b,c)
#	define vector_primitive_cmple_uint16l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,8) (a,b,c)
#	define vector_primitive_cmple_uint32l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,4) (a,b,c)
#	define vector_primitive_cmple_uint64l2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_128BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			128
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_128BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int8,16) (a,b,c)
#	define vector_primitive_cmple_int16l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int16,8) (a,b,c)
#	define vector_primitive_cmple_int32l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int32,4) (a,b,c)
#	define vector_primitive_cmple_int64l2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int64,2) (a,b,c)
#	define vector_primitive_cmple_uint8l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint8,16) (a,b,c)
#	define vector_primitive_cmple_uint16l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,8) (a,b,c)
#	define vector_primitive_cmple_uint32l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,4) (a,b,c)
#	define vector_primitive_cmple_uint64l2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint64,2) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_128BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			128
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_256BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l32(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int8,32) (a,b,c)
#	define vector_primitive_cmple_int16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int16,16) (a,b,c)
#	define vector_primitive_cmple_int32l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int32,8) (a,b,c)
#	define vector_primitive_cmple_int64l4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int64,4) (a,b,c)
#	define vector_primitive_cmple_uint8l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint8,32) (a,b,c)
#	define vector_primitive_cmple_uint16l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,16) (a,b,c)
#	define vector_primitive_cmple_uint32l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,8) (a,b,c)
#	define vector_primitive_cmple_uint64l4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_256BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			256
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_256BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int8,32) (a,b,c)
#	define vector_primitive_cmple_int16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int16,16) (a,b,c)
#	define vector_primitive_cmple_int32l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int32,8) (a,b,c)
#	define vector_primitive_cmple_int64l4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int64,4) (a,b,c)
#	define vector_primitive_cmple_uint8l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint8,32) (a,b,c)
#	define vector_primitive_cmple_uint16l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,16) (a,b,c)
#	define vector_primitive_cmple_uint32l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,8) (a,b,c)
#	define vector_primitive_cmple_uint64l4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint64,4) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_256BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			256
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_512BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l64(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int8,64) (a,b,c)
#	define vector_primitive_cmple_int16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int16,32) (a,b,c)
#	define vector_primitive_cmple_int32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int32,16) (a,b,c)
#	define vector_primitive_cmple_int64l8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,int64,8) (a,b,c)
#	define vector_primitive_cmple_uint8l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint8,64) (a,b,c)
#	define vector_primitive_cmple_uint16l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,32) (a,b,c)
#	define vector_primitive_cmple_uint32l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,16) (a,b,c)
#	define vector_primitive_cmple_uint64l8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_512BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			512
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_512BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int8,64) (a,b,c)
#	define vector_primitive_cmple_int16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int16,32) (a,b,c)
#	define vector_primitive_cmple_int32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int32,16) (a,b,c)
#	define vector_primitive_cmple_int64l8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,int64,8) (a,b,c)
#	define vector_primitive_cmple_uint8l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint8,64) (a,b,c)
#	define vector_primitive_cmple_uint16l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,32) (a,b,c)
#	define vector_primitive_cmple_uint32l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,16) (a,b,c)
#	define vector_primitive_cmple_uint64l8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint64,8) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_512BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			512
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_1024BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int8,128) (a,b,c)
#	define vector_primitive_cmple_int16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int16,64) (a,b,c)
#	define vector_primitive_cmple_int32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int32,32) (a,b,c)
#	define vector_primitive_cmple_int64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int64,16) (a,b,c)
#	define vector_primitive_cmple_uint8l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint8,128) (a,b,c)
#	define vector_primitive_cmple_uint16l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,64) (a,b,c)
#	define vector_primitive_cmple_uint32l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,32) (a,b,c)
#	define vector_primitive_cmple_uint64l16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_1024BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			1024
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_1024BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int8,128) (a,b,c)
#	define vector_primitive_cmple_int16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int16,64) (a,b,c)
#	define vector_primitive_cmple_int32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int32,32) (a,b,c)
#	define vector_primitive_cmple_int64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int64,16) (a,b,c)
#	define vector_primitive_cmple_uint8l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint8,128) (a,b,c)
#	define vector_primitive_cmple_uint16l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,64) (a,b,c)
#	define vector_primitive_cmple_uint32l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,32) (a,b,c)
#	define vector_primitive_cmple_uint64l16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint64,16) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_1024BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			1024
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_2048BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int8,256) (a,b,c)
#	define vector_primitive_cmple_int16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int16,128) (a,b,c)
#	define vector_primitive_cmple_int32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int32,64) (a,b,c)
#	define vector_primitive_cmple_int64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int64,32) (a,b,c)
#	define vector_primitive_cmple_uint8l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint8,256) (a,b,c)
#	define vector_primitive_cmple_uint16l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,128) (a,b,c)
#	define vector_primitive_cmple_uint32l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,64) (a,b,c)
#	define vector_primitive_cmple_uint64l32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_2048BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			2048
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_2048BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int8,256) (a,b,c)
#	define vector_primitive_cmple_int16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int16,128) (a,b,c)
#	define vector_primitive_cmple_int32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int32,64) (a,b,c)
#	define vector_primitive_cmple_int64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int64,32) (a,b,c)
#	define vector_primitive_cmple_uint8l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint8,256) (a,b,c)
#	define vector_primitive_cmple_uint16l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,128) (a,b,c)
#	define vector_primitive_cmple_uint32l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,64) (a,b,c)
#	define vector_primitive_cmple_uint64l32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint64,32) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_2048BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			2048
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_4096BIT_INSTRUCTIONS__
#	define vector_primitive_cmple_int8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int8,512) (a,b,c)
#	define vector_primitive_cmple_int16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int16,256) (a,b,c)
#	define vector_primitive_cmple_int32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int32,128) (a,b,c)
#	define vector_primitive_cmple_int64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,int64,64) (a,b,c)
#	define vector_primitive_cmple_uint8l512(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint8,512) (a,b,c)
#	define vector_primitive_cmple_uint16l256(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint16,256) (a,b,c)
#	define vector_primitive_cmple_uint32l128(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint32,128) (a,b,c)
#	define vector_primitive_cmple_uint64l64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_4096BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			4096
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_4096BIT_INTRINSICS__)
#	define vector_primitive_cmple_int8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int8,512) (a,b,c)
#	define vector_primitive_cmple_int16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int16,256) (a,b,c)
#	define vector_primitive_cmple_int32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int32,128) (a,b,c)
#	define vector_primitive_cmple_int64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,int64,64) (a,b,c)
#	define vector_primitive_cmple_uint8l512(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint8,512) (a,b,c)
#	define vector_primitive_cmple_uint16l256(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint16,256) (a,b,c)
#	define vector_primitive_cmple_uint32l128(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint32,128) (a,b,c)
#	define vector_primitive_cmple_uint64l64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,uint64,64) (a,b,c)
#	define SYSTEM_HAS_VECTORIZED_CMPLE_4096BIT_PRIMITIVES
#	undef SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE
#	define SYSTEM_WIDEST_VECTORIZED_CMPLE_PRIMITIVE			4096
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_4096BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_L2_INSTRUCTIONS__
#	define vector_primitive_cmple_charl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,char,2) (a,b,c)
#	define vector_primitive_cmple_shortl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,short,2) (a,b,c)
#	define vector_primitive_cmple_intl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,int,2) (a,b,c)
#	define vector_primitive_cmple_longl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,long,2) (a,b,c)
#	define vector_primitive_cmple_longlongl2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,longlong,2) (a,b,c)
#	define vector_primitive_cmple_ucharl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uchar,2) (a,b,c)
#	define vector_primitive_cmple_ushortl2(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ushort,2) (a,b,c)
#	define vector_primitive_cmple_uintl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uint,2) (a,b,c)
#	define vector_primitive_cmple_ulongl2(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,ulong,2) (a,b,c)
#	define vector_primitive_cmple_ulonglongl2(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,ulonglong,2) (a,b,c)
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_L2_INTRINSICS__)
#	define vector_primitive_cmple_charl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,char,2) (a,b,c)
#	define vector_primitive_cmple_shortl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,short,2) (a,b,c)
#	define vector_primitive_cmple_intl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,int,2) (a,b,c)
#	define vector_primitive_cmple_longl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,long,2) (a,b,c)
#	define vector_primitive_cmple_longlongl2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,longlong,2) (a,b,c)
#	define vector_primitive_cmple_ucharl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uchar,2) (a,b,c)
#	define vector_primitive_cmple_ushortl2(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ushort,2) (a,b,c)
#	define vector_primitive_cmple_uintl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uint,2) (a,b,c)
#	define vector_primitive_cmple_ulongl2(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,ulong,2) (a,b,c)
#	define vector_primitive_cmple_ulonglongl2(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,ulonglong,2) (a,b,c)
#else
#	define vector_primitive_cmple_charl2			vector_primitive_cmple_int8l2
#	define vector_primitive_cmple_ucharl2			vector_primitive_cmple_uint8l2
#	define vector_primitive_cmple_shortl2			vector_primitive_cmple_int16l2
#	define vector_primitive_cmple_ushortl2			vector_primitive_cmple_uint16l2
#	define vector_primitive_cmple_intl2				vector_primitive_cmple_int32l2
#	define vector_primitive_cmple_uintl2			vector_primitive_cmple_uint32l2
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_primitive_cmple_longl2		vector_primitive_cmple_int64l2
#		define vector_primitive_cmple_ulongl2		vector_primitive_cmple_uint64l2
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_primitive_cmple_longl2		vector_primitive_cmple_int32l2
#		define vector_primitive_cmple_ulongl2		vector_primitive_cmple_uint32l2
#	endif
#	define vector_primitive_cmple_longlongl2		vector_primitive_cmple_int64l2
#	define vector_primitive_cmple_ulonglongl2		vector_primitive_cmple_uint64l2
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_L2_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_L4_INSTRUCTIONS__
#	define vector_primitive_cmple_charl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,char,4) (a,b,c)
#	define vector_primitive_cmple_shortl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,short,4) (a,b,c)
#	define vector_primitive_cmple_intl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,int,4) (a,b,c)
#	define vector_primitive_cmple_longl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,long,4) (a,b,c)
#	define vector_primitive_cmple_longlongl4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,longlong,4) (a,b,c)
#	define vector_primitive_cmple_ucharl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uchar,4) (a,b,c)
#	define vector_primitive_cmple_ushortl4(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ushort,4) (a,b,c)
#	define vector_primitive_cmple_uintl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uint,4) (a,b,c)
#	define vector_primitive_cmple_ulongl4(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,ulong,4) (a,b,c)
#	define vector_primitive_cmple_ulonglongl4(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,ulonglong,4) (a,b,c)
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_L4_INTRINSICS__)
#	define vector_primitive_cmple_charl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,char,4) (a,b,c)
#	define vector_primitive_cmple_shortl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,short,4) (a,b,c)
#	define vector_primitive_cmple_intl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,int,4) (a,b,c)
#	define vector_primitive_cmple_longl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,long,4) (a,b,c)
#	define vector_primitive_cmple_longlongl4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,longlong,4) (a,b,c)
#	define vector_primitive_cmple_ucharl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uchar,4) (a,b,c)
#	define vector_primitive_cmple_ushortl4(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ushort,4) (a,b,c)
#	define vector_primitive_cmple_uintl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uint,4) (a,b,c)
#	define vector_primitive_cmple_ulongl4(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,ulong,4) (a,b,c)
#	define vector_primitive_cmple_ulonglongl4(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,ulonglong,4) (a,b,c)
#else
#	define vector_primitive_cmple_charl4			vector_primitive_cmple_int8l4
#	define vector_primitive_cmple_ucharl4			vector_primitive_cmple_uint8l4
#	define vector_primitive_cmple_shortl4			vector_primitive_cmple_int16l4
#	define vector_primitive_cmple_ushortl4			vector_primitive_cmple_uint16l4
#	define vector_primitive_cmple_intl4				vector_primitive_cmple_int32l4
#	define vector_primitive_cmple_uintl4			vector_primitive_cmple_uint32l4
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_primitive_cmple_longl4		vector_primitive_cmple_int64l4
#		define vector_primitive_cmple_ulongl4		vector_primitive_cmple_uint64l4
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_primitive_cmple_longl4		vector_primitive_cmple_int32l4
#		define vector_primitive_cmple_ulongl4		vector_primitive_cmple_uint32l4
#	endif
#	define vector_primitive_cmple_longlongl4		vector_primitive_cmple_int64l4
#	define vector_primitive_cmple_ulonglongl4		vector_primitive_cmple_uint64l4
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_L4_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_L8_INSTRUCTIONS__
#	define vector_primitive_cmple_charl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,char,8) (a,b,c)
#	define vector_primitive_cmple_shortl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,short,8) (a,b,c)
#	define vector_primitive_cmple_intl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,int,8) (a,b,c)
#	define vector_primitive_cmple_longl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,long,8) (a,b,c)
#	define vector_primitive_cmple_longlongl8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,longlong,8) (a,b,c)
#	define vector_primitive_cmple_ucharl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uchar,8) (a,b,c)
#	define vector_primitive_cmple_ushortl8(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ushort,8) (a,b,c)
#	define vector_primitive_cmple_uintl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uint,8) (a,b,c)
#	define vector_primitive_cmple_ulongl8(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,ulong,8) (a,b,c)
#	define vector_primitive_cmple_ulonglongl8(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,ulonglong,8) (a,b,c)
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_L8_INTRINSICS__)
#	define vector_primitive_cmple_charl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,char,8) (a,b,c)
#	define vector_primitive_cmple_shortl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,short,8) (a,b,c)
#	define vector_primitive_cmple_intl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,int,8) (a,b,c)
#	define vector_primitive_cmple_longl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,long,8) (a,b,c)
#	define vector_primitive_cmple_longlongl8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,longlong,8) (a,b,c)
#	define vector_primitive_cmple_ucharl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uchar,8) (a,b,c)
#	define vector_primitive_cmple_ushortl8(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ushort,8) (a,b,c)
#	define vector_primitive_cmple_uintl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uint,8) (a,b,c)
#	define vector_primitive_cmple_ulongl8(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,ulong,8) (a,b,c)
#	define vector_primitive_cmple_ulonglongl8(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,ulonglong,8) (a,b,c)
#else
#	define vector_primitive_cmple_charl8			vector_primitive_cmple_int8l8
#	define vector_primitive_cmple_ucharl8			vector_primitive_cmple_uint8l8
#	define vector_primitive_cmple_shortl8			vector_primitive_cmple_int16l8
#	define vector_primitive_cmple_ushortl8			vector_primitive_cmple_uint16l8
#	define vector_primitive_cmple_intl8				vector_primitive_cmple_int32l8
#	define vector_primitive_cmple_uintl8			vector_primitive_cmple_uint32l8
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_primitive_cmple_longl8		vector_primitive_cmple_int64l8
#		define vector_primitive_cmple_ulongl8		vector_primitive_cmple_uint64l8
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_primitive_cmple_longl8		vector_primitive_cmple_int32l8
#		define vector_primitive_cmple_ulongl8		vector_primitive_cmple_uint32l8
#	endif
#	define vector_primitive_cmple_longlongl8		vector_primitive_cmple_int64l8
#	define vector_primitive_cmple_ulonglongl8		vector_primitive_cmple_uint64l8
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_L8_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_L16_INSTRUCTIONS__
#	define vector_primitive_cmple_charl16(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,char,16) (a,b,c)
#	define vector_primitive_cmple_shortl16(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,short,16) (a,b,c)
#	define vector_primitive_cmple_intl16(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,int,16) (a,b,c)
#	define vector_primitive_cmple_longl16(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,long,16) (a,b,c)
#	define vector_primitive_cmple_longlongl16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,longlong,16) (a,b,c)
#	define vector_primitive_cmple_ucharl16(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,uchar,16) (a,b,c)
#	define vector_primitive_cmple_ushortl16(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ushort,16) (a,b,c)
#	define vector_primitive_cmple_uintl16(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uint,16) (a,b,c)
#	define vector_primitive_cmple_ulongl16(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ulong,16) (a,b,c)
#	define vector_primitive_cmple_ulonglongl16(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,ulonglong,16) (a,b,c)
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_L16_INTRINSICS__)
#	define vector_primitive_cmple_charl16(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,char,16) (a,b,c)
#	define vector_primitive_cmple_shortl16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,short,16) (a,b,c)
#	define vector_primitive_cmple_intl16(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,int,16) (a,b,c)
#	define vector_primitive_cmple_longl16(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,long,16) (a,b,c)
#	define vector_primitive_cmple_longlongl16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,longlong,16) (a,b,c)
#	define vector_primitive_cmple_ucharl16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,uchar,16) (a,b,c)
#	define vector_primitive_cmple_ushortl16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ushort,16) (a,b,c)
#	define vector_primitive_cmple_uintl16(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uint,16) (a,b,c)
#	define vector_primitive_cmple_ulongl16(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ulong,16) (a,b,c)
#	define vector_primitive_cmple_ulonglongl16(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,ulonglong,16) (a,b,c)
#else
#	define vector_primitive_cmple_charl16			vector_primitive_cmple_int8l16
#	define vector_primitive_cmple_ucharl16			vector_primitive_cmple_uint8l16
#	define vector_primitive_cmple_shortl16			vector_primitive_cmple_int16l16
#	define vector_primitive_cmple_ushortl16		vector_primitive_cmple_uint16l16
#	define vector_primitive_cmple_intl16			vector_primitive_cmple_int32l16
#	define vector_primitive_cmple_uintl16			vector_primitive_cmple_uint32l16
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_primitive_cmple_longl16		vector_primitive_cmple_int64l16
#		define vector_primitive_cmple_ulongl16		vector_primitive_cmple_uint64l16
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_primitive_cmple_longl16		vector_primitive_cmple_int32l16
#		define vector_primitive_cmple_ulongl16		vector_primitive_cmple_uint32l16
#	endif
#	define vector_primitive_cmple_longlongl16		vector_primitive_cmple_int64l16
#	define vector_primitive_cmple_ulonglongl16	vector_primitive_cmple_uint64l16
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_L16_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_L32_INSTRUCTIONS__
#	define vector_primitive_cmple_charl32(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,char,32) (a,b,c)
#	define vector_primitive_cmple_shortl32(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,short,32) (a,b,c)
#	define vector_primitive_cmple_intl32(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,int,32) (a,b,c)
#	define vector_primitive_cmple_longl32(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,long,32) (a,b,c)
#	define vector_primitive_cmple_longlongl32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,longlong,32) (a,b,c)
#	define vector_primitive_cmple_ucharl32(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,uchar,32) (a,b,c)
#	define vector_primitive_cmple_ushortl32(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ushort,32) (a,b,c)
#	define vector_primitive_cmple_uintl32(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uint,32) (a,b,c)
#	define vector_primitive_cmple_ulongl32(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ulong,32) (a,b,c)
#	define vector_primitive_cmple_ulonglongl32(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,ulonglong,32) (a,b,c)
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_L32_INTRINSICS__)
#	define vector_primitive_cmple_charl32(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,char,32) (a,b,c)
#	define vector_primitive_cmple_shortl32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,short,32) (a,b,c)
#	define vector_primitive_cmple_intl32(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,int,32) (a,b,c)
#	define vector_primitive_cmple_longl32(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,long,32) (a,b,c)
#	define vector_primitive_cmple_longlongl32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,longlong,32) (a,b,c)
#	define vector_primitive_cmple_ucharl32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,uchar,32) (a,b,c)
#	define vector_primitive_cmple_ushortl32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ushort,32) (a,b,c)
#	define vector_primitive_cmple_uintl32(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uint,32) (a,b,c)
#	define vector_primitive_cmple_ulongl32(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ulong,32) (a,b,c)
#	define vector_primitive_cmple_ulonglongl32(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,ulonglong,32) (a,b,c)
#else
#	define vector_primitive_cmple_charl32			vector_primitive_cmple_int8l32
#	define vector_primitive_cmple_ucharl32			vector_primitive_cmple_uint8l32
#	define vector_primitive_cmple_shortl32			vector_primitive_cmple_int16l32
#	define vector_primitive_cmple_ushortl32		vector_primitive_cmple_uint16l32
#	define vector_primitive_cmple_intl32			vector_primitive_cmple_int32l32
#	define vector_primitive_cmple_uintl32			vector_primitive_cmple_uint32l32
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_primitive_cmple_longl32		vector_primitive_cmple_int64l32
#		define vector_primitive_cmple_ulongl32		vector_primitive_cmple_uint64l32
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_primitive_cmple_longl32		vector_primitive_cmple_int32l32
#		define vector_primitive_cmple_ulongl32		vector_primitive_cmple_uint32l32
#	endif
#	define vector_primitive_cmple_longlongl32		vector_primitive_cmple_int64l32
#	define vector_primitive_cmple_ulonglongl32	vector_primitive_cmple_uint64l32
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_L32_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_CMPLE_L64_INSTRUCTIONS__
#	define vector_primitive_cmple_charl64(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,char,64) (a,b,c)
#	define vector_primitive_cmple_shortl64(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,short,64) (a,b,c)
#	define vector_primitive_cmple_intl64(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,int,64) (a,b,c)
#	define vector_primitive_cmple_longl64(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,long,64) (a,b,c)
#	define vector_primitive_cmple_longlongl64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,longlong,64) (a,b,c)
#	define vector_primitive_cmple_ucharl64(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,uchar,64) (a,b,c)
#	define vector_primitive_cmple_ushortl64(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ushort,64) (a,b,c)
#	define vector_primitive_cmple_uintl64(a,b,c)			__arch_vector_primitive_name(vector_primitive_cmple,uint,64) (a,b,c)
#	define vector_primitive_cmple_ulongl64(a,b,c)		__arch_vector_primitive_name(vector_primitive_cmple,ulong,64) (a,b,c)
#	define vector_primitive_cmple_ulonglongl64(a,b,c)	__arch_vector_primitive_name(vector_primitive_cmple,ulonglong,64) (a,b,c)
#elif defined(__COMPILER_HAS_VECTORIZED_CMPLE_L64_INTRINSICS__)
#	define vector_primitive_cmple_charl64(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,char,64) (a,b,c)
#	define vector_primitive_cmple_shortl64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,short,64) (a,b,c)
#	define vector_primitive_cmple_intl64(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,int,64) (a,b,c)
#	define vector_primitive_cmple_longl64(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,long,64) (a,b,c)
#	define vector_primitive_cmple_longlongl64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,longlong,64) (a,b,c)
#	define vector_primitive_cmple_ucharl64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,uchar,64) (a,b,c)
#	define vector_primitive_cmple_ushortl64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ushort,64) (a,b,c)
#	define vector_primitive_cmple_uintl64(a,b,c)			__compiler_vector_primitive_name(vector_primitive_cmple,uint,64) (a,b,c)
#	define vector_primitive_cmple_ulongl64(a,b,c)		__compiler_vector_primitive_name(vector_primitive_cmple,ulong,64) (a,b,c)
#	define vector_primitive_cmple_ulonglongl64(a,b,c)	__compiler_vector_primitive_name(vector_primitive_cmple,ulonglong,64) (a,b,c)
#else
#	define vector_primitive_cmple_charl64			vector_primitive_cmple_int8l64
#	define vector_primitive_cmple_ucharl64			vector_primitive_cmple_uint8l64
#	define vector_primitive_cmple_shortl64			vector_primitive_cmple_int16l64
#	define vector_primitive_cmple_ushortl64		vector_primitive_cmple_uint16l64
#	define vector_primitive_cmple_intl64			vector_primitive_cmple_int32l64
#	define vector_primitive_cmple_uintl64			vector_primitive_cmple_uint32l64
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_primitive_cmple_longl64		vector_primitive_cmple_int64l64
#		define vector_primitive_cmple_ulongl64		vector_primitive_cmple_uint64l64
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_primitive_cmple_longl64		vector_primitive_cmple_int32l64
#		define vector_primitive_cmple_ulongl64		vector_primitive_cmple_uint32l64
#	endif
#	define vector_primitive_cmple_longlongl64		vector_primitive_cmple_int64l64
#	define vector_primitive_cmple_ulonglongl64	vector_primitive_cmple_uint64l64
#endif /* __ARCH_HAS_VECTORIZED_CMPLE_L64_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define generic_cmple_l2(v1,v2,type,index,shift,tag)													\
	(((type)(((v1)->tag[index]) <= ((v2)->tag[index])) << (shift)) |								\
	((type)(((v1)->tag[(index) + 1]) <= ((v2)->tag[(index) + 1])) << ((shift) + 1)))

#define generic_cmple_l4(v1,v2,type,index,shift,tag)																					\
	generic_cmple_l2(v1,v2,type,index,shift,tag) | generic_cmple_l2(v1,v2,type,(index) + 2,(shift) + 2,tag)

#define generic_cmple_l8(v1,v2,type,index,shift,tag)																					\
	generic_cmple_l4(v1,v2,type,index,shift,tag) | generic_cmple_l4(v1,v2,type,(index) + 4,(shift) + 4,tag)

#define generic_cmple_l16(v1,v2,type,index,shift,tag)																					\
	generic_cmple_l8(v1,v2,type,index,shift,tag) | generic_cmple_l8(v1,v2,type,(index) + 8,(shift) + 8,tag)

#define generic_cmple_l32(v1,v2,type,index,shift,tag)																					\
	generic_cmple_l16(v1,v2,type,index,shift,tag) | generic_cmple_l16(v1,v2,type,(index) + 16,(shift) + 16,tag)

#define generic_cmple_l64(v1,v2,type,index,shift,tag)																					\
	generic_cmple_l32(v1,v2,type,index,shift,tag) | generic_cmple_l32(v1,v2,type,(index) + 32,(shift) + 32,tag)

#define vector_primitive_cmple_l2(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |= generic_cmple_l2(v1,v2,type,index,shift,tag)

#define vector_primitive_cmple_l4(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |=  generic_cmple_l4(v1,v2,type,index,shift,tag)

#define vector_primitive_cmple_l8(v1,v2,type,results_bitmap,index,shift,tag)		\
	(results_bitmap)[0] |=  generic_cmple_l8(v1,v2,type,index,shift,tag)

#define vector_primitive_cmple_l16(v1,v2,type,results_bitmap,index,shift,tag)	\
	(results_bitmap)[0] |=  generic_cmple_l16(v1,v2,type,index,shift,tag)

#define vector_primitive_cmple_l32(v1,v2,type,results_bitmap,index,shift,tag)	\
	(results_bitmap)[0] |=  generic_cmple_l32(v1,v2,type,index,shift,tag)

#if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#	define vector_primitive_cmple_l64(v1,v2,type,results_bitmap,index,shift,tag)		\
		(results_bitmap)[0] |=  generic_cmple_l64(v1,v2,type,index,shift,tag)
#else
#	define vector_primitive_cmple_l64(v1,v2,type,results_bitmap,index,shift,tag)		\
		(results_bitmap)[0] |=  generic_cmple_l32(v1,v2,type,index,shift,tag);			\
		(results_bitmap)[1] |=  generic_cmple_l32(v1,v2,type,(index) + 32,shift,tag)
#endif

#define vector_primitive_cmple_l128(vec1,vec2,type,results_bitmap,index,shift,tag)			\
	vector_primitive_cmple_l64(vec1,vec2,type,results_bitmap,index,shift,tag);					\
	vector_primitive_cmple_l64(vec1,vec2,type,(results_bitmap) + 2,(index) + 32,shift,tag)

#define vector_primitive_cmple_l256(vec1,vec2,type,results_bitmap,index,shift,tag)				\
	vector_primitive_cmple_l128(vec1,vec2,type,results_bitmap,index,shift,tag);					\
	vector_primitive_cmple_l128(vec1,vec2,type,(results_bitmap) + 4,(index) + 64,shift,tag)

#define vector_primitive_cmple_l512(vec1,vec2,type,results_bitmap,index,shift,tag)				\
	vector_primitive_cmple_l256(vec1,vec2,type,results_bitmap,index,shift,tag);					\
	vector_primitive_cmple_l256(vec1,vec2,type,(results_bitmap) + 6,(index) + 128,shift,tag)

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_64BIT_INSTRUCTIONS__

#	define vector_primitive_cmple_int8l2(vec1,vec2,results_bitmap)		vector_primitive_cmple_l2(vec1,vec2,uchar,results_bitmap,0,0,i)
#	define vector_primitive_cmple_int16l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uchar,results_bitmap,0,0,i)
#	define vector_primitive_cmple_int32l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uchar,results_bitmap,0,0,i)
#	define vector_primitive_cmple_uint8l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uchar,results_bitmap,0,0,u)
#	define vector_primitive_cmple_uint16l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uchar,results_bitmap,0,0,u)
#	define vector_primitive_cmple_uint32l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uchar,results_bitmap,0,0,u)
#	define vector_primitive_cmple_int8l4(vec1,vec2,results_bitmap)		vector_primitive_cmple_l4(vec1,vec2,uchar,results_bitmap,0,0,i)
#	define vector_primitive_cmple_int16l4(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uchar,results_bitmap,0,0,i)
#	define vector_primitive_cmple_uint8l4(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uchar,results_bitmap,0,0,u)
#	define vector_primitive_cmple_uint16l4(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uchar,results_bitmap,0,0,u)
#	define vector_primitive_cmple_int8l8(vec1,vec2,results_bitmap)		vector_primitive_cmple_l8(vec1,vec2,uchar,results_bitmap,0,0,i)
#	define vector_primitive_cmple_uint8l8(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uchar,results_bitmap,0,0,u)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_128BIT_INSTRUCTIONS__

#	ifndef __ARCH_HAS_VECTORIZED_CMPLE_64BIT_INSTRUCTIONS__

#		define vector_primitive_cmple_int8l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l16(vec1,vec2,uint16_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint8l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l16(vec1,vec2,uint16_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int16l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint16l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int32l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint32l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#	else

#		define vector_primitive_cmple_int8l16_macro(vec1,vec2,results_bitmap)															\
			vector_primitive_cmple_int8l8((vector_typename(int8,8)*)(vec1),(vector_typename(int8,8)*)(vec2),					\
				(uint8_t*)(results_bitmap));																											\
			vector_primitive_cmple_int8l8(((vector_typename(int8,8)*)(vec1)) + 1,((vector_typename(int8,8)*)(vec2)) + 1,	\
				((uint8_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_uint8l16_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_uint8l8((vector_typename(uint8,8)*)(vec1),(vector_typename(uint8,8)*)(vec2),					\
				(uint8_t*)(results_bitmap));																												\
			vector_primitive_cmple_uint8l8(((vector_typename(uint8,8)*)(vec1)) + 1,((vector_typename(uint8,8)*)(vec2)) + 1,	\
				((uint8_t*)(results_bitmap) + 1))

#		define vector_primitive_cmple_int16l8_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int16l4((vector_typename(int16,4)*)(vec1),(vector_typename(int16,4)*)(vec2),					\
				results_bitmap);																																\
			vector_primitive_cmple_int16l4(((vector_typename(int16,4)*)(vec1)) + 1,((vector_typename(int16,4)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_uint16l8_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint16l4((vector_typename(uint16,4)*)(vec1),(vector_typename(uint16,4)*)(vec2),					\
				results_bitmap);																																	\
			vector_primitive_cmple_uint16l4(((vector_typename(uint16,4)*)(vec1)) + 1,((vector_typename(uint16,4)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_int32l4_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int32l2((vector_typename(int32,2)*)(vec1),(vector_typename(int32,2)*)(vec2),					\
				results_bitmap);																																\
			vector_primitive_cmple_int32l2(((vector_typename(int32,2)*)(vec1)) + 1,((vector_typename(int32,2)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_uint32l4_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint32l2((vector_typename(uint32,2)*)(vec1),(vector_typename(uint32,2)*)(vec2),					\
				results_bitmap);																																	\
			vector_primitive_cmple_uint32l2(((vector_typename(uint32,2)*)(vec1)) + 1,((vector_typename(uint32,2)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_int64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2((vec1),(vec2),uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint64l2_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l2((vec1),(vec2),uint8_t,results_bitmap,0,0,u)

#	endif

#define vector_primitive_cmple_int8l16(vec1,vec2,results_bitmap)	vector_primitive_cmple_int8l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint8l16(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint8l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int16l8(vec1,vec2,results_bitmap)	vector_primitive_cmple_int16l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint16l8(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint16l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int32l4(vec1,vec2,results_bitmap)	vector_primitive_cmple_int32l4_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint32l4(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint32l4_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int64l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_int64l2_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint64l2(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint64l2_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_256BIT_INSTRUCTIONS__

#	ifndef __ARCH_HAS_VECTORIZED_CMPLE_128BIT_INSTRUCTIONS__

#		define vector_primitive_cmple_int8l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l32(vec1,vec2,uint32_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint8l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l32(vec1,vec2,uint32_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int16l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l16(vec1,vec2,uint16_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint16l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l16(vec1,vec2,uint16_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int32l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint32l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int64l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint64l4_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l4(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#	else

#		define vector_primitive_cmple_int8l32_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int8l16((vector_typename(int8,16)*)(vec1),(vector_typename(int8,16)*)(vec2),					\
				(uint16_t*)(results_bitmap));																												\
			vector_primitive_cmple_int8l16(((vector_typename(int8,16)*)(vec1)) + 1,((vector_typename(int8,16)*)(vec2)) + 1,	\
				((uint16_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_uint8l32_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint8l16((vector_typename(uint8,16)*)(vec1),(vector_typename(uint8,16)*)(vec2),					\
				(uint16_t*)(results_bitmap));																													\
			vector_primitive_cmple_uint8l16(((vector_typename(uint8,16)*)(vec1)) + 1,((vector_typename(uint8,16)*)(vec2)) + 1,	\
				((uint16_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_int16l16_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int16l8((vector_typename(int16,8)*)(vec1),(vector_typename(int16,8)*)(vec2),					\
				(uint8_t*)(results_bitmap));																												\
			vector_primitive_cmple_int16l8(((vector_typename(int16,8)*)(vec1)) + 1,((vector_typename(int16,8)*)(vec2)) + 1,	\
				((uint8_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_uint16l16_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint16l8((vector_typename(uint16,8)*)(vec1),(vector_typename(uint16,8)*)(vec2),					\
				(uint8_t*)(results_bitmap));																													\
			vector_primitive_cmple_uint16l8(((vector_typename(uint16,8)*)(vec1)) + 1,((vector_typename(uint16,8)*)(vec2)) + 1,	\
				((uint8_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_int32l8_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int32l4((vector_typename(int32,4)*)(vec1),(vector_typename(int32,4)*)(vec2),					\
				results_bitmap);																																\
			vector_primitive_cmple_int32l4(((vector_typename(int32,4)*)(vec1)) + 1,((vector_typename(int32,4)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_uint32l8_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint32l4((vector_typename(uint32,4)*)(vec1),(vector_typename(uint32,4)*)(vec2),					\
				results_bitmap);																																	\
			vector_primitive_cmple_uint32l4(((vector_typename(uint32,4)*)(vec1)) + 1,((vector_typename(uint32,4)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_int64l4_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int64l2((vector_typename(int64,2)*)(vec1),(vector_typename(int64,2)*)(vec2),					\
				results_bitmap);																																\
			vector_primitive_cmple_int64l2(((vector_typename(int64,2)*)(vec1)) + 1,((vector_typename(int64,2)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_uint64l4_macro((vec1),(vec2),results_bitmap)																\
			vector_primitive_cmple_uint64l2((vector_typename(uint64,2)*)(vec1),(vector_typename(uint64,2)*)(vec2),					\
				results_bitmap);																																	\
			vector_primitive_cmple_uint64l2(((vector_typename(uint64,2)*)(vec1)) + 1,((vector_typename(uint64,2)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#	endif

#define vector_primitive_cmple_int8l32(vec1,vec2,results_bitmap)		vector_primitive_cmple_int8l32_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint8l32(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint8l32_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int16l16(vec1,vec2,results_bitmap)		vector_primitive_cmple_int16l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint16l16(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint16l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int32l8(vec1,vec2,results_bitmap)		vector_primitive_cmple_int32l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint32l8(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint32l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int64l4(vec1,vec2,results_bitmap)		vector_primitive_cmple_int64l4_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint64l4(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint64l4_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_512BIT_INSTRUCTIONS__

#	ifndef __ARCH_HAS_VECTORIZED_CMPLE_256BIT_INSTRUCTIONS__

#		define vector_primitive_cmple_int8l64_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l64(vec1,vec2,uint64_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint8l64_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l64(vec1,vec2,uint64_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int16l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l32(vec1,vec2,uint32_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint16l32_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l32(vec1,vec2,uint32_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int32l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l16(vec1,vec2,uint16_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint32l16_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l16(vec1,vec2,uint16_t,results_bitmap,0,0,u)
#		define vector_primitive_cmple_int64l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uint8_t,results_bitmap,0,0,i)
#		define vector_primitive_cmple_uint64l8_macro(vec1,vec2,results_bitmap)	vector_primitive_cmple_l8(vec1,vec2,uint8_t,results_bitmap,0,0,u)

#	else

#		define vector_primitive_cmple_int8l64_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_int8l32((vector_typename(int8,32)*)(vec1),(vector_typename(int8,32)*)(vec2),						\
				(uint32_t*)(results_bitmap));																													\
			vector_primitive_cmple_int8l32(((vector_typename(int8,32)*)(vec1)) + 1,((vector_typename(int8,32)*)(vec2)) + 1,		\
				((uint32_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_uint8l64_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint8l32((vector_typename(uint8,32)*)(vec1),(vector_typename(uint8,32)*)(vec2),					\
				(uint32_t*)(results_bitmap));																													\
			vector_primitive_cmple_uint8l32(((vector_typename(uint8,32)*)(vec1)) + 1,((vector_typename(uint8,32)*)(vec2)) + 1,	\
				((uint32_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_int16l32_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_int16l16((vector_typename(int16,16)*)(vec1),(vector_typename(int16,16)*)(vec2),					\
				(uint16_t*)(results_bitmap));																													\
			vector_primitive_cmple_int16l16(((vector_typename(int16,16)*)(vec1)) + 1,((vector_typename(int16,16)*)(vec2)) + 1,	\
				((uint16_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_uint16l32_macro(vec1,vec2,results_bitmap)																		\
			vector_primitive_cmple_uint16l16((vector_typename(uint16,16)*)(vec1),(vector_typename(uint16,16)*)(vec2),					\
				(uint16_t*)(results_bitmap));																														\
			vector_primitive_cmple_uint16l16(((vector_typename(uint16,16)*)(vec1)) + 1,((vector_typename(uint16,16)*)(vec2)) + 1,	\
				((uint16_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_int32l16_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int32l8((vector_typename(int32,8)*)(vec1),(vector_typename(int32,8)*)(vec2),					\
				(uint8_t*)(results_bitmap));																												\
			vector_primitive_cmple_int32l8(((vector_typename(int32,8)*)(vec1)) + 1,((vector_typename(int32,8)*)(vec2)) + 1,	\
				((uint8_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_uint32l16_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint32l8((vector_typename(uint32,8)*)(vec1),(vector_typename(uint32,8)*)(vec2),					\
				(uint8_t*)(results_bitmap));																													\
			vector_primitive_cmple_uint32l8(((vector_typename(uint32,8)*)(vec1)) + 1,((vector_typename(uint32,8)*)(vec2)) + 1,	\
				((uint8_t*)(results_bitmap)) + 1)

#		define vector_primitive_cmple_int64l8_macro(vec1,vec2,results_bitmap)																\
			vector_primitive_cmple_int64l4((vector_typename(int64,4)*)(vec1),(vector_typename(int64,4)*)(vec2),					\
				results_bitmap);																																\
			vector_primitive_cmple_int64l4(((vector_typename(int64,4)*)(vec1)) + 1,((vector_typename(int64,4)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#		define vector_primitive_cmple_uint64l8_macro(vec1,vec2,results_bitmap)																	\
			vector_primitive_cmple_uint64l4((vector_typename(uint64,4)*)(vec1),(vector_typename(uint64,4)*)(vec2),					\
				results_bitmap);																																	\
			vector_primitive_cmple_uint64l4(((vector_typename(uint64,4)*)(vec1)) + 1,((vector_typename(uint64,4)*)(vec2)) + 1,	\
				(results_bitmap) + 1)

#	endif

#define vector_primitive_cmple_int8l64(vec1,vec2,results_bitmap)		vector_primitive_cmple_int8l64_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint8l64(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint8l64_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int16l32(vec1,vec2,results_bitmap)		vector_primitive_cmple_int16l32_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint16l32(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint16l32_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int32l16(vec1,vec2,results_bitmap)		vector_primitive_cmple_int32l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint32l16(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint32l16_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_int64l8(vec1,vec2,results_bitmap)		vector_primitive_cmple_int64l8_macro(vec1,vec2,results_bitmap)
#define vector_primitive_cmple_uint64l8(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint64l8_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_1024BIT_INSTRUCTIONS__

#	define vector_primitive_cmple_int8l128_macro(vec1,vec2,results_bitmap)																\
		vector_primitive_cmple_int8l64((vector_typename(int8,64)*)(vec1),(vector_typename(int8,64)*)(vec2),					\
			(uint64_t*)(results_bitmap));																													\
		vector_primitive_cmple_int8l64(((vector_typename(int8,64)*)(vec1)) + 1,((vector_typename(int8,64)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint8l128_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_uint8l64((vector_typename(uint8,64)*)(vec1),(vector_typename(uint8,64)*)(vec2),					\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint8l64(((vector_typename(uint8,64)*)(vec1)) + 1,((vector_typename(uint8,64)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int16l64_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int16l32((vector_typename(int16,32)*)(vec1),(vector_typename(int16,32)*)(vec2),					\
			(uint32_t*)(results_bitmap));																													\
		vector_primitive_cmple_int16l32(((vector_typename(int16,32)*)(vec1)) + 1,((vector_typename(int16,32)*)(vec2)) + 1,	\
			((uint32_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint16l64_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint16l32((vector_typename(uint16,32)*)(vec1),(vector_typename(uint16,32)*)(vec2),					\
			(uint32_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint16l32(((vector_typename(uint16,32)*)(vec1)) + 1,((vector_typename(uint16,32)*)(vec2)) + 1,	\
			((uint32_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int32l32_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int32l16((vector_typename(int32,16)*)(vec1),(vector_typename(int32,16)*)(vec2),					\
			(uint16_t*)(results_bitmap));																													\
		vector_primitive_cmple_int32l16(((vector_typename(int32,16)*)(vec1)) + 1,((vector_typename(int32,16)*)(vec2)) + 1,	\
			((uint16_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint32l32_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint32l16((vector_typename(uint32,16)*)(vec1),(vector_typename(uint32,16)*)(vec2),					\
			(uint16_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint32l16(((vector_typename(uint32,16)*)(vec1)) + 1,((vector_typename(uint32,16)*)(vec2)) + 1,	\
			((uint16_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int64l16_macro(vec1,vec2,results_bitmap)																\
		vector_primitive_cmple_int64l8((vector_typename(int64,8)*)(vec1),(vector_typename(int64,8)*)(vec2),					\
			(uint8_t*)(results_bitmap));																												\
		vector_primitive_cmple_int64l8(((vector_typename(int64,8)*)(vec1)) + 1,((vector_typename(int64,8)*)(vec2)) + 1,	\
			((uint8_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint64l16_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_uint64l8((vector_typename(uint64,8)*)(vec1),(vector_typename(uint64,8)*)(vec2),					\
			(uint8_t*)(results_bitmap));																													\
		vector_primitive_cmple_uint64l8(((vector_typename(uint64,8)*)(vec1)) + 1,((vector_typename(uint64,8)*)(vec2)) + 1,	\
			((uint8_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int8l128(vec1,vec2,results_bitmap)	vector_primitive_cmple_int8l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint8l128(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint8l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int16l64(vec1,vec2,results_bitmap)	vector_primitive_cmple_int16l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint16l64(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint16l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int32l32(vec1,vec2,results_bitmap)	vector_primitive_cmple_int32l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint32l32(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint32l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int64l16(vec1,vec2,results_bitmap)	vector_primitive_cmple_int64l16_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint64l16(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint64l16_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_2048BIT_INSTRUCTIONS__

#	define vector_primitive_cmple_int8l256_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int8l128((vector_typename(int8,128)*)(vec1),(vector_typename(int8,128)*)(vec2),					\
			(uint64_t*)(results_bitmap));																													\
		vector_primitive_cmple_int8l128(((vector_typename(int8,128)*)(vec1)) + 1,((vector_typename(int8,128)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 2)

#	define vector_primitive_cmple_uint8l256_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint8l128((vector_typename(uint8,128)*)(vec1),(vector_typename(uint8,128)*)(vec2),					\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint8l128(((vector_typename(uint8,128)*)(vec1)) + 1,((vector_typename(uint8,128)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 2)

#	define vector_primitive_cmple_int16l128_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int16l64((vector_typename(int16,64)*)(vec1),(vector_typename(int16,64)*)(vec2),					\
			(uint64_t*)(results_bitmap));																													\
		vector_primitive_cmple_int16l64(((vector_typename(int16,64)*)(vec1)) + 1,((vector_typename(int16,64)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint16l128_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_uint16l64((vector_typename(uint16,64)*)(vec1),(vector_typename(uint16,64)*)(vec2),					\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint16l64(((vector_typename(uint16,64)*)(vec1)) + 1,((vector_typename(uint16,64)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int32l64_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int32l32((vector_typename(int32,32)*)(vec1),(vector_typename(int32,32)*)(vec2),					\
			(uint32_t*)(results_bitmap));																													\
		vector_primitive_cmple_int32l32(((vector_typename(int32,32)*)(vec1)) + 1,((vector_typename(int32,32)*)(vec2)) + 1,	\
			((uint32_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint32l64_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint32l32((vector_typename(uint32,32)*)(vec1),(vector_typename(uint32,32)*)(vec2),					\
			(uint32_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint32l32(((vector_typename(uint32,32)*)(vec1)) + 1,((vector_typename(uint32,32)*)(vec2)) + 1,	\
			((uint32_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int64l32_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int64l16((vector_typename(int64,16)*)(vec1),(vector_typename(int64,16)*)(vec2),					\
			(uint16_t*)(results_bitmap));																													\
		vector_primitive_cmple_int64l16(((vector_typename(int64,16)*)(vec1)) + 1,((vector_typename(int64,16)*)(vec2)) + 1,	\
			((uint16_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint64l32_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint64l16((vector_typename(uint64,16)*)(vec1),(vector_typename(uint64,16)*)(vec2),					\
			(uint16_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint64l16(((vector_typename(uint64,16)*)(vec1)) + 1,((vector_typename(uint64,16)*)(vec2)) + 1,	\
			((uint16_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int8l256(vec1,vec2,results_bitmap)		vector_primitive_cmple_int8l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint8l256(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint8l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int16l128(vec1,vec2,results_bitmap)		vector_primitive_cmple_int16l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint16l128(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint16l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int32l64(vec1,vec2,results_bitmap)		vector_primitive_cmple_int32l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint32l64(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint32l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int64l32(vec1,vec2,results_bitmap)		vector_primitive_cmple_int64l32_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint64l32(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint64l32_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_CMPLE_4096BIT_INSTRUCTIONS__

#	define vector_primitive_cmple_int8l512_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int8l256((vector_typename(int8,256)*)(vec1),(vector_typename(int8,256)*)(vec2),					\
			(uint64_t*)(results_bitmap));																													\
		vector_primitive_cmple_int8l256(((vector_typename(int8,256)*)(vec1)) + 1,((vector_typename(int8,256)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 4)

#	define vector_primitive_cmple_uint8l512_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint8l256((vector_typename(uint8,256)*)(vec1),(vector_typename(uint8,256)*)(vec2),					\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint8l256(((vector_typename(uint8,256)*)(vec1)) + 1,((vector_typename(uint8,256)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 4)

#	define vector_primitive_cmple_int16l256_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_int16l128((vector_typename(int16,128)*)(vec1),(vector_typename(int16,128)*)(vec2),					\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmple_int16l128(((vector_typename(int16,128)*)(vec1)) + 1,((vector_typename(int16,128)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 2)

#	define vector_primitive_cmple_uint16l256_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint16l128((vector_typename(uint16,128)*)(vec1),(vector_typename(uint16,128)*)(vec2),					\
			(uint64_t*)(results_bitmap));																															\
		vector_primitive_cmple_uint16l128(((vector_typename(uint16,128)*)(vec1)) + 1,((vector_typename(uint16,128)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 2)

#	define vector_primitive_cmple_int32l128_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int32l64((vector_typename(int32,64)*)(vec1),(vector_typename(int32,64)*)(vec2),					\
			(uint64_t*)(results_bitmap));																													\
		vector_primitive_cmple_int32l64(((vector_typename(int32,64)*)(vec1)) + 1,((vector_typename(int32,64)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint32l128_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_uint32l64((vector_typename(uint32,64)*)(vec1),(vector_typename(uint32,64)*)(vec2),					\
			(uint64_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint32l64(((vector_typename(uint32,64)*)(vec1)) + 1,((vector_typename(uint32,64)*)(vec2)) + 1,	\
			((uint64_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int64l64_macro(vec1,vec2,results_bitmap)																	\
		vector_primitive_cmple_int64l32((vector_typename(int64,32)*)(vec1),(vector_typename(int64,32)*)(vec2),					\
			(uint32_t*)(results_bitmap));																													\
		vector_primitive_cmple_int64l32(((vector_typename(int64,32)*)(vec1)) + 1,((vector_typename(int64,32)*)(vec2)) + 1,	\
			((uint32_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_uint64l64_macro(vec1,vec2,results_bitmap)																		\
		vector_primitive_cmple_uint64l32((vector_typename(uint64,32)*)(vec1),(vector_typename(uint64,32)*)(vec2),					\
			(uint32_t*)(results_bitmap));																														\
		vector_primitive_cmple_uint64l32(((vector_typename(uint64,32)*)(vec1)) + 1,((vector_typename(uint64,32)*)(vec2)) + 1,	\
			((uint32_t*)(results_bitmap)) + 1)

#	define vector_primitive_cmple_int8l512(vec1,vec2,results_bitmap)		vector_primitive_cmple_int8l512_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint8l512(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint8l512_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int16l256(vec1,vec2,results_bitmap)		vector_primitive_cmple_int16l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint16l256(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint16l256_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int32l128(vec1,vec2,results_bitmap)		vector_primitive_cmple_int32l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint32l128(vec1,vec2,results_bitmap)	vector_primitive_cmple_uint32l128_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_int64l64(vec1,vec2,results_bitmap)		vector_primitive_cmple_int64l64_macro(vec1,vec2,results_bitmap)
#	define vector_primitive_cmple_uint64l64(vec1,vec2,results_bitmap)		vector_primitive_cmple_uint64l64_macro(vec1,vec2,results_bitmap)

#endif /* !__ARCH_HAS_VECTORIZED_CMPLE_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_CMPLE_H__ */
