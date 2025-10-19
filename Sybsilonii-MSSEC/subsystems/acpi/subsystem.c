
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi_subsystem.c                                                **
 **  Description: ACPI subsystem initialization and shutdown via the ACPICA Subsystem.            **
 ** _____________________________________________________________________________________________ **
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
	#error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <acpi.h>
#include <subsystems/acpi.h>
#include <acpica/osl/acpica_osl_environment.h>
#include <acpica/osl/acpica_osl_memory-management.h>
#include <system/configuration.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <subsystems.h>
#include <utilities/round_up_down.h>
#include <utilities/humanize_number.h>
#include <boot/boot_print.h>
#include <boot/boot_progressbar.h>
#include <memory.h>
#include <time.h>
#include <locale/symbols.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* Pre-allocated ACPI_TABLE_DESC tables for ACPICA Table Manager */
#define MAX_ACPI_TABLES	16
//static ACPI_TABLE_DESC __subsystem_ACPI_tables[MAX_ACPI_TABLES];

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************************
 * Function Name : subsystem_ACPI_early_initialize
 * Description   : Initialize and start the ACPI subsystem and early ACPICA data structures.
 * --------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : ACPI status converted to system status object (__[sys/subsys_ACPI]_Status_ERROR_*):
 *                 ○ SUCCESS (AE_OK) - if subsystem was initialized and started successfully
 *                 ○ __sys_Status_ERROR_Out_Of_Memory (AE_NO_MEMORY) - If not enough memory is available to support the system.
 *                 ○ __subsys_Status_ACPI_Unsupported (AE_ERROR) - If the system is not capable of supporting ACPI mode.
 *                 ○ __subsys_Status_ACPI_ChecksumError (AE_BAD_CHECKSUM) - The computed table checksum does not match the
                     checksum in the table.
 *                 ○ __subsys_ACPI_Status_BadHeader (AE_BAD_HEADER) The table header is invalid or is not a valid type.
 *                 ○ __subsys_ACPI_Status_NoAcpiTables  (AE_NO_ACPI_TABLES) - The standard ACPI tables (RSDT, DSDST, FADT, etc.)
 *                   have not been loaded.
 * --------------------------------------------------------------------------------------------------------------------------------
 * Notes         : The minimum required set of ACPI tables that will allow the ACPICA Subsystem to initialize
 *                 consists of the following tables: RSDT/XSDT, FADT, FACS and DSDT.
 **********************************************************************************************************************************/

extern status_t
subsystem_ACPI_early_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );

	__acpi_osl_is_early_init = true;

	boot_puts_debug(BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRYELLOW "Initializing the ACPI tables... " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	ACPI_TABLE_DESC *const initial_acpi_tables =
		bootmemory_allocate(&__sys_mm_bootmemory_allocator, sizeof(ACPI_TABLE_DESC) * ACPI_MAX_TABLES, 1, /*map?*/ true);

	if ( unlikely ( initial_acpi_tables == NULL ) ) {
		boot_printf_error(BOOT_PRF_PREFIX(ACPI) "ERROR: Could not allocate a memory block of %zu bytes for the initial ACPI tables." __CONSOLE_ENDL,
								sizeof(ACPI_TABLE_DESC) * ACPI_MAX_TABLES);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

#if defined DEBUG_VERBOSE
#	if defined FUNCTION_TRACE
	AcpiDbgLevel = ACPI_DEBUG_ALL;
#	else
	AcpiDbgLevel |= ACPI_LV_THREADS | ACPI_LV_TABLES | ACPI_LV_IO;
#	endif /* FUNCTION_TRACE */
#elif defined DEBUG
	AcpiDbgLevel = ACPI_DEBUG_DEFAULT;
#else
	AcpiDbgLevel = ACPI_NORMAL_DEFAULT;
#endif /* DEBUG_VERBOSE */

	AcpiDbgLevel &= ~ACPI_LV_EVALUATION;

	ACPI_STATUS acpi_status = AE_ERROR;

	do {

		/* Initialize the ACPICA table manager.
		 *
		 * This component is independent of the rest of the ACPICA subsystem and is initialized and executed early
		 * in the kernel initialization process, even before virtual memory is available. This is needed because
		 * the ACPI tables are acquired very early in the kernel initialization process. Some ACPI tables are required
		 * during this early kernel initialization and configuration – such as the SLIT (System Locality Distance
		 * Information Table), SRAT (System Resource Affinity Table) and MADT (Multiple APIC Description Table.)
		 */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiInitializeTables(initial_acpi_tables, ACPI_MAX_TABLES, FALSE)) ) )
			break;

	} while (0);

	if ( unlikely ( ACPI_FAILURE(acpi_status) ) )
		return __subsys_ACPI_Status_NotSupported;

	ACPI_SYSTEM_INFO acpi_sysinfo;
	ACPI_BUFFER acpi_sysinfo_buffer = { .Pointer = &acpi_sysinfo, .Length = sizeof(acpi_sysinfo), };

	acpi_status = AcpiGetSystemInfo(&acpi_sysinfo_buffer);

	if ( unlikely ( ACPI_FAILURE(acpi_status) ) )
		return __subsys_ACPI_Status(acpi_status);

	assert ( sysconfig != NULL );
	assert ( sysconfig->sysinfo != NULL );
	assert ( sysconfig->sysinfo->subsystems_information != NULL );

	sysconfig->sysinfo->subsystems_information->ACPI.acpi_descriptor.acpi_acpica_version	= acpi_sysinfo.AcpiCaVersion;
	sysconfig->sysinfo->subsystems_information->ACPI.acpi_descriptor.acpi_timer_resolution	= acpi_sysinfo.TimerResolution;
	sysconfig->sysinfo->subsystems_information->ACPI.acpi_descriptor.acpi_debug_level 		= acpi_sysinfo.DebugLevel;
	sysconfig->sysinfo->subsystems_information->ACPI.acpi_descriptor.acpi_debug_layer 		= acpi_sysinfo.DebugLayer;
	sysconfig->sysinfo->subsystems_information->ACPI.acpi_descriptor.acpi_rsdp 				= mm_phys_to_virt_addr(AcpiOsGetRootPointer());

	__acpi_osl_is_early_init = false;

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************************
 * Function Name : subsystem_ACPI_initialize
 * Description   : Initialize and start the ACPI subsystem and all ACPICA data structures and components.
 * --------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : ACPI status converted to system status object (__[sys/subsys_ACPI]_Status_ERROR_*):
 *                 ○ SUCCESS (AE_OK) - if subsystem was initialized and started successfully
 *                 ○ __sys_Status_ERROR_Out_Of_Memory (AE_NO_MEMORY) - If not enough memory is available to support the system.
 *                 ○ __subsys_Status_ACPI_Unsupported (AE_ERROR) - If the system is not capable of supporting ACPI mode.
 *                 ○ __subsys_Status_ACPI_ChecksumError (AE_BAD_CHECKSUM) - The computed table checksum does not match the
                     checksum in the table.
 *                 ○ __subsys_ACPI_Status_BadHeader (AE_BAD_HEADER) The table header is invalid or is not a valid type.
 *                 ○ __subsys_ACPI_Status_NoAcpiTables  (AE_NO_ACPI_TABLES) - The standard ACPI tables (RSDT, DSDST, FADT, etc.)
 *                   have not been loaded.
 * --------------------------------------------------------------------------------------------------------------------------------
 * Notes         : The minimum required set of ACPI tables that will allow the ACPICA Subsystem to initialize
 *                 consists of the following tables: RSDT/XSDT, FADT, FACS and DSDT.
 **********************************************************************************************************************************/

extern status_t
subsystem_ACPI_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( sysconfig->sysinfo != NULL );

	__acpi_osl_is_early_init = false;

	boot_puts_normal(BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRYELLOW "Initializing and starting the Advanced Configuration and Power Interface (ACPI) subsystem -- " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	/* Construct a mapping structure to hold the association of ACPI namespace to kernel namespace,
	 * i.e. the mapping between names in the ACPI namespace and kernel objects. */
	map_t* status = map_initialize(&sysconfig->sysinfo->subsystems_information->ACPI.acpi_devices.acpi_namespace_map,
											 "acpi_namespace_map", __sys_kmem, __def_map_case_sensitive_strings_comparator, NULL, NULL);

	if ( unlikely ( _isError(status) ) )
		return _GetStatus(status);

#if defined DEBUG_VERBOSE
#	if defined FUNCTION_TRACE
	AcpiDbgLevel = ACPI_DEBUG_ALL;
#	else
	AcpiDbgLevel |= ACPI_LV_THREADS | ACPI_LV_TABLES | ACPI_LV_IO;
#	endif /* FUNCTION_TRACE */
#elif defined DEBUG
	AcpiDbgLevel = ACPI_DEBUG_DEFAULT;
#else
	AcpiDbgLevel = ACPI_NORMAL_DEFAULT;
#endif /* DEBUG_VERBOSE */

	AcpiDbgLevel &= ~ACPI_LV_EVALUATION;

	ACPI_STATUS acpi_status = AE_ERROR;

	do {

		boot_printf_normal(BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "Starting the Intel ACPI Component Architecture (ACPICA) subsystem release %X (%s)..." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
								 ACPI_CA_VERSION, ACPI_CA_VERSION_DESCRIPTIVE);

		/* The `AcpiInitializeSubsystem' function initializes the entire ACPICA subsystem, including the
		 * OS Services Layer.  It must be called once before any of the other Acpi* interfaces are called
		 * (with the exception of the Table Manager interfaces these interfaces are independent and can be
		 * called at any time.)
		 */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiInitializeSubsystem()) ) )
			break;

		/* Copy the root table initialized earlier by ‘subsystem_ACPI_early_initialize’ into dynamic memory.
		 * The root table is used to store information about the BIOS-provided ACPI tables.
		 * This function is called now after dynamic memory is available within the kernel and
		 * because ‘AcpiInitializeTables’ was called with a pre-allocated static table.
		 */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiReallocateRootTable()) ) )
			break;

		/* The `AcpiLoadTables' function loads ACPI tables that are pointed to by the RSDP/RSDT and installs
		 * them into the internal ACPI namespace database. The Root System Description Pointer (RSDP) points
		 * to the Root System Description Table (RSDT), and the remaining ACPI tables are found via pointers
		 * contained in RSDT.
		 * Only tables that are used directly by the ACPICA subsystem are loaded. Other tables (such as the
		 * MADT, SRAT, etc.) are obtained and consumed by different kernel subsystems and/or device drivers.
		 * All SSDTs found within the RSDT/XSDT are loaded.
		 */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiLoadTables()) ) )
			break;

		/* Initialize the ACPI hardware */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiEnableSubsystem(ACPI_NO_HANDLER_INIT)) ) )
			break;

		/* Complete the ACPI namespace object initialization */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiInitializeObjects(ACPI_FULL_INITIALIZATION)) ) )
			break;

		AcpiInstallInterface("Processor Device");

		acpi_status = AcpiSubsystemStatus();

	} while (0);

	if ( unlikely ( ACPI_FAILURE(acpi_status) ) ) {
		if ( acpi_status == AE_NOT_FOUND ) {
			boot_printf_normal("\r" BOOT_PRF_PREFIX(ACPI) "Could not locate a valid RSDP. The ACPI subsystem will be disabled. " __CONSOLE_ENDL);
			return __subsys_ACPI_Status_NotSupported;
		} else {
			AcpiTerminate();
			boot_printf_error("\r" BOOT_PRF_PREFIX(ACPI) "ERROR: The ACPI subsystem failed to initialize due to an error (%s). " __CONSOLE_ENDL,
									AcpiFormatException(acpi_status));
			return __subsys_ACPI_Status(acpi_status);
		}
	}

	boot_puts_normal("\r" BOOT_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "SUCCESS: The ACPI subsystem has been initialized and started successfully." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************************
 * Function Name : subsystem_ACPI_late_initialize
 * Description   : Complete the ACPI subsystem initialization and enable GPEs.
 * --------------------------------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : ACPI status converted to system status object (__[sys/subsys_ACPI]_Status_ERROR_*):
 *                 ○ SUCCESS (AE_OK) - if subsystem was initialized and started successfully
 *                 ○ __sys_Status_ERROR_Out_Of_Memory (AE_NO_MEMORY) - If not enough memory is available to support the system.
 *                 ○ __subsys_Status_ACPI_Unsupported (AE_ERROR) - If the system is not capable of supporting ACPI mode.
 *                 ○ __subsys_Status_ACPI_ChecksumError (AE_BAD_CHECKSUM) - The computed table checksum does not match the
                     checksum in the table.
 *                 ○ __subsys_ACPI_Status_BadHeader (AE_BAD_HEADER) The table header is invalid or is not a valid type.
 *                 ○ __subsys_ACPI_Status_NoAcpiTables  (AE_NO_ACPI_TABLES) - The standard ACPI tables (RSDT, DSDST, FADT, etc.)
 *                   have not been loaded.
 * --------------------------------------------------------------------------------------------------------------------------------
 * Notes         : The minimum required set of ACPI tables that will allow the ACPICA Subsystem to initialize
 *                 consists of the following tables: RSDT/XSDT, FADT, FACS and DSDT.
 **********************************************************************************************************************************/

extern status_t
subsystem_ACPI_late_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( !__acpi_osl_is_early_init );

	boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	ACPI_STATUS acpi_status = AE_ERROR;

	do {

		/* Finish GPE initialization and enable all runtime GPEs. */
		AcpiUpdateAllGpes();

		/* The `AcpiInitializeSubsystem' function initializes the entire ACPICA subsystem, including the
		 * OS Services Layer.  It must be called once before any of the other Acpi* interfaces are called
		 * (with the exception of the Table Manager interfaces these interfaces are independent and can be
		 * called at any time.)
		 */
		if ( unlikely ( ACPI_FAILURE(acpi_status = AcpiEnableSubsystem(ACPI_FULL_INITIALIZATION)) ) )
			break;

		acpi_status = AcpiSubsystemStatus();

	} while (0);

	if ( unlikely ( ACPI_FAILURE(acpi_status) ) ) {
		AcpiTerminate();
		boot_printf_error("\r" BOOT_PRF_PREFIX(ACPI) "ERROR: The ACPI subsystem failed to initialize due to an error (%s). " __CONSOLE_ENDL,
								AcpiFormatException(acpi_status));
		return __subsys_ACPI_Status(acpi_status);
	}

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : subsystem_ACPI_shutdown
 * Description   : Terminate the ACPI subsystem and release all allocated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : ACPI status converted to system status object (__[sys/subsys_ACPI]_Status_ERROR_*).
 *******************************************************************************************************/

extern status_t
subsystem_ACPI_shutdown (system_shutdown_parameters_t *const shutdown_params)
{
	debug_printf_function_trace("shutdown_params=%p", shutdown_params);

	function_precondition ( shutdown_params != NULL );

	boot_puts_verbose(BOOT_PRF_PREFIX(ACPI) "Shutting down the ACPI subsystem and terminate software... " __CONSOLE_ENDL);

	ACPI_STATUS acpi_status = AcpiTerminate();

	if ( unlikely ( ACPI_FAILURE(acpi_status) ) )
		return __subsys_ACPI_Status(acpi_status);

	boot_puts_verbose(BOOT_PRF_PREFIX(ACPI) "SUCCESS: The ACPI subsystem shut down successfully. " __CONSOLE_ENDL);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
