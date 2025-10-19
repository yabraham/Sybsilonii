
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    trampoline.S                                                                    **
 **  Description: This is the trampoline code used to bring up the Application Processors (APs)   **
 **               on a multiprocessor x86 system. The trampoline is a special code segment that   **
 **               is the bootstrap code (the very first instructions) that the Appplication Proc- **
 **               essors execute to configure and initialize themselves. The Bootstrap Processor  **
 **               (BSP) is responsible for preparing the trampoline and pointing the (warm) reset **
 **               vector of each and every AP to it before initiating their boot sequence.        **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/msr.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <architecture/boot/boot_segments.h>
#include <architecture/kernel/segments.h>
#include <architecture/multiprocessor/mpbootstrap_parameters.h>

	.text
	.code32

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* Intel MPS 1.1/4: For an operating system to use a STARTUP IPI to wake up an AP, the address of
 * the AP initialization routine (or of a branch to that routine) must be in the form of 000VV000h.
 * Sending a STARTUP IPI with VV as its vector causes the AP to jump immediately to and begin executing
 * the operating system's AP initialization routine. */

	.align 16
	.globl __arch_x86_mp_trampoline
	.type	__arch_x86_mp_trampoline, @function
__arch_x86_mp_trampoline:

	cli	/* inhibit external interrupts during mode change */
	cld	/* forward direction for string instructions */

	/* Set up the protected-mode segments */
	mov	$__BOOT_PMODE_DS, %eax
	mov	%eax, %ds
	mov	%eax, %es
	mov	%eax, %ss

	/* Enable IA-32e mode operation (IA32_EFER.LME) in the Extended Features Enable Register (EFER).
	 * Also enable page execute restriction (NXE) and syscall extensions (SCE). */
	movl	$__arch_x86_MSR_EFER, %ecx
	rdmsr
	orl	$(__arch_x86_MSR_EFER_LME | __arch_x86_MSR_EFER_NXE | __arch_x86_MSR_EFER_SCE), %eax
	wrmsr

	/* Enable Physical Address Extension (PAE) and SSE */
	movl	%CR4, %eax
	orl	$(__arch_x86_CR4_PAE | __arch_x86_CR4_OSFXSR | __arch_x86_CR4_OSXMMEXCPT | __arch_x86_CR4_PSE | __arch_x86_CR4_DE), %eax
	movl	%eax, %CR4

	/* __________________________________________________________________________
	 * Set up the AP boot page tables via the trampoline page table pointer
	 * set up previously by the MP setup code `mp_setup_AP_boot_page_tables'.
	 * (See the file `ap-startup.c' in this directory).
	 */

	/* Compute the effective (real) address of the AP boot page tables pointer. */
	leal	mp_trampoline_page_table_pointer, %eax
	addl	__x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address(%ebx), %eax
	movl	(%eax), %eax
	andl	$~(__arch_x86_CR3_PWT | __arch_x86_CR3_PCD), %eax
	mov	%eax, %CR3	/* %CR3 is used to locate the first paging-structure, either the PML4 or PGD table. */

	/*
	 * Set the flags into CR0:
	 *  Protection Enable (PE)
	 *  Write-Protect (WP)
	 *  Numeric Error (NE)
	 *  Monitor Coprocessor (MP)
	 *  Alignment Mask (AM)
	 */
	mov	%CR0, %eax
	orl	$(__arch_x86_CR0_PE | __arch_x86_CR0_WP | __arch_x86_CR0_NE | __arch_x86_CR0_MP | __arch_x86_CR0_AM), %eax
	/* Turn paging on */
	orl	$(__arch_x86_CR0_PG), %eax
	mov	%eax, %CR0

	jmp	__mp_setup_64bit_long_mode

	.align 8
__mp_setup_64bit_long_mode:

#if 1
	/* Check IA32_EFER.LMA is set as a result of turning
	 * on IA32_EFER.LME and enabling paging */
	movl	$__arch_x86_MSR_EFER, %ecx
	rdmsr
	andl	$__arch_x86_MSR_EFER_LMA, %eax
	jnz	2f
1:	hlt
	pause
	jmp	1b
2:
#endif

	/*
	 * __________________________________________________________________________
	 * IA32e compatibility 4-level paging mode is now active.
	 * Now in an identity mapped virtual address space (virt = phys).
	 */

	/* Load the AP boot 64bit long-mode segment descriptors */
	leal	mp_trampoline_lm64bit_GDT_descriptor, %eax
	addl	__x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address(%ebx), %eax
	lgdtl	(%eax)

	/* Load the AP boot 64bit interrupt descriptor table */
	leal	mp_trampoline_lm64bit_IDT_descriptor, %eax
	addl	__x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address(%ebx), %eax
	lidtl	(%eax)

	/* Compute the effective address (after relocation) of `mp_lm64bit_startup_pointer' */
	leal	mp_lm64bit_startup_pointer, %eax
	addl	__x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address(%ebx), %eax

	/* Jump to the 64bit long mode trampoline code. */
	ljmpl	*(%eax)	/* (ljmpl $__KERNEL_CS, $relocated[__mp_startup_64bit_long_mode]) */

	.align 8
	.code64
__mp_startup_64bit_long_mode:

	/*
	 * __________________________________________________________________________________________________
	 * The AP is now in 64bit long mode and in the virtual address space!
	 */

	xor	%eax, %eax
	lldt	%ax

	/* Set up segments for flat address space */
	xorl	%eax, %eax
	movl	%eax, %ss
	movl	%eax, %es
	movl	%eax, %ds
	movl	%eax, %fs
	movl	%eax, %gs

	/* Pass a pointer to the MP bootstrap parameters as the argument to
	 * the AP startup routine. */
	movq	%rbx, %rdi

	/* Jump to the AP entry point in the kernel virtual address space. */
	movq	__x86_MPBOOT_PARAMS_OFFSET_kernel_entry_point(%rbx), %rax
	jmpq	*%rax

1:
	hlt
	pause
	jmp	1b

	.align 16	/* following Intel's recommendation for GDT to be aligned on a 16 byte boundary */
	.type	mp_trampoline_lm64bit_GDT, @object
mp_trampoline_lm64bit_GDT:
mp_trampoline_lm64bit_GDT.NULL:		.word 0, 0, 0, 0						/* The NULL descriptor */
mp_trampoline_lm64bit_GDT.L_CODE:	.word 0xffff, 0x0, 0x9A00, 0xAF	/* __KERNEL_CS: 64bit long-mode CS, Ro/X, base 0 limit 4GiB */
mp_trampoline_lm64bit_GDT.L_DATA:	.word 0xffff, 0x0, 0x9200, 0xCF	/* __KERNEL_DS: 64bit long-mode DS, R/W, base 0 limit 4GiB */
mp_trampoline_lm64bit_GDT_End:

	.globl mp_trampoline_lm64bit_GDT_descriptor
mp_trampoline_lm64bit_GDT_descriptor:
	.word mp_trampoline_lm64bit_GDT_End - mp_trampoline_lm64bit_GDT - 1	/* Limit (size - 1 as 0 designates 1 byte) */
	.long	mp_trampoline_lm64bit_GDT		/* Base Address (will be fixed up at runtime - see `multiprocessor/apstartup.c') */

	.globl mp_trampoline_lm64bit_IDT_descriptor
mp_trampoline_lm64bit_IDT_descriptor:
	.word 0
	.long	0

	.globl mp_lm64bit_startup_pointer
mp_lm64bit_startup_pointer:
	.long __mp_startup_64bit_long_mode	/* will be fixed up at runtime - see `multiprocessor/ap-startup.c' */
	.word __KERNEL_CS

	/* The MP trampoline page table is built by the BSP and is only used as
	 * the initial page table of the APs and is loaded to each AP's %cr3 register. */
	.globl mp_trampoline_page_table_pointer
mp_trampoline_page_table_pointer:
	.long 0	/* will be fixed up at runtime - see `multiprocessor/ap-startup.c' */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
