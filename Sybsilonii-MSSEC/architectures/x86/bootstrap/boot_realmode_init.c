
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    boot_realmode.c                                                                 **
 **  Description: x86 realmode-specific boot initialization in C environment.                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#undef STANDALONE

#include <types.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <error-handling/error.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include "include/realmode.h"
#include "include/printf.h"
#include "include/console.h"

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern __x86_bootstrap_parameters_t x86_bootstrap_parameters;

/*
 * NOTE: The code in this file is executed in realmode!
 * So not all functions are callable and not all services are available.
 * Pay attention to the whole function-call chain to ensure all called
 * functions in the tree are indeed allowed while in realmode.
 */

status_code_t probe_memory_map (BIOS_MemoryMap_table_t *const memory_map_tbl);

status_code_t
boot_realmode_init (void)
{
#ifdef CONFIG_BOOTSTRAP_DEBUG
	__Console_PrintMessage("DEBUG: BOOT: Realmode C environment initialized. " __CONSOLE_ENDL);
#endif /* CONFIG_BOOTSTRAP_DEBUG */

	__Console_PrintMessage(__CONSOLE_ENDL "Probing the BIOS firmware for physical memory map... ");
	probe_memory_map(&x86_bootstrap_parameters.BIOS_MemoryMap_Table);
	__Console_PrintMessage("OK " __CONSOLE_ENDL);

	return Status_Code_OK;
}

status_code_t
probe_memory_map (BIOS_MemoryMap_table_t *const memory_map_tbl)
{
	if ( unlikely ( memory_map_tbl == NULL ) )
		return Status_Code_ERROR_Invalid_Argument;

	bios_MemoryMap_SMAP_entry_t smap_entry = { 0 };
	size_t n_bytes = 0, tbl_size = 0;

	for (
		size_t index = 0;
		__bios_GetMemoryMap_entry (&smap_entry, &n_bytes, index) == 0;
		++index )
	{
		if ( (n_bytes > 20 && !(smap_entry.ACPI & 0x1)) || n_bytes == 0 ) continue;
		if ( tbl_size >= array_capacity(memory_map_tbl->map) ) break;

		const uint64_t	base_addr = smap_entry.base_low | (uint64_t)smap_entry.base_high << 32;
		const uint64_t	mem_size = smap_entry.length_low | (uint64_t)smap_entry.length_high << 32;

		memory_map_tbl->map[tbl_size].base	= base_addr;
		memory_map_tbl->map[tbl_size].size	= mem_size;
		memory_map_tbl->map[tbl_size].type	= smap_entry.type;
		tbl_size++;
	}

	memory_map_tbl->size = tbl_size;

	return Status_Code_OK;
}

extern void
__Console_PrintMessage (const char* str)
{
	__bios_Console_PrintMessage(str);
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	__UART_SendMessage(str);
#endif
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
