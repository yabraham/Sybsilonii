
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: ioports.h                                                                          **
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

#if !defined ( __SYBSILONII_MACHINE_IOPORTS_H__ )
#define __SYBSILONII_MACHINE_IOPORTS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/machine.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __read_io_port_byte / _ word / _long
 * Description   : Read a byte / word / long from an I/O port in CPU's I/O address space.
 ********************************************************************************************************/

static inline unsigned char __read_io_port_byte (__arch_ioport_t port) { return __arch_read_io_port_byte(port); }
static inline unsigned short __read_io_port_word (__arch_ioport_t port) { return __arch_read_io_port_word(port); }
static inline unsigned long __read_io_port_long (__arch_ioport_t port) { return __arch_read_io_port_long(port); }

#define ioport_inb __read_io_port_byte
#define ioport_inw __read_io_port_word
#define ioport_inl __read_io_port_long

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __write_io_port_byte / _ word / _long
 * Description   : Write a byte / word / long to an I/O port in the CPU's I/O address space.
 ********************************************************************************************************/

static inline void __write_io_port_byte (__arch_ioport_t port, unsigned char data) { __arch_write_io_port_byte(port, data); }
static inline void __write_io_port_word (__arch_ioport_t port, unsigned short data) { __arch_write_io_port_word(port, data); }
static inline void __write_io_port_long (__arch_ioport_t port, unsigned long data) { __arch_write_io_port_long(port, data); }

#define ioport_outb	__write_io_port_byte
#define ioport_outw	__write_io_port_word
#define ioport_outl	__write_io_port_long

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function name : __read_io_port_string_byte / _ word / _long
 * Description   : Read a string of bytes / words / longs from an I/O port in the CPU's I/O address space.
 **********************************************************************************************************/

static inline unsigned char* __read_io_port_string_byte (__arch_ioport_t port, void* addr, size_t len)
	{ return __arch_read_io_port_string_byte(port, addr, len); }
static inline unsigned short* __read_io_port_string_word (__arch_ioport_t port, void* addr, size_t len)
	{ return __arch_read_io_port_string_word(port, addr, len); }
static inline unsigned long* __read_io_port_string_long (__arch_ioport_t port, void* addr, size_t len)
	{ return __arch_read_io_port_string_long(port, addr, len); }

#define ioport_insb	__read_io_port_string_byte
#define ioport_insw	__read_io_port_string_word
#define ioport_insl	__read_io_port_string_long

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function name : __write_io_port_string_byte / _ word / _long
 * Description   : Write a string of bytes / words / longs to an I/O port in the CPU's I/O address space.
 **********************************************************************************************************/

static inline void __write_io_port_string_byte (__arch_ioport_t port, const void* addr, size_t len)
	{ __arch_write_io_port_string_byte(port, addr, len); }
static inline void __write_io_port_string_word (__arch_ioport_t port, const void* addr, size_t len)
	{ __arch_write_io_port_string_word(port, addr, len); }
static inline void __write_io_port_string_long (__arch_ioport_t port, const void* addr, size_t len)
	{ __arch_write_io_port_string_long(port, addr, len); }

#define ioport_outsb	__write_io_port_string_byte
#define ioport_outsw	__write_io_port_string_word
#define ioport_outsl	__write_io_port_string_long

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MACHINE_IOPORTS_H__ */
