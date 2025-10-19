
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ctype.h                                                                         **
 **  Description: Header file for C characters helper functions (isalnum, isalpha, etc.)          **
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

#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_GNU_CTYPE_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_GNU_CTYPE_H__ __FILE__

/* isalnum */
#define __compiler_builtin_isalnum	__builtin_isalnum
#define __COMPILER_HAS_BUILTIN_ISALNUM_FUNCTION__

/* isalpha */
#define __compiler_builtin_isalpha	__builtin_isalpha
#define __COMPILER_HAS_BUILTIN_ISALPHA_FUNCTION__

/* iscntrl */
#define __compiler_builtin_iscntrl	__builtin_iscntrl
#define __COMPILER_HAS_BUILTIN_ISCNTRL_FUNCTION__

/* isdigit */
#define __compiler_builtin_isdigit	__builtin_isdigit
#define __COMPILER_HAS_BUILTIN_ISDIGIT_FUNCTION__

/* isgraph */
#define __compiler_builtin_isgraph	__builtin_isgraph
#define __COMPILER_HAS_BUILTIN_ISGRAPH_FUNCTION__

/* isupper */
#define __compiler_builtin_isupper	__builtin_isupper
#define __COMPILER_HAS_BUILTIN_ISUPPER_FUNCTION__

/* islower */
#define __compiler_builtin_islower	__builtin_islower
#define __COMPILER_HAS_BUILTIN_ISLOWER_FUNCTION__

/* isprint */
#define __compiler_builtin_isprint	__builtin_isprint
#define __COMPILER_HAS_BUILTIN_ISPRINT_FUNCTION__

/* ispunct */
#define __compiler_builtin_ispunct	__builtin_ispunct
#define __COMPILER_HAS_BUILTIN_ISPUNCT_FUNCTION__

/* isspace */
#define __compiler_builtin_isspace	__builtin_isspace
#define __COMPILER_HAS_BUILTIN_ISSPACE_FUNCTION__

/* isxdigit */
#define __compiler_builtin_isxdigit	__builtin_isxdigit
#define __COMPILER_HAS_BUILTIN_ISXDIGIT_FUNCTION__

/* toupper */
#define __compiler_builtin_toupper	__builtin_toupper
#define __COMPILER_HAS_BUILTIN_TOUPPER_FUNCTION__

/* tolower */
#define __compiler_builtin_tolower	__builtin_tolower
#define __COMPILER_HAS_BUILTIN_TOLOWER_FUNCTION__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_COMPILER_VENDOR_GNU_CTYPE_H__ */
