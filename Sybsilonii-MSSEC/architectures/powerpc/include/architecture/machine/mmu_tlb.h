
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mmu_tlb.h                                                                       **
 **  Description: This file contains defintions and macros for the PowerPC MMU's Translation      **
 **                Look-aside Buffers (TLB).                                                      **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **   This code follows the PowerPC Architecture and Execution Environment as specified and       **
 **   described in the official PowerPC documents and manuals:                                    **
 **     "The Programming Environments For 32-Bit Microprocessors" by IBM and Motorola,            **
 **     Book   I -- "PowerPC User Instruction Set Architecture",                                  **
 **     Book  II -- "PowerPC Virtual Environment Architecture",                                   **
 **     Book III -- "PowerPC Operating Environment Architecture"                                  **
 ** _____________________________________________________________________________________________ **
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
#if !defined ( __SYBSILONII_ARCHITECTURE_POWERPC_MMU_TLB_H__ )
#define __SYBSILONII_ARCHITECTURE_POWERPC_MMU_TLB_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

typedef struct {
	unsigned int v				: 1;	/* Valid */
	unsigned int vsid			: 24;	/* Virtual Segment ID */
	unsigned int h				: 1;	/* Primary/secondary hash */
	unsigned int api			: 6;	/* Abbreviated Page Index */
	unsigned int rpn			: 20;	/* Real Page Number */
	unsigned int reserved0	: 3;	/* RESERVED */
	unsigned int r 			: 1;	/* Reference */
	unsigned int c 			: 1;	/* Change */
	unsigned int wimg 		: 4;	/* Access control */
	unsigned int reserved1	: 1;	/* RESERVED */
	unsigned int pp 			: 2;	/* Page protection */
} phte_t;

typedef struct {
	unsigned int v				: 1;
	unsigned int vsid			: 24;
	unsigned int reserved0	: 1;
	unsigned int api			: 6;
} pte_high_t;

typedef struct {
	unsigned int rpn			: 20;
	unsigned int xpn			: 3;
	unsigned int reserved0	: 1;
	unsigned int c				: 1;
	unsigned int wimg			: 4;
	unsigned int x				: 1;
	unsigned int pp			: 2;
} pte_low_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_POWERPC_MMU_TLB_H__ */
