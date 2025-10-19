
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    compiler/vendors/gnu/compiler/builtins/overflow.h                               **
 **  Description: cache management function using the compiler's builtin functions if they are    **
 **               available by the compiler.                                                      **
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
#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_GNU_OVERFLOW_CHECK_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_GNU_OVERFLOW_CHECK_H__ __FILE__

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <architecture/check_arch.h>

/* --------------------------------------------------------------------------------------------------- */

/* _______________________________________________________________________________________________________________________________________
 * Addition
 */

/* int
 */
#define __COMPILER_HAS_SIGNED_INT_ADDITION_OVERFLOW_CHECK
static inline bool __imp_compiler_sint_check_for_addition_overflow(int a, int b)
	{ int temp; return __builtin_sadd_overflow(a, b, &temp); }
#define 	__compiler_sint_check_for_addition_overflow(a,b)	__imp_compiler_sint_check_for_addition_overflow((a),(b))

/* long
 */
#define __COMPILER_HAS_SIGNED_LONG_ADDITION_OVERFLOW_CHECK
static inline bool __imp_compiler_slong_check_for_addition_overflow(long a, long b)
	{ long temp; return __builtin_saddl_overflow(a, b, &temp); }
#define 	__compiler_slong_check_for_addition_overflow(a,b)	__imp_compiler_slong_check_for_addition_overflow((a),(b))

/* long long
 */
#define __COMPILER_HAS_SIGNED_LONG_LONG_ADDITION_OVERFLOW_CHECK
static inline bool __imp_compiler_sllong_check_for_addition_overflow(long long a, long long b)
	{ long long temp; return __builtin_saddll_overflow(a, b, &temp); }
#define 	__compiler_sllong_check_for_addition_overflow(a,b)	__imp_compiler_sllong_check_for_addition_overflow((a),(b))

/* unsigned int
 */
#define __COMPILER_HAS_UNSIGNED_INT_ADDITION_OVERFLOW_CHECK
static inline bool __imp_compiler_uint_check_for_addition_overflow(int a, int b)
	{ unsigned int temp; return __builtin_uadd_overflow(a, b, &temp); }
#define 	__compiler_uint_check_for_addition_overflow(a,b)	__imp_compiler_uint_check_for_addition_overflow((a),(b))

/* unsigned long
 */
#define __COMPILER_HAS_UNSIGNED_LONG_ADDITION_OVERFLOW_CHECK
static inline bool __imp_compiler_ulong_check_for_addition_overflow(long a, long b)
	{ unsigned long temp; return __builtin_uaddl_overflow(a, b, &temp); }
#define 	__compiler_ulong_check_for_addition_overflow(a,b)	__imp_compiler_ulong_check_for_addition_overflow((a),(b))

/* unsigned long long
 */
#define __COMPILER_HAS_UNSIGNED_LONG_LONG_ADDITION_OVERFLOW_CHECK
static inline bool __imp_compiler_ullong_check_for_addition_overflow(long long a, long long b)
	{ unsigned long long temp; return __builtin_uaddll_overflow(a, b, &temp); }
#define 	__compiler_ullong_check_for_addition_overflow(a,b)	__imp_compiler_ullong_check_for_addition_overflow((a),(b))

/* _______________________________________________________________________________________________________________________________________
 * Multiplication
 */

/* int
 */
#define __COMPILER_HAS_SIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK
static inline bool __imp_compiler_sint_check_for_multiplication_overflow(int a, int b)
	{ int temp; return __builtin_smul_overflow(a, b, &temp); }
#define 	__compiler_sint_check_for_multiplication_overflow(a,b)	__imp_compiler_sint_check_for_multiplication_overflow((a),(b))

/* long
 */
#define __COMPILER_HAS_SIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK
static inline bool __imp_compiler_slong_check_for_multiplication_overflow(long a, long b)
	{ long temp; return __builtin_smull_overflow(a, b, &temp); }
#define 	__compiler_slong_check_for_multiplication_overflow(a,b)	__imp_compiler_slong_check_for_multiplication_overflow((a),(b))

/* long long
 */
#define __COMPILER_HAS_SIGNED_LONG_LONG_MULTIPLICATION_OVERFLOW_CHECK
static inline bool __imp_compiler_sllong_check_for_multiplication_overflow(long long a, long long b)
	{ long long temp; return __builtin_smulll_overflow(a, b, &temp); }
#define 	__compiler_sllong_check_for_multiplication_overflow(a,b)	__imp_compiler_sllong_check_for_multiplication_overflow((a),(b))

/* unsigned int
 */
#define __COMPILER_HAS_UNSIGNED_INT_MULTIPLICATION_OVERFLOW_CHECK
static inline bool __imp_compiler_uint_check_for_multiplication_overflow(int a, int b)
	{ unsigned int temp; return __builtin_umul_overflow(a, b, &temp); }
#define 	__compiler_uint_check_for_multiplication_overflow(a,b)	__imp_compiler_uint_check_for_multiplication_overflow((a),(b))

/* unsigned long
 */
#define __COMPILER_HAS_UNSIGNED_LONG_MULTIPLICATION_OVERFLOW_CHECK
static inline bool __imp_compiler_ulong_check_for_multiplication_overflow(long a, long b)
	{ unsigned long temp; return __builtin_umull_overflow(a, b, &temp); }
#define 	__compiler_ulong_check_for_multiplication_overflow(a,b)	__imp_compiler_ulong_check_for_multiplication_overflow((a),(b))

/* unsigned long long
 */
#define __COMPILER_HAS_UNSIGNED_LONG_LONG_MULTIPLICATION_OVERFLOW_CHECK
static inline bool __imp_compiler_ullong_check_for_multiplication_overflow(long long a, long long b)
	{ unsigned long long temp; return __builtin_umulll_overflow(a, b, &temp); }
#define 	__compiler_ullong_check_for_multiplication_overflow(a,b)	__imp_compiler_ullong_check_for_multiplication_overflow((a),(b))

/* _______________________________________________________________________________________________________________________________________
 * Subtraction
 */

/* int
 */
#define __COMPILER_HAS_SIGNED_INT_SUBTRACTION_OVERFLOW_CHECK
static inline bool __imp_compiler_sint_check_for_subtraction_overflow(int a, int b)
	{ int temp; return __builtin_sadd_overflow(a, b, &temp); }
#define 	__compiler_sint_check_for_subtraction_overflow(a,b)	__imp_compiler_sint_check_for_subtraction_overflow((a),(b))

/* long
 */
#define __COMPILER_HAS_SIGNED_LONG_SUBTRACTION_OVERFLOW_CHECK
static inline bool __imp_compiler_slong_check_for_subtraction_overflow(long a, long b)
	{ long temp; return __builtin_saddl_overflow(a, b, &temp); }
#define 	__compiler_slong_check_for_subtraction_overflow(a,b)	__imp_compiler_slong_check_for_subtraction_overflow((a),(b))

/* long long
 */
#define __COMPILER_HAS_SIGNED_LONG_LONG_SUBTRACTION_OVERFLOW_CHECK
static inline bool __imp_compiler_sllong_check_for_subtraction_overflow(long long a, long long b)
	{ long long temp; return __builtin_saddll_overflow(a, b, &temp); }
#define 	__compiler_sllong_check_for_subtraction_overflow(a,b)	__imp_compiler_sllong_check_for_subtraction_overflow((a),(b))

/* unsigned int
 */
#define __COMPILER_HAS_UNSIGNED_INT_SUBTRACTION_OVERFLOW_CHECK
static inline bool __imp_compiler_uint_check_for_subtraction_overflow(int a, int b)
	{ unsigned int temp; return __builtin_uadd_overflow(a, b, &temp); }
#define 	__compiler_uint_check_for_subtraction_overflow(a,b)	__imp_compiler_uint_check_for_subtraction_overflow((a),(b))

/* unsigned long
 */
#define __COMPILER_HAS_UNSIGNED_LONG_SUBTRACTION_OVERFLOW_CHECK
static inline bool __imp_compiler_ulong_check_for_subtraction_overflow(long a, long b)
	{ unsigned long temp; return __builtin_uaddl_overflow(a, b, &temp); }
#define 	__compiler_ulong_check_for_subtraction_overflow(a,b)	__imp_compiler_ulong_check_for_subtraction_overflow((a),(b))

/* unsigned long long
 */
#define __COMPILER_HAS_UNSIGNED_LONG_LONG_SUBTRACTION_OVERFLOW_CHECK
static inline bool __imp_compiler_ullong_check_for_subtraction_overflow(long long a, long long b)
	{ unsigned long long temp; return __builtin_uaddll_overflow(a, b, &temp); }
#define 	__compiler_ullong_check_for_subtraction_overflow(a,b)	__imp_compiler_ullong_check_for_subtraction_overflow((a),(b))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_COMPILER_VENDOR_GNU_OVERFLOW_CHECK_H__ */
