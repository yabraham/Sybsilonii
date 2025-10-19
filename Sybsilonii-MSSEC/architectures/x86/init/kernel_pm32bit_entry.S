
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/kernel_pm32bit_entry.S                                                     **
 **  Description: The kernel entry point for x86 32bit (i386) architecture.                       **
 **               Start the kernel in 32bit protected-mode.                                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This is a setup code to switch the x86 processor into 32bit long mode of operation and to    **
 **  get the kernel loaded and started from its linked-time address.                              **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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
#include <architecture/machine/processor.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/boot/boot_segments.h>
#include <architecture/boot/mmu.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef CONFIG_KERNEL_START_PHYSADDR
#	error ERROR: The kernel start physical address (CONFIG_KERNEL_START_PHYSADDR) is not defined in the configuration file.
#endif

#define START_ADDR CONFIG_KERNEL_START_PHYSADDR

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
#	ifdef CONFIG_BOOTSTRAP_UART_CONSOLE_COMPORT
#		define UART_CONSOLE_COMPORT	CONFIG_BOOTSTRAP_UART_CONSOLE_COMPORT
#	else
#		define UART_CONSOLE_COMPORT	COM1
#	endif
#endif

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE
#	define SIO_CONSOLE_BAUDRATE	CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE
#else
#	define SIO_CONSOLE_BAUDRATE	115200
#endif

	.section .startup, "ax", @progbits
	.align 8

	.globl __boot_sequence_32bit_protected_mode
	.type __boot_sequence_32bit_protected_mode, @function
__boot_sequence_32bit_protected_mode:
.code32

	jmp	.L0

	.byte 0x08, 0x11, 0x19, 0x80
	.ascii "Sybsilonii-MSSEC"

.L0:

	cli	/* inhibit external interrupts during mode change */
	cld	/* forward direction for string instructions */

	/* relocate ourself to the link address */
	call __boot_sequence_32bit_protected_mode.current
	/* from our current location (PC) */
__boot_sequence_32bit_protected_mode.current:
	pop	%eax				/* recover the current PC */
	mov	$(__boot_sequence_32bit_protected_mode.current - __boot_sequence_32bit_protected_mode), %ecx
	sub	%ecx, %eax
	mov	%eax, %esi		/* source address (current 32bit mode switch code) */
	mov	$__boot_sequence_32bit_protected_mode, %edi	/* destination address (link address) */
	mov	$0x100, %ecx
	rep movsl			/* relocate the code to its link address */

	ljmp $__BOOT_PMODE_CS, $__boot_sequence_32bit_protected_mode.relocated

__boot_sequence_32bit_protected_mode.relocated:
__boot_sequence_32bit_protected_mode.setup:

	/* clean environment */
	pushl	$0
	popfl

	/* Enable Physical Address Extension (PAE) */
	movl	%CR4, %eax
	orl	$CR4_PAE, %eax
	movl	%eax, %CR4

	/* start with clean environment */
	pushl	$0
	popfl

	xorq	%rdi, %rdi
	/* restore the pointer to the kernel parameters data area */
	movl	kernel_parameters_area_ptr, %edi

	/* System bring up --
	 * Jump to the kernel architecture-specific initialization to initialize the system */
	call	__x86_arch_init

	test	%rax, %rax
	jne	__32bit_protected_mode.error

	/* relocate ourself to just before the designated start address of the kernel
	 * to be able to relocate the kernel image to its start address. */
__boot_sequence_32bit_relocate_kernel:
	mov	$(__boot_sequence_64bit_relocate_kernel.end - __boot_sequence_64bit_start_kernel), %ecx
	mov	$__boot_sequence_64bit_start_kernel, %esi
	mov	$START_ADDR, %edi
	sub	%ecx, %edi
	mov	%edi, %ebx
	rep movsb
	jmp	*%ebx

	/* now relocate the kernel image itself to its linked address */
__boot_sequence_32bit_start_kernel:
	mov	$__kernel_image_start__, %esi
	mov	$__kernel_image_end__, %ecx
	sub	$__kernel_image_start__, %ecx
	mov	$START_ADDR, %edi
	rep movsb
	xorq	%eax, %eax

	xorq	%rdi, %rdi
	/* restore the pointer to the kernel parameters data area */
	movl	kernel_parameters_area_ptr, %edi

	/* Finally, start the kernel */
	mov	$START_ADDR, %ebx
	jmp	*%ebx

__boot_sequence_32bit_relocate_kernel.end:

__32bit_protected_mode.error:
	stc	/* raise an error */
	/* print and error message and halt */
__32bit_protected_mode.error_loop:
	hlt
	jmp __32bit_protected_mode.error_loop

	.size __boot_sequence_32bit_protected_mode, . - __boot_sequence_32bit_protected_mode

__boot_sequence_32bit_protected_mode.error_cpuid_not_supported:
__boot_sequence_32bit_protected_mode.error_longmode_not_supported:
	jmp __32bit_protected_mode.error

/*
 * ________________________________________________________________________
 * Check whether or not the processor supports the CPUID instruction.
 */
	.align 4
	.code32
	.type check_cpuid_support, @function
check_cpuid_support:
	pushfl
	popl	%eax
	mov	%eax, %ecx	/* save original flags register for later restore */
	xorl	$FLAGS_CPUID, %eax
	pushl	%eax
	popfl
	pushfl
	popl	%eax
	/* restore original flags register */
	pushl	%ecx
	popfl
	cmp	%eax, %ecx
	je		check_cpuid_support.not_supported
check_cpuid_support.supported:
	clc
	ret

	.align 16	/* following Intel's recommendation of 16 byte alignment */
	.type	bootstrap_pm32bit_GDT, @object
bootstrap_pm32bit_GDT:
bootstrap_pm32bit_GDT.NULL:	.word 0, 0, 0, 0						/* The NULL descriptor */
bootstrap_pm32bit_GDT.L_CODE:	.word 0xffff, 0x0, 0x9A00, 0xAF	/* __BOOT_32BITPMODE_CS: 64bit long-mode CS R/O base 0 limit 4GiB */
bootstrap_pm32bit_GDT.L_DATA:	.word 0xffff, 0x0, 0x9200, 0xCF	/* __BOOT_32BITPMODE_DS: 64bit long-mode DS R/W base 0 limit 4GiB */
bootstrap_pm32bit_GDT.L_TSS:	.word 0, 0, 0x8900, 0x80			/* __BOOT_L_TSS: 32bit protected-mode TSS, base 8192 limit 4GiB */
bootstrap_pm32bit_GDT.L_TSSc:	.quad 0									/* cont. of __BOOT_L_TSS */
bootstrap_pm32bit_GDT_End:

bootstrap_pm32bit_GDT_descriptor:
	.word bootstrap_pm32bit_GDT_End - bootstrap_pm32bit_GDT - 1	/* Limit (size - 1 as 0 designates 1 byte) */
	.long	bootstrap_pm32bit_GDT		/* Base Address */

bootstrap_pm32bit_IDT_descriptor:
	.word 0
	.long	0

	.align 4
OKStr:					.asciz	"OK " __CONSOLE_ENDL
FailedStr:				.asciz	"FAILED! " __CONSOLE_ENDL
Sw32BitErrorStr:		.asciz	__CONSOLE_ENDL "ERROR: BOOT: Fatal executional error occurred while in 32bit protected mode." __CONSOLE_ENDL "Cannot continue with bootstrap - SYSTEM HALTED." __CONSOLE_ENDL
#ifdef CONFIG_BOOTSTRAP_DEBUGGING
Sw32BitBootBanner:	.asciz	__CONSOLE_ENDL "DEBUG: BOOT: Entered x86 protected mode execution environment. " __CONSOLE_ENDL
JumpDebugMsg:			.asciz	"DEBUG: BOOT: Jumping to the kernel code base address at 0x%lx... " __CONSOLE_ENDL
#endif /* CONFIG_BOOTSTRAP_DEBUGGING */

kernel_parameters_area_ptr:	.long 0

	.align 16
kernel_image_addr:	.long	0

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                                             //
 //  |  The initial boot 32bit protected  mode page tables - PML4/PDP/PD/PT                         //
 //  V                                                                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.align PAGE_SIZE
boot_page_tables:
	.fill BOOT_PGTABLE_SIZE, 1, 0
boot_page_tables_end:
/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
