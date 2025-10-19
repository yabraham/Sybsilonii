
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : architectures/x86/multiprocessor/ipi.c                                         **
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
#include <memory-management/mm_percpu_memory.h>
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

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_mp_send_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) of @vector to a remote CPU @target_cpu.
 ********************************************************************************************************/

extern status_t
__arch_x86_mp_send_ipi (__arch_x86_cpu_t *const target_cpu, const unsigned int vector)
{
	debug_printf_function_trace("target_cpu=%p,vector=%u", target_cpu, vector);

	function_precondition ( target_cpu != NULL );

	status_t status =
		__arch_x86_lapic_send_ipi(__arch_x86_current_cpu->local_apic, target_cpu->local_apic, vector,
			__x86_lapic_Command_Fixed | __x86_lapic_Command_Edge_Triggered | __x86_lapic_Command_Assert_INT);

	switch ( _error_code(status) ) {

	case __x86_Status_X_lapic_ICR_Timeout: {
		debug_printf_trace("ERROR: Could not send IPI %u to CPU %u: ‘%s’.", vector, cpu_index(target_cpu), _status_description(status));
		define_function_error(__x86_Status_X_IPI_Timeout, "IPI timed out");
		status = function_error_reference(__x86_Status_X_IPI_Timeout);
		break;
		}

	case __x86_Status_X_IPI_Assert_Failed: {
		debug_printf_trace("ERROR: Could not send IPI %u to CPU %u: ‘%s’.", vector, cpu_index(target_cpu), _status_description(status));
		define_function_error(__x86_Status_X_IPI_Assert_Failed, "IPI assertion failed");
		status = function_error_reference(__x86_Status_X_IPI_Assert_Failed);
		break;
		}

	default:
		debug_printf_trace("Sent IPI %u to CPU %u.", vector, cpu_index(target_cpu));
		break;

	} /* switch */

	return status;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_mp_broadcast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) of @vector to _all_ remote CPUs in the system.
 ************************************************************************************************************/

extern status_t
__arch_x86_mp_broadcast_ipi (const unsigned int vector, const unsigned int mode, bool include_self)
{
	debug_printf_function_trace("vector=%u,mode=0x%lx,include_self=%d", vector, mode, include_self);

	status_t status =
		__arch_x86_lapic_broadcast_ipi(__arch_x86_current_cpu->local_apic, vector, mode, include_self);

	switch ( _error_code(status) ) {

	case __x86_Status_X_lapic_ICR_Timeout: {
		define_function_error(__x86_Status_X_IPI_Broadcast_Timeout, "IPI broadcast timed out");
		status = function_error_reference(__x86_Status_X_IPI_Broadcast_Timeout);
		break;
		}

	case __x86_Status_X_lapic_IPI_Assert_Failed: {
		define_function_error(__x86_Status_X_IPI_Broadcast_Assert_Failed, "IPI brodcast assertion failed");
		status = function_error_reference(__x86_Status_X_IPI_Broadcast_Assert_Failed);
		break;
		}

	} /* switch */

	return status;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_mp_multicast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) of @vector to a group @cpu_mask of remote CPUs.
 *************************************************************************************************************/

extern status_t
__arch_x86_mp_multicast_ipi (const cpumask_t *const cpu_mask, const unsigned int vector)
{
	debug_printf_function_trace("cpumask=%p,vector=%u", cpu_mask, vector);

	function_precondition ( cpu_mask != NULL );

	__arch_x86_cpu_t* cpu;
	cpuidx_t cpu_idx;

	for_each_cpu_in_mask (cpu, cpu_idx, *cpu_mask)
		__arch_x86_mp_send_ipi(cpu, vector);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_mp_ipi_eoi
 * Description   : Acknowledge the IPI interrupt controller with EOI (End-Of-Interrupt)
 *************************************************************************************************************/

extern void
__arch_x86_mp_ipi_eoi (__arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	debug_printf_trace("Acknowledging the local APIC of CPU %d by EOI...\n", cpu_index(x86cpu));
	__arch_x86_lapic_EOI(x86cpu->local_apic);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
