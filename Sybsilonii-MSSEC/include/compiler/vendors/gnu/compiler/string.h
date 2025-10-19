
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.h                                                                        **
 **  Description: Define string manipulation primitives using the compiler's builtin functions if **
 **               they are available.                                                             **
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

#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_GNU_STRING_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_GNU_STRING_H__ __FILE__

#if defined(__GNUC__) && !defined( __GNUC_PREREQ__)
#ifdef __GNUC_PREREQ
#define __GNUC_PREREQ__(m, n) __GNUC_PREREQ(m, n)
#else
#define __GNUC_PREREQ__(m, n) 1
#endif
#endif /* defined(__GNUC__) && !defined( __GNUC_PREREQ__) */

#if defined(__GNUC__)
#	if __GNUC_PREREQ__(2, 95)

/* memcpy */
#		define __compile_builtin_memcpy(d,s,l)		__builtin_memcpy(d,s,l)
#		define __COMPILER_HAS_BUILTIN_MEMCPY__

/* memmove */
#		define __compiler_builtin_memmove(d,s,l)	__builtin_memmove(d,s,l)
#		define __COMPILER_HAS_BUILTIN_MEMMOVE__

/* memcmp */
#		define __compiler_builtin_memcmp(s1,s2,l)	__builtin_memcmp(s1,s2,l)
#		define __COMPILER_HAS_BUILTIN_MEMCMP__

/* memset */
#		define __compiler_builtin_memset(s,c,l)	__builtin_memset(s,c,l)
#		define __COMPILER_HAS_BUILTIN_MEMSET__

/* strncpy */
#		define __compiler_builtin_strncpy(d,s,l)		__builtin_strncpy(d,s,l)
#		define __COMPILER_HAS_BUILTIN_STRNCPY_FUNCTION__

/* strncmp */
#		define __compiler_builtin_strncmp(a,b,l)		__builtin_strncmp(a,b,l)
#		define __COMPILER_HAS_BUILTIN_STRNCMP_FUNCTION__

/* strlen */
#		define __compiler_builtin_strlen(a)				__builtin_strlen(a)
#		define __COMPILER_HAS_BUILTIN_STRLEN_FUNCTION__

/* snprintf */
#		define __compiler_builtin_snprintf(d,l,...)	__builtin_snprintf(d,l,__VA_ARGS__)
#		define __COMPILER_HAS_BUILTIN_SNPRINTF_FUNCTION__

/* vsnprintf */
#		define __compiler_builtin_vsnprintf(d,l,...)	__builtin_vsnprintf(d,l,__VA_ARGS__)
#		define __COMPILER_HAS_BUILTIN_VSNPRINTF_FUNCTION__

/* sscanf */
#		define __compiler_builtin_sscanf(d,f,...)		__builtin_sscanf(d,f,__VA_ARGS__)
#		define __COMPILER_HAS_BUILTIN_SSCANF_FUNCTION__

/* vsscanf */
#		define __compiler_builtin_vsscanf(d,f,...)	__builtin_vsscanf(d,f,__VA_ARGS__)
#		define __COMPILER_HAS_BUILTIN_VSSCANF_FUNCTION__

#		if __GNUC_PREREQ__(3, 0)

/* strncat */
#			define __compiler_builtin_strncat(d,s,n)	__builtin_strncat(d,s,n)
#			define __COMPILER_HAS_BUILTIN_STRNCAT_FUNCTION__

/* strcspn */
#			define __compiler_builtin_strcspn(d,s)	__builtin_strcspn(d,s)
#			define __COMPILER_HAS_BUILTIN_STRCSPN_FUNCTION__

/* strstr */
#			define __compiler_builtin_strstr(d,s)	__builtin_strstr(d,s)
#			define __COMPILER_HAS_BUILTIN_STRSTR_FUNCTION__

/* strpbrk */
#			define __compiler_builtin_strpbrk(d,s)	__builtin_strpbrk(d,s)
#			define __COMPILER_HAS_BUILTIN_STRPBRK_FUNCTION__

/* strspn */
#			define __compiler_builtin_strspn(d,s)	__builtin_strspn(d,s)
#			define __COMPILER_HAS_BUILTIN_STRSTR_FUNCTION__

#		endif
#	endif
#endif /* __GNUC__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_COMPILER_VENDOR_GNU_STRING_H__ */
