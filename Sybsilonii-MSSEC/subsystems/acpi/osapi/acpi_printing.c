
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_printing.c                                                **
 **  Description : Formatted printing of the ACPI namespace and tables.                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPI subsystem support is based on the EFI ACPI specifications, the Intel ACPI Component **
 **  Architecture (ACPICA) software library and the OS API and glue code.                         **
 **                                                                                               **
 **  The Advanced Configuration and Power Interface (ACPI) specification establishes industry co- **
 **  -mmon interfaces enabling the operating system (OS) to control and configure the platform's  **
 **  devices and power management.                                                                **
 **  The ACPI specification defines hardware and software interfaces and ACPI data structures.    **
 **                                                                                               **
 **  The ACPICA Subsystem implements the low level or fundamental aspects of the ACPI specificat- **
 **  ion. Included are an AML parser/interpreter, ACPI namespace management, ACPI table and devi- **
 **  ce support, and event handling. Since the ACPICA subsystem provides low-level system servic- **
 **  -es, it also requires low-level operating system services such as memory management, synchr- **
 **  -onization, scheduling, and I/O.                                                             **
 **                                                                                               **
 **  The ACPICA Subsystem consists of two major software components:                              **
 **  ○ The basic kernel-resident ACPICA Subsystem provides the fundamental ACPI services that     **
 **    are independent of any particular operating system.                                        **
 **  ○ The OS Services Layer (OSL) provides the conversion layer that interfaces the OS-indepen-  **
 **    dent ACPICA Subsystem to a particular host operating system.                               **
 **                                                                                               **
 **  (description taken from the ACPICA User and Reference Guide)                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “Advanced Configuration and Power Interface (ACPI) specifications -    **
 **  ACPI Specification Version 6.5” (released August 2022) governed by the ACPI Forum of the     **
 **  Extensible Firmware Interface (EFI) organization.                                            **
 **  A copy of the specification is available at https://uefi.org/specifications.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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
#include <subsystems/acpi.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <error-handling/status_information_stackable.h>
#include <memory-management/translation.h>
#include <locale/symbols.h>
#include <syslogger.h>
#include <console.h>
#include <stacktrace.h>
#include <debug/debug_trace_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                                  _          //
 //  |  ACPI Structures formatting and printing utility function implementation (public)  |         //
 //  V                                                                                    V         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if 0
/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_ACPI_print_processor_information
 * Description   : Print ACPI processor-related information to the syslog.
 *******************************************************************************************************/

extern void
__subsystem_ACPI_print_processor_information (const __subsystem_ACPI_descriptor_t *const acpi,
															 const __subsystem_ACPI_Processor_Information_t *const processor_info)
{
	debug_printf_function_trace("acpi=%p,processor_info=%p", acpi, processor_info);

	function_precondition ( acpi != NULL );
	function_precondition ( processor_info != NULL );

	/* Print processor overall description. */
#define PROCESSOR_VERSION_SUBJECT "Processor description"
	if ( processor_info->version_string != NULL ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(ACPIv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_VERSION_SUBJECT ": ", __prfmt_ACPIver);
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET, processor_info->version_string);
		if ( processor_info->processor_type_text_description != NULL )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " %s ", processor_info->processor_type_text_description);
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "(Family %u, Model %u, Stepping %u)" __CONSOLE_ANSI_SEQ_RESET,
			processor_info->family_id, processor_info->model_id, processor_info->stepping_id);
		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

	/* Print processor information and specifications. */
#define PROCESSOR_INFO_SUBJECT "Processor specifications"
	if (	  processor_info->processor_manufacturer || processor_info->processor_family_text_description
		  || processor_info->processor_id || processor_info->system_current_speed ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(ACPIv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_INFO_SUBJECT ": ", __prfmt_ACPIver);
		if ( processor_info->processor_manufacturer )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET,
				processor_info->processor_manufacturer);

		if ( processor_info->processor_family_text_description != NULL )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%s" __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET,
				processor_info->processor_manufacturer ? " " : "",	processor_info->processor_family_text_description);

		if ( processor_info->processor_id )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET ", ID: " __CONSOLE_ANSI_SEQ_UNDERLINE "%lXh" __CONSOLE_ANSI_SEQ_RESET,
				processor_info->processor_id);

		syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET ", Cores: " __CONSOLE_ANSI_SEQ_UNDERLINE "%u/%u"
									__CONSOLE_ANSI_SEQ_RESET ", Threads: " __CONSOLE_ANSI_SEQ_UNDERLINE "%u" __CONSOLE_ANSI_SEQ_RESET,
			processor_info->core_enabled, processor_info->core_count, processor_info->thread_count);

		if ( processor_info->system_current_speed ) {
			if ( processor_info->system_max_speed )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET ", System: " __CONSOLE_ANSI_SEQ_UNDERLINE "%'llu%s/%'llu%s"
											__CONSOLE_ANSI_SEQ_RESET " ",
					__printable_frequency(processor_info->system_current_speed, NULL, NULL),
					__printable_frequency_suffix(processor_info->system_current_speed),
					__printable_frequency(processor_info->system_max_speed, NULL, NULL),
					__printable_frequency_suffix(processor_info->system_max_speed));
			else
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET ", System: " __CONSOLE_ANSI_SEQ_UNDERLINE "%'llu%s"
											__CONSOLE_ANSI_SEQ_RESET " ",
					__printable_frequency(processor_info->system_current_speed, NULL, NULL),
					__printable_frequency_suffix(processor_info->system_current_speed));
		}

		if ( processor_info->external_clock )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Bus: " __CONSOLE_ANSI_SEQ_UNDERLINE "%'llu%s"
										__CONSOLE_ANSI_SEQ_RESET " ",
				__printable_frequency(processor_info->external_clock, NULL, NULL),
				__printable_frequency_suffix(processor_info->external_clock));

		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

	/* Print processor identification numbers such as serial and part numbers. */
#define PROCESSOR_ID_SUBJECT "Processor identification"
	if ( processor_info->serial_number_string || processor_info->part_number_string || processor_info->asset_tag_string ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(ACPIv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_ID_SUBJECT ": ", __prfmt_ACPIver);

		if ( processor_info->part_number_string )	 /* Processor Part Number string */
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "P/N: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				processor_info->part_number_string);

		if ( processor_info->serial_number_string )	/* Processor Serial Number string */
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "S/N: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				processor_info->serial_number_string);

		if ( processor_info->asset_tag_string )	/* Processor Asset Tag string */
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Asset Tag: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				processor_info->asset_tag_string);

		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

	/* Print processor general features and capabilities (aka characteristics). */
#define PROCESSOR_CHARACTERISTICS_SUBJECT "Processor characteristics"
	if ( __sys_system_resources.system_logger->log_level >= SYSLOG_LEVEL_VERBOSE ) {

		unsigned long long processor_characteristics = processor_info->processor_characteristics;

#define ALL_CHARACTERISTICS_MASK													\
	(__ACPI_processor_characteristic_64bit_Capable 				|		\
	__ACPI_processor_characteristic_128bit_Capable				|		\
	__ACPI_processor_characteristic_Multicore						|		\
	__ACPI_processor_characteristic_Hardware_Thread				|		\
	__ACPI_processor_characteristic_Execute_Protection			|		\
	__ACPI_processor_characteristic_Enhanced_Virtualization	|		\
	__ACPI_processor_characteristic_Power_Perf_Control)

		if (processor_characteristics & ALL_CHARACTERISTICS_MASK) {
			syslog_printf_normal(SYSLOG_PRF_PREFIX(ACPIv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_CHARACTERISTICS_SUBJECT ":", __prfmt_ACPIver);

#undef ALL_CHARACTERISTICS_MASK

			if ( processor_characteristics & __ACPI_processor_characteristic_64bit_Capable ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[64bit]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_64bit_Capable;
			}

			if ( processor_characteristics & __ACPI_processor_characteristic_128bit_Capable ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[128bit]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_128bit_Capable;
			}

			if ( processor_characteristics & __ACPI_processor_characteristic_Multicore ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " "__CONSOLE_ANSI_SEQ_UNDERLINE "[Multicore]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_Multicore;
			}

			if ( processor_characteristics & __ACPI_processor_characteristic_Hardware_Thread ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[SMT]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_Hardware_Thread;
			}

			if ( processor_characteristics & __ACPI_processor_characteristic_Execute_Protection ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " "__CONSOLE_ANSI_SEQ_UNDERLINE "[NX/XD]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_Execute_Protection;
			}

			if ( processor_characteristics & __ACPI_processor_characteristic_Enhanced_Virtualization ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[Enhanced Virtualization]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_Enhanced_Virtualization;
			}

			if ( processor_characteristics & __ACPI_processor_characteristic_Power_Perf_Control ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[Power/Performance Control]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__ACPI_processor_characteristic_Power_Perf_Control;
			}

			if ( processor_characteristics )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " Could not be detected (unrecognized)");

			syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		}
	}
}
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_ACPI_print_MADT_information
 * Description   : Print ACPI Multiple APIC Descriptor Table (MADT) information to the syslog.
 *******************************************************************************************************/

extern void
__subsystem_ACPI_print_MADT_information (const __subsystem_ACPI_descriptor_t *const acpi,
													  const __subsystem_ACPI_MADT_Information_t *const madt_info)
{
	debug_printf_function_trace("acpi=%p,madt_info=%p", acpi, madt_info);

	function_precondition ( acpi != NULL );
	function_precondition ( madt_info != NULL );

	__subsystem_ACPI_MADT_Local_APIC_Information_t* lapic_info = NULL;

	list_foreach(lapic_info, &madt_info->local_apic_list, list_entry) {
		debug_printf_trace("ACPI MADT local APIC is at physical address %pa: APIC_ID=0x%lX | ACPI_Processor_UID=0x%lX.",
								 lapic_info->physbaseaddr, lapic_info->apic_id, lapic_info->acpi_processor_uid);
		syslog_printf_debug(SYSLOG_PRF_PREFIX(ACPI) "Found Local APIC entry %u: (APIC ID: %.2Xh) ACPI Processor UID: %lXh%s" __CONSOLE_ENDL,
								  lapic_info->apic_id, lapic_info->apic_id, lapic_info->acpi_processor_uid, lapic_info->is_enabled ? "." : " (DISABLED)");
	}

	const __subsystem_ACPI_MADT_Local_SAPIC_Information_t* local_sapic_info = NULL;
	const __subsystem_ACPI_MADT_Local_x2APIC_Information_t* local_x2apic_info = NULL;
	const __subsystem_ACPI_MADT_IO_APIC_Information_t* io_apic_info = NULL;
	const __subsystem_ACPI_MADT_IO_SAPIC_Information_t* io_sapic_info = NULL;

	list_foreach(local_sapic_info, &madt_info->local_sapic_list, list_entry)
		debug_printf_trace("ACPI MADT Local SAPIC is at physical address %pa: SAPIC_ID=0x%lX | SAPIC_EID=0x%lX | APIC_Processor_ID=0x%lX | ACPI_Processor_UID=0x%lX | IsEanbled=%d.",
								 local_sapic_info->physbaseaddr, local_sapic_info->sapic_id, local_sapic_info->sapic_eid, local_sapic_info->acpi_processor_id,
								 local_sapic_info->acpi_processor_uid, local_sapic_info->is_enabled);

	list_foreach(local_x2apic_info, &madt_info->local_x2apic_list, list_entry)
		debug_printf_trace("ACPI MADT Local x2APIC is at physical address %pa: x2APIC_ID=0x%lX | ACPI_Processor_UID=0x%lX | IsEnabled=%d.",
								 local_x2apic_info->physbaseaddr, local_x2apic_info->x2apic_id, local_x2apic_info->acpi_processor_uid, local_x2apic_info->is_enabled);

	list_foreach(io_apic_info, &madt_info->io_apic_list, list_entry)
		debug_printf_trace("ACPI MADT I/O APIC is at physical address %pa: APIC_ID=0x%lX | APIC_GSI_Base=%lu.",
								 io_apic_info->physbaseaddr, io_apic_info->apic_id, io_apic_info->gsi_base);

	list_foreach(io_sapic_info, &madt_info->io_sapic_list, list_entry)
		debug_printf_trace("ACPI MADT I/O SAPIC is at physical address %pa: SAPIC_ID=0x%lX | SAPIC_GSI=%u.",
								 io_sapic_info->physbaseaddr, io_sapic_info->apic_id, io_sapic_info->gsi_base);

	const __subsystem_ACPI_MADT_Core_PIC_Information_t* core_pic_info = NULL;
	const __subsystem_ACPI_MADT_Legacy_IO_PIC_Information_t* legacy_iopic_info = NULL;
	const __subsystem_ACPI_MADT_HyperTransport_PIC_Information_t* htpic_info = NULL;
	const __subsystem_ACPI_MADT_Extended_IO_PIC_Information_t* xiopic_info = NULL;
	const __subsystem_ACPI_MADT_MSI_PIC_Information_t* msipic_info = NULL;
	const __subsystem_ACPI_MADT_Bridge_IO_PIC_Information_t* bridgeio_pic_info = NULL;
	const __subsystem_ACPI_MADT_LPC_PIC_Information_t* lpc_pic_info = NULL;

	list_foreach(core_pic_info, &madt_info->core_pic_list, list_entry)
		debug_printf_trace("ACPI MADT Core PIC's ACPI_Processor_ID=0x%lX | Physical_Processor_ID=0x%lX | FLAGS=0x%lX.",
								 core_pic_info->acpi_processor_id, core_pic_info->physical_processor_id, core_pic_info->flags);

	list_foreach(legacy_iopic_info, &madt_info->legacy_iopic_list, list_entry)
		debug_printf_trace("ACPI MADT Legacy I/O PIC is at physical address %pa: Legacy_IOPIC_Length=0x%lX | Cascade_Vector=0x%lX | Cascade_Mapping=0x%lX.",
								 legacy_iopic_info->physbaseaddr, legacy_iopic_info->length, legacy_iopic_info->cascade_vector, legacy_iopic_info->cascade_mapping);

	list_foreach(htpic_info, &madt_info->htpic_list, list_entry)
		debug_printf_trace("ACPI MADT HyperTransport PIC is at physical address %pa: HyperTransport_PIC_Length=0x%lX | HyperTransport_PIC_Cascade_Vector=0x%lX.",
								 htpic_info->physbaseaddr, htpic_info->length, htpic_info->cascade_vector);

	list_foreach(xiopic_info, &madt_info->xiopic_list, list_entry)
		debug_printf_trace("ACPI MADT Extended I/O PIC's Cascade_Vector=0x%lX | Node=0x%lX | Node_Map=0x%lX.",
								 xiopic_info->cascade_vector, xiopic_info->node, xiopic_info->node_map);

	list_foreach(msipic_info, &madt_info->msipic_list, list_entry)
		debug_printf_trace("ACPI MADT HyperTransport PIC is at physical address %pa: MSI_PIC_Start=0x%lX | MSI_PIC_Count=0x%lX.",
								 msipic_info->physbaseaddr, msipic_info->start, msipic_info->count);

	list_foreach(bridgeio_pic_info, &madt_info->bridgeio_pic_list, list_entry)
		debug_printf_trace("ACPI MADT Bridge I/O PIC is at physical address %pa: BridgeIO_PIC_Length=0x%lX | BridgeIO_PIC_Hardware_Id=0x%lX | BridgeIO_PIC_GSI_Base=%lu.",
								 bridgeio_pic_info->physbaseaddr, bridgeio_pic_info->length, bridgeio_pic_info->hwid, bridgeio_pic_info->gsi_base);

	list_foreach(lpc_pic_info, &madt_info->lpc_pic_list, list_entry)
		debug_printf_trace("ACPI MADT LPC PIC is at physical address %pa: LPC_PIC_Length=0x%lX | LPC_PIC_Cascade_Vector=0x%lX.",
								 lpc_pic_info->physbaseaddr, lpc_pic_info->length, lpc_pic_info->cascade_vector);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_ACPI_print_MMCFG_information
 * Description   : Print ACPI PCI Express MMCONFIG (MMCFG) information to the syslog.
 *******************************************************************************************************/

extern void
__subsystem_ACPI_print_MMCFG_information (const __subsystem_ACPI_descriptor_t *const acpi,
														const __subsystem_ACPI_MMCFG_Information_t *const mmcfg_info)
{
	debug_printf_function_trace("acpi=%p,mmcfg_info=%p", acpi, mmcfg_info);

	function_precondition ( acpi != NULL );
	function_precondition ( mmcfg_info != NULL );

	__subsystem_ACPI_MMCFG_Allocation_Information_t* mmcfg_alloc_info = NULL;

	list_foreach(mmcfg_alloc_info, &mmcfg_info->mmcfg_allocation_list, list_entry) {
		debug_printf_trace("ACPI PCI Express MMCONFIG physical base address is at %pa.", mmcfg_alloc_info->mmcfg_base_address);

//		syslog_printf_debug(SYSLOG_PRF_PREFIX(ACPI) "Found Local APIC entry %u: (APIC ID: %.2Xh) ACPI Processor UID: %lXh%s" __CONSOLE_ENDL,
//								  lapic_info->apic_id, lapic_info->apic_id, lapic_info->acpi_processor_uid, lapic_info->is_enabled ? "." : " (DISABLED)");
	}
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
