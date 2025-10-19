
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/boot/boot_exception_handlers.c                                             **
 **  Description: This code is the bootstrap's x86 exceptions handlers.                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Interrupt Descriptor Table (IDT) to be able to respond to       **
 **  exception, faults, aborts, traps and external interrupts.                                    **
 **                                                                                               **
 **  The interrupt descriptor table (IDT) associates each exception or interrupt vector with a    **
 **  gate descriptor for the procedure or task used to service the associated exception or        **
 **  interrupt. Like the GDT and LDTs, the IDT is an array of 8-byte descriptors (in protected    **
 **  mode). Unlike the GDT, the first entry of the IDT may contain a descriptor. To form an index **
 **  into the IDT, the processor scales the exception or interrupt vector by eight (the number of **
 **  bytes in a gate descriptor). Because there are only 256 interrupt or exception vectors, the  **
 **  IDT need not contain more than 256 descriptors. It can contain fewer than 256 descriptors,   **
 **  because descriptors are required only for the interrupt and exception vectors that may       **
 **  occur. All empty descriptor slots in the IDT should have the present flag for the descriptor **
 **  set to 0.                                                                                    **
 **                                                                                               **
 **  The interrupts and exceptions are prioritized according to the table:                        **
 **                                                                                               **
 **              +----------------------------------------------------------------+               **
 **              |              |                                                 |               **
 **              |   Priority   | Description                                     |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Hardware Reset and Machine Checks               |               **
 **              |      1       | - RESET                                         |               **
 **              |              | - Machine Check                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Trap on Task Switch                             |               **
 **              |      2       | - T flag in TSS is set                          |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | External Hardware Interventions                 |               **
 **              |              | - FLUSH                                         |               **
 **              |      3       | - STOPCLK                                       |               **
 **              |              | - SMI                                           |               **
 **              |              | - INIT                                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Traps on the Previous Instruction               |               **
 **              |      4       | - Breakpoints                                   |               **
 **              |              | - Debug Trap Exceptions                         |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      5       | Nonmaskable Interrupts                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      6       | Maskable Hardware Interrupts                    |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      7       | Code Breakpoint Fault                           |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      8       | Faults from Fetching Next Instruction           |               **
 **              |              | Code-Segment Limit Violation                    |               **
 **              |              | Code Page Fault                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Decoding the Next Instruction       |               **
 **              |      9       | Instruction length > 15 bytes                   |               **
 **              |              | Invalid Opcode                                  |               **
 **              |              | Coprocessor Not Available                       |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults on Executing an Instruction              |               **
 **              |              | Overflow                                        |               **
 **              |              | Bound error                                     |               **
 **              |              | Invalid TSS                                     |               **
 **              |              | Segment Not Present                             |               **
 **              |      10      | Stack fault                                     |               **
 **              |              | General Protection                              |               **
 **              |              | Data Page Fault                                 |               **
 **              |              | Alignment Check                                 |               **
 **              |              | x87 FPU Floating-point exception                |               **
 **              |              | SIMD floating-point exception                   |               **
 **              |              | Virtualization exception                        |               **
 **              +--------------+-------------------------------------------------+               **
 **                                                                                               **
 **  The base addresses of the IDT should be aligned on an 8-byte boundary to maximize            **
 **  performance of cache line fills. The limit value is expressed in bytes and is added to the   **
 **  base address to get the address of the last valid byte. A limit value of 0 results in        **
 **  exactly 1 valid byte. Because IDT entries are always eight bytes long, the limit should      **
 **  always be one less than an integral multiple of eight (that is, 8N - 1).                     **
 **  The IDT may reside anywhere in the linear address space. As shown in Figure 6-1, the         **
 **  processor locates the IDT using the IDTR register. This register holds both a 32-bit base    **
 **  address and 16-bit limit for the IDT.                                                        **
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

#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <architecture/kernel/segments.h>
#include <utilities/function_macros.h>
#include <kernel/cpu.h>
#include <console.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include "include/exceptions.h"
#include "../init/debug/include/UART.h"
#include "../init/debug/include/printf.h"

#ifndef	CONFIG_STACK_TRACE_DUMP_LENGTH
#	define STACK_TRACE_DUMP_LEN	0		/* The whole stack, from current SP until the bottom */
#else
#	define STACK_TRACE_DUMP_LEN	CONFIG_STACK_TRACE_DUMP_LENGTH
#endif /* CONFIG_STACK_TRACE_DUMP_LENGTH */

#ifndef	CONFIG_CODE_TRACE_DUMP_LENGTH
#	define CODE_TRACE_DUMP_LEN		(8 * sizeof(long))
#else
#	define CODE_TRACE_DUMP_LEN		CONFIG_STACK_TRACE_DUMP_LENGTH
#endif /* CONFIG_CODE_TRACE_DUMP_LENGTH */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define IDT_TYPE_TRAP		__arch_x86_IDT_TYPE_TRAP
#define IDT_TYPE_INTERRUPT	__arch_x86_IDT_TYPE_INTERRUPT
#define IDT_IST_KERNEL 		__arch_x86_IDT_IST_KERNEL

#ifdef CONFIG_KERNEL_SYMBOLS
#	define _print_exception_subject(_name)																			\
	do {																														\
		const char* name = NULL;																						\
		unsigned int offset, size;																						\
		__format_offending_function(ctx->machine_context.ip, &name, &offset, &size);					\
		if ( name != NULL )																								\
			print_header(PREFIX __fmt_syms_ ## _name SUFFIX, __fmt_args_syms_ ## _name);				\
		else																													\
			print_header(PREFIX __fmt_nosyms_ ## _name SUFFIX, __fmt_args_nosyms_ ## _name);			\
	} while (0)
#else
#	define _print_exception_subject(_name)																			\
		print_header(PREFIX __fmt_nosyms_ ## _name SUFFIX, __fmt_args_nosyms_ ## _name)
#endif /* CONFIG_KERNEL_SYMBOLS */

extern const phys_addr_t __sys_kernel_page_tables_physaddr;

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void __arch_x86_install_boot_exception_handlers (__arch_x86_idt_descriptor_t *const idt_table);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void print_exception_context (const __arch_x86_exception_context_t *const ctx);
static inline void print_header (const char* fmt, ...);
static inline void print_footer (void);

#define PREFIX	__CONSOLE_ANSI_SEQ_ERROR " (!) " __CONSOLE_ANSI_SEQ_EXCEPTION_HEADER
#define SUFFIX	" " __CONSOLE_ANSI_SEQ_RESET " "

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                                               //
 //  |  Boot-time Exception handlers implementation  |                                              //
 //  V                                               V                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_trapfault_DE_DivideError (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_DivideError			__arch_x86_DIVIDE_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_DivideError		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_DivideError			__arch_x86_DIVIDE_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_DivideError	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(DivideError);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_DivideError
#undef __fmt_args_syms_DivideError
#undef __fmt_nosyms_DivideError
#undef __fmt_args_nosyms_DivideError

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_trap_DB_Debug (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_Debug			__arch_x86_DEBUG_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_Debug		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_Debug			__arch_x86_DEBUG_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_Debug	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(Debug);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_Debug
#undef __fmt_args_syms_Debug
#undef __fmt_nosyms_Debug
#undef __fmt_args_nosyms_Debug

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_NMI (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_NMI			__arch_x86_NMI_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_NMI	name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_NMI		__arch_x86_NMI_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_NMI	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(NMI);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_NMI
#undef __fmt_args_syms_NMI
#undef __fmt_nosyms_NMI
#undef __fmt_args_nosyms_NMI

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_trap_BP_Breakpoint (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_Breakpoint				__arch_x86_BREAKPOINT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_Breakpoint		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_Breakpoint			__arch_x86_BREAKPOINT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_Breakpoint	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(Breakpoint);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_Breakpoint
#undef __fmt_args_syms_Breakpoint
#undef __fmt_nosyms_Breakpoint
#undef __fmt_args_nosyms_Breakpoint

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_trap_OF_Overflow (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_Overflow			__arch_x86_OVERFLOW_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_Overflow		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_Overflow			__arch_x86_OVERFLOW_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_Overflow	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(Overflow);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_Overflow
#undef __fmt_args_syms_Overflow
#undef __fmt_nosyms_Overflow
#undef __fmt_args_nosyms_Overflow

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_BOUND			__arch_x86_BOUND_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_BOUND		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_BOUND			__arch_x86_BOUND_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_BOUND	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(BOUND);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_BOUND
#undef __fmt_args_syms_BOUND
#undef __fmt_nosyms_BOUND
#undef __fmt_args_nosyms_BOUND

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_UD_InvalidOpcode (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_InvalidOpcode				__arch_x86_INVALID_OPCODE_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_InvalidOpcode		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_InvalidOpcode			__arch_x86_INVALID_OPCODE_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_InvalidOpcode	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(InvalidOpcode);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_InvalidOpcode
#undef __fmt_args_syms_InvalidOpcode
#undef __fmt_nosyms_InvalidOpcode
#undef __fmt_args_nosyms_InvalidOpcode

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_NM_DeviceNotAvailable (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_DeviceNotAvailable			__arch_x86_DEV_NOT_READY_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_DeviceNotAvailable	name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_DeviceNotAvailable		__arch_x86_DEV_NOT_READY_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_DeviceNotAvailable	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(DeviceNotAvailable);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_DeviceNotAvailable
#undef __fmt_args_syms_DeviceNotAvailable
#undef __fmt_nosyms_DeviceNotAvailable
#undef __fmt_args_nosyms_DeviceNotAvailable

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_abort_DF_DoubleFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_DoubleFault			__arch_x86_DOUBLE_FAULT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_DoubleFault		name, offset, size, __sys_boot_cpu_index
#define __fmt_nosyms_DoubleFault			__arch_x86_DOUBLE_FAULT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_DoubleFault	__sys_boot_cpu_index

	_print_exception_subject(DoubleFault);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_DoubleFault
#undef __fmt_args_syms_DoubleFault
#undef __fmt_nosyms_DoubleFault
#undef __fmt_args_nosyms_DoubleFault

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_abort_CoprocessorError (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_CoprocessorError				__arch_x86_COPROCESSOR_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_CoprocessorError		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_CoprocessorError			__arch_x86_COPROCESSOR_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_CoprocessorError	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(CoprocessorError);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_CoprocessorError
#undef __fmt_args_syms_CoprocessorError
#undef __fmt_nosyms_CoprocessorError
#undef __fmt_args_nosyms_CoprocessorError

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_TS_InvalidTSS (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_InvalidTSS				__arch_x86_INVALID_TSS_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_InvalidTSS		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_InvalidTSS			__arch_x86_INVALID_TSS_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_InvalidTSS	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(InvalidTSS);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_InvalidTSS
#undef __fmt_args_syms_InvalidTSS
#undef __fmt_nosyms_InvalidTSS
#undef __fmt_args_nosyms_InvalidTSS

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_NP_SegmentNotPresent (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_SegmentNotPresent			__arch_x86_SEGMENT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_SegmentNotPresent		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_SegmentNotPresent			__arch_x86_SEGMENT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_SegmentNotPresent	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(SegmentNotPresent);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_SegmentNotPresent
#undef __fmt_args_syms_SegmentNotPresent
#undef __fmt_nosyms_SegmentNotPresent
#undef __fmt_args_nosyms_SegmentNotPresent

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_SS_StackFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_StackFault				__arch_x86_STACK_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_StackFault		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_StackFault			__arch_x86_STACK_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_StackFault	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(StackFault);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_StackFault
#undef __fmt_args_syms_StackFault
#undef __fmt_nosyms_StackFault
#undef __fmt_args_nosyms_StackFault

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_GP_GeneralProtectionFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_GeneralProtectionFault				__arch_x86_GPF_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_GeneralProtectionFault		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_GeneralProtectionFault			__arch_x86_GPF_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_GeneralProtectionFault	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(GeneralProtectionFault);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_GeneralProtectionFault
#undef __fmt_args_syms_GeneralProtectionFault
#undef __fmt_nosyms_GeneralProtectionFault
#undef __fmt_args_nosyms_GeneralProtectionFault

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_PF_PageFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

	const unsigned long error_code = ctx->error_code;

#define __fmt_syms_PageFault_ACC				__arch_x86_PAGE_FAULT_ACC_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_PageFault_ACC		ctx->machine_context.cr2, name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_PageFault_ACC			__arch_x86_PAGE_FAULT_ACC_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_PageFault_ACC	ctx->machine_context.cr2, ctx->machine_context.ip, __sys_boot_cpu_index

#define __fmt_syms_PageFault_EX				__arch_x86_PAGE_FAULT_EX_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_PageFault_EX		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_PageFault_EX			__arch_x86_PAGE_FAULT_EX_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_PageFault_EX	ctx->machine_context.ip, __sys_boot_cpu_index

	if ( x86_X_PAGEFAULT_ERROR_ID(error_code) == 1 )
		_print_exception_subject(PageFault_EX);
	else
		_print_exception_subject(PageFault_ACC);

	printf("\r %s %s %s %s%s%s%s%s%s." __CONSOLE_ENDL,
		x86_X_PAGEFAULT_ERROR_P(error_code)		 == 1	?	"Permission denied for"	: "No virtual address translation exist for",
		x86_X_PAGEFAULT_ERROR_US(error_code)	 == 1	?	"user"						: "kernel",
		x86_X_PAGEFAULT_ERROR_ID(error_code)	 == 1	?	"instruction"				: "data",
		x86_X_PAGEFAULT_ERROR_ID(error_code)	 == 1	?	"execution"					:
			x86_X_PAGEFAULT_ERROR_WR(error_code) == 1	?	"write"						: "read",
		x86_X_PAGEFAULT_ERROR_ID(error_code)	 == 1	?	"" 							: " access",
		x86_X_PAGEFAULT_ERROR_RSVD(error_code)	 == 1	?	" with reserved bit"		: "",
		x86_X_PAGEFAULT_ERROR_PK(error_code)	 == 1	?	" with protection-key "	: "",
		x86_X_PAGEFAULT_ERROR_SGX(error_code)	 == 1	?	(x86_X_PAGEFAULT_ERROR_PK(error_code) == 1 ? "and " : "with ") : "",
		x86_X_PAGEFAULT_ERROR_SGX(error_code)	 == 1	?		"SGX violation"		:
			x86_X_PAGEFAULT_ERROR_PK(error_code) == 1 ? "violation" 					: ""
	);

	printf("\r Fault code: %lxh (P:%u, W/R:%u, U/S:%u, RSVD:%u, I/D:%u, PK:%u, SGX:%u)" __CONSOLE_ENDL,
		error_code,
		x86_X_PAGEFAULT_ERROR_P(error_code),
		x86_X_PAGEFAULT_ERROR_WR(error_code),
		x86_X_PAGEFAULT_ERROR_US(error_code),
		x86_X_PAGEFAULT_ERROR_RSVD(error_code),
		x86_X_PAGEFAULT_ERROR_ID(error_code),
		x86_X_PAGEFAULT_ERROR_PK(error_code),
		x86_X_PAGEFAULT_ERROR_SGX(error_code)
	);

	print_exception_context(ctx);

	print_footer();

#undef __fmt_syms_GeneralProtectionFault
#undef __fmt_args_syms_GeneralProtectionFault
#undef __fmt_nosyms_GeneralProtectionFault
#undef __fmt_args_nosyms_GeneralProtectionFault

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_MF_FPUError (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_FPUError			__arch_x86_FPU_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_FPUError		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_FPUError			__arch_x86_FPU_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_FPUError	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(FPUError);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_FPUError
#undef __fmt_args_syms_FPUError
#undef __fmt_nosyms_FPUError
#undef __fmt_args_nosyms_FPUError

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_AC_AlignmentCheck (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_AlignmentCheck			__arch_x86_ALIGNMENT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_AlignmentCheck		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_AlignmentCheck			__arch_x86_ALIGNMENT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_AlignmentCheck	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(AlignmentCheck);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_AlignmentCheck
#undef __fmt_args_syms_AlignmentCheck
#undef __fmt_nosyms_AlignmentCheck
#undef __fmt_args_nosyms_AlignmentCheck

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_abort_MC_MachineCheck (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_MachineCheck			__arch_x86_MACHINE_CHECK_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_MachineCheck	name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_MachineCheck		__arch_x86_MACHINE_CHECK_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_MachineCheck	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(MachineCheck);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_MachineCheck
#undef __fmt_args_syms_MachineCheck
#undef __fmt_nosyms_MachineCheck
#undef __fmt_args_nosyms_MachineCheck

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_SIMD				__arch_x86_SIMD_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_SIMD		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_SIMD			__arch_x86_SIMD_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_SIMD	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(SIMD);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_SIMD
#undef __fmt_args_syms_SIMD
#undef __fmt_nosyms_SIMD
#undef __fmt_args_nosyms_SIMD

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_fault_VE_Virtualization (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_VirtualizationError				__arch_x86_VIRTUALIZATION_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_VirtualizationError		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_VirtualizationError			__arch_x86_VIRTUALIZATION_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_VirtualizationError	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(VirtualizationError);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_VirtualizationError
#undef __fmt_args_syms_VirtualizationError
#undef __fmt_nosyms_VirtualizationError
#undef __fmt_args_nosyms_VirtualizationError

	return Exception_Return_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_boot_Exception_trapfault_CP_ControlProtectionViolation (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

#define __fmt_syms_ControlProtectionViolation			__arch_x86_CONTROL_PROTECTION_SYMS_PR_FMT
#define __fmt_args_syms_ControlProtectionViolation		name, offset, size, ctx->machine_context.ip, __sys_boot_cpu_index
#define __fmt_nosyms_ControlProtectionViolation			__arch_x86_CONTROL_PROTECTION_PR_FMT
#define __fmt_args_nosyms_ControlProtectionViolation	ctx->machine_context.ip, __sys_boot_cpu_index

	_print_exception_subject(ControlProtectionViolation);
	print_exception_context(ctx);
	print_footer();

#undef __fmt_syms_ControlProtectionViolation
#undef __fmt_args_syms_ControlProtectionViolation
#undef __fmt_nosyms_ControlProtectionViolation
#undef __fmt_args_nosyms_ControlProtectionViolation

	return Exception_Return_OK;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void print_exception_context(const __arch_x86_exception_context_t *const ctx)
{
	__x86_print_machine_context(&ctx->machine_context, __arch_x86_MACHINE_CTX_PRINT_GPRS | __arch_x86_MACHINE_CTX_PRINT_DESCRIPTOR_REGS
											| __arch_x86_MACHINE_CTX_PRINT_CONTROL_REGS);
	__x86_print_machine_code_dump(&ctx->machine_context, CODE_TRACE_DUMP_LEN);
	__x86_print_stack_dump(&ctx->machine_context, STACK_TRACE_DUMP_LEN);
	__x86_print_function_callstack_backtrace(ctx);
}

static inline void print_header (const char* fmt, ...)
{
	va_list args;

	puts(__CONSOLE_ENDL "!!! Kernel exception occurred during the operating system bootstrap." __CONSOLE_ENDL
							  "!!! (Refer to `architectures/x86/documentation/Exceptions_Description' for more information.)" __CONSOLE_ENDL);

	puts(__CONSOLE_ENDL "                            \\\\//\\\\/" __CONSOLE_ENDL
		  "\r                             (o o) " __CONSOLE_ENDL);
	puts("\r________________________.ooOO_(_)_OOoo._______________________________________________ \\o  ___________________________ " __CONSOLE_ENDL);
	puts("\r######################################################################################  \\o ########################### " __CONSOLE_ENDL __CONSOLE_ENDL);

	puts(PREFIX "\r                                                                                                                      \r" SUFFIX);

	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);

	puts(__CONSOLE_ENDL);
}

static inline void print_footer (void)
{
	puts("\r |" __CONSOLE_ENDL " \\_____________ o\\   ____________________________________________________________________________ o\\ _____________##__ " __CONSOLE_ENDL);
	puts("\r                  \\o                                                                                \\o            ##   " __CONSOLE_ENDL __CONSOLE_ENDL);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void
__arch_x86_install_boot_exception_handlers (__arch_x86_idt_descriptor_t *const idt_table)
{
	debug_printf_function_trace("idt_table=%p", idt_table);

	function_precondition ( idt_table != NULL );

	__arch_x86_idt_descriptor_t idt_desc;

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_trapfault_DE_DivideError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_TrapFault_DE_DivideError, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_trap_DB_Debug_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_DB_Debug, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_NMI_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_NMI, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_trap_BP_Breakpoint_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_BP_Breakpoint, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_trap_OF_Overflow_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_OF_Overflow, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_BR_BOUNDRangeExceeded, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_UD_InvalidOpcode, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_NM_DeviceNotAvailable, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_abort_DF_DoubleFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_DF_DoubleFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_abort_CoprocessorError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_CoprocessorError, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_TS_InvalidTSS_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_TS_InvalidTSS, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_NP_SegmentNotPresent, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_SS_StackFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_SS_StackFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_GP_GeneralProtectionFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_PF_PageFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_PF_PageFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_MF_FPUError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_MF_FPUError, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_AC_AlignmentCheck, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_abort_MC_MachineCheck_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_MC_MachineCheck, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_XM_SIMDFloatingPoint, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_boot_Exception_fault_VE_Virtualization_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_VE_Virtualization, &idt_desc, idt_table);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
__arch_x86_setup_boot_exceptions_handling (void)
{
	__arch_x86_install_boot_exception_handlers(__arch_x86_boot_idt_table);
	__arch_x86_setup_idt(__arch_x86_boot_idt_table, array_capacity(__arch_x86_boot_idt_table), &__arch_x86_boot_idt_pointer);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
