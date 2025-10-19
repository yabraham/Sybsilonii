
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    Startup.S                                                                       **
 **  Description: The very first bootstrapping loader code called by the BIOS.                    **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This is the very first piece of bootstap executable code. Its main purpose is to jump into   **
 **  the platform and storage-specific (storage being the device holding both the bootstrap and   **
 **  kernel image) bootstrap code.                                                                **
 **                                                                                               **
 **  Memory layout during boot:                                                                   **
 **                                                                                               **
 **   0000:0000h - 0000:03FFh: RAM: BIOS interrupt vector table (IVT)                             **
 **   0000:0400h - 0000:04FFh: RAM: BIOS data area (BDA)                                          **
 **   0000:0600h - 0000:7000h: RAM: Real mode stack area                                          **
 **   0000:2000h - xxxx:xxxxh: RAM: Protected mode program and data                               **
 **   xxxx:xxxxh - 7000:7FFFh: RAM: Random memory allocation heap                                 **
 **   7000:8000h - 7000:FFFFh: RAM: Protected mode stack area                                     **
 **   9000:FC00h - 9000:FFFFh: RAM: Extended BIOS data area (EBDA)                                **
 **   A000:0000h - B000:FFFFh: Video: VGA frambuffers                                             **
 **   C000:0000h - C000:7FFFh: ROM: Video BIOS firmware                                           **
 **   F000:0000h - F000:FFFFh: ROM: Motherboard (backplane) BIOS firmware                         **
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
#include <architecture/assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/bios.h>
#include <console.h>

/*
 * The code here is loaded to address 0000:7c00h by the BIOS firmware
 */

#define BOOT_ADDR		0x7C00
#define BOOT_CSEG		(BOOT_ADDR / 16)

#ifdef CONFIG_BOOTSTRAP_START_PHYSADDR
#	if CONFIG_BOOTSTRAP_START_PHYSADDR < 0x500
#		error The load address for the bootstrap code (CONFIG_BOOTSTRAP_START_PHYSADDR) must be greater than 500h or the BIOS IVT, BPB and data may be overwritten!
#	elif CONFIG_BOOTSTRAP_START_PHYSADDR >= 0x100000
#		error The load address for the bootstrap code cannot be located in the high memory area (>=1MiB)
#	endif
#	define START_ADDR	CONFIG_BOOTSTRAP_START_PHYSADDR
#else
#	define START_ADDR	0x1000
#endif

	.section .startup, "ax"
	.code16	/* realmode */

/*
 * __________________________________________________________________________________________
 * __Start: This is the very first instruction that is executed after the BIOS firmware
 * transfers the control to the Sybsilonii operating system.
 */

	.org 0
	.globl __Start
__Start:

	cli	/* inhibit external interrupts during segments and stack setup */
	cld	/* forward direction for string ops */

	mov	%cs, %ax
	mov	%ax, %ds
	mov	%ax, %es
	mov	%ax, %ss

	mov	$0xfff0, %sp
	mov	%sp, %bp

#ifndef CONFIG_BOOTSTRAP_SILENT
	mov	$(BOOT_ADDR + BootBanner), %si
	call	printString
#endif	/* !CONFIG_BOOTSTRAP_SILENT */

	/* ljmp to ensure the address is 0000:7C000 because some BIOSes jump
	 * instead to 07C0:0000h (rather to 0000:7C00). */
	ljmp	$0, $(BOOT_ADDR + __Start_tuned - __Start)

__Start_tuned:
	/* relocate ourself to safer place where we are not risking getting overwritten. */
__Start_relocate_bootstrap.relocate_self:
	/* Relocate the bootstrap code to the link address */
	mov	$BOOT_ADDR, %si
	mov	$START_ADDR, %di
	mov	$(__Startup_text.end - __Start), %cx
	rep movsb		/* relocate the code to its link address */
	ljmp	$0, $(START_ADDR	+ __Start_relocate_bootstrap - __Start)

__Start_relocate_bootstrap:
	mov	$(BOOT_ADDR + __bootstrap_text_lma__), %si	/* source address (runtime BIOS boot address) */
	mov	$__boot_Start, %di									/* destination address (link address) */
	mov	$__bootstrap_image_end__, %cx
	sub	$__boot_Start, %cx
	rep movsb						/* relocate the code to its link address */
	ljmp	$0, $__boot_Start

__Halt:
	hlt
	jmp __Halt

	.type printString, @function
	.globl printString
printString:
	push	%bx
.LprintStr.print_loop:
	lodsb					/* get a byte from the string pointed by %si */
	cmpb	$0, %al		/* NULL terminator? */
	je		.LprintStr.print_exit
	movw	$7, %bx		/* character attributes */
	movb	$0xe, %ah	/* function Eh (teletype) */
	int	$0x10			/* BIOS service int 10h function Eh (Write Teletype Mode) */
	jmp	.LprintStr.print_loop
.LprintStr.print_exit:
	pop	%bx
	ret

__Startup_text.end:

#ifndef CONFIG_BOOTSTRAP_SILENT
BootBanner:	.asciz __CONSOLE_ENDL "Sybsilonii-MSSEC bootloader - Starting: "
#endif	/* !CONFIG_BOOTSTRAP_SILENT */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
