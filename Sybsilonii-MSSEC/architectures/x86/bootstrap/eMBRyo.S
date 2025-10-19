
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : eMBRio.S                                                                       **
 **  Description : This is a Master Boot Record (MBR) code and data for Sybsilonii boot on the    **
 **                x86 and x86-64 platforms.                                                      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The MBR is a special type of sector in x86 and compatiable systems located at offset 0 on    **
 **  every bootable medium (e.g. hard drives). It also holds the information about the            **
 **  partitions on the medium, which usually file systems.                                        **
 **  The MBR also contains executable code that function as a loader for Sybsilonii bootloader.   **
 **                                                                                               **
 **  The following sequence of opeartions are initiated by the BIOS on boot:                      **
 **                                                                                               **
 **    1. The MBR sector is checked to have the value AA55h at offset 1FEh.                       **
 **    2. If the MBR does not contain the aforementioned value the BIOS moves to other boot       **
 **       device aborts the boot sequence or reboots.                                             **
 **    3. If the MBR checks, it is loaded by the BIOS at address 0000:7C000h.                     **
 **    4. The BIOS transfer control to the bootloader code which is expected to exist at the      **
 **       0000:7C00h address above.                                                               **
 **    5. The BIOS's role is over and the bootloader code takes control of the system.            **
 **                                                                                               **
 **  The code in this file is loaded by the BIOS to %cs:%ip of 0000:7c00 and assumed by the code. **
 **  As the MBR originated in IBM PC XT the code in it (and so in this file as welll) is limited  **
 **  to a maximum of 512 bytes for both data and instructions.                                    **
 **                                                                                               **
 **  The BIOS prepares an initial execution environment for the MBR code as follows:              **
 **   - Register setup: %cs:%ip = 0000:7c00h                                                      **
 **      : %dl = The logical boot device number (counting from 80h).                              **
 **      : %si = The pointer to the partition table from which the bootstrap was loaded.          **
 **   - Stack is set up (%ss:%sp).                                                                **
 **   - BIOS IVT installed at offset 0 and callable vis BIOS system calls (intX).                 **
 **                                                                                               **
 **  The partition table is located at offset 1BEh after the beginning of the MBR and ends at     **
 **  offset 1FEh with the bootstrap signatgure 55AAh which is an MBR signature checked by the     **
 **  BIOS to detect bootable devices.                                                             **
 **                                                                                               **
 **  The layout of the MBR is as follows:                                           Linker Syms:  **
 **    .--------+--------------+--------------------------------------------------. <-&MBR_Start  **
 **    | Offset | Size (bytes) | Description                                      |               **
 **    .--------+--------------+--------------------------------------------------.               **
 **    |    0h  |     446      | Bootstrap code                                   |               **
 **    .------- Partitions Table -------------------------------------------------.               **
 **    |  1BEh  |      16      | Partition entry no. 1                            | <-&MBR_Partit **
 **    |  1CEh  |      16      | Partition entry no. 2                            |     ionTable  **
 **    |  1DEh  |      16      | Partition entry no. 3                            |               **
 **    |  1EEh  |      16      | Partition entry no. 4                            |               **
 **    .------- End of Partitions Table ------------------------------------------. <-&MBR_Partit **
 **    |  1FEh  |       2      | BIOS bootable signature (55AAh)                  |     ionTable_ **
 **    .--------+--------------+--------------------------------------------------. <-.   End     **
 **                                                                                   |_&MBR_End  **
 **  The layout of a partition entry is as follows:                                               **
 **    .--------+--------------+--------------------------------------------------------.         **
 **    | Offset | Size (bytes) | Description                                            |         **
 **    .--------+--------------+--------------------------------------------------------.         **
 **    |    0   |      1       | Bootable flag (80h - bootable, 0h - non-bootable)      |         **
 **    .--------+--------------+--------------------------------------------------.     |         **
 **    |    1   |      3       | Start sector CHS (Cylinder, Head, Sector) address      |         **
 **    |        |              |  [0..7]   : Head (8 bit)                               |         **
 **    |        |              |  [8..13]  : Sector (6 bit)                             |         **
 **    |        |              |  [14..23] : Cylinder (10 bit)                          |         **
 **    .--------+--------------+--------------------------------------------------------|         **
 **    |    4   |      1       | Partition type                                         |         **
 **    .--------+--------------+--------------------------------------------------------|         **
 **    |    5   |      3       | End sector CHS address (see Start sector CHS above)    |         **
 **    .--------+--------------+--------------------------------------------------.     |         **
 **    |    8   |      4       | Linear (absolute) block address (LBA) of first sector  |         **
 **    .--------+--------------+--------------------------------------------------------|         **
 **    |   12   |      4       | Number of sectors                                      |         **
 **    .--------+--------------+--------------------------------------------------------.         **
 **                                                                                               **
 **  The boostrap code starts with the processor in real mode it then sets up the bootstrap       **
 **  execution environment and finally switch into protected mode.                                **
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
#include <architecture/machine/processor.h>
#include <architecture/boot/boot_segments.h>
#include <architecture/assembler.h>
#include <console.h>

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

#define	NUM_LOAD_RETRIES	3

	.section .bootstrap.text, "ax"
	.code16	/* realmode */

	.align 1
	.globl __boot_Start
__boot_Start:

	mov	%dl, BootDevice				/* save the boot device number passed by the BIOS */
	mov	$(START_ADDR + __MBR_partition_table_lma__), %bx	/* point to the partition table */
	mov	$4, %cx		/* the number of partition entries */
	xor	%si, %si		/* reg %si will point to the active partition if found */

	/* Scan the partition table for an active partition to boot from: */
.Lboot_Start.scan_partitions:
	cmpb	$0x80, (%bx)
	jne	.Lboot_Start.next_partition
	test	%si, %si							/* found another active partition to boot? */
	jnz	.Lboot_Start.scan_error		/* indeed another partition is active - this is an error */
	mov	%bx, %si							/* point to the active partition found */
	jmp	.Lboot_Start.boot_active

	/* Move to the next partition entry */
.Lboot_Start.next_partition:
	add	$16, %bx					/* each partition entry is 16 bytes long (see description of this file) */
	loop	.Lboot_Start.scan_partitions
	test	%si, %si					/* found an active partition to boot? */
	jnz	.Lboot_Start.boot_active

	/* Scan exhausted and no active partition was found */
.Lboot_Start.no_active_partition:
	mov	$NoActivePartitionStr, %si
	call	START_ADDR + printString
	jmp	.Lboot_Start.abort_boot

	/* Scan completed successfully so boot the active partition that was found */
.Lboot_Start.boot_active:
	mov	%si, ActivePartition		/* save the active boot partition found previously */
	/* check for sane drive number passed by the BIOS as some BIOSes are
	 * notorious for passing invalid values */
	movb	BootDevice, %dl		/* restore the boot device number passed by the BIOS */
#if 0
#ifndef CONFIG_BOOTSTRAP_SKIP_SANITY_CHECKS
	cmp	$0x8f, %dl
	jle	.Lboot_Start.L3
.Lboot_Start.L1:
	mov	(%si), %dl		/* load drive */
	cmp	$0x8f, %dl
	jle	.Lboot_Start.L3
.Lboot_Start.L2:
	mov	$0x80, %dl		/* override BIOS drive number and set to first boot disk 0 */
.Lboot_Start.L3:
#endif /* CONFIG_BOOTSTRAP_SKIP_SANITY_CHECKS */
#endif

	/* Load the next stage bootloader and check whether the BIOS supports packet-mode transfers */
.Lboot_Start.load_bootstrap:
/*
 * We can load the next bootloader by a performing either CHS (Cylinder, Head, Sector)
 * or an LBA (Logical Block Address) read. LBA is the better method; however and
 * unfortunately not all systems support it. Also some may contain a separate
 * (e.g. SCSI) BIOS that doesn't support it even when the main BIOS does.
 *
 * There is also the additional problem that the CHS values may be wrong
 * (eg if fdisk was run on a different system that used different BIOS
 * geometry).  We convert the CHS value to a LBA sector number using
 * the geometry from the BIOS, if the number matches we do a CHS read.
 */
	/* Check whether LBA is supported: INT 13h Function 41h */
	mov	$0x55aa, %bx
	mov	$0x41, %ah
	int	$0x13
	jc		.Lboot_Start.bios_load_by_CHS
	cmpw	$0xaa55, %bx	/* magic ok? */
	jne	.Lboot_Start.bios_load_by_CHS
	andw	$0x1, %cx		/* packet mode? */
	jz		.Lboot_Start.bios_load_by_CHS

	/* Loading using BIOS packet mode: INT 13h Function 42h */
.Lboot_Start.bios_load_by_LBA:
	mov	ActivePartition, %si
	mov	8(%si), %ax		/* LBA address (low word) */
	mov	%ax, mbr_lba_parameters_desc.LBA_addr_low
	mov	10(%si), %ax	/* LBA address (high word) */
	mov	%ax, mbr_lba_parameters_desc.LBA_addr_high
	mov	$mbr_lba_parameters_desc, %si

	mov	$NUM_LOAD_RETRIES, %bx
.Lboot_Start.bios_load_by_LBA.retry:
	/* Issue a syscall to the BIOS to read the image passing it the descriptor @mbr_lba_parameters_desc */
	mov	$0x4200, %ax	/* BIOS read LBA from disk using the descriptor mbr_lba_parameters_desc */
	int	$0x13				/* request BIOS to read from disk */
 	/* refer to 'x86/documentation/BIOS_Service_Interrupts_PartB.text' for complete error codes (Table 00234). */
	jnc	.Lboot_Start.relocate_second_stage	/* if successful than relocate the 2nd stage code and jump to it */

.Lboot_Start.bios_load_by_LBA.error:
	xor	%ax, %ax		/* BIOS function 0 - Reset disk controller and reinit mass storage system */
	int	$0x13			/* request BIOS to reset the disk controller and reinit mass storage system */
	dec	%bx			/* increase number of attempts made */
	jnz	.Lboot_Start.bios_load_by_LBA.retry	/* if one more attempt is possible then retry */
	jmp	.Lboot_Start.error_load_bootstrap	/* if successful than relocate the 2nd stage code and jump to it */

	/* Loading the legacy way specifying Cylinder, Head and Sector (C:H:S): INT 13h Function 2h */
.Lboot_Start.bios_load_by_CHS:
	mov	0x1(%si), %dh		/* load head (see description above for reference) */
	mov	0x2(%si), %cx		/* load cylinder:sector (see description above for reference) */
	mov	$__realmode_boot_sequence, %bx	/* buffer area for the next boot stage where the code is linked to */
	mov	$0x0201, %ax		/* BIOS function 2h to read from disk by Cyl:Head:Sec */
	int	$0x13					/* request BIOS to read from disk */
 	/* refer to 'x86/documentation/BIOS_Service_Interrupts_PartB.text' for complete error codes (Table 00234). */
	jc		.Lboot_Start.error_load_bootstrap	/* most BIOSes raises the carry flag (C) on error */

	/* Relocate to the link address */
.Lboot_Start.relocate_second_stage:
	mov	mbr_lba_parameters_desc.load_addr, %si
	add	$__realmode_boot_sequence, %si
	mov	$__realmode_boot_sequence, %di
	mov	$__bootstrap_image_end__, %cx
	rep movsb		/* relocate the code to its link address */

.Lboot_Start.start_second_stage:
	/* okay now, jump to the next boot stage whose code was just loaded */
	ljmp	$0, $__realmode_boot_sequence		/* jump to %cs:%ip of 0000h:__realmode_boot_sequence */

	/* should not return, but in any case... */
	mov	$BootloaderBootFailureStr, %si
	call	START_ADDR + printString
	jmp	.Lboot_Start.abort_boot

.Lboot_Start.scan_error:
	mov	$InvalidPartitionTableStr, %si
	call	START_ADDR + printString
	jmp	.Lboot_Start.abort_boot

.Lboot_Start.error_load_bootstrap:
	mov	$BootloaderLoadFailureStr, %si
	call	START_ADDR + printString

.Lboot_Start.abort_boot:
#ifdef CONFIG_BOOTSTRAP_BOOT_OTHER_ON_FAILURE
	int	$0x18		/* request BIOS to resort to other boot options */
#endif
.Lboot_Start.abort_boot.endless_loop:
	sti
	hlt
	jmp	.Lboot_Start.abort_boot.endless_loop

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                  _                                                          //
 //  |  Bootstrap read-only data section  |                                                         //
 //  V                                    V                                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .bootstrap.rodata, "a"

InvalidPartitionTableStr:	.asciz	"E: The partition table is invalid!" __CONSOLE_ENDL "\n"
NoActivePartitionStr:		.asciz	"E: There is no active partition!" __CONSOLE_ENDL "\n"
BootloaderLoadFailureStr:	.asciz	"E: Could not load the bootloader!" __CONSOLE_ENDL "\n"
BootloaderBootFailureStr:	.asciz	"FAILED!" __CONSOLE_ENDL "\n"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                        _                                                                    //
 //  |  Bootstrap data section  |                                                                   //
 //  V                          V                                                                   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .bootstrap.data, "aw"

/*
 * _____________________________________________________________________________________________
 * The followings are the LBA parameters block DAP (Disk Access Packet) as per the
 * EDD (Enhanced Disk Drive) specifications passed to the BIOS to read the next boot
 * stage code from disk or other bootable storage device
 */
	.align 4
	.type mbr_lba_parameters_desc, @object
mbr_lba_parameters_desc:
mbr_lba_parameters_desc.pktsz:			.word 16		/* packet length (bytes) */
mbr_lba_parameters_desc.length:			.word __bootstrap_image_n_sectors__	/* number of sectors to read (updated at runtime) */
mbr_lba_parameters_desc.load_addr: 		.long __realmode_boot_sequence		/* transfer buffer area address */
mbr_lba_parameters_desc.LBA_addr_low:	.long 0
mbr_lba_parameters_desc.LBA_addr_high:	.long 0
mbr_lba_parameters_desc.END:

	.globl BootDevice, ActivePartition

	.type BootDevice, @object
BootDevice:				.byte	0

	.align 2
	.type ActivePartition, @object
ActivePartition:		.word	0

	/* Placed by the linker at offset 0x1BE */
	.section .MBR_partition_table, "a"
MBR_PartitionTable:

	/* Bootable magic */
	.byte	0x80		/* mark the partition as active (bootable) */
	/* Start sector: */
	.byte	0		/* [0..7]   : Head (8 bit)       */
	.byte	1		/* [8..13]  : Sector (6 bit)     */
	.byte	0		/* [14..23] : Cylinder (10 bit)  */
	.byte	1		/* partition type */
	/* End sector: */
	.byte	7		/* [0..7]   : Head (8 bit)       */
	.byte	63		/* [8..13]  : Sector (6 bit)     */
	.byte	200	/* [14..23] : Cylinder (10 bit)  */
	/* Linear Block Address (LBA): */
	.long	0
	.long __image_n_sectors__	/* the total number of sectors */

.fill 0x30,0x1,0x0
MBR_PartitionTable_End:

	/* Placed by the linker at offset 0x1FE */
	.section .BIOS_bootsector_signature, "a"	/* read-only */
	.byte 0x55, 0xAA

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
