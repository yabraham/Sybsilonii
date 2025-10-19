
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    debugging/stacktrace.c                                                          **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
 ** _____________________________________________________________________________________________ **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <status.h>
#include <debugging/stacktrace.h>
#ifdef CONFIG_KERNEL_DEBUGGING_DWARF
#	include <debugging/dwarf.h>
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
#	include <debugging/eh_frame.h>
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */
#include <ksymbols.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <system/configuration.h>
#include <system.h>
#include <thread.h>
#include <assertion.h>
#include <printf.h>
#include <console.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

static eh_frame_cfi_register_entry_t	dwarf_regs_rules[66];
static eh_frame_cfi_register_entry_t	dwarf_regs_initial_state[array_capacity(dwarf_regs_rules)];
static eh_frame_cfi_register_entry_t	dwarf_regs_saved_state[array_capacity(dwarf_regs_rules)];

eh_frame_cfi_registers_table_t _stackunwind_dwarf_regstable = {
	.rt_registers_rules	= dwarf_regs_rules,
	.rt_initial_state		= dwarf_regs_initial_state,
	.rt_regs_saved_state	= dwarf_regs_saved_state,
	.rt_capacity			= array_capacity(dwarf_regs_rules),
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : FUNCTION_NAME
 * Description   : DESCRIPTION OF FUNCTION_NAME AND ITS PURPOSE
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCIPTION OF OUTPUT
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ADD YOUR NOTES HERE
 *******************************************************************************************************/

extern void
satckframe_unwind_single (stackframe_unwind_context_t* frame_unw_context)
{
	debug_printf_function_trace("frame_unw_context=%p", frame_unw_context);
	function_precondition ( frame_unw_context != NULL );
}

extern void
__sys_print_thread_stacktrace (const thread_t *const thread)
{
	debug_printf_function_trace("thread=%p", thread);

	function_precondition ( (thread != NULL && thread_get_program_counter(thread) != NULL) || thread == NULL );
	function_precondition ( (thread != NULL && thread_get_stackpointer(thread) != NULL) || thread == NULL );
	function_precondition ( (thread != NULL && thread_get_stackframe(thread) != NULL) || thread == NULL );

	const cpu_t* current_cpu;

	virt_addr_t stack_top;
	virt_addr_t current_PC;
	virt_addr_t current_SP;

	if ( thread != NULL ) {

		current_cpu = thread_get_cpu(thread);
		current_PC	= (virt_addr_t) thread_get_program_counter(thread);
		current_SP	= (virt_addr_t) thread_get_stackpointer(thread);
		stack_top	= (virt_addr_t) thread_get_stackframe(thread);

		printf(__CONSOLE_ANSI_SEQ_RESET "\r.- " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Function call trace of thread ‘%s’ (%u) on CPU %u (%s)"
				 __CONSOLE_ANSI_SEQ_RESET " ------------------------------------------------------------------------------------------." __CONSOLE_ENDL,
				 thread_name(thread), thread_tid(thread), cpu_index(current_cpu), cpu_name(current_cpu));

	} else {

		current_cpu = __sys_current_cpu;
		current_PC	= (virt_addr_t) __sys_return_program_counter();
		current_SP	= (virt_addr_t) __sys_return_stack_pointer();
		stack_top	= (virt_addr_t) thread_get_stackframe(__sys_current_thread);

		printf(__CONSOLE_ANSI_SEQ_RESET "\r.- " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Function call trace on CPU %u (%s)"
				 __CONSOLE_ANSI_SEQ_RESET " ------------------------------------------------------------------------------------------." __CONSOLE_ENDL,
				 cpu_index(current_cpu), cpu_name(current_cpu));
	}

	stackframe_unwind_context_t frmunwctx;
	stackframe_unwind_ehframe_init(&frmunwctx, current_PC, current_SP,
											 &__sys_kernel_eh_frame_descriptor, &_stackunwind_dwarf_regstable);

	unsigned int frame_idx = 0;

	while ( current_SP + sizeof(long) < stack_top ) {

		stackframe_unwind_single_ehframe(&frmunwctx);

		const virt_addr_t return_address = frmunwctx.suc_stackframe.return_address;
		const virt_addr_t stackframe_pointer = frmunwctx.suc_stackframe.caller_stackframe += sizeof(long);

		if ( return_address <= (unsigned long) &__kernel_parameters_start__ )
			break;

#if defined CONFIG_KERNEL_SYMBOLS
		const char*		sym_name			= "???";
		unsigned long	sym_addr			= 0;
		unsigned int	sym_size			= 0;
#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
		const char*		sym_filename	= NULL;
		unsigned int	sym_fileno		= 0;
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

		const ksyms_symbol_address_directory_entry_t *const entry =
			ksymsdir_lookup_entry_by_address(return_address, &__sys_kernel_symbols_directory);

		if ( entry != NULL ) {
			const symbol_t *const symbol = ksyms_return_symbol_for_directory_entry(&__sys_kernel_symbols_directory, entry);
			if ( symbol != NULL ) {
				sym_name	= symbol->sym_name;
				sym_addr	= symbol->sym_address;
				sym_size	= symbol->sym_size;
#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
				stackframe_return_line_information(entry, return_address, &sym_filename, &sym_fileno);
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
			}
		}

		assert ( return_address >= sym_addr );
		const unsigned int sym_offset = return_address - sym_addr;
#endif /* CONFIG_KERNEL_SYMBOLS */

#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
		if ( sym_filename != NULL ) {
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
			printf("\r| " _STACKTRACE_UNWIND_FMT __CONSOLE_ENDL,
					 (frame_idx < 10) ? " #" : "#", frame_idx,
					 2 * sizeof(long), 2 * sizeof(long), return_address,
#if defined CONFIG_KERNEL_SYMBOLS
					 sym_name, sym_offset, sym_size,
#endif /* CONFIG_KERNEL_SYMBOLS */
					 2 * sizeof(long), 2 * sizeof(long), stackframe_pointer
#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
					 , sym_filename, sym_fileno
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
				);
#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
		} else {
			printf("\r| " _STACKTRACE_UNWIND_NO_LINE_INFO_FMT __CONSOLE_ENDL,
					 (frame_idx < 10) ? " #" : "#", frame_idx,
					 2 * sizeof(long), 2 * sizeof(long), return_address,
#if defined CONFIG_KERNEL_SYMBOLS
					 sym_name, sym_offset, sym_size,
#endif /* CONFIG_KERNEL_SYMBOLS */
					 2 * sizeof(long), 2 * sizeof(long), stackframe_pointer
			);
		}
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

		frame_idx++;
	}

	puts(__CONSOLE_ANSI_SEQ_RESET "\r.-------------------------------------------------------------------------------------------------------------------------------." __CONSOLE_ENDL);
}

extern void
stackframe_unwind_ehframe_init (stackframe_unwind_context_t* frame_unw_context, unsigned long PC, unsigned long SP,
										  eh_frame_descriptor_t* ehfrmdesc, eh_frame_cfi_registers_table_t* ehfrm_cfi_regstable)
{
	debug_printf_function_trace("frame_unw_context=%p,PC=%p,SP=%p", frame_unw_context, PC, SP);

	function_precondition ( frame_unw_context != NULL );

	memset(frame_unw_context, 0, sizeof(*frame_unw_context));

	frame_unw_context->suc_eh_frame_descriptor				= ehfrmdesc;
	frame_unw_context->suc_eh_frame_cfi_regstable			= ehfrm_cfi_regstable;
	frame_unw_context->suc_stackframe.return_address		= PC;
	frame_unw_context->suc_stackframe.caller_stackframe	= SP;

	memset(frame_unw_context->suc_eh_frame_cfi_regstable->rt_initial_state, 0,
		frame_unw_context->suc_eh_frame_cfi_regstable->rt_capacity *
		sizeof(*frame_unw_context->suc_eh_frame_cfi_regstable->rt_initial_state));
}

extern void
stackframe_unwind_single_ehframe (stackframe_unwind_context_t *const frame_unw_context)
{
	debug_printf_function_trace("frame_unw_context=%p", frame_unw_context);

	function_precondition ( frame_unw_context != NULL );
	function_precondition ( frame_unw_context->suc_eh_frame_descriptor != NULL );
	function_precondition ( frame_unw_context->suc_eh_frame_cfi_regstable != NULL );

	memset(frame_unw_context->suc_eh_frame_cfi_regstable->rt_registers_rules, 0,
		frame_unw_context->suc_eh_frame_cfi_regstable->rt_capacity *
		sizeof(*frame_unw_context->suc_eh_frame_cfi_regstable->rt_registers_rules));

	eh_frame_unwind_single_stackframe(
		&frame_unw_context->suc_stackframe.return_address, &frame_unw_context->suc_stackframe.caller_stackframe,
		frame_unw_context->suc_eh_frame_cfi_regstable, frame_unw_context->suc_eh_frame_descriptor
	);
}

#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE

extern const char*
stackframe_return_line_information (const ksyms_symbol_address_directory_entry_t* entry, virt_addr_t address,
												const char** filename, unsigned int* lineno)
{
	debug_printf_function_trace("entry=%p,address=%lxh,filename=%p,lineno=%p", entry, address, filename, lineno);

	function_precondition ( entry != NULL );
	function_precondition ( filename != NULL );
	function_precondition ( lineno != NULL );

	if ( entry->stde_dwarf_lineinfo_offset == ~0U )
		return NULL;

	dwarf_line_program_header_t proghdr;
	dwarf_line_info_t lineinfo;
	const void *ln_offset;

	status_t status =	dwarf_line_parse_program_header(
		(char *) &__kernel_dwarf_line_start__ + entry->stde_dwarf_lineinfo_offset, &proghdr, &ln_offset);

	if ( status != SUCCESS )
		return NULL;

	if ( dwarf_line_execute_program(ln_offset, &proghdr, &lineinfo, entry->stde_sym_address, address) != SUCCESS )
		return NULL;

	*lineno = lineinfo.li_line;
	*filename = lineinfo.li_filename;

	return *filename;
}

#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
