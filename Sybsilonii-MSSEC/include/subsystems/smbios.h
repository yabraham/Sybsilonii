
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/smbios.h                                                             **
 **  Description: Master header file for System Management BIOS (SMBIOS) interface.               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The System Management BIOS Reference Specification addresses how motherboard and system ven- **
 **  dors present management information about their products in a standard format by extending   **
 **  the BIOS interface on Intel architecture systems.                                            **
 **  The information is intended to allow generic instrumentation to deliver this data to manage- **
 **  ment applications and eliminates the need for error prone operations such as probing system  **
 **  hardware for presence detection.                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_SMBIOS_H__ )
#define __SYBSILONII_SUBSYSTEMS_SMBIOS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <subsystems/smbios/smbios_structures.h>
#include <subsystems/smbios/smbios_information.h>
#include <subsystems/smbios/smbios_parsing.h>
#include <subsystems/smbios/smbios_enumeration.h>
#include <types/uuid.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define SYSLOG_PRINTF_PREFIX_SMBIOS	"SMBIOS"
#define SYSLOG_PRF_SMBIOS_CONT		" : "

#define BOOT_PRINTF_PREFIX_SMBIOS	SYSLOG_PRINTF_PREFIX_SMBIOS
#define BOOT_PRF_SMBIOS_CONT			SYSLOG_PRF_SMBIOS_CONT

/* On non-UEFI systems, the 64-bit SMBIOS Entry Point structure can 815 be located by application software by
 * searching for the anchor-string _SM_, specified as four ASCII characters (5F 53 4D 5F). */
#define __subsystem_SMBIOS_32BIT_SIGNATURE	(('_' << 24) | ('M' << 16) | ('S' << 8) | '_')	/* _SM_ (0x5f4d535f) */

/* On UEFI-based systems, the SMBIOS Entry Point structure can be located by looking in the EFI
 * Configuration Table for the SMBIOS 3.x GUID (SMBIOS3_TABLE_GUID, {F2FD1544-9794-4A2C-992E820E5BBCF20E394}) */
#define __subsystem_SMBIOS3_32BIT_TABLE_GUID	"\x94\xE3\x20\xCF\xBB\xE5\x20\xE8\x92\xC9\xA2\x44\x79\x49\x54\xD1\x2F\x0F"

/* On non-UEFI systems, the 64-bit SMBIOS Entry Point structure can 815 be located by application software by
 * searching for the anchor-string _SM3_, specified as five ASCII characters (5F 53 4D 33 5F). */
#define __subsystem_SMBIOS_64BIT_SIGNATURE	(('_' << 32) | ('3' << 24) | ('M' << 16) | ('S' << 8) | '_')	/* _SM3_ (0x5f334d535f) */

/* On UEFI-based systems, the SMBIOS Entry Point structure can be located by looking in the EFI
 * Configuration Table for the SMBIOS GUID (SMBIOS_TABLE_GUID, {EB9D2D31-2D88-11D3-9A16-0090273FC14D}) */
#define __subsystem_SMBIOS3_64BIT_TABLE_GUID	"\x4D\xC1\x3F\x27\x90\x00\x16\x9A\xD3\x11\x88\x2D\x31\x2D\x9D\xEB"

#define __subsystem_SMBIOS_MEMORY_START	0x000F0000
#define __subsystem_SMBIOS_MEMORY_END		0x000FFFFF
#define __subsystem_SMBIOS_MEMORY_SIZE		(__subsystem_SMBIOS_MEMORY_END - __subsystem_SMBIOS_MEMORY_START + 1)

#define SYSLOG_PRINTF_PREFIX_SMBIOSv	SYSLOG_PRINTF_PREFIX_SMBIOS "v%u.%u"
#define __prfmt_SMBIOSver				smbios->smbios_major_version, smbios->smbios_minor_version

#define SYSLOG_SMBIOS_ERROR_MESSAGE_SKIP(msg, ...)																			\
	SYSLOG_PRINTF_ERROR_STATUS_FORMAT_SUBSYS_NOTE(status, msg, " -> (Skipping this entry)", SMBIOS, __VA_ARGS__)

#define SYSLOG_SMBIOS_ERROR_MESSAGE(msg, ...)					\
	SYSLOG_PRINTF_ERROR_FORMAT_SUBSYS(msg, SMBIOS, __VA_ARGS__)

#define SYSLOG_SMBIOS_WARNING_MESSAGE_SKIP(msg, ...)																			\
	SYSLOG_PRINTF_WARNING_STATUS_FORMAT_SUBSYS_NOTE(status, msg, " -> (Skipping this entry)", SMBIOS, __VA_ARGS__)

#define SYSLOG_SMBIOS_WARNING_MESSAGE(msg, ...)				\
	SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS(msg, SMBIOS, __VA_ARGS__)

#define STRUCTURE_MISSING_MSG_FMT(_struct, _type)												\
	"SMBIOS Structures Table is missing the " _struct " (type " _type ") Structure"

#define REQUIRED_STRUCTURE_MISSING_MSG_FMT(_struct, _type, _section)																\
	STRUCTURE_MISSING_MSG_FMT(_struct, _type) " (SMBIOS DSP0134 Annex A " __encoding_symbol_SECTION _section ")"

#define OPTIONAL_STRUCTURE_MISSING_MSG_FMT(_struct, _type)	STRUCTURE_MISSING_MSG_FMT(_struct, _type)

#define SMBIOS_VERSION(desc) (((unsigned int) (desc)->smbios_major_version << 8) | ((desc)->smbios_minor_version))

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct __subsystem_SMBIOS_descriptor - SMBIOS subsystem descriptor.
 * ------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_descriptor {

	phys_addr_t			structures_physical_address;	/* The physical base address of the readonly SMBIOS Structure Table */
	const void		*	structures_virtual_address;	/* The virtual base address of the readonly SMBIOS Structure Table */

	size_t				structures_table_length;	/* Total length of SMBIOS Structures Table in bytes */
	unsigned int		nr_smbios_structures;		/* Total number of Structures present in the SMBIOS Structure Table. */

	unsigned char		smbios_major_version;		/* Major version of the SMBIOS specification */
	unsigned char		smbios_minor_version;		/* Minor version of the SMBIOS specification */

} __subsystem_SMBIOS_descriptor_t;

/*
 * struct __subsystem_SMBIOS_information_collection_t - The collection of all SMBIOS information.
 * ------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_information_collection {

	__subsystem_SMBIOS_System_Information_Collection_t	si_system;
	__subsystem_SMBIOS_Memory_Information_t				si_memory;
	__subsystem_SMBIOS_Processor_Information_t			si_processor;

} __subsystem_SMBIOS_information_collection_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : subsystem_SMBIOS_initialize
 * Description   : Initialize and start the SMBIOS subsystem and software and enable system SMBIOS mode.
 *******************************************************************************************************/

extern status_t subsystem_SMBIOS_initialize (__subsystem_SMBIOS_descriptor_t* smbios);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : subsystem_SMBIOS_shutdown
 * Description   : Terminate the SMBIOS subsystem and release associated resources back to the system.
 *******************************************************************************************************/

extern status_t subsystem_SMBIOS_shutdown (__subsystem_SMBIOS_descriptor_t* smbios);

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : subsystem_SMBIOS_enumerate
 * Description   : Enumerate all the SMBIOS Structures of @smbios and encode the parsed information into @smbios_info.
 ***************************************************************************************************************************/

extern status_t subsystem_SMBIOS_enumerate
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_information_collection_t* smbios_info);

/* _____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************************
 * Function Name : __smbios_enumerate_system_information_collection
 * Description   : Enumerate all the SMBIOS Structures related to the system (such as BIOS Information and System Information).
 *******************************************************************************************************************************/

extern status_t __smbios_enumerate_system_information_collection
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_System_Information_Collection_t* sysinfo);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __smbios_enumerate_memory_information_collection
 * Description   : Enumerate all the SMBIOS Structures that are related to the memory subsystem.
 *******************************************************************************************************/

extern status_t __smbios_enumerate_memory_information_collection
	(__subsystem_SMBIOS_descriptor_t* smbios, __subsystem_SMBIOS_Memory_Information_t* meminfo);

static inline void
__subsystem_SMBIOS_print_collective_information (const __subsystem_SMBIOS_descriptor_t* smbios,
																 const __subsystem_SMBIOS_information_collection_t* info);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : __smbios_print_*_information
 * Description    : Print the information gathered from the SMBIOS Structures during enumeration.
 *******************************************************************************************************/

extern void __subsystem_SMBIOS_print_system_information
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_System_Information_Collection_t* sysinfo);

extern void __subsystem_SMBIOS_print_memory_information
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Memory_Information_t* meminfo);

extern void __subsystem_SMBIOS_print_processor_information
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Processor_Information_t* processor_info);

extern void __subsystem_SMBIOS_print_cache_information
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Cache_Information_t* cache_info);

extern void __subsystem_SMBIOS_print_cache_hierarchy_information
	(const __subsystem_SMBIOS_descriptor_t* smbios, const __subsystem_SMBIOS_Processor_Information_t* processor_info);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : __subsystem_SMBIOS_print_collective_information
 * Description    : Print the information gathered from the SMBIOS Structures during enumeration.
 *******************************************************************************************************/

static inline void
__subsystem_SMBIOS_print_collective_information (const __subsystem_SMBIOS_descriptor_t* smbios,
																 const __subsystem_SMBIOS_information_collection_t* info)
{
	__subsystem_SMBIOS_print_system_information(smbios, &info->si_system);
	__subsystem_SMBIOS_print_processor_information(smbios, &info->si_processor);
	__subsystem_SMBIOS_print_cache_hierarchy_information(smbios, &info->si_processor);
	__subsystem_SMBIOS_print_memory_information(smbios, &info->si_memory);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_SMBIOS_H__ */
