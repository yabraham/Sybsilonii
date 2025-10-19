
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel_symbols_table.h                                                          **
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

#if !defined ( __SYBSILONII_KERNEL_SYMBOLS_TABLE_H__ )
#define __SYBSILONII_KERNEL_SYMBOLS_TABLE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <library/formats/elf.h>
#include <classes/machine.h>
#include <classes/memory.h>
#include <symbols/ksymbols_table.h>
#include <symbols/ksymbols_directory.h>
#include <boot/kernel_bootstrap_parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern const unsigned long __kernel_symbols_table_start__;
extern const unsigned long __kernel_symbols_table_end__;

extern const unsigned long __kernel_symbols_table__;
extern const unsigned long __kernel_symbols_directory__;
extern const unsigned long __kernel_strings_table__;

extern symbols_directory_t __sys_kernel_symbols_directory;
extern symbols_table_t __sys_kernel_symbols_table;

extern status_t initialize_kernel_symbols_directory (const system_configuration_t *const sysconfig);
extern status_t initialize_kernel_symbols_table (const system_configuration_t *const sysconfig);

extern status_t initialize_kernel_section_symbols_table (const system_configuration_t *const sysconfig);

extern symbols_table_t __sys_kernel_core_symbols_table;
extern symbols_table_t __sys_kernel_library_symbols_table;
extern symbols_table_t __sys_kernel_hal_symbols_table;

extern __symbols_table_list_t __sys_kernel_exported_driver_symbols_tables;

extern symbols_table_t __sys_drivers_symbols_table;
extern symbols_directory_t __sys_drivers_symbols_directory;

extern void __format_symbol_for_printing (unsigned long pc, const char** name, unsigned int* offset, unsigned int* size);
static inline void __format_offending_function (unsigned long pc, const char** name, unsigned int* offset, unsigned int* size) { __format_symbol_for_printing(pc, name, offset, size); }
static inline void __format_inaccessible_data (unsigned long data, const char** name, unsigned int* offset, unsigned int* size) { __format_symbol_for_printing(data, name, offset, size); }

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_SYMBOLS_TABLE_H__ */
