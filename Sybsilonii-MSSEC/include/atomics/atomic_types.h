
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_types.h                                                                  **
 **  Description: Header file for including all Sybsilonii-defined atomic types.                  **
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

#if !defined ( __SYBSILONII_SYSTEM_ATOMIC_TYPES_H__ )
#define __SYBSILONII_SYSTEM_ATOMIC_TYPES_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <architecture/atomics/atomic_types.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef atomic_specifier
#	define atomic_specifier _Atomic
#endif

#if 0
#define atomic_type(type)	alignas(type*)	atomic_specifier type
#define atomic_type_aligned(type,alignment)	alignas(alignment)	atomic_specifier type
#else
#define atomic_type(type)	\
	union {														\
		alignas(type*) atomic_specifier type word;	\
	}

#define atomic_type_aligned(type,alignment)	\
	union {															\
		alignas(alignment) atomic_specifier type word;	\
	}
#endif

typedef atomic_type(_Bool)						atomic_bool_t;
typedef atomic_type(char)						atomic_char_t;
typedef atomic_type(signed char)				atomic_schar_t;
typedef atomic_type(unsigned char)			atomic_uchar_t;
typedef atomic_type(short)						atomic_short_t;
typedef atomic_type(unsigned short) 		atomic_ushort_t;
typedef atomic_type(int)						atomic_int_t;
typedef atomic_type(unsigned int)			atomic_uint_t;
typedef atomic_type(long)						atomic_long_t;
typedef atomic_type(unsigned long)			atomic_ulong_t;
#ifdef __ARCH_64BIT__
typedef atomic_type_aligned(long long,long long)				atomic_llong_t;
typedef atomic_type_aligned(unsigned long long,long long)	atomic_ullong_t;
#endif /* __ARCH_64BIT__ */

typedef union {
	alignas(void*) void * 			pointer;
	alignas(void*)	unsigned long	word;
} atomic_pointer_t;

typedef union {
	alignas(void*) const void * 			pointer;
	alignas(void*) const unsigned long	word;
} atomic_pointer_const_t;

typedef char * atomic_specifier atomic_char_ptr_t;
typedef const char * atomic_specifier atomic_char_ptr_const_t;

typedef unsigned char * atomic_specifier atomic_uchar_ptr_t;
typedef const unsigned char * atomic_specifier atomic_uchar_ptr_const_t;

typedef signed char * atomic_specifier atomic_schar_ptr_t;
typedef const signed char * atomic_specifier atomic_schar_ptr_const_t;

typedef atomic_type(wchar_t) atomic_wchar_t;

/* atomic_counter_t [0..MAX_ULONG] */
typedef union {
	alignas(long) unsigned long	value;
	atomic_ulong_t						word;
} atomic_counter_t;

#ifdef __ARCH_64BIT__
/* atomic_long_counter_t [0..MAX_ULLONG] */
typedef union {
	alignas(long long) unsigned long long	value;
	atomic_ullong_t								word;
} atomic_long_counter_t;
#endif /* __ARCH_64BIT__ */

/* atomic_index_t [MIN_LONG..MAX_LONG] */
typedef union {
	alignas(long) long				index;
	atomic_ulong_t						word;
} atomic_index_t;

#ifdef __ARCH_64BIT__
/* atomic_long_index_t [MIN_LONG..MAX_LONG] */
typedef union {
	alignas(long long) long	long	index;
	atomic_ullong_t					word;
} atomic_long_index_t;
#endif /* __ARCH_64BIT__ */

/* As per the C11 std library */
typedef atomic_bool_t	atomic_bool;
typedef atomic_char_t	atomic_char;
typedef atomic_schar_t	atomic_schar;
typedef atomic_uchar_t	atomic_uchar;
typedef atomic_short_t	atomic_sohrt;
typedef atomic_ushort_t	atomic_ushort;
typedef atomic_int_t		atomic_int;
typedef atomic_uint_t	atomic_uint;
typedef atomic_long_t	atomic_long;
typedef atomic_ulong_t	atomic_ulong;
#ifdef __ARCH_64BIT__
typedef atomic_llong_t	atomic_llong;
typedef atomic_ullong_t	atomic_ullong;
#endif /* __ARCH_64BIT__ */

typedef atomic_type(int8_t)	atomic_int8_t;
typedef atomic_type(uint8_t)	atomic_uint8_t;
typedef atomic_type(int16_t)	atomic_int16_t;
typedef atomic_type(uint16_t)	atomic_uint16_t;
typedef atomic_type(int32_t)	atomic_int32_t;
typedef atomic_type(uint32_t)	atomic_uint32_t;
#ifdef __ARCH_64BIT__
typedef atomic_type_aligned(int64_t,int64_t)		atomic_int64_t;
typedef atomic_type_aligned(uint64_t,int64_t)	atomic_uint64_t;
#endif /* __ARCH_64BIT__ */

typedef atomic_type(size_t)		atomic_size_t;
typedef atomic_type(ptrdiff_t)	atomic_ptrdiff_t;

/*
 * The followings might be defined by the compiler
 */

#ifndef __ATOMIC_RELAXED
#define __ATOMIC_RELAXED 0
#endif /* __ATOMIC_RELAXED */

#ifndef __ATOMIC_CONSUME
#define __ATOMIC_CONSUME 1
#endif /* __ATOMIC_CONSUME */

#ifndef __ATOMIC_ACQUIRE
#define __ATOMIC_ACQUIRE 2
#endif /* __ATOMIC_ACQUIRE */

#ifndef __ATOMIC_RELEASE
#define __ATOMIC_RELEASE 3
#endif /* __ATOMIC_RELEASE */

#ifndef __ATOMIC_ACQ_REL
#define __ATOMIC_ACQ_REL 4
#endif /* __ATOMIC_ACQ_REL */

#ifndef __ATOMIC_SEQ_CST
#define __ATOMIC_SEQ_CST 5
#endif /* __ATOMIC_SEQ_CST */

/*
 * Memory ordering parameters
 * ---------------------------------------------------------------------------------------------------------------
 *
 * (-) memory_order_relaxed - Atomic operations tagged memory_order_relaxed are not synchronization operations;
 * they do not impose an order among concurrent memory accesses. They only guarantee atomicity and
 * modification order consistency.
 *
 * (-) memory_order_seq_cst - Atomic operations tagged memory_order_seq_cst not only order memory the same way
 * as release/acquire ordering (everything that happened-before a store in one thread becomes a visible side
 * effect in the thread that did a load), but also establish a single total modification order of all atomic
 * operations that are so tagged.
 *
 * (-) memory_order_release/_acquire - If an atomic store in thread A is tagged memory_order_release and an atomic
 * load in thread B from the same variable is tagged memory_order_acquire, all memory writes (non-atomic and relaxed
 * atomic) that happened-before the atomic store from the point of view of thread A, become visible side-effects in
 * thread B, that is, once the atomic load is completed, thread B is guaranteed to see everything thread A wrote to
 * memory. The synchronization is established only between the threads releasing and acquiring the same atomic
 * variable. Other threads can see different order of memory accesses than either or both of the synchronized threads.
 * On strongly-ordered systems (x86, SPARC TSO, IBM mainframe), release-acquire ordering is automatic for the majority
 * of operations. No additional machine instructions are issued for this synchronization mode, only certain compiler
 * optimizations are affected (e.g. the compiler is prohibited from moving non-atomic stores past the atomic
 * store-release or perform non-atomic loads earlier than the atomic load-acquire). On weakly-ordered systems (ARM,
 * Itanium, PowerPC), special CPU load or memory fence instructions have to be used.
 */

/* memory ordering constaints */
typedef enum {
	atomic_memory_order_relaxed = __ATOMIC_RELAXED,		/* weak consisteny (relaxed memory ordering) */
	atomic_memory_order_consume = __ATOMIC_CONSUME,
	atomic_memory_order_acquire = __ATOMIC_ACQUIRE,
	atomic_memory_order_release = __ATOMIC_RELEASE,
	atomic_memory_order_acq_rel = __ATOMIC_ACQ_REL,
	atomic_memory_order_seq_cst = __ATOMIC_SEQ_CST		/* sequential consistency (strong memory ordering) */
} atomic_memory_order;

typedef struct
{
  alignas(long) unsigned char value;
} atomic_flag;

#define ATOMIC_FLAG_INIT	{ 0 }

#define atomic_flag_test_and_set(ptr)	__atomic_test_and_set ((ptr), __ATOMIC_SEQ_CST)
#define atomic_flag_test_and_set_explicit(ptr,memorder)	__atomic_test_and_set ((ptr), (memorder))

#define atomic_flag_clear(ptr)	__atomic_clear ((ptr), __ATOMIC_SEQ_CST)
#define atomic_flag_clear_explicit(ptr,memorder)	__atomic_clear ((ptr), (memorder))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_ATOMIC_TYPES_H__ */
