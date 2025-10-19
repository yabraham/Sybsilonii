
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    syscalls/drivers/syscalls_table.c                                               **
 **  Description: Definition of the drivers system calls table.                                   **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/thread.h>
#include <classes/threads/driver_thread_class.h>
#include <syscall.h>
#include <syscall/driver/syscalls.h>
#include <syscall/driver/syscall_handlers.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                             //
 //   _                                                                _      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System calls descriptors definitions (private) ░░░▒▒▓█  |                       //
 //  V                                                                  V     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////

static const __syscall_descriptor_t __syscall_drivercalls_descriptors [] =
{
	[__SYSCALLDRV_GENERIC] = {
		.scd_name			= "generic",
		.scd_fn_code		= __SYSCALLDRV_GENERIC,
		.scd_nr_arguments	= 3,
		.scd_function		= __syscall_driver_Generic_drivercall_handler,
		.scd_fn_validate	= __syscall_driver_Generic_drivercall_validator,
		.scd_fn_sanitize	= __syscall_driver_Generic_drivercall_sanitizer,
		.scd_output_size	= sizeof(long),
	},
	[__SYSCALLDRV_MMAP] = {
		.scd_name			= "mmap",
		.scd_fn_code		= __SYSCALLDRV_MMAP,
		.scd_nr_arguments	= 5,
		.scd_function		= __syscall_driver_mmap_handler,
		.scd_fn_validate	= __syscall_driver_mmap_validator,
		.scd_fn_sanitize	= __syscall_driver_mmap_sanitizer,
		.scd_output_size	= sizeof(long),
	},
	[__SYSCALLDRV_MUNMAP] = {
		.scd_name			= "munmap",
		.scd_fn_code		= __SYSCALLDRV_MUNMAP,
		.scd_nr_arguments	= 2,
		.scd_function		= __syscall_driver_munmap_handler,
		.scd_fn_validate	= __syscall_driver_munmap_validator,
		.scd_fn_sanitize	= __syscall_driver_munmap_sanitizer,
		.scd_output_size	= sizeof(long),
	},
	[__SYSCALLDRV_PUTS] = {
		.scd_name			= "puts",
		.scd_fn_code		= __SYSCALLDRV_PUTS,
		.scd_nr_arguments	= 1,
		.scd_function		= __syscall_driver_puts_handler,
		.scd_fn_validate	= __syscall_driver_puts_validator,
		.scd_fn_sanitize	= __syscall_driver_puts_sanitizer,
		.scd_output_size	= sizeof(long),
	},

};

static const __syscall_table_t __syscall_drivercalls_table__ = {
#ifdef DEBUG
	.sct_name				= "Drivercalls dispatch table",
#endif /* DEBUG */
	.sct_syscalls			= __syscall_drivercalls_descriptors,
	.sct_nr_syscalls		= array_capacity(__syscall_drivercalls_descriptors),
};

const __syscall_table_t *const __syscall_drivercalls_table = &__syscall_drivercalls_table__;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
