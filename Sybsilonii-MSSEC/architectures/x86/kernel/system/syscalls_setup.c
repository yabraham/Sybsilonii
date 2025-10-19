
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/interrupts/interrupts_setup.c                                           **
 **  Description: This code inititializes and sets up the kernel's IRQ handlers (aka ISRs).       **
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
#include <architecture/machine/syscalls.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/msr.h>
#include <architecture/kernel/tables.h>
#include <architecture/kernel/stack.h>
#include <memory-management/mm_percpu_memory.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>
#include <syslogger.h>
#include <string.h>
#include <ctype.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void
__arch_x86_install_kernel_syscall_handlers (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	const cpuidx_t x86cpu_idx = cpu_index(x86cpu);

#ifdef __x86_64__
	debug_printf_trace("Installing function %p as the MSR LSTAR SYSCALL system call handler... ", __arch_x86_kernel_SYSCALL_entry);
	__arch_x86_write_msr(__arch_x86_MSR_LSTAR, (ulong)__arch_x86_kernel_SYSCALL_entry);
	__arch_x86_write_msr(__arch_x86_MSR_STAR, (((uint64_t)__KERNEL_CS & 0xFFFFull) << 32) | (((uint64_t)__USERLAND_32BIT_CS & 0xFFFFull) << 48));
	/* Set up the syscall environment as clean and independent of userland's environment as possible
	 * (RFLAGS will be set to RFLAGS AND ~IA32_FMASK MSR) */
	__arch_x86_write_msr(__arch_x86_MSR_FMASK, ~0);
#endif /* __x86_64__ */

	if ( __arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_SEP) ) {
		if ( x86cpu->information.cpu_vendor_id == __arch_x86_CPU_Vendor_Intel
			  && !(x86cpu->information.version.family_id == 6 && x86cpu->information.version.model_id < 3 && x86cpu->information.version.stepping_id < 3) ) {
			debug_printf_trace("Installing function %p as the MSR SYSENTER system call handler... ", __arch_x86_kernel_SYSENTER_entry);
			__arch_x86_write_msr(__arch_x86_MSR_IA32_SYSENTER_EIP, (ulong) __arch_x86_kernel_SYSENTER_entry);
			__arch_x86_write_msr(__arch_x86_MSR_IA32_SYSENTER_CS, (((uint64_t)__KERNEL_CS & 0xFFFFull) << 32) | (((uint64_t)__USERLAND_CS & 0xFFFFull) << 48));
			__arch_x86_write_msr(__arch_x86_MSR_IA32_SYSENTER_ESP, (ulong) __mm_percpu(__sys_kernel_percpu_stack_pointers_top, x86cpu_idx));
		}
	}

#if 0
//	__arch_x86_idt_descriptor_t *const idt_table = __mm_percpu(__arch_x86_kernel_idt_tables, x86cpu_idx);
	__arch_x86_idt_descriptor_t idt_desc;

	/* INT 80h syscall handler */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_INTERRUPT,
												__arch_x86_kernel_System_IRQ_lapic_Timer_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_IRQ_Vector_APIC_Timer, &idt_desc, idt_table);
#endif

//	__arch_x86_setup_idt(__mm_percpu(__arch_x86_kernel_idt_tables, x86cpu_idx),
//								array_capacity(__mm_percpu(__arch_x86_kernel_idt_tables, x86cpu_idx)),
//								&__mm_percpu(__arch_x86_kernel_idt_pointers, x86cpu_idx));
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
__arch_x86_setup_kernel_syscall_handling (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );
	function_precondition ( x86cpu->system_descriptors.kernel_idt_table != NULL );
	function_precondition ( x86cpu->system_descriptors.kernel_idt_pointer != NULL );
	function_precondition ( array_capacity(*x86cpu->system_descriptors.kernel_idt_table) >= CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS );

	__arch_x86_install_kernel_syscall_handlers(x86cpu);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
