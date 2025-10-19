
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    stdkeywords.h                                                                   **
 **  Description: Define some advanced C11 keywords in case the compiler's support is laking      **
 **               some of them.                                                                   **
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

#if !defined ( __SYBSILONII_TOOLS_COMPILER_STDKEYWORDS_H__ )
#define __SYBSILONII_TOOLS_COMPILER_STDKEYWORDS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <compiler/keywords.h>

#if defined(__GNUC__) && __GNUC__ < 5
#	define _Generic(x,...) (x)
#else
#	undef generic_symbol_selector
#	define generic_symbol_selector(x,...) _Generic(x, __VA_ARGS__)
#endif /* __GNUC__ */

#define alignas _Alignas
#define alignof _Alignof

#ifndef _Static_assert_struct_layout
#	warning WARNING: _Static_assert_struct_layout is not defined by your compiler vendor so data layout could not be verified.
#	define _Static_assert_struct_layout(type, member, expected)
#endif /* _Static_assert_layout */

#ifndef _Static_assert_type_layout
#	define _Static_assert_type_layout _Static_assert_struct_layout
#endif /* _Static_assert_type_layout */

#ifndef _Static_assert_struct_sizeof
#	define _Static_assert_struct_sizeof(type, expected)																		\
	_Static_assert(sizeof(type) == expected, 																						\
						"The size of the structure `" #type "` has incompatible size with target architecture")
#endif /* _Static_assert_struct_sizeof */

#ifndef _Static_assert_type_sizeof
#	define _Static_assert_type_sizeof _Static_assert_struct_sizeof
#endif /* _Static_assert_type_sizeof */

#ifndef _Static_assert_member_sizeof
#	define _Static_assert_member_sizeof(member, type, size)																								\
	_Static_assert(sizeof(((type*)0)->member) == size, 																									\
						"The size of the member `" #member "` of struct `" #type "` mismatches the expected size of " #size " bytes")
#endif /* _Static_assert_member_sizeof */

#ifndef _Static_assert_struct_alignment
#	define _Static_assert_struct_alignment(type, expected)																							\
	_Static_assert(alignof(type) == expected, 																											\
						"The alignment of the structure `" #type "` has incompatible alignment boundary with target architecture")
#endif /* _Static_assert_struct_alignment */

#ifndef _Static_assert_struct_alignment_at_least
#	define _Static_assert_struct_alignment_at_least(type, expected)												\
	_Static_assert(alignof(type) >= expected, 																			\
						"The alignment of the structure `" #type "` has to be at least `" #expected "`")
#endif /* _Static_assert_struct_alignment_at_least */

#ifndef _Static_assert_type_alignment
#	define _Static_assert_type_alignment _Static_assert_struct_alignment
#endif /* _Static_assert_type_alignment */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TOOLS_COMPILER_STDKEYWORDS_H__ */
