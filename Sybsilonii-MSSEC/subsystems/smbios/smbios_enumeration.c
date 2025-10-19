
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_enumeration.c                                         **
 **  Description : Enumeration of System Management BIOS (SMBIOS) instrumentation and tables.     **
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

static bool check_valid_smbios_version (unsigned char major, unsigned char minor);

static const void* search_Structure_by_type (const __subsystem_SMBIOS_descriptor_t* smbios, unsigned int type, const void* start);
static const void* search_Structure_by_handle (const __subsystem_SMBIOS_descriptor_t* smbios, unsigned int handle, const void* start);

static inline const void* skip_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios, const void* _structure);

static inline const void*
	search_Nth_Structure_of_type (const __subsystem_SMBIOS_descriptor_t *const smbios, unsigned int Nth, unsigned int type);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _                            //
 //  |  SMBIOS structures enumeration functions implementation (public) |                           //
 //  V                                                                  V                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_SMBIOS_enumerate
 * Description   : Initialize the System Management BIOS (SMBIOS) on supported systems.
 ****************************************************************************************************/

extern status_t
subsystem_SMBIOS_enumerate (__subsystem_SMBIOS_descriptor_t *const smbios,
									 __subsystem_SMBIOS_information_collection_t *const info)
{
	debug_printf_function_trace("smbios=%p,info=%p", smbios, info);

	function_precondition ( smbios != NULL );
	function_precondition ( info != NULL );
	function_precondition ( smbios->structures_virtual_address != NULL );
	function_precondition ( smbios->structures_table_length > 0 );
	function_precondition ( smbios->nr_smbios_structures > 0 );

	syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOS) "Enumerating the SMBIOS Specification v%u.%u %u-Structures Table at %'pap... \n",
		smbios->smbios_major_version, smbios->smbios_minor_version, smbios->nr_smbios_structures, smbios->structures_physical_address);

	/* _______________________________________________________________________________________________
	 * Enumerate system-wide information. */

	status_t status = __smbios_enumerate_system_information_collection(smbios, &info->si_system);

	if ( status != SUCCESS && !_status_is_warning(status) ) {
		syslog_printf_warning(SYSLOG_PRF_PREFIX(SMBIOS) SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(status, "SMBIOS system information enumeration was aborted due to an error."));
		return status;
	}

	/* _______________________________________________________________________________________________
	 * Enumerate memory subsystem information. */

	status = __smbios_enumerate_memory_information_collection(smbios, &info->si_memory);
	if ( status != SUCCESS )
		syslog_printf_warning(SYSLOG_PRF_PREFIX(SMBIOS) SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(status, "SMBIOS memory subsystem information enumeration was aborted due to an error."));

	/* _______________________________________________________________________________________________
	 * Enumerate processor information. */

	status = __smbios_enumerate_Processor_Information(smbios, &info->si_processor, 0);
	if ( status != SUCCESS && !_status_is_warning(status) ) {
		syslog_printf_warning(SYSLOG_PRF_PREFIX(SMBIOS) SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(status, "SMBIOS processor information enumeration was aborted due to an error."));
		/* Close SMBIOS subsystem and release all associated resources */
		return status;
	}

	syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOS) "DONE: Completed enumeration of the SMBIOS Structures Table at %'pap.\n",
		 smbios->structures_physical_address);

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __smbios_enumerate_system_information_collection
 * Description   : Enumerate all the SMBIOS Structures that are related to system information.
 *******************************************************************************************************/

extern status_t
__smbios_enumerate_system_information_collection (__subsystem_SMBIOS_descriptor_t *const smbios,
																  __subsystem_SMBIOS_System_Information_Collection_t *const sysinfo)
{
	debug_printf_function_trace("smbios=%p,sysinfo=%p", smbios, sysinfo);

	function_precondition ( smbios != NULL );
	function_precondition ( sysinfo != NULL );

	if ( !check_valid_smbios_version(smbios->smbios_major_version, smbios->smbios_minor_version) ) {
		define_function_error(__SMBIOS_status_X_Invalid_SMBIOS_Specification_Version,
									 "SMBIOS specification version is not supported (or invalid)");
		return function_error_reference(__SMBIOS_status_X_Invalid_SMBIOS_Specification_Version);
	}

	memset(sysinfo, 0, sizeof(*sysinfo));

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		/* BIOS Information Structure (Type 0) */
		status = __smbios_enumerate_BIOS_Information(smbios, &sysinfo->bios_information);
		/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #4.1:
		 * "Required structures and corresponding data are present" so print a warning if BIOS Information is not present. */
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		/* System Information Structure (Type 1) */
		status = __smbios_enumerate_System_Information(smbios, &sysinfo->system_information);
		/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #4.2:
		 * "Required structures and corresponding data are present" so print a warning if System Information is not present. */
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		/* System Enclosure Information Structure (Type 3) */
		status = __smbios_enumerate_System_Enclosure(smbios, &sysinfo->system_enclosure_information);
		/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #4.3:
		 * "Required structures and corresponding data are present" so print a warning if System Enclosure is not present. */
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		/* Baseboard Information Structure (Type 2) */
		status =__smbios_enumerate_Baseboard_Information(smbios, &sysinfo->baseboard_information);
		if ( status != SUCCESS )
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		/* System Boot Information Structure (Type 32) */
		status = __smbios_enumerate_System_Boot_Information(smbios, &sysinfo->system_boot_information);
		/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #4.11:
		 * "Required structures and corresponding data are present" so print a warning if System Boot Information is not present. */
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		/* System Event Log Structure (Type 15) */
		status = __smbios_enumerate_System_Event_Log(smbios, &sysinfo->system_event_log);
		if ( status != SUCCESS )
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		/* Out-of-Band Remote Access Structure (Type 30) */
		status = __smbios_enumerate_Out_of_Band_Remote_Access(smbios, &sysinfo->OOB_remote_access);
		if ( status != SUCCESS )
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		status = SUCCESS;

	} while (0);

	return status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __smbios_enumerate_memory_information_collection
 * Description   : Enumerate all the SMBIOS Structures that are related to the memory subsystem.
 *******************************************************************************************************/

extern status_t
__smbios_enumerate_memory_information_collection (__subsystem_SMBIOS_descriptor_t *const smbios,
																  __subsystem_SMBIOS_Memory_Information_t *const meminfo)
{
	debug_printf_function_trace("smbios=%p,meminfo=%p", smbios, meminfo);

	function_precondition ( smbios != NULL );
	function_precondition ( meminfo != NULL );

	if ( !check_valid_smbios_version(smbios->smbios_major_version, smbios->smbios_minor_version) ) {
		define_function_error(__SMBIOS_status_X_Invalid_SMBIOS_Specification_Version,
									 "SMBIOS specification version is not supported (or invalid)");
		return function_error_reference(__SMBIOS_status_X_Invalid_SMBIOS_Specification_Version);
	}

	memset(meminfo, 0, sizeof(*meminfo));

	__subsystem_SMBIOS_Physical_Memory_Array_t **const physmemarray_table =
		kmemzallocate(sizeof(*meminfo->physical_memory_array));

	if ( unlikely ( physmemarray_table == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	meminfo->physmem_array_length	= 0;
	meminfo->physical_memory_array = physmemarray_table;

	unsigned int physmemarray_idx = 0;
	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		__subsystem_SMBIOS_Physical_Memory_Array_t *const physmemarray = kmemallocate(sizeof(*physmemarray));

		if ( unlikely ( physmemarray == NULL ) ) {
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		/* Physical Memory Array Structure (Type 16) */
		status = __smbios_enumerate_Physical_Memory_Array(smbios, physmemarray, physmemarray_idx);
		/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #4.7:
		 * "Required structures and corresponding data are present" so print a warning if Physical Memory Array is not present. */
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));

		meminfo->physical_memory_array[physmemarray_idx++] = physmemarray;

		status = SUCCESS;

	} while (0);

	meminfo->physmem_array_length = physmemarray_idx;

	return status;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __smbios_enumerate_BIOS_Information
 * Description   : Enumerate SMBIOS BIOS Information (type 0) Structure.
 ****************************************************************************************************************/

extern status_t
__smbios_enumerate_BIOS_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
												 __subsystem_SMBIOS_BIOS_Information_t *const bios_info)
{
	debug_printf_function_trace("smbios=%p,bios_info=%p", smbios, bios_info);

	function_precondition ( smbios != NULL );
	function_precondition ( bios_info != NULL );

	const __subsystem_SMBIOS_Structure_BIOS_Information_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_BIOS_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_BIOS_Information,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("BIOS Information", "0", "4.1"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_BIOS_Information);
	}

	return __smbios_parse_BIOS_Information_Structure(smbios, smbios_info, bios_info);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __smbios_enumerate_System_Information
 * Description   : Enumerate SMBIOS System Information (type 1) Structure.
 ******************************************************************************************************************/

extern status_t
__smbios_enumerate_System_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
													__subsystem_SMBIOS_System_Information_t *const sys_info)
{
	debug_printf_function_trace("smbios=%p,sys_info=%p", smbios, sys_info);

	function_precondition ( smbios != NULL );
	function_precondition ( sys_info != NULL );

	const __subsystem_SMBIOS_Structure_System_Information_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_SYSTEM_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_System_Information,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("System Information", "1", "4.2"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_System_Information);
	}

	return __smbios_parse_System_Information_Structure(smbios, smbios_info, sys_info);
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_enumerate_Baseboard_Information
 * Description   : Enumerate the SMBIOS Baseboard Information (type 2) Structure.
 *******************************************************************************************************************/

extern status_t
__smbios_enumerate_Baseboard_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
														__subsystem_SMBIOS_Baseboard_Information_t *const baseboard_info)
{
	debug_printf_function_trace("smbios=%p,baseboard_info=%p", smbios, baseboard_info);

	function_precondition ( smbios != NULL );
	function_precondition ( baseboard_info != NULL );

	const __subsystem_SMBIOS_Structure_Baseboard_Information_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_BASEBOARD_MODULE_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Baseboard_Information,
									 OPTIONAL_STRUCTURE_MISSING_MSG_FMT("Baseboard Information", "2"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Baseboard_Information);
	}

	return __smbios_parse_Baseboard_Information_Structure(smbios, smbios_info, baseboard_info);
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_enumerate_System_Enclosure
 * Description   : Enumerate the SMBIOS System Enclosure (type 3) Structure.
 *******************************************************************************************************************/

extern status_t
__smbios_enumerate_System_Enclosure (__subsystem_SMBIOS_descriptor_t *const smbios,
												 __subsystem_SMBIOS_System_Enclosure_Information_t *const sysenclosure_info)
{
	debug_printf_function_trace("smbios=%p,sysenclosure_info=%p", smbios, sysenclosure_info);

	function_precondition ( smbios != NULL );
	function_precondition ( sysenclosure_info != NULL );

	const __subsystem_SMBIOS_Structure_System_Enclosure_Information_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_SYSTEM_ENCLOSURE_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_System_Enclosure_Information,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("System Enclosure", "3", "4.3"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_System_Enclosure_Information);
	}

	return __smbios_parse_System_Enclosure_Structure(smbios, smbios_info, sysenclosure_info);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __smbios_enumerate_Processor_Information
 * Description   : Enumerate the SMBIOS Processor Information (type 4) Structure.
 ******************************************************************************************************************/

extern status_t
__smbios_enumerate_Processor_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
														__subsystem_SMBIOS_Processor_Information_t *const processor_info, unsigned int index)
{
	debug_printf_function_trace("smbios=%p,processor_info=%p,index=%u", smbios, processor_info, index);

	function_precondition ( smbios != NULL );
	function_precondition ( processor_info != NULL );

	/*
	 * Enumerate Processor Information Structure (Type 4) into @processor_info. */

	const __subsystem_SMBIOS_Structure_Processor_Information_t* smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_PROCESSOR_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Processor_Information,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("Processor Information", "4", "4.4"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Processor_Information);
	}

	status_t status = __smbios_parse_Processor_Information_Structure(smbios, smbios_info, processor_info);

	if ( status != SUCCESS )
		return status;

	/*
	 * Enumerate Cache Information Structures (Type 7) of L1, L2 and L3 into @processor_info. */

	const __subsystem_SMBIOS_Structure_Cache_Information_t *const smbios_l1cache_info =
		search_Structure_by_handle(smbios, smbios_info->l1_cache_handle, NULL);

	if ( smbios_l1cache_info ) {
		status = __smbios_parse_Cache_Information_Structure(smbios, smbios_l1cache_info, &processor_info->l1_cache_specifications);
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));
	}

	const __subsystem_SMBIOS_Structure_Cache_Information_t *const smbios_l2cache_info =
		search_Structure_by_handle(smbios, smbios_info->l2_cache_handle, NULL);

	if ( smbios_l2cache_info ) {
		status = __smbios_parse_Cache_Information_Structure(smbios, smbios_l2cache_info, &processor_info->l2_cache_specifications);
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));
	}

	const __subsystem_SMBIOS_Structure_Cache_Information_t *const smbios_l3cache_info =
		search_Structure_by_handle(smbios, smbios_info->l3_cache_handle, NULL);

	if ( smbios_l3cache_info ) {
		status = __smbios_parse_Cache_Information_Structure(smbios, smbios_l3cache_info, &processor_info->l3_cache_specifications);
		if ( status != SUCCESS )
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("%s", SMBIOS, _status_description(status)));
	}

	return SUCCESS;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_enumerate_Cache_Information
 * Description   : Enumerate the SMBIOS Cache Information (type 7) Structure.
 *******************************************************************************************************************/

extern status_t __smbios_enumerate_Cache_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
																		__subsystem_SMBIOS_Cache_Information_t **const cache_info, unsigned int size)
{
	debug_printf_function_trace("smbios=%p,cache_info=%p,size=%u", smbios, cache_info, size);

	function_precondition ( smbios != NULL );
	function_precondition ( cache_info != NULL );
	function_precondition ( size > 0 );

	const __subsystem_SMBIOS_Structure_Cache_Information_t* smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_CACHE_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Cache_Information,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT(" Cache Information", "7", "4.5"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Cache_Information);
	}

	status_t status = __smbios_parse_Cache_Information_Structure(smbios, smbios_info, cache_info[0]);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	size_t idx = 1;

	while ( --size > 0 ) {

		smbios_info = search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_CACHE_INFORMATION, smbios_info);
		if ( smbios_info == NULL )
			return SUCCESS;

		status = __smbios_parse_Cache_Information_Structure(smbios, smbios_info, cache_info[idx]);
		if ( status != SUCCESS )
			break;
	}

	return status;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __smbios_enumerate_System_Event_Log
 * Description   : Enumerate the SMBIOS System Event Log (type 15) Structure.
 *****************************************************************************************************************/

extern status_t
__smbios_enumerate_System_Event_Log	(__subsystem_SMBIOS_descriptor_t *const smbios,
												 __subsystem_SMBIOS_System_Event_Log_t *const sysevtlog_info)
{
	debug_printf_function_trace("smbios=%p,sysevtlog_info=%p", smbios, sysevtlog_info);

	function_precondition ( smbios != NULL );
	function_precondition ( sysevtlog_info != NULL );

	const __subsystem_SMBIOS_Structure_System_Event_Log_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_SYSTEM_EVENT_LOG, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_System_Event_Log,
									 OPTIONAL_STRUCTURE_MISSING_MSG_FMT("System Event Log", "15"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_System_Event_Log);
	}

	return __smbios_parse_System_Event_Log_Structure(smbios, smbios_info, sysevtlog_info);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __smbios_enumerate_Physical_Memory_Array
 * Description   : Enumerate the SMBIOS Physical Memory Array (type 16) Structure.
 *****************************************************************************************************************/

extern status_t
__smbios_enumerate_Physical_Memory_Array (__subsystem_SMBIOS_descriptor_t *const smbios,
														__subsystem_SMBIOS_Physical_Memory_Array_t *const physmemarray,
														unsigned int Nth)
{
	debug_printf_function_trace("smbios=%p,physmemarray=%p,Nth=%u", smbios, physmemarray, Nth);

	function_precondition ( smbios != NULL );
	function_precondition ( physmemarray != NULL );

	const __subsystem_SMBIOS_Structure_Physical_Memory_Array_t *const smbios_physmemarray =
		search_Nth_Structure_of_type(smbios, Nth, SMBIOS_STRUCTURE_TYPE_PHYSICAL_MEMORY_ARRAY);

	if ( smbios_physmemarray == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Physical_Memory_Array,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("Physical Memory Array", "16", "4.7"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Physical_Memory_Array);
	}

	status_t status = __smbios_parse_Physical_Memory_Array_Structure(smbios, smbios_physmemarray, physmemarray);
	if ( status != SUCCESS )
		return status;

	/* ________________________________________________________________________________________________________
	 * Enumerate associated Memory Devices:
	 *
	 * According to SMBIOS Specification Reference DSP0134 ANNEX A requirements #4.7.7 and #4.8.1:
	 * 4.7.7: Number of Memory Devices is not 0 and equals the number of Memory Device (Type 17)
	 *        structures that reference the handle of the Physical Memory Array structure.
	 * 4.8.1: For each Physical Memory Array, there must be "Number of Memory Devices" Memory Device
	 *        structures that map back (through the Handle) to the referencing memory array.
	 */

	if ( physmemarray->nr_memory_devices == 0 )
		return SUCCESS;

	if ( unlikely ( __check_for_multiplication_overflow(physmemarray->nr_memory_devices, sizeof(__subsystem_SMBIOS_Memory_Device_t*)) ) )
		return __sys_Status_ERROR_Overflow;

	__subsystem_SMBIOS_Memory_Device_t** memory_devices_table =
		kmemzallocate(physmemarray->nr_memory_devices * sizeof(*memory_devices_table));

	if ( memory_devices_table == NULL )
		return __sys_Status_ERROR_Out_Of_Memory;

	debug_printf_trace("Current Physical Memory Array (PMA) structure handle is %Xh.", smbios_physmemarray->header.handle);
	debug_printf_trace("Enumerating Memory Device (Type 17) SMBIOS Structures associated with Physical Memory Array at %p... ",
		physmemarray);

	const __subsystem_SMBIOS_Structure_Memory_Device_t* smbios_memdevice = NULL;
	unsigned int tblidx = 0, struct_idx = 0;

	while ( (smbios_memdevice =
					search_Nth_Structure_of_type(smbios, struct_idx, SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE)) != NULL )
	{
		struct_idx++;

		if ( smbios_memdevice->physical_memory_array_handle != smbios_physmemarray->header.handle )
			continue;

		if ( tblidx >= physmemarray->nr_memory_devices ) {
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("Found more SMBIOS Memory Devices (%u) belonging to SMBIOS Physical Memory Device Structure at %p than actually registered by that structure (%u).",
				SMBIOS, tblidx + 1, physmemarray, physmemarray->nr_memory_devices));
			break;
		}

		__subsystem_SMBIOS_Memory_Device_t memdevice;
		status = __smbios_enumerate_Memory_Device(smbios, &memdevice, struct_idx - 1);

		if ( status != SUCCESS )
			continue;

		debug_printf_trace("Found a matching structure at %p: Adding structure handle %Xh to the list of memory devices of PMA %p...",
			memdevice.structure, memdevice.structure->header.handle, physmemarray);

		assert ( tblidx < physmemarray->nr_memory_devices );

		__subsystem_SMBIOS_Memory_Device_t *const pmemdev = kmemallocate(sizeof(memdevice));

		if ( unlikely ( pmemdev == NULL ) )
			continue;

		memory_devices_table[tblidx]		= pmemdev;
		* memory_devices_table[tblidx]	= memdevice;

		tblidx++;
	}

	physmemarray->memory_devices_table = memory_devices_table;
	physmemarray->memdevices_table_length = tblidx;

	debug_printf_trace("Added a total of %'u SMBIOS Memory Devices (Type 17) to the SMBIOS Physical Memory Array @ %p.",
		physmemarray->nr_memory_devices, physmemarray);

	/* ________________________________________________________________________________________________________
	 * Enumerate associated Memory Array Mapped Addresses:
	 */

	/* Scan the Structures Table for Type 19 Structure to determine the number of
	 * Memory Array Mapped Address Structures belonging to this Physical Memory Array
	 * for memory allocation of the table that holds these memory address mappings. */

	const __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t* smbios_mama = NULL;
	unsigned int nr_mamas = 0;
	struct_idx = 0;

	while ( (smbios_mama =
				 search_Nth_Structure_of_type(smbios, struct_idx, SMBIOS_STRUCTURE_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS)) != NULL )
	{
		struct_idx++;
		if ( smbios_mama->memory_array_handle != smbios_physmemarray->header.handle )
			continue;
		nr_mamas++;
	}

	debug_printf_trace("Found a total of %'u Memory Array Mapped Address SMBIOS Structures", nr_mamas);

	if ( nr_mamas == 0 )
		return SUCCESS;

	debug_printf_trace("Enumerating Memory Array Mapped Addresses SMBIOS Structures associated with Physical Memory Array at %p... ",
		physmemarray);

	if ( unlikely ( __check_for_multiplication_overflow(nr_mamas, sizeof(__subsystem_SMBIOS_Memory_Array_Mapped_Address_t*)) ) )
		return __sys_Status_ERROR_Overflow;

	__subsystem_SMBIOS_Memory_Array_Mapped_Address_t** memarray_addrmapping_table =
		kmemzallocate(nr_mamas * sizeof(*memarray_addrmapping_table));

	if ( memory_devices_table == NULL )
		return __sys_Status_ERROR_Out_Of_Memory;

	unsigned int mama_idx = 0;
	struct_idx = 0;

	while ( (smbios_mama =
				 search_Nth_Structure_of_type(smbios, struct_idx, SMBIOS_STRUCTURE_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS)) != NULL )
	{
		struct_idx++;

		if ( smbios_mama->memory_array_handle != smbios_physmemarray->header.handle )
			continue;

		if ( mama_idx >= nr_mamas ) {
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("Found more SMBIOS Memory Array Mapped Addresses (%u) associated with SMBIOS Physical Memory Device Structure at %p than actually registered by that structure (%u).",
				SMBIOS, mama_idx + 1, physmemarray->structure, nr_mamas));
			break;
		}

		__subsystem_SMBIOS_Memory_Array_Mapped_Address_t mama;
		status = __smbios_enumerate_Memory_Array_Mapped_Address(smbios, &mama, struct_idx - 1);

		if ( status != SUCCESS )
			continue;

		assert ( mama.structure != NULL );

		debug_printf_trace("Found a matching structure at %p: Adding structure handle %Xh to the list of Memory Array Mapped Addresses mapping of Physical Memory Array %p...", mama.structure, mama.structure->header.handle, physmemarray);

		__subsystem_SMBIOS_Memory_Array_Mapped_Address_t *const pmama = kmemallocate(sizeof(mama));

		if ( unlikely ( pmama == NULL ) )
			continue;

		memarray_addrmapping_table[mama_idx]	= pmama;
		* memarray_addrmapping_table[mama_idx]	= mama;

		mama_idx++;
	}

	debug_printf_trace("Added a total of %'u Memory Array Mapped Addresses to the Physical Memory Array at %p",
		mama_idx, physmemarray);

	assert ( mama_idx <= nr_mamas );

	physmemarray->memory_addr_mapping_table = memarray_addrmapping_table;
	physmemarray->addr_mapping_table_length = mama_idx;

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function name : __smbios_enumerate_Memory_Device
 * Description   : Enumerate the SMBIOS Memory Device (type 17) Structure of the @Nth-th (1st, 2nd, etc.) instance.
 ********************************************************************************************************************/

extern status_t
__smbios_enumerate_Memory_Device (__subsystem_SMBIOS_descriptor_t *const smbios,
											 __subsystem_SMBIOS_Memory_Device_t *const memory_device, unsigned int Nth)
{
	debug_printf_function_trace("smbios=%p,memory_device=%p,Nth=%u", smbios, memory_device, Nth);

	function_precondition ( smbios != NULL );
	function_precondition ( memory_device != NULL );

	const __subsystem_SMBIOS_Structure_Memory_Device_t *const smbios_memdevice =
		search_Nth_Structure_of_type(smbios, Nth, SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE);

	if ( smbios_memdevice == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Memory_Device,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("Memory Device", "17", "4.8"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Memory_Device);
	}

	status_t status = __smbios_parse_Memory_Device_Structure(smbios, smbios_memdevice, memory_device);
	if ( status != SUCCESS )
		return status;

	/* ________________________________________________________________________________________________________
	 * Enumerate associated Memory Device Mapped Addresses:
	 */

	/* Scan the Structures Table for Type 19 Structure to determine the number of
	 * Memory Device Mapped Address Structures belonging to this Memory Device for
	 * memory allocation of the table that holds these memory address mappings. */

	const __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t* smbios_mdma = NULL;
	unsigned int nr_mdmas = 0, struct_idx = 0;

	while ( (smbios_mdma =
				 search_Nth_Structure_of_type(smbios, struct_idx, SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS)) != NULL )
	{
		struct_idx++;
		if ( smbios_mdma->memory_device_handle != smbios_memdevice->header.handle )
			continue;
		nr_mdmas++;
	}

	debug_printf_trace("Found a total of %'u Memory Device Mapped Address SMBIOS Structures", nr_mdmas);

	if ( nr_mdmas == 0 )
		return SUCCESS;

	if ( unlikely ( __check_for_multiplication_overflow(nr_mdmas, sizeof(__subsystem_SMBIOS_Memory_Device_Mapped_Address_t*)) ) )
		return __sys_Status_ERROR_Overflow;

	__subsystem_SMBIOS_Memory_Device_Mapped_Address_t** memdevice_addrmapping_table =
		kmemzallocate(nr_mdmas * sizeof(*memdevice_addrmapping_table));

	if ( memdevice_addrmapping_table == NULL )
		return __sys_Status_ERROR_Out_Of_Memory;

	debug_printf_trace("Enumerating Memory Device Mapped Address (Type 20) SMBIOS Structures associated with Memory Device at %p... ",
		memory_device);

	unsigned int mdma_idx = 0;

	struct_idx = 0;

	while ( (smbios_mdma =
				 search_Nth_Structure_of_type(smbios, struct_idx, SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS)) != NULL )
	{
		struct_idx++;

		if ( smbios_mdma->memory_device_handle != smbios_memdevice->header.handle )
			continue;

		if ( mdma_idx >= nr_mdmas ) {
			syslog_printf_warning(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("Found more SMBIOS Memory Device Mapped Addresses (%u) associated with SMBIOS Memory Device Structure at %p than actually registered by that structure (%u).",
				SMBIOS, mdma_idx + 1, memory_device->structure, nr_mdmas));
			break;
		}

		__subsystem_SMBIOS_Memory_Device_Mapped_Address_t mdma;
		status = __smbios_enumerate_Memory_Device_Mapped_Address(smbios, &mdma, struct_idx - 1);

		if ( status != SUCCESS )
			continue;

		assert ( mdma.structure != NULL );

		debug_printf_trace("Found a matching structure at %p: Adding structure handle %Xh to the list of Memory Device Mapped Address mapping to Memory Device %p...", mdma.structure, mdma.structure->header.handle, memory_device);

		__subsystem_SMBIOS_Memory_Device_Mapped_Address_t *const pmdma = kmemallocate(sizeof(mdma));

		if ( unlikely ( pmdma == NULL ) )
			continue;

		memdevice_addrmapping_table[mdma_idx]		= pmdma;
		* memdevice_addrmapping_table[mdma_idx]	= mdma;

		mdma_idx++;
	}

	debug_printf_trace("Added a total of %'u Memory Device Mapped Addresses to the Memory Device at %p",
		mdma_idx, memory_device);

	assert ( mdma_idx <= nr_mdmas );

	memory_device->memory_addr_mapping_table = memdevice_addrmapping_table;
	memory_device->addr_mapping_table_length = mdma_idx;

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_enumerate_Memory_Array_Mapped_Address
 * Description   : Enumerate a SMBIOS Memory Array Mapped Address (Type 19) Structure.
 *************************************************************************************************************/

extern status_t
__smbios_enumerate_Memory_Array_Mapped_Address (__subsystem_SMBIOS_descriptor_t *const smbios,
																__subsystem_SMBIOS_Memory_Array_Mapped_Address_t *const memdevice_addrmap,
																unsigned int Nth)
{
	debug_printf_function_trace("smbios=%p,memdevice_addrmap=%p,Nth=%u", smbios, memdevice_addrmap, Nth);

	function_precondition ( smbios != NULL );
	function_precondition ( memdevice_addrmap != NULL );

	const __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t *const smbios_info =
		search_Nth_Structure_of_type(smbios, Nth, SMBIOS_STRUCTURE_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Memory_Array_Mapped_Address,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("Memory Array Mapped Address", "19", "4.9"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Memory_Array_Mapped_Address);
	}

	return __smbios_parse_Memory_Array_Mapped_Address_Structure (smbios, smbios_info, memdevice_addrmap);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __smbios_enumerate_Memory_Device_Mapped_Address
 * Description   : Enumerate the @Nth-th instance of the SMBIOS Memory Device Mapped Address (Type 20) Structure.
 *****************************************************************************************************************/

extern status_t
__smbios_enumerate_Memory_Device_Mapped_Address (__subsystem_SMBIOS_descriptor_t *const smbios,
																 __subsystem_SMBIOS_Memory_Device_Mapped_Address_t *const memdevice_addrmap,
																 unsigned int Nth)
{
	debug_printf_function_trace("smbios=%p,memdevice_addrmap=%p,Nth=%u", smbios, memdevice_addrmap, Nth);

	function_precondition ( smbios != NULL );
	function_precondition ( memdevice_addrmap != NULL );

	const __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t *const smbios_info =
		search_Nth_Structure_of_type(smbios, Nth, SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Memory_Device_Mapped_Address,
									 OPTIONAL_STRUCTURE_MISSING_MSG_FMT("Memory Device", "20"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Memory_Device_Mapped_Address);
	}

	return __smbios_parse_Memory_Device_Mapped_Address_Structure(smbios, smbios_info, memdevice_addrmap);
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_enumerate_Out_of_Band_Remote_Access
 * Description   : Enumerate the SMBIOS Out-of-Band Remote Access (type 30) Structure.
 *******************************************************************************************************************/

extern status_t
__smbios_enumerate_Out_of_Band_Remote_Access	(__subsystem_SMBIOS_descriptor_t *const smbios,
															 __subsystem_SMBIOS_Out_of_Band_Remote_Access_t *const oobra_info)
{
	debug_printf_function_trace("smbios=%p,oobra_info=%p", smbios, oobra_info);

	function_precondition ( smbios != NULL );
	function_precondition ( oobra_info != NULL );

	const __subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_OOB_REMOTE_ACCESS, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_Out_of_Band_Remote_Access,
									 OPTIONAL_STRUCTURE_MISSING_MSG_FMT("System Event Log", "15"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_Out_of_Band_Remote_Access);
	}

	return __smbios_parse_Out_of_Band_Remote_Access_Structure(smbios, smbios_info, oobra_info);
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_enumerate_System_Boot_Information
 * Description   : Enumerate the SMBIOS System Boot Information (type 32) Structure.
 *******************************************************************************************************************/

extern status_t
__smbios_enumerate_System_Boot_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
														  __subsystem_SMBIOS_System_Boot_Information_t *const sysboot_info)
{
	debug_printf_function_trace("smbios=%p,sysboot_info=%p", smbios, sysboot_info);

	function_precondition ( smbios != NULL );
	function_precondition ( sysboot_info != NULL );

	const __subsystem_SMBIOS_Structure_System_Boot_Information_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_SYSTEM_BOOT_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_System_Boot_Information,
									 REQUIRED_STRUCTURE_MISSING_MSG_FMT("System Boot Information", "32", "4.11"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_System_Boot_Information);
	}

	return __smbios_parse_System_Boot_Information_Structure(smbios, smbios_info, sysboot_info);
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_enumerate_IPMI_Device_Information
 * Description   : Enumerate the SMBIOS IPMI Device Information (type 38) Structure.
 *******************************************************************************************************************/

extern status_t
__smbios_enumerate_IPMI_Device_Information (__subsystem_SMBIOS_descriptor_t *const smbios,
														  __subsystem_SMBIOS_IPMI_Device_Information_t *const ipmidev_info)
{
	debug_printf_function_trace("smbios=%p,ipmidev_info=%p", smbios, ipmidev_info);

	function_precondition ( smbios != NULL );
	function_precondition ( ipmidev_info != NULL );

	const __subsystem_SMBIOS_Structure_IPMI_Device_Information_t *const smbios_info =
		search_Structure_by_type(smbios, SMBIOS_STRUCTURE_TYPE_IPMI_DEVICE_INFORMATION, NULL);

	if ( smbios_info == NULL ) {
		define_function_error(__SMBIOS_status_X_Structure_Missing_IPMI_Device_Information,
									 OPTIONAL_STRUCTURE_MISSING_MSG_FMT("IPMI Device Information", "38"));
		return function_error_reference(__SMBIOS_status_X_Structure_Missing_IPMI_Device_Information);
	}

	return __smbios_parse_IPMI_Device_Information_Structure(smbios, smbios_info, ipmidev_info);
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
 * Function Name : check_valid_smbios_version
 * Description   : Ensure the SMBIOS Specification version on the host is valid and supported.
 **************************************************************************************************************/

static bool check_valid_smbios_version (unsigned char major, unsigned char minor)
{
	const unsigned int smbios_release = ((unsigned int) major << 8) | minor;

	switch ( smbios_release ) {

	case 0x0200: /* v2.0 */
	case 0x0201: /* v2.1 */
	case 0x0202: /* v2.2 */
	case 0x0203: /* v2.3 */
	case 0x0204: /* v2.4 */
	case 0x0205: /* v2.5 */
	case 0x0206: /* v2.6 */
	case 0x0207: /* v2.7 */
	case 0x0208: /* v2.8 */
	case 0x0301: /* v3.1 */
		return true;

	default:
		return false;

	} /* switch */

	return false;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : search_Structure_by_type
 * Description   : Search the SMBIOS Structures Table for a specific type @type structure starting at the
 *                 structure pointed to by @structure_start and return a pointer to a matching strucutre if
 *                 found or NULL if a structure with type @type could not be found.
 * ------------------------------------------------------------------------------------------------------------
 * Notes         : The algorithm is based upon the peusocode appearing in the SMBIOS Specification Reference
 *                 DSP0134 Annex B ("Using table convention").
 **************************************************************************************************************/

static const void*
search_Structure_by_type (const __subsystem_SMBIOS_descriptor_t *const smbios, unsigned int type,
								  const void *const structure_start)
{
	debug_printf_function_trace("smbios=%p,type=%u,structure_start=%p", smbios, type, structure_start);

	function_precondition ( smbios != NULL );

	const uint8_t* structure = structure_start ? structure_start : smbios->structures_virtual_address;

	/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #3.2:
	 * "The overall size of the structure table is less than or equal to the Structure Table Length
	 * specified by the entry-point structure. */
	const uint8_t *const limiting_address = (uint8_t *) smbios->structures_virtual_address + smbios->structures_table_length;

	debug_printf_trace("smbios->structures_virtual_address=%p,smbios->structures_table_length=%p",
		smbios->structures_virtual_address, smbios->structures_table_length);
	debug_printf_trace("structure=%p,limiting_address=%p", structure, limiting_address);

	function_precondition ( (structure_start != NULL
		&& (unsigned long) structure_start >= (unsigned long) smbios->structures_virtual_address
		&& (unsigned long) structure_start <= (unsigned long) limiting_address) || structure_start == NULL );

	while ( structure < limiting_address ) {

		const __subsystem_SMBIOS_Structure_Header_t *const header = (__subsystem_SMBIOS_Structure_Header_t *) structure;

		if ( header->type == type ) {
			debug_printf_trace("Found a matching SMBIOS Structure Type %u at %p", type, structure);
			return structure;
		} else if ( header->type == SMBIOS_STRUCTURE_TYPE_END_OF_TABLE ) {
			return NULL;
		}

		structure += header->length;

		/* According to SMBIOS Specification Reference DSP0134 section 6.1.1:
		 * Each structure shall be terminated by a double-null (0000h), either directly following the
		 * formatted area (if no strings are present) or directly following the last string. */
		while ( structure < limiting_address && (*structure != '\0' || *(structure + 1) != '\0') )
			structure++;

		structure += 2;
	}

	return NULL;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : search_Structure_by_handle
 * Description   : Search the SMBIOS Structures Table for a specific handle @handle structure starting at the
 *                 structure pointed to by @structure_start and return a pointer to a matching strucutre if found
 *                 or NULL if a structure with handle @handle could not be found.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes         : The algorithm is based upon the peusocode appearing in the SMBIOS Specification Reference
 *                 DSP0134 Annex B ("Using table convention").
 ******************************************************************************************************************/

static const void*
search_Structure_by_handle (const __subsystem_SMBIOS_descriptor_t *const smbios, unsigned int handle,
									 const void *const structure_start)
{
	debug_printf_function_trace("smbios=%p,handle=0x%X,structure_start=%p", smbios, handle, structure_start);

	function_precondition ( smbios != NULL );

	if ( handle == 0xFFFF )
		return NULL;

	const uint8_t* structure = smbios->structures_virtual_address;

	if ( structure_start )
		structure = structure_start;

	/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #3.2:
	 * "The overall size of the structure table is less than or equal to the Structure Table Length
	 * specified by the entry-point structure. */
	const uint8_t *const limiting_address = (uint8_t *) smbios->structures_virtual_address + smbios->structures_table_length;

	function_precondition ( (structure_start != NULL && (unsigned long) structure_start >= (unsigned long) smbios->structures_virtual_address
		&& (unsigned long) structure_start <= (unsigned long) limiting_address) || structure_start == NULL );

	while ( structure < limiting_address ) {

		const __subsystem_SMBIOS_Structure_Header_t *const header = (__subsystem_SMBIOS_Structure_Header_t *) structure;

		if ( header->handle == handle )
			return structure;
		else if ( header->type == SMBIOS_STRUCTURE_TYPE_END_OF_TABLE )
			return NULL;

		structure += header->length;

		/* According to SMBIOS Specification Reference DSP0134 section 6.1.1:
		 * Each structure shall be terminated by a double-null (0000h), either directly following the
		 * formatted area (if no strings are present) or directly following the last string. */
		while ( structure < limiting_address && (*structure != '\0' || *(structure + 1) != '\0') )
			structure++;

		structure += 2;
	}

	return NULL;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : skip_Structure
 * Description   : Return the (virtual) address of the SMBIOS Structure that is located right after (adjacent to)
 *                 the given SMBIOS Structure @_structure.
 ******************************************************************************************************************/

static inline const void*
skip_Structure (const __subsystem_SMBIOS_descriptor_t *const smbios, const void* _structure)
{
	function_precondition ( smbios != NULL );
	function_precondition ( _structure != NULL );

	/* According to SMBIOS Specification Reference DSP0134 ANNEX A requirement #3.2:
	 * "The overall size of the structure table is less than or equal to the Structure Table Length
	 * specified by the entry-point structure. */
	const char *const limiting_address = (char *) smbios->structures_virtual_address + smbios->structures_table_length;

	function_precondition ( (unsigned long) _structure >= (unsigned long) smbios->structures_virtual_address
		&& (unsigned long) _structure <= (unsigned long) limiting_address );

	const char* structure = _structure;
	const __subsystem_SMBIOS_Structure_Header_t *const header = (__subsystem_SMBIOS_Structure_Header_t *) structure;

	if ( header->type == SMBIOS_STRUCTURE_TYPE_END_OF_TABLE )
		return NULL;

	structure += header->length;

	/* According to SMBIOS Specification Reference DSP0134 section 6.1.1:
	 * Each structure shall be terminated by a double-null (0000h), either directly following the
	 * formatted area (if no strings are present) or directly following the last string. */
	while ( structure < limiting_address && (*structure != '\0' || *(structure + 1) != '\0') )
		structure++;

	structure += 2;

	return structure;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : search_Nth_Structure_of_type
 * Description   : Return the pointer to the @Nth-th Structure of type @type (if exist).
 *                 This is the same as the `search_Structure_by_type' but instead of returning the first structure
 *                 this function skip the (@Nth-1) structures before it and return the @Nth-th.
 ******************************************************************************************************************/

static inline const void*
search_Nth_Structure_of_type (const __subsystem_SMBIOS_descriptor_t *const smbios, unsigned int Nth, unsigned int type)
{
	function_precondition ( smbios != NULL );

	const void* smbios_info = NULL;
	unsigned int idx = 0;

	/* Fast-forward to the required @Nth SMBIOS Structure of type @type. */
	for ( smbios_info = search_Structure_by_type(smbios, type, NULL);
			smbios_info != NULL && idx != Nth && idx < smbios->structures_table_length;
			smbios_info = search_Structure_by_type(smbios, type, skip_Structure(smbios, smbios_info)), ++idx );

	return smbios_info;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
