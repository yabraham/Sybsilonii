
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    descriptors.S                                                                   **
 **  Description: Segment descriptors provide the base address of segments well as access rights, **
 **               type, and runtime usage information.                                            **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/descriptors.h>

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
 * extern unsigned long __arch_x86_read_fs_segment (void);
 */
	.globl __arch_x86_read_fs_segment
	.type	__arch_x86_read_fs_segment, @function
__arch_x86_read_reg_fs_segment:
	mov	%reg_fs, %reg_ax
	ret
	.size __arch_x86_read_reg_fs_segment, . - __arch_x86_read_reg_fs_segment;

/*
 * extern unsigned long __arch_x86_read_gs_segment (void);
 */
	.globl __arch_x86_read_gs_segment
	.type	__arch_x86_read_gs_segment, @function
__arch_x86_read_reg_gs_segment:
	mov	%reg_gs, %reg_ax
	ret
	.size __arch_x86_read_reg_gs_segment, . - __arch_x86_read_reg_gs_segment

/*
 * extern unsigned long __arch_x86_read_ss_segment (void);
 */
	.globl __arch_x86_read_ss_segment
	.type	__arch_x86_read_ss_segment, @function
__arch_x86_read_reg_ss_segment:
	mov	%reg_ss, %reg_ax
	ret
	.size __arch_x86_read_reg_ss_segment, . - __arch_x86_read_reg_ss_segment

/*
 * extern void __arch_x86_write_fs_segment (void segment);
 */
	.globl __arch_x86_write_fs_segment
	.type	__arch_x86_write_fs_segment, @function
__arch_x86_write_reg_fs_segment:
	mov	%reg_di, %reg_fs
	ret
	.size __arch_x86_write_reg_fs_segment, . - __arch_x86_write_reg_fs_segment

/*
 * extern void __arch_x86_write_gs_segment (void segment);
 */
	.globl __arch_x86_write_gs_segment
	.type	__arch_x86_write_gs_segment, @function
__arch_x86_write_reg_gs_segment:
	mov	%reg_di, %reg_gs
	ret
	.size __arch_x86_write_reg_gs_segment, . - __arch_x86_write_reg_gs_segment

/*
 * extern void __arch_x86_write_ss_segment (void segment);
 */
	.globl __arch_x86_write_ss_segment
	.type	__arch_x86_write_ss_segment, @function
__arch_x86_write_reg_ss_segment:
	mov	%reg_di, %reg_ss
	ret
	.size __arch_x86_write_reg_ss_segment, . - __arch_x86_write_reg_ss_segment

/*
 * extern void __arch_x86_save_gdt (__arch_x86_gdt_descriptor_pointer_t* gdtp);
 */
	.globl __arch_x86_save_gdt
	.type	__arch_x86_save_gdt, @function
__arch_x86_save_gdt:
/*
 * Parameters:
 *  @reg_di : A Global Descriptor Table (GDT) reference pointer to memory where
 *            the GDT is to be saved.
 */
	sgdt	(%reg_di)
	ret
	.size __arch_x86_save_gdt, . - __arch_x86_save_gdt

/*
 * extern void __arch_x86_load_gdt (const __arch_x86_gdt_descriptor_pointer_t* gdtp);
 */
	.globl __arch_x86_load_gdt
	.type	__arch_x86_load_gdt, @function
__arch_x86_load_gdt:
/*
 * Parameters:
 *  @reg_di : A Global Descriptor Table (GDT) reference pointer to memory where
 *            the GDT is to be loaded from.
 */
	lgdt	(%reg_di)
	ret
	.size __arch_x86_load_gdt, . - __arch_x86_load_gdt

/*
 * extern void __arch_x86_save_idt (__arch_x86_idt_descriptor_pointer_t* idt);
 */
	.globl __arch_x86_save_idt
	.type	__arch_x86_save_idt, @function
__arch_x86_save_idt:
/*
 * Parameters:
 *  @reg_di : An Interrupts Descriptor Table (IDT) reference pointer to memory where
 *            the IDT is to be saved.
 */
	sidt	(%reg_di)
	ret
	.size __arch_x86_save_idt, . - __arch_x86_save_idt

/*
 * extern void __arch_x86_load_idt (const __arch_x86_idt_descriptor_pointer_t* idt);
 */
	.globl __arch_x86_load_idt
	.type	__arch_x86_load_idt, @function
__arch_x86_load_idt:
/*
 * Parameters:
 *  @reg_di : An Interrupts Descriptor Table (IDT) reference pointer to memory where
 *            the IDT is to be loaded from.
 */
	pushf
	cli
	lidt	(%reg_di)
	popf
	ret
	.size __arch_x86_load_idt, . - __arch_x86_load_idt

/*
 * extern void __arch_x86_save_ldt (uint16_t* ldt_desc_selector);
 */
	.globl __arch_x86_save_ldt
	.type	__arch_x86_save_ldt, @function
__arch_x86_save_ldt:
/*
 * Parameters:
 *  @reg_di : A Local Descriptor Table (LDT) reference pointer to memory where
 *           the LDT is to be saved.
 */
	sldt	(%reg_di)
	ret
	.size __arch_x86_save_ldt, . - __arch_x86_save_ldt

/*
 * extern void __arch_x86_load_ldt (uint16_t ldt_desc_selector);
 */
	.globl __arch_x86_load_ldt
	.type	__arch_x86_load_ldt, @function
__arch_x86_load_ldt:
/*
 * Parameters:
 *  @reg_di : A Local Descriptor Table (LDT) reference pointer to memory where
 *           the LDT is to be loaded from.
 */
	lldt	%di
	ret
	.size __arch_x86_load_ldt, . - __arch_x86_load_ldt

/*
 * extern void __arch_x86_save_tr (uint16_t* tr_desc_selector);
 */
	.globl __arch_x86_save_tr
	.type	__arch_x86_save_tr, @function
__arch_x86_save_tr:
/*
 * Parameters:
 *  @reg_di : A Task Register (TR) reference pointer to memory where the TR is to be saved.
 */
	str	(%reg_di)
	ret
	.size __arch_x86_save_tr, . - __arch_x86_save_tr

/*
 * extern void __arch_x86_load_tr (uint16_t tr_desc_selector);
 */
	.globl __arch_x86_load_tr
	.type	__arch_x86_load_tr, @function
__arch_x86_load_tr:
/*
 * Parameters:
 *  @di : A Task Register (TR) reference pointer to memory where the TR is to be loaded from.
 */
	ltr	%di
	ret
	.size __arch_x86_load_tr, . - __arch_x86_load_tr

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
