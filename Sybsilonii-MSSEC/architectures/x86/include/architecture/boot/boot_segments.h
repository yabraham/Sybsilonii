
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    boot_segments.h                                                                 **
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
#if !defined ( __SYBSILONII_ARCHITECTURE_X86_BOOT_SEGMENTS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_BOOT_SEGMENTS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine/segment.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* Segment indices */
/* the NULL segment selector is at index 0 */
#define GDT_ENTRY_BOOT_PMODE_NULL_IDX		0
#define GDT_ENTRY_BOOT_PMODE_CS_IDX			1
#define GDT_ENTRY_BOOT_PMODE_DS_IDX			2
#define GDT_ENTRY_BOOT_RMODE_CS_IDX			3
#define GDT_ENTRY_BOOT_RMODE_DS_IDX			4
#define GDT_ENTRY_BOOT_TSS_IDX				5

/* Segment selectors */
#define __BOOT_PMODE_CS				SEGMENT_SELECTOR(GDT_ENTRY_BOOT_PMODE_CS_IDX, SEGSEL_TI_GDT, 0)
#define __BOOT_PMODE_DS				SEGMENT_SELECTOR(GDT_ENTRY_BOOT_PMODE_DS_IDX, SEGSEL_TI_GDT, 0)
#define __BOOT_RMODE_CS				SEGMENT_SELECTOR(GDT_ENTRY_BOOT_RMODE_CS_IDX, SEGSEL_TI_GDT, 0)
#define __BOOT_RMODE_DS				SEGMENT_SELECTOR(GDT_ENTRY_BOOT_RMODE_DS_IDX, SEGSEL_TI_GDT, 0)
#define __BOOT_TSS					SEGMENT_SELECTOR(GDT_ENTRY_BOOT_TSS_IDX, SEGSEL_TI_GDT, 0)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_BOOT_SEGMENTS_H__ */
