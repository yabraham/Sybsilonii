
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    types.h                                                                         **
 **  Description: Vector data types supporting parallel vector processing in cable machines.      **
 **                                                                                               **
 **  PLEASE NOTE: All vector data must properly and naturally aligned by the user.                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Implementation notes:                                                                        **
 **  A pointer to a union can be cast to a pointer to each of its members (if a union has bit     **
 **  field members, the pointer to a union can be cast to the pointer to the bit field's          **
 **  underlying type).  Likewise, a pointer to any member of a union can be cast to a pointer to  **
 **  the enclosing union. If the member used to access the contents of a union is not the same as **
 **  the member last used to store a value, the object representation of the value that was       **
 **  stored is reinterpreted as an object representation of the new type (this is known as type   **
 **  punning). If the size of the new type is larger than the size of the last-written type, the  **
 **  contents of the excess bytes are unspecified (and may be a trap representation).             **
 **  ___________________________________________________________________________________________  **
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
#if !defined ( __SYBSILONII_SYSTEM_VECTOR_TYPES_H__ )
#define __SYBSILONII_SYSTEM_VECTOR_TYPES_H__ __FILE__

#include <standards.h>
#include <vectorization/vector_utility_macros.h>
#include <architecture/types.h>
#include <compiler/optimizations.h>

/*
 * All vector data must properly and naturally aligned.
 * Maintaining the proper alignment for each vector data type is the user's responsibility.
 */

#if !defined(__ARCH_HAS_VECTOR_DATA_TYPES__)

declare_basic_vector_types_set(char,signed char);
declare_basic_vector_types_set(short,signed short);
declare_basic_vector_types_set(int,signed int);
declare_basic_vector_types_set(long,signed long);
declare_basic_vector_types_set(longlong,signed long long);

declare_basic_vector_types_set(uchar,unsigned char);
declare_basic_vector_types_set(ushort,unsigned short);
declare_basic_vector_types_set(uint,unsigned int);
declare_basic_vector_types_set(ulong,unsigned long);
declare_basic_vector_types_set(ulonglong,unsigned long long);

declare_basic_vector_types_set(int8,int8_t);
declare_basic_vector_types_set(int16,int16_t);
declare_basic_vector_types_set(int32,int32_t);
declare_basic_vector_types_set(int64,int64_t);

declare_basic_vector_types_set(uint8,uint8_t);
declare_basic_vector_types_set(uint16,uint16_t);
declare_basic_vector_types_set(uint32,uint32_t);
declare_basic_vector_types_set(uint64,uint64_t);

#endif /* !__ARCH_HAS_VECTOR_DATA_TYPES__ */

declare_vector_types_set(char,signed char,i);
declare_vector_types_set(short,signed short,i);
declare_vector_types_set(int,signed int,i);
declare_vector_types_set(long,signed long,i);
declare_vector_types_set(longlong,signed long long,i);

declare_vector_types_set(uchar,unsigned char,u);
declare_vector_types_set(ushort,unsigned short,u);
declare_vector_types_set(uint,unsigned int,u);
declare_vector_types_set(ulong,unsigned long,u);
declare_vector_types_set(ulonglong,unsigned long long,u);

declare_vector_types_set(int8,int8_t,i);
declare_vector_types_set(int16,int16_t,i);
declare_vector_types_set(int32,int32_t,i);
declare_vector_types_set(int64,int64_t,i);

declare_vector_types_set(uint8,uint8_t,u);
declare_vector_types_set(uint16,uint16_t,u);
declare_vector_types_set(uint32,uint32_t,u);
declare_vector_types_set(uint64,uint64_t,u);

#if SYSTEM_VECTOR_PRIMITIVES_WIDTH == 64
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,1)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,2)
#	endif
#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 128
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,2)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,4)
#	endif
#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 256
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,4)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,8)
#	endif
#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 512
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,8)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,16)
#	endif
#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 1024
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,16)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,32)
#	endif
#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 2048
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,32)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,64)
#	endif
#elif SYSTEM_VECTOR_PRIMITIVES_WIDTH == 4096
#	if ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_64BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,64)
#	elif ARCHITECTURE_DATAPATH_LEN == DATAPATH_LEN_32BIT
#		define vector_typeof(basic_type) vector_typename(basic_type,128)
#	endif
#else
#	define vector_typeof(basic_type) vector_typename(basic_type,1)
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_VECTOR_TYPES_H__ */
