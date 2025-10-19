
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    debugUart.S                                                                     **
 **  Description: This module contains the code to initialize and use the AMCC/FSL PowerPC UART   **
 **               unit for debug purposes (and memDiag's output.)                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   This code follows the PowerPC Architecture and Execution Environment as specified and       **
 **   described in the official PowerPC documents and manuals:                                    **
 **     "The Programming Environments For 32-Bit Microprocessors" by IBM and Motorola,            **
 **     Book   I -- "PowerPC User Instruction Set Architecture",                                  **
 **     Book  II -- "PowerPC Virtual Environment Architecture",                                   **
 **     Book III -- "PowerPC Operating Environment Architecture"                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/****************************************************************************
 *   Notes:                                                                 *
 *      1. The stack is not inialized. Care must be taken when calling      *
 *         functions. Do not nest function calls.                           *
 *      2. Some of the registers are allocated to specific functions.       *
 *         Do not overwrite the values.                                     *
 ****************************************************************************/

/****************************************************************************
 *                               Include Files                              *
 ****************************************************************************/

#include <assembler.h>
#include <assembly/function_linkage.h>
#include <ppc_asm.tmpl>
#include <ppc_defs.h>
#include <config.h>
#include <watchdog.h>

#define UART_LSR_THRE	0x20		/* Xmit holding register empty */

/****************************************************************************
 *                             Begin Code Section                           *
 ****************************************************************************/
	.section .debugUart.text,"ax"
	.align 4

/**********************************************************************************/
/*                                                                                */
/*      UART controller initialization and access for debug and diagnostics       */
/* ______________________________________________________________________ ░░░▒▒▓█ */
/*                                                                                */
/**********************************************************************************/

#ifndef CONFIG_CONS_INDEX
#error CONFIG_CONS_INDEX must be defined for memDiag output on PPC44x
#endif

#if CONFIG_CONS_INDEX == 1
#define CONFIG_SYS_COM	CONFIG_SYS_NS16550_COM1
#elif CONFIG_CONS_INDEX == 2
#define CONFIG_SYS_COM	CONFIG_SYS_NS16550_COM2
#else
#error CONFIG_CONS_INDEX value is invalid
#endif

#ifndef CONFIG_SYS_NS16550_IER
#define CONFIG_SYS_NS16550_IER	0x00
#endif

/****************************************************************************
 *                                                                          *
 *     RoutineName:   debugUartInit()                                       *
 *                                                                          *
 *     Description:   Initialize the M8260's SCC and UART controllers for   *
 *                    debug and diagnostics purposes.                       *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  Success or failure (see code)                         *
 *                                                                          *
 ****************************************************************************/

	.global debugUartInit
debugUartInit:
debugUartInitExit:

		/* should have been initialized by U-Boot already */
		blr			/* Return to caller */

/* debugUartInit - Routine end                                                                    */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   debugUartWriteCh(ch)                                  *
 *                                                                          *
 *     Description:   Send a character to the UART's TxD.                   *
 *                                                                          *
 *     Parameters:    r3: character to transmit.                            *
 *                                                                          *
 *     Return Value:  Success or failure (see code)                         *
 *                                                                          *
 *     Registers Modified:  r4,r5                                           *
 *                                                                          *
 ****************************************************************************/

	.global debugUartWriteCh
debugUartWriteCh:

		/* register r3 should contain the character to transmit */

		/* Routine setup                                                                          */
		/* ______________________________________________________________________________ ░░░▒▒▓█ */

		lis		r4,CONFIG_SYS_COM@h
		ori		r4,r4,CONFIG_SYS_COM@l

debugUartWriteCh_SpinWait:
		lbz		r5,5(r4)
		andi.		r5,r5,UART_LSR_THRE
		cmpwi		r5,0
		beq		debugUartWriteCh_SpinWait

		/* Transmit the character to the UART                                                     */
		/* ______________________________________________________________________________ ░░░▒▒▓█ */

debugUartWriteCh_Loop:
		stb		r3,0(r4)						/* Write the character to the Tx buffer   */

		/* Wait for the UART for finish transmitting the character by polling its Tx Ready      */
		/* ______________________________________________________________________________ ░░░▒▒▓█ */

debugUartWriteCh_LoopEnd:

debugUartWriteChExit:
		blr													/* Return to caller                        */

/* debugUartWriteCh - Routine end                                                         */
/* ______________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   debugUartWriteString(string_ptr)                      *
 *                                                                          *
 *     Description:   Send a NULL-terminated string to the UART's TxD.      *
 *                                                                          *
 *     Parameters:    r3: NULL terminated string pointer.                   *
 *                                                                          *
 *     Return Value:  Success or failure (see code)                         *
 *                                                                          *
 *     Registers Modified:  r3,r4,r5,r9,r10                                 *
 *                                                                          *
 ****************************************************************************/

	.global debugUartWriteString
debugUartWriteString:

		/* register r3 should point to the NULL terminated string to transmit */

		mflr		r30		/* Save return address */

		/* Transmit a character from the string to the UART                                       */
		/* ______________________________________________________________________________ ░░░▒▒▓█ */

debugUartWriteString_Loop:
		lbz		r9,0(r3)					/* read character from string                 */
		cmpwi		r9,0						/* Check for the NULL terminator character    */
		beq		debugUartWriteString_LoopEnd
		mr			r10,r3
		mr			r3,r9
		bl			debugUartWriteCh
		mr			r3,r10

		/* Increment the string pointer and execute the next iteration                            */
		/* ______________________________________________________________________________ ░░░▒▒▓█ */

		addi		r3,r3,1
		b			debugUartWriteString_Loop

debugUartWriteString_LoopEnd:

debugUartWriteStringExit:
		mtlr		r30			/* Restore return address   */
		blr						/* Return to caller                        */

/* debugUartWriteString - Routine end                                                     */
/* ______________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   debugUartWriteHex32(hex_number)                       *
 *                                                                          *
 *     Description:   Format the hexadecimal number hex_number to a string  *
 *                    representation and write it out the UART.             *
 *                                                                          *
 *     Parameters:    r3: Hexdecimal number.                                *
 *                                                                          *
 *     Return Value:  None.                                                 *
 *                                                                          *
 *     Registers Modified:  r3,r4,r5,r20,r21,r22,r23,r29,r30,r31            *
 *                                                                          *
 ****************************************************************************/

	.global debugUartWriteHex32
debugUartWriteHex32:

		mflr		r30			/* Save return address   */
		mfctr		r31			/* Save counter register */

		/* register r3 should contain the hexadecimal number to format and write */

		/* Routine setup                                                                       */
		/* ___________________________________________________________________________ ░░░▒▒▓█ */

		lis		r20,0xF0000000@h
		addi		r20,r20,0xF0000000@l
		lis		r21,0x90000000@h
		addi		r21,r21,0x90000000@l

		li			r22,8
		mtctr		r22

debugUartWriteHex32Loop:
		and		r22,r3,r20	/* r22 <- number & 0xF0000000         */
		srwi		r23,r22,28	/* r23 <- (number & 0xF0000000) >> 28 */
		rlwinm	r23,r23,0,0xFF

		cmplw		r22,r21		/* Is it alpha? */
		bgt		debugUartWriteHex32_Alpha

debugUartWriteHex32_Digit:
		addi		r23,r23,'0'
		b			debugUartWriteHex32_Write

debugUartWriteHex32_Alpha:
		addi		r23,r23,'A'
		subi		r23,r23,0xA

debugUartWriteHex32_Write:
		mfctr		r28

		mr			r29,r3				/* Save parameter         */
		mr			r3,r23
		bl			debugUartWriteCh	/* Transmit the character */
		mr			r3,r29				/* Restore parameter      */

		slwi		r23,r3,4
		mr			r3,r23

		mtctr		r28
		bdnz		debugUartWriteHex32Loop

debugUartWriteHex32Exit:
		mtctr		r31			/* Restore counter register */
		mtlr		r30			/* Restore return address   */
		blr

/* debugUartWriteHex32 - Routine end                                                                */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   debugUartWriteHex64(hex_number)                       *
 *                                                                          *
 *     Description:   Format the hexadecimal number hex_number to a string  *
 *                    representation and write it out the UART.             *
 *                                                                          *
 *     Parameters:    r6: Upper word of the double word hex_number.         *
 *                    r7: Lower word of the double word hex_number.         *
 *                                                                          *
 *     Return Value:  None.                                                 *
 *                                                                          *
 *     Registers Modified:  r3,r4,r5,r6,r7,r20,r21,r22,r23,r29,r30,r31      *
 *                                                                          *
 ****************************************************************************/

	.global debugUartWriteHex64
debugUartWriteHex64:

		mflr		r30			/* Save return address   */
		mfctr		r31			/* Save counter register */

		/* registers r6 and r7 should contain the 64bit hexadecimal number to format and write */

		/* Routine setup                                                                       */
		/* ___________________________________________________________________________ ░░░▒▒▓█ */

		lis		r20,0xF0000000@h
		addi		r20,r20,0xF0000000@l
		lis		r21,0x90000000@h
		addi		r21,r21,0x90000000@l

		li			r22,16
		mtctr		r22

		mr			r3,r6		/* Upper word */

debugUartWriteHex64Loop:
		and		r22,r3,r20	/* r22 <- number & 0xF0000000         */
		srwi		r23,r22,28	/* r23 <- (number & 0xF0000000) >> 28 */
		rlwinm	r23,r23,0,0xFF

		cmplw		r22,r21		/* Is it alpha? */
		bgt		debugUartWriteHex64_Alpha

debugUartWriteHex64_Digit:
		addi		r23,r23,'0'
		b			debugUartWriteHex64_Write

debugUartWriteHex64_Alpha:
		addi		r23,r23,'A'
		subi		r23,r23,0xA

debugUartWriteHex64_Write:
		mr			r29,r3				/* Save parameter         */
		mr			r3,r23
		bl			debugUartWriteCh	/* Transmit the character */
		mr			r3,r29				/* Restore parameter      */

		slwi		r23,r3,4
		mr			r3,r23

		bdz		debugUartWriteHex64End

		mfctr		r22
		cmpwi		r22,8
		bgt		debugUartWriteHex64Loop
		blt		debugUartWriteHex64LW

		li			r3,'_'
		bl			debugUartWriteCh

		mr			r3,r7		/* Lower word */
debugUartWriteHex64LW:
		b			debugUartWriteHex64Loop

debugUartWriteHex64End:

debugUartWriteHex64Exit:
		mtctr		r31			/* Restore counter register */
		mtlr		r30			/* Restore return address   */
		blr

/* debugUartWriteHex64 - Routine end                                                              */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */



/****************************************************************************
 *                                                                          *
 *     RoutineName:   debugUartWriteDec(dec_number)                         *
 *                                                                          *
 *     Description:   Format the decimal number dec_number to a string      *
 *                    representation and write it out the UART.             *
 *                                                                          *
 *     Parameters:    r3: Decimal number.                                   *
 *                                                                          *
 *     Return Value:  None.                                                 *
 *                                                                          *
 *     Registers Modified:  r3,r20,r21,r22,r23,r24,r25,r26,r29,r30,r31      *
 *                                                                          *
 ****************************************************************************/

	.global debugUartWriteDec
debugUartWriteDec:

		mflr		r30			/* Save return address   */
		mfctr		r31			/* Save counter register */

		/* register r3 should contain the decimal number to format and write */

		/* Routine setup                                                                       */
		/* ___________________________________________________________________________ ░░░▒▒▓█ */

		mr 		r20,r3		/* r20 - dividend               */
		li			r21,10		/* r21 - divisor                */
		li			r22,1			/* r22 - number of digits in r3 */
		li			r23,1			/* r23 - digit decimal weight   */
		li			r24,0			/* r24 - character              */

		cmpwi		r3,0
		beq		debugUartWriteDecZero

		/* Calculate the number of decimal digits in dec_number                                */
		/* ___________________________________________________________________________ ░░░▒▒▓█ */
debugUartWriteDec_CalcNDigits:
		divwu		r20,r20,r21
		cmpwi		r20,0
		beq		debugUartWriteDec_CalcEnd
		addi		r22,r22,1
		b			debugUartWriteDec_CalcNDigits

debugUartWriteDec_CalcEnd:
		cmpwi		r22,1
		beq		debugUartWriteDec_Format
		subi		r22,r22,1
		mtctr	r22

		/* Calculate the weight 10^n where n is the number of characters in dec_number minus 1 */
		/* ___________________________________________________________________________ ░░░▒▒▓█ */
debugUartWriteDec_CalcWeight:
		mulli		r23,r23,10
		bdnz		debugUartWriteDec_CalcWeight

debugUartWriteDec_Format:
		cmpwi		r23,0
		beq		debugUartWriteDec_FormatEnd

		divwu		r24,r3,r23			/* r24 <- number / w          */
		addi		r24,r24,'0'			/* Convert to ASCII character */

		mr			r29,r3				/* Save parameter             */
		mr			r3,r24
		bl			debugUartWriteCh	/* Transmit the character     */
		mr			r3,r29				/* Restore parameter          */

		/* Modulus calculation (number <- number % w)                                          */
		/* ___________________________________________________________________________ ░░░▒▒▓█ */
		divwu		r25,r3,r23			/* r25 <- uint(number / w)                  */
		mullw		r26,r25,r23			/* r26 <- uint((number / w) * w)            */
		subf		r25,r26,r3			/* r25 <- number - uint(((number / w) * w)) */
		rlwinm	r26,r25,0,0xFF
		mr			r3,r26

		divwu		r23,r23,r21
		b			debugUartWriteDec_Format

debugUartWriteDec_FormatEnd:
		b 			debugUartWriteDecExit

debugUartWriteDecZero:
		li			r3,'0'
		bl			debugUartWriteCh	/* Transmit the character */

debugUartWriteDecExit:
		mtctr		r31			/* Restore counter register */
		mtlr		r30			/* Restore return address   */
		blr

/* debugUartWriteDec - Routine end                                                                */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */
