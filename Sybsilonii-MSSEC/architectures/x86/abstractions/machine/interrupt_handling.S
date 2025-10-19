
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt.S                                                                     **
 **  Description: Interrupt routines.                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/interrupts/interrupt_handling.h>

	.section .core.text, "ax"

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * extern void __arch_x86_enable_interrupts (void);
 */
	.globl __arch_x86_enable_interrupts
	.type	__arch_x86_enable_interrupts, @function
__arch_x86_enable_interrupts:
/*
 * If protected-mode virtual interrupts are not enabled, STI sets the interrupt flag (IF)
 * in the EFLAGS register. After the IF flag is set, the processor begins responding to
 * external, maskable interrupts after the next instruction is executed. The delayed effect
 * of this instruction is provided to allow interrupts to be enabled just before returning
 * from a procedure (or subroutine). For instance, if an STI instruction is followed by an
 * RET instruction, the RET instruction is allowed to execute before external interrupts are
 * recognized1. If the STI instruction is followed by a CLI instruction (which clears the IF
 * flag), the effect of the STI instruction is negated.
 * The IF flag and the STI and CLI instructions do not prohibit the generation of exceptions
 * and NMI interrupts. NMI interrupts (and SMIs) may be blocked for one macroinstruction
 * following an STI.
 * When protected-mode virtual interrupts are enabled, CPL is 3, and IOPL is less than 3;
 * STI sets the VIF flag in the EFLAGS register, leaving IF unaffected.
 */
	sti
	ret
	.size __arch_x86_enable_interrupts, . - __arch_x86_enable_interrupts

/*
 * extern void __arch_x86_disable_interrupts (void);
 */
	.globl __arch_x86_disable_interrupts
	.type	__arch_x86_disable_interrupts, @function
__arch_x86_disable_interrupts:
/*
 * If protected-mode virtual interrupts are not enabled, CLI clears the IF flag
 * in the EFLAGS register. No other flags are affected. Clearing the IF flag causes
 * the processor to ignore maskable external interrupts. The IF flag and the CLI and
 * STI instruction have no affect on the generation of exceptions and NMI interrupts.
 * When protected-mode virtual interrupts are enabled, CPL is 3, and IOPL is less than 3;
 * CLI clears the VIF flag in the EFLAGS register, leaving IF unaffected.
 */
	cli
	ret
	.size __arch_x86_disable_interrupts, . - __arch_x86_disable_interrupts

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
