
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    protected_mode.S                                                                **
 **  Description: Switch the processor operational mode into protected mode.                      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Protected mode is the native state of the x86 processor. Among the capabilities of this mode **
 **  is the ability to directly execute real-address mode 8086 software in a protected, multi-    **
 **  tasking environment. This mode provides a rich set of architectural features, flexibility,   **
 **  high performance and backward compatibility to existing software base.                       **
 **                                                                                               **
 **  Please refer to 'x86/documentation/BIOS_Service_Interrupts_PartB.text' for information on    **
 **  BIOS mass storage and disk services and related errors code (Table 00234).                   **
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
#include <architecture/boot/bootaddrs.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include "include/UART.h"
#include "include/console.h"

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define IMAGE_BUFFER_SECTORS_SIZE	16
#define IMAGE_BUFFER_SIZE				(IMAGE_BUFFER_SECTORS_SIZE * SECTOR_SIZE)

#ifdef CONFIG_SYSTEM_SECTOR_SIZE
#	define SECTOR_SIZE	(CONFIG_SYSTEM_SECTOR_SIZE / 1024)
#else
#	define SECTOR_SIZE	512
#endif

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

#define NUM_LOAD_RETRIES	3

#ifdef CONFIG_BOOTSTRAP_PRINT_LOAD_PROGRESS
#	define PRINT_LOAD_PROGRESS
#	define PROGRESS_BAR_LENGTH	16
#endif /* CONFIG_BOOTSTRAP_PRINT_PROGRESS */

	.section .text, "ax"
	.code32	/* protected-mode */
	.align 4

	.globl __protected_mode_boot_sequence
__protected_mode_boot_sequence:

	jmp	.L0

	.byte 0x08, 0x11, 0x19, 0x80
	.ascii "Sybsilonii-MSSEC"

.align 4
.L0:
	cli	/* inhibit external interrupts during segments and stack setup */
	cld	/* forward direction for string instructions */

	/* Disable paging if previously enabled */
	mov	%CR0, %eax
	andl	$(~__arch_x86_CR0_PG), %eax
	mov	%eax ,%CR0

	/* Reset flags register */
	pushl	$0
	popfl

__protected_mode_boot:
	/* Set up the segment registers for flat address space */
	mov	$__BOOT_PMODE_DS, %eax
	mov	%eax, %ds
	mov	%eax, %es
	mov	%eax, %fs
	mov	%eax, %gs
	mov	%eax, %ss

	mov	$__BOOT_TSS, %ecx
	ltr	%cx
	xor	%cx, %cx
	lldt	%cx

	/* Set up the protected mode boot stack */
	mov	protected_mode_stack, %esp
	mov	%esp, %ebp

__protected_mode_clear_bss:
	mov	$__bss_start__, %edi
	mov	$__bss_end__, %ecx
	sub	%edi, %ecx
	shr	$2, %ecx
	xor	%eax, %eax
	rep stosl

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	mov	$UART_CONSOLE_COMPORT, %eax
	mov	$SIO_CONSOLE_BAUDRATE, %edx
	call	UART_Init
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */

	call	__arch_x86_setup_boot_debug_idt
	leal	__debug_idt_pointer, %eax
	lidtl	(%eax)

#ifdef CONFIG_BOOTSTRAP_DEBUG
	mov	$OKStr, %eax
	call	puts
	mov	$PMBootBanner, %eax
	call	puts
#endif	/* CONFIG_BOOTSTRAP_DEBUG */

__protected_mode_C_init:
	/* Perform necessary pre-kernel configurations and initialization
	 * in protected-mode and proper C runtime environment.
	 * DO take into consideration that NO dynamic allocation is available
	 * at boot time (i.e. no heap is established.) */
	call	boot_protected_mode_init

	/* Check for early boot problems and halt the system in that case
	 * because at that early stage of system bring up all errors are
	 * consider fatal, otherwise only warnings should be emitted. */
	test	%eax, %eax
	jnz	__protected_mode_error

	/* Load the OS and check whether the BIOS supports packet-mode transfers */
__protected_mode_boot.load_os:

	/* Print NOTIFICATION: Starting the OS */
	mov	$LoadingKernelStr, %eax
	call	puts

#ifdef PRINT_LOAD_PROGRESS
	pushl	$0
	pushl	$' '
	pushl	$PROGRESS_BAR_LENGTH
	pushl	$ProgressBarFmt
	call	printf
	addl	$16, %esp
#endif

	movl	$__system_image_end__, %eax		/* calculate the number of bytes in the kernel image... */
	subl	$__system_image_start__, %eax
	movl	$SECTOR_SIZE, %ecx		/* ... and its size in sectors */
	xor	%edx, %edx	/* for the div op */
	divl	%ecx	/* to sectors */
	inc	%eax	/* round up to nearest sector */
	movl	%eax, num_of_sectors_left
	movl	%eax, total_num_of_sectors

#if 0
	movw	ActivePartition, %si
	movw	%si, SavedActivePartition
#endif
	movb	BootDevice, %dl
	movb	%dl, SavedBootDevice

	movl	8(%si), %eax		/* LBA address (low word) */
	movl	%eax, lba_parameters_desc.LBA_addr_low
	movw	10(%si), %ax	/* LBA address (high word) */
	movw	%ax, lba_parameters_desc.LBA_addr_high
	movl	$__system_image_start__, %eax
	movl	$SECTOR_SIZE, %ecx
	xor	%edx, %edx	/* for the div op */
	divl	%ecx
	addl	%eax, lba_parameters_desc.LBA_addr_low

	movl	$lba_parameters_desc, %esi
	/* Restore the boot device number passed by the BIOS */
	movb	SavedBootDevice, %dl

/*
 * We can load the OS by performing either CHS (Cylinder, Head, Sector) or
 * an LBA (Logical Block Address) read. LBA is the better method; however and
 * unfortunately not all systems support it. Also some may contain a separate
 * (e.g. SCSI) BIOS that doesn't support it even when the main BIOS does.
 *
 * There is also the additional problem that the CHS values may be wrong
 * (eg if fdisk was run on a different system that used different BIOS
 * geometry).  We convert the CHS value to a LBA sector number using
 * the geometry from the BIOS, if the number matches we do a CHS read.
 */
.code32
	call	switch_to_realmode
.code16
	/* Check whether LBA is supported: INT 13h Function 41h */
	mov	$0x55aa, %bx
	mov	$0x41, %ah
	int	$0x13
	jc		.Lpmboot.bios_load_by_CHS
	cmpw	$0xaa55, %bx	/* magic ok? */
	jne	.Lpmboot.bios_load_by_CHS
	andw	$0x1, %cx		/* packet mode? */
	jz		.Lpmboot.bios_load_by_CHS
	/* return back to protected mode */
.code16
	calll	switch_to_protected_mode
.code32

.Lpmboot.bios_load_by_LBA:
	mov	$NUM_LOAD_RETRIES, %bx

__protected_mode_boot.load_os_by_LBA.loop_begin:
	movl	$IMAGE_BUFFER_SECTORS_SIZE, %eax
	cmpl	%eax, num_of_sectors_left
	jg		1f
	movl	num_of_sectors_left, %eax
	/* update the kernel image size in the img_lba_parameters_desc descriptor */
1:	movw	%ax, 2(%si)		/* update the packet descriptor lba_parameters_desc */
.code32
	call	switch_to_realmode
.code16
	/* Loading image using BIOS packet mode (DAP): INT 13h Function 42h */
.Lpmboot.bios_load_by_LBA.retry:
	movl	$lba_parameters_desc, %esi
	/* Restore the boot device number passed by the BIOS */
	movb	SavedBootDevice, %dl
	/* issue a syscall to the BIOS to read the image passing it the descriptor @lba_parameters_desc */
	mov	$0x4200, %ax	/* BIOS read LBA from disk using the descriptor lba_parameters_desc */
	int	$0x13				/* request BIOS to read from disk */
	/* The BIOS will update the actual no. of bytes read into lba_parameters_desc.length which is @ 2(%si) */
 	/* Refer to 'x86/documentation/BIOS_Service_Interrupts_PartB.text' for complete error codes (Table 00234). */
	jnc	__protected_mode_boot.copy_buffer	/* if successful than append the buffer to the kernel image area */

	/* otherwise handle the error */
.Lpmboot.lba.bios_load_error:
	xor	%ax, %ax		/* BIOS function 0 - Reset disk controller */
	int	$0x13			/* request BIOS to reset the disk controller */
	dec	%bx
	jnz	.Lpmboot.bios_load_by_LBA.retry			/* retry... */
	jmp	__protected_mode_error.error_load_os	/* ... otherwise give up and notify the user */

.code32
	call	switch_to_realmode
.code16
	/* Loading the image the legacy way specifying Cylinder, Head and Sector (C:H:S): INT 13h Function 2h */
.Lpmboot.bios_load_by_CHS:
	mov	0x1(%si), %dh		/* load head (see description above for reference) */
	mov	0x2(%si), %cx		/* load cylinder:sector (see description above for reference) */
	mov	$__realmode_boot_sequence, %bx	/* buffer area for the next boot stage where the code is linked to */
	mov	$0x0201, %ax		/* BIOS function 2h to read from disk by Cyl:Head:Sec */
	int	$0x13					/* request BIOS to read from disk */
	jc		__protected_mode_error.error_load_os		/* most BIOSes raises the carry flag (C) on error */

__protected_mode_boot.copy_buffer:
.code16
	calll	switch_to_protected_mode
.code32
	/* Copy (append) the buffer to the image area where the kernel image is located */
	xor	%eax, %eax
	movw	lba_parameters_desc.length, %ax
	addl	%eax, lba_parameters_desc.LBA_addr_low	/* and update the block offset of the image to read from */
	movl	$SECTOR_SIZE, %ecx
	xor	%edx, %edx	/* for the mul op */
	mull	%ecx	/* convert from sectors to bytes */
	/* TODO: Check the value of %edx after the multiplication operation above */
	movl	%eax, %ecx
	shr	$2, %ecx		/* convert from bytes to double words for movsl */
	movl	$load_buffer, %esi
	movl	kernel_image_addr, %edi
	addl	%eax, kernel_image_addr
	rep movsl		/* append the code to kernel area */
	/* check whether the whole kernel image has been just loaded */
	movw	lba_parameters_desc.length, %ax
	subl	%eax, num_of_sectors_left	/* update the number of sectors yet to be loaded */
	cmpl	$0, num_of_sectors_left
	jge	2f
1:	movl	$0, num_of_sectors_left
#ifdef PRINT_LOAD_PROGRESS
2:	movl	total_num_of_sectors, %eax
	movl	num_of_sectors_left, %ecx
	subl	%ecx, %eax
	movl	$100, %ecx
	xor	%edx, %edx
	mull	%ecx
	movl	total_num_of_sectors, %ecx
	xor	%edx, %edx
	divl	%ecx
	movl	$10, %ecx
	xor	%edx, %edx
	divl	%ecx
	test	%eax, %eax
	jz		__protected_mode_boot.progress_done
	movl	%eax, %ecx
	movl	$PROGRESS_BAR_LENGTH, %eax
	xor	%edx, %edx
	mull	%ecx
	mov	$10, %ecx
	xor	%edx, %edx
	divl	%ecx
	movl	%eax, %edx
	movl	$(PROGRESS_BAR_LENGTH + 12), %ecx
.code32
	call	switch_to_realmode
.code16
1: movw	$'\b', %ax
	call	printChar
	loop	1b
	movl	%edx, %ecx
2:	movw	$'#', %ax
	call	printChar
	loop	2b
	movl	$PROGRESS_BAR_LENGTH, %ecx
	sub	%edx, %ecx
	cmp	$0, %ecx
	jle	4f
3:	movw	$' ', %ax
	call	printChar
	loop 	3b
4: movw	$']', %ax
	call	printChar
	movw	$' ', %ax
	call	printChar
.code16
	calll	switch_to_protected_mode
.code32
	movl	total_num_of_sectors, %eax
	movl	num_of_sectors_left, %ecx
	subl	%ecx, %eax
	movl	$100, %ecx
	xor	%edx, %edx
	mull	%ecx
	movl	total_num_of_sectors, %ecx
	xor	%edx, %edx
	divl	%ecx
	pushl	%eax
	pushl	$ProgressPercFmt
	call	printf
	addl	$8, %esp
#endif

__protected_mode_boot.progress_done:
	cmpl	$0, num_of_sectors_left		/* are we done? */
	jle	__protected_mode_boot.load_os.end	/* if we are then jump to the kernel */
	movl	num_of_sectors_left, %eax	/* if we are not then update the number of sectors to read */
	jmp	__protected_mode_boot.load_os_by_LBA.loop_begin	/* and issue another read request to fetch another block */

.code32
__protected_mode_boot.load_os.end:

	/* Print NOTIFICATION: Loading the OS was successful */
	pushl	$OKStr
	call	printf
	addl	$4, %esp

#if 0
	/* before passing control to the kernel check its integrity and its authenticity */
__protected_mode_boot.verify_checksum:

	movl	$VerifyingStr, %eax
	call	puts

	/* read the checksum value embedded in the bootstrap image */
	movl	$__system_image_chksum__, %eax
	movl	(%eax), %eax
	movl	%eax, image_embedded_chksum
	movl	$(__system_image_chksum__ + 4), %eax
	movl	(%eax), %eax
	movl	%eax, image_embedded_chksum + 4

	/* compute the checksum of the system image */
	movl	$__system_image_end__, %eax
	subl	$__system_image_start__, %eax
	movl	%eax, %ecx
	movl	$image_computed_chksum, %eax
	movl	$START_PHYSADDR, %edx
	call	crc64

	/* compare the checksum computed directly from the system image and the checksum embedded */
	movl	image_embedded_chksum, %eax
	movl	image_computed_chksum, %edx
	cmpl	%eax, %edx
	jne	__protected_mode_boot.verify_checksum.failed
	movl	image_embedded_chksum + 4, %eax
	movl	image_computed_chksum + 4, %edx
	cmpl	%eax, %edx
	jne	__protected_mode_boot.verify_checksum.failed

	/* print NOTIFICATION: OK: Image integrity is valid */
	mov	$OKValidStr, %eax
	call	puts

__protected_mode_boot.verify_checksum.okay:
#endif

#ifdef CONFIG_BOOTSTRAP_DEBUG
	leal	bootstrap_parameters, %eax
	pushl	%eax
	pushl	$BootParamsStr
	call	printf
	addl	$8, %esp
	leal	START_PHYSADDR, %eax
	pushl	%eax
	pushl	$StartPhysStr
	call	printf
	addl	$8, %esp
#endif	/* CONFIG_BOOTSTRAP_DEBUG */

	/* print NOTIFICATION: Starting the OS */
	mov	$StartingOSStr, %eax
	call	puts

__start_kernel:

	/* pass the pointer to the kernel parameters and BIOS data protocol in
	 * register %eax as expected by the kernel startup code. */
	leal	x86_bootstrap_parameters, %eax

	/* pass the pointer to the bootstrap exception table descriptor in
	 * register %edx as exception by the kernel startup code. */
	leal	__debug_idt_pointer, %edx

	/*
	 * all good things come to an end, and this is it for the bootloader... (code should not return.)
	 */

	movl	$START_PHYSADDR, %ebx
	jmp	*%ebx	/* should not return */

	/*
	 * Obviously something went terribly wrong if we got to this point ;-(...
	 */

__start_kernel_error:
	/* print NOTIFICATION: Error occurred while switching to 64bit mode */
	mov	$FailedStr, %eax
	call	puts
#ifdef __x86_64__
	mov	$St64BitErrStr, %eax
#else
	mov	$St32BitErrStr, %eax
#endif
	call	puts

	jmp	__protected_mode_error.loop

__protected_mode_boot.verify_checksum.failed:
	mov	$ChecksumInvalidErrStr, %eax
	call	puts
#ifdef CONFIG_BOOTSTRAP_DEBUG
	pushl	image_computed_chksum + 4
	pushl	image_computed_chksum
	pushl	image_embedded_chksum + 4
	pushl	image_embedded_chksum
	pushl	$DbgVerifyStr
	call	printf
	addl	$12, %esp
#endif /* CONFIG_BOOTSTRAP_DEBUG */

__protected_mode_error:
	mov	$FatalErrorStr, %eax
	call	puts
	jmp	__protected_mode_error.loop

__protected_mode_error.error_load_os:
#ifdef PRINT_LOAD_PROGRESS
.code16
	movl	$(PROGRESS_BAR_LENGTH + 3), %ecx
1:
	movw	$'\b', %ax
	calll	__bios_Console_PrintChar
	loop 1b
	movl	$(PROGRESS_BAR_LENGTH + 3), %ecx
2:
	movw	$' ', %ax
	calll	__bios_Console_PrintChar
	loop 2b
	movl	$(PROGRESS_BAR_LENGTH + 3), %ecx
3:
	movw	$'\b', %ax
	calll	__bios_Console_PrintChar
	loop 3b
#endif /* PRINT_LOAD_PROGRESS */
.code16
	calll	switch_to_protected_mode
.code32
	mov	$FailedStr, %eax
	call	puts
	mov	$OSLoadFailureStr, %eax
	call	puts
	jmp	__protected_mode_error.loop

	.align 4
__protected_mode_error.loop:
	hlt
	jmp	__protected_mode_error.loop

/*
 * ______________________________________________________________________________
 * Helper subroutine to switch from realmode into protected-mode.
 */
	.align 4
	.globl switch_to_protected_mode
	.type	switch_to_protected_mode, @function
switch_to_protected_mode:
.code16

	cli

	/* Save the realmode environment's stack pointer and stack frame  */
	movl	%esp, realmode_stack
	movl	%ebp, realmode_stack_frame

	pushl	%eax
	movl	4(%esp), %eax
	movl	%eax, pm_saved_NIP
	popl	%eax

	pushfl
	pushal

	/* ensure the right boot GDT is installed */
	lgdt	bootstrap_GDT_desc_pointer
	/* restore the IDT of the protected-mode environment */
	movl	$saved_pmode_idt, %eax
	lidtl	(%eax)

	/* switch to protected mode */
	mov	%CR0, %eax
	or		$__arch_x86_CR0_PE, %eax
	mov	%eax, %CR0

	/* make the transition to 32-bit protected mode code and reload the CS */
	ljmp $__BOOT_PMODE_CS, $.Lswitch_to_protected_mode.setup

	.align 4
	.code32
.Lswitch_to_protected_mode.setup:

	/* set up the protected-mode segments */
	mov	$__BOOT_PMODE_DS, %eax
	mov	%eax, %ds
	mov	%eax, %es
	mov	%eax, %fs
	mov	%eax, %gs
	mov	%eax, %ss

	popal
	popfl

	/* Restore the protected mode boot stack */
	movl	protected_mode_stack, %esp
	movl	protected_mode_stack_frame, %ebp

	/* Restore the caller's return address */
	movl	pm_saved_NIP, %eax
	movl	%eax, (%esp)

.Lswitch_to_protected_mode.exit:
	ret

printChar:
.code16
	pushw	%cx
	pushw	%dx
	calll	__bios_Console_PrintChar
#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
	calll	__UART_SendCharacter
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */
	popw	%dx
	popw	%cx
	ret

.code32

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Protected mode read-only data Section  |                                                    //
 //  V                                         V                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .rodata, "a"
	.align 4

OKStr:				.asciz	"OK " __CONSOLE_ENDL
OKValidStr:			.asciz	"OK (valid) " __CONSOLE_ENDL
FailedStr:			.asciz	"FAILED! " __CONSOLE_ENDL
LoadingKernelStr:	.ascii	"Loading the Sybsilonii-MSSEC system image"
#ifdef PRINT_LOAD_PROGRESS
						.ascii	": \0"
#else
						.ascii	"... \0"
#endif
VerifyingStr:		.asciz	"Verifying the integrity of the system image... "
StartingOSStr:		.asciz	"Starting the Sybsilonii-MSSEC operating system... "
OSLoadFailureStr:	.asciz	"ERROR: Could not load the operating system!" __CONSOLE_ENDL
	.globl FatalErrorStr
FatalErrorStr:		.asciz	__CONSOLE_ENDL "ERROR: BOOT: Fatal executional error while in protected mode." __CONSOLE_ENDL "Cannot continue with bootstrap - SYSTEM HALTED." __CONSOLE_ENDL
ChecksumInvalidErrStr:	.asciz	"FAILED: The image is corrupted!" __CONSOLE_ENDL
ProgressBarFmt:	.ascii	"[%*c] "
ProgressPercFmt:	.asciz	"(%3u%%)... "
#ifdef __x86_64__
St64BitErrStr:	.asciz	__CONSOLE_ENDL "ERROR: BOOT: Fatal executional error occurred while starting lm64bit kernel." __CONSOLE_ENDL "Cannot continue with bootstrap - SYSTEM HALTED." __CONSOLE_ENDL
#else
St32BitErrStr:	.asciz	__CONSOLE_ENDL "ERROR: BOOT: Fatal executional error occurred while starting pm64bit kernel." __CONSOLE_ENDL "Cannot continue with bootstrap - SYSTEM HALTED." __CONSOLE_ENDL
#endif /* __x86_64__ */
#ifdef CONFIG_BOOTSTRAP_DEBUG
PMBootBanner:	.asciz	"DEBUG: BOOT: Entered x86 protected mode execution environment. " __CONSOLE_ENDL
DbgVerifyStr:	.asciz	"DEBUG: The embedded checksum is %llXh while the computed checksum is %llXh." __CONSOLE_ENDL
BootParamsStr:	.asciz	__CONSOLE_ENDL "DEBUG: The kernel parameters area is located at phys %p." __CONSOLE_ENDL
StartPhysStr:	.asciz	"DEBUG: The kernel start address is at phys %p." __CONSOLE_ENDL
#endif /* CONFIG_BOOTSTRAP_DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                             _                                                               //
 //  |  Protected mode Data Section  |                                                              //
 //  V                               V                                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .data

/*
 * _____________________________________________________________________________________________
 * The followings are the LBA parameters block DAP (Disk Access Packet) as per the
 * EDD (Enhanced Disk Drive) specifications passed to the BIOS to read the rest of the
 * OS image from disk or other bootable storage device
 */
	.align 4
	.type lba_parameters_desc, @object
lba_parameters_desc:
lba_parameters_desc.pktsz:				.word 16				/* packet length (bytes) */
lba_parameters_desc.length:			.word 0				/* number of sectors to read (updated in runtime) */
lba_parameters_desc.load_addr: 		.long load_buffer	/* transfer buffer area address */
lba_parameters_desc.LBA_addr_low:	.long 0				/* Lower 32bit of block address to read (updated in runtime) */
lba_parameters_desc.LBA_addr_high:	.long 0				/* Upper 32bit of block address to read  (updated in runtime) */
lba_parameters_desc.END:

	.type SavedBootDevice, @object
SavedBootDevice:				.byte	0

	.align 2
	.type SavedActivePartition, @object
SavedActivePartition:		.word	0

	.align 4
	.globl protected_mode_stack, protected_mode_stack_frame
protected_mode_stack:			.long __protected_mode_stack__
protected_mode_stack_frame:	.long __protected_mode_stack__
pm_saved_NIP:						.long 0

	.align 4
num_of_sectors_left:		.long 0
total_num_of_sectors:	.long 0
image_computed_chksum:	.long 0, 0
image_embedded_chksum:	.long 0, 0

	.align 8
kernel_parameters_data_ptr:	.long 0

	.align 4
kernel_image_addr:	.long START_PHYSADDR		/* current pointer to the kernel image buffer */
load_buffer:			.space IMAGE_BUFFER_SIZE + 1, 0
	.long 0

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
