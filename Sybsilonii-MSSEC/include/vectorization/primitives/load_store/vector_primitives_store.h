
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_store.h                                                       **
 **  Description: Vector store (mem_addr,vector) primitives.                                      **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_STORE_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_STORE_H__ __FILE__

#include <types.h>
#include <vectorization/vector_utility_macros.h>
#include <architecture/primitives.h>
#include <string.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_VECTORIZED_STORE_64BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l2(a,b)		__arch_vector_primitive_name(vector_primitive_store,int8,2) (a,b)
#	define vector_primitive_store_int16l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,int16,2) (a,b)
#	define vector_primitive_store_int32l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,int32,2) (a,b)
#	define vector_primitive_store_int8l4(a,b)		__arch_vector_primitive_name(vector_primitive_store,int8,4) (a,b)
#	define vector_primitive_store_int16l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,int16,4) (a,b)
#	define vector_primitive_store_int8l8(a,b)		__arch_vector_primitive_name(vector_primitive_store,int8,8) (a,b)
#	define vector_primitive_store_uint8l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,2) (a,b)
#	define vector_primitive_store_uint16l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,2) (a,b)
#	define vector_primitive_store_uint32l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint32,2) (a,b)
#	define vector_primitive_store_uint8l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,4) (a,b)
#	define vector_primitive_store_uint16l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,4) (a,b)
#	define vector_primitive_store_uint8l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_64BIT_INTRINSICS__)
#	define vector_primitive_store_int8l2(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int8,2) (a,b)
#	define vector_primitive_store_int16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int16,2) (a,b)
#	define vector_primitive_store_int32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int32,2) (a,b)
#	define vector_primitive_store_int8l4(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int8,4) (a,b)
#	define vector_primitive_store_int16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int16,4) (a,b)
#	define vector_primitive_store_int8l8(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int8,8) (a,b)
#	define vector_primitive_store_uint8l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,2) (a,b)
#	define vector_primitive_store_uint16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,2) (a,b)
#	define vector_primitive_store_uint32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint32,2) (a,b)
#	define vector_primitive_store_uint8l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,4) (a,b)
#	define vector_primitive_store_uint16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,4) (a,b)
#	define vector_primitive_store_uint8l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_128BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,int8,16) (a,b)
#	define vector_primitive_store_int16l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,int16,8) (a,b)
#	define vector_primitive_store_int32l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,int32,4) (a,b)
#	define vector_primitive_store_int64l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,int64,2) (a,b)
#	define vector_primitive_store_uint8l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,16) (a,b)
#	define vector_primitive_store_uint16l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,8) (a,b)
#	define vector_primitive_store_uint32l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint32,4) (a,b)
#	define vector_primitive_store_uint64l2(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_128BIT_INTRINSICS__)
#	define vector_primitive_store_int8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int8,16) (a,b)
#	define vector_primitive_store_int16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int16,8) (a,b)
#	define vector_primitive_store_int32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int32,4) (a,b)
#	define vector_primitive_store_int64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int64,2) (a,b)
#	define vector_primitive_store_uint8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,16) (a,b)
#	define vector_primitive_store_uint16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,8) (a,b)
#	define vector_primitive_store_uint32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint32,4) (a,b)
#	define vector_primitive_store_uint64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l32(a,b)	__arch_vector_primitive_name(vector_primitive_store,int8,32) (a,b)
#	define vector_primitive_store_int16l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,int16,16) (a,b)
#	define vector_primitive_store_int32l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,int32,8) (a,b)
#	define vector_primitive_store_int64l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,int64,4) (a,b)
#	define vector_primitive_store_uint8l32(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,32) (a,b)
#	define vector_primitive_store_uint16l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,16) (a,b)
#	define vector_primitive_store_uint32l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint32,8) (a,b)
#	define vector_primitive_store_uint64l4(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_256BIT_INTRINSICS__)
#	define vector_primitive_store_int8l32(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int8,32) (a,b)
#	define vector_primitive_store_int16l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int16,16) (a,b)
#	define vector_primitive_store_int32l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int32,8) (a,b)
#	define vector_primitive_store_int64l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int64,4) (a,b)
#	define vector_primitive_store_uint8l32(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,32) (a,b)
#	define vector_primitive_store_uint16l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,16) (a,b)
#	define vector_primitive_store_uint32l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint32,8) (a,b)
#	define vector_primitive_store_uint64l4(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_512BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l64(a,b)	__arch_vector_primitive_name(vector_primitive_store,int8,64) (a,b)
#	define vector_primitive_store_int16l32(a,b)	__arch_vector_primitive_name(vector_primitive_store,int16,32) (a,b)
#	define vector_primitive_store_int32l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,int32,16) (a,b)
#	define vector_primitive_store_int64l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,int64,8) (a,b)
#	define vector_primitive_store_uint8l64(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,64) (a,b)
#	define vector_primitive_store_uint16l32(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,32) (a,b)
#	define vector_primitive_store_uint32l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint32,16) (a,b)
#	define vector_primitive_store_uint64l8(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_512BIT_INTRINSICS__)
#	define vector_primitive_store_int8l64(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int8,64) (a,b)
#	define vector_primitive_store_int16l32(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int16,32) (a,b)
#	define vector_primitive_store_int32l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int32,16) (a,b)
#	define vector_primitive_store_int64l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int64,8) (a,b)
#	define vector_primitive_store_uint8l64(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,64) (a,b)
#	define vector_primitive_store_uint16l32(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,32) (a,b)
#	define vector_primitive_store_uint32l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint32,16) (a,b)
#	define vector_primitive_store_uint64l8(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_512BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_1024BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l128(a,b)	__arch_vector_primitive_name(vector_primitive_store,int8,128) (a,b)
#	define vector_primitive_store_int16l64(a,b)	__arch_vector_primitive_name(vector_primitive_store,int16,64) (a,b)
#	define vector_primitive_store_int32l32(a,b)	__arch_vector_primitive_name(vector_primitive_store,int32,32) (a,b)
#	define vector_primitive_store_int64l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,int64,16) (a,b)
#	define vector_primitive_store_uint8l128(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint8,128) (a,b)
#	define vector_primitive_store_uint16l64(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,64) (a,b)
#	define vector_primitive_store_uint32l32(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint32,32) (a,b)
#	define vector_primitive_store_uint64l16(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_1024BIT_INTRINSICS__)
#	define vector_primitive_store_int8l128(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int8,128) (a,b)
#	define vector_primitive_store_int16l64(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int16,64) (a,b)
#	define vector_primitive_store_int32l32(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int32,32) (a,b)
#	define vector_primitive_store_int64l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,int64,16) (a,b)
#	define vector_primitive_store_uint8l128(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint8,128) (a,b)
#	define vector_primitive_store_uint16l64(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,64) (a,b)
#	define vector_primitive_store_uint32l32(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint32,32) (a,b)
#	define vector_primitive_store_uint64l16(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_1024BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_2048BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l256(a,b)		__arch_vector_primitive_name(vector_primitive_store,int8,256) (a,b)
#	define vector_primitive_store_int16l128(a,b)		__arch_vector_primitive_name(vector_primitive_store,int16,128) (a,b)
#	define vector_primitive_store_int32l64(a,b)		__arch_vector_primitive_name(vector_primitive_store,int32,64) (a,b)
#	define vector_primitive_store_int64l32(a,b)		__arch_vector_primitive_name(vector_primitive_store,int64,32) (a,b)
#	define vector_primitive_store_uint8l256(a,b)		__arch_vector_primitive_name(vector_primitive_store,uint8,256) (a,b)
#	define vector_primitive_store_uint16l128(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,128) (a,b)
#	define vector_primitive_store_uint32l64(a,b)		__arch_vector_primitive_name(vector_primitive_store,uint32,64) (a,b)
#	define vector_primitive_store_uint64l32(a,b)		__arch_vector_primitive_name(vector_primitive_store,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_2048BIT_INTRINSICS__)
#	define vector_primitive_store_int8l256(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int8,256) (a,b)
#	define vector_primitive_store_int16l128(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int16,128) (a,b)
#	define vector_primitive_store_int32l64(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int32,64) (a,b)
#	define vector_primitive_store_int64l32(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int64,32) (a,b)
#	define vector_primitive_store_uint8l256(a,b)		__compiler_vector_primitive_name(vector_primitive_store,uint8,256) (a,b)
#	define vector_primitive_store_uint16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,128) (a,b)
#	define vector_primitive_store_uint32l64(a,b)		__compiler_vector_primitive_name(vector_primitive_store,uint32,64) (a,b)
#	define vector_primitive_store_uint64l32(a,b)		__compiler_vector_primitive_name(vector_primitive_store,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_2048BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_4096BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l512(a,b)		__arch_vector_primitive_name(vector_primitive_store,int8,512) (a,b)
#	define vector_primitive_store_int16l256(a,b)		__arch_vector_primitive_name(vector_primitive_store,int16,256) (a,b)
#	define vector_primitive_store_int32l128(a,b)		__arch_vector_primitive_name(vector_primitive_store,int32,128) (a,b)
#	define vector_primitive_store_int64l64(a,b)		__arch_vector_primitive_name(vector_primitive_store,int64,64) (a,b)
#	define vector_primitive_store_uint8l512(a,b)		__arch_vector_primitive_name(vector_primitive_store,uint8,512) (a,b)
#	define vector_primitive_store_uint16l256(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint16,256) (a,b)
#	define vector_primitive_store_uint32l128(a,b)	__arch_vector_primitive_name(vector_primitive_store,uint32,128) (a,b)
#	define vector_primitive_store_uint64l64(a,b)		__arch_vector_primitive_name(vector_primitive_store,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_STORE_4096BIT_INTRINSICS__)
#	define vector_primitive_store_int8l512(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int8,512) (a,b)
#	define vector_primitive_store_int16l256(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int16,256) (a,b)
#	define vector_primitive_store_int32l128(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int32,128) (a,b)
#	define vector_primitive_store_int64l64(a,b)		__compiler_vector_primitive_name(vector_primitive_store,int64,64) (a,b)
#	define vector_primitive_store_uint8l512(a,b)		__compiler_vector_primitive_name(vector_primitive_store,uint8,512) (a,b)
#	define vector_primitive_store_uint16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint16,256) (a,b)
#	define vector_primitive_store_uint32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_store,uint32,128) (a,b)
#	define vector_primitive_store_uint64l64(a,b)		__compiler_vector_primitive_name(vector_primitive_store,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_STORE_4096BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_STORE_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_store_generic(mem_addr,vector)		\
	memmove((mem_addr), (vector), sizeof(*(vector)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_64BIT_INSTRUCTIONS__
#	define vector_primitive_store_int8l2(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int8l4(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int8l8(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#endif /* !__ARCH_HAS_VECTORIZED_STORE_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_128BIT_INSTRUCTIONS__

#	define vector_primitive_store_int8l16_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int8l8(mem_addr,(vector_typename(int8,8)*)(vector));							\
		vector_primitive_store_int8l8(((char*)(mem_addr) + sizeof(vector_typename(int8,8))),(((vector_typename(int8,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint8l16_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint8l8(mem_addr,(vector_typename(uint8,8)*)(vector));						\
		vector_primitive_store_uint8l8(((char*)(mem_addr) + sizeof(vector_typename(uint8,8))),(((vector_typename(uint8,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int16l8_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int16l4(mem_addr,(vector_typename(int16,4)*)(vector));						\
		vector_primitive_store_int16l4(((char*)(mem_addr) + sizeof(vector_typename(int16,4))),(((vector_typename(int16,4)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint16l8_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint16l4(mem_addr,(vector_typename(uint16,4)*)(vector));					\
		vector_primitive_store_uint16l4(((char*)(mem_addr) + sizeof(vector_typename(uint16,4))),(((vector_typename(uint16,4)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int32l4_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int32l2(mem_addr,(vector_typename(int32,2)*)(vector));						\
		vector_primitive_store_int32l2(((char*)(mem_addr) + sizeof(vector_typename(int32,2))),(((vector_typename(int32,2)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint32l4_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint32l2(mem_addr,(vector_typename(uint32,2)*)(vector));					\
		vector_primitive_store_uint32l2(((char*)(mem_addr) + sizeof(vector_typename(uint32,2))),(((vector_typename(uint32,2)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int64l2_macro(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l2_macro(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)

#	define vector_primitive_store_int8l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int64l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l2(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)

#endif /* !__ARCH_HAS_VECTORIZED_STORE_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTIONS__

#	define vector_primitive_store_int8l32_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int8l16(mem_addr,(vector_typename(int8,16)*)(vector));						\
		vector_primitive_store_int8l16(((char*)(mem_addr) + sizeof(vector_typename(int8,16))),(((vector_typename(int8,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint8l32_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint8l16(mem_addr,(vector_typename(uint8,16)*)(vector));					\
		vector_primitive_store_uint8l16(((char*)(mem_addr) + sizeof(vector_typename(uint8,16))),(((vector_typename(uint8,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int16l16_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int16l8(mem_addr,(vector_typename(int16,8)*)(vector));						\
		vector_primitive_store_int16l8(((char*)(mem_addr) + sizeof(vector_typename(int16,8))),(((vector_typename(int16,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint16l16_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint16l8(mem_addr,(vector_typename(uint16,8)*)(vector));					\
		vector_primitive_store_uint16l8(((char*)(mem_addr) + sizeof(vector_typename(uint16,8))),(((vector_typename(uint16,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int32l8_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int32l4(mem_addr,(vector_typename(int32,4)*)(vector));						\
		vector_primitive_store_int32l4(((char*)(mem_addr) + sizeof(vector_typename(int32,4))),(((vector_typename(int32,4)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint32l8_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint32l4(mem_addr,(vector_typename(uint32,4)*)(vector));					\
		vector_primitive_store_uint32l4(((char*)(mem_addr) + sizeof(vector_typename(uint32,4))),(((vector_typename(uint32,4)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int64l4_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_int64l2(mem_addr,(vector_typename(int64,2)*)(vector));						\
		vector_primitive_store_int64l2(((char*)(mem_addr) + sizeof(vector_typename(int64,2))),(((vector_typename(int64,2)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint64l4_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint64l2(mem_addr,(vector_typename(uint64,2)*)(vector));					\
		vector_primitive_store_uint64l2(((char*)(mem_addr) + sizeof(vector_typename(uint64,2))),(((vector_typename(uint64,2)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int8l32(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l32(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int64l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l4(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)

#endif /* !__ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_512BIT_INSTRUCTIONS__

#	define vector_primitive_store_int8l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int8l32(mem_addr,(vector_typename(int8,32)*)(vector));							\
		vector_primitive_store_int8l32(((char*)(mem_addr) + sizeof(vector_typename(int8,32))),(((vector_typename(int8,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint8l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint8l32(mem_addr,(vector_typename(uint8,32)*)(vector));						\
		vector_primitive_store_uint8l32(((char*)(mem_addr) + sizeof(vector_typename(uint8,32))),(((vector_typename(uint8,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int16l32_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int16l16(mem_addr,(vector_typename(int16,16)*)(vector));						\
		vector_primitive_store_int16l16(((char*)(mem_addr) + sizeof(vector_typename(int16,16))),(((vector_typename(int16,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint16l32_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint16l16(mem_addr,(vector_typename(uint16,16)*)(vector));					\
		vector_primitive_store_uint16l16(((char*)(mem_addr) + sizeof(vector_typename(uint16,16))),(((vector_typename(uint16,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int32l16_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int32l8(mem_addr,(vector_typename(int32,8)*)(vector));							\
		vector_primitive_store_int32l8(((char*)(mem_addr) + sizeof(vector_typename(int32,8))),(((vector_typename(int32,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint32l16_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint32l8(mem_addr,(vector_typename(uint32,8)*)(vector));						\
		vector_primitive_store_uint32l8(((char*)(mem_addr) + sizeof(vector_typename(uint32,8))),(((vector_typename(uint32,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int64l8_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int64l4(mem_addr,(vector_typename(int64,4)*)(vector));							\
		vector_primitive_store_int64l4(((char*)(mem_addr) + sizeof(vector_typename(int64,4))),(((vector_typename(int64,4)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint64l8_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint64l4(mem_addr,(vector_typename(uint64,4)*)(vector));						\
		vector_primitive_store_uint64l4(((char*)(mem_addr) + sizeof(vector_typename(uint64,4))),(((vector_typename(uint64,4)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int8l64(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l64(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l32(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l32(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int64l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l8(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)

#endif /* !__ARCH_HAS_VECTORIZED_STORE_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_1024BIT_INSTRUCTIONS__

#	define vector_primitive_store_int8l128_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int8l64(mem_addr,(vector_typename(int8,64)*)(vector));							\
		vector_primitive_store_int8l64(((char*)(mem_addr) + sizeof(vector_typename(int8,64))),(((vector_typename(int8,64)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint8l128_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint8l64(mem_addr,(vector_typename(uint8,64)*)(vector));						\
		vector_primitive_store_uint8l64(((char*)(mem_addr) + sizeof(vector_typename(uint8,64))),(((vector_typename(uint8,64)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int16l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int16l32(mem_addr,(vector_typename(int16,32)*)(vector));						\
		vector_primitive_store_int16l32(((char*)(mem_addr) + sizeof(vector_typename(int16,32))),(((vector_typename(int16,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint16l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint16l32(mem_addr,(vector_typename(uint16,32)*)(vector));					\
		vector_primitive_store_uint16l32(((char*)(mem_addr) + sizeof(vector_typename(uint16,32))),(((vector_typename(uint16,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int32l32_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int32l16(mem_addr,(vector_typename(int32,16)*)(vector));						\
		vector_primitive_store_int32l16(((char*)(mem_addr) + sizeof(vector_typename(int32,16))),(((vector_typename(int32,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint32l32_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint32l16(mem_addr,(vector_typename(uint32,16)*)(vector));					\
		vector_primitive_store_uint32l16(((char*)(mem_addr) + sizeof(vector_typename(uint32,16))),(((vector_typename(uint32,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int64l16_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int64l8(mem_addr,(vector_typename(int64,8)*)(vector));							\
		vector_primitive_store_int64l8(((char*)(mem_addr) + sizeof(vector_typename(int64,8))),(((vector_typename(int64,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint64l16_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint64l8(mem_addr,(vector_typename(uint64,8)*)(vector));						\
		vector_primitive_store_uint64l8(((char*)(mem_addr) + sizeof(vector_typename(uint64,8))),(((vector_typename(uint64,8)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int8l128(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l128(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l64(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l64(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l32(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l32(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int64l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l16(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)

#endif /* !__ARCH_HAS_VECTORIZED_STORE_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_2048BIT_INSTRUCTIONS__

#	define vector_primitive_store_int8l256_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int8l128(mem_addr,(vector_typename(int8,128)*)(vector));						\
		vector_primitive_store_int8l128(((char*)(mem_addr) + sizeof(vector_typename(int8,128))),(((vector_typename(int8,128)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint8l256_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint8l128(mem_addr,(vector_typename(uint8,128)*)(vector));					\
		vector_primitive_store_uint8l128(((char*)(mem_addr) + sizeof(vector_typename(uint8,128))),(((vector_typename(uint8,128)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int16l128_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int16l64(mem_addr,(vector_typename(int16,64)*)(vector));						\
		vector_primitive_store_int16l64(((char*)(mem_addr) + sizeof(vector_typename(int16,64))),(((vector_typename(int16,64)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint16l128_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint16l64(mem_addr,(vector_typename(uint16,64)*)(vector));					\
		vector_primitive_store_uint16l64(((char*)(mem_addr) + sizeof(vector_typename(uint16,64))),(((vector_typename(uint16,64)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int32l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int32l32(mem_addr,(vector_typename(int32,32)*)(vector));						\
		vector_primitive_store_int32l32(((char*)(mem_addr) + sizeof(vector_typename(int32,32))),(((vector_typename(int32,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint32l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint32l32(mem_addr,(vector_typename(uint32,32)*)(vector));					\
		vector_primitive_store_uint32l32(((char*)(mem_addr) + sizeof(vector_typename(uint32,32))),(((vector_typename(uint32,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int64l32_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int64l16(mem_addr,(vector_typename(int64,16)*)(vector));						\
		vector_primitive_store_int64l16(((char*)(mem_addr) + sizeof(vector_typename(int64,16))),(((vector_typename(int64,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint64l32_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint64l16(mem_addr,(vector_typename(uint64,16)*)(vector));					\
		vector_primitive_store_uint64l16(((char*)(mem_addr) + sizeof(vector_typename(uint64,16))),(((vector_typename(uint64,16)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int8l256(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l256(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l128(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l128(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l64(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l64(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int64l32(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l32(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)

#endif /* !__ARCH_HAS_VECTORIZED_STORE_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_STORE_4096BIT_INSTRUCTIONS__

#	define vector_primitive_store_int8l512_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int8l256(mem_addr,(vector_typename(int8,256)*)(vector));						\
		vector_primitive_store_int8l256(((char*)(mem_addr) + sizeof(vector_typename(int8,256))),(((vector_typename(int8,256)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint8l512_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint8l256(mem_addr,(vector_typename(uint8,256)*)(vector));					\
		vector_primitive_store_uint8l256(((char*)(mem_addr) + sizeof(vector_typename(uint8,256))),(((vector_typename(uint8,256)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int16l256_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int16l128(mem_addr,(vector_typename(int16,128)*)(vector));					\
		vector_primitive_store_int16l128(((char*)(mem_addr) + sizeof(vector_typename(int16,128))),(((vector_typename(int16,128)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint16l256_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint16l128(mem_addr,(vector_typename(uint16,128)*)(vector));				\
		vector_primitive_store_uint16l128(((char*)(mem_addr) + sizeof(vector_typename(uint16,128))),(((vector_typename(uint16,128)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int32l128_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int32l64(mem_addr,(vector_typename(int32,64)*)(vector));						\
		vector_primitive_store_int32l64(((char*)(mem_addr) + sizeof(vector_typename(int32,64))),(((vector_typename(int32,64)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint32l128_macro(mem_addr,vector)																					\
	{																																									\
		vector_primitive_store_uint32l64(mem_addr,(vector_typename(uint32,64)*)(vector));					\
		vector_primitive_store_uint32l64(((char*)(mem_addr) + sizeof(vector_typename(uint32,64))),(((vector_typename(uint32,64)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int64l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_int64l32(mem_addr,(vector_typename(int64,32)*)(vector));						\
		vector_primitive_store_int64l32(((char*)(mem_addr) + sizeof(vector_typename(int64,32))),(((vector_typename(int64,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_uint64l64_macro(mem_addr,vector)																						\
	{																																									\
		vector_primitive_store_uint64l32(mem_addr,(vector_typename(uint64,32)*)(vector));					\
		vector_primitive_store_uint64l32(((char*)(mem_addr) + sizeof(vector_typename(uint64,32))),(((vector_typename(uint64,32)*)(vector)) + 1));	\
	}

#	define vector_primitive_store_int8l512(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint8l512(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int16l256(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint16l256(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int32l128(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint32l128(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_int64l64(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)
#	define vector_primitive_store_uint64l64(mem_addr,vector)		vector_primitive_store_generic(mem_addr,vector)

#endif /* !__ARCH_HAS_VECTORIZED_STORE_4096BIT_INSTRUCTIONS__ */

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define storevs8l2	vector_primitive_store_int8l2
#define storevs16l2	vector_primitive_store_int16l2
#define storevs32l2	vector_primitive_store_int32l2
#define storevs8l4	vector_primitive_store_int8l4
#define storevs16l4	vector_primitive_store_int16l4
#define storevs8l8	vector_primitive_store_int8l8
#define storevu8l2	vector_primitive_store_uint8l2
#define storevu16l2	vector_primitive_store_uint16l2
#define storevu32l2	vector_primitive_store_uint32l2
#define storevu8l4	vector_primitive_store_uint8l4
#define storevu16l4	vector_primitive_store_uint16l4
#define storevu8l8	vector_primitive_store_uint8l8

#define storevs8l16	vector_primitive_store_int8l16
#define storevs16l8	vector_primitive_store_int16l8
#define storevs32l4	vector_primitive_store_int32l4
#define storevs64l2	vector_primitive_store_int64l2
#define storevu8l16	vector_primitive_store_uint8l16
#define storevu16l8	vector_primitive_store_uint16l8
#define storevu32l4	vector_primitive_store_uint32l4
#define storevu64l2	vector_primitive_store_uint64l2

#define storevs8l32	vector_primitive_store_int8l32
#define storevu8l32	vector_primitive_store_uint8l32
#define storevs16l16	vector_primitive_store_int16l16
#define storevu16l16	vector_primitive_store_uint16l16
#define storevs32l8	vector_primitive_store_int32l8
#define storevu32l8	vector_primitive_store_uint32l8
#define storevs64l4	vector_primitive_store_int64l4
#define storevu64l4	vector_primitive_store_uint64l4

#define storevs8l64	vector_primitive_store_int8l64
#define storevu8l64	vector_primitive_store_uint8l64
#define storevs16l32	vector_primitive_store_int16l32
#define storevu16l32	vector_primitive_store_uint16l32
#define storevs32l16	vector_primitive_store_int32l16
#define storevu32l16	vector_primitive_store_uint32l16
#define storevs64l8	vector_primitive_store_int64l8
#define storevu64l8	vector_primitive_store_uint64l8

#define storevs8l128	vector_primitive_store_int8l128
#define storevu8l128	vector_primitive_store_uint8l128
#define storevs16l64	vector_primitive_store_int16l64
#define storevu16l64	vector_primitive_store_uint16l64

#if SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 64
#	define storevs		vector_primitive_store_int32l2
#	define storevu		vector_primitive_store_uint32l2
#elif SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 128
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define storevs	vector_primitive_store_int64l2
#		define storevu	vector_primitive_store_uint64l2
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define storevs	vector_primitive_store_int32l4
#		define storevu	vector_primitive_store_uint32l4
#	endif
#elif SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 256
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define storevs	vector_primitive_store_int64l4
#		define storevu	vector_primitive_store_uint64l4
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define storevs	vector_primitive_store_int32l8
#		define storevu	vector_primitive_store_uint32l8
#	endif
#elif SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 512
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define storevs	vector_primitive_store_int64l8
#		define storevu	vector_primitive_store_uint64l8
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define storevs	vector_primitive_store_int32l16
#		define storevu	vector_primitive_store_uint32l16
#	endif
#elif SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 1024
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define storevs	vector_primitive_store_int64l16
#		define storevu	vector_primitive_store_uint64l16
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define storevs	vector_primitive_store_int32l32
#		define storevu	vector_primitive_store_uint32l32
#	endif
#elif SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 2048
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define storevs	vector_primitive_store_int64l32
#		define storevu	vector_primitive_store_uint64l32
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define storevs	vector_primitive_store_int32l64
#		define storevu	vector_primitive_store_uint32l64
#	endif
#elif SYSTEM_VECTORIZED_STORE_PRIMITIVE_WIDTH == 4096
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define storevs	vector_primitive_store_int64l64
#		define storevu	vector_primitive_store_uint64l64
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define storevs	vector_primitive_store_int32l128
#		define storevu	vector_primitive_store_uint32l128
#	endif
#else
#	define storevs(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#	define storevu(mem_addr,vector)	vector_primitive_store_generic(mem_addr,vector)
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_STORE_H__ */
