
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architectures/x86/hal/ioioport.S                                                **
 **  Description: x86 machine instructions for I/O port operations.                               **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/primitives/ioport.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________
 * IN copies the value from the I/O port specified with the second operand (source operand) to the
 * destination operand (first operand). The source operand can be a byte-immediate or the DX register;
 * the destination operand can be register AL, AX, or EAX, depending on the size of the port being
 * accessed (8, 16, or 32 bits, respectively). Using the DX register as a source operand allows I/O
 * port addresses from 0 to 65,535 to be accessed; using a byte immediate allows I/O port addresses 0
 * to 255 to be accessed.

/*
 * extern unsigned char __arch_x86_read_io_port_byte (__arch_x86_ioport_t port);
 */
	.globl __arch_x86_read_io_port_byte
	.type	__arch_x86_read_io_port_byte, @function
__arch_x86_read_io_port_byte:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 */
	mov	%reg_di, %reg_dx
	xor	%reg_ax, %reg_ax
	inb	%dx, %al
	ret
	.size __arch_x86_read_io_port_byte, . - __arch_x86_read_io_port_byte

/*
 * extern unsigned short __arch_x86_read_io_port_word (__arch_x86_ioport_t port);
 */
	.globl __arch_x86_read_io_port_word
	.type	__arch_x86_read_io_port_word, @function
__arch_x86_read_io_port_word:
	mov	%reg_di, %reg_dx
	xor	%reg_ax, %reg_ax
	inw	%dx, %ax
	ret
	.size __arch_x86_read_io_port_word, . - __arch_x86_read_io_port_word

/*
 * extern unsigned long __arch_x86_read_io_port_doubleword (__arch_x86_ioport_t port);
 */
	.globl __arch_x86_read_io_port_doubleword
	.type	__arch_x86_read_io_port_doubleword, @function
__arch_x86_read_io_port_doubleword:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 */
	mov	%reg_di, %reg_dx
	xor	%reg_ax, %reg_ax
	inl	%dx, %eax
	ret
	.size __arch_x86_read_io_port_doubleword, . - __arch_x86_read_io_port_doubleword

/* _____________________________________________________________________________________________________
 * OUT copies the value from the second operand (source operand) to the I/O port specified with the
 * destination operand (first operand). The source operand can be register AL, AX, or EAX, depending on
 * the size of the port being accessed (8, 16, or 32 bits, respectively); the destination operand can be
 * a byte-immediate or the DX register. Using a byte immediate allows I/O port addresses 0 to 255 to be
 * accessed; using the DX register as a source operand allows I/O ports from 0 to 65,535 to be accessed.

/*
 * extern void __arch_x86_write_io_port_byte (__arch_x86_ioport_t port, unsigned short data);
 */
	.globl __arch_x86_write_io_port_byte
	.type	__arch_x86_write_io_port_byte, @function
__arch_x86_write_io_port_byte:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 *  @reg_si = @addr: the data byte to write to the specified I/O port.
 */
	mov	%reg_di, %reg_dx
	mov	%reg_si, %reg_ax
	outb	%al, %dx
	ret
	.size __arch_x86_write_io_port_byte, . - __arch_x86_write_io_port_byte

/*
 * extern void __arch_x86_write_io_port_word (__arch_x86_ioport_t port, unsigned short data);
 */
	.globl __arch_x86_write_io_port_word
	.type	__arch_x86_write_io_port_word, @function
__arch_x86_write_io_port_word:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 *  @reg_si = @addr: the data word to write to the specified I/O port.
 */
	mov	%reg_di, %reg_dx
	mov	%reg_si, %reg_ax
	outw	%ax, %dx
	ret
	.size __arch_x86_write_io_port_word, . - __arch_x86_write_io_port_word

/*
 * extern void __arch_x86_write_io_port_word (__arch_x86_ioport_t port, unsigned short data);
 */
	.globl __arch_x86_write_io_port_doubleword
	.type	__arch_x86_write_io_port_doubleword, @function
__arch_x86_write_io_port_doubleword:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 *  @reg_si = @addr: the data double-word to write to the specified I/O port.
 */
	mov	%reg_di, %reg_dx
	mov	%reg_si, %reg_ax
	outl	%eax, %dx
	ret
	.size __arch_x86_write_io_port_doubleword, . - __arch_x86_write_io_port_doubleword

/* _________________________________________________________________________________________________
 * INS copies the data from the I/O port specified with the source operand (second operand) to
 * the destination operand (first operand). The source operand is an I/O port address (from 0
 * to 65,535) that is read from the DX register. The destination operand is a memory location,
 * the address of which is read from either the ES:DI, ES:EDI or the RDI registers (depending
 * on the address-size attribute of the instruction, 16, 32 or 64, respectively). (The ES segment
 * cannot be overridden with a segment override prefix.) The size of the I/O port being accessed
 * (that is, the size of the source and destination operands) is determined by the opcode for an
 * 8-bit I/O port or by the operand-size attribute of the instruction for a 16- or 32-bit I/O port.
 *
 * The INS, INSB, INSW, and INSD instructions can be preceded by the REP prefix for block input of ECX
 * bytes, words, or doublewords.
 */

/*
 * extern unsigned char* __arch_x86_read_io_port_string_byte (__arch_x86_ioport_t port, void* addr, size_t len);
 */
	.globl __arch_x86_read_io_port_string_byte
	.type	__arch_x86_read_io_port_string_byte, @function
__arch_x86_read_io_port_string_byte:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to read from [0..65,535].
 *  @reg_si = @addr: the memory address to copy the string into.
 *  @reg_dx = @len : the length of the string to read.
 */
	mov	%reg_dx, %reg_cx
	mov	%reg_di, %reg_dx
	mov	%reg_si, %reg_di
	rep insb %dx, (%reg_di)
	mov	%reg_di, %reg_ax
	ret
	.size __arch_x86_read_io_port_string_byte, . - __arch_x86_read_io_port_string_byte

/*
 * extern unsigned char* __arch_x86_read_io_port_string_word (__arch_x86_ioport_t port, void* addr, size_t len);
 */
	.globl __arch_x86_read_io_port_string_word
	.type	__arch_x86_read_io_port_string_word, @function
__arch_x86_read_io_port_string_word:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to read from [0..65,535].
 *  @reg_si = @addr: the memory address to copy the string into.
 *  @reg_dx = @len : the length of the string to read.
 */
	mov	%reg_dx, %reg_cx
	mov	%reg_di, %reg_dx
	mov	%reg_si, %reg_di
	rep insw %dx, (%reg_di)
	mov	%reg_di, %reg_ax
	ret
	.size __arch_x86_read_io_port_string_word, . - __arch_x86_read_io_port_string_word

/*
 * extern unsigned char* __arch_x86_read_io_port_string_doubleword (__arch_x86_ioport_t port, void* addr, size_t len);
 */
	.globl __arch_x86_read_io_port_string_doubleword
	.type	__arch_x86_read_io_port_string_doubleword, @function
__arch_x86_read_io_port_string_doubleword:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to read from [0..65,535].
 *  @reg_si = @addr: the memory address to copy the string into.
 *  @reg_dx = @len : the length of the string to read.
 */
	mov	%reg_dx, %reg_cx
	mov	%reg_di, %reg_dx
	mov	%reg_si, %reg_di
	rep insl %dx, (%reg_di)
	mov	%reg_di, %reg_ax
	ret
	.size __arch_x86_read_io_port_string_doubleword, . - __arch_x86_read_io_port_string_doubleword

/* _________________________________________________________________________________________________
 * OUTS copies data from the source operand (second operand) to the I/O port specified with the
 * destination operand (first operand). The source operand is a memory location, the address of
 * which is read from either the DS:SI, DS:ESI or the RSI registers (depending on the address-size
 * attribute of the instruction, 16, 32 or 64, respectively). (The DS segment may be overridden with
 * a segment override prefix.) The destination operand is an I/O port address (from 0 to 65,535) that
 * is read from the DX register. The size of the I/O port being accessed (that is, the size of the
 * source and destination operands) is determined by the opcode for an 8-bit I/O port or by the
 * operand-size attribute of the instruction for a 16- or 32-bit I/O port.
 *
 * The OUTS, OUTSB, OUTSW, and OUTSD instructions can be preceded by the REP prefix for block input of ECX
 * bytes, words, or doublewords
 */

/*
 * extern void __arch_x86_write_io_port_string_byte (__arch_x86_ioport_t port, const void* addr, size_t len);
 */
	.globl __arch_x86_write_io_port_string_byte
	.type	__arch_x86_write_io_port_string_byte, @function
__arch_x86_write_io_port_string_byte:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 *  @reg_si = @addr: the memory address to copy the string from.
 *  @reg_dx = @len : the length of the string to write.
 */
	mov	%reg_dx, %reg_cx
	mov	%reg_di, %reg_dx
	rep outsb (%reg_si), %dx
	ret
	.size __arch_x86_write_io_port_string_byte, . - __arch_x86_write_io_port_string_byte

/*
 * extern void __arch_x86_write_io_port_string_word (__arch_x86_ioport_t port, const void* addr, size_t len);
 */
	.globl __arch_x86_write_io_port_string_word
	.type	__arch_x86_write_io_port_string_word, @function
__arch_x86_write_io_port_string_word:
/*
 * Parameters:
 *  @reg_di = @port: the I/O port to write to [0..65,535].
 *  @reg_si = @addr: the memory address to copy the string from.
 *  @reg_dx = @len : the length of the string to write.
 */
	mov	%reg_dx, %reg_cx
	mov	%reg_di, %reg_dx
	rep outsw (%reg_si), %dx
	ret
	.size __arch_x86_write_io_port_string_word, . - __arch_x86_write_io_port_string_word

/*
 * extern void __arch_x86_write_io_port_string_doubleword (__arch_x86_ioport_t port, const void* addr, size_t len);
 */
	.globl __arch_x86_write_io_port_string_doubleword
	.type	__arch_x86_write_io_port_string_doubleword, @function
__arch_x86_write_io_port_string_doubleword:
/*
 * Parameters:
 *  @reg_di = @len : the length of the string to write.
 *  @reg_si = @port: the I/O port to write to [0..65,535].
 *  @reg_dx = @addr: the memory address to copy the string from.
 */
	mov	%reg_dx, %reg_cx
	mov	%reg_di, %reg_dx
	rep outsl (%reg_si), %dx
	ret
	.size __arch_x86_write_io_port_string_doubleword, . - __arch_x86_write_io_port_string_doubleword

/*
 * extern void __arch_x86_io_port_wait (void);
 */
	.globl __arch_x86_io_port_wait
	.type __arch_x86_io_port_wait, @function
__arch_x86_io_port_wait:
	inb $0x80, %al
	ret
	.size __arch_x86_io_port_wait, . - __arch_x86_io_port_wait

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
