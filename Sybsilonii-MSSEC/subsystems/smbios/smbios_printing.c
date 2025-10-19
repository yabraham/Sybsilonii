
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios/smbios_printing.c                                     **
 **  Description : Print utility for System Management BIOS (SMBIOS) instrumentation and tables.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The System Management BIOS Reference Specification addresses how motherboard and system ven- **
 **  dors present management information about their products in a standard format by extending   **
 **  the BIOS interface on Intel architecture systems.                                            **
 **  The information is intended to allow generic instrumentation to deliver this data to manage- **
 **  ment applications and eliminates the need for error prone operations such as probing system  **
 **  hardware for presence detection.                                                             **
 **                                                                                               **
 **  The access method defined for the SMBIOS structures is a table-based method. It provides the **
 **  SMBIOS structures as a packed list of data referenced by a table entry point.                **
 **  The table convention allows the SMBIOS structures to be accessed under 32-bit and 64-bit pr- **
 **  otected mode operating systems. This table convention provides a searchable entry-point str- **
 **  ucture (which can be queried on EFI-based systems) that contains a pointer to the packed SM- **
 **  BIOS structures.                                                                             **
 **                                                                                               **
 **  The original SMBIOS 2.1 (32-bit) entry point, described in clause 5.2.1, allows the SMBIOS   **
 **  structure table to reside anywhere in 32-bit physical address space (that is, below 4 GB).   **
 **  The SMBIOS 3.0 (64-bit) entry point, described in clause 5.2.2, allows the SMBIOS structure  **
 **  table to reside anywhere in 64-bit memory.                                                   **
 **  An implementation may provide either the 32-bit entry point or the 64-bit entry point, or b- **
 **  oth. For compatibility with existing SMBIOS parsers, an implementation provideis the 32-bit  **
 **  entry point.                                                                                 **
 **                                                                                               **
 **  (based on the description from the DMTF SMBIOS Reference Specification (DSP0134)             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “Desktop Management Task Force's (DMTF) System Management BIOS (SMBIO- **
 **  -S) Reference Specification (DSP0134) version 3.30” 22 August  2019.                         **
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <subsystems/smbios.h>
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

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                                    _        //
 //  |  SMBIOS Structures formatting and printing utility function implementation (public)  |       //
 //  V                                                                                      V       //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
__subsystem_SMBIOS_print_system_information (const __subsystem_SMBIOS_descriptor_t *const smbios,
															const __subsystem_SMBIOS_System_Information_Collection_t *const sysinfo)
{
	debug_printf_function_trace("smbios=%p,sysinfo=%p", smbios, sysinfo);

	function_precondition ( smbios != NULL );
	function_precondition ( sysinfo != NULL );

#define BIOS_INFO_SUBJECT "BIOS information"
	if (	  sysinfo->bios_information.BIOS_vendor_name_string
		  || sysinfo->bios_information.BIOS_version_string ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET BIOS_INFO_SUBJECT ": ", __prfmt_SMBIOSver);

		if ( sysinfo->bios_information.BIOS_vendor_name_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->bios_information.BIOS_vendor_name_string);

		if ( (sysinfo->bios_information.system_BIOS_major_release != 0 ||
				sysinfo->bios_information.system_BIOS_minor_release != 0) )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "release " __CONSOLE_ANSI_SEQ_UNDERLINE "%u.%u" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->bios_information.system_BIOS_major_release,
				sysinfo->bios_information.system_BIOS_minor_release);

		if ( sysinfo->bios_information.BIOS_version_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "version " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->bios_information.BIOS_version_string);

		if ( sysinfo->bios_information.BIOS_release_date_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "date " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->bios_information.BIOS_release_date_string);

		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

#define SYSTEM_INFO_SUBJECT "System information"
	if ( sysinfo->system_information.manufacturer_name_string || sysinfo->system_information.product_name_string ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET SYSTEM_INFO_SUBJECT ": ", __prfmt_SMBIOSver);

		if ( sysinfo->system_information.product_name_string ) {
			if ( sysinfo->system_information.manufacturer_name_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					sysinfo->system_information.manufacturer_name_string);

			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_information.product_name_string);

			if ( sysinfo->system_information.family_name_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "(%s)" __CONSOLE_ANSI_SEQ_RESET " ",
					sysinfo->system_information.family_name_string);

			if ( sysinfo->system_information.version_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "version " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					sysinfo->system_information.version_string);
		} else if ( sysinfo->system_information.manufacturer_name_string ) {
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Manufactured by "
										__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_information.manufacturer_name_string);
		}

		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

#define SYSTEM_ID_SUBJECT "System identification"
	if (	  sysinfo->system_information.serial_number_string
		  || sysinfo->system_information.SKU_string ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET SYSTEM_ID_SUBJECT ": ", __prfmt_SMBIOSver);
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%s: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s"
				__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ENDL,
			sysinfo->system_information.serial_number_string ? "Serial number" : "SKU",
			sysinfo->system_information.serial_number_string
				? sysinfo->system_information.serial_number_string :
				sysinfo->system_information.SKU_string,
			sysinfo->system_information.serial_number_string
				&& sysinfo->system_information.SKU_string ? " | SKU: " : "",
			sysinfo->system_information.serial_number_string
				&& sysinfo->system_information.SKU_string
				? sysinfo->system_information.SKU_string : "");
	}

	if ( uuid_is_buffer_valid((char *) sysinfo->system_information.UUID, sizeof(sysinfo->system_information.UUID)) ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET SYSTEM_ID_SUBJECT ": UUID: ", __prfmt_SMBIOSver);
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ENDL,
			sysinfo->system_information.UUID_formatted);
	}

#define BASEBOARD_INFO_SUBJECT "Baseboard information"
	if ( sysinfo->baseboard_information.product_name_string ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET BASEBOARD_INFO_SUBJECT ": ", __prfmt_SMBIOSver);
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%s%s" __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s"
								 __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s" __CONSOLE_ANSI_SEQ_UNDERLINE "%s"
								 __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
			sysinfo->baseboard_information.board_type_text_description ?
				sysinfo->baseboard_information.board_type_text_description : "",
			sysinfo->baseboard_information.board_type_text_description ? " " : "",
			sysinfo->baseboard_information.product_name_string,
			sysinfo->baseboard_information.version_string ? " version " : "",
			sysinfo->baseboard_information.version_string ?
				sysinfo->baseboard_information.version_string : "",
			sysinfo->baseboard_information.manufacturer_name_string ? " manufactured by " : "",
			sysinfo->baseboard_information.manufacturer_name_string ?
				sysinfo->baseboard_information.manufacturer_name_string : "");
	}

#define BASEBOARD_ID_SUBJECT "Baseboard identification"
	if ( sysinfo->baseboard_information.serial_number_string ||
		  sysinfo->baseboard_information.asset_tag_string ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET BASEBOARD_ID_SUBJECT ": ", __prfmt_SMBIOSver);
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%s: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s"
								 __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ENDL,
			sysinfo->baseboard_information.serial_number_string ? "Serial number" : "Asset Tag",
			sysinfo->baseboard_information.serial_number_string ?
				sysinfo->baseboard_information.serial_number_string :
				sysinfo->baseboard_information.asset_tag_string,
			sysinfo->baseboard_information.serial_number_string
				&& sysinfo->baseboard_information.asset_tag_string ? " | Asset Tag: " : "",
			sysinfo->baseboard_information.serial_number_string
				&& sysinfo->baseboard_information.asset_tag_string ?
				sysinfo->baseboard_information.asset_tag_string : "");
	}

#define ENCLOSURE_INFO_SUBJECT "System enclosure/chassis"
	if (	 (sysinfo->system_enclosure_information.enclosure_type >= __SMBIOS_BIOS_enclosure_type_Unknown
		  && sysinfo->system_enclosure_information.enclosure_type < __SMBIOS_BIOS_enclosure_nr_types)
		  && (	sysinfo->system_enclosure_information.manufacturer_name_string
				|| sysinfo->system_enclosure_information.version_string
				|| sysinfo->system_enclosure_information.serial_number_string
				|| sysinfo->system_enclosure_information.asset_tag_string
				|| sysinfo->system_enclosure_information.SKU_string) ) {

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET ENCLOSURE_INFO_SUBJECT ": ", __prfmt_SMBIOSver);

		if ( sysinfo->system_enclosure_information.enclosure_type_text_description )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%s ",
				sysinfo->system_enclosure_information.enclosure_type_text_description);

		if ( sysinfo->system_enclosure_information.manufacturer_name_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%canufactured by " __CONSOLE_ANSI_SEQ_UNDERLINE "%s"
										__CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_enclosure_information.enclosure_type_text_description ? 'm' : 'M',
				sysinfo->system_enclosure_information.manufacturer_name_string);

		if ( sysinfo->system_enclosure_information.version_string ) {
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "version %s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_enclosure_information.version_string);
			syslog_printf_normal(__CONSOLE_ENDL SYSLOG_PRF_PREFIX(SMBIOSv) ENCLOSURE_INFO_SUBJECT ": ", __prfmt_SMBIOSver);
		}

		if ( sysinfo->system_enclosure_information.serial_number_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "S/N: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_enclosure_information.serial_number_string);

		if ( sysinfo->system_enclosure_information.asset_tag_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%sAsset Tag: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_enclosure_information.serial_number_string ? "| " : "",
				sysinfo->system_enclosure_information.asset_tag_string);

		if ( sysinfo->system_enclosure_information.SKU_string )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "SKU: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				sysinfo->system_enclosure_information.SKU_string);

		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_SMBIOS_print_memory_information
 * Description   : Print SMBIOS memory subsystem-related information to the syslog.
 *******************************************************************************************************/

extern void
__subsystem_SMBIOS_print_memory_information (const __subsystem_SMBIOS_descriptor_t *const smbios,
															const __subsystem_SMBIOS_Memory_Information_t *const memory_info)
{
	debug_printf_function_trace("smbios=%p,memory_info=%p", smbios, memory_info);

	function_precondition ( smbios != NULL );
	function_precondition ( memory_info != NULL );

	debug_printf_trace("memory_info->physical_memory_array=%p, memory_info->physmem_array_length=%u",
		memory_info->physical_memory_array, memory_info->physmem_array_length);

	if ( memory_info->physical_memory_array == NULL || memory_info->physmem_array_length == 0 )
		return;

#define PHYSMEMORY_ARRAY_SUBJECT "Physical memory array %u"
	for ( unsigned int pmaidx = 0; pmaidx < memory_info->physmem_array_length; ++pmaidx ) {

		/* Physical Memory Array (Type 16) - __subsystem_SMBIOS_TYPE_PHYSMEMORY_ARRAY */
		const __subsystem_SMBIOS_Physical_Memory_Array_t *const physmemarray = memory_info->physical_memory_array[pmaidx];

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET PHYSMEMORY_ARRAY_SUBJECT ": ",
			__prfmt_SMBIOSver, pmaidx);

		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
			physmemarray->function_text_description ?  physmemarray->function_text_description : "System Memory");

		syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%capacity of " __CONSOLE_ANSI_SEQ_UNDERLINE "%'zu bytes"
									__CONSOLE_ANSI_SEQ_RESET " ",
			physmemarray->function_text_description ? 'c' : 'C', physmemarray->maximum_capacity);

		if ( physmemarray->location_text_description )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "on " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				physmemarray->location_text_description);

		if ( physmemarray->error_correction_text_description )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "(Error Correction: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s"
										__CONSOLE_ANSI_SEQ_RESET ") ", physmemarray->error_correction_text_description);

		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

#define MEMORY_ARRAY_MAPPED_ADDR_SUBJECT "Memory array address mapping %u"
		/* Table of Type 19 Memory Array Mapped Addresses associated with this Physical Memory Array */
		for ( unsigned int mamaidx = 0; mamaidx < physmemarray->addr_mapping_table_length; ++mamaidx ) {

			const __subsystem_SMBIOS_Memory_Array_Mapped_Address_t *const mama = physmemarray->memory_addr_mapping_table[mamaidx];

			syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET MEMORY_ARRAY_MAPPED_ADDR_SUBJECT ": ",
				__prfmt_SMBIOSver, mamaidx);

			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Starting at: " __CONSOLE_ANSI_SEQ_UNDERLINE "%'pas"
										__CONSOLE_ANSI_SEQ_RESET " ", mama->starting_address);
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Ending at: " __CONSOLE_ANSI_SEQ_UNDERLINE "%'pas"
										__CONSOLE_ANSI_SEQ_RESET " ", mama->ending_address);
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Partition width: " __CONSOLE_ANSI_SEQ_UNDERLINE "%zu"
										__CONSOLE_ANSI_SEQ_RESET " ", mama->partition_width);

			syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		}

#define MEMORY_DEVICE_SUBJECT "Memory device %u/%u"
		for ( unsigned int mdidx = 0, valid_mdidx = 0; mdidx < physmemarray->memdevices_table_length; ++mdidx ) {

			/* Memory Device (Type 17) - __subsystem_SMBIOS_TYPE_MEMORY_DEVICE */
			const __subsystem_SMBIOS_Memory_Device_t *const memdev = physmemarray->memory_devices_table[mdidx];

			if ( memdev->size == 0 )
				continue;

			syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET MEMORY_DEVICE_SUBJECT ": ",
				__prfmt_SMBIOSver, pmaidx, valid_mdidx);

			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
				memdev->memory_type_description ? memdev->memory_type_description : "RAM");

			if ( memdev->memory_technology_description )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					memdev->memory_technology_description);

			if ( memdev->form_factor_description )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					memdev->form_factor_description);

			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%'zHu" __CONSOLE_ANSI_SEQ_RESET " ", memdev->size);

			if ( memdev->configured_memory_speed ) {
				if ( memdev->maximum_speed && memdev->maximum_speed != memdev->configured_memory_speed )
					syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%'lu/%'luMHz" __CONSOLE_ANSI_SEQ_RESET " ",
												memdev->configured_memory_speed, memdev->maximum_speed);
				else
					syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%'luMHz" __CONSOLE_ANSI_SEQ_RESET " ", memdev->configured_memory_speed);
			} else if ( memdev->maximum_speed )
					syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%'luMHz" __CONSOLE_ANSI_SEQ_RESET " ", memdev->maximum_speed);

			if ( memdev->manufacturer_name_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "%canufactured by " __CONSOLE_ANSI_SEQ_UNDERLINE "%s"
											 __CONSOLE_ANSI_SEQ_RESET "%s ",
					memdev->memory_type_description || memdev->memory_technology_description || memdev->form_factor_description
					? 'm' : 'M', memdev->manufacturer_name_string, memdev->serial_number_string ? "," : "");

#if 0
			if ( memdev->bank_locator_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Bank: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					memdev->bank_locator_string );

			if ( memdev->device_locator_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Device: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					memdev->device_locator_string);
#endif

			if ( memdev->serial_number_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "S/N: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s ",
					memdev->serial_number_string, memdev->part_number_string ? "," : "");

			if ( memdev->part_number_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "P/N: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s ",
					memdev->part_number_string, memdev->asset_tag_string ? "," : "");

			if ( memdev->asset_tag_string )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "A/T: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
					memdev->asset_tag_string);

			syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

			valid_mdidx++;
		}
	}

#if 0
	/* Table of Type 19 Memory Array Mapped Addresses associated with this Physical Memory Array */
	__subsystem_SMBIOS_Memory_Array_Mapped_Address_t	**	memory_addr_mapping_table;
	/* # of devices pointed to by @memory_addr_mapping_table */
	unsigned int														addr_mapping_table_length;
#endif
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_SMBIOS_print_processor_information
 * Description   : Print SMBIOS processor-related information to the syslog.
 *******************************************************************************************************/

extern void
__subsystem_SMBIOS_print_processor_information (const __subsystem_SMBIOS_descriptor_t *const smbios,
																const __subsystem_SMBIOS_Processor_Information_t *const processor_info)
{
	debug_printf_function_trace("smbios=%p,processor_info=%p", smbios, processor_info);

	function_precondition ( smbios != NULL );
	function_precondition ( processor_info != NULL );

	/* Print processor overall description. */
#define PROCESSOR_VERSION_SUBJECT "Processor description"
	if ( processor_info->version_string != NULL ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_VERSION_SUBJECT ": ", __prfmt_SMBIOSver);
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

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_INFO_SUBJECT ": ", __prfmt_SMBIOSver);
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

		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_ID_SUBJECT ": ", __prfmt_SMBIOSver);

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
	if ( __sys_logger->log_level >= SYSLOG_LEVEL_VERBOSE ) {

		unsigned long long processor_characteristics = processor_info->processor_characteristics;

#define ALL_CHARACTERISTICS_MASK													\
	(__SMBIOS_processor_characteristic_64bit_Capable 				|		\
	__SMBIOS_processor_characteristic_128bit_Capable				|		\
	__SMBIOS_processor_characteristic_Multicore						|		\
	__SMBIOS_processor_characteristic_Hardware_Thread				|		\
	__SMBIOS_processor_characteristic_Execute_Protection			|		\
	__SMBIOS_processor_characteristic_Enhanced_Virtualization	|		\
	__SMBIOS_processor_characteristic_Power_Perf_Control)

		if (processor_characteristics & ALL_CHARACTERISTICS_MASK) {
			syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET PROCESSOR_CHARACTERISTICS_SUBJECT ":", __prfmt_SMBIOSver);

#undef ALL_CHARACTERISTICS_MASK

			if ( processor_characteristics & __SMBIOS_processor_characteristic_64bit_Capable ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[64bit]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_64bit_Capable;
			}

			if ( processor_characteristics & __SMBIOS_processor_characteristic_128bit_Capable ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[128bit]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_128bit_Capable;
			}

			if ( processor_characteristics & __SMBIOS_processor_characteristic_Multicore ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " "__CONSOLE_ANSI_SEQ_UNDERLINE "[Multicore]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_Multicore;
			}

			if ( processor_characteristics & __SMBIOS_processor_characteristic_Hardware_Thread ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[SMT]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_Hardware_Thread;
			}

			if ( processor_characteristics & __SMBIOS_processor_characteristic_Execute_Protection ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " "__CONSOLE_ANSI_SEQ_UNDERLINE "[NX/XD]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_Execute_Protection;
			}

			if ( processor_characteristics & __SMBIOS_processor_characteristic_Enhanced_Virtualization ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[Enhanced Virtualization]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_Enhanced_Virtualization;
			}

			if ( processor_characteristics & __SMBIOS_processor_characteristic_Power_Perf_Control ) {
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_UNDERLINE "[Power/Performance Control]" __CONSOLE_ANSI_SEQ_RESET);
				processor_characteristics &= ~__SMBIOS_processor_characteristic_Power_Perf_Control;
			}

			if ( processor_characteristics )
				syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET " Could not be detected (unrecognized)");

			syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		}
	}
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_SMBIOS_print_cache_hierarchy_information
 * Description   : Print SMBIOS cache hierarchy (L1, L2, etc.) information to the syslog.
 *******************************************************************************************************/

extern void
__subsystem_SMBIOS_print_cache_hierarchy_information (const __subsystem_SMBIOS_descriptor_t *const smbios,
																		const __subsystem_SMBIOS_Processor_Information_t *const processor_info)
{
	debug_printf_function_trace("smbios=%p,processor_info=%p", smbios, processor_info);

	function_precondition ( smbios != NULL );
	function_precondition ( processor_info != NULL );

	/* Print processor L1 cache information */
#define CACHE_L1_INFORMATION_SUBJECT "L1 cache specifications"
	if ( processor_info->l1_cache_specifications.socket_designation ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET CACHE_L1_INFORMATION_SUBJECT ": ", __prfmt_SMBIOSver);
		__subsystem_SMBIOS_print_cache_information(smbios, &processor_info->l1_cache_specifications);
	}

	/* Print processor L2 cache information */
#define CACHE_L2_INFORMATION_SUBJECT "L2 cache specifications"
	if ( processor_info->l2_cache_specifications.socket_designation ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET CACHE_L2_INFORMATION_SUBJECT ": ", __prfmt_SMBIOSver);
		__subsystem_SMBIOS_print_cache_information(smbios, &processor_info->l2_cache_specifications);
	}

	/* Print processor L3 cache information */
#define CACHE_L3_INFORMATION_SUBJECT "L3 cache specifications"
	if ( processor_info->l3_cache_specifications.socket_designation ) {
		syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOSv) __CONSOLE_ANSI_SEQ_RESET CACHE_L3_INFORMATION_SUBJECT ": ", __prfmt_SMBIOSver);
		__subsystem_SMBIOS_print_cache_information(smbios, &processor_info->l3_cache_specifications);
	}
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_SMBIOS_print_cache_information
 * Description   : Print SMBIOS cache information.
 *******************************************************************************************************/

extern void
__subsystem_SMBIOS_print_cache_information (const __subsystem_SMBIOS_descriptor_t *const smbios,
														  const __subsystem_SMBIOS_Cache_Information_t *const cache_info)
{
	debug_printf_function_trace("smbios=%p,cache_info=%p", smbios, cache_info);

	function_precondition ( smbios != NULL );
	function_precondition ( cache_info != NULL );

	syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ", cache_info->socket_designation);

	const char* cache_type = NULL;

	switch ( cache_info->system_cache_type ) {

	case __SMBIOS_system_cache_type_Instruction:	cache_type = "Instruction"; break;
	case __SMBIOS_system_cache_type_Data:			cache_type = "Data"; break;
	case __SMBIOS_system_cache_type_Unified:		cache_type = "Unified"; break;

	case __SMBIOS_system_cache_type_Other:
	case __SMBIOS_system_cache_type_Unknown:
		break;

	case __SMBIOS_system_cache_type_Invalid:
	default:
		break;

	} /* switch */

	if ( cache_type )
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ", cache_type);

	if ( cache_info->installed_cache_size ) {
		unsigned long iscaled = ((cache_info->installed_cache_size & (1U << 15)) ? 1 : 64) * Size_1KB;
		if ( cache_info->cache_maximum_size ) {
			unsigned long mscaled = ((cache_info->cache_maximum_size & (1U << 15)) ? 1 : 64) * Size_1KB;
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%'zHu / %'zHu",
				cache_info->installed_cache_size * iscaled, cache_info->cache_maximum_size * mscaled);
		} else {
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%'zHu",
				cache_info->installed_cache_size * iscaled);
		}
		syslog_puts_normal(__CONSOLE_ANSI_SEQ_RESET " ");
	}

	const char* associativity = NULL;

	switch ( cache_info->cache_associativity ) {

	case __SMBIOS_cache_associativity_Direct_Mapped:			associativity = "Directly-mapped"; break;
	case __SMBIOS_cache_associativity_2way_Set_Associative:	associativity = "2-way"; break;
	case __SMBIOS_cache_associativity_4way_Set_Associaitive:	associativity = "4-way"; break;
	case __SMBIOS_cache_associativity_Fully_Associaitive:		associativity = "Fully"; break;
	case __SMBIOS_cache_associativity_8way_Associaitive:		associativity = "8-way"; break;
	case __SMBIOS_cache_associativity_12way_Associaitive:		associativity = "12-way"; break;
	case __SMBIOS_cache_associativity_16way_Associaitive:		associativity = "16-way"; break;
	case __SMBIOS_cache_associativity_20way_Associaitive:		associativity = "20-way"; break;
	case __SMBIOS_cache_associativity_24way_Associaitive:		associativity = "24-way"; break;
	case __SMBIOS_cache_associativity_32way_Associaitive:		associativity = "32-way"; break;
	case __SMBIOS_cache_associativity_48way_Associaitive:		associativity = "48-way"; break;
	case __SMBIOS_cache_associativity_64way_Associaitive:		associativity = "64-way"; break;

	case __SMBIOS_cache_associativity_Other:
	case __SMBIOS_cache_associativity_Unknown:
		break;

	case __SMBIOS_cache_associativity_Invalid:
	default:
		break;

	} /* switch */

	if ( associativity )
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ", associativity);

	syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ",
			(cache_info->cache_configuration & __SMBIOS_cache_config_Writeback) ? "Writeback" :
				(cache_info->cache_configuration & __SMBIOS_cache_config_Varies) ? "Varies" : "Write-Thru");

	const char* sram_type = NULL;

	switch ( cache_info->current_SRAM_type ) {

	case __SMBIOS_cache_type_Nonburst:			sram_type = "Nonburst"; break;
	case __SMBIOS_cache_type_Burst:				sram_type = "Burst"; break;
	case __SMBIOS_cache_type_Pipeline_Burst:	sram_type = "Pipeline-burst"; break;
	case __SMBIOS_cache_type_Synchornous:		sram_type = "Synchronous"; break;
	case __SMBIOS_cache_type_Asynchronous:		sram_type = "Asynchronous"; break;

	case __SMBIOS_cache_type_Other:
	case __SMBIOS_cache_type_Unknown:
		break;

	case __SMBIOS_cache_type_Invalid:
	default:
		break;

	} /* switch */

	if ( sram_type )
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " ", sram_type);

	const char* error_correction_detection = NULL;

	switch ( cache_info->error_correction_type ) {

	case __SMBIOS_error_correction_type_Parity:			error_correction_detection = "Parity"; break;
	case __SMBIOS_error_correction_type_Singlebit_ECC:	error_correction_detection = "Single-bit ECC"; break;
	case __SMBIOS_error_correction_type_Multibit_ECC:	error_correction_detection = "Multi-bit ECC"; break;
	case __SMBIOS_error_correction_type_None:				error_correction_detection = "None"; break;

	case __SMBIOS_error_correction_type_Other:
	case __SMBIOS_error_correction_type_Unknown:
		break;

	case __SMBIOS_error_correction_type_Invalid:
	default:
		break;

	} /* switch */

	if ( error_correction_detection )
		syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s",
			error_correction_detection, cache_info->cache_speed ? ", " : " ");

	if ( cache_info->cache_speed )
			syslog_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Speed: " __CONSOLE_ANSI_SEQ_UNDERLINE "%lluns" __CONSOLE_ANSI_SEQ_RESET " ",
				cache_info->cache_speed);

	syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "%s%s%s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
			(cache_info->cache_configuration & __SMBIOS_cache_config_Socketed) ? "Socketed" : "",
			(cache_info->cache_configuration & __SMBIOS_cache_config_Location_External) ? "External " : "Internal",
			(cache_info->cache_configuration & __SMBIOS_cache_config_Enabled) ? " (Enabled)" : "");
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsystem_SMBIOS_print_out_of_band_information
 * Description   : Print SMBIOS Out-of-Band information.
 *******************************************************************************************************/

extern void
__subsystem_SMBIOS_print_out_of_band_information (const __subsystem_SMBIOS_descriptor_t *const smbios,
																  const __subsystem_SMBIOS_Out_of_Band_Remote_Access_t *const oob_info)
{
	debug_printf_function_trace("smbios=%p,oob_info=%p", smbios, oob_info);

	function_precondition ( smbios != NULL );
	function_precondition ( oob_info != NULL );

	syslog_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "Out-of-band Remote Access by %s: Inbound connection is %s, outbound connection is %s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
		oob_info->manufacturer_name_string, (oob_info->connections & 1) ? "ENABLED" : "DISABLED", (oob_info->connections & 2) ? "ENABLED" : "DISABLED");

}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
