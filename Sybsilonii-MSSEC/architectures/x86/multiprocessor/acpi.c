
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : architectures/x86/multiprocessor/acpi.c                                        **
 **  Description : x86 multiple processor initialization and configuration code following the     **
 **                Advanced Configuration and Power Interface (ACPI) specifications v6.5.         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Advanced Configuration and Power Interface (ACPI) specifications -     **
 **  ACPI Specification Version 6.5 (released August 2022) - governed by the ACPI Forum of the    **
 **  Extensible Firmware Interface (EFI) organization.                                            **
 **  A copy of the specification is available at https://uefi.org/specifications.                 **
 **                                                                                               **
 **  This code also follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”    **
 **  and version 1.4 of the Intel MPS:                                                            **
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
#include <architecture/multiprocessor/acpi.h>
#include <subsystems.h>
#include <subsystems/acpi/acpi_tables_parsing.h>
#include <subsystems/acpi/acpi_devices_enumeration.h>
#include <architecture/machine/mmu.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/delay.h>
#include <architecture/machine/bus.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/apics/ioapic.h>
#include <architecture/machine/apics/lapic.h>
#include <architecture/machine/apics/x2apic.h>
#include <architecture/machine/timers/timer_APIC.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <system/parameters.h>
#include <boot/boot_print.h>
#include <locale/symbols.h>
#include <memory-management/translation.h>
#include <debug/debug_trace_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define BOOT_ACPI_MP_ERROR_MESSAGE_SKIP(msg, ...)																					\
	BOOT_PRINTF_ERROR_STATUS_FORMAT_SUBSYS_NOTE(status, msg, " -> (Skipping this entry)", ACPI, __VA_ARGS__)

#define BOOT_ACPI_MP_ERROR_MESSAGE(msg, ...)							\
	BOOT_PRINTF_ERROR_FORMAT_SUBSYS(msg, ACPI, __VA_ARGS__)

#define BOOT_ACPI_MP_WARNING_MESSAGE_SKIP(msg, ...)																					\
	BOOT_PRINTF_WARNING_STATUS_FORMAT_SUBSYS_NOTE(status, msg, " -> (Skipping this entry)", ACPI, __VA_ARGS__)

#define BOOT_ACPI_MP_WARNING_MESSAGE(msg, ...)							\
	BOOT_PRINTF_WARNING_FORMAT_SUBSYS(msg, ACPI, __VA_ARGS__)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_probe_ACPI_MultiProcessing
 * Description   : Probe the x86 system ACPI for multiprocessing support.
 **************************************************************************************************************/

extern status_t
__arch_x86_probe_ACPI_MultiProcessing (const system_configuration_t *const sysconfig, bool *const out_support)
{
	debug_printf_function_trace("sysconfig=%p,out_support=%p", sysconfig, out_support);

	function_precondition ( sysconfig != NULL );

	boot_puts_normal(BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "● Scanning the ACPI tables for multiprocessor hardware support:" __CONSOLE_ANSI_SEQ_RESET);
	boot_puts_verbose(__CONSOLE_ENDL);

	if ( out_support != NULL )
		*out_support = false;

	status_t status = __sys_Status_ERROR_General_Fault;

#define BREAK_ON_ERROR(func_call)																	\
		{																										\
			status = func_call;																			\
			if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) )		\
				break;																						\
		}

#define WARNING_ON_ERROR(func_call)																																												\
		{																																																					\
			status = func_call;																																														\
			if ( unlikely ( (status) != SUCCESS && _status_is_warning(status) ) )																													\
				syslog_printf_warning(SYSLOG_PRF_PREFIX(ACPI) SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(status, "ACPI system information enumeration produced a warning."));	\
		}

	do {

		WARNING_ON_ERROR ( subsystem_ACPI_enumerate_MultiProcessing(&__sys_subsystems_information.ACPI.acpi_descriptor,
																						&__sys_subsystems_information.ACPI.acpi_information) );

		status = SUCCESS;

	} while (0);

	if ( status != SUCCESS ) {
		if ( out_support != NULL ) *out_support = false;
		return status;
	}

	__subsystem_ACPI_information_collection_t* acpi_info = &__sys_subsystems_information.ACPI.acpi_information;

	if ( list_is_empty(&acpi_info->aic_madt.local_apic_list) ) {
		if ( out_support != NULL ) *out_support = true;
		return SUCCESS;
	}

	/*
	 * Scan the list of local APICs and create a new Application Processor (AP) CPU objects.
	 */

	const __subsystem_ACPI_MADT_Local_APIC_Information_t* acpi_lapic_info = list_first(&acpi_info->aic_madt.local_apic_list);

	unsigned int entry_idx = 1;	/* (index 0 is reserved to the BSP) */
	status = __sys_Status_ERROR_General_Fault;

	list_foreach_next(acpi_lapic_info, &acpi_info->aic_madt.local_apic_list, list_entry) {	/* (1st entry is the BSP) */

		boot_printf_verbose(SYSLOG_PRF_PREFIX(ACPI) "• Found Application Processor " __CONSOLE_ANSI_SEQ_BOLD "#%u" __CONSOLE_ANSI_SEQ_RESET " -> " __CONSOLE_ANSI_SEQ_UNDERLINE "APIC ID: %.2Xh" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_UNDERLINE "ACPI Processor UID: %lXh" __CONSOLE_ANSI_SEQ_RESET "%s" __CONSOLE_ENDL,
								  acpi_lapic_info->apic_id, acpi_lapic_info->apic_id, acpi_lapic_info->acpi_processor_uid, acpi_lapic_info->is_enabled ? "." : " (DISABLED)");

		if ( !acpi_lapic_info->is_enabled )
			continue;

		boot_printf_debug(BOOT_PRF_PREFIX(ACPI) "[DEBUG]: Allocating a new Application Processor (AP) processor object to be associated with index %u... " __CONSOLE_ENDL, entry_idx);

		__arch_x86_cpu_t *const ap_cpu_object =
			__arch_x86_cpu_allocate("AP", __sys_kzmem, entry_idx, __sys_machine, /*cookie*/ NULL);

		if ( unlikely ( _isError(ap_cpu_object) ) ) {
			boot_printf_error(BOOT_ACPI_MP_ERROR_MESSAGE_SKIP("Could not allocate a new Application Processor (AP) entry at index %u." __CONSOLE_ENDL, entry_idx));
			return _MkError(ap_cpu_object);
		}

		/*
		 * Create a new local APIC object for the new AP CPU object here as it is required
		 * to wake up the application processor during AP MP bootstrap procedure.
		 */

		__arch_x86_lapic_t *const lapic_object =
			__arch_x86_lapic_allocate("x86-lapic", __sys_kzmem, acpi_lapic_info->physbaseaddr, Size_4KiB, false, ap_cpu_object, /*cookie*/ NULL);

		if ( unlikely ( _isError(lapic_object) ) ) {
			boot_printf_error(BOOT_ACPI_MP_ERROR_MESSAGE_SKIP("Could not allocate a new local APIC of processor ‘%s’ at index %u", cpu_name(ap_cpu_object), entry_idx));
			__arch_x86_cpu_delete(ap_cpu_object);
			return _MkError(lapic_object);
		}

		/* Attach the local APIC to the new processor object and add the host CPU to the system.
		 */
		ap_cpu_object->local_apic = lapic_object;
		__arch_x86_lapic_set_id(ap_cpu_object->local_apic, acpi_lapic_info->apic_id);

		status = __sys_add_cpu(ap_cpu_object);

		if ( unlikely ( status != SUCCESS ) ) {
			boot_printf_error(BOOT_ACPI_MP_ERROR_MESSAGE_SKIP("Could not add the processor entry ‘%s’ to the system at index %u", cpu_name(ap_cpu_object), entry_idx));
			__arch_x86_cpu_delete(ap_cpu_object);
			break;
		}

		entry_idx++;

		boot_printf_debug(BOOT_PRF_PREFIX(ACPI) "[DEBUG]: Created a new local APIC object ‘%s’ based at physical address %pa for the system processor ‘%s’ index %u." __CONSOLE_ENDL,
								__x86_apic_name(lapic_object), __arch_x86_lapic_mmio_physaddr(lapic_object), cpu_name(ap_cpu_object), cpu_index(ap_cpu_object));

	} /* list_foreach */

	if ( entry_idx >= 2 ) {

		if ( out_support != NULL )
			*out_support = true;

		boot_puts_verbose(BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "DONE: The ACPI subsystem on this host supports hardware multiprocessing." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	} else {
		boot_puts_normal(BOOT_PRF_PREFIX(ACPI) "DONE: The ACPI subsystem on this host does not include multiprocessor hardware information." __CONSOLE_ENDL);
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
