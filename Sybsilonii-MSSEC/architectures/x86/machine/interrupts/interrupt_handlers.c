
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/interrupts/interrupt_handlers.c                                         **
 **  Description: This code is the kernel's IRQ handlers (aka ISRs).                              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Interrupt Descriptor Table (IDT) to be able to respond to       **
 **  external interrupts.                                                                         **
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
 **                                                                                               **
 **  The interrupts and exceptions are prioritized according to the table:                        **
 **                                                                                               **
 **              +----------------------------------------------------------------+               **
 **              |              |                                                 |               **
 **              |   Priority   | Description                                     |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Hardware Reset and Machine Checks               |               **
 **              |     1        | - RESET                                         |               **
 **              |              | - Machine Check                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Trap on Task Switch                             |               **
 **              |     2        | - T flag in TSS is set                          |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | External Hardware Interventions                 |               **
 **              |              | - FLUSH                                         |               **
 **              |     3        | - STOPCLK                                       |               **
 **              |              | - SMI                                           |               **
 **              |              | - INIT                                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Traps on the Previous Instruction               |               **
 **              |     4        | - Breakpoints                                   |               **
 **              |              | - Debug Trap Exceptions                         |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     5        | Nonmaskable Interrupts                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     6        | Maskable Hardware Interrupts                    |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     7        | Code Breakpoint Fault                           |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     8        | Faults from Fetching Next Instruction           |               **
 **              |              | Code-Segment Limit Violation                    |               **
 **              |              | Code Page Fault                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Decoding the Next Instruction       |               **
 **              |              | Instruction length > 15 bytes                   |               **
 **              |     9        | Invalid Opcode                                  |               **
 **              |              | Coprocessor Not Available                       |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     10       | Faults on Executing an Instruction              |               **
 **              |              | Overflow                                        |               **
 **              |              | Bound error                                     |               **
 **              |              | Invalid TSS                                     |               **
 **              |              | Segment Not Present                             |               **
 **              |              | Stack fault                                     |               **
 **              |              | General Protection                              |               **
 **              |              | Data Page Fault                                 |               **
 **              |              | Alignment Check                                 |               **
 **              |              | x87 FPU Floating-point exception                |               **
 **              |              | SIMD floating-point exception                   |               **
 **              |              | Virtualization exception                        |               **
 **              +--------------+-------------------------------------------------+               **
 **                                                                                               **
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

#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/interrupts.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/interrupts/interrupt_handlers.h>
#include <machine/interrupt_handling.h>
#include <architecture/kernel/tables.h>
#include <kernel/interrupt.h>
#include <kernel/timer.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>
#include <syslogger.h>
#include <string.h>
#include <ctype.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

extern const phys_addr_t __sys_kernel_page_tables_physaddr;

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                             //
 //   _                                                                                _      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System-level Interrupts Service Routines (ISRs) Implementation ░░░▒▒▓█  |                       //
 //  V                                                                                  V     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_System_IRQ_lapic_Timer
 * Description   : This is the architecture defined system timer (IRQ0) provided by the local APIC.
 *******************************************************************************************************/

extern asmlinkage __x86_interrupt_return_t
__arch_x86_kernel_System_IRQ_lapic_Timer (const __arch_x86_interrupt_execution_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) == 0 );

	__arch_x86_cpu_t *const cpu = __arch_x86_current_cpu;

	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );
	function_precondition ( cpu->local_apic->lapic_timer_irq != NULL );

	timer_t *const timer = upcast(timer_t,__class_Timer,cpu->local_timer);

	interrupt_t *const interrupt = __hal_to_interrupt(cpu->local_apic->lapic_timer_irq);
	const interrupt_context_t intr_ctx = { .int_ctx = ctx, };

	debug_printf_trace("Local APIC Timer IRQ (%s hwirq %lu lirq %lu) triggered on CPU #%u (%s). ",
		object_name(interrupt), interrupt_hardware_number_of(interrupt), interrupt_number_of(interrupt), cpu_index(cpu), cpu_name(cpu));

	/* Call the system-wide timer handler. */
	interrupt_return_status_t ret = __sys_Timer_handler(interrupt, &intr_ctx, timer);

	function_postcondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

	return static_cast(__x86_interrupt_return_t,ret);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_System_IRQ_lapic_Error
 * Description   : This is the architecture-defined IRQ error interrupt provided by the local APIC.
 *******************************************************************************************************/

extern asmlinkage __x86_interrupt_return_t
__arch_x86_kernel_System_IRQ_lapic_Error (const __arch_x86_interrupt_execution_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) == 0 );

	__arch_x86_cpu_t *const cpu = __arch_x86_current_cpu;

	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );
	function_precondition ( cpu->local_apic->lapic_error_irq != NULL );

	interrupt_t *const interrupt = __hal_to_interrupt(cpu->local_apic->lapic_error_irq);
	const interrupt_context_t intr_ctx = { .int_ctx	= ctx, };

	syslog_printf_debug(__SYSINTR_HANDLER_PREFIX " Local APIC Error IRQ (%s hwirq %lu lirq %lu) on CPU #%u (%s): ",
		object_name(interrupt), interrupt_hardware_number_of(interrupt), interrupt_number_of(interrupt), cpu_index(cpu), cpu_name(cpu));

	/* Call the system-wide interrupt error handler. */
	interrupt_return_status_t ret = __sys_interrupt_error_handler(interrupt, &intr_ctx);

	function_postcondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

	return static_cast(__x86_interrupt_return_t,ret);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_System_IRQ_lapic_Spurious
 * Description   : This is the architecture-defined spurious IRQ interrupt provided by the local APIC.
 *******************************************************************************************************/

extern asmlinkage __x86_interrupt_return_t
__arch_x86_kernel_System_IRQ_lapic_Spurious (const __arch_x86_interrupt_execution_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) == 0 );

	__arch_x86_cpu_t *const cpu = __arch_x86_current_cpu;

	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );
	function_precondition ( cpu->local_apic->lapic_spurious_irq != NULL );

	interrupt_t *const interrupt = __hal_to_interrupt(cpu->local_apic->lapic_spurious_irq);
	interrupt_context_t intr_ctx = { .int_ctx = ctx, };

	syslog_printf_debug(__SYSINTR_HANDLER_PREFIX " Local APIC Spurious IRQ (%s hwirq %lu lirq %lu) on CPU #%u (%s): ",
		object_name(interrupt), interrupt_hardware_number_of(interrupt), interrupt_number_of(interrupt), cpu_index(cpu), cpu_name(cpu));

	/* Call the system-wide spurious interrupt handler. */
	interrupt_return_status_t ret = __sys_spurious_interrupt_handler(interrupt, &intr_ctx);

	function_postcondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_postcondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );

	return static_cast(__x86_interrupt_return_t,ret);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                             //
 //   _                                                                            _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ External Interrupts Service Routines (ISRs) Implementation ░░░▒▒▓█  |                           //
 //  V                                                                              V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_External_IRQ_General_Interrupt_handler
 * Description   : C entry point for external interrupt handling.
 *******************************************************************************************************/

extern asmlinkage __x86_interrupt_return_t
__arch_x86_External_IRQ_General_Interrupt_handler (const hwirq_num_t hwirq, const __arch_x86_external_interrupt_execution_context_t *const ctx)
{
	debug_printf_function_trace("hwirq=%d,ctx=%p", hwirq, ctx);

	function_precondition ( ctx != NULL );
	function_precondition ( ctx->xixc_vector == hwirq );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) == 0 );
	function_precondition ( hwirq >= x86_IRQ_Vector_External_IO_base );

	const interrupt_context_t intr_ctx = { .extint_ctx = ctx, };

	return __sys_general_interrupt_handler(hwirq, &intr_ctx);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_External_IRQ_Spurious_Interrupt_handler
 * Description   : C entry point for interrupt handling of spurious IRQs.
 *******************************************************************************************************/

extern asmlinkage __x86_interrupt_return_t
__arch_x86_External_IRQ_Spurious_Interrupt_handler (const hwirq_num_t hwirq, const __arch_x86_external_interrupt_execution_context_t *const ctx)
{
	debug_printf_function_trace("hwirq=%d,ctx=%p", hwirq, ctx);

	function_precondition ( ctx != NULL );
	function_precondition ( ctx->xixc_vector == hwirq );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) == 0 );
	function_precondition ( hwirq >= x86_IRQ_Vector_External_IO_base );

	const interrupt_context_t intr_ctx = { .extint_ctx = ctx, };

	return __sys_Generic_spurious_interrupt_handler(hwirq, &intr_ctx);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_External_IRQ_Inactive_Interrupt_handler
 * Description   : C entry point for interrupts which do not have a handler associated with them yet (e.g.
 *                 because no driver has register any of them yet) or otherwise unsupported interrupts.
 * Notes         : This is the default ISR for unregistered interrupts / unclaimed IRQ vectors.
 ***********************************************************************************************************/

extern asmlinkage __x86_interrupt_return_t
__arch_x86_External_IRQ_Inactive_Interrupt_handler (const hwirq_num_t hwirq, const __arch_x86_external_interrupt_execution_context_t *const ctx)
{
	debug_printf_function_trace("hwirq=%d,ctx=%p", hwirq, ctx);

	function_precondition ( ctx != NULL );
	function_precondition ( ctx->xixc_vector == hwirq );
	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) == 0 );
	function_precondition ( hwirq >= x86_IRQ_Vector_External_IO_base );

	const interrupt_context_t intr_ctx = { .extint_ctx = ctx, };

	return __sys_inactive_interrupt_handler(hwirq, &intr_ctx);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
