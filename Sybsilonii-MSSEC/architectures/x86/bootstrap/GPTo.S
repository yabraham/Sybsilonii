
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : GPT.S                                                                          **
 **  Description : This is a GUID Partition Table (GPT) code and data for Sybsilonii boot on the  **
  *                x86 and x86-64 platforms.                                                      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The MBR is a special type of boot section in x86 and compatiable systems located at offset 0 **
 **  on every bootable medium (e.g. hard drives). It also holds the information about the         **
 **  partitions on the medium, which usually file systems.                                        **
 **  The MBR also contains executable code that function as a loader for Sybsilonii bootloader.   **
 **                                                                                               **
 **  The code in this file is loaded by the BIOS to %cs:%ip of 0000:7c00 and assumed by the code. **
 **  As the MBR originated in IBM PC XT the code in it (and so in this file as welll) is limited  **
 **  to a maximum of 512 bytes for both data and instructions.                                    **
 **                                                                                               **
 **  The BIOS prepares an initial execution environment for the MBR code as:                      **
 **   - Register setup: %cs:%ip = 0000:7c00h                                                      **
 **                   : %dl     = The logical boot drive number (starting from 80h).              **
 **                   : %si     = The pointer to the partition table on the boot device.          **
 **                                                                                               **
 **  The partition table is located at offset 1BEh after the beginning of the MBR and ends at     **
 **  offset 1FEh with the bootstrap signatgure 55AAh which is an MBR signature checked by the     **
 **  BIOS to detect bootable devices.                                                             **
 **                                                                                               **
 **  The layout of a generic partition table is as follows:                                       **
 **    .--------+--------------+--------------------------------------------------.               **
 **    | Offset | Size (bytes) | Description                                      |               **
 **    .--------+--------------+--------------------------------------------------.               **
 **    |    0h  |     446      | Bootstrap code                                   |               **
 **    |  1BEh  |      16      | Partition entry no. 1                            |               **
 **    |  1CEh  |      16      | Partition entry no. 2                            |               **
 **    |  1DEh  |      16      | Partition entry no. 3                            |               **
 **    |  1EEh  |      16      | Partition entry no. 4                            |               **
 **    |  1FEh  |       2      | BIOS bootable signature (55AAh)                  |               **
 **    .--------+--------------+--------------------------------------------------.               **
 **                                                                                               **
 **  The layout of a partition entry is as follows:                                               **
 **    .--------+--------------+--------------------------------------------------------.         **
 **    | Offset | Size (bytes) | Description                                            |         **
 **    .--------+--------------+--------------------------------------------------------.         **
 **    |    0   |      1       | Bootable flag (80h - bootable, 0h - non-bootable       |         **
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

/*
 * The code here is loaded to 0000:7c00h by the BIOS firmware
 */

#define BOOT_ADDR		0x7c00
#define BOOT_CSEG		(BOOT_ADDR / 16)

#ifdef CONFIG_BOOTSTRAP_START_PHYSADDR
#	define LOAD_ADDR	CONFIG_BOOTSTRAP_START_PHYSADDR
#else
#	define LOAD_ADDR	0x200
#endif

#if LOAD_ADDR < 0x1000
#	error The load address for the bootstrap code must be greater than 200h or the BIOS IVT will be overwritten!
#endif

	.section .bootstrap, "ax"
	.code16	/* realmode */

	.align 1
	.globl __boot_Start
__boot_Start:
	jmp	__boot_Start

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                        _                                                                    //
 //  |  Bootstrap data section  |                                                                   //
 //  V                          V                                                                   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

	.section .bootstrap.data, "aw"

	.globl BootDevice, ActivePartition

	.type BootDevice, @object
BootDevice:				.byte	0

	.align 2
	.type ActivePartition, @object
ActivePartition:		.word	0

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
