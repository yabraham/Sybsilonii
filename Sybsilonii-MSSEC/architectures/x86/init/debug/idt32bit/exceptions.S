
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/debug/exception.S                                                          **
 **  Description: Exception handling for the duration of the bootstrap process until the kernel   **
 **               initialization logic takes place.                                               **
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
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/bios.h>

	.code32

#define BOOT_EXCEPTION_PROLOGUE								\
	push	%reg_di												;	\
	lea	__machine_context, %reg_di						;	\
	call	__arch_x86_save_machine_context				;	\
	pop	%reg_ax												;	\
	mov	%reg_ax, __x86_CTXFRM_OFFSET_di(%reg_di)	;	\
	lea	__str_exception_AttenDivider, %reg_ax		;	\
	call	puts

#define BOOT_EXCEPTION_SAVED_PC_PROLOGUE		\
	BOOT_EXCEPTION_PROLOGUE						;	\
	pop	%reg_ax									;	\
	push	%reg_ax

#define BOOT_EXCEPTION_NO_SAVE_PROLOGUE

#define BOOT_EXCEPTION_EPILOGUE	\
	call	__x86_print_machine_context	; \
	jmp	stop_after_exception

	.globl __x86_boot_Exception_trapfault_DE_DivideError
__x86_boot_Exception_trapfault_DE_DivideError:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_DE_DivideError
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_trap_DB_Debug
__x86_boot_Exception_trap_DB_Debug:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_DB_Debug
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_NMI
__x86_boot_Exception_NMI:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_NMI
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_trap_BP_Breakpoin
__x86_boot_Exception_trap_BP_Breakpoin:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_NMI
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_trap_OF_Overflow
__x86_boot_Exception_trap_OF_Overflow:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_trap_BR_BOUND_range_exceeded
__x86_boot_Exception_trap_BR_BOUND_range_exceeded:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_BR_BOUND
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_UD_InvalidOpcode
__x86_boot_Exception_fault_UD_InvalidOpcode:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_UD_InvalidOpcode
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_NM_DeviceNotAvailable
__x86_boot_Exception_fault_NM_DeviceNotAvailable:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_NM_DeviceNotAvail
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_abort_DF_DoubleFault
__x86_boot_Exception_abort_DF_DoubleFault:
	BOOT_EXCEPTION_NO_SAVE_PROLOGUE
	movl	$__str_exception_DF_DoubleFault, %eax
	call	puts
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_abort_CoprocessorError
__x86_boot_Exception_abort_CoprocessorError:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_CoprocessorErr
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_TS_InvalidTSS
__x86_boot_Exception_fault_TS_InvalidTSS:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_TS_InvalidTSS
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_NP_SegmentNotPresent
__x86_boot_Exception_fault_NP_SegmentNotPresent:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_NP_SegNotPresent
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_SS_StackFault
__x86_boot_Exception_fault_SS_StackFault:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_SS_StackFault
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_GP_GeneralProtectionFault
__x86_boot_Exception_fault_GP_GeneralProtectionFault:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_GP_GeneralProtectFault
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_PF_PageFault
__x86_boot_Exception_fault_PF_PageFault:
	BOOT_EXCEPTION_SAVED_PC_PROLOGUE
	push	$__str_exception_PF_PageFault
	call	printf
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_MF_FPUError
__x86_boot_Exception_fault_MF_FPUError:
	BOOT_EXCEPTION_PROLOGUE
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_AC_AlignmentCheck
__x86_boot_Exception_fault_AC_AlignmentCheck:
	BOOT_EXCEPTION_PROLOGUE
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_abort_MC_MachineCheck
__x86_boot_Exception_abort_MC_MachineCheck:
	BOOT_EXCEPTION_NO_SAVE_PROLOGUE
	movl	$__str_exception_MC_MachineCheck, %eax
	call	puts
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_XM_SIMDFloatingPoint
__x86_boot_Exception_fault_XM_SIMDFloatingPoint:
	BOOT_EXCEPTION_PROLOGUE
	BOOT_EXCEPTION_EPILOGUE

	.globl __x86_boot_Exception_fault_VE_Virtualization
__x86_boot_Exception_fault_VE_Virtualization:
	BOOT_EXCEPTION_PROLOGUE
	BOOT_EXCEPTION_EPILOGUE

stop_after_exception:
	leal FatalErrorStr, %eax
	call	puts
.Lstop_loop:
	hlt
	jmp .Lstop_loop

	.section .rodata

__str_exception_AttenDivider:				.asciz "\r__________________________________________________________________________ " __CONSOLE_ENDL
__str_exception_GP_GeneralProtect:		.asciz " (!) Error: General protection fault by instruction at PC %lxh ! " __CONSOLE_ENDL
__str_exception_DE_DivideError:			.asciz " (!) Error: Fatal error trying erroneous divide operation at PC %lxh ! " __CONSOLE_ENDL
__str_exception_PF_PageFault:				.asciz " (!) Error: Page fault while executing the instruction at PC %lxh ! " __CONSOLE_ENDL
__str_exception_UD_InvalidOpcode:		.asciz " (!) Error: Invalid instruction opcode at PC %lxh. " __CONSOLE_ENDL
__str_exception_DF_DoubleFault:			.asciz " (!) Error: Double fault exception detected! " __CONSOLE_ENDL
__str_exception_MC_MachineCheck:			.asciz " (!) Error: Machine check abort while executing instruction at PC %lxh ! " __CONSOLE_ENDL
__str_exception_NP_SegNotPresent:		.asciz " (!) Error: Segment fault occurred during execution at PC %lxh. " __CONSOLE_ENDL
__str_exception_SS_StackFault:			.asciz " (!) Error: Stack fault occurred during execution at PC %lxh. " __CONSOLE_ENDL
__str_exception_CoprocessorErr:			.asciz " (!) Error: Coprocessor page or segment violation at PC %lxh. " __CONSOLE_ENDL
__str_exception_BR_BOUND:					.asciz " (!) Error: BR_BOUND-range-exceeded fault occurred at PC %lxh. " __CONSOLE_ENDL
__str_exception_NM_DeviceNotAvail:		.asciz " (!) Error: Device-not-available fault occurred at PC %lxh). " __CONSOLE_ENDL
__str_exception_TS_InvalidTSS:			.asciz " (!) Error related to a TSS occurred at PC %lxh. " __CONSOLE_ENDL
__str_exception_DB_Debug:					.asciz " DB_Debug exception condition has been detected at PC %lxh) ! " __CONSOLE_ENDL
__str_exception_NMI:							.asciz " NMI was asserted externally during execution at PC %lxh ! " __CONSOLE_ENDL
__str_exception_BP_Breakpoin:				.asciz " BP_Breakpoin instruction was executed at PC %lxh). " __CONSOLE_ENDL
__str_exception_OF_Overflow:				.asciz " OF_Overflow condition detected with INTO instruction at PC %lxh. " __CONSOLE_ENDL

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
