
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    registers.h                                                                     **
 **  Description: Memory-mapped I/O manipulation primitives using the compiler's builtin in case  **
 **               supported by the compiler.                                                      **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_COMPILER_VENDOR_GNU_REGISTERS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_COMPILER_VENDOR_GNU_REGISTERS_H__ __FILE__

#ifndef __ASSEMBLY__

#define __COMPILER_HAS_BUILTIN_X86_READ_FSBASE_FUNCTION__
#define __COMPILER_HAS_BUILTIN_X86_READ_GSBASE_FUNCTION__
#define __COMPILER_HAS_BUILTIN_X86_WRITE_FSBASE_FUNCTION__
#define __COMPILER_HAS_BUILTIN_X86_WRITE_GSBASE_FUNCTION__

#ifdef __x86_64__
#	define __compiler_builtin_x86_read_fsbase_register()			__builtin_ia32_rdfsbase64()
#	define __compiler_builtin_x86_read_gsbase_register()			__builtin_ia32_rdgsbase64()
#	define __compiler_builtin_x86_write_fsbase_register(value)	_writefsbase_u64((value))
#	define __compiler_builtin_x86_write_gsbase_register(value)	_writegsbase_u64((value))
#else
#	define __compiler_builtin_x86_read_fsbase_register()			__builtin_ia32_rdfsbase32()
#	define __compiler_builtin_x86_read_gsbase_register()			__builtin_ia32_rdgsbase32()
#	define __compiler_builtin_x86_write_fsbase_register(value)	_writefsbase_u32((value))
#	define __compiler_builtin_x86_write_gsbase_register(value)	_writegsbase_u32((value))
#endif /* __x86_64__ */

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_COMPILER_VENDOR_GNU_REGISTERS_H__ */
