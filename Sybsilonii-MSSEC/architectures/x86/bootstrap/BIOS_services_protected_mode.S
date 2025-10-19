
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    BIOS_services_protected_mode.S                                                  **
 **  Description: BIOS services wrappers for protected-mode environment.                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file contains wrapper function for execuring BIOS functions from protected-mode by      **
 **  switching temporarily to realmode, issuing the BIOS call and switching back to protected-    **
 **  mode.                                                                                        **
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

#include <assembler.h>
#include <system/configuration.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/boot/boot_segments.h>

#define FUNC_PROLOGUE				\
	.code32							;	\
	calll	switch_to_realmode	;	\
	.code16

#define FUNC_EPILOGUE						\
	.code16									;	\
	calll	switch_to_protected_mode	;	\
	.code32

	.globl bios_Delay
	.type bios_Delay, @function
bios_Delay:
	FUNC_PROLOGUE
	calll	__bios_Delay
	FUNC_EPILOGUE
	ret

	.globl bios_Reboot
	.type bios_Reboot, @function
bios_Reboot:
	FUNC_PROLOGUE
	calll	__bios_Reboot
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintChar
	.type bios_Console_PrintChar, @function
bios_Console_PrintChar:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintChar
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintMessage
	.type bios_Console_PrintMessage, @function
bios_Console_PrintMessage:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintMessage
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintNewline
	.type bios_Console_PrintNewline, @function
bios_Console_PrintNewline:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintNewline
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintWhitespaces
	.type bios_Console_PrintWhitespaces, @function
bios_Console_PrintWhitespaces:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintWhitespaces
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintHexDigit
	.type bios_Console_PrintHexDigit, @function
bios_Console_PrintHexDigit:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintHexDigit
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintHex8
	.type bios_Console_PrintHex8, @function
bios_Console_PrintHex8:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintHex8
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintHex16
	.type bios_Console_PrintHex16, @function
bios_Console_PrintHex16:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintHex16
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintHex32
	.type bios_Console_PrintHex32, @function
bios_Console_PrintHex32:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintHex32
	FUNC_EPILOGUE
	ret

	.globl bios_Console_PrintHex64
	.type bios_Console_PrintHex64, @function
bios_Console_PrintHex64:
	FUNC_PROLOGUE
	calll	__bios_Console_PrintHex64
	FUNC_EPILOGUE
	ret

	.globl bios_Console_ClearScreen
	.type bios_Console_ClearScreen, @function
bios_Console_ClearScreen:
	FUNC_PROLOGUE
	calll	__bios_Console_ClearScreen
	FUNC_EPILOGUE
	ret

	.globl bios_UART_Init
	.type bios_UART_Init, @function
bios_UART_Init:
	FUNC_PROLOGUE
	calll	__bios_UART_Init
	FUNC_EPILOGUE
	ret

	.globl bios_UART_SendCharacter
	.type bios_UART_SendCharacter, @function
bios_UART_SendCharacter:
	FUNC_PROLOGUE
	calll	__bios_UART_SendCharacter
	FUNC_EPILOGUE
	ret

	.globl bios_UART_ReceiveCharacter
	.type bios_UART_ReceiveCharacter, @function
bios_UART_ReceiveCharacter:
	FUNC_PROLOGUE
	calll	__bios_UART_ReceiveCharacter
	FUNC_EPILOGUE
	ret

	.globl bios_Video_SetVideoMode
	.type bios_Video_SetVideoMode, @function
bios_Video_SetVideoMode:
	FUNC_PROLOGUE
	calll	__bios_Video_SetVideoMode
	FUNC_EPILOGUE
	ret

	.globl bios_Video_GetVideoStatus
	.type bios_Video_GetVideoStatus, @function
bios_Video_GetVideoStatus:
	FUNC_PROLOGUE
	calll	__bios_Video_GetVideoStatus
	FUNC_EPILOGUE
	ret

	.globl bios_Video_ScrollUpWindow
	.type bios_Video_ScrollUpWindow, @function
bios_Video_ScrollUpWindow:
	FUNC_PROLOGUE
	calll	__bios_Video_ScrollUpWindow
	FUNC_EPILOGUE
	ret

	.globl bios_Video_ScrollDownWindow
	.type bios_Video_ScrollDownWindow, @function
bios_Video_ScrollDownWindow:
	FUNC_PROLOGUE
	calll	__bios_Video_ScrollDownWindow
	FUNC_EPILOGUE
	ret

	.globl bios_Video_SetCursorLocation
	.type bios_Video_SetCursorLocation, @function
bios_Video_SetCursorLocation:
	FUNC_PROLOGUE
	calll	__bios_Video_SetCursorLocation
	FUNC_EPILOGUE
	ret

	.globl bios_Video_GetCursorLocation
	.type bios_Video_GetCursorLocation, @function
bios_Video_GetCursorLocation:
	FUNC_PROLOGUE
	calll	__bios_Video_GetCursorLocation
	FUNC_EPILOGUE
	ret

	.globl bios_Video_ResetCursorLocation
	.type bios_Video_ResetCursorLocation, @function
bios_Video_ResetCursorLocation:
	FUNC_PROLOGUE
	calll	__bios_Video_ResetCursorLocation
	FUNC_EPILOGUE
	ret

	.globl bios_Video_ShowCursor
	.type bios_Video_ShowCursor, @function
bios_Video_ShowCursor:
	FUNC_PROLOGUE
	calll	__bios_Video_ShowCursor
	FUNC_EPILOGUE
	ret

	.globl bios_Video_HideCursor
	.type bios_Video_HideCursor, @function
bios_Video_HideCursor:
	FUNC_PROLOGUE
	calll	__bios_Video_HideCursor
	FUNC_EPILOGUE
	ret

	.globl bios_Video_SetCursorSize
	.type bios_Video_SetCursorSize, @function
bios_Video_SetCursorSize:
	FUNC_PROLOGUE
	calll	__bios_Video_SetCursorSize
	FUNC_EPILOGUE
	ret

	.globl bios_Video_PrintHorizLine
	.type bios_Video_PrintHorizLine, @function
bios_Video_PrintHorizLine:
	FUNC_PROLOGUE
	calll	__bios_Video_PrintHorizLine
	FUNC_EPILOGUE
	ret

	.globl bios_Video_DrawBlock
	.type bios_Video_DrawBlock, @function
bios_Video_DrawBlock:
	FUNC_PROLOGUE
	calll	__bios_Video_DrawBlock
	FUNC_EPILOGUE
	ret

	.globl bios_GetEquipmentList
	.type bios_GetEquipmentList, @function
bios_GetEquipmentList:
	FUNC_PROLOGUE
	calll	__bios_GetEquipmentList
	FUNC_EPILOGUE
	ret

	.globl bios_GetLowMemorySize
	.type bios_GetLowMemorySize, @function
bios_GetLowMemorySize:
	FUNC_PROLOGUE
	calll	__bios_GetLowMemorySize
	FUNC_EPILOGUE
	ret

	.globl bios_GetMemoryMap_entry
	.type bios_GetMemoryMap_entry, @function
bios_GetMemoryMap_entry:
	FUNC_PROLOGUE
	calll	__bios_GetMemoryMap_entry
	FUNC_EPILOGUE
	ret

	.globl bios_Keyboard_ReadChar
	.type bios_Keyboard_ReadChar, @function
bios_Keyboard_ReadChar:
	FUNC_PROLOGUE
	calll	__bios_Keyboard_ReadChar
	FUNC_EPILOGUE
	ret

	.globl bios_Storage_GetDriveGeometry
	.type bios_Storage_GetDriveGeometry, @function
bios_Storage_GetDriveGeometry:
	FUNC_PROLOGUE
	calll	__bios_Storage_GetDriveGeometry
	FUNC_EPILOGUE
	ret

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
