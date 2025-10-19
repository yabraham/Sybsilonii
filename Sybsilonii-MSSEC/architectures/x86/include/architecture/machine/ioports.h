
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ioports.h                                                                       **
 **  Description: Definition of the ports available in the x86 I/O address space.                 **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_IOPORTS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_IOPORTS_H__ __FILE__

#include <architecture/machine/machine_registers.h>
#include <architecture/primitives/ioport.h>

#ifdef __ASSEMBLY__
#	define __x86_IOPORT(x)	x
#else /* !__ASSEMBLY__ */
#	define __x86_mk_IOPORT(x)	(__arch_x86_ioport_t) { .port = (x), }
#	define __x86_IOPORT(x)		__x86_mk_IOPORT(x)
#endif /* __ASSEMBLY__ */

#define __arch_mk_IOPORT	__x86_mk_IOPORT
#define __arch_IOPORT		__x86_IOPORT

#define __arch_x86_MAX_IOPORTS		1600
#define __arch_x86_IOPORTS_MAPSIZE	(__arch_x86_MAX_IOPORTS / 8)

/*
 * Direct Memory Access (DMA) i8237
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_DMA_i8237					__x86_IOPORT(0x0000)		/* DMA i8237 */
#define __arch_x86_IO_DMA_CHANNEL_0_ADDR		__x86_IOPORT(0x0000)		/* DMA channel 0 address byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_0_COUNT		__x86_IOPORT(0x0001)		/* DMA channel 0 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_1_ADDR		__x86_IOPORT(0x0002)		/* DMA channel 1 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_1_COUNT		__x86_IOPORT(0x0003)		/* DMA channel 1 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_2_ADDR		__x86_IOPORT(0x0004)		/* DMA channel 2 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_2_COUNT		__x86_IOPORT(0x0005)		/* DMA channel 2 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_3_ADDR		__x86_IOPORT(0x0006)		/* DMA channel 3 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNEL_3_COUNT		__x86_IOPORT(0x0007)		/* DMA channel 3 word count byte 0 followed by byte 1 */
#define __arch_x86_IO_DMA_CHANNELS_STATUS		__x86_IOPORT(0x0008)		/* only for read */
#define __arch_x86_IO_DMA_CHANNELS_COMMAND	__x86_IOPORT(0x0008)		/* only for write */
#define __arch_x86_IO_DMA_WRREQ					__x86_IOPORT(0x0009)		/* DMA Write Request register */
#define __arch_x86_IO_DMA_CHANNELS_MASK		__x86_IOPORT(0x000A)		/* DMA channels mask register */
#define __arch_x86_IO_DMA_CHANNELS_MODE		__x86_IOPORT(0x000B)		/* DMA channels mode register */
#define __arch_x86_IO_DMA_CLRBYTE_PTR_FF		__x86_IOPORT(0x000C)		/* DMA clear byte pointer flip-flop */
#define __arch_x86_IO_DMA_RDTMP_REG				__x86_IOPORT(0x000D)		/* for read - DMA read temporary register */
#define __arch_x86_IO_DMA_MASTER_CLEAR			__x86_IOPORT(0x000D)		/* for write - DMA master clear */
#define __arch_x86_IO_DMA_CLEAR_MASK			__x86_IOPORT(0x000E)		/* DMA clear mask register */
#define __arch_x86_IO_DMA_WRITE_MASK			__x86_IOPORT(0x000F)		/* DMA write mask register */
#define __arch_x86_IO_DMA_CTRLR_i8237			__x86_IOPORT(0x0010)		/* DMA controller i8237 */
#define __arch_x86_IO_PS2_EXTFUNC_REG			__x86_IOPORT(0x0018)		/* for write - PS/2 extended function register */
#define __arch_x86_IO_PS2_EXTFUNC_EXEC			__x86_IOPORT(0x001A)		/* PS/2 extended function register */

/*
 * Programmable Interrupt Controller i8259
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_PIC1_i8259					__x86_IOPORT(0x0020)		/* Programmable Interrupt Controller (PIC) 1 (Master) i8259 */
#define __arch_x86_IO_PIC1_i8259_ICW1			__x86_IOPORT(0x0020)		/* for write - i8259 Initialization Command Word 1 (ICW1) */
#define __arch_x86_IO_PIC1_i8259_ICW234		__x86_IOPORT(0x0021)		/* for write - i8259 Initialization Command Words 2, 3, 4 (ICW2/3/4) */
#define __arch_x86_IO_PIC1_i8259_MASTER_IMR	__x86_IOPORT(0x0021)		/* i8259 master interrupt mask register */

#define __arch_x86_IO_PIC2_i8259					__x86_IOPORT(0x00A0)		/* Programmable Interrupt Controller (PIC) 2 (Slave) i8259 */
#define __arch_x86_IO_PIC2_i8259_ICW1			__x86_IOPORT(0x00A0)		/* for write - i8259 Initialization Command Word 1 (ICW1) */
#define __arch_x86_IO_PIC2_i8259_ICW234		__x86_IOPORT(0x00A1)		/* for write - i8259 Initialization Command Words 2, 3, 4 (ICW2/3/4) */
#define __arch_x86_IO_PIC2_i8259_MASTER_IMR	__x86_IOPORT(0x00A1)		/* i8259 master interrupt mask register */

/*
 * Power Management i82347
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_PM_i82347					__x86_IOPORT(0x0026)		/* Power Management i82347 */
#define __arch_x86_IO_PM_i82347_DPORT_IDX		__x86_IOPORT(0x0026)		/* for write - i82347 data port index */
#define __arch_x86_IO_PM_i82347_PMDATA			__x86_IOPORT(0x0027)		/* i82347 power management data */

/*
 * Timer Programmable Interval Timer (PIT) i8253
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_TIMER_i8253					__x86_IOPORT(0x0040)		/* Programmable Interval Timer (PIT) i8253/4 */
#define __arch_x86_IO_TIMER_i8253_COUNTER_0		__x86_IOPORT(0x0040)		/* i8253 counter 0 */
#define __arch_x86_IO_TIMER_i8253_COUNTER_1		__x86_IOPORT(0x0041)		/* i8253 counter 1 */
#define __arch_x86_IO_TIMER_i8253_COUNTER_2		__x86_IOPORT(0x0042)		/* i8253 counter 2 */
#define __arch_x86_IO_TIMER_i8254_COUNTER_3		__x86_IOPORT(0x0044)		/* i8254 counter 3 */
#define __arch_x86_IO_TIMER_i8253_MODE_012		__x86_IOPORT(0x0043)		/* i8253 mode port, control word register for counters 0-2 */
#define __arch_x86_IO_TIMER_i8254_MODE_3			__x86_IOPORT(0x0047)		/* i8253 mode port, control word register for counter 3 */
#define __arch_x86_IO_TIMER_i8254_TIMER_2			__x86_IOPORT(0x0049)		/* i8254 counter 1 */
#define __arch_x86_IO_TIMER_i8254_EISA_TIMER_2	__x86_IOPORT(0x004A)		/* EISA PIT timer 2 */
#define __arch_x86_IO_TIMER_i8254_EISA_TIMER_3	__x86_IOPORT(0x004B)		/* EISA PIT timer 2 */

/*
 * Real-Time Clock (RTC)
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_CMOS_RTC					__x86_IOPORT(0x0070)		/* Real Time Clock (RTC) */
#define __arch_x86_IO_CMOS_RTC_DATA_PORT		__x86_IOPORT(0x0071)		/* RTC data port */

/*
 * Keyboard Controller i804x
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_KBD_i804x					__x86_IOPORT(0x0060)		/* Keyboard controller i8041/2 */
#define __arch_x86_IO_KBD_i804x_DATA_PORT		__x86_IOPORT(0x0060)		/* i8041/2 data port or keyb input buffer */
#define __arch_x86_IO_KBD_i804x_DATA_OUT		__x86_IOPORT(0x0060)		/* for read - i8041/2 data ouput buffer */
#define __arch_x86_IO_KBD_i804x_PORT_B			__x86_IOPORT(0x0061)		/* for write - i8041/2 port B */
#define __arch_x86_IO_KBD_i804x_PORT_B_CTRL	__x86_IOPORT(0x0061)		/* for read - i8041/2 port B control */
#define __arch_x86_IO_KBD_i804x_STATUS			__x86_IOPORT(0x0064)		/* for read - i8041/2 status */

/*
 * PC Speaker
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_PC_SPEAKER_CTRL			__x86_IOPORT(0x0061)		/* IBM PC Speaker */

/*
 * Programmable Peripheral Interval (PPPI) i8255
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_i8255_PPI					__x86_IOPORT(0x0061)		/* Programmable Peripheral Interface (PPI) i8255 */
#define __arch_x86_IO_i8255_PPI_COMMAND		__x86_IOPORT(0x0063)		/* i8255 command mode */
#define __arch_x86_IO_i8255_PPI_STATUS			__x86_IOPORT(0x0064)		/* i8255 status */

#define __arch_x86_IO_DMA_PAGE_REGISTER		__x86_IOPORT(0x0080)		/* DMA page register */

#define __arch_x86_IO_SYSTEM_CONTROL_PORT_A	__x86_IOPORT(0x0092)		/* System Control Port A */
#define __arch_x86_IO_SYSTEM_CONTROL_PORT_B	__x86_IOPORT(0x0093)		/* System Control Port B */
#define __arch_x86_IO_SYSTEM_CONTROL_PORT_C	__x86_IOPORT(0x0094)		/* System Control Port C */

/*
 * Coprocesssor i8087
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_COPROC						__x86_IOPORT(0x00F0)		/* Disk Controller */
#define __arch_x86_IO_COPROC_CLEAR				__x86_IOPORT(0x00F0)		/* Disk Controller */
#define __arch_x86_IO_COPROC_RESET				__x86_IOPORT(0x00F1)		/* Disk Controller control port*/
#define __arch_x86_IO_COPROC_OPCOD_TRAN0		__x86_IOPORT(0x00F8)		/* Disk Controller status port */
#define __arch_x86_IO_COPROC_OPCOD_TRAN1		__x86_IOPORT(0x00FA)		/* Disk Controller status port */
#define __arch_x86_IO_COPROC_OPCOD_TRAN2		__x86_IOPORT(0x00FC)		/* Disk Controller status port */

/*
 * Power Management
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_PM							__x86_IOPORT(0x0178)
#define __arch_x86_IO_PM_INDEX					__x86_IOPORT(0x0178)		/* for write - data port index selection */
#define __arch_x86_IO_PM_DATA						__x86_IOPORT(0x0179)		/* Power management data */

/*
 * PC Disk Controller
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_DISK_CTRLR					__x86_IOPORT(0x00F0)		/* Disk Controller */
#define __arch_x86_IO_DISK_CTRLR_CONTROL		__x86_IOPORT(0x00F0)		/* Disk Controller control port*/
#define __arch_x86_IO_DISK_CTRLR_STATUS		__x86_IOPORT(0x00F0)		/* Disk Controller status port */
#define __arch_x86_IO_DISK_CTRLR_DATA			__x86_IOPORT(0x00F0)		/* Disk Controller data port */

/*
 * Fixed Disk Controller (HDC)
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_HDC_1						__x86_IOPORT(0x01F0)		/* Fixed Disk Controller (HDC) 1 */
#define __arch_x86_IO_HDC_1_STATUS				__x86_IOPORT(0x01F7)		/* for read - HDC1 status register */
#define __arch_x86_IO_HDC_1_COMMAND				__x86_IOPORT(0x01F7)		/* for write - HDC1 command register */
#define __arch_x86_IO_HDC_1_ERROR				__x86_IOPORT(0x01F1)		/* HDC1 error register */
#define __arch_x86_IO_HDC_1_SECTOR_COUNT		__x86_IOPORT(0x01F2)		/* HDC1 sector count */
#define __arch_x86_IO_HDC_1_SECTOR_NUMBER		__x86_IOPORT(0x01F3)		/* HDC1 sector number */
#define __arch_x86_IO_HDC_1_CYLINDER_LOW		__x86_IOPORT(0x01F4)		/* HDC1 cylinder low */
#define __arch_x86_IO_HDC_1_CYLINDER_HIGH		__x86_IOPORT(0x01F5)		/* HDC1 cylinder high */
#define __arch_x86_IO_HDC_1_DRIVE_HEAD			__x86_IOPORT(0x01F6)		/* HDC1 drive/head */

/*
 * General Purpose Interface Bus (GPIB) - IEEE 488
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_GPIB_1	__x86_IOPORT(0x02E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 1 */
#define __arch_x86_IO_GPIB_2	__x86_IOPORT(0x42E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 2 */
#define __arch_x86_IO_GPIB_3	__x86_IOPORT(0x62E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 3 */
#define __arch_x86_IO_GPIB_4	__x86_IOPORT(0x82E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 4 */
#define __arch_x86_IO_GPIB_5	__x86_IOPORT(0xA2E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 5 */
#define __arch_x86_IO_GPIB_6	__x86_IOPORT(0xC2E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 6 */
#define __arch_x86_IO_GPIB_7	__x86_IOPORT(0xE2E0)		/* General Purpose Interface Bus (GPIB) - IEEE 488 adapter 7 */

/*
 * Parallel Printer Ports
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_LPT1					__x86_IOPORT(0x0378)		/* Parallel Port 1 */
#define __arch_x86_IO_LPT1_DATA			__x86_IOPORT(0x0378)		/* for write - Parallel port 1 data */
#define __arch_x86_IO_LPT1_STATUS		__x86_IOPORT(0x0379)		/* Parallel port 1 status */
#define __arch_x86_IO_LPT1_CONTROL		__x86_IOPORT(0x037A)		/* Parallel port 1 control */

#define __arch_x86_IO_LPT2					__x86_IOPORT(0x0278)		/* Parallel Port 1 */
#define __arch_x86_IO_LPT2_DATA			__x86_IOPORT(0x0278)		/* for write - Parallel port 1 data */
#define __arch_x86_IO_LPT2_STATUS		__x86_IOPORT(0x0279)		/* Parallel port 1 status */
#define __arch_x86_IO_LPT2_CONTROL		__x86_IOPORT(0x027A)		/* Parallel port 1 control */

#define __arch_x86_IO_LPT3					__x86_IOPORT(0x03BC)		/* Parallel Port 1 */
#define __arch_x86_IO_LPT3_DATA			__x86_IOPORT(0x03BC)		/* for write - Parallel port 1 data */
#define __arch_x86_IO_LPT3_STATUS		__x86_IOPORT(0x03BD)		/* Parallel port 1 status */
#define __arch_x86_IO_LPT3_CONTROL		__x86_IOPORT(0x03BE)		/* Parallel port 1 control */

/*
 * Serial Ports (COMx)
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_COM1							__x86_IOPORT(0x03F8)		/* Serial port COM1 */
#define __arch_x86_IO_COM1_TXDATA				__x86_IOPORT(0x03F8)		/* Serial port COM1 - Transmit data */
#define __arch_x86_IO_COM1_DLAB					__x86_IOPORT(0x03F9)		/* Serial port COM1 - Divisor Latch */
#define __arch_x86_IO_COM1_FCR					__x86_IOPORT(0x03FA)		/* Serial port COM1 - FIFO Control Register*/
#define __arch_x86_IO_COM1_LINE_CTRL			__x86_IOPORT(0x03FB)		/* Serial port COM1 - Line Control */
#define __arch_x86_IO_COM1_MODEM_CTRL			__x86_IOPORT(0x03FC)		/* Serial port COM1 - MODEM Control */
#define __arch_x86_IO_COM1_LINE_STATUS			__x86_IOPORT(0x03FD)		/* Serial port COM1 - Line Status */
#define __arch_x86_IO_COM1_MODEM_STATUS		__x86_IOPORT(0x03FF)		/* Serial port COM1 - MODM Status */

#define __arch_x86_IO_COM2							__x86_IOPORT(0x02F8)		/* Serial port COM2 */
#define __arch_x86_IO_COM2_TXDATA				__x86_IOPORT(0x02F8)		/* Serial port COM2 - Transmit data */
#define __arch_x86_IO_COM2_DLAB					__x86_IOPORT(0x02F9)		/* Serial port COM2 - Divisor Latch */
#define __arch_x86_IO_COM2_FCR					__x86_IOPORT(0x02FA)		/* Serial port COM2 - FIFO Control Register*/
#define __arch_x86_IO_COM2_LINE_CTRL			__x86_IOPORT(0x02FB)		/* Serial port COM2 - Line Control */
#define __arch_x86_IO_COM2_MODEM_CTRL			__x86_IOPORT(0x02FC)		/* Serial port COM2 - MODEM Control */
#define __arch_x86_IO_COM2_LINE_STATUS			__x86_IOPORT(0x02FD)		/* Serial port COM2 - Line Status */
#define __arch_x86_IO_COM2_MODEM_STATUS		__x86_IOPORT(0x02FF)		/* Serial port COM2 - MODM Status */

#define __arch_x86_IO_COM3							__x86_IOPORT(0x03E8)		/* Serial port COM3 */
#define __arch_x86_IO_COM3_TXDATA				__x86_IOPORT(0x03E8)		/* Serial port COM3 - Transmit data */
#define __arch_x86_IO_COM3_DLAB					__x86_IOPORT(0x03E9)		/* Serial port COM3 - Divisor Latch */
#define __arch_x86_IO_COM3_FCR					__x86_IOPORT(0x03EA)		/* Serial port COM3 - FIFO Control Register*/
#define __arch_x86_IO_COM3_LINE_CTRL			__x86_IOPORT(0x03EB)		/* Serial port COM3 - Line Control */
#define __arch_x86_IO_COM3_MODEM_CTRL			__x86_IOPORT(0x03EC)		/* Serial port COM3 - MODEM Control */
#define __arch_x86_IO_COM3_LINE_STATUS			__x86_IOPORT(0x03ED)		/* Serial port COM3 - Line Status */
#define __arch_x86_IO_COM3_MODEM_STATUS		__x86_IOPORT(0x03EF)		/* Serial port COM3 - MODM Status */

#define __arch_x86_IO_COM4							__x86_IOPORT(0x02E8)		/* Serial port COM4 */
#define __arch_x86_IO_COM4_TXDATA				__x86_IOPORT(0x02E8)		/* Serial port COM4 - Transmit data */
#define __arch_x86_IO_COM4_DLAB					__x86_IOPORT(0x02E9)		/* Serial port COM4 - Divisor Latch */
#define __arch_x86_IO_COM4_FCR					__x86_IOPORT(0x02EA)		/* Serial port COM4 - FIFO Control Register*/
#define __arch_x86_IO_COM4_LINE_CTRL			__x86_IOPORT(0x02EB)		/* Serial port COM4 - Line Control */
#define __arch_x86_IO_COM4_MODEM_CTRL			__x86_IOPORT(0x02EC)		/* Serial port COM4 - MODEM Control */
#define __arch_x86_IO_COM4_LINE_STATUS			__x86_IOPORT(0x02ED)		/* Serial port COM4 - Line Status */
#define __arch_x86_IO_COM4_MODEM_STATUS		__x86_IOPORT(0x02EF)		/* Serial port COM4 - MODM Status */

/*
 * PC Network
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_IO_NET1	__x86_IOPORT(0x0620)		/* PC Network adapter 1 */
#define __arch_x86_IO_NET2	__x86_IOPORT(0x0628)		/* PC Network adapter 2 */

#if __arch_x86_MAX_IOPORTS < 0x0628
#	error Please increate __arch_x86_MAX_IOPORTS.
#endif /* __arch_x86_NR_IOPORTS */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_IOPORTS_H__ */
