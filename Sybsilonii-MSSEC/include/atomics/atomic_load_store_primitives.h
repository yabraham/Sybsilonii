
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_load_store_primitives.h                                                  **
 **  Description: Header file for including all Sybsilonii-defined atomic primitives.             **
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

#if !defined ( __SYBSILONII_ATOMIC_LOAD_STORE_PRIMITIVES_H__ )
#define __SYBSILONII_ATOMIC_LOAD_STORE_PRIMITIVES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <atomics/atomic_types.h>
#include <architecture/atomics/atomic_load_store_primitives.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_load
 * Description   : Atomically read a value from memory.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_LOAD_SUPPORT__)
#	if defined(__arch_atomic_load_macro)
#  	define __atomic_load __arch_atomic_load_macro
#	else
#  	define __atomic_load __arch_atomic_load
extern unsigned long __arch_atomic_load (const void *restrict addr, void *restrict value, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_LOAD_SUPPORT__)
#	if defined(__compiler_atomic_load_macro)
#		define __atomic_load __compiler_atomic_load_macro
#	else
#		define __atomic_load __compiler_atomic_load
extern unsigned long __compiler_atomic_load (const void *restrict addr, void *restrict value, unsigned int length);
#	endif
#else
extern unsigned long __atomic_load (const void *restrict addr, void *restrict value, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_LOAD_SUPPORT__ */

#define atomic_load(addr,value)	__atomic_load((addr), (value), sizeof(*(addr)))
#define _atomic_read(addr,value)	atomic_load((addr), (value))

#define atomic_read(pointer) \
	_Generic(*(pointer), 																										\
		signed char	: atomic_read_schar(pointer),	unsigned char			: atomic_read_uchar(pointer),		\
		short			: atomic_read_short(pointer),	unsigned short			: atomic_read_ushort(pointer),	\
		int 			: atomic_read_int(pointer),	unsigned int 			: atomic_read_uint(pointer),		\
		long			: atomic_read_long(pointer),	unsigned long			: atomic_read_ulong(pointer),		\
		long long	: atomic_read_llong(pointer),	unsigned long long	: atomic_read_ullong(pointer),	\
		bool			: atomic_read_schar(pointer),																			\
		default		: atomic_read_ulong(pointer)																			\
	)

static inline unsigned char atomic_load_uchar (const void *restrict addr)
{
	unsigned char value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_uchar(addr)	atomic_load_uchar(addr)

static inline signed char atomic_load_schar (const void *restrict addr)
{
	signed char value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_schar(addr)	atomic_load_schar(addr)

static inline unsigned short atomic_load_ushort (const void *restrict addr)
{
	unsigned short value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_ushort(addr)	atomic_load_ushort(addr)

static inline short atomic_load_short (const void *restrict addr)
{
	short value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_short(addr)	atomic_load_short(addr)

static inline unsigned int atomic_load_uint (const void *restrict addr)
{
	unsigned int value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_uint(addr)	atomic_load_uint(addr)

static inline int atomic_load_int (const void *restrict addr)
{
	int value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_int(addr)	atomic_load_int(addr)

static inline unsigned long atomic_load_ulong (const void *restrict addr)
{
	unsigned long value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_ulong(addr)	atomic_load_ulong(addr)

static inline unsigned long long atomic_load_ullong (const void *restrict addr)
{
	unsigned long long value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_ullong(addr)	atomic_load_ullong(addr)

static inline long atomic_load_long (const void *restrict addr)
{
	long value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_long(addr)	atomic_load_long(addr)

static inline long long atomic_load_llong (const void *restrict addr)
{
	long long value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_llong(addr)	atomic_load_llong(addr)

static inline uint8_t atomic_load_uint8 (const void *restrict addr)
{
	uint8_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_uint8(addr)	atomic_load_uint8(addr)

static inline int8_t atomic_load_int8 (const void *restrict addr)
{
	int8_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_int8(addr)	atomic_load_int8(addr)

static inline uint16_t atomic_load_uint16 (const void *restrict addr)
{
	uint16_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_uint16(addr)	atomic_load_uint16(addr)

static inline int16_t atomic_load_int16 (const void *restrict addr)
{
	int16_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_int16(addr)	atomic_load_int16(addr)

static inline uint32_t atomic_load_uint32 (const void *restrict addr)
{
	uint32_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_uint32(addr)	atomic_load_uint32(addr)

static inline int32_t __atomic_load_int32 (const void *restrict addr)
{
	int32_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_int32(addr)	atomic_load_int32(addr)

static inline uint64_t atomic_load_uint64 (const void *restrict addr)
{
	uint64_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_uint64(addr)	atomic_load_uint64(addr)

static inline int64_t atomic_load_int64 (const void *restrict addr)
{
	int64_t value;
	return __atomic_load(addr, &value, sizeof(value));
}

#define atomic_read_int64(addr)	atomic_load_int64(addr)

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : atomic_store
 * Description   : Atomically store a value into memory.
 ******************************************************************************************/

#if defined(__ARCH_HAS_ATOMIC_STORE_SUPPORT__)
#	if defined(__arch_atomic_store_macro)
#  	define __atomic_store __arch_atomic_store_macro
#	else
#		define __atomic_store __arch_atomic_store
extern void __arch_atomic_store (void *restrict addr, const void *restrict value, unsigned int length);
#	endif
#elif defined(__COMPILER_HAS_ATOMIC_STORE_SUPPORT__)
#	if defined(__compiler_atomic_store_macro)
#		define __atomic_store __compiler_atomic_store_macro
#	else
#  	define __atomic_store __compiler_atomic_store
#	endif
extern void __compiler_atomic_store (void *restrict addr, const void *restrict value, unsigned int length);
#else
extern void __atomic_store (void *restrict addr, const void *restrict value, unsigned int length);
#endif /* __ARCH_HAS_ATOMIC_STORE_SUPPORT__ */

#define atomic_store(addr,value)	__atomic_store((addr), (value), sizeof(*(addr)))
#define _atomic_write(addr,value)	atomic_store((addr), (value))
#define atomic_set(addr,value)	atomic_store((addr), (value))

#define atomic_write(pointer,value) \
	_Generic(*(pointer), 																																		\
		signed char	: atomic_write_schar((pointer), (value)),	unsigned char			: atomic_write_uchar((pointer), (value)),		\
		short			: atomic_write_short((pointer), (value)),	unsigned short			: atomic_write_ushort((pointer), (value)),	\
		int 			: atomic_write_int((pointer), (value)),	unsigned int 			: atomic_write_uint((pointer), (value)),		\
		long			: atomic_write_long((pointer), (value)),	unsigned long			: atomic_write_ulong((pointer), (value)),		\
		long long	: atomic_write_llong((pointer), (value)),	unsigned long long	: atomic_write_ullong((pointer), (value)),	\
		bool			: atomic_write_schar((pointer), (value)),																							\
		default		: atomic_write_ulong((pointer), (value))																							\
	)

static inline void atomic_store_uchar (void *restrict addr, unsigned char value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_uchar(addr,value)	atomic_store_uchar((addr),(value))

static inline void atomic_store_schar (void *restrict addr, signed char value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_schar(addr,value)	atomic_store_schar((addr),(value))

static inline void atomic_store_ushort (void *restrict addr, unsigned short value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_ushort(addr,value)	atomic_store_ushort((addr),(value))

static inline void atomic_store_short (void *restrict addr, short value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_short(addr,value)	atomic_store_short((addr),(value))

static inline void atomic_store_uint (void *restrict addr, unsigned int value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_uint(addr,value)	atomic_store_uint((addr),(value))

static inline void atomic_store_int (void *restrict addr, int value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_int(addr,value)	atomic_store_int((addr),(value))

static inline void atomic_store_ulong (void *restrict addr, unsigned long value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_ulong(addr,value)	atomic_store_ulong((addr),(value))

static inline void atomic_store_ullong (void *restrict addr, unsigned long long value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_ullong(addr,value)	atomic_store_ullong((addr),(value))

static inline void atomic_store_long (void *restrict addr, long value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_long(addr,value)	atomic_store_long((addr),(value))

static inline void atomic_store_llong (void *restrict addr, long long value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_llong(addr,value)	atomic_store_llong((addr),(value))

static inline void atomic_store_uint8 (void *restrict addr, uint8_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_uint8(addr,value)	atomic_store_uint8((addr),(value))

static inline void atomic_store_int8 (void *restrict addr, int8_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_int8(addr,value)	atomic_store_int8((addr),(value))

static inline void atomic_store_uint16 (void *restrict addr, uint16_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_uint16(addr,value)	atomic_store_uint16((addr),(value))

static inline void atomic_store_int16 (void *restrict addr, int16_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

static inline void atomic_store_uint32 (void *restrict addr, uint32_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_uint32(addr,value)	atomic_store_uint32((addr),(value))

static inline void atomic_store_int32 (void *restrict addr, int32_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_int32(addr,value)	atomic_store_int32((addr),(value))

static inline void atomic_store_uint64 (void *restrict addr, uint64_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_uint64(addr,value)	atomic_store_uint64((addr),(value))

static inline void atomic_store_int64 (void *restrict addr, int64_t value)
{
	__atomic_store(addr, &value, sizeof(value));
}

#define atomic_write_int64(addr,value)	atomic_store_int64((addr),(value))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ATOMIC_LOAD_STORE_PRIMITIVES_H__ */
