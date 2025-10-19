
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_load.h                                                        **
 **  Description: Vector load (vector,mem_addr) primitives.                                       **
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

#if !defined ( __SYBSILONII_VECTOR_PRIMITIVES_LOAD_H__ )
#define __SYBSILONII_VECTOR_PRIMITIVES_LOAD_H__ __FILE__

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

#ifdef __ARCH_HAS_VECTORIZED_LOAD_64BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l2(a,b)		__arch_vector_primitive_name(vector_primitive_load,int8,2) (a,b)
#	define vector_primitive_load_int16l2(a,b)		__arch_vector_primitive_name(vector_primitive_load,int16,2) (a,b)
#	define vector_primitive_load_int32l2(a,b)		__arch_vector_primitive_name(vector_primitive_load,int32,2) (a,b)
#	define vector_primitive_load_int8l4(a,b)		__arch_vector_primitive_name(vector_primitive_load,int8,4) (a,b)
#	define vector_primitive_load_int16l4(a,b)		__arch_vector_primitive_name(vector_primitive_load,int16,4) (a,b)
#	define vector_primitive_load_int8l8(a,b)		__arch_vector_primitive_name(vector_primitive_load,int8,8) (a,b)
#	define vector_primitive_load_uint8l2(a,b)		__arch_vector_primitive_name(vector_primitive_load,uint8,2) (a,b)
#	define vector_primitive_load_uint16l2(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,2) (a,b)
#	define vector_primitive_load_uint32l2(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,2) (a,b)
#	define vector_primitive_load_uint8l4(a,b)		__arch_vector_primitive_name(vector_primitive_load,uint8,4) (a,b)
#	define vector_primitive_load_uint16l4(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,4) (a,b)
#	define vector_primitive_load_uint8l8(a,b)		__arch_vector_primitive_name(vector_primitive_load,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_64BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_64BIT_INTRINSICS__)
#	define vector_primitive_load_int8l2(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int8,2) (a,b)
#	define vector_primitive_load_int16l2(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int16,2) (a,b)
#	define vector_primitive_load_int32l2(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int32,2) (a,b)
#	define vector_primitive_load_int8l4(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int8,4) (a,b)
#	define vector_primitive_load_int16l4(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int16,4) (a,b)
#	define vector_primitive_load_int8l8(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int8,8) (a,b)
#	define vector_primitive_load_uint8l2(a,b)		__compiler_vector_primitive_name(vector_primitive_load,uint8,2) (a,b)
#	define vector_primitive_load_uint16l2(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,2) (a,b)
#	define vector_primitive_load_uint32l2(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,2) (a,b)
#	define vector_primitive_load_uint8l4(a,b)		__compiler_vector_primitive_name(vector_primitive_load,uint8,4) (a,b)
#	define vector_primitive_load_uint16l4(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,4) (a,b)
#	define vector_primitive_load_uint8l8(a,b)		__compiler_vector_primitive_name(vector_primitive_load,uint8,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_64BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_64BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_LOAD_128BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l16(a,b)		__arch_vector_primitive_name(vector_primitive_load,int8,16) (a,b)
#	define vector_primitive_load_int16l8(a,b)		__arch_vector_primitive_name(vector_primitive_load,int16,8) (a,b)
#	define vector_primitive_load_int32l4(a,b)		__arch_vector_primitive_name(vector_primitive_load,int32,4) (a,b)
#	define vector_primitive_load_int64l2(a,b)		__arch_vector_primitive_name(vector_primitive_load,int64,2) (a,b)
#	define vector_primitive_load_uint8l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint8,16) (a,b)
#	define vector_primitive_load_uint16l8(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,8) (a,b)
#	define vector_primitive_load_uint32l4(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,4) (a,b)
#	define vector_primitive_load_uint64l2(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_128BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_128BIT_INTRINSICS__)
#	define vector_primitive_load_int8l16(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int8,16) (a,b)
#	define vector_primitive_load_int16l8(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int16,8) (a,b)
#	define vector_primitive_load_int32l4(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int32,4) (a,b)
#	define vector_primitive_load_int64l2(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int64,2) (a,b)
#	define vector_primitive_load_uint8l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint8,16) (a,b)
#	define vector_primitive_load_uint16l8(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,8) (a,b)
#	define vector_primitive_load_uint32l4(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,4) (a,b)
#	define vector_primitive_load_uint64l2(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint64,2) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_128BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_128BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_LOAD_256BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l32(a,b)		__arch_vector_primitive_name(vector_primitive_load,int8,32) (a,b)
#	define vector_primitive_load_int16l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,int16,16) (a,b)
#	define vector_primitive_load_int32l8(a,b)		__arch_vector_primitive_name(vector_primitive_load,int32,8) (a,b)
#	define vector_primitive_load_int64l4(a,b)		__arch_vector_primitive_name(vector_primitive_load,int64,4) (a,b)
#	define vector_primitive_load_uint8l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint8,32) (a,b)
#	define vector_primitive_load_uint16l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,16) (a,b)
#	define vector_primitive_load_uint32l8(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,8) (a,b)
#	define vector_primitive_load_uint64l4(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_256BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_256BIT_INTRINSICS__)
#	define vector_primitive_load_int8l32(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int8,32) (a,b)
#	define vector_primitive_load_int16l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int16,16) (a,b)
#	define vector_primitive_load_int32l8(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int32,8) (a,b)
#	define vector_primitive_load_int64l4(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int64,4) (a,b)
#	define vector_primitive_load_uint8l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint8,32) (a,b)
#	define vector_primitive_load_uint16l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,16) (a,b)
#	define vector_primitive_load_uint32l8(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,8) (a,b)
#	define vector_primitive_load_uint64l4(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint64,4) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_256BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_256BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_LOAD_512BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l64(a,b)		__arch_vector_primitive_name(vector_primitive_load,int8,64) (a,b)
#	define vector_primitive_load_int16l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,int16,32) (a,b)
#	define vector_primitive_load_int32l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,int32,16) (a,b)
#	define vector_primitive_load_int64l8(a,b)		__arch_vector_primitive_name(vector_primitive_load,int64,8) (a,b)
#	define vector_primitive_load_uint8l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint8,64) (a,b)
#	define vector_primitive_load_uint16l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,32) (a,b)
#	define vector_primitive_load_uint32l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,16) (a,b)
#	define vector_primitive_load_uint64l8(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_512BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_512BIT_INTRINSICS__)
#	define vector_primitive_load_int8l64(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int8,64) (a,b)
#	define vector_primitive_load_int16l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int16,32) (a,b)
#	define vector_primitive_load_int32l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int32,16) (a,b)
#	define vector_primitive_load_int64l8(a,b)		__compiler_vector_primitive_name(vector_primitive_load,int64,8) (a,b)
#	define vector_primitive_load_uint8l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint8,64) (a,b)
#	define vector_primitive_load_uint16l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,32) (a,b)
#	define vector_primitive_load_uint32l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,16) (a,b)
#	define vector_primitive_load_uint64l8(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint64,8) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_512BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_512BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_LOAD_1024BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l128(a,b)	__arch_vector_primitive_name(vector_primitive_load,int8,128) (a,b)
#	define vector_primitive_load_int16l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,int16,64) (a,b)
#	define vector_primitive_load_int32l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,int32,32) (a,b)
#	define vector_primitive_load_int64l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,int64,16) (a,b)
#	define vector_primitive_load_uint8l128(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint8,128) (a,b)
#	define vector_primitive_load_uint16l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,64) (a,b)
#	define vector_primitive_load_uint32l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,32) (a,b)
#	define vector_primitive_load_uint64l16(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_1024BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_1024BIT_INTRINSICS__)
#	define vector_primitive_load_int8l128(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int8,128) (a,b)
#	define vector_primitive_load_int16l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int16,64) (a,b)
#	define vector_primitive_load_int32l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int32,32) (a,b)
#	define vector_primitive_load_int64l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int64,16) (a,b)
#	define vector_primitive_load_uint8l128(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint8,128) (a,b)
#	define vector_primitive_load_uint16l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,64) (a,b)
#	define vector_primitive_load_uint32l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,32) (a,b)
#	define vector_primitive_load_uint64l16(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint64,16) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_1024BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_1024BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_LOAD_2048BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l256(a,b)	__arch_vector_primitive_name(vector_primitive_load,int8,256) (a,b)
#	define vector_primitive_load_int16l128(a,b)	__arch_vector_primitive_name(vector_primitive_load,int16,128) (a,b)
#	define vector_primitive_load_int32l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,int32,64) (a,b)
#	define vector_primitive_load_int64l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,int64,32) (a,b)
#	define vector_primitive_load_uint8l256(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint8,256) (a,b)
#	define vector_primitive_load_uint16l128(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,128) (a,b)
#	define vector_primitive_load_uint32l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,64) (a,b)
#	define vector_primitive_load_uint64l32(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_2048BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_2048BIT_INTRINSICS__)
#	define vector_primitive_load_int8l256(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int8,256) (a,b)
#	define vector_primitive_load_int16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int16,128) (a,b)
#	define vector_primitive_load_int32l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int32,64) (a,b)
#	define vector_primitive_load_int64l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int64,32) (a,b)
#	define vector_primitive_load_uint8l256(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint8,256) (a,b)
#	define vector_primitive_load_uint16l128(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,128) (a,b)
#	define vector_primitive_load_uint32l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,64) (a,b)
#	define vector_primitive_load_uint64l32(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint64,32) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_2048BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_2048BIT_INSTRUCTIONS__ */

#ifdef __ARCH_HAS_VECTORIZED_LOAD_4096BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l512(a,b)	__arch_vector_primitive_name(vector_primitive_load,int8,512) (a,b)
#	define vector_primitive_load_int16l256(a,b)	__arch_vector_primitive_name(vector_primitive_load,int16,256) (a,b)
#	define vector_primitive_load_int32l128(a,b)	__arch_vector_primitive_name(vector_primitive_load,int32,128) (a,b)
#	define vector_primitive_load_int64l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,int64,64) (a,b)
#	define vector_primitive_load_uint8l512(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint8,512) (a,b)
#	define vector_primitive_load_uint16l256(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint16,256) (a,b)
#	define vector_primitive_load_uint32l128(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint32,128) (a,b)
#	define vector_primitive_load_uint64l64(a,b)	__arch_vector_primitive_name(vector_primitive_load,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_4096BIT_PRIMITIVES
#elif defined(__COMPILER_HAS_VECTORIZED_LOAD_4096BIT_INTRINSICS__)
#	define vector_primitive_load_int8l512(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int8,512) (a,b)
#	define vector_primitive_load_int16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int16,256) (a,b)
#	define vector_primitive_load_int32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int32,128) (a,b)
#	define vector_primitive_load_int64l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,int64,64) (a,b)
#	define vector_primitive_load_uint8l512(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint8,512) (a,b)
#	define vector_primitive_load_uint16l256(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint16,256) (a,b)
#	define vector_primitive_load_uint32l128(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint32,128) (a,b)
#	define vector_primitive_load_uint64l64(a,b)	__compiler_vector_primitive_name(vector_primitive_load,uint64,64) (a,b)
#	define SYSTEM_HAS_VECTORIZED_LOAD_4096BIT_PRIMITIVES
#endif /* __ARCH_HAS_VECTORIZED_LOAD_4096BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define vector_primitive_load_generic(vector,mem_addr)		\
	memmove((vector), (mem_addr), sizeof(*(vector)))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_64BIT_INSTRUCTIONS__
#	define vector_primitive_load_int8l2(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l2(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l2(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l2(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l2(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l2(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int8l4(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l4(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l4(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l4(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int8l8(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l8(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#endif /* !__ARCH_HAS_VECTORIZED_LOAD_64BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_128BIT_INSTRUCTIONS__

#	define vector_primitive_load_int8l16_macro(vector,mem_addr)																									\
	{																																												\
		vector_primitive_load_int8l8((vector_typename(int8,8)*)(vector),mem_addr);																			\
		vector_primitive_load_int8l8((((vector_typename(int8,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int8,8))));	\
	}

#	define vector_primitive_load_uint8l16_macro(vector,mem_addr)																									\
	{																																													\
		vector_primitive_load_uint8l8((vector_typename(uint8,8)*)(vector),mem_addr);																			\
		vector_primitive_load_uint8l8((((vector_typename(uint8,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint8,8))));	\
	}

#	define vector_primitive_load_int16l8_macro(vector,mem_addr)																										\
	{																																													\
		vector_primitive_load_int16l4((vector_typename(int16,4)*)(vector),mem_addr);																			\
		vector_primitive_load_int16l4((((vector_typename(int16,4)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int16,4))));	\
	}

#	define vector_primitive_load_uint16l8_macro(vector,mem_addr)																										\
	{																																														\
		vector_primitive_load_uint16l4((vector_typename(uint16,4)*)(vector),mem_addr);																			\
		vector_primitive_load_uint16l4((((vector_typename(uint16,4)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint16,4))));	\
	}

#	define vector_primitive_load_int32l4_macro(vector,mem_addr)																										\
	{																																													\
		vector_primitive_load_int32l2((vector_typename(int32,2)*)(vector),mem_addr);																			\
		vector_primitive_load_int32l2((((vector_typename(int32,2)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int32,2))));	\
	}

#	define vector_primitive_load_uint32l4_macro(vector,mem_addr)																										\
	{																																														\
		vector_primitive_load_uint32l2((vector_typename(uint32,2)*)(vector),mem_addr);																			\
		vector_primitive_load_uint32l2((((vector_typename(uint32,2)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint32,2))));	\
	}

#	define vector_primitive_load_int64l2_macro(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l2_macro(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#	define vector_primitive_load_int8l16(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l8(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l8(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l4(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l4(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int64l2(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l2(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#endif /* !__ARCH_HAS_VECTORIZED_LOAD_128BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_256BIT_INSTRUCTIONS__

#	define vector_primitive_load_int8l32_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_int8l16((vector_typename(int8,16)*)(vector),mem_addr);						\
		vector_primitive_load_int8l16((((vector_typename(int8,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int8,16))));	\
	}

#	define vector_primitive_load_uint8l32_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint8l16((vector_typename(uint8,16)*)(vector),mem_addr);					\
		vector_primitive_load_uint8l16((((vector_typename(uint8,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint8,16))));	\
	}

#	define vector_primitive_load_int16l16_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_int16l8((vector_typename(int16,8)*)(vector),mem_addr);						\
		vector_primitive_load_int16l8((((vector_typename(int16,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int16,8))));	\
	}

#	define vector_primitive_load_uint16l16_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint16l8((vector_typename(uint16,8)*)(vector),mem_addr);					\
		vector_primitive_load_uint16l8((((vector_typename(uint16,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint16,8))));	\
	}

#	define vector_primitive_load_int32l8_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_int32l4((vector_typename(int32,4)*)(vector),mem_addr);						\
		vector_primitive_load_int32l4((((vector_typename(int32,4)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int32,4))));	\
	}

#	define vector_primitive_load_uint32l8_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint32l4((vector_typename(uint32,4)*)(vector),mem_addr);					\
		vector_primitive_load_uint32l4((((vector_typename(uint32,4)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint32,4))));	\
	}

#	define vector_primitive_load_int64l4_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_int64l2((vector_typename(int64,2)*)(vector),mem_addr);						\
		vector_primitive_load_int64l2((((vector_typename(int64,2)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int64,2))));	\
	}

#	define vector_primitive_load_uint64l4_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint64l2((vector_typename(uint64,2)*)(vector),mem_addr);					\
		vector_primitive_load_uint64l2((((vector_typename(uint64,2)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint64,2))));	\
	}

#	define vector_primitive_load_int8l32(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l8(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l8(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int64l4(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l4(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#endif /* !__ARCH_HAS_VECTORIZED_LOAD_256BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_512BIT_INSTRUCTIONS__

#	define vector_primitive_load_int8l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int8l32((vector_typename(int8,32)*)(vector),mem_addr);							\
		vector_primitive_load_int8l32((((vector_typename(int8,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int8,32))));	\
	}

#	define vector_primitive_load_uint8l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint8l32((vector_typename(uint8,32)*)(vector),mem_addr);						\
		vector_primitive_load_uint8l32((((vector_typename(uint8,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint8,32))));	\
	}

#	define vector_primitive_load_int16l32_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int16l16((vector_typename(int16,16)*)(vector),mem_addr);						\
		vector_primitive_load_int16l16((((vector_typename(int16,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int16,16))));	\
	}

#	define vector_primitive_load_uint16l32_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint16l16((vector_typename(uint16,16)*)(vector),mem_addr);					\
		vector_primitive_load_uint16l16((((vector_typename(uint16,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint16,16))));	\
	}

#	define vector_primitive_load_int32l16_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int32l8((vector_typename(int32,8)*)(vector),mem_addr);							\
		vector_primitive_load_int32l8((((vector_typename(int32,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int32,8))));	\
	}

#	define vector_primitive_load_uint32l16_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint32l8((vector_typename(uint32,8)*)(vector),mem_addr);						\
		vector_primitive_load_uint32l8((((vector_typename(uint32,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint32,8))));	\
	}

#	define vector_primitive_load_int64l8_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int64l4((vector_typename(int64,4)*)(vector),mem_addr);							\
		vector_primitive_load_int64l4((((vector_typename(int64,4)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int64,4))));	\
	}

#	define vector_primitive_load_uint64l8_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint64l4((vector_typename(uint64,4)*)(vector),mem_addr);						\
		vector_primitive_load_uint64l4((((vector_typename(uint64,4)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint64,4))));	\
	}

#	define vector_primitive_load_int8l64(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int64l8(vector,mem_addr)		vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l8(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#endif /* !__ARCH_HAS_VECTORIZED_LOAD_512BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_1024BIT_INSTRUCTIONS__

#	define vector_primitive_load_int8l128_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int8l64((vector_typename(int8,64)*)(vector),mem_addr);							\
		vector_primitive_load_int8l64((((vector_typename(int8,64)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int8,64))));	\
	}

#	define vector_primitive_load_uint8l128_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint8l64((vector_typename(uint8,64)*)(vector),mem_addr);						\
		vector_primitive_load_uint8l64((((vector_typename(uint8,64)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint8,64))));	\
	}

#	define vector_primitive_load_int16l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int16l32((vector_typename(int16,32)*)(vector),mem_addr);						\
		vector_primitive_load_int16l32((((vector_typename(int16,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int16,32))));	\
	}

#	define vector_primitive_load_uint16l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint16l32((vector_typename(uint16,32)*)(vector),mem_addr);					\
		vector_primitive_load_uint16l32((((vector_typename(uint16,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint16,32))));	\
	}

#	define vector_primitive_load_int32l32_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int32l16((vector_typename(int32,16)*)(vector),mem_addr);						\
		vector_primitive_load_int32l16((((vector_typename(int32,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int32,16))));	\
	}

#	define vector_primitive_load_uint32l32_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint32l16((vector_typename(uint32,16)*)(vector),mem_addr);					\
		vector_primitive_load_uint32l16((((vector_typename(uint32,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint32,16))));	\
	}

#	define vector_primitive_load_int64l16_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int64l8((vector_typename(int64,8)*)(vector),mem_addr);							\
		vector_primitive_load_int64l8((((vector_typename(int64,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int64,8))));	\
	}

#	define vector_primitive_load_uint64l16_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint64l8((vector_typename(uint64,8)*)(vector),mem_addr);						\
		vector_primitive_load_uint64l8((((vector_typename(uint64,8)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint64,8))));	\
	}

#	define vector_primitive_load_int8l128(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l128(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int64l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l16(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#endif /* !__ARCH_HAS_VECTORIZED_LOAD_1024BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_2048BIT_INSTRUCTIONS__

#	define vector_primitive_load_int8l256_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int8l128((vector_typename(int8,128)*)(vector),mem_addr);						\
		vector_primitive_load_int8l128((((vector_typename(int8,128)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int8,128))));	\
	}

#	define vector_primitive_load_uint8l256_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint8l128((vector_typename(uint8,128)*)(vector),mem_addr);					\
		vector_primitive_load_uint8l128((((vector_typename(uint8,128)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint8,128))));	\
	}

#	define vector_primitive_load_int16l128_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int16l64((vector_typename(int16,64)*)(vector),mem_addr);						\
		vector_primitive_load_int16l64((((vector_typename(int16,64)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int16,64))));	\
	}

#	define vector_primitive_load_uint16l128_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint16l64((vector_typename(uint16,64)*)(vector),mem_addr);					\
		vector_primitive_load_uint16l64((((vector_typename(uint16,64)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint16,64))));	\
	}

#	define vector_primitive_load_int32l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int32l32((vector_typename(int32,32)*)(vector),mem_addr);						\
		vector_primitive_load_int32l32((((vector_typename(int32,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int32,32))));	\
	}

#	define vector_primitive_load_uint32l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint32l32((vector_typename(uint32,32)*)(vector),mem_addr);					\
		vector_primitive_load_uint32l32((((vector_typename(uint32,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint32,32))));	\
	}

#	define vector_primitive_load_int64l32_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int64l16((vector_typename(int64,16)*)(vector),mem_addr);						\
		vector_primitive_load_int64l16((((vector_typename(int64,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int64,16))));	\
	}

#	define vector_primitive_load_uint64l32_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint64l16((vector_typename(uint64,16)*)(vector),mem_addr);					\
		vector_primitive_load_uint64l16((((vector_typename(uint64,16)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint64,16))));	\
	}

#	define vector_primitive_load_int8l256(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l256(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l128(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l128(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int64l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l32(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#endif /* !__ARCH_HAS_VECTORIZED_LOAD_2048BIT_INSTRUCTIONS__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#ifndef __ARCH_HAS_VECTORIZED_LOAD_4096BIT_INSTRUCTIONS__

#	define vector_primitive_load_int8l512_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int8l256((vector_typename(int8,256)*)(vector),mem_addr);						\
		vector_primitive_load_int8l256((((vector_typename(int8,256)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int8,256))));	\
	}

#	define vector_primitive_load_uint8l512_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint8l256((vector_typename(uint8,256)*)(vector),mem_addr);					\
		vector_primitive_load_uint8l256((((vector_typename(uint8,256)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint8,256))));	\
	}

#	define vector_primitive_load_int16l256_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int16l128((vector_typename(int16,128)*)(vector),mem_addr);					\
		vector_primitive_load_int16l128((((vector_typename(int16,128)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int16,128))));	\
	}

#	define vector_primitive_load_uint16l256_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint16l128((vector_typename(uint16,128)*)(vector),mem_addr);				\
		vector_primitive_load_uint16l128((((vector_typename(uint16,128)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint16,128))));	\
	}

#	define vector_primitive_load_int32l128_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int32l64((vector_typename(int32,64)*)(vector),mem_addr);						\
		vector_primitive_load_int32l64((((vector_typename(int32,64)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int32,64))));	\
	}

#	define vector_primitive_load_uint32l128_macro(vector,mem_addr)																					\
	{																																									\
		vector_primitive_load_uint32l64((vector_typename(uint32,64)*)(vector),mem_addr);					\
		vector_primitive_load_uint32l64((((vector_typename(uint32,64)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint32,64))));	\
	}

#	define vector_primitive_load_int64l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_int64l32((vector_typename(int64,32)*)(vector),mem_addr);						\
		vector_primitive_load_int64l32((((vector_typename(int64,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(int64,32))));	\
	}

#	define vector_primitive_load_uint64l64_macro(vector,mem_addr)																						\
	{																																									\
		vector_primitive_load_uint64l32((vector_typename(uint64,32)*)(vector),mem_addr);					\
		vector_primitive_load_uint64l32((((vector_typename(uint64,32)*)(vector)) + 1),((char*)(mem_addr) + sizeof(vector_typename(uint64,32))));	\
	}

#	define vector_primitive_load_int8l512(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint8l512(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int16l256(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint16l256(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int32l128(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint32l128(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_int64l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define vector_primitive_load_uint64l64(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)

#endif /* !__ARCH_HAS_VECTORIZED_LOAD_4096BIT_INSTRUCTIONS__ */

/*
 * ____________________________________________________________________________
 * Shorthand aliases:
 */

#define loadvs8l2		vector_primitive_load_int8l2
#define loadvs16l2	vector_primitive_load_int16l2
#define loadvs32l2	vector_primitive_load_int32l2
#define loadvs8l4		vector_primitive_load_int8l4
#define loadvs16l4	vector_primitive_load_int16l4
#define loadvs8l8		vector_primitive_load_int8l8
#define loadvu8l2		vector_primitive_load_uint8l2
#define loadvu16l2	vector_primitive_load_uint16l2
#define loadvu32l2	vector_primitive_load_uint32l2
#define loadvu8l4		vector_primitive_load_uint8l4
#define loadvu16l4	vector_primitive_load_uint16l4
#define loadvu8l8		vector_primitive_load_uint8l8

#define loadvs8l16	vector_primitive_load_int8l16
#define loadvs16l8	vector_primitive_load_int16l8
#define loadvs32l4	vector_primitive_load_int32l4
#define loadvs64l2	vector_primitive_load_int64l2
#define loadvu8l16	vector_primitive_load_uint8l16
#define loadvu16l8	vector_primitive_load_uint16l8
#define loadvu32l4	vector_primitive_load_uint32l4
#define loadvu64l2	vector_primitive_load_uint64l2

#define loadvs8l32	vector_primitive_load_int8l32
#define loadvu8l32	vector_primitive_load_uint8l32
#define loadvs16l16	vector_primitive_load_int16l16
#define loadvu16l16	vector_primitive_load_uint16l16
#define loadvs32l8	vector_primitive_load_int32l8
#define loadvu32l8	vector_primitive_load_uint32l8
#define loadvs64l4	vector_primitive_load_int64l4
#define loadvu64l4	vector_primitive_load_uint64l4

#define loadvs8l64	vector_primitive_load_int8l64
#define loadvu8l64	vector_primitive_load_uint8l64
#define loadvs16l32	vector_primitive_load_int16l32
#define loadvu16l32	vector_primitive_load_uint16l32
#define loadvs32l16	vector_primitive_load_int32l16
#define loadvu32l16	vector_primitive_load_uint32l16
#define loadvs64l8	vector_primitive_load_int64l8
#define loadvu64l8	vector_primitive_load_uint64l8

#define loadvs8l128	vector_primitive_load_int8l128
#define loadvu8l128	vector_primitive_load_uint8l128
#define loadvs16l64	vector_primitive_load_int16l64
#define loadvu16l64	vector_primitive_load_uint16l64

#if SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 64
#	define loadvs		vector_primitive_load_int32l2
#	define loadvu		vector_primitive_load_uint32l2
#elif SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 128
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define loadvs	vector_primitive_load_int64l2
#		define loadvu	vector_primitive_load_uint64l2
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define loadvs	vector_primitive_load_int32l4
#		define loadvu	vector_primitive_load_uint32l4
#	endif
#elif SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 256
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define loadvs	vector_primitive_load_int64l4
#		define loadvu	vector_primitive_load_uint64l4
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define loadvs	vector_primitive_load_int32l8
#		define loadvu	vector_primitive_load_uint32l8
#	endif
#elif SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 512
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define loadvs	vector_primitive_load_int64l8
#		define loadvu	vector_primitive_load_uint64l8
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define loadvs	vector_primitive_load_int32l16
#		define loadvu	vector_primitive_load_uint32l16
#	endif
#elif SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 1024
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define loadvs	vector_primitive_load_int64l16
#		define loadvu	vector_primitive_load_uint64l16
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define loadvs	vector_primitive_load_int32l32
#		define loadvu	vector_primitive_load_uint32l32
#	endif
#elif SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 2048
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define loadvs	vector_primitive_load_int64l32
#		define loadvu	vector_primitive_load_uint64l32
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define loadvs	vector_primitive_load_int32l64
#		define loadvu	vector_primitive_load_uint32l64
#	endif
#elif SYSTEM_VECTORIZED_LOAD_PRIMITIVE_WIDTH == 4096
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define loadvs	vector_primitive_load_int64l64
#		define loadvu	vector_primitive_load_uint64l64
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define loadvs	vector_primitive_load_int32l128
#		define loadvu	vector_primitive_load_uint32l128
#	endif
#else
#	define loadvs(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#	define loadvu(vector,mem_addr)	vector_primitive_load_generic(vector,mem_addr)
#endif

#define loadv loadvu

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_VECTOR_PRIMITIVES_LOAD_H__ */
