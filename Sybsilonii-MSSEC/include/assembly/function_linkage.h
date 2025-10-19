
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    function_linkage.h                                                              **
 **  Description: Macros and symbol definitions for assembler to support FFI (Foreign Function    **
 **               Interface) linkage between C/C++ code and assembly.                             **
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

#if !defined ( __SYBSILONII_SYSTEM_FUNCTION_LINKAGE_H__ )
#define __SYBSILONII_SYSTEM_FUNCTION_LINKAGE_H__ __FILE__

#include <compiler/function_linkage.h>

#ifdef __ASSEMBLY__

#define PROC_PRIVATE_ENTRY(proc) 	\
	.type proc, @function;				\
	proc:
#define END_PRIVATE_PROC(proc)

#define PROC_GLOBAL_ENTRY(proc) 	\
	.global proc;						\
	.type proc, @function;			\
	proc:
#define END_GLOBAL_PROC(proc)

#define PROC_ENTRY(proc) PROC_GLOBAL_ENTRY(proc)
#define PROC_ENTRY_INLINE(proc) PROC_ENTRY(proc)
#define END_PROC(proc) END_GLOBAL_PROC(proc)

#define _C_LABEL(label) label
#define _ASM_LABEL(label) label

#ifndef asmlinkage
#	define asmlinkage
#endif

#ifndef __asmlinkage
#	define __asmlinkage
#endif

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_FUNCTION_LINKAGE_H__ */
