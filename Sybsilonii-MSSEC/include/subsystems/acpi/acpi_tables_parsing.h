
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_tables_parsing.h                                          **
 **  Description : Utilities for parsing ACPI tables retrieved via ACPICA's AcpiGetTable().       **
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
 * ARE DISCLAIMED. IN NO EVENT SHALL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_TABLES_PARSING_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_TABLES_PARSING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <subsystems/acpi/acpi.h>
#include <subsystems/acpi/acpi_information.h>
#include <system/configuration.h>
#include <system/system_features.h>
#include <error-handling/error.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  ACPI Symbols and typedefs definitions (public)  |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __acpi_parse_BIOS_Information_Table() -
 * BIOS Information (Type 0) - DTMF Reference Specification DSP0134 section §7.1 (page 30) */
typedef enum __acpi_BIOS_Information_parsing_error {
	__ACPI_status_X_Invalid_ACPI_Specification_Version	= 1,	/* Invalid or unrecognized ACPI version */
	__ACPI_status_X_BIOS_Vendor_String_Not_Found,				/* BIOS Vendor Name string is missing */
	__ACPI_status_X_BIOS_Version_String_Not_Found,				/* BIOS Version string is missing */
	__ACPI_status_X_BIOS_Release_Date_String_Not_Found,		/* BIOS Release Date string is missing */
} __acpi_BIOS_Information_parsing_error;

/* __acpi_parse_System_Information_Table() -
 * System Information (Type 1) - DTMF Reference Specification DSP0134 section §7.2 (page 34) */
typedef enum __acpi_System_Information_parsing_error {
	__ACPI_status_X_System_Manufacturer_String_Not_Found	= 1,	/* System Manufacturer name string is missing */
	__ACPI_status_X_System_Product_Name_String_Not_Found,			/* Systme Product Name string is missing */
	__ACPI_status_X_System_Family_Name_String_Not_Found,			/* Systme Family Name string is missing */
	__ACPI_status_X_System_Version_String_Not_Found,				/* System Version string is missing */
	__ACPI_status_X_System_Serial_Number_String_Not_Found,		/* System Serial Number string is missing */
	__ACPI_status_X_System_SKU_String_Not_Found,						/* System SKU string is missing */
	__ACPI_status_X_System_Invalid_Wakeup_Type,						/* Unrecognized reason for wakeup */
} __acpi_System_Information_parsing_error_t;

/* __acpi_parse_Baseboard_Information_Table() -
 * Baseboard and Module Information (Type 2) - DTMF Reference Specification DSP0134 section §7.3 (page 46) */
typedef enum __acpi_Baseboard_Information_parsing_error {
	__ACPI_status_X_Baseboard_Manufacturer_String_Not_Found		= 1,	/* Baseboard Manufacturer name string is missing */
	__ACPI_status_X_Baseboard_Product_Name_String_Not_Found,				/* Baseboard Product Name string is missing */
	__ACPI_status_X_Baseboard_Version_String_Not_Found,					/* Baseboard Version string is missing */
	__ACPI_status_X_Baseboard_Serial_Number_String_Not_Found,			/* Baseboard Serial number string is missing */
	__ACPI_status_X_Baseboard_Asset_Tag_String_Not_Found,				 	/* Baseboard Asset Tag string is missing */
	__ACPI_status_X_Baseboard_Chassis_Location_String_Not_Found,	 	/* Baseboard Chassis Location string is missing */
	__ACPI_status_X_Baseboard_Invalid_Baseboard_Type,						/* Unrecognized baseboard type */
} __acpi_Baseboard_Information_parsing_error_t;

/* __acpi_parse_System_Enclosure_Table() -
 * System Enclosue and Chassis Information (Type 3) - DTMF Reference Specification DSP0134 section §7.4 (page 39) */
typedef enum __acpi_Enclosure_Information_parsing_error {
	__ACPI_status_X_Enclosure_Manufacturer_String_Not_Found	= 1,	/* Enclosure Manufacturer name string is missing */
	__ACPI_status_X_Enclosure_Version_String_Not_Found,				/* Enclosure Version string is missing */
	__ACPI_status_X_Enclosure_Serial_Number_String_Not_Found,		/* Enclosure Serial Number string is missing */
	__ACPI_status_X_Enclosure_Asset_Tag_String_Not_Found,				/* Enclosure Asset Tag string is missing */
	__ACPI_status_X_Enclosure_SKU_String_Not_Found,						/* Enclosure SKU string is missing */
	__ACPI_status_X_Enclosure_Invalid_Enclosure_Type,					/* Unrecognized enclosure type */
} __acpi_Enclosure_Information_parsing_error_t;

/* __acpi_parse_Processor_Information_Table() -
 * Processor Information (Type 4) - DTMF Reference Specification DSP0134 section §7.5 (page 43) */
typedef enum __acpi_Processor_Information_parsing_error {
	__ACPI_status_X_Processor_Socket_Designation_Not_Found		= 1,	/* Processor Socket Designation string is missing */
	__ACPI_status_X_Processor_Manufacturer_String_Not_Found,				/* Processor Manufacturer name string is missing */
	__ACPI_status_X_Processor_Version_String_Not_Found,					/* Processor Version string is missing */
	__ACPI_status_X_Processor_Serial_Number_String_Not_Found,			/* Processor Serial Number string is missing */
	__ACPI_status_X_Processor_Part_Number_String_Not_Found,				/* Processor Part Number string is missing */
	__ACPI_status_X_Processor_Asset_Tag_String_Not_Found,					/* Processor Asset Tag string is missing */
	__ACPI_status_X_Processor_Invalid_Processor_Type,						/* Unrecognized processor type */
} __acpi_Processor_Information_parsing_error_t;

/* __acpi_parse_Cache_Information_Table() -
 * Cache Information (Type 7) - DTMF Reference Specification DSP0134 section §7.8 (page 64) */
typedef enum __acpi_Cache_parsing_error {
	__ACPI_status_X_Cache_Socket_Designation_Not_Found	= 1,	/* Cache Socket Designation string is missing */
	__ACPI_status_X_Cache_Invalid_Cache_Type,						/* Cache type is unrecognized */
} __acpi_Cache_parsing_error_t;

/* __acpi_parse_Port_Information_Table() -
 * Port Connector Information (Type 8) - DTMF Reference Specification DSP0134 section §7.9 (page 68) */
typedef enum __acpi_Port_parsing_error {
	__ACPI_status_X_Port_Socket_Designation_Not_Found	= 1,	/* Port Socket Designation string is missing */
	__ACPI_status_X_Port_Invalid_Port_Type,						/* Port type is unrecognized */
} __acpi_Port_parsing_error_t;

/* __acpi_parse_System_Slot_Information_Table() -
 * System Slot Information (Type 9) - DTMF Reference Specification DSP0134 section §7.10 (page 71) */
typedef enum __acpi_System_Slot_parsing_error {
	__ACPI_status_X_System_Slot_Socket_Designation_Not_Found	= 1,	/* System Slot Socket Designation string is missing */
	__ACPI_status_X_System_Slot_Invalid_System_Slot_Type,				/* System Slot type is unrecognized */
} __acpi_System_Slot_parsing_error_t;

/* __acpi_parse_System_Event_Log_Table() -
 * System Event Log (Type 15) - DTMF Reference Specification DSP0134 section §7.16 (page 82) */
typedef enum __acpi_System_Event_Log_parsing_error {
	__ACPI_status_X_SEL_Socket_Designation_Not_Found		= 1,	/* System Event Log Socket Designation string is missing */
	__ACPI_status_X_SEL_Invalid_System_Event_Log_Type,				/* System Event Log's Event Type is unrecognized */
} __acpi_System_Event_Log_parsing_error_t;

/* __acpi_parse_Physical_Memory_Array_Table() -
 * Physical Memory Array (Type 16) - DTMF Reference Specification DSP0134 section §7.17 (page 92) */
typedef enum __acpi_Physical_Memory_Array_parsing_error {
	__ACPI_status_X_PMA_Invalid_Location				= 1,	/* Could not recognize the Physical Memory Array Location */
	__ACPI_status_X_PMA_Invalid_Function,						/* Could not recognize the Physical Memory Array Function */
	__ACPI_status_X_PMA_Invalid_Error_Correction,			/* Could not recognize the Physical Memory Array Memory Correction Scheme */
} __acpi_Physical_Memory_Array_parsing_error_t;

/* __acpi_parse_Memory_Device_Table() -
 * Memory Device (Type 17) - DTMF Reference Specification DSP0134 section §7.18 (page 94) */
typedef enum __acpi_Physical_Memory_Device_parsing_error {
	__ACPI_status_X_Memory_Device_Invalid_PMA_Handle						= 1,	/* Invalid Physical Memory Array (PMA) handle */
	__ACPI_status_X_Memory_Device_Invalid_MEI_Handle,								/* Invalid Memory Error Information (MEI) handle */
	__ACPI_status_X_Memory_Device_Invalid_Total_Width,								/* Invalid total width in bits */
	__ACPI_status_X_Memory_Device_Invalid_Data_Width,								/* Invalid data width in bits */
	__ACPI_status_X_Memory_Device_Invalid_Form_Factor,								/* Unrecognized form factor */
	__ACPI_status_X_Memory_Device_Invalid_Memory_Type,								/* Unrecognized memory type */
	__ACPI_status_X_Memory_Device_Invalid_Memory_Type_Detail,					/* Unrecognized memory type detail */
	__ACPI_status_X_Memory_Device_Invalid_Memory_Speed,							/* Invalid memory speed */
	__ACPI_status_X_Memory_Device_Invalid_Memory_Technology,						/* Unrecognized memory technology */
	__ACPI_status_X_Memory_Device_Invalid_Memory_Mode,								/* Invalid memory mode */
	__ACPI_status_X_Memory_Device_Device_Locator_String_Not_Found,				/* Device Locator string is missing */
	__ACPI_status_X_Memory_Device_Bank_Locator_String_Not_Found,				/* Bank Locator string is missing */
	__ACPI_status_X_Memory_Device_Manufacturer_String_Not_Found,				/* Manufacturer name string is missing */
	__ACPI_status_X_Memory_Device_Serial_Number_String_Not_Found,				/* Serial Number string is missing */
	__ACPI_status_X_Memory_Device_Part_Number_String_Not_Found,					/* Part Number string is missing */
	__ACPI_status_X_Memory_Device_Asset_Tag_String_Not_Found,					/* Asset Tag string is missing */
	__ACPI_status_X_Memory_Device_Firmware_Version_String_Not_Found,			/* Firmware Version string is missing */
} __acpi_Physical_Memory_Device_parsing_error_t;

/* __acpi_parse_Out_of_Band_Remote_Access_Table() -
 * Out-of-Band Remote Access (Type 30) - DTMF Reference Specification DSP0134 section §7.31 (page 121) */
typedef enum __acpi_OOB_Remote_Access_parsing_error {
	__ACPI_status_X_OOB_Remote_Access_Manufacturer_Not_Found	= 1,	/* OOB Remote Access Manufacturer name string is missing */
} __acpi_OOB_Remote_Access_parsing_error_t;

/* __acpi_parse_System_Boot_Information_Table() -
 * System Boot Information (Type 32) - DTMF Reference Specification DSP0134 section §7.33 (page 122) */
typedef enum __acpi_System_Boot_Information_parsing_error {
	__ACPI_status_X_System_Boot_Information_Boot_Status_Not_Found	= 1,	/* Boot status could not be found */
	__ACPI_status_X_System_Boot_Information_Table_Corrupted,
} __acpi_System_Boot_Information_parsing_error_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                                               //
 //  |  ACPI structures parsing functions prototype  |                                              //
 //  V                                               V                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __acpi_parse_Boot_Information_Table
 * Description   : Parse the ACPI Boot Table (ACPI_SIG_BOOT) @acpi_boot_table into @boot_info.
 ***************************************************************************************************************/

extern status_t __acpi_parse_Boot_Information_Table (const __subsystem_ACPI_descriptor_t* acpi, const void* acpi_boot_table,
																	  __subsystem_ACPI_Boot_Information_t *OUT out_boot_info);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function name : __acpi_parse_MADT_Information_Subtable
 * Description   : Parse the ACPI Multiple APIC Description (MADT) Subtable information (type ACPI_SIG_MADT, "APIC")
 *                 @acpi_madt_table into @madt_info.
 ********************************************************************************************************************/

extern status_t __acpi_parse_MADT_Information_Subtable (const __subsystem_ACPI_descriptor_t* acpi, const void* acpi_madt_table,
																		  __subsystem_ACPI_MADT_Information_t *OUT out_madt_info);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __acpi_parse_MMCFG_Allocation_Information_Subtable
 * Description   : Parse the PCI Express Memory-Mapped Configuration Space address allocation description table
 *                 (ACPI MMCFG) subtable @acpi_mmcfg_table into @out_mmcfg_info.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes         : Conforms to PCI SIG Firmware Specification Revision 3.0.
 ******************************************************************************************************************/

extern status_t __acpi_parse_MMCFG_Allocation_Information_Subtable (const __subsystem_ACPI_descriptor_t* acpi, const void* acpi_mmcfg_alloc_table,
																						  __subsystem_ACPI_MMCFG_Allocation_Information_t *OUT out_mmcfg_alloc_info);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_TABLES_PARSING_H__ */
