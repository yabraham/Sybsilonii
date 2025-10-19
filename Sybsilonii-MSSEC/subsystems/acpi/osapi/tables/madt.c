
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/tables/madt.c                                                  **
 **  Description : Parsing and decoding of the ACPI Multiple APIC Description Tables (MADT).      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPI Multiple APIC Description Table (MADT) describes all interrupt controllers and      **
 **  interrupts for the entire system in a uniform interrupt model implementation.                **
 **  All addresses in the MADT are processor-relative physical addresses.                         **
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
 **  ACPI Specification Version 6.5” (released August 2022) - governed by the ACPI Forum of the   **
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
#include <subsystems/acpi.h>
#include <subsystems/acpi/tables/madt.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/system_information.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <error-handling/status_information_stackable.h>
#include <locale/symbols.h>
#include <syslogger.h>
#include <debugging.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t parse_madt_local_apic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_local_apic_table);
static status_t parse_madt_local_x2apic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_local_x2apic_table);
static status_t parse_madt_local_sapic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_local_sapic_table);
static status_t parse_madt_io_apic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_io_apic_table);
static status_t parse_madt_io_sapic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_io_sapic_table);
static status_t parse_madt_interrupt_source_override_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_int_src_ovr_table);
static status_t parse_madt_nmi_source_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_nmi_table);
static status_t parse_madt_local_apic_nmi_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_local_apic_nmi_table);
static status_t parse_madt_local_x2apic_nmi_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_x2apic_nmi_table);
static status_t parse_madt_local_apic_address_override_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_io_table);
static status_t parse_madt_interrupt_source_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_int_src_table);
static status_t parse_madt_gic_interrupt_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_interrupt);
static status_t parse_madt_gic_distributer_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_distributer);
static status_t parse_madt_gic_msi_frame_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_msi_frame);
static status_t parse_madt_gic_redistributer_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_redistributer);
static status_t parse_madt_gic_translator_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_translator);
static status_t parse_madt_multiprocessor_wakeup_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_multiprocessor_wakeup);
static status_t parse_madt_core_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_core_pic);
static status_t parse_madt_legacy_io_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_legacy_pic);
static status_t parse_madt_hypertransport_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_hypertransport_pic);
static status_t parse_madt_extended_io_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_extended_io_pic);
static status_t parse_madt_msi_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_msi_pic);
static status_t parse_madt_bridge_io_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_bridge_io_pic);
static status_t parse_madt_lpc_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_lpc_pic);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _                                 //
 //  |  ACPI structures parsing functions implementation (public)  |                                //
 //  V                                                             V                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __acpi_parse_MADT_Information_Subtable
 * Description   : Parse the ACPI MADT Information (Type 4) Subtable @acpi_info into @processor_info.
 ******************************************************************************************************************/

extern status_t
__acpi_parse_MADT_Information_Subtable (const __subsystem_ACPI_descriptor_t *const acpi, const void *const acpi_madt_table,
													 __subsystem_ACPI_MADT_Information_t *const out_madt_info)
{
	debug_printf_function_trace("acpi=%p,acpi_madt_table=%p,out_madt_info=%p", acpi, acpi_madt_table, out_madt_info);

	function_precondition ( acpi != NULL );
	function_precondition ( acpi_madt_table != NULL );
	function_precondition ( out_madt_info != NULL );

	const ACPI_SUBTABLE_HEADER *const madt_subtable = acpi_madt_table;

	status_t status = __sys_Status_ERROR_General_Fault;

	switch ( madt_subtable->Type ) {

	case ACPI_MADT_TYPE_LOCAL_APIC:				 status = parse_madt_local_apic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LOCAL_X2APIC:			 status = parse_madt_local_x2apic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LOCAL_SAPIC:				 status = parse_madt_local_sapic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_IO_APIC:					 status = parse_madt_io_apic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_IO_SAPIC:					 status = parse_madt_io_sapic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_INTERRUPT_OVERRIDE:	 status = parse_madt_interrupt_source_override_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_NMI_SOURCE:				 status = parse_madt_nmi_source_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LOCAL_APIC_NMI:			 status = parse_madt_local_apic_nmi_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LOCAL_APIC_OVERRIDE:	 status = parse_madt_local_apic_address_override_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_INTERRUPT_SOURCE:		 status = parse_madt_interrupt_source_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LOCAL_X2APIC_NMI:		 status = parse_madt_local_x2apic_nmi_subtable(out_madt_info, madt_subtable); break;

	case ACPI_MADT_TYPE_GENERIC_INTERRUPT:		 status = parse_madt_gic_interrupt_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_GENERIC_DISTRIBUTOR:	 status = parse_madt_gic_distributer_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_GENERIC_MSI_FRAME:		 status = parse_madt_gic_msi_frame_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_GENERIC_REDISTRIBUTOR: status = parse_madt_gic_redistributer_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_GENERIC_TRANSLATOR:	 status = parse_madt_gic_translator_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_MULTIPROC_WAKEUP:		 status = parse_madt_multiprocessor_wakeup_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_CORE_PIC:					 status = parse_madt_core_pic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LIO_PIC:					 status = parse_madt_legacy_io_pic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_HT_PIC:					 status = parse_madt_hypertransport_pic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_EIO_PIC:					 status = parse_madt_extended_io_pic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_MSI_PIC:					 status = parse_madt_msi_pic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_BIO_PIC:					 status = parse_madt_bridge_io_pic_subtable(out_madt_info, madt_subtable); break;
	case ACPI_MADT_TYPE_LPC_PIC:					 status = parse_madt_lpc_pic_subtable(out_madt_info, madt_subtable); break;

	default:
		debug_printf_trace("Unknown MADT subtable type %u at %p.", madt_subtable->Type, madt_subtable);
		break;

	} /* switch */

	return status;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : parse_madt_local_apic_subtable
 * Description   : Add and encapsulate a (parsed) local APIC information into MADT information block @madt_info.
 ******************************************************************************************************************/

static status_t
parse_madt_local_apic_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER *const madt_local_apic_table)
{
	debug_printf_function_trace("madt_info=%p,madt_local_apic_table=%p", madt_info, madt_local_apic_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_local_apic_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_local_apic_table)->Type == ACPI_MADT_TYPE_LOCAL_APIC );

	debug_printf_trace("The MADT subtable at %p describes a Local APIC device (ACPI MADT type %u).",
							 madt_local_apic_table, madt_local_apic_table->Type);

#define LAPIC_F_IS_ENABLED				1
#define LAPIC_F_IS_ONLINE_CAPABLE	2

	const ACPI_MADT_LOCAL_APIC *const local_apic_subtable = (ACPI_MADT_LOCAL_APIC *) madt_local_apic_table;

	if ( !(local_apic_subtable->LapicFlags & LAPIC_F_IS_ENABLED) && !(local_apic_subtable->LapicFlags & LAPIC_F_IS_ONLINE_CAPABLE) ) {
		define_function_warning(0, "The local APIC entry in the ACPI_MADT table is not online capable and cannot be enabled");
		return function_warning_reference(0);
	}

	__subsystem_ACPI_MADT_Local_APIC_Information_t* local_apic_info = kmemallocate(sizeof(*local_apic_info));

	if ( unlikely ( local_apic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	local_apic_info->apic_id				= local_apic_subtable->Id;
	local_apic_info->is_enabled			= local_apic_subtable->LapicFlags & LAPIC_F_IS_ENABLED;
	local_apic_info->acpi_processor_uid	= local_apic_subtable->ProcessorId;

	debug_printf_trace("apic_id=0x%lX,is_enabled=%d,is_online_capable=%d,acpi_processor_uid=0x%lX",
							 local_apic_info->apic_id, local_apic_info->is_enabled, local_apic_subtable->LapicFlags & LAPIC_F_IS_ONLINE_CAPABLE,
							 local_apic_info->acpi_processor_uid);

	local_apic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_local_apic_table;

	list_append(&madt_info->local_apic_list, local_apic_info, list_entry);

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function name : parse_madt_local_x2apic_nmi_subtable
 * Description   : Add and encapsulate a (parsed) local x2APIC information into MADT information block @madt_info.
 *********************************************************************************************************************/

static status_t
parse_madt_local_x2apic_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_local_x2apic_table)
{
	debug_printf_function_trace("madt_info=%p,madt_local_x2apic_table=%p", madt_info, madt_local_x2apic_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_local_x2apic_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_local_x2apic_table)->Type == ACPI_MADT_TYPE_LOCAL_X2APIC );

	debug_printf_trace("The MADT subtable at %p describes a x2APIC device (ACPI MADT type %u).",
							 madt_local_x2apic_table, madt_local_x2apic_table->Type);

	const ACPI_MADT_LOCAL_X2APIC *const local_x2apic_subtable = (ACPI_MADT_LOCAL_X2APIC *) madt_local_x2apic_table;

	define_function_error(Status_Code_ERROR_Function_Specific_0,
								 "The local x2APIC entry in the ACPI_MADT table is not online capable and so cannot be enabled");

	if ( !(local_x2apic_subtable->LapicFlags & 1) && !(local_x2apic_subtable->LapicFlags & 0x2) )
		return function_error_reference (Status_Code_ERROR_Function_Specific_0);

	__subsystem_ACPI_MADT_Local_x2APIC_Information_t* local_x2apic_info = kmemallocate(sizeof(*local_x2apic_info));

	if ( unlikely ( local_x2apic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	local_x2apic_info->x2apic_id				= local_x2apic_subtable->LocalApicId;
	local_x2apic_info->is_enabled				= local_x2apic_subtable->LapicFlags & 1;
	local_x2apic_info->acpi_processor_uid	= local_x2apic_subtable->Uid;

	debug_printf_trace("x2apic_id=0x%lX,is_enabled=%d,acpi_processor_uid=0x%lX",
							 local_x2apic_info->x2apic_id, local_x2apic_info->is_enabled, local_x2apic_info->acpi_processor_uid);

	local_x2apic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_local_x2apic_table;

	list_append(&madt_info->local_x2apic_list, local_x2apic_info, list_entry);

	return SUCCESS;
}

/* __________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************************
 * Function name : parse_madt_local_sapic_subtable
 * Description   : Add and encapsulate a (parsed) local Streamlined APIC information into MADT information block @madt_info.
 *****************************************************************************************************************************/

static status_t
parse_madt_local_sapic_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_local_sapic_table)
{
	debug_printf_function_trace("madt_info=%p,madt_local_sapic_table=%p", madt_info, madt_local_sapic_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_local_sapic_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_local_sapic_table)->Type == ACPI_MADT_TYPE_LOCAL_SAPIC );

	debug_printf_trace("The MADT subtable %p describes a Local Streamlined APIC device (ACPI MADT type %u).",
							 madt_local_sapic_table, madt_local_sapic_table->Type);

	const ACPI_MADT_LOCAL_SAPIC *const local_sapic_subtable = (ACPI_MADT_LOCAL_SAPIC *) madt_local_sapic_table;

	define_function_error(Status_Code_ERROR_Function_Specific_0,
								 "The local Streamlined APIC entry in the ACPI_MADT table is not online capable and so cannot be enabled");

	if ( !(local_sapic_subtable->LapicFlags & 1) && !(local_sapic_subtable->LapicFlags & 0x2) )
		return function_error_reference (Status_Code_ERROR_Function_Specific_0);

	__subsystem_ACPI_MADT_Local_SAPIC_Information_t* local_sapic_info = kmemallocate(sizeof(*local_sapic_info));

	if ( unlikely ( local_sapic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	local_sapic_info->sapic_id				 = local_sapic_subtable->Id;
	local_sapic_info->sapic_eid			 = local_sapic_subtable->Eid;
	local_sapic_info->is_enabled			 = local_sapic_subtable->LapicFlags & 1;
	local_sapic_info->acpi_processor_id	 = local_sapic_subtable->ProcessorId;
	local_sapic_info->acpi_processor_uid = local_sapic_subtable->Uid;

	debug_printf_trace("sapic_id=0x%lX,sapic_eid=0x%lX,is_enabled=%d,acpi_processor_id=0x%lX,acpi_processor_uid=%lX,acpi_processor_uid_string=%s",
							 local_sapic_info->sapic_id, local_sapic_info->sapic_eid, local_sapic_info->is_enabled,
							 local_sapic_info->acpi_processor_id, local_sapic_info->acpi_processor_uid);

	local_sapic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_local_sapic_table;

	list_append(&madt_info->local_sapic_list, local_sapic_info, list_entry);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : parse_madt_io_apic_subtable
 * Description   : Add and encapsulate a (parsed) I/O APIC information into MADT information block @madt_info.
 **********************************************************************************************************************/

static status_t
parse_madt_io_apic_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER *const madt_io_apic_table)
{
	debug_printf_function_trace("madt_info=%p,madt_io_apic_table=%p", madt_info, madt_io_apic_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_io_apic_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_io_apic_table)->Type == ACPI_MADT_TYPE_IO_APIC );

	debug_printf_trace("The MADT subtable at %p describes a I/O APIC device (ACPI MADT type %u).",
							 madt_io_apic_table, madt_io_apic_table->Type);

	__subsystem_ACPI_MADT_IO_APIC_Information_t* io_apic_info = kmemallocate(sizeof(*io_apic_info));

	if ( unlikely ( io_apic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_IO_APIC *const io_apic_subtable = (ACPI_MADT_IO_APIC *) madt_io_apic_table;

	io_apic_info->physbaseaddr = io_apic_subtable->Address;
	io_apic_info->apic_id		= io_apic_subtable->Id;
	io_apic_info->gsi_base		= io_apic_subtable->GlobalIrqBase;

	debug_printf_trace("physbaseaddr=%pa,apic_id=0x%lX,gsi_base=%u", io_apic_info->physbaseaddr, io_apic_info->apic_id, io_apic_info->gsi_base);

	io_apic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_io_apic_table;

	list_append(&madt_info->io_apic_list, io_apic_info, list_entry);

	return SUCCESS;
}

/* ________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function name : parse_madt_io_sapic_subtable
 * Description   : Add and encapsulate a (parsed) I/O Streamlined APIC information into MADT information block @madt_info.
 ***************************************************************************************************************************/

static status_t
parse_madt_io_sapic_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_iosapic_table)
{
	debug_printf_function_trace("madt_info=%p,madt_iosapic_table=%p", madt_info, madt_iosapic_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_iosapic_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_iosapic_table)->Type == ACPI_MADT_TYPE_IO_SAPIC );

	debug_printf_trace("The MADT subtable at %p describes a I/O Streamlined APIC device (ACPI MADT type %u).",
							 madt_iosapic_table, madt_iosapic_table->Type);

	__subsystem_ACPI_MADT_IO_SAPIC_Information_t* io_sapic_info = kmemallocate(sizeof(*io_sapic_info));

	if ( unlikely ( io_sapic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_IO_SAPIC *const iosapic_subtable = (ACPI_MADT_IO_SAPIC *) madt_iosapic_table;

	io_sapic_info->physbaseaddr = iosapic_subtable->Address;
	io_sapic_info->apic_id		 = iosapic_subtable->Id;
	io_sapic_info->gsi_base		 = iosapic_subtable->GlobalIrqBase;

	debug_printf_trace("physbaseaddr=%pa,apic_id=0x%lX,gsi_base=%u", io_sapic_info->physbaseaddr, io_sapic_info->apic_id, io_sapic_info->gsi_base);

	io_sapic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_iosapic_table;

	list_append(&madt_info->io_sapic_list, io_sapic_info, list_entry);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function name : parse_madt_interrupt_source_subtable
 * Description   : Add and encapsulate a (parsed) Interrupt Source information into MADT information block @madt_info.
 **************************************************************************************************************************/

static status_t
parse_madt_interrupt_source_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_int_src_table)
{
	debug_printf_function_trace("madt_info=%p,madt_int_src_table=%p", madt_info, madt_int_src_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_int_src_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_int_src_table)->Type == ACPI_MADT_TYPE_INTERRUPT_SOURCE );

	debug_printf_trace("The MADT subtable at %p describes a Interrupt Source object (ACPI MADT type %u).",
							 madt_int_src_table, madt_int_src_table->Type);

	__subsystem_ACPI_MADT_Platform_Int_Srcs_Information_t* intsrc_info = kmemallocate(sizeof(*intsrc_info));

	if ( unlikely ( intsrc_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	intsrc_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_int_src_table;

	list_append(&madt_info->platform_int_srcs, intsrc_info, list_entry);

	return SUCCESS;
}

/* _____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************************
 * Function name : parse_madt_interrupt_source_override_subtable
 * Description   : Add and encapsulate a (parsed) Interrupt Source Override information into MADT information block @madt_info.
 ********************************************************************************************************************************/

static status_t
parse_madt_interrupt_source_override_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER *const madt_int_src_over_table)
{
	debug_printf_function_trace("madt_info=%p,madt_int_src_over_table=%p", madt_info, madt_int_src_over_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_int_src_over_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_int_src_over_table)->Type == ACPI_MADT_TYPE_INTERRUPT_OVERRIDE );

	debug_printf_trace("The MADT subtable at %p describes an Interrupt Source Override object (ACPI MADT type %u).",
							 madt_int_src_over_table, madt_int_src_over_table->Type);

	__subsystem_ACPI_MADT_IntSrc_Override_Information_t* intsrc_override_info = kmemallocate(sizeof(*intsrc_override_info));

	if ( unlikely ( intsrc_override_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	intsrc_override_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_int_src_over_table;

	list_append(&madt_info->intr_src_override_list, intsrc_override_info, list_entry);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : parse_madt_nmi_source_subtable
 * Description   : Add and encapsulate a (parsed) NMI Source information into MADT information block @madt_info.
 **********************************************************************************************************************/

static status_t
parse_madt_nmi_source_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_nmisrc_table)
{
	debug_printf_function_trace("madt_info=%p,madt_nmisrc_table=%p", madt_info, madt_nmisrc_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_nmisrc_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_nmisrc_table)->Type == ACPI_MADT_TYPE_NMI_SOURCE );

	debug_printf_trace("The MADT subtable at %p describes an NMI Source object (ACPI MADT type %u).",
							 madt_nmisrc_table, madt_nmisrc_table->Type);

	__subsystem_ACPI_MADT_NMI_Information_t* nmi_info = kmemallocate(sizeof(*nmi_info));

	if ( unlikely ( nmi_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	nmi_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_nmisrc_table;

	list_append(&madt_info->nmi_list, nmi_info, list_entry);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function name : parse_madt_nmi_source_subtable
 * Description   : Add and encapsulate a (parsed) NMI of a local APIC information into MADT information block @madt_info.
 **************************************************************************************************************************/

static status_t
parse_madt_local_apic_nmi_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_local_apic_nmi_table)
{
	debug_printf_function_trace("madt_info=%p,madt_local_apic_nmi_table=%p", madt_info, madt_local_apic_nmi_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_local_apic_nmi_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_local_apic_nmi_table)->Type == ACPI_MADT_TYPE_LOCAL_APIC_NMI );

	debug_printf_trace("The MADT subtable at %p describes a Local APIC NMI object (ACPI MADT type %u).",
							 madt_local_apic_nmi_table, madt_local_apic_nmi_table->Type);

	__subsystem_ACPI_MADT_Local_APIC_NMI_Information_t* lapic_nmi_info = kmemallocate(sizeof(*lapic_nmi_info));

	if ( unlikely ( lapic_nmi_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	lapic_nmi_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_local_apic_nmi_table;

	list_append(&madt_info->local_apic_nmi_list, lapic_nmi_info, list_entry);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function name : parse_madt_local_x2apic_nmi_subtable
 * Description   : Add and encapsulate a (parsed) NMI of an I/O APIC information into MADT information block @madt_info.
 **************************************************************************************************************************/

static status_t
parse_madt_local_x2apic_nmi_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_local_x2apic_nmi_table)
{
	debug_printf_function_trace("madt_info=%p,madt_local_x2apic_nmi_table=%p", madt_info, madt_local_x2apic_nmi_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_local_x2apic_nmi_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_local_x2apic_nmi_table)->Type == ACPI_MADT_TYPE_LOCAL_X2APIC_NMI );

	debug_printf_trace("The MADT subtable at %p describes a x2APIC NMI object (ACPI MADT type %u).",
							 madt_local_x2apic_nmi_table, madt_local_x2apic_nmi_table->Type);

	__subsystem_ACPI_MADT_Local_x2APIC_NMI_Information_t* local_x2apic_nmi_info = kmemallocate(sizeof(*local_x2apic_nmi_info));

	if ( unlikely ( local_x2apic_nmi_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	local_x2apic_nmi_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_local_x2apic_nmi_table;

	list_append(&madt_info->local_x2apic_nmi_list, local_x2apic_nmi_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_local_apic_address_override_subtable
 * Description   : Add and encapsulate a (parsed) Address Override of a local APIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_local_apic_address_override_subtable (__subsystem_ACPI_MADT_Information_t *const madt_info, const ACPI_SUBTABLE_HEADER* madt_local_apic_addr_ovr_table)
{
	debug_printf_function_trace("madt_info=%p,madt_local_apic_addr_ovr_table=%p", madt_info, madt_local_apic_addr_ovr_table);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_local_apic_addr_ovr_table != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_local_apic_addr_ovr_table)->Type == ACPI_MADT_TYPE_LOCAL_APIC_OVERRIDE );

	debug_printf_trace("The MADT subtable at %p describes a Local APIC Address Override entry (ACPI MADT type %u).",
							 madt_local_apic_addr_ovr_table, madt_local_apic_addr_ovr_table->Type);

	__subsystem_ACPI_MADT_Local_APIC_Address_Override_Information_t* local_apic_addr_override_info = kmemallocate(sizeof(*local_apic_addr_override_info));

	if ( unlikely ( local_apic_addr_override_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_LOCAL_APIC_OVERRIDE *const local_apic_override_subtable = (ACPI_MADT_LOCAL_APIC_OVERRIDE *) madt_local_apic_addr_ovr_table;

	local_apic_addr_override_info->physbaseaddr = local_apic_override_subtable->Address;
	local_apic_addr_override_info->ACPI_table	  = (__subsystem_ACPI_subtable_t *) madt_local_apic_addr_ovr_table;

	list_append(&madt_info->local_apic_addr_override_list, local_apic_addr_override_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_interrupt_subtable
 * Description   : Add and encapsulate a (parsed) GIC Interrupt information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_gic_interrupt_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_interrupt)
{
	debug_printf_function_trace("madt_info=%p,madt_gic_interrupt=%p", madt_info, madt_gic_interrupt);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_gic_interrupt != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_gic_interrupt)->Type == ACPI_MADT_TYPE_GENERIC_INTERRUPT );

	debug_printf_trace("The MADT subtable at %p describes a GIC Interrupt entry (ACPI MADT type %u).",
							 madt_gic_interrupt, madt_gic_interrupt->Type);

	__subsystem_ACPI_MADT_GIC_Interrupt_Information_t* gic_intr_info = kmemallocate(sizeof(*gic_intr_info));

	if ( unlikely ( gic_intr_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_GENERIC_INTERRUPT *const gic_intr_subtable = (ACPI_MADT_GENERIC_INTERRUPT *) madt_gic_interrupt;

	gic_intr_info->physbaseaddr					= gic_intr_subtable->BaseAddress;
	gic_intr_info->cpu_iface_number			 	= gic_intr_subtable->CpuInterfaceNumber;
	gic_intr_info->acpi_processor_uid			= gic_intr_subtable->Uid;
	gic_intr_info->flags			 					= gic_intr_subtable->Flags;
	gic_intr_info->parking_protocol_version	= gic_intr_subtable->ParkingVersion;
	gic_intr_info->gsiv								= gic_intr_subtable->PerformanceInterrupt;
	gic_intr_info->parked_address					= gic_intr_subtable->ParkedAddress;
	gic_intr_info->gicv_physbaseaddr				= gic_intr_subtable->GicvBaseAddress;
	gic_intr_info->gich_physbaseaddr				= gic_intr_subtable->GichBaseAddress;
	gic_intr_info->vgic_interrupt					= gic_intr_subtable->VgicInterrupt;
	gic_intr_info->gicr_physbaseaddr				= gic_intr_subtable->GicrBaseAddress;
	gic_intr_info->mpidr			 					= gic_intr_subtable->ArmMpidr;
	gic_intr_info->power_efficiency_class		= gic_intr_subtable->EfficiencyClass;
	gic_intr_info->spe_overflow_interrupt		= gic_intr_subtable->SpeInterrupt;
	gic_intr_info->trbe_interrupt			 		= gic_intr_subtable->TrbeInterrupt;

	gic_intr_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_gic_interrupt;

	list_append(&madt_info->gic_interrupt_list, gic_intr_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_distributer_subtable
 * Description   : Add and encapsulate a (parsed) GIC Distributer information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_gic_distributer_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_distributer)
{
	debug_printf_function_trace("madt_info=%p,madt_gic_distributer=%p", madt_info, madt_gic_distributer);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_gic_distributer != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_gic_distributer)->Type == ACPI_MADT_TYPE_GENERIC_DISTRIBUTOR );

	debug_printf_trace("The MADT subtable at %p describes a GIC Distributer entry (ACPI MADT type %u).",
							 madt_gic_distributer, madt_gic_distributer->Type);

	__subsystem_ACPI_MADT_GIC_Distributer_Information_t* gic_dist_info = kmemallocate(sizeof(*gic_dist_info));

	if ( unlikely ( gic_dist_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_GENERIC_DISTRIBUTOR *const gic_dist_subtable = (ACPI_MADT_GENERIC_DISTRIBUTOR *) madt_gic_distributer;

	gic_dist_info->physbaseaddr 		 = gic_dist_subtable->BaseAddress;
	gic_dist_info->gic_id		 		 = gic_dist_subtable->GicId;
	gic_dist_info->gic_version	 	 	 = gic_dist_subtable->Version;
	gic_dist_info->global_vector_base = gic_dist_subtable->GlobalIrqBase;

	gic_dist_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_gic_distributer;

	list_append(&madt_info->gic_distributer_list, gic_dist_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_msi_frame_subtable
 * Description   : Add and encapsulate a (parsed) GIC MSI Frame information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_gic_msi_frame_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_msi_frame)
{
	debug_printf_function_trace("madt_info=%p,madt_gic_msi_frame=%p", madt_info, madt_gic_msi_frame);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_gic_msi_frame != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_gic_msi_frame)->Type == ACPI_MADT_TYPE_GENERIC_MSI_FRAME );

	debug_printf_trace("The MADT subtable at %p describes a GIC MSI Frame entry (ACPI MADT type %u).",
							 madt_gic_msi_frame, madt_gic_msi_frame->Type);

	__subsystem_ACPI_MADT_GIC_MSI_Frame_Information_t* gic_msi_frame_info = kmemallocate(sizeof(*gic_msi_frame_info));

	if ( unlikely ( gic_msi_frame_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_GENERIC_MSI_FRAME *const gic_msi_frame_subtable = (ACPI_MADT_GENERIC_MSI_FRAME *) madt_gic_msi_frame;

	gic_msi_frame_info->physbaseaddr = gic_msi_frame_subtable->BaseAddress;
	gic_msi_frame_info->msi_frame_id = gic_msi_frame_subtable->MsiFrameId;
	gic_msi_frame_info->flags			= gic_msi_frame_subtable->Flags;
	gic_msi_frame_info->spi_base		= gic_msi_frame_subtable->SpiBase;
	gic_msi_frame_info->spi_count		= gic_msi_frame_subtable->SpiCount;

	gic_msi_frame_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_gic_msi_frame;

	list_append(&madt_info->gic_msi_frame_list, gic_msi_frame_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_redistributer_subtable
 * Description   : Add and encapsulate a (parsed) GIC Redistributer information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_gic_redistributer_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_redistributer)
{
	debug_printf_function_trace("madt_info=%p,madt_gic_redistributer=%p", madt_info, madt_gic_redistributer);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_gic_redistributer != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_gic_redistributer)->Type == ACPI_MADT_TYPE_GENERIC_REDISTRIBUTOR );

	debug_printf_trace("The MADT subtable at %p describes a GIC Redistributer entry (ACPI MADT type %u).",
							 madt_gic_redistributer, madt_gic_redistributer->Type);

	__subsystem_ACPI_MADT_GIC_Redistributer_Information_t* gic_redistrib_info = kmemallocate(sizeof(*gic_redistrib_info));

	if ( unlikely ( gic_redistrib_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_GENERIC_REDISTRIBUTOR *const gic_redistrib_subtable = (ACPI_MADT_GENERIC_REDISTRIBUTOR *) madt_gic_redistributer;

	gic_redistrib_info->physbaseaddr = gic_redistrib_subtable->BaseAddress;
	gic_redistrib_info->length			= gic_redistrib_subtable->Length;

	gic_redistrib_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_gic_redistributer;

	list_append(&madt_info->gic_redistributer_list, gic_redistrib_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_translator_subtable
 * Description   : Add and encapsulate a (parsed) GIC Translator information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_gic_translator_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_gic_translator)
{
	debug_printf_function_trace("madt_info=%p,madt_gic_translator=%p", madt_info, madt_gic_translator);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_gic_translator != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_gic_translator)->Type == ACPI_MADT_TYPE_GENERIC_TRANSLATOR );

	debug_printf_trace("The MADT subtable at %p describes a GIC Translator entry (ACPI MADT type %u).",
							 madt_gic_translator, madt_gic_translator->Type);

	__subsystem_ACPI_MADT_GIC_Translator_Information_t* gic_translator_info = kmemallocate(sizeof(*gic_translator_info));

	if ( unlikely ( gic_translator_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_GENERIC_TRANSLATOR *const gic_translator_subtable = (ACPI_MADT_GENERIC_TRANSLATOR *) madt_gic_translator;

	gic_translator_info->physbaseaddr = gic_translator_subtable->BaseAddress;
	gic_translator_info->gic_its_id	 = gic_translator_subtable->TranslationId;

	gic_translator_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_gic_translator;

	list_append(&madt_info->gic_translator_list, gic_translator_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_core_pic_subtable
 * Description   : Add and encapsulate a (parsed) Core PIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_core_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_core_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_core_pic=%p", madt_info, madt_core_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_core_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_core_pic)->Type == ACPI_MADT_TYPE_CORE_PIC );

	debug_printf_trace("The MADT subtable at %p describes a Core PIC entry (ACPI MADT type %u).",
							 madt_core_pic, madt_core_pic->Type);

	__subsystem_ACPI_MADT_Core_PIC_Information_t* core_pic_info = kmemallocate(sizeof(*core_pic_info));

	if ( unlikely ( core_pic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_CORE_PIC *const core_pic_subtable = (ACPI_MADT_CORE_PIC *) madt_core_pic;

	core_pic_info->acpi_processor_id		 = core_pic_subtable->ProcessorId;
	core_pic_info->physical_processor_id = core_pic_subtable->CoreId;

	core_pic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_core_pic;

	list_append(&madt_info->core_pic_list, core_pic_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_legacy_io_pic_subtable
 * Description   : Add and encapsulate a (parsed) Legacy I/O PIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_legacy_io_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_legacy_io_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_legacy_io_pic=%p", madt_info, madt_legacy_io_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_legacy_io_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_legacy_io_pic)->Type == ACPI_MADT_TYPE_LIO_PIC );

	debug_printf_trace("The MADT subtable at %p describes a Legacy I/O PIC entry (ACPI MADT type %u).",
							 madt_legacy_io_pic, madt_legacy_io_pic->Type);

	__subsystem_ACPI_MADT_Legacy_IO_PIC_Information_t* legacy_iopic_info = kmemallocate(sizeof(*legacy_iopic_info));

	if ( unlikely ( legacy_iopic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_LIO_PIC *const legacy_iopic_subtable = (ACPI_MADT_LIO_PIC *) madt_legacy_io_pic;

	legacy_iopic_info->physbaseaddr	  = legacy_iopic_subtable->Address;
	legacy_iopic_info->length			  = legacy_iopic_subtable->Size;

	_Static_assert ( sizeof(legacy_iopic_subtable->Cascade) == sizeof(legacy_iopic_info->cascade_vector) );
	_Static_assert ( sizeof(legacy_iopic_subtable->CascadeMap) == sizeof(legacy_iopic_info->cascade_mapping) );

	memcpy(&legacy_iopic_info->cascade_vector, &legacy_iopic_subtable->Cascade, sizeof(legacy_iopic_subtable->Cascade));
	memcpy(&legacy_iopic_info->cascade_mapping, &legacy_iopic_subtable->CascadeMap, sizeof(legacy_iopic_info->cascade_mapping));

	legacy_iopic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_legacy_io_pic;

	list_append(&madt_info->legacy_iopic_list, legacy_iopic_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_hypertransport_pic_subtable
 * Description   : Add and encapsulate a (parsed) HyperTransport PIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_hypertransport_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_hypertransport_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_hypertransport_pic=%p", madt_info, madt_hypertransport_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_hypertransport_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_hypertransport_pic)->Type == ACPI_MADT_TYPE_HT_PIC );

	debug_printf_trace("The MADT subtable at %p describes a HyperTransport PIC entry (ACPI MADT type %u).",
							 madt_hypertransport_pic, madt_hypertransport_pic->Type);

	__subsystem_ACPI_MADT_HyperTransport_PIC_Information_t* htpic_info = kmemallocate(sizeof(*htpic_info));

	if ( unlikely ( htpic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_HT_PIC *const htpic_subtable = (ACPI_MADT_HT_PIC *) madt_hypertransport_pic;

	htpic_info->physbaseaddr	  = htpic_subtable->Address;
	htpic_info->length			  = htpic_subtable->Size;

	_Static_assert ( sizeof(htpic_subtable->Cascade) == sizeof(htpic_info->cascade_vector) );
	memcpy(&htpic_info->cascade_vector, &htpic_subtable->Cascade, sizeof(htpic_subtable->Cascade));

	htpic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_hypertransport_pic;

	list_append(&madt_info->htpic_list, htpic_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_translator_subtable
 * Description   : Add and encapsulate a (parsed) Extended I/O PIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_extended_io_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_extended_io_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_extended_io_pic=%p", madt_info, madt_extended_io_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_extended_io_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_extended_io_pic)->Type == ACPI_MADT_TYPE_EIO_PIC );

	debug_printf_trace("The MADT subtable at %p describes a Extended I/O PIC entry (ACPI MADT type %u).",
							 madt_extended_io_pic, madt_extended_io_pic->Type);

	__subsystem_ACPI_MADT_Extended_IO_PIC_Information_t* xiopic_info = kmemallocate(sizeof(*xiopic_info));

	if ( unlikely ( xiopic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_EIO_PIC *const xiopic_subtable = (ACPI_MADT_EIO_PIC *) madt_extended_io_pic;

	xiopic_info->cascade_vector = xiopic_subtable->Cascade;
	xiopic_info->node			 	 = xiopic_subtable->Node;
	xiopic_info->node_map		 = xiopic_subtable->NodeMap;

	xiopic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_extended_io_pic;

	list_append(&madt_info->xiopic_list, xiopic_info, list_entry);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************************************
 * Function name : parse_madt_gic_translator_subtable
 * Description   : Add and encapsulate a (parsed) MSI (Message-Signaled Interrupt) PIC information into MADT information block @madt_info.
 ******************************************************************************************************************************************/

static status_t
parse_madt_msi_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_msi_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_msi_pic=%p", madt_info, madt_msi_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_msi_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_msi_pic)->Type == ACPI_MADT_TYPE_MSI_PIC );

	debug_printf_trace("The MADT subtable at %p describes an MSI PIC entry (ACPI MADT type %u).",
							 madt_msi_pic, madt_msi_pic->Type);

	__subsystem_ACPI_MADT_MSI_PIC_Information_t* msipic_info = kmemallocate(sizeof(*msipic_info));

	if ( unlikely ( msipic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_MSI_PIC *const msipic_subtable = (ACPI_MADT_MSI_PIC *) madt_msi_pic;

	msipic_info->physbaseaddr = msipic_subtable->MsgAddress;
	msipic_info->start		  = msipic_subtable->Start;
	msipic_info->count		  = msipic_subtable->Count;

	msipic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_msi_pic;

	list_append(&madt_info->msipic_list, msipic_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_gic_translator_subtable
 * Description   : Add and encapsulate a (parsed) Bridge I/O PIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_bridge_io_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_bridge_io_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_bridge_io_pic=%p", madt_info, madt_bridge_io_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_bridge_io_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_bridge_io_pic)->Type == ACPI_MADT_TYPE_BIO_PIC );

	debug_printf_trace("The MADT subtable at %p describes a Bridge PIC entry (ACPI MADT type %u).",
							 madt_bridge_io_pic, madt_bridge_io_pic->Type);

	__subsystem_ACPI_MADT_Bridge_IO_PIC_Information_t* bridgeio_pic_info = kmemallocate(sizeof(*bridgeio_pic_info));

	if ( unlikely ( bridgeio_pic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_BIO_PIC *const bridgeio_pic_subtable = (ACPI_MADT_BIO_PIC *) madt_bridge_io_pic;

	bridgeio_pic_info->physbaseaddr = bridgeio_pic_subtable->Address;
	bridgeio_pic_info->length		  = bridgeio_pic_subtable->Size;
	bridgeio_pic_info->hwid			  = bridgeio_pic_subtable->Id;
	bridgeio_pic_info->gsi_base 	  = bridgeio_pic_subtable->GsiBase;

	bridgeio_pic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_bridge_io_pic;

	list_append(&madt_info->bridgeio_pic_list, bridgeio_pic_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_lpc_pic_subtable
 * Description   : Add and encapsulate a (parsed) LPC (Low-Pin Count) PIC information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_lpc_pic_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_lpc_pic)
{
	debug_printf_function_trace("madt_info=%p,madt_lpc_pic=%p", madt_info, madt_lpc_pic);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_lpc_pic != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_lpc_pic)->Type == ACPI_MADT_TYPE_LPC_PIC );

	debug_printf_trace("The MADT subtable at %p describes a LPC PIC entry (ACPI MADT type %u).",
							 madt_lpc_pic, madt_lpc_pic->Type);

	__subsystem_ACPI_MADT_LPC_PIC_Information_t* lpc_pic_info = kmemallocate(sizeof(*lpc_pic_info));

	if ( unlikely ( lpc_pic_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_LPC_PIC *const lpc_pic_subtable = (ACPI_MADT_LPC_PIC *) madt_lpc_pic;

	lpc_pic_info->physbaseaddr	  = lpc_pic_subtable->Address;
	lpc_pic_info->length	 		  = lpc_pic_subtable->Size;
	lpc_pic_info->cascade_vector = lpc_pic_subtable->Cascade;

	lpc_pic_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_lpc_pic;

	list_append(&madt_info->lpc_pic_list, lpc_pic_info, list_entry);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************************
 * Function name : parse_madt_multiprocessor_wakeup_subtable
 * Description   : Add and encapsulate a (parsed) Multiprocessor Wakeup information into MADT information block @madt_info.
 ***************************************************************************************************************************************/

static status_t
parse_madt_multiprocessor_wakeup_subtable (__subsystem_ACPI_MADT_Information_t* madt_info, const ACPI_SUBTABLE_HEADER* madt_multiprocessor_wakeup)
{
	debug_printf_function_trace("madt_info=%p,madt_multiprocessor_wakeup=%p", madt_info, madt_multiprocessor_wakeup);

	function_precondition ( madt_info != NULL );
	function_precondition ( madt_multiprocessor_wakeup != NULL );
	function_precondition ( ((ACPI_SUBTABLE_HEADER*)madt_multiprocessor_wakeup)->Type == ACPI_MADT_TYPE_MULTIPROC_WAKEUP );

	debug_printf_trace("The MADT subtable at %p describes a Multiprocessor Wakeup entry (ACPI MADT type %u).",
							 madt_multiprocessor_wakeup, madt_multiprocessor_wakeup->Type);

	__subsystem_ACPI_MADT_MultiProcessor_Wakeup_Information_t* multiproc_wakeup_info = kmemallocate(sizeof(*multiproc_wakeup_info));

	if ( unlikely ( multiproc_wakeup_info == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	const ACPI_MADT_MULTIPROC_WAKEUP *const multiproc_wakeup_subtable = (ACPI_MADT_MULTIPROC_WAKEUP *) madt_multiprocessor_wakeup;

	multiproc_wakeup_info->physbaseaddr 	= multiproc_wakeup_subtable->BaseAddress;
	multiproc_wakeup_info->mailbox_version	= multiproc_wakeup_subtable->MailboxVersion;

	multiproc_wakeup_info->ACPI_table = (__subsystem_ACPI_subtable_t *) madt_multiprocessor_wakeup;

	list_append(&madt_info->multiprocessor_wakeup_list, multiproc_wakeup_info, list_entry);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
