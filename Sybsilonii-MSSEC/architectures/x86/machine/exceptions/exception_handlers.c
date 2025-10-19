
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/exceptions/exception_handlers.c                                         **
 **  Description: This code is the kernel's exception handlers.                                   **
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
 **  The following summarizes the possible exceptions on the x86/x86-64 architectures:            **
 **                                                                                               **
 **  VEC | Mnemonic | Description     | Type       | ECode | Source                               **
 **  ----+----------+-----------------+------------+-------+------------------------------------- **
 **   0  | #DE      | Divide Error    | Fault      | No    | DIV and IDIV instructions.           **
 **   1  | #DB      | Debug Exception | Fault/Trap | No    | Instruction/data/I/O breakpoints;    **
 **      |          |                 |            |       | single-step; and others.             **
 **   2  |   -      | NMI Interrupt   | Interrupt  | No    | Nonmaskable external interrupt.      **
 **   3  | #BP      | Breakpoint      | Trap       | No    | INT 3 instruction.                   **
 **   4  | #OF      | Overflow        | Trap       | No    | INTO instruction.                    **
 **   5  | #BR      | BOUND Range     | Fault      | No    | BOUND instruction.                   **
 **      |          | Exceeded        |            |       |                                      **
 **   6  | #UD      | Invalid Opcode  | Fault      | No    | UD2 instruction or reserved opcode.  **
 **      |          | Undefined Opcode|            |       |                                      **
 **   7  | #NM      | Device Not Ava- | Fault      | No    | Floating-Point or WAIT/FWAIT         **
 **      |          | ilable (No Math |            |       | instructions.                        **
 **      |          | Coprocessor)    |            |       |                                      **
 **   8  | #DF      | Double Fault    | Abort      | Yes   | Any instruction that can generate an **
 **      |          |                 |            | (zero)| exception, an NMI, or an INTR.       **
 **   9  | Coprocessor Segment Overrun| Fault      | No    | Floating-point instruction.          **
 **      | (reserved)                 |            |       |                                      **
 **   10 | #TS      | Invalid TSS     | Fault      | Yes   | Task switch or TSS access.           **
 **   11 | #NP      | Segment Not     | Fault      | Yes   | Loading segment registers or         **
 **      |          | Present         |            |       | accessing system segments.           **
 **   12 | #SS      | Stack-Segment   | Fault      | Yes   | Stack operations and SS register     **
 **      |          | Fault           |            |       | loads.                               **
 **   13 | #GP      | General         | Fault      | Yes   | Any memory reference and other       **
 **      |          | Protection      |            |       | protection checks.                   **
 **   14 | #PF      | Page Fault      | Fault      | Yes   | Any memory reference.                **
 **   16 | #MF      | x87 FPU         | Fault      | No    | x87 FPU floating-point or WAIT/FWAIT **
 **      |          | Floating-Point  |            |       | instruction.                         **
 **      |          | (Math Fault)    |            |       |                                      **
 **   17 | #AC      | Alignment Check | Fault      | Yes   | Any data reference in memory.        **
 **      |          |                 |            | (Zero)|                                      **
 **   18 | #MC      | Machine Check   | Abort      | No    | Error codes (if any) and source are  **
 **   19 | #XM      | SIMD Floating-  | Fault      | No    | model dependent SSE/SSE2/SSE3        **
 **      |          | Point Exception |            |       | floating-point instructions.         **
 **   20 | #VE      | Virtualization  | Fault      | No    | EPT violations.                      **
 **      |          | Exception       |            |       |                                      **
 **   21 | #CP      | Control-Flow    | Fault      | Yes   | Violation of the control flow        **
 **      |          | Protection      |            |       | enforcement technology constraints.  **
 **  -------------------------------------------------------------------------------------------- **
 **                                                                                               **
 **  The interrupts and exceptions are prioritized according to the table:                        **
 **                                                                                               **
 **              +----------------------------------------------------------------+               **
 **              |              |                                                 |               **
 **              |   Priority   | Description                                     |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Hardware Reset and Machine Checks               |               **
 **              |       1      | - RESET                                         |               **
 **              |              | - Machine Check                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Trap on Task Switch                             |               **
 **              |       2      | - T flag in TSS is set                          |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | External Hardware Interventions                 |               **
 **              |              | - FLUSH                                         |               **
 **              |       3      | - STOPCLK                                       |               **
 **              |              | - SMI                                           |               **
 **              |              | - INIT                                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Traps on the Previous Instruction               |               **
 **              |       4      | - Breakpoints                                   |               **
 **              |              | - Debug Trap Exceptions                         |               **
 **              +--------------+-------------------------------------------------+               **
 **              |       5      | Nonmaskable Interrupts                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |       6      | Maskable Hardware Interrupts                    |               **
 **              +--------------+-------------------------------------------------+               **
 **              |       7      | Code Breakpoint Fault                           |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Fetching Next Instruction           |               **
 **              |       8      | Code-Segment Limit Violation                    |               **
 **              |              | Code Page Fault                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Decoding the Next Instruction       |               **
 **              |       9      | Instruction length > 15 bytes                   |               **
 **              |              | Invalid Opcode                                  |               **
 **              |              | Coprocessor Not Available                       |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults on Executing an Instruction              |               **
 **              |              | Overflow                                        |               **
 **              |              | Bound error                                     |               **
 **              |              | Invalid TSS                                     |               **
 **              |              | Segment Not Present                             |               **
 **              |              | Stack fault                                     |               **
 **              |      10      | General Protection                              |               **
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
#include <architecture/kernel/tables.h>
#include <utilities/function_macros.h>
#include <syslogger.h>
#include <console.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <printf.h>

#ifndef	CONFIG_STACK_TRACE_DUMP_LENGTH
#	define STACK_TRACE_DUMP_LEN	0		/* The whole stack, from current SP until the bottom */
#else
#	define STACK_TRACE_DUMP_LEN	CONFIG_STACK_TRACE_DUMP_LENGTH
#endif /* CONFIG_STACK_TRACE_DUMP_LENGTH */

#ifndef	CONFIG_CODE_TRACE_DUMP_LENGTH
#	define CODE_TRACE_DUMP_LEN		8
#else
#	define CODE_TRACE_DUMP_LEN		CONFIG_STACK_TRACE_DUMP_LENGTH
#endif /* CONFIG_CODE_TRACE_DUMP_LENGTH */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_KERNEL_SYMBOLS
#	define _print_exception_subject(_name)																		\
	do {																													\
		const char* name = NULL;																					\
		unsigned int offset, size;																					\
		__format_offending_function(ctx->machine_context.ip, &name, &offset, &size);				\
		if ( name != NULL )																							\
			print_header(PREFIX __fmt_syms_ ## _name SUFFIX, __fmt_args_syms_ ## _name);			\
		else																												\
			print_header(PREFIX __fmt_nosyms_ ## _name SUFFIX, __fmt_args_nosyms_ ## _name);		\
	} while (0)
#else
#	define _print_exception_subject(_name)																		\
		print_header(PREFIX __fmt_nosyms_ ## _name SUFFIX, __fmt_args_nosyms_ ## _name)
#endif /* CONFIG_KERNEL_SYMBOLS */

#define JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER(_Exception)									\
	switch ( __sys_current_thread->type ) {														\
	case __sys_thread_type_SYSTEM:																	\
		DEBUG_EXCEPTION_SYSLOG(__debug_syslog_prefix, __arch_x86_DPL_SYSTEM_NAME);		\
		return __arch_x86_system_exception_ ## _Exception ## _handler(ctx);				\
	case __sys_thread_type_DRIVER:																	\
		DEBUG_EXCEPTION_SYSLOG(__debug_syslog_prefix, __arch_x86_DPL_DRIVER_NAME);		\
		return __arch_x86_driverland_exception_ ## _Exception ## _handler(ctx);			\
	case __sys_thread_type_KERNEL:																	\
	default:																									\
		DEBUG_EXCEPTION_SYSLOG(__debug_syslog_prefix, __arch_x86_DPL_KERNEL_NAME);		\
		break;																								\
	}

extern const phys_addr_t __sys_kernel_page_tables_physaddr;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                  _                          //
 //  |  █▓▒▒░░░ Exception handlers for System space (prototypes) ░░░▒▒▓█  |                         //
 //  V                                                                    V                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern __x86_exception_return_t __arch_x86_system_exception_DivideError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_Debug_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_NMI_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_Breakpoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_Overflow_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_BOUND_range_exceeded_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_InvalidOpcode_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_DeviceNotAvailable_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_DoubleFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_CoprocessorError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_InvalidTSS_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_SegmentNotPresent_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_StackFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_GeneralProtectionFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_PageFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_FPUError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_AlignmentCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_MachineCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_SIMDFloatingPoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_Virtualization_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_system_exception_ControlProtectionViolation_handler (const __arch_x86_exception_context_t* ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _                            //
 //  |  █▓▒▒░░░ Exception handlers for Driverland (prototypes) ░░░▒▒▓█  |                           //
 //  V                                                                  V                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern __x86_exception_return_t __arch_x86_driverland_exception_DivideError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Debug_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_NMI_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Breakpoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Overflow_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_BOUND_range_exceeded_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_InvalidOpcode_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_DeviceNotAvailable_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_DoubleFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_CoprocessorError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_InvalidTSS_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_SegmentNotPresent_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_StackFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_GeneralProtectionFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_PageFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_FPUError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_AlignmentCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_MachineCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_SIMDFloatingPoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Virtualization_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_ControlProtectionViolation_handler (const __arch_x86_exception_context_t* ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                              _                              //
 //  |  █▓▒▒░░░ Exception handlers for Userland (prototypes) ░░░▒▒▓█  |                             //
 //  V                                                                V                             //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern __x86_exception_return_t __arch_x86_userland_exception_DivideError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_Debug_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_NMI_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_Breakpoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_Overflow_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_BOUND_range_exceeded_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_InvalidOpcode_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_DeviceNotAvailable_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_DoubleFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_CoprocessorError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_InvalidTSS_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_SegmentNotPresent_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_StackFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_GeneralProtectionFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_PageFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_FPUError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_AlignmentCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_MachineCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_SIMDFloatingPoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_Virtualization_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_userland_exception_ControlProtectionViolation_handler (const __arch_x86_exception_context_t* ctx);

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

#define DEBUG_EXCEPTION_SYSLOG(_prefix_str, _privmode_name)																	\
	syslog_printf_error(_prefix_str " exception in " _privmode_name " on CPU #%u (%s). " __CONSOLE_ENDL,		\
							  cpu_index(__sys_current_cpu), cpu_name(__sys_current_cpu))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                   _                                                         //
 //  |  Exception handlers implementation  |                                                        //
 //  V                                     V                                                        //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trapfault_DE_DivideError
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Divide Error (#DE) Exception.
 *                 Divide Error (#DE) exception indicates the divisor operand for a DIV or IDIV instruction
 *                 is 0 or that the result cannot be represented in the number of bits specified for the
 *                 destination operand.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***********************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_trapfault_DE_DivideError (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_DivideError			__arch_x86_DIVIDE_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_DivideError		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_DivideError			__arch_x86_DIVIDE_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_DivideError	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix				"DEBUG: [DE#]: Divide error"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_DivideError_handler(ctx);

	_print_exception_subject(DivideError);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (DivideError);

#undef __debug_syslog_prefix
#undef __fmt_syms_DivideError
#undef __fmt_args_syms_DivideError
#undef __fmt_nosyms_DivideError
#undef __fmt_args_nosyms_DivideError

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_DB_Debug
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Debug (#DB) Exception.
 *                 Debug (#B) exception indicates that one or more of several debug-exception conditions
 *                 has been detected. Whether the exception is a fault or a trap depends on the condition.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 * Notes         : Hardware vendors may use the INT1 instruction for hardware debug.
 *                 For that reason, Intel recommends software vendors instead use the INT3 instruction for
 *                 software breakpoints.
 ***********************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_trap_DB_Debug (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_Debug			__arch_x86_DEBUG_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_Debug		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_Debug			__arch_x86_DEBUG_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_Debug	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix		"DEBUG: [DB#]: Debug"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_Debug_handler(ctx);

	_print_exception_subject(Debug);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (Debug);

#undef __debug_syslog_prefix
#undef __fmt_syms_Debug
#undef __fmt_args_syms_Debug
#undef __fmt_nosyms_Debug
#undef __fmt_args_nosyms_Debug

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_NMI
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Nonmaskable Interrupt (NMI).
 *                 The nonmaskable interrupt (NMI) is generated externally by asserting the processor’s NMI
 *                 pin or through an NMI request set by the I/O APIC to the local APIC.
 *                 This interrupt causes the NMI interrupt handler to be called.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***********************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_NMI (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_NMI			__arch_x86_NMI_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_NMI	name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_NMI		__arch_x86_NMI_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_NMI	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix	"DEBUG: NMI"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_NMI_handler(ctx);

	_print_exception_subject(NMI);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (NMI);

#undef __debug_syslog_prefix
#undef __fmt_syms_NMI
#undef __fmt_args_syms_NMI
#undef __fmt_nosyms_NMI
#undef __fmt_args_nosyms_NMI

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_BP_Breakpoint
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Breakpoint (#BP) Exception.
 *                 The Breakpoint (#BP) exception indicates that a breakpoint instruction (INT3, opcode CC)
 *                 was executed, causing a breakpoint trap to be generated.
 *                 Typically, a debugger sets a breakpoint by replacing the first opcode byte of an
 *                 instruction with the opcode for the INT3 instruction.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***********************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_trap_BP_Breakpoint (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_Breakpoint				__arch_x86_BREAKPOINT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_Breakpoint		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_Breakpoint			__arch_x86_BREAKPOINT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_Breakpoint	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix				"DEBUG: [BP#]: Breakpoint"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_Breakpoint_handler(ctx);

	_print_exception_subject(Breakpoint);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (Breakpoint);

#undef __debug_syslog_prefix
#undef __fmt_syms_Breakpoint
#undef __fmt_args_syms_Breakpoint
#undef __fmt_nosyms_Breakpoint
#undef __fmt_args_nosyms_Breakpoint

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_OF_Overflow
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Overflow (#OV) Exception.
 *                 The overflow (#OV) exception indicates that an overflow trap occurred when an INTO
 *                 instruction was executed. The INTO instruction checks the state of the OF flag in the
 *                 EFLAGS register. If the OF flag is set, an overflow trap is generated.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***********************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_trap_OF_Overflow (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_Overflow			__arch_x86_OVERFLOW_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_Overflow		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_Overflow			__arch_x86_OVERFLOW_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_Overflow	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix			"DEBUG: [OF#]: Overflow"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_Overflow_handler(ctx);

	_print_exception_subject(Overflow);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (Overflow);

#undef __debug_syslog_prefix
#undef __fmt_syms_Overflow
#undef __fmt_args_syms_Overflow
#undef __fmt_nosyms_Overflow
#undef __fmt_args_nosyms_Overflow

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 BOUND Range Exceeded (#BR) Exception.
 *                 The BOUND Range Exceeded (#BR) exception indicates that a BOUND-range-exceeded fault
 *                 occurred when a BOUND instruction was executed. The BOUND instruction checks that a
 *                 signed array index is within the upper and lower bounds of an array located in memory.
 *                 If the array index is not within the bounds of the array, a BOUND-range-exceeded fault
 *                 is generated.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***********************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_BOUND			__arch_x86_BOUND_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_BOUND		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_BOUND			__arch_x86_BOUND_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_BOUND	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix		"DEBUG: [BR#]: BOUND range exceeded"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_BOUND_range_exceeded_handler(ctx);

	_print_exception_subject(BOUND);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (BOUND_range_exceeded);

#undef __debug_syslog_prefix
#undef __fmt_syms_BOUND
#undef __fmt_args_syms_BOUND
#undef __fmt_nosyms_BOUND
#undef __fmt_args_nosyms_BOUND

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_UD_InvalidOpcode
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Invalid Opcode (#UD) Exception.
 *                 The Invalid Opcode (#UD) exception indicates an attempt to execute an invalid or reserved
 *                 opcode, or an attempt to execute an instruction with an operand type that is invalid for
 *                 its accompanying opcode.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_UD_InvalidOpcode (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_InvalidOpcode				__arch_x86_INVALID_OPCODE_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_InvalidOpcode		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_InvalidOpcode			__arch_x86_INVALID_OPCODE_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_InvalidOpcode	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix					"DEBUG: [UD#]: Invalid Opcode"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_InvalidOpcode_handler(ctx);

	_print_exception_subject(InvalidOpcode);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (InvalidOpcode);

#undef __debug_syslog_prefix
#undef __fmt_syms_InvalidOpcode
#undef __fmt_args_syms_InvalidOpcode
#undef __fmt_nosyms_InvalidOpcode
#undef __fmt_args_nosyms_InvalidOpcode

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Device Not Available (#NM) Exception.
 *                 The Device Not Available (#NM) exception indicates either conditions:
 *                  • The processor executed an x87 FPU floating-point instruction while the EM flag in
 *                    control register CR0 was set.
 *                  • The processor executed a WAIT/FWAIT instruction while the MP and TS flags of register
 *                    CR0 were set, regardless of the setting of the EM flag.
 *                  • The processor executed an x87 FPU, MMX, or SSE/SSE2/SSE3 instruction (with the exception
 *                    of MOVNTI, PAUSE, PREFETCHh, SFENCE, LFENCE, MFENCE, and CLFLUSH) while the TS flag in
 *                    control register CR0 was set and the EM flag is clear.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_DeviceNotAvailable			__arch_x86_DEV_NOT_READY_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_DeviceNotAvailable	name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_DeviceNotAvailable		__arch_x86_DEV_NOT_READY_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_DeviceNotAvailable	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix						"DEBUG: [NM#]: Device not available"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_DeviceNotAvailable_handler(ctx);

	_print_exception_subject(DeviceNotAvailable);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (DeviceNotAvailable);

#undef __debug_syslog_prefix
#undef __fmt_syms_DeviceNotAvailable
#undef __fmt_args_syms_DeviceNotAvailable
#undef __fmt_nosyms_DeviceNotAvailable
#undef __fmt_args_nosyms_DeviceNotAvailable

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_abort_DF_DoubleFault
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Double Fault (#DF) Exception.
 *                 The Double Fault (#DF) exception indicates that the processor detected a second exception
 *                 while calling an exception handler for a prior exception.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_abort_DF_DoubleFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_DoubleFault			__arch_x86_DOUBLE_FAULT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_DoubleFault		name, offset, size, cpu_index(ctx->cpu)
#define __fmt_nosyms_DoubleFault			__arch_x86_DOUBLE_FAULT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_DoubleFault	cpu_index(ctx->cpu)
#define __debug_syslog_prefix				"DEBUG: [DF#]: Double fault"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_DoubleFault_handler(ctx);

	_print_exception_subject(DoubleFault);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (DoubleFault);

#undef __debug_syslog_prefix
#undef __fmt_syms_DoubleFault
#undef __fmt_args_syms_DoubleFault
#undef __fmt_nosyms_DoubleFault
#undef __fmt_args_nosyms_DoubleFault

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_abort_CoprocessorError
 * -------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Coprocessor Error Exception.
 *                 The Coprocessor Error exception indicates that an Intel386 CPU-based systems with an
 *                 Intel 387 math coprocessor detected a page or segment violation.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_abort_CoprocessorError (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_CoprocessorError				__arch_x86_COPROCESSOR_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_CoprocessorError		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_CoprocessorError			__arch_x86_COPROCESSOR_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_CoprocessorError	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix						"DEBUG: Coprocessor error"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_CoprocessorError_handler(ctx);

	_print_exception_subject(CoprocessorError);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (CoprocessorError);

#undef __debug_syslog_prefix
#undef __fmt_syms_CoprocessorError
#undef __fmt_args_syms_CoprocessorError
#undef __fmt_nosyms_CoprocessorError
#undef __fmt_args_nosyms_CoprocessorError

	return Exception_Return_OK;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_TS_InvalidTSS
 * ------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Invalid TSS (#TS) Exception.
 *                 The Invalid TSS (#TS) exception indicates that there was an error related to a TSS.
 *                 Such an error might be detected during a task switch or during the execution of instructions
 *                 that use information from a TSS.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ****************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_TS_InvalidTSS (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_InvalidTSS				__arch_x86_INVALID_TSS_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_InvalidTSS		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_InvalidTSS			__arch_x86_INVALID_TSS_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_InvalidTSS	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix				"DEBUG: [TS#]: Invalid TSS"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_InvalidTSS_handler(ctx);

	_print_exception_subject(InvalidTSS);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (InvalidTSS);

#undef __debug_syslog_prefix
#undef __fmt_syms_InvalidTSS
#undef __fmt_args_syms_InvalidTSS
#undef __fmt_nosyms_InvalidTSS
#undef __fmt_args_nosyms_InvalidTSS

	return Exception_Return_OK;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent
 * ------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Segment Not Present (#NP) Exception.
 *                 The Segment Not Present (#NP) exception indicates that the present flag of a segment or
 *                 gate descriptor is clear. The processor can generate this exception during any of the
 *                 following operations:
 *                  • While attempting to load CS, DS, ES, FS, or GS registers. This situation can occur
 *                    while performing a task switch.
 *                  • While attempting to load the LDTR using an LLDT instruction. Detection of a not-present
 *                    LDT while loading the LDTR during a task switch operation causes an invalid-TSS (#TS)
 *                    to be generated.
 *                  • When executing the LTR instruction and the TSS is marked not present.
 *                  • While attempting to use a gate descriptor or TSS that is marked segment-not-present,
 *                    but is otherwise valid.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 *****************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_NP_SegmentNotPresent (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_SegmentNotPresent			__arch_x86_SEGMENT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_SegmentNotPresent		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_SegmentNotPresent			__arch_x86_SEGMENT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_SegmentNotPresent	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix						"DEBUG: [NP#]: Segment not present"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_SegmentNotPresent_handler(ctx);

	_print_exception_subject(SegmentNotPresent);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (SegmentNotPresent);

#undef __debug_syslog_prefix
#undef __fmt_syms_SegmentNotPresent
#undef __fmt_args_syms_SegmentNotPresent
#undef __fmt_nosyms_SegmentNotPresent
#undef __fmt_args_nosyms_SegmentNotPresent

	return Exception_Return_OK;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_SS_StackFault
 * ------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Stack Fault (#SS) Exception.
 *                 The Stack Fault (#SS) exception indicates that one of the following stack related conditions
 *                 was detected:
 *                  • A limit violation is detected during an operation that refers to the SS register.
 *                    The ENTER instruction generates this exception when there is not enough stack space
 *                    for allocating local variables.
 *                  • A not-present stack segment is detected when attempting to load the SS register.
 *                    This violation can occur during the execution of a task switch, a CALL instruction to a
 *                    different privilege level, a return to a different privilege level, an LSS instruction, or
 *                    a MOV or POP instruction to the SS register.
 *                  • A canonical violation is detected in 64-bit mode during an operation that reference memory
 *                    using the stack pointer register containing a non-canonical memory address.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_SS_StackFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_StackFault				__arch_x86_STACK_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_StackFault		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_StackFault			__arch_x86_STACK_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_StackFault	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix 			"DEBUG: [SS#]: Stack fault"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_StackFault_handler(ctx);

	_print_exception_subject(StackFault);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (StackFault);

#undef __debug_syslog_prefix
#undef __fmt_syms_StackFault
#undef __fmt_args_syms_StackFault
#undef __fmt_nosyms_StackFault
#undef __fmt_args_nosyms_StackFault

	return Exception_Return_OK;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault
 * -------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 General Protection (#GP) Exception.
 *                 The General Protection (#GP) exception indicates that the processor detected one of a class of
 *                 protection violations called “general-protection violations.” The conditions that cause this
 *                 exception to be generated comprise all the protection violations that do not cause other exceptions
 *                 to be generated (such as, invalid-TSS, segment-not-present, stack-fault, or page-fault exceptions).
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***********************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

	const unsigned long error_code = ctx->error_code;

#define __fmt_syms_GeneralProtectionFault				__arch_x86_GPF_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_GeneralProtectionFault		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_GeneralProtectionFault			__arch_x86_GPF_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_GeneralProtectionFault	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix					 			"DEBUG: [GP#]: General protection"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_GeneralProtectionFault_handler(ctx);

	_print_exception_subject(GeneralProtectionFault);

	printf("\r Fault code: %lxh" __CONSOLE_ENDL, error_code);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (GeneralProtectionFault);

#undef __debug_syslog_prefix
#undef __fmt_syms_GeneralProtectionFault
#undef __fmt_args_syms_GeneralProtectionFault
#undef __fmt_nosyms_GeneralProtectionFault
#undef __fmt_args_nosyms_GeneralProtectionFault

	return Exception_Return_OK;
}

/* ____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_PF_PageFault
 * -------------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Page Fault (#PF) Exception.
 *                 The Page Fault (#PF) exception indicates that, with paging enabled, the processor detected one of the
 *                 following conditions while using the page-translation mechanism to translate a linear address to a
 *                 physical address:
 *                  • The P (present) flag in a page-directory or page-table entry needed for the address translation is
 *                    clear, indicating that a page table or the page containing the operand is not present in physical
 *                    memory.
 *                  • The procedure does not have sufficient privilege to access the indicated page (that is, a procedure
 *                    running in user mode attempts to access a supervisor-mode page). If the SMAP flag is set in CR4, a
 *                    page fault may also be triggered by code running in supervisor mode that tries to access data at a
 *                    user-mode address. If either the PKE flag or the PKS flag is set in CR4, the protection-key rights
 *                    registers may cause page faults on data accesses to linear addresses with certain protection keys.
 *                  • Code running in user mode attempts to write to a read-only page. If the WP flag is set in CR0, the
 *                    page fault will also be triggered by code running in supervisor mode that tries to write to a
 *                    read-only page.
 *                  • An instruction fetch to a linear address that translates to a physical address in a memory page
 *                    with the execute-disable bit set. If the SMEP flag is set in CR4, a page fault will also be triggered
 *                    by code running in supervisor mode that tries to fetch an instruction from a user-mode address.
 *                  • One or more reserved bits in paging-structure entry are set to 1. See description below of RSVD error
 *                    code flag.
 *                  • A shadow-stack access is made to a page that is not a shadow-stack page.
 *                  • An enclave access violates one of the specified access-control requirements.
 *                    In this case, the exception is called an SGX-induced page fault. The processor uses the
 *                    error code (below) to distinguish SGX-induced page faults from ordinary page faults.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 *****************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_PF_PageFault (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

	const unsigned long error_code = ctx->error_code;
	char sizesz[32], offsetsz[32];

#define __fmt_syms_PageFault_ACC				__arch_x86_PAGE_FAULT_ACC_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_PageFault_ACC		ctx->machine_context.cr2, 																			\
															( var_name != NULL ) ? " (" : "",															\
															( var_name != NULL ) ? var_name : "",														\
															( var_offset > 0 ) ? "+" : "",																\
															( var_offset > 0 ) ? ulongtoats(var_offset, sizesz, sizeof(sizesz)) : "",		\
															( var_size > 0 ) ? "/" : "",																	\
															( var_size > 0 ) ? ulongtoats(var_size, offsetsz, sizeof(offsetsz)) : "",		\
															( var_name != NULL ) ? ")" : "",																\
														name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_PageFault_ACC			__arch_x86_PAGE_FAULT_ACC_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_PageFault_ACC	ctx->machine_context.cr2, ctx->machine_context.ip, cpu_index(ctx->cpu)

#define __fmt_syms_PageFault_EX				__arch_x86_PAGE_FAULT_EX_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_PageFault_EX		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_PageFault_EX			__arch_x86_PAGE_FAULT_EX_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_PageFault_EX		ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix					"DEBUG: [PF#]: Page fault"

#ifdef CONFIG_KERNEL_SYMBOLS
#	define _print_pagefault_subject(_name)																				\
	do {																															\
		const char* name = NULL;																							\
		unsigned int offset, size;																							\
		__format_offending_function(ctx->machine_context.ip, &name, &offset, &size);						\
		const char* var_name = NULL;																						\
		unsigned int var_offset, var_size;																				\
		__format_inaccessible_data(ctx->machine_context.cr2, &var_name, &var_offset, &var_size);		\
		if ( name != NULL )																									\
			print_header(PREFIX __fmt_syms_ ## _name SUFFIX, __fmt_args_syms_ ## _name);					\
		else																														\
			print_header(PREFIX __fmt_nosyms_ ## _name SUFFIX, __fmt_args_nosyms_ ## _name);				\
	} while (0)
#else
#	define _print_pagefault_subject(_name)																		\
		print_header(PREFIX __fmt_nosyms_ ## _name SUFFIX, __fmt_args_nosyms_ ## _name)
#endif /* CONFIG_KERNEL_SYMBOLS */

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_PageFault_handler(ctx);

	if ( x86_X_PAGEFAULT_ERROR_ID(error_code) == 1 )
		_print_pagefault_subject(PageFault_EX);
	else
		_print_pagefault_subject(PageFault_ACC);

	printf("\r %s %s %s%s%s%s%s%s by the %s thread ‘%s’ (tid %lu)" __CONSOLE_ENDL,
		x86_X_PAGEFAULT_ERROR_P(error_code)		 == 1	?	"Permission denied for"	: "No virtual address translation exist for",
		x86_X_PAGEFAULT_ERROR_ID(error_code)	 == 1	?	"instruction"				: "data",
		x86_X_PAGEFAULT_ERROR_ID(error_code)	 == 1	?	"execution"					:
			x86_X_PAGEFAULT_ERROR_WR(error_code) == 1	?	"write"						: "read",
		x86_X_PAGEFAULT_ERROR_ID(error_code)	 == 1	?	"" 							: " access",
		x86_X_PAGEFAULT_ERROR_RSVD(error_code)	 == 1	?	" with reserved bit"		: "",
		x86_X_PAGEFAULT_ERROR_PK(error_code)	 == 1	?	" with protection-key "	: "",
		x86_X_PAGEFAULT_ERROR_SGX(error_code)	 == 1	?	(x86_X_PAGEFAULT_ERROR_PK(error_code) == 1 ? "and " : "with ") : "",
		x86_X_PAGEFAULT_ERROR_SGX(error_code)	 == 1	?	"SGX violation"		:
		x86_X_PAGEFAULT_ERROR_PK(error_code)	 == 1 ? "violation" 					: "",
		thread_typename(__sys_current_thread),
		thread_name(__sys_current_thread),
		thread_tid(__sys_current_thread)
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

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (PageFault);

#undef _print_pagefault_subject
#undef __debug_syslog_prefix
#undef __fmt_syms_PageFault
#undef __fmt_args_syms_PageFault
#undef __fmt_nosyms_PageFault
#undef __fmt_args_nosyms_PageFault

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_MF_FPUError
 * ----------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x87 FPU Floating-Point Error (#MF) Exception.
 *                 The FPU Floating-Point Error (#FP) exception indicates that the x87 FPU has detected a floating-point
 *                 error. The NE flag in the register CR0 must be set for an interrupt 16 (floating-point error exception)
 *                 to be generated.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_MF_FPUError (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_FPUError			__arch_x86_FPU_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_FPUError		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_FPUError			__arch_x86_FPU_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_FPUError	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix			"DEBUG: [MF#]: FPU error"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_FPUError_handler(ctx);

	_print_exception_subject(FPUError);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (FPUError);

#undef __debug_syslog_prefix
#undef __fmt_syms_FPUError
#undef __fmt_args_syms_FPUError
#undef __fmt_nosyms_FPUError
#undef __fmt_args_nosyms_FPUError

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_AC_AlignmentCheck
 * ----------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Alignment Check (#AC) Exception.
 *                 The Alignment Check (#AC) exception indicates that the processor detected an unaligned memory operand
 *                 when alignment checking was enabled. Alignment checks are only carried out in data (or stack) accesses
 *                 (not in code fetches or system segment accesses).
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_AC_AlignmentCheck (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_AlignmentCheck			__arch_x86_ALIGNMENT_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_AlignmentCheck		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_AlignmentCheck			__arch_x86_ALIGNMENT_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_AlignmentCheck	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix					"DEBUG: [AC#]: Alignment check"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_AlignmentCheck_handler(ctx);

	_print_exception_subject(AlignmentCheck);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (AlignmentCheck);

#undef __debug_syslog_prefix
#undef __fmt_syms_AlignmentCheck
#undef __fmt_args_syms_AlignmentCheck
#undef __fmt_nosyms_AlignmentCheck
#undef __fmt_args_nosyms_AlignmentCheck

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_abort_MC_MachineCheck
 * ----------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Machine Check (#MC) Exception.
 *                 The Machine Check (#MC) exception indicates that the processor detected an internal machine error or a
 *                 bus error, or that an external agent detected a bus error.
 *                 The machine-check exception is model-specific.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_abort_MC_MachineCheck (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_MachineCheck			__arch_x86_MACHINE_CHECK_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_MachineCheck	name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_MachineCheck		__arch_x86_MACHINE_CHECK_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_MachineCheck	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix				"DEBUG: [MC#]: Machine check"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_MachineCheck_handler(ctx);

	_print_exception_subject(MachineCheck);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (MachineCheck);

#undef __debug_syslog_prefix
#undef __fmt_syms_MachineCheck
#undef __fmt_args_syms_MachineCheck
#undef __fmt_nosyms_MachineCheck
#undef __fmt_args_nosyms_MachineCheck

	return Exception_Return_OK;
}

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint
 * ------------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 SIMD Floating-Point (#XM) Exception.
 *                 The SIMD Floating-Point (#XM) exception indicates the processor has detected an SSE/SSE2/SSE3 SIMD
 *                 floating-point exception. The appropriate status flag in the MXCSR register must be set and the particular
 *                 exception unmasked for this interrupt to be generated.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 *****************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_SIMD				__arch_x86_SIMD_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_SIMD		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_SIMD			__arch_x86_SIMD_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_SIMD	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix		"DEBUG: [XM#]: SIMD floating point"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_SIMDFloatingPoint_handler(ctx);

	_print_exception_subject(SIMD);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (SIMDFloatingPoint);

#undef __debug_syslog_prefix
#undef __fmt_syms_SIMD
#undef __fmt_args_syms_SIMD
#undef __fmt_nosyms_SIMD
#undef __fmt_args_nosyms_SIMD

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_VE_Virtualization
 * ----------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Virtualization Error (#VE) Exception.
 *                 The Virtualization Error (#VE) exception indicates that the processor detected an EPT violation in VMX
 *                 non-root operation. Not all EPT violations cause virtualization exceptions.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_VE_Virtualization (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_VirtualizationError				__arch_x86_VIRTUALIZATION_EXCEPTION_SYMS_PR_FMT
#define __fmt_args_syms_VirtualizationError		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_VirtualizationError			__arch_x86_VIRTUALIZATION_EXCEPTION_PR_FMT
#define __fmt_args_nosyms_VirtualizationError	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix							"DEBUG: [VE#]: Virtualization"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_Virtualization_handler(ctx);

	_print_exception_subject(VirtualizationError);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (Virtualization);

#undef __debug_syslog_prefix
#undef __fmt_syms_VirtualizationError
#undef __fmt_args_syms_VirtualizationError
#undef __fmt_nosyms_VirtualizationError
#undef __fmt_args_nosyms_VirtualizationError

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation
 * ----------------------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Description   : The procedure handler for the x86 Control Protection Violation (#CP) Exception.
 *                 The Control Protection Violation (#CP) exception indicates a control flow transfer attempt violated the
 *                 control flow enforcement technology (CET) constraints.
 *                 (From the Intel's 64 and IA-32 Architecture Software Developer's Manual)
 ***************************************************************************************************************************/

extern asmlinkage __x86_exception_return_t
__arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation (const __arch_x86_exception_context_t *const ctx)
{
	function_precondition ( ctx != NULL );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_segment_cs() & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_KERNEL );
	function_precondition ( SEGMENT_SELECTOR_IDX(__arch_x86_read_segment_cs()) == GDT_ENTRY_KERNEL_CS_IDX );

#define __fmt_syms_ControlProtectionViolation			__arch_x86_CONTROL_PROTECTION_SYMS_PR_FMT
#define __fmt_args_syms_ControlProtectionViolation		name, offset, size, ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __fmt_nosyms_ControlProtectionViolation			__arch_x86_CONTROL_PROTECTION_PR_FMT
#define __fmt_args_nosyms_ControlProtectionViolation	ctx->machine_context.ip, cpu_index(ctx->cpu)
#define __debug_syslog_prefix									"DEBUG: [CP#]: Control protection violation"

	if ( __sys_current_thread->type == __sys_thread_type_USER )
		return __arch_x86_userland_exception_ControlProtectionViolation_handler(ctx);

	_print_exception_subject(ControlProtectionViolation);
	print_exception_context(ctx);
	print_footer();

	JUMP_TO_EXECUTION_MODE_SPECIFIC_HANDLER (ControlProtectionViolation);

#undef __debug_syslog_prefix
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

static inline void print_exception_context (const __arch_x86_exception_context_t *const ctx)
{
	__x86_print_machine_context(&ctx->machine_context, __arch_x86_MACHINE_CTX_PRINT_ALL);
	__x86_print_machine_code_dump(&ctx->machine_context, CODE_TRACE_DUMP_LEN);
	__x86_print_stack_dump(&ctx->machine_context, STACK_TRACE_DUMP_LEN);
	__x86_print_function_callstack_backtrace (ctx);
}

static inline void print_header (const char* fmt, ...)
{
	va_list args;

	puts(__CONSOLE_ENDL "                            __███__" __CONSOLE_ENDL
		  "\r                             (o o) " __CONSOLE_ENDL);
	puts("\r________________________.ooOO_(_)_OOoo._______________________________________________ \\o  ___________________________ " __CONSOLE_ENDL);
	puts("\r######################################################################################  \\o ########################### \r" __CONSOLE_ENDL __CONSOLE_ENDL);

	puts(PREFIX "\r                                                                                                                      \r" SUFFIX);

	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);

	puts(__CONSOLE_ENDL);
}

static inline void print_footer (void)
{
	puts(__CONSOLE_ENDL " |" __CONSOLE_ENDL "  \\_____________ o\\   ____________________________________________________________________________ o\\ _____________##__ " __CONSOLE_ENDL);
	puts("\r                   \\o                                                                                \\o            ##   " __CONSOLE_ENDL);
	puts(__CONSOLE_ENDL " (!) (Refer to `architectures/x86/documentation/Exceptions_Description' for more information.)" __CONSOLE_ENDL __CONSOLE_ENDL);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
