
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/idt/include/exceptions.h                                                   **
 **  Description: This file contains the prototypes for the x86 exception handlers.               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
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
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_BOOT_TIME_EXCEPTIONS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_BOOT_TIME_EXCEPTIONS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <machine/exceptions.h>
#include "boot_idt_table.h"

#ifndef __ASSEMBLY__

extern void __x86_print_machine_context (const __arch_x86_machine_execution_context_t* machine_ctx, __arch_x86_Machine_Context_Print_Selection_t selection);
extern void __x86_print_machine_code_dump (const __arch_x86_machine_execution_context_t* machine_ctx, unsigned long len);
extern void __x86_print_stack_dump (const __arch_x86_machine_execution_context_t* machine_ctx, unsigned long len);
extern void __x86_print_function_callstack_backtrace (const __arch_x86_exception_context_t* ctx);

/*
 * ________________________________________________________________________________
 * Exception handlers -- entry point
 */

extern asmlinkage void __arch_x86_boot_Exception_trapfault_DE_DivideError_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_trap_DB_Debug_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_NMI_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_trap_BP_Breakpoint_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_trap_OF_Overflow_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_abort_DF_DoubleFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_abort_CoprocessorError_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_TS_InvalidTSS_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_SS_StackFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_PF_PageFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_MF_FPUError_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_abort_MC_MachineCheck_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_boot_Exception_fault_VE_Virtualization_entry (void) __asmlinkage;

/*
 * ________________________________________________________________________________
 * Exception handlers -- body
 */

extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_trapfault_DE_DivideError (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_trap_DB_Debug (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_NMI (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_trap_BP_Breakpoint (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_trap_OF_Overflow (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_UD_InvalidOpcode (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_abort_DF_DoubleFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_abort_CoprocessorError (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_TS_InvalidTSS (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_NP_SegmentNotPresent (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_SS_StackFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_PF_PageFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_MF_FPUError (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_AC_AlignmentCheck (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_abort_MC_MachineCheck (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_boot_Exception_fault_VE_Virtualization (const __arch_x86_exception_context_t* ctx) __asmlinkage;

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_BOOT_TIME_EXCEPTIONS_H__ */
