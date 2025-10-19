
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    compiler.h                                                                      **
 **  Description: Master header file for compiler-specific configuration and macros.              **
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

#if !defined ( __SYBSILONII_COMPILER_H__ )
#define __SYBSILONII_COMPILER_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <compiler/keywords.h>
#include <compiler/function_linkage.h>
#include <compiler/features.h>
#include <compiler/builtins.h>
#include <compiler/optimizations.h>
#include <architecture/compiler.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef READ_FORCED
#	define READ_FORCED(_x)	(* ((const volatile typeof(_x) *) &(_x)))
#endif /* READ_FORCED */

#ifndef WRITE_FORCED
#	define WRITE_FORCED(_x)	(* ((volatile typeof(_x) *) &(_x)))
#endif /* WRITE_FORCED */

/* IN: Hint that an argument will be read only. */
#ifndef IN
#	define IN
#endif /* !IN */

/* OUT: Hint that an argument will be written to. */
#ifndef OUT
#	define OUT
#endif /* !OUT */

/* OUT: Hint that an argument will be both read from and written to. */
#ifndef INOUT
#	define INOUT
#endif /* !INOUT */

/* OUT: Hint that an argument is an optional and can its parameter can be NULL */
#ifndef OPTIONAL
#	define OPTIONAL
#endif /* !OPTIONAL */

/* __mmio: Hint that a pointer with this qualifier points to a Memory-Mapped I/O */
#ifndef __mmio
#	define __mmio
#endif /* !__mmio */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_COMPILER_H__ */
