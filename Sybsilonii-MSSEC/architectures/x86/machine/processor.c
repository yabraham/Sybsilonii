
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : machine/processor.c                                                            **
 **  Description : x86 CPU specific definitions, macros and supporting functions.                 **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/ioports.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/delay.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

const __x86_flags_register_t __x86_flags_description[] = {

	[__arch_x86_FLAGS_IDX_CF]		= { .mnemonic = "CF",	.name = "Carry", },
	[__arch_x86_FLAGS_IDX_PF]		= { .mnemonic = "PF",	.name = "Parity", },
	[__arch_x86_FLAGS_IDX_AF]		= { .mnemonic = "AF",	.name = "Adjust", },
	[__arch_x86_FLAGS_IDX_ZF] 		= { .mnemonic = "ZF",	.name = "Zero", },
	[__arch_x86_FLAGS_IDX_SF] 		= { .mnemonic = "SF",	.name = "Sign", },
	[__arch_x86_FLAGS_IDX_TF] 		= { .mnemonic = "TF",	.name = "Trap", },
	[__arch_x86_FLAGS_IDX_IF] 		= { .mnemonic = "IF",	.name = "Interrupt Enable", },
	[__arch_x86_FLAGS_IDX_DF] 		= { .mnemonic = "DF",	.name = "Direction", },
	[__arch_x86_FLAGS_IDX_OF] 		= { .mnemonic = "OF",	.name = "Overflow", },
	[__arch_x86_FLAGS_IDX_IOPL]	= { .mnemonic = "IOPL",	.name = "I/O Privilege Level", },
	[__arch_x86_FLAGS_IDX_NT]		= { .mnemonic = "NT",	.name = "Nested Task Flag", },
	[__arch_x86_FLAGS_IDX_RF] 		= { .mnemonic = "RF",	.name = "Resume Flag", },
	[__arch_x86_FLAGS_IDX_VM] 		= { .mnemonic = "VM",	.name = "Virtual 8086 Mode", },
	[__arch_x86_FLAGS_IDX_AC] 		= { .mnemonic = "AC",	.name = "Alignment Check", },
	[__arch_x86_FLAGS_IDX_VIF]		= { .mnemonic = "VIF",	.name = "Virtual Interrupt Flag", },
	[__arch_x86_FLAGS_IDX_VIP]		= { .mnemonic = "VIP",	.name = "Virtual Interrupt Pending", },
	[__arch_x86_FLAGS_IDX_ID]		= { .mnemonic = "ID",	.name = "CPUID", },

};

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_reboot
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Reboot the system.
 ********************************************************************************************************/

extern void
__arch_x86_reboot (void)
{
	/* Method 1: Reset the CPU via System Control Port A (port 0x92). */
	__arch_x86_write_io_port_byte(__arch_x86_IO_SYSTEM_CONTROL_PORT_A, 1);
	__arch_x86_tsc_delay_time(Time_nsec_1ms * 500);

	/* Method 2: Reset the CPU via the Keyboard PS/2 Controller. */
	__arch_x86_write_io_port_byte(__arch_x86_IO_KBD_i804x_STATUS, 0xfe);
	__arch_x86_tsc_delay_time(Time_nsec_1ms * 500);

	/* Method 3: Triple fault causes a reset, so try to load an invalid IDT and trigger an Undefined Instruction (#UD). */
	__arch_x86_load_idt(NULL);
	__arch_x86_undefined_instruction();

	for (;;) __cpu_halt();
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_poweroff
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Shut down the system and power off.
 ********************************************************************************************************/

extern void
__arch_x86_poweroff (void)
{
	__arch_x86_undefined_instruction();
	__arch_x86_cpu_halt();
	for (;;);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_disable_interrupts_save_state
 * Description   : Disable interrupts after saving the current interrupts state in @stat.
 ********************************************************************************************************/

extern void
__arch_x86_disable_interrupts_save_state (unsigned long* stat)
{
	function_precondition ( stat != NULL );
	*stat = __arch_x86_read_flags_register() & __arch_x86_FLAGS_IF;
	__arch_x86_disable_interrupts();
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_restore_interrupts_saved_state
 * Description   : Conditionally enable interrupts after a call to `__arch_x86_disable_savest_interrupts'
 *                 in case the interrupts were enabled before that call.
 ***********************************************************************************************************/

extern void
__arch_x86_restore_interrupts_saved_state (const unsigned long* stat)
{
	function_precondition ( stat != NULL );
	if ( *stat & __arch_x86_FLAGS_IF )
		__arch_x86_enable_interrupts();
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
