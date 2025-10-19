
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/exceptions/exception_utility_functions.c                                **
 **  Description: This code sets up the kernel IDT for exceptions and interrupts handling.        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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

#include <system.h>
#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <architecture/machine/stacktrace.h>
#include <architecture/kernel/segments.h>
#include <architecture/kernel/stack.h>
#include <kernel/kernel_address_space.h>
#include <kernel/stack.h>
#include <kernel/objects.h>
#include <debug/debug_conditional.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <memory-management/mm_percpu_memory.h>
#include <kernel/debugging.h>
#include <stacktrace.h>
#include <ksymbols.h>
#include <string.h>
#include <ctype.h>
#include <printf.h>
#include <console.h>
#include <utilities/function_macros.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define STACK_DUMP_BYTES_PER_LINE	16
#define STACK_DUMP_BYTES_GROUPING	4

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_print_machine_context
 * Description   : Print a saved processor state (e.g. PC, GPRs, flags, segment registers, stack backtrace) to
 *                 the console.
 **************************************************************************************************************/

extern void
__x86_print_machine_context (const __arch_x86_machine_execution_context_t *const machine_ctx, __arch_x86_Machine_Context_Print_Selection_t which)
{
	function_precondition ( machine_ctx != NULL );

	const unsigned long flags = machine_ctx->flags;

	if ( which & __arch_x86_MACHINE_CTX_PRINT_GPRS ) {
		puts(__CONSOLE_ENDL " | "__CONSOLE_ANSI_SEQ_UNDERLINE "General-purpose registers:" __CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ENDL);
#ifdef __x86_64__
		printf(" |     RAX=%16.16lxh RBX=%16.16lxh RCX=%16.16lxh RDX=%16.16lxh" __CONSOLE_ENDL,
			machine_ctx->ax, machine_ctx->bx, machine_ctx->cx, machine_ctx->dx);
		printf(" |     RSP=%16.16lxh RBP=%16.16lxh RSI=%16.16lxh RDI=%16.16lxh" __CONSOLE_ENDL,
			machine_ctx->sp, machine_ctx->bp, machine_ctx->si, machine_ctx->di);
		printf(" |      R8=%16.16lxh  R9=%16.16lxh R10=%16.16lxh R11=%16.16lxh" __CONSOLE_ENDL,
			machine_ctx->r8, machine_ctx->r9, machine_ctx->r10, machine_ctx->r11);
		printf(" |     R12=%16.16lxh R13=%16.16lxh R14=%16.16lxh R15=%16.16lxh" __CONSOLE_ENDL,
			machine_ctx->r12, machine_ctx->r13, machine_ctx->r14, machine_ctx->r15);

		puts(" | " __CONSOLE_ENDL " | "__CONSOLE_ANSI_SEQ_UNDERLINE "Special-purpose and segment registers:" __CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ENDL);
		printf(" |      CS=%16.4lxh  SS=%16.4lxh  DS=%16.4lxh  ES=%16.4lxh" __CONSOLE_ENDL,
			machine_ctx->cs, machine_ctx->ss, machine_ctx->ds, machine_ctx->es);
		printf(" |      FS=%16.4lxh  GS=%16.4lxh" __CONSOLE_ENDL, machine_ctx->fs, machine_ctx->gs);
		printf(" |     RIP=%16.16lxh" __CONSOLE_ENDL,machine_ctx->ip);
		printf(" |  RFLAGS=%16.16lxh ", flags);
#else /* !__x86_64__ */
		printf(" |     EAX=%8.8lxh EBX=%8.8lxh ECX=%8.8lxh EDX=%8.8lxh" __CONSOLE_ENDL,
			machine_ctx->ax, machine_ctx->bx, machine_ctx->cx, machine_ctx->dx);
		printf(" |     ESP=%8.8lxh EBP=%8.8lxh ESI=%8.8lxh EDI=%8.8lxh" __CONSOLE_ENDL,
			machine_ctx->sp, machine_ctx->bp, machine_ctx->si, machine_ctx->di);
		printf(" |      CS=%8.4lxh  SS=%8.4lxh  DS=%8.4lxh  ES=%8.4lxh" __CONSOLE_ENDL,
			machine_ctx->cs, machine_ctx->ss, machine_ctx->ds, machine_ctx->es);
		printf(" |      FS=%8.4lxh  GS=%8.4lxh" __CONSOLE_ENDL,
			machine_ctx->fs, machine_ctx->gs);
		printf(" |     EIP=%8.8lxh" __CONSOLE_ENDL, machine_ctx->ip);
		printf(" |  EFLAGS=%8.8lxh ", flags);
#endif /* __x86_64__ */

		/* Print E/RFLAGS legend */
		const char filler_sep[] = "-";
		printf("(%s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s%s%s)" __CONSOLE_ENDL,
			flags & __arch_x86_FLAGS_CF	? __x86_flags_description[__arch_x86_FLAGS_IDX_CF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_PF	? __x86_flags_description[__arch_x86_FLAGS_IDX_PF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_AF	? __x86_flags_description[__arch_x86_FLAGS_IDX_AF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_ZF	? __x86_flags_description[__arch_x86_FLAGS_IDX_ZF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_SF	? __x86_flags_description[__arch_x86_FLAGS_IDX_SF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_TF	? __x86_flags_description[__arch_x86_FLAGS_IDX_TF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_IF	? __x86_flags_description[__arch_x86_FLAGS_IDX_IF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_DF	? __x86_flags_description[__arch_x86_FLAGS_IDX_DF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_OF	? __x86_flags_description[__arch_x86_FLAGS_IDX_OF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_IOPL	? __x86_flags_description[__arch_x86_FLAGS_IDX_IOPL].mnemonic	: filler_sep,
			flags & __arch_x86_FLAGS_NT	? __x86_flags_description[__arch_x86_FLAGS_IDX_NT].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_RF	? __x86_flags_description[__arch_x86_FLAGS_IDX_RF].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_VM	? __x86_flags_description[__arch_x86_FLAGS_IDX_VM].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_AC	? __x86_flags_description[__arch_x86_FLAGS_IDX_AC].mnemonic		: filler_sep,
			flags & __arch_x86_FLAGS_VIF	? __x86_flags_description[__arch_x86_FLAGS_IDX_VIF].mnemonic	: filler_sep,
			flags & __arch_x86_FLAGS_VIP	? __x86_flags_description[__arch_x86_FLAGS_IDX_VIP].mnemonic	: filler_sep,
			flags & __arch_x86_FLAGS_VIP	? " "																				: "",
			flags & __arch_x86_FLAGS_ID	? __x86_flags_description[__arch_x86_FLAGS_IDX_ID].mnemonic		: ""
		);
	} /* which & __arch_x86_MACHINE_CTX_PRINT_GPRS */

	if ( which & __arch_x86_MACHINE_CTX_PRINT_DESCRIPTOR_REGS ) {
		puts("\r | " __CONSOLE_ENDL " | " __CONSOLE_ANSI_SEQ_UNDERLINE "Descriptor registers:" __CONSOLE_ANSI_SEQ_RESET " ");
#ifdef __x86_64__
		printf("GDTR=%12.12llxh    IDTR=%12.12llxh    LDTR=%12.12llxh" __CONSOLE_ENDL,
			machine_ctx->gdtr, machine_ctx->idtr, machine_ctx->ldtr);
#else /* !__x86_64__ */
		printf("GDTR=%12.12llxh    IDTR=%12.12llxh    LDTR=%12.12llxh" __CONSOLE_ENDL,
			machine_ctx->gdtr, machine_ctx->idtr, machine_ctx->ldtr);
#endif /* __x86_64__ */
	} /* which & __arch_x86_MACHINE_CTX_PRINT_DESCRIPTORS */

	if ( which & __arch_x86_MACHINE_CTX_PRINT_CONTROL_REGS ) {
		puts("\r | " __CONSOLE_ANSI_SEQ_UNDERLINE "Control registers:" __CONSOLE_ANSI_SEQ_RESET "    ");
#ifdef __x86_64__
		printf("CR0=%16.16lxh CR2=%16.16lxh CR3=%16.16lxh CR4=%16.16lxh" __CONSOLE_ENDL,
			machine_ctx->cr0, machine_ctx->cr2, machine_ctx->cr3, machine_ctx->cr4);
#else /* !__x86_64__ */
		printf("CR0=%8.8lxh CR2=%8.8lxh CR3=%8.8lxh CR4=%8.8lxh" __CONSOLE_ENDL,
			machine_ctx->cr0, machine_ctx->cr2, machine_ctx->cr3, machine_ctx->cr4);
#endif /* __x86_64__ */
	} /* which & __arch_x86_MACHINE_CTX_PRINT_CONTROL_REGS */

	if ( which & __arch_x86_MACHINE_CTX_PRINT_DEBUG_REGS ) {

		const unsigned long dr0 = __arch_x86_read_debug_register_0();
		const unsigned long dr1 = __arch_x86_read_debug_register_1();
		const unsigned long dr2 = __arch_x86_read_debug_register_2();
		const unsigned long dr3 = __arch_x86_read_debug_register_3();
		const unsigned long dr6 = __arch_x86_read_debug_register_6();
		const unsigned long dr7 = __arch_x86_read_debug_register_7();

		puts("\r | " __CONSOLE_ANSI_SEQ_UNDERLINE "Debug registers:" __CONSOLE_ANSI_SEQ_RESET "      ");
#ifdef __x86_64__
		printf("DR0=%16.16lxh DR1=%16.16lxh DR2=%16.16lxh DR3=%16.16lxh" __CONSOLE_ENDL " |                       ", dr0, dr1, dr2, dr3);
		printf("DR6=%16.16lxh DR7=%16.16lxh", dr6, dr7);
#else /* !__x86_64__ */
		printf("DR0=%8.8lxh DR1=%8.8lxh DR2=%8.8lxh DR3=%8.8lx" __CONSOLE_ENDL " |                       ", dr0, dr1, dr2, dr3);
		printf("DR6=%8.8lxh DR7=%8.8lxh", dr6, dr7);
#endif /* __x86_64__ */
	} /* which & __arch_x86_MACHINE_CTX_PRINT_DEBUG_REGS */
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_print_stack_dump
 * Description   : Dump the stack of the active thread.
 * Parameters    : @machine_ctx - The current saved machine state.
 *                 @nr_bytes    - The number of bytes of the usable stack on the current thread to print, or
 *                                0 to print the whole of the usable stack (TOS - SP).
 **************************************************************************************************************/

extern void
__x86_print_stack_dump (const __arch_x86_machine_execution_context_t *const machine_ctx, unsigned long nr_bytes)
{
	function_precondition ( machine_ctx != NULL );

#if 0
	const virt_addr_t current_SP	= (virt_addr_t) machine_ctx->sp;
	const virt_addr_t stack_top	= (virt_addr_t) mm_percpu(__sys_kernel_percpu_stack_pointers_top);
	size_t current_stack_usage		= (stack_top > current_SP) ? (stack_top - current_SP) : (current_SP - stack_top);

	if ( nr_bytes == 0 )	nr_bytes = current_stack_usage;
	else						nr_bytes = min(nr_bytes, current_stack_usage);
#endif
	nr_bytes = 128;

	puts(__CONSOLE_ENDL " | " __CONSOLE_ENDL " | " __CONSOLE_ANSI_SEQ_UNDERLINE "Stack dump:" __CONSOLE_ANSI_SEQ_RESET);

	const uint8_t* sp = (uint8_t*) machine_ctx->sp;
	const uint8_t *const sp_end = (uint8_t*) ((long)machine_ctx->sp + nr_bytes);

	while ( sp < sp_end ) {

		puts(" " __CONSOLE_ENDL);

		/* Address */
		printf(" |  [%lxh]:", &sp[0]);

		const int len = min(STACK_DUMP_BYTES_PER_LINE, sp_end - sp);
		const int width = min(STACK_DUMP_BYTES_GROUPING, len);

		if ( len <= 0 )
			break;

		long offset = 0;

		/* Hex dump */
		for ( int i = 0; i < STACK_DUMP_BYTES_GROUPING && offset < len; ++i ) {
			for ( int j = 0; j < width && offset < len; ++j )
				printf(" %2.2x", sp[offset++]);
			puts(" ");
		}

		for ( int i = 0, padding = STACK_DUMP_BYTES_PER_LINE - len; i < padding; ++i )
			puts("   ");
		for ( int i = 0, padding = (STACK_DUMP_BYTES_PER_LINE - len) / STACK_DUMP_BYTES_GROUPING; i < padding; ++i )
			puts(" ");
		puts(" |");

		/* ASCII dump */
		for ( int i = 0; i < len; ++i ) {
			const unsigned char* byte_sp = (unsigned char*) &sp[i];
			for ( unsigned int byte_idx = 0; byte_idx < sizeof(*sp); ++byte_idx )
				printf("%c", isprint(byte_sp[byte_idx]) ? byte_sp[byte_idx] : '.');
		}

		puts("| ");

		sp += len;
	}

	puts(__CONSOLE_ENDL);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_print_machine_code_dump
 * Description   : Dump the machine code of the active thread.
 **************************************************************************************************************/

extern void
__x86_print_machine_code_dump (const __arch_x86_machine_execution_context_t *const machine_ctx, unsigned long nr_bytes)
{
	function_precondition ( machine_ctx != NULL );

	puts("\r | " __CONSOLE_ENDL " | " __CONSOLE_ANSI_SEQ_UNDERLINE "Machine code dump:" __CONSOLE_ANSI_SEQ_RESET);

	const uint8_t* ip = (uint8_t*) machine_ctx->ip;

	if ( ip < (uint8_t *) &__kernel_text_start__ )
		ip = (uint8_t *) &__kernel_text_start__;

#if defined CONFIG_KERNEL_SYMBOLS
	if ( nr_bytes == 0 ) {
		const ksyms_symbol_address_directory_entry_t *const entry =
			ksymsdir_lookup_entry_by_address((virt_addr_t)ip, &__sys_kernel_symbols_directory);
		if ( entry != NULL ) {
			const symbol_t *const symbol = ksyms_return_symbol_for_directory_entry(&__sys_kernel_symbols_directory, entry);
			if ( symbol != NULL ) {
				const unsigned long sym_addr = symbol->sym_address;
				assert ( (unsigned long)ip >= sym_addr );
				nr_bytes = symbol->sym_size - ((unsigned long)ip - sym_addr);
			}
		}
	}
#endif /* CONFIG_KERNEL_SYMBOLS */

	const uint8_t* ip_end = (uint8_t*) machine_ctx->ip + nr_bytes;

	if ( ip_end > (uint8_t *) &__kernel_text_end__ )
		ip_end = (uint8_t *) __kernel_text_end__;

#if defined CONFIG_KERNEL_SYMBOLS
	/* Calculate the width of the symbol's offset print. */
	int sym_width = 1;
	{
		const unsigned int symoffsz	= ip_end - ip;
		sym_width = (symoffsz > 0xff) ? ((symoffsz > 0xfff) ? ((symoffsz > 0xffff) ? 5 : 4) : 3) : 2;
	}
#endif /* CONFIG_KERNEL_SYMBOLS */

	while ( ip < ip_end ) {

#if defined CONFIG_KERNEL_SYMBOLS
		const virt_addr_t program_counter = (virt_addr_t) ip;

		const char*		sym_name	= "???";
		unsigned long	sym_addr	= 0;
		unsigned int	sym_size	= 0;

		const ksyms_symbol_address_directory_entry_t *const entry =
			ksymsdir_lookup_entry_by_address(program_counter, &__sys_kernel_symbols_directory);

		const symbol_t* symbol = NULL;

		if ( entry != NULL ) {
			symbol = ksyms_return_symbol_for_directory_entry(&__sys_kernel_symbols_directory, entry);
			if ( symbol != NULL ) {
				sym_name	= symbol->sym_name;
				sym_addr	= symbol->sym_address;
				sym_size	= symbol->sym_size;
			}
		}

		const virt_addr_t program_counter_end = sym_addr + sym_size - 1;

		assert ( program_counter >= sym_addr );
		const unsigned int sym_offset = program_counter - sym_addr;
#endif /* CONFIG_KERNEL_SYMBOLS */

		puts(" " __CONSOLE_ENDL);

#if defined CONFIG_KERNEL_SYMBOLS
		if ( symbol != NULL ) {
			printf(" |  [%lxh]: <%s+%*.*xh> ", ip, sym_name, sym_width, sym_width, sym_offset);
			for ( int i = 0; i < 16 && ip < ip_end; ++i ) {
				printf("%2.2xh ", *ip++);
				if ( (virt_addr_t) ip > program_counter_end )
					break;
			}
		} else {
#endif /* CONFIG_KERNEL_SYMBOLS */
			printf(" |  [%lxh]: ", ip);
			for ( int i = 0; i < 16 && ip < ip_end; ++i )
				printf("%2.2xh ", *ip++);
#if defined CONFIG_KERNEL_SYMBOLS
		}
#endif /* CONFIG_KERNEL_SYMBOLS */
	}
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_print_function_callstack_backtrace
 * Description   : Print the function backtrace for the active thread.
 **************************************************************************************************************/

extern void
__x86_print_function_callstack_backtrace (const __arch_x86_exception_context_t *const ctx)
{
#if defined CONFIG_KERNEL_DEBUGGING_STACKTRACE && defined CONFIG_KERNEL_DEBUGGING_DWARF
	puts("\r | " __CONSOLE_ENDL " | " __CONSOLE_ANSI_SEQ_UNDERLINE "Function call trace:" __CONSOLE_ANSI_SEQ_RESET " ");

	return;

	puts(__CONSOLE_ENDL);

	const unsigned long stack_top = (unsigned long) mm_percpu(__sys_kernel_percpu_stack_pointers_top);

	virt_addr_t program_counter = ctx->machine_context.ip;
	virt_addr_t stackframe_pointer = ctx->machine_context.sp;

	stackframe_unwind_context_t frmunwctx;
	stackframe_unwind_ehframe_init_kernel(&frmunwctx, program_counter, stackframe_pointer,
													  &__mm_percpu(_exceptions_stackunwind_regstable,__sys_current_cpu_index));

	unsigned int frame_idx = 0;

	do {

#if defined CONFIG_KERNEL_SYMBOLS
		const char*		sym_name			= "???";
		unsigned long	sym_addr			= 0;
		unsigned int	sym_size			= 0;
#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
		const char*		sym_filename	= NULL;
		unsigned int	sym_fileno		= 0;
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

		const ksyms_symbol_address_directory_entry_t *const entry =
			ksymsdir_lookup_entry_by_address(program_counter, &__sys_kernel_symbols_directory);

		if ( entry != NULL ) {
			const symbol_t *const symbol = ksyms_return_symbol_for_directory_entry(&__sys_kernel_symbols_directory, entry);
			if ( symbol != NULL ) {
				sym_name	= symbol->sym_name;
				sym_addr	= symbol->sym_address;
				sym_size	= symbol->sym_size;
#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
				stackframe_return_line_information(entry, program_counter, &sym_filename, &sym_fileno);
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
			}
		}

		assert ( program_counter >= sym_addr );
		const unsigned int sym_offset = program_counter - sym_addr;
#endif /* CONFIG_KERNEL_SYMBOLS */

#if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
		if ( sym_filename != NULL ) {
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
			printf("\r |  " _STACKTRACE_UNWIND_FMT __CONSOLE_ENDL,
					 (frame_idx < 10) ? " #" : "#", frame_idx,
					 2 * sizeof(long), 2 * sizeof(long), program_counter,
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
				printf("\r |  " _STACKTRACE_UNWIND_NO_LINE_INFO_FMT __CONSOLE_ENDL,
						 frame_idx,
						 2 * sizeof(long), 2 * sizeof(long), program_counter,
#if defined CONFIG_KERNEL_SYMBOLS
						 sym_name, sym_offset, sym_size,
#endif /* CONFIG_KERNEL_SYMBOLS */
						 2 * sizeof(long), 2 * sizeof(long), stackframe_pointer
				);
			}
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

		stackframe_unwind_single_ehframe(&frmunwctx);

		program_counter = frmunwctx.suc_stackframe.return_address;
		stackframe_pointer = frmunwctx.suc_stackframe.caller_stackframe += sizeof(long);

		if ( program_counter <= (unsigned long) &__kernel_parameters_start__ )
			break;

		frame_idx++;

	} while ( stackframe_pointer + sizeof(long) < stack_top );

#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
