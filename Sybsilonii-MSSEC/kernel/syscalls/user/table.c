
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    syscalls/userland/syscalls_table.c                                              **
 **  Description: Definition of the native system calls table and their implementing functions.   **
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
#include <classes/threads/userland_thread_class.h>
#include <syscall.h>
#include <syscall/user/syscalls.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                             //
 //   _                                                                _      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System calls descriptors definitions (private) ░░░▒▒▓█  |                       //
 //  V                                                                  V     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////

static const __syscall_descriptor_t __syscall_user_syscalls_descriptors [] =
{
	[0] = {
		.scd_name			= "Generic",
		.scd_fn_code		= 0,
		.scd_nr_arguments	= 3,
		.scd_function		= __syscall_user_Generic_syscall_handler,
		.scd_fn_validate	= __syscall_user_Generic_syscall_validator,
		.scd_fn_sanitize	= __syscall_user_Generic_syscall_sanitizer,
		.scd_output_size	= sizeof(long),
	},
	[1] = {
		.scd_name			= "Read",
		.scd_fn_code		= 1,
		.scd_nr_arguments	= 3,
		.scd_function		= __syscall_user_Read_handler,
		.scd_fn_validate	= __syscall_user_Read_validator,
		.scd_fn_sanitize	= __syscall_user_Read_sanitizer,
		.scd_output_size	= sizeof(long),
	},
	[2] = {
		.scd_name			= "Write",
		.scd_fn_code		= 2,
		.scd_nr_arguments	= 3,
		.scd_function		= __syscall_user_Write_handler,
		.scd_fn_validate	= __syscall_user_Write_validator,
		.scd_fn_sanitize	= __syscall_user_Write_sanitizer,
		.scd_output_size	= sizeof(long),
	},
};

static const __syscall_table_t __syscall_user_syscalls_table__ = {
	.sct_name		  = "Userspace System Calls Table",
	.sct_syscalls	  = __syscall_user_syscalls_descriptors,
	.sct_nr_syscalls = array_capacity(__syscall_user_syscalls_descriptors),
};

const __syscall_table_t *const __syscall_user_syscalls_table = &__syscall_user_syscalls_table__;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
