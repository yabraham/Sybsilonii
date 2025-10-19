
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_enumeration.h                                         **
 **  Description : System Management BIOS (SMBIOS) Structures enumeration.                        **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_SMBIOS_ENUMERATION_H__ )
#define __SYBSILONII_SUBSYSTEMS_SMBIOS_ENUMERATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <subsystems/smbios/smbios_structures.h>
#include <subsystems/smbios/smbios_information.h>
#include <system/configuration.h>
#include <system/system_features.h>
#include <error-handling/status_information_stackable.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                                          //
 //  |  SMBIOS Symbols and typedefs definitions (public)  |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

enum {
	__SMBIOS_status_X_Structure_Missing_BIOS_Information 					= 1,	/* Type 0 */
	__SMBIOS_status_X_Structure_Missing_System_Information,						/* Type 1 */
	__SMBIOS_status_X_Structure_Missing_Baseboard_Information,					/* Type 2 */
	__SMBIOS_status_X_Structure_Missing_System_Enclosure_Information,			/* Type 3 */
	__SMBIOS_status_X_Structure_Missing_Processor_Information,					/* Type 4 */
	__SMBIOS_status_X_Structure_Missing_Cache_Information,						/* Type 7 */
	__SMBIOS_status_X_Structure_Missing_System_Event_Log,							/* Type 15 */
	__SMBIOS_status_X_Structure_Missing_Physical_Memory_Array,					/* Type 16 */
	__SMBIOS_status_X_Structure_Missing_Memory_Device,								/* Type 17 */
	__SMBIOS_status_X_Structure_Missing_Memory_Array_Mapped_Address,			/* Type 19 */
	__SMBIOS_status_X_Structure_Missing_Memory_Device_Mapped_Address,			/* Type 20 */
	__SMBIOS_status_X_Structure_Missing_Out_of_Band_Remote_Access,				/* Type 30 */
	__SMBIOS_status_X_Structure_Missing_System_Boot_Information,				/* Type 32 */
	__SMBIOS_status_X_Structure_Missing_IPMI_Device_Information,				/* Type 38 */
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                   _                                         //
 //  |  SMBIOS structures enumeration functions prototype  |                                        //
 //  V                                                     V                                        //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __smbios_enumerate_BIOS_Information
 * Description   : Enumerate the SMBIOS BIOS Information (Type 0) Structure.
 ******************************************************************************************************************/

extern status_t __smbios_enumerate_BIOS_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_BIOS_Information_t* bios_info);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __smbios_enumerate_System_Information
 * Description   : Enumerate the SMBIOS System Information (Type 1) Structure.
 *****************************************************************************************************************/

extern status_t __smbios_enumerate_System_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_System_Information_t* sys_info);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_enumerate_Baseboard_Information
 * Description   : Enumerate a SMBIOS Baseboard Information (Type 2) Structure.
 ***************************************************************************************************************/

extern status_t __smbios_enumerate_Baseboard_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Baseboard_Information_t* baseboard_info);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_enumerate_System_Enclosure
 * Description   : Enumerate a SMBIOS System Enclosure (Type 3) Structure.
 ***************************************************************************************************************/

extern status_t __smbios_enumerate_System_Enclosure
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_System_Enclosure_Information_t* sysenclosure_info);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function name : __smbios_enumerate_Processor_Information
 * Description   : Enumerate a SMBIOS Processor Information (Type 4) Structure.
 **************************************************************************************************************/

extern status_t __smbios_enumerate_Processor_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Processor_Information_t* processor_info, unsigned int index);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __smbios_enumerate_Cache_Information
 * Description   : Enumerate a SMBIOS Cache Information (Type 7) Structure.
 ***********************************************************************************************************/

extern status_t __smbios_enumerate_Cache_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Cache_Information_t** cache_info, unsigned int size);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_enumerate_System_Event_Log
 * Description   : Enumerate the SMBIOS System Event Log (Type 15) Structure.
 *************************************************************************************************************/

extern status_t __smbios_enumerate_System_Event_Log
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_System_Event_Log_t* sysevtlog_info);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_enumerate_Physical_Memory_Array
 * Description   : Enumerate a SMBIOS Physical Memory Array (Type 16) Structure.
 *************************************************************************************************************/

extern status_t __smbios_enumerate_Physical_Memory_Array
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Physical_Memory_Array_t* physmemarray, unsigned Nth);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_enumerate_Memory_Device
 * Description   : Enumerate the @Nth-th instance of the SMBIOS Memory Device (Type 17) Structure.
 *************************************************************************************************************/

extern status_t __smbios_enumerate_Memory_Device
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Memory_Device_t* memory_device, unsigned int Nth);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_enumerate_Memory_Array_Mapped_Address
 * Description   : Enumerate a SMBIOS Memory Array Mapped Address (Type 19) Structure.
 *************************************************************************************************************/

extern status_t __smbios_enumerate_Memory_Array_Mapped_Address
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Memory_Array_Mapped_Address_t* memarray_addrmap,
	 unsigned int Nth);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __smbios_enumerate_Memory_Device_Mapped_Address
 * Description   : Enumerate the @Nth-th instance of the SMBIOS Memory Device Mapped Address (Type 20) Structure.
 *****************************************************************************************************************/

extern status_t __smbios_enumerate_Memory_Device_Mapped_Address
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Memory_Device_Mapped_Address_t* memdevice_addrmap,
	 unsigned int Nth);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __smbios_enumerate_Out_of_Band_Remote_Access
 * Description   : Enumerate the SMBIOS Out-of-Band Remote Access (Type 30) Structure.
 *************************************************************************************************************/

extern status_t __smbios_enumerate_Out_of_Band_Remote_Access
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Out_of_Band_Remote_Access_t* oobra_info);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_enumerate_System_Boot_Information
 * Description   : Enumerate the SMBIOS System Boot Information (Type 32) Structure.
 ***************************************************************************************************************/

extern status_t __smbios_enumerate_System_Boot_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_System_Boot_Information_t* sysboot_info);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __smbios_enumerate_System_Boot_Information
 * Description   : Enumerate the SMBIOS IPMI Device Information (Type 39) Structure.
 ***************************************************************************************************************/

extern status_t __smbios_enumerate_IPMI_Device_Information
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_IPMI_Device_Information_t* sysboot_info);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_SMBIOS_ENUMERATION_H__ */
