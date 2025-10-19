
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/assertion.c                                                             **
 **  Description: This code contains utility for printing machine-specific information regarding  **
 **               warning and error message of failed assertion statements.                       **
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

#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <architecture/kernel/segments.h>
#include <utilities/function_macros.h>
#include <debug/debug_conditional.h>
#include <string.h>
#include <ctype.h>
#include <context-switch.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef	CONFIG_STACK_TRACE_DUMP_LENGTH
#	define STACK_TRACE_DUMP_LEN	0		/* The whole stack, from current SP until the bottom */
#else
#	define STACK_TRACE_DUMP_LEN	CONFIG_STACK_TRACE_DUMP_LENGTH
#endif /* CONFIG_STACK_TRACE_DUMP_LENGTH */

extern void
__x86_error_assert__ (void)
{
	__arch_x86_machine_execution_context_t machine_ctx;

	__arch_x86_save_machine_execution_context(&machine_ctx);
	__x86_print_machine_context(&machine_ctx, __arch_x86_MACHINE_CTX_PRINT_ALL);
	__x86_print_stack_dump(&machine_ctx, STACK_TRACE_DUMP_LEN);
	__x86_print_function_callstack_backtrace(NULL);
}

extern void
__x86_warning_assert__ (void)
{
	__arch_x86_machine_execution_context_t machine_ctx;

	__arch_x86_save_machine_execution_context(&machine_ctx);
	__x86_print_machine_context(&machine_ctx, __arch_x86_MACHINE_CTX_PRINT_ALL);
	__x86_print_stack_dump(&machine_ctx, STACK_TRACE_DUMP_LEN);
	__x86_print_function_callstack_backtrace(NULL);
}

extern void
__x86_bug_assert__ (void)
{
	__arch_x86_machine_execution_context_t machine_ctx;

	__arch_x86_save_machine_execution_context(&machine_ctx);
	__x86_print_machine_context(&machine_ctx, __arch_x86_MACHINE_CTX_PRINT_ALL);
	__x86_print_stack_dump(&machine_ctx, STACK_TRACE_DUMP_LEN);
	__x86_print_function_callstack_backtrace(NULL);
}

 /* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
