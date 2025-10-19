
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : architectures/x86/multiprocessor/ipi_handlers.c                                **
 **  Description : x86 multiple processor Inter-Processor Interrupt (IPI) interface to trigger    **
 **                interrupts on remote processors in an x86 MP environment and to invoke asynch- **
 **                ronous and synchronous functions on remote processors.                         **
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
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual” and     **
 **  version 1.4 of the Intel MPS:                                                                **
 **    Intel MultiProcessor Specification version 1.4 (May 1997).                                 **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The Intel MultiProcessor Specification v1.4 covers PC/AT-compatible MP platform designs bas- **
 **  ed on Intel processor architectures and Advanced Programmable Interrupt Controller (APIC)    **
 **  architectures.                                                                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <types/cpumask.h>
#include <system/configuration.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cache.h>
#include <architecture/memory-management.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/interrupts/interrupt_handlers.h>
#include <architecture/multiprocessor/ipi.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <architecture/cpu_vendors.h>
#include <synchronization/memory_barriers.h>
#include <architecture/kernel/tables.h>
#include <time.h>
#include <system.h>
#include <machine.h>
#include <memory.h>
#include <cpu.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_kernel_ipi_handler
 * ------------------------------------------------------------------------------------------------------------
 * Description   : The main interrupt handler for Inter-Processor Interrupts (IPI) on x86 platforms.
 **************************************************************************************************************/

extern asmlinkage __x86_ipi_return_t
__arch_x86_kernel_ipi_handler (const __x86_ipi_context_t *const ctx, unsigned int vector)
{
	return __x86_Interrupt_HANDLED_Successfully;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_kernel_IPI_lapic
 * ------------------------------------------------------------------------------------------------------------
 * Description   : The main interrupt handler for Inter-Processor Interrupts (IPI) on x86 platforms.
 **************************************************************************************************************/

extern asmlinkage __x86_ipi_return_t
__arch_x86_kernel_IPI_lapic (const __x86_ipi_context_t *const ctx)
{
	return __x86_Interrupt_HANDLED_Successfully;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_kernel_IPI_x2apic
 * ------------------------------------------------------------------------------------------------------------
 * Description   : The main interrupt handler for Inter-Processor Interrupts (IPI) on x86 platforms.
 **************************************************************************************************************/

extern asmlinkage __x86_ipi_return_t
__arch_x86_kernel_IPI_x2apic (const __x86_ipi_context_t *const ctx)
{
	return __x86_Interrupt_HANDLED_Successfully;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_kernel_IPI_tlb_shootdown
 * ------------------------------------------------------------------------------------------------------------
 * Description   : The main interrupt handler for Inter-Processor Interrupts (IPI) on x86 platforms.
 **************************************************************************************************************/

extern asmlinkage __x86_ipi_return_t
__arch_x86_kernel_IPI_tlb_shootdown (const __x86_ipi_context_t *const ctx)
{
	return __x86_Interrupt_HANDLED_Successfully;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
