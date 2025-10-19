
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: debugging/overflow/multiplication.h                                                **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_DEBUGGING_OVERFLOW_MULTIPLICATION_H__ )
#define __SYBSILONII_DEBUGGING_OVERFLOW_MULTIPLICATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <limits.h>
#include <architecture/check_arch.h>
#include <debug/debug_trace_print.h>

/* ---------------------------------------------------------------------------------------------------- */

#define __debug_multiplication_overflow_message_format(_type)	\
		"ERROR: The multiplication of ‘%s’ (%lu) with ‘%s’ (%lu) overflow its " # _type " target operand! " __CONSOLE_ENDL

/* signed char
 */
#ifdef __ARCH_HAS_SIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK
#	define __schar_check_for_multiplication_overflow(a,b)		__arch_schar_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_SIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK)
#	define __schar_check_for_multiplication_overflow(a,b)		__compiler_schar_check_for_multiplication_overflow((a),(b))
#else /* !__ARCH_HAS_SIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_SIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK */
#	define __schar_check_for_multiplication_overflow(_a,_b)									\
		__imp_schar_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_schar_check_for_multiplication_overflow (const signed char a, const signed char b, const char* sa, const char* sb)
{
	const signed char mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(signed char), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(signed char), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_SIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK */

/* short
 */
#ifdef __ARCH_HAS_SHORT_MULTIPLICATION_OVERFLOW_CHECK
#	define __short_check_for_multiplication_overflow(a,b)		__arch_short_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_SHORT_MULTIPLICATION_OVERFLOW_CHECK)
#	define __short_check_for_multiplication_overflow(a,b)		__compiler_short_check_for_multiplication_overflow((a),(b))
#else	/* !__ARCH_HAS_SHORT_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_SHORT_MULTIPLICATION_OVERFLOW_CHECK */
#	define __short_check_for_multiplication_overflow(_a,_b)									\
		__imp_short_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_short_check_for_multiplication_overflow (const short a, const short b, const char* sa, const char* sb)
{
	const short mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(short), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(short), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_SHORT_MULTIPLICATION_OVERFLOW_CHECK */

/* int
 */
#ifdef __ARCH_HAS_INT_MULTIPLICATION_OVERFLOW_CHECK
#	define __int_check_for_multiplication_overflow(a,b)		__arch_int_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_INT_MULTIPLICATION_OVERFLOW_CHECK)
#	define __int_check_for_multiplication_overflow(a,b)		__compiler_int_check_for_multiplication_overflow((a),(b))
#else	/* !__ARCH_HAS_INT_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_INT_MULTIPLICATION_OVERFLOW_CHECK */
#	define __int_check_for_multiplication_overflow(_a,_b)									\
		__imp_int_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_int_check_for_multiplication_overflow (const int a, const int b, const char* sa, const char* sb)
{
	const int mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(int), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(int), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_INT_MULTIPLICATION_OVERFLOW_CHECK */

/* long
 */
#ifdef __ARCH_HAS_LONG_MULTIPLICATION_OVERFLOW_CHECK
#	define __long_check_for_multiplication_overflow(a,b)		__arch_long_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_LONG_MULTIPLICATION_OVERFLOW_CHECK)
#	define __long_check_for_multiplication_overflow(a,b)		__compiler_long_check_for_multiplication_overflow((a),(b))
#else	/* !__ARCH_HAS_LONG_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_LONG_MULTIPLICATION_OVERFLOW_CHECK */
#	define __long_check_for_multiplication_overflow(_a,_b)									\
		__imp_long_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_long_check_for_multiplication_overflow (const long a, const long b, const char* sa, const char* sb)
{
	const long mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(long), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(long), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_LONG_MULTIPLICATION_OVERFLOW_CHECK */

/* llong
 */
#ifdef __ARCH_HAS_LLONG_MULTIPLICATION_OVERFLOW_CHECK
#	define __llong_check_for_multiplication_overflow(a,b)		__arch_llong_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_LLONG_MULTIPLICATION_OVERFLOW_CHECK)
#	define __llong_check_for_multiplication_overflow(a,b)		__compiler_llong_check_for_multiplication_overflow((a),(b))
#else	/* !__ARCH_HAS_LLONG_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_LLONG_MULTIPLICATION_OVERFLOW_CHECK */
#	define __llong_check_for_multiplication_overflow(_a,_b)									\
		__imp_llong_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_llong_check_for_multiplication_overflow (const long long a, const long long b, const char* sa, const char* sb)
{
	const long long mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(long long), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(long long), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_LLONG_MULTIPLICATION_OVERFLOW_CHECK */

/* unsigned char
 */
#ifdef __ARCH_HAS_UNSIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK
#	define __uchar_check_for_multiplication_overflow(a,b)		__arch_uchar_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_UNSIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK)
#	define __uchar_check_for_multiplication_overflow(a,b)		__compiler_uchar_check_for_multiplication_overflow((a),(b))
#else /* !__ARCH_HAS_UNSIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_UNSIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK */
#	define __uchar_check_for_multiplication_overflow(_a,_b)									\
		__imp_uchar_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_uchar_check_for_multiplication_overflow (const unsigned char a, const unsigned char b, const char* sa, const char* sb)
{
	const unsigned char mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned char), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned char), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_UNSIGNED_CHAR_MULTIPLICATION_OVERFLOW_CHECK */

/* unsigned short
 */
#ifdef __ARCH_HAS_UNSIGNED_SHORT_MULTIPLICATION_OVERFLOW_CHECK
#	define __ushort_check_for_multiplication_overflow(a,b)		__arch_ushort_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_UNSIGNED_SHORT_MULTIPLICATION_OVERFLOW_CHECK)
#	define __ushort_check_for_multiplication_overflow(a,b)		__compiler_ushort_check_for_multiplication_overflow((a),(b))
#else /* !__ARCH_HAS_UNSIGNED_SHORT_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_UNSIGNED_SHORT_MULTIPLICATION_OVERFLOW_CHECK */
#	define __ushort_check_for_multiplication_overflow(_a,_b)									\
		__imp_ushort_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_ushort_check_for_multiplication_overflow (const unsigned short a, const unsigned short b, const char* sa, const char* sb)
{
	const unsigned short mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned short), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned short), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_UNSIGNED_SHORT_MULTIPLICATION_OVERFLOW_CHECK */

/* unsigned int
 */
#ifdef __ARCH_HAS_UNSIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK
#	define __uint_check_for_multiplication_overflow(a,b)		__arch_uint_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_UNSIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK)
#	define __uint_check_for_multiplication_overflow(a,b)		__compiler_uint_check_for_multiplication_overflow((a),(b))
#else /* !__ARCH_HAS_UNSIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_UNSIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK */
#	define __uint_check_for_multiplication_overflow(_a,_b)									\
		__imp_uint_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_uint_check_for_multiplication_overflow (const unsigned int a, const unsigned int b, const char* sa, const char* sb)
{
	const unsigned int mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned int), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned int), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_UNSIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK */

/* unsigned long
 */
#ifdef __ARCH_HAS_UNSIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK
#	define __ulong_check_for_multiplication_overflow(a,b)		__arch_ulong_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_UNSIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK)
#	define __ulong_check_for_multiplication_overflow(a,b)		__compiler_ulong_check_for_multiplication_overflow((a),(b))
#else /* !__ARCH_HAS_UNSIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_UNSIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK */
#	define __ulong_check_for_multiplication_overflow(_a,_b)									\
		__imp_ulong_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_ulong_check_for_multiplication_overflow (const unsigned long a, const unsigned long b, const char* sa, const char* sb)
{
	const unsigned long mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned long), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned long), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_UNSIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK */

/* unsigned long long
 */
#ifdef __ARCH_HAS_UNSIGNED_LLONG_MULTIPLICATION_OVERFLOW_CHECK
#	define __ullong_check_for_multiplication_overflow(a,b)		__arch_ullong_check_for_multiplication_overflow((a),(b))
#elif defined(__COMPILER_HAS_UNSIGNED_LLONG_MULTIPLICATION_OVERFLOW_CHECK)
#	define __ullong_check_for_multiplication_overflow(a,b)		__compiler_ullong_check_for_multiplication_overflow((a),(b))
#else /* !__ARCH_HAS_UNSIGNED_LLONG_MULTIPLICATION_OVERFLOW_CHECK && !__COMPILER_HAS_UNSIGNED_LLONG_MULTIPLICATION_OVERFLOW_CHECK */
#	define __ullong_check_for_multiplication_overflow(_a,_b)									\
		__imp_ullong_check_for_multiplication_overflow((_a), (_b), (#_a), (#_b))

static inline bool
__imp_ullong_check_for_multiplication_overflow (const unsigned long long a, const unsigned long long b, const char* sa, const char* sb)
{
	const unsigned long long mult = a * b;

	if ( a == 0 || b == 0 ) {
		if ( likely ( mult == 0 ) ) return false;
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned long long), sa, a, sb, b);
		return true;
	} else if ( unlikely ( !((mult / a) == b && (mult / b) == a) ) ) {
		debug_printf_trace(__debug_multiplication_overflow_message_format(unsigned long long), sa, a, sb, b);
		return true;
	}

	return false;
}
#endif /* __ARCH_HAS_UNSIGNED_LLONG_MULTIPLICATION_OVERFLOW_CHECK */

/* type generic
 */

#define __check_for_multiplication_overflow(_a,_b)	\
	_Generic((_a), 																																															\
		signed char	: __schar_check_for_multiplication_overflow((_a), (_b)),	unsigned char			: __uchar_check_for_multiplication_overflow((_a), (_b)),			\
		short			: __short_check_for_multiplication_overflow((_a), (_b)),	unsigned short			: __ushort_check_for_multiplication_overflow((_a), (_b)),		\
		int			: __int_check_for_multiplication_overflow((_a), (_b)),	unsigned int			: __uint_check_for_multiplication_overflow((_a), (_b)),			\
		long			: __long_check_for_multiplication_overflow((_a), (_b)),	unsigned long			: __ulong_check_for_multiplication_overflow((_a), (_b)),			\
		long long	: __llong_check_for_multiplication_overflow((_a), (_b)),	unsigned long long	: __ullong_check_for_multiplication_overflow((_a), (_b))			\
	)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DEBUGGING_OVERFLOW_MULTIPLICATION_H__ */
