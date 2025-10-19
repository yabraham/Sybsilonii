
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : architectures/x86/machine/acpi.c                                               **
 **  Description : ACPI initialization and configuration code on x86 platforms following the Adv- **
 **                -anced Configuration and Power Interface (ACPI) specifications v6.5.           **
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
#include <architecture/machine/apics.h>
#include <architecture/machine/timers/timer_APIC.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <interrupt.h>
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

#define BOOT_ACPI_ERROR_MESSAGE_SKIP(msg, ...)																					\
	BOOT_PRINTF_ERROR_STATUS_FORMAT_SUBSYS_NOTE(status, msg, " -> (Skipping this entry)", ACPI, __VA_ARGS__)

#define BOOT_ACPI_ERROR_MESSAGE(msg, ...)							\
	BOOT_PRINTF_ERROR_FORMAT_SUBSYS(msg, ACPI, __VA_ARGS__)

#define BOOT_ACPI_WARNING_MESSAGE_SKIP(msg, ...)																					\
	BOOT_PRINTF_WARNING_STATUS_FORMAT_SUBSYS_NOTE(status, msg, " -> (Skipping this entry)", ACPI, __VA_ARGS__)

#define BOOT_ACPI_WARNING_MESSAGE(msg, ...)							\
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
 * Function Name : __arch_x86_probe_ACPI_System
 * Description   : Probe the x86 ACPI for basic system information and configuration (esp. the BSP).
 **************************************************************************************************************/

extern status_t
 __arch_x86_probe_ACPI_System (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	boot_puts_normal(BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "● Scanning the ACPI tables for platform configuration and system devices:" __CONSOLE_ANSI_SEQ_RESET);
	boot_puts_verbose(__CONSOLE_ENDL);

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

		WARNING_ON_ERROR ( subsystem_ACPI_enumerate_System(&__sys_subsystems_information.ACPI.acpi_descriptor,
																			&__sys_subsystems_information.ACPI.acpi_information) );

		status = SUCCESS;

	} while (0);

	__subsystem_ACPI_information_collection_t* acpi_info = &__sys_subsystems_information.ACPI.acpi_information;

	if ( list_is_empty(&acpi_info->aic_madt.local_apic_list) )
		return SUCCESS;

	/*
	 * Attach the local APIC to the BSP processor. */

	const __subsystem_ACPI_MADT_Local_APIC_Information_t* acpi_lapic_info = list_first(&acpi_info->aic_madt.local_apic_list);

	__arch_x86_lapic_t *const bsp_lapic =
		__arch_x86_lapic_allocate("x86-bsp-lapic", __sys_kzmem, acpi_lapic_info->physbaseaddr, Size_4KiB, true, __arch_x86_boot_cpu, /*cookie*/ NULL);

	if ( unlikely ( _isError(bsp_lapic) ) ) {
		boot_printf_error(BOOT_ACPI_ERROR_MESSAGE_SKIP("Could not initialize the local APIC of the BSP processor ‘%s’: %s",
																	  cpu_name(__arch_x86_boot_cpu), _error_description(bsp_lapic)));
		return _MkError(bsp_lapic);
	}

	/* Attach the local APIC to the bootstrap processor object.
	 */
	__arch_x86_boot_cpu->local_apic = bsp_lapic;
	__arch_x86_lapic_set_id(__arch_x86_boot_cpu->local_apic, acpi_lapic_info->apic_id);

	/* ________________________________________________________________________________________________________
	 * Probe I/O APIC (Advanced Programmer Interrupt Controller) devices:
	 */
	{
		const __subsystem_ACPI_MADT_IO_APIC_Information_t* io_apic_info = NULL;

		list_foreach(io_apic_info, &acpi_info->aic_madt.io_apic_list, list_entry) {

			[[maybe_unused]] const hwirq_num_t base_hwirq = io_apic_info->gsi_base + x86_IRQ_Vector_External_IO_base;

			boot_printf_verbose(BOOT_PRF_PREFIX(ACPI) "Found I/O APIC controller device located at physical address " __CONSOLE_ANSI_SEQ_UNDERLINE "%pa" __CONSOLE_ANSI_SEQ_RESET " -> " __CONSOLE_ANSI_SEQ_UNDERLINE "APIC ID: %lXh" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_UNDERLINE "GSI Base: %u" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_UNDERLINE "IRQ Base: %u" __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,
									  io_apic_info->physbaseaddr, io_apic_info->apic_id, io_apic_info->gsi_base, base_hwirq);

			debug_printf_trace("Creating the ACPI I/O APIC controller device located at physical address %pa: APIC_ID=0x%lX | APIC_GSI_Base=%u | Base_HWIrq=%u...",
									 io_apic_info->physbaseaddr, io_apic_info->apic_id, io_apic_info->gsi_base, base_hwirq);

			__arch_x86_ioapic_t* ioapic = __arch_x86_ioapic_allocate("x86-ioapic", __sys_kzmem, io_apic_info->physbaseaddr, Size_1KiB,
																						io_apic_info->gsi_base, __intrctrl_AUTODETECT_NR_HWIRQS, /*start?*/ true,
																						static_cast(object*,__sys_machine), NULL);
			if ( unlikely ( ioapic == NULL ) ) {
				boot_printf_error("Could not allocate a new I/O APIC controller from the ACPI tables at %p." __CONSOLE_ENDL, io_apic_info);
				return __sys_Status_ERROR_Out_Of_Memory;
			}

			boot_printf_debug(BOOT_PRF_PREFIX(ACPI) "[DEBUG]: Created a new I/O APIC object ‘%s’." __CONSOLE_ENDL, object_name(ioapic));

			status = __intrctrldom_add_interrupt_controller(__sys_interrupt_controllers_domain, __to_interrupt_controller(ioapic));

			if ( unlikely ( status != SUCCESS ) )
				return status;
		}
	}

	/* ________________________________________________________________________________________________________
	 * Probe I/O Streamlined APIC (Advanced Programmer Interrupt Controller) devices:
	 */
	{
		const __subsystem_ACPI_MADT_IO_SAPIC_Information_t* io_sapic_info = NULL;

		list_foreach(io_sapic_info, &acpi_info->aic_madt.io_sapic_list, list_entry) {

			boot_printf_verbose(BOOT_PRF_PREFIX(ACPI) "Found I/O Streamlined APIC controller device located at physical address " __CONSOLE_ANSI_SEQ_UNDERLINE "%pa" __CONSOLE_ANSI_SEQ_RESET " -> " __CONSOLE_ANSI_SEQ_UNDERLINE "APIC ID: %lXh" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_UNDERLINE " GSI Base: %lu" __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,
									  io_sapic_info->physbaseaddr, io_sapic_info->apic_id, io_sapic_info->gsi_base);

			debug_printf_trace("Creating the ACPI I/O APIC controller device located at physical address %pa: SAPIC_ID=0x%lX | SAPIC_GSI_Base=%lu...",
									 io_sapic_info->physbaseaddr, io_sapic_info->apic_id, io_sapic_info->gsi_base);

			__arch_x86_iosapic_t* iosapic = __arch_x86_iosapic_allocate("x86-ioapic", __sys_kzmem, io_sapic_info->physbaseaddr, Size_1KiB, io_sapic_info->gsi_base, true,
																							static_cast(object*,__sys_machine), NULL);
			if ( unlikely ( iosapic == NULL ) ) {
				boot_printf_error("Could not allocate a new I/O Streamlined APIC controller from the ACPI tables at %p." __CONSOLE_ENDL, io_sapic_info);
				return __sys_Status_ERROR_Out_Of_Memory;
			}

			boot_printf_debug(BOOT_PRF_PREFIX(ACPI) "[DEBUG]: Created a new I/O Streamlined APIC object ‘%s’." __CONSOLE_ENDL, object_name(iosapic));

			status = __intrctrldom_add_interrupt_controller(__sys_interrupt_controllers_domain, __to_interrupt_controller(iosapic));

			if ( unlikely ( status != SUCCESS ) )
				return status;
		}
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
