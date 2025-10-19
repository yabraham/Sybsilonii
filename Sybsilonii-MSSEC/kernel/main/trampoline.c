
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : kernel/main.c                                                                  **
 **  Description : Main entry point for the kernel after basic execution environment has been     **
 **                set up by the bootstrap code.                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The __kernel_Start function establishes the kernel run-time environment and brings up the    **
 **  system: Initializing the architectural operating environment, configuring and bringing up    **
 **  the host processors, setting up the kernel address space, initializing the kernel OS data    **
 **  structures, system objects and low-level kernel subsystems, setting up the interrupt hardwa- **
 **  re and handling functionality, initializing the system timer, loading device and bus drivers **
 **  and perform peripheral devices enumeration, configuration and initialization and finally st- **
 **  arts up the user interfaces.                                                                 **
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

#include <system/configuration.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/system/Startup.h>
#include <memory-management/mm_init.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <memory-management/translation.h>
#include <memory-management/mm_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/objects.h>
#include <kernel/kernel_symbols_table.h>
#include <ksymbols.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <memory.h>
#include <classes/thread.h>
#include <classes/threads/thread_classes.h>
#include <machine/interrupt_handling.h>
#include <utilities/alignment.h>
#include <boot/boot_print.h>
#include <init/kframeunwind_init.h>
#include <init/machine_init.h>
#include <init/cpus_init.h>
#include <thread.h>
#include <locale/symbols.h>
#include <compiler.h>
#include <context-switch.h>
#ifdef CONFIG_KERNEL_DEBUGGING
#	include <debugging.h>
#endif /* CONFIG_KERNEL_DEBUGGING */
#ifdef CONFIG_SUBSYSTEM_SMBIOS
#	include <subsystems/smbios.h>
#endif /* CONFIG_SUBSYSTEM_SMBIOS */
#include <stacktrace.h>
#include <system/version.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                    _                                        //
 //  |  The trampoline to the kernel runtime main function  |                                       //
 //  V                                                      V                                       //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern _Noreturn status_t
__kernel_Main_trampoline (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( __sys_current_cpu != NULL );
	function_precondition ( __sys_current_cpu != __sys_boot_cpu );
	function_precondition ( __mm_percpu(__sys_percpu_kthreads, __sys_current_cpu_index) != NULL );
	function_precondition ( object_type_of(__mm_percpu(__sys_percpu_kthreads, __sys_current_cpu_index)) == __class_KernelThread );

	extern _Noreturn status_t __kernel_Main (void*);

	ON_DEBUG ( kernel_thread_t *const current_thread =
		dynamic_cast(kernel_thread_t,__class_KernelThread,__mm_percpu(__sys_percpu_kthreads,__sys_current_cpu_index)); )

	assert ( current_thread != NULL );
	assert ( object_type_of(current_thread) == __class_KernelThread );

	/* ________________________________________________________________________________________________________
	 * System thread has been spawned. Now pass control to it. Never returns.
	 * From this point on any code execution is encapsulated in (well-defined) threads,
	 * i.e. every code execution is associated with at least one thread and its own runtime stack.
	 * (The boot processor's system thread is spawned by `__kernel_Start' in `kernel/start.c')
	 */
	__thread_execute(__mm_percpu(__sys_percpu_kthreads, __sys_current_cpu_index));

	/* the system thread should never return. */

	boot_printf_critical(".----------------------------------------------------------------------------------------------------------------------------------." __CONSOLE_ENDL
								" (!!!) System critical failure: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_UNDERLINE __CONSOLE_ANSI_SEQ_RESET " [" __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET "]." __CONSOLE_ENDL,
								"System thread failed to spawn or failed during execution", _error_code_name(__sys_Status_ERROR_General_Fault));

	__cpu_halt_disable_interrupts();
	for(;;)
		__cpu_pause();
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
