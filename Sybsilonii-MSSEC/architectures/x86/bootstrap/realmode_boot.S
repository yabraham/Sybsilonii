
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    realmode_boot.S                                                                 **
 **  Description: The real mode part of the boot process and the transition into protected mode.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This is the real mode part of the bootstrap process which prepares a minimal environment to  **
 **  execute the code containing the actual transition of the processors into protected mode.     **
 **  The real mode environment comprises initializing the segment descriptor tables: The Global   **
 **  The Descriptor Table (GDT) and the Interrupt Descriptor Table (IDT). The Local Desciptor     **
 **  Table (LDT) is ignored and is not used.                                                      **
 **                                                                                               **
 **  The real-address mode implements the programming environment of the Intel 8086 processor     **
 **  with extensions (such as the ability to switch to protected or system management mode).      **
 **  The processor is placed in real-address mode following power-up or a reset.                  **
 **                                                                                               **
 **  The layout of the GDT is as follows:                                                         **
 **    .--------+------------------------+----------------------------------.                     **
 **    | 31                           16 | 15                             0 |                     **
 **    .---------------------------------+----------------------------------+                     **
 **    |            Base[0:15]           |           Limit[0:15]            |                     **
 **    .--------------------------------------------------------------------.                     **
 **    | 63              56 | 55   52 | 51   48 | 47       40 | 39       32 |                     **
 **    .--------------------------------------------------------------------.                     **
 **    |    Base[24:31]     |  Flags  |  Limit  | Access Byte | Base[16:23] |                     **
 **    |                    |         | [16:19] |             |             |                     **
 **    .--------------------------------------------------------------------.                     **
 **                                                                                               **
 **  The Access Byte field:                                                                       **
 **    .--------------------------------------------------------------------------------------.   **
 **    | Bit | Name                 | Description                                             |   **
 **    .--------------------------------------------------------------------------------------.   **
 **    |  0  | Accessed bit         | Set to 0                                                |   **
 **    |  1  | Read/Write           | Whether read access for this segment is allowed.        |   **
 **    |     |                      | Write access is never allowed for code segments.        |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  2  | Direction /          | Direction: 0 - growing up, 1 - growing down.            |   **
 **    |     | Conforming           | Conforming: 1 - code in this segment can be executed    |   **
 **    |     |                      |             from an equal or lower privilege level      |   **
 **    |     |                      |             0 - code in this segment can only be        |   **
 **    |     |                      |             executed from the ring set in privl.        |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  3  | Executable           | 1 - code in this segment can be executed, 0 - for data  |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  4  | Fixed 1 bit          | Contains the bit value 1.                               |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    | 5-6 | Privilege (2 bits)   | 0 - Supervisor (kernel), the highest privilege.         |   **
 **    |     |                      | 3 - User, the lowerest privilege.                       |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  7  | Present              | Must be 1 for all valid selectors.                      |   **
 **    .--------------------------------------------------------------------------------------.   **
 **                                                                                               **
 **  The Flags field:                                                                             **
 **    .--------------------------------------------------------------------------------------.   **
 **    | Bit | Name                 | Description                                             |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  4  | Fixed 0 bit          | Contains the bit value 0.                               |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  5  | Fixed 0 bit          | Contains the bit value 0.                               |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  6  | Size                 | 0 - Defines 16-bit protected mode                       |   **
 **    |     |                      | 1 - Defines 32-bit protected mode                       |   **
 **    |-----|----------------------|---------------------------------------------------------|   **
 **    |  7  | Granularity          | 0 - Limit is in 1 byte blocks (byte)                    |   **
 **    |     |                      | 1 - Limit is in 4 KiB blocks (page)                     |   **
 **    .--------------------------------------------------------------------------------------.   **
 **                                                                                               **
 **  Please refer to 'x86/documentation/realmode.text' for information on the real operational    **
 **  mode of the x86.                                                                             **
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
#include <architecture/machine/processor.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/boot/boot_segments.h>
#include "include/UART.h"
#include "include/console.h"

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

/* Programmable Interrupt Controller (PIC) registers.
 * A PC has two PICs, called the master and slave PICs, with the
 * slave attached ("cascaded") to the master IRQ line 2.
 */
#define PIC0_CTRL	0x20	/* Master PIC control register address */
#define PIC0_DATA	0x21	/* Master PIC data register address */
#define PIC1_CTRL	0xa0	/* Slave PIC control register address */
#define PIC1_DATA	0xa1	/* Slave PIC data register address */

	.section .realmode.text, "ax"
	.code16	/* realmode */

	.align 4
	.globl __realmode_boot_sequence
__realmode_boot_sequence:

	jmp	.L0

	.byte 0x08, 0x11, 0x19, 0x80
	.ascii "Sybsilonii-MSSEC"

.align 4
.L0:
	cli
	cld

	/* NOTIFICATION: Got to the real mode boot phase successfully */
	mov	$OKStr, %ax
	calll	__bios_Console_PrintMessage

	/* Enable A20 gate for accessing the 1 MiB memory area */
__enable_A20:
__enable_A20.BIOS:		/* try first with the BIOS... */
	mov	$0x2401, %ax
	int	$0x15
__enable_A20.BIOS.check:
	call	__check_A20
	test	%ax, %ax
	jz		__enable_A20.end
__enable_A20.kbd.L1:		/* ...if unsuccessful then try with the keyboard controller */
	inb	$0x64, %al				/* get status... */
	test	$0x2, %al				/* ...and if busy */
	jnz	__enable_A20.kbd.L1	/* then retry */
	movb	$0xd1, %al				/* otherwise, write to port */
	outb	%al, $0x64
__enable_A20.kbd.L2:
	inb	$0x64, %al				/* get status... */
	test	$0x2, %al				/* ...and if busy */
	jnz	__enable_A20.kbd.L2	/* then retry */
	movb	$0xdf, %al				/* otherwise, enable A20 */
	outb	%al, $0x60
__enable_A20.kbd.check:
	call	__check_A20
	test	%ax, %ax
	jnz	__realmode_boot_error.A20
__enable_A20.end:

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	calll	__UART_Init
	mov	$UARTBanner, %ax
	calll	__UART_SendMessage
#endif

#ifdef CONFIG_BOOTSTRAP_DEBUG
	mov	$RMBootBanner, %ax
	calll	__bios_Console_PrintMessage
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	mov	$RMBootBanner, %ax
	calll	__UART_SendMessage
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */
#endif	/* CONFIG_BOOTSTRAP_DEBUG */

	/* Set up the realmode boot segments */
	xor	%eax, %eax
	mov	%eax, %ds
	mov	%eax, %es
	mov	%eax, %ss

	/* Set up the realmode boot stack */
	mov	realmode_stack, %esp
	mov	%esp, %ebp

	/* Clear the BSS segment as is expected by standard C code */
__realmode_clear_bss:
	mov	$__realmode_bss_start__, %edi
	mov	$__realmode_bss_end__, %ecx
	sub	%edi, %ecx
	shr	$2, %ecx
	xor	%eax, %eax
	cld
	rep stosl

__realmode_C_init:

	/*
	 * Mask all external interrupts (via the PIC) and disable the NMI.
	 */

	movw	$0x70, %dx
	movb	$0x80, %al
	outb	%al, (%dx)		/* disable NMI */

	movb	$0xff, %al
	movw	$PIC0_DATA, %dx
	outb	%al, (%dx)		/* mask all interrupts on the primary (master) PIC */
	movw	$PIC1_DATA, %dx
	outb	%al, (%dx)		/* mask all interrupts on the secondary (slave) PIC */

	/* Perform necessary pre-protected-mode configurations and initialization
	 * in realmode and in C runtime environment.
	 * DO take into consideration that NO dynamic allocation is available
	 * and boot time (i.e. no heap is established.) */
	calll	boot_realmode_init

	/* Check for early boot problems and halt the system in that case
	 * because at that early stage of system bring up all errors are
	 * consider fatal, otherwise only warnings should be emitted. */
	test	%eax, %eax
	jnz	__realmode_boot_error

#ifdef CONFIG_BOOTSTRAP_DEBUG
	mov	$PMStageStr, %ax
	calll	__bios_Console_PrintMessage
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	mov	$PMStageStr, %ax
	calll	__UART_SendMessage
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */
#endif	/* CONFIG_BOOTSTRAP_DEBUG */

	/* now switch to protected-mode */
__switch_to_protected_mode:

	cli
	pushl	$0
	popfl

	/* Save the stack pointer and stack frame for switching back to realmode. */
	mov	%esp, realmode_stack
	mov	%ebp, realmode_stack_frame

	/* load the boot time protected-mode segment descriptors */
	lgdtl	bootstrap_GDT_desc_pointer
	lidtl bootstrap_BIOS_IDT_desc_pointer

	/* switch to protected mode */
	movl	%CR0, %eax
	orl	$__arch_x86_CR0_PE, %eax
	movl	%eax, %CR0

	/* Save the stack pointer and stack frame for switching back to realmode. */
	mov	protected_mode_stack, %esp
	mov	protected_mode_stack_frame, %ebp

	/* make a transition to 32-bit protected mode code and reload the CS */
	ljmp $__BOOT_PMODE_CS, $__protected_mode_boot_sequence

	/* should not get to this point... */

	cli

	/* Restore the stack pointer and stack frame. */
	mov	realmode_stack, %esp
	mov	realmode_stack_frame, %ebp

	lgdtl	bootstrap_GDT_desc_pointer
	lidtl bootstrap_BIOS_IDT_desc_pointer

	mov	$__BOOT_RMODE_DS, %ax
	mov	%ax, %ds
	mov	%ax, %es
	mov	%ax, %ss

	ljmp $__BOOT_RMODE_CS, $__realmode_boot_error.setup0

	.align 4
__realmode_boot_error.setup0:
	/* switch back to realmode */
	movl	%CR0, %eax
	andl	$~__arch_x86_CR0_PE, %eax
	movl	%eax, %CR0
	ljmp $0, $__realmode_boot_error
__realmode_boot_error.A20:
	mov	$EnableA20FailedStr, %ax
	calll	__bios_Console_PrintMessage
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	mov	$EnableA20FailedStr, %ax
	calll	__UART_SendMessage
#endif
__realmode_boot_error:
	xorw	%ax, %ax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	mov	$PMStageErrorStr, %ax
	calll	__bios_Console_PrintMessage
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	mov	$PMStageErrorStr, %ax
	calll	__UART_SendMessage
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */
__realmode_boot_error.loop:
	sti
	hlt
	jmp	__realmode_boot_error.loop

/*
 * ______________________________________________________________________________
 * Helper subroutine to switch from protected-mode into realmode.
 */
	.align 4
	.globl switch_to_realmode
	.type	switch_to_realmode, @function
switch_to_realmode:
.code32

	cli

	/* Save the protected mode environment's stack pointer and stack frame  */
	mov	%esp, protected_mode_stack
	mov	%ebp, protected_mode_stack_frame

	push	%eax
	movl	4(%esp), %eax
	movl	%eax, rm_saved_nip
	popl	%eax

	pushfl
	pushal

	/* save the IDT of the protected-mode environment */
	sidtl	saved_pmode_idt

	lgdtl	bootstrap_GDT_desc_pointer
	lidtl bootstrap_BIOS_IDT_desc_pointer

	/* Set up the realmode boot segments */
	movl	$__BOOT_RMODE_DS, %eax
	movl	%eax, %ds
	movl	%eax, %es
	movl	%eax, %ss
	movl	%eax, %fs
	movl	%eax, %gs

	/* Make the transition to 16bit real mode and reload the CS */
	ljmp	$__BOOT_RMODE_CS, $.Lswitch_to_realmode.setup0

	.align 4
	.code16
.Lswitch_to_realmode.setup0:
	/* Switch to real mode (disable protected mode) */
	movl	%CR0, %eax
	andl	$~__arch_x86_CR0_PE, %eax
	movl	%eax, %CR0

	ljmp $0, $.Lswitch_to_realmode.setup1

	.align 4
.Lswitch_to_realmode.setup1:
	/* Set up the realmode segments */
	xorl	%eax, %eax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	movw	%ax, %fs
	movw	%ax, %gs

	popal
	popfl

	/* Restore the realmode boot stack */
	mov	realmode_stack, %esp
	mov	realmode_stack_frame, %ebp

	/* Restore the caller's return address */
	pushl	%eax
	movl	rm_saved_nip, %eax
	movl	%eax, 4(%esp)
	popl	%eax

.Lswitch_to_realmode.exit:
	retl

	.code16

/*
 * ______________________________________________________________________________
 * Helper subroutine to check whether or not A20 line is enabled.
 */
	.globl __check_A20
__check_A20:
	pushf
	pushw	%ds
	pushw	%es
	pushw	%di
	pushw	%si

	cli

	xorw	%ax, %ax
	movw	%ax, %es
	notw	%ax
	movw	%ax, %ds

	movw	$0x0500, %di
	movw	$0x0510, %si
	movb	%es:(%di), %al
	pushw	%ax
	movb	%ds:(%si), %al
	pushw	%ax

	movb	$0, %es:(%di)
	movb	$0xFF, %ds:(%si)

	cmpb	$0xFF, %es:(%di)

	popw	%ax
	movb	%al, %ds:(%si)
	popw	%ax
	movb	%al, %es:(%di)

	movw	$1, %ax
	je		__check_A20.exit
	movw	$0, %ax

__check_A20.exit:
	popw	%si
	popw	%di
	popw	%es
	popw	%ds
	popf
	ret

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	.globl __UART_Init
__UART_Init:
	mov	$UART_LINE_CTRL_REG_OF(UART_CONSOLE_COMPORT), %dx
	mov	$(0x3 | SIO_DLAB), %al
	outb	%al, (%dx)
	mov	$(115200 / SIO_CONSOLE_BAUDRATE), %al
	mov	$UART_DIVISOR_L_REG_OF(UART_CONSOLE_COMPORT), %dx
	outb	%al, (%dx)
	mov	$0, %al
	mov	$UART_DIVISOR_H_REG_OF(UART_CONSOLE_COMPORT), %dx
	outb	%al, (%dx)
	mov	$UART_LINE_CTRL_REG_OF(UART_CONSOLE_COMPORT), %dx
	inb	(%dx), %al
	andb	$~SIO_DLAB, %al
	outb	%al, (%dx)
	retl

	.globl __UART_SendCharacter
__UART_SendCharacter:
	push	%ax
	mov	$SIO_TIMEOUT, %cx
	mov	$UART_LINE_STATUS_REG_OF(UART_CONSOLE_COMPORT), %dx
__UART_SendCharacter.L0:
	inb	(%dx), %al
	and	$0x20, %al
	jnz	__UART_SendCharacter.L1
	dec	%cx
	jnz	__UART_SendCharacter.L0
__UART_SendCharacter.L1:
	pop	%ax
	mov	$UART_CONSOLE_COMPORT, %dx
	outb	%al, (%dx)
	retl

	.globl __UART_SendMessage
__UART_SendMessage:
	push	%bx
	push	%si
	push	%di
	mov	%ax, %si
__UART_SendMessage.L0:
	lodsb					/* get a byte from the string pointed by @%si */
	cmp	$0, %al		/* NULL terminator? */
	je		__UART_SendMessage.L0exit
	calll	__UART_SendCharacter
	jmp	__UART_SendMessage.L0
__UART_SendMessage.L0exit:
	pop	%di
	pop	%si
	pop	%bx
	retl

#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */



  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Realmode read-only data section  |                                                          //
 //  V                                   V                                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .realmode.rodata,"a"

/* ____________________________________________________________________________
 * The bootstrap's Global Descriptor Table (GDT)
 */
	.align 16	/* following Intel's recommendation of 16 byte alignment */
	.type	bootstrap_GDT, @object
bootstrap_GDT:
bootstrap_GDT.NULL:		.word 0, 0, 0, 0						/* The NULL descriptor */
bootstrap_GDT.P_CODE:	.word 0xffff, 0x0, 0x9a00, 0xcf	/* __BOOT_PMODE_CS: 32bit protected-mode CS R/O base 0 limit 4GiB */
bootstrap_GDT.P_DATA:	.word 0xffff, 0x0, 0x9200, 0xcf	/* __BOOT_PMODE_DS: 32bit protected-mode DS R/W base 0 limit 4GiB */
bootstrap_GDT.R_CODE:	.word 0xffff, 0x0, 0x9a00, 0		/* __BOOT_RMODE_CS: 16bit real-mode CS R/O base 0 limit 64KiB */
bootstrap_GDT.R_DATA:	.word 0xffff, 0x0, 0x9200, 0		/* __BOOT_RMODE_DS: 16bit real-mode DS R/W base 0 limit 64KiB */
bootstrap_GDT.TSS:		.word 0x0103, 0x4096, 0x8900, 0	/* __BOOT_TSS: 32bit protected-mode TSS, base 8192 limit 4GiB */
bootstrap_GDT_End:

	.globl bootstrap_GDT_desc_pointer
	.align 4
bootstrap_GDT_desc_pointer:
	.word bootstrap_GDT_End - bootstrap_GDT - 1	/* Limit (size - 1 as 0 designates 1 byte) */
	.long	bootstrap_GDT		/* Base Address */

	.globl bootstrap_BIOS_IDT_desc_pointer
	.align 4
bootstrap_BIOS_IDT_desc_pointer:
	.word 0x3ff		/* Limit of the BIOS's IVT */
	.long	0			/* Base address of the BIOS's IVT */

	.align 4
OKStr:				.asciz	"OK " __CONSOLE_ENDL
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
UARTBanner:		.asciz	"\x1B[0m" __CONSOLE_ENDL "Sybsilonii-MSSEC operating system bootstrap loader." __CONSOLE_ENDL
#endif
PMStageErrorStr:		.asciz	__CONSOLE_ENDL "\nERROR: BOOT: Fatal executional error occurred while in realmode." __CONSOLE_ENDL "Cannot continue with bootstrap - SYSTEM HALTED." __CONSOLE_ENDL
EnableA20FailedStr:	.asciz	__CONSOLE_ENDL "BOOT: Failure: Could not enable A20 line."
#ifdef CONFIG_BOOTSTRAP_DEBUG
PMStageStr:			.ascii	__CONSOLE_ENDL "DEBUG: BOOT: Executing protected mode stage... \0"
RMBootBanner:		.ascii	__CONSOLE_ENDL "DEBUG: BOOT: Entered x86 realmode execution environment. " __CONSOLE_ENDL "\0"
#endif /* CONFIG_BOOTSTRAP_DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                       _                                                                     //
 //  |  Realmode Data Section  |                                                                    //
 //  V                         V                                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .realmode.data, "aw"
	.align 4
	.globl realmode_stack, realmode_stack_frame, saved_pmode_idt
realmode_stack:			.long __realmode_stack__
realmode_stack_frame:	.long __realmode_stack__
rm_saved_nip:				.long 0
saved_pmode_idt:			.long 0, 0

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
