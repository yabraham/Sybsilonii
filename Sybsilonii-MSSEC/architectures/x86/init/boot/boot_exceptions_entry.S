
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/boot/boot_exceptions_entry.S                                               **
 **  Description: This is the boot's exception handlers entry point for x86 architecture.         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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

#include <assembler.h>
#include <architecture/assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/system.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/bios.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

	.extern __arch_x86_boot_Exception_trapfault_DE_DivideError
	.extern __arch_x86_boot_Exception_trap_DB_Debug
	.extern __arch_x86_boot_Exception_NMI
	.extern __arch_x86_boot_Exception_trap_BP_Breakpoint
	.extern __arch_x86_boot_Exception_trap_OF_Overflow
	.extern __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded
	.extern __arch_x86_boot_Exception_fault_UD_InvalidOpcode
	.extern __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable
	.extern __arch_x86_boot_Exception_abort_DF_DoubleFault
	.extern __arch_x86_boot_Exception_abort_CoprocessorError
	.extern __arch_x86_boot_Exception_fault_TS_InvalidTSS
	.extern __arch_x86_boot_Exception_fault_NP_SegmentNotPresent
	.extern __arch_x86_boot_Exception_fault_SS_StackFault
	.extern __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault
	.extern __arch_x86_boot_Exception_fault_PF_PageFault
	.extern __arch_x86_boot_Exception_fault_MF_FPUError
	.extern __arch_x86_boot_Exception_fault_AC_AlignmentCheck
	.extern __arch_x86_boot_Exception_abort_MC_MachineCheck
	.extern __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint
	.extern __arch_x86_boot_Exception_fault_VE_Virtualization
	.extern __sys_kernel_page_tables_physaddr

	.section .text, "ax", @progbits
	.align 8

#ifdef __x86_64__
#	define IRET	iretq
#else
#	define IRET iret
#endif /* __x86_64__ */

/*
 *              x86-32 (i386)                 x86-64 (IA32e)
 *      ___________________________     ___________________________
 *     |                           |   |                           |
 *     |            ...            |   |            ...            |
 *      ___________________________     ___________________________
 *     |                           |   |                           |
 * +20 |    Stack Segment (SS)     |   |    Stack Segment (SS)     | +40
 *     |___________________________|   |___________________________|
 *     |                           |   |                           |
 * +16 |    Stack Pointer (ESP)    |   |     Stack Pointer (RSP)   | +32
 *     |___________________________|   |___________________________|
 *     |                           |   |                           |
 * +12 |        Flags (ESP)        |   |      Flags (RFLAGS)       | +24
 *     |___________________________|   |___________________________|
 *     |                           |   |                           |
 *  +8 |     Code Segment (CS)     |   |     Code Segment (CS)     | +16
 *     |___________________________|   |___________________________|
 *     |                           |   |                           |
 *  +4 | Instruction Pointer (ESP) |   | Instruction Pointer (RIP) | +8
 *     |___________________________|   |___________________________|
 *     |                           |   |                           |
 *     |        Error Code         |   |       Error Code          | +__x86_EXCPTCTX_size + 8(on i386)/16(on 64)
 *     |___________________________|   |___________________________| <--- Stack Pointer (SP) after transfer to handler
 *     |                           |   |                           |
 *     |    Stack Pointer (ESP)    |   |    Stack Pointer (RSP)    |
 *     |___________________________|   |___________________________|
 *     |                           |   |                           |
 *     |            EDI            |   |           RDI             |
 *     |___________________________|   |___________________________| +__x86_EXCPTCTX_size
 *     |                           |   |                           |
 *     |                           |   |                           |
 *     |                           |   |                           |
 *     |    __x86_EXCPTCTX_size    |   |                           |
 *     |                           |   |                           |
 *     |                           |   |   __x86_EXCPTCTX_size     |
 *     |___________________________|   |                           |
 *                                     |                           |
 *                                     |                           |
 *                                     |                           |
 *                                     |___________________________|	0 <--- Stack Pointer (SP) after transfer to C handler
 */

#define BOOT_EXCEPTION_PROLOGUE_PREFIX																				\
	push	%reg_sp																										;	\
	push	%reg_di																										;	\
	sub	$__x86_EXCPTCTX_size, %reg_sp																			;	\
	mov	%reg_sp, %reg_di																							;	\
	push	%reg_di					/* save caller-save register */											;	\
	push	%reg_si					/* save caller-save register */											;	\
	push	%reg_ax					/* save caller-save register */											;	\
	push	%reg_cx					/* save caller-save register */											;	\
	push	%reg_dx					/* save caller-save register */											;	\
	/* Restore the kernel address space (load its page tables) */										;	\
	mov	(__sys_kernel_page_tables_physaddr), %reg_dx														;	\
	mov	%reg_dx, %cr3																								;	\
	mov	(%reg_sp), %reg_dx																						;	\
	/* Save the current execution context */																	;	\
	call	__arch_x86_save_exception_context																	;	\
	pop	%reg_dx					/* restore caller-save register */										;	\
	pop	%reg_cx					/*	restore caller-save register */										;	\
	pop	%reg_ax					/*	restore caller-save register */										;	\
	pop	%reg_si					/*	restore caller-save register */										;	\
	pop	%reg_di					/*	restore caller-save register */										;	\
	mov	__x86_EXCPTCTX_size(%reg_sp), %reg_ax																;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_di)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_size + __x86_register_size)(%reg_sp), %reg_ax								;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_sp)(%reg_di)		;	\
	__arch_x86_asm_return_current_cpu_macro(%reg_ax)														;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_cpu + __x86_CTXFRM_OFFSET_sp)(%reg_di)

#define BOOT_EXCEPTION_PROLOGUE																						\
	BOOT_EXCEPTION_PROLOGUE_PREFIX																				;	\
	mov	(__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ax)(%reg_di), %reg_ax

#define BOOT_EXCEPTION_SAVED_PC_PROLOGUE																			\
	BOOT_EXCEPTION_PROLOGUE_PREFIX																				;	\
	mov	(__x86_EXCPTCTX_size + 2 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ip)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ax)(%reg_di), %reg_ax

#define BOOT_EXCEPTION_ERROR_CODE_PROLOGUE																		\
	BOOT_EXCEPTION_PROLOGUE_PREFIX																				;	\
	mov	(__x86_EXCPTCTX_size + 6 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_sp)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_size + 5 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_flags)(%reg_di)	;	\
	mov	(__x86_EXCPTCTX_size + 3 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ip)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_size + 2 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, __x86_EXCPTCTX_OFFSET_error_code(%reg_di)												;	\
	mov	(__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ax)(%reg_di), %reg_ax

#define BOOT_EXCEPTION_NO_SAVE_PROLOGUE		\
	BOOT_EXCEPTION_PROLOGUE

#define BOOT_EXCEPTION_EPILOGUE					\
	add	$__x86_EXCPTCTX_size, %reg_sp		;	\
	jmp	__arch_x86_exception_halt			;	\
	IRET

	.globl __arch_x86_boot_Exception_trapfault_DE_DivideError_entry
	.type __arch_x86_boot_Exception_trapfault_DE_DivideError_entry, @function
__arch_x86_boot_Exception_trapfault_DE_DivideError_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_trapfault_DE_DivideError
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_trapfault_DE_DivideError_entry, . - __arch_x86_boot_Exception_trapfault_DE_DivideError_entry

	.globl __arch_x86_boot_Exception_trap_DB_Debug_entry
	.type __arch_x86_boot_Exception_trap_DB_Debug_entry, @function
__arch_x86_boot_Exception_trap_DB_Debug_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_trap_DB_Debug
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_trap_DB_Debug_entry, . - __arch_x86_boot_Exception_trap_DB_Debug_entry

	.globl __arch_x86_boot_Exception_NMI_entry
	.type __arch_x86_boot_Exception_NMI_entry, @function
__arch_x86_boot_Exception_NMI_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_NMI
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_NMI_entry, . - __arch_x86_boot_Exception_NMI_entry

	.globl __arch_x86_boot_Exception_trap_BP_Breakpoint_entry
	.type __arch_x86_boot_Exception_trap_BP_Breakpoint_entry, @function
__arch_x86_boot_Exception_trap_BP_Breakpoint_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_trap_BP_Breakpoint
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_trap_BP_Breakpoint_entry, . - __arch_x86_boot_Exception_trap_BP_Breakpoint_entry

	.globl __arch_x86_boot_Exception_trap_OF_Overflow_entry
	.type __arch_x86_boot_Exception_trap_OF_Overflow_entry, @function
__arch_x86_boot_Exception_trap_OF_Overflow_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_trap_OF_Overflow
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_trap_OF_Overflow_entry, . - __arch_x86_boot_Exception_trap_OF_Overflow_entry

	.globl __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry
	.type __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry, @function
__arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry, . - __arch_x86_boot_Exception_trap_BR_BOUND_range_exceeded_entry

	.globl __arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry
	.type __arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry, @function
__arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_fault_UD_InvalidOpcode
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry, . - __arch_x86_boot_Exception_fault_UD_InvalidOpcode_entry

	.globl __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry
	.type __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry, @function
__arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_fault_NM_DeviceNotAvailable
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry, . - __arch_x86_boot_Exception_fault_NM_DeviceNotAvailable_entry

	.globl __arch_x86_boot_Exception_abort_DF_DoubleFault_entry
	.type __arch_x86_boot_Exception_abort_DF_DoubleFault_entry, @function
__arch_x86_boot_Exception_abort_DF_DoubleFault_entry:
	BOOT_EXCEPTION_NO_SAVE_PROLOGUE
	call	__arch_x86_boot_Exception_abort_DF_DoubleFault
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_abort_DF_DoubleFault_entry, . - __arch_x86_boot_Exception_abort_DF_DoubleFault_entry

	.globl __arch_x86_boot_Exception_abort_CoprocessorError_entry
	.type __arch_x86_boot_Exception_abort_CoprocessorError_entry, @function
__arch_x86_boot_Exception_abort_CoprocessorError_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_abort_CoprocessorError
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_abort_CoprocessorError_entry, . - __arch_x86_boot_Exception_abort_CoprocessorError_entry

	.globl __arch_x86_boot_Exception_fault_TS_InvalidTSS_entry
	.type __arch_x86_boot_Exception_fault_TS_InvalidTSS_entry, @function
__arch_x86_boot_Exception_fault_TS_InvalidTSS_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_fault_TS_InvalidTSS
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_TS_InvalidTSS_entry, . - __arch_x86_boot_Exception_fault_TS_InvalidTSS_entry

	.globl __arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry
	.type __arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry, @function
__arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_fault_NP_SegmentNotPresent
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry, . - __arch_x86_boot_Exception_fault_NP_SegmentNotPresent_entry

	.globl __arch_x86_boot_Exception_fault_SS_StackFault_entry
	.type __arch_x86_boot_Exception_fault_SS_StackFault_entry, @function
__arch_x86_boot_Exception_fault_SS_StackFault_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_fault_SS_StackFault
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_SS_StackFault_entry, . - __arch_x86_boot_Exception_fault_SS_StackFault_entry

	.globl __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry
	.type __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry, @function
__arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_boot_Exception_fault_GP_GeneralProtectionFault
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry, . - __arch_x86_boot_Exception_fault_GP_GeneralProtectionFault_entry

	.globl __arch_x86_boot_Exception_fault_PF_PageFault_entry
	.type __arch_x86_boot_Exception_fault_PF_PageFault_entry, @function
__arch_x86_boot_Exception_fault_PF_PageFault_entry:
	BOOT_EXCEPTION_ERROR_CODE_PROLOGUE
	call	__arch_x86_boot_Exception_fault_PF_PageFault
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_PF_PageFault_entry, . - __arch_x86_boot_Exception_fault_PF_PageFault_entry

	.globl __arch_x86_boot_Exception_fault_MF_FPUError_entry
	.type __arch_x86_boot_Exception_fault_MF_FPUError_entry, @function
__arch_x86_boot_Exception_fault_MF_FPUError_entry:
	BOOT_EXCEPTION_PROLOGUE
	call	__arch_x86_boot_Exception_fault_MF_FPUError
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_MF_FPUError_entry, . - __arch_x86_boot_Exception_fault_MF_FPUError_entry

	.globl __arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry
	.type __arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry, @function
__arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry:
	BOOT_EXCEPTION_PROLOGUE
	call	__arch_x86_boot_Exception_fault_AC_AlignmentCheck
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry, . - __arch_x86_boot_Exception_fault_AC_AlignmentCheck_entry

	.globl __arch_x86_boot_Exception_abort_MC_MachineCheck_entry
	.type __arch_x86_boot_Exception_abort_MC_MachineCheck_entry, @function
__arch_x86_boot_Exception_abort_MC_MachineCheck_entry:
	BOOT_EXCEPTION_NO_SAVE_PROLOGUE
	call	__arch_x86_boot_Exception_abort_MC_MachineCheck
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_abort_MC_MachineCheck_entry, . - __arch_x86_boot_Exception_abort_MC_MachineCheck_entry

	.globl __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry
	.type __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry, @function
__arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry:
	BOOT_EXCEPTION_PROLOGUE
	call	__arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry, . - __arch_x86_boot_Exception_fault_XM_SIMDFloatingPoint_entry

	.globl __arch_x86_boot_Exception_fault_VE_Virtualization_entry
	.type __arch_x86_boot_Exception_fault_VE_Virtualization_entry, @function
__arch_x86_boot_Exception_fault_VE_Virtualization_entry:
	BOOT_EXCEPTION_PROLOGUE
	call	__arch_x86_boot_Exception_fault_VE_Virtualization
	BOOT_EXCEPTION_EPILOGUE
	.size __arch_x86_boot_Exception_fault_VE_Virtualization_entry, . - __arch_x86_boot_Exception_fault_VE_Virtualization_entry

__arch_x86_exception_halt:
	hlt
	jmp __arch_x86_exception_halt

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
