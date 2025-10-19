
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/timers/timer.c                                                          **
 **  Description: This code initializes and activates x86 system resources.                       **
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

#include <types.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/timers/timer_CPU_TSC.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <thread_scheduler.h>
#include <syslogger.h>
#include <utilities/function_macros.h>
#include <boot/boot_print.h>

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_init_timer
 * Description   : Initialize the system architectural timers (e.g. the APIC timer) of a given CPU.
 ****************************************************************************************************/

extern status_t
__arch_x86_init_cpu_timer (__arch_x86_cpu_t *const x86cpu, const char *const timer_name, const frequency_t frequency)
{
	debug_printf_function_trace("x86cpu=%p,timer_name=%p,frequency=%llu", x86cpu, timer_name, frequency);

	function_precondition ( x86cpu != NULL );
	function_precondition ( x86cpu->local_apic != NULL );

	x86cpu->local_timer = (void *)
		__arch_x86_APIC_timer_allocate(timer_name, __sys_kzmem, x86cpu->local_apic, frequency, x86_APIC_Timer_Periodic,
												 static_cast(object*,x86cpu), NULL);

	if ( unlikely ( _isError(x86cpu->local_timer) ) ) {
		const void *const error = x86cpu->tsc_timer;
		kmemfree(x86cpu->tsc_timer), x86cpu->tsc_timer = NULL;
		syslog_printf_verbose("Failed! (%s)\n\n", _error_description(error));
		return error;
	}

	/* Start the APIC timer of the CPU. Interrupts at this point will not be triggered until
	 * local interrupts are enabled on the CPU via the ‘sti’ instruction at a later stage.
	 */
	__arch_x86_timer_start(x86cpu->local_timer);

	__arch_x86_APIC_timer_t *const timer = dynamic_cast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,x86cpu->local_timer);

	if ( timer != NULL ) {

		char timer_freq[32];
		char timer_base_freq[32];

		__snprintf_frequency_with_suffix((frequency_t)upcast(timer_t,__class_Timer,x86cpu->local_timer)->tmr_tick_interval,
													timer_freq, sizeof(timer_freq), true);
		__snprintf_frequency_with_suffix(timer->tmr_base_frequency, timer_base_freq, sizeof(timer_base_freq), true);

		syslog_printf_verbose("cpu%d: " BOOT_PRF_PREFIX(timer) "Probed and activated the local APIC timer ‘" __CONSOLE_ANSI_SEQ_UNDERLINE "%s"__CONSOLE_ANSI_SEQ_RESET  "’: "
									__CONSOLE_ANSI_SEQ_UNDERLINE __CONSOLE_ANSI_SEQ_BOLD "Rate: " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET ", "
									__CONSOLE_ANSI_SEQ_UNDERLINE __CONSOLE_ANSI_SEQ_BOLD "Base: " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%s (%s_clk)" __CONSOLE_ANSI_SEQ_RESET ", "
									__CONSOLE_ANSI_SEQ_UNDERLINE __CONSOLE_ANSI_SEQ_BOLD "Mode: " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET ".\n",
			cpu_index(x86cpu), timer_name, timer_freq, timer_base_freq,
			(timer->tmr_base_frequency_type == x86_APIC_Timer_Core_Crystal_Frequency) ?
				"Core" : (timer->tmr_base_frequency_type == x86_APIC_Timer_Bus_Frequency) ? "Bus" : "Invalid!",
			(timer->tmr_mode == x86_APIC_Timer_One_Shot) ? "One-shot" :
			(timer->tmr_mode == x86_APIC_Timer_Periodic) ? "Periodic" :
			(timer->tmr_mode == x86_APIC_Timer_TSC_Deadline) ? "TSC-deadline" : "Unknown!");
	}

	function_postcondition ( x86cpu->local_timer != NULL );

	return SUCCESS;
}

 /* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
