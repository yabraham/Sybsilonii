
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : machine/cpu_init.c                                                             **
 **  Description : x86 CPU initialization macros and supporting functions.                        **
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
#include <architecture/machine/cpu.h>
#include <architecture/machine/cpuid.h>
#include <architecture/machine/cpu/cpu_init.h>
#include <architecture/machine/descriptors.h>
#include <architecture/kernel/segments.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/kernel/address_space.h>
#include <architecture/kernel/tables.h>
#include <architecture/kernel/stack.h>
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	include <architecture/multiprocessor/smp.h>
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */
#include <architecture/cpu_vendors.h>
#include <architecture/init/timers_init.h>
#include <memory-management/mm_percpu_memory.h>
#include <system/physmemzones.h>
#include <system/system_running_state.h>
#include <kernel/objects.h>
#include <driver/address_space.h>
#include <scheduling.h>
#include <locale/symbols.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */

#define __BULLETIN_PREFIX __encoding_symbol_BULLETIN_SMALL " "

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t perform_common_cpu_initialization (__arch_x86_cpu_t* x86cpu);
static status_t perform_specific_cpu_initialization (__arch_x86_cpu_t* x86cpu);

static status_t setup_idt_table (__arch_x86_cpu_t* x86cpu);

static status_t initialize_exception_stacks (__arch_x86_cpu_t* x86cpu);
static status_t initialize_interrupt_stacks (__arch_x86_cpu_t* x86cpu);
static status_t initialize_percpu_system_running_state (__arch_x86_cpu_t* x86cpu);

static void print_cpu_vendor_and_model_information (const __arch_x86_cpu_t* x86cpu);
static void print_cpu_cache_information (const __arch_x86_cpu_t* x86cpu);
static void print_cpu_tlb_information (const __arch_x86_cpu_t* x86cpu);
static void print_cpu_prefetch_information (const __arch_x86_cpu_t* x86cpu);
static void print_cpu_features_information (const __arch_x86_cpu_t* x86cpu);

static inline void print_cpu_basic_information (const __arch_x86_cpu_t* x86cpu);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_compare_cpus_by_family_model_id
 * Description   :
 **************************************************************************************************************/

extern int
__arch_x86_compare_cpus_by_family_model_id (const void *const family_model_id1, const void *const family_model_id2)
{
	function_precondition ( family_model_id1 != NULL );
	function_precondition ( family_model_id2 != NULL );

	const unsigned int _family_model_id1 = * (unsigned int *) family_model_id1;
	const unsigned int _family_model_id2 = * (unsigned int *) family_model_id2;

	return (long)_family_model_id1 - (long)_family_model_id2;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __arch_x86_initialize_bootstrap_cpu
 * Description   : Initialize the bootstrap processor (BSP).
 *********************************************************************************************************/

extern status_t
__arch_x86_initialize_bootstrap_cpu (__arch_x86_cpu_t *const x86cpu, bool print_progressbar)
{
	debug_printf_function_trace("x86cpu=%p,print_progressbar=%d", x86cpu, print_progressbar);

	function_precondition ( x86cpu != NULL );
	function_precondition ( x86cpu == __arch_x86_boot_cpu );

	x86cpu->stack.pointer.virtual_address	= __mm_percpu(__sys_kernel_percpu_stack_pointers_bottom, __sys_boot_cpu_index);
	x86cpu->stack.pointer.physical_address	= mm_virt_to_phys_addr(&__mm_percpu(__sys_kernel_percpu_stack_pointers_bottom, __sys_boot_cpu_index));
	x86cpu->stack.size = sizeof(__arch_x86_kernel_stack_t);

	x86cpu->system_descriptors.kernel_gdt_table = __arch_x86_kernel_gdt_table;
	x86cpu->system_descriptors.kernel_gdt_pointer = &__arch_x86_kernel_gdt_pointer;

	status_t status;

	if ( print_progressbar )
		boot_printf_normal(BOOT_PRF_PREFIX(CPU_init) "Initializing %s CPU (idx=%u)... ", cpu_name(x86cpu), cpu_index(x86cpu));

	if ( unlikely ( (status = perform_common_cpu_initialization(__arch_x86_boot_cpu)) != SUCCESS ) )
		return status;

	if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE )
		boot_puts_normal(BOOT_PRF_PREFIX(CPU_init));

	/* TODO: Change timer frequency to one that is CONFIG_KERNEL_xxxxx or from bootstrap parameters. */
	if ( unlikely ( (status = __arch_x86_init_cpu_timer(__arch_x86_boot_cpu, "x86-BSP-Local_APIC_Timer",
																		 1000, x86_APIC_Timer_Periodic)) != SUCCESS ) )
		return status;

	if ( unlikely ( (status = perform_specific_cpu_initialization(__arch_x86_boot_cpu)) != SUCCESS ) )
		return status;

	if ( unlikely ( (status = __sys_init_cpu(__arch_x86_boot_cpu)) != SUCCESS ) )
		return status;

	if ( print_progressbar ) {
		if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE )
			boot_puts_normal("\b\b\b\b");
		boot_puts_normal(": Completed successfully." __CONSOLE_ENDL);
	}

	return SUCCESS;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __arch_x86_initialize_AP_cpu
 * Description   : Initialize an Application Processor (AP) CPU.
 *********************************************************************************************************/

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
extern status_t
__arch_x86_initialize_AP_cpu (__arch_x86_cpu_t *const x86cpu_ap)
{
	debug_printf_function_trace("x86cpu_ap=%p", x86cpu_ap);

	function_precondition ( x86cpu_ap != NULL );
	function_precondition ( x86cpu_ap != __arch_x86_boot_cpu );

	status_t status = __sys_Status_ERROR_General_Fault;

	if ( unlikely ( (status = perform_common_cpu_initialization(x86cpu_ap)) != SUCCESS ) )
		return status;

	char* tsc_timer_name = kmemallocate(32);

	if ( unlikely ( tsc_timer_name == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	snprintf(tsc_timer_name, 32, "%s-CPU-TSC_Timer", cpu_name(x86cpu_ap));

	x86cpu_ap->tsc_timer = (void *)
		__arch_x86_CPU_TSC_timer_allocate(tsc_timer_name, __sys_kzmem, &status, x86cpu_ap, NULL);

	if ( unlikely ( x86cpu_ap->tsc_timer == NULL ) ) {
		kmemfree(tsc_timer_name);
		syslog_printf_verbose("Failed! (%s)\n\n", _error_description(status));
		return status;
	}

	/* Initialize and start up the local APIC */
	if ( unlikely ( (status = __arch_x86_lapic_start(x86cpu_ap->local_apic)) != SUCCESS ) )
		return status;

	if ( unlikely ( (status = __arch_x86_mp_setup_ipi(x86cpu_ap)) != SUCCESS ) )
		return status;

	boot_puts_normal(BOOT_PRF_PREFIX(CPU_init));

	/* TODO: Change timer frequency to one that is CONFIG_KERNEL_xxxxx or from bootstrap parameters. */
	if ( unlikely ( (status = __arch_x86_init_cpu_timer(x86cpu_ap, "x86-AP-Local_APIC_Timer",
																		 1000, x86_APIC_Timer_Periodic)) != SUCCESS ) )
		return status;

	if ( unlikely ( (status = perform_specific_cpu_initialization(x86cpu_ap)) != SUCCESS ) )
		return status;

	return __sys_init_cpu(x86cpu_ap);
}
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_cpu_initialize_vendor_specific
 * Description   : Perform a CPU vendor-specific initialization procedure.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : For actual vendor-specific initialization code see subdirectory `machine/vendors'.
 ***************************************************************************************************************/

extern status_t
__arch_x86_cpu_initialize_vendor_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	enum { __x86_Status_X_Invalid_CPU_Init_Vendor, };
	define_function_error(__x86_Status_X_Invalid_CPU_Init_Vendor, "x86 CPU vendor-specific initialization is invalid (unknown vendor)");

	status_t status = __sys_Status_ERROR_General_Fault;

	switch ( x86cpu->information.cpu_vendor_id ) {

	case __arch_x86_CPU_Vendor_Intel:	status = __arch_x86_cpu_initialize_Intel_specific(x86cpu); break;
	case __arch_x86_CPU_Vendor_AMD:		status = __arch_x86_cpu_initialize_AMD_specific(x86cpu); break;
	case __arch_x86_CPU_Vendor_Cyrix:	status = __arch_x86_cpu_initialize_Cyrix_specific(x86cpu); break;
	default:
		return function_error_reference(__x86_Status_X_Invalid_CPU_Init_Vendor);

	} /* switch */

	return status;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_cpu_early_initialize_vendor_specific
 * Description   : Perform a bootstrap early CPU vendor-specific initialization procedure.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : For actual vendor-specific initialization code see subdirectory `machine/vendors'.
 ***************************************************************************************************************/

extern status_t
__arch_x86_cpu_early_initialize_vendor_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	enum { __x86_Status_X_Invalid_CPU_Init_Vendor, };
	define_function_error(__x86_Status_X_Invalid_CPU_Init_Vendor, "x86 CPU vendor-specific initialization is invalid (unknown vendor)");

	status_t status = __sys_Status_ERROR_General_Fault;

	switch ( x86cpu->information.cpu_vendor_id ) {

	case __arch_x86_CPU_Vendor_Intel:
		status = __arch_x86_cpu_early_initialize_Intel_specific(x86cpu);
		break;

	case __arch_x86_CPU_Vendor_AMD:
		status = __arch_x86_cpu_early_initialize_AMD_specific(x86cpu);
		break;

	case __arch_x86_CPU_Vendor_Cyrix:
		status = __arch_x86_cpu_early_initialize_Cyrix_specific(x86cpu);
		break;

	default:
		return function_error_reference(__x86_Status_X_Invalid_CPU_Init_Vendor);

	} /* switch */

	return status;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_cpu_BSP_initialize_vendor_specific
 * Description   : Perform a Board Support Package (BSP) CPU vendor-specific initialization procedure.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : For actual vendor-specific initialization code see subdirectory `machine/vendors'.
 ***************************************************************************************************************/

extern status_t
__arch_x86_cpu_BSP_initialize_vendor_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	enum { __x86_Status_X_Invalid_CPU_Init_Vendor, };
	define_function_error(__x86_Status_X_Invalid_CPU_Init_Vendor, "x86 CPU vendor-specific initialization is invalid (unknown vendor)");

	status_t status = __sys_Status_ERROR_General_Fault;

	switch ( x86cpu->information.cpu_vendor_id ) {

	case __arch_x86_CPU_Vendor_Intel:
		status = __arch_x86_cpu_BSP_initialize_Intel_specific(x86cpu);
		break;

	case __arch_x86_CPU_Vendor_AMD:
		status = __arch_x86_cpu_BSP_initialize_AMD_specific(x86cpu);
		break;

	case __arch_x86_CPU_Vendor_Cyrix:
		status = __arch_x86_cpu_BSP_initialize_Cyrix_specific(x86cpu);
		break;

	default:
		return function_error_reference(__x86_Status_X_Invalid_CPU_Init_Vendor);

	} /* switch */

	return status;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name  : __arch_x86_cpu_initialize_model_specific
 * Description    : Perform a CPU model-specific initialization procedure (see the models/ subdirectory)
 *********************************************************************************************************/

extern status_t
__arch_x86_cpu_initialize_model_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	status_t status = SUCCESS;

#ifndef SKIP_INIT_VALIDATION_CHECK
//	enum { __x86_Status_X_Invalid_CPU_Custom_Init_Block, };
//	define_function_error(__x86_Status_X_Invalid_CPU_Custom_Init_Block, "x86 custom CPU initialization block is invalid (bad CRC)");
#endif /* SKIP_INIT_VALIDATION_CHECK */

	/* Check if there are any custom initialization code built into the kernel image */
	if ( __x86_cpu_model_specific_init_endof_dispatch_table - __x86_cpu_model_specific_init_dispatch_table <= 0 )
		return SUCCESS;

	const __arch_x86_cpu_model_specific_initialization_t *const model_specific_init_start =
		(__arch_x86_cpu_model_specific_initialization_t *) __x86_cpu_model_specific_init_dispatch_table;

	const __arch_x86_cpu_model_specific_initialization_t *const model_specific_init_end =
		(__arch_x86_cpu_model_specific_initialization_t *) __x86_cpu_model_specific_init_endof_dispatch_table;

	debug_printf_trace("Searching for CPU model-specific initialization procedure for the local CPU (vendor=%u,family=%u,model=%u,stepping=%u)...",
		x86cpu->information.cpu_vendor_id, x86cpu->information.version.family_id, x86cpu->information.version.model_id,
		x86cpu->information.version.stepping_id);

	for ( const __arch_x86_cpu_model_specific_initialization_t* model_specific_init = model_specific_init_start;
			model_specific_init < model_specific_init_end;
			++model_specific_init )
	{
		assert ( model_specific_init != NULL );

#ifdef DEBUG_VERBOSE
		debugv_printf_trace("Trying to match \"%.*s\" \"%.*s\" (vendor=%u,family=%u,model=%u,stepping=%u) CPU model-specific initialization procedure...",
			sizeof(model_specific_init->cpu_vendor), model_specific_init->cpu_vendor,
			sizeof(model_specific_init->cpu_model), model_specific_init->cpu_model,
			model_specific_init->cpu_vendor_id, model_specific_init->cpu_family_id,
			model_specific_init->cpu_model_id, model_specific_init->cpu_stepping_id);
#else
		debug_printf_trace("Trying to match (vendor=%u,family=%u,model=%u,stepping=%u) CPU model-specific initialization procedure...",
			model_specific_init->cpu_vendor_id, model_specific_init->cpu_family_id,
			model_specific_init->cpu_model_id, model_specific_init->cpu_stepping_id);
#endif /* DEBUG */

		/* Check for a valid and matching entry */
		if (        model_specific_init->perform_cpu_initialization == NULL
			  ||     x86cpu->information.cpu_vendor_id		== 0
			  ||     x86cpu->information.version.family_id	== 0 || x86cpu->information.version.model_id == 0
			  || !(  x86cpu->information.cpu_vendor_id		== model_specific_init->cpu_vendor_id
					 && x86cpu->information.version.family_id == model_specific_init->cpu_family_id
					 && x86cpu->information.version.model_id	== model_specific_init->cpu_model_id ) )
		{
			continue;
		}

		/* Scan the model descriptors for exact stepping ID match if exist */
		const __arch_x86_cpu_model_specific_initialization_t* p;
		bool exact_match = false;

		if ( x86cpu->information.version.stepping_id )
			for ( p = model_specific_init_start; p < model_specific_init_end; ++p )
				if (	 p->cpu_stepping_id	== x86cpu->information.version.stepping_id
					 && p->cpu_model_id		== x86cpu->information.version.model_id
					 && p->cpu_family_id		== x86cpu->information.version.family_id
					 && p->cpu_vendor_id		== x86cpu->information.cpu_vendor_id )
				{
					exact_match = true;
					model_specific_init = p;
					break;
				}

#if 0
#ifdef __x86_64__
		if ( unlikely ( model_specific_init->cpu_architecture != __arch_x86_CPU_64bit ) )
#else /* __x86_32__ */
		if ( unlikely ( model_specific_init->cpu_architecture != __arch_x86_CPU_32bit ) )
#endif /* __x86_64__ */
		{
#if 0
			boot_printf_warning(BOOT_PRINTF_WARNING_FORMAT_SUBSYS("The %.*s %.*s CPU-specific initialization sequence is not supported -> Skipping...", CPU_init,
									  sizeof(model_specific_init->cpu_vendor), model_specific_init->cpu_vendor,
									  sizeof(model_specific_init->cpu_model), model_specific_init->cpu_model));
#endif
			continue;
		}
#endif

#ifdef DEBUG_VERBOSE
		debug_printf_trace("Calling %.*s %.*s (vendor=%u,family=%u,model=%u,stepping=%u) CPU-specific initialization function @ %p with (x86cpu=%p)...",
			sizeof(model_specific_init->cpu_vendor), model_specific_init->cpu_vendor,
			sizeof(model_specific_init->cpu_model), model_specific_init->cpu_model,
			model_specific_init->cpu_vendor_id, model_specific_init->cpu_family_id,
			model_specific_init->cpu_model_id, model_specific_init->cpu_stepping_id,
			model_specific_init->perform_cpu_initialization, x86cpu);
#else
		debug_printf_trace("Calling (vendor=%u,family=%u,model=%u,stepping=%u) CPU-specific initialization function @ %p with (x86cpu=%p)...",
			model_specific_init->cpu_vendor_id, model_specific_init->cpu_family_id,
			model_specific_init->cpu_model_id, model_specific_init->cpu_stepping_id,
			model_specific_init->perform_cpu_initialization, x86cpu);
#endif /* DEBUG */

#ifdef __x86_64__
		assert ( model_specific_init->cpu_architecture == __arch_x86_CPU_64bit );
#else /* __x86_32__ */
		assert ( model_specific_init->cpu_architecture == __arch_x86_CPU_32bit );
#endif /* __x86_64__ */

		/* Call the CPU model-specific initialization function */
		status = model_specific_init->perform_cpu_initialization(x86cpu);

		if ( status != SUCCESS && !_status_is_warning(status) )
			break;

		if ( exact_match )
			break;

	} /* for */

	return status;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __arch_x86_cpu_early_initialize_model_specific
 * Description   : Perform a bootstrap early CPU model-specific initialization procedure.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *                 for each specific processor.
 *************************************************************************************************************/

extern status_t
__arch_x86_cpu_early_initialize_model_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name  : __arch_x86_cpu_BSP_initialize_model_specific
 * Description    : Perform a Board Supprt Package (BSP) CPU model-specific initialization procedure.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *                 for each specific processor.
 *************************************************************************************************************/

extern status_t
__arch_x86_cpu_BSP_initialize_model_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name  : __arch_x86_cpu_initialize_family_specific
 * Description    : Perform a CPU family-specific initialization procedure.
 * ------------------------------------------------------------------------------------------------------------
 * Notes         : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *                 for each specific processor.
 **************************************************************************************************************/

extern status_t
__arch_x86_cpu_initialize_family_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );

	status_t status = SUCCESS;

#ifndef SKIP_INIT_VALIDATION_CHECK
//	enum { __x86_Status_X_Invalid_CPU_Init_Vendor, };
//	define_function_error(__x86_Status_X_Invalid_CPU_Init_Vendor, "x86 CPU family-specific initialization is invalid (unknown family)");
#endif /* SKIP_INIT_VALIDATION_CHECK */

	/* Check if there are any custom initialization code built into the kernel image */
	if ( __x86_cpu_family_specific_init_endof_dispatch_table - __x86_cpu_family_specific_init_dispatch_table <= 0 )
		return SUCCESS;

	const __arch_x86_cpu_family_specific_initialization_t* family_specific_init_start =
		(__arch_x86_cpu_family_specific_initialization_t *) __x86_cpu_family_specific_init_dispatch_table;

	const __arch_x86_cpu_family_specific_initialization_t* family_specific_init_end =
		(__arch_x86_cpu_family_specific_initialization_t *) __x86_cpu_family_specific_init_endof_dispatch_table;

	debug_printf_trace("Searching for CPU family-specific initialization procedure for the local CPU (vendor=%u,family=%u)...",
		x86cpu->information.cpu_vendor_id, x86cpu->information.version.family_id);

	for ( const __arch_x86_cpu_family_specific_initialization_t* family_specific_init = family_specific_init_start;
			family_specific_init < family_specific_init_end;
			++family_specific_init )
	{
		assert ( family_specific_init != NULL );

		debug_printf_trace("Trying to match (vendor=%u,family=%u) CPU family-specific initialization procedure...",
			family_specific_init->cpu_vendor_id, family_specific_init->cpu_family_id);

		/* Check for a valid and matching entry */
		if (		  family_specific_init->perform_cpu_initialization == NULL
			  ||    x86cpu->information.cpu_vendor_id			== 0
			  ||    x86cpu->information.version.family_id	== 0
			  || !( x86cpu->information.cpu_vendor_id			== family_specific_init->cpu_vendor_id
					 && x86cpu->information.version.family_id	== family_specific_init->cpu_family_id) )
		{
			continue;
		}

		debug_printf_trace("Calling (vendor=%u,family=%u) CPU family-specific initialization function @ %p with (x86cpu=%p)...",
			family_specific_init->cpu_vendor_id, family_specific_init->cpu_family_id,
			family_specific_init->perform_cpu_initialization, x86cpu);

#ifdef __x86_64__
		assert ( family_specific_init->cpu_architecture == __arch_x86_CPU_64bit );
#else /* __x86_32__ */
		assert ( family_specific_init->cpu_architecture == __arch_x86_CPU_32bit );
#endif /* __x86_64__ */

		/* Call the CPU family-specific initialization function */
		status = family_specific_init->perform_cpu_initialization(x86cpu);

		if ( status != SUCCESS && !_status_is_warning(status) )
			break;

	} /* for */

	return status;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __arch_x86_cpu_early_initialize_family_specific
 * Description   : Perform a bootstrap early CPU family-specific initialization procedure.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : See CPU family-specific initialization code and procedure in the `models/' subdirectory
 *                 for each specific processor.
 *************************************************************************************************************/

extern status_t
__arch_x86_cpu_early_initialize_family_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name  : __arch_x86_cpu_BSP_initialize_family_specific
 * Description    : Perform a Board Supprt Package (BSP) CPU family-specific initialization procedure.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : See CPU family-specific initialization code and procedure in the `models/' subdirectory
 *                 for each specific processor.
 *************************************************************************************************************/

extern status_t
__arch_x86_cpu_BSP_initialize_family_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : perform_common_cpu_initialization
 * Description   : Common CPU initialization code for both the BSP and Appliction Processor (AP) cpus.
 *********************************************************************************************************/

static status_t
perform_common_cpu_initialization (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	const cpuidx_t x86cpu_idx = cpu_index(x86cpu);
	cpu_t *const cpu = __hal_to_cpu(x86cpu);

	/* _____________________________________________________________________________________________
	 * Set up the CPU's Global Descriptors Table (GDT).
	 */

	x86cpu->system_descriptors.kernel_gdt_table = __arch_x86_kernel_gdt_table;
	x86cpu->system_descriptors.kernel_gdt_pointer = &__arch_x86_kernel_gdt_pointer;

	__arch_x86_gdt_descriptor_t *const gdt = __arch_x86_kernel_gdt_table;
	__arch_x86_gdt_descriptor_pointer_t *const gdt_ptr = &__arch_x86_kernel_gdt_pointer;

	mm_memory_segments_list_init(&cpu->memory_segments.exception_stacks_memsegs_list);
	mm_memory_segments_list_init(&cpu->memory_segments.interrupt_stacks_memsegs_list);

	/* _____________________________________________________________________________________________
	 * Set up the CPU's default Task State Segment (TSS).
	 */

	__arch_x86_tss_t *const tss_table = &__mm_percpu(__arch_x86_kernel_tss_tables, x86cpu_idx);
	__arch_x86_tss_descriptor_t tss_desc;

	if ( unlikely ( tss_table == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	memset(tss_table, 0, sizeof(*tss_table));

	status_t status = __sys_Status_ERROR_General_Fault;

	/* Set up the per-CPU Interrupt Descriptors Table (IDT) x86 architecure system table. */
	if ( unlikely ( (status = setup_idt_table(x86cpu)) != SUCCESS ) )
		return status;

	/* Initialize the per-CPU exception stacks or allocate them in case of dynamic per-CPU exception stacks. */
	if ( unlikely ( (status = initialize_exception_stacks(x86cpu)) != SUCCESS ) )
		return status;

	/* Initialize the per-CPU interrupt stacks or allocate them in case of dynamic per-CPU interrupt stacks. */
	if ( unlikely ( (status = initialize_interrupt_stacks(x86cpu)) != SUCCESS ) )
		return status;

	/* IST Stack descriptor 0 - __arch_x86_IDT_IST_KERNEL */

	/* IST Stack descriptor 1 - __arch_x86_IDT_IST_GENERAL */
	assert ( x86cpu->runtime_stacks.general_exception_stack != NULL );
	/* Set up the stack for the general exception handler */
	memcpy(tss_table->ist[__arch_x86_IDT_IST_GENERAL - 1], &x86cpu->runtime_stacks.general_exception_stack, sizeof(*tss_table->ist));

	/* IST Stack descriptor 2 - __arch_x86_IDT_IST_MCE */
	assert ( x86cpu->runtime_stacks.MCE_exception_stack != NULL );
	/* Set up the stack for the Machine Check Error (MCE) exception */
	memcpy(tss_table->ist[__arch_x86_IDT_IST_MCE - 1], &x86cpu->runtime_stacks.MCE_exception_stack, sizeof(*tss_table->ist));

	/* IST Stack descriptor 3 - __arch_x86_IDT_IST_NMI */
	assert ( x86cpu->runtime_stacks.NMI_exception_stack != NULL );
	/* Set up the stack for the Non-Maskable Interrupt (NMI) exception */
	memcpy(tss_table->ist[__arch_x86_IDT_IST_NMI - 1], &x86cpu->runtime_stacks.NMI_exception_stack, sizeof(*tss_table->ist));

	/* IST Stack descriptor 4 - __arch_x86_IDT_IST_DF */
	assert ( x86cpu->runtime_stacks.doublefault_exception_stack != NULL );
	/* Set up the stack for the Double Fault (DF) exception */
	memcpy(tss_table->ist[__arch_x86_IDT_IST_DF - 1], &x86cpu->runtime_stacks.doublefault_exception_stack, sizeof(*tss_table->ist));

	/* IST Stack descriptor 5 - __arch_x86_IDT_IST_DB */
	assert ( x86cpu->runtime_stacks.debugger_exception_stack != NULL );
	/* Set up the stack for the Debugger (DB) exception */
	memcpy(tss_table->ist[__arch_x86_IDT_IST_DB - 1], &x86cpu->runtime_stacks.debugger_exception_stack, sizeof(*tss_table->ist));

	/* IST Stack descriptor 6 - __arch_x86_IDT_IST_INTERRUPT */
	assert ( x86cpu->runtime_stacks.interrupt_stack != NULL );
	/* Set up the stack for the external interrupt (INTR) */
	memcpy(tss_table->ist[__arch_x86_IDT_IST_INTERRUPT - 1], &x86cpu->runtime_stacks.interrupt_stack, sizeof(*tss_table->ist));

	debug_printf_trace("Settings TSS table at %p for exceptions: x86cpu[%u].ist[%d]=%llx.", tss_table, x86cpu_idx, __arch_x86_IDT_IST_GENERAL,	*tss_table->ist[__arch_x86_IDT_IST_GENERAL - 1]);
	debug_printf_trace("Settings TSS table at %p for exceptions: x86cpu[%u].ist[%d]=%llx.", tss_table, x86cpu_idx, __arch_x86_IDT_IST_MCE,			*tss_table->ist[__arch_x86_IDT_IST_MCE - 1]);
	debug_printf_trace("Settings TSS table at %p for exceptions: x86cpu[%u].ist[%d]=%llx.", tss_table, x86cpu_idx, __arch_x86_IDT_IST_NMI,	 		*tss_table->ist[__arch_x86_IDT_IST_NMI - 1]);
	debug_printf_trace("Settings TSS table at %p for exceptions: x86cpu[%u].ist[%d]=%llx.", tss_table, x86cpu_idx, __arch_x86_IDT_IST_DF, 			*tss_table->ist[__arch_x86_IDT_IST_DF - 1]);
	debug_printf_trace("Settings TSS table at %p for exceptions: x86cpu[%u].ist[%d]=%llx.", tss_table, x86cpu_idx, __arch_x86_IDT_IST_DB,			*tss_table->ist[__arch_x86_IDT_IST_DB - 1]);
	debug_printf_trace("Settings TSS table at %p for interrupts: x86cpu[%u].ist[%d]=%llx.", tss_table, x86cpu_idx, __arch_x86_IDT_IST_INTERRUPT,	*tss_table->ist[__arch_x86_IDT_IST_INTERRUPT - 1]);

	__arch_x86_create_tss_descriptor((unsigned long) tss_table, 0x9, __arch_x86_DPL_KERNEL, sizeof(*tss_table) - 1, &tss_desc);
	__arch_x86_add_tss_descriptor(GDT_ENTRY_KERNEL_TSS_IDX, &tss_desc, gdt);

	__arch_x86_create_tss_descriptor((unsigned long) tss_table, 0x9, __arch_x86_DPL_SYSTEM, sizeof(*tss_table) - 1, &tss_desc);
	__arch_x86_add_tss_descriptor(GDT_ENTRY_SYSTEM_TSS_IDX, &tss_desc, gdt);

	__arch_x86_create_tss_descriptor((unsigned long) tss_table, 0x9, __arch_x86_DPL_DRIVER, sizeof(*tss_table) - 1, &tss_desc);
	__arch_x86_add_tss_descriptor(GDT_ENTRY_DRIVERLAND_TSS_IDX, &tss_desc, gdt);

	__arch_x86_create_tss_descriptor((unsigned long) tss_table, 0x9, __arch_x86_DPL_USER, sizeof(*tss_table) - 1, &tss_desc);
	__arch_x86_add_tss_descriptor(GDT_ENTRY_USERLAND_TSS_IDX, &tss_desc, gdt);

	/* Load the Global Descriptor Table (GDT) register (GDTR) for this BSP or AP */
	__arch_x86_load_gdt(gdt_ptr);

	/* Load the Task State Segment (TSS) register (TR) for this CPU */
	__arch_x86_load_tr(__KERNEL_TSS);

	/* ________________________________________________________________________________
	 * Set up the kernel's system per-CPU parameters for this CPU */

	status = initialize_percpu_system_running_state(x86cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	/* Used by exception, interrupt and system call handlers (e.g. SYSCALL) for fast access to kernel per-CPU system state descriptor,
	 * See include/system/system_running_state.h for the layout, specific parameters, and support macros. */
	__arch_x86_write_msr(__arch_x86_IA32_KERNEL_GS_BASE, (ulong) &__mm_percpu(__sys_percpu_system_running_state, x86cpu_idx));

	/* ________________________________________________________________________________________
	 * Set up the kernel handlers for exceptions, interrupts and system calls handling. */

	__arch_x86_setup_kernel_exceptions_handling(x86cpu);
	__arch_x86_setup_kernel_external_interrupts_handling(x86cpu);
	__arch_x86_setup_kernel_drivercall_handling(x86cpu);
	__arch_x86_setup_kernel_syscall_handling(x86cpu);

	__arch_x86_setup_idt((__arch_x86_idt_descriptor_t *) x86cpu->system_descriptors.kernel_idt_table,
								array_capacity(*x86cpu->system_descriptors.kernel_idt_table), x86cpu->system_descriptors.kernel_idt_pointer);

	/* ____________________________________________________________________________________________
	 * Probe the CPU for its identity as well as its capabilities and specifications */

	status = __arch_x86_probe_CPUID_information(&x86cpu->information.cpuid);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	/* Encode the details received from the probing stage above into the x86 CPU object */
	status = __arch_x86_parse_CPUID_information(&x86cpu->information.cpuid, x86cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	status = __arch_x86_detect_cpu_clock_frequencies(x86cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	print_cpu_basic_information(x86cpu);

	return SUCCESS;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : perform_specific_cpu_initialization
 * Description   : Common CPU initialization code for both the BSP and Appliction Processor (AP) cpus.
 *********************************************************************************************************/

static status_t
perform_specific_cpu_initialization (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	/* Perform CPU vendor-specific initialization */
	status_t status = __arch_x86_cpu_initialize_vendor_specific(x86cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	/* Perform CPU family-specific initialization */
	status = __arch_x86_cpu_initialize_family_specific(x86cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	/* Perform CPU model-specific initialization */
	status = __arch_x86_cpu_initialize_model_specific(x86cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	return SUCCESS;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : setup_idt_table
 * Description   : Set up the kernel Interrupt Descriptor Table (IDT) for the x86 execution environment.
 *********************************************************************************************************/

static status_t
setup_idt_table (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	__arch_x86_idt_descriptor_t (*const kernel_idt_table) [CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS] = kmemzallocate(sizeof(*kernel_idt_table));

	if ( unlikely ( kernel_idt_table == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	_Static_assert ( sizeof(*kernel_idt_table) == sizeof(__arch_x86_idt_descriptor_t) * array_capacity(*kernel_idt_table) );

	__arch_x86_idt_descriptor_pointer_t *const kernel_idt_pointer = kmemzallocate(sizeof(*kernel_idt_pointer));

	if ( unlikely ( kernel_idt_pointer == NULL ) ) {
		kmemfree(kernel_idt_table);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	mm_memory_segment_t *const kernel_idt_table_memseg =
		mm_memory_segment_allocate(__sys_mm_physmemzone_normal, __sys_kmem, "kernel_idt_table_segment", sizeof(*kernel_idt_table), __sys_cacheline_size,
											__mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Kernel),
											__mm_to_memory_segment_attributes(mm_segment_attribute_Protected | mm_segment_attribute_Cacheable));

	if ( unlikely ( kernel_idt_table_memseg == NULL ) ) {
		kmemfree(kernel_idt_pointer);
		kmemfree(kernel_idt_table);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	x86cpu->system_descriptors.kernel_idt_table = kernel_idt_table;
	x86cpu->system_descriptors.kernel_idt_pointer = kernel_idt_pointer;

	x86cpu->memory_segments.kernel_idt_table_memseg = kernel_idt_table_memseg;

	mm_memory_segment_virtual_base_address(kernel_idt_table_memseg).pointer = kernel_idt_table;
	mm_memory_segment_virtual_end_address(kernel_idt_table_memseg).pointer = kernel_idt_table + 1;

	mm_memory_segment_physical_base_address(kernel_idt_table_memseg).address = mm_virt_to_phys_addr(kernel_idt_table);
	mm_memory_segment_physical_end_address(kernel_idt_table_memseg).address = mm_virt_to_phys_addr(kernel_idt_table) + sizeof(*kernel_idt_table);

	assert ( x86cpu->memory_segments.kernel_idt_table_memseg != NULL );

	__mm_memory_segment_entry_t *const memsege_idt_table = kmemallocate(sizeof(*memsege_idt_table));

	if ( unlikely ( memsege_idt_table == NULL ) ) {
		mm_memory_segment_free(kernel_idt_table_memseg);
		kmemfree(kernel_idt_pointer);
		kmemfree(kernel_idt_table);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	__arch_x86_map_virtual_address(__sys_kernel_addrspace, (long) (void*) kernel_idt_table, mm_virt_to_phys_addr(kernel_idt_table),
											 sizeof(*kernel_idt_table), PG_F_RW | PG_F_NX | PG_F_V);

	memsege_idt_table->mse_segment = x86cpu->memory_segments.kernel_idt_table_memseg;

	mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_system, memsege_idt_table);
	mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_drivers, memsege_idt_table);
	mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_userland, memsege_idt_table);

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : initialize_exception_stacks
 * Description   : Allocate memory for per-CPU exception stacks (if !CONFIG_KERNEL_STATIC_EXCEPTION_STACK)
 *                 and initialize them appropriately.
 **********************************************************************************************************/

static status_t
initialize_exception_stacks (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );
	_Static_assert ( sizeof(__arch_x86_exception_stack_t) >= PAGE_SIZE );

	ON_FUNCTION_TRACE (const cpuidx_t x86cpu_idx = cpu_index(x86cpu));

	cpu_t *const cpu = __hal_to_cpu(x86cpu);

	x86cpu->runtime_stacks.general_exception_stack		= NULL;
	x86cpu->runtime_stacks.MCE_exception_stack			= NULL;
	x86cpu->runtime_stacks.NMI_exception_stack			= NULL;
	x86cpu->runtime_stacks.doublefault_exception_stack	= NULL;
	x86cpu->runtime_stacks.debugger_exception_stack		= NULL;

	struct  {
		__arch_x86_exception_stack_t	**	backref;
		__mm_memory_segment_entry_t	*	msl_entry;
		const char							*	segname;
	} exception_stacks[] = {
		/* __arch_x86_IDT_IST_GENERAL */ { .backref = &x86cpu->runtime_stacks.general_exception_stack,		.segname = "general_exception_stack_segment",		},
		/* __arch_x86_IDT_IST_MCE */		{ .backref = &x86cpu->runtime_stacks.MCE_exception_stack,	 		.segname = "MCE_exception_stack_segment",				},
		/* __arch_x86_IDT_IST_NMI */		{ .backref = &x86cpu->runtime_stacks.NMI_exception_stack, 			.segname = "NMI_exception_stack_segment",				},
		/* __arch_x86_IDT_IST_DF */		{ .backref = &x86cpu->runtime_stacks.doublefault_exception_stack, .segname = "doublefault_exception_stack_segment",	},
		/* __arch_x86_IDT_IST_DB */		{ .backref = &x86cpu->runtime_stacks.debugger_exception_stack,		.segname = "debugger_exception_stack_segment",		},
	};

	_Static_assert ( sizeof(**exception_stacks[0].backref) >= PAGE_SIZE );

	status_t status = __sys_Status_ERROR_General_Fault;
	int x_stack_idx = 0;

	while ( x_stack_idx < (int) ARRAY_SIZE(exception_stacks) ) {

		__arch_x86_exception_stack_t *const EXCEPTION_stack = kmemzallocate(sizeof(*EXCEPTION_stack));

		if ( unlikely ( EXCEPTION_stack == NULL ) ) {
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		assert ( sizeof(*EXCEPTION_stack) >= PAGE_SIZE );

		mm_memory_segment_t *const memseg_exception_stack =
			mm_memory_segment_allocate(__sys_mm_physmemzone_normal, __sys_kmem, exception_stacks[x_stack_idx].segname,
												sizeof(*EXCEPTION_stack), alignof(__arch_x86_exception_stack_t),
												__mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Kernel),
												__mm_to_memory_segment_attributes(mm_segment_attribute_Protected | mm_segment_attribute_Cacheable));

		if ( unlikely ( memseg_exception_stack == NULL || _isError(memseg_exception_stack) ) ) {
			kmemfree(EXCEPTION_stack);
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		__mm_memory_segment_entry_t *const memseg = kmemallocate(sizeof(*memseg));

		if ( unlikely ( memseg == NULL ) ) {
			mm_memory_segment_free(memseg_exception_stack);
			kmemfree(EXCEPTION_stack);
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		mm_memory_segment_virtual_base_address(memseg_exception_stack).pointer = EXCEPTION_stack;
		mm_memory_segment_virtual_end_address(memseg_exception_stack).pointer = EXCEPTION_stack + 1;

		assert ( (char *) (EXCEPTION_stack + 1) >= (char *) EXCEPTION_stack + PAGE_SIZE );

		mm_memory_segment_physical_base_address(memseg_exception_stack).address = mm_virt_to_phys_addr(EXCEPTION_stack);
		mm_memory_segment_physical_end_address(memseg_exception_stack).address = mm_virt_to_phys_addr(EXCEPTION_stack) + sizeof(*EXCEPTION_stack);

		assert ( mm_memory_segment_physical_end_address(memseg_exception_stack).address - mm_memory_segment_physical_base_address(memseg_exception_stack).address == sizeof(*EXCEPTION_stack) );

		memseg->mse_segment = memseg_exception_stack;

		*exception_stacks[x_stack_idx].backref = EXCEPTION_stack;
		exception_stacks[x_stack_idx].msl_entry = memseg;

		debug_printf_trace("Created a memory segment %p for exception stack ‘%s’: (size=%zu,virtbase=%p,virtend=%p,physbase=%pa,physend=%pa)",
								 memseg_exception_stack, mm_memory_segment_name(memseg_exception_stack), memseg_exception_stack->seg_size,
								 memseg_exception_stack->seg_address.virtual.base, memseg_exception_stack->seg_address.virtual.end,
								 memseg_exception_stack->seg_address.physical.base, memseg_exception_stack->seg_address.physical.end);

		x_stack_idx++;
	}

	if ( x_stack_idx < (int) ARRAY_SIZE(exception_stacks) ) {

		while ( x_stack_idx >= 0 ) {
			mm_memory_segment_free(exception_stacks[x_stack_idx].msl_entry->mse_segment), exception_stacks[x_stack_idx].msl_entry = NULL;
			kmemfree(*exception_stacks[x_stack_idx].backref), *exception_stacks[x_stack_idx].backref = NULL;
			x_stack_idx--;
		}

		x86cpu->runtime_stacks.general_exception_stack		= NULL;
		x86cpu->runtime_stacks.MCE_exception_stack			= NULL;
		x86cpu->runtime_stacks.NMI_exception_stack			= NULL;
		x86cpu->runtime_stacks.doublefault_exception_stack	= NULL;
		x86cpu->runtime_stacks.debugger_exception_stack		= NULL;

		assert ( status != SUCCESS );

		return status;
	}

	assert ( x_stack_idx == ARRAY_SIZE(exception_stacks) );

	assert ( x86cpu->runtime_stacks.general_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.MCE_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.NMI_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.doublefault_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.debugger_exception_stack != NULL );

	assert ( __sys_kernel_addrspace != NULL );

	const struct {
		unsigned long addr;
		unsigned long flags;
	} exception_stack_descs[] = {
		{ .addr = (unsigned long) (void *) x86cpu->runtime_stacks.general_exception_stack,		.flags = PG_F_RW | PG_F_NX | PG_F_G | PG_F_V, },
		{ .addr = (unsigned long) (void *) x86cpu->runtime_stacks.MCE_exception_stack,			.flags = PG_F_RW | PG_F_NX |          PG_F_V, },
		{ .addr = (unsigned long) (void *) x86cpu->runtime_stacks.NMI_exception_stack,			.flags = PG_F_RW | PG_F_NX |          PG_F_V, },
		{ .addr = (unsigned long) (void *) x86cpu->runtime_stacks.doublefault_exception_stack,	.flags = PG_F_RW | PG_F_NX |          PG_F_V, },
		{ .addr = (unsigned long) (void *) x86cpu->runtime_stacks.debugger_exception_stack,		.flags = PG_F_RW | PG_F_NX |          PG_F_V, },
	};

	x_stack_idx = 0;

	while ( x_stack_idx < (int) ARRAY_SIZE(exception_stack_descs) ) {

		status = __arch_x86_map_virtual_address(__sys_kernel_addrspace, exception_stack_descs[x_stack_idx].addr,
															 mm_virt_to_phys_addr(exception_stack_descs[x_stack_idx].addr),
															 sizeof(**exception_stacks[x_stack_idx].backref), exception_stack_descs[x_stack_idx].flags);

		if ( unlikely ( status != SUCCESS && _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) )
			break;

		x_stack_idx++;
	}

	if ( x_stack_idx < (int) ARRAY_SIZE(exception_stack_descs) ) {
		while ( x_stack_idx >= 0 ) {
			__arch_x86_unmap_virtual_address(__sys_kernel_addrspace, exception_stack_descs[x_stack_idx].addr, sizeof(**exception_stacks[x_stack_idx].backref));
			mm_memory_segment_free(exception_stacks[x_stack_idx].msl_entry->mse_segment), exception_stacks[x_stack_idx].msl_entry = NULL;
			kmemfree(*exception_stacks[x_stack_idx].backref), *exception_stacks[x_stack_idx].backref = NULL;
			x_stack_idx--;
		}
		assert ( status != SUCCESS );
		return status;
	}

	assert ( x86cpu->runtime_stacks.general_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.MCE_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.NMI_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.doublefault_exception_stack != NULL );
	assert ( x86cpu->runtime_stacks.debugger_exception_stack != NULL );

	/* Adjust stack pointers as runtime stacks on x86 are increasing towards lower addresses.
	 */
	x86cpu->runtime_stacks.general_exception_stack 		+= 1;
	x86cpu->runtime_stacks.MCE_exception_stack 			+= 1;
	x86cpu->runtime_stacks.NMI_exception_stack			+= 1;
	x86cpu->runtime_stacks.doublefault_exception_stack += 1;
	x86cpu->runtime_stacks.debugger_exception_stack		+= 1;

	for ( x_stack_idx = 0; x_stack_idx < (int) ARRAY_SIZE(exception_stacks); ++x_stack_idx ) {
		mm_memory_segment_add_to_list(&cpu->memory_segments.exception_stacks_memsegs_list, exception_stacks[x_stack_idx].msl_entry);
		mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_system, exception_stacks[x_stack_idx].msl_entry);
		mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_drivers, exception_stacks[x_stack_idx].msl_entry);
		mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_userland, exception_stacks[x_stack_idx].msl_entry);
	}

	debug_printf_trace("__arch_x86_general_exception_stack_pointers[cpuidx=%u]: top=%p, bottom=%p.",
							 x86cpu_idx, x86cpu->runtime_stacks.general_exception_stack, x86cpu->runtime_stacks.general_exception_stack - 1);
	debug_printf_trace("__arch_x86_MCE_exception_stack_pointers[cpuidx=%u]: top=%p, bottom=%p.",
							 x86cpu_idx, x86cpu->runtime_stacks.MCE_exception_stack, x86cpu->runtime_stacks.MCE_exception_stack - 1);
	debug_printf_trace("__arch_x86_NMI_exception_stack_pointers[cpuidx=%u]: top=%p, bottom=%p.",
							 x86cpu_idx, x86cpu->runtime_stacks.NMI_exception_stack, x86cpu->runtime_stacks.NMI_exception_stack - 1);
	debug_printf_trace("__arch_x86_doublefault_exception_stack_pointers[cpuidx=%u]: top=%p, bottom=%p.",
							 x86cpu_idx, x86cpu->runtime_stacks.doublefault_exception_stack, x86cpu->runtime_stacks.doublefault_exception_stack - 1);
	debug_printf_trace("__arch_x86_debugger_exception_stack_pointers[cpuidx=%u]: top=%p, bottom=%p.",
							 x86cpu_idx, x86cpu->runtime_stacks.debugger_exception_stack, x86cpu->runtime_stacks.debugger_exception_stack - 1);

	function_postcondition ( x86cpu->runtime_stacks.general_exception_stack != NULL );
	function_postcondition ( (long) ((char *) &x86cpu->runtime_stacks.general_exception_stack[1] - (char *) &x86cpu->runtime_stacks.general_exception_stack[0]) >= (long) PAGE_SIZE );
	function_postcondition ( x86cpu->runtime_stacks.MCE_exception_stack != NULL );
	function_postcondition ( (long) ((char *) &x86cpu->runtime_stacks.MCE_exception_stack[1] - (char *) &x86cpu->runtime_stacks.MCE_exception_stack[0]) >= (long) PAGE_SIZE );
	function_postcondition ( x86cpu->runtime_stacks.NMI_exception_stack != NULL );
	function_postcondition ( (long) ((char *) &x86cpu->runtime_stacks.NMI_exception_stack[1] - (char *) &x86cpu->runtime_stacks.NMI_exception_stack[0]) >= (long) PAGE_SIZE );
	function_postcondition ( x86cpu->runtime_stacks.doublefault_exception_stack != NULL );
	function_postcondition ( (long) ((char *) &x86cpu->runtime_stacks.doublefault_exception_stack[1] - (char *) &x86cpu->runtime_stacks.doublefault_exception_stack[0]) >= (long) PAGE_SIZE );
	function_postcondition ( x86cpu->runtime_stacks.debugger_exception_stack != NULL );
	function_postcondition ( (long) ((char *) &x86cpu->runtime_stacks.debugger_exception_stack[1] - (char *) &x86cpu->runtime_stacks.debugger_exception_stack[0]) >= (long) PAGE_SIZE );

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : initialize_interrupt_stacks
 * Description   : Allocate memory for per-CPU interrupt stacks and initialize them appropriately.
 **********************************************************************************************************/

static status_t
initialize_interrupt_stacks (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );
	_Static_assert ( sizeof(__arch_x86_interrupt_stack_t) >= PAGE_SIZE );

	ON_FUNCTION_TRACE (const cpuidx_t x86cpu_idx = cpu_index(x86cpu));

	cpu_t *const cpu = __hal_to_cpu(x86cpu);

	__arch_x86_interrupt_stack_t *const INTR_stack = kmemzallocate(sizeof(*INTR_stack));

	if ( unlikely ( INTR_stack == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	assert ( sizeof(*INTR_stack) >= PAGE_SIZE );

	mm_memory_segment_t *const memseg_interrupt_stack =
		mm_memory_segment_allocate(__sys_mm_physmemzone_normal, __sys_kmem, "interrupt_stacks_segment",
											sizeof(*INTR_stack), alignof(__arch_x86_interrupt_stack_t),
											__mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Kernel),
											__mm_to_memory_segment_attributes(mm_segment_attribute_Protected | mm_segment_attribute_Cacheable));

	if ( unlikely ( memseg_interrupt_stack == NULL ) ) {
		kmemfree(INTR_stack);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	__mm_memory_segment_entry_t *const memsege_intr_stack = kmemallocate(sizeof(*memsege_intr_stack));

	if ( unlikely ( memsege_intr_stack == NULL ) ) {
		mm_memory_segment_free(memseg_interrupt_stack);
		kmemfree(INTR_stack);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	mm_memory_segment_virtual_base_address(memseg_interrupt_stack).pointer = INTR_stack;
	mm_memory_segment_virtual_end_address(memseg_interrupt_stack).pointer = INTR_stack + 1;

	assert ( (char *) (INTR_stack + 1) >= (char *) INTR_stack + PAGE_SIZE );

	mm_memory_segment_physical_base_address(memseg_interrupt_stack).address = mm_virt_to_phys_addr(INTR_stack);
	mm_memory_segment_physical_end_address(memseg_interrupt_stack).address = mm_virt_to_phys_addr(INTR_stack) + sizeof(*INTR_stack);

	assert ( mm_memory_segment_physical_end_address(memseg_interrupt_stack).address - mm_memory_segment_physical_base_address(memseg_interrupt_stack).address == sizeof(*INTR_stack) );

	debug_printf_trace("Created a memory segment %p for ‘%s’: (size=%zu,virtbase=%p,virtend=%p,physbase=%pa,physend=%pa)",
							 memseg_interrupt_stack, mm_memory_segment_name(memseg_interrupt_stack), memseg_interrupt_stack->seg_size,
							 memseg_interrupt_stack->seg_address.virtual.base, memseg_interrupt_stack->seg_address.virtual.end,
							 memseg_interrupt_stack->seg_address.physical.base, memseg_interrupt_stack->seg_address.physical.end);

	status_t status = __arch_x86_map_virtual_address(__sys_kernel_addrspace, (long) (void *) INTR_stack, mm_virt_to_phys_addr(INTR_stack),
																	 sizeof(*INTR_stack), PG_F_RW | PG_F_NX | PG_F_G | PG_F_V);

	if ( unlikely ( status != SUCCESS && _status_code(status) != __mm_status_code_ERROR_Address_Mapping_Overlap ) ) {
		kmemfree(memsege_intr_stack);
		mm_memory_segment_free(memseg_interrupt_stack);
		kmemfree(INTR_stack);
		return status;
	}

	x86cpu->runtime_stacks.interrupt_stack = INTR_stack + 1;	/* x86 stack grows downwards */
	memsege_intr_stack->mse_segment = memseg_interrupt_stack;

	mm_memory_segment_add_to_list(&cpu->memory_segments.interrupt_stacks_memsegs_list, memsege_intr_stack);

	mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_system, memsege_intr_stack);
	mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_drivers, memsege_intr_stack);
	mm_memory_segment_add_to_list(&__sys_kernel_core_segments_for_userland, memsege_intr_stack);

	debug_printf_trace("__arch_x86_INTR_interrupt_stack_pointers[cpuidx=%u]: top=%p, bottom=%p.",
							 x86cpu_idx, x86cpu->runtime_stacks.interrupt_stack, x86cpu->runtime_stacks.interrupt_stack - 1);

	function_postcondition ( x86cpu->runtime_stacks.interrupt_stack != NULL );
	function_postcondition ( (long) ((char *) &x86cpu->runtime_stacks.interrupt_stack[1] - (char *) &x86cpu->runtime_stacks.interrupt_stack[0]) >= (long) PAGE_SIZE );

	return SUCCESS;
}

static status_t
initialize_percpu_system_running_state (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	const cpuidx_t x86cpu_idx = cpu_index(x86cpu);
	__percpu_system_running_state_t *const pcpu_state = &__mm_percpu(__sys_percpu_system_running_state, x86cpu_idx);

	pcpu_state->pcpu_systate_current_CPU_index = x86cpu_idx;
	pcpu_state->pcpu_systate_current_cpu		 = static_cast(cpu_t*,x86cpu);
	pcpu_state->pcpu_systate_current_IRQ_level = 0;

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_cpu_basic_information
 * Description   : Print basic information about the CPU @x86cpu such as cache details and features.
 *******************************************************************************************************/

static inline void
print_cpu_basic_information (const __arch_x86_cpu_t *const x86cpu)
{
	static spinlock_t console_lock = __spinlock_STATIC_INIT;

	spinlock_lock(&console_lock);
	print_cpu_vendor_and_model_information(x86cpu);
	spinlock_unlock(&console_lock);

	spinlock_lock(&console_lock);
	print_cpu_cache_information(x86cpu);
	spinlock_unlock(&console_lock);

	spinlock_lock(&console_lock);
	print_cpu_tlb_information(x86cpu);
	spinlock_unlock(&console_lock);

	spinlock_lock(&console_lock);
	print_cpu_prefetch_information(x86cpu);
	spinlock_unlock(&console_lock);

	spinlock_lock(&console_lock);
	print_cpu_features_information(x86cpu);
	spinlock_unlock(&console_lock);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_cpu_vendor_and_model_information
 * Description   : Print the vendor and CPU model.
 *******************************************************************************************************/

static void
print_cpu_vendor_and_model_information (const __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	char subject[45], freq[32], fmted_freq_str[32];

	const frequency_t nominal_frequency_rating = cpu_get_nominal_frequency_rating(x86cpu);
	const frequency_t minimum_frequency_rating = cpu_get_minimum_frequency_rating(x86cpu);
	const frequency_t maximum_frequency_rating = cpu_get_maximum_frequency_rating(x86cpu);

	snprintf(subject, sizeof(subject) - 1, "cpu%u: %s: ", cpu_index(x86cpu), cpu_name(x86cpu));

	if ( nominal_frequency_rating > 0 )
		snprintf(freq, sizeof(freq), __CONSOLE_ANSI_SEQ_RESET " @ " __CONSOLE_ANSI_SEQ_UNDERLINE "%s",
			__snprintf_frequency_with_suffix(nominal_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else if ( minimum_frequency_rating > 0 && maximum_frequency_rating > 0 )
		snprintf(freq, sizeof(freq), __CONSOLE_ANSI_SEQ_RESET " @ " __CONSOLE_ANSI_SEQ_UNDERLINE "%s/%s",
			__snprintf_frequency_with_suffix(minimum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true),
			__snprintf_frequency_with_suffix(maximum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else if ( minimum_frequency_rating > 0 && maximum_frequency_rating <= 0 )
		snprintf(freq, sizeof(freq), __CONSOLE_ANSI_SEQ_RESET " @ " __CONSOLE_ANSI_SEQ_UNDERLINE "%s",
			__snprintf_frequency_with_suffix(minimum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else if ( minimum_frequency_rating <= 0 && maximum_frequency_rating > 0 )
		snprintf(freq, sizeof(freq), __CONSOLE_ANSI_SEQ_RESET " @ " __CONSOLE_ANSI_SEQ_UNDERLINE "%s",
			__snprintf_frequency_with_suffix(maximum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else
		freq[0] = '\0';

	boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%s" __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __encoding_symbol_REGISTERED " %s%s"
		__CONSOLE_ANSI_SEQ_RESET " id (" __CONSOLE_ANSI_SEQ_UNDERLINE "family %Xh, model %Xh, stepping %Xh" __CONSOLE_ANSI_SEQ_RESET ")"
		__CONSOLE_ANSI_SEQ_RESET " at (" __CONSOLE_ANSI_SEQ_UNDERLINE "package %u, core %u, SMT %u" __CONSOLE_ANSI_SEQ_RESET ")"
		__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
		subject, cpu_vendor_name(x86cpu), cpu_model_name(x86cpu), freq,
		x86cpu->information.version.family_id, x86cpu->information.version.model_id, x86cpu->information.version.stepping_id,
		x86cpu->information.topology_package_id.topology_level_number,
		x86cpu->information.topology_core_id.topology_level_number,
		x86cpu->information.topology_smt_id.topology_level_number);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_cpu_cache_information
 * Description   : Print details about the cache units of CPU @x86cpu.
 *******************************************************************************************************/

static void
print_cpu_cache_information (const __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	char subject[45];
#ifdef LONG_CACHE_DETAILS
	int subj_length;
#endif /* LONG_CACHE_DETAILS */

	/* ______________________________________________________
	 *  Print cache information (if available).
	 */

	snprintf(subject, sizeof(subject) - 1, "cpu%u: ", cpu_index(x86cpu));
#ifdef LONG_CACHE_DETAILS
	subj_length = strnlen(subject, sizeof(subject));
#endif /* LONG_CACHE_DETAILS */

	if ( x86cpu->information.cache.ci_nr_cache_units >= 2 ) {
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
		boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_BOLD __BULLETIN_PREFIX "Cache:" __CONSOLE_ANSI_SEQ_RESET " ", sizeof(subject), subject);
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
		if ( x86cpu->information.cache.ci_nr_cache_units >= 3 ) {
			if ( x86cpu->information.cache.ci_nr_cache_units >= 4 ) {
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
#	ifdef LONG_CACHE_DETAILS
				boot_printf_verbose("%.*s, %.*s" __CONSOLE_ENDL BOOT_PRF_PREFIX(sys) "%-*s%.*s" __CONSOLE_ENDL BOOT_PRF_PREFIX(sys) "%-*s%.*s" __CONSOLE_ENDL,
										  sizeof(subject), x86cpu->information.cache.ci_l1_icache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l1_dcache.ci_text_description,
										  subj_length, "",
										  sizeof(subject), x86cpu->information.cache.ci_l2_cache.ci_text_description,
										  subj_length, "",
										  sizeof(subject), x86cpu->information.cache.ci_l3_cache.ci_text_description);
#	else
				boot_printf_verbose("%.*s, %.*s, %.*s, %.*s" __CONSOLE_ENDL,
										  sizeof(subject), x86cpu->information.cache.ci_l1_icache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l1_dcache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l2_cache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l3_cache.ci_text_description);
#	endif /* LONG_CACHE_DETAILS */
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
			} else { /* x86cpu->information.ci_nr_cache_units == 3 */
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
#	ifdef LONG_CACHE_DETAILS
				boot_printf_verbose("%.*s, %.*s" __CONSOLE_ENDL BOOT_PRF_PREFIX(sys) "%-*s%.*s" __CONSOLE_ENDL,
										  sizeof(subject), x86cpu->information.cache.ci_l1_icache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l1_dcache.ci_text_description,
										  subj_length, "",
										  sizeof(subject), x86cpu->information.cache.ci_l2_cache.ci_text_description);
#	else
				boot_printf_verbose("%.*s, %.*s, %.*s" __CONSOLE_ENDL,
										  sizeof(subject), x86cpu->information.cache.ci_l1_icache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l1_dcache.ci_text_description,
										  sizeof(subject), x86cpu->information.cache.ci_l2_cache.ci_text_description);
#	endif /* LONG_CACHE_DETAILS */
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
			}
		} else {  /* x86cpu->information.ci_nr_cache_units == 2 */
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
			boot_printf_verbose("%.*s, %.*s" __CONSOLE_ENDL,
									  sizeof(subject), x86cpu->information.cache.ci_l1_icache.ci_text_description,
									  sizeof(subject), x86cpu->information.cache.ci_l1_dcache.ci_text_description);
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
		}
	}
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_cpu_tlb_information
 * Description   : Print details about the TLB unit of CPU @x86cpu.
 *******************************************************************************************************/

static void
print_cpu_tlb_information (const __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	char subject[45];
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
	int subj_length;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */

	/* ______________________________________________________
	 *  Print TLB information (if available).
	 */

	snprintf(subject, sizeof(subject) - 1, "cpu%u: ", cpu_index(x86cpu));
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
	subj_length = strnlen(subject, sizeof(subject));
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */

	if ( x86cpu->information.tlb.ti_nr_tlb_units >= 2 ) {
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
		boot_printf_verbose(BOOT_PRF_PREFIX(sys) "%.*s" __CONSOLE_ANSI_SEQ_BOLD "TLB:" __CONSOLE_ANSI_SEQ_RESET " ", sizeof(subject), subject);
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
		if ( x86cpu->information.tlb.ti_nr_tlb_units >= 3 ) {
			if ( x86cpu->information.tlb.ti_nr_tlb_units >= 4 ) {
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				boot_printf_verbose("%.*s, %.*s" __CONSOLE_ENDL BOOT_PRF_PREFIX(sys) "%-*s%.*s, %.*s" __CONSOLE_ENDL,
										  sizeof(subject), x86cpu->information.tlb.ti_l1_itlb.ti_text_description,
										  sizeof(subject), x86cpu->information.tlb.ti_l1_dtlb.ti_text_description,
										  subj_length, "",
										  sizeof(subject), x86cpu->information.tlb.ti_l2_itlb.ti_text_description,
										  sizeof(subject), x86cpu->information.tlb.ti_l2_dtlb.ti_text_description);
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
			} else { /* x86cpu->information.ti_nr_tlb_units == 3 */
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				boot_printf_verbose("%.*s, %.*s" __CONSOLE_ENDL BOOT_PRF_PREFIX(sys) "%-*s%.*s" __CONSOLE_ENDL,
										  sizeof(subject), x86cpu->information.tlb.ti_l1_itlb.ti_text_description,
										  sizeof(subject), x86cpu->information.tlb.ti_l1_dtlb.ti_text_description,
										  subj_length, "",
										  sizeof(subject), x86cpu->information.tlb.ti_l2_stlb.ti_text_description);
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
			}
		} else {  /* x86cpu->information.ti_nr_tlb_units == 2 */
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
			boot_printf_verbose("%.*s, %.*s" __CONSOLE_ENDL,
									  sizeof(subject), x86cpu->information.tlb.ti_l1_itlb.ti_text_description,
									  sizeof(subject), x86cpu->information.tlb.ti_l1_dtlb.ti_text_description);
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
		}
	}
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_cpu_prefetch_information
 * Description   : Print details about the prefetch unit of CPU @x86cpu.
 *******************************************************************************************************/

static void
print_cpu_prefetch_information (const __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	char subject[45];

	/* ______________________________________________________
	 *  Print Prefetch information (if available).
	 */

	snprintf(subject, sizeof(subject) - 1, "cpu%u: ", cpu_index(x86cpu));

	if ( __arch_x86_CPUID_is_valid_prefetch_information(x86cpu->information.cpuid.prefetch) )
		boot_printf_verbose(BOOT_PRF_PREFIX(sys) "%.*s" __CONSOLE_ANSI_SEQ_BOLD "Prefetch:" __CONSOLE_ANSI_SEQ_RESET " %u-Byte Prefetcher." __CONSOLE_ENDL, sizeof(subject), subject,
			64 * ((x86cpu->information.cpuid.prefetch - __arch_x86_CPUID_prefetch_64bytes) + 1));
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_cpu_features_information
 * Description   : Print all the available features of CPU @x86cpu.
 *******************************************************************************************************/

static void
print_cpu_features_information (const __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

#if 0
	if ( __sys_logger->log_level < BOOTLOG_LEVEL_INFO )
		return;
#endif

	char subject[45];

	/* ______________________________________________________
	 *  Print the features set.
	 */

	snprintf(subject, sizeof(subject) - 1, "cpu%u: ", cpu_index(x86cpu));

	if ( __x86_cpu_features_mask_ffs(&x86cpu->features) < __x86_cpu_features_mask_numof_features(&x86cpu->features) ) {

		__x86_cpu_feature_t feature;

		bool multiline = false;
		unsigned int column = 1;

#define COLUMN_NR_BREAK	19

		for_each_x86cpu_feature(feature, x86cpu) {
			if ( (column % COLUMN_NR_BREAK) == 0 ) {
				multiline = true;
				break;
			}
			column++;
		}

		boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_BOLD __BULLETIN_PREFIX "Features:" __CONSOLE_ANSI_SEQ_RESET " %s", sizeof(subject), subject,
			multiline ? "       " : "");

		column = 1;

		for_each_x86cpu_feature(feature, x86cpu) {
			boot_printf_verbose("%s,", __arch_x86_CPU_features_information[feature].fi_mnemonic);
			if ( (column % COLUMN_NR_BREAK) == 0 )
				boot_printf_verbose("\b " __CONSOLE_ENDL BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_BOLD __BULLETIN_PREFIX "Features" __CONSOLE_ANSI_SEQ_RESET "(cont.)" __CONSOLE_ANSI_SEQ_BOLD ":" __CONSOLE_ANSI_SEQ_RESET " ", sizeof(subject), subject);
			column++;
		}

		boot_printf_verbose("\b " __CONSOLE_ENDL);
	}

#undef COLUMN_NR_BREAK
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
