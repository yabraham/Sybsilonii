
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    protected_mode_init.c                                                           **
 **  Description: x86 protected-mode-specific initialization in C environment.                    **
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

#include <types.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <error-handling/error.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include "include/utilities.h"
#include "include/console.h"

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern __x86_bootstrap_parameters_t x86_bootstrap_parameters;
extern void __arch_x86_init_boot_debug_IDT(void);

static const char* MemoryMap_SMAP_type_to_string (unsigned long type);

status_code_t
boot_protected_mode_init (void)
{
#ifdef CONFIG_BOOTSTRAP_DEBUG
	puts(DEBUG_MSG_PREFIX "BOOT: Protected mode C environment initialized. " __CONSOLE_ENDL);
#endif	/* CONFIG_BOOTSTRAP_DEBUG */

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	UART_Init(UART_CONSOLE_COMPORT, SIO_CONSOLE_BAUDRATE);
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */

	const BIOS_MemoryMap_table_t *const BIOS_MemoryMap_Table = &x86_bootstrap_parameters.BIOS_MemoryMap_Table;

	assert ( BIOS_MemoryMap_Table != NULL );

	uint64_t max_addr_value = 0;
	uint64_t max_size_value = 0;
	unsigned int uniform_type_length = 0;

	/*
	 * Go over all entries and calculate the widest column that will make printing them properly aligned
	 */
	for ( size_t index = 0; index < BIOS_MemoryMap_Table->size; ++index ) {
		const uint64_t	base_addr = BIOS_MemoryMap_Table->map[index].base;
		const uint64_t	mem_size = BIOS_MemoryMap_Table->map[index].size;
		const unsigned int type_len = strnlen(MemoryMap_SMAP_type_to_string(BIOS_MemoryMap_Table->map[index].type), 32);
		if ( max_addr_value < base_addr ) max_addr_value = base_addr;
		if ( max_size_value < mem_size ) max_size_value = mem_size;
		if ( uniform_type_length < type_len ) uniform_type_length = type_len;
	}

#ifdef CONFIG_BOOTSTRAP_DEBUG
	const unsigned int uniform_addr_cols = number_of_hex_digits(max_addr_value);
	const unsigned int uniform_size_cols = number_of_dec_digits(max_size_value);

	puts(__CONSOLE_ENDL "System physical memory mapping as provided by the BIOS firmware:" __CONSOLE_ENDL);
	for ( size_t index = 0; index < BIOS_MemoryMap_Table->size; ++index ) {

		const uint64_t	base_addr = BIOS_MemoryMap_Table->map[index].base;
		const uint64_t	mem_size = BIOS_MemoryMap_Table->map[index].size;

		char size_bytes[128];
		uint64toats(mem_size, size_bytes, sizeof(size_bytes));

		printf(" Physical Region [%u]: %*.*llxh-%-*.*llxh (%*s bytes) [%-*s]" __CONSOLE_ENDL,
			index, uniform_addr_cols, uniform_addr_cols, base_addr,
			uniform_addr_cols, uniform_addr_cols, base_addr + mem_size - 1,
			uniform_size_cols, size_bytes,
			uniform_type_length, MemoryMap_SMAP_type_to_string(BIOS_MemoryMap_Table->map[index].type));
	}
#endif /* CONFIG_BOOTSTRAP_DEBUG */

	puts(__CONSOLE_ENDL);

	return Status_Code_OK;
}

static const char*
MemoryMap_SMAP_type_to_string (unsigned long type)
{
#define E820_RAM					1
#define E820_RESERVED			2
#define E820_ACPI					3
#define E820_NVS					4
#define E820_UNUSABLE			5
#define E820_PMEM					7
#define E820_PRAM					12
#define E820_RESERVED_KERNEL	128
	switch ( type ) {
	case E820_RESERVED_KERNEL:
	case E820_RAM:					return "System RAM";
	case E820_ACPI:				return "ACPI Tables";
	case E820_NVS:					return "ACPI Non-volatile Storage";
	case E820_UNUSABLE:			return "Unusable memory";
	case E820_PRAM:				return "Persistent Memory (legacy)";
	case E820_PMEM:				return "Persistent Memory";
	default:							return "Reserved";
	}
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
