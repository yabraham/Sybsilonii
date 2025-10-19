
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_clz_ctz.h                                                                **
 **  Description: Define bits and bytes manipulation primitives using the compiler's builtin      **
 **               functions if they are available in the compiler.                                **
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

#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_GNU_BITSOP_CLZ_CTZ_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_GNU_BITSOP_CLZ_CTZ_H__ __FILE__

/* clz -  Returns the number of leading 0-bits in x, starting at the most significant bit position.
 * If x is 0, the result is undefined.
 */
/* ctz - Returns the number of trailing 0-bits in x, starting at the least significant bit position.
 * If x is 0, the result is undefined.
 */

/* GNU Compilers Collection (GCC) C/C++ Compiler
 * ---------------------------------------------------------------------------- */

#define __compiler_builtin_clz		__builtin_clz
#define __compiler_builtin_clz_l		__builtin_clzl
#define __compiler_builtin_clz_ll	__builtin_clzll
#define __COMPILER_HAS_BUILTIN_CLZ_FUNCTIONS__

#define __compiler_builtin_ctz		__builtin_ctz
#define __compiler_builtin_ctz_l		__builtin_ctzl
#define __compiler_builtin_ctz_ll	__builtin_ctzll
#define __COMPILER_HAS_BUILTIN_CTZ_FUNCTIONS__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_COMPILER_VENDOR_GNU_BITSOP_CLZ_CTZ_H__ */
