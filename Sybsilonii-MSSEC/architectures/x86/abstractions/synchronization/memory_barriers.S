
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory_barriers.S                                                               **
 **  Description: Implementation of memory barriers using the x86/x86-64 fence instructions.      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * extern void __arch_x86_memory_barrier_full (void);
 */
	.globl __arch_x86_memory_barrier_full
	.type	__arch_x86_memory_barrier_full, @function
__arch_x86_memory_barrier_full:
/*
 * Performs a serializing operation on all load-from-memory and store-to-memory instructions that
 * were issued prior the MFENCE instruction. This serializing operation guarantees that every load
 * and store instruction that precedes the MFENCE instruction in program order becomes globally visible
 * before any load or store instruction that follows the MFENCE instruction.1 The MFENCE instruction is
 * ordered with respect to all load and store instructions, other MFENCE instructions, any LFENCE and
 * SFENCE instructions, and any serializing instructions (such as the CPUID instruction). MFENCE does not
 * serialize the instruction stream.
 * Weakly ordered memory types can be used to achieve higher processor
 * performance through such techniques as out-of-order issue, speculative reads, write-combining, and
 * write-collapsing. The degree to which a consumer of data recognizes or knows that the data is weakly
 * ordered varies among applications and may be unknown to the producer of this data. The MFENCE
 * instruction provides a performance-efficient way of ensuring load and store ordering between routines
 * that produce weakly-ordered results and routines that consume that data.
 */
	mfence
	ret
	.size __arch_x86_memory_barrier_full, . - __arch_x86_memory_barrier_full

/*
 * extern void __arch_x86_memory_barrier_load (void);
 */
	.globl __arch_x86_memory_barrier_load
	.type	__arch_x86_memory_barrier_load, @function
__arch_x86_memory_barrier_load:
/*
 * Performs a serializing operation on all load-from-memory instructions that were issued prior
 * the LFENCE instruction. Specifically, LFENCE does not execute until all prior instructions have
 * completed locally, and no later instruction begins execution until LFENCE completes. In
 * particular, an instruction that loads from memory and that precedes an LFENCE receives data
 * from memory prior to completion of the LFENCE. (An LFENCE that follows an instruction that stores
 * to memory might complete before the data being stored have become globally visible.)
 * Instructions following an LFENCE may be fetched from memory before the LFENCE, but they will not
 * execute until the LFENCE completes.
 * Weakly ordered memory types can be used to achieve higher processor performance through such
 * techniques as out-of-order issue and speculative reads. The degree to which a consumer of data
 * recognizes or knows that the data is weakly ordered varies among applications and may be unknown
 * to the producer of this data. The LFENCE instruction provides a performance-efficient way of
 * ensuring load ordering between routines that produce weakly ordered results and routines that
 * consume that data.
*/
	lfence
	ret
	.size __arch_x86_memory_barrier_load, . - __arch_x86_memory_barrier_load

/*
 * extern void __arch_x86_memory_barrier_store (void);
 */
	.globl __arch_x86_memory_barrier_store
	.type	__arch_x86_memory_barrier_store, @function
__arch_x86_memory_barrier_store:
/*
 * Performs a serializing operation on all store-to-memory instructions that were issued prior
 * the SFENCE instruction. This serializing operation guarantees that every store instruction that
 * precedes the SFENCE instruction in program order becomes globally visible before any store
 * instruction that follows the SFENCE instruction. The SFENCE instruction is ordered with respect
 * to store instructions, other SFENCE instructions, any LFENCE and MFENCE instructions, and any
 * serializing instructions (such as the CPUID instruction). It is not ordered with respect to load
 * instructions.
 * Weakly ordered memory types can be used to achieve higher processor performance through such techniques
 * as out-of-order issue, write-combining, and write-collapsing. The degree to which a consumer of data
 * recognizes or knows that the data is weakly ordered varies among applications and may be unknown to the
 * producer of this data. The SFENCE instruction provides a performance-efficient way of ensuring store
 * ordering between routines that produce weakly-ordered results and routines that consume this data.
 */
	sfence
	ret
	.size __arch_x86_memory_barrier_store, . - __arch_x86_memory_barrier_store

/*
 * extern void __arch_x86_memory_barrier_mmio_load (void);
 */
	.globl __arch_x86_memory_barrier_mmio_load
	.type	__arch_x86_memory_barrier_mmio_load, @function
__arch_x86_memory_barrier_mmio_load:
	mfence
	ret
	.size __arch_x86_memory_barrier_mmio_load, . - __arch_x86_memory_barrier_mmio_load

/*
 * extern void __arch_x86_memory_barrier_mmio_store (void);
 */
	.globl __arch_x86_memory_barrier_mmio_store
	.type	__arch_x86_memory_barrier_mmio_store, @function
__arch_x86_memory_barrier_mmio_store:
	mfence
	ret
	.size __arch_x86_memory_barrier_mmio_store, . - __arch_x86_memory_barrier_mmio_store

/*
 * extern void __arch_x86_memory_barrier_mmio_full (void);
 */
	.globl __arch_x86_memory_barrier_mmio_full
	.type	__arch_x86_memory_barrier_mmio_full, @function
__arch_x86_memory_barrier_mmio_full:
	mfence
	ret
	.size __arch_x86_memory_barrier_mmio_full, . - __arch_x86_memory_barrier_mmio_full

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
