
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_parsing.c                                             **
 **  Description : Parsing of System Management BIOS (SMBIOS) instrumentation and tables.         **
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
#include <debugging.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Helper functions prototypes (private)  |                                                    //
 //  V                                         V                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static const char* search_Structure_strings_table
	(const __subsystem_SMBIOS_descriptor_t* smbios, const char* strings_table, unsigned int string_index,
	 unsigned int* out_string_length);

#define ENABLE_SMBIOS_STRING_FILTERING
static inline const char* filter_and_strdup (const char* smbios_string);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _                                //
 //  |  SMBIOS structures parsing functions implementation (public) |                               //
 //  V                                                              V                               //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __smbios_parse_BIOS_Information_Structure
 * Description   : Parse the SMBIOS BIOS Information (type 0) Structure @smbios_info into @bios_info.
 ***********************************************************************************************************/

extern status_t
__smbios_parse_BIOS_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
														 const __subsystem_SMBIOS_Structure_BIOS_Information_t *const smbios_info,
														 __subsystem_SMBIOS_BIOS_Information_t *const bios_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,bios_info=%p", smbios, smbios_info, bios_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( bios_info != NULL );

	function_precondition ( sizeof(bios_info->BIOS_characteristics) >= member_sizeof(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_characteristics) );
	function_precondition ( sizeof(bios_info->BIOS_characteristics_ext) >= member_sizeof(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_characteristics_ext) );

	debug_printf_trace("smbios_info->BIOS_vendor_string_index=%u.", smbios_info->BIOS_vendor_string_index);
	debug_printf_trace("smbios_info->BIOS_version_string=%u.", smbios_info->BIOS_version_string_index);
	debug_printf_trace("smbios_info->BIOS_release_date_string_index=%u.", smbios_info->BIOS_release_date_string_index);
	debug_printf_trace("smbios_info->system_BIOS_major_release=%u.", smbios_info->system_BIOS_major_release);
	debug_printf_trace("smbios_info->system_BIOS_minor_release=%u.", smbios_info->system_BIOS_minor_release);

	define_function_error(__SMBIOS_status_X_BIOS_Version_String_Not_Found, "BIOS version string could not be found");
	define_function_error(__SMBIOS_status_X_BIOS_Vendor_String_Not_Found, "BIOS vendor string could not be found");
	define_function_error(__SMBIOS_status_X_BIOS_Release_Date_String_Not_Found, "BIOS release date string could not be found");

	memset(bios_info, 0, sizeof(*bios_info));

	bios_info->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);
	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the BIOS Information Structure"

	if ( smbios_version >= 0x0200 ) {	/* Version 2.0+ */

		/* Search for and replicate the BIOS Vendor String (MANDATORY FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->BIOS_vendor_string_index, &str_len);
		if ( str && str[0] != '\0' ) bios_info->BIOS_vendor_name_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_BIOS_Vendor_String_Not_Found))));

		/* Search for and replicate the BIOS Version String (MANDATORY FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->BIOS_version_string_index, &str_len);
		if ( str && str[0] != '\0' ) bios_info->BIOS_version_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_BIOS_Version_String_Not_Found))));

		/* Search for and replicate the BIOS Release Date String (MANDATORY FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->BIOS_release_date_string_index, &str_len);
		if ( str && str[0] != '\0' ) bios_info->BIOS_release_date_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_BIOS_Release_Date_String_Not_Found))));

		bios_info->BIOS_starting_address_segment	= smbios_info->BIOS_starting_address_segment;
		bios_info->BIOS_ROM_size						= smbios_info->BIOS_ROM_size;

		memcpy(bios_info->BIOS_characteristics, smbios_info->BIOS_characteristics, sizeof(smbios_info->BIOS_characteristics));

		if ( smbios_version >= 0x0204 ) {	/* Version 2.4+ */

			bios_info->system_BIOS_major_release	= smbios_info->system_BIOS_major_release;
			bios_info->system_BIOS_minor_release	= smbios_info->system_BIOS_minor_release;

			bios_info->embedded_ctrlr_fw_major_release	= smbios_info->embedded_ctrlr_fw_major_release;
			bios_info->embedded_ctrlr_fw_minor_release	= smbios_info->embedded_ctrlr_fw_minor_release;

			memcpy(bios_info->BIOS_characteristics_ext, smbios_info->BIOS_characteristics_ext,
					 sizeof(smbios_info->BIOS_characteristics_ext));

			if ( smbios_version >= 0x0301 )	/* Version 3.1+ */
				bios_info->extended_BIOS_ROM_size = smbios_info->extended_BIOS_ROM_size;

		} /* Version 2.4+ */
	} /* Version 2.0+ */

#undef STRUCTURE_REFER

	debug_printf_trace("bios_info->BIOS_vendor_name=‘%s’.", bios_info->BIOS_vendor_name_string);
	debug_printf_trace("bios_info->BIOS_version=‘%s’.", bios_info->BIOS_version_string);
	debug_printf_trace("bios_info->BIOS_release_date=‘%s’.", bios_info->BIOS_release_date_string);
	debug_printf_trace("bios_info->system_BIOS_major_release=%u.", bios_info->system_BIOS_major_release);
	debug_printf_trace("bios_info->system_BIOS_minor_release=%u.", bios_info->system_BIOS_minor_release);

	return SUCCESS;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __smbios_parse_System_Information_Structure
 * Description   : Parse the SMBIOS System Information (type 1) Structure @smbios_info into @system_info.
 ***********************************************************************************************************/

extern status_t
__smbios_parse_System_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
															const __subsystem_SMBIOS_Structure_System_Information_t *const smbios_info,
															__subsystem_SMBIOS_System_Information_t *const sysinfo)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,sysinfo=%p", smbios, smbios_info, sysinfo);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( sysinfo != NULL );

	function_precondition ( sizeof(sysinfo->UUID) >= member_sizeof(__subsystem_SMBIOS_Structure_System_Information_t, UUID) );

	debug_printf_trace("smbios_info->manufacturer_string_index=%u.", smbios_info->manufacturer_string_index);
	debug_printf_trace("smbios_info->product_name_string_index=%u.", smbios_info->product_name_string_index);
	debug_printf_trace("smbios_info->family_name_string_index=%u.", smbios_info->family_name_string_index);
	debug_printf_trace("smbios_info->version_string_index=%u.", smbios_info->version_string_index);
	debug_printf_trace("smbios_info->serial_number_string_index=%u.", smbios_info->serial_number_string_index);
	debug_printf_trace("smbios_info->wakeup_type=%d.", smbios_info->wakeup_type);
	debug_printf_trace("smbios_info->SKU_string_index=%u.", smbios_info->SKU_string_index);

	define_function_error(__SMBIOS_status_X_System_Manufacturer_String_Not_Found, "Manufacturer string could not be found");
	define_function_error(__SMBIOS_status_X_System_Product_Name_String_Not_Found, "Product name string could not be found");
	define_function_error(__SMBIOS_status_X_System_Family_Name_String_Not_Found, "Family name string could not be found");
	define_function_error(__SMBIOS_status_X_System_Version_String_Not_Found, "Version string could not be found");
	define_function_error(__SMBIOS_status_X_System_Serial_Number_String_Not_Found, "Serial number string could not be found");
	define_function_error(__SMBIOS_status_X_System_SKU_String_Not_Found, "SKU string could not be found");
	define_function_error(__SMBIOS_status_X_System_Invalid_Wakeup_Type, "Power up cause could not be identified");

	memset(sysinfo, 0, sizeof(*sysinfo));

	sysinfo->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);
	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the System Information Structure"

	if ( smbios_version >= 0x0200 ) {	/* Version 2.0+ */

		/* Search for and replicate the System Manufacturer String (MANDATORY FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->manufacturer_string_index, &str_len);
		if ( str && str[0] != '\0' ) sysinfo->manufacturer_name_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_System_Manufacturer_String_Not_Found))));

		/* Search for and replicate the System Product Name String (MANDATORY FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->product_name_string_index, &str_len);
		if ( str && str[0] != '\0' ) sysinfo->product_name_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s" STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_System_Product_Name_String_Not_Found))));

		/* Search for and replicate the System Version String (OPTIONAL FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->version_string_index, &str_len);
		if ( str && str[0] != '\0' ) sysinfo->version_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_System_Version_String_Not_Found))));

		/* Search for and replicate the System Serial Number String (OPTIONAL FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->serial_number_string_index, &str_len);
		if ( str && str[0] != '\0' ) sysinfo->serial_number_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_System_Serial_Number_String_Not_Found))));

		if ( smbios_version >= 0x0201 ) {	/* Version 2.1+ */

			memcpy(sysinfo->UUID, smbios_info->UUID, sizeof(smbios_info->UUID));

			snprintf(sysinfo->UUID_formatted, sizeof(sysinfo->UUID_formatted), __SMBIOS_UUID_STRING_FMT,
				sysinfo->UUID[ 3], sysinfo->UUID[ 2], sysinfo->UUID[ 1], sysinfo->UUID[ 0],
				sysinfo->UUID[ 5], sysinfo->UUID[ 4], sysinfo->UUID[ 7], sysinfo->UUID[ 6],
				sysinfo->UUID[ 8], sysinfo->UUID[ 9], sysinfo->UUID[10], sysinfo->UUID[11],
				sysinfo->UUID[12], sysinfo->UUID[13], sysinfo->UUID[14], sysinfo->UUID[15]);

			sysinfo->wakeup_type = smbios_info->wakeup_type;

			const char* text_description = NULL;

			switch ( sysinfo->wakeup_type ) {

			case __SMBIOS_BIOS_system_wakeup_type_APM_Timer:			text_description = "APM Timer"; break;
			case __SMBIOS_BIOS_system_wakeup_type_Modem_Ring:			text_description = "Modem Ring"; break;
			case __SMBIOS_BIOS_system_wakeup_type_LAN_Remote:			text_description = "Network (LAN)"; break;
			case __SMBIOS_BIOS_system_wakeup_type_Power_Switch:		text_description = "Power Switch"; break;
			case __SMBIOS_BIOS_system_wakeup_type_PCI_PME:				text_description = "PCI PME#"; break;
			case __SMBIOS_BIOS_system_wakeup_type_AC_PWR_Restored:	text_description = "AC Power Restored"; break;

			case __SMBIOS_BIOS_system_wakeup_type_Other:
			case __SMBIOS_BIOS_system_wakeup_type_Unknown:
				break;

			case __SMBIOS_BIOS_system_wakeup_type_Invalid:
			default:
				syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_System_Invalid_Wakeup_Type))));
				break;

			} /* switch */

			sysinfo->wakeup_type_text_description = text_description;

			if ( smbios_version >= 0x0204 ) {	/* Version 2.4+ */

				/* Search for and replicate the System SKU String (OPTIONAL FIELD) */
				str = search_Structure_strings_table(smbios, strings_table, smbios_info->SKU_string_index, &str_len);
				if ( str && str[0] != '\0' ) sysinfo->SKU_string = filter_and_strdup(str);
				else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
							_status_description(function_error_reference(__SMBIOS_status_X_System_SKU_String_Not_Found))));

				/* Search for and replicate the System Family Name String (OPTIONAL FIELD) */
				str = search_Structure_strings_table(smbios, strings_table, smbios_info->family_name_string_index, &str_len);
				if ( str && str[0] != '\0' ) sysinfo->family_name_string = filter_and_strdup(str);
				else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
							_status_description(function_error_reference(__SMBIOS_status_X_System_Family_Name_String_Not_Found))));

			} /* Version 2.4+ */
		} /* Version 2.1+ */
	} /* Version 2.0+ */

#undef STRUCTURE_REFER

	debug_printf_trace("sysinfo->manufacturer_name_string=‘%s’.", sysinfo->manufacturer_name_string);
	debug_printf_trace("sysinfo->product_name_string=‘%s’.", sysinfo->product_name_string);
	debug_printf_trace("sysinfo->family_name_string=‘%s’.", sysinfo->family_name_string);
	debug_printf_trace("sysinfo->version_string=‘%s’.", sysinfo->version_string);
	debug_printf_trace("sysinfo->serial_number_string=‘%s’.", sysinfo->serial_number_string);
	debug_printf_trace("sysinfo->UUID_formatted=‘%s’.", sysinfo->UUID_formatted);
	debug_printf_trace("sysinfo->wakeup_type=%d.", sysinfo->wakeup_type);
	debug_printf_trace("sysinfo->wakeup_type_text_description=‘%s’.", sysinfo->wakeup_type_text_description);
	debug_printf_trace("sysinfo->SKU_string=‘%s’.", sysinfo->SKU_string);

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_parse_Baseboard_Information_Structure
 * Description   : Parse the SMBIOS Baseboard Information (type 2) Structure @smbios_info into @baseboard_info.
 ***************************************************************************************************************/

extern status_t
__smbios_parse_Baseboard_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
																const __subsystem_SMBIOS_Structure_Baseboard_Information_t *const smbios_info,
																__subsystem_SMBIOS_Baseboard_Information_t *const baseboard_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,baseboard_info=%p", smbios, smbios_info, baseboard_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( baseboard_info != NULL );

	debug_printf_trace("smbios_info->manufacturer_string_index=%u.", smbios_info->manufacturer_string_index);
	debug_printf_trace("smbios_info->product_name_string_index=%u.", smbios_info->product_name_string_index);
	debug_printf_trace("smbios_info->version_string_index=%u.", smbios_info->version_string_index);
	debug_printf_trace("smbios_info->serial_number_string_index=%u.", smbios_info->serial_number_string_index);
	debug_printf_trace("smbios_info->asset_tag_string_index=%u.", smbios_info->asset_tag_string_index);
	debug_printf_trace("smbios_info->chassis_location_string_index=%u.", smbios_info->chassis_location_string_index);
	debug_printf_trace("smbios_info->board_type=%Xh.", smbios_info->board_type);

	define_function_error(__SMBIOS_status_X_Baseboard_Manufacturer_String_Not_Found, "Manufacturer string could not be found");
	define_function_error(__SMBIOS_status_X_Baseboard_Product_Name_String_Not_Found, "Product name string could not be found");
	define_function_error(__SMBIOS_status_X_Baseboard_Version_String_Not_Found, "Version string could not be found");
	define_function_error(__SMBIOS_status_X_Baseboard_Serial_Number_String_Not_Found, "Serial number string could not be found");
	define_function_error(__SMBIOS_status_X_Baseboard_Asset_Tag_String_Not_Found, "Asset tag string could not be found");
	define_function_error(__SMBIOS_status_X_Baseboard_Chassis_Location_String_Not_Found, "Chassis location string could not be found");
	define_function_error(__SMBIOS_status_X_Baseboard_Invalid_Baseboard_Type, "Baseboard type could not be identified (unrecognized)");

	memset(baseboard_info, 0, sizeof(*baseboard_info));

	baseboard_info->structure = smbios_info;

	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the Baseboard Structure"

	/* Search for and replicate the Baseboard Manufacturer String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->manufacturer_string_index, &str_len);
	if ( str && str[0] != '\0' ) baseboard_info->manufacturer_name_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Manufacturer_String_Not_Found))));

	/* Search for and replicate the Baseboard Product Name String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->product_name_string_index, &str_len);
	if ( str && str[0] != '\0' ) baseboard_info->product_name_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s" STRUCTURE_REFER ".", SMBIOS,
			_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Product_Name_String_Not_Found))));

	/* Search for and replicate the Baseboard Version String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->version_string_index, &str_len);
	if ( str && str[0] != '\0' ) baseboard_info->version_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Version_String_Not_Found))));

	/* Search for and replicate the Baseboard Serial Number String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->serial_number_string_index, &str_len);
	if ( str && str[0] != '\0' ) baseboard_info->serial_number_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Serial_Number_String_Not_Found))));

	/* Search for and replicate the Baseboard Asset Tag String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->asset_tag_string_index, &str_len);
	if ( str && str[0] != '\0' ) baseboard_info->asset_tag_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Asset_Tag_String_Not_Found))));

	/* Search for and replicate the Chassis Location String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->chassis_location_string_index, &str_len);
	if ( str && str[0] != '\0' ) baseboard_info->chassis_location_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Chassis_Location_String_Not_Found))));

	baseboard_info->feature_flags = smbios_info->feature_flags;
	baseboard_info->board_type = smbios_info->board_type;

	const char* text_description = NULL;

	switch ( baseboard_info->board_type ) {

	case __SMBIOS_BIOS_baseboard_type_Server_Blade:					text_description = "Server Blade"; break;
	case __SMBIOS_BIOS_baseboard_type_Connectivity_Switch:		text_description = "Connectivity Switch"; break;
	case __SMBIOS_BIOS_baseboard_type_System_Management_Module:	text_description = "System Management Module"; break;
	case __SMBIOS_BIOS_baseboard_type_Processor_Module:			text_description = "Processor Module"; break;
	case __SMBIOS_BIOS_baseboard_type_IO_Module:						text_description = "IO Module"; break;
	case __SMBIOS_BIOS_baseboard_type_Memory_Module:				text_description = "Memory Module"; break;
	case __SMBIOS_BIOS_baseboard_type_Daughter_Board:				text_description = "Daughter Board"; break;
	case __SMBIOS_BIOS_baseboard_type_Motherboard:					text_description = "Motherboard"; break;
	case __SMBIOS_BIOS_baseboard_type_ProcessorMemory_Module:	text_description = "Processor's Memory Module"; break;
	case __SMBIOS_BIOS_baseboard_type_ProcessorIO_Module:			text_description = "Processor's IO Module"; break;
	case __SMBIOS_BIOS_baseboard_type_Interconnect_Board:			text_description = "Interconnect Board"; break;

	case __SMBIOS_BIOS_baseboard_type_Other:
	case __SMBIOS_BIOS_baseboard_type_Unknown:
		break;

	case __SMBIOS_BIOS_baseboard_type_Invalid:
	default:
		syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
			_status_description(function_error_reference(__SMBIOS_status_X_Baseboard_Invalid_Baseboard_Type))));
		break;

	} /* switch */

#undef STRUCTURE_REFER

	baseboard_info->board_type_text_description = text_description;

	debug_printf_trace("baseboard_info->manufacturer_name_string=‘%s’.", baseboard_info->manufacturer_name_string);
	debug_printf_trace("baseboard_info->product_name_string=‘%s’.", baseboard_info->product_name_string);
	debug_printf_trace("baseboard_info->version_string=‘%s’.", baseboard_info->version_string);
	debug_printf_trace("baseboard_info->serial_number_string=‘%s’.", baseboard_info->serial_number_string);
	debug_printf_trace("baseboard_info->asset_tag_string=‘%s’.", baseboard_info->asset_tag_string);
	debug_printf_trace("baseboard_info->chassis_location_string=‘%s’.", baseboard_info->chassis_location_string);
	debug_printf_trace("baseboard_info->board_type=%Xh.", baseboard_info->board_type);
	debug_printf_trace("baseboard_info->board_type_text_description=‘%s’.", baseboard_info->board_type_text_description);

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_parse_System_Enclosure_Structure
 * Description   : Parse the SMBIOS System Enclosure (type 3) Structure @smbios_info into @enclosure_info.
 ***************************************************************************************************************/

extern status_t
__smbios_parse_System_Enclosure_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
														 const __subsystem_SMBIOS_Structure_System_Enclosure_Information_t *const smbios_info,
														 __subsystem_SMBIOS_System_Enclosure_Information_t *const enclosure_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,enclosure_info=%p", smbios, smbios_info, enclosure_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( enclosure_info != NULL );

	function_precondition ( sizeof(enclosure_info->OEM_defined_information) >= member_sizeof(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, OEM_defined_information) );

	debug_printf_trace("smbios_info->manufacturer_string_index=%u.", smbios_info->manufacturer_string_index);
	debug_printf_trace("smbios_info->version_string_index=%u.", smbios_info->version_string_index);
	debug_printf_trace("smbios_info->serial_number_string_index=%u.", smbios_info->serial_number_string_index);
	debug_printf_trace("smbios_info->asset_tag_string_index=%u.", smbios_info->asset_tag_string_index);
	debug_printf_trace("smbios_info->SKU_string_index=%u.", smbios_info->SKU_string_index);
	debug_printf_trace("smbios_info->enclosure_type=%Xh.", smbios_info->enclosure_type);
	debug_printf_trace("smbios_info->bootup_state=%Xh.", smbios_info->bootup_state);
	debug_printf_trace("smbios_info->power_supply_state=%Xh.", smbios_info->power_supply_state);
	debug_printf_trace("smbios_info->thermal_state=%Xh.", smbios_info->thermal_state);
	debug_printf_trace("smbios_info->security_status=%Xh.", smbios_info->security_status);

	define_function_error(__SMBIOS_status_X_Enclosure_Manufacturer_String_Not_Found, "Manufacturer string could not be found");
	define_function_error(__SMBIOS_status_X_Enclosure_Version_String_Not_Found, "Version string could not be found");
	define_function_error(__SMBIOS_status_X_Enclosure_Serial_Number_String_Not_Found, "Serial number string could not be found");
	define_function_error(__SMBIOS_status_X_Enclosure_Asset_Tag_String_Not_Found, "Asset tag string could not be found");
	define_function_error(__SMBIOS_status_X_Enclosure_SKU_String_Not_Found, "SKU string could not be found");
	define_function_error(__SMBIOS_status_X_Enclosure_Invalid_Enclosure_Type, "Enclosure type could not be identified (unrecognized)");

	memset(enclosure_info, 0, sizeof(*enclosure_info));

	enclosure_info->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);
	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the Enclosure/Chassis Information Structure"

	if ( smbios_version >= 0x0200 ) {	/* Version 2.0+ */

		/* Search for and replicate the Enclosure/chassis Manufacturer String (MANDATORY FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->manufacturer_string_index, &str_len);
		if ( str && str[0] != '\0' ) enclosure_info->manufacturer_name_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Enclosure_Manufacturer_String_Not_Found))));

		/* Search for and replicate the Enclosure/chassis Version String (OPTIONAL FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->version_string_index, &str_len);
		if ( str && str[0] != '\0' ) enclosure_info->version_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Enclosure_Version_String_Not_Found))));

		/* Search for and replicate the Enclosure/chassis Serial Number String (OPTIONAL FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->serial_number_string_index, &str_len);
		if ( str && str[0] != '\0' ) enclosure_info->serial_number_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Enclosure_Serial_Number_String_Not_Found))));

		/* Search for and replicate the Enclosure/chassis Asset Tag String */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->asset_tag_string_index, &str_len);
		if ( str && str[0] != '\0' ) enclosure_info->asset_tag_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Enclosure_Asset_Tag_String_Not_Found))));

		enclosure_info->enclosure_type = smbios_info->enclosure_type;

		const char* text_description = NULL;

		switch ( enclosure_info->enclosure_type ) {

		case __SMBIOS_BIOS_enclosure_type_Desktop:					text_description = "Desktop"; break;
		case __SMBIOS_BIOS_enclosure_type_Low_Profile_Desktop:	text_description = "Low Profile Desktop"; break;
		case __SMBIOS_BIOS_enclosure_type_Pizza_Box:					text_description = "Pizza Box"; break;
		case __SMBIOS_BIOS_enclosure_type_Mini_Tower:				text_description = "Mini Tower"; break;
		case __SMBIOS_BIOS_enclosure_type_Tower:						text_description = "Tower"; break;
		case __SMBIOS_BIOS_enclosure_type_Portable:					text_description = "Portable"; break;
		case __SMBIOS_BIOS_enclosure_type_Laptop:						text_description = "Laptop"; break;
		case __SMBIOS_BIOS_enclosure_type_Notebook:					text_description = "Notebook"; break;
		case __SMBIOS_BIOS_enclosure_type_Handheld:					text_description = "Handheld"; break;
		case __SMBIOS_BIOS_enclosure_type_Docking_Station:			text_description = "Docking Station"; break;
		case __SMBIOS_BIOS_enclosure_type_AllInOne:					text_description = "All-in-One"; break;
		case __SMBIOS_BIOS_enclosure_type_Sub_Notebook:				text_description = "Sub Notebook"; break;
		case __SMBIOS_BIOS_enclosure_type_Space_Saving:				text_description = "Space-saving"; break;
		case __SMBIOS_BIOS_enclosure_type_Lunch_Box:					text_description = "Lunch Box"; break;
		case __SMBIOS_BIOS_enclosure_type_Main_Server_Chassis:	text_description = "Main Server Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_Expansion_Chassis:		text_description = "Expansion Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_SubChassis:				text_description = "Sub-chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_Bus_Expansion_Chassis:	text_description = "Bus Expansion Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_Peripheral_Chassis:		text_description = "Peripheral Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_RAID_Chassis:				text_description = "RAID Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_Rack_Mount_Chassis:		text_description = "Rack Mount Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_Sealedcase_PC:			text_description = "Sealed-case PC"; break;
		case __SMBIOS_BIOS_enclosure_type_Multisystem_Chassis:	text_description = "Multisystem Chassis"; break;
		case __SMBIOS_BIOS_enclosure_type_CompactPCI:				text_description = "CompactPCI"; break;
		case __SMBIOS_BIOS_enclosure_type_Advanced_TCA:				text_description = "Advanced_TCA"; break;
		case __SMBIOS_BIOS_enclosure_type_Blade:						text_description = "Blade"; break;
		case __SMBIOS_BIOS_enclosure_type_Blade_Enclosure:			text_description = "Blade Enclosure"; break;
		case __SMBIOS_BIOS_enclosure_type_Tablet:						text_description = "Tablet"; break;
		case __SMBIOS_BIOS_enclosure_type_Convertible:				text_description = "Convertible"; break;
		case __SMBIOS_BIOS_enclosure_type_Detachable:				text_description = "Detachable"; break;
		case __SMBIOS_BIOS_enclosure_type_IoT_Gateway:				text_description = "IoT Gateway"; break;
		case __SMBIOS_BIOS_enclosure_type_Embedded_PC:				text_description = "Embedded PC"; break;
		case __SMBIOS_BIOS_enclosure_type_Mini_PC:					text_description = "Mini PC"; break;
		case __SMBIOS_BIOS_enclosure_type_Stick_PC:					text_description = "Stick PC"; break;

		case __SMBIOS_BIOS_enclosure_type_Other:
		case __SMBIOS_BIOS_enclosure_type_Unknown:
			break;

		case __SMBIOS_BIOS_enclosure_type_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Enclosure_Invalid_Enclosure_Type))));
			break;

		} /* switch */

		enclosure_info->enclosure_type_text_description = text_description;

		if ( smbios_version >= 0x0201 ) {	/* Version 2.1+ */

			enclosure_info->bootup_state			= smbios_info->bootup_state;
			enclosure_info->power_supply_state	= smbios_info->power_supply_state;
			enclosure_info->thermal_state			= smbios_info->thermal_state;
			enclosure_info->security_status		= smbios_info->security_status;

			if ( smbios_version >= 0x0203 ) {	/* Version 2.3+ */

				memcpy(enclosure_info->OEM_defined_information, smbios_info->OEM_defined_information,
					sizeof(smbios_info->OEM_defined_information));

				enclosure_info->enclosure_height					= smbios_info->enclosure_height;
				enclosure_info->number_power_cords				= smbios_info->number_power_cords;
				enclosure_info->contained_element_count		= smbios_info->contained_element_count;
				enclosure_info->contained_element_record_len	= smbios_info->contained_element_record_len;

				if ( smbios_version >= 0x0207 ) {	/* Version 2.7+ */
					/* Search for and replicate the Enclosure/chassis SKU String (OPTIONAL FIELD) */
					str = search_Structure_strings_table(smbios, strings_table, smbios_info->SKU_string_index, &str_len);
					if ( str && str[0] != '\0' ) enclosure_info->SKU_string = filter_and_strdup(str);
					else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
							_status_description(function_error_reference(__SMBIOS_status_X_Enclosure_SKU_String_Not_Found))));
				} /* Version 2.7+ */
			} /* Version 2.3+ */
		} /* Version 2.1+ */
	} /* Version 2.0+ */

#undef STRUCTURE_REFER

	debug_printf_trace("enclosure_info->manufacturer_name_string=‘%s’.", enclosure_info->manufacturer_name_string);
	debug_printf_trace("enclosure_info->version_string=‘%s’.", enclosure_info->version_string);
	debug_printf_trace("enclosure_info->serial_number_string=‘%s’.", enclosure_info->serial_number_string);
	debug_printf_trace("enclosure_info->asset_tag_string=‘%s’.", enclosure_info->asset_tag_string);
	debug_printf_trace("enclosure_info->enclosure_type=%Xh.", enclosure_info->enclosure_type);
	debug_printf_trace("enclosure_info->bootup_state=%Xh.", enclosure_info->bootup_state);
	debug_printf_trace("enclosure_info->power_supply_state=%Xh.", enclosure_info->power_supply_state);
	debug_printf_trace("enclosure_info->thermal_state=%Xh.", enclosure_info->thermal_state);
	debug_printf_trace("enclosure_info->security_status=%Xh.", enclosure_info->security_status);
	debug_printf_trace("enclosure_info->SKU_string=‘%s’.", enclosure_info->SKU_string);

	return SUCCESS;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __smbios_parse_Processor_Information_Structure
 * Description   : Parse the SMBIOS Processor Information (type 4) Structure @smbios_info into @processor_info.
 ******************************************************************************************************************/

extern status_t
__smbios_parse_Processor_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
																const __subsystem_SMBIOS_Structure_Processor_Information_t *const smbios_info,
																__subsystem_SMBIOS_Processor_Information_t *const processor_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,processor_info=%p", smbios, smbios_info, processor_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( processor_info != NULL );

	define_function_error(__SMBIOS_status_X_Processor_Socket_Designation_Not_Found, "Reference designation string could not be found");
	define_function_error(__SMBIOS_status_X_Processor_Manufacturer_String_Not_Found, "Manufacturer string could not be found");
	define_function_error(__SMBIOS_status_X_Processor_Version_String_Not_Found, "Version string could not be found");
	define_function_error(__SMBIOS_status_X_Processor_Serial_Number_String_Not_Found, "Serial number string could not be found");
	define_function_error(__SMBIOS_status_X_Processor_Asset_Tag_String_Not_Found, "Asset tag string could not be found");
	define_function_error(__SMBIOS_status_X_Processor_Part_Number_String_Not_Found, "Part number string could not be found");
	define_function_error(__SMBIOS_status_X_Processor_Invalid_Processor_Type, "Processor type could not be identified (unrecognized)");

	debug_printf_trace("smbios_info->socket_designation_index=%u.", smbios_info->socket_designation_index);
	debug_printf_trace("smbios_info->processor_type=%Xh.", smbios_info->processor_type);
	debug_printf_trace("smbios_info->processor_family=%Xh.", smbios_info->processor_family);
	debug_printf_trace("smbios_info->processor_manufacturer_index=%u.", smbios_info->processor_manufacturer_index);
	debug_printf_trace("smbios_info->processor_id=%Xh.", smbios_info->processor_id);
	debug_printf_trace("smbios_info->processor_version_index=%u.", smbios_info->processor_version_index);
	debug_printf_trace("smbios_info->voltage=%Xh.", smbios_info->voltage);
	debug_printf_trace("smbios_info->external_clock=%luMHz.", smbios_info->external_clock);
	debug_printf_trace("smbios_info->system_max_speed=%luMHz.", smbios_info->system_max_speed);
	debug_printf_trace("smbios_info->system_current_speed=%luMHz.", smbios_info->system_current_speed);
	debug_printf_trace("smbios_info->status=%Xh.", smbios_info->status);
	debug_printf_trace("smbios_info->processor_upgrade=%lXh.", smbios_info->processor_upgrade);
	debug_printf_trace("smbios_info->l1_cache_handle=%Xh.", smbios_info->l1_cache_handle);
	debug_printf_trace("smbios_info->l2_cache_handle=%Xh.", smbios_info->l2_cache_handle);
	debug_printf_trace("smbios_info->l3_cache_handle=%Xh.", smbios_info->l3_cache_handle);
	debug_printf_trace("smbios_info->serial_number_index=%u.", smbios_info->serial_number_index);
	debug_printf_trace("smbios_info->asset_tag_string_index=%u.", smbios_info->asset_tag_string_index);
	debug_printf_trace("smbios_info->part_number_string_index=%u.", smbios_info->part_number_string_index);
	debug_printf_trace("smbios_info->core_count=%u.", smbios_info->core_count);
	debug_printf_trace("smbios_info->core_enabled=%u.", smbios_info->core_enabled);
	debug_printf_trace("smbios_info->thread_count=%u.", smbios_info->thread_count);
	debug_printf_trace("smbios_info->processor_characteristics=%Xh.", smbios_info->processor_characteristics);
	debug_printf_trace("smbios_info->processor_family_2=%Xh.", smbios_info->processor_family_2);
	debug_printf_trace("smbios_info->core_count_2=%u.", smbios_info->core_count_2);

	memset(processor_info, 0, sizeof(*processor_info));

	processor_info->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);
	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the Processor Information Structure"

	if ( smbios_version >= 0x0200 ) {	/* Version 2.0+ */

		/* Search for and replicate the Socket Designation String */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->socket_designation_index, &str_len);
		if ( str && str[0] != '\0' ) processor_info->socket_designation = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Processor_Socket_Designation_Not_Found))));

		/* Search for and replicate the Processor Manufacturer String */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->processor_manufacturer_index, &str_len);
		if ( str && str[0] != '\0' ) processor_info->processor_manufacturer = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Processor_Manufacturer_String_Not_Found))));

		/* Search for and replicate the Processor Version String (OPTIONAL FIELD) */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->processor_version_index, &str_len);
		if ( str && str[0] != '\0' ) processor_info->version_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Processor_Version_String_Not_Found))));

		assert ( !__ullong_check_for_multiplication_overflow((unsigned long long) smbios_info->external_clock, Frequency_1MHz) );
		assert ( !__ullong_check_for_multiplication_overflow((unsigned long long) smbios_info->system_max_speed, Frequency_1MHz) );
		assert ( !__ullong_check_for_multiplication_overflow((unsigned long long) smbios_info->system_current_speed, Frequency_1MHz) );

		processor_info->processor_type			= smbios_info->processor_type;
		processor_info->processor_family			= smbios_info->processor_family;
		processor_info->processor_id				= smbios_info->processor_id;
		processor_info->voltage						= smbios_info->voltage;
		processor_info->external_clock			= (unsigned long long) smbios_info->external_clock * Frequency_1MHz;
		processor_info->system_max_speed			= (unsigned long long) smbios_info->system_max_speed * Frequency_1MHz;
		processor_info->system_current_speed	= (unsigned long long) smbios_info->system_current_speed * Frequency_1MHz;
		processor_info->status						= smbios_info->status;
		processor_info->processor_upgrade		= smbios_info->processor_upgrade;

		const unsigned int cpuid_eax = processor_info->processor_id & 0xffffffff;

		processor_info->family_id		= ((cpuid_eax >> 20) & 0xff) + ((cpuid_eax >> 8) & 0x0f);
		processor_info->model_id		= ((cpuid_eax >> 12) & 0xf0) + ((cpuid_eax >> 4) & 0x0f);
		processor_info->stepping_id	= cpuid_eax & 0xf;

		const char* text_description = NULL;

		switch ( processor_info->processor_type ) {

		case __SMBIOS_BIOS_processor_type_Central_Processor:		text_description = "Central Processor"; break;
		case __SMBIOS_BIOS_processor_type_Math_Processor:			text_description = "Math Processor"; break;
		case __SMBIOS_BIOS_processor_type_DSP_Processor:			text_description = "DSP"; break;
		case __SMBIOS_BIOS_processor_type_Video_Processor:			text_description = "Video Processor"; break;

		case __SMBIOS_BIOS_processor_type_Other:
		case __SMBIOS_BIOS_processor_type_Unknown:
			break;

		case __SMBIOS_BIOS_processor_type_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Processor_Invalid_Processor_Type))));
			break;

		} /* switch */

		processor_info->processor_type_text_description = text_description;

		switch ( processor_info->processor_family ) {

		case __SMBIOS_BIOS_processor_family_8086:											text_description = "8086"; break;
		case __SMBIOS_BIOS_processor_family_80286:										text_description = "80286"; break;
		case __SMBIOS_BIOS_processor_family_i386:											text_description = "i386"; break;
		case __SMBIOS_BIOS_processor_family_i486:											text_description = "i486"; break;
		case __SMBIOS_BIOS_processor_family_8087:											text_description = "8087"; break;
		case __SMBIOS_BIOS_processor_family_80287:										text_description = "80287"; break;
		case __SMBIOS_BIOS_processor_family_80387:										text_description = "80387"; break;
		case __SMBIOS_BIOS_processor_family_80487:										text_description = "80487"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium:								text_description = "Intel_Pentium"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_Pro:						text_description = "Intel_Pentium_Pro"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_II:							text_description = "Intel_Pentium_II"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_MMX:						text_description = "Intel_Pentium_MMX"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Celeron:								text_description = "Intel_Celeron"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_II_Xeon:					text_description = "Intel_Pentium_II_Xeon"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_III:						text_description = "Intel_Pentium_III"; break;
		case __SMBIOS_BIOS_processor_family_M1:											text_description = "M1"; break;
		case __SMBIOS_BIOS_processor_family_M2:											text_description = "M2"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Celeron_M:							text_description = "Intel_Celeron_M"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_4_HT:						text_description = "Intel_Pentium_4_HT"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Duron:									text_description = "AMD_Duron"; break;
		case __SMBIOS_BIOS_processor_family_AMD_K5:										text_description = "AMD_K5"; break;
		case __SMBIOS_BIOS_processor_family_AMD_K6:										text_description = "AMD_K6"; break;
		case __SMBIOS_BIOS_processor_family_AMD_K6_2:									text_description = "AMD_K6_2"; break;
		case __SMBIOS_BIOS_processor_family_AMD_K6_3:									text_description = "AMD_K6_3"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon:									text_description = "AMD_Athlon"; break;
		case __SMBIOS_BIOS_processor_family_AMD_29000:									text_description = "AMD_29000"; break;
		case __SMBIOS_BIOS_processor_family_AMD_K6_2_Plus:								text_description = "AMD_K6_2_Plus"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC:										text_description = "PowerPC"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_601:								text_description = "PowerPC_601"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_603:								text_description = "PowerPC_603"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_603_Plus:							text_description = "PowerPC_603_Plus"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_604:								text_description = "PowerPC_604"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_620:								text_description = "PowerPC_620"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_x704:								text_description = "PowerPC_x704"; break;
		case __SMBIOS_BIOS_processor_family_PowerPC_750:								text_description = "PowerPC_750"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_Duo:							text_description = "Intel_Core_Duo"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_Duo_Mobile:					text_description = "Intel_Core_Duo_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_Solo_Mobile:					text_description = "Intel_Core_Solo_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Atom:									text_description = "Intel_Atom"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_M:								text_description = "Intel_Core_M"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_m3:								text_description = "Intel_Core_m3"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_m5:								text_description = "Intel_Core_m5"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_m7:								text_description = "Intel_Core_m7"; break;
		case __SMBIOS_BIOS_processor_family_Alpha:										text_description = "Alpha"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21064:								text_description = "Alpha_21064"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21066:								text_description = "Alpha_21066"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21164:								text_description = "Alpha_21164"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21164PC:								text_description = "Alpha_21164PC"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21164a:								text_description = "Alpha_21164a"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21264:								text_description = "Alpha_21264"; break;
		case __SMBIOS_BIOS_processor_family_Alpha_21364:								text_description = "Alpha_21364"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Turion_II_Ultra_Dual_M:			text_description = "AMD_Turion_II_Ultra_Dual_M"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Turion_II_Dual_Mobile_M:			text_description = "AMD_Turion_II_Dual_Mobile_M"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_II_Dual_M:					text_description = "AMD_Athlon_II_Dual_M"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_6100:							text_description = "AMD_Opteron_6100"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_4100:							text_description = "AMD_Opteron_4100"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_6200:							text_description = "AMD_Opteron_6200"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_4200:							text_description = "AMD_Opteron_4200"; break;
		case __SMBIOS_BIOS_processor_family_AMD_FX:										text_description = "AMD_FX"; break;
		case __SMBIOS_BIOS_processor_family_MIPS:											text_description = "MIPS"; break;
		case __SMBIOS_BIOS_processor_family_MIPS_R4000:									text_description = "MIPS_R4000"; break;
		case __SMBIOS_BIOS_processor_family_MIPS_R4200:									text_description = "MIPS_R4200"; break;
		case __SMBIOS_BIOS_processor_family_MIPS_R4400:									text_description = "MIPS_R4400"; break;
		case __SMBIOS_BIOS_processor_family_MIPS_R6000:									text_description = "MIPS_R6000"; break;
		case __SMBIOS_BIOS_processor_family_MIPS_R10000:								text_description = "MIPS_R10000"; break;
		case __SMBIOS_BIOS_processor_family_AMD_C_Series:								text_description = "AMD_C_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_E_Series:								text_description = "AMD_E_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_A_Series:								text_description = "AMD_A_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_G_Series:								text_description = "AMD_G_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Z_Series:								text_description = "AMD_Z_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_R_Series:								text_description = "AMD_R_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_4300_Series:				text_description = "AMD_Opteron_4300_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_6300_Series:				text_description = "AMD_Opteron_6300_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_3300_Series:				text_description = "AMD_Opteron_3300_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_FirePro_Series:						text_description = "AMD_FirePro_Series"; break;
		case __SMBIOS_BIOS_processor_family_SPARC:										text_description = "SPARC"; break;
		case __SMBIOS_BIOS_processor_family_SuperSPARC:									text_description = "SuperSPARC"; break;
		case __SMBIOS_BIOS_processor_family_microSPARC_II:								text_description = "microSPARC_II"; break;
		case __SMBIOS_BIOS_processor_family_microSPARC_IIep:							text_description = "microSPARC_IIep"; break;
		case __SMBIOS_BIOS_processor_family_UltraSPARC:									text_description = "UltraSPARC"; break;
		case __SMBIOS_BIOS_processor_family_UltraSPARC_II:								text_description = "UltraSPARC_II"; break;
		case __SMBIOS_BIOS_processor_family_UltraSPARC_Iii:							text_description = "UltraSPARC_Iii"; break;
		case __SMBIOS_BIOS_processor_family_UltraSPARC_III:							text_description = "UltraSPARC_III"; break;
		case __SMBIOS_BIOS_processor_family_UltraSPARC_IIIi:							text_description = "UltraSPARC_IIIi"; break;
		case __SMBIOS_BIOS_processor_family_Motorola_68040:							text_description = "Motorola_68040"; break;
		case __SMBIOS_BIOS_processor_family_Motorola_68xxx:							text_description = "Motorola_68xxx"; break;
		case __SMBIOS_BIOS_processor_family_Motorola_68000:							text_description = "Motorola_68000"; break;
		case __SMBIOS_BIOS_processor_family_Motorola_68010:							text_description = "Motorola_68010"; break;
		case __SMBIOS_BIOS_processor_family_Motorola_68020:							text_description = "Motorola_68020"; break;
		case __SMBIOS_BIOS_processor_family_Motorola_68030:							text_description = "Motorola_68030"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_X4_Quad_Core:				text_description = "AMD_Athlon_X4_Quad_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_X1000_Series:				text_description = "AMD_Opteron_X1000_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_X2000_Series_APU:			text_description = "AMD_Opteron_X2000_Series_APU"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_A_Series:					text_description = "AMD_Opteron_A_Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_X3000_Series_APU:			text_description = "AMD_Opteron_X3000_Series_APU"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Zen:										text_description = "AMD_Zen"; break;
		case __SMBIOS_BIOS_processor_family_Hobbit:										text_description = "Hobbit"; break;
		case __SMBIOS_BIOS_processor_family_Crusoe_TM5000:								text_description = "Crusoe_TM5000"; break;
		case __SMBIOS_BIOS_processor_family_Crusoe_TM3000:								text_description = "Crusoe_TM3000"; break;
		case __SMBIOS_BIOS_processor_family_Efficeon_TM8000:							text_description = "Efficeon_TM8000"; break;
		case __SMBIOS_BIOS_processor_family_Weitek:										text_description = "Weitek"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Itanium:								text_description = "Intel_Itanium"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_64:								text_description = "AMD_Athlon_64"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron:								text_description = "AMD_Opteron"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Sempron:								text_description = "AMD_Sempron"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Turion_64_Mobile:					text_description = "AMD_Turion_64_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_Dual_Core:					text_description = "AMD_Opteron_Dual_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_64_X2_Dual_Core:			text_description = "AMD_Athlon_64_X2_Dual_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Turion_64_X2_Mobile:				text_description = "AMD_Turion_64_X2_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_Quad_Core:					text_description = "AMD_Opteron_Quad_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_Third_Generation:			text_description = "AMD_Opteron_Third_Generation"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Phenom_FX_Quad_Core:				text_description = "AMD_Phenom_FX_Quad_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Phenom_X4_Quad_Core:				text_description = "AMD_Phenom_X4_Quad_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Phenom_X2_Dual_Core:				text_description = "AMD_Phenom_X2_Dual_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_X2_Dual_Core:				text_description = "AMD_Athlon_X2_Dual_Core"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC:										text_description = "PA_RISC"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC_8500:								text_description = "PA_RISC_8500"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC_8000:								text_description = "PA_RISC_8000"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC_7300LC:							text_description = "PA_RISC_7300LC"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC_7200:								text_description = "PA_RISC_7200"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC_7100LC:							text_description = "PA_RISC_7100LC"; break;
		case __SMBIOS_BIOS_processor_family_PA_RISC_7100:								text_description = "PA_RISC_7100"; break;
		case __SMBIOS_BIOS_processor_family_V30:											text_description = "V30"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_3200_Series: 	text_description = "Xeon Quad Core 3200 Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_3000_Series: 	text_description = "Xeon Dual Core 3000 Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_5300_Series: 	text_description = "Xeon Quad Core 5300 Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5100_Series: 	text_description = "Xeon Dual Core 5100 Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5000_Series: 	text_description = "Xeon Dual Core 5000 Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_LV:				text_description = "Xeon_Dual_Core_LV"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_ULV:				text_description = "Xeon_Dual_Core_ULV"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_7100_Series:	text_description = "Xeon_Dual_Core_7100_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_5400_Series:	text_description = "Xeon_Quad_Core_5400_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core:					text_description = "Xeon_Quad_Core"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5200_Series:	text_description = "Xeon_Dual_Core_5200_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_7200_Series:	text_description = "Xeon_Dual_Core_7200_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_7300_Series:	text_description = "Xeon_Quad_Core_7300_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_7400_Series:	text_description = "Xeon_Quad_Core_7400_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core_7400_Series:	text_description = "Xeon_Multi_Core_7400_Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Pentium_III_Xeon:			text_description = "Xeon_Pentium_III_Xeon"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_III_EIST:					text_description = "Pentium_III_EIST"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_4:							text_description = "Pentium_4"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon:									text_description = "Xeon"; break;
		case __SMBIOS_BIOS_processor_family_AS400:										text_description = "AS400"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_MP:								text_description = "Xeon MP"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_XP:								text_description = "Athlon XP"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_MP:								text_description = "Athlon MP"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Itanium_2:							text_description = "Itanium 2"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_Mobile:					text_description = "Pentium Mobile"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Celeron_D:							text_description = "Celeron D"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_D:							text_description = "Pentium D"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Pentium_XE:							text_description = "Pentium XE"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_Solo:							text_description = "Core_Solo"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Duo:							text_description = "Core_2_Duo"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Solo:						text_description = "Core_2_Solo"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Extreme:					text_description = "Core_2_Extreme"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Quad:						text_description = "Core_2_Quad"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Extreme_Mobile:			text_description = "Core_2_Extreme_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Duo_Mobile:				text_description = "Core_2_Duo_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_2_Solo_Mobile:				text_description = "Core_2_Solo_Mobile"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_i7:								text_description = "Core i7"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Celeron_Dual_Core:				text_description = "Celeron Dual Core"; break;
		case __SMBIOS_BIOS_processor_family_IBM390:										text_description = "IBM390"; break;
		case __SMBIOS_BIOS_processor_family_G4:											text_description = "G4"; break;
		case __SMBIOS_BIOS_processor_family_G5:											text_description = "G5"; break;
		case __SMBIOS_BIOS_processor_family_ESA_390_G6:									text_description = "ESA 390 G6"; break;
		case __SMBIOS_BIOS_processor_family_z_Arch:										text_description = "z_Arch"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_i5:								text_description = "Core i5"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_i3:								text_description = "Core i3"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Core_i9:								text_description = "Core i9"; break;
		case __SMBIOS_BIOS_processor_family_VIA_C7_M:									text_description = "C7 M"; break;
		case __SMBIOS_BIOS_processor_family_VIA_C7_D:									text_description = "C7 D"; break;
		case __SMBIOS_BIOS_processor_family_VIA_C7:										text_description = "C7"; break;
		case __SMBIOS_BIOS_processor_family_VIA_Eden:									text_description = "Eden"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core:					text_description = "Xeon Multi Core"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_3xxx_Series:	text_description = "Xeon Dual Core 3xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_3xxx_Series:	text_description = "Xeon Quad Core 3xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_VIA_Nano:									text_description = "Nano"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5xxx_Series:	text_description = "Xeon Dual Core 5xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_5xxx_Series:	text_description = "Xeon Quad Core 5xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_7xxx_Series:	text_description = "Xeon Dual Core 7xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_7xxx_Series:	text_description = "Xeon Quad Core 7xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core_7xxx_Series:	text_description = "Xeon Multi Core 7xxx Series"; break;
		case __SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core_3400_Series:	text_description = "Xeon Multi Core 3400 Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_3000_Series:				text_description = "Opteron 3000 Series"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Sempron_II:							text_description = "Sempron II"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Embedded_Opteron_Quad_Core:		text_description = "Embedded Opteron Quad Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Phenom_Triple_Core:					text_description = "Phenom_Triple_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Turion_Ultra_Dual_Core_Mobile:	text_description = "Turion Ultra Dual Core Mobile"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Turion_Dual_Core_Mobile:			text_description = "Turion Dual Core Mobile"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_Dual_Core:					text_description = "Athlon Dual Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Sempron_SI:							text_description = "Sempron_SI"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Phenom_II:								text_description = "Phenom_II"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Athlon_II:								text_description = "Athlon_II"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Opteron_Six_Core:					text_description = "Opteron_Six_Core"; break;
		case __SMBIOS_BIOS_processor_family_AMD_Sempron_M:								text_description = "Sempron_M"; break;
		case __SMBIOS_BIOS_processor_family_Intel_i860:									text_description = "i860"; break;
		case __SMBIOS_BIOS_processor_family_Intel_i960:									text_description = "i960"; break;
		case __SMBIOS_BIOS_processor_family_ARMv7:										text_description = "ARMv7"; break;
		case __SMBIOS_BIOS_processor_family_ARMv8:										text_description = "ARMv8"; break;
		case __SMBIOS_BIOS_processor_family_SH_3:											text_description = "SH-3"; break;
		case __SMBIOS_BIOS_processor_family_SH_4:											text_description = "SH-4"; break;
		case __SMBIOS_BIOS_processor_family_ARM:											text_description = "ARM"; break;
		case __SMBIOS_BIOS_processor_family_StrongARM:									text_description = "StrongARM"; break;
		case __SMBIOS_BIOS_processor_family_6x86:											text_description = "6x86"; break;
		case __SMBIOS_BIOS_processor_family_MediaGX:										text_description = "MediaGX"; break;
		case __SMBIOS_BIOS_processor_family_MII:											text_description = "MII"; break;
		case __SMBIOS_BIOS_processor_family_WinChip:										text_description = "WinChip"; break;
		case __SMBIOS_BIOS_processor_family_DSP:											text_description = "DSP"; break;
		case __SMBIOS_BIOS_processor_family_Video_Processor:							text_description = "Video Processor"; break;
		case __SMBIOS_BIOS_processor_family_RISC_V_RV32:								text_description = "RISC V RV32"; break;
		case __SMBIOS_BIOS_processor_family_RISC_V_RV64:								text_description = "RISC V RV64"; break;
		case __SMBIOS_BIOS_processor_family_RISC_V_RV128:								text_description = "RISC V RV128"; break;

		case __SMBIOS_BIOS_processor_family_Other:
		case __SMBIOS_BIOS_processor_family_Unknown:
			break;

		case __SMBIOS_BIOS_processor_family_Invalid:
		default:
			text_description = NULL;

		} /* switch */

		processor_info->processor_family_text_description = text_description;

		if ( smbios_version >= 0x0203 ) {	/* Version 2.3+ */

			/* Search for and replicate the Processor Serial Number String */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->serial_number_index, &str_len);
			if ( str && str[0] != '\0' ) processor_info->serial_number_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
						_status_description(function_error_reference(__SMBIOS_status_X_Processor_Serial_Number_String_Not_Found))));

			/* Search for and replicate the Processor Asset Tag String */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->asset_tag_string_index, &str_len);
			if ( str && str[0] != '\0' ) processor_info->asset_tag_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
						_status_description(function_error_reference(__SMBIOS_status_X_Processor_Asset_Tag_String_Not_Found))));

			/* Search for and replicate the Processor Part Number String */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->part_number_string_index, &str_len);
			if ( str && str[0] != '\0' ) processor_info->part_number_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
						_status_description(function_error_reference(__SMBIOS_status_X_Processor_Part_Number_String_Not_Found))));

			if ( smbios_version >= 0x0205 ) {	/* Version 2.5+ */

				processor_info->core_count		= smbios_info->core_count;
				processor_info->core_enabled	= smbios_info->core_enabled;
				processor_info->thread_count	= smbios_info->thread_count;

				processor_info->processor_characteristics	= smbios_info->processor_characteristics;

				if ( smbios_version >= 0x0206 ) {	/* Version 2.6+ */
					processor_info->processor_family_2 = smbios_info->processor_family_2;
					if ( smbios_version >= 0x0300 ) {	/* Version 3.0+ */
						if ( smbios_info->core_count == 0xFF )
							processor_info->core_count = smbios_info->core_count_2;
						if ( smbios_info->core_enabled == 0xFF )
							processor_info->core_enabled = smbios_info->core_enabled_2;
						if ( smbios_info->thread_count == 0xFF )
							processor_info->thread_count = smbios_info->thread_count_2;
					} /* Version 3.0+ */
				} /* Version 2.6+ */
			} /* Version 2.5+ */
		} /* Version 2.3+ */
	} /* Version 2.0+ */

#undef STRUCTURE_REFER

	debug_printf_trace("processor_info->socket_designation=‘%s’.", processor_info->socket_designation);
	debug_printf_trace("processor_info->processor_manufacturer=‘%s’.", processor_info->processor_manufacturer);
	debug_printf_trace("processor_info->version_string=‘%s’.", processor_info->version_string);
	debug_printf_trace("processor_info->processor_type=%d.", processor_info->processor_type);
	debug_printf_trace("processor_info->processor_type_text_description=‘%s’.", processor_info->processor_type_text_description);
	debug_printf_trace("processor_info->processor_family=0x%Xh.", processor_info->processor_family);
	debug_printf_trace("processor_info->processor_family_2=0x%Xh.", processor_info->processor_family_2);
	debug_printf_trace("processor_info->processor_id=%lXh.", processor_info->processor_id);
	debug_printf_trace("processor_info->voltage=%Xh.", processor_info->voltage);
	debug_printf_trace("processor_info->external_clock=%llu.", processor_info->external_clock);
	debug_printf_trace("processor_info->system_max_speed=%llu.", processor_info->system_max_speed);
	debug_printf_trace("processor_info->system_current_speed=%llu.", processor_info->system_current_speed);
	debug_printf_trace("processor_info->status=%Xh.", processor_info->status);
	debug_printf_trace("processor_info->processor_upgrade=%Xh.", processor_info->processor_upgrade);
	debug_printf_trace("processor_info->serial_number_string=‘%s’.", processor_info->serial_number_string);
	debug_printf_trace("processor_info->asset_tag_string=‘%s’.", processor_info->asset_tag_string);
	debug_printf_trace("processor_info->part_number_string=‘%s’.", processor_info->part_number_string);
	debug_printf_trace("processor_info->processor_characteristics=%Xh.", processor_info->processor_characteristics);
	debug_printf_trace("processor_info->core_count=%u.", processor_info->core_count);
	debug_printf_trace("processor_info->core_enabled=%u.", processor_info->core_enabled);
	debug_printf_trace("processor_info->thread_count=%u.", processor_info->thread_count);

	return SUCCESS;
}

/***************************************************************************************************************
 * Function name : __smbios_parse_Cache_Information_Structure
 * Description   : Parse the SMBIOS Cache Information (type 7) Structure @smbios_info into @cache_info.
 ***************************************************************************************************************/

extern status_t
__smbios_parse_Cache_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
														  const __subsystem_SMBIOS_Structure_Cache_Information_t *const smbios_info,
														  __subsystem_SMBIOS_Cache_Information_t *const cache_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,sysinfo=%p", smbios, smbios_info, cache_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( cache_info != NULL );

	function_precondition ( sizeof(cache_info->cache_configuration) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, cache_configuration) );
	function_precondition ( sizeof(cache_info->cache_maximum_size) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, maximum_cache_size) );
	function_precondition ( sizeof(cache_info->cache_maximum_size) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, maximum_cache_size_2) );
	function_precondition ( sizeof(cache_info->installed_cache_size) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, installed_cache_size) );
	function_precondition ( sizeof(cache_info->installed_cache_size) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, installed_cache_size_2) );
	function_precondition ( sizeof(cache_info->supported_SRAM_type) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, supported_SRAM_type) );
	function_precondition ( sizeof(cache_info->current_SRAM_type) >= member_sizeof(__subsystem_SMBIOS_Structure_Cache_Information_t, current_SRAM_type) );

	debug_printf_trace("smbios_info->socket_designation=%u.", smbios_info->socket_designation_index);
	debug_printf_trace("smbios_info->cache_configuration=%Xh.", smbios_info->cache_configuration);
	debug_printf_trace("smbios_info->cache_maximum_size=%Xh.", smbios_info->maximum_cache_size);
	debug_printf_trace("smbios_info->installed_cache_size=%Xh.", smbios_info->installed_cache_size);
	debug_printf_trace("smbios_info->current_SRAM_type=%Xh.", smbios_info->current_SRAM_type);
	debug_printf_trace("smbios_info->supported_SRAM_type=%Xh.", smbios_info->supported_SRAM_type);
	debug_printf_trace("smbios_info->cache_speed=%Xh.", smbios_info->cache_speed);
	debug_printf_trace("smbios_info->cache_associativity=%Xh.", smbios_info->associativity);
	debug_printf_trace("smbios_info->error_correction_type=%Xh.", smbios_info->error_correction_type);
	debug_printf_trace("smbios_info->system_cache_type=%Xh.", smbios_info->system_cache_type);

	define_function_error(__SMBIOS_status_X_Cache_Socket_Designation_Not_Found, "Reference designation string could not be found");

	memset(cache_info, 0, sizeof(*cache_info));

	cache_info->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);
	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the Cache Information Structure"

	if ( smbios_version >= 0x0200 ) {	/* Version 2.0+ */

		/* Search for and replicate the Socket Designation String */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->socket_designation_index, &str_len);
		if ( str && str[0] != '\0' ) cache_info->socket_designation = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Cache_Socket_Designation_Not_Found))));

		memcpy(&cache_info->cache_configuration, smbios_info->cache_configuration, sizeof(smbios_info->cache_configuration));
		memcpy(&cache_info->cache_maximum_size, smbios_info->maximum_cache_size, sizeof(smbios_info->maximum_cache_size));
		memcpy(&cache_info->installed_cache_size, smbios_info->installed_cache_size, sizeof(smbios_info->installed_cache_size));
		memcpy(&cache_info->current_SRAM_type, smbios_info->current_SRAM_type, sizeof(smbios_info->current_SRAM_type));
		memcpy(&cache_info->supported_SRAM_type, smbios_info->supported_SRAM_type, sizeof(smbios_info->supported_SRAM_type));

		if ( smbios_version >= 0x0201 ) {	/* Version 2.1+ */

			cache_info->cache_speed					= smbios_info->cache_speed;
			cache_info->cache_associativity		= smbios_info->associativity;
			cache_info->error_correction_type	= smbios_info->error_correction_type;
			cache_info->system_cache_type			= smbios_info->system_cache_type;

			if ( smbios_version >= 0x0301 ) {	/* Version 3.1+ */
				if ( smbios_info->maximum_cache_size[0] == 0xFF && smbios_info->maximum_cache_size[1] == 0xFF )
					memcpy(&cache_info->cache_maximum_size, smbios_info->maximum_cache_size_2,
							 sizeof(smbios_info->maximum_cache_size_2));
				if ( smbios_info->installed_cache_size[0] == 0xFF && smbios_info->installed_cache_size[1] == 0xFF )
					memcpy(&cache_info->installed_cache_size, smbios_info->installed_cache_size_2,
							 sizeof(smbios_info->installed_cache_size_2));
			} /* Version 3.1+ */
		} /* Version 2.1+ */
	} /* Version 2.0+ */

#undef STRUCTURE_REFER

	debug_printf_trace("cache_info->socket_designation=‘%s’.", cache_info->socket_designation);
	debug_printf_trace("cache_info->cache_configuration=%Xh.", cache_info->cache_configuration);
	debug_printf_trace("cache_info->cache_maximum_size=%Xh.", cache_info->cache_maximum_size);
	debug_printf_trace("cache_info->installed_cache_size=%Xh.", cache_info->installed_cache_size);
	debug_printf_trace("cache_info->current_SRAM_type=%Xh.", cache_info->current_SRAM_type);
	debug_printf_trace("cache_info->supported_SRAM_type=%Xh.", cache_info->supported_SRAM_type);
	debug_printf_trace("cache_info->cache_speed=%Xh.", cache_info->cache_speed);
	debug_printf_trace("cache_info->cache_associativity=%Xh.", cache_info->cache_associativity);
	debug_printf_trace("cache_info->error_correction_type=%Xh.", cache_info->error_correction_type);
	debug_printf_trace("cache_info->system_cache_type=%Xh.", cache_info->system_cache_type);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_parse_System_Event_Log_Structure
 * Description   : Parse the SMBIOS System Event Log (type 15) Structure @smbios_info into @sysevtlog_info.
 *************************************************************************************************************/

extern status_t
__smbios_parse_System_Event_Log_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
														 const __subsystem_SMBIOS_Structure_System_Event_Log_t *const smbios_info,
														 __subsystem_SMBIOS_System_Event_Log_t *const sysevtlog_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,sysinfo=%p", smbios, smbios_info, sysevtlog_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( sysevtlog_info != NULL );

	debug_printf_trace("smbios_info->log_area_length=%u.", smbios_info->log_area_length);
	debug_printf_trace("smbios_info->log_header_start_offset=%Xh.", smbios_info->log_header_start_offset);
	debug_printf_trace("smbios_info->log_data_start_offset=%Xh.", smbios_info->log_data_start_offset);
	debug_printf_trace("smbios_info->access_method=%Xh.", smbios_info->access_method);
	debug_printf_trace("smbios_info->log_status=%Xh.", smbios_info->log_status);
	debug_printf_trace("smbios_info->log_change_token=%Xh.", smbios_info->log_change_token);
	debug_printf_trace("smbios_info->log_header_format=%Xh.", smbios_info->log_header_format);
	debug_printf_trace("smbios_info->number_log_desc_types=%Xh.", smbios_info->number_log_desc_types);
	debug_printf_trace("smbios_info->log_desc_length=%Xh.", smbios_info->log_desc_length);

	memset(sysevtlog_info, 0, sizeof(*sysevtlog_info));

	sysevtlog_info->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);

	if ( smbios_version >= 0x0200 ) {	/* Version 2.0+ */

		sysevtlog_info->log_area_length				= smbios_info->log_area_length;
		sysevtlog_info->log_header_start_offset	= smbios_info->log_header_start_offset;
		sysevtlog_info->log_data_start_offset		= smbios_info->log_data_start_offset;
		sysevtlog_info->access_method					= smbios_info->access_method;
		sysevtlog_info->log_status						= smbios_info->log_status;
		sysevtlog_info->log_change_token				= smbios_info->log_change_token;
		sysevtlog_info->access_method_address		= smbios_info->access_method_address;

		if ( smbios_version >= 0x0201 ) {	/* Version 2.1+ */
			sysevtlog_info->log_header_format		= smbios_info->log_header_format;
			sysevtlog_info->number_log_desc_types	= smbios_info->number_log_desc_types;
			sysevtlog_info->log_desc_length			= smbios_info->log_desc_length;
		} /* Version 2.1+ */
	} /* Version 2.0+ */

	debug_printf_trace("sysevtlog_info->log_area_length=%u.", sysevtlog_info->log_area_length);
	debug_printf_trace("sysevtlog_info->log_header_start_offset=%Xh.", sysevtlog_info->log_header_start_offset);
	debug_printf_trace("sysevtlog_info->log_data_start_offset=%Xh.", sysevtlog_info->log_data_start_offset);
	debug_printf_trace("sysevtlog_info->access_method=%Xh.", sysevtlog_info->access_method);
	debug_printf_trace("sysevtlog_info->log_status=%Xh.", sysevtlog_info->log_status);
	debug_printf_trace("sysevtlog_info->log_change_token=%Xh.", sysevtlog_info->log_change_token);
	debug_printf_trace("sysevtlog_info->log_header_format=%Xh.", sysevtlog_info->log_header_format);
	debug_printf_trace("sysevtlog_info->number_log_desc_types=%Xh.", sysevtlog_info->number_log_desc_types);
	debug_printf_trace("sysevtlog_info->log_desc_length=%Xh.", sysevtlog_info->log_desc_length);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_parse_Out_of_Band_Remote_Access_Structure
 * Description   : Parse the SMBIOS System Event Log (type 15) Structure @smbios_info into @oobra_info.
 *************************************************************************************************************/

extern status_t
__smbios_parse_Out_of_Band_Remote_Access_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
																	 const __subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t *const smbios_info,
																	 __subsystem_SMBIOS_Out_of_Band_Remote_Access_t *const oobra_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,oobra_info=%p", smbios, smbios_info, oobra_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( oobra_info != NULL );

	define_function_error(__SMBIOS_status_X_OOB_Remote_Access_Manufacturer_Not_Found,
								 "Out-of-Band Remote Access Manufacturer Name string could not be found");

	debug_printf_trace("smbios_info->manufacturer_string_index=%u.", smbios_info->manufacturer_string_index);
	debug_printf_trace("smbios_info->connections=%Xh.", smbios_info->connections);

	memset(oobra_info, 0, sizeof(*oobra_info));

	oobra_info->structure = smbios_info;

	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;

	const char* str;
	unsigned int str_len;

#define STRUCTURE_REFER "in the Out-of-Band Remote Access Structure"

	/* Search for and replicate the Out-of-Band Remote Access Manufacturer Name String */
	str = search_Structure_strings_table(smbios, strings_table, smbios_info->manufacturer_string_index, &str_len);
	if ( str && str[0] != '\0' ) oobra_info->manufacturer_name_string = filter_and_strdup(str);
	else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_OOB_Remote_Access_Manufacturer_Not_Found))));

	oobra_info->connections = smbios_info->connections;

	debug_printf_trace("oobra_info->manufacturer_name_string=‘%s’.", oobra_info->manufacturer_name_string);
	debug_printf_trace("oobra_info->connections=%Xh.", oobra_info->connections);

#undef STRUCTURE_REFER

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __smbios_parse_Physical_Memory_Array_Structure
 * Description   : Parse the SMBIOS Physical Memory Array (type 16) Structure @smbios_info into @physmemarray.
 **********************************************************************************************************************/

extern status_t
__smbios_parse_Physical_Memory_Array_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
																const __subsystem_SMBIOS_Structure_Physical_Memory_Array_t *const smbios_info,
																__subsystem_SMBIOS_Physical_Memory_Array_t *const physmemarray)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,physmemarray=%p", smbios, smbios_info, physmemarray);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( physmemarray != NULL );

	define_function_error(__SMBIOS_status_X_PMA_Invalid_Location, "Physical Memory Array's Location is invalid (unrecognized)");
	define_function_error(__SMBIOS_status_X_PMA_Invalid_Function, "Physical Memory Array's Function is invalid (unrecognized)");
	define_function_error(__SMBIOS_status_X_PMA_Invalid_Error_Correction, "Physical Memory Array's Memory Correction Scheme is invalid (unrecognized)");

	debug_printf_trace("smbios_info->location=%d.", smbios_info->location);
	debug_printf_trace("smbios_info->use=%d.", smbios_info->use);
	debug_printf_trace("smbios_info->memory_error_correction=%d.", smbios_info->memory_error_correction);
	debug_printf_trace("smbios_info->maximum_capacity=%lu.", __mk_4uint8v_uint32(smbios_info->maximum_capacity));
	debug_printf_trace("smbios_info->memory_error_information_handle=0x%Xh.", __mk_2uint8v_uint16(smbios_info->memory_error_information_handle));
	debug_printf_trace("smbios_info->number_memory_devices=%u.", __mk_2uint8v_uint16(smbios_info->number_memory_devices));
	debug_printf_trace("smbios_info->extended_maximum_capacity=%llu.", __mk_8uint8v_uint64(smbios_info->extended_maximum_capacity));

	memset(physmemarray, 0, sizeof(*physmemarray));

	physmemarray->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);
	const char* text_description = NULL;

#define STRUCTURE_REFER "in the Physical Memory Array Structure"

	if ( smbios_version >= 0x0201 ) {

		/* Maximum capacity */
		assert ( sizeof(physmemarray->maximum_capacity) >= sizeof(smbios_info->maximum_capacity) );
		memcpy(&physmemarray->maximum_capacity, smbios_info->maximum_capacity, sizeof(smbios_info->maximum_capacity));
		/* If the capacity is not represented in this field, then this field contains 8000 0000h and
		 * the Extended Maximum Capacity field should be used */
		if ( physmemarray->maximum_capacity < 0x80000000 ) {
			assert ( !__ulong_check_for_multiplication_overflow(physmemarray->maximum_capacity, Size_1KiB) );
			physmemarray->maximum_capacity *= Size_1KiB;
		} else {
			physmemarray->maximum_capacity = 0;
			assert ( sizeof(physmemarray->maximum_capacity) >= sizeof(smbios_info->extended_maximum_capacity) );
			memcpy(&physmemarray->maximum_capacity, smbios_info->extended_maximum_capacity,
					 sizeof(smbios_info->extended_maximum_capacity));
		}

		/* Number of memory devices */
		memcpy(&physmemarray->nr_memory_devices, smbios_info->number_memory_devices, sizeof(physmemarray->nr_memory_devices));

		physmemarray->location = smbios_info->location;

		switch ( physmemarray->location ) {

		case __SMBIOS_memory_array_location_System_Board:			text_description = "System Board"; break;
		case __SMBIOS_memory_array_location_ISA_Addon:				text_description = "ISA Addon Card"; break;
		case __SMBIOS_memory_array_location_EISA_Addon:				text_description = "EISA Addon Card"; break;
		case __SMBIOS_memory_array_location_PCI_Addon:				text_description = "PCI Addon Card"; break;
		case __SMBIOS_memory_array_location_MCA_Addon:				text_description = "MCA Addon Card"; break;
		case __SMBIOS_memory_array_location_PCMCIA_Addon:			text_description = "PCMCIA Addon Card"; break;
		case __SMBIOS_memory_array_location_Proprietary:			text_description = "Proprietary Card"; break;
		case __SMBIOS_memory_array_location_NuBus:					text_description = "NuBus Card"; break;
		case __SMBIOS_memory_array_location_PC98_C20_Addon:		text_description = "PC98/C20 Addon Card"; break;
		case __SMBIOS_memory_array_location_PC98_C24_Addon:		text_description = "PC98/C24 Addon Card"; break;
		case __SMBIOS_memory_array_location_PC98_E_Addon:			text_description = "PC98/E Addon Card"; break;
		case __SMBIOS_memory_array_location_PC98_Localbus_Addon:	text_description = "PC98/Localbus"; break;
		case __SMBIOS_memory_array_location_CXL_Flexbus_Addon:	text_description = "CXL Flexbus"; break;

		case __SMBIOS_memory_array_location_Other:
		case __SMBIOS_memory_array_location_Unknown:
			break;

		case __SMBIOS_memory_array_location_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_PMA_Invalid_Location))));
			break;

		} /* switch */

		physmemarray->location_text_description = text_description;
		text_description = NULL;

		physmemarray->function = smbios_info->use;

		switch ( physmemarray->function ) {

		case __SMBIOS_memory_array_function_System_Memory:		text_description = "System Memory"; break;
		case __SMBIOS_memory_array_function_Video_Memory:		text_description = "Video Memory"; break;
		case __SMBIOS_memory_array_function_Flash_Memory:		text_description = "Flash Memory"; break;
		case __SMBIOS_memory_array_function_Nonvolatile_RAM:	text_description = "Nonvolatile RAM"; break;
		case __SMBIOS_memory_array_function_Cache_Memory:		text_description = "Cache Memory"; break;

		case __SMBIOS_memory_array_function_Other:
		case __SMBIOS_memory_array_function_Unknown:
			break;

		case __SMBIOS_memory_array_function_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_PMA_Invalid_Function))));
			break;

		} /* switch */

		physmemarray->function_text_description = text_description;
		text_description = NULL;

		physmemarray->memory_error_correction = smbios_info->memory_error_correction;

		switch ( physmemarray->memory_error_correction ) {

		case __SMBIOS_memory_array_error_correction_Parity:			text_description = "Parity"; break;
		case __SMBIOS_memory_array_error_correction_Singlebit_ECC:	text_description = "Singlebit ECC"; break;
		case __SMBIOS_memory_array_error_correction_Multibit_ECC:	text_description = "Multibit EC"; break;
		case __SMBIOS_memory_array_error_correction_CRC:				text_description = "CRC"; break;
		case __SMBIOS_memory_array_error_correction_None:				text_description = "None"; break;

		case __SMBIOS_memory_array_error_correction_Other:
		case __SMBIOS_memory_array_error_correction_Unknown:
			break;

		case __SMBIOS_memory_array_error_correction_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_PMA_Invalid_Error_Correction))));
			break;

		} /* switch */

		physmemarray->error_correction_text_description = text_description;
	}

	debug_printf_trace("physmemarray->location=%d.", physmemarray->location);
	debug_printf_trace("physmemarray->function=%d.", physmemarray->function);
	debug_printf_trace("physmemarray->memory_error_correction=%d.", physmemarray->memory_error_correction);
	debug_printf_trace("physmemarray->maximum_capacity=%zu.", physmemarray->maximum_capacity);
	debug_printf_trace("physmemarray->nr_memory_devices=%u.", physmemarray->nr_memory_devices);
	debug_printf_trace("physmemarray->location_text_description=‘%s’.", physmemarray->location_text_description);
	debug_printf_trace("physmemarray->function_text_description=‘%s’.", physmemarray->function_text_description);
	debug_printf_trace("physmemarray->error_correction_text_description=‘%s’.", physmemarray->error_correction_text_description);

#undef STRUCTURE_REFER

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __smbios_parse_Memory_Device_Structure
 * Description   : Parse the SMBIOS Memory Device (type 17) Structure @smbios_info into @memory_device.
 **********************************************************************************************************************/

extern status_t
__smbios_parse_Memory_Device_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
													 const __subsystem_SMBIOS_Structure_Memory_Device_t *const smbios_info,
													 __subsystem_SMBIOS_Memory_Device_t *const memory_device)
{

	debug_printf_function_trace("smbios=%p,smbios_info=%p,memory_device=%p", smbios, smbios_info, memory_device);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( memory_device != NULL );

//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_PMA_Handle, "Invalid handle to Physical Memory Array structure");
//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_MEI_Handle, "Invalid handle to Memory Error Information structure");
//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Total_Width, "Total width in bits is invalid");
//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Data_Width, "Invalid datawidth");
	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Form_Factor, "The form factor is unrecognized");
	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Type, "The memory type is unrecognized");
//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Type_Detail, "The memory type detail is unrecognized");
//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Speed, "Invalid memory speed");
	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Technology, "The memory technology is unrecognized");
//	define_function_error(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Mode, "Invalid memory mode");
	define_function_error(__SMBIOS_status_X_Memory_Device_Device_Locator_String_Not_Found, "Device locator string could not be found");
	define_function_error(__SMBIOS_status_X_Memory_Device_Bank_Locator_String_Not_Found, "Bank locator string could not be found");
	define_function_error(__SMBIOS_status_X_Memory_Device_Manufacturer_String_Not_Found, "Manufacturer name string could not be found");
	define_function_error(__SMBIOS_status_X_Memory_Device_Serial_Number_String_Not_Found, "Serial number string could not be found");
	define_function_error(__SMBIOS_status_X_Memory_Device_Part_Number_String_Not_Found, "Part number string could not be found");
	define_function_error(__SMBIOS_status_X_Memory_Device_Asset_Tag_String_Not_Found, "Asset tag string could not be found");
	define_function_error(__SMBIOS_status_X_Memory_Device_Firmware_Version_String_Not_Found, "Firmware version string could not be found");

	debug_printf_trace("smbios_info->size=%zu(%Xh).", smbios_info->size, smbios_info->size);
	debug_printf_trace("smbios_info->total_width=%u.", smbios_info->total_width);
	debug_printf_trace("smbios_info->data_width=%u.", smbios_info->data_width);
	debug_printf_trace("smbios_info->form_factor=%d.", smbios_info->form_factor);
	debug_printf_trace("smbios_info->device_set=%u.", smbios_info->device_set);
	debug_printf_trace("smbios_info->device_locator_string_index=%u.", smbios_info->device_locator_string_index);
	debug_printf_trace("smbios_info->bank_locator_string_index=%u.", smbios_info->bank_locator_string_index);
	debug_printf_trace("smbios_info->memory_type=%u.", smbios_info->memory_type);
	debug_printf_trace("smbios_info->type_detail=%Xh.", __mk_2uint8v_uint16(smbios_info->type_detail));
	debug_printf_trace("smbios_info->speed=%u.", __mk_2uint8v_uint16(smbios_info->speed));
	debug_printf_trace("smbios_info->manufacturer_string_index=%u.", smbios_info->manufacturer_string_index);
	debug_printf_trace("smbios_info->serial_number_string_index=%u.", smbios_info->serial_number_string_index);
	debug_printf_trace("smbios_info->asset_tag_string_index=%u.", smbios_info->asset_tag_string_index);
	debug_printf_trace("smbios_info->part_number_string_index=%u.", smbios_info->part_number_string_index);
	debug_printf_trace("smbios_info->attributes=%u.", smbios_info->attributes);
	debug_printf_trace("smbios_info->extended_size=%u.", __mk_4uint8v_uint32(smbios_info->extended_size));
	debug_printf_trace("smbios_info->configured_memory_speed=%u.", __mk_2uint8v_uint16(smbios_info->configured_memory_speed));
	debug_printf_trace("smbios_info->minimum_voltage=%u.", smbios_info->minimum_voltage);
	debug_printf_trace("smbios_info->maximum_voltage=%u.", smbios_info->maximum_voltage);
	debug_printf_trace("smbios_info->configured_voltage=%u.", smbios_info->configured_voltage);
	debug_printf_trace("smbios_info->memory_technology=%u.", smbios_info->memory_technology);
	debug_printf_trace("smbios_info->memory_operating_mode_capability=%Xh.", __mk_2uint8v_uint16(smbios_info->memory_operating_mode_capability));
	debug_printf_trace("smbios_info->firmware_version_string_index=%u.", smbios_info->firmware_version_string_index);
	debug_printf_trace("smbios_info->module_manufacturer_id=%u.", smbios_info->module_manufacturer_id);
	debug_printf_trace("smbios_info->module_product_id=%u.", smbios_info->module_product_id);
	debug_printf_trace("smbios_info->memory_subsystem_controller_manufacturer_id=%u.", smbios_info->memory_subsystem_controller_manufacturer_id);
	debug_printf_trace("smbios_info->memory_subsystem_controller_product_id=%u.", smbios_info->memory_subsystem_controller_product_id);
	debug_printf_trace("smbios_info->nonvolatile_size=%u.", __mk_8uint8v_uint64(smbios_info->nonvolatile_size));
	debug_printf_trace("smbios_info->volatile_size=%u.", __mk_8uint8v_uint64(smbios_info->volatile_size));
	debug_printf_trace("smbios_info->cache_size=%u.", __mk_8uint8v_uint64(smbios_info->cache_size));
	debug_printf_trace("smbios_info->logical_size=%u.", __mk_8uint8v_uint64(smbios_info->logical_size));
	debug_printf_trace("smbios_info->extended_speed=%u.", smbios_info->extended_speed);
	debug_printf_trace("smbios_info->extended_configured_speed=%u.", smbios_info->extended_configured_speed);

	memset(memory_device, 0, sizeof(*memory_device));

	memory_device->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);

	const char *const strings_table = (char *) smbios_info + smbios_info->header.length;
	unsigned int str_len;
	const char* str;

#define STRUCTURE_REFER "in the Memory Device Structure"

	if ( smbios_version >= 0x0201 ) {

		assert ( !__ulong_check_for_multiplication_overflow(smbios_info->size, Size_1KiB) );
		assert ( !__ulong_check_for_multiplication_overflow(smbios_info->size * Size_1KiB, Size_1KiB ) );

		memory_device->size			= (xsize_t) smbios_info->size * Size_1KiB * ((smbios_info->size & (1U << 15)) ? 1 : Size_1KiB);
		memory_device->memory_type	= smbios_info->memory_type;
		memory_device->total_width	= smbios_info->total_width;
		memory_device->data_width	= smbios_info->data_width;
		memory_device->form_factor	= smbios_info->form_factor;
		memory_device->device_set	= smbios_info->device_set;

		memcpy(&memory_device->memory_type_detail, smbios_info->type_detail, sizeof(smbios_info->type_detail));

		memory_device->memory_type_description = NULL;

		switch ( memory_device->memory_type ) {

		case __SMBIOS_memory_device_memory_type_DRAM:			memory_device->memory_type_description = "DRAM"; break;
		case __SMBIOS_memory_device_memory_type_EDRAM:			memory_device->memory_type_description = "EDRAM"; break;
		case __SMBIOS_memory_device_memory_type_VRAM:			memory_device->memory_type_description = "VRAM"; break;
		case __SMBIOS_memory_device_memory_type_SRAM:			memory_device->memory_type_description = "SRAM"; break;
		case __SMBIOS_memory_device_memory_type_RAM:				memory_device->memory_type_description = "RAM"; break;
		case __SMBIOS_memory_device_memory_type_ROM:				memory_device->memory_type_description = "ROM"; break;
		case __SMBIOS_memory_device_memory_type_FLASH:			memory_device->memory_type_description = "Flash"; break;
		case __SMBIOS_memory_device_memory_type_EEPROM:			memory_device->memory_type_description = "EEPROM"; break;
		case __SMBIOS_memory_device_memory_type_FEPROM:			memory_device->memory_type_description = "FEPROM"; break;
		case __SMBIOS_memory_device_memory_type_EPROM:			memory_device->memory_type_description = "EPROM"; break;
		case __SMBIOS_memory_device_memory_type_CDRAM:			memory_device->memory_type_description = "CDRAM"; break;
		case __SMBIOS_memory_device_memory_type_3DRAM:			memory_device->memory_type_description = "3DRAM"; break;
		case __SMBIOS_memory_device_memory_type_SDRAM:			memory_device->memory_type_description = "SDRAM"; break;
		case __SMBIOS_memory_device_memory_type_SGRAM:			memory_device->memory_type_description = "SGRAM"; break;
		case __SMBIOS_memory_device_memory_type_RDRAM:			memory_device->memory_type_description = "RDRAM"; break;
		case __SMBIOS_memory_device_memory_type_DDR:				memory_device->memory_type_description = "SDRAM DDR"; break;
		case __SMBIOS_memory_device_memory_type_DDR2:			memory_device->memory_type_description = "SDRAM DDR2"; break;
		case __SMBIOS_memory_device_memory_type_DDR2_FBDIMM:	memory_device->memory_type_description = "SDRAM DDR2-FB-DIMM"; break;
		case __SMBIOS_memory_device_memory_type_DDR3:			memory_device->memory_type_description = "SDRAM DDR3"; break;
		case __SMBIOS_memory_device_memory_type_FBD2:			memory_device->memory_type_description = "FBD2"; break;
		case __SMBIOS_memory_device_memory_type_DDR4:			memory_device->memory_type_description = "SDRAM DDR4"; break;
		case __SMBIOS_memory_device_memory_type_LPDDR:			memory_device->memory_type_description = "SDRAM LPDDR"; break;
		case __SMBIOS_memory_device_memory_type_LPDDR2:			memory_device->memory_type_description = "SDRAM LPDDR2"; break;
		case __SMBIOS_memory_device_memory_type_LPDDR3:			memory_device->memory_type_description = "SDRAM LPDDR3"; break;
		case __SMBIOS_memory_device_memory_type_LPDDR4:			memory_device->memory_type_description = "SDRAM LPDDR4"; break;
		case __SMBIOS_memory_device_memory_type_Logical_Nonvolatile:	memory_device->memory_type_description = "Logical Nonvolatile"; break;
		case __SMBIOS_memory_device_memory_type_HBM:				memory_device->memory_type_description = "HBM"; break;
		case __SMBIOS_memory_device_memory_type_HBM2:			memory_device->memory_type_description = "HBM2"; break;

		case __SMBIOS_memory_device_memory_type_Other:
		case __SMBIOS_memory_device_memory_type_Unknown:
			break;

		case __SMBIOS_memory_device_memory_type_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Type))));
			break;

		} /* switch Memory Type */

		memory_device->memory_technology_description = NULL;

		switch ( memory_device->memory_technology ) {

		case __SMBIOS_memory_device_memory_technology_DRAM:			memory_device->memory_technology_description = "DRAM"; break;
		case __SMBIOS_memory_device_memory_technology_NVDIMM_N:		memory_device->memory_technology_description = "NVDIMM-N"; break;
		case __SMBIOS_memory_device_memory_technology_NVDIMM_F:		memory_device->memory_technology_description = "NVDIMM-F"; break;
		case __SMBIOS_memory_device_memory_technology_NVDIMM_P:		memory_device->memory_technology_description = "NVDIMM-P"; break;
		case __SMBIOS_memory_device_memory_technology_Intel_Optane:	memory_device->memory_technology_description = "Intel(R) Optane(TM) DC Persistent"; break;

		case __SMBIOS_memory_device_memory_technology_Other:
		case __SMBIOS_memory_device_memory_technology_Unknown:
			break;

		case __SMBIOS_memory_device_memory_technology_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Invalid_Memory_Technology))));
			break;

		} /* switch Memory Technology */

		memory_device->form_factor_description = NULL;

		switch ( memory_device->form_factor ) {

		case __SMBIOS_memory_device_form_factor_SIMM:			memory_device->form_factor_description = "SIMM"; break;
		case __SMBIOS_memory_device_form_factor_SIP:				memory_device->form_factor_description = "SIP"; break;
		case __SMBIOS_memory_device_form_factor_Chip:			memory_device->form_factor_description = "Chip"; break;
		case __SMBIOS_memory_device_form_factor_DIP:				memory_device->form_factor_description = "DIP"; break;
		case __SMBIOS_memory_device_form_factor_ZIP:				memory_device->form_factor_description = "ZIP"; break;
		case __SMBIOS_memory_device_form_factor_Proprietary:	memory_device->form_factor_description = "Proprietary"; break;
		case __SMBIOS_memory_device_form_factor_DIMM:			memory_device->form_factor_description = "DIMM"; break;
		case __SMBIOS_memory_device_form_factor_TSOP:			memory_device->form_factor_description = "TSOP"; break;
		case __SMBIOS_memory_device_form_factor_Row_of_Chips:	memory_device->form_factor_description = "Chips Row"; break;
		case __SMBIOS_memory_device_form_factor_RIMM:			memory_device->form_factor_description = "RIMM"; break;
		case __SMBIOS_memory_device_form_factor_SODIMM:			memory_device->form_factor_description = "SODIMM"; break;
		case __SMBIOS_memory_device_form_factor_SRIMM:			memory_device->form_factor_description = "SRIMM"; break;
		case __SMBIOS_memory_device_form_factor_FBDIMM:			memory_device->form_factor_description = "FB-DIMM"; break;
		case __SMBIOS_memory_device_form_factor_Die:				memory_device->form_factor_description = "Die"; break;

		case __SMBIOS_memory_device_form_factor_Other:
		case __SMBIOS_memory_device_form_factor_Unknown:
			break;

		case __SMBIOS_memory_device_form_factor_Invalid:
		default:
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Invalid_Form_Factor))));
			break;

		} /* switch Form Factor */

		/* Search for and replicate the Device Locator string */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->device_locator_string_index, &str_len);
		if ( str && str[0] != '\0' ) memory_device->device_locator_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Device_Locator_String_Not_Found))));

		/* Search for and replicate the Bank Locator string */
		str = search_Structure_strings_table(smbios, strings_table, smbios_info->bank_locator_string_index, &str_len);
		if ( str && str[0] != '\0' ) memory_device->bank_locator_string = filter_and_strdup(str);
		else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
				_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Bank_Locator_String_Not_Found))));

		if ( smbios_version >= 0x0203 ) {
			memcpy(&memory_device->maximum_speed, smbios_info->speed, sizeof(smbios_info->speed));
			memcpy(&memory_device->configured_memory_speed, smbios_info->configured_memory_speed,
					 sizeof(smbios_info->configured_memory_speed));

			/* Search for and replicate the Manufacturer Name string */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->manufacturer_string_index, &str_len);
			if ( str && str[0] != '\0' ) memory_device->manufacturer_name_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Manufacturer_String_Not_Found))));

			/* Search for and replicate the Serial Number string */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->serial_number_string_index, &str_len);
			if ( str && str[0] != '\0' ) memory_device->serial_number_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Serial_Number_String_Not_Found))));

			/* Search for and replicate the Part Number string */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->part_number_string_index, &str_len);
			if ( str && str[0] != '\0' ) memory_device->part_number_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Part_Number_String_Not_Found))));

			/* Search for and replicate the Asset Tag string */
			str = search_Structure_strings_table(smbios, strings_table, smbios_info->asset_tag_string_index, &str_len);
			if ( str && str[0] != '\0' ) memory_device->asset_tag_string = filter_and_strdup(str);
			else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
					_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Asset_Tag_String_Not_Found))));

			if ( smbios_version >= 0x0206 ) {

				memory_device->attributes_bitmask = smbios_info->attributes;

				if ( smbios_version >= 0x0207 ) {

					/* If the size is 32 GB-1 MB or greater, the field value is 7FFFh and the
					 * actual size is stored in the Extended Size field. */
					if ( smbios_info->size == 0x7fff ) {
						memcpy(&memory_device->size, smbios_info->extended_size, sizeof(smbios_info->extended_size));
						memcpy(&memory_device->configured_memory_speed, smbios_info->configured_memory_speed,
								 sizeof(smbios_info->configured_memory_speed));
					}

					if ( smbios_version >= 0x0208 ) {

						memory_device->minimum_voltage		= smbios_info->minimum_voltage;
						memory_device->maximum_voltage		= smbios_info->maximum_voltage;
						memory_device->configured_voltage	= smbios_info->configured_voltage;

						if ( smbios_version >= 0x0302 ) {
							memory_device->module_manufacturer_id = smbios_info->module_manufacturer_id;
							memory_device->module_product_id = smbios_info->module_product_id;
							memory_device->memory_subsystem_controller_manufacturer_id =
								smbios_info->memory_subsystem_controller_manufacturer_id;
							memory_device->memory_subsystem_controller_product_id = smbios_info->memory_subsystem_controller_product_id;
							memory_device->memory_technology = smbios_info->memory_technology;
							memcpy(&memory_device->memory_operating_mode_capability, smbios_info->memory_operating_mode_capability,
									 sizeof(smbios_info->memory_operating_mode_capability));

							memcpy(&memory_device->memory_nonvolatile_size, smbios_info->nonvolatile_size,
									 sizeof(smbios_info->nonvolatile_size));
							memcpy(&memory_device->memory_volatile_size, smbios_info->volatile_size, sizeof(smbios_info->volatile_size));
							memcpy(&memory_device->memory_cache_size, smbios_info->cache_size, sizeof(smbios_info->cache_size));
							memcpy(&memory_device->memory_logical_size, smbios_info->logical_size, sizeof(smbios_info->logical_size));

							/* Search for and replicate the Part Number string */
							str = search_Structure_strings_table(smbios, strings_table, smbios_info->part_number_string_index, &str_len);
							if ( str && str[0] != '\0' ) memory_device->firmware_version_string = filter_and_strdup(str);
							else syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s " STRUCTURE_REFER ".", SMBIOS,
									_status_description(function_error_reference(__SMBIOS_status_X_Memory_Device_Firmware_Version_String_Not_Found))));
							if ( smbios_version >= 0x0303 ) {
								memory_device->maximum_speed = smbios_info->extended_speed;
								memory_device->configured_memory_speed = smbios_info->extended_configured_speed;
							}	/* v3.3+ */
						}	/* v3.2+ */
					}	/* v2.8+ */
				} /* v2.7+ */
			} /* v2.6+ */
		} /* v2.3+ */
	} /* v2.1+ */

	debug_printf_trace("memory_device->size=%zu.", memory_device->size);
	debug_printf_trace("memory_device->total_width=%zu.", memory_device->total_width);
	debug_printf_trace("memory_device->data_width=%zu.", memory_device->data_width);
	debug_printf_trace("memory_device->maximum_speed=%lu.", memory_device->maximum_speed);
	debug_printf_trace("memory_device->configured_memory_speed=%lu.", memory_device->configured_memory_speed);
	debug_printf_trace("memory_device->form_factor=%d.", memory_device->form_factor);
	debug_printf_trace("memory_device->memory_type=%d.", memory_device->memory_type);
	debug_printf_trace("memory_device->memory_type_detail=%Xh.", memory_device->memory_type_detail);
	debug_printf_trace("memory_device->memory_technology=%d.", memory_device->memory_technology);
	debug_printf_trace("memory_device->memory_operating_mode_capability=%Xh.", memory_device->memory_operating_mode_capability);
	debug_printf_trace("memory_device->attributes_bitmask=%lXh.", memory_device->attributes_bitmask);
	debug_printf_trace("memory_device->minimum_voltage=%u.", memory_device->minimum_voltage);
	debug_printf_trace("memory_device->maximum_voltage=%u.", memory_device->maximum_voltage);
	debug_printf_trace("memory_device->configured_voltage=%u.", memory_device->configured_voltage);
	debug_printf_trace("memory_device->device_set=%u.", memory_device->device_set);
	debug_printf_trace("memory_device->module_manufacturer_id=%Xh.", memory_device->module_manufacturer_id);
	debug_printf_trace("memory_device->module_product_id=%Xh.", memory_device->module_product_id);
	debug_printf_trace("memory_device->memory_subsystem_controller_manufacturer_id=%Xh.",
		memory_device->memory_subsystem_controller_manufacturer_id);
	debug_printf_trace("memory_device->memory_subsystem_controller_product_id=%Xh.",
		memory_device->memory_subsystem_controller_product_id);
	debug_printf_trace("memory_device->memory_type_description=‘%s’.", memory_device->memory_type_description);
	debug_printf_trace("memory_device->memory_technology_description=‘%s’.", memory_device->memory_technology_description);
	debug_printf_trace("memory_device->form_factor_description=‘%s’.", memory_device->form_factor_description);
	debug_printf_trace("memory_device->device_locator_string=‘%s’.", memory_device->device_locator_string);
	debug_printf_trace("memory_device->bank_locator_string=‘%s’.", memory_device->bank_locator_string);
	debug_printf_trace("memory_device->manufacturer_name_string=‘%s’.", memory_device->manufacturer_name_string);
	debug_printf_trace("memory_device->serial_number_string=‘%s’.", memory_device->serial_number_string);
	debug_printf_trace("memory_device->part_number_string=‘%s’.", memory_device->part_number_string);
	debug_printf_trace("memory_device->asset_tag_string=‘%s’.", memory_device->asset_tag_string);
	debug_printf_trace("memory_device->firmware_version_string=‘%s’.", memory_device->firmware_version_string);
	debug_printf_trace("memory_device->memory_nonvolatile_size=%llu.", memory_device->memory_nonvolatile_size);
	debug_printf_trace("memory_device->memory_volatile_size=%llu.", memory_device->memory_volatile_size);
	debug_printf_trace("memory_device->memory_cache_size=%llu.", memory_device->memory_cache_size);
	debug_printf_trace("memory_device->memory_logical_size=%llu.", memory_device->memory_logical_size);

	return SUCCESS;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function name : __smbios_parse_Memory_Array_Mapped_Address_Structure
 * Description   : Parse the SMBIOS Memory Array Mapped Address (Type 19) Structure @smbios_info into @memarray_mapping.
 ************************************************************************************************************************/

extern status_t
__smbios_parse_Memory_Array_Mapped_Address_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
															const __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t *const smbios_info,
																   __subsystem_SMBIOS_Memory_Array_Mapped_Address_t *const memarray_addrmapping)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,memarray_mapping=%p", smbios, smbios_info, memarray_addrmapping);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( memarray_addrmapping != NULL );

	function_precondition ( sizeof(memarray_addrmapping->starting_address) >= sizeof(smbios_info->extended_starting_address) );
	function_precondition ( sizeof(memarray_addrmapping->ending_address) >= sizeof(smbios_info->extended_ending_address) );

	debug_printf_trace("smbios_info->starting_address=%lXh.", smbios_info->starting_address);
	debug_printf_trace("smbios_info->ending_address=%lXh.", smbios_info->ending_address);
	debug_printf_trace("smbios_info->memory_array_handle=%Xh.", smbios_info->memory_array_handle);
	debug_printf_trace("smbios_info->partition_width=%u.", smbios_info->partition_width);
	debug_printf_trace("smbios_info->extended_starting_address=%llX.", smbios_info->extended_starting_address);
	debug_printf_trace("smbios_info->extended_ending_address=%llX.", smbios_info->extended_ending_address);

	memset(memarray_addrmapping, 0, sizeof(*memarray_addrmapping));

	memarray_addrmapping->structure = smbios_info;

	const unsigned int smbios_version = SMBIOS_VERSION(smbios);

	if ( smbios_version >= 0x0201 ) {

		assert ( !__ulong_check_for_multiplication_overflow(smbios_info->starting_address, Size_1KiB) );

		memarray_addrmapping->starting_address	= (phys_xaddr_t)
			smbios_info->starting_address * (smbios_info->starting_address == 0xFFFFFFFF ? 1ULL: Size_1KiB);

		assert ( !__ulong_check_for_multiplication_overflow(smbios_info->ending_address, Size_1KiB) );

		memarray_addrmapping->ending_address	= (phys_xaddr_t)
			smbios_info->ending_address * (smbios_info->ending_address == 0xFFFFFFFF ? 1ULL : Size_1KiB);

		memarray_addrmapping->partition_width	= smbios_info->partition_width;

		if ( smbios_version >= 0x0207 ) {
			if ( smbios_info->starting_address == 0xFFFFFFFF ) {
				memarray_addrmapping->starting_address = 0;
				memcpy(&memarray_addrmapping->starting_address, smbios_info->extended_starting_address,
						 sizeof(smbios_info->extended_starting_address));
			}
			if ( smbios_info->ending_address == 0xFFFFFFFF ) {
				memarray_addrmapping->ending_address = 0;
				memcpy(&memarray_addrmapping->ending_address, smbios_info->extended_ending_address,
						 sizeof(smbios_info->extended_ending_address));
			}
		} /* v2.7+ */
	} /* v2.1+ */

	debug_printf_trace("memarray_addrmapping->starting_address=%llXh.", memarray_addrmapping->starting_address);
	debug_printf_trace("memarray_addrmapping->ending_address=%llXh.", memarray_addrmapping->ending_address);
	debug_printf_trace("memarray_addrmapping->partition_width=%u.", memarray_addrmapping->partition_width);

	return SUCCESS;
}

/* ________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function name : __smbios_parse_Memory_Device_Mapped_Address_Structure
 * Description   : Parse the SMBIOS Memory Device Mapped Address (Type 20) Structure @smbios_info into @memdevice_mapping.
 **************************************************************************************************************************/

extern status_t
__smbios_parse_Memory_Device_Mapped_Address_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
															 const __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t *const smbios_info,
																	 __subsystem_SMBIOS_Memory_Device_Mapped_Address_t *const memdevice_addrmapping)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,memdevice_addrmapping=%p", smbios, smbios_info, memdevice_addrmapping);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( memdevice_addrmapping != NULL );

	debug_printf_trace("smbios_info->starting_address=%lXh.", smbios_info->starting_address);
	debug_printf_trace("smbios_info->ending_address=%lXh.", smbios_info->ending_address);
	debug_printf_trace("smbios_info->memory_device_handle=%Xh.", smbios_info->memory_device_handle);
	debug_printf_trace("smbios_info->memory_array_mapped_address_handle=%Xh.", smbios_info->memory_array_mapped_address_handle);
	debug_printf_trace("smbios_info->partition_row_position=%u.", smbios_info->partition_row_position);
	debug_printf_trace("smbios_info->interleave_position=%u.", smbios_info->interleave_position);
	debug_printf_trace("smbios_info->interleaved_data_depth=%u.", smbios_info->interleaved_data_depth);
	debug_printf_trace("smbios_info->extended_starting_address=%llX.", smbios_info->extended_starting_address);
	debug_printf_trace("smbios_info->extended_ending_address=%llX.", smbios_info->extended_ending_address);

	memset(memdevice_addrmapping, 0, sizeof(*memdevice_addrmapping));

	memdevice_addrmapping->structure = smbios_info;

	return SUCCESS;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_parse_System_Boot_Information_Structure
 * Description   : Parse the SMBIOS System Boot Information (type 32) Structure @smbios_info into @sysboot_info.
 *******************************************************************************************************************/

extern status_t
__smbios_parse_System_Boot_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
																  const __subsystem_SMBIOS_Structure_System_Boot_Information_t *const smbios_info,
																  __subsystem_SMBIOS_System_Boot_Information_t *const sysboot_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,sysboot_info=%p", smbios, smbios_info, sysboot_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( sysboot_info != NULL );

	memset(sysboot_info, 0, sizeof(*sysboot_info));

	sysboot_info->structure = smbios_info;

	if ( smbios_info->header.length < sizeof(__subsystem_SMBIOS_Structure_System_Boot_Information_t) ) {
		define_function_error(__SMBIOS_status_X_System_Boot_Information_Structure_Corrupted,
									 "System Boot Information Structure is corrupted (length is too small)");
		return function_error_reference(__SMBIOS_status_X_System_Boot_Information_Structure_Corrupted);
	}

	sysboot_info->nr_entries = smbios_info->header.length - sizeof(__subsystem_SMBIOS_Structure_System_Boot_Information_t);

	if ( sysboot_info->nr_entries == 0 ) {
		define_function_error(__SMBIOS_status_X_System_Boot_Information_Boot_Status_Not_Found,
									 "System Boot Information Structure is missing Boot Status");
		return function_error_reference(__SMBIOS_status_X_System_Boot_Information_Boot_Status_Not_Found);
	}

	__subsystem_SMBIOS_System_Boot_status_t* boot_status = NULL;

	if ( unlikely ( __check_for_multiplication_overflow(sysboot_info->nr_entries, sizeof(*sysboot_info->tbl_boot_status)) ) )
		return __sys_Status_ERROR_Overflow;

	if ( sysboot_info->nr_entries == 1 )
		boot_status = &sysboot_info->boot_status;
	else
		sysboot_info->tbl_boot_status =
			boot_status = kmemallocate(sysboot_info->nr_entries * sizeof(*sysboot_info->tbl_boot_status));

	if ( unlikely ( boot_status == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	for ( unsigned int entry_i = 0; entry_i < sysboot_info->nr_entries; ++entry_i ) {

		boot_status[entry_i].status_code = smbios_info->boot_status[entry_i];

		const char* status_descr = NULL;

		switch ( boot_status[entry_i].status_code ) {

		case __SMBIOS_system_boot_status_OK:									status_descr = "No errors detected"; break;
		case __SMBIOS_system_boot_status_No_Bootable_Media:				status_descr = "No bootable media"; break;
		case __SMBIOS_system_boot_status_OS_Load_Failed:					status_descr = "OS failed to load"; break;
		case __SMBIOS_system_boot_status_FW_HW_Failure:						status_descr = "FW-detected hardware failure"; break;
		case __SMBIOS_system_boot_status_OS_HW_Failure:						status_descr = "OS-detected hardware failure"; break;
		case __SMBIOS_system_boot_status_User_Boot:							status_descr = "User requested boot"; break;
		case __SMBIOS_system_boot_status_System_Security_Violation:		status_descr = "System security violation"; break;
		case __SMBIOS_system_boot_status_Previously_Requested_Image:	status_descr = "Previously-requested Image"; break;
		case __SMBIOS_system_boot_status_System_Watchdog_Expired:		status_descr = "System watchdog timer expired"; break;

		default:
			if ( boot_status[entry_i].status_code >= __SMBIOS_system_boot_status_Vendor_OEM_Specific_START
					&& boot_status[entry_i].status_code <= __SMBIOS_system_boot_status_Vendor_OEM_Specific_END )
				status_descr = "Vendor OEM specific";
			else if ( boot_status[entry_i].status_code >= __SMBIOS_system_boot_status_Product_Specific_START
					&& boot_status[entry_i].status_code <= __SMBIOS_system_boot_status_Product_Specific_END )
				status_descr = "Product specific";
			break;

		} /* switch */

		boot_status[entry_i].status_description = status_descr;

	} /* for */

#ifdef FUNCTION_TRACE
	if ( sysboot_info->nr_entries > 1 )
		debug_printf_trace("sysboot_info->tbl_boot_status=%p.", sysboot_info->tbl_boot_status);
	debug_printf_trace("sysboot_info->nr_entries=%u.", sysboot_info->nr_entries);
	for ( unsigned int entry_i = 0; entry_i < sysboot_info->nr_entries; ++entry_i ) {
		debug_printf_trace("sysboot_info->boot_status[%u].status_code=%u.", entry_i, boot_status[entry_i].status_code);
		debug_printf_trace("sysboot_info->boot_status[%u].status_description=‘%s’.", entry_i, boot_status[entry_i].status_description);
	}
#endif /* FUNCTION_TRACE */

	return SUCCESS;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_parse_IPMI_Device_Information_Structure
 * Description   : Parse the SMBIOS IPMI Device Information (type 39) Structure @smbios_info into @ipmidev_info.
 *******************************************************************************************************************/

extern status_t
__smbios_parse_IPMI_Device_Information_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios,
																  const __subsystem_SMBIOS_Structure_IPMI_Device_Information_t *const smbios_info,
																  __subsystem_SMBIOS_IPMI_Device_Information_t *const ipmidevice_info)
{
	debug_printf_function_trace("smbios=%p,smbios_info=%p,ipmidevice_info=%p", smbios, smbios_info, ipmidevice_info);

	function_precondition ( smbios != NULL );
	function_precondition ( smbios_info != NULL );
	function_precondition ( ipmidevice_info != NULL );

	debug_printf_trace("smbios_info->interface_type=%u.", smbios_info->interface_type);
	debug_printf_trace("smbios_info->ipmi_specification_revision=%Xh.", smbios_info->ipmi_specification_revision);
	debug_printf_trace("smbios_info->i2c_slave_address=%Xh.", smbios_info->i2c_slave_address);
	debug_printf_trace("smbios_info->nv_storage_device_address=%Xh.", smbios_info->nv_storage_device_address);
	debug_printf_trace("smbios_info->base_address=%Xh.", smbios_info->base_address);
	debug_printf_trace("smbios_info->base_addr_modifier_intr_info=%Xh.", smbios_info->base_addr_modifier_intr_info);
	debug_printf_trace("smbios_info->interrupt_number=%u.", smbios_info->interrupt_number);

	memset(ipmidevice_info, 0, sizeof(*ipmidevice_info));

	ipmidevice_info->structure = smbios_info;

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : search_Structure_strings_table
 * Description   : Search the SMBIOS Structure unformatted string table @strings_table for a specific string
 *                 located at a specific index @string_index and return pointer to the string if found and the
 *                 that string length @out_string_length. Otherwise return NULL.
 * ------------------------------------------------------------------------------------------------------------
 * Notes         : From the DTMF System Management BIOS (SMBIOS) Reference Specification 6.1.3:
 *                 Text strings associated with a given SMBIOS structure are appended directly after the
 *                 formatted portion of the structure. This method of returning string information eliminates
 *                 the need for application software to deal with pointers embedded in the SMBIOS structure.
 *                 Each string is terminated with a null (00h) BYTE and the set of strings is terminated with
 *                 an additional null (00h) BYTE. When the formatted portion of an SMBIOS structure references
 *                 a string, it does so by specifying a non-zero string number within the structure's string-
 *                 set.
 **************************************************************************************************************/

static const char*
search_Structure_strings_table (const __subsystem_SMBIOS_descriptor_t *const smbios, const char *const strings_table,
										  const unsigned int string_index, unsigned int *const out_string_length)
{
	debug_printf_function_trace("smbios=%p,strings_table=%p,string_index=%u,out_string_length=%p",
		smbios, strings_table, string_index, out_string_length);

	function_precondition ( strings_table != NULL );
	function_precondition ( out_string_length != NULL );

	if ( string_index == 0 )	/* according to the spec, string index is 1-based. */
		return NULL;

	/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #3.2:
	 * "The overall size of the structure table is less than or equal to the Structure Table Length
	 * specified by the entry-point structure. */
	const uint8_t *const limiting_address = (uint8_t *) smbios->structures_virtual_address + smbios->structures_table_length;

	function_precondition ( (uint8_t *) strings_table >= (uint8_t *) smbios->structures_virtual_address );
	function_precondition ( (uint8_t *) strings_table <= (uint8_t *) limiting_address );

	const uint8_t* string_start = NULL;
	const uint8_t* string_end = (uint8_t *) strings_table;

	unsigned int stridx;

	for ( stridx = 1;
			stridx <= string_index && string_start <= limiting_address && string_end <= limiting_address;
			++stridx )
	{
		string_start = string_end;
		string_end = string_start;

		while ( string_end <= limiting_address && *string_end != '\0' )
			string_end++;

		if ( string_end >= limiting_address )
			return NULL;

		if ( *++string_end == '\0' )	{ /* reached the end of the strings table (@strings_table) ? */
			if ( stridx != string_index )
				return NULL;
			else
				break;
		}
	}

	if ( string_start == NULL )
		return NULL;

	assert ( string_start != NULL );
	assert ( string_end != NULL );
	assert ( string_end > string_start );

	*out_string_length = string_end - string_start;

	debug_printf_trace("Found the string at index %u at %p.", string_index, string_start);

	function_postcondition ( string_start <= limiting_address );
	function_postcondition ( string_end <= limiting_address );

	return (char *) string_start;
}

static inline const char* filter_and_strdup (const char* smbios_string)
{
	function_precondition ( smbios_string != NULL );

#ifdef ENABLE_SMBIOS_STRING_FILTERING
#	define FILTER_STRING_0 "To be filled by"
#	define FILTER_STRING_1 "Undefined"

	if ( strncasecmp(smbios_string, FILTER_STRING_0, sizeof(FILTER_STRING_0) - 1) == 0 ) return NULL;
//	if ( strncasecmp(smbios_string, FILTER_STRING_1, sizeof(FILTER_STRING_1) - 1) == 0 ) return NULL;

#define MAX_SCAN_LENGTH 128
	unsigned long idx = strnlen(smbios_string, MAX_SCAN_LENGTH);

	while ( idx > 0 && isspace(*(smbios_string + (idx - 1))) )
		idx--;

	if ( idx == 0 )
		return NULL;

	char *const p = strndup(smbios_string, idx + 1);

	if ( p != NULL )
		p[idx] = '\0';

	return p;
#else
	return strdup(smbios_string);
#endif /* ENABLE_SMBIOS_STRING_FILTERING */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
