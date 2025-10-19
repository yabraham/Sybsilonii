
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    syscalls/drivers/syscalls_handlers.h                                            **
 **  Description: Native system calls API.                                                        **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

#if !defined ( __SYBSILONII_SYSCALL_DRIVERS_HANDLERS_H__ )
#define __SYBSILONII_SYSCALL_DRIVERS_HANDLERS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <syscall/syscall_descriptor.h>
#include <memory_allocator.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <syslogger.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                              _            ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System call implementing function prototypes ░░░▒▒▓█  |                             //
 //  V                                                                V           ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __syscalls_table_driver_Generic_drivercall_arguments {
	size_t		sc_read_size;		/* The number of bytes to read into @sc_read_buffer buffer. */
	void		*	sc_read_buffer;	/* The location in read-write memory of the buffer to be written. */
} __syscalls_table_driver_Generic_drivercall_arguments_t;

extern status_t __syscall_driver_Generic_drivercall_handler (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);
extern status_t __syscall_driver_Generic_drivercall_validator (const __syscall_descriptor_t* syscall, const thread_t* thread, const void* ctx, const void* arguments);
extern status_t __syscall_driver_Generic_drivercall_sanitizer (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);

typedef struct __syscalls_table_driver_mmap_arguments {
	void		*	sc_address;		/* The beginning of the physical address to map into the driver's address space. */
	size_t		sc_length;		/* The number of bytes to map into the driver's address space. */
} __syscalls_table_driver_mmap_arguments_t;

extern status_t __syscall_driver_mmap_handler (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);
extern status_t __syscall_driver_mmap_validator (const __syscall_descriptor_t* syscall, const thread_t* thread, const void* ctx, const void* arguments);
extern status_t __syscall_driver_mmap_sanitizer (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);

typedef struct __syscalls_table_driver_munmap_arguments {
	void		*	sc_address;		/* The beginning of the physical address to unmap from the driver's address space. */
	size_t		sc_length;		/* The number of bytes to unmap from the driver's address space. */
} __syscalls_table_driver_munmap_arguments_t;

extern status_t __syscall_driver_munmap_handler (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);
extern status_t __syscall_driver_munmap_validator (const __syscall_descriptor_t* syscall, const thread_t* thread, const void* ctx, const void* arguments);
extern status_t __syscall_driver_munmap_sanitizer (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);

typedef struct __syscalls_table_driver_puts_arguments {
	const char	*	sc_string;		/* The string pointer. */
} __syscalls_table_driver_puts_arguments_t;

extern status_t __syscall_driver_puts_handler (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);
extern status_t __syscall_driver_puts_validator (const __syscall_descriptor_t* syscall, const thread_t* thread, const void* ctx, const void* arguments);
extern status_t __syscall_driver_puts_sanitizer (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSCALL_DRIVERS_HANDLERS_H__ */
