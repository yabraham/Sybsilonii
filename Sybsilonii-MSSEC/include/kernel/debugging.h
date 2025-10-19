
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    debugging.h                                                                     **
 **  Description: Header file for including all Sybsilonii-defined debugging mechanisms.          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_KERNEL_DEBUGGING_H__ )
#define __SYBSILONII_KERNEL_DEBUGGING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <sysconfig.h>
#include <error-handling/status_information.h>
#include <machine/execution_contexts.h>
#include <system/configuration.h>
#include <system/byte_ordering.h>
#include <system/system_features.h>
#include <system/system_information.h>
#ifdef CONFIG_KERNEL_DEBUGGING_DWARF
#	include <debugging/dwarf.h>
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
#	include <debugging/eh_frame.h>
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */
#ifdef CONFIG_KERNEL_DEBUGGING_STACKTRACE
#	include <debugging/stacktrace.h>
#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */
#include <debugging.h>

/* --------------------------------------------------------------------------------------------------- */

#define BOOT_PRINTF_PREFIX_dbg					"DBG"
#define BOOT_PRINTF_PREFIX_CONTINUATION_dbg	"   "

#ifdef CONFIG_KERNEL_DEBUGGING_DWARF
#	ifdef CONFIG_KERNEL_DEBUGGING_STACKTRACE
__declare_static_percpu_type(dwarf_cfi_registers_table_t) _exceptions_stackunwind_regstable_t;
extern _exceptions_stackunwind_regstable_t _exceptions_stackunwind_regstable;
# endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */
extern void __init_debugging_DWARF_exception_context (const system_configuration_t *const sysconfig);
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_DEBUGGING_H__ */
