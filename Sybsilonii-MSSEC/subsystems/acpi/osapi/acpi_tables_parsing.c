
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_parsing.c                                                 **
 **  Description : Parsing of ACPI tables and objects.                                            **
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
#include <subsystems/acpi.h>
#include <subsystems/acpi/acpi_tables.h>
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _                                 //
 //  |  ACPI structures parsing functions implementation (public)  |                                //
 //  V                                                             V                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __acpi_parse_Boot_Information_Table
 * Description   : Parse the ACPI Boot Information (type 0) Table @acpi_boot_table into @out_boot_info.
 ***********************************************************************************************************/

extern status_t
__acpi_parse_Boot_Information_Table (const __subsystem_ACPI_descriptor_t *const acpi, const void *const acpi_boot_table,
												 __subsystem_ACPI_Boot_Information_t *const out_boot_info)
{
	debug_printf_function_trace("acpi=%p,acpi_boot_table=%p,out_boot_info=%p", acpi, acpi_boot_table, out_boot_info);

	function_precondition ( acpi != NULL );
	function_precondition ( acpi_boot_table != NULL );
	function_precondition ( out_boot_info != NULL );

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __acpi_parse_MMCFG_Allocation_Information_Subtable
 * Description   : Parse the PCI Express Memory-Mapped Configuration Space address allocation description table
 *                 (ACPI MMCFG) subtable @acpi_mmcfg_table into @out_mmcfg_info.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes         : Conforms to PCI SIG Firmware Specification Revision 3.0.
 ******************************************************************************************************************/

extern status_t
__acpi_parse_MMCFG_Allocation_Information_Subtable (const __subsystem_ACPI_descriptor_t *const acpi, const void *const acpi_mmcfg_allocation_table,
																	 __subsystem_ACPI_MMCFG_Allocation_Information_t *const out_mmcfg_allocation_info)
{
	debug_printf_function_trace("acpi=%p,acpi_mmcfg_allocation_table=%p,out_mmcfg_allocation_info=%p",
		acpi, acpi_mmcfg_allocation_table, out_mmcfg_allocation_info);

	function_precondition ( acpi != NULL );
	function_precondition ( acpi_mmcfg_allocation_table != NULL );
	function_precondition ( out_mmcfg_allocation_info != NULL );

	const ACPI_MCFG_ALLOCATION *const mmcfg_allocation = (ACPI_MCFG_ALLOCATION *) acpi_mmcfg_allocation_table;

	out_mmcfg_allocation_info->mmcfg_base_address 	  = mmcfg_allocation->Address;				/* Base address. Processor-relative. */
	out_mmcfg_allocation_info->mmcfg_pci_segment 	  = mmcfg_allocation->PciSegment;			/* PCI segment group number */
	out_mmcfg_allocation_info->mmcfg_start_bus_number = mmcfg_allocation->StartBusNumber;	/* Starting PCI Bus number */
	out_mmcfg_allocation_info->mmcfg_end_bus_number	  = mmcfg_allocation->EndBusNumber;		/* End PCI Bus number */

	out_mmcfg_allocation_info->ACPI_MCFG_tabhdr = acpi_mmcfg_allocation_table;

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
