
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    UART_serial_comm.c                                                              **
 **  Description: Boot time console over UART serial communication.                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The Universal Asynchonous Receiver/Transmitter (UART) is a peripheral hardware device for    **
 **  asynchronous serial communication between two end-points.                                    **
 **  On an IBM PC the serial ports are assigned well-known I/O ports and IRQ lines:               **
 **                                                                                               **
 **    COM1: I/O port 0x3F8, IRQ 4                                                                **
 **    COM2: I/O port 0x2F8, IRQ 3                                                                **
 **    COM3: I/O port 0x3E8, IRQ 4                                                                **
 **    COM4: I/O port 0x2E8, IRQ 3                                                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <system/configuration.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include "include/UART.h"
#include "include/ioport.h"

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                    _                                                        //
 //  |  UART Serial Communication Services  |                                                       //
 //  V                                      V                                                       //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
UART_Init (int com_port, unsigned long baudrate)
{
	const uint8_t com_params = 0x3;	/* 8N1: 8bit, no-parity, 1 stop bit	*/
	ioport_outb(com_params, UART_LINE_CTRL_REG_OF(com_port));

	const unsigned int lcr = ioport_inb(UART_LINE_CTRL_REG_OF(com_port));
	ioport_outb(lcr | SIO_DLAB, UART_LINE_CTRL_REG_OF(com_port));	/* configure communication parameters */

	if ( baudrate == 0 )
		baudrate = SIO_CONSOLE_BAUDRATE;

	/* configure the required baud rate */
	const unsigned int divisor = 115200 / baudrate;
	ioport_outb(divisor & 0xff, UART_DIVISOR_L_REG_OF(com_port));
	ioport_outb((divisor >> 8) & 0xff, UART_DIVISOR_H_REG_OF(com_port));

	ioport_outb(lcr & ~SIO_DLAB, UART_LINE_CTRL_REG_OF(com_port));	/* configure communication parameters */
}

extern void
UART_SendCharacter (char c, int com_port)
{
	unsigned int timeout = SIO_TIMEOUT;
	/* wait for the transmitter to become ready */
	while ( !(ioport_inb(UART_LINE_STATUS_REG_OF(com_port)) & 0x20) && timeout-- > 0 );
	/* transmit the character */
	ioport_outb(c, com_port);
}

extern void
UART_SendMessage (const char *msg, int com_port)
{
	for ( int i = 0; msg[i] != '\0'; ++i )
		UART_SendCharacter(msg[i], com_port);
}

extern bool
UART_HasCharacter (int com_port)
{
	unsigned char status = ioport_inb(UART_LINE_STATUS_REG_OF(com_port));
	return (status & 0x1) == 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
