
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_parity.h                                                                 **
 **  Description: Defining bit parity machine primitives for returning the number of 1-bits in a  **
 **               number / bit-pattern modulo 2 coded in a way to allow more efficient            **
 **               implementation by the underlying architecture and compiler.                     **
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
#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_GNU_BITSOP_PARITY_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_GNU_BITSOP_PARITY_H__ __FILE__

/* bitparity - Returns the parity of a number (number of 1-bits modulo 2)
 */

/* GNU Compilers Collection (GCC) C/C++ Compiler
 * ---------------------------------------------------------------------------- */

#define __compiler_builtin_bitparity		__builtin_parity
#define __compiler_builtin_bitparity_l		__builtin_parityl
#define __compiler_builtin_bitparity_ll	__builtin_parityll
#define __COMPILER_HAS_BUILTIN_BITPARITY_FUNCTIONS__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_SYS_COMPILER_VENDOR_GNU_BITSOP_PARITY_H__ */
