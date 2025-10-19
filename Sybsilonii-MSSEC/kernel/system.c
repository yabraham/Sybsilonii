
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/system.c                                                                 **
 **  Description: Definition of kernel objects.                                                   **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <time.h>
#include <thread.h>
#include <namespaces.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <system/system_running_state.h>
#include <subsystems.h>
#include <kernel/objects.h>
#include <kernel/thread.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/kernel_address_space.h>
#include <interrupt/interrupt-domain.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <machine/interrupt_handling.h>
#include <schedulers/thread_schedulers.h>
#include <debugging.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

unsigned long __sys_NR_CPUs = 1;

/**
  * _______________________________________________________________________________________________
  * The host machine.
 **/

machine_t __sys_machine__;
machine_t *const __sys_machine = &__sys_machine__;

/**
  * _______________________________________________________________________________________________
  * System main memory.
 **/

memory_t __sys_memory__;
memory_t *const __sys_memory = &__sys_memory__;

/**
  * _______________________________________________________________________________________________
  * The global namespaces: Kernel, System and Drivers namespaces.
 **/

kernel_namespace_t __sys_kernel_namespace__;
kernel_namespace_t *const __sys_kernel_namespace = &__sys_kernel_namespace__;

system_namespace_t __sys_system_namespace__;
system_namespace_t *const __sys_system_namespace = &__sys_system_namespace__;

drivers_namespace_t __sys_drivers_namespace__;
drivers_namespace_t *const __sys_drivers_namespace = &__sys_drivers_namespace__;

/**
  * _______________________________________________________________________________________________
  * System global information and parameters block.
 **/

subsystems_information_t __sys_subsystems_information;
system_information_t __sys_system_information = { .subsystems_information = &__sys_subsystems_information, };

/**
  * _______________________________________________________________________________________________
  * System host processors masks.
 **/

static define_static_cpumask(__sys_processors_mask__,					__sys_max_CPUs);
static define_static_cpumask(__sys_online_processors_mask__,		__sys_max_CPUs);
static define_static_cpumask(__sys_offline_processors_mask__,		__sys_max_CPUs);
static define_static_cpumask(__sys_suspended_processors_mask__,	__sys_max_CPUs);
static define_static_cpumask(__sys_faulty_processors_mask__,		__sys_max_CPUs);

cpumask_t *const __sys_processors_mask					= (cpumask_t *) &__sys_processors_mask__;
cpumask_t *const __sys_online_processors_mask		= (cpumask_t *) &__sys_online_processors_mask__;
cpumask_t *const __sys_offline_processors_mask		= (cpumask_t *) &__sys_offline_processors_mask__;
cpumask_t *const __sys_suspended_processors_mask	= (cpumask_t *) &__sys_suspended_processors_mask__;
cpumask_t *const __sys_faulty_processors_mask		= (cpumask_t *) &__sys_faulty_processors_mask__;

/**
  * _______________________________________________________________________________________________
  * Kernel default interrupt domain.
 **/

static interrupt_domain_t __sys_default_interrupt_domain__;
interrupt_domain_t *const __sys_interrupt_domain = &__sys_default_interrupt_domain__;

/**
  * _______________________________________________________________________________________________
  * Kernel default interrupt controllers domain.
 **/

static interrupt_controllers_domain_t __sys_default_interrupt_controllers_domain__;
interrupt_controllers_domain_t *const __sys_interrupt_controllers_domain = &__sys_default_interrupt_controllers_domain__;

/**
  * _______________________________________________________________________________________________
  * Kernel system threads.
 **/

static kernel_thread_t __sys_kthread_bootcpu__;
kernel_thread_t *const __sys_kthread_bootcpu = &__sys_kthread_bootcpu__;

__sys_percpu_kernel_syskthreads_t __sys_percpu_kthreads =
	{ __static_percpu_initializer(__sys_boot_cpu_index) = &__sys_kthread_bootcpu__, };

/**
  * _______________________________________________________________________________________________
  * Kernel's boot and system runtime stacks.
 **/

percpu_kernel_stack_pointers_t __sys_kernel_percpu_stack_pointers_top;
percpu_kernel_stack_pointers_t __sys_kernel_percpu_stack_pointers_bottom;

percpu_kernel_stack_descriptors_t __sys_kernel_percpu_stack_descriptors;
percpu_kernel_stack_descriptors_t __sys_syskthread_percpu_stack_descriptors;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
initialize_system_information (system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	sysconfig->sysinfo = &__sys_system_information;
	__sys_NR_CPUs = 1;	/* will be updated by architecture-specific multiprocessing code */

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : initialize_kernel_static_objects
 * Description   : Create and initialize the static kernel objects before any memory management services
 *                 are available to create on-demand dynamic objects.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 **********************************************************************************************************/

extern status_t
initialize_kernel_static_objects (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_boot_cpu != NULL );

	boot_printf_debug(BOOT_PRF_PREFIX(sys) "Initializing the kernel's static objects (machine, memory, boot CPU, etc.)... ");

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		debug_puts_trace("Initializing the system machine object... ");
		__oca_machine_construction_arguments_t sys_machine_oca = { .oca = { .name = "machine", .parent = NULL, .cookie = NULL, }, };
		BREAK_ON_INIT_FAILURE ( init(__sys_machine, __class_Machine, &status, &sys_machine_oca), status, );

		debug_puts_trace("Initializing the system memory object... ");
		__oca_memory_construction_arguments_t sys_memory_oca = { .oca = { .name = "memory", .parent = __sys_machine, .cookie = NULL, }, };
		BREAK_ON_INIT_FAILURE ( init(__sys_memory, __class_Memory, &status, &sys_memory_oca), status, );

		debug_puts_trace("Initializing the boot processor object... ");
		__oca_cpu_construction_arguments_t bootcpu_oca = { .oca = { .name = "bootcpu", .parent = __sys_machine, .cookie = NULL, }, .cpu_index = 0, };
		BREAK_ON_INIT_FAILURE ( init(__sys_boot_cpu, __arch_class_CPU, &status, &bootcpu_oca), status, );

		status = SUCCESS;

	} while (0);

	cpu_set_online(__sys_boot_cpu);

	static_cpumask_init(&__sys_processors_mask__);
	static_cpumask_init(&__sys_online_processors_mask__);
	static_cpumask_init(&__sys_offline_processors_mask__);
	static_cpumask_init(&__sys_suspended_processors_mask__);
	static_cpumask_init(&__sys_faulty_processors_mask__);

	cpumask_set_idx(__sys_processors_mask, __sys_boot_cpu->index);
	cpumask_set_idx(__sys_online_processors_mask, __sys_boot_cpu->index);

	if ( likely ( status == SUCCESS ) )	boot_printf_debug("OK " __CONSOLE_ENDL);
	else											boot_printf_debug("FAILED! " __CONSOLE_ENDL);

	function_postcondition ( object_parent(__sys_memory) == __sys_machine );
	function_postcondition ( object_parent(__sys_boot_cpu) == __sys_machine );

	return status;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : discover_system_devices
 * Description   : Scan the system for busses and probe each for attached devices.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 **********************************************************************************************************/

extern status_t
discover_system_devices (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_boot_cpu != NULL );

	boot_puts_normal(BOOT_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_C_BRYELLOW "Discovering and enumerating the system for attached peripheral devices -- " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	status_t status = __sys_Status_ERROR_General_Fault;

	do {	/* Walk through all mechanisms of discovering devices in the system
			 * such as probing, enumeration and consulting static device database. */

#ifdef CONFIG_SUBSYSTEM_ACPI
		if ( __sys_system_parameters.architecture_parameters.arch_Support_ACPI )
			subsystem_ACPI_enumerate_devices(&__sys_subsystems_information.ACPI.acpi_descriptor,
														&__sys_subsystems_information.ACPI.acpi_devices);
#endif /* CONFIG_SUBSYSTEM_ACPI */

		status = SUCCESS;

	} while (0);

	boot_puts_normal(BOOT_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_C_BRWHITE "DONE: Completed discovery and enumeration of the system’s peripheral devices." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	return status;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
