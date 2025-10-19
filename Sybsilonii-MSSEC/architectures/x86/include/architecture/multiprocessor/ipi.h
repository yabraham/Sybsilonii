
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    multiprocessor/ipi.h                                                            **
 **  Description: x86 multiple processor Inter-Processor Interrupt (IPI) interface.               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  An Inter-Processor Interrupt (IPI) is a special type of interrupt by which one processor may **
 **  interrupt another processor in a multiprocessor system if the interrupting processor requir- **
 **  es action from the other processor.                                                          **
 **  Actions that might be requested include:                                                     **
 **                                                                                               **
 **   o Flushes of memory management unit caches, such as translation lookaside buffers, on other **
 **     processors when memory mappings are changed by one processor, forcing them to invalidate  **
 **     their Translation Lookaside Buffers (TLB).                                                **
 **   o Forcing CPU(s) to execute a function passed by the sender CPU.                            **
 **   o Stopping when the system is being shut down.                                              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    MultiProcessor Specification version v1.1 and v1.4.                                        **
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
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MP_IPI_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MP_IPI_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <system/configuration.h>
#include <system/parameters.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/interrupts/interrupt_vectors.h>
#include <architecture/multiprocessor/mpbootstrap_parameters.h>
#include <architecture/machine/apic.h>
#include <architecture/machine/apics/ioapic.h>
#include <architecture/machine/apics/lapic.h>
#include <multiprocessor/ipi.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __x86_ipi_status_code {

	__x86_Status_X_IPI_Timeout,
	__x86_Status_X_IPI_Assert_Failed,
	__x86_Status_X_IPI_Broadcast_Timeout,
	__x86_Status_X_IPI_Broadcast_Assert_Failed,

} __x86_ipi_status_code_t;

typedef void (*__arch_x86_ipi_handler_t) (void);

typedef struct __x86_ipi_context {

	__arch_x86_IPI_type_t							type;
	__arch_x86_cpu_t								*	cpu;
	thread_t											*	thread_context;
	__arch_x86_machine_execution_context_t		machine_context;

} __x86_ipi_context_t;

typedef __ipi_return_t __x86_ipi_return_t;

#endif /* !__ASSEMBLY__ */

/* Task Prority Register (TPR) */
#define __arch_x86_IPI_TPR_CLASS(_tpr)			(((_tpr) >> 4) & 0xf)
#define __arch_x86_IPI_TPR_SUBCLASS(_tpr)		((_tpr) & 0xf)
/* Processor Prority Register (PPR) */
#define __arch_x86_IPI_PPR_CLASS(_ppr)			(((_ppr) >> 4) & 0xf)
#define __arch_x86_IPI_PPR_SUBCLASS(_ppr)		((_ppr) & 0xf)
/* Interrupt Priority */
#define __arch_x86_IPI_PRIORITY_CLASS(_ipi)	(((_ipi) >> 4) & 0xf)
#define __arch_x86_IPI_PRIORITY_RANK(_ipi)	((_ipi) & 0xf)

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern asmlinkage void __arch_x86_kernel_ipi_handler_entry (void) __asmlinkage;
extern __x86_exception_return_t __arch_x86_kernel_ipi_handler (const __x86_ipi_context_t* ctx, unsigned int vector);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_mp_send_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) of @vector to a remote CPU @target_cpu.
 ********************************************************************************************************/

extern status_t __arch_x86_mp_send_ipi (__arch_x86_cpu_t *const target_cpu, const unsigned int vector);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_mp_broadcast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) of @vector to _all_ remote CPUs in the system.
 ************************************************************************************************************/

extern status_t __arch_x86_mp_broadcast_ipi (const unsigned int vector, const unsigned int mode, bool include_self);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_mp_multicast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) of @vector to a group @cpu_mask of remote CPUs.
 *************************************************************************************************************/

extern status_t __arch_x86_mp_multicast_ipi (const cpumask_t *const cpu_mask, const unsigned int vector);

extern void __arch_x86_mp_ipi_eoi (__arch_x86_cpu_t* x86cpu);

/*
 * ________________________________________________________________________________
 * Inter-Processor Interrupt (IPI) handlers -- entry point
 */

extern asmlinkage void __arch_x86_kernel_IPI_lapic_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_IPI_x2lapic_entry (void) __asmlinkage;
extern asmlinkage void __arch_x86_kernel_IPI_tlb_shootdown_entry (void) __asmlinkage;

/*
 * ________________________________________________________________________________
 * Inter-Processor Interrupt (IPI) handlers -- body
 */

extern asmlinkage __x86_ipi_return_t __arch_x86_kernel_IPI_lapic (const __x86_ipi_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_ipi_return_t __arch_x86_kernel_IPI_x2lapic (const __x86_ipi_context_t* ctx) __asmlinkage;
extern asmlinkage __x86_ipi_return_t __arch_x86_kernel_IPI_tlb_shootdown (const __x86_ipi_context_t* ctx) __asmlinkage;

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MP_IPI_H__ */
