
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/exceptions/exceptions_setup.c                                           **
 **  Description: This code initializes and sets up the kernel's exception handlers.              **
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
#include <memory-management/mm_percpu_memory.h>
#include <utilities/function_macros.h>
#include <console.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <printf.h>

#ifndef	CONFIG_STACK_TRACE_DUMP_LENGTH
#	define STACK_TRACE_DUMP_LEN	24
#else
#	define STACK_TRACE_DUMP_LEN	CONFIG_STACK_TRACE_DUMP_LENGTH
#endif /* CONFIG_STACK_TRACE_DUMP_LENGTH */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define IDT_TYPE_TRAP		__arch_x86_IDT_TYPE_TRAP
#define IDT_TYPE_INTERRUPT __arch_x86_IDT_TYPE_INTERRUPT

#define IDT_IST_KERNEL		__arch_x86_IDT_IST_KERNEL
#define IDT_IST_GENERAL		__arch_x86_IDT_IST_GENERAL
#define IDT_IST_MCE			__arch_x86_IDT_IST_MCE
#define IDT_IST_NMI			__arch_x86_IDT_IST_NMI
#define IDT_IST_DF			__arch_x86_IDT_IST_DF
#define IDT_IST_DB			__arch_x86_IDT_IST_DB

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void
__arch_x86_install_kernel_exception_handlers (__arch_x86_idt_descriptor_t* idt_table)
{
	debug_printf_function_trace("idt_table=%p", idt_table);

	function_precondition ( idt_table != NULL );

	__arch_x86_idt_descriptor_t idt_desc;

	/* #DE 0 - Divide Error Fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_trapfault_DE_DivideError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_TrapFault_DE_DivideError, &idt_desc, idt_table);

	/* #DB 1 - Debug Trap */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_DB,
												__arch_x86_kernel_Exception_trap_DB_Debug_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_DB_Debug, &idt_desc, idt_table);

	/* #NMI 2 - Non-Maskable Interrupt */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_NMI,
												__arch_x86_kernel_Exception_NMI_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_NMI, &idt_desc, idt_table);

	/* #BP 3 - INT3 instruction */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_trap_BP_Breakpoint_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_BP_Breakpoint, &idt_desc, idt_table);

	/* #OF 4 - Overflow trap */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_trap_OF_Overflow_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_OF_Overflow, &idt_desc, idt_table);

	/* #BR 5 - BOUND Range Exceeded fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Trap_BR_BOUNDRangeExceeded, &idt_desc, idt_table);

	/* #UD 6 - Invalid/Undefined opcode fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_UD_InvalidOpcode, &idt_desc, idt_table);

	/* #NM 7 - Device Not Available fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_NM_DeviceNotAvailable, &idt_desc, idt_table);

	/* #DF 8 - Double Fault abort */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_DF,
												__arch_x86_kernel_Exception_abort_DF_DoubleFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_DF_DoubleFault, &idt_desc, idt_table);

	/* 9 - Coprocessor error abort */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_abort_CoprocessorError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_CoprocessorError, &idt_desc, idt_table);

	/* #TS 10 - Invalid TSS descriptor */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_TS_InvalidTSS, &idt_desc, idt_table);

	/* #NP 11 - Segment Not Present fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_NP_SegmentNotPresent, &idt_desc, idt_table);

	/* #SS 12 - Stack-Segment Fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_SS_StackFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_SS_StackFault, &idt_desc, idt_table);

	/* #GP 13 - General Protection Fault (GPF) */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_GP_GeneralProtectionFault, &idt_desc, idt_table);

	/* #PF 14 - Page Fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_PF_PageFault_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_PF_PageFault, &idt_desc, idt_table);

	/* #MF 16 - x87 FPU Floating-Point Error fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_MF_FPUError_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_MF_FPUError, &idt_desc, idt_table);

	/* #AC 17 - Alignment Check fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_AC_AlignmentCheck, &idt_desc, idt_table);

	/* #MC 18 - Machine Check abort */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_MCE,
												__arch_x86_kernel_Exception_abort_MC_MachineCheck_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Abort_MC_MachineCheck, &idt_desc, idt_table);

	/* #XM 19 - SIMD Floating-Point Exception fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_XM_SIMDFloatingPoint, &idt_desc, idt_table);

	/* #VE 20 - Virtualization Exception fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_VE_Virtualization_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_VE_Virtualization, &idt_desc, idt_table);

	/* #CP 21 - Control Protection Violation Exception fault */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_GENERAL,
												__arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_X_Fault_CP_ControlProtection, &idt_desc, idt_table);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
__arch_x86_setup_kernel_exceptions_handling (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );
	function_precondition ( x86cpu->system_descriptors.kernel_idt_table != NULL );
	function_precondition ( x86cpu->system_descriptors.kernel_idt_pointer != NULL );
	function_precondition ( array_capacity(*x86cpu->system_descriptors.kernel_idt_table) >= CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS );

	__arch_x86_idt_descriptor_t *const idt_desc_table = (__arch_x86_idt_descriptor_t *) x86cpu->system_descriptors.kernel_idt_table;

	__arch_x86_install_kernel_exception_handlers(idt_desc_table);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
