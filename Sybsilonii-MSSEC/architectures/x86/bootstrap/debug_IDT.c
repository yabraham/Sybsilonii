
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    debug_IDT_setup.c                                                               **
 **  Description: This code sets up the boot IDT for debugging purposes during bootstrap.         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the boot IDT (Interrupt Descriptor Table) to be able to respond to faults  **
 **  and aborts exceptions that may produced during the bootstrap execution phase.                **
 **  This code does NOT handle external hardware interrupts which are masked during the bootstrap **
 **  process.                                                                                     **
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

#include <error-handling/error.h>
#include <system/configuration.h>
#include <architecture/check_arch.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/descriptors.h>
#include <architecture/boot/boot_segments.h>
#include <architecture/boot/mmu.h>
#include <architecture/machine/execution_contexts.h>
#include <utilities/alignment.h>
#include <utilities/function_macros.h>
#include "include/utilities.h"
#include "include/console.h"

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define IDT_TYPE_TRAP		 __arch_x86_IDT_TYPE_TRAP

static inline void add_idt_descriptor_8byte
	(size_t index, const __arch_x86_idt_descriptor_8byte_t* idt_desc, __arch_x86_idt_descriptor_8byte_t* idt_table);
static inline void install_idt_handlers (__arch_x86_idt_descriptor_8byte_t* idt_table);

/*
 * ________________________________________________________________________________
 * Boot debug exception handlers:
 */

extern asmlinkage void __x86_boot_Exception_trapfault_DE_DivideError (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_trap_DB_Debug (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_NMI (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_trap_BP_Breakpoint (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_trap_OF_Overflow (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_trap_BR_BOUND_range_exceeded (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_UD_InvalidOpcode (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_NM_DeviceNotAvailable (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_abort_DF_DoubleFault (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_abort_CoprocessorError (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_TS_InvalidTSS (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_NP_SegmentNotPresent (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_SS_StackFault (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_GP_GeneralProtectionFault (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_PF_PageFault (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_MF_FPUError (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_AC_AlignmentCheck (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_abort_MC_MachineCheck (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_XM_SIMDFloatingPoint (void) __asmlinkage;
extern asmlinkage void __x86_boot_Exception_fault_VE_Virtualization (void) __asmlinkage;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                                          //
 //  |  Debug boot-time Interrupt Descriptor Table (IDT)  |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

__arch_x86_idt_descriptor_8byte_t alignas(16) __debug_idt_table[] = {

	[x86_X_TrapFault_DE_DivideError]			 = { 0 },	/* Divide error (e.g. Divide-by-Zero) (#DE) */
	[x86_X_Trap_DB_Debug]						 = { 0 },	/* Debug (#DB) */
	[x86_X_NMI]										 = { 0 },	/* Non-maskable Interrupt (#NMI) */
	[x86_X_Trap_BP_Breakpoint]					 = { 0 },	/* Breakpoint (#BP) */
	[x86_X_Trap_OF_Overflow]					 = { 0 },	/* Overflow (#OF) */
	[x86_X_Trap_BR_BOUNDRangeExceeded]		 = { 0 },	/* Bound Range Exceeded (#BR) */
	[x86_X_Fault_UD_InvalidOpcode]			 = { 0 },	/* Invalid Opcode (#UD) */
	[x86_X_Fault_NM_DeviceNotAvailable]		 = { 0 },	/* Device Not Available (#NM) */
	[x86_X_Abort_DF_DoubleFault]				 = { 0 },	/* Double Fault (#DF) */
	[x86_X_Abort_CoprocessorError]			 = { 0 },	/* Coprocessor Segment Overrun */
	[x86_X_Fault_TS_InvalidTSS]				 = { 0 },	/* Invalid TSS (#TS) */
	[x86_X_Fault_NP_SegmentNotPresent]		 = { 0 },	/* Segment Not Present (#NP) */
	[x86_X_Fault_SS_StackFault]				 = { 0 },	/* Stack Fault (#SS) */
	[x86_X_Fault_GP_GeneralProtectionFault] = { 0 },	/* General Protection Fault (#GP) */
	[x86_X_Fault_PF_PageFault]					 = { 0 },	/* Page Fault (#PF) */
	[x86_X_Fault_MF_FPUError]					 = { 0 },	/* Floating Point X (#MF) */
	[x86_X_Fault_AC_AlignmentCheck]			 = { 0 },	/* Alignment Check X (#AC) */
	[x86_X_Abort_MC_MachineCheck]				 = { 0 },	/* Machine Check X (#MC) */
	[x86_X_Fault_XM_SIMDFloatingPoint]		 = { 0 },	/* SIMD Floating Point X (#XM) */
	[x86_X_Fault_VE_Virtualization]			 = { 0 },	/* Virtualization X (#VE) */

};

__arch_x86_idt_descriptor_pointer_t alignas(16)	__debug_idt_pointer;
const size_t												__debug_idt_size = array_capacity(__debug_idt_table);
__arch_x86_machine_execution_context_t				__machine_context;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
add_idt_descriptor_8byte (size_t index, const __arch_x86_idt_descriptor_8byte_t* idt_desc, __arch_x86_idt_descriptor_8byte_t* idt_table)
{
	function_precondition ( idt_desc != NULL );
	function_precondition ( idt_table != NULL );
	idt_table[index] = *idt_desc;
}

static inline void
install_idt_handlers (__arch_x86_idt_descriptor_8byte_t* table)
{
	function_precondition ( table != NULL );

	__arch_x86_idt_descriptor_8byte_t idt_desc;

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_trapfault_DE_DivideError, &idt_desc);
	add_idt_descriptor_8byte(x86_X_TrapFault_DE_DivideError, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_trap_DB_Debug, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Trap_DB_Debug, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_NMI, &idt_desc);
	add_idt_descriptor_8byte(x86_X_NMI, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_trap_BP_Breakpoint, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Trap_BP_Breakpoint, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_trap_OF_Overflow, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Trap_OF_Overflow, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_trap_BR_BOUND_range_exceeded, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Trap_BR_BOUNDRangeExceeded, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_UD_InvalidOpcode, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_UD_InvalidOpcode, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_NM_DeviceNotAvailable, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_NM_DeviceNotAvailable, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_abort_DF_DoubleFault, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Abort_DF_DoubleFault, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_abort_CoprocessorError, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Abort_CoprocessorError, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_TS_InvalidTSS, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_TS_InvalidTSS, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_NP_SegmentNotPresent, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_NP_SegmentNotPresent, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_SS_StackFault, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_SS_StackFault, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_GP_GeneralProtectionFault, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_GP_GeneralProtectionFault, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_PF_PageFault, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_PF_PageFault, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_MF_FPUError, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_MF_FPUError, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_AC_AlignmentCheck, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_AC_AlignmentCheck, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_abort_MC_MachineCheck, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Abort_MC_MachineCheck, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_XM_SIMDFloatingPoint, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_XM_SIMDFloatingPoint, &idt_desc, table);

	__arch_x86_create_8byte_idt_descriptor(__BOOT_PMODE_CS, IDT_TYPE_TRAP, 0, __x86_boot_Exception_fault_VE_Virtualization, &idt_desc);
	add_idt_descriptor_8byte(x86_X_Fault_VE_Virtualization, &idt_desc, table);
}

extern void
__arch_x86_setup_boot_debug_idt (void)
{
	install_idt_handlers(__debug_idt_table);
	__debug_idt_pointer.size = sizeof(__debug_idt_table) - 1;
	const void *const debug_idt_ptr = &__debug_idt_table;
	memcpy(&__debug_idt_pointer.base, &debug_idt_ptr, sizeof(void*));	/* copy byte-wise because .base is not aligned */
}

extern void
__x86_print_machine_context (const __arch_x86_machine_execution_context_t* ctx)
{
	printf(__CONSOLE_ENDL " General-purpose registers: " __CONSOLE_ENDL);
	printf(
		"  EAX:%8.8lxh EBX:%8.8lxh ECX:%8.8lxh EDX:%8.8lxh" __CONSOLE_ENDL
		"  ESP:%8.8lxh EBP:%8.8lxh ESI:%8.8lxh EDI:%8.8lxh" __CONSOLE_ENDL,
		__machine_context.ax, __machine_context.bx, __machine_context.cx, __machine_context.dx,
		__machine_context.sp, __machine_context.bp, __machine_context.si, __machine_context.di);
	printf(__CONSOLE_ENDL " Special-purpose and segment registers: " __CONSOLE_ENDL);
	printf(
		"   CS:%8.4lxh  SS:%8.4lxh  DS:%8.4lxh  ES:%8.4lxh" __CONSOLE_ENDL
		"   FS:%8.4lxh  GS:%8.4lxh" __CONSOLE_ENDL
		"             EFLAGS:%8.8lxh" __CONSOLE_ENDL,
		__machine_context.cs, __machine_context.ss, __machine_context.ds, __machine_context.es,
		__machine_context.fs, __machine_context.gs,
		__machine_context.flags);
#ifdef CONFIG_BOOTSTRAP_DEBUG
	printf(__CONSOLE_ENDL " Descriptor registers: " __CONSOLE_ENDL);
	printf("  GDTR:%12.12llxh    IDTR:%12.12llxh    LDTR:%12.12llxh" __CONSOLE_ENDL,
		__machine_context.gdtr, __machine_context.idtr, __machine_context.ldtr);
	printf(__CONSOLE_ENDL " Control registers: " __CONSOLE_ENDL);
	printf("  CR0:%8.8lxh CR2:%8.8lxh CR3:%8.8lxh CR4:%8.8lxh" __CONSOLE_ENDL,
		__machine_context.cr0, __machine_context.cr2, __machine_context.cr3, __machine_context.cr4);
#endif /* CONFIG_BOOTSTRAP_DEBUG */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
