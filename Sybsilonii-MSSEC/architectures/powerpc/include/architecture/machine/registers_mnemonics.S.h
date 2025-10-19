
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    registers_mnemonics.h                                                           **
 **  Description: Definition of register mnemonics (names) for each of the processor's registers. **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_POWERPC_REGISTER_MNEMONICS_H__ )
#define __SYBSILONII_ARCHITECTURE_POWERPC_REGISTER_MNEMONICS_H__ __FILE__

/* ___________________________________________________________________
 * General Purpose Registers (GPRs)
 */
#define gpr0		0
#define gpr1		1
#define gpr2		2
#define gpr3		3
#define gpr4		4
#define gpr5		5
#define gpr6		6
#define gpr7		7
#define gpr8		8
#define gpr9		9
#define gpr10		10
#define gpr11		11
#define gpr12		12
#define gpr13		13
#define gpr14		14
#define gpr15		15
#define gpr16		16

/* ___________________________________________________________________
 * Special Purpose Registers (SPRs)
 */
#define xer			1		/* XER Register */
#define lr			8		/* Link Register */
#define ctr			9		/* Counter Register */
#define dsisr		18		/* DSISR */
#define dar			19		/* Data Address Register */
#define dec			22		/* Decrementer */
#define sdr1		25		/* SDR1 Register */
#define srr0		26		/* Save Restore Register 0 (saved PC) */
#define srr1		27		/* Save Restore Register 1 (saved MSR) */
#define sprg0		272	/* SPRG0 Register */
#define sprg1		273	/* SPRG1 Register */
#define sprg2		274	/* SPRG2 Register */
#define sprg3		275	/* SPRG3 Register */
#define ear			282	/* External Address Register (optional) */
#define tbl			284	/* Time Base Low Word */
#define tbu			285	/* Time Base Upper Word */
#define pvr			287	/* Processor Version Register */
#define ibat0u		528	/* Instruction BAT Register 0 Upper Word */
#define ibat0l		529	/* Instruction BAT Register 0 Lower Word */
#define ibat1u		530	/* Instruction BAT Register 1 Upper Word */
#define ibat1l		531	/* Instruction BAT Register 1 Lower Word */
#define ibat2u		532	/* Instruction BAT Register 2 Upper Word */
#define ibat2l		533	/* Instruction BAT Register 2 Lower Word */
#define ibat3u		534	/* Instruction BAT Register 3 Upper Word */
#define ibat3l		535	/* Instruction BAT Register 3 Lower Word */
#define dbat0u		536	/* Data BAT Register 0 Upper Word */
#define dbat0l		537	/* Data BAT Register 0 Lower Word */
#define dbat1u		538	/* Data BAT Register 1 Upper Word */
#define dbat1l		539	/* Data BAT Register 1 Lower Word */
#define dbat2u		540	/* Data BAT Register 2 Upper Word */
#define dbat2l		541	/* Data BAT Register 2 Lower Word */
#define dbat3u		542	/* Data BAT Register 3 Upper Word */
#define dbat3l		543	/* Data BAT Register 3 Lower Word */
#define tlbmiss	980	/* TLB Miss */
#define ptehi		981	/* PTE High */
#define ptelo		982	/* PTE Low */
#define dabr		1013	/* Data Address Breakpoint Register (optional) */

/* ___________________________________________________________________
 * Floating Point Registers (FPRs)
 */
#define fr0		0
#define fr1		1
#define fr2		2
#define fr3		3
#define fr4		4
#define fr5		5
#define fr6		6
#define fr7		7
#define fr8		8
#define fr9		9
#define fr10	10
#define fr11	11
#define fr12	12
#define fr13	13
#define fr14	14
#define fr15	15
#define fr16	16
#define fr17	17
#define fr18	18
#define fr19	19
#define fr20	20
#define fr21	21
#define fr22	22
#define fr23	23
#define fr24	24
#define fr25	25
#define fr26	26
#define fr27	27
#define fr28	28
#define fr29	29
#define fr30	30
#define fr31	31

#define vr0		0
#define vr1		1
#define vr2		2
#define vr3		3
#define vr4		4
#define vr5		5
#define vr6		6
#define vr7		7
#define vr8		8
#define vr9		9
#define vr10	10
#define vr11	11
#define vr12	12
#define vr13	13
#define vr14	14
#define vr15	15
#define vr16	16
#define vr17	17
#define vr18	18
#define vr19	19
#define vr20	20
#define vr21	21
#define vr22	22
#define vr23	23
#define vr24	24
#define vr25	25
#define vr26	26
#define vr27	27
#define vr28	28
#define vr29	29
#define vr30	30
#define vr31	31

#define evr0	0
#define evr1	1
#define evr2	2
#define evr3	3
#define evr4	4
#define evr5	5
#define evr6	6
#define evr7	7
#define evr8	8
#define evr9	9
#define evr10	10
#define evr11	11
#define evr12	12
#define evr13	13
#define evr14	14
#define evr15	15
#define evr16	16
#define evr17	17
#define evr18	18
#define evr19	19
#define evr20	20
#define evr21	21
#define evr22	22
#define evr23	23
#define evr24	24
#define evr25	25
#define evr26	26
#define evr27	27
#define evr28	28
#define evr29	29
#define evr30	30
#define evr31	31

/* ___________________________________________________________________
 * Register aliases
 */
#define sp			gpr1		/* Stack Pointer */

/* ___________________________________________________________________
 * Conditional register bitfield
 */
#define cr0			0
#define cr1			1
#define cr2			2
#define cr3			3
#define cr4			4
#define cr5			5
#define cr6			6
#define cr7			7

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_POWERPC_REGISTER_MNEMONICS_H__*/
