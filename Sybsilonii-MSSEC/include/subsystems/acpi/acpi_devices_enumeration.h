
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi_devices_enumeration.h                                      **
 **  Description : Enumeration of the ACPI devices found in the ACPI namespace.                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPICA Subsystem implements the low level or fundamental aspects of the ACPI specificat- **
 **  ion. Included are an AML parser/interpreter, ACPI namespace management, ACPI table and devi- **
 **  ce support, and event handling. Since the ACPICA subsystem provides low-level system servic- **
 **  es, it also requires low-level operating system services such as memory management, synchro- **
 **  nization, scheduling, and I/O.                                                               **
 **                                                                                               **
 **  The ACPICA Subsystem consists of two major software components:                              **
 **  1. The basic kernel-resident ACPICA Subsystem provides the fundamental ACPI services that    **
 **     are independent of any particular operating system.                                       **
 **  2. The OS Services Layer (OSL) provides the conversion layer that interfaces the OS-indepen- **
 **     dent ACPICA Subsystem to a particular host operating system.                              **
 **                                                                                               **
 **  (description taken from the ACPICA User and Reference Guide)                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Advanced Configuration and Power Interface (ACPI) specifications -     **
 **  ACPI Specification Version 6.5 (released August 2022) - governed by the ACPI Forum of the    **
 **  Extensible Firmware Interface (EFI) organization.                                            **
 **  A copy of the specification is available at https://uefi.org/specifications.                 **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_DEVICES_ENUMERATION_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_DEVICES_ENUMERATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <subsystems/acpi/acpi.h>
#include <subsystems/acpi/acpi_tables.h>
#include <subsystems/acpi/acpi_information.h>
#include <system/configuration.h>
#include <system/parameters.h>
#include <system/byte_ordering.h>
#include <system/system_features.h>
#include <architecture/architecture.h>
#include <compiler/features.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  ACPI Symbols and typedefs definitions (public)  |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __subsystem_ACPI_descriptor __subsystem_ACPI_descriptor_t;
typedef struct __subsystem_ACPI_information_collection __subsystem_ACPI_information_collection_t;
typedef struct __subsystem_ACPI_devices_collection __subsystem_ACPI_devices_collection_t;

enum {
	__ACPI_status_X_Table_Missing_BIOS_Information 					= 1,	/* Type 0 */
	__ACPI_status_X_Table_Missing_System_Information,						/* Type 1 */
	__ACPI_status_X_Table_Missing_Baseboard_Information,					/* Type 2 */
	__ACPI_status_X_Table_Missing_System_Enclosure_Information,			/* Type 3 */
	__ACPI_status_X_Table_Missing_MADT_Information,							/* Type ACPI_SIG_MADT ("APIC") */
	__ACPI_status_X_Table_Missing_Cache_Information,						/* Type 7 */
	__ACPI_status_X_Table_Missing_System_Event_Log,							/* Type 15 */
	__ACPI_status_X_Table_Missing_Physical_Memory_Array,					/* Type 16 */
	__ACPI_status_X_Table_Missing_Memory_Device,								/* Type 17 */
	__ACPI_status_X_Table_Missing_Memory_Array_Mapped_Address,			/* Type 19 */
	__ACPI_status_X_Table_Missing_Memory_Device_Mapped_Address,			/* Type 20 */
	__ACPI_status_X_Table_Missing_Out_of_Band_Remote_Access,				/* Type 30 */
	__ACPI_status_X_Table_Missing_System_Boot_Information,				/* Type 32 */
	__ACPI_status_X_Table_Missing_IPMI_Device_Information,				/* Type 38 */
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _                                 //
 //  |  ACPI tables and namespace enumeration functions prototype  |                                //
 //  V                                                             V                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_ACPI_enumerate_devices
 * Description   : Enumerate ACPI devices by walking the ACPI namespace and probing devices found.
 ****************************************************************************************************/

extern status_t subsystem_ACPI_enumerate_devices (__subsystem_ACPI_descriptor_t* acpi_desc, __subsystem_ACPI_devices_collection_t* out_devices);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_ACPI_enumerate_System
 * Description   : Enumerate basic system capabilities within the ACPI subsystem.
 ****************************************************************************************************/

extern status_t subsystem_ACPI_enumerate_System (__subsystem_ACPI_descriptor_t* acpi_desc, __subsystem_ACPI_information_collection_t* out_info);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_ACPI_enumerate_MultiProcessing
 * Description   : Enumerate MultiProcessing capabilities within the ACPI subsystem.
 ****************************************************************************************************/

extern status_t subsystem_ACPI_enumerate_MultiProcessing (__subsystem_ACPI_descriptor_t* acpi_desc, __subsystem_ACPI_information_collection_t* out_info);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __acpi_enumerate_Boot_Information
 * Description   : Enumerate information about boot from ACPI system decsriptor tables.
 *****************************************************************************************************************/

extern status_t __acpi_enumerate_Boot_Information (__subsystem_ACPI_descriptor_t* acpi_desc, __subsystem_ACPI_Boot_Information_t* out_boot_info);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function name : __acpi_enumerate_MADT_Information
 * Description   : Enumerate a ACPI Processor Information (Type 4) Table.
 **************************************************************************************************************/

extern status_t __acpi_enumerate_MADT_Information (__subsystem_ACPI_descriptor_t* acpi_desc, __subsystem_ACPI_MADT_Information_t* out_madt_info, unsigned int instance);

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
												unsigned int instance);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_DEVICES_ENUMERATION_H__ */
