
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mpbootstrap.S                                                                   **
 **  Description: This is the MP bootstrap code used to boot up the Application Processors (APs)  **
 **               on a multiprocessor x86 system. This code simply prepares the basic execution   **
 **               environment, such as switching to protected mode, and then calls the trampoline **
 **               which transfers control back to the operating system.                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual” and     **
 **  version 1.4 of the Intel MPS:                                                                **
 **    Intel MultiProcessor Specification version 1.4 (May 1997).                                 **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The Intel MultiProcessor Specification v1.4 covers PC/AT-compatible MP platform designs bas- **
 **  ed on Intel processor architectures and Advanced Programmable Interrupt Controller (APIC)    **
 **  architectures.                                                                               **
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
#include <architecture/system/physmemmap.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/descriptors.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <architecture/boot/boot_segments.h>
#include <architecture/kernel/segments.h>

	.text
	.code16

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.globl __arch_x86_mp_bootstrap

/* Intel MPS 1.1/4: For an operating system to use a STARTUP IPI to wake up an AP, the address of
 * the AP initialization routine (or of a branch to that routine) must be in the form of 000VV000h.
 * Sending a STARTUP IPI with VV as its vector causes the AP to jump immediately to and begin executing
 * the operating system's AP initialization routine. */

	.align 16
	.type	__arch_x86_mp_bootstrap, @function
__arch_x86_mp_bootstrap:

	jmp	.L0

	.byte 0x12, 0x12, 0x20, 0x18
	.ascii "Jonathan-MSSEC"

.L0:

	cli		/* inhibit external interrupts during mode change */
	cld		/* forward direction for string instructions */
	wbinvd	/* clean up any AP's cache residues */

	xorw	%ax, %ax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss

	/* Load the interrupt and global descriptors tables */
	lidtl	%cs:mp_bootstrap_pm32bit_IDT_descriptor
	lgdtl	%cs:mp_bootstrap_pm32bit_GDT_descriptor

	/* Switch to protected mode */
	mov	%CR0, %eax
	or		$__arch_x86_CR0_PE, %eax
	mov	%eax, %CR0

	/* Compute the effective address (after relocation) of `mp_trampoline_pointer' */
	leal	mp_trampoline_pointer, %eax
	movl	%cs, %edx
	/* Scale the %CS segment register to form the
	 * linear physical address of %CS:mp_trampoline_pointer */
	shl	$4, %edx
	addl	%edx, %eax

	/* %ebx is assigned to hold the base address of the MP bootstrap parameters block
	 * struct `__x86_mp_boot_parameters' (see file `parameters_x86.c' or `parameters_i386.c' in this directory) */
	leal	__x86_mp_boot_parameters, %ebx
	addl	%edx, %ebx

	/* Jump to the trampoline code:
	 * Make the transition to 32-bit protected mode code and reload the CS */
	ljmp	*(%eax)	/* (ljmpl $__BOOT_PMODE_CS, $relocated[__arch_x86_mp_trampoline]) */

1:
	hlt
	pause
	jmp	1b

	.align 16	/* following Intel's recommendation for GDT to be aligned on a 16 byte boundary */
	.type	mp_bootstrap_pm32bit_GDT, @object
mp_bootstrap_pm32bit_GDT:
mp_bootstrap_pm32bit_GDT.NULL:	.word 0, 0, 0, 0						/* The NULL descriptor */
mp_bootstrap_pm32bit_GDT.L_CODE:	.word 0xffff, 0x0, 0x9a00, 0xcf	/* __KERNEL_CS: 32bit protected-mode CS, Ro/X, base 0 limit 4GiB */
mp_bootstrap_pm32bit_GDT.L_DATA:	.word 0xffff, 0x0, 0x9200, 0xcf	/* __KERNEL_DS: 32bit protected-mode DS, R/W, base 0 limit 4GiB */
mp_bootstrap_pm32bit_GDT_End:

	.globl mp_bootstrap_pm32bit_GDT_descriptor
mp_bootstrap_pm32bit_GDT_descriptor:
	.word mp_bootstrap_pm32bit_GDT_End - mp_bootstrap_pm32bit_GDT - 1	/* Limit (size - 1 as 0 designates 1 byte) */
	.long	mp_bootstrap_pm32bit_GDT		/* Base Address (will be fixed up at runtime - see `multiprocessor/apstartup.c') */

	.globl mp_bootstrap_pm32bit_IDT_descriptor
mp_bootstrap_pm32bit_IDT_descriptor:
	.word 0
	.long	0

	.globl mp_trampoline_pointer
mp_trampoline_pointer:
	.word __arch_x86_mp_trampoline	/* will be fixed up at runtime - see `multiprocessor/apstartup.c' */
	.word __BOOT_PMODE_CS

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
