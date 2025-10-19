
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    exception_handling.h                                                            **
 **  Description: This file contains functions, definitions and macros for the handling of x86    **
 **               exceptions.                                                                     **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_EXCEPTION_HANDLING_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_EXCEPTION_HANDLING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine/execution_contexts.h>
#include <machine/exceptions.h>

#ifndef __ASSEMBLY__

typedef enum __arch_x86_exception_type {

	x86_X_TrapFault_DE_DivideError		  = 0,	/* Divide error (e.g. divide-by-Zero) (#DE) */
	x86_X_Trap_DB_Debug						  = 1,	/* Debug (#DB) */
	x86_X_NMI									  = 2,	/* Non-maskable Interrupt (#NMI) */
	x86_X_Trap_BP_Breakpoint				  = 3,	/* Breakpoint (#BP) */
	x86_X_Trap_OF_Overflow					  = 4,	/* Overflow (#OF) */
	x86_X_Trap_BR_BOUNDRangeExceeded		  = 5,	/* Bound Range Exceeded (#BR) */
	x86_X_Fault_UD_InvalidOpcode			  = 6,	/* Invalid Opcode (#UD) */
	x86_X_Fault_NM_DeviceNotAvailable	  = 7,	/* Device Not Available (#NM) */
	x86_X_Abort_DF_DoubleFault				  = 8,	/* Double Fault (#DF) */
	x86_X_Abort_CoprocessorError			  = 9,	/* Coprocessor Segment Overrun */
	x86_X_Fault_TS_InvalidTSS				  = 10,	/* Invalid TSS (#TS) */
	x86_X_Fault_NP_SegmentNotPresent		  = 11,	/* Segment Not Present (#NP) */
	x86_X_Fault_SS_StackFault				  = 12,	/* Stack Fault (#SS) */
	x86_X_Fault_GP_GeneralProtectionFault = 13,	/* General Protection Fault (#GP) */
	x86_X_Fault_PF_PageFault				  = 14,	/* Page Fault (#PF) */
	x86_X_Fault_MF_FPUError					  = 16,	/* Floating Point Exception (#MF) */
	x86_X_Fault_AC_AlignmentCheck			  = 17,	/* Alignment Check Exception (#AC) */
	x86_X_Abort_MC_MachineCheck			  = 18,	/* Machine Check Exception (#MC) */
	x86_X_Fault_XM_SIMDFloatingPoint		  = 19, /* SIMD Floating Point Exception (#XM) */
	x86_X_Fault_VE_Virtualization			  = 20,	/* Virtualization Exception (#VE) */
	x86_X_Fault_CP_ControlProtection		  = 21,	/* Control Protection Exception (#CP) */
	x86_X_Exception_type_last				  = x86_X_Fault_VE_Virtualization,
	x86_X_Exception_Types_NR				  = x86_X_Exception_type_last + 1,
	x86_X_Exception_IPI_start				  = 32,

} __arch_x86_exception_type_t;

typedef struct __arch_x86_cpu __arch_x86_cpu_t;
typedef struct thread thread_t;
typedef void (*__arch_x86_exception_handler_t) (void);

typedef struct __arch_x86_exception_context {

	__arch_x86_exception_type_t					type;
	unsigned long										error_code;
	__arch_x86_cpu_t								*	cpu;
	thread_t											*	thread_context;
	__arch_x86_machine_execution_context_t		machine_context;

} __arch_x86_exception_context_t;

typedef __exception_return_t __x86_exception_return_t;

#endif /* !__ASSEMBLY__ */

#ifdef __x86_64__
#	define __x86_EXCPTCTX_OFFSET_type			0
#	define __x86_EXCPTCTX_OFFSET_error_code	(__x86_EXCPTCTX_OFFSET_type			+ 8)
#	define __x86_EXCPTCTX_OFFSET_cpu				(__x86_EXCPTCTX_OFFSET_error_code	+ 8)
#	define __x86_EXCPTCTX_OFFSET_thread_ctx	(__x86_EXCPTCTX_OFFSET_cpu				+ 8)
#	define __x86_EXCPTCTX_OFFSET_machine_ctx	(__x86_EXCPTCTX_OFFSET_thread_ctx	+ 8)
#	define __x86_EXCPTCTX_size						(__x86_EXCPTCTX_OFFSET_machine_ctx	+ __x86_CTXFRM_size)
#else
#	define __x86_EXCPTCTX_OFFSET_type			0
#	define __x86_EXCPTCTX_OFFSET_error_code	(__x86_EXCPTCTX_OFFSET_type			+ 4)
#	define __x86_EXCPTCTX_OFFSET_cpu				(__x86_EXCPTCTX_OFFSET_error_code	+ 4)
#	define __x86_EXCPTCTX_OFFSET_thread_ctx	(__x86_EXCPTCTX_OFFSET_cpu				+ 4)
#	define __x86_EXCPTCTX_OFFSET_machine_ctx	(__x86_EXCPTCTX_OFFSET_thread_ctx	+ 4)
#	define __x86_EXCPTCTX_size						(__x86_EXCPTCTX_OFFSET_machine_ctx	+ __x86_CTXFRM_size)
#endif /* __x86_64__ */


#if !defined __ASSEMBLY__

_Static_assert_struct_layout(__arch_x86_exception_context_t, type,				__x86_EXCPTCTX_OFFSET_type);
_Static_assert_struct_layout(__arch_x86_exception_context_t, error_code,		__x86_EXCPTCTX_OFFSET_error_code);
_Static_assert_struct_layout(__arch_x86_exception_context_t, cpu,					__x86_EXCPTCTX_OFFSET_cpu);
_Static_assert_struct_layout(__arch_x86_exception_context_t, thread_context,	__x86_EXCPTCTX_OFFSET_thread_ctx);
_Static_assert_struct_layout(__arch_x86_exception_context_t, machine_context,	__x86_EXCPTCTX_OFFSET_machine_ctx);
_Static_assert_struct_sizeof(__arch_x86_exception_context_t,						__x86_EXCPTCTX_size);

#endif /* !__ASSEMBLY__ */

#define x86_X_PAGEFAULT_ERROR_P(error_code)		((error_code) & 0x1)
#define x86_X_PAGEFAULT_ERROR_WR(error_code)		(((error_code) & 0x2) >> 1)
#define x86_X_PAGEFAULT_ERROR_US(error_code)		(((error_code) & 0x4) >> 2)
#define x86_X_PAGEFAULT_ERROR_RSVD(error_code)	(((error_code) & 0x8) >> 3)
#define x86_X_PAGEFAULT_ERROR_ID(error_code)		(((error_code) & 0x10) >> 4)
#define x86_X_PAGEFAULT_ERROR_PK(error_code)		(((error_code) & 0x20) >> 5)
#define x86_X_PAGEFAULT_ERROR_SGX(error_code)	(((error_code) & 0x8000) >> 15)

#ifndef __ASSEMBLY__
#	ifdef __platform_setup_kernel_exceptions_handling
#		define __arch_x86_setup_kernel_exceptions_handling __platform_setup_kernel_exceptions_handling
#	else
extern void __arch_x86_setup_kernel_exceptions_handling (__arch_x86_cpu_t* x86cpu);
#	endif
#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_EXCEPTION_HANDLING_H__ */
