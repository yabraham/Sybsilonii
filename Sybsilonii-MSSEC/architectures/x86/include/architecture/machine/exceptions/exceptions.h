
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    exceptions.h                                                                    **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_EXCEPTIONS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_EXCEPTIONS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <machine/exceptions.h>
#ifndef __ASSEMBLY__
#	ifdef CONFIG_KERNEL_SYMBOLS
#		include <ksymbols.h>
#	endif /* CONFIG_KERNEL_SYMBOLS */
#endif /* __ASSEMBLY__ */

/* --------------------------------------------------------------------------------------------------- */

#define __arch_x86_CPU_FMT		"on CPU %u"
#ifdef CONFIG_KERNEL_SYMBOLS
#	define __arch_x86_PC_FMT		"(at PC %lxh)"
#else
#	define __arch_x86_PC_FMT		"at PC %lxh"
#endif /* CONFIG_KERNEL_SYMBOLS */
#define __arch_x86_FUNC_FMT	"%s()+%xh/%xh"

#ifdef CONFIG_KERNEL_SYMBOLS
#	define __arch_x86_DIVIDE_EXCEPTION_SYMS_PR_FMT		 		"Fatal error trying erroneous divide operation in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_DEBUG_EXCEPTION_SYMS_PR_FMT 				"Debug exception condition has been detected in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_NMI_EXCEPTION_SYMS_PR_FMT 					"NMI was asserted externally during execution in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_BREAKPOINT_EXCEPTION_SYMS_PR_FMT 		"Breakpoint instruction was executed in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_OVERFLOW_EXCEPTION_SYMS_PR_FMT 			"Overflow condition detected with INTO in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_BOUND_EXCEPTION_SYMS_PR_FMT 				"BOUND-range-exceeded fault occurred in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_INVALID_OPCODE_EXCEPTION_SYMS_PR_FMT 	"Invalid instruction opcode in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_DEV_NOT_READY_EXCEPTION_SYMS_PR_FMT		"Device not available fault occurred in " __arch_x86_FUNC_FMT " "__arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_DOUBLE_FAULT_EXCEPTION_SYMS_PR_FMT 		"Double fault exception has been detected in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_COPROCESSOR_EXCEPTION_SYMS_PR_FMT 		"Coprocessor page or segment violation in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_INVALID_TSS_EXCEPTION_SYMS_PR_FMT 		"Error related to a TSS occurred in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_SEGMENT_EXCEPTION_SYMS_PR_FMT 			"Segment fault occurred during execution in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_STACK_EXCEPTION_SYMS_PR_FMT 				"Stack fault occurred during execution in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_GPF_EXCEPTION_SYMS_PR_FMT 					"General protection fault in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_PAGE_FAULT_ACC_EXCEPTION_SYMS_PR_FMT	"Page fault while trying to access the virtual address %lxh%s%s%s%s%s%s%s in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_PAGE_FAULT_EX_EXCEPTION_SYMS_PR_FMT		"Page fault while trying to execute " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_FPU_EXCEPTION_SYMS_PR_FMT 					"FPU fault executing instruction in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_ALIGNMENT_EXCEPTION_SYMS_PR_FMT 			"Alignment error while executing instruction in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_MACHINE_CHECK_EXCEPTION_SYMS_PR_FMT		"Machine check abort while executing instruction in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_SIMD_EXCEPTION_SYMS_PR_FMT 				"SIMD instruction fault in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_VIRTUALIZATION_EXCEPTION_SYMS_PR_FMT	"Virtualization fault in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#	define __arch_x86_CONTROL_PROTECTION_SYMS_PR_FMT			"Control protection violation in " __arch_x86_FUNC_FMT " " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#endif /* CONFIG_KERNEL_SYMBOLS */

#define __arch_x86_DIVIDE_EXCEPTION_PR_FMT 				"Fatal error trying erroneous divide operation " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_DEBUG_EXCEPTION_PR_FMT 				"Debug exception condition has been detected " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_NMI_EXCEPTION_PR_FMT 					"NMI was asserted externally during execution " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_BREAKPOINT_EXCEPTION_PR_FMT 			"Breakpoint instruction was executed " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_OVERFLOW_EXCEPTION_PR_FMT 			"Overflow condition detected with INTO instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_BOUND_EXCEPTION_PR_FMT 				"BOUND-range-exceeded fault occurred " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_INVALID_OPCODE_EXCEPTION_PR_FMT		"Invalid instruction opcode " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_DEV_NOT_READY_EXCEPTION_PR_FMT		"Device not available fault occurred " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_DOUBLE_FAULT_EXCEPTION_PR_FMT 		"Double fault exception has been detected on " __arch_x86_CPU_FMT
#define __arch_x86_COPROCESSOR_EXCEPTION_PR_FMT 		"Coprocessor page or segment violation " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_INVALID_TSS_EXCEPTION_PR_FMT			"Error related to a TSS occurred " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_SEGMENT_EXCEPTION_PR_FMT 				"Segment fault occurred during execution " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_STACK_EXCEPTION_PR_FMT 				"Stack fault occurred during execution " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_GPF_EXCEPTION_PR_FMT 					"General protection fault caused by instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_PAGE_FAULT_ACC_EXCEPTION_PR_FMT		"Page fault while trying to access the virtual address %lxh by instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_PAGE_FAULT_EX_EXCEPTION_PR_FMT		"Page fault while trying to execute the instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_FPU_EXCEPTION_PR_FMT 					"FPU fault while executing instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_ALIGNMENT_EXCEPTION_PR_FMT 			"Alignment error while executing instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_MACHINE_CHECK_EXCEPTION_PR_FMT 		"Machine check abort while executing instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_SIMD_EXCEPTION_PR_FMT 					"SIMD instruction fault " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_VIRTUALIZATION_EXCEPTION_PR_FMT		"Virtualization fault " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT
#define __arch_x86_CONTROL_PROTECTION_PR_FMT				"Control protection violation by instruction " __arch_x86_PC_FMT " " __arch_x86_CPU_FMT

#ifndef __ASSEMBLY__

typedef enum __arch_x86_Machine_Context_Print_Selection {
	__arch_x86_MACHINE_CTX_PRINT_NONE					= 0,
	__arch_x86_MACHINE_CTX_PRINT_GPRS					= 0x1,
	__arch_x86_MACHINE_CTX_PRINT_DESCRIPTOR_REGS		= 0x2,
	__arch_x86_MACHINE_CTX_PRINT_CONTROL_REGS			= 0x4,
	__arch_x86_MACHINE_CTX_PRINT_DEBUG_REGS			= 0x8,
	__arch_x86_MACHINE_CTX_PRINT_ALL						= 0xff,
} __arch_x86_Machine_Context_Print_Selection_t;

extern void __x86_print_machine_context (const __arch_x86_machine_execution_context_t* machine_ctx, __arch_x86_Machine_Context_Print_Selection_t selection);
extern void __x86_print_machine_code_dump (const __arch_x86_machine_execution_context_t* machine_ctx, unsigned long len);
extern void __x86_print_stack_dump (const __arch_x86_machine_execution_context_t* machine_ctx, unsigned long len);
extern void __x86_print_function_callstack_backtrace (const __arch_x86_exception_context_t* ctx);

/*
 * ________________________________________________________________________________
 * Exception handlers -- entry point
 */

extern asmlinkage void __arch_x86_kernel_Exception_trapfault_DE_DivideError_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_trap_DB_Debug_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_NMI_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_trap_BP_Breakpoint_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_trap_OF_Overflow_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_abort_DF_DoubleFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_abort_CoprocessorError_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_SS_StackFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_PF_PageFault_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_MF_FPUError_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_abort_MC_MachineCheck_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_VE_Virtualization_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry (void) __asmlinkage;

/*
 * ________________________________________________________________________________
 * Exception handlers -- body
 */

extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_trapfault_DE_DivideError (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_trap_DB_Debug (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_NMI (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_trap_BP_Breakpoint (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_trap_OF_Overflow (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_UD_InvalidOpcode (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_abort_DF_DoubleFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_abort_CoprocessorError (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_TS_InvalidTSS (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_SS_StackFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_PF_PageFault (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_MF_FPUError (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_AC_AlignmentCheck (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_abort_MC_MachineCheck (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_VE_Virtualization (const __arch_x86_exception_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_exception_return_t __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation (const __arch_x86_exception_context_t* ctx) __asmlinkage;

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_EXCEPTIONS_H__ */
