
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_devices_enumeration.c                                     **
 **  Description : Enumeration of the ACPI devices found in the ACPI namespace.                   **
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
#include <acpi.h>
#include <subsystems/acpi/acpi_devices_enumeration.h>
#include <subsystems/acpi.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <system/system_devices_tree.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
#include <kernel/objects.h>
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_ACPI_enumerate_System
 * Description   : Enumerate basic system capabilities within the ACPI subsystem.
 ****************************************************************************************************/

extern status_t
subsystem_ACPI_enumerate_System (__subsystem_ACPI_descriptor_t *const acpi_desc, __subsystem_ACPI_information_collection_t *const out_info)
{
	debug_printf_function_trace("acpi_desc=%p,out_info=%p", acpi_desc, out_info);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_info != NULL );

	/* _______________________________________________________________________________________________
	 * Enumerate processor information. */

#define _ERRMSG(_table)	"Could not enumerate " # _table " table due to an error"

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		WARN_ON_FUNCTION_ERROR (__acpi_enumerate_MADT_Information(acpi_desc, &out_info->aic_madt, 1), status,
										syslog_printf_debug(SYSLOG_PRINTF_WARNING_STATUS_FORMAT0_SUBSYS(status, _ERRMSG(MADT), ACPI)), );

		WARN_ON_FUNCTION_ERROR (__acpi_enumerate_MMCFG_Information(acpi_desc, &out_info->aic_mmcfg, 1), status,
										syslog_printf_debug(SYSLOG_PRINTF_WARNING_STATUS_FORMAT0_SUBSYS(status, _ERRMSG(MCFG), ACPI)), );

		status = SUCCESS;

	} while (0);

#undef _ERRMSG

	if ( status != SUCCESS && !_status_is_warning(status) ) {
		syslog_printf_warning(SYSLOG_PRINTF_WARNING_STATUS_FORMAT0_SUBSYS(status, "ACPI system enumeration was aborted due to an error", ACPI));
		/* Close ACPI subsystem and release all associated resources */
		return status;
	}

	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_ACPI_enumerate_MultiProcessing
 * Description   : Enumerate MultiProcessing capabilities within the ACPI subsystem.
 ****************************************************************************************************/

extern status_t
subsystem_ACPI_enumerate_MultiProcessing (__subsystem_ACPI_descriptor_t *const acpi_desc, __subsystem_ACPI_information_collection_t *const out_info)
{
	debug_printf_function_trace("acpi_desc=%p,out_info=%p", acpi_desc, out_info);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_info != NULL );

	/* _______________________________________________________________________________________________
	 * Enumerate multiprocessing information. */

	status_t status = __acpi_enumerate_MADT_Information(acpi_desc, &out_info->aic_madt, 1);

	if ( status != SUCCESS && !_status_is_warning(status) ) {
		syslog_printf_warning(SYSLOG_PRINTF_WARNING_STATUS_FORMAT0_SUBSYS(status, "ACPI multiprocessing information enumeration was aborted due to an error.", ACPI));
		/* Close ACPI subsystem and release all associated resources */
		return status;
	}

	return SUCCESS;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __acpi_enumerate_Boot_Information
 * Description   : Enumerate ACPI Boot Information (type 0) Structure.
 ****************************************************************************************************************/

extern status_t
__acpi_enumerate_Boot_Information (__subsystem_ACPI_descriptor_t *const acpi, __subsystem_ACPI_Boot_Information_t *const out_boot_info)
{
	debug_printf_function_trace("acpi=%p,out_boot_info=%p", acpi, out_boot_info);

	function_precondition ( acpi != NULL );
	function_precondition ( out_boot_info != NULL );

	ACPI_TABLE_HEADER* table = NULL;
	ACPI_STATUS acpi_status = AcpiGetTable(ACPI_SIG_BOOT, 1, &table);

	if ( ACPI_FAILURE(acpi_status) || table == NULL ) {
		debug_puts_trace("ERROR: Could not enumerate the ACPI Boot Information (ACPI_SIG_BOOT) -- Table could not be found!");
		return __subsys_ACPI_Status(acpi_status);
	}

	return __acpi_parse_Boot_Information_Table(acpi, table, out_boot_info);
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __acpi_enumerate_MADT_Information
 * Description   : Enumerate the ACPI Multiple APIC Description Table (MADT) information.
 ******************************************************************************************************************/

extern status_t
__acpi_enumerate_MADT_Information (__subsystem_ACPI_descriptor_t *const acpi_desc, __subsystem_ACPI_MADT_Information_t *const out_madt_info,
											  const unsigned int instance)
{
	debug_printf_function_trace("acpi_desc=%p,out_madt_info=%p,instance=%u", acpi_desc, out_madt_info, instance);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_madt_info != NULL );
	function_precondition ( instance > 0 );

	/* _________________________________________________________________________________________
	 * Enumerate Multiple APIC Description Table (ACPI_SIG_MADT) into @out_madt_info.
	 */

	const ACPI_TABLE_HEADER* madt_tab_header;
	ACPI_STATUS acpi_status = AcpiGetTable(ACPI_SIG_MADT, instance, (ACPI_TABLE_HEADER **) &madt_tab_header);

	if ( ACPI_FAILURE(acpi_status) || madt_tab_header == NULL ) {
		debug_puts_trace("ERROR: Could not enumerate the ACPI MADT (ACPI_SIG_MADT) -- Table could not be found!");
		return __subsys_ACPI_Status(acpi_status);
	}

	if ( unlikely ( madt_tab_header == NULL ) )
		return __sys_Status_ERROR_General_Fault;

	debug_printf_trace("Enumerating the ACPI MADT table (ACPI_SIG_MADT) at %p... ", madt_tab_header);
	syslog_printf_verbose(SYSLOG_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "Enumerating the ACPI MADT table (ACPI_SIG_MADT) at %p... " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
								 madt_tab_header);

	if ( unlikely ( memcmp(madt_tab_header->Signature, ACPI_SIG_MADT, sizeof(ACPI_SIG_MADT) - 1) != 0 ) )
		return __subsys_ACPI_Status_Table_Mismatch_Signature;

	out_madt_info->ACPI_table = (__subsystem_ACPI_table_t *) madt_tab_header;

	list_init(&out_madt_info->local_apic_list);
	list_init(&out_madt_info->local_x2apic_list);
	list_init(&out_madt_info->local_sapic_list);

	list_init(&out_madt_info->io_apic_list);
	list_init(&out_madt_info->io_sapic_list);

	list_init(&out_madt_info->core_pic_list);
	list_init(&out_madt_info->legacy_iopic_list);
	list_init(&out_madt_info->htpic_list);
	list_init(&out_madt_info->xiopic_list);
	list_init(&out_madt_info->msipic_list);
	list_init(&out_madt_info->bridgeio_pic_list);
	list_init(&out_madt_info->lpc_pic_list);

	list_init(&out_madt_info->nmi_list);
	list_init(&out_madt_info->local_apic_nmi_list);
	list_init(&out_madt_info->local_x2apic_nmi_list);

	list_init(&out_madt_info->local_apic_addr_override_list);
	list_init(&out_madt_info->intr_src_override_list);
	list_init(&out_madt_info->platform_int_srcs);

	list_init(&out_madt_info->gic_interrupt_list);
	list_init(&out_madt_info->gic_distributer_list);
	list_init(&out_madt_info->gic_redistributer_list);
	list_init(&out_madt_info->gic_translator_list);
	list_init(&out_madt_info->gic_msi_frame_list);

	list_init(&out_madt_info->multiprocessor_wakeup_list);

	const char *const madt_subtables_start = (char *) madt_tab_header + sizeof(ACPI_TABLE_MADT);
	const char *const madt_subtables_end	= (char *) madt_tab_header + madt_tab_header->Length;

	const char* curr_madt_subtable = madt_subtables_start;
	unsigned int table_nr = 1;

	while ( curr_madt_subtable < madt_subtables_end ) {

		debugv_printf_trace("Parsing the ACPI_SIG_MADT table at %p... ", curr_madt_subtable);

		const ACPI_SUBTABLE_HEADER *const table = (ACPI_SUBTABLE_HEADER *) curr_madt_subtable;
		/* Parse the subtable according to the type (@Type) designator */
		status_t status = __acpi_parse_MADT_Information_Subtable(acpi_desc, table, out_madt_info);

		if ( status != SUCCESS )
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("ACPI_SIG_MADT table no. %u: %s.", ACPI, table_nr, _status_description(status)));

		curr_madt_subtable += table->Length;
		table_nr++;
	}

	const ACPI_TABLE_MADT *const madt_tablehdr = (ACPI_TABLE_MADT *) madt_tab_header;

	__subsystem_ACPI_MADT_Local_APIC_Address_Override_Information_t* lapic_addr_override = list_first(&out_madt_info->local_apic_addr_override_list);

	phys_addr_t lapic_physbaseaddr = (lapic_addr_override != NULL) ? lapic_addr_override->physbaseaddr : madt_tablehdr->Address;

	debug_printf_trace("The physical address of the local APIC is %pa.", lapic_physbaseaddr);

	__subsystem_ACPI_MADT_Local_APIC_Information_t* lapic_info = NULL;

	list_foreach(lapic_info, &out_madt_info->local_apic_list, list_entry) {
		lapic_info->physbaseaddr = lapic_physbaseaddr;
		debug_printf_trace("ACPI MADT local APIC is at physical address %pa: APIC_ID=0x%lX | ACPI_Processor_UID=0x%lX.",
								 lapic_info->physbaseaddr, lapic_info->apic_id, lapic_info->acpi_processor_uid);
		syslog_printf_debug(SYSLOG_PRF_PREFIX(ACPI) "Found Local APIC entry %u: (APIC ID: %.2Xh) ACPI Processor UID: %lXh%s" __CONSOLE_ENDL,
								  lapic_info->apic_id, lapic_info->apic_id, lapic_info->acpi_processor_uid, lapic_info->is_enabled ? "." : " (DISABLED)");
	}

	[[maybe_unused]] const __subsystem_ACPI_MADT_Local_SAPIC_Information_t* local_sapic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_Local_x2APIC_Information_t* local_x2apic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_IO_APIC_Information_t* io_apic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_IO_SAPIC_Information_t* io_sapic_info = NULL;

	list_foreach(local_sapic_info, &out_madt_info->local_sapic_list, list_entry) {
		debug_printf_trace("ACPI MADT Local SAPIC is at physical address %pa: SAPIC_ID=0x%lX | SAPIC_EID=0x%lX | APIC_Processor_ID=0x%lX | ACPI_Processor_UID=0x%lX | IsEanbled=%d.",
								 local_sapic_info->physbaseaddr, local_sapic_info->sapic_id, local_sapic_info->sapic_eid, local_sapic_info->acpi_processor_id,
								 local_sapic_info->acpi_processor_uid, local_sapic_info->is_enabled);
	}

	list_foreach(local_x2apic_info, &out_madt_info->local_x2apic_list, list_entry) {
		debug_printf_trace("ACPI MADT Local x2APIC is at physical address %pa: x2APIC_ID=0x%lX | ACPI_Processor_UID=0x%lX | IsEnabled=%d.",
								 local_x2apic_info->physbaseaddr, local_x2apic_info->x2apic_id, local_x2apic_info->acpi_processor_uid, local_x2apic_info->is_enabled);
	}

	list_foreach(io_apic_info, &out_madt_info->io_apic_list, list_entry) {
		debug_printf_trace("ACPI MADT I/O APIC is at physical address %pa: APIC_ID=0x%lX | APIC_GSI_Base=%lu.",
								 io_apic_info->physbaseaddr, io_apic_info->apic_id, io_apic_info->gsi_base);
	}

	list_foreach(io_sapic_info, &out_madt_info->io_sapic_list, list_entry) {
		debug_printf_trace("ACPI MADT I/O SAPIC is at physical address %pa: SAPIC_ID=0x%lX | SAPIC_GSI=%u.",
								 io_sapic_info->physbaseaddr, io_sapic_info->apic_id, io_sapic_info->gsi_base);
	}

	[[maybe_unused]] const __subsystem_ACPI_MADT_Core_PIC_Information_t* core_pic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_Legacy_IO_PIC_Information_t* legacy_iopic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_HyperTransport_PIC_Information_t* htpic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_Extended_IO_PIC_Information_t* xiopic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_MSI_PIC_Information_t* msipic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_Bridge_IO_PIC_Information_t* bridgeio_pic_info = NULL;
	[[maybe_unused]] const __subsystem_ACPI_MADT_LPC_PIC_Information_t* lpc_pic_info = NULL;

	list_foreach(core_pic_info, &out_madt_info->core_pic_list, list_entry) {
		debug_printf_trace("ACPI MADT Core PIC's ACPI_Processor_ID=0x%lX | Physical_Processor_ID=0x%lX | FLAGS=0x%lX.",
								 core_pic_info->acpi_processor_id, core_pic_info->physical_processor_id, core_pic_info->flags);
	}

	list_foreach(legacy_iopic_info, &out_madt_info->legacy_iopic_list, list_entry) {
		debug_printf_trace("ACPI MADT Legacy I/O PIC is at physical address %pa: Legacy_IOPIC_Length=0x%lX | Cascade_Vector=0x%lX | Cascade_Mapping=0x%lX.",
								 legacy_iopic_info->physbaseaddr, legacy_iopic_info->length, legacy_iopic_info->cascade_vector, legacy_iopic_info->cascade_mapping);
	}

	list_foreach(htpic_info, &out_madt_info->htpic_list, list_entry) {
		debug_printf_trace("ACPI MADT HyperTransport PIC is at physical address %pa: HyperTransport_PIC_Length=0x%lX | HyperTransport_PIC_Cascade_Vector=0x%lX.",
								 htpic_info->physbaseaddr, htpic_info->length, htpic_info->cascade_vector);
	}

	list_foreach(xiopic_info, &out_madt_info->xiopic_list, list_entry) {
		debug_printf_trace("ACPI MADT Extended I/O PIC's Cascade_Vector=0x%lX | Node=0x%lX | Node_Map=0x%lX.",
								 xiopic_info->cascade_vector, xiopic_info->node, xiopic_info->node_map);
	}

	list_foreach(msipic_info, &out_madt_info->msipic_list, list_entry) {
		debug_printf_trace("ACPI MADT HyperTransport PIC is at physical address %pa: MSI_PIC_Start=0x%lX | MSI_PIC_Count=0x%lX.",
								 msipic_info->physbaseaddr, msipic_info->start, msipic_info->count);
	}

	list_foreach(bridgeio_pic_info, &out_madt_info->bridgeio_pic_list, list_entry) {
		debug_printf_trace("ACPI MADT Bridge I/O PIC is at physical address %pa: BridgeIO_PIC_Length=0x%lX | BridgeIO_PIC_Hardware_Id=0x%lX | BridgeIO_PIC_GSI_Base=%lu.",
								 bridgeio_pic_info->physbaseaddr, bridgeio_pic_info->length, bridgeio_pic_info->hwid, bridgeio_pic_info->gsi_base);
	}

	list_foreach(lpc_pic_info, &out_madt_info->lpc_pic_list, list_entry) {
		debug_printf_trace("ACPI MADT LPC PIC is at physical address %pa: LPC_PIC_Length=0x%lX | LPC_PIC_Cascade_Vector=0x%lX.",
								 lpc_pic_info->physbaseaddr, lpc_pic_info->length, lpc_pic_info->cascade_vector);
	}

	debug_printf_trace("The enumeration of the ACPI MADT table (ACPI_SIG_MADT) at %p has been completed.", madt_tab_header);

	ON_DEBUG (__subsystem_ACPI_print_MADT_information(acpi_desc, out_madt_info));

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __acpi_parse_MMCFG_Information
 * Description   : Parse the PCI Express Memory-Mapped Configuration Space address description table (ACPI MCFG)
 *                 and MMCFG Allocation subtable @acpi_mmcfg_table into @out_mmcfg_info.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes         : Conforms to PCI SIG Firmware Specification Revision 3.0.
 ******************************************************************************************************************/

extern status_t
__acpi_enumerate_MMCFG_Information (const __subsystem_ACPI_descriptor_t *const acpi_desc, __subsystem_ACPI_MMCFG_Information_t *const out_mmcfg_info,
												const unsigned int instance)
{
	debug_printf_function_trace("acpi_desc=%p,out_mmcfg_info=%p,instance=%u", acpi_desc, out_mmcfg_info, instance);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_mmcfg_info != NULL );

	/* _________________________________________________________________________________________
	 * Enumerate PCI Express MMCONFIG Table (ACPI_SIG_MCFG) into @out_mmcfg_info.
	 */

	const ACPI_TABLE_HEADER* mmcfg_tab_header;
	ACPI_STATUS acpi_status = AcpiGetTable(ACPI_SIG_MCFG, instance, (ACPI_TABLE_HEADER **) &mmcfg_tab_header);

	if ( ACPI_FAILURE(acpi_status) || mmcfg_tab_header == NULL ) {
		debug_puts_trace("ERROR: Could not enumerate the ACPI MMCONFIG table (ACPI_SIG_MCFG) -- Table could not be found!");
		return __subsys_ACPI_Status(acpi_status);
	}

	if ( unlikely ( mmcfg_tab_header == NULL ) )
		return __sys_Status_ERROR_General_Fault;

	debug_printf_trace("Enumerating the ACPI MMCONFIG table (ACPI_SIG_MCFG) at %p... ", mmcfg_tab_header);
	syslog_printf_verbose(SYSLOG_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_C_BRWHITE "Enumerating the ACPI MMCONFIG table (ACPI_SIG_MCFG) at %p... " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
								 mmcfg_tab_header);

	if ( unlikely ( memcmp(mmcfg_tab_header->Signature, ACPI_SIG_MCFG, sizeof(ACPI_SIG_MCFG) - 1) != 0 ) )
		return __subsys_ACPI_Status_Table_Mismatch_Signature;

	out_mmcfg_info->ACPI_table = (__subsystem_ACPI_table_t *) mmcfg_tab_header;

	list_init(&out_mmcfg_info->mmcfg_allocation_list);

	const ACPI_TABLE_MCFG *const mmcfg_table = (ACPI_TABLE_MCFG *) mmcfg_tab_header;

	const char *const mmcfg_allocation_tab_start = (char *) mmcfg_table + sizeof(ACPI_TABLE_MCFG);
	const char *const mmcfg_allocation_tab_end	= (char *) mmcfg_table + mmcfg_tab_header->Length;

	const char* curr_mmcfg_allocation_subtable = mmcfg_allocation_tab_start;
	unsigned int table_nr = 1;

	while ( curr_mmcfg_allocation_subtable < mmcfg_allocation_tab_end ) {

		debugv_printf_trace("Parsing the ACPI_SIG_MCFG table at %p... ", curr_mmcfg_allocation_subtable);

		__subsystem_ACPI_MMCFG_Allocation_Information_t* mmcfg_alloc_info = kmemallocate(sizeof(*mmcfg_alloc_info));

		if ( unlikely ( mmcfg_alloc_info == NULL ) )
			return __sys_Status_ERROR_Out_Of_Memory;

		const ACPI_MCFG_ALLOCATION *const mmcfg_alloc_tab = (ACPI_MCFG_ALLOCATION *) curr_mmcfg_allocation_subtable;
		/* Parse the subtable according to the type (@Type) designator */
		status_t status = __acpi_parse_MMCFG_Allocation_Information_Subtable(acpi_desc, mmcfg_alloc_tab, mmcfg_alloc_info);

		if ( status != SUCCESS )
			syslog_printf_debug(SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS("ACPI_SIG_MCFG table no. %u: %s.", ACPI, table_nr, _status_description(status)));

		curr_mmcfg_allocation_subtable += sizeof(ACPI_MCFG_ALLOCATION);
		table_nr++;
	}

	debug_printf_trace("The enumeration of the ACPI MMCFG table (ACPI_SIG_MCFG) at %p has been completed.", mmcfg_tab_header);

	ON_DEBUG (__subsystem_ACPI_print_MMCFG_information(acpi_desc, out_mmcfg_info));

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
