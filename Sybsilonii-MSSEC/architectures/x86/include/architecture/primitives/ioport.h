
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ioport.h                                                                        **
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
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 -     notice, this list of conditions and the following disclaimer.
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_IOPORT_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_IOPORT_H__ __FILE__

#if !defined __ASSEMBLY__
#	include <classes/address_domain.h>
#endif /* !__ASSEMBLY__ */
#include <assembly/function_linkage.h>

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __arch_x86_ioport {
	unsigned short port;
} __arch_x86_ioport_t;

typedef __arch_x86_ioport_t __arch_ioport_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_read_io_port_byte / _ word / _doubleword
 * Description   : Read a byte / word / double word from an I/O port.
 * ----------------------------------------------------------------------------------------------------------
 * Note          : This instruction is only useful for accessing I/O ports located in the processor's I/O
 *                 address space. See Chapter 18, "Input/Output," in the Intel(R) 64 and IA-32 Architectures
 *                 Software Developer's Manual, Volume 1, for more information on accessing I/O ports in
 *                 the I/O address space.
 ************************************************************************************************************/

extern asmlinkage leafcall unsigned char __arch_x86_read_io_port_byte (__arch_x86_ioport_t port) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned short __arch_x86_read_io_port_word (__arch_x86_ioport_t port) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned long __arch_x86_read_io_port_doubleword (__arch_x86_ioport_t port) __asmlinkage __leafcall;

#define __x86_ioport_inb __arch_x86_read_io_port_byte
#define __x86_ioport_inw __arch_x86_read_io_port_word
#define __x86_ioport_inl __arch_x86_read_io_port_doubleword

#define __arch_read_io_port_byte __arch_x86_read_io_port_byte
#define __arch_read_io_port_word __arch_x86_read_io_port_word
#define __arch_read_io_port_long __arch_x86_read_io_port_doubleword

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_write_io_port_byte / _ word / _doubleword
 * Description   : Write a byte / word / double word to an I/O port.
 * ----------------------------------------------------------------------------------------------------------
 * Note          : This instruction is only useful for accessing I/O ports located in the processor's I/O
 *                 address space. See Chapter 18, "Input/Output," in the Intel(R) 64 and IA-32 Architectures
 *                 Software Developer's Manual, Volume 1, for more information on accessing I/O ports in
 *                 the I/O address space.
 ************************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_write_io_port_byte (__arch_x86_ioport_t port, unsigned char data) __asmlinkage __leafcall;
extern asmlinkage leafcall void __arch_x86_write_io_port_word (__arch_x86_ioport_t port, unsigned short data) __asmlinkage __leafcall;
extern asmlinkage leafcall void __arch_x86_write_io_port_doubleword (__arch_x86_ioport_t port, unsigned long data) __asmlinkage __leafcall;

#define __x86_ioport_outb	__arch_x86_write_io_port_byte
#define __x86_ioport_outw	__arch_x86_write_io_port_word
#define __x86_ioport_outl	__arch_x86_write_io_port_doubleword

#define __arch_write_io_port_byte __arch_x86_write_io_port_byte
#define __arch_write_io_port_word __arch_x86_write_io_port_word
#define __arch_write_io_port_long __arch_x86_write_io_port_doubleword

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_read_io_port_string_byte / _ word / _doubleword
 * Description   : Read a string of bytes / words / double words from an I/O port.
 * ----------------------------------------------------------------------------------------------------------
 * Note          : This instruction is only useful for accessing I/O ports located in the processor's I/O
 *                 address space. See Chapter 18, "Input/Output," in the Intel(R) 64 and IA-32 Architectures
 *                 Software Developer's Manual, Volume 1, for more information on accessing I/O ports in
 *                 the I/O address space.
 ************************************************************************************************************/

extern asmlinkage leafcall unsigned char*
	__arch_x86_read_io_port_string_byte (__arch_x86_ioport_t port, void* addr, size_t len) __asmlinkage __leafcall;

extern asmlinkage leafcall unsigned short*
	__arch_x86_read_io_port_string_word (__arch_x86_ioport_t port, void* addr, size_t len) __asmlinkage __leafcall;

extern asmlinkage leafcall unsigned long*
	__arch_x86_read_io_port_string_doubleword (__arch_x86_ioport_t port, void* addr, size_t len) __asmlinkage __leafcall;

#define __x86_ioport_insb	__arch_x86_read_io_port_string_byte
#define __x86_ioport_insw	__arch_x86_read_io_port_string_word
#define __x86_ioport_insl	__arch_x86_read_io_port_string_doubleword

#define __arch_read_io_port_string_byte __arch_x86_read_io_port_string_byte
#define __arch_read_io_port_string_word __arch_x86_read_io_port_string_word
#define __arch_read_io_port_string_long __arch_x86_read_io_port_string_doubleword

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_write_io_port_string_byte / _ word / _doubleword
 * Description   : Write a string of bytes / words / double words to an I/O port.
 * ----------------------------------------------------------------------------------------------------------
 * Note:           This instruction is only useful for accessing I/O ports located in the processor's I/O
 *                 address space. See Chapter 18, "Input/Output," in the Intel(R) 64 and IA-32 Architectures
 *                 Software Developer's Manual, Volume 1, for more information on accessing I/O ports in
 *                 the I/O address space.
 ************************************************************************************************************/

extern asmlinkage leafcall void
	__arch_x86_write_io_port_string_byte (__arch_x86_ioport_t port, const void* addr, size_t len) __asmlinkage __leafcall;

extern asmlinkage leafcall void
	__arch_x86_write_io_port_string_word (__arch_x86_ioport_t port, const void* addr, size_t len) __asmlinkage __leafcall;

extern asmlinkage leafcall void
	__arch_x86_write_io_port_string_doubleword (__arch_x86_ioport_t port, const void* addr, size_t len) __asmlinkage __leafcall;

#define __x86_ioport_outsb	__arch_x86_write_io_port_string_byte
#define __x86_ioport_outsw	__arch_x86_write_io_port_string_word
#define __x86_ioport_outsl	__arch_x86_write_io_port_string_doubleword

#define __arch_write_io_port_string_byte __arch_x86_write_io_port_string_byte
#define __arch_write_io_port_string_word __arch_x86_write_io_port_string_word
#define __arch_write_io_port_string_long __arch_x86_write_io_port_string_doubleword

extern asmlinkage leafcall void __arch_x86_io_port_wait (void) __asmlinkage __leafcall;
#define  __arch_io_port_wait __arch_x86_io_port_wait

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_IOPORT_H__ */
