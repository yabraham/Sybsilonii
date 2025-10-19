
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_parsing.h                                             **
 **  Description : System Management BIOS (SMBIOS) Structures parsing.                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The System Management BIOS (SMBIOS) Reference Specification addresses how motherboard and    **
 **  system vendors present management information about their products in a standard format by   **
 **  extending the BIOS interface on Intel architecture systems.                                  **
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
 **  This code follows the Desktop Management Task Force's (DMTF) System Management BIOS (SMBIOS) **
 **  Reference Specification (DSP0134) version 3.30, 22 August 2019.                              **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_SMBIOS_PARSING_H__ )
#define __SYBSILONII_SUBSYSTEMS_SMBIOS_PARSING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <subsystems/smbios/smbios_structures.h>
#include <subsystems/smbios/smbios_information.h>
#include <system/configuration.h>
#include <system/system_features.h>
#include <error-handling/error.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                                          //
 //  |  SMBIOS Symbols and typedefs definitions (public)  |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __subsystem_SMBIOS_descriptor __subsystem_SMBIOS_descriptor_t;

/* __smbios_parse_BIOS_Information_Structure() -
 * BIOS Information (Type 0) - DTMF Reference Specification DSP0134 section §7.1 (page 30) */
typedef enum __smbios_BIOS_Information_parsing_error {
	__SMBIOS_status_X_Invalid_SMBIOS_Specification_Version	= 1,
	__SMBIOS_status_X_BIOS_Vendor_String_Not_Found,						/* BIOS Vendor Name string is missing */
	__SMBIOS_status_X_BIOS_Version_String_Not_Found,					/* BIOS Version string is missing */
	__SMBIOS_status_X_BIOS_Release_Date_String_Not_Found,				/* BIOS Release Date string is missing */
} __smbios_BIOS_Information_parsing_error;

/* __smbios_parse_System_Information_Structure() -
 * System Information (Type 1) - DTMF Reference Specification DSP0134 section §7.2 (page 34) */
typedef enum __smbios_System_Information_parsing_error {
	__SMBIOS_status_X_System_Manufacturer_String_Not_Found	= 1,	/* System Manufacturer name string is missing */
	__SMBIOS_status_X_System_Product_Name_String_Not_Found,			/* Systme Product Name string is missing */
	__SMBIOS_status_X_System_Family_Name_String_Not_Found,			/* Systme Family Name string is missing */
	__SMBIOS_status_X_System_Version_String_Not_Found,					/* System Version string is missing */
	__SMBIOS_status_X_System_Serial_Number_String_Not_Found,			/* System Serial Number string is missing */
	__SMBIOS_status_X_System_SKU_String_Not_Found,						/* System SKU string is missing */
	__SMBIOS_status_X_System_Invalid_Wakeup_Type,						/* Unrecognized reason for wakeup */
} __smbios_System_Information_parsing_error_t;

/* __smbios_parse_Baseboard_Information_Structure() -
 * Baseboard and Module Information (Type 2) - DTMF Reference Specification DSP0134 section §7.3 (page 46) */
typedef enum __smbios_Baseboard_Information_parsing_error {
	__SMBIOS_status_X_Baseboard_Manufacturer_String_Not_Found		= 1,	/* Baseboard Manufacturer name string is missing */
	__SMBIOS_status_X_Baseboard_Product_Name_String_Not_Found,				/* Baseboard Product Name string is missing */
	__SMBIOS_status_X_Baseboard_Version_String_Not_Found,						/* Baseboard Version string is missing */
	__SMBIOS_status_X_Baseboard_Serial_Number_String_Not_Found,				/* Baseboard Serial number string is missing */
	__SMBIOS_status_X_Baseboard_Asset_Tag_String_Not_Found,				 	/* Baseboard Asset Tag string is missing */
	__SMBIOS_status_X_Baseboard_Chassis_Location_String_Not_Found,		 	/* Baseboard Chassis Location string is missing */
	__SMBIOS_status_X_Baseboard_Invalid_Baseboard_Type,						/* Unrecognized baseboard type */
} __smbios_Baseboard_Information_parsing_error_t;

/* __smbios_parse_System_Enclosure_Structure() -
 * System Enclosue and Chassis Information (Type 3) - DTMF Reference Specification DSP0134 section §7.4 (page 39) */
typedef enum __smbios_Enclosure_Information_parsing_error {
	__SMBIOS_status_X_Enclosure_Manufacturer_String_Not_Found	= 1,	/* Enclosure Manufacturer name string is missing */
	__SMBIOS_status_X_Enclosure_Version_String_Not_Found,					/* Enclosure Version string is missing */
	__SMBIOS_status_X_Enclosure_Serial_Number_String_Not_Found,			/* Enclosure Serial Number string is missing */
	__SMBIOS_status_X_Enclosure_Asset_Tag_String_Not_Found,				/* Enclosure Asset Tag string is missing */
	__SMBIOS_status_X_Enclosure_SKU_String_Not_Found,						/* Enclosure SKU string is missing */
	__SMBIOS_status_X_Enclosure_Invalid_Enclosure_Type,					/* Unrecognized enclosure type */
} __smbios_Enclosure_Information_parsing_error_t;

/* __smbios_parse_Processor_Information_Structure() -
 * Processor Information (Type 4) - DTMF Reference Specification DSP0134 section §7.5 (page 43) */
typedef enum __smbios_Processor_Information_parsing_error {
	__SMBIOS_status_X_Processor_Socket_Designation_Not_Found		= 1,	/* Processor Socket Designation string is missing */
	__SMBIOS_status_X_Processor_Manufacturer_String_Not_Found,			/* Processor Manufacturer name string is missing */
	__SMBIOS_status_X_Processor_Version_String_Not_Found,					/* Processor Version string is missing */
	__SMBIOS_status_X_Processor_Serial_Number_String_Not_Found,			/* Processor Serial Number string is missing */
	__SMBIOS_status_X_Processor_Part_Number_String_Not_Found,			/* Processor Part Number string is missing */
	__SMBIOS_status_X_Processor_Asset_Tag_String_Not_Found,				/* Processor Asset Tag string is missing */
	__SMBIOS_status_X_Processor_Invalid_Processor_Type,					/* Unrecognized processor type */
} __smbios_Processor_Information_parsing_error_t;

/* __smbios_parse_Cache_Information_Structure() -
 * Cache Information (Type 7) - DTMF Reference Specification DSP0134 section §7.8 (page 64) */
typedef enum __smbios_Cache_parsing_error {
	__SMBIOS_status_X_Cache_Socket_Designation_Not_Found	= 1,	/* Cache Socket Designation string is missing */
	__SMBIOS_status_X_Cache_Invalid_Cache_Type,						/* Cache type is unrecognized */
} __smbios_Cache_parsing_error_t;

/* __smbios_parse_Port_Information_Structure() -
 * Port Connector Information (Type 8) - DTMF Reference Specification DSP0134 section §7.9 (page 68) */
typedef enum __smbios_Port_parsing_error {
	__SMBIOS_status_X_Port_Socket_Designation_Not_Found	= 1,	/* Port Socket Designation string is missing */
	__SMBIOS_status_X_Port_Invalid_Port_Type,							/* Port type is unrecognized */
} __smbios_Port_parsing_error_t;

/* __smbios_parse_System_Slot_Information_Structure() -
 * System Slot Information (Type 9) - DTMF Reference Specification DSP0134 section §7.10 (page 71) */
typedef enum __smbios_System_Slot_parsing_error {
	__SMBIOS_status_X_System_Slot_Socket_Designation_Not_Found	= 1,	/* System Slot Socket Designation string is missing */
	__SMBIOS_status_X_System_Slot_Invalid_System_Slot_Type,				/* System Slot type is unrecognized */
} __smbios_System_Slot_parsing_error_t;

/* __smbios_parse_System_Event_Log_Structure() -
 * System Event Log (Type 15) - DTMF Reference Specification DSP0134 section §7.16 (page 82) */
typedef enum __smbios_System_Event_Log_parsing_error {
	__SMBIOS_status_X_SEL_Socket_Designation_Not_Found		= 1,	/* System Event Log Socket Designation string is missing */
	__SMBIOS_status_X_SEL_Invalid_System_Event_Log_Type,			/* System Event Log's Event Type is unrecognized */
} __smbios_System_Event_Log_parsing_error_t;

/* __smbios_parse_Physical_Memory_Array_Structure() -
 * Physical Memory Array (Type 16) - DTMF Reference Specification DSP0134 section §7.17 (page 92) */
typedef enum __smbios_Physical_Memory_Array_parsing_error {
	__SMBIOS_status_X_PMA_Invalid_Location					= 1,	/* Could not recognize the Physical Memory Array Location */
	__SMBIOS_status_X_PMA_Invalid_Function,						/* Could not recognize the Physical Memory Array Function */
	__SMBIOS_status_X_PMA_Invalid_Error_Correction,				/* Could not recognize the Physical Memory Array Memory Correction Scheme */
} __smbios_Physical_Memory_Array_parsing_error_t;

/* __smbios_parse_Memory_Device_Structure() -
 * Memory Device (Type 17) - DTMF Reference Specification DSP0134 section §7.18 (page 94) */
typedef enum __smbios_Physical_Memory_Device_parsing_error {
	__SMBIOS_status_X_Memory_Device_Invalid_PMA_Handle						= 1,		/* Invalid Physical Memory Array (PMA) handle */
	__SMBIOS_status_X_Memory_Device_Invalid_MEI_Handle,								/* Invalid Memory Error Information (MEI) handle */
	__SMBIOS_status_X_Memory_Device_Invalid_Total_Width,								/* Invalid total width in bits */
	__SMBIOS_status_X_Memory_Device_Invalid_Data_Width,								/* Invalid data width in bits */
	__SMBIOS_status_X_Memory_Device_Invalid_Form_Factor,								/* Unrecognized form factor */
	__SMBIOS_status_X_Memory_Device_Invalid_Memory_Type,								/* Unrecognized memory type */
	__SMBIOS_status_X_Memory_Device_Invalid_Memory_Type_Detail,						/* Unrecognized memory type detail */
	__SMBIOS_status_X_Memory_Device_Invalid_Memory_Speed,								/* Invalid memory speed */
	__SMBIOS_status_X_Memory_Device_Invalid_Memory_Technology,						/* Unrecognized memory technology */
	__SMBIOS_status_X_Memory_Device_Invalid_Memory_Mode,								/* Invalid memory mode */
	__SMBIOS_status_X_Memory_Device_Device_Locator_String_Not_Found,				/* Device Locator string is missing */
	__SMBIOS_status_X_Memory_Device_Bank_Locator_String_Not_Found,					/* Bank Locator string is missing */
	__SMBIOS_status_X_Memory_Device_Manufacturer_String_Not_Found,					/* Manufacturer name string is missing */
	__SMBIOS_status_X_Memory_Device_Serial_Number_String_Not_Found,				/* Serial Number string is missing */
	__SMBIOS_status_X_Memory_Device_Part_Number_String_Not_Found,					/* Part Number string is missing */
	__SMBIOS_status_X_Memory_Device_Asset_Tag_String_Not_Found,						/* Asset Tag string is missing */
	__SMBIOS_status_X_Memory_Device_Firmware_Version_String_Not_Found,			/* Firmware Version string is missing */
} __smbios_Physical_Memory_Device_parsing_error_t;

/* __smbios_parse_Out_of_Band_Remote_Access_Structure() -
 * Out-of-Band Remote Access (Type 30) - DTMF Reference Specification DSP0134 section §7.31 (page 121) */
typedef enum __smbios_OOB_Remote_Access_parsing_error {
	__SMBIOS_status_X_OOB_Remote_Access_Manufacturer_Not_Found	= 1,	/* OOB Remote Access Manufacturer name string is missing */
} __smbios_OOB_Remote_Access_parsing_error_t;

/* __smbios_parse_System_Boot_Information_Structure() -
 * System Boot Information (Type 32) - DTMF Reference Specification DSP0134 section §7.33 (page 122) */
typedef enum __smbios_System_Boot_Information_parsing_error {
	__SMBIOS_status_X_System_Boot_Information_Boot_Status_Not_Found	= 1,	/* Boot status could not be found */
	__SMBIOS_status_X_System_Boot_Information_Structure_Corrupted,
} __smbios_System_Boot_Information_parsing_error_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                               _                                             //
 //  |  SMBIOS structures parsing functions prototype  |                                            //
 //  V                                                 V                                            //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __smbios_parse_BIOS_Information_Structure
 * Description   : Parse the SMBIOS BIOS Information (Type 0) Structure @smbios_info into @system_info.
 ***********************************************************************************************************/

extern status_t __smbios_parse_BIOS_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_BIOS_Information_t* smbios_info,
	 __subsystem_SMBIOS_BIOS_Information_t* sys_info);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __smbios_parse_System_Information_Structure
 * Description   : Parse the SMBIOS System Information (Type 1) Structure @smbios_info into @system_info.
 ***********************************************************************************************************/

extern status_t __smbios_parse_System_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_System_Information_t* smbios_info,
	 __subsystem_SMBIOS_System_Information_t* sys_info);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_parse_Baseboard_Information_Structure
 * Description   : Parse the SMBIOS Baseboard Information (Type 2) Structure @smbios_info into @system_info.
 ***************************************************************************************************************/

extern status_t __smbios_parse_Baseboard_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Baseboard_Information_t* smbios_info,
	 __subsystem_SMBIOS_Baseboard_Information_t* sys_info);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_parse_System_Enclosure_Structure
 * Description   : Parse the SMBIOS System Enclosure (Type 3) Structure @smbios_info into @system_info.
 ***************************************************************************************************************/

extern status_t __smbios_parse_System_Enclosure_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_System_Enclosure_Information_t* smbios_info,
	 __subsystem_SMBIOS_System_Enclosure_Information_t* sys_info);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __smbios_parse_Processor_Information_Structure
 * Description   : Parse the SMBIOS Processor Information (Type 4) Structure @smbios_info into @processor_info.
 ******************************************************************************************************************/

extern status_t __smbios_parse_Processor_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Processor_Information_t* smbios_sysinfo,
	 __subsystem_SMBIOS_Processor_Information_t* processor_info);

/***************************************************************************************************************
 * Function name : __smbios_parse_Cache_Information_Structure
 * Description   : Parse the SMBIOS Cache Information (Type 7) Structure @smbios_info into @cache_info.
 ***************************************************************************************************************/

extern status_t __smbios_parse_Cache_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Cache_Information_t* smbios_info,
	 __subsystem_SMBIOS_Cache_Information_t* cache_info);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_parse_System_Event_Log_Structure
 * Description   : Parse the SMBIOS System Event Log (Type 15) Structure @smbios_log into @sysevtlog.
 *************************************************************************************************************/

extern status_t __smbios_parse_System_Event_Log_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_System_Event_Log_t* smbios_info,
	 __subsystem_SMBIOS_System_Event_Log_t* sysevtlog);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_parse_Physical_Memory_Array_Structure
 * Description   : Parse the SMBIOS Physical Memory Array (Type 16) Structure @smbios_info into @physmemarray.
 ***************************************************************************************************************/

extern status_t __smbios_parse_Physical_Memory_Array_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Physical_Memory_Array_t* smbios_info,
	 __subsystem_SMBIOS_Physical_Memory_Array_t* physmemarray);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_parse_Memory_Device_Structure
 * Description   : Parse the SMBIOS Physical Memory Array (Type 16) Structure @smbios_info into @physmemarray.
 ***************************************************************************************************************/

extern status_t __smbios_parse_Memory_Device_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Memory_Device_t* smbios_info,
	 __subsystem_SMBIOS_Memory_Device_t* memory_device);

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function name : __smbios_parse_Memory_Array_Mapped_Address_Structure
 * Description   : Parse the SMBIOS Memory Array Mapped Address (Type 19) Structure @smbios_info into @memarray_mapping.
 ************************************************************************************************************************/

extern status_t __smbios_parse_Memory_Array_Mapped_Address_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t* smbios_info,
	 __subsystem_SMBIOS_Memory_Array_Mapped_Address_t* memarray_mapping);

/* ________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function name : __smbios_parse_Memory_Device_Mapped_Address_Structure
 * Description   : Parse the SMBIOS Memory Device Mapped Address (Type 20) Structure @smbios_info into @memdevice_mapping.
 **************************************************************************************************************************/

extern status_t __smbios_parse_Memory_Device_Mapped_Address_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t* smbios_info,
	 __subsystem_SMBIOS_Memory_Device_Mapped_Address_t* memdevice_mapping);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function name : __smbios_parse_Out_of_Band_Remote_Access_Structure
 * Description   : Parse the SMBIOS Out-of-Band Remote Access (Type 30) Structure @smbios_info into @oobra_info.
 ****************************************************************************************************************/

extern status_t __smbios_parse_Out_of_Band_Remote_Access_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t* smbios_info,
	 __subsystem_SMBIOS_Out_of_Band_Remote_Access_t* oobra_info);

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_parse_System_Boot_Information_Structure
 * Description   : Parse the SMBIOS System Boot Information (Type 32) Structure @smbios_info into @system_info.
 *******************************************************************************************************************/

extern status_t __smbios_parse_System_Boot_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_System_Boot_Information_t* smbios_info,
	 __subsystem_SMBIOS_System_Boot_Information_t* sys_info);

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __smbios_parse_IPMI_Device_Information_Structure
 * Description   : Parse the SMBIOS IPMI Device Information (Type 38) Structure @smbios_info into @system_info.
 *******************************************************************************************************************/

extern status_t __smbios_parse_IPMI_Device_Information_Structure
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Structure_IPMI_Device_Information_t* smbios_info,
	 __subsystem_SMBIOS_IPMI_Device_Information_t* sys_info);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_SMBIOS_PARSING_H__ */
