
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : architectures/x86/multiprocessor/ap-startup.c                                  **
 **  Description : x86 multiple processor bootstrap and initialization code compliant to the      **
 **                Intel® Multiprocessor Specification (MPS) protocol to boot each Application    **
 **                Processor (AP) available in the system.                                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The MP initialization protocol defines two classes of processors: The bootstrap processor    **
 **  (BSP) and the application processors (APs). Following a power-up or RESET of an MP system,   **
 **  system hardware dynamically selects one of the processors on the system bus as the BSP. The  **
 **  remaining processors are designated as APs. As part of the BSP selection mechanism, the BSP  **
 **  flag is set in the IA32_APIC_BASE MSR (see Figure 10-5) of the BSP, indicating that it is    **
 **  the BSP. This flag is cleared for all other processors.                                      **
 **                                                                                               **
 **  At the time that the first instruction of the operating system is executed, the APs are in   **
 **  the following state:                                                                         **
 **                                                                                               **
 **   ○ The APs have been restrained (either by the BIOS or by the hardware) from executing oper- **
 **     rating system code.                                                                       **
 **   ○ The APs are in a halted condition with interrupts disabled. This means that the AP's loc- **
 **     al APICs are passively monitoring the APIC bus and will react only to INIT or STARTUP     **
 **     interprocessor interrupts (IPIs).                                                         **
 **                                                                                               **
 **  The BSP executes the BIOS's boot-strap code to configure the APIC environment, sets up syst- **
 **  em-wide data structures, and starts and initializes the APs. When the BSP and APs are initi- **
 **  alized, the BSP then begins executing the operating-system initialization code.              **
 **  Following a power-up or reset, the APs complete a minimal self-configuration, then wait for  **
 **  a startup signal (a SIPI message) from the BSP processor. Upon receiving a SIPI message, an  **
 **  AP executes the BIOS AP configuration code, which ends with the AP being placed in halt sta- **
 **  te.                                                                                          **
 **  For Intel 64 and IA-32 processors supporting Intel Hyper-Threading Technology, the MP initi- **
 **  alization protocol treats each of the logical processors on the system bus or coherent link  **
 **  domain as a separate processor (with a unique APIC ID). During boot-up, one of the logical   **
 **  processors is selected as the BSP and the remainder of the logical processors are designated **
 **  as APs.                                                                                      **
 **                                                                                               **
 **  (from the Intel 64 and IA-32 “Architectures Software Developer's Manual” - Volume 3 and the  **
 **  Intel's MultiProcessor Specification (MPS) version 1.4)                                      **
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
#include <architecture/boot/bootaddrs.h>
#include <architecture/boot/bootstrap_parameters.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cpu/cpu_init.h>
#include <architecture/machine/cache.h>
#include <architecture/machine/timers.h>
#include <architecture/memory-management.h>
#include <architecture/multiprocessor/ap-startup.h>
#include <architecture/multiprocessor/mps.h>
#include <architecture/multiprocessor/mpbootstrap_parameters.h>
#include <architecture/system/physmemmap.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/kernel/segments.h>
#include <architecture/kernel/tables.h>
#include <architecture/kernel/page_tables.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/stack.h>
#include <kernel/objects.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <architecture/kernel/stack.h>
#include <library/algorithms/binary_search.h>
#include <architecture/cpu_vendors.h>
#include <synchronization/memory_barriers.h>
#include <boot/boot_print.h>
#include <boot/boot_progressbar.h>
#include <time.h>
#include <system.h>
#include <machine.h>
#include <memory.h>
#include <cpu.h>
#include <locale/symbols.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define WARM_RESET_VECTOR	((0x40 << 4) | 0x67)

/* The offset from the bootstrap startup code where the MP parameters are located at. */
#define MPBOOT_PARAMS_OFFSET	0x10

/* Delay waiting to each application processor (AP) to finish MP boot procedure. */
#define AP_UP_TIMEOUT_USEC					(30 uSec)		/* Maximum of 30us to wait for an AP to become online */
#define AP_ACK_TIMEOUT_USEC				(100000 uSec)	/* Maximum of 100ms to wait for an AP to become online */
#define AP_INIT_TIMEOUT_USEC				(10 uSec)		/* Maximum of 10us to wait for an AP to start (but not complete!) initialization sequence */
#define AP_INIT_COMPLETE_TIMEOUT_USEC	(500000 uSec)	/* Maximum of 500ms to wait for an AP to complete initialization sequence */
#define AP_POLL_INTERVAL_USEC				(2 uSec)			/* AP CPU init polling time */

extern const unsigned long __arch_x86_mp_trampoline_start;
extern const unsigned long __arch_x86_mp_trampoline_end;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t mp_start_cpu (const bootstrap_parameters_t* boot_params, __arch_x86_cpu_t* cpu, boot_progressbar_ctx_t* progressbar);
static status_t mp_ack_cpu (const bootstrap_parameters_t* boot_params, __arch_x86_cpu_t* cpu, boot_progressbar_ctx_t* progressbar);

static status_t mp_start_AP_cpu_initialization
	(const bootstrap_parameters_t* boot_params, __arch_x86_cpu_t* cpu, boot_progressbar_ctx_t* progressbar, bool wait_completion);

static inline status_t mp_setup_AP_bootstrap_code (const bootstrap_parameters_t* boot_params, __arch_x86_MP_boot_parameters_t* mpboot_params);
static inline status_t mp_remove_AP_bootstrap_code (const bootstrap_parameters_t* boot_params, const __arch_x86_MP_boot_parameters_t* mpboot_params);

static inline status_t mp_setup_warm_reset_vector (const bootstrap_parameters_t* boot_params);
static inline status_t mp_restore_warm_reset_vector (const bootstrap_parameters_t* boot_params);

static inline __arch_x86_MP_boot_parameters_t* mp_get_bootstrap_parameters (const bootstrap_parameters_t* boot_params);

static inline void mp_prepare_bootstrap_parameters (const bootstrap_parameters_t* boot_params, void* trampoline_addr, __arch_x86_MP_boot_parameters_t* mpboot_params);
static inline void mp_relocate_trampoline (const bootstrap_parameters_t* boot_params, void* _trampoline_addr, const __arch_x86_MP_boot_parameters_t* mpboot_params);

static status_t mp_setup_AP_boot_page_tables (const bootstrap_parameters_t* boot_params, const __arch_x86_MP_boot_parameters_t* mpboot_params);
static status_t mp_remove_AP_boot_page_tables (const bootstrap_parameters_t* boot_params, const __arch_x86_MP_boot_parameters_t* mpboot_params);

static status_t mp_setup_AP_kernel_stack (const bootstrap_parameters_t* boot_params, __arch_x86_MP_boot_parameters_t* mpboot_params, __arch_x86_cpu_t* cpu);
static status_t mp_setup_AP_cpu_object (const bootstrap_parameters_t* boot_params, __arch_x86_MP_boot_parameters_t* mpboot_params, __arch_x86_cpu_t* cpu);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_start_cpu
 * Description   : Start the given CPU bringing it online and preparing it for the workload.
 ********************************************************************************************************************/

extern status_t
__arch_x86_mp_start_cpu (const system_configuration_t *const sysconfig, __arch_x86_cpu_t *const cpu)
{
	debug_printf_function_trace("sysconfig=%p,cpu=%p", sysconfig, cpu);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	const bootstrap_parameters_t *const boot_params = sysconfig->boot_parameters;
	__arch_x86_MP_boot_parameters_t *const mpboot_params = mp_get_bootstrap_parameters(boot_params);

	if ( unlikely ( (status = mp_setup_AP_bootstrap_code(boot_params, mpboot_params)) != SUCCESS ) )
		return status;

	if ( unlikely ( (status = mp_setup_warm_reset_vector(boot_params)) != SUCCESS ) ) {
		mp_remove_AP_bootstrap_code(boot_params, mpboot_params);
		return status;
	}

	if ( unlikely ( (status = mp_setup_AP_boot_page_tables(boot_params, mpboot_params)) != SUCCESS ) ) {
		mp_restore_warm_reset_vector(boot_params);
		mp_remove_AP_bootstrap_code(boot_params, mpboot_params);
		return status;
	}

	if ( unlikely ( (status = mp_setup_AP_kernel_stack(boot_params, mpboot_params, cpu)) != SUCCESS ) ) {
		mp_remove_AP_boot_page_tables(boot_params, mpboot_params);
		mp_restore_warm_reset_vector(boot_params);
		mp_remove_AP_bootstrap_code(boot_params, mpboot_params);
		return status;
	}

	if ( unlikely ( (status = mp_setup_AP_cpu_object(boot_params, mpboot_params, cpu)) != SUCCESS ) ) {
		mp_remove_AP_boot_page_tables(boot_params, mpboot_params);
		mp_restore_warm_reset_vector(boot_params);
		mp_remove_AP_bootstrap_code(boot_params, mpboot_params);
		return status;
	}

	memory_barrier_mmio_write;
	memory_barrier_memory_write;

	boot_progressbar_ctx_t progressbar;
#ifndef FUNCTION_TRACE
	char progressbar_buffer[60];
	bool pr_progressbar = ( __sys_logger->log_level < BOOTLOG_LEVEL_DEBUG );

	boot_progressbar_create(&progressbar, progressbar_buffer, sizeof(progressbar_buffer),
		BOOTLOG_LEVEL_NORMAL, 10, true, true, true);
#else
	bool pr_progressbar = false;
#endif /* !FUNCTION_TRACE */

	/* Start the CPU up! */
	status = mp_start_cpu(boot_params, cpu, (pr_progressbar ? &progressbar : NULL));

	if ( likely ( status == SUCCESS ) ) {
		/* Acknowledge the AP and let it continue executing the next boot phases */
		status = mp_ack_cpu(boot_params, cpu, NULL);
	}

	memory_barrier_memory_full;

	mp_remove_AP_boot_page_tables(boot_params, mpboot_params);
	mp_restore_warm_reset_vector(boot_params);
	mp_remove_AP_bootstrap_code(boot_params, mpboot_params);

#ifndef FUNCTION_TRACE
	boot_progressbar_finalize(&progressbar, true);
#endif /* !FUNCTION_TRACE */

#ifdef DEBUG
	function_postcondition ( cpu_is_online(cpu) );
	function_postcondition ( !cpu_is_powered_down(cpu) );
#endif /* DEBUG */

	return status;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_start_cpus
 * Description   : Start all the available CPUs in the host system and bring them online.
 ********************************************************************************************************************/

extern status_t
__arch_x86_mp_start_cpus (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );

	function_precondition ( __arch_x86_boot_cpu != NULL );
	function_precondition ( __arch_x86_boot_cpu->local_apic != NULL );

	status_t status;

	/* Either the iMPS or ACPI should have probed the system for multiprocessing support and
	 * detect the number of CPUs (APs) before reaching this point. */

	/* We want to bring up only the AP CPUs so remove the bootstrap cpu (index 0) temporarily
	 * to avoid sending it INIT and STARTUP IPIs. */
	cpumask_clear_idx(__sys_processors_mask, 0);

	const bootstrap_parameters_t *const boot_params = sysconfig->boot_parameters;
	__arch_x86_MP_boot_parameters_t *const mpboot_params = mp_get_bootstrap_parameters(boot_params);

	if ( unlikely ( (status = mp_setup_AP_bootstrap_code(boot_params, mpboot_params)) != SUCCESS ) )
		return status;

	if ( unlikely ( (status = mp_setup_warm_reset_vector(boot_params)) != SUCCESS ) ) {
		mp_remove_AP_bootstrap_code(boot_params, mpboot_params);
		return status;
	}

	if ( unlikely ( (status = mp_setup_AP_boot_page_tables(boot_params, mpboot_params)) != SUCCESS ) ) {
		mp_restore_warm_reset_vector(boot_params);
		mp_remove_AP_bootstrap_code(boot_params, mpboot_params);
		return status;
	}

	memory_barrier_mmio_write;
	memory_barrier_memory_write;

	boot_progressbar_ctx_t progressbar;
#ifndef FUNCTION_TRACE
	char progressbar_buffer[60];
	bool pr_progressbar = ( __sys_logger->log_level < BOOTLOG_LEVEL_DEBUG );

	boot_progressbar_create(&progressbar, progressbar_buffer, sizeof(progressbar_buffer),
		BOOTLOG_LEVEL_NORMAL, 10, true, true, true);
#else
	bool pr_progressbar = false;
#endif /* !FUNCTION_TRACE */

	__arch_x86_cpu_t* cpu;
	cpuidx_t cpu_idx;

	unsigned int idx_width = 1;

	if ( __sys_max_CPUs >= 10 ) {
		if ( __sys_max_CPUs >= 100 ) {				/* silly... */
			if ( __sys_max_CPUs >= 1000 )				/* crazy... */
				if ( __sys_max_CPUs >= 10000 )		/* psycho... */
					idx_width = 5;
				else
					idx_width = 4;
			else
				idx_width = 3;
		} else
			idx_width = 2;
	}

	char backstr[80];
	{
		unsigned int i = 0, prwidth = idx_width + 11;
		while ( i < prwidth && i < sizeof(backstr) )
			backstr[i++] = '\b';
		backstr[i] = '\0';
	}

	status_t overall_status = SUCCESS;

	for_each_cpu_in_mask (cpu, cpu_idx, *__sys_processors_mask) {

		boot_printf_normal(BOOT_PRF_PREFIX(mpboot) __CONSOLE_ANSI_SEQ_C_WHITE __encoding_symbol_FULL_SQUARE " " __CONSOLE_ANSI_SEQ_RESET "Bringing up CPU %s (idx=%*u)... ",
								 cpu_name(cpu), idx_width, cpu_index(cpu));

		cpu_set_offline(cpu);
		cpu_set_powered_down(cpu);
		cpu_set_suspended(cpu);

#ifndef FUNCTION_TRACE
		if ( pr_progressbar )
			boot_progressbar_print(&progressbar);
#else
		boot_printf_normal(__CONSOLE_ENDL);
#endif /* !FUNCTION_TRACE */

		if ( unlikely ( (status = mp_setup_AP_kernel_stack(boot_params, mpboot_params, cpu)) != SUCCESS ) )
			break;

		if ( unlikely ( (status = mp_setup_AP_cpu_object(boot_params, mpboot_params, cpu)) != SUCCESS ) )
			break;

		memory_barrier_mmio_write;
		memory_barrier_memory_write;

		/* Wake the CPU up! */
		status = mp_start_cpu(boot_params, cpu, ((pr_progressbar ? &progressbar : NULL)));

#ifndef FUNCTION_TRACE
		if ( __sys_logger->log_level < BOOTLOG_LEVEL_DEBUG )
			boot_progressbar_finalize(&progressbar, true);
#endif /* !FUNCTION_TRACE */

		if ( unlikely ( status != SUCCESS ) ) {
			cpumask_clear_idx(__sys_online_processors_mask, cpu_idx);
			cpumask_set_idx(__sys_faulty_processors_mask, cpu_idx);
			overall_status = status;
			boot_printf_error("FAILED! (Error: %s)" __CONSOLE_ENDL, _error_description(status));
			continue;
		}

		boot_printf_normal("%s: OK ", backstr);

		/* Acknowledge the AP and let it continue executing the next boot phases */
		status = mp_ack_cpu(boot_params, cpu, NULL);

		if ( likely ( status == SUCCESS ) ) {
			cpumask_set_idx(__sys_online_processors_mask, cpu_idx);
		} else {
			overall_status = status;
			boot_printf_error(": Error (%s) ", _error_description(status));
		}

		boot_puts_normal(__CONSOLE_ENDL);
	}

	memory_barrier_memory_write;

	mp_remove_AP_boot_page_tables(boot_params, mpboot_params);
	mp_restore_warm_reset_vector(boot_params);
	mp_remove_AP_bootstrap_code(boot_params, mpboot_params);

	cpumask_set_idx(__sys_processors_mask, 0);

#ifdef DEBUG
	for_each_cpu_in_mask (cpu, cpu_idx, *__sys_processors_mask)
		function_postcondition ( cpu_index(cpu) == cpu_idx );
#endif /* DEBUG */

	return overall_status;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_initialize_AP_cpu
 * Description   : Start the generic CPU initialization sequence for the AP CPU @cpu optionally printing progress
 *                 prompt via @progressbar.
 ********************************************************************************************************************/

extern status_t
__arch_x86_mp_initialize_AP_cpu (const system_configuration_t *const sysconfig, __arch_x86_cpu_t *const cpu,
											bool print_progressbar, bool wait_completion)
{
	debug_printf_function_trace("sysconfig=%p,cpu=%p,print_progress=%d,wait_completion=%d",
		sysconfig, cpu, print_progressbar, wait_completion);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( cpu != NULL );

	function_postcondition ( cpu_is_online(cpu) );
	function_postcondition ( !cpu_is_powered_down(cpu) );

	status_t status = __sys_Status_ERROR_General_Fault;

	boot_progressbar_ctx_t progressbar;

#ifndef FUNCTION_TRACE
	char progressbar_buffer[60];
	if ( print_progressbar )
		boot_progressbar_create(&progressbar, progressbar_buffer, sizeof(progressbar_buffer),
			BOOTLOG_LEVEL_NORMAL, 10, true, true, true);
#endif /* !FUNCTION_TRACE */

	/* Instruct the AP @cpu to start its CPU initialization procedure. */
	status = mp_start_AP_cpu_initialization(sysconfig->boot_parameters, cpu, (print_progressbar ? &progressbar : NULL), wait_completion);

#ifndef FUNCTION_TRACE
		if ( print_progressbar )
			boot_progressbar_finalize(&progressbar, true);
#endif /* !FUNCTION_TRACE */

	if ( unlikely ( status != SUCCESS ) ) {
		cpumask_clear_idx(__sys_online_processors_mask, cpu_index(cpu));
		cpumask_set_idx(__sys_offline_processors_mask, cpu_index(cpu));
		cpumask_set_idx(__sys_faulty_processors_mask, cpu_index(cpu));
		boot_printf_warning(BOOT_PRINTF_WARNING_STATUS_FORMAT(status, "%s", "Failed not initialize CPU"));
	}

	return status;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_mp_initialize_AP_cpus
 * Description   : Same as `__arch_x86_mp_initialize_AP_cpu' but initializes all of the online AP CPUs in the system.
 *********************************************************************************************************************/

extern status_t
__arch_x86_mp_initialize_AP_cpus (const system_configuration_t *const sysconfig, bool print_progressbar,
											 bool wait_completion, bool wait_for_each)
{
	debug_printf_function_trace("sysconfig=%p,print_progressbar=%d,wait_completion=%d,wait_for_each=%d",
		sysconfig, print_progressbar, wait_completion, wait_for_each);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );

	/* Are there any online application processors? */
	if ( cpumask_fls(__sys_online_processors_mask) == 0 )
		return SUCCESS;

	status_t status = __sys_Status_ERROR_General_Fault;

	boot_progressbar_ctx_t progressbar;

#ifndef FUNCTION_TRACE
	char progressbar_buffer[60];
	if ( print_progressbar )
		boot_progressbar_create(&progressbar, progressbar_buffer, sizeof(progressbar_buffer),
										BOOTLOG_LEVEL_NORMAL, 10, true, true, true);
#endif /* !FUNCTION_TRACE */

	__arch_x86_cpu_t* cpu;
	cpuidx_t cpu_idx;

	assert ( __sys_online_processors_mask != NULL );

	define_static_cpumask(processors_mask, __sys_max_CPUs);
	cpumask_copy((cpumask_t *) &processors_mask, __sys_online_processors_mask);

	/* Remove the bootstrap cpu (index 0) temporarily from the online CPU mask so
	 * only AP will initiate their CPU initialization procedure here. */
	cpumask_clear_idx((cpumask_t *) &processors_mask, __sys_boot_cpu_index);

	for_each_cpu_in_mask (cpu, cpu_idx, processors_mask) {

		if (print_progressbar )
			boot_printf_normal(BOOT_PRF_PREFIX(CPU_init) "Initializing %s CPU (idx=%u)... ", cpu_name(cpu), cpu_index(cpu));

#ifndef FUNCTION_TRACE
		if ( print_progressbar )
			boot_progressbar_print(&progressbar);
#else
		boot_printf_normal(__CONSOLE_ENDL);
#endif /* !FUNCTION_TRACE */

		/* Instruct the AP @cpu to start its CPU initialization procedure. */
		status = mp_start_AP_cpu_initialization(sysconfig->boot_parameters, cpu, (print_progressbar ? &progressbar : NULL), wait_for_each);

#ifndef FUNCTION_TRACE
		if ( print_progressbar )
			boot_progressbar_finalize(&progressbar, true);
#endif /* !FUNCTION_TRACE */

		if ( unlikely ( status != SUCCESS ) ) {
			cpumask_clear_idx(__sys_online_processors_mask, cpu_index(cpu));
			cpumask_set_idx(__sys_offline_processors_mask, cpu_index(cpu));
			cpumask_set_idx(__sys_faulty_processors_mask, cpu_index(cpu));
			if (print_progressbar )
				boot_printf_warning(BOOT_PRINTF_WARNING_STATUS_FORMAT(status, "%s -> Disabling this CPU.", "Failed not initialize CPU"));
			continue;
		}

		if ( print_progressbar )
			boot_puts_normal("\b\b\b\b: Completed successfully." __CONSOLE_ENDL);

	} /* for_each_cpu_in_mask */

	if ( wait_completion ) {

		/* Catch up with all of the online application processor CPUs, brought up in the
		 * previous phase, to complete their initialization sequence to the point where
		 * tasks execution and external interrupts (IRQs) servicing & handling is possible.
		 */

		status = SUCCESS;

		for_each_cpu_in_mask (cpu, cpu_idx, processors_mask) {

			long timeout = AP_INIT_COMPLETE_TIMEOUT_USEC;

			while ( !cpu_is_suspended(cpu) && timeout > 0 ) {
				__arch_x86_CPU_TSC_timer_delay(__arch_x86_boot_cpu->tsc_timer, AP_POLL_INTERVAL_USEC);
				timeout -= AP_POLL_INTERVAL_USEC;
			}

			if ( unlikely ( !cpu_is_suspended(cpu) ) ) {
				define_function_error(__x86_Status_X_mp_All_APs_Init_Completion_Timeout,
											 "Some Application Processor (AP) CPUs did not complete their initialization sequence");
				status = function_error_reference(__x86_Status_X_mp_All_APs_Init_Completion_Timeout);
			}
		} /* for_each_cpu_in_mask */
	} /* wait_completion */

	return status;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                              _              //
 //  |  Entry point in the kernel address space for x86 application processors (APs)  |             //
 //  V                                                                                V             //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_AP_init
 * Description   : The C initialization code for the application processor.
 * Notes         : This is the very first function each AP in the system executes upon completing the MP bootstrap
 *                 and entering the kernel's C environment.
 ********************************************************************************************************************/

extern const bootstrap_parameters_t *
__arch_x86_mp_AP_init (const __arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("mpboot_params=%p", mpboot_params);

	function_precondition ( mpboot_params != NULL );

	function_precondition ( __arch_x86_current_cpu != NULL );
	/* Verify that the current cpu pointer is valid and does not point to the BSP by mistake. */
	function_precondition ( __arch_x86_current_cpu != __arch_x86_boot_cpu );

	function_precondition ( __arch_x86_current_cpu->stack.pointer.virtual_address != NULL );
	function_precondition ( __arch_x86_current_cpu->stack.pointer.physical_address != (phys_addr_t) NULL );
	function_precondition ( __arch_x86_current_cpu->stack.size >= PAGE_SIZE );

	const bootstrap_parameters_t *const boot_params = (bootstrap_parameters_t *) mpboot_params->bootstrap_parameters;
	function_precondition ( boot_params != NULL );

	cpu_clear_powered_down(__arch_x86_current_cpu);
	memory_barrier_memory_write;

	/* Let the BSP CPU know we are up and running! */
	cpu_set_online(__arch_x86_current_cpu);
	assert ( cpu_is_online(__arch_x86_current_cpu) );
	memory_barrier_memory_full;

	/* Wait for the BSP CPU to acknowledge our existence... */

	long timeout = AP_ACK_TIMEOUT_USEC;

	while ( !cpu_is_powered_down(__arch_x86_current_cpu) && timeout > 0 ) {
		__arch_x86_CPU_TSC_timer_delay(__arch_x86_boot_cpu->tsc_timer, AP_POLL_INTERVAL_USEC);
		timeout -= AP_POLL_INTERVAL_USEC;
	}

	if ( unlikely ( !cpu_is_powered_down(__arch_x86_current_cpu) ) ) {
		boot_printf_warning(BOOT_PRF_PREFIX(mpboot) BOOT_PRINTF_WARNING_FORMAT("Warning: BSP Acknowledge Timeout:" __CONSOLE_ANSI_SEQ_RESET " The AP CPU %u did not receive bootstrap acknowledge from the BSP CPU.",
								  cpu_index(__arch_x86_current_cpu)));
		return NULL;
	}

	__arch_x86_probe_and_parse_CPUID_information(__arch_x86_current_cpu);
	__arch_x86_detect_cpu_clock_frequencies(__arch_x86_current_cpu);

	const frequency_t nominal_frequency_rating = cpu_get_nominal_frequency_rating(__arch_x86_current_cpu);
	const frequency_t minimum_frequency_rating = cpu_get_minimum_frequency_rating(__arch_x86_current_cpu);
	const frequency_t maximum_frequency_rating = cpu_get_maximum_frequency_rating(__arch_x86_current_cpu);

	char fmted_freq_str[36];

	if ( likely ( cpu_is_powered_down(__arch_x86_current_cpu) ) ) {

		boot_printf_normal("- " __CONSOLE_ANSI_SEQ_C_BRWHITE "cpu%u" __CONSOLE_ANSI_SEQ_RESET ": %s" __encoding_symbol_REGISTERED " %s",
			cpu_index(__arch_x86_current_cpu), cpu_vendor_name(__arch_x86_current_cpu), cpu_model_name(__arch_x86_current_cpu));

		if ( nominal_frequency_rating > 0 )
			boot_printf_normal(" @ %s ",
				__snprintf_frequency_with_suffix(nominal_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
		else if ( minimum_frequency_rating > 0 && maximum_frequency_rating > 0 )
			boot_printf_normal(" @ %s/%s ",
				__snprintf_frequency_with_suffix(minimum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true),
				__snprintf_frequency_with_suffix(maximum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
		else if ( minimum_frequency_rating > 0 && maximum_frequency_rating <= 0 )
			boot_printf_normal(" @ %s ",
				__snprintf_frequency_with_suffix(minimum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
		else if ( minimum_frequency_rating <= 0 && maximum_frequency_rating > 0 )
			boot_printf_normal(" @ %s ",
				__snprintf_frequency_with_suffix(maximum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
		else
			boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET " ");

		boot_printf_normal(__CONSOLE_ANSI_SEQ_RESET "id (F:%Xh,M:%Xh,S:%Xh) ",
			__arch_x86_current_cpu->information.version.family_id,
			__arch_x86_current_cpu->information.version.model_id,
			__arch_x86_current_cpu->information.version.stepping_id);

		boot_printf_normal(__CONSOLE_ANSI_SEQ_RESET "at (P:%u,C:%u,T:%u)",
			__arch_x86_current_cpu->information.topology_package_id.topology_level_number,
			__arch_x86_current_cpu->information.topology_core_id.topology_level_number,
			__arch_x86_current_cpu->information.topology_smt_id.topology_level_number);
	}

	assert ( cpu_is_online(__arch_x86_current_cpu) );

	cpu_clear_powered_down(__arch_x86_current_cpu);
	memory_barrier_memory_write;

	cpu_set_suspended(__arch_x86_current_cpu);
	memory_barrier_memory_full;

	/* Now sit tight and wait for the BSP to signal us to continue initialization sequence */
	while ( cpu_is_suspended(__arch_x86_current_cpu) )
		__arch_x86_CPU_TSC_timer_delay(__arch_x86_boot_cpu->tsc_timer, AP_POLL_INTERVAL_USEC);

	assert ( !cpu_is_suspended(__arch_x86_current_cpu) );
	assert ( cpu_is_online(__arch_x86_current_cpu) );

	boot_printf_debug(BOOT_PRF_PREFIX(mpboot) "[DEBUG]: CPU %s (idx=%u) is starting its initialization sequence... " __CONSOLE_ENDL,
		cpu_name(__arch_x86_current_cpu), cpu_index(__arch_x86_current_cpu));

	/* Clean and cache and TLB residues */
	__arch_x86_writeback_invalidate_cache();
	__arch_x86_flush_instruction_pipeline();
	__arch_x86_flush_tlb_globally();

	/* Initialize the AP CPU: Set up segments, system descriptors, exception and interrupts, IPI, timers, etc. */
	__arch_x86_initialize_AP_cpu(__arch_x86_current_cpu);

	assert ( !cpu_is_powered_down(__arch_x86_current_cpu) );
	assert ( !cpu_is_suspended(__arch_x86_current_cpu) );
	assert ( cpu_is_online(__arch_x86_current_cpu) );

	/* Ensure initialization is completed and committed before signaling the BSP that we're ready. */
	memory_barrier_memory_full;

	/* Signal the BSP that we're ready and waiting to start the heavy lifting */
	cpu_set_suspended(__arch_x86_current_cpu);

	assert ( !cpu_is_powered_down(__arch_x86_current_cpu) );
	assert ( cpu_is_online(__arch_x86_current_cpu) );
	assert ( cpu_is_suspended(__arch_x86_current_cpu) );

	return boot_params;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_AP_main
 * Description   : This is the first function each AP in the system executes upon completing the MP bootstrap and C
 *                 initialization and entering the kernel's C runtime environment.
 ********************************************************************************************************************/

extern void
__arch_x86_mp_AP_main (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	/* Verify that the current cpu pointer is valid and does not point to the BSP by mistake. */
	function_precondition ( __arch_x86_current_cpu != NULL );
	function_precondition ( __arch_x86_current_cpu != __arch_x86_boot_cpu );
	function_precondition ( cpu_index(__arch_x86_current_cpu) != cpu_index(__arch_x86_boot_cpu) );

	function_precondition ( __arch_x86_current_cpu->stack.pointer.virtual_address != NULL );
	function_precondition ( __arch_x86_current_cpu->stack.pointer.physical_address != (phys_addr_t) NULL );
	function_precondition ( __arch_x86_current_cpu->stack.size >= PAGE_SIZE );

	boot_printf_debug(BOOT_PRF_PREFIX(mpboot) "[DEBUG]: CPU %s (idx=%u) entered its main C routine." __CONSOLE_ENDL,
		cpu_name(__arch_x86_current_cpu), cpu_index(__arch_x86_current_cpu));

	boot_printf_debug(BOOT_PRF_PREFIX(mpboot) "[DEBUG]: CPU %s (idx=%u) ‘%s’ kernel stack is based at %p." __CONSOLE_ENDL,
		cpu_name(__arch_x86_current_cpu), cpu_index(__arch_x86_current_cpu), __func__, __sys_kernel_stack);

	/* Wait for the boot CPU to signal the other (AP) processors to continue execution, probably
	 * after basic kernel initialization is completed in `__sys_kernel_init_complete' function in kernel/init.c
	 */
	spinlock_lock(&__hal_to_cpu(__arch_x86_current_cpu)->spinlock);

	extern _Noreturn status_t __kernel_Main_trampoline (const system_configuration_t *const sysconfig);
	__kernel_Main_trampoline(sysconfig);

	/* should not return */

	for ( ;; )
		__arch_x86_cpu_halt_disable_interrupts();
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_start_cpu
 * Description   : Start the given CPU bringing it online and preparing it for the hard work :-)
 ********************************************************************************************************************/

static status_t
mp_start_cpu (const bootstrap_parameters_t *const boot_params, __arch_x86_cpu_t *const cpu,
				  boot_progressbar_ctx_t *const progressbar)
{
	debug_printf_function_trace("boot_params=%p,cpu=%p,progressbar=%p", boot_params, cpu, progressbar);

	function_precondition ( boot_params != NULL );

	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );

	function_precondition ( __arch_x86_boot_cpu != NULL );
	function_precondition ( __arch_x86_boot_cpu->local_apic != NULL );
	function_precondition ( cpu_index(cpu) != cpu_index(__arch_x86_boot_cpu)  );

	if ( unlikely ( cpu_is_online(cpu) ) )
		return SUCCESS;

	status_t status = __sys_Status_ERROR_General_Fault;

	/*
	 * Asserting IPI of application processors (APs) to start executing the operating system initial MP bootstrap
	 * code (trampoline) by following the Universal Startup Algorithm described by the Intel® MultiProcessor
	 * Specifications (MPS) v1.1/4 section B.4.
	 * Basically, the algorithm consists of a sequence of interprocessor interrupts (IPIs) and short programmatic
	 * delays to allow the APs to respond to the wakeup commands.
	 */

	const unsigned int sibling_apic_id = cpu->local_apic->apic_ID;
	const unsigned long warm_reset_vector = boot_params->architecture->mp_trampoline_physaddr;

	/* Startup vectors are limited to a 4-kilobyte page boundary in the
	 * first megabyte of the address space. */
	function_precondition ( warm_reset_vector < Size_1MiB && (warm_reset_vector & PAGE_MASK) == 0 );

	debug_printf_trace("The AP bootstrap warm reset vector is located at physaddr 0x%lx.", warm_reset_vector);

	assert ( __sys_logger != NULL );

	boot_printf_debug(BOOT_PRF_PREFIX(mpboot) "[DEBUG]: Sending INIT IPI to %s CPU #%u, APIC ID %u... " __CONSOLE_ENDL,
		cpu_name(cpu), cpu_index(cpu), sibling_apic_id);

	/* Send INIT IPI to reset the remote CPU identified by its APIC ID @sibling_apic_id */
	status = __arch_x86_lapic_send_ipi_INIT(__arch_x86_boot_cpu->local_apic, cpu->local_apic);

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf_debug("Failed! (Could not assert INIT IPI to %s CPU #%u, APIC ID %u)" __CONSOLE_ENDL,
			cpu_name(cpu), cpu_index(cpu), sibling_apic_id);
		define_function_error(__x86_Status_X_mp_INIT_Assert_Failed, "Could not assert INIT IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_mp_INIT_Assert_Failed);
	}

	boot_printf_debug("OK" __CONSOLE_ENDL);

	/*
	 * Send STARTUP IPI to enter bootstrap code. Sending it twice is part of the iMPS standard but
	 * regular hardware is supposed to only accept a STARTUP when it is in the halted state due to
	 * an INIT so the second should be ignored.
	 */

	boot_printf_debug(BOOT_PRF_PREFIX(mpboot) "[DEBUG]: Sending STARTUP IPI (warm reset vector at 0x%lx) to CPU #%u, APIC ID %u... " __CONSOLE_ENDL,
		warm_reset_vector, cpu_index(cpu), sibling_apic_id);

	/*
	 * The STARTUP IPI causes the target processor to start executing in Real Mode from address
	 * 000VV000h, where VV is an 8-bit vector that is part of the IPI message. Startup vectors are
	 * limited to a 4-kilobyte page boundary in the first megabyte of the address space.
	 */

	status = __arch_x86_lapic_send_ipi_STARTUP(__arch_x86_boot_cpu->local_apic, cpu->local_apic, warm_reset_vector);

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf_debug("Failed! (Could not assert STARTUP to %s CPU #%u, APIC ID %u)" __CONSOLE_ENDL,
			cpu_name(cpu), cpu_index(cpu), sibling_apic_id);
		define_function_error(__x86_Status_X_mp_STARTUP_Assert_Failed, "Could not assert STARTUP IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_mp_STARTUP_Assert_Failed);
	}

	boot_printf_debug("OK (CPU #%u, APIC ID %u)" __CONSOLE_ENDL, cpu_index(cpu), sibling_apic_id);

	long timeout = AP_UP_TIMEOUT_USEC;
	unsigned int timeout_percentage = 0;

	while ( !cpu_is_online(cpu) && timeout > 0 ) {

		__arch_x86_CPU_TSC_timer_delay(__arch_x86_boot_cpu->tsc_timer, AP_POLL_INTERVAL_USEC);
		timeout -= AP_POLL_INTERVAL_USEC;

		if ( progressbar != NULL ) {
			timeout_percentage = ((AP_UP_TIMEOUT_USEC - timeout) * 100) / AP_UP_TIMEOUT_USEC;
			boot_progressbar_print_progress(progressbar, timeout_percentage);
		}
	}

	if ( unlikely ( !cpu_is_online(cpu) ) ) {
		define_function_error(__x86_Status_X_mp_AP_Wakeup_Timeout, "AP Wakeup Timeout");
		return function_error_reference(__x86_Status_X_mp_AP_Wakeup_Timeout);
	}

	function_postcondition ( cpu_is_online(cpu) );

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_ack_cpu
 * Description   : Wait for the CPU to be brought online and acknowledge its membership within the system.
 ********************************************************************************************************************/

static status_t
mp_ack_cpu (const bootstrap_parameters_t* boot_params, __arch_x86_cpu_t* cpu, boot_progressbar_ctx_t* progressbar)
{
	debug_printf_function_trace("boot_params=%p,cpu=%p,progressbar=%p", boot_params, cpu, progressbar);

	function_precondition ( boot_params != NULL );

	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );

	function_precondition ( __arch_x86_boot_cpu != NULL );
	function_precondition ( __arch_x86_boot_cpu->local_apic != NULL );
	function_precondition ( cpu_index(cpu) != cpu_index(__arch_x86_boot_cpu)  );

	/* Signal the AP that we acknowledge its existence:
	 * By (our) convention the BSP raises the powered down bit of an online AP to
	 * signal the AP to return a response and in turn the AP lowers it to acknowledge. */
	cpu_set_powered_down(cpu);
	memory_barrier_memory_full;

	long timeout = AP_ACK_TIMEOUT_USEC;

	while ( cpu_is_powered_down(cpu) && timeout > 0 ) {
		__arch_x86_CPU_TSC_timer_delay(__arch_x86_boot_cpu->tsc_timer, AP_POLL_INTERVAL_USEC);
		timeout -= AP_POLL_INTERVAL_USEC;
	}

	if ( unlikely ( cpu_is_powered_down(cpu) ) ) {
		define_function_error(__x86_Status_X_mp_AP_Acknowledge_Timeout, "AP Acknowledge Timeout");
		return function_error_reference(__x86_Status_X_mp_AP_Acknowledge_Timeout);
	}

	function_postcondition ( cpu_is_online(cpu) );
	function_postcondition ( !cpu_is_powered_down(cpu) );

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_start_AP_cpu_initialization
 * Description   : Instruct an Application Processor (AP) to start its CPU initialization procedure.
 ********************************************************************************************************************/

static status_t
mp_start_AP_cpu_initialization (const bootstrap_parameters_t* boot_params, __arch_x86_cpu_t* cpu,
										  boot_progressbar_ctx_t* progressbar, bool wait_completion)
{
	debug_printf_function_trace("boot_params=%p,cpu=%p,progressbar=%p,wait_completion=%d",
		boot_params, cpu, progressbar, wait_completion);

	function_precondition ( boot_params != NULL );
	function_precondition ( cpu != NULL );

	function_precondition ( __arch_x86_boot_cpu != NULL );
	function_precondition ( __arch_x86_boot_cpu->local_apic != NULL );
	function_precondition ( cpu_index(cpu) != cpu_index(__arch_x86_boot_cpu)  );
	function_precondition ( cpu != __arch_x86_boot_cpu );

	if ( unlikely ( !cpu_is_online(cpu) || cpu_is_powered_down(cpu) ) ) {
		define_function_error(__x86_Status_X_mp_AP_Init_Failed, "Could not start CPU initialization (CPU is offline or powered down)");
		return function_error_reference(__x86_Status_X_mp_AP_Init_Failed);
	}

	/*
	 * Signal the AP that it should start its initialization sequence.
	 * By (our) convention the BSP sets the powered down status bit and clears the suspended
	 * status bit of an online AP to signal it to start the initialization sequence.
	 * In response the AP sets its online status bit to acknowledge the BSP that it
	 * has accepted the request for initiating an initialization sequence.
	 */
	cpu_clear_suspended(cpu);
	memory_barrier_memory_write;

	if ( !wait_completion )
		return SUCCESS;

	/*
	 * Wait for the AP to complete its initialization sequence if requested.
	 * By (our) convention the BSP waits for the AP to become not suspended.
	 */

	long timeout = AP_INIT_COMPLETE_TIMEOUT_USEC;
	unsigned int timeout_percentage;

	while ( !cpu_is_suspended(cpu) && timeout > 0 ) {

		__arch_x86_CPU_TSC_timer_delay(__arch_x86_boot_cpu->tsc_timer, AP_POLL_INTERVAL_USEC);
		timeout -= AP_POLL_INTERVAL_USEC;

		if ( progressbar != NULL ) {
			timeout_percentage = ((AP_INIT_COMPLETE_TIMEOUT_USEC - timeout) * 100) / AP_INIT_COMPLETE_TIMEOUT_USEC;
			boot_progressbar_print_progress(progressbar, timeout_percentage);
		}
	}

	if ( unlikely ( !cpu_is_suspended(cpu) ) ) {
		define_function_error(__x86_Status_X_mp_AP_Init_Completion_Timeout,
									 "The Application Processor (AP) CPU did not complete its initialization sequence");
		return function_error_reference(__x86_Status_X_mp_AP_Init_Completion_Timeout);
	}

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_setup_warm_reset_vector
 * Description   : Initialize the MP warm reset vector as per the iMPS1.1/4 requirements before starting the APs.
 ********************************************************************************************************************/

static inline status_t
mp_setup_warm_reset_vector (const bootstrap_parameters_t* boot_params)
{
	debug_printf_function_trace("boot_params=%p", boot_params);

	function_precondition ( boot_params != NULL );

	/* Startup vectors are limited to a 4-kilobyte page boundary in the
	 * first megabyte of the address space. */
	function_precondition ( boot_params->architecture->mp_trampoline_physaddr < Size_1MiB
		&& (boot_params->architecture->mp_trampoline_physaddr & PAGE_MASK) == 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	/* Intel MPS v1.1/4: The BSP must initialize BIOS shutdown code to 0Ah so that the AP will
	 * skip the BIOS's Power-On Self Test (POST).
	 * Also initialize the warm reset vector (DWORD based at 40:67) to point to the AP startup
	 * code (the MP trampoline). */
	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC, 0x0F);					/* select shutdown code */
	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC_DATA_PORT, 0x0A);

	/* the warm reset vector is located at 40:67 (segment 0x40 offset 0x67) */
	const phys_addr_t wrv_physaddr_page = mm_align_physaddr_to_page(WARM_RESET_VECTOR);

	status =
		__arch_x86_map_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
												  wrv_physaddr_page, PAGE_SIZE, PG_F_RW | PG_F_NX | PG_F_V, NULL);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	unsigned short *const warm_reset_vector =
		(unsigned short *) ((char *) __x86_mm_phys_to_virt_addr(wrv_physaddr_page) + WARM_RESET_VECTOR);

	debug_printf_trace("Preparing the warm reset vector at 40:67 (mapped to %p) for booting the AP CPUs... ", warm_reset_vector);

	warm_reset_vector[0] = boot_params->architecture->mp_trampoline_physaddr & 0xF;
	warm_reset_vector[1] = boot_params->architecture->mp_trampoline_physaddr >> 4;

	memory_barrier_mmio_write;

	__arch_x86_unmap_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
												 wrv_physaddr_page, PAGE_SIZE);
	__arch_x86_flush_tlb_globally();

	debug_puts_trace("COMPLETED: The warm reset vector (40:67) has been initialized successfully.");

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_restore_warm_reset_vector
 * Description   : Restore the CMOS shutdown code and the warm reset vector to 0.
 ********************************************************************************************************************/

static inline status_t
mp_restore_warm_reset_vector (const bootstrap_parameters_t* boot_params)
{
	debug_printf_function_trace("boot_params=%p", boot_params);

	function_precondition ( boot_params != NULL );

	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC, 0x0F);					/* select shutdown code */
	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC_DATA_PORT, 0x00);

	/* the warm reset vector is located at 40:67 (segment 0x40 offset 0x67) */
	const phys_addr_t wrv_physaddr_page = mm_align_physaddr_to_page(WARM_RESET_VECTOR);
	unsigned long wrv_virtaddr_page;

	status_t status =
		__arch_x86_map_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
												  wrv_physaddr_page, PAGE_SIZE, PG_F_RW | PG_F_NX | PG_F_V, (void **) &wrv_virtaddr_page);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	unsigned short *const warm_reset_vector = (unsigned short *) (wrv_virtaddr_page + WARM_RESET_VECTOR);

	debug_printf_trace("Restoring the warm reset vector at 40:67 (mapped to %p) to 0... ", warm_reset_vector);

	warm_reset_vector[0] = 0;
	warm_reset_vector[1] = 0;

	memory_barrier_mmio_write;

	__arch_x86_unmap_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
												 wrv_physaddr_page, PAGE_SIZE);
	__arch_x86_flush_tlb_globally();

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_setup_AP_bootstrap_code
 * Description   : Set up the application processor (AP) bootstrap code by copying it to the first 1MiB page of the
 *                 physical memory map. This is done because APs come out of reset in realmode and thus can address
 *                 up to 1MiB of the physical address space.
 ********************************************************************************************************************/

static inline status_t
mp_setup_AP_bootstrap_code (const bootstrap_parameters_t* boot_params, __arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("boot_params=%p,mpboot_params=%p", boot_params, mpboot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( mpboot_params != NULL );

	const size_t trampoline_size = (unsigned long) &__arch_x86_mp_trampoline_end - (unsigned long) &__arch_x86_mp_trampoline_start;

	/* Map the MP bootstrap code page(s) into the kernel virtual address space. */
	status_t status =
		__arch_x86_map_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
												  boot_params->architecture->mp_trampoline_physaddr, trampoline_size, PG_F_RW | PG_F_NX | PG_F_V, NULL);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	/*
	 * Copy the trampoline code to the first 1MiB at physpage 2 and apply address fixups such as
	 * the GDT descriptor and trampoline pointers so that the APs can locate their data in realmode
	 * and can start bootstrap procedure for themselves.
	 */

	unsigned char *const dst_tramp = __x86_mm_phys_to_virt_addr(boot_params->architecture->mp_trampoline_physaddr);
	unsigned char *const src_tramp = (unsigned char *) &__arch_x86_mp_trampoline_start;

	assert ( dst_tramp != src_tramp );
	assert ( dst_tramp < (src_tramp + trampoline_size) || dst_tramp > (src_tramp + trampoline_size) );
	assert ( (dst_tramp + trampoline_size) < src_tramp || (dst_tramp + trampoline_size) > src_tramp );

	debug_printf_trace("Copying source trampoline code at %p size %zu bytes to MP bootstrap at physaddr %pa (virtaddr %p)... ",
		&__arch_x86_mp_trampoline_start, trampoline_size, boot_params->architecture->mp_trampoline_physaddr, dst_tramp);

	memcpy(dst_tramp, src_tramp, trampoline_size);

#ifdef DIAGNOSTICS
	if ( memcmp(dst_tramp, src_tramp, trampoline_size) != 0 ) {
		debug_printf_trace("ERROR: Could not copy the source trampoline to the MP bootstrap at physical page no. %u.",
			mm_ppn_of_physaddr(boot_params->architecture->mp_trampoline_physaddr));
		return __sys_Status_ERROR_General_Fault;
	}
#endif /* DIAGNOSTICS */

	/* Set up the MP bootstrap parameters @mpboot_params such as the address location fixups. */
	mp_prepare_bootstrap_parameters(boot_params, dst_tramp, mpboot_params);

	/* Relocate the MP bootstrap and trampoline code from @src_tramp to @dst_tramp. */
	mp_relocate_trampoline(boot_params, dst_tramp, mpboot_params);

	/* Commit the changes before the APs are woken up. */
	memory_barrier_memory_write;

	/* Flush the local cache just in case the APs cannot cope with MP coherency. */
	__arch_x86_writeback_invalidate_cache();

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_remove_AP_bootstrap_code
 * Description   : Restore the environment set up by `mp_setup_AP_bootstrap_code'.
 ********************************************************************************************************************/

static inline status_t
mp_remove_AP_bootstrap_code (const bootstrap_parameters_t* boot_params, const __arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("boot_params=%p,mpboot_params=%p", boot_params, mpboot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( mpboot_params != NULL );

	const size_t trampoline_size = (unsigned long) &__arch_x86_mp_trampoline_end - (unsigned long) &__arch_x86_mp_trampoline_start;

	/* Remove the MP bootstrap code page(s) from the kernel virtual address space. */
	return __arch_x86_unmap_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
														  boot_params->architecture->mp_trampoline_physaddr, trampoline_size);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_get_bootstrap_parameters
 * Description   : Get the parameters block within the MP bootstrap trampoline.
 ********************************************************************************************************************/

static inline __arch_x86_MP_boot_parameters_t*
mp_get_bootstrap_parameters (const bootstrap_parameters_t *const boot_params)
{
	debug_printf_function_trace("boot_params=%p", boot_params);
	function_precondition ( boot_params != NULL );
	return (__arch_x86_MP_boot_parameters_t *)
				((char *) __x86_mm_phys_to_virt_addr(boot_params->architecture->mp_trampoline_physaddr) + MPBOOT_PARAMS_OFFSET);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_prepare_bootstrap_parameters
 * Description   : Prepare the MP bootstrap parameters for passing boot information from the BSP to the AP during
 *                 MP bootstrap procedure.
 ********************************************************************************************************************/

static inline void
mp_prepare_bootstrap_parameters (const bootstrap_parameters_t *const boot_params, void *const trampoline_addr,
											__arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("boot_params=%p,trampoline_addr=%p,mpboot_params=%p",
		boot_params, trampoline_addr, mpboot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( trampoline_addr != NULL );
	function_precondition ( mpboot_params != NULL );

	debug_printf_trace("Preparing the AP MP bootstrap parameters table at physaddr %pa.", __x86_mm_virt_to_phys_addr(mpboot_params));

	extern void __arch_x86_mp_ap_startup (const __arch_x86_MP_boot_parameters_t* mpboot_params);
	void (*p_mp_ap_startup)(const __arch_x86_MP_boot_parameters_t *) = __arch_x86_mp_ap_startup;

	/* ENTRY POINT: Update the virtual address of the AP kernel entry point. */
	mpboot_params->kernel_entry_point = (uint64_t) p_mp_ap_startup;

	/* TRAMPOLINE BASE ADDRESS: Update the real physical base address of the trampoline. */
	mpboot_params->trampoline_base_address = boot_params->architecture->mp_trampoline_physaddr;

	/* Pass the BSP boot parameters block. */
	mpboot_params->bootstrap_parameters = (uint64_t) boot_params;

	debug_printf_trace("COMPLETED: The AP MP bootstrap parameters table is ready at physaddr %pa.", __x86_mm_virt_to_phys_addr(mpboot_params));
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_relocate_trampoline
 * Description   : Relocate the MP bootstrap and trampoline code to their load address in physical memory by
 *                 applying the address fixup records in the bootstrap parameters block.
 ********************************************************************************************************************/

static inline void
mp_relocate_trampoline (const bootstrap_parameters_t *const boot_params, void *const _trampoline_addr,
								const __arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("boot_params=%p,trampoline_addr=%p,mpboot_params=%p",
		boot_params, _trampoline_addr, mpboot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( _trampoline_addr != NULL );
	function_precondition ( mpboot_params != NULL );

	const unsigned char *const trampoline_addr = _trampoline_addr;

	debug_printf_trace("Relocating the AP MP bootstrap and trampoline to physaddr %pa...", __x86_mm_virt_to_phys_addr(trampoline_addr));

	/* Apply trampoline pointer fixup. */
	volatile uint16_t *const trampoline_ptr_fixup = (uint16_t *) (trampoline_addr + mpboot_params->fixups.fixup_trampoline_pointer);
	*trampoline_ptr_fixup += boot_params->architecture->mp_trampoline_physaddr & 0xffff;

	/* Apply lm64bit startup pointer fixup. */
	volatile uint32_t *const lm64bit_trampoline_ptr_fixup = (uint32_t *) (trampoline_addr + mpboot_params->fixups.fixup_lm64bit_startup_pointer);
	*lm64bit_trampoline_ptr_fixup += boot_params->architecture->mp_trampoline_physaddr;

	/* Apply 32bit protected mode boot GDT descriptor pointer fixup. */
	volatile __arch_x86_descriptor_pointer_32bit_t *const pm32bit_gdt_desc_fixup =
		(__arch_x86_descriptor_pointer_32bit_t *) (trampoline_addr + mpboot_params->fixups.fixup_pm32bit_gdt_descriptor);
	pm32bit_gdt_desc_fixup->base[0] += boot_params->architecture->mp_trampoline_physaddr & 0xffff;
	pm32bit_gdt_desc_fixup->base[1] += (boot_params->architecture->mp_trampoline_physaddr >> 16) & 0xffff;

	/* Apply 64bit long mode boot GDT descriptor pointer fixup. */
	volatile __arch_x86_descriptor_pointer_32bit_t *const lm64bit_gdt_desc_fixup =
		(__arch_x86_descriptor_pointer_32bit_t *) (trampoline_addr + mpboot_params->fixups.fixup_lm64bit_gdt_descriptor);
	lm64bit_gdt_desc_fixup->base[0] += boot_params->architecture->mp_trampoline_physaddr & 0xffff;
	lm64bit_gdt_desc_fixup->base[1] += (boot_params->architecture->mp_trampoline_physaddr >> 16) & 0xffff;

	/* Apply AP bootstrap page table pointer fixup. */
	volatile uint32_t *const pgtable_fixup = (uint32_t *) (trampoline_addr + mpboot_params->fixups.fixup_trampoline_pgtable_pointer);
#ifdef __x86_64__
	*pgtable_fixup += mpboot_params->trampoline_pml4t_address;
#else
	*pgtable_fixup += mpboot_params->trampoline_pgdir_address;
#endif /* __x86_64__ */

	/* Commit the changes before the APs access the MP trampoline. */
	memory_barrier_memory_write;

	debug_printf_trace("COMPLETED: The AP MP bootstrap and trampoline code were relocated to physaddr %pa.", __x86_mm_virt_to_phys_addr(trampoline_addr));
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_setup_AP_boot_page_tables
 * Description   : Setup the AP boot page tables used by the AP in the process of loading the kernel addrspace.
 ********************************************************************************************************************/

static status_t
mp_setup_AP_boot_page_tables (const bootstrap_parameters_t *const boot_params,
										const __arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("boot_params=%p,mpboot_params=%p", boot_params, mpboot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( mpboot_params != NULL );

	debug_printf_trace("AP bootstrap parameters: trampoline_base_physaddr=%pa, trampoline_pgtbl_physaddr=%pa.",
		boot_params->architecture->mp_trampoline_physaddr, mpboot_params->trampoline_pgtbl_base_address);

	const phys_addr_t trampoline_base_physaddr = boot_params->architecture->mp_trampoline_physaddr;
	const size_t trampoline_size = (unsigned long) &__arch_x86_mp_trampoline_end - (unsigned long) &__arch_x86_mp_trampoline_start;
	const phys_addr_t trampoline_end_physaddr = trampoline_base_physaddr + trampoline_size;

	const phys_addr_t trampoline_pgtbl_physaddr	= mpboot_params->trampoline_pgtbl_base_address;
	const phys_addr_t trampoline_pgtbl_size		= mpboot_params->trampoline_pgtbl_size;
	unsigned char *const trampoline_page_table	= __x86_mm_phys_to_virt_addr(trampoline_pgtbl_physaddr);

	__arch_x86_page_table_t *const trampoline_pgtbl					= (__arch_x86_page_table_t *) 				(trampoline_page_table);
	__arch_x86_page_directory_t *const trampoline_pgdir			= (__arch_x86_page_directory_t *)			(trampoline_pgtbl	+ 1);
	__arch_x86_pagedir_pointer_table_t *const trampoline_pdpt	= (__arch_x86_pagedir_pointer_table_t *)	(trampoline_pgdir	+ 1);
	__arch_x86_pml4_table_t *const trampoline_pml4t					= (__arch_x86_pml4_table_t *)					(trampoline_pdpt	+ 1);

	assert ( (unsigned long) (trampoline_pgtbl + 1) <= ((unsigned long) trampoline_page_table + trampoline_pgtbl_size) );
	assert ( (unsigned long) (trampoline_pgdir + 1) <= ((unsigned long) trampoline_page_table + trampoline_pgtbl_size) );
	assert ( (unsigned long) (trampoline_pdpt + 1) <= ((unsigned long) trampoline_page_table + trampoline_pgtbl_size) );
	assert ( (unsigned long) (trampoline_pml4t + 1) <= ((unsigned long) trampoline_page_table + trampoline_pgtbl_size) );

	debug_printf_trace("Initializing the AP bootstrap page table at physaddr %pa (virtaddr %pa) containing %lu pages (total of %zu bytes)",
		trampoline_pgtbl_physaddr, trampoline_pgtbl, divide_round_up(trampoline_pgtbl_size, PAGE_SIZE), trampoline_pgtbl_size);

	/* Map the MP bootstrap page tables into the kernel virtual address space @trampoline_page_table. */
	status_t status =
		__arch_x86_map_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
												  trampoline_pgtbl_physaddr, trampoline_pgtbl_size, PG_F_RW | PG_F_NX | PG_F_V, NULL);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	memset(trampoline_page_table, 0, trampoline_pgtbl_size);

	const virt_addr_t trampoline_ident_virtaddr = (virt_addr_t) trampoline_base_physaddr;

	/*
	 * Install the Page Table Entries (PTEs) associated with the MP trampoline.
	 */

	unsigned int trampoline_pte_idx = mm_va_pte_index_of(trampoline_ident_virtaddr);
	phys_addr_t physaddr = trampoline_base_physaddr;

	while ( trampoline_pte_idx < NR_PAGE_TABLE_ENTRIES && physaddr <= trampoline_end_physaddr ) {
		__arch_x86_mm_page_table_set_pte(trampoline_pgtbl, trampoline_pte_idx, physaddr, PG_F_RO | PG_F_V);
		physaddr += PAGE_SIZE;
		trampoline_pte_idx++;
	}

	/*
	 * Install the Page Directory Entries (PDEs) associated with the MP trampoline.
	 */

	unsigned int trampoline_pde_idx = mm_va_pde_index_of(trampoline_ident_virtaddr);
	__arch_x86_mm_page_table_set_pde(trampoline_pgdir, trampoline_pde_idx, __x86_mm_virt_to_phys_addr(trampoline_pgtbl), PG_F_RW | PG_F_V);

#ifdef __x86_64__
	/*
	 * Install the Page Directory Pointer Entries (PDPEs) associated with the MP trampoline.
	 */
	unsigned int trampoline_pdpe_idx = mm_va_pdpe_index_of(trampoline_ident_virtaddr);
	__arch_x86_mm_page_table_set_pdpe(trampoline_pdpt, trampoline_pdpe_idx, __x86_mm_virt_to_phys_addr(trampoline_pgdir), PG_F_RW | PG_F_V);

	/*
	 * Install the Page Map Level 4 Entries (PML4Es) associated with the MP trampoline.
	 */
	unsigned int trampoline_pml4e_idx = mm_va_pml4e_index_of(trampoline_ident_virtaddr);
	__arch_x86_mm_page_table_set_pml4e(trampoline_pml4t, trampoline_pml4e_idx, __x86_mm_virt_to_phys_addr(trampoline_pdpt), PG_F_RW | PG_F_V);
#endif /* __x86_64__ */

	/*
	 * Install the Kernel's Page Directory Entries (PDEs).
	 */

	assert ( __sys_kernel_text_segment->seg_address.physical.base.address != __sys_kernel_data_segment->seg_address.physical.base.address );

	debug_printf_trace("__sys_kernel_image_segment->virtual.base=%p.", __sys_kernel_image_segment->seg_address.virtual.base.pointer);
	debug_printf_trace("__sys_kernel_image_segment->physical.base=%p.", __sys_kernel_image_segment->seg_address.physical.base.address);

	{	/* kernel image (text+data+stack) */
		unsigned int kernel_image_pde_idx = mm_va_pde_index_of(__sys_kernel_image_segment->seg_address.virtual.base.address);
		const phys_addr_t kernel_image_physaddr_end = __sys_kernel_image_segment->seg_address.physical.end.address;
		phys_addr_t kernel_image_physaddr = __sys_kernel_image_segment->seg_address.physical.base.address;

		while ( kernel_image_pde_idx < NR_PAGE_TABLE_ENTRIES && kernel_image_physaddr <= kernel_image_physaddr_end ) {
			__arch_x86_mm_page_table_set_pde(trampoline_pgdir, kernel_image_pde_idx, kernel_image_physaddr, PG_F_RO | PG_F_PSE | PG_F_V);
			kernel_image_physaddr += PAGE_SIZE_PDE;
			kernel_image_pde_idx++;
		}
	}

	debug_printf_trace("COMPLETED: The AP MP bootstrap page table was successfully initialized at physaddr %pa (virtaddr %pa).",
		trampoline_pgtbl_physaddr, trampoline_page_table);

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_remove_AP_boot_page_tables
 * Description   : Remove all the AP boot pages that was previously set up by `mp_setup_AP_boot_page_tables'.
 ********************************************************************************************************************/

static status_t
mp_remove_AP_boot_page_tables (const bootstrap_parameters_t *const boot_params,
										 const __arch_x86_MP_boot_parameters_t *const mpboot_params)
{
	debug_printf_function_trace("boot_params=%p,mpboot_params=%p", boot_params, mpboot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( mpboot_params != NULL );

	const phys_addr_t trampoline_pgtbl_physaddr	= mpboot_params->trampoline_pgtbl_base_address;
	const size_t trampoline_pgtable_size			= mpboot_params->trampoline_pgtbl_size;
	unsigned char *const trampoline_page_table	= __x86_mm_phys_to_virt_addr(trampoline_pgtbl_physaddr);

	memset(trampoline_page_table, 0, trampoline_pgtable_size);

	return __arch_x86_unmap_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
														  trampoline_pgtbl_physaddr, trampoline_pgtable_size);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mp_set_AP_cpu_object
 * Description   : Associate the current AP CPU with the HAL CPU object instance @cpu.
 * Parameters    : @boot_params    - The bootstrap parameters block.
 *                 @mpboot_paramas - MP botstrap parameters block shared between this BSP CPU (r/w) and the AP CPU (ro).
 *                 @cpu            - The (x86) cpu object to associate the current AP CPU with.
 ********************************************************************************************************************/

static status_t
mp_setup_AP_cpu_object (const bootstrap_parameters_t* boot_params,
								__arch_x86_MP_boot_parameters_t *const mpboot_params, __arch_x86_cpu_t *const cpu)
{
	debug_printf_function_trace("boot_params=%p,mpboot_params=%p,cpu=%p",
		boot_params, mpboot_params, cpu);

	function_precondition ( boot_params != NULL );
	function_precondition ( mpboot_params != NULL );
	function_precondition ( cpu != NULL );

	debug_printf_trace("Setting up cpu object for CPU #%u (‘%s’)... ", cpu_index(cpu), cpu_name(cpu));

	const cpuidx_t cpu_idx = cpu_index(cpu);

	/* Initialize the kernel per-CPU system parameters for this Application Processor.
	 */
	__mm_percpu(__sys_percpu_system_running_state, cpu_idx).pcpu_systate_current_CPU_index	= cpu_idx;
	__mm_percpu(__sys_percpu_system_running_state, cpu_idx).pcpu_systate_current_cpu			= static_cast(cpu_t*,cpu);
	__mm_percpu(__sys_percpu_system_running_state, cpu_idx).pcpu_systate_current_IRQ_level	= 0;
	__mm_percpu(__sys_percpu_system_running_state, cpu_idx).pcpu_systate_current_thread		= NULL;

	/* HAL CPU: Set the HAL CPU object and its index for this AP.
	 */
	mpboot_params->cpu_object_pointer		= (uint64_t) cpu;
	mpboot_params->cpu_index					= (uint32_t) cpu_idx;
	mpboot_params->percpu_sysstate_pointer = (uint64_t) &__mm_percpu(__sys_percpu_system_running_state, cpu_idx);

	function_postcondition ( mpboot_params->cpu_index != 0 );

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : mp_setup_AP_kernel_stack
 * Description   : Set up and initialize a kernel stack for the given AP @cpu.
 * Parameters    : @boot_params    - The bootstrap parameters block.
 *                 @mpboot_paramas - MP botstrap parameters block shared between this BSP CPU (r/w) and the AP CPU (ro).
 *                 @cpu            - The (x86) cpu object to set the kernel stack for.
 ************************************************************************************************************************/

static status_t
mp_setup_AP_kernel_stack (const bootstrap_parameters_t *const boot_params,
								  __arch_x86_MP_boot_parameters_t *const mpboot_params, __arch_x86_cpu_t *const cpu)
{
	debug_printf_function_trace("boot_params=%p,mpboot_params=%p,cpu=%p",
		boot_params, mpboot_params, cpu);

	function_precondition ( boot_params != NULL );
	function_precondition ( mpboot_params != NULL );
	function_precondition ( cpu != NULL );
	function_precondition ( cpu->stack.pointer.virtual_address == NULL );	/* avoid memory leakage */

	debug_printf_trace("Setting up the kernel stack for the AP CPU %u (‘%s’)...", cpu_index(cpu), cpu_name(cpu));

	/* Allocate page memory for the AP kernel stack. */
	const unsigned int nr_pages = divide_round_up(sizeof(__arch_x86_kernel_stack_t), PAGE_SIZE);
	const mm_physpage_t* stack_pages = __physpage_zallocate_for_cpu(__sys_mm_physmemzone_normal, nr_pages, cpu_index(cpu));

	if ( unlikely ( stack_pages == NULL ) ) {
#ifdef CONFIG_MACHINE_NUMA
		boot_printf_warning(BOOT_PRF_PREFIX(mpboot) "Warning: Could not allocate memory from the CPU %u's local memory store. "
								  "Trying from the global store instead... ", cpu_name(cpu), cpu_index(cpu));
#endif /* CONFIG_MACHINE_NUMA */
		stack_pages = __physpage_zallocate(__sys_mm_physmemzone_normal, nr_pages);
		if ( unlikely ( stack_pages == NULL ) ) {
			debug_printf_trace("ERROR: Could not allocate %u pages of memory for the kernel stack of AP CPU #%u (‘%s’).",
				sizeof(__arch_x86_kernel_stack_t), cpu_index(cpu), cpu_name(cpu));
			return __sys_Status_ERROR_Out_Of_Memory;
		}
	}

	cpu->stack.pointer.virtual_address	= mm_physpage_virtual_address(stack_pages);
	cpu->stack.pointer.physical_address	= mm_physpage_physical_address(stack_pages);

	cpu->stack.physmemzone	= __sys_mm_physmemzone_normal;
	cpu->stack.size			= sizeof(__arch_x86_kernel_stack_t);

	/* STACK: Update the virtual address of the kernel stack for this AP. */
	mpboot_params->kernel_stack_address = (virt_addr_t) cpu->stack.pointer.virtual_address + cpu->stack.size;

	debug_printf_trace("COMPLETED: The kernel stack of AP CPU %u (‘%s’) is %zu bytes based at virtaddr %p.",
		cpu_index(cpu), cpu_name(cpu), cpu->stack.size, mpboot_params->kernel_stack_address);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
