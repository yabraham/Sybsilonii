
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memdiag.S                                                                       **
 **  Description: This module contains code to test the DRAM unit.                                **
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
#include <asm/cache.h>
#include <asm/mmu.h>

#if !defined(CONFIG_SYS_SDRAM_SIZE)
#	error What is the system SDRAM size (in MiBs) ??
#endif

#if !defined(CONFIG_MEMDIAG_ADDRBUS_TEST) && !defined(CONFIG_MEMDIAG_DATABUS_TEST)	\
	&& !defined(CONFIG_MEMDIAG_PATTERN_TEST) && !defined(CONFIG_MEMDIAG_WALKINGBITS_TEST)
#	error You must define at least one of CONFIG_MEMDIAG_ADDRBUS_TEST, CONFIG_MEMDIAG_DATABUS_TEST, \
	CONFIG_MEMDIAG_PATTERN_TEST or CONFIG_MEMDIAG_WALKINGBITS_TEST
#endif

/* ________________________________________________________________ ░░░▒▒▓█ */
/*                                                                          */
/*                 Local Defines for the Memory Diagnostic                  */
/* ________________________________________________________________ ░░░▒▒▓█ */

#define LOCAL_MEM_SIZE_MIB					(CONFIG_SYS_SDRAM_SIZE)
#define LOCAL_MEM_SIZE						(LOCAL_MEM_SIZE_MIB * 1024 * 1024)
#define MEMDIAG_RAM_WORD_COUNT  		 	(LOCAL_MEM_SIZE >> 2)   /* # of words */

#define MEMDIAG_ADDRBUS_STARTADDR		0
#define MEMDIAG_ADDRBUS_ENDADDR			(LOCAL_MEM_SIZE - 1)

#define MEMDIAG_SUCCESS						0
#define MEMDIAG_FAILURE_ADDRBUS			0xF1
#define MEMDIAG_FAILURE_DATABUS			0xF2
#define MEMDIAG_FAILURE_RAM				0xF4
#define MEMDIAG_FAILURE_RAM_PAT			0xF8

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS)
#define CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP		(LOCAL_MEM_SIZE >> 4)
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

/********************************************************************************************
 *                                          Macros                                          *
 ********************************************************************************************/

#if defined(CONFIG_MEMDIAG_RELOCATE)
#define RELOC_CODE_ADDR(addr)		(CONFIG_MEMDIAG_CODE_ADDR_BASE + (addr - .Lmemdiag_begin.text))
#define RELOC_RODATA_ADDR(addr)	(CONFIG_MEMDIAG_DATA_ADDR_BASE + (addr - .Lmemdiag_begin.rodata))
#else /* !CONFIG_MEMDIAG_RELOCATE */
#define RELOC_CODE_ADDR(addr)		(addr)
#define RELOC_RODATA_ADDR(addr)	(addr)
#endif /* CONFIG_MEMDIAG_RELOCATE */

/********************************************************************************************
 *                                  Read-Only Data Section                                  *
 ********************************************************************************************/
	.section .memdiag.rodata,"a"
	.align 4

memDiagStartStr:
	.string __CONSOLE_ENDL "| Starting DRAM diagnostic procedure "

memDiagWaitNoticeStr:
#ifdef CONFIG_MEMDIAG_BANNERS
	.string "(this may take a while to complete) " __CONSOLE_ENDL "______________________________________________________________________________ " __CONSOLE_ENDL
#else
	.string "(this may take a while to complete) " __CONSOLE_ENDL
#endif

memDiagEndStr:
	.string __CONSOLE_ENDL " ______________________________________________________________________________" __CONSOLE_ENDL "| DRAM diagnostic procedure is completed." __CONSOLE_ENDL "  (see console for results and other messages)" __CONSOLE_ENDL

memDiagEndFailedStr:
	.string __CONSOLE_ENDL " ______________________________________________________________________________" __CONSOLE_ENDL "| DRAM diagnostic procedure FAILED!" __CONSOLE_ENDL "  (see console for specific error messages)" __CONSOLE_ENDL

memDiagEndSystemHaltedStr:
	.string __CONSOLE_ENDL "| System halted. Please RESET the device to restart the booting process. "

memDiagMemSizeMiBStr:
	.string " MiB"
memDiagMemSizeStr:
	.string __CONSOLE_ENDL "|| DRAM Size: "

memDiagCachesDisabledStr:
	.string __CONSOLE_ENDL "|| CPU cache for the DRAM unit is disabled"
#if defined(CONFIG_BTB)
memDiagBTBDisabledStr:
	.string __CONSOLE_ENDL "|| CPU Branch Prediction (BTB) unit is disabled"
#endif

#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
memDiagMemWalkOneTestWriteStr2:
	.string ") -> writing... 0x00000000  \b\b"
memDiagMemWalkOneTestVerifyStr2:
	.string ") -> verifying... 0x"
#else
memDiagMemWalkOneTestWriteStr2:
	.string ") -> writing... "
memDiagMemWalkOneTestVerifyStr2:
	.string ") -> verifying... "
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
memDiagMemWalkZeroTestWriteStr2:
	.string ") -> writing... 0x00000000  \b\b"
memDiagMemWalkZeroTestVerifyStr2:
	.string ") -> verifying... 0x"
#else
memDiagMemWalkZeroTestWriteStr2:
	.string ") -> writing... "
memDiagMemWalkZeroTestVerifyStr2:
	.string ") -> verifying... "
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

memDiagMemWalkTestCursorBack:
	.string "\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b                       \b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"
memDiagMemWalkTestCursorBack2:
	.string "                       \b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"

#ifdef CONFIG_MEMDIAG_WALKINGBITS_TEST
memDiagMemWalkOneTestWriteStr:
	.string "\rTesting DRAM: Walking One (0x"
memDiagMemWalkOneTestVerifyStr:
	.string "\rTesting DRAM: Walking One (0x"
memDiagMemWalkZeroTestWriteStr:
	.string "\rTesting DRAM: Walking Zero (0x"
memDiagMemWalkZeroTestVerifyStr:
	.string "\rTesting DRAM: Walking Zero (0x"
memDiagMemWalkOneTestStr:
	.string "\rTesting DRAM: Walking One pattern test... "
memDiagMemWalkZeroTestStr:
	.string "\rTesting DRAM: Walking Zero pattern test... "
#endif /* CONFIG_MEMDIAG_WALKINGBITS_TEST */

#ifdef CONFIG_MEMDIAG_PATTERN_TEST
memDiagMemPatternTestStr:
	.string "\rTesting DRAM: Performing pattern test (0x"
memDiagMemPatternTestWriteStr:
	.string ") -> writing... "
memDiagMemPatternTestVerifyStr:
	.string ") -> verifying... "
memDiagMemPatternTestResultsStr:
	.string __CONSOLE_ENDL "DRAM pattern test (0x"
memDiagMemPatternTestResultsStr2:
	.string ") result: "
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR
memDiagMemPatternTestProgressBarStr:
	.string "[________________]\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR */
#endif /* CONFIG_MEMDIAG_PATTERN_TEST */

#define CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD '>'
#define CONFIG_MEMDIAG_DISPLAY_PROGRESS_FILL '#'

#ifdef CONFIG_MEMDIAG_ADDRBUS_TEST
memDiagAddrBusWalkOneTestStr:
	.string "\rTesting CPU Address Bus: Walking One pattern test... 0x00000000"
memDiagAddrBusWalkZeroTestStr:
	.string "\rTesting CPU Address Bus: Walking Zero pattern test... 0x00000000"
memDiagAddrBusWalkOneResultsStr:
	.string __CONSOLE_ENDL "CPU Address Bus Walking One test result: "
memDiagAddrBusWalkZeroResultsStr:
	.string __CONSOLE_ENDL "CPU Address Bus Walking Zero test result: "
#endif /*CONFIG_MEMDIAG_ADDRBUS_TEST */

#ifdef CONFIG_MEMDIAG_DATABUS_TEST
memDiagDataBusWalkOneTestStr:
	.string "\rTesting CPU Data Bus: Walking One pattern test... 0x00000000_00000000"
memDiagDataBusWalkZeroTestStr:
	.string "\rTesting CPU Data Bus: Walking Zero pattern test... 0x00000000_00000000"
memDiagDataBusWalkOneResultsStr:
	.string __CONSOLE_ENDL "CPU Data Bus Walking One test result: "
memDiagDataBusWalkZeroResultsStr:
	.string __CONSOLE_ENDL "CPU Data Bus Walking Zero test result: "
#endif /* CONFIG_MEMDIAG_DATABUS_TEST */

#ifdef CONFIG_MEMDIAG_VARYING_LENGTH_TEST
memDiagVaryingDataLengthTestStr:
	.string "\rTesting DRAM: Performing varying data lengths test ("
memDiagVaryingDataLengthTestWriteStr:
	.string ") -> writing... "
memDiagVaryingDataLengthTestVerifyStr:
	.string ") -> verifying... "
memDiagVaryingDataLengthTestResultsStr:
	.string "\rDRAM varying data lengths test result: "
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR
memDiagVaryingDataLengthTestProgressBarStr:
	.string "[________________]\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR */
#endif /* CONFIG_MEMDIAG_VARYING_LENGTH_TEST */

memDiagMemWalkOneResultsStr:
	.string __CONSOLE_ENDL "DRAM Walking One test result: "
memDiagMemWalkZeroResultsStr:
	.string __CONSOLE_ENDL "DRAM Walking Zero test result: "

memDiagMemFailStr:
	.string __CONSOLE_ENDL "% FAILURE! Inconsistency found in DRAM at word address 0x"
memDiagAddrBusFailStr:
	.string __CONSOLE_ENDL "% FAILURE! Inconsistency found on the address bus at address 0x"
memDiagDataBusFailStr:
	.string __CONSOLE_ENDL "% FAILURE! Inconsistency found on the data bus at address 0x"

memDiagFailDetailsStr1:
	.string __CONSOLE_ENDL "           Expected value 0x"
memDiagFailDetailsStr2:
	.string " but read 0x"

memDiagDoneStr:
	.string "DONE            "
memDiagDoneProgerssBarStr:
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR
	.string "\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b                    \b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\bDONE "
#else
	.string "DONE            "
#endif
memDiagOkayStr:
	.string "PASSED" __CONSOLE_ENDL
memDiagFailStr:
	.string "FAILED!" __CONSOLE_ENDL

#ifdef CONFIG_MEMDIAG_VARYING_LENGTH_TEST
memDiagVaryingDataLengthByteStr:
	.string "byte"
memDiagVaryingDataLengthHalfWordStr:
	.string "half-word"
memDiagVaryingDataLengthWordStr:
	.string "word"
memDiagVaryingDataLengthDoubleWordStr:
	.string "double-word"
#endif /* CONFIG_MEMDIAG_VARYING_LENGTH_TEST */

vtyANSINLCRSeq:
	.string __CONSOLE_ENDL
vtyANSIGoBack8Seq:
	.string "\b\b\b\b\b\b\b\b"
vtyANSIGoBack10Seq:
	.string "\b\b\b\b\b\b\b\b\b\b"
vtyANSIGoBack17Seq:
	.string "\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"
vtyANSIGoBackSpace17Seq:
	.string "\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b                   \b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"
vtyANSIGoBack19Seq:
	.string "\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"

#ifdef CONFIG_MEMDIAG_EXCEPTION_VECTORS_TABLE

memDiagExceptionSeparatorStr:
	.string __CONSOLE_ENDL "\n ______________________________________________________________________________ " __CONSOLE_ENDL "  % "
memDiagExceptionRegistersStr:
	.string __CONSOLE_ENDL "   Machine Registers Snapshot: " __CONSOLE_ENDL
memDiagExceptionRegistersPrintAlignStr:
	.string "    "

memDiagExceptionMachineCheckNotificationStr:
	.string "MACHINE CHECK EXCEPTION"
memDiagExceptionCriticalInterruptNotificationStr:
	.string "CRITICAL EXCEPTION"
memDiagExceptionDataStorageNotificationStr:
	.string "DATA STORAGE EXCEPTION"
memDiagExceptionInstructionStorageNotificationStr:
	.string "INSTRUCTION STORAGE EXCEPTION"
memDiagExceptionExternalInterruptNotificationStr:
	.string "EXTERNAL INTERRUPT EXCEPTION"
memDiagExceptionAlignmentNotificationStr:
	.string "ALIGNMENT EXCEPTION"
memDiagExceptionProgramCheckNotificationStr:
	.string "PROGRAM CHECK EXCEPTION"
memDiagExceptionFPUnavailableNotificationStr:
	.string "FP UNAVAILABLE EXCEPTION"
memDiagExceptionDecrementerNotificationStr:
	.string "DECREMENTER EXCEPTION"
memDiagExceptionDataTLBErrorNotificationStr:
	.string "DATA TLB ERROR EXCEPTION"
memDiagExceptionInstructionTLBErrorNotificationStr:
	.string "INSTRUCTION TLB ERROR EXCEPTION"
memDiagExceptionWatchdogTimerNotificationStr:
	.string "WATCHDOG TIMER EXCEPTION"
memDiagExceptionDebugBreakpointNotificationStr:
	.string "DEBUG BREAKPOINT EXCEPTION"

memDiagExceptionExclamationStr:
	.string " !!"
memDiagException_MSR_Str:
	.string "MSR=(0x"
memDiagException_MCSR_Str:
	.string "MCSR=(0x"
memDiagException_ESR_Str:
	.string "ESR=(0x"
memDiagException_PC_Str:
	.string "PC=(0x"
memDiagException_LR_Str:
	.string "LR=(0x"
memDiagException_DEAR_Str:
	.string "DEAR=(0x"
memDiagException_CR_Str:
	.string "CR=(0x"
#endif /* CONFIG_MEMDIAG_EXCEPTION_VECTORS_TABLE */

#if defined(CONFIG_MEMDIAG_MISC_BITPATTERNS_TEST) && defined(CONFIG_MEMDIAG_PATTERN_TEST)
	.align 4
memDiagMiscSpecialBitPatternsTable:
memDiagMiscSpecialBitPatternsTable_Heading1s:
#if !defined(CONFIG_MEMDIAG_WALKINGBITS_TEST)
	.long 0x00000001
#endif /* !CONFIG_MEMDIAG_WALKINGBITS_TEST */
	.long 0x00000003,0x00000007,0x0000000F,0x0000001F,0x0000003F,0x0000007F,0x000000FF,0x000001FF
	.long 0x000003FF,0x000007FF,0x00000FFF,0x00001FFF,0x00003FFF,0x00007FFF,0x0000FFFF,0x0001FFFF
	.long 0x0003FFFF,0x0007FFFF,0x000FFFFF,0x001FFFFF,0x003FFFFF,0x007FFFFF,0x00FFFFFF,0x01FFFFFF
	.long 0x03FFFFFF,0x07FFFFFF,0x0FFFFFFF,0x1FFFFFFF,0x3FFFFFFF
#if !defined(CONFIG_MEMDIAG_WALKINGBITS_TEST)
	.long 0x7FFFFFFF
#endif /* !CONFIG_MEMDIAG_WALKINGBITS_TEST */
memDiagMiscSpecialBitPatternsTable_EndOfHeading1s:
memDiagMiscSpecialBitPatternsTable_Trailing1s:
#if !defined(CONFIG_MEMDIAG_WALKINGBITS_TEST)
	.long 0x80000000
#endif /* !CONFIG_MEMDIAG_WALKINGBITS_TEST */
	.long 0xC0000000,0xE0000000,0xF0000000,0xF8000000,0xFC000000,0xFE000000,0xFF000000,0xFF800000
	.long 0xFFC00000,0xFFE00000,0xFFF00000,0xFFF80000,0xFFFC0000,0xFFFE0000,0xFFFF0000,0xFFFF8000
	.long 0xFFFFC000,0xFFFFE000,0xFFFFF000,0xFFFFF800,0xFFFFFC00,0xFFFFFE00,0xFFFFFF00,0xFFFFFF80
	.long 0xFFFFFFC0,0xFFFFFFE0,0xFFFFFFF0,0xFFFFFFF8,0xFFFFFFFC
#if !defined(CONFIG_MEMDIAG_WALKINGBITS_TEST)
	.long 0xFFFFFFFE
#endif /* !CONFIG_MEMDIAG_WALKINGBITS_TEST */
memDiagMiscSpecialBitPatternsTable_EndOfTrailing1s:
memDiagMiscSpecialBitPatternsTable_MiddleSpreading1s:
	.long 0x0000C000,0x0001E000,0x0003F000,0x0007F800,0x000FFC00,0x001FFE00,0x003FFF00,0x007FFF80
	.long 0x00FFFFC0,0x01FFFFE0,0x03FFFFF0,0x07FFFFF8,0x07FFFFFC,0x0FFFFFFC,0x3FFFFFFE,0x7FFFFFFE
memDiagMiscSpecialBitPatternsTable_EndOfMiddleSpreading1s:
memDiagMiscSpecialBitPatternsTable_BothEndsSpreading1s:
	.long 0x80000001,0xC0000003,0xE0000007,0xF000000F,0xF800001F,0xFC00003F,0xFE00007F,0xFF0000FF
	.long 0xFF8001FF,0xFFC003FF,0xFFE007FF,0xFFF00FFF,0xFFF81FFF,0xFFFC3FFF,0xFFFE7FFF
#if !defined(CONFIG_MEMDIAG_PATTERN_TEST)
	.long 0xFFFFFFFF
#endif /* !CONFIG_MEMDIAG_PATTERN_TEST */
memDiagMiscSpecialBitPatternsTable_EndOfBothEndsSpreading1s:
memDiagMiscSpecialBitPatternsTable_End:
#endif /* CONFIG_MEMDIAG_MISC_BITPATTERNS_TEST */

/********************************************************************************************
 *                                    Begin Code Section                                    *
 ********************************************************************************************/
	.section .memdiag.text,"ax"
	.align 4

/**********************************************************************************/
/*                                                                                */
/*                          Memory (DRAM) Diagnostic                              */
/* ______________________________________________________________________ ░░░▒▒▓█ */
/*                                                                                */
/**********************************************************************************/

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiag()                                             *
 *                                                                          *
 *     Description:   Perform a complete and heuristic memory (DRAM) test.  *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  Success or failure (see code)                         *
 *                                                                          *
 ****************************************************************************/

	.global memDiag
memDiag:

		mflr		r13		/* Save return address */

		/* NOTIFICATION: Memory diagnostic started */
		lis		r3,(RELOC_RODATA_ADDR(memDiagStartStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagStartStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagWaitNoticeStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagWaitNoticeStr))@l
		bl			debugUartWriteString

memDiagPrintMemSize:
		/* Print main memory (DRAM) size */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemSizeStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemSizeStr))@l
		bl			debugUartWriteString

		lis		r3,(LOCAL_MEM_SIZE_MIB)@h
		ori		r3,r3,(LOCAL_MEM_SIZE_MIB)@l
		bl			debugUartWriteDec

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemSizeMiBStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemSizeMiBStr))@l
		bl			debugUartWriteString

		li			r3,' '
		bl			debugUartWriteCh
		li			r3,'('
		bl			debugUartWriteCh
		li			r3,'0'
		bl			debugUartWriteCh
		li			r3,'x'
		bl			debugUartWriteCh
		lis		r3,LOCAL_MEM_SIZE@h
		ori		r3,r3,LOCAL_MEM_SIZE@l
		bl			debugUartWriteHex32
		li			r3,')'
		bl			debugUartWriteCh

		/***************************************************************************************************
		* Shut down the data cache (DCACHE) and instruction cache (ICACHE) for direct DRAM access          *
		****************************************************************************************************/
		lis		r3,(RELOC_RODATA_ADDR(memDiagCachesDisabledStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagCachesDisabledStr))@l
		bl			debugUartWriteString

#if defined(CONFIG_BTB)
		/*******************************************************************
		* Shut down the Branch Prediction unit                             *
		/*******************************************************************/
		lis		r3,(RELOC_RODATA_ADDR(memDiagBTBDisabledStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagBTBDisabledStr))@l
		bl			debugUartWriteString
#endif /* CONFIG_BTB */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString
		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/*******************************************************************
		* Start the tests:                                                 *
		********************************************************************/

#ifdef CONFIG_MEMDIAG_ADDRBUS_TEST
memDiagAddrBusTestBegin:
		/**********************************************************************
		 * First test: Address Bus Walking One                                *
		 **********************************************************************/
		bl			memDiagAddrBusWalkingOne
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		/**********************************************************************
		 * Second test: Address Bus Walking Zero                              *
		 **********************************************************************/
		bl			memDiagAddrBusWalkingZero
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */
memDiagAddrBusTestEnd:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString
#endif /* CONFIG_MEMDIAG_ADDRBUS_TEST */

#ifdef CONFIG_MEMDIAG_DATABUS_TEST
memDiagDataBusTestBegin:
		/**********************************************************************
		 * Third test: Data Bus Walking One                                   *
		 **********************************************************************/
		bl			memDiagDataBusWalkingOne
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		/**********************************************************************
		 * Fourth test: Data Bus Walking Zero                                 *
		 **********************************************************************/
		bl			memDiagDataBusWalkingZero
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */
memDiagDataBusTestEnd:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString
#endif /* CONFIG_MEMDIAG_DATABUS_TEST */

		/**********************************************************************
		 * RAM Tests                                                          *
		 **********************************************************************/
memDiagRAMTestBegin:

#ifdef CONFIG_MEMDIAG_PATTERN_TEST
memDiagRAMPatternTestBegin:
		/**********************************************************************
		 * Fifth test: RAM 0xFF Pattern Test                                  *
		 **********************************************************************/
		lis		r4,0xFFFFFFFF@h
		ori		r4,r4,0xFFFFFFFF@l
		bl			memDiagRAMPatternTest
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		/**********************************************************************
		 * Sixth test: RAM 0x00 Pattern Test                                 *
		 **********************************************************************/
		li			r4,0
		bl			memDiagRAMPatternTest
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		/**********************************************************************
		 * Seventh test: RAM 0xAA Pattern Test                                  *
		 **********************************************************************/
		lis		r4,0xAAAAAAAA@h
		ori		r4,r4,0xAAAAAAAA@l
		bl			memDiagRAMPatternTest
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		/**********************************************************************
		 * Eigth test: RAM 0x55 Pattern Test                                *
		 **********************************************************************/
		lis		r4,0x55555555@h
		ori		r4,r4,0x55555555@l
		bl			memDiagRAMPatternTest
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

memDiagRAMPatternTestEnd:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString
#endif /* CONFIG_MEMDIAG_PATTERN_TEST */

#ifdef CONFIG_MEMDIAG_VARYING_LENGTH_TEST
		bl 		memDiagVaryingDataLengthsTest
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */
memDiagVaryingDataLengthsTestEnd:
#endif /* CONFIG_MEMDIAG_VARYING_LENGTH_TEST */

#ifdef CONFIG_MEMDIAG_WALKINGBITS_TEST
memDiagRAMWalkingBitsTestBegin:
		/**********************************************************************
		 * Ninth test: RAM Walking One Test (can take some time to finish)    *
		 **********************************************************************/
		bl			memDiagRAMWalkingOne
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		/**********************************************************************
		 * Tenth test: RAM Walking Zero Test (can take some time to finish)   *
		 **********************************************************************/
		bl			memDiagRAMWalkingZero
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */
memDiagRAMWalkingBitsTestEnd:
#endif /* CONFIG_MEMDIAG_WALKINGBITS_TEST */

#if defined(CONFIG_MEMDIAG_MISC_BITPATTERNS_TEST) && defined(CONFIG_MEMDIAG_PATTERN_TEST)
memDiagRAMPatternTestMiscBitPatternsBegin:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		lis		r4,(RELOC_RODATA_ADDR(memDiagMiscSpecialBitPatternsTable))@h
		ori		r4,r4,(RELOC_RODATA_ADDR(memDiagMiscSpecialBitPatternsTable))@l

		lis		r5,(RELOC_RODATA_ADDR(memDiagMiscSpecialBitPatternsTable_End))@h
		ori		r5,r5,(RELOC_RODATA_ADDR(memDiagMiscSpecialBitPatternsTable_End))@l

		sub		r4,r5,r4
		srwi		r4,r4,2
		mtctr		r4

		lis		r19,(RELOC_RODATA_ADDR(memDiagMiscSpecialBitPatternsTable))@h
		ori		r19,r19,(RELOC_RODATA_ADDR(memDiagMiscSpecialBitPatternsTable))@l

		subi		r19,r19,4

memDiagRAMPatternTestMiscBitPatterns_Loop:
		mfctr		r11	/* Save the counter register */

		lwzu		r4,4(r19)			/* r19 <- r19 + 4 */
		bl			memDiagRAMPatternTest
		or			r28,r28,r2			/* Store memDiag result in r28 for later use */

		mtctr 	r11	/* Restore the counter register */
		bdnz 		memDiagRAMPatternTestMiscBitPatterns_Loop
memDiagRAMPatternTestMiscBitPatternsEnd:
#endif /* CONFIG_MEMDIAG_MISC_BITPATTERNS_TEST && CONFIG_MEMDIAG_PATTERN_TEST */

memDiagRAMTestEnd:

memDiagEnd:
		lis		r3,(RELOC_RODATA_ADDR(memDiagEndStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagEndStr))@l
		bl			debugUartWriteString

memDiagExit:
		lis		r3,(RELOC_RODATA_ADDR(memDiagEndSystemHaltedStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagEndSystemHaltedStr))@l
		bl			debugUartWriteString

		mr			r3,r28
		mtlr		r13	/* Restore LR register */
		blr				/* Return to caller    */

/* memDiag - Routine end                                                                          */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MEMDIAG_WALKINGBITS_TEST

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagRAMWalkingOne()                                *
 *                                                                          *
 *     Description:   Perform memory Walking One bit-pattern test.          *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r9,r10,r12,r15,r16,r17,r18    *
 *                                                                          *
 ****************************************************************************/

memDiagRAMWalkingOne:

		mflr		r0		/* Save return address */
		msync

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/* NOTIFICATION: Writing memory walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestWriteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestWriteStr))@l
		bl			debugUartWriteString

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS		/* r2 - Return value */
		li			r4,1		/* r4 - Bit pattern word to write to memory */

		/**********************************************************************************/
		/* Memory write loop                                                              */
		/**********************************************************************************/
memDiagRAMWalkingOneWrite:
		lis		r5,MEMDIAG_RAM_WORD_COUNT@h		/* Get upper half of RAM count             */
		ori		r5,r5,MEMDIAG_RAM_WORD_COUNT@l	/* Get lower half of RAM count             */
		mtctr		r5									/* Set loop counter for the writing loop   */
		li			r9,0								/* r9 - Pointer to memory word             */

		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack))@l
		bl			debugUartWriteString

		/* NOTIFICATION: Writing memory walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestWriteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestWriteStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestWriteStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestWriteStr2))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

memDiagRAMWalkingOneWriteLoop:
		/**********************************************************************************/
		/* Print progress                                                                 */
		/**********************************************************************************/
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
		lis		r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@h
		ori		r18,r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@l
		and		r15,r9,r18
		cmpwi		r15,0
		bne		memDiagRAMWalkingOneWriteProgressEnd

		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@l
		bl			debugUartWriteString

		mr			r3,r16		/* r16: Current memory location */
		bl			debugUartWriteHex32

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */
memDiagRAMWalkingOneWriteProgressEnd:
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Write the pattern word to memory                                               */
		/**********************************************************************************/
		stw		r4,0(r9)

		/**********************************************************************************/
		/* Move to the next word                                                          */
		/**********************************************************************************/
memDiagRAMWalkingOneWriteNextWord:
		addi		r9,r9,4								/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMWalkingOneWriteLoop	/* Repeat the loop until counter == 0                   */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneWriteEnd:
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Memory verify loop                                                             */
		/**********************************************************************************/
memDiagRAMWalkingOneVerify:
		lis		r5,MEMDIAG_RAM_WORD_COUNT@h		/* Get upper half of RAM count             */
		ori		r5,r5,MEMDIAG_RAM_WORD_COUNT@l	/* Get lower half of RAM count             */
		mtctr		r5									/* Set loop counter for the writing loop   */
		li			r9,0								/* r9 - Pointer to memory word             */

memDiagRAMWalkingOneVerifyBegin:
		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		/* NOTIFICATION: Verifying memory walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestVerifyStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestVerifyStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: Bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestVerifyStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestVerifyStr2))@l
		bl			debugUartWriteString

#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
		mr			r3,r16		/* r16: Current memory location */
		bl			debugUartWriteHex32
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

memDiagRAMWalkingOneVerifyLoop:
		/**********************************************************************************/
		/* Read the word from RAM and compare it against the source word                  */
		/**********************************************************************************/
		lwz		r12,0(r9)		/* Read the word actually written the previous stage      */
		cmpw		r12,r4			/* Verify that the word read is what was written          */
		bne		memDiagRAMWalkingOneWordError

		/**********************************************************************************/
		/* Move to the next word                                                          */
		/**********************************************************************************/
memDiagRAMWalkingOneVerifyNextWord:

		/**********************************************************************************/
		/* Print progress                                                                 */
		/**********************************************************************************/
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
memDiagRAMWalkingOneVerifyProgress:
		lis		r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@h
		ori		r18,r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@l
		and		r15,r9,r18
		cmpwi		r15,0
		bne		memDiagRAMWalkingOneVerifyProgressEnd

		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@l
		bl			debugUartWriteString

		mr			r3,r16		/* r16: Current memory location */
		bl			debugUartWriteHex32

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */
memDiagRAMWalkingOneVerifyProgressEnd:
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Move to the next word */
		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMWalkingOneVerifyLoop	/* Repeat the loop until counter == 0                   */
		b			memDiagRAMWalkingOneVerifyEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneWordError:
		li			r2,MEMDIAG_FAILURE_RAM			/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		/* NOTIFICATION: Error detected in a RAM word */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@l
		bl			debugUartWriteString

		mr			r3,r16								/* r16: Current memory location */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r3,r17								/* r17: Word written to memory  */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r3,r12								/* r12: Word read from memory   */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */

		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMWalkingOneVerifyBegin	/* Repeat the loop until counter == 0                   */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneVerifyEnd:
		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		beq		memDiagRAMWalkingOneVerifyNextPattern

		mr 		r20,r9			/* Save memory pointer */
		mr 		r17,r4			/* Save bit pattern    */
		mfctr	r15				/* Save loop counter   */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		mr 		r9,r20			/* Restore memory pointer */
		mr 		r4,r17			/* Restore bit pattern    */
		mtctr	r15				/* Restore loop counter   */

		/**********************************************************************************/
		/* Prepare next pattern                                                           */
		/**********************************************************************************/
memDiagRAMWalkingOneVerifyNextPattern:
		slwi		r4,r4,1			/* Walking One */
		cmpwi	r4,0
		bne		memDiagRAMWalkingOneWrite

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneEnd:
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneTestStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack2))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@l
		bl			debugUartWriteString

memDiagRAMWalkingOneResults:
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkOneResultsStr))@l
		bl			debugUartWriteString

		cmpwi	r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagRAMWalkingOneFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagRAMWalkingOneExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingOneExit:
		mtlr		r0		/* Restore LR register                      */
		blr				/* Return to caller (return value is in r2) */

/* memDiagRAMWalkingOne - Routine end                                                             */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagRAMWalkingZero()                               *
 *                                                                          *
 *     Description:   Perform memory Walking Zero bit-pattern test.         *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r9,r10,r12,r15,r16,r17,r18,   *
 *                          r19                                             *
 *                                                                          *
 ****************************************************************************/

memDiagRAMWalkingZero:

		mflr		r0		/* Save return address */
		msync

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/* NOTIFICATION: Writing memory walking zero test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestWriteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestWriteStr))@l
		bl			debugUartWriteString

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS		/* r2 - Return value */
		li			r4,1		/* r4 - Bit pattern word to write to memory */
		not		r4,r4		/* Transform walking one into walking zero bit pattern */

		/**********************************************************************************/
		/* Memory write loop                                                              */
		/**********************************************************************************/
memDiagRAMWalkingZeroWrite:
		lis		r5,MEMDIAG_RAM_WORD_COUNT@h		/* Get upper half of RAM count             */
		ori		r5,r5,MEMDIAG_RAM_WORD_COUNT@l	/* Get lower half of RAM count             */
		mtctr		r5									/* Set loop counter for the writing loop   */
		li			r9,0								/* r9 - Pointer to memory word             */

		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack))@l
		bl			debugUartWriteString

		/* NOTIFICATION: Writing memory walking zero test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestWriteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestWriteStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestWriteStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestWriteStr2))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */

memDiagRAMWalkingZeroWriteLoop:
		/**********************************************************************************/
		/* Print progress                                                                 */
		/**********************************************************************************/
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
		lis		r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@h
		ori		r18,r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@l
		and		r15,r9,r18
		cmpwi	r15,0
		bne		memDiagRAMWalkingZeroWriteProgressEnd

		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@l
		bl			debugUartWriteString

		mr			r3,r16		/* r16: Current memory location */
		bl			debugUartWriteHex32

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */
memDiagRAMWalkingZeroWriteProgressEnd:
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Write the pattern word to memory                                               */
		/**********************************************************************************/
		stw		r4,0(r9)

		/**********************************************************************************/
		/* Move to the next word                                                          */
		/**********************************************************************************/
memDiagRAMWalkingZeroWriteNextWord:
		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMWalkingZeroWriteLoop	/* Repeat the loop until counter == 0                   */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroWriteEnd:
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Memory verify loop                                                             */
		/**********************************************************************************/
memDiagRAMWalkingZeroVerify:
		lis		r5,MEMDIAG_RAM_WORD_COUNT@h		/* Get upper half of RAM count             */
		ori		r5,r5,MEMDIAG_RAM_WORD_COUNT@l	/* Get lower half of RAM count             */
		mtctr		r5									/* Set loop counter for the writing loop   */
		li			r9,0								/* r9 - Pointer to memory word             */

memDiagRAMWalkingZeroVerifyBegin:
		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		/* NOTIFICATION: Verifying memory walking zero test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestVerifyStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestVerifyStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: Bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestVerifyStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestVerifyStr2))@l
		bl			debugUartWriteString

#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
		mr			r3,r16		/* r16: Currnet memory location */
		bl			debugUartWriteHex32
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

memDiagRAMWalkingZeroVerifyLoop:
		/**********************************************************************************/
		/* Read the word from RAM and compare it against the source word                  */
		/**********************************************************************************/
		lwz		r12,0(r9)		/* Read the word actually written the previous stage      */
		cmpw		r12,r4			/* Verify that the word read is what was written          */
		bne		memDiagRAMWalkingZeroWordError

		/**********************************************************************************/
		/* Move to the next word                                                          */
		/**********************************************************************************/
memDiagRAMWalkingZeroVerifyNextWord:

		/**********************************************************************************/
		/* Print progress                                                                 */
		/**********************************************************************************/
#ifdef CONFIG_MEMDIAG_DISPLAY_PROGRESS
memDiagRAMWalkingZeroVerifyProgress:
		lis		r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@h
		ori		r18,r18,CONFIG_MEMDIAG_DISPLAY_PROGRESS_STEP@l
		and		r15,r9,r18
		cmpwi	r15,0
		bne		memDiagRAMWalkingZeroVerifyProgressEnd

		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@l
		bl			debugUartWriteString

		mr			r3,r16		/* r16: Current memory location */
		bl			debugUartWriteHex32

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */
memDiagRAMWalkingZeroVerifyProgressEnd:
#endif	/* CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Move to the next word */
		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMWalkingZeroVerifyLoop	/* Repeat the loop until counter == 0                   */
		b			memDiagRAMWalkingZeroVerifyEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroWordError:
		li			r2,MEMDIAG_FAILURE_RAM			/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr	r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		/* NOTIFICATION: Error detected in a RAM word */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@l
		bl			debugUartWriteString

		mr			r3,r16								/* r16: Current memory location */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r3,r17								/* r17: Word written to memory  */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r3,r12								/* r12: Word read from memory   */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr	r15			/* Restore loop counter   */

		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMWalkingZeroVerifyBegin	/* Repeat the loop until counter == 0                   */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroVerifyEnd:
		cmpwi	r2,MEMDIAG_SUCCESS			/* No errors detected? */
		beq		memDiagRAMWalkingZeroVerifyNextPattern

		mr 		r20,r9			/* Save memory pointer */
		mr 		r17,r4			/* Save bit pattern    */
		mfctr	r15				/* Save loop counter   */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		mr 		r9,r20			/* Restore memory pointer */
		mr 		r4,r17			/* Restore bit pattern    */
		mtctr	r15				/* Restore loop counter   */

		/**********************************************************************************/
		/* Prepare next pattern                                                           */
		/**********************************************************************************/
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroVerifyNextPattern:
		not		r4,r4				/* Transform into walking one from walking zero      */
		slwi		r4,r4,1			/* Walking One */
		mr			r15,r4
		not		r4,r4				/* Transform back into walking zero from walking one */
		cmpwi	r15,0
		bne		memDiagRAMWalkingZeroWrite

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroEnd:
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroTestStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkTestCursorBack2))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroResults:
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemWalkZeroResultsStr))@l
		bl			debugUartWriteString

		cmpwi	r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagRAMWalkingZeroFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagRAMWalkingZeroExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMWalkingZeroExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

/* memDiagRAMWalkingZero - Routine end                                                            */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#endif /* CONFIG_MEMDIAG_WALKINGBITS_TEST */

#ifdef CONFIG_MEMDIAG_PATTERN_TEST

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagRAMPatternTest()                               *
 *                                                                          *
 *     Description:   Perform memory test with specific bit-pattern.        *
 *                                                                          *
 *     Parameters:    r4 - Bit pattern.                                     *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  ctr,r0,r2,r3,r4,r5,r6,r9,r10,r12,r15,r16,r17,   *
 *                          r18                                             *
 ****************************************************************************/

memDiagRAMPatternTest:

		mflr		r0		/* Save return address */
		msync

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS			/* r2 - Return value */

		lis		r5,MEMDIAG_RAM_WORD_COUNT@h		/* Get upper half of RAM count             */
		ori		r5,r5,MEMDIAG_RAM_WORD_COUNT@l	/* Get lower half of RAM count             */
		mtctr		r5									/* Set loop counter for the writing loop   */
		li			r9,0								/* r9 - Pointer to memory word             */

		/* register r4 should contain the bit pattern to write to memory */

memDiagRAMPatternTestWrite:
		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		/* NOTIFICATION: Writing memory bit pattern test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestWriteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestWriteStr))@l
		bl			debugUartWriteString

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR)
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestProgressBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestProgressBarStr))@l
		bl			debugUartWriteString
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh
		lis		r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r18,r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

		/**********************************************************************************/
		/* Memory write loop                                                              */
		/**********************************************************************************/
memDiagRAMPatternTestWriteLoop:
		/**********************************************************************************/
		/* Write the pattern word to memory                                               */
		/**********************************************************************************/
		stw		r4,0(r9)

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS)
		cmpl		0,r18,r9
		bne		memDiagRAMPatternTestWriteLoopProgressSkip

		mr			r17,r4		/* Save bit pattern    */

		li			r3,'\b'
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_FILL
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh

		lis		r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r18,r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
		add		r18,r18,r9

		mr			r4,r17		/* Restore bit pattern    */
memDiagRAMPatternTestWriteLoopProgressSkip:
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Move to the next word                                                          */
		/**********************************************************************************/
memDiagRAMPatternTestWriteNextWord:
		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMPatternTestWriteLoop	/* Repeat the loop until counter == 0                   */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestWriteEnd:

		msync

		/**********************************************************************************/
		/* Memory verify loop                                                             */
		/**********************************************************************************/
memDiagRAMPatternTestVerify:
		lis		r5,MEMDIAG_RAM_WORD_COUNT@h		/* Get upper half of RAM count             */
		ori		r5,r5,MEMDIAG_RAM_WORD_COUNT@l	/* Get lower half of RAM count             */
		mtctr		r5											/* Set loop counter for the writing loop   */
		li			r9,0										/* r9 - Pointer to memory word             */

memDiagRAMPatternTestVerifyBegin:
		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */

		/* NOTIFICATION: Verifying bit pattern test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: Bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestVerifyStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestVerifyStr))@l
		bl			debugUartWriteString

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR)
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestProgressBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestProgressBarStr))@l
		bl			debugUartWriteString
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh
		lis		r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r18,r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

memDiagRAMPatternTestVerifyLoop:
		/**********************************************************************************/
		/* Read the word from RAM and compare it against the source word                  */
		/**********************************************************************************/
		lwz		r12,0(r9)		/* Read the word actually written the previous stage      */
		cmpw		r12,r4			/* Verify that the word read is what was written          */
		bne		memDiagRAMPatternTestWordError

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS)
		cmpl		0,r18,r9
		bne		memDiagRAMPatternTestVerifyLoopProgressEnd

		mr			r17,r4		/* Save bit pattern    */

		li			r3,'\b'
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_FILL
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh

		lis		r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r18,r18,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
		add		r18,r18,r9

		mr			r4,r17		/* Restore bit pattern    */
memDiagRAMPatternTestVerifyLoopProgressEnd:
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Move to the next word                                                          */
		/**********************************************************************************/
memDiagRAMPatternTestVerifyNextWord:
		addi		r9,r9,4									/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMPatternTestVerifyLoop	/* Repeat the loop until counter == 0                   */
		b			memDiagRAMPatternTestVerifyEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestWordError:
		li			r2,MEMDIAG_FAILURE_RAM_PAT				/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r17,r4		/* Save bit pattern    */
		mr			r14,r12		/* Save the word read  */

		/* NOTIFICATION: Error detected in a RAM word */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@l
		bl			debugUartWriteString

		mr			r3,r16								/* r16: Current memory location */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r3,r17								/* r17: Word written to memory  */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r3,r14								/* r14: Word read from memory   */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r4,r17		/* Restore bit pattern    */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

		addi		r9,r9,4					/* Point to the next memory word for the next iteration */
		bdnz		memDiagRAMPatternTestVerifyBegin				/* Repeat the loop until counter == 0 */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestVerifyEnd:

		mr			r17,r4

		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagRAMPatternTestVerifyPrintResults

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneProgerssBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneProgerssBarStr))@l
		bl			debugUartWriteString

memDiagRAMPatternTestVerifyPrintResults:
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestResultsStr))@l
		bl			debugUartWriteString

		mr			r3,r17		/* r17: bit pattern */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestResultsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestResultsStr2))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestResults:
		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagRAMPatternTestFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagRAMPatternTestExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagRAMPatternTestExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

/* memDiagRAMPatternTest - Routine end                                                            */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#endif /* CONFIG_MEMDIAG_PATTERN_TEST */

#ifdef CONFIG_MEMDIAG_ADDRBUS_TEST

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagAddrBusWalkingOne()                            *
 *                                                                          *
 *     Description:   Perform CPU address bus Walking One bit-pattern test. *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r9,r10,r12,r15,r16,r17        *
 *                                                                          *
 ****************************************************************************/

memDiagAddrBusWalkingOne:

		mflr		r0		/* Save return address */
		msync

		/* NOTIFICATION: Address bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkOneTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkOneTestStr))@l
		bl			debugUartWriteString

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS						/* r2 - Return value      */

		lis		r9,MEMDIAG_ADDRBUS_STARTADDR@h		/* r9 - Pointer to memory */
		ori		r9,r9,MEMDIAG_ADDRBUS_STARTADDR@l
		addi		r9,r9,1

		lis		r17,MEMDIAG_ADDRBUS_ENDADDR@h			/* RAM addresses limiter */
		ori		r17,r17,MEMDIAG_ADDRBUS_ENDADDR@l

		and		r9,r9,r17									/* Limit address to local RAM */

memDiagAddrBusWalkingOneLoop:
		/*******************************************************************/
		/* Print progress                                                  */
		/*******************************************************************/
		/* Save routine's context */
		mfctr	r10									/* Save RAM word count            */
		mr			r15,r9								/* Save memory pointer            */
		mr			r16,r12								/* Save the word read from memory */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Current memory location */
		bl			debugUartWriteHex32

		/* Restore routine's context */
		mr			r12,r16								/* Restore the word read from memory */
		mr			r9,r15								/* Restore memory pointer            */
		mtctr		r10									/* Restore RAM word count            */

		/*******************************************************************/
		/* Write bit-pattern word (r9) to the current memory pointer (r9)  */
		/*******************************************************************/
		stw		r9,0(r9)			/* Write the bit pattern word (the word address) to memory  */

		/*******************************************************************/
		/* Write dummy words to succeeding memory locations to r9          */
		/*******************************************************************/
		xor		r12,r12,r12
		stw		r12,4(r9)
		stw		r12,8(r9)
		nand		r12,r12,0
		stw		r12,4(r9)
		stw		r12,8(r9)
		msync

		/* Read the test word from RAM and compare contents against the preloaded register r9             */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		lwz		r12,0(r9)		/* Read the word actually written the previous stage        */
		cmpw		r12,r9			/* Verify that the word read (r12) is what was written (r9) */
		bne		memDiagAddrBusWalkingOneError

		/*******************************************************************/
		/* Prepare next iteration                                          */
		/*******************************************************************/
memDiagAddrBusWalkingOneNextWord:
		slwi		r9,r9,1			/* Walking one                */
		and		r9,r9,r17		/* Limit address to local RAM */

		cmpwi	r9,0
		bne		memDiagAddrBusWalkingOneLoop
		b			memDiagAddrBusWalkingOneEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingOneError:
		li			r2,MEMDIAG_FAILURE_ADDRBUS		/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr	r10									/* Save RAM word count            */
		mr			r15,r9								/* Save memory pointer            */
		mr			r16,r12								/* Save the word read from memory */

		/* NOTIFICATION: Error detected on the CPU address bus */
		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusFailStr))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Current memory address  */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Word written to memory  */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r3,r16								/* r12: Word read from memory   */
		bl			debugUartWriteHex32

		/* NOTIFICATION: Address bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkOneTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkOneTestStr))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r12,r16								/* Restore the word read from memory */
		mr			r9,r15								/* Restore memory pointer            */
		mtctr		r10									/* Restore RAM word count            */

		b			memDiagAddrBusWalkingOneNextWord

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingOneEnd:

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingOneResults:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkOneResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkOneResultsStr))@l
		bl			debugUartWriteString

		cmpwi	r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagAddrBusWalkingOneFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingOneSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagAddrBusWalkingOneExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingOneFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingOneExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

/* memDiagAddrBusWalkingOne - Routine end                                                         */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagAddrBusWalkingZero()                           *
 *                                                                          *
 *     Description:   Perform CPU address bus Walking Zero bit-pattern test *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r7,r9,r10,r12,r15,r16,r17,r18 *
 *                                                                          *
 ****************************************************************************/

memDiagAddrBusWalkingZero:

		mflr		r0		/* Save return address */
		msync

		/* NOTIFICATION: Address bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkZeroTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkZeroTestStr))@l
		bl			debugUartWriteString

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS		/* r2 - Return value */

		lis		r9,MEMDIAG_ADDRBUS_STARTADDR@h
		ori		r9,r9,MEMDIAG_ADDRBUS_STARTADDR@l
		addi		r9,r9,1

		lis		r17,MEMDIAG_ADDRBUS_ENDADDR@h		/* RAM addresses limiter */
		ori		r17,r17,MEMDIAG_ADDRBUS_ENDADDR@l

		not		r9,r9			/* Transform walking one into walking zero pattern */
		and		r9,r9,r17	/* Limit address to local RAM                      */

		li			r7,0x1		/* r7 - Dummy incremented index byte */

memDiagAddrBusWalkingZeroLoop:
		/*******************************************************************/
		/* Print progress                                                  */
		/*******************************************************************/
		/* Save routine's context */
		mfctr	r10									/* Save RAM word count             */
		mr			r15,r9								/* Save memory pointer             */
		mr			r16,r12								/* Save the word read from memory  */
		mr			r18,r7								/* Save the byte written to memory */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack8Seq))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Current memory location */
		bl			debugUartWriteHex32

		/* Restore routine's context */
		mr			r7,r18								/* Restore the byte written to memory */
		mr			r12,r16								/* Restore the word read from memory  */
		mr			r9,r15								/* Restore memory pointer             */
		mtctr	r10									/* Restore RAM word count             */

		/*******************************************************************/
		/* Write bit-pattern byte (r7) to the current memory pointer (r9)  */
		/*******************************************************************/
		stb		r7,0(r9)			/* Write the bit pattern word to memory  */

		/*******************************************************************/
		/* Write dummy words to preceding memory locations to r9           */
		/*******************************************************************/
		xor		r12,r12,r12
		stw		r12,-8(r9)
		stw		r12,-4(r9)
		nand		r12,r12,0
		stw		r12,-8(r9)
		stw		r12,-4(r9)
		msync

		/* Read the test word from RAM and compare contents against the preloaded register r7             */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		lbz		r12,0(r9)		/* Read the byte actually written the previous stage        */
		cmpw		r12,r7			/* Verify that the word read (r12) is what was written (r7) */
		bne		memDiagAddrBusWalkingZeroError

		/*******************************************************************/
		/* Prepare next iteration                                          */
		/*******************************************************************/
memDiagAddrBusWalkingZeroNextWord:
		not		r9,r9				/* Transform into walking one                   */
		slwi		r9,r9,1			/* Walking one                                  */
		not		r9,r9				/* Transform back into walking zero bit pattern */
		and		r9,r9,r17		/* Limit the address to the local RAM           */
		addi		r7,r7,1			/* Dummy index byte                             */

		cmpw		r9,r17
		blt		memDiagAddrBusWalkingZeroLoop
		b			memDiagAddrBusWalkingZeroEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingZeroError:
		li			r2,MEMDIAG_FAILURE_ADDRBUS		/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr	r10									/* Save RAM word count             */
		mr			r15,r9								/* Save memory pointe              */
		mr			r16,r12								/* Save word pattern               */
		mr			r18,r7								/* Save the byte written to memory */

		/* NOTIFICATION: Error detected on the CPU address bus */
		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusFailStr))@l
		bl			debugUartWriteString

		mr			r3,r15
		bl			debugUartWriteHex32				/* r15: Current memory address  */

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Word written to memory  */
		bl			debugUartWriteHex32				/* Write also what was expected */

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r3,r16								/* r12: Word read from memory   */
		bl			debugUartWriteHex32

		/* NOTIFICATION: Address bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkZeroTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkZeroTestStr))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r7,r18								/* Restore the byte written to memory */
		mr			r12,r16								/* Restore word pattern               */
		mr			r9,r15								/* Restore memory pointer             */
		mtctr		r10									/* Restore RAM word count             */

		b			memDiagAddrBusWalkingZeroNextWord

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingZeroEnd:

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingZeroResults:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack10Seq))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkZeroResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagAddrBusWalkZeroResultsStr))@l
		bl			debugUartWriteString

		cmpwi	r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagAddrBusWalkingZeroFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingZeroSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagAddrBusWalkingZeroExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingZeroFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagAddrBusWalkingZeroExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

/* memDiagAddrBusWalkingZero - Routine end                                                        */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#endif /* CONFIG_MEMDIAG_ADDRBUS_TEST */

#ifdef CONFIG_MEMDIAG_DATABUS_TEST

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagDataBusWalkingOne()                            *
 *                                                                          *
 *     Description:   Perform CPU 64bit data bus Walking One pattern test.  *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r7,r9,r10,r12,r15,r16,r17 *
 *                                                                          *
 ****************************************************************************/

memDiagDataBusWalkingOne:

		mflr		r0		/* Save return address */
		msync

		/* NOTIFICATION: Data bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkOneTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkOneTestStr))@l
		bl			debugUartWriteString

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS				/* r2 - Return value */

		li			r9,0				/* r9 - Pointer to memory                              */
		li			r4,1				/* r4 - The lower word of the double word data pattern */
		li			r5,0				/* r5 - The upper word of the double word data pattern */

memDiagDataBusWalkingOneLoop:
		/*******************************************************************/
		/* Print progress                                                  */
		/*******************************************************************/
		/* Save routine's context */
		mfctr	r10									/* Save RAM word count */
		mr			r15,r9								/* Save memory pointer */
		mr			r16,r4								/* Save bit pattern    */
		mr			r17,r5								/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack17Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack17Seq))@l
		bl			debugUartWriteString

		mr			r6,r17								/* r16: Current bit pattern (upper word) */
		mr			r7,r16								/* r17: Current bit pattern (lower word) */
		bl			debugUartWriteHex64

		/* Restore routine's context */
		mr			r5,r17								/* Restore bit pattern    */
		mr			r4,r16								/* Restore bit pattern    */
		mr			r9,r15								/* Restore memory pointer */
		mtctr	r10									/* Restore RAM word count */

		/***********************************************************************/
		/* Write bit pattern double word (64bit) to the current memory pointer */
		/***********************************************************************/
		mr			r30,r4			/* Lower word */
		mr			r31,r5			/* Upper word */
		stmw		r30,0(r9)		/* Write the double word pattern (r4-r5) to memory */
		msync

		/*******************************************************************/
		/* Write dummy words to succeeding memory locations to r9          */
		/*******************************************************************/
		lis		r12,0xAAAAAAAA@h
		ori		r12,r12,0xAAAAAAAA@l
		stw		r12,16(r9)
		lis		r12,0x55555555@h
		ori		r12,r12,0x55555555@l
		stw		r12,32(r9)
		msync

		/* Read the pattern double word from RAM and compare contents                                     */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		lmw		r30,0(r9)		/* Read the double word actually written the previous stage */

		cmpw		r30,r4			/* Verify the lower word of the double word */
		bne		memDiagDataBusWalkingOneBitError
		cmpw		r31,r5			/* Verify the upper word of the double word */
		bne		memDiagDataBusWalkingOneBitError

		/*******************************************************************/
		/* Prepare next bit pattern word and relocate memory pointer       */
		/*******************************************************************/
memDiagDataBusWalkingOneNextDWord:
		slwi		r4,r4,1		/* Walking one lower word */
		cmpwi	r4,0
		bne		memDiagDataBusWalkingOneNW

		cmpwi	r5,0
		bne		memDiagDataBusWalkingOneNUW

		li			r5,1
		b			memDiagDataBusWalkingOneNW

memDiagDataBusWalkingOneNUW:
		slwi		r5,r5,1		/* Walking one upper word */

memDiagDataBusWalkingOneNW:
		addi		r9,r9,16		/* Relocate memory to avoid writing the same place */
		cmpwi	r4,0
		bne		memDiagDataBusWalkingOneLoop
		cmpwi	r5,0
		bne		memDiagDataBusWalkingOneLoop
		b			memDiagDataBusWalkingOneEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingOneBitError:
		li			r2,MEMDIAG_FAILURE_DATABUS		/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr	r10									/* Save RAM word count      */
		mr			r15,r9								/* Save memory pointer      */
		mr			r16,r4								/* Save double word pattern */
		mr			r17,r5								/* Save double word pattern */
		mr			r18,r31								/* Save the upper word read */
		mr			r19,r30								/* Save the lower word read */

		/* NOTIFICATION: Error detected on the CPU data bus */
		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusFailStr))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Memory pointer         */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r6,r17								/* r16,r17: Double word written to memory */
		mr			r7,r16
		bl			debugUartWriteHex64

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r6,r18								/* r18: Upper word read from memory  */
		mr			r7,r19								/* r19: Lower word read from memory  */
		bl			debugUartWriteHex64

		/* NOTIFICATION: Data bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkOneTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkOneTestStr))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r5,r17								/* Restore word pattern   */
		mr			r4,r16								/* Restore word pattern   */
		mr			r9,r15								/* Restore memory pointer */
		mtctr	r10									/* Restore RAM word count */

		b			memDiagDataBusWalkingOneNextDWord

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingOneEnd:

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingOneResults:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBackSpace17Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBackSpace17Seq))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkOneResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkOneResultsStr))@l
		bl			debugUartWriteString

		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagDataBusWalkingOneFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingOneSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagDataBusWalkingOneExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingOneFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingOneExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

/* memDiagDataBusWalkingOne - Routine end                                                          */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagDataBusWalkingZero()                           *
 *                                                                          *
 *     Description:   Perform CPU 64bit data bus Walking Zero pattern test. *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r7,r9,r10,r12,r15,r16,r17 *
 *                                                                          *
 ****************************************************************************/

memDiagDataBusWalkingZero:

		mflr		r0		/* Save return address */
		msync

		/* NOTIFICATION: Data bus walking zero test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkZeroTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkZeroTestStr))@l
		bl			debugUartWriteString

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS				/* r2 - Return value */

		li			r9,0				/* r9 - Pointer to memory                              */
		li			r4,1				/* r4 - The lower word of the double word data pattern */
		li			r5,0				/* r5 - The upper word of the double word data pattern */
		not		r4,r4				/* Transform walking-one into walking-zero pattern     */
		not		r5,r5				/* Transform walking-one into walking-zero pattern     */

memDiagDataBusWalkingZeroLoop:
		/*******************************************************************/
		/* Print progress                                                  */
		/*******************************************************************/
		/* Save routine's context */
		mfctr	r10									/* Save RAM word count */
		mr			r15,r9								/* Save memory pointer */
		mr			r16,r4								/* Save bit pattern    */
		mr			r17,r5								/* Save bit pattern    */

		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBack17Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBack17Seq))@l
		bl			debugUartWriteString

		mr			r6,r17								/* r16: Current bit pattern (upper word) */
		mr			r7,r16								/* r17: Current bit pattern (lower word) */
		bl			debugUartWriteHex64

		/* Restore routine's context */
		mr			r5,r17								/* Restore bit pattern    */
		mr			r4,r16								/* Restore bit pattern    */
		mr			r9,r15								/* Restore memory pointer */
		mtctr	r10									/* Restore RAM word count */

		/***********************************************************************/
		/* Write bit pattern double word (64bit) to the current memory pointer */
		/***********************************************************************/
		mr			r30,r4			/* Lower word */
		mr			r31,r5			/* Upper word */
		stmw		r30,0(r9)		/* Write the double word pattern (r4-r5) to memory */
		msync

		/*******************************************************************/
		/* Write dummy words to succeeding memory locations to r9          */
		/*******************************************************************/
		lis		r12,0xAAAAAAAA@h
		ori		r12,r12,0xAAAAAAAA@l
		stw		r12,16(r9)
		lis		r12,0x55555555@h
		ori		r12,r12,0x55555555@l
		stw		r12,32(r9)
		msync

		/* Read the pattern double word from RAM and compare contents                                     */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		lmw		r30,0(r9)		/* Read the double word actually written the previous stage */

		cmpw		r30,r4			/* Verify the lower word of the double word */
		bne		memDiagDataBusWalkingZeroBitError
		cmpw		r31,r5			/* Verify the upper word of the double word */
		bne		memDiagDataBusWalkingZeroBitError

		/*******************************************************************/
		/* Prepare next bit pattern word and relocate memory pointer       */
		/*******************************************************************/
memDiagDataBusWalkingZeroNextDWord:
		not		r4,r4			/* Transform walking-zero into walking-one bit pattern */
		slwi		r4,r4,1		/* Walking one lower word                              */
		cmpwi		r4,0
		bne		memDiagDataBusWalkingZeroNW

		not		r5,r5			/* Transform walking-zero into walking-one bit pattern */
		cmpwi	r5,0
		bne		memDiagDataBusWalkingZeroNUW

		li			r5,1
		b			memDiagDataBusWalkingZeroNW

memDiagDataBusWalkingZeroNUW:
		slwi		r5,r5,1		/* Walking one upper word */

memDiagDataBusWalkingZeroNW:
		addi		r9,r9,16		/* Relocate memory to avoid writing the same place */

		/* Lower word */
		cmpwi	r4,0
		not		r4,r4			/* Transform back into walking-zero bit pattern    */
		bne		memDiagDataBusWalkingZeroLoop
		/* Upper word */
		cmpwi	r5,0
		not		r5,r5			/* Transform back into walking-zero bit pattern    */
		bne		memDiagDataBusWalkingZeroLoop
		b			memDiagDataBusWalkingZeroEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingZeroBitError:
		li			r2,MEMDIAG_FAILURE_DATABUS		/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr	r10									/* Save RAM word count      */
		mr			r15,r9								/* Save memory pointer      */
		mr			r16,r4								/* Save double word pattern */
		mr			r17,r5								/* Save double word pattern */
		mr			r18,r31								/* Save the upper word read */
		mr			r19,r30								/* Save the lower word read */

		/* NOTIFICATION: Error detected on the CPU data bus */
		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusFailStr))@l
		bl			debugUartWriteString

		mr			r3,r15								/* r15: Memory pointer         */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r6,r17								/* r16,r17: Double word written to memory */
		mr			r7,r16
		bl			debugUartWriteHex64

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		mr			r6,r18								/* r18: Upper word read from memory  */
		mr			r7,r19								/* r19: Lower word read from memory  */
		bl			debugUartWriteHex64

		/* NOTIFICATION: Data bus walking one test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkZeroTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkZeroTestStr))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r5,r17								/* Restore word pattern   */
		mr			r4,r16								/* Restore word pattern   */
		mr			r9,r15								/* Restore memory pointer */
		mtctr	r10									/* Restore RAM word count */

		b			memDiagDataBusWalkingZeroNextDWord

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingZeroEnd:

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingZeroResults:
		lis		r3,(RELOC_RODATA_ADDR(vtyANSIGoBackSpace17Seq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSIGoBackSpace17Seq))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkZeroResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDataBusWalkZeroResultsStr))@l
		bl			debugUartWriteString

		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagDataBusWalkingZeroFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingZeroSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagDataBusWalkingZeroExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingZeroFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagDataBusWalkingZeroExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

#endif /* CONFIG_MEMDIAG_DATABUS_TEST */

/* memDiagDataBusWalkingZero - Routine end                                                          */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MEMDIAG_VARYING_LENGTH_TEST

/****************************************************************************
 *                                                                          *
 *     RoutineName:   memDiagVaryingDataLengthsTest()                       *
 *                                                                          *
 *     Description:   Perform DRAM writes and reads in varying length of    *
 *                    data - byte, half word (16bit) and word (32bit).      *
 *                                                                          *
 *     Parameters:    None                                                  *
 *                                                                          *
 *     Return Value:  None                                                  *
 *                                                                          *
 *     Registers Modified:  r0,r2,r3,r4,r5,r6,r7,r9,r10,r12,r15,r16,r17     *
 *                                                                          *
 ****************************************************************************/

memDiagVaryingDataLengthsTest:

		mflr		r0		/* Save return address */
		msync

      /* Routine setup                                                                                  */
		/* ______________________________________________________________________________________ ░░░▒▒▓█ */

		li			r2,MEMDIAG_SUCCESS			/* r2 - Return value */

		li			r17,1								/* r17 - data length (1/2/4/8) */
		li			r18,0xA5

memDiagVaryingDataLengthsTestWrite:
		/* NOTIFICATION: Varying data length memory test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestStr))@l
		bl			debugUartWriteString

memDiagVaryingDataLengthsTestWriteBegin:
		cmpi		0,r17,2
		beq		memDiagVaryingDataLengthsTestWriteNotifyHalfWord
		cmpi		0,r17,4
		beq		memDiagVaryingDataLengthsTestWriteNotifyWord
		cmpi		0,r17,8
		beq		memDiagVaryingDataLengthsTestWriteNotifyDoubleWord
memDiagVaryingDataLengthsTestWriteNotifyByte:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthByteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthByteStr))@l
		b			memDiagVaryingDataLengthsTestWriteNotifyEnd
memDiagVaryingDataLengthsTestWriteNotifyHalfWord:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthHalfWordStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthHalfWordStr))@l
		b			memDiagVaryingDataLengthsTestWriteNotifyEnd
memDiagVaryingDataLengthsTestWriteNotifyWord:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthWordStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthWordStr))@l
		b			memDiagVaryingDataLengthsTestWriteNotifyEnd
memDiagVaryingDataLengthsTestWriteNotifyDoubleWord:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthDoubleWordStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthDoubleWordStr))@l
memDiagVaryingDataLengthsTestWriteNotifyEnd:
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestWriteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestWriteStr))@l
		bl			debugUartWriteString

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR)
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestProgressBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestProgressBarStr))@l
		bl			debugUartWriteString
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh
		lis		r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r27,r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Memory write loop                                                              */
		/**********************************************************************************/
		li			r9,0								/* r9 - Pointer to memory word             */
		lis		r5,LOCAL_MEM_SIZE@h			/* Get upper half of RAM bytes count       */
		ori		r5,r5,LOCAL_MEM_SIZE@l		/* Get lower half of RAM bytes count       */
		divwu		r5,r5,r17
		mtctr		r5									/* Set loop counter for the writing loop   */

memDiagVaryingDataLengthsTestWriteLoop:
		/**********************************************************************************/
		/* Write the byte/halfword/word/doubleword pattern to memory                      */
		/**********************************************************************************/
		cmpi		0,r17,2
		beq		memDiagVaryingDataLengthsTestWriteHalfWord
		cmpi		0,r17,4
		beq		memDiagVaryingDataLengthsTestWriteWord
		cmpi		0,r17,8
		beq		memDiagVaryingDataLengthsTestWriteDoubleWord
memDiagVaryingDataLengthsTestWriteByte:
		stb		r18,0(r9)
		b			memDiagVaryingDataLengthsTestWriteEnd
memDiagVaryingDataLengthsTestWriteHalfWord:
		sth		r18,0(r9)
		b			memDiagVaryingDataLengthsTestWriteEnd
memDiagVaryingDataLengthsTestWriteWord:
		stw		r18,0(r9)
		b			memDiagVaryingDataLengthsTestWriteEnd
memDiagVaryingDataLengthsTestWriteDoubleWord:
		std		r18,0(r9)
memDiagVaryingDataLengthsTestWriteEnd:

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS)
		cmpl		0,r27,r9
		bne		memDiagVaryingDataLengthsTestWriteLoopProgressSkip

		li			r3,'\b'
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_FILL
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh

		lis		r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r27,r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
		add		r27,r27,r9
memDiagVaryingDataLengthsTestWriteLoopProgressSkip:
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Move to the next byte/halfword/word/doubleword                                 */
		/**********************************************************************************/
memDiagVaryingDataLengthsTestWriteNextAddress:
		add		r9,r9,r17							/* Point to the next memory for the next iteration */
		bdnz		memDiagVaryingDataLengthsTestWriteLoop		/* Repeat the loop until counter == 0 */

		msync

		/**********************************************************************************/
		/* Memory verify loop                                                             */
		/**********************************************************************************/

memDiagVaryingDataLengthsTestVerify:
		li			r9,0								/* r9 - Pointer to memory word             */
		lis		r5,LOCAL_MEM_SIZE@h			/* Get upper half of RAM bytes count       */
		ori		r5,r5,LOCAL_MEM_SIZE@l		/* Get lower half of RAM bytes count       */
		divwu		r5,r5,r17
		mtctr		r5									/* Set loop counter for the writing loop   */

memDiagVaryingDataLengthsTestVerifyBegin:
		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */

		/* NOTIFICATION: Verifying data length memory test */
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestStr))@l
		bl			debugUartWriteString

		cmpi		0,r17,2
		beq		memDiagVaryingDataLengthsTestVerifyNotifyHalfWord
		cmpi		0,r17,4
		beq		memDiagVaryingDataLengthsTestVerifyNotifyWord
		cmpi		0,r17,8
		beq		memDiagVaryingDataLengthsTestVerifyNotifyDoubleWord
memDiagVaryingDataLengthsTestVerifyNotifyByte:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthByteStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthByteStr))@l
		b			memDiagVaryingDataLengthsTestVerifyNotifyEnd
memDiagVaryingDataLengthsTestVerifyNotifyHalfWord:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthHalfWordStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthHalfWordStr))@l
		b			memDiagVaryingDataLengthsTestVerifyNotifyEnd
memDiagVaryingDataLengthsTestVerifyNotifyWord:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthWordStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthWordStr))@l
		b			memDiagVaryingDataLengthsTestVerifyNotifyEnd
memDiagVaryingDataLengthsTestVerifyNotifyDoubleWord:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthDoubleWordStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthDoubleWordStr))@l
memDiagVaryingDataLengthsTestVerifyNotifyEnd:
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestVerifyStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestVerifyStr))@l
		bl			debugUartWriteString

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR)
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestProgressBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemPatternTestProgressBarStr))@l
		bl			debugUartWriteString
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh
		lis		r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r27,r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/* Restore routine's context */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

memDiagVaryingDataLengthsTestVerifyLoop:
		/**********************************************************************************/
		/* Read the word from RAM and compare it against the source word                  */
		/**********************************************************************************/
		cmpi		0,r17,2
		beq		memDiagVaryingDataLengthsTestVerifyLoopHalfWord
		cmpi		0,r17,4
		beq		memDiagVaryingDataLengthsTestVerifyLoopWord
		cmpi		0,r17,8
		beq		memDiagVaryingDataLengthsTestVerifyLoopDoubleWord
memDiagVaryingDataLengthsTestVerifyLoopByte:
		lbz		r12,0(r9)
		cmp		0,r12,r18			/* Verify that the byte read is what was written */
		bne		memDiagVaryingDataLengthsTestError
		b			memDiagVaryingDataLengthsTestVerifyLoopEnd
memDiagVaryingDataLengthsTestVerifyLoopHalfWord:
		lhz		r12,0(r9)
		cmp		0,r12,r18			/* Verify that the halfword read is what was written */
		bne		memDiagVaryingDataLengthsTestError
		b			memDiagVaryingDataLengthsTestVerifyLoopEnd
memDiagVaryingDataLengthsTestVerifyLoopWord:
		lwz		r12,0(r9)		/* Read the word actually written the previous stage      */
		cmpw		r12,r18			/* Verify that the word read is what was written          */
		bne		memDiagVaryingDataLengthsTestError
		b			memDiagVaryingDataLengthsTestVerifyLoopEnd
memDiagVaryingDataLengthsTestVerifyLoopDoubleWord:
		ld			r12,0(r9)		/* Read the word actually written the previous stage      */
		cmpd		r12,r18			/* Verify that the word read is what was written          */
		bne		memDiagVaryingDataLengthsTestError
memDiagVaryingDataLengthsTestVerifyLoopEnd:

#if defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR) && defined(CONFIG_MEMDIAG_DISPLAY_PROGRESS)
		cmpl		0,r27,r9
		bne		memDiagVaryingDataLengthsTestVerifyLoopProgressEnd

		li			r3,'\b'
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_FILL
		bl			debugUartWriteCh
		li			r3,CONFIG_MEMDIAG_DISPLAY_PROGRESS_HEAD
		bl			debugUartWriteCh

		lis		r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@h
		ori		r27,r27,(RELOC_RODATA_ADDR(CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR_STEP))@l
		add		r27,r27,r9
memDiagVaryingDataLengthsTestVerifyLoopProgressEnd:
#endif /* CONFIG_MEMDIAG_DISPLAY_PROGRESS_BAR && CONFIG_MEMDIAG_DISPLAY_PROGRESS */

		/**********************************************************************************/
		/* Move to the next address (byte/halfword/word/doubleword)                       */
		/**********************************************************************************/
memDiagVaryingDataLengthsTestVerifyNextAddress:
		add		r9,r9,r17							/* Point to the next memory for the next iteration */
		bdnz		memDiagVaryingDataLengthsTestVerifyLoop	/* Repeat the loop until counter == 0 */
		b			memDiagVaryingDataLengthsTestVerifyEnd

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagVaryingDataLengthsTestError:
		li			r2,MEMDIAG_FAILURE_RAM_PAT				/* Memory diagnostic error code */

		/* Save routine's context */
		mfctr		r15			/* Save loop counter   */
		mr			r16,r9		/* Save memory pointer */
		mr			r14,r12		/* Save the word read  */

		/* NOTIFICATION: Error detected in a RAM word */
		lis		r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagMemFailStr))@l
		bl			debugUartWriteString

		mr			r3,r16								/* r16: Current memory location */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr1))@l
		bl			debugUartWriteString

		mr			r3,r18								/* r18: Word written to memory  */
		bl			debugUartWriteHex32

		lis		r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailDetailsStr2))@l
		bl			debugUartWriteString

		cmpi		0,r17,2
		beq		memDiagVaryingDataLengthsTestHalfWordError
		cmpi		0,r17,4
		beq		memDiagVaryingDataLengthsTestWordError
		cmpi		0,r17,8
		beq		memDiagVaryingDataLengthsTestDoubleWordError
memDiagVaryingDataLengthsTestByteError:
memDiagVaryingDataLengthsTestHalfWordError:
memDiagVaryingDataLengthsTestWordError:
		mr			r3,r14								/* r14: Word read from memory   */
		bl			debugUartWriteHex32
		b			memDiagVaryingDataLengthsTestDoubleWordErrorEnd
memDiagVaryingDataLengthsTestDoubleWordError:
		mr			r6,r14								/* r14: Word read from memory   */
		mr			r7,r14								/* r14: Word read from memory   */
		bl			debugUartWriteHex64
memDiagVaryingDataLengthsTestDoubleWordErrorEnd:

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		/* Restore routine's context */
		mr			r9,r16		/* Restore memory pointer */
		mtctr		r15			/* Restore loop counter   */

		add		r9,r9,r17						/* Point to the next memory word for the next iteration */
		bdnz		memDiagVaryingDataLengthsTestVerifyBegin		/* Repeat the loop until counter == 0 */

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagVaryingDataLengthsTestVerifyEnd:
		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneProgerssBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneProgerssBarStr))@l
		bl			debugUartWriteString

		lis		r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(vtyANSINLCRSeq))@l
		bl			debugUartWriteString

		cmpi		0,r17,1
		beq		memDiagVaryingDataLengthsTestHalfWord
		cmpi		0,r17,2
		beq		memDiagVaryingDataLengthsTestWord
#if CONFIG_MEMDIAG_ENABLE_64BIT_PATTERNS
		cmpi		0,r17,4
		beq		memDiagVaryingDataLengthsTestDoubleWord
#endif
		b			memDiagVaryingDataLengthsTestStatus
memDiagVaryingDataLengthsTestHalfWord:
		li			r9,0											/* r9 - Pointer to memory halfword */
		li			r17,2
		li			r18,0x1A5A	/* invert the byte from the previous test */
		b			memDiagVaryingDataLengthsTestWrite
memDiagVaryingDataLengthsTestWord:
		li			r9,0											/* r9 - Pointer to memory word */
		li			r17,4
		lis		r18,0x1AB4E5A5@h		/* invert the two bytes of the previous test */
		ori		r18,r18,0x1AB4E5A5@l	/* invert the two bytes of the previous test */
		b			memDiagVaryingDataLengthsTestWrite
memDiagVaryingDataLengthsTestDoubleWord:
		li			r9,0											/* r9 - Pointer to memory double-word */
		li			r17,8
		lis		r18,0xE54B1A5A@h		/* invert the four bytes of the previous test*/
		ori		r18,r18,0xE54B1A5A@l	/* invert the four bytes of the previous test*/
		lis		r19,0xAAFDAA55@h
		ori		r19,r19,0xAAFDAA55@l
		b			memDiagVaryingDataLengthsTestWrite

memDiagVaryingDataLengthsTestStatus:
		mr			r17,r4

		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagVaryingDataLengthsTestVerifyPrintResults

		lis		r3,(RELOC_RODATA_ADDR(memDiagDoneProgerssBarStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagDoneProgerssBarStr))@l
		bl			debugUartWriteString

memDiagVaryingDataLengthsTestVerifyPrintResults:
		lis		r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestResultsStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagVaryingDataLengthTestResultsStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagVaryingDataLengthsTestResults:
		cmpwi		r2,MEMDIAG_SUCCESS			/* No errors detected? */
		bne		memDiagVaryingDataLengthsTestFailure

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagVaryingDataLengthsTestSuccess:
		lis		r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagOkayStr))@l
		bl			debugUartWriteString
		b			memDiagVaryingDataLengthsTestExit

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagVaryingDataLengthsTestFailure:
		lis		r3,(RELOC_RODATA_ADDR(memDiagFailStr))@h
		ori		r3,r3,(RELOC_RODATA_ADDR(memDiagFailStr))@l
		bl			debugUartWriteString

		/* ______________________________________________________________________________________ ░░░▒▒▓█ */
memDiagVaryingDataLengthsTestExit:
		mtlr		r0		/* Restore LR register                      */
		blr     			/* Return to caller (return value is in r2) */

/* memDiagVaryingDataLengthsTest - Routine end                                                    */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#endif /* CONFIG_MEMDIAG_VARYING_LENGTH_TEST */

/* memDiagVaryingDataLengths - Routine end                                                          */
/* ______________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_MEMDIAG_EXCEPTION_VECTORS_TABLE

/***********************************************************************************
 *                                                                                 *
 *     Exception handlers (Memdiag's set of ISRs) for debugging possibilities      *
 *                                                                                 *
 ***********************************************************************************/

#define EXECEPTION_PROLOGUE(exception) \
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagExceptionSeparatorStr))@h;									\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagExceptionSeparatorStr))@l;								\
	bl			debugUartWriteString;																				\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException ## exception ## NotificationStr))@h;		\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException ## exception ## NotificationStr))@l;	\
	bl			debugUartWriteString;																				\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagExceptionExclamationStr))@h;		\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagExceptionExclamationStr))@l;	\
	bl			debugUartWriteString;														\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersStr))@h;			\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersStr))@l;		\
	bl			debugUartWriteString;														\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersPrintAlignStr))@h;		\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersPrintAlignStr))@l;	\
	bl			debugUartWriteString;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_MSR_Str))@h;				\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_MSR_Str))@l;			\
	bl			debugUartWriteString;														\
	mfmsr		r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
	li			r3,'\t';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_MCSR_Str))@h;				\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_MCSR_Str))@l;			\
	bl			debugUartWriteString;														\
	mfmcsr	r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
	li			r3,'\t';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_ESR_Str))@h;				\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_ESR_Str))@l;			\
	bl			debugUartWriteString;														\
	mfesr		r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,vtyANSINLCRSeq@h;															\
	ori		r3,r3,vtyANSINLCRSeq@l;														\
	bl			debugUartWriteString;														\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersPrintAlignStr))@h;		\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersPrintAlignStr))@l;	\
	bl			debugUartWriteString;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_DEAR_Str))@h;				\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_DEAR_Str))@l;			\
	bl			debugUartWriteString;														\
	mfdear	r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
	li			r3,'\t';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_PC_Str))@h;					\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_PC_Str))@l;				\
	bl			debugUartWriteString;														\
	bl			1f;																				\
1:																									\
	mflr		r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
	li			r3,'\t';																			\
	bl			debugUartWriteCh;																\
	li			r3,'\t';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_LR_Str))@h;					\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_LR_Str))@l;				\
	bl			debugUartWriteString;														\
	mflr		r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,vtyANSINLCRSeq@h;															\
	ori		r3,r3,vtyANSINLCRSeq@l;														\
	bl			debugUartWriteString;														\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersPrintAlignStr))@h;		\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagExceptionRegistersPrintAlignStr))@l;	\
	bl			debugUartWriteString;																\
		\
	lis		r3,(RELOC_RODATA_ADDR(memDiagException_CR_Str))@h;					\
	ori		r3,r3,(RELOC_RODATA_ADDR(memDiagException_CR_Str))@l;				\
	bl			debugUartWriteString;														\
	mfcr		r3;																				\
	bl			debugUartWriteHex32;															\
	li			r3,')';																			\
	bl			debugUartWriteCh;																\
		\
	lis		r3,vtyANSINLCRSeq@h;															\
	ori		r3,r3,vtyANSINLCRSeq@l;														\
	bl			debugUartWriteString

#define EXECEPTION_EPILOGUE(exception)

	.align 4
	.global memdiag_handle_Critical_exception
memdiag_handle_Critical_exception:
	EXECEPTION_PROLOGUE(CriticalInterrupt)
	/* some handling logic */
	EXECEPTION_EPILOGUE(CriticalInterrupt)
	b		end_of_memdiag_handle_exception

	.global memdiag_handle_MachineCheck_exception
memdiag_handle_MachineCheck_exception:
	EXECEPTION_PROLOGUE(MachineCheck)
	/* some handling logic */
	EXECEPTION_EPILOGUE(MachineCheck)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_DataStorage_exception
memdiag_handle_DataStorage_exception:
	EXECEPTION_PROLOGUE(DataStorage)
	/* some handling logic */
	EXECEPTION_EPILOGUE(DataStorage)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_InstructionStorage_exception
memdiag_handle_InstructionStorage_exception:
	EXECEPTION_PROLOGUE(InstructionStorage)
	/* some handling logic */
	EXECEPTION_EPILOGUE(InstructionStorage)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_ExternalInterrupt_exception
memdiag_handle_ExternalInterrupt_exception:
	EXECEPTION_PROLOGUE(ExternalInterrupt)
	/* some handling logic */
	EXECEPTION_EPILOGUE(ExternalInterrupt)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_Alignment_exception
memdiag_handle_Alignment_exception:
	EXECEPTION_PROLOGUE(Alignment)
	/* some handling logic */
	EXECEPTION_EPILOGUE(Alignment)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_ProgramCheck_exception
memdiag_handle_ProgramCheck_exception:
	EXECEPTION_PROLOGUE(ProgramCheck)
	/* some handling logic */
	EXECEPTION_EPILOGUE(ProgramCheck)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_FPUnavailable_exception
memdiag_handle_FPUnavailable_exception:
	EXECEPTION_PROLOGUE(FPUnavailable)
	/* some handling logic */
	EXECEPTION_EPILOGUE(FPUnavailable)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_Decrementer_exception
memdiag_handle_Decrementer_exception:
	EXECEPTION_PROLOGUE(Decrementer)
	/* some handling logic */
	EXECEPTION_EPILOGUE(Decrementer)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_APU_exception
memdiag_handle_APU_exception:
	b memdiag_handle_APU_exception

	.global memdiag_handle_SystemCall_exception
memdiag_handle_SystemCall_exception:
	b memdiag_handle_SystemCall_exception

	.global memdiag_handle_DataTLBError_exception
memdiag_handle_DataTLBError_exception:
	EXECEPTION_PROLOGUE(DataTLBError)
	/* some handling logic */
	EXECEPTION_EPILOGUE(DataTLBError)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_InstructionTLBError_exception
memdiag_handle_InstructionTLBError_exception:
	EXECEPTION_PROLOGUE(InstructionTLBError)
	/* some handling logic */
	EXECEPTION_EPILOGUE(InstructionTLBError)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_WatchdogTimer_exception
memdiag_handle_WatchdogTimer_exception:
	EXECEPTION_PROLOGUE(WatchdogTimer)
	/* some handling logic */
	EXECEPTION_EPILOGUE(WatchdogTimer)
	b end_of_memdiag_handle_exception

	.global memdiag_handle_DebugBreakpoint_exception
memdiag_handle_DebugBreakpoint_exception:
	EXECEPTION_PROLOGUE(DebugBreakpoint)
	/* some handling logic */
	EXECEPTION_EPILOGUE(DebugBreakpoint)
	b end_of_memdiag_handle_exception

end_of_memdiag_handle_exception:
	lis	r3,(RELOC_RODATA_ADDR(memDiagEndFailedStr))@h
	ori	r3,r3,(RELOC_RODATA_ADDR(memDiagEndFailedStr))@l
	bl		debugUartWriteString
	b		memDiagExit

#endif /* CONFIG_MEMDIAG_EXCEPTION_VECTORS_TABLE */
