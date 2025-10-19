
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/exceptions.c                                                               **
 **  Description: This code is the MP bootstrap's exceptions handlers.                            **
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
#include <architecture/machine/exceptions.h>
#include <architecture/machine/exception_handling.h>
#include <architecture/kernel/segments.h>
#include <utilities/function_macros.h>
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define IDT_TYPE_TRAP		__arch_x86_IDT_TYPE_TRAP
#define IDT_TYPE_INTERRUPT	__arch_x86_IDT_TYPE_INTERRUPT
#define IDT_IST_KERNEL 		__arch_x86_IDT_IST_KERNEL

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void __arch_x86_install_mpboot_exception_handlers (__arch_x86_idt_descriptor_t *const idt_table);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void print_exception_context(const __arch_x86_exception_context_t *const ctx);
static inline void print_header(const char* fmt, ...);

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
__arch_x86_mpboot_Exception_fault_DE_DivideError (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Fatal error trying erroneous divide operation at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_trap_DB_Debug (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Debug exception condition has been detected at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_NMI (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "NMI was asserted externally during execution at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_trap_BP_Breakpoint (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Breakpoint instruction was executed at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_trap_OF_Overflow (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Overflow condition detected with INTO instruction at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_trap_BR_BOUND_range_exceeded (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "BOUND-range-exceeded fault occurred at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_UD_InvalidOpcode (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Invalid instruction opcode at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_NM_DeviceNotAvailable (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Device-not-available fault occurred at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_abort_DF_DoubleFault (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Double fault exception has been detected " __arch_x86_CPU_FMT "." SUFFIX,
		cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_abort_CoprocessorError (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Coprocessor page or segment violation at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_TS_InvalidTSS (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Error related to a TSS occurred at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_NP_SegmentNotPresent (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Segment fault occurred during execution at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_SS_StackFault (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Stack fault occurred during execution at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_GP_GeneralProtectionFault (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "General protection fault by instruction at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_PF_PageFault (const __arch_x86_exception_context_t *const ctx)
{
	const unsigned long error_code = ctx->error_code;

	print_header(PREFIX "Page fault while trying to access the virtual address %lxh by instruction at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.cr2, ctx->machine_context.ip, cpu_index(ctx->cpu));

	printf(__CONSOLE_ENDL "\r %s %s %s %s%s%s%s%s%s." __CONSOLE_ENDL,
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

	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_MF_FPUError (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "FPU fault while executing instruction at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_AC_AlignmentCheck (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Alignment error while executing instruction at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_abort_MC_MachineCheck (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Machine check abort while executing instruction at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_XM_SIMDFloatingPoint (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "SIMD instruction fault at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
}

extern asmlinkage __x86_exception_return_t
__arch_x86_mpboot_Exception_fault_VE_Virtualization (const __arch_x86_exception_context_t *const ctx)
{
	print_header(PREFIX "Virtualization fault at PC %lxh " __arch_x86_CPU_FMT "." SUFFIX,
		ctx->machine_context.ip, cpu_index(ctx->cpu));
	print_exception_context(ctx);
	return Exception_Code_OK;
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
	__x86_print_machine_context (&ctx->machine_context);
	__x86_print_machine_code_dump(&ctx->machine_context, CODE_TRACE_DUMP_LEN);
	__x86_print_stack_dump (&ctx->machine_context, STACK_TRACE_DUMP_LEN);
	__x86_print_function_callstack_backtrace (ctx);
}

static inline void print_header(const char* fmt, ...)
{
	va_list args;

	printf(__CONSOLE_ENDL "!!! Kernel exception occurred during multiprocessor bootstrap." __CONSOLE_ENDL "!!! (Refer to `architectures/x86/documentation/Exceptions_Description' for more information.)\n");

	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);

	puts(__CONSOLE_ENDL);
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
__arch_x86_install_mpboot_exception_handlers (__arch_x86_idt_descriptor_t *const idt_table)
{
	debug_printf_function_trace("idt_table=%p", idt_table);

	function_precondition ( idt_table != NULL );

	__arch_x86_idt_descriptor_t idt_desc;

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_trapfault_DE_DivideError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_DE_DivideError, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_trap_DB_Debug_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_DB_Debug, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_NMI_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_NMI, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_trap_BP_Breakpoint_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_BP_Trap_Breakpoint, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_trap_OF_Overflow_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_OF_Trap_Overflow, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_trap_BR_BOUND_range_exceeded_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_BR_Trap_BOUNDRangeExceeded, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_UD_InvalidOpcode_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_UD_Fault_InvalidOpcode, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_NM_DeviceNotAvailable_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_NM_Fault_DeviceNotAvailable, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_abort_DF_DoubleFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_DF_Abort_DoubleFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_abort_CoprocessorError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_CoprocessorError, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_TS_InvalidTSS_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_TS_Fault_InvalidTSS, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_NP_SegmentNotPresent_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_NP_Fault_SegmentNotPresent, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_SS_StackFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_SS_Fault_StackFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_GP_GeneralProtectionFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_GP_Fault_GeneralProtectionFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_PF_PageFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_PF_Fault_PageFault, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_MF_FPUError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_MF_Fault_FPUError, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_AC_AlignmentCheck_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_AC_Fault_AlignmentCheck, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_abort_MC_MachineCheck_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_MC_Abort_MachineCheck, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_XM_SIMDFloatingPoint_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_XM_Fault_SIMDFloatingPoint, &idt_desc, idt_table);

	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_TRAP, IDT_DPL_KERNEL, IDT_IST_KERNEL,
												__arch_x86_mpboot_Exception_fault_VE_Virtualization_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_VE_Fault_Virtualization, &idt_desc, idt_table);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
__arch_x86_setup_mpboot_exceptions_handling (void)
{
	__arch_x86_install_mpboot_exception_handlers(__arch_x86_boot_idt_table);
	__arch_x86_setup_idt(__arch_x86_mpboot_idt_table, array_capacity(__arch_x86_mpboot_idt_table), &__arch_x86_mpboot_idt_pointer);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
