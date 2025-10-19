
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    segment.h                                                                       **
 **  Description: This file contains defintions and macros for the Intel x86 segment descriptors. **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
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
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_SEGMENT_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_SEGMENT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

/*
 * Segment:
 *    A logically contiguous chunk of memory with consistent processor state.
 * Segment Register:
 *    A register of the CPU that refers to a segment for a special use (e.g. SS, CS, DS ...).
 * Selector:
 *    A reference to a descriptor you can load into a segment register; the selector is an offset of
 *    a descriptor table entry. These entries are 8 bytes long, therefore selectors can have values
 *    of 0x00, 0x08, 0x10, 0x18, ...
 * Descriptor:
 *    A memory structure (part of a table) that tells the CPU the attributes of a given segment.
 */

/*
 * Each define here is for a specific flag in the descriptor.
 * Refer to the Intel documentation for a description of what each one does.
 */
#define __arch_x86_SEG_DESCTYPE(x)		((x) << 0x04) // Descriptor type (0 for system, 1 for code/data)
#define __arch_x86_SEG_PRES(x)			((x) << 0x07) // Present
#define __arch_x86_SEG_SAVL(x)			((x) << 0x0C) // Available for system use
#define __arch_x86_SEG_LONG(x)			((x) << 0x0D) // Long mode
#define __arch_x86_SEG_SIZE(x)			((x) << 0x0E) // Size (0 for 16-bit, 1 for 32)
#define __arch_x86_SEG_GRAN(x)			((x) << 0x0F) // Granularity (0 for 1B - 1MB, 1 for 4KB - 4GB)
#define __arch_x86_SEG_PRIV(x)			(((x) &  0x03) << 0x05) // Set privilege level (0 - 3)

#define __arch_x86_SEG_DATA_R				0x00 // Read-Only
#define __arch_x86_SEG_DATA_RA			0x01 // Read-Only, accessed
#define __arch_x86_SEG_DATA_RW			0x02 // Read/Write
#define __arch_x86_SEG_DATA_RWA			0x03 // Read/Write, accessed
#define __arch_x86_SEG_DATA_RD			0x04 // Read-Only, expand-down
#define __arch_x86_SEG_DATA_RDA			0x05 // Read-Only, expand-down, accessed
#define __arch_x86_SEG_DATA_RWD			0x06 // Read/Write, expand-down
#define __arch_x86_SEG_DATA_RWDA			0x07 // Read/Write, expand-down, accessed
#define __arch_x86_SEG_CODE_X				0x08 // Execute-Only
#define __arch_x86_SEG_CODE_XA			0x09 // Execute-Only, accessed
#define __arch_x86_SEG_CODE_XR			0x0A // Execute/Read
#define __arch_x86_SEG_CODE_XRA			0x0B // Execute/Read, accessed
#define __arch_x86_SEG_CODE_XC			0x0C // Execute-Only, conforming
#define __arch_x86_SEG_CODE_XCA			0x0D // Execute-Only, conforming, accessed
#define __arch_x86_SEG_CODE_XRC			0x0E // Execute/Read, conforming
#define __arch_x86_SEG_CODE_XRCA			0x0F // Execute/Read, conforming, accessed

#define __arch_x86_SEGMENT_CPL_MASK		0x3

#define __arch_x86_DPL_KERNEL		0
#define __arch_x86_DPL_SYSTEM		1
#define __arch_x86_DPL_DRIVER		3
#define __arch_x86_DPL_USER		3

#define __arch_x86_DPL_KERNEL_NAME	"kernel-space"
#define __arch_x86_DPL_SYSTEM_NAME	"system-space"
#define __arch_x86_DPL_DRIVER_NAME	"driverspace"
#define __arch_x86_DPL_USER_NAME		"userspace"

#define SEGSEL_TI_GDT	0
#define SEGSEL_TI_LDT	1

#define SEGMENT_SELECTOR_IDX_MASK	0x1FFF
#define SEGMENT_SELECTOR_TI_MASK		0x1
#define SEGMENT_SELECTOR_RPL_MASK	0x3

#define SEGMENT_SIZE_SHIFT				3
#define SEGMENT_SELECTOR_TI_SHIFT	2

#define SEGMENT_SELECTOR(idx,ti,rpl)													\
	  ((((idx) & SEGMENT_SELECTOR_IDX_MASK) << SEGMENT_SIZE_SHIFT) 			\
	|  (((ti ) & SEGMENT_SELECTOR_TI_MASK) << SEGMENT_SELECTOR_TI_SHIFT) 	\
	|   ((rpl) & SEGMENT_SELECTOR_RPL_MASK))

#define SEGMENT_SELECTOR_RPL(segsel)	((segsel) & SEGMENT_SELECTOR_RPL_MASK)
#define SEGMENT_SELECTOR_TI(segsel)		(((segsel) >> SEGMENT_SELECTOR_TI_SHIFT) & SEGMENT_SELECTOR_TI_MASK)
#define SEGMENT_SELECTOR_IDX(segsel)	(((segsel) >> SEGMENT_SIZE_SHIFT) & SEGMENT_SELECTOR_IDX_MASK)

#define __arch_x86_GDT_CODE_PL0 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(0)     | __arch_x86_SEG_CODE_EXRD

#define __arch_x86_GDT_DATA_PL0 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(0)     | __arch_x86_SEG_DATA_RDWR

#define __arch_x86_GDT_CODE_PL1 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(1)     | __arch_x86_SEG_CODE_EXRD

#define __arch_x86_GDT_DATA_PL1 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(1)     | __arch_x86_SEG_DATA_RDWR

#define __arch_x86_GDT_CODE_PL2 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(2)     | __arch_x86_SEG_CODE_EXRD

#define __arch_x86_GDT_DATA_PL2 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(2)     | __arch_x86_SEG_DATA_RDWR

#define __arch_x86_GDT_CODE_PL3 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(3)     | __arch_x86_SEG_CODE_EXRD

#define __arch_x86_GDT_DATA_PL3 \
	__arch_x86_SEG_DESCTYPE(1) | __arch_x86_SEG_PRES(1) 	| __arch_x86_SEG_SAVL(0) | \
	__arch_x86_SEG_LONG(0)     | __arch_x86_SEG_SIZE(1) 	| __arch_x86_SEG_GRAN(1) | \
	__arch_x86_SEG_PRIV(3)     | __arch_x86_SEG_DATA_RDWR

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_ss/fs/gs_segment
 * Description   : Read the ss/fs/gs segment register.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_ss_segment (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_fs_segment (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_gs_segment (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_write_ss/fs/gs_segment
 * Description   : Load the ss/fs/gs segment register with a specified segment address.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_write_ss_segment (unsigned long segment) __asmlinkage;
extern asmlinkage void __arch_x86_write_fs_segment (unsigned long segment) __asmlinkage;
extern asmlinkage void __arch_x86_write_gs_segment (unsigned long segment) __asmlinkage;

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_SEGMENT_H__ */
