
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: kernel_segments.h                                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The layout of a segment selector is as follows:                                              **
 **                                                                                               **
 **    .-------------------------------.                                                          **
 **    | 15              3 | 2  | 1  0 |  TI: Table Indicator: 0 - GDT, 1 - LDT                   **
 **    |-------------------|----|------|  RPL: Requested Privilege Level.                         **
 **    |       Index       | TI | RPL  |                                                          **
 **    .-------------------------------.                                                          **
 **                                                                                               **
 ** Index (Bits 3 through 15) - Selects one of 8192 descriptors in the GDT or LDT. The processor  **
 **  multiplies the index value by 8 (the number of bytes in a segment                            **
 **  descriptor) and adds the result to the base address of the GDT or                            **
 **  LDT (from the GDTR or LDTR register, respectively).                                          **
 **                                                                                               **
 ** TI (Bit 2) - Specifies the descriptor table to use: clearing this flag selects the GDT;       **
 **  setting this flag selects the current LDT.                                                   **
 **                                                                                               **
 ** Requested Privilege Level (RPL) - (Bits 0 and 1) - Specifies the privilege level of the       **
 **  selector. The privilege level can range from 0 to 3, with 0 being the most privileged level. **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_KERNEL_SEGMENTS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_KERNEL_SEGMENTS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine/descriptors.h>
#include <architecture/machine/segment.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* Segment indices */
/* the NULL segment selector is at index 0 */
#define GDT_ENTRY_NULL_IDX						0
#define GDT_ENTRY_KERNEL_CS_IDX				1
#define GDT_ENTRY_KERNEL_DS_IDX				2
#define GDT_ENTRY_KERNEL_SS_IDX				GDT_ENTRY_KERNEL_DS_IDX
#define GDT_ENTRY_KERNEL_TSS_IDX				3	/* TSS segment descriptor is 16-bytes long thus occupies two slots in the GDT */
/* GDT_ENTRY_KERNEL_TSS_IDX + 1				4 */
#define GDT_ENTRY_SYSTEM_CS_IDX				5
#define GDT_ENTRY_SYSTEM_DS_IDX				6
#define GDT_ENTRY_SYSTEM_TSS_IDX				7	/* TSS segment descriptor is 16-bytes long thus occupies two slots in the GDT */
/* GDT_ENTRY_SYSTEM_TSS_IDX + 1				8 */
#define GDT_ENTRY_DRIVERLAND_CS_IDX			9
#define GDT_ENTRY_DRIVERLAND_DS_IDX			10
#define GDT_ENTRY_DRIVERLAND_TSS_IDX		11	/* TSS segment descriptor is 16-bytes long thus occupies two slots in the GDT */
/* GDT_ENTRY_DRIVERLAND_TSS_IDX + 1			12 */
#define GDT_ENTRY_USERLAND_CS_IDX			13
#define GDT_ENTRY_USERLAND_CS_32BIT_IDX	14	/* for supporting the SYSCALL/SYSRET instructions */
#define GDT_ENTRY_USERLAND_DS_IDX			15
#define GDT_ENTRY_USERLAND_CS_64BIT_IDX	16	/* Duplication of GDT_ENTRY_USERLAND_CS_IDX entry mainly for SYSRET/SYSCALL instructions */
#define GDT_ENTRY_USERLAND_TSS_IDX			17	/* TSS segment descriptor is 16-bytes long thus occupies two slots in the GDT */
/* GDT_ENTRY_USERLAND_TSS_IDX + 1			18 */

#if !defined __ASSEMBLER__
_Static_assert ( GDT_ENTRY_KERNEL_TSS_IDX + 1 < GDT_ENTRY_SYSTEM_CS_IDX, "TSS at GDT_TABLE[GDT_ENTRY_KERNEL_TSS_IDX] have been overwritten" );
_Static_assert ( GDT_ENTRY_SYSTEM_TSS_IDX + 1 < GDT_ENTRY_DRIVERLAND_CS_IDX, "TSS at GDT_TABLE[GDT_ENTRY_SYSTEM_TSS_IDX] have been overwritten" );
_Static_assert ( GDT_ENTRY_DRIVERLAND_TSS_IDX + 1 < GDT_ENTRY_USERLAND_CS_IDX, "TSS at GDT_TABLE[GDT_ENTRY_DRIVERLAND_TSS_IDX] have been overwritten" );
#endif /* !__ASSEMBLER__ */

/* Segment Requested Privilege Level (RPL) */
#define SEGSEL_RPL_KERNEL	__arch_x86_DPL_KERNEL
#define SEGSEL_RPL_SYSTEM	__arch_x86_DPL_SYSTEM
#define SEGSEL_RPL_DRIVER	__arch_x86_DPL_DRIVER
#define SEGSEL_RPL_USER		__arch_x86_DPL_USER

/*
 * Segment selectors. */

#define __KERNEL_CS		SEGMENT_SELECTOR	(GDT_ENTRY_KERNEL_CS_IDX,	SEGSEL_TI_GDT, SEGSEL_RPL_KERNEL)
#define __KERNEL_DS		SEGMENT_SELECTOR	(GDT_ENTRY_KERNEL_DS_IDX,	SEGSEL_TI_GDT, SEGSEL_RPL_KERNEL)
#define __KERNEL_TSS		SEGMENT_SELECTOR	(GDT_ENTRY_KERNEL_TSS_IDX,	SEGSEL_TI_GDT,	SEGSEL_RPL_KERNEL)
#define __KERNEL_SS		__KERNEL_DS	/* MUST be __KERNEL_DS (which is __KERNEL_CS + 8) in 64bit mode due to SYSCALL/SYSRET */

#define __SYSTEM_CS		SEGMENT_SELECTOR	(GDT_ENTRY_SYSTEM_CS_IDX,	SEGSEL_TI_GDT, SEGSEL_RPL_SYSTEM)
#define __SYSTEM_DS		SEGMENT_SELECTOR	(GDT_ENTRY_SYSTEM_DS_IDX,	SEGSEL_TI_GDT, SEGSEL_RPL_SYSTEM)
#define __SYSTEM_TSS		SEGMENT_SELECTOR	(GDT_ENTRY_SYSTEM_TSS_IDX,	SEGSEL_TI_GDT,	SEGSEL_RPL_SYSTEM)
#define __SYSTEM_SS		__SYSTEM_DS	/* MUST be __SYSTEM_DS (which is __SYSTEM_CS + 8) in 64bit mode due to SYSCALL/SYSRET */

#define __DRIVERLAND_CS		SEGMENT_SELECTOR	(GDT_ENTRY_DRIVERLAND_CS_IDX,		SEGSEL_TI_GDT, SEGSEL_RPL_DRIVER)
#define __DRIVERLAND_DS		SEGMENT_SELECTOR	(GDT_ENTRY_DRIVERLAND_DS_IDX,		SEGSEL_TI_GDT, SEGSEL_RPL_DRIVER)
#define __DRIVERLAND_TSS	SEGMENT_SELECTOR	(GDT_ENTRY_DRIVERLAND_TSS_IDX,	SEGSEL_TI_GDT,	SEGSEL_RPL_DRIVER)
#define __DRIVERLAND_SS		__DRIVERLAND_DS	/* MUST be __DRIVERLAND_DS (which is __DRIVERLAND_CS + 8) in 64bit mode due to SYSCALL/SYSRET */

#define __USERLAND_CS			SEGMENT_SELECTOR	(GDT_ENTRY_USERLAND_CS_IDX,			SEGSEL_TI_GDT, SEGSEL_RPL_USER)
/* __USERLAND_32BIT_CS is mainly for the SYSCALL/SYSRET instructions */
#define __USERLAND_32BIT_CS	SEGMENT_SELECTOR	(GDT_ENTRY_USERLAND_CS_32BIT_IDX,	SEGSEL_TI_GDT, SEGSEL_RPL_USER)
#define __USERLAND_DS			SEGMENT_SELECTOR	(GDT_ENTRY_USERLAND_DS_IDX,			SEGSEL_TI_GDT, SEGSEL_RPL_USER)
#define __USERLAND_TSS			SEGMENT_SELECTOR	(GDT_ENTRY_USERLAND_TSS_IDX,			SEGSEL_TI_GDT,	SEGSEL_RPL_USER)
#define __USERLAND_SS			__USERLAND_DS	/* MUST be __USERLAND_DS (which is __USERLAND_CS + 8) in 64bit mode due to SYSCALL/SYSRET */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_KERNEL_SEGMENTS_H__ */
