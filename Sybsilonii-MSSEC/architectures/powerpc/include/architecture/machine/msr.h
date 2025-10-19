
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    msr.h                                                                           **
 **  Description: This file contains defintion of the PowerPC Machine State Register (MSR) and    **
 **               some utility macros. The MSR defines the state and the functional mode (e.g.    **
 **               User / Supervisor mode, responsiveness to external interrupt, etc.) of the      **
 **               PowerPC processor and can be read and altered only in Supervisor mode.          **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_POWERPC_MSR_H__ )
#define __SYBSILONII_ARCHITECTURE_POWERPC_MSR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* MSR bits of the 32bit PowerPC
 * -------------------------------------------------------------------------- */
#define MSR_LE		(1 << 0)		/* Little-endian mode enable */
#define MSR_RI		(1 << 1)		/* Recoverable exception */
#define MSR_DR		(1 << 3)		/* Data address translation */
#define MSR_IR		(1 << 5)		/* Instruction address translation */
#define MSR_IP		(1 << 6)		/* Exception prefix */
#define MSR_FE1	(1 << 8)		/* Floating point exception mode 1 */
#define MSR_BE		(1 << 9)		/* Branch trace enable (optional) */
#define MSR_SE		(1 << 10)	/* Single-step trace enable (optional) */
#define MSR_FE0	(1 << 11)	/* Floating point exception mode 0 */
#define MSR_ME		(1 << 12)	/* Machine check enable */
#define MSR_FP		(1 << 13)	/* Floating Point unit */
#define MSR_PR		(1 << 14)	/* Privilige / User mode */
#define MSR_EE		(1 << 15)	/* External Exceptions enable */
#define MSR_ILE	(1 << 16)	/* Exception little-endian mode */
#define MSR_POW	(1 << 18)	/* Power management enable (machine-dependant) */

/* Hardware Implementation Dependant 0 (HID0) bits
 * -------------------------------------------------------------------------- */
#define HID0_STEN		(1 << 24)
#define HID0_ICE		(1 << 15)		/* Instruction Cache Enable */
#define HID0_DCE		(1 << 14)		/* Data Cache Enable */
#define HID0_ICFI		(1 << 11)
#define HID0_DCI		(1 << 10)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern uint32_t	machine_MSR_read	(void);
extern void			machine_MSR_write	(uint32_t msr);

static inline bool machine_interrupts_enable		(void);
static inline bool machine_interrupts_disable	(void);
static inline bool machine_interrupts_restore	(uint32_t msr);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bool
machine_interrupts_enable (void)
{
	uint32_t msr = machine_MSR_read();
	machine_MSR_write(msr | MSR_EE);
	return (msr & MSR_EE) != 0;
}

static inline bool
machine_interrupts_disable (void)
{
	uint32_t msr = machine_MSR_read();
	machine_MSR_write(msr & (~MSR_EE));
	return (msr & MSR_EE) != 0;
}

static inline bool
machine_interrupts_restore (const uint32_t msr)
{
	machine_MSR_write((machine_MSR_read() & (~MSR_EE)) | (msr & MSR_EE));
	return (msr & MSR_EE) != 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_POWERPC_MSR_H__ */
