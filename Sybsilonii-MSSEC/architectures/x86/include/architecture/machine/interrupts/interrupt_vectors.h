
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt_vectors.h                                                             **
 **  Description: This file contains the definition of x86 interrupt vectors.                     **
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
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_INTERRUPT_VECTORS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_INTERRUPT_VECTORS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#define x86_IRQ_VECTOR_EXTERNAL_IO_BASE 34
#define x86_IRQ_VECTOR_EXTERNAL_IO_END 234
#define x86_IRQ_VECTOR_LAST				255

#ifndef __ASSEMBLY__

/*
 * The external interrupt vector starts at number 32 (0x20).
 * The general distribution of exception and interrupt vectors are:
 *
 *  Vectors   0 ...  31 : System exceptions and traps (see `exception_handling.h')
 *  Vectors  32 ... 127 : External device interrupts (this file)
 *
 * The interrupt vector also implicitly encodes its relative priority:
 * Each interrupt vector is an 8-bit value. The interrupt-priority class is the value of bits 7:4 of the interrupt vector.
 * The lowest interrupt-priority class is 1 and the highest is 15; interrupts with vectors in the range 0–15 (with interrupt-
 * priority class 0) are illegal and are never delivered. Because vectors 0–31 are reserved for dedicated uses by
 * the Intel 64 and IA-32 architectures, software should configure interrupt vectors to use interrupt-priority classes in
 * the range 2–15.
 * Each interrupt-priority class encompasses 16 vectors. The relative priority of interrupts within an interrupt-priority
 * class is determined by the value of bits 3:0 of the vector number. The higher the value of those bits, the higher the
 * priority within that interrupt-priority class. Thus, each interrupt vector comprises two parts, with the high 4 bits
 * indicating its interrupt-priority class and the low 4 bits indicating its ranking within the interrupt-priority class.
 *
 * NOTICE: Please ensure the file “architectures/x86/kernel/system/interrupts_setup.c” is up-to-date with the
 *         defined interrupt vector defined by ‘__arch_x86_interrupt_vector_t’ below.
 */

typedef enum __arch_x86_interrupt_vector {
	x86_IRQ_Vector_Exception_base		= 0,		/* The first exception vector */
	x86_IRQ_Vector_Exception_end		= 15,		/* The last exception vector */
	x86_IRQ_Vector_Reserved_base		= 16,		/* The first reserved interrupt vector */
	x86_IRQ_Vector_Reserved_end		= 31,		/* The last reserved interrupt vector */
	/* x86_IRQ_Vector_RESERVED_0		= 33 */
	x86_IRQ_Vector_External_IO_base	= x86_IRQ_VECTOR_EXTERNAL_IO_BASE,	/* IRQ#n: The first external IRQ vector */
	x86_IRQ_Vector_External_IO_end	= x86_IRQ_VECTOR_EXTERNAL_IO_END,	/* IRQ#n: The last external IRQ vector */
	/* x86_IRQ_Vector_RESERVED_1		= 235 (0xeb) */
	x86_IRQ_IPI_Vector_based			= 0xec,	/* The first IPI vector */
	x86_IRQ_IPI_Vector_end				= 0xfc,	/* The last IPI vector */
	x86_IRQ_Vector_APIC_Timer			= 0xfd,	/* IRQ0 Timer (max priority class, i.e. 15 out of 15) */
	x86_IRQ_Vector_APIC_Error			= 0xfe,	/* Local APIC error handler */
	x86_IRQ_Vector_APIC_Spurious		= 0xff,	/* Spurious interrupts */
	x86_IRQ_Vector_last					= x86_IRQ_VECTOR_LAST,
	x86_IRQ_Vector_NR						= x86_IRQ_Vector_last + 1,
	x86_IRQ_vector_NR_usable			= 256,
} __arch_x86_interrupt_vector_t;

typedef enum __arch_x86_IPI_type {
	x86_IRQ_IPI_Vector = x86_IRQ_IPI_Vector_based,
	x86_IRQ_IPI_type_last,
} __arch_x86_IPI_type_t;

#endif /* __ASSEMBLY__ */

#define __arch_x86_interrupt_priority_class(_vector)	(((_vector) >> 4) & 0xf)	/* Task Priority Class */
#define __arch_x86_interrupt_priority_rank(_vector)	((_vector) & 0xf)				/* Task Priority Sub-Class */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_INTERRUPT_VECTORS_H__ */
