
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    UART.h                                                                          **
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
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_BOOTSTRAP_UART_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_BOOTSTRAP_UART_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#ifndef __ASSEMBLY__
#include <types.h>
#include <stdarg.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <architecture/machine/ioports.h>
#endif	/* __ASSEMBLY__ */

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
#	ifdef CONFIG_BOOTSTRAP_UART_CONSOLE_COMPORT
#		define UART_CONSOLE_COMPORT	CONFIG_BOOTSTRAP_UART_CONSOLE_COMPORT
#	else
#		define UART_CONSOLE_COMPORT	COM1
#	endif
#if UART_CONSOLE_COMPORT == COM1
#	define UART_CONSOLE_BIOS_COMPORT	0
#elif UART_CONSOLE_COMPORT == COM2
#	define UART_CONSOLE_BIOS_COMPORT	1
#elif UART_CONSOLE_COMPORT == COM3
#	define UART_CONSOLE_BIOS_COMPORT	2
#elif UART_CONSOLE_COMPORT == COM4
#	define UART_CONSOLE_BIOS_COMPORT	3
#endif
#endif	/* CONFIG_BOOTSTRAP_UART_CONSOLE */

#define UART_TXBUF_REG_OF(port)			__x86_mk_IOPORT((port) + 0)	/* TXR */
#define UART_RXBUF_REG_OF(port)			__x86_mk_IOPORT((port) + 0)	/* RXR */
#define UART_INTR_CTRL_REG_OF(port)		__x86_mk_IOPORT((port) + 1)	/* IER */
#define UART_FIFO_CTRL_REG_OF(port)		__x86_mk_IOPORT((port) + 2)	/* FCR */
#define UART_LINE_CTRL_REG_OF(port)		__x86_mk_IOPORT((port) + 3)	/* LCR */
#define UART_MODEM_CTRL_REG_OF(port)	__x86_mk_IOPORT((port) + 4)	/* MCR */
#define UART_LINE_STATUS_REG_OF(port)	__x86_mk_IOPORT((port) + 5)	/* LSR */
#define UART_MODEM_STATUS_REG_OF(port)	__x86_mk_IOPORT((port) + 6)	/* MSR */
#define UART_DIVISOR_L_REG_OF(port)		__x86_mk_IOPORT((port) + 0)	/* DLL */
#define UART_DIVISOR_H_REG_OF(port)		__x86_mk_IOPORT((port) + 1)	/* DLH */

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE
#	define SIO_CONSOLE_BAUDRATE	CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE
#else
#	define SIO_CONSOLE_BAUDRATE	115200
#endif

#ifdef CONFIG_BOOTSTRAP_SIO_CONSOLE_TIMEOUT
#	define SIO_TIMEOUT	CONFIG_BOOTSTRAP_SIO_CONSOLE_TIMEOUT
#else
#	define SIO_TIMEOUT	60
#endif

#define SIO_DLAB	0x80

#define IOADDR_COM1	0x3f8
#define IOADDR_COM2	0x2f8
#define IOADDR_COM3	0x3e8
#define IOADDR_COM4	0xef8

#define COM1	IOADDR_COM1
#define COM2	IOADDR_COM2
#define COM3	IOADDR_COM3
#define COM4	IOADDR_COM4

#ifndef __ASSEMBLY__
extern void UART_Init (int com_port, unsigned long baudrate);
extern void UART_SendCharacter (char c, int com_port);
extern void UART_SendMessage (const char* msg, int com_port);
extern char UART_ReceiveCharacter (int com_port);
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_BOOTSTRAP_UART_H__ */
