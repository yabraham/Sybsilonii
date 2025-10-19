
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_structures.h                                          **
 **  Description : Definition and layoyt of the System Management BIOS (SMBIOS) Structures.       **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_SMBIOS_STRUCTURES_H__ )
#define __SYBSILONII_SUBSYSTEMS_SMBIOS_STRUCTURES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <system/configuration.h>
#include <system/system_features.h>
#include <compiler/features.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                                          //
 //  |  SMBIOS Symbols and typedefs definitions (public)  |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __system_information __system_information_t;

typedef enum __subsystem_SMBIOS_EPS_type {
	__SMBIOS_EPS_type_Invalid	= 0,
	__SMBIOS_EPS_type_32bit		= 32,
	__SMBIOS_EPS_type_64bit		= 64,
	__SMBIOS_EPS_nr_types		= 2,
} __subsystem_SMBIOS_EPS_type_t;

enum {
	__SMBIOS_status_X_EPS_Not_Found								= 1,
	__SMBIOS_status_X_EPS_Invalid_Checksum,
	__SMBIOS_status_X_EPS_Invalid_Length,
	__SMBIOS_status_X_EPS_Invalid_Version,
	__SMBIOS_status_X_EPS_Invalid_Intermediate_Signature,
	__SMBIOS_status_X_EPS_Invalid_Intermediate_Checksum,
};

/*
 * System Management BIOS (SMBIOS) 32-bit Entry Point Structure (EPS)
 * ------------------------------------------------------------------------------------------------------
 * On non-UEFI system, the 32bit EPS structure is located within the physical address space between 000F0000h and
 * 000FFFFFh. On UEFI-based systems, the SMBIOS Entry Point structure can be located by looking in the EFI
 * Configuration Table for the SMBIOS GUID (SMBIOS_TABLE_GUID, {EB9D2D31-2D88-11D3-9A16-806 0090273FC14D})
 * and using the associated pointer.
 *
 * The 32-bit Entry Point Structure (EPS) is identified by its signature (_SM_).
 */
typedef struct __subsystem_SMBIOS_32bit_Entry_Point_Structure {

	uint8_t		anchor_string[4];				/* [00h] _SM_ (__subsystem_SMBIOS_32BIT_SIGNATURE) */
	uint8_t		eps_checksum; 					/* [04h] The checksum of the complete structure. All bytes must add up to zero. */
	uint8_t		eps_length; 					/* [05h] The length of the Entry Point structure starting with the Anchor String */
	uint8_t		smbios_major_version;		/* [06h] Major version of this specification implemented in the table structures */
	uint8_t		smbios_minor_version;		/* [07h] Minor version of this specification implemented in the table structures */
	uint16_t		maximum_structure_size;		/* [08h] Size of the largest SMBIOS structure, in bytes, and encompasses the
																	structure's formatted area and text strings. */
	uint8_t		entry_point_revision;		/* [0Ah] EPS revision implemented in this structure */
	uint8_t		formatted_area[5];			/* [0B-0Fh] Interpretation defined by Entry Point Revision (entry_point_revision) */

	uint8_t		intermediate_anchor_string[5];	/* [10h] _DMI_, specified as five ASCII characters (5F 44 4D 49 5F). */
	uint8_t		intermediate_checkum;				/* [15h] Checksum of Intermediate Entry Point Structure (IEPS). Must add up to zero. */

	uint16_t		structure_table_length;				/* [16h] Total length of SMBIOS Structure Table in bytes */
	uint32_t		structure_table_address;			/* [18h] The 32-bit physical starting address of the readonly SMBIOS Structure Table */
	uint16_t		number_smbios_structures;			/* [1Ch] Total number of Structures present in the SMBIOS Structure Table. */

	uint8_t		smbios_bcd_revision;					/* [1Eh] Indicates compliance with a revision of this specification */

} __subsystem_SMBIOS_32bit_Entry_Point_Structure_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, anchor_string,					0);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, eps_checksum,						0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, eps_length,						0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, smbios_major_version,			0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, smbios_minor_version,			0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, maximum_structure_size,		0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, entry_point_revision,			0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, formatted_area,					0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, intermediate_anchor_string,	0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, intermediate_checkum,			0x15);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, structure_table_length,		0x16);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, structure_table_address,		0x18);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, number_smbios_structures,		0x1C);
_Static_assert_struct_layout(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, smbios_bcd_revision,			0x1E);
_Static_assert_struct_sizeof(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t, 32);

/*
 * System Management BIOS (SMBIOS) 64-bit Entry Point Structure (EPS)
 * ------------------------------------------------------------------------------------------------------
 * In non-UEFI systems the 64bit EPS structure is located within the physical address space between 000F0000h and
 * 000FFFFFh. On UEFI-based systems, the SMBIOS Entry Point structure can be located by looking in the EFI
 * Configuration Table for the SMBIOS 3.x GUID (SMBIOS3_TABLE_GUID, {F2FD1544-9794-4A2C-992E820E5BBCF20E394})
 * and using the associated pointer.
 *
 * The 64-bit Entry Point Structure (EPS) is identified by its signature (_SM3_).
 */
typedef struct __subsystem_SMBIOS_64bit_Entry_Point_Structure {

	uint8_t		anchor_string[5];				/* [00h] _SM3_ (__subsystem_SMBIOS_64BIT_SIGNATURE) */
	uint8_t		eps_checksum; 					/* [05h] The checksum of the complete structure. All bytes must add up to zero. */
	uint8_t		eps_length; 					/* [06h] The length of the Entry Point structure starting with the Anchor String */
	uint8_t		smbios_major_version;		/* [07h] Major version of this specification implemented in the table structures */
	uint8_t		smbios_minor_version;		/* [08h] Minor version of this specification implemented in the table structures */
	uint8_t		smbios_docrev;					/* [09h] Identifies the docrev of this specification implemented in the table structures */
	uint8_t		entry_point_revision;		/* [0Ah] EPS revision implemented in this structure */
	uint8_t		_reserved0;						/* [0Bh] Reserved for assignment by this specification, set to 0 */
	uint16_t		maximum_structure_size;		/* [0Ch] Maximum size of SMBIOS Structure Table, pointed to by the Structure Table
                                                   Address in bytes. */
	uint64_t		structure_table_address;	/* [10h] The 64-bit physical starting address of the read-only SMBIOS Structure Table */

} __subsystem_SMBIOS_64bit_Entry_Point_Structure_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, anchor_string,				0x00);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, eps_checksum,					0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, eps_length,					0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, smbios_major_version,		0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, smbios_minor_version,		0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, smbios_docrev,				0x09);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, entry_point_revision,		0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, maximum_structure_size,	0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, structure_table_address,	0x10);
_Static_assert_struct_sizeof(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t, 24);

typedef struct __subsystem_SMBIOS_Entry_Point_Structure {
	union {
		__subsystem_SMBIOS_32bit_Entry_Point_Structure_t	eps32bit;
		__subsystem_SMBIOS_64bit_Entry_Point_Structure_t	eps64bit;
	};
	__subsystem_SMBIOS_EPS_type_t									eps_type;
} __subsystem_SMBIOS_Entry_Point_Structure_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Entry_Point_Structure_t, eps32bit,	0x00);
_Static_assert_struct_layout(__subsystem_SMBIOS_Entry_Point_Structure_t, eps64bit,	0x00);
_Static_assert_struct_layout(__subsystem_SMBIOS_Entry_Point_Structure_t, eps_type,	32);

/*
 * Structure header format
 * ------------------------------------------------------------------------------------------------------
 * Each SMBIOS structure begins with a four-byte header.
 */
typedef struct __subsystem_SMBIOS_Structure_Header {
	uint8_t		type;			/* [00h] Specifies the type of structure. */
	uint8_t		length; 		/* [01h] Specifies the length of the formatted area of the structure. */
	uint16_t		handle; 		/* [02h] Specifies the structure's handle, a unique 16-bit number in the range 0 to 0FFFEh */
} __subsystem_SMBIOS_Structure_Header_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Header_t, type,		0x00);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Header_t, length,	0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Header_t, handle,	0x02);
_Static_assert_struct_sizeof(__subsystem_SMBIOS_Structure_Header_t, 4);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                                                //
 //  |  System Management BIOS (SMBIOS) Structures  |                                               //
 //  V                                              V                                               //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________________________
 * The required structures as per the DTMF SMBIOS Reference Specification DSP0134:
 * Beginning with SMBIOS version 2.3, compliant SMBIOS implementations include the base set of required
 * structures and data.
 *
 * These structures are:
 *
 *  . BIOS Information (Type 0)
 *  . System Information (Type 1)
 *  . System Enclosure or Chassis (Type 3)
 *  . Processor Information (Type 4)
 *  . Cache Information (Type 7)
 *  . System Slot (Type 9)
 *  . Physical Memory Array (Type 16)
 *  . Memory Device (Type 17)
 *  . Memory Array Mapped Address (Type 19)
 *  . Memory Device Mapped Address (Type 20)
 *  . System Boot Information (Type 32)
 */

#define SMBIOS_STRUCTURE_TYPE_BIOS_INFORMATION					0	/* BIOS Information Structure (Type 0) */
#define SMBIOS_STRUCTURE_TYPE_SYSTEM_INFORMATION				1	/* System Information Structure (Type 1) */
#define SMBIOS_STRUCTURE_TYPE_BASEBOARD_MODULE_INFORMATION	2	/* Baseboard and Module Information (Type 2) */
#define SMBIOS_STRUCTURE_TYPE_SYSTEM_ENCLOSURE_INFORMATION	3	/* System Enclosure or Chassis Structure (Type 3) */
#define SMBIOS_STRUCTURE_TYPE_PROCESSOR_INFORMATION			4	/* Processor Information Structure (Type 4) */
#define SMBIOS_STRUCTURE_TYPE_CACHE_INFORMATION					7	/* Cache Information Structure (Type 7) */
#define SMBIOS_STRUCTURE_TYPE_PORT_CONNECTOR						8	/* Port Connector Structure (Type 8) */
#define SMBIOS_STRUCTURE_TYPE_SYSTEM_SLOT							9	/* System Slot Structure (Type 9) */
#define SMBIOS_STRUCTURE_TYPE_OEM_STRINGS_INFORMATION			11	/* OEM Strings Information (Type 11) */
#define SMBIOS_STRUCTURE_TYPE_SYSTEM_CONFIG_OPTIONS			12	/* System Configuration Options Information (Type 12) */
#define SMBIOS_STRUCTURE_TYPE_SYSTEM_EVENT_LOG					15	/* System Event Log (Type 15) */
#define SMBIOS_STRUCTURE_TYPE_PHYSICAL_MEMORY_ARRAY			16	/* Physical Memory Array Structure (Type 16) */
#define SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE						17	/* Memory Device Structure (Type 17) */
#define SMBIOS_STRUCTURE_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS	19	/* Memory Array Mapped Address Structure (Type 19) */
#define SMBIOS_STRUCTURE_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS	20	/* Memory Device Mapped Address Structure (Type 20) */
#define SMBIOS_STRUCTURE_TYPE_OOB_REMOTE_ACCESS					30	/* Out-of-Band Remote Access Structure (Type 30) */
#define SMBIOS_STRUCTURE_TYPE_SYSTEM_BOOT_INFORMATION			32	/* System Boot Information Structure (Type 32) */
#define SMBIOS_STRUCTURE_TYPE_IPMI_DEVICE_INFORMATION			38	/* IPMI Device Information Structure (Type 38) */
#define SMBIOS_STRUCTURE_TYPE_END_OF_TABLE					  127	/* End of table (Type 127) */

/*
 * BIOS Information (Type 0) - DTMF Reference Specification DSP0134 section §7.1 (page 30)
 * ------------------------------------------------------------------------------------------------------
 * One and only one structure is present in the structure-table. BIOS Version and BIOS Release Date
 * strings are non-null; the date field uses a 4-digit year (for example, 1999). All other fields reflect
 * full BIOS support information.
 * One and only one structure is present in the structure-table.
 * BIOS Version and BIOS Release Date strings are non-null; the date field uses a 4-digit year
 * (for example, 1999). All other fields reflect full BIOS support information.
 */
typedef struct __subsystem_SMBIOS_Structure_BIOS_Information {

	/* [00h] Type: BIOS Information indicator (value is 0) */
	/* [01h] Length: 12h + number of BIOS Characteristics Extension Bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	/* SMBIOS Specification version 2.0+ */

	uint8_t		BIOS_vendor_string_index;		/* [04h] v2.0+ String number of the BIOS Vendor's Name */
	uint8_t		BIOS_version_string_index;		/* [05h] v2.0+ String number of the BIOS Version */

	uint16_t		BIOS_starting_address_segment;	/* [06h] v2.0+ Segment location of BIOS starting address */
	uint8_t		BIOS_release_date_string_index;	/* [08h] v2.0+ String number of the BIOS release date */
	uint8_t		BIOS_ROM_size;							/* [09h] v2.0+ Size (n) where 64K * (n+1) is the size of the physical device
																			containing the BIOS, in bytes. */
	uint8_t		BIOS_characteristics[8];			/* [0Ah] v2.0+ Defines which functions the BIOS supports
																			(See `__subsystem_SMBIOS_BIOS_characteristics' below) */
	/* SMBIOS Specification version 2.4+ */

	uint8_t		BIOS_characteristics_ext[2];		/* [12h] v2.4+ Optional space reserved for future supported functions
																			(See `__subsystem_SMBIOS_BIOS_characteristics_extensions' below) */

	uint8_t		system_BIOS_major_release;			/* [14h] v2.4+ Identifies the major release of the System BIOS */
	uint8_t		system_BIOS_minor_release;			/* [15h] v2.4+ Identifies the minor release of the System BIOS */
	uint8_t		embedded_ctrlr_fw_major_release;	/* [16h] v2.4+ Identifies the major release of the embedded controller firmware */
	uint8_t		embedded_ctrlr_fw_minor_release;	/* [17h] v2.4+ Identifies the minor release of the embedded controller firmware */

	/* SMBIOS Specification version 3.1+ */

	uint16_t		extended_BIOS_ROM_size;				/* [18h] v3.1+ Extended size of the physical device(s) containing the BIOS */

} __subsystem_SMBIOS_Structure_BIOS_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, header.length,							0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, header.handle,							0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_vendor_string_index,			0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_version_string_index,			0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_starting_address_segment,	0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_release_date_string_index,	0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_ROM_size,							0x09);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_characteristics,				0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_characteristics_ext,			0x12);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, system_BIOS_major_release,			0x14);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, system_BIOS_minor_release,			0x15);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, embedded_ctrlr_fw_major_release,	0x16);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, embedded_ctrlr_fw_minor_release,	0x17);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_BIOS_Information_t, extended_BIOS_ROM_size,				0x18);

typedef enum __subsystem_SMBIOS_BIOS_characteristics {

	__SMBIOS_BIOS_characteristic_Invalid								= 0,
	__SMBIOS_BIOS_characteristic_Unknown								= (1U << 2),
	__SMBIOS_BIOS_characteristic_Not_Supported						= (1U << 3),
	__SMBIOS_BIOS_characteristic_ISA_Supported						= (1U << 4),
	__SMBIOS_BIOS_characteristic_MCA_Supported						= (1U << 5),
	__SMBIOS_BIOS_characteristic_EISA_Supported						= (1U << 6),
	__SMBIOS_BIOS_characteristic_PCI_Supported						= (1U << 7),
	__SMBIOS_BIOS_characteristic_PCMCIA_Supported					= (1U << 8),
	__SMBIOS_BIOS_characteristic_PnP_Supported						= (1U << 9),
	__SMBIOS_BIOS_characteristic_APM_Supported						= (1U << 10),
	__SMBIOS_BIOS_characteristic_BIOS_Upgradeable					= (1U << 11),
	__SMBIOS_BIOS_characteristic_BIOS_Shadowing						= (1U << 12),
	__SMBIOS_BIOS_characteristic_VL_VESA_Supported					= (1U << 13),
	__SMBIOS_BIOS_characteristic_ESCD_Available						= (1U << 14),
	__SMBIOS_BIOS_characteristic_BOOT_CD_Supported					= (1U << 15),
	__SMBIOS_BIOS_characteristic_Selectable_Boot						= (1U << 16),
	__SMBIOS_BIOS_characteristic_BIOS_ROM_on_Socket					= (1U << 17),
	__SMBIOS_BIOS_characteristic_BOOT_PCMCIA							= (1U << 18),
	__SMBIOS_BIOS_characteristic_EDD_Supported						= (1U << 19),
	__SMBIOS_BIOS_characteristic_INT13J1_Supported					= (1U << 20),
	__SMBIOS_BIOS_characteristic_INT13J2_Supported					= (1U << 21),
	__SMBIOS_BIOS_characteristic_INT13_5_25_360K_Supported		= (1U << 22),
	__SMBIOS_BIOS_characteristic_INT13_5_25_1_2M_Supported		= (1U << 23),
	__SMBIOS_BIOS_characteristic_INT13_3_5_720K_Supported			= (1U << 24),
	__SMBIOS_BIOS_characteristic_INT13_3_5_2_88M_Supported		= (1U << 25),
	__SMBIOS_BIOS_characteristic_INT5_PR_Screen_Support			= (1U << 26),
	__SMBIOS_BIOS_characteristic_INT9_Keyboard_8042					= (1U << 27),
	__SMBIOS_BIOS_characteristic_INT14_Serial_Services				= (1U << 28),
	__SMBIOS_BIOS_characteristic_INT17_Printer_Services			= (1U << 29),
	__SMBIOS_BIOS_characteristic_INT10_CGA_Mono_Vido_Services	= (1U << 30),
//	__SMBIOS_BIOS_characteristic_NEC_PC_98								= (1U << 31),
	__SMBIOS_BIOS_nr_characteristics										= 32,

} __subsystem_SMBIOS_BIOS_characteristics_t;

typedef enum __subsystem_SMBIOS_BIOS_characteristics_extensions {

	__SMBIOS_BIOS_characteristic_ext_ACPI_Supported		= 0,
	__SMBIOS_BIOS_characteristic_ext_USB_Legacy			= (1U << 1),
	__SMBIOS_BIOS_characteristic_ext_AGP_Supported		= (1U << 2),
	__SMBIOS_BIOS_characteristic_ext_BOOT_I2O				= (1U << 3),
	__SMBIOS_BIOS_characteristic_ext_BOOT_LS120			= (1U << 4),
	__SMBIOS_BIOS_characteristic_ext_BOOT_ATAPI_ZIP		= (1U << 5),
	__SMBIOS_BIOS_characteristic_ext_BOOT_Firewire1394	= (1U << 6),
	__SMBIOS_BIOS_characteristic_ext_Smart_Battery		= (1U << 7),
	__SMBIOS_BIOS_characteristic_ext_BIOS_BOOT_Spec		= (1U << 0),
	__SMBIOS_BIOS_characteristic_ext_Fn_Net_Services	= (1U << 1),
	__SMBIOS_BIOS_characteristic_ext_Target_Cont_Dist	= (1U << 2),
	__SMBIOS_BIOS_characteristic_ext_UEFI_Spec			= (1U << 3),
	__SMBIOS_BIOS_characteristic_ext_VM						= (1U << 4),
	__SMBIOS_BIOS_nr_characteristic_extensions			= 8,

} __subsystem_SMBIOS_BIOS_characteristics_extensions_t;

/*
 * System Information (Type 1) - DTMF Reference Specification DSP0134 section §7.2 (page 34)
 * ------------------------------------------------------------------------------------------------------
 * The information in this structure defines attributes of the overall system and is intended to be
 * associated with the Component ID group of the system's MIF. An SMBIOS implementation is associated
 * with a single system instance and contains one and only one System Information (Type 1) structure.
 * One and only one structure is present in the structure-table.
 * Manufacturer and Product Name strings are non-null. UUID field identifies the system's non-zero
 * UUID value. Wake-up Type field identifies the wakeup source and cannot be Unknown.
 */
typedef struct __subsystem_SMBIOS_Structure_System_Information {

	/* [00h] Type: System Information indicator (value is 1) */
	/* [01h] Length: 8 bytes for v2.0, 25 bytes for v2.1-2.3.4, 27 bytes for v2.4 or later */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		manufacturer_string_index;		/* [04h] v2.0+ String number of the system Manufacturer string */
	uint8_t		product_name_string_index;		/* [05h] v2.0+ String number of the Product Name string */
	uint8_t		version_string_index;			/* [06h] v2.0+ String number of the Version string */
	uint8_t		serial_number_string_index;	/* [07h] v2.0+ String number of the Serial Number string */
	uint8_t		UUID[16];							/* [08h] v2.1+ Universally-Unique IDentifier (UUID) */
	uint8_t		wakeup_type;						/* [18h] v2.1+ Identifies the event that caused the system to power up */
	uint8_t		SKU_string_index;					/* [19h] v2.4+ String number of the particular computer configuration (SKU) */
	uint8_t		family_name_string_index;		/* [1Ah] v2.4+ String number of the product family string */

} __subsystem_SMBIOS_Structure_System_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, manufacturer_string_index,		0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, product_name_string_index,		0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, version_string_index,				0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, serial_number_string_index,		0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, UUID,									0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, wakeup_type,							0x18);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, SKU_string_index,					0x19);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Information_t, family_name_string_index,		0x1A);

typedef enum __subsystem_SMBIOS_system_wakeup_type {

	__SMBIOS_BIOS_system_wakeup_type_Invalid				= 0,
	__SMBIOS_BIOS_system_wakeup_type_Other					= 1,
	__SMBIOS_BIOS_system_wakeup_type_Unknown				= 2,
	__SMBIOS_BIOS_system_wakeup_type_APM_Timer			= 3,
	__SMBIOS_BIOS_system_wakeup_type_Modem_Ring			= 4,
	__SMBIOS_BIOS_system_wakeup_type_LAN_Remote			= 5,
	__SMBIOS_BIOS_system_wakeup_type_Power_Switch		= 6,
	__SMBIOS_BIOS_system_wakeup_type_PCI_PME				= 7,
	__SMBIOS_BIOS_system_wakeup_type_AC_PWR_Restored	= 8,

} __subsystem_SMBIOS_system_wakeup_type_t;

/*
 * Baseboard and Module Information (Type 2) - DTMF Reference Specification DSP0134 section §7.3 (page 46)
 * ---------------------------------------------------------------------------------------------------------
 * The information in this structure defines attributes of a system baseboard (for example, a motherboard,
 * planar, server blade, or other standard system module).
 */
typedef struct __subsystem_SMBIOS_Structure_Baseboard_Information {

	/* [00h] Type: Baseboard Information indicator (value is 2) */
	/* [01h] Length: At least 8 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		manufacturer_string_index;			/* [04h] String number of the system Manufacturer string */
	uint8_t		product_name_string_index;			/* [05h] String number of the Product Name string */
	uint8_t		version_string_index;				/* [06h] String number of the Version string */
	uint8_t		serial_number_string_index;		/* [07h] String number of the Serial Number string */
	uint8_t		asset_tag_string_index;				/* [08h] String number of the Asset Tag */
	uint8_t		feature_flags;							/* [09h] Collection of flags that identify features of the baseboard */
	uint8_t		chassis_location_string_index;	/* [0Ah] String number of the description of this board's location
																			within the chassis. */
	uint8_t		chassis_handle[2];					/* [0Bh] Handle, or instance number, associated with the chassis in
																			which this board resides. */
	uint8_t		board_type;								/* [0Dh] Type of board */
	uint8_t		number_contained_objects;			/* [0Eh] The number of Contained Object Handles that follow */

	/* List of handles of other structures (for example, Baseboard,
	 * Processor, Port, System Slots, Memory Device) that are contained by this baseboard. */
	uint8_t		contained_object_handles[];		/* [0Fh] */

} __subsystem_SMBIOS_Structure_Baseboard_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, manufacturer_string_index,		0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, product_name_string_index,		0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, version_string_index,				0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, serial_number_string_index,		0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, asset_tag_string_index,			0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, feature_flags,						0x09);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, chassis_location_string_index,	0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, chassis_handle,						0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, board_type,							0x0D);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, number_contained_objects,		0x0E);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Baseboard_Information_t, contained_object_handles,		0x0F);

typedef enum __subsystem_SMBIOS_baseboard_features {

	__SMBIOS_BIOS_baseboard_feature_Invalid				= 0,
	__SMBIOS_BIOS_baseboard_feature_Hosting_Board		= (1U << 0),
	__SMBIOS_BIOS_baseboard_feature_Auxiliary_Card		= (1U << 1),
	__SMBIOS_BIOS_baseboard_feature_Removable				= (1U << 2),
	__SMBIOS_BIOS_baseboard_feature_Replaceable			= (1U << 3),
	__SMBIOS_BIOS_baseboard_feature_Hot_Swappable		= (1U << 4),
	__SMBIOS_BIOS_baseboard_nr_features						= 5,

} __subsystem_SMBIOS_baseboard_features_t;

typedef enum __subsystem_SMBIOS_baseboard_types {

	__SMBIOS_BIOS_baseboard_type_Invalid						= 0,
	__SMBIOS_BIOS_baseboard_type_Unknown						= 1,
	__SMBIOS_BIOS_baseboard_type_Other							= 2,
	__SMBIOS_BIOS_baseboard_type_Server_Blade					= 3,
	__SMBIOS_BIOS_baseboard_type_Connectivity_Switch		= 4,
	__SMBIOS_BIOS_baseboard_type_System_Management_Module	= 5,
	__SMBIOS_BIOS_baseboard_type_Processor_Module			= 6,
	__SMBIOS_BIOS_baseboard_type_IO_Module						= 7,
	__SMBIOS_BIOS_baseboard_type_Memory_Module				= 8,
	__SMBIOS_BIOS_baseboard_type_Daughter_Board				= 9,
	__SMBIOS_BIOS_baseboard_type_Motherboard					= 10,
	__SMBIOS_BIOS_baseboard_type_ProcessorMemory_Module	= 11,
	__SMBIOS_BIOS_baseboard_type_ProcessorIO_Module			= 12,
	__SMBIOS_BIOS_baseboard_type_Interconnect_Board			= 13,
	__SMBIOS_BIOS_baseboard_nr_types,

} __subsystem_SMBIOS_baseboard_types_t;

/*
 * System Enclosue and Chassis Information (Type 3) - DTMF Reference Specification DSP0134 section §7.4 (page 39)
 * ---------------------------------------------------------------------------------------------------------------
 * The information in this structure defines attributes of the system's mechanical enclosure(s).
 * For example, if a system included a separate enclosure for its peripheral devices, two structures
 * would be returned: one for the main system enclosure and the second for the peripheral device enclosure.
 */
typedef struct __subsystem_SMBIOS_Structure_System_Enclosure_Information {

	/* [00h] Type: System Enclosure Information indicator (value is 3) */
	/* [01h] Length: 9 bytes for v2.0, 13+ bytes for v2.1 or later */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		manufacturer_string_index;		/* [04h] v2.0+ String number of the system Manufacturer string */
	uint8_t		enclosure_type;					/* [05h] v2.0+ Enclosure/chassis type flags -
																		See `__subsystem_SMBIOS_sys_enclosure_types' below */
	uint8_t		version_string_index;			/* [06h] v2.0+ String number of the Version string */
	uint8_t		serial_number_string_index;	/* [07h] v2.0+ String number of the Serial Number string */
	uint8_t		asset_tag_string_index;			/* [08h] v2.0+ String number of the Asset Tag */
	uint8_t		bootup_state;						/* [09h] v2.1+ State of the enclosure when it was last booted -
																		See `__subsystem_SMBIOS_sys_enclosure_states' below */
	uint8_t		power_supply_state;				/* [0Ah] v2.1+ State of the enclosure's power supply(ies) -
																		See `__subsystem_SMBIOS_sys_enclosure_power_supply_states' below */
	uint8_t		thermal_state;						/* [0Bh] v2.1+ Thermal state of the enclosure when last booted -
																		See `__subsystem_SMBIOS_sys_enclosure_thermal_states' below */
	uint8_t		security_status;					/* [0Ch] v2.1+ Physical security status of the enclosure when last booted -
																		See `__subsystem_SMBIOS_sys_enclosure_security_status' below */
	uint8_t		OEM_defined_information[4];	/* [0Dh] v2.3+ OEM- or BIOS vendor-specific information */
	uint8_t		enclosure_height;					/* [11h] v2.3+ Height of the enclosure, in units of Us */
	uint8_t		number_power_cords;				/* [12h] v2.3+ Number of power cords associated with the enclosure or chassis */
	uint8_t		contained_element_count;		/* [13h] v2.3+ Number of Contained Element records that follow */
	uint8_t		contained_element_record_len;	/* [14h] v2.3+ Byte length of each Contained Element record that follows */

	uint8_t		SKU_string_index;	/* [15h+] v3.0+ String number of the enclosure's SKU number */

} __subsystem_SMBIOS_Structure_System_Enclosure_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, header.type,						0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, manufacturer_string_index,		0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, enclosure_type,					0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, version_string_index,			0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, serial_number_string_index,	0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, asset_tag_string_index,			0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, bootup_state,						0x09);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, power_supply_state,				0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, thermal_state,						0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, security_status,					0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, OEM_defined_information,		0x0D);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, enclosure_height,					0x11);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, number_power_cords,				0x12);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, contained_element_count,		0x13);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Information_t, contained_element_record_len,	0x14);

typedef enum __subsystem_SMBIOS_system_enclosure_types {

	__SMBIOS_BIOS_enclosure_type_Invalid					= 0,
	__SMBIOS_BIOS_enclosure_type_Other						= 0x01,
	__SMBIOS_BIOS_enclosure_type_Unknown					= 0x02,
	__SMBIOS_BIOS_enclosure_type_Desktop					= 0x03,
	__SMBIOS_BIOS_enclosure_type_Low_Profile_Desktop	= 0x04,
	__SMBIOS_BIOS_enclosure_type_Pizza_Box					= 0x05,
	__SMBIOS_BIOS_enclosure_type_Mini_Tower				= 0x06,
	__SMBIOS_BIOS_enclosure_type_Tower						= 0x07,
	__SMBIOS_BIOS_enclosure_type_Portable					= 0x08,
	__SMBIOS_BIOS_enclosure_type_Laptop						= 0x09,
	__SMBIOS_BIOS_enclosure_type_Notebook					= 0x0A,
	__SMBIOS_BIOS_enclosure_type_Handheld					= 0x0B,
	__SMBIOS_BIOS_enclosure_type_Docking_Station			= 0x0C,
	__SMBIOS_BIOS_enclosure_type_AllInOne					= 0x0D,
	__SMBIOS_BIOS_enclosure_type_Sub_Notebook				= 0x0E,
	__SMBIOS_BIOS_enclosure_type_Space_Saving				= 0x0F,
	__SMBIOS_BIOS_enclosure_type_Lunch_Box					= 0x10,
	__SMBIOS_BIOS_enclosure_type_Main_Server_Chassis	= 0x11,
	__SMBIOS_BIOS_enclosure_type_Expansion_Chassis		= 0x12,
	__SMBIOS_BIOS_enclosure_type_SubChassis				= 0x13,
	__SMBIOS_BIOS_enclosure_type_Bus_Expansion_Chassis	= 0x14,
	__SMBIOS_BIOS_enclosure_type_Peripheral_Chassis		= 0x15,
	__SMBIOS_BIOS_enclosure_type_RAID_Chassis				= 0x16,
	__SMBIOS_BIOS_enclosure_type_Rack_Mount_Chassis		= 0x17,
	__SMBIOS_BIOS_enclosure_type_Sealedcase_PC			= 0x18,
	__SMBIOS_BIOS_enclosure_type_Multisystem_Chassis	= 0x19,
	__SMBIOS_BIOS_enclosure_type_CompactPCI				= 0x1A,
	__SMBIOS_BIOS_enclosure_type_Advanced_TCA				= 0x1B,
	__SMBIOS_BIOS_enclosure_type_Blade						= 0x1C,
	__SMBIOS_BIOS_enclosure_type_Blade_Enclosure			= 0x1D,
	__SMBIOS_BIOS_enclosure_type_Tablet						= 0x1E,
	__SMBIOS_BIOS_enclosure_type_Convertible				= 0x1F,
	__SMBIOS_BIOS_enclosure_type_Detachable				= 0x20,
	__SMBIOS_BIOS_enclosure_type_IoT_Gateway				= 0x21,
	__SMBIOS_BIOS_enclosure_type_Embedded_PC				= 0x22,
	__SMBIOS_BIOS_enclosure_type_Mini_PC					= 0x23,
	__SMBIOS_BIOS_enclosure_type_Stick_PC					= 0x24,
	__SMBIOS_BIOS_enclosure_nr_types,

} __subsystem_SMBIOS_system_enclosure_types_t;

typedef enum __subsystem_SMBIOS_system_enclosure_states {

	__SMBIOS_BIOS_enclosure_state_Invalid			= 0,
	__SMBIOS_BIOS_enclosure_state_Other				= 0x01,
	__SMBIOS_BIOS_enclosure_state_Unknown			= 0x02,
	__SMBIOS_BIOS_enclosure_state_Safe				= 0x03,
	__SMBIOS_BIOS_enclosure_state_Warning			= 0x04,
	__SMBIOS_BIOS_enclosure_state_Critical			= 0x05,
	__SMBIOS_BIOS_enclosure_state_Nonrecoverable	= 0x06,
	__SMBIOS_BIOS_enclosure_nr_states,

} __subsystem_SMBIOS_system_enclosure_states_t;

typedef enum __subsystem_SMBIOS_system_enclosure_power_supply_states {

	__SMBIOS_BIOS_enclosure_pwr_supply_state_Invalid			= 0,
	__SMBIOS_BIOS_enclosure_pwr_supply_state_Other				= 0x01,
	__SMBIOS_BIOS_enclosure_pwr_supply_state_Unknown			= 0x02,
	__SMBIOS_BIOS_enclosure_pwr_supply_state_Safe				= 0x03,
	__SMBIOS_BIOS_enclosure_pwr_supply_state_Warning			= 0x04,
	__SMBIOS_BIOS_enclosure_pwr_supply_state_Critical			= 0x05,
	__SMBIOS_BIOS_enclosure_pwr_supply_state_Non_Recoverable	= 0x06,
	__SMBIOS_BIOS_enclosure_pwr_supply_nr_states,

} __subsystem_SMBIOS_system_enclosure_power_supply_states_t;

typedef enum __subsystem_SMBIOS_system_enclosure_thermal_states {

	__SMBIOS_BIOS_enclosure_thermal_state_Invalid			= 0,
	__SMBIOS_BIOS_enclosure_thermal_state_Other				= 0x01,
	__SMBIOS_BIOS_enclosure_thermal_state_Unknown			= 0x02,
	__SMBIOS_BIOS_enclosure_thermal_state_Safe				= 0x03,
	__SMBIOS_BIOS_enclosure_thermal_state_Warning			= 0x04,
	__SMBIOS_BIOS_enclosure_thermal_state_Critical			= 0x05,
	__SMBIOS_BIOS_enclosure_thermal_state_Non_Recoverable	= 0x06,
	__SMBIOS_BIOS_enclosure_thermal_nr_states,

} __subsystem_SMBIOS_system_enclosure_thermal_states_t;

typedef enum __subsystem_SMBIOS_system_enclosure_security_status {

	__SMBIOS_BIOS_enclosure_security_status_Invalid					= 0,
	__SMBIOS_BIOS_enclosure_security_status_Other					= 0x01,
	__SMBIOS_BIOS_enclosure_security_status_Unknown					= 0x02,
	__SMBIOS_BIOS_enclosure_security_status_None						= 0x03,
	__SMBIOS_BIOS_enclosure_security_status_Ext_Iface_Locked		= 0x04,
	__SMBIOS_BIOS_enclosure_security_status_Ext_Iface_Enabled	= 0x05,
	__SMBIOS_BIOS_enclosure_thermal_nr_statuses,

} __subsystem_SMBIOS_system_enclosure_security_status_t;

typedef struct __subsystem_SMBIOS_Structure_System_Enclosure_Component {

	uint8_t		element_type;				/* [00h] Specifies the type of element associated with the record */
	uint8_t		element_count_minimum; 	/* [01h] Specifies the minimum number of the element type that can be
																installed in the chassis. */
	uint8_t		element_count_maximum; 	/* [02h] Specifies the maximum number of the element type that can be
																installed in the chassis. */

} __subsystem_SMBIOS_Structure_System_Enclosure_Component_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Component_t, element_type,				0x00);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Component_t, element_count_minimum,	0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Enclosure_Component_t, element_count_maximum,	0x02);

/*
 * Processor Information (Type 4) - DTMF Reference Specification DSP0134 section §7.5 (page 43)
 * ------------------------------------------------------------------------------------------------------
 * The information in this structure defines the attributes of a single processor; a separate structure
 * instance is provided for each system processor socket/slot. For example, a system with an IntelDX2™
 * processor would have a single structure instance while a system with an IntelSX2™ processor would
 * have a structure to describe the main CPU and a second structure to describe the 80487 coprocessor.
 */
typedef struct __subsystem_SMBIOS_Structure_Processor_Information {

	/* [00h] Type: Processor Information indicator (value is 4) */
	/* [01h] Length: 26 bytes for v2.0, 35 bytes for v2.3, 40 bytes for v2.5, 42 bytes for v2.6 and 48 bytes for v3.0 */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		socket_designation_index;			/* [04h] v2.0+ String number of the Reference Designation */
	uint8_t		processor_type;						/* [05h] v2.0+ Processor type
																	- see `__subsystem_SMBIOS_processor_types' below */
	uint8_t		processor_family;						/* [06h] v2.0+ Processor family
																	- see `__subsystem_SMBIOS_processor_family' below */
	uint8_t		processor_manufacturer_index;		/* [07h] v2.0+ String number of the Processor Manufacturer string */
	uint64_t		processor_id;							/* [08h] v2.0+ Raw processor identification */
	uint8_t		processor_version_index;			/* [10h] v2.0+ String number of the Processor description */

	uint8_t		voltage;									/* [11h] v2.0+ Voltage rating (3.3V/5V/etc.) */
	uint16_t		external_clock;						/* [12h] v2.0+ External Clock Frequency in MHz */
	uint16_t		system_max_speed;						/* [14h] v2.0+ Maximum processor speed in MHz as supported by the system */
	uint16_t		system_current_speed;				/* [16h] v2.0+ Current processor speed in MHz as supported by the system */
	uint8_t		status;									/* [18h] v2.0+ Status flags */
	uint8_t		processor_upgrade;					/* [19h] v2.0+ Processor upgrade options */

	uint16_t		l1_cache_handle;						/* [1Ah] v2.1+ Handle of L1 Cache Information Structure in the SMBIOS Table */
	uint16_t		l2_cache_handle;						/* [1Ch] v2.1+ Handle of L2 Cache Information Structure in the SMBIOS Table */
	uint16_t		l3_cache_handle;						/* [1Eh] v2.1+ Handle of L3 Cache Information Structure in the SMBIOS Table */

	uint8_t		serial_number_index;					/* [20h] v2.3+ String number of the Serial Number string */
	uint8_t		asset_tag_string_index;				/* [21h] v2.3+ String number of the Asset Tag string */
	uint8_t		part_number_string_index;			/* [22h] v2.3+ String number of the Part Number string */

	uint8_t		core_count;								/* [23h] v2.5+ Number of cores per processor socket */
	/*
	 * Core Enabled is the number of cores that are enabled by the BIOS and available for Operating System use.
	 * (Description taken from the DMTF Reference Specifies DSP0134) */
	uint8_t		core_enabled;							/* [24h] v2.5+ Number of enabled cores per processor socket */
	/*
	 * Thread Count is the total number of threads detected by the BIOS for this processor socket. It is a
	 * processor-wide count, not a thread-per-core count. It does not necessarily indicate the full capability of
	 * the processor.
	 * (Description taken from the DMTF Reference Specifies DSP0134) */
	uint8_t		thread_count;							/* [25h] v2.5+ Number of threads per processor socket */
	uint16_t		processor_characteristics;			/* [26h] v2.5+ Defines which functions the processor supports */
	uint16_t		processor_family_2;					/* [28h] v2.6+ Processor family */
	/*
	 * The Core Enabled 2 field supports core enabled counts > 255. For core enabled counts of 256 or greater,
	 * the Core Enabled field is set to FFh and the Core Enabled 2 field is set to the number of enabled cores.
	 * For core enabled counts of 255 or fewer, if Core Enabled 2 is present it shall be set to the same value as
	 * Core Enabled. This follows the approach used for the Core Count and Core Count 2 fields.
	 * (Description taken from the DMTF Reference Specifies DSP0134) */
	uint16_t		core_count_2;							/* [2Ah] v3.0+ Number of Cores per processor socket for core count > 255 */
	/*
	 * The Core Enabled 2 field supports core enabled counts > 255. For core enabled counts of 256 or greater,
	 * the Core Enabled field is set to FFh and the Core Enabled 2 field is set to the number of enabled cores.
	 * For core enabled counts of 255 or fewer, if Core Enabled 2 is present it shall be set to the same value as
	 * Core Enabled. This follows the approach used for the Core Count and Core Count 2 fields.
	 * (Description taken from the DMTF Reference Specifies DSP0134) */
	uint16_t		core_enabled_2;						/* [2Ch] v3.0+ Number of enabled cores per processor socket for core enabled count > 255 */
	/*
	 * The Thread Count 2 field supports thread counts > 255. For thread counts of 256 or greater, the Thread
	 * Count field is set to FFh and the Thread Count 2 field is set to the number of threads. For thread counts
	 * of 255 or fewer, if Thread Count 2 is present it shall be set to the same value as Thread Count. This
	 * follows the approach used for the Core Count and Core Count 2 fields.
	 * (Description taken from the DMTF Reference Specifies DSP0134) */
	uint16_t		thread_count_2;						/* [2Eh] v3.0+ Number of threads per processor socket for thread count > 255 */

} __subsystem_SMBIOS_Structure_Processor_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, socket_designation_index,		0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_type,						0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_family,					0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_manufacturer_index,	0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_id,						0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_version_index,			0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, voltage,								0x11);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, external_clock,						0x12);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, system_max_speed,					0x14);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, system_current_speed,				0x16);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, status,								0x18);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_upgrade,					0x19);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, l1_cache_handle,					0x1A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, l2_cache_handle,					0x1C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, l3_cache_handle,					0x1E);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, serial_number_index,				0x20);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, asset_tag_string_index,			0x21);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, part_number_string_index,		0x22);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, core_count,							0x23);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, core_enabled,						0x24);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, thread_count,						0x25);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_characteristics,		0x26);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, processor_family_2,				0x28);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, core_count_2,						0x2A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, core_enabled_2,						0x2C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Processor_Information_t, thread_count_2,						0x2E);

typedef enum __subsystem_SMBIOS_processor_types {

	__SMBIOS_BIOS_processor_type_Invalid				= 0,
	__SMBIOS_BIOS_processor_type_Other					= 0x01,
	__SMBIOS_BIOS_processor_type_Unknown				= 0x02,
	__SMBIOS_BIOS_processor_type_Central_Processor	= 0x03,
	__SMBIOS_BIOS_processor_type_Math_Processor		= 0x04,
	__SMBIOS_BIOS_processor_type_DSP_Processor		= 0x05,
	__SMBIOS_BIOS_processor_type_Video_Processor		= 0x06,
	__SMBIOS_BIOS_processor_nr_types,

} __subsystem_SMBIOS_processor_types_t;

typedef enum __subsystem_SMBIOS_processor_family {

	__SMBIOS_BIOS_processor_family_Invalid										= 0,
	__SMBIOS_BIOS_processor_family_Other										= 0x1,
	__SMBIOS_BIOS_processor_family_Unknown										= 0x2,
	__SMBIOS_BIOS_processor_family_8086											= 0x3,	/* 8086 */
	__SMBIOS_BIOS_processor_family_80286										= 0x4,	/* 80286 */
	__SMBIOS_BIOS_processor_family_i386											= 0x5,	/* Intel® 386 processor */
	__SMBIOS_BIOS_processor_family_i486											= 0x6,	/* Intel® 486 processor */
	__SMBIOS_BIOS_processor_family_8087											= 0x7,	/* 8087 */
	__SMBIOS_BIOS_processor_family_80287										= 0x8,	/* 80287 */
	__SMBIOS_BIOS_processor_family_80387										= 0x9,	/* 80387 */
	__SMBIOS_BIOS_processor_family_80487										= 0xA,	/* 80487 */
	__SMBIOS_BIOS_processor_family_Intel_Pentium								= 0xB,	/* Intel® Pentium */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_Pro						= 0xC,	/* Intel® Pentium Pro */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_II							= 0xD,	/* Intel® Pentium II */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_MMX						= 0xE,	/* Intel® Pentium with MMX */
	__SMBIOS_BIOS_processor_family_Intel_Celeron								= 0xF,	/* Intel® Celeron processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_II_Xeon					= 0x10,	/* Intel® Pentium II Xeon processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_III						= 0x11,	/* Intel® Pentium III processor */
	__SMBIOS_BIOS_processor_family_M1											= 0x12,	/* M1 family */
	__SMBIOS_BIOS_processor_family_M2											= 0x13,	/* M2 family */
	__SMBIOS_BIOS_processor_family_Intel_Celeron_M							= 0x14,	/* Intel® Celeron M processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_4_HT						= 0x15,	/* Intel® Pentium 4 HyperThreading processor */
	__SMBIOS_BIOS_processor_family_AMD_Duron									= 0x18,	/* AMD® Duron processor family */
	__SMBIOS_BIOS_processor_family_AMD_K5										= 0x19,	/* AMD® K5 family */
	__SMBIOS_BIOS_processor_family_AMD_K6										= 0x1A,	/* AMD® K6 family */
	__SMBIOS_BIOS_processor_family_AMD_K6_2									= 0x1B,	/* AMD® K6-2 family */
	__SMBIOS_BIOS_processor_family_AMD_K6_3									= 0x1C,	/* AMD® K6-3 family */
	__SMBIOS_BIOS_processor_family_AMD_Athlon									= 0x1D,	/* AMD® Athlon processor family */
	__SMBIOS_BIOS_processor_family_AMD_29000									= 0x1E,	/* AMD® 29000 family */
	__SMBIOS_BIOS_processor_family_AMD_K6_2_Plus								= 0x1F,	/* AMD® K6-2+ */
	__SMBIOS_BIOS_processor_family_PowerPC										= 0x20,	/* PowerPC Family */
	__SMBIOS_BIOS_processor_family_PowerPC_601								= 0x21,	/* PowerPC 601 */
	__SMBIOS_BIOS_processor_family_PowerPC_603								= 0x22,	/* PowerPC 603 */
	__SMBIOS_BIOS_processor_family_PowerPC_603_Plus							= 0x23,	/* PowerPC 603+ */
	__SMBIOS_BIOS_processor_family_PowerPC_604								= 0x24,	/* PowerPC 604 */
	__SMBIOS_BIOS_processor_family_PowerPC_620								= 0x25,	/* PowerPC 620 */
	__SMBIOS_BIOS_processor_family_PowerPC_x704								= 0x26,	/* PowerPC x705 */
	__SMBIOS_BIOS_processor_family_PowerPC_750								= 0x27,	/* PowerPC 750 */
	__SMBIOS_BIOS_processor_family_Intel_Core_Duo							= 0x28,	/* Intel® Core Duo */
	__SMBIOS_BIOS_processor_family_Intel_Core_Duo_Mobile					= 0x29,	/* Intel® Core Duo Mobile */
	__SMBIOS_BIOS_processor_family_Intel_Core_Solo_Mobile					= 0x2A,	/* Intel® Core Solo Mobile */
	__SMBIOS_BIOS_processor_family_Intel_Atom									= 0x2B,	/* Intel® Atom® processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_M								= 0x2C,	/* Intel® Core™ M processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_m3								= 0x2D,	/* Intel® Core™ m3 processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_m5								= 0x2E,	/* Intel® Core™ m5 processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_m7								= 0x2F,	/* Intel® Core™ m7 processor */
	__SMBIOS_BIOS_processor_family_Alpha										= 0x30,	/* Alpha	Family */
	__SMBIOS_BIOS_processor_family_Alpha_21064								= 0x31,	/* Alpha	21064 */
	__SMBIOS_BIOS_processor_family_Alpha_21066								= 0x32,	/* Alpha 21066 */
	__SMBIOS_BIOS_processor_family_Alpha_21164								= 0x33,	/* Alpha 21164 */
	__SMBIOS_BIOS_processor_family_Alpha_21164PC								= 0x34,	/* Alpha 21164PC */
	__SMBIOS_BIOS_processor_family_Alpha_21164a								= 0x35,	/* Alpha 21164a */
	__SMBIOS_BIOS_processor_family_Alpha_21264								= 0x36,	/* Alpha 21264 */
	__SMBIOS_BIOS_processor_family_Alpha_21364								= 0x37,	/* Alpha 21364 */
	__SMBIOS_BIOS_processor_family_AMD_Turion_II_Ultra_Dual_M			= 0x38,	/* AMD® Turion II Ulta Dual-Core Mobile M */
	__SMBIOS_BIOS_processor_family_AMD_Turion_II_Dual_Mobile_M			= 0x39,	/* AMD® Turion II Dual-Core Mobile M */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_II_Dual_M					= 0x3A,	/* AMD® Athlon II Dual-Core M */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_6100							= 0x3B,	/* AMD® Opteron™ 6100 */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_4100							= 0x3C,	/* AMD® Opteron™ 4100 */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_6200							= 0x3D,	/* AMD® Opteron™ 6200 */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_4200							= 0x3E,	/* AMD® Opteron™ 4200 */
	__SMBIOS_BIOS_processor_family_AMD_FX										= 0x3F,	/* AMD® FX™ Series Processor */
	__SMBIOS_BIOS_processor_family_MIPS											= 0x40,	/* MIPS family */
	__SMBIOS_BIOS_processor_family_MIPS_R4000									= 0x41,	/* MIPS R4000 */
	__SMBIOS_BIOS_processor_family_MIPS_R4200									= 0x42,	/* MIPS R4200 */
	__SMBIOS_BIOS_processor_family_MIPS_R4400									= 0x43,	/* MIPS R4400 */
	__SMBIOS_BIOS_processor_family_MIPS_R6000									= 0x44,	/* MIPS R4600 */
	__SMBIOS_BIOS_processor_family_MIPS_R10000								= 0x45,	/* MIPS R10000 */
	__SMBIOS_BIOS_processor_family_AMD_C_Series								= 0x46,	/* AMD® C-Series */
	__SMBIOS_BIOS_processor_family_AMD_E_Series								= 0x47,	/* AMD® E-Series */
	__SMBIOS_BIOS_processor_family_AMD_A_Series								= 0x48,	/* AMD® A-Series */
	__SMBIOS_BIOS_processor_family_AMD_G_Series								= 0x49,	/* AMD® G-Series */
	__SMBIOS_BIOS_processor_family_AMD_Z_Series								= 0x4A,	/* AMD® Z-Series */
	__SMBIOS_BIOS_processor_family_AMD_R_Series								= 0x4B,	/* AMD® R-Series */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_4300_Series				= 0x4C,	/* AMD® Opteron™ 4300_Series */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_6300_Series				= 0x4D,	/* AMD® Opteron™ 6300_Series */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_3300_Series 				= 0x4E,	/* AMD® Opteron™ 3300_Series */
	__SMBIOS_BIOS_processor_family_AMD_FirePro_Series						= 0x4F,	/* AMD® FirePro_Series */
	__SMBIOS_BIOS_processor_family_SPARC										= 0x50,	/* SPARC Family */
	__SMBIOS_BIOS_processor_family_SuperSPARC									= 0x51,	/* SuperSPARC */
	__SMBIOS_BIOS_processor_family_microSPARC_II								= 0x52,	/* microSPARC II */
	__SMBIOS_BIOS_processor_family_microSPARC_IIep							= 0x53,	/* microSPARC IIep */
	__SMBIOS_BIOS_processor_family_UltraSPARC									= 0x54,	/* UltraSPARC */
	__SMBIOS_BIOS_processor_family_UltraSPARC_II								= 0x55,	/* UltraSPARC II */
	__SMBIOS_BIOS_processor_family_UltraSPARC_Iii							= 0x56,	/* UltraSPARC Iii */
	__SMBIOS_BIOS_processor_family_UltraSPARC_III							= 0x57,	/* UltraSPARC III */
	__SMBIOS_BIOS_processor_family_UltraSPARC_IIIi							= 0x58,	/* UltraSPARC IIIi */
	__SMBIOS_BIOS_processor_family_Motorola_68040							= 0x60,	/* Motorola 68040 Family */
	__SMBIOS_BIOS_processor_family_Motorola_68xxx							= 0x61,	/* Motorola 68xxx */
	__SMBIOS_BIOS_processor_family_Motorola_68000							= 0x62,	/* Motorola 68000 */
	__SMBIOS_BIOS_processor_family_Motorola_68010							= 0x63,	/* Motorola 68010 */
	__SMBIOS_BIOS_processor_family_Motorola_68020							= 0x64,	/* Motorola 68020 */
	__SMBIOS_BIOS_processor_family_Motorola_68030							= 0x65,	/* Motorola 68030 */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_X4_Quad_Core				= 0x66,	/* AMD® Athlon X4 Quad-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_X1000_Series 				= 0x67,	/* AMD® Opteron™ X1000 Series Processor */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_X2000_Series_APU 		= 0x68,	/* AMD® Opteron™ X2000 Series APU */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_A_Series 					= 0x69,	/* AMD® Opteron™ A-Series Processor */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_X3000_Series_APU			= 0x6A,	/* AMD® Opteron™ X3000 Series APU */
	__SMBIOS_BIOS_processor_family_AMD_Zen										= 0x6B,	/* AMD® Zen™ Family */
	__SMBIOS_BIOS_processor_family_Hobbit										= 0x70,	/* Hobbit Family */
	__SMBIOS_BIOS_processor_family_Crusoe_TM5000 							= 0x78,	/* Crusoe TM5000 Family */
	__SMBIOS_BIOS_processor_family_Crusoe_TM3000 							= 0x79,	/* Crusoe TM3000 Family */
	__SMBIOS_BIOS_processor_family_Efficeon_TM8000 							= 0x7A,	/* Efficeon TM8000 Family */
	__SMBIOS_BIOS_processor_family_Weitek										= 0x80,	/* Weitek */
	__SMBIOS_BIOS_processor_family_Intel_Itanium								= 0x82,	/* Intel® Itanium processor */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_64  							= 0x83,	/* AMD® Athlon 64 Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Opteron								= 0x84,	/* AMD® Opteron™  */
	__SMBIOS_BIOS_processor_family_AMD_Sempron								= 0x85,	/* AMD® Sempron  */
	__SMBIOS_BIOS_processor_family_AMD_Turion_64_Mobile					= 0x86,	/* AMD® Turion 64 Mobile Technology */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_Dual_Core					= 0x87,	/* Dual-Core AMD® Opteron™ Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_64_X2_Dual_Core  			= 0x88,	/* AMD® Athlon 64 X2 Dual-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Turion_64_X2_Mobile				= 0x89,	/* AMD® Turion 64 X2 Mobile Technology */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_Quad_Core					= 0x8A,	/* Quad-Core AMD® Opteron™ Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_Third_Generation			= 0x8B,	/* Third-Generation AMD® Opteron™ Family */
	__SMBIOS_BIOS_processor_family_AMD_Phenom_FX_Quad_Core  				= 0x8C,	/* AMD® Phenom FX Quad-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Phenom_X4_Quad_Core  				= 0x8D,	/* AMD® Phenom X4 Quad-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Phenom_X2_Dual_Core  				= 0x8E,	/* AMD® Phenom X2 Dual-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_X2_Dual_Core  				= 0x8F,	/* AMD® Athlon X2 Dual-Core Processor Family */
	__SMBIOS_BIOS_processor_family_PA_RISC										= 0x90,	/* PA-RISC Family */
	__SMBIOS_BIOS_processor_family_PA_RISC_8500								= 0x91,	/* PA-RISC 8500 */
	__SMBIOS_BIOS_processor_family_PA_RISC_8000								= 0x92,	/* PA-RISC 8000 */
	__SMBIOS_BIOS_processor_family_PA_RISC_7300LC							= 0x93,	/* PA-RISC 7300LC */
	__SMBIOS_BIOS_processor_family_PA_RISC_7200								= 0x94,	/* PA-RISC 7200 */
	__SMBIOS_BIOS_processor_family_PA_RISC_7100LC							= 0x95,	/* PA-RISC 7100LC */
	__SMBIOS_BIOS_processor_family_PA_RISC_7100								= 0x96,	/* PA-RISC 7100 */
	__SMBIOS_BIOS_processor_family_V30											= 0xA0,	/* V30 Family */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_3200_Series 	= 0xA1,	/* Quad-Core Intel® Xeon processor 3200 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_3000_Series 	= 0xA2,	/* Dual-Core Intel® Xeon processor 3000 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_5300_Series 	= 0xA3,	/* Quad-Core Intel® Xeon processor 5300 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5100_Series 	= 0xA4,	/* Dual-Core Intel® Xeon processor 5100 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5000_Series 	= 0xA5,	/* Dual-Core Intel® Xeon processor 5000 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_LV 				= 0xA6,	/* Dual-Core Intel® Xeon processor LV */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_ULV 				= 0xA7,	/* Dual-Core Intel® Xeon processor ULV */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_7100_Series 	= 0xA8,	/* Dual-Core Intel® Xeon processor 7100 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_5400_Series 	= 0xA9,	/* Quad-Core Intel® Xeon processor 5400 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core					= 0xAA,	/* Quad-Core Intel® Xeon processor */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5200_Series 	= 0xAB,	/* Dual-Core Intel® Xeon processor 5200 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_7200_Series 	= 0xAC,	/* Dual-Core Intel® Xeon processor 7200 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_7300_Series 	= 0xAD,	/* Quad-Core Intel® Xeon processor 7300 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_7400_Series 	= 0xAE,	/* Quad-Core Intel® Xeon processor 7400 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core_7400_Series 	= 0xAF,	/* Multi-Core Intel® Xeon processor 7400 Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Pentium_III_Xeon			= 0xB0,	/* Pentium III Xeon processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_III_EIST					= 0xB1,	/* Pentium III with SpeedStep Technology (EIST) */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_4 							= 0xB2,	/* Intel® Pentium 4 Processor */
	__SMBIOS_BIOS_processor_family_Intel_Xeon									= 0xB3,	/* Intel® Xeon processor */
	__SMBIOS_BIOS_processor_family_AS400										= 0xB4,	/* AS400 Family */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_MP				 				= 0xB5,	/* Intel® Xeon processor MP */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_XP  							= 0xB6,	/* AMD® Athlon XP Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_MP  							= 0xB7,	/* AMD® Athlon MP Processor Family */
	__SMBIOS_BIOS_processor_family_Intel_Itanium_2 							= 0xB8,	/* Intel® Itanium 2 processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_Mobile 					= 0xB9,	/* Intel® Pentium M processor */
	__SMBIOS_BIOS_processor_family_Intel_Celeron_D 							= 0xBA,	/* Intel® Celeron D processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_D 							= 0xBB,	/* Intel® Pentium D processor */
	__SMBIOS_BIOS_processor_family_Intel_Pentium_XE							= 0xBC,	/* Intel® Pentium Processor Extreme Edition */
	__SMBIOS_BIOS_processor_family_Intel_Core_Solo							= 0xBD,	/* Intel® Core Solo Processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Duo							= 0xBF,	/* Intel® Core 2 Duo Processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Solo						= 0xC0,	/* Intel® Core 2 Solo processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Extreme					= 0xC1,	/* Intel® Core 2 Extreme processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Quad						= 0xC2,	/* Intel® Core 2 Quad processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Extreme_Mobile			= 0xC3,	/* Intel® Core 2 Extreme mobile processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Duo_Mobile				= 0xC4,	/* Intel® Core 2 Duo mobile processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_2_Solo_Mobile				= 0xC5,	/* Intel® Core 2 Solo mobile processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_i7								= 0xC6,	/* Intel® Core i7 processor */
	__SMBIOS_BIOS_processor_family_Intel_Celeron_Dual_Core				= 0xC7,	/* Dual-Core Intel® Celeron processor */
	__SMBIOS_BIOS_processor_family_IBM390										= 0xC8,	/* IBM390 Family */
	__SMBIOS_BIOS_processor_family_G4											= 0xC9,	/* G4 */
	__SMBIOS_BIOS_processor_family_G5											= 0xCA,	/* G5 */
	__SMBIOS_BIOS_processor_family_ESA_390_G6									= 0xCB,	/* ESA/390 G6 */
	__SMBIOS_BIOS_processor_family_z_Arch 										= 0xCC,	/* z/Architecture base */
	__SMBIOS_BIOS_processor_family_Intel_Core_i5								= 0xCD,	/* Intel® Core i5 processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_i3								= 0xCE,	/* Intel® Core i3 processor */
	__SMBIOS_BIOS_processor_family_Intel_Core_i9								= 0xCF,	/* Intel® Core i9 processor */
	__SMBIOS_BIOS_processor_family_VIA_C7_M									= 0xD2,	/* VIA C7-M  */
	__SMBIOS_BIOS_processor_family_VIA_C7_D									= 0xD3,	/* VIA C7-D  */
	__SMBIOS_BIOS_processor_family_VIA_C7										= 0xD4,	/* VIA C7  */
	__SMBIOS_BIOS_processor_family_VIA_Eden									= 0xD5,	/* VIA Eden  */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core					= 0xD6,	/* Multi-Core Intel® Xeon processor */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_3xxx_Series 	= 0xD7,	/* Dual-Core Intel® Xeon processor 3xxx Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_3xxx_Series 	= 0xD8,	/* Quad-Core Intel® Xeon processor 3xxx Series */
	__SMBIOS_BIOS_processor_family_VIA_Nano 									= 0xD9,	/* VIA Nano  */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_5xxx_Series 	= 0xDA,	/* Dual-Core Intel® Xeon processor 5xxx Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_5xxx_Series 	= 0xDB,	/* Quad-Core Intel® Xeon processor 5xxx Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Dual_Core_7xxx_Series 	= 0xDD,	/* Dual-Core Intel® Xeon processor 7xxx Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Quad_Core_7xxx_Series 	= 0xDE,	/* Quad-Core Intel® Xeon processor 7xxx Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core_7xxx_Series 	= 0xDF,	/* Multi-Core Intel® Xeon processor 7xxx Series */
	__SMBIOS_BIOS_processor_family_Intel_Xeon_Multi_Core_3400_Series 	= 0xE0,	/* Multi-Core Intel® Xeon processor 3400 Series */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_3000_Series 				= 0xE4,	/* AMD® Opteron™ 3000 Series Processor */
	__SMBIOS_BIOS_processor_family_AMD_Sempron_II							= 0xE5,	/* AMD® Sempron II Processor */
	__SMBIOS_BIOS_processor_family_AMD_Embedded_Opteron_Quad_Core  	= 0xE6,	/* Embedded AMD® Opteron™ Quad-Core Processors */
	__SMBIOS_BIOS_processor_family_AMD_Phenom_Triple_Core  				= 0xE7,	/* AMD® Phenom Triple-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Turion_Ultra_Dual_Core_Mobile	= 0xE8,	/* AMD® Turion Ultra Dual-Core Mobile Processors */
	__SMBIOS_BIOS_processor_family_AMD_Turion_Dual_Core_Mobile			= 0xE9,	/* AMD® Turion Dual-Core Mobile Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_Dual_Core 	 				= 0xEA,	/* AMD® Athlon Dual-Core Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Sempron_SI  							= 0xEB,	/* AMD® Sempron SI Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Phenom_II  							= 0xEC,	/* AMD® Phenom II Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Athlon_II  							= 0xED,	/* AMD® Athlon II Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Opteron_Six_Core					= 0xEE,	/* Six-Core AMD® Opteron™ Processor Family */
	__SMBIOS_BIOS_processor_family_AMD_Sempron_M  							= 0xEF,	/* AMD® Sempron M Processor Family */
	__SMBIOS_BIOS_processor_family_Intel_i860									= 0xFA,	/* Intel® i860 */
	__SMBIOS_BIOS_processor_family_Intel_i960					 				= 0xFB,	/* Intel® i960 */
	__SMBIOS_BIOS_processor_family_ARMv7										= 0x100,	/* ARMv7 */
	__SMBIOS_BIOS_processor_family_ARMv8										= 0x101,	/* ARMv8 */
	__SMBIOS_BIOS_processor_family_SH_3											= 0x104,	/* SH-3 */
	__SMBIOS_BIOS_processor_family_SH_4											= 0x105,	/* SH-4 */
	__SMBIOS_BIOS_processor_family_ARM											= 0x118,	/* ARM */
	__SMBIOS_BIOS_processor_family_StrongARM									= 0x119,	/* StrongARM */
	__SMBIOS_BIOS_processor_family_6x86											= 0x12C,	/* 6x86 1*/
	__SMBIOS_BIOS_processor_family_MediaGX										= 0x12D,	/* MediaGX 1*/
	__SMBIOS_BIOS_processor_family_MII											= 0x12E,	/* MII */
	__SMBIOS_BIOS_processor_family_WinChip										= 0x140,	/* WinChip */
	__SMBIOS_BIOS_processor_family_DSP											= 0x15E,	/* DSP */
	__SMBIOS_BIOS_processor_family_Video_Processor							= 0x1F4,	/* Video Processor */
	__SMBIOS_BIOS_processor_family_RISC_V_RV32								= 0x200,	/* RISC-V RV32 */
	__SMBIOS_BIOS_processor_family_RISC_V_RV64								= 0x201,	/* RISC-V RV64 */
	__SMBIOS_BIOS_processor_family_RISC_V_RV128								= 0x202,	/* RISC-V RV128 */
	__SMBIOS_BIOS_processor_nr_families,

} __subsystem_SMBIOS_processor_family_t;

typedef enum __subsystem_SMBIOS_processor_voltage {

	__SMBIOS_BIOS_processor_voltage_Invalid				= 0,
	__SMBIOS_BIOS_processor_voltage_0_5v					= 0,
	__SMBIOS_BIOS_processor_voltage_1_3_3v					= 1,
	__SMBIOS_BIOS_processor_voltage_2_2_9v					= 2,
	__SMBIOS_BIOS_processor_nr_voltages,

} __subsystem_SMBIOS_processor_voltage_t;

typedef enum __subsystem_SMBIOS_processor_upgrade {

	__SMBIOS_BIOS_processor_upgrade_Invalid				= 0,
	__SMBIOS_BIOS_processor_upgrade_Other					= 0x01,
	__SMBIOS_BIOS_processor_upgrade_Unknown				= 0x02,
	__SMBIOS_BIOS_processor_upgrade_Daughter_Board		= 0x03,	/* Daughter Board */
	__SMBIOS_BIOS_processor_upgrade_ZIF_Socket			= 0x04,	/* ZIF Socket */
	__SMBIOS_BIOS_processor_upgrade_Replace_Piggyback	= 0x05,	/* Replaceable Piggy Back */
	__SMBIOS_BIOS_processor_upgrade_None					= 0x06,	/* None */
	__SMBIOS_BIOS_processor_upgrade_LIF_Socket			= 0x07,	/* LIF Socket */
	__SMBIOS_BIOS_processor_upgrade_Slot_1					= 0x08,	/* Slot 1 */
	__SMBIOS_BIOS_processor_upgrade_Slot_2					= 0x09,	/* Slot 2 */
	__SMBIOS_BIOS_processor_upgrade_370pin_Socket		= 0x0A,	/* 370-pin socket */
	__SMBIOS_BIOS_processor_upgrade_Slot_A					= 0x0B,	/* Slot A */
	__SMBIOS_BIOS_processor_upgrade_Slot_M					= 0x0C,	/* Slot M */
	__SMBIOS_BIOS_processor_upgrade_Socket_423			= 0x0D,	/* Socket 423 */
	__SMBIOS_BIOS_processor_upgrade_Socket_A_462			= 0x0E,	/* Socket A (Socket 462) */
	__SMBIOS_BIOS_processor_upgrade_Socket_478			= 0x0F,	/* Socket 478 */
	__SMBIOS_BIOS_processor_upgrade_Socket_754			= 0x10,	/* Socket 754 */
	__SMBIOS_BIOS_processor_upgrade_Socket_940			= 0x11,	/* Socket 940 */
	__SMBIOS_BIOS_processor_upgrade_Socket_939			= 0x12,	/* Socket 939 */
	__SMBIOS_BIOS_processor_upgrade_Socket_mPGA604		= 0x13,	/* Socket mPGA604 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA771		= 0x14,	/* Socket LGA771 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA775		= 0x15,	/* Socket LGA775 */
	__SMBIOS_BIOS_processor_upgrade_Socket_S1				= 0x16,	/* Socket S1 */
	__SMBIOS_BIOS_processor_upgrade_Socket_AM2			= 0x17,	/* Socket AM2 */
	__SMBIOS_BIOS_processor_upgrade_Socket_F_1207		= 0x18,	/* Socket F (1207) */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1366		= 0x19,	/* Socket LGA1366 */
	__SMBIOS_BIOS_processor_upgrade_Socket_G34			= 0x1A,	/* Socket G34 */
	__SMBIOS_BIOS_processor_upgrade_Socket_AM3			= 0x1B,	/* Socket AM3 */
	__SMBIOS_BIOS_processor_upgrade_Socket_C32			= 0x1C,	/* Socket C32 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1156		= 0x1D,	/* Socket LGA1156 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1567		= 0x1E,	/* Socket LGA1567 */
	__SMBIOS_BIOS_processor_upgrade_Socket_PGA988A		= 0x1F,	/* Socket PGA988A */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1288		= 0x20,	/* Socket BGA1288 */
	__SMBIOS_BIOS_processor_upgrade_Socket_rPGA988B		= 0x21,	/* Socket rPGA988B */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1023		= 0x22,	/* Socket BGA1023 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1224		= 0x23,	/* Socket BGA1224 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1155		= 0x24,	/* Socket LGA1155 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1356		= 0x25,	/* Socket LGA1356 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA2011		= 0x26,	/* Socket LGA2011 */
	__SMBIOS_BIOS_processor_upgrade_Socket_FS1			= 0x27,	/* Socket FS1 */
	__SMBIOS_BIOS_processor_upgrade_Socket_FS2			= 0x28,	/* Socket FS2 */
	__SMBIOS_BIOS_processor_upgrade_Socket_FM1			= 0x29,	/* Socket FM1 */
	__SMBIOS_BIOS_processor_upgrade_Socket_FM2			= 0x2A,	/* Socket FM2 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA2011_3	= 0x2B,	/* Socket LGA2011-3 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1356_3	= 0x2C,	/* Socket LGA1356-3 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1150		= 0x2D,	/* Socket LGA1150 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1168		= 0x2E,	/* Socket BGA1168 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1234		= 0x2F,	/* Socket BGA1234 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1364		= 0x30,	/* Socket BGA1364 */
	__SMBIOS_BIOS_processor_upgrade_Socket_AM4			= 0x31,	/* Socket AM4 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA1151		= 0x32,	/* Socket LGA1151 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1356		= 0x33,	/* Socket BGA1356 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1440		= 0x34,	/* Socket BGA1440 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1515		= 0x35,	/* Socket BGA1515 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA3647_1	= 0x36,	/* Socket LGA3647-1 */
	__SMBIOS_BIOS_processor_upgrade_Socket_SP3			= 0x37,	/* Socket SP3 */
	__SMBIOS_BIOS_processor_upgrade_Socket_SP3r2			= 0x38,	/* Socket SP3r2 */
	__SMBIOS_BIOS_processor_upgrade_Socket_LGA2066		= 0x39,	/* Socket LGA2066 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1392		= 0x3A,	/* Socket BGA1392 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1510		= 0x3B,	/* Socket BGA1510 */
	__SMBIOS_BIOS_processor_upgrade_Socket_BGA1528		= 0x3C,	/* Socket BGA1528 */
	__SMBIOS_BIOS_processor_nr_upgrade_types,

} __subsystem_SMBIOS_processor_upgrade_t;

typedef enum __subsystem_SMBIOS_processor_characteristics {

	__SMBIOS_processor_characteristic_Invalid							= 0,
	__SMBIOS_processor_characteristic_Unknown							= (1U << 1),
	__SMBIOS_processor_characteristic_64bit_Capable					= (1U << 2),
	__SMBIOS_processor_characteristic_Multicore						= (1U << 3),
	__SMBIOS_processor_characteristic_Hardware_Thread				= (1U << 4),
	__SMBIOS_processor_characteristic_Execute_Protection			= (1U << 5),
	__SMBIOS_processor_characteristic_Enhanced_Virtualization	= (1U << 6),
	__SMBIOS_processor_characteristic_Power_Perf_Control			= (1U << 7),
	__SMBIOS_processor_characteristic_128bit_Capable				= (1U << 8),

} __subsystem_SMBIOS_processor_characteristics_t;

/*
 * Cache Information (Type 7) - DTMF Reference Specification DSP0134 section §7.8 (page 64)
 * ------------------------------------------------------------------------------------------------------
 * the information in this structure defines the attributes of CPU cache device in the
 * system. One structure is specified for each such device, whether the device is internal to or external to
 * the CPU module. Cache modules can be associated with a processor structure in one or two ways
 * depending on the SMBIOS version.
 */
typedef struct __subsystem_SMBIOS_Structure_Cache_Information {

	/* [00h] Type: Cache Information indicator (value is 7) */
	/* [01h] Length: 15 bytes for v2.0, 19 bytes for v2.1 and 27 bytes for v3.1 */
	/* [02h] Handle*/
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		socket_designation_index;		/* [04h] v2.0+ String number for Reference designation */
	uint8_t		cache_configuration		[2];	/* [05h] v2.0+ Cache configuration flags */
	uint8_t		maximum_cache_size		[2];	/* [07h] v2.0+ Maximum size that can be installed */
	uint8_t		installed_cache_size		[2];	/* [09h] v2.0+ Same format as Max Cache Size field */

	uint8_t		supported_SRAM_type		[2];	/* [0Bh] v2.0+ Supported cache types - See `__subsystem_SMBIOS_cache_SRAM_type_t' below */
	uint8_t		current_SRAM_type			[2];	/* [0Dh] v2.0+ Current cache type - See `__subsystem_SMBIOS_cache_SRAM_type_t' below */

	uint8_t		cache_speed;						/* [0Fh] v2.1+ Cache module speed, in nanoseconds */
	uint8_t		error_correction_type;			/* [10h] v2.1+ Error-correction scheme
																		- See `__subsystem_SMBIOS_error_correction_type' below */
	uint8_t		system_cache_type;				/* [11h] v2.1+ Type of cache - See `__subsystem_SMBIOS_system_cache_type_t' below */
	uint8_t		associativity;						/* [12h] v2.1+ The associativity of the cache */

	uint8_t		maximum_cache_size_2		[4];	/* [13h] v3.1+ Maximum size that can be installed for cache sizes greater than 2047 MB */
	uint8_t		installed_cache_size_2	[4];	/* [17h] v3.1+ Same format as Maximum Cache Size 2 field */

} __subsystem_SMBIOS_Structure_Cache_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, header.type,					0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, header.length,				0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, header.handle,				0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, socket_designation_index,	0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, cache_configuration,		0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, maximum_cache_size,			0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, installed_cache_size,		0x09);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, supported_SRAM_type,		0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, current_SRAM_type,			0x0D);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, cache_speed,					0x0F);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, error_correction_type,		0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, system_cache_type,			0x11);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, associativity,				0x12);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, maximum_cache_size_2,		0x13);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Cache_Information_t, installed_cache_size_2,	0x17);

typedef enum __subsystem_SMBIOS_cache_configuration {

	__SMBIOS_cache_config_L1						= 0x0000,
	__SMBIOS_cache_config_L2						= 0x0001,
	__SMBIOS_cache_config_L3						= 0x0002,
	__SMBIOS_cache_config_L4						= 0x0003,
	__SMBIOS_cache_config_L5						= 0x0004,
	__SMBIOS_cache_config_L6						= 0x0005,
	__SMBIOS_cache_config_L7						= 0x0006,
	__SMBIOS_cache_config_L8						= 0x0007,
	__SMBIOS_cache_config_Socketed				= 0x0008,
	__SMBIOS_cache_config_Location_External	= 0x0020,
	__SMBIOS_cache_config_Reserved				= 0x0040,
	__SMBIOS_cache_config_Unknown					= 0x0060,
	__SMBIOS_cache_config_Enabled					= 0x0080,
	__SMBIOS_cache_config_Writeback				= 0x0100,
	__SMBIOS_cache_config_Varies					= 0x0200,
	__SMBIOS_cache_config_Oper_Unknown			= 0x0300,

} __subsystem_SMBIOS_cache_configuration_t;

typedef enum __subsystem_SMBIOS_cache_SRAM_type {

	__SMBIOS_cache_type_Invalid			= 0,
	__SMBIOS_cache_type_Other				= (1U << 0),
	__SMBIOS_cache_type_Unknown			= (1U << 1),
	__SMBIOS_cache_type_Nonburst			= (1U << 2),
	__SMBIOS_cache_type_Burst				= (1U << 3),
	__SMBIOS_cache_type_Pipeline_Burst	= (1U << 4),
	__SMBIOS_cache_type_Synchornous		= (1U << 5),
	__SMBIOS_cache_type_Asynchronous		= (1U << 6),
	__SMBIOS_cache_nr_types					= 7,

} __subsystem_SMBIOS_cache_SRAM_type_t;

typedef enum __subsystem_SMBIOS_error_correction_type {

	__SMBIOS_error_correction_type_Invalid			= 0,
	__SMBIOS_error_correction_type_Other			= 0x1,
	__SMBIOS_error_correction_type_Unknown			= 0x2,
	__SMBIOS_error_correction_type_None				= 0x3,
	__SMBIOS_error_correction_type_Parity			= 0x4,
	__SMBIOS_error_correction_type_Singlebit_ECC	= 0x5,
	__SMBIOS_error_correction_type_Multibit_ECC	= 0x6,
	__SMBIOS_error_correction_nr_types				= 6,

} __subsystem_SMBIOS_error_correction_type_t;

typedef enum __subsystem_SMBIOS_system_cache_type {

	__SMBIOS_system_cache_type_Invalid			= 0,
	__SMBIOS_system_cache_type_Other				= 0x1,
	__SMBIOS_system_cache_type_Unknown			= 0x2,
	__SMBIOS_system_cache_type_Instruction		= 0x3,	/* Instruction Cache */
	__SMBIOS_system_cache_type_Data				= 0x4,	/* Data Cache */
	__SMBIOS_system_cache_type_Unified			= 0x5,	/* Shared Cache */
	__SMBIOS_system_cache_nr_types				= 5,

} __subsystem_SMBIOS_system_cache_type_t;

typedef enum __subsystem_SMBIOS_cache_associativity {

	__SMBIOS_cache_associativity_Invalid					= 0,
	__SMBIOS_cache_associativity_Other						= 0x1,
	__SMBIOS_cache_associativity_Unknown					= 0x2,
	__SMBIOS_cache_associativity_Direct_Mapped			= 0x3,	/* Direct Mapped */
	__SMBIOS_cache_associativity_2way_Set_Associative 	= 0x4,	/* 2-way set-associative */
	__SMBIOS_cache_associativity_4way_Set_Associaitive	= 0x5,	/* 4-way set-associative */
	__SMBIOS_cache_associativity_Fully_Associaitive		= 0x6,	/* Fully associative */
	__SMBIOS_cache_associativity_8way_Associaitive		= 0x7,	/* 8-way set-associative */
	__SMBIOS_cache_associativity_16way_Associaitive		= 0x8,	/* 16-way set-associative */
	__SMBIOS_cache_associativity_12way_Associaitive		= 0x9,	/* 12-way set-associative */
	__SMBIOS_cache_associativity_24way_Associaitive		= 0xA,	/* 24-way set-associative */
	__SMBIOS_cache_associativity_32way_Associaitive		= 0xB,	/* 32-way set-associative */
	__SMBIOS_cache_associativity_48way_Associaitive		= 0xC,	/* 48-way set-associative */
	__SMBIOS_cache_associativity_64way_Associaitive		= 0xD,	/* 64-way set-associative */
	__SMBIOS_cache_associativity_20way_Associaitive		= 0xE,	/* 20-way set-associative */
	__SMBIOS_cache_associativity_nr_types,

} __subsystem_SMBIOS_cache_associativity_t;

/*
 * Port Connector Information (Type 8) - DTMF Reference Specification DSP0134 section §7.9 (page 68)
 * ------------------------------------------------------------------------------------------------------
 * The information in this structure defines the attributes of a system port connector (for example,
 * parallel, serial, keyboard, or mouse ports). The port's type and connector information are provided.
 */
typedef struct __subsystem_SMBIOS_Structure_Port_Connector_Information {

	/* [00h] Type: Port Connector Information indicator (value is 8) */
	/* [01h] Length: 9 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		internal_reference_designator;	/* [04h] String number of the Internal Reference Designator string */
	uint8_t		internal_connector_type;			/* [05h] Internal connector type - See `__subsystem_SMBIOS_port_type_t below' */
	uint8_t		external_reference_designator;	/* [06h] String number of the External Reference Designator string */
	uint8_t		external_connector_type;			/* [07h] External connector type - See `__subsystem_SMBIOS_port_type_t below' */
	uint8_t		port_type;								/* [08h] The function of the port - See `__subsystem_SMBIOS_port_function_t' */

} __subsystem_SMBIOS_Structure_Port_Connector_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, internal_reference_designator,	0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, internal_connector_type,			0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, external_reference_designator,	0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, external_connector_type,			0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Port_Connector_Information_t, port_type,								0x08);

typedef enum __subsystem_SMBIOS_port_type {

	__SMBIOS_port_type_None										= 0,
	__SMBIOS_port_type_Other									= 0xFF,	/* Use Reference Designator Strings to supply information */
	__SMBIOS_port_type_Centronics								= 0x01,	/* Centronics */
	__SMBIOS_port_type_Mini_Centronics						= 0x02,	/* Mini Centronics */
	__SMBIOS_port_type_Proprietary							= 0x03,	/* Prioprietary port */
	__SMBIOS_port_type_DB_25_pin_male						= 0x04,	/* DB 25pin Male */
	__SMBIOS_port_type_DB_25_pin_female						= 0x05,	/* DB 25pin Female */
	__SMBIOS_port_type_DB_15_pin_male						= 0x06,	/* DB 15pin Male */
	__SMBIOS_port_type_DB_15_pin_female						= 0x07,	/* DB 15pin Female */
	__SMBIOS_port_type_DB_9_pin_male							= 0x08,	/* DB 9pin Male */
	__SMBIOS_port_type_DB_9_pin_female						= 0x09,	/* DB 9pin Female */
	__SMBIOS_port_type_RJ_11									= 0x0A,	/* RJ-11 */
	__SMBIOS_port_type_RJ_45									= 0x0B,	/* RJ-45 */
	__SMBIOS_port_type_50_pin_MiniSCSI						= 0x0C,	/* Mini Small Computer System Interface (SCSI) */
	__SMBIOS_port_type_Mini_DIN								= 0x0D,	/* Mini Deutsche Indusry Norm (DIN) */
	__SMBIOS_port_type_Micro_DIN								= 0x0E,	/* Micro Deutsche Indusry Norm (DIN) */
	__SMBIOS_port_type_PS2										= 0x0F,	/* IBM PC PS/2 */
	__SMBIOS_port_type_Infrared								= 0x10,	/* Infrared */
	__SMBIOS_port_type_HP_HIL									= 0x11,
	__SMBIOS_port_type_USB										= 0x12,	/* Universal Serial Bus (USB) */
	__SMBIOS_port_type_SSA_SCSI								= 0x13,
	__SMBIOS_port_type_Circular_DIN_8_male					= 0x14,	/* Circular Deutsche Indusry Norm (DIN) 8 Male */
	__SMBIOS_port_type_Circular_DIN_8_female				= 0x15,	/* Circular Deutsche Indusry Norm (DIN) 8 Female */
	__SMBIOS_port_type_Onboard_IDE							= 0x16,	/* Onboard Integrated Device Electronics (IDE) */
	__SMBIOS_port_type_Onboard_Floppy						= 0x17,	/* Onboard Floppy */
	__SMBIOS_port_type_9_pin_Dual_Inline_pin_10_cut		= 0x18,
	__SMBIOS_port_type_25_pin_Dual_Inline_pin_26_cut	= 0x19,
	__SMBIOS_port_type_50_pin_Dual_Inline					= 0x1A,
	__SMBIOS_port_type_68_pin_Dual_Inline					= 0x1B,
	__SMBIOS_port_type_Onboard_Sound_Input_CDROM			= 0x1C,
	__SMBIOS_port_type_Mini_Centronics_Type_14			= 0x1D,	/* Mini Centronics Type 14 */
	__SMBIOS_port_type_Mini_Centronics_Type_26			= 0x1E,	/* Mini Centronics Type 26 */
	__SMBIOS_port_type_Mini_Jack_headphones				= 0x1F,	/* Mini Jack for Headphones */
	__SMBIOS_port_type_BNC										= 0x20,	/* Bayonet Nut Connector (BNC) */
	__SMBIOS_port_type_1394										= 0x21,	/* FireWire-1394 */
	__SMBIOS_port_type_SAS_SATA_Plug_Receptacle			= 0x22,	/* Serial-Attached-SCSI and Serial ATA */
	__SMBIOS_port_type_USB_Type_C_Receptacle				= 0x23,	/* Universal Serial Bus (USB) Type C Receptacle */
	__SMBIOS_port_type_PC_98									= 0xA0,
	__SMBIOS_port_type_PC_98Hireso							= 0xA1,
	__SMBIOS_port_type_PC_H98									= 0xA2,
	__SMBIOS_port_type_PC_98Note								= 0xA3,
	__SMBIOS_port_type_PC_98Full								= 0xA4,
	__SMBIOS_port_nr_types,

} __subsystem_SMBIOS_port_type_t;

typedef enum __subsystem_SMBIOS_port_function {

	__SMBIOS_port_function_None							= 0,
	__SMBIOS_port_function_Other							= 0xFF,
	__SMBIOS_port_function_Parallel_Port_XT_AT		= 0x01,	/* Parallel Port XT/AT Compatible */
	__SMBIOS_port_function_Parallel_Port_PS_2			= 0x02,	/* Parallel Port PS/2 Compatible */
	__SMBIOS_port_function_Parallel_Port_ECP			= 0x03,	/* Parallel Port Enhanced Capability Port (ECP) */
	__SMBIOS_port_function_Parallel_Port_EPP			= 0x04,	/* Parallel Port Enhanced Parallel Port (EPP) */
	__SMBIOS_port_function_Parallel_Port_ECP_EPP		= 0x05,	/* Parallel Port ECP/EPP */
	__SMBIOS_port_function_Serial_Port_XT_AT			= 0x06,	/* Serial Port XT/AT Compatible */
	__SMBIOS_port_function_Serial_Port_16450			= 0x07,	/* Serial Port 16450-UART Compatible */
	__SMBIOS_port_function_Serial_Port_16550			= 0x08,	/* Serial Port 16550-UART Compatible */
	__SMBIOS_port_function_Serial_Port_16550A			= 0x09,	/* Serial Port 16550A-UART Compatible */
	__SMBIOS_port_function_SCSI_Port						= 0x0A,	/* Small Computer System Interface (SCSI) Port */
	__SMBIOS_port_function_MIDI_Port						= 0x0B,	/* Musical Instrument Digital Interface (MIDI) Port */
	__SMBIOS_port_function_Joystick_Port				= 0x0C,	/* Joystick Port */
	__SMBIOS_port_function_Keyboard_Port				= 0x0D,	/* Keyboard Port */
	__SMBIOS_port_function_Mouse_Port					= 0x0E,	/* Mouse */
	__SMBIOS_port_function_SSA_SCSI						= 0x0F,	/* SSA SCSI */
	__SMBIOS_port_function_USB								= 0x10,	/* Universal Serial Bus (USB) */
	__SMBIOS_port_function_FireWire						= 0x11,	/* FireWire IEEE P1394 */
	__SMBIOS_port_function_PCMCIA_Type_I				= 0x12,	/* PCMCIA Type I */
	__SMBIOS_port_function_PCMCIA_Type_II				= 0x13,	/* PCMCIA Type II */
	__SMBIOS_port_function_PCMCIA_Type_III				= 0x14,	/* PCMCIA Type III */
	__SMBIOS_port_function_Cardbus						= 0x15,	/* Cardbus */
	__SMBIOS_port_function_Access_Bus_Port				= 0x16,	/* Access Bus Port */
	__SMBIOS_port_function_SCSI_II						= 0x17,	/* SCSI II */
	__SMBIOS_port_function_SCSI_Wide						= 0x18,	/* SCSI Wide */
	__SMBIOS_port_function_PC_98							= 0x19,
	__SMBIOS_port_function_PC_98_Hireso					= 0x1A,
	__SMBIOS_port_function_PC_H98							= 0x1B,
	__SMBIOS_port_function_Video_Port					= 0x1C,	/* Video port */
	__SMBIOS_port_function_Audio_Port					= 0x1D,	/* Audio port */
	__SMBIOS_port_function_Modem_Port					= 0x1E,	/* Modem port */
	__SMBIOS_port_function_Network_Port					= 0x1F,	/* Network port */
	__SMBIOS_port_function_SATA							= 0x20,	/* Serial ATA */
	__SMBIOS_port_function_SAS								= 0x21,	/* Serial-Attached SCSI */
	__SMBIOS_port_function_MFDP							= 0x22,	/* Multi-Function Display Port (MFDP) */
	__SMBIOS_port_function_Thunderbolt					= 0x23,	/* Thunderbold */
	__SMBIOS_port_function_8251							= 0xA0,	/* 8251 Compatible */
	__SMBIOS_port_function_8251_FIFO						= 0xA1,	/* 8251 FIFO Compatible */
	__SMBIOS_port_nr_functions,

} __subsystem_SMBIOS_port_function_t;

/*
 * System Slot Information (Type 9) - DTMF Reference Specification DSP0134 section §7.10 (page 71)
 * ------------------------------------------------------------------------------------------------------
 * the information in this structure defines the attributes of a system slot. One structure is provided
 * for each slot in the system.
 */
typedef struct __subsystem_SMBIOS_Structure_System_Slot_Information {

	/* [00h] Type: System Slot Information indicator (value is 9) */
	/* [01h] Length: 12 bytes - for v2.0, 13 bytes - for v2.1-2.5, 17 bytes - for v2.6-3.1.1, 17+ bytes - for v3.2 and later */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t		slot_designation;				/* [04h] v2.0+ String number of reference designation string */
	uint8_t		slot_type;						/* [05h] v2.0+ Slot type - See `__subsystem_SMBIOS_system_slot_type_t' below */
	uint8_t		slot_databus_width;			/* [06h] v2.0+ Slot data bus width - See `__subsystem_SMBIOS_system_slot_datawidth' */
	uint8_t		current_usage;					/* [07h] v2.0+ Current usage - See `__subsystem_SMBIOS_system_slot_current_usage' */
	uint8_t		slot_length;					/* [08h] v2.0+ Slot length - See `__subsystem_SMBIOS_system_slot_length' below */
	uint8_t		slot_id[2];						/* [09h] v2.0+ Slot ID */
	uint8_t		slot_characteristcs_1;		/* [0Bh] v2.0+ Characteristics - See `__subsystem_SMBIOS_system_slot_characteristcs_1' */
	uint8_t		slot_characteristcs_2;		/* [0Ch] v2.1+ Characteristics - See `__subsystem_SMBIOS_system_slot_characteristcs_2' */
	uint8_t		segment_group_number[2];	/* [0Dh] v2.6+ Segment group number */
	uint8_t		bus_number;						/* [0Fh] v2.6+ Bus number */
	uint8_t		device_function_number;		/* [10h] v2.6+ Device function number */
	uint8_t		databus_width;					/* [11h] v3.2+ Data bus width: Bits 7:3 - device number, Bits 2:0 - Function number. */
	uint8_t		peer_sbdf_width_grouping_count;	/* [12h] v3.2+ Number of peer Segment/Bus/Device/Function/Width groups that follow */

} __subsystem_SMBIOS_Structure_System_Slot_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_designation,					0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_type,								0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_databus_width,					0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, current_usage,						0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_length,							0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_id,								0x09);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_characteristcs_1,				0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, slot_characteristcs_2,				0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, segment_group_number,				0x0D);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, bus_number,							0x0F);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, device_function_number,			0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, databus_width,						0x11);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Slot_Information_t, peer_sbdf_width_grouping_count,	0x12);

typedef enum __subsystem_SMBIOS_system_slot_type {

	__SMBIOS_system_slot_type_Invalid							= 0,
	__SMBIOS_system_slot_type_Other								= 0x1,
	__SMBIOS_system_slot_type_Unknown							= 0x2,
	__SMBIOS_system_slot_ISA										= 0x03,
	__SMBIOS_system_slot_MCA										= 0x04,
	__SMBIOS_system_slot_EISA										= 0x05,
	__SMBIOS_system_slot_PCI										= 0x06,
	__SMBIOS_system_slot_PC_Card_PCMCIA							= 0x07,
	__SMBIOS_system_slot_VL_VESA									= 0x08,
	__SMBIOS_system_slot_Proprietary								= 0x09,
	__SMBIOS_system_slot_Processor_Card_Slot					= 0x0A,
	__SMBIOS_system_slot_Proprietary_Memory_Card_Slot		= 0x0B,
	__SMBIOS_system_slot_I_O_Riser_Card_Slot					= 0x0C,
	__SMBIOS_system_slot_NuBus										= 0x0D,
	__SMBIOS_system_slot_PCI_66MHz_Capable						= 0x0E,
	__SMBIOS_system_slot_AGP										= 0x0F,
	__SMBIOS_system_slot_AGP_2X									= 0x10,
	__SMBIOS_system_slot_AGP_4X									= 0x11,
	__SMBIOS_system_slot_PCI_X										= 0x12,
	__SMBIOS_system_slot_AGP_8X									= 0x13,
	__SMBIOS_system_slot_M_2_Socket_1_DP						= 0x14,
	__SMBIOS_system_slot_M_2_Socket_1_SD						= 0x15,
	__SMBIOS_system_slot_M_2_Socket_2							= 0x16,
	__SMBIOS_system_slot_M_2_Socket_3							= 0x17,
	__SMBIOS_system_slot_MXM_Type_I								= 0x18,
	__SMBIOS_system_slot_MXM_Type_II								= 0x19,
	__SMBIOS_system_slot_MXM_Type_III_SC						= 0x1A,
	__SMBIOS_system_slot_MXM_Type_III_HE						= 0x1B,
	__SMBIOS_system_slot_MXM_Type_IV								= 0x1C,
	__SMBIOS_system_slot_MXM_3_0_Type_A							= 0x1D,
	__SMBIOS_system_slot_MXM_3_0_Type_B							= 0x1E,
	__SMBIOS_system_slot_PCI_Express_Gen_2_SFF_8639			= 0x1F,
	__SMBIOS_system_slot_PCI_Express_Gen_3_SFF_8639			= 0x20,
	__SMBIOS_system_slot_PCI_Express_Mini_52_pin_with		= 0x21,
	__SMBIOS_system_slot_PCI_Express_Mini_52_pin_without	= 0x22,
	__SMBIOS_system_slot_PCI_Express_Mini_76_pin				= 0x23,
	__SMBIOS_system_slot_CXL_Flexbus_1_0						= 0x30,
	__SMBIOS_system_slot_PC_98_C20								= 0xA0,
	__SMBIOS_system_slot_PC_98_C24								= 0xA1,
	__SMBIOS_system_slot_PC_98_E									= 0xA2,
	__SMBIOS_system_slot_PC_98_Local_Bus						= 0xA3,
	__SMBIOS_system_slot_PC_98_Card								= 0xA4,
	__SMBIOS_system_slot_PCI_Express								= 0xA5,
	__SMBIOS_system_slot_PCI_Express_x1							= 0xA6,
	__SMBIOS_system_slot_PCI_Express_x2							= 0xA7,
	__SMBIOS_system_slot_PCI_Express_x4							= 0xA8,
	__SMBIOS_system_slot_PCI_Express_x8							= 0xA9,
	__SMBIOS_system_slot_PCI_Express_x16						= 0xAA,
	__SMBIOS_system_slot_PCI_Express_Gen_2						= 0xAB,
	__SMBIOS_system_slot_PCI_Express_Gen_2_x1					= 0xAC,
	__SMBIOS_system_slot_PCI_Express_Gen_2_x2					= 0xAD,
	__SMBIOS_system_slot_PCI_Express_Gen_2_x4					= 0xAE,
	__SMBIOS_system_slot_PCI_Express_Gen_2_x8					= 0xAF,
	__SMBIOS_system_slot_PCI_Express_Gen_2_x16				= 0xB0,
	__SMBIOS_system_slot_PCI_Express_Gen_3						= 0xB1,
	__SMBIOS_system_slot_PCI_Express_Gen_3_x1					= 0xB2,
	__SMBIOS_system_slot_PCI_Express_Gen_3_x2					= 0xB3,
	__SMBIOS_system_slot_PCI_Express_Gen_3_x4					= 0xB4,
	__SMBIOS_system_slot_PCI_Express_Gen_3_x8					= 0xB5,
	__SMBIOS_system_slot_PCI_Express_Gen_3_x16				= 0xB6,
	__SMBIOS_system_slot_PCI_Express_Gen_4						= 0xB8,
	__SMBIOS_system_slot_PCI_Express_Gen_4_x1					= 0xB9,
	__SMBIOS_system_slot_PCI_Express_Gen_4_x2					= 0xBA,
	__SMBIOS_system_slot_PCI_Express_Gen_4_x4					= 0xBB,
	__SMBIOS_system_slot_PCI_Express_Gen_4_x8					= 0xBC,
	__SMBIOS_system_slot_PCI_Express_Gen_4_x16				= 0xBD,
	__SMBIOS_slot_nr_types,

} __subsystem_SMBIOS_system_slot_type_t;

typedef enum __subsystem_SMBIOS_system_slot_datawidth {

	__SMBIOS_system_slot_datawidth_Invalid			= 0,
	__SMBIOS_system_slot_datawidth_Other			= 0x1,
	__SMBIOS_system_slot_datawidth_Unknown			= 0x2,
	__SMBIOS_system_slot_datawidth_8bit				= 0x3,
	__SMBIOS_system_slot_datawidth_16bit			= 0x4,
	__SMBIOS_system_slot_datawidth_32bit			= 0x5,
	__SMBIOS_system_slot_datawidth_64bit			= 0x6,
	__SMBIOS_system_slot_datawidth_128bit			= 0x7,
	__SMBIOS_system_slot_datawidth_x1				= 0x8,
	__SMBIOS_system_slot_datawidth_x2				= 0x9,
	__SMBIOS_system_slot_datawidth_x4				= 0xA,
	__SMBIOS_system_slot_datawidth_x8				= 0xB,
	__SMBIOS_system_slot_datawidth_x12				= 0xC,
	__SMBIOS_system_slot_datawidth_x16				= 0xD,
	__SMBIOS_system_slot_datawidth_x32				= 0xE,
	__SMBIOS_system_slot_nr_datawidth,

} __subsystem_SMBIOS_system_slot_datawidth_t;

typedef enum __subsystem_SMBIOS_system_slot_current_usage {

	__SMBIOS_system_slot_current_usage_Invalid		= 0,
	__SMBIOS_system_slot_current_usage_Other			= 0x1,
	__SMBIOS_system_slot_current_usage_Unknown		= 0x2,
	__SMBIOS_system_slot_current_usage_Available		= 0x3,
	__SMBIOS_system_slot_current_usage_Inuse			= 0x4,
	__SMBIOS_system_slot_current_usage_Unavailable	= 0x5,
	__SMBIOS_system_slot_current_nr_usages,

} __subsystem_SMBIOS_system_slot_current_usage_t;

typedef enum __subsystem_SMBIOS_system_slot_length {

	__SMBIOS_system_slot_length_Invalid						= 0,
	__SMBIOS_system_slot_length_Other						= 0x1,
	__SMBIOS_system_slot_length_Unknown						= 0x2,
	__SMBIOS_system_slot_length_Short						= 0x3,
	__SMBIOS_system_slot_length_Long							= 0x4,
	__SMBIOS_system_slot_length_2_5_Inch_Form_Factor	= 0x5,
	__SMBIOS_system_slot_length_3_5_Inch_Form_Factor	= 0x6,
	__SMBIOS_system_slot_nr_lengths,

} __subsystem_SMBIOS_system_slot_length_t;

typedef enum __subsystem_SMBIOS_system_slot_characteristcs_1 {

	__SMBIOS_system_slot_characteristcs_1_Invalid				= 0,
	__SMBIOS_system_slot_characteristcs_1_Unknown				= (1U << 0),
	__SMBIOS_system_slot_characteristcs_1_5_0_Volts				= (1U << 1),
	__SMBIOS_system_slot_characteristcs_1_3_3_Volts				= (1U << 2),
	__SMBIOS_system_slot_characteristcs_1_Shared					= (1U << 3),
	__SMBIOS_system_slot_characteristcs_1_PC_Card_16			= (1U << 4),
	__SMBIOS_system_slot_characteristcs_1_Card_Bus				= (1U << 5),
	__SMBIOS_system_slot_characteristcs_1_Zoom_Video			= (1U << 6),
	__SMBIOS_system_slot_characteristcs_1_Modem_Ring_Resume	= (1U << 7),
	__SMBIOS_system_slot_nr_characteristcs_1,

} __subsystem_SMBIOS_system_slot_characteristcs_1_t;

typedef enum __subsystem_SMBIOS_system_slot_characteristcs_2 {

	__SMBIOS_system_slot_characteristcs_2_Invalid		= 0,
	__SMBIOS_system_slot_characteristcs_2_PME				= (1U << 0),
	__SMBIOS_system_slot_characteristcs_2_Hot_Plug		= (1U << 1),
	__SMBIOS_system_slot_characteristcs_2_SMBus			= (1U << 2),
	__SMBIOS_system_slot_characteristcs_2_Bifurcation	= (1U << 3),
	__SMBIOS_system_slot_nr_characteristcs_2,

} __subsystem_SMBIOS_system_slot_characteristcs_2_t;

/*
 * OEM Strings Information (Type 11) - DTMF Reference Specification DSP0134 section §7.12 (page 78)
 * -------------------------------------------------------------------------------------------------------
 * This structure contains free-form strings defined by the OEM such as part numbers for system reference
 * documents, contact information for the manufacturer, etc.
 */
typedef struct __subsystem_SMBIOS_Structure_OEM_Strings_Information {

	/* [00h] Type: OEM Strings indicator (value is 11) */
	/* [01h] Length: 5 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t count;			/* [04h] Number of strings */
	uint8_t strings[];	/* [05h] */

} __subsystem_SMBIOS_Structure_OEM_Strings_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_OEM_Strings_Information_t, header.type,		0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_OEM_Strings_Information_t, header.length,	0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_OEM_Strings_Information_t, header.handle,	0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_OEM_Strings_Information_t, count,				0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_OEM_Strings_Information_t, strings,			0x05);

/*
 * System Configuration Options Information (Type 12) - DTMF Reference Specification DSP0134 section §7.14 (page 79)
 * -----------------------------------------------------------------------------------------------------------------
 * This structure (shown in Table 56) contains information required to configure the baseboard's Jumpers and Switches.
 */
typedef struct __subsystem_SMBIOS_Structure_System_Configuration_Options {

	/* [00h] Type: System Configuration Options indicator (value is 12) */
	/* [01h] Length: 5 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t count;			/* [04h] Number of strings */
	uint8_t strings[];	/* [05h] */

} __subsystem_SMBIOS_Structure_System_Configuration_Options_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Configuration_Options_t, header.type,	0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Configuration_Options_t, header.length,	0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Configuration_Options_t, header.handle,	0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Configuration_Options_t, count,			0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Configuration_Options_t, strings,			0x05);

/*
 * System Event Log (Type 15) - DTMF Reference Specification DSP0134 section §7.16 (page 82)
 * -----------------------------------------------------------------------------------------------------------------
 * The presence of this structure within the SMBIOS data returned for a system indicates that the system
 * supports an event log. An event log is a fixed-length area within a non-volatile storage element, starting
 * with a fixed-length (and vendor-specific) header record, followed by one or more variable-length log records.
 * An application can implement event-log change notification by periodically reading the System Event Log
 * structure (by its assigned handle) and looking for a change in the Log Change Token. This token uniquely
 * identifies the last time the event log was updated. When it sees the token changed, the application can
 * retrieve the entire event log and determine the changes since the last time it read the event log.
 */
typedef struct __subsystem_SMBIOS_Structure_System_Event_Log {

	/* [00h] Type: System Event Log indicator (value is 15) */
	/* [01h] Length: 20 bytes for v2.0, for v2.1+ - 23 bytes + ([value @ offset 15h below] * [value @ offset 16h below]) */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint16_t log_area_length;				/* [04h] v2.0+ Length, in bytes, of the overall event log area */
	uint16_t log_header_start_offset;	/* [06h] v2.0+ Defines the starting offset (or index) within the nonvolatile
																storage of the event-log's header. */
	uint16_t log_data_start_offset;		/* [08h] v2.0+ Defines the starting offset (or index) within the
																nonvolatile storage of the event-log's first data byte. */
	uint8_t	access_method;					/* [0Ah] v2.0+ Defines the Location and Method used by higher-level software
																to access the log area - See `__subsystem_SMBIOS_sys_evlog_access_method' below. */
	uint8_t	log_status;						/* [0Bh] v2.0+ Current status of the system event-log */
	uint32_t	log_change_token;				/* [0Ch] v2.0+ Unique token that is reassigned every time the event log changes */
	uint32_t	access_method_address;		/* [10h] v2.0+ Address associated with the access method */
	uint8_t	log_header_format;			/* [14h] v2.1+ Format of the log header area */
	uint8_t	number_log_desc_types;		/* [15h] v2.1+ Number of supported event log type descriptors that follow */
	uint8_t	log_desc_length;				/* [16h] v2.1+ The length in bytes of each type entry */

} __subsystem_SMBIOS_Structure_System_Event_Log_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, header.type,					0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, header.length,					0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, header.handle,					0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_area_length,				0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_header_start_offset,	0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_data_start_offset,		0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, access_method,					0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_status,						0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_change_token,				0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, access_method_address,		0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_header_format,			0x14);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, number_log_desc_types,		0x15);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Event_Log_t, log_desc_length,				0x16);

typedef enum __subsystem_SMBIOS_sys_evtlog_access_method {

	__SMBIOS_sys_evtlog_access_8bit_Single_Indexed_IO	= 0,		/* 1x 8-bit index port, 1x 8-bit data port */
	__SMBIOS_sys_evtlog_access_8bit_Dual_Indexed_IO		= 0x1,	/* 2x 8-bit index port, 1x 8-bit data port */
	__SMBIOS_sys_evtlog_access_16bit_Indexed_IO			= 0x2,	/* 1x 16-bit index port, 1x 8-bit data port */
	__SMBIOS_sys_evtlog_access_32bit_Physical_MMIO		= 0x3,	/* Memory-mapped I/O 32-bit physical address */
	__SMBIOS_sys_evtlog_access_GPNV_Handle					= 0x4,	/* General-Purpose NonVolatile (GPNV) */
	__SMBIOS_sys_evtlog_nr_access_methods,

} __subsystem_SMBIOS_sys_evtlog_access_method_t;

typedef enum __subsystem_SMBIOS_system_event_log_type {

	__SMBIOS_system_event_log_Invalid									= 0x00,
	__SMBIOS_system_event_log_Single_bit_ECC_Memory_Error			= 0x01,	/* Single-bit ECC memory error */
	__SMBIOS_system_event_log_Multi_bit_ECC_Memory_Error			= 0x02,	/* Multi-bit ECC memory error */
	__SMBIOS_system_event_log_Parity_Memory_Error					= 0x03,	/* Parity memory error */
	__SMBIOS_system_event_log_Bus_Time_out								= 0x04,	/* Bus time-out */
	__SMBIOS_system_event_log_I_O_Channel_Check						= 0x05,	/* I/O Channel Check */
	__SMBIOS_system_event_log_Software_NMI								= 0x06,	/* Software NMI */
	__SMBIOS_system_event_log_POST_Memory_Resize						= 0x07,	/* Power-On Self Test (POST) Memory Resize */
	__SMBIOS_system_event_log_POST_Error								= 0x08,	/* POST Error */
	__SMBIOS_system_event_log_PCI_Parity_Error						= 0x09,	/* PCI Parity Error */
	__SMBIOS_system_event_log_PCI_System_Error						= 0x0A,	/* PCI System Error */
	__SMBIOS_system_event_log_CPU_Failure								= 0x0B,	/* CPU Failure */
	__SMBIOS_system_event_log_EISA_FailSafe_Timer_timeout			= 0x0C,	/* EISA FailSafe Timer time-out */
	__SMBIOS_system_event_log_Correctable_memory_log_disabled	= 0x0D,	/* Correctable memory log disabled */
	__SMBIOS_system_event_log_Logging_Disabled_Specific_Event 	= 0x0E,	/* Logging disabled for a specific Event Type */
	__SMBIOS_system_event_log_System_Limit_Exceeded 				= 0x10,	/* System Limit Exceeded (e.g. Voltage or Termperature) */
	__SMBIOS_system_event_log_Async_HW_timer_System_Reset			= 0x11,	/* Asynchronous HW timer expired and issued a system reset */
	__SMBIOS_system_event_log_System_Configuration_Information	= 0x12,	/* System configuration information */
	__SMBIOS_system_event_log_Hard_Disk_Information					= 0x13,	/* Hard-disk information */
	__SMBIOS_system_event_log_System_Reconfigured					= 0x14,	/* System reconfigured */
	__SMBIOS_system_event_log_Uncorrectable_CPU_Complex_Error	= 0x15,	/* Uncorrectable CPU-complex error */
	__SMBIOS_system_event_log_Log_Area_Reset_Cleared				= 0x16,	/* Log Area Reset/Cleared */
	__SMBIOS_system_event_log_System_Boot								= 0x17,	/* System boot */
	__SMBIOS_system_event_log_End_of_Log								= 0xFF,	/* End of log */
	__SMBIOS_system_event_log_nr_types,

} __subsystem_SMBIOS_system_event_log_type_t;

typedef enum __subsystem_SMBIOS_system_event_log_format {

	__SMBIOS_system_event_log_format_None								= 0x00,	/* No standard format data is available */
	__SMBIOS_system_event_log_format_Handle							= 0x01,	/* Handle of a SMBIOS structure */
	__SMBIOS_system_event_log_format_Multiple_Event					= 0x02,	/* Multiple-event counter */
	__SMBIOS_system_event_log_format_Multiple_Event_Handle		= 0x03,	/* Handle of SMBIOS structure */
	__SMBIOS_system_event_log_format_POST_Results_BMP				= 0x04,	/* POST Results Bitmap */
	__SMBIOS_system_event_log_format_Sys_Management_Type			= 0x05,	/* System-management condition */
	__SMBIOS_system_event_log_format_Multiple_Event_SysMng_Type	= 0x06,	/* System-management condition */
	__SMBIOS_system_event_log_nr_formats,

} __subsystem_SMBIOS_system_event_log_format_t;

typedef enum __subsystem_SMBIOS_system_event_POST_bitmap {

	__SMBIOS_system_event_POST_Invalid									= 0,
	__SMBIOS_system_event_POST_Ch2_Timer_Error						= (1U << 0),
	__SMBIOS_system_event_POST_Master_PIC_Error						= (1U << 1),
	__SMBIOS_system_event_POST_Slave_PIC_Error						= (1U << 2),
	__SMBIOS_system_event_POST_CMOS_RAM_Battery_Failure 			= (1U << 3),
	__SMBIOS_system_event_POST_CMOS_RAM_System_Options_Not_Set	= (1U << 4),
	__SMBIOS_system_event_POST_CMOS_RAM_Checksum_Error				= (1U << 5),
	__SMBIOS_system_event_POST_CMOS_RAM_Configuration_Error		= (1U << 6),
	__SMBIOS_system_event_POST_Mouse_Keyboard_Swapped				= (1U << 7),
	__SMBIOS_system_event_POST_Keyboard_Locked 						= (1U << 8),
	__SMBIOS_system_event_POST_Keyboard_Not_Functional 			= (1U << 9),
	__SMBIOS_system_event_POST_Keyboard_Controller_Not_Funct		= (1U << 10),
	__SMBIOS_system_event_POST_CMOS_Memory_Size_Different 		= (1U << 11),
	__SMBIOS_system_event_POST_Memory_Decreased_in_Size 			= (1U << 12),
	__SMBIOS_system_event_POST_Cache_Memory_Error 					= (1U << 13),
	__SMBIOS_system_event_POST_Floppy_Drive_0_Error					= (1U << 14),
	__SMBIOS_system_event_POST_Floppy_Drive_1_Rrror 				= (1U << 15),
	__SMBIOS_system_event_POST_Floppy_Controller_Failure 			= (1U << 16),
	__SMBIOS_system_event_POST_Num_of_ATA_Drives_Reduced_Error 	= (1U << 17),
	__SMBIOS_system_event_POST_RTC_Time_Not_Set 						= (1U << 18),
	__SMBIOS_system_event_POST_DDC_Monitor_Configuration_Change = (1U << 19),
	__SMBIOS_system_event_POST_Second_DWORD_has_valid_data 		= (1U << 24),
	__SMBIOS_system_event_POST_PCI_Memory_Conflict		 			= (1U << 7),
	__SMBIOS_system_event_POST_PCI_IO_Conflict		 				= (1U << 8),
	__SMBIOS_system_event_POST_PCI_IRQ_Conflict		 				= (1U << 9),
	__SMBIOS_system_event_POST_PNP_Memory_Conflict		 			= (1U << 10),
	__SMBIOS_system_event_POST_PNP_32bit_Memory_Conflict			= (1U << 11),
	__SMBIOS_system_event_POST_PNP_IO_Conflict		 				= (1U << 12),
	__SMBIOS_system_event_POST_PNP_IRQ_Conflict		 				= (1U << 13),
	__SMBIOS_system_event_POST_PNP_DMA_Conflict		 				= (1U << 14),
	__SMBIOS_system_event_POST_Bad_PNP_Serial_ID_Checksum			= (1U << 15),
	__SMBIOS_system_event_POST_Bad_PNP_Resource_ID_Checksum		= (1U << 16),
	__SMBIOS_system_event_POST_Static_Resource_Conflict			= (1U << 17),
	__SMBIOS_system_event_POST_NVRAM_Checksum_Error					= (1U << 18),
	__SMBIOS_system_event_POST_Sys_Board_Device_Res_Conflict		= (1U << 19),
	__SMBIOS_system_event_POST_Primary_Output_Not_Found			= (1U << 20),
	__SMBIOS_system_event_POST_Primary_Input_Not_Found				= (1U << 21),
	__SMBIOS_system_event_POST_Primary_Boot_Device_Not_Found		= (1U << 22),
	__SMBIOS_system_event_POST_NVRAM_Cleared_by_Jumper				= (1U << 23),
	__SMBIOS_system_event_POST_NVRAM_Data_Invalid					= (1U << 24),
	__SMBIOS_system_event_POST_FDC_Resource_Conflict				= (1U << 25),
	__SMBIOS_system_event_POST_Primary_ATA_Conflict					= (1U << 26),
	__SMBIOS_system_event_POST_Secondary_ATA_Conflict				= (1U << 27),
	__SMBIOS_system_event_POST_Parallel_Port_Res_Conflict			= (1U << 28),
	__SMBIOS_system_event_POST_Serial_Port_1_Res_Conflict			= (1U << 29),
	__SMBIOS_system_event_POST_Serial_Port_2_Res_Conflict			= (1U << 30),
//	__SMBIOS_system_event_POST_Audio_Resource_Conflict				= (1U << 31),

} __subsystem_SMBIOS_system_event_POST_bitmap_t;

typedef enum __subsystem_SMBIOS_sysevt_management_type {

	__SMBIOS_sysevt_management_type_p2_5V_Out_of_Range_1			= 0x00,
	__SMBIOS_sysevt_management_type_p2_5V_Out_of_Range_2			= 0x01,
	__SMBIOS_sysevt_management_type_p3_3V_Out_of_Range				= 0x02,
	__SMBIOS_sysevt_management_type_p5V_Out_of_Range				= 0x03,
	__SMBIOS_sysevt_management_type_n5V_Out_of_Range				= 0x04,
	__SMBIOS_sysevt_management_type_p12V_Out_of_Range				= 0x05,
	__SMBIOS_sysevt_management_type_n12V_Out_of_Range				= 0x06,
	__SMBIOS_sysevt_management_type_Board_Temper_Out_of_Range	= 0x10,
	__SMBIOS_sysevt_management_type_CPU_1_Temper_Out_of_Range	= 0x11,
	__SMBIOS_sysevt_management_type_CPU_2_Temper_Out_of_Range	= 0x12,
	__SMBIOS_sysevt_management_type_CPU_3_Temper_Out_of_Range	= 0x13,
	__SMBIOS_sysevt_management_type_CPU_4_Temper_Out_of_Range	= 0x14,
	__SMBIOS_sysevt_management_type_Fan_1_Out_of_Range				= 0x20,
	__SMBIOS_sysevt_management_type_Fan_2_Out_of_Range				= 0x21,
	__SMBIOS_sysevt_management_type_Fan_3_Out_of_Range				= 0x22,
	__SMBIOS_sysevt_management_type_Fan_4_Out_of_Range				= 0x23,
	__SMBIOS_sysevt_management_type_Fan_5_Out_of_Range				= 0x24,
	__SMBIOS_sysevt_management_type_Fan_6_Out_of_Range				= 0x25,
	__SMBIOS_sysevt_management_type_Fan_7_Out_of_Range				= 0x26,
	__SMBIOS_sysevt_management_type_Fan_8_Out_of_Range				= 0x27,
	__SMBIOS_sysevt_management_type_Chassis_Security_Activated	= 0x30,
	__SMBIOS_sysevt_management_type_Probing_Out_of_Range			= 0x10000,
	__SMBIOS_sysevt_management_type_Cooling_Device_Out_of_Range	= 0x10000,

} __subsystem_SMBIOS_sysevt_management_type_t;

/*
 * Physical Memory Array (Type 16) - DTMF Reference Specification DSP0134 section §7.17 (page 92)
 * -----------------------------------------------------------------------------------------------------------------
 * This structure describes a collection of memory devices that operate together to form a memory address space.
 */
typedef struct __subsystem_SMBIOS_Structure_Physical_Memory_Array {

	/* [00h] Type: Physical Memory Array indicator (value is 16) */
	/* [01h] Length: 16 bytes for v2.1, 23 bytes for v2.7+ */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t	location;									/* [04h] v2.1+ Physical location of the Memory Array
																			- See `__subsystem_SMBIOS_memory_array_location_t below'. */
	uint8_t	use;											/* [05h] v2.1+ Function for which the array is used
																			- See `__subsystem_SMBIOS_memory_array_function_t' below. */
	uint8_t	memory_error_correction;				/* [06h] v2.1+ Primary hardware error correction or detection method
																			- See `__subsystem_SMBIOS_memory_array_error_correction_t' below. */
	uint8_t	maximum_capacity[4];						/* [07h] v2.1+ Maximum memory capacity in kilobytes */
	uint8_t	memory_error_information_handle[2];	/* [0Bh] v2.1+ Handle associated with any error that was previously detected */
	uint8_t	number_memory_devices[2];				/* [0Dh] v2.1+ Number of slots or sockets available for Memory Devices */
	uint8_t	extended_maximum_capacity[8];			/* [0Fh] v2.7+ Maximum memory capacity in bytes */

} __subsystem_SMBIOS_Structure_Physical_Memory_Array_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, header.type,								0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, header.length,							0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, header.handle,							0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, location,									0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, use,										0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, memory_error_correction,				0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, maximum_capacity,						0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, memory_error_information_handle,	0x0B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, number_memory_devices,				0x0D);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Physical_Memory_Array_t, extended_maximum_capacity,			0x0F);

typedef enum __subsystem_SMBIOS_memory_array_location {
	__SMBIOS_memory_array_location_Invalid						= 0,
	__SMBIOS_memory_array_location_Other						= 0x01,
	__SMBIOS_memory_array_location_Unknown						= 0x02,
	__SMBIOS_memory_array_location_System_Board				= 0x03,
	__SMBIOS_memory_array_location_ISA_Addon					= 0x04,
	__SMBIOS_memory_array_location_EISA_Addon					= 0x05,
	__SMBIOS_memory_array_location_PCI_Addon					= 0x06,
	__SMBIOS_memory_array_location_MCA_Addon					= 0x07,
	__SMBIOS_memory_array_location_PCMCIA_Addon				= 0x08,
	__SMBIOS_memory_array_location_Proprietary				= 0x09,
	__SMBIOS_memory_array_location_NuBus						= 0x0A,
	__SMBIOS_memory_array_location_PC98_C20_Addon			= 0xA0,
	__SMBIOS_memory_array_location_PC98_C24_Addon			= 0xA1,
	__SMBIOS_memory_array_location_PC98_E_Addon				= 0xA2,
	__SMBIOS_memory_array_location_PC98_Localbus_Addon		= 0xA3,
	__SMBIOS_memory_array_location_CXL_Flexbus_Addon		= 0xA4,
	__SMBIOS_memory_array_nr_locations							= 17,
} __subsystem_SMBIOS_memory_array_location_t;

typedef enum __subsystem_SMBIOS_memory_array_function {
	__SMBIOS_memory_array_function_Invalid				= 0,
	__SMBIOS_memory_array_function_Other				= 0x01,
	__SMBIOS_memory_array_function_Unknown				= 0x02,
	__SMBIOS_memory_array_function_System_Memory		= 0x03,
	__SMBIOS_memory_array_function_Video_Memory		= 0x04,
	__SMBIOS_memory_array_function_Flash_Memory		= 0x05,
	__SMBIOS_memory_array_function_Nonvolatile_RAM	= 0x06,
	__SMBIOS_memory_array_function_Cache_Memory		= 0x07,
	__SMBIOS_memory_array_nr_functions,
} __subsystem_SMBIOS_memory_array_function_t;

typedef enum __subsystem_SMBIOS_memory_array_error_correction {
	__SMBIOS_memory_array_error_correction_Invalid			= 0,
	__SMBIOS_memory_array_error_correction_Other				= 0x01,
	__SMBIOS_memory_array_error_correction_Unknown			= 0x02,
	__SMBIOS_memory_array_error_correction_None				= 0x03,
	__SMBIOS_memory_array_error_correction_Parity			= 0x04,
	__SMBIOS_memory_array_error_correction_Singlebit_ECC	= 0x05,
	__SMBIOS_memory_array_error_correction_Multibit_ECC	= 0x06,
	__SMBIOS_memory_array_error_correction_CRC				= 0x07,
	__SMBIOS_memory_array_error_nr_correction_types,
} __subsystem_SMBIOS_memory_array_error_correction_t;

/*
 * Memory Device (Type 17) - DTMF Reference Specification DSP0134 section §7.18 (page 94)
 * -----------------------------------------------------------------------------------------------------------------
 * This structure describes a single memory device that is part of a larger Physical Memory Array (Type 16)
 * structure.
 */
typedef struct __subsystem_SMBIOS_Structure_Memory_Device {

	/* [00h] Type: Memory Device indicator (value is 17) */
	/* [01h] Length: 21 bytes for v2.1, 27 bytes for v2.3, 28 bytes for v2.6, 34 bytes for v2.7,
						  40 bytes for v2.8, 85 bytes for v3.2, 92 bytes for v3.3+ */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint16_t	physical_memory_array_handle;		/* [04h] v2.1+ Handle associated with the Physical Memory Array */
	uint16_t	memory_error_information_handle;	/* [06h] v2.1+ Handle associated with any error that was previously detected */

	uint16_t	total_width;		/* [08h] v2.1+ Total width, in bits, including any check or error-correction bits */
	uint16_t	data_width;			/* [0Ah] v2.1+ Data width in bits. */
	uint16_t	size;					/* [0Ch] v2.1+ Size of the memory device */
	uint8_t	form_factor;		/* [07h] v2.1+ Implementation form factor for this memory device
													- See `__subsystem_SMBIOS_memory_device_Form_Factor_t' below. */
	uint8_t	device_set;			/* [0xF] v2.1+ Identifies when the Memory Device is one of a set of Memory Devices */
	uint8_t	device_locator_string_index;	/* [10h] v2.1+ String number of physically-labeled socket or board position string */
	uint8_t	bank_locator_string_index;		/* [11h] v2.1+ String number of physically-labeled bank */
	uint8_t	memory_type;		/* [12h] v2.1+ Type of memory used
													- See `__subsystem_SMBIOS_memory_device_Memory_Type_t' below. */
	uint8_t	type_detail[2];	/* [13h] v2.1+ Additional detail on the memory device type
													- See `__subsystem_SMBIOS_memory_device_Memory_Type_Details_t' below. */
	uint8_t	speed[2];			/* [15h] v2.3+ Identifies the maximum capable speed in megatransfers per second (MT/s) */

	uint8_t	manufacturer_string_index;		/* [17h] v2.3+ String number of the memory device Manufacturer string */
	uint8_t	serial_number_string_index;	/* [18h] v2.3+ String number of the memory device Serial Number string */
	uint8_t	asset_tag_string_index;			/* [19h] v2.3+ String number of the memory device Asset Tag string */
	uint8_t	part_number_string_index;		/* [1Ah] v2.3+ String number of the memory device Part Number string */

	uint8_t	attributes;		/* [1Bh] v2.6+ Attributes bitmask */

	uint8_t	extended_size[4];				/* [1Ch] v2.7+ Extended size of the memory device (complements the Size field at offset 0Ch) */
	uint8_t	configured_memory_speed[2];/* [20h] v2.7+ The configured speed of the memory device in megatransfers per second (MT/s) */

	uint16_t	minimum_voltage;				/* [22h] v2.8+ Minimum operating voltage in millivolts */
	uint16_t	maximum_voltage;				/* [24h] v2.8+ Minimum operating voltage in millivolts */
	uint16_t	configured_voltage;			/* [26h] v2.8+ Configured voltage in millivolts */

	uint8_t	memory_technology;							/* [28h] v3.2+ Memory technology type
																				- See `__subsystem_SMBIOS_memory_device_Memory_Technology_t' below. */
	uint8_t	memory_operating_mode_capability[2];	/* [29h] v3.2+ The operating modes supported
																				- See `__subsystem_SMBIOS_memory_device_Operating_Modes_t' below. */

	uint8_t	firmware_version_string_index;			/* [2Bh] v3.2+ String number of the firmware version */

	uint16_t	module_manufacturer_id;						/* [2Ch] v3.2+ The two-byte module manufacturer ID found in the SPD (LSB first) */
	uint16_t	module_product_id;							/* [2Eh] v3.2+ The two-byte module product ID found in the SPD (LSB first) */

	uint16_t	memory_subsystem_controller_manufacturer_id;	/* [30h] v3.2+ The two-byte memory subsystem controller
																						manufacturer ID found in the SPD (LSB first) */
	uint16_t	memory_subsystem_controller_product_id;		/* [32h] v3.2+ The two-byte memory subsystem controller
																						product ID found in the SPD (LSB first) */

	uint8_t	nonvolatile_size	[8];	/* [34h] v3.2+ Size of the Non-volatile portion of the memory device in bytes, if any. */
	uint8_t	volatile_size		[8];	/* [3Ch] v3.2+ Size of the Volatile portion of the memory device in bytes, if any. */
	uint8_t	cache_size			[8];	/* [44h] v3.2+ Size of the Cache portion of the memory device in bytes, if any. */
	uint8_t	logical_size		[8];	/* [4Ch] v3.2+ Size of the Logical portion of the memory device in bytes, if any. */

	uint32_t	extended_speed;	/* [54h] v3.3+ Extended speed of the memory device
															(complements the Speed field at offset 15h). */
	uint32_t	extended_configured_speed;	/* [58h] v3.3+ Extended configured memory speed of the memory device
																(complements the Configured Memory Speed field at offset 20h). */

} __subsystem_SMBIOS_Structure_Memory_Device_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, header.type,								0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, header.length,							0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, header.handle,							0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, physical_memory_array_handle,		0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, memory_error_information_handle,	0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, total_width,							0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, data_width,								0x0A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, size,										0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, form_factor,							0x0E);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, device_set,								0x0F);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, device_locator_string_index,		0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, bank_locator_string_index,			0x11);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, memory_type,							0x12);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, type_detail,							0x13);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, speed,									0x15);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, manufacturer_string_index,			0x17);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, serial_number_string_index,		0x18);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, asset_tag_string_index,				0x19);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, part_number_string_index,			0x1A);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, attributes,								0x1B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, extended_size,							0x1C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, configured_memory_speed,			0x20);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, minimum_voltage,						0x22);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, maximum_voltage,						0x24);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, configured_voltage,					0x26);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, memory_technology,					0x28);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, memory_operating_mode_capability,	0x29);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, firmware_version_string_index,	0x2B);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, module_manufacturer_id,				0x2C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, module_product_id,					0x2E);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, memory_subsystem_controller_manufacturer_id,	0x30);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, memory_subsystem_controller_product_id,		0x32);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, nonvolatile_size,						0x34);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, volatile_size,							0x3C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, cache_size,								0x44);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, logical_size,							0x4C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, extended_speed,						0x54);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_t, extended_configured_speed,			0x58);

typedef enum __subsystem_SMBIOS_memory_device_Form_Factor {
	__SMBIOS_memory_device_form_factor_Invalid		= 0,
	__SMBIOS_memory_device_form_factor_Other			= 0x01,
	__SMBIOS_memory_device_form_factor_Unknown		= 0x02,
	__SMBIOS_memory_device_form_factor_SIMM			= 0x03,	/* Single Inline Memory Module */
	__SMBIOS_memory_device_form_factor_SIP				= 0x04,	/* Single Inline Package */
	__SMBIOS_memory_device_form_factor_Chip			= 0x05,	/* Memory chip */
	__SMBIOS_memory_device_form_factor_DIP				= 0x06,	/* Dual Inline Package */
	__SMBIOS_memory_device_form_factor_ZIP				= 0x07,
	__SMBIOS_memory_device_form_factor_Proprietary	= 0x08,
	__SMBIOS_memory_device_form_factor_DIMM			= 0x09,	/* Dual Inline Memory Module */
	__SMBIOS_memory_device_form_factor_TSOP			= 0x0A,	/* Thin-Small Outline Package (TSOP) */
	__SMBIOS_memory_device_form_factor_Row_of_Chips	= 0x0B,	/* Bunch of memory chips */
	__SMBIOS_memory_device_form_factor_RIMM			= 0x0C,	/* RAMBUS Inline Memory Module (RIMM) */
	__SMBIOS_memory_device_form_factor_SODIMM			= 0x0D,	/* Small Outline Dual Inline Memory Module (SODIMM) */
	__SMBIOS_memory_device_form_factor_SRIMM			= 0x0E,
	__SMBIOS_memory_device_form_factor_FBDIMM			= 0x0F,	/* Frame Buffer Dual Inline Memory Module (FBDIMM) */
	__SMBIOS_memory_device_form_factor_Die				= 0x10,	/* Memory chips on a die */
	__SMBIOS_memory_device_nr_form_factors,
} __subsystem_SMBIOS_memory_device_Form_Factor_t;

typedef enum __subsystem_SMBIOS_memory_device_Memory_Type {
	__SMBIOS_memory_device_memory_type_Invalid		= 0,
	__SMBIOS_memory_device_memory_type_Other			= 0x01,
	__SMBIOS_memory_device_memory_type_Unknown		= 0x02,
	__SMBIOS_memory_device_memory_type_DRAM			= 0x03,	/* Dynamic Random Access Memory (DRAM) */
	__SMBIOS_memory_device_memory_type_EDRAM			= 0x04,	/* Extended Dynamic Random Access Memory (EDRAM) */
	__SMBIOS_memory_device_memory_type_VRAM			= 0x05,	/* Video Random Access Memory (VRAM) */
	__SMBIOS_memory_device_memory_type_SRAM			= 0x06,	/* Static Random Access Memory (SRAM) */
	__SMBIOS_memory_device_memory_type_RAM				= 0x07,	/* Random Access Memory (RAM) */
	__SMBIOS_memory_device_memory_type_ROM				= 0x08,	/* Read-Only Memory (ROM) */
	__SMBIOS_memory_device_memory_type_FLASH			= 0x09,	/* Flash */
	__SMBIOS_memory_device_memory_type_EEPROM			= 0x0A,	/* Electrically Eraseable Programmable ROM */
	__SMBIOS_memory_device_memory_type_FEPROM			= 0x0B,
	__SMBIOS_memory_device_memory_type_EPROM			= 0x0C,	/* Eraseable Programmable ROM */
	__SMBIOS_memory_device_memory_type_CDRAM			= 0x0D,
	__SMBIOS_memory_device_memory_type_3DRAM			= 0x0E,
	__SMBIOS_memory_device_memory_type_SDRAM			= 0x0F,	/* Synchronous DRAM */
	__SMBIOS_memory_device_memory_type_SGRAM			= 0x10,
	__SMBIOS_memory_device_memory_type_RDRAM			= 0x11,	/* RAMBUS RAM */
	__SMBIOS_memory_device_memory_type_DDR				= 0x12,	/* SDRAM Double Data Rate (DDR) */
	__SMBIOS_memory_device_memory_type_DDR2			= 0x13,	/* SDRAM Double Data Rate 2 (DDR2) */
	__SMBIOS_memory_device_memory_type_DDR2_FBDIMM	= 0x14,	/* SDRAM DDR2 Framebuffer Dual-Inline Memory Module (DIMM) */
	__SMBIOS_memory_device_memory_type_DDR3			= 0x18,	/* SDRAM Double Data Rate 3 (DDR3) */
	__SMBIOS_memory_device_memory_type_FBD2			= 0x19,
	__SMBIOS_memory_device_memory_type_DDR4			= 0x1A,	/* SDRAM Double Data Rate 4 (DDR4) */
	__SMBIOS_memory_device_memory_type_LPDDR			= 0x1B,	/* Low Power Double Data Rate (LPDDR) SDRAM */
	__SMBIOS_memory_device_memory_type_LPDDR2			= 0x1C,	/* Low Power Double Data Rate 2 (LPDDR2) SDRAM */
	__SMBIOS_memory_device_memory_type_LPDDR3			= 0x1D,	/* Low Power Double Data Rate 3 (LPDDR3) SDRAM */
	__SMBIOS_memory_device_memory_type_LPDDR4			= 0x1E,	/* Low Poewr Double Data Rate 4 (LPDDR4) SDRAM */
	__SMBIOS_memory_device_memory_type_Logical_Nonvolatile	= 0x1F,
	__SMBIOS_memory_device_memory_type_HBM				= 0x20,	/* High-Bandwidth Memory */
	__SMBIOS_memory_device_memory_type_HBM2			= 0x21,	/* High-Bandwidth Memory 2nd Generation */
	__SMBIOS_memory_device_nr_memory_types,
} __subsystem_SMBIOS_memory_device_Memory_Type_t;

typedef enum __subsystem_SMBIOS_memory_device_Memory_Type_Details {
	__SMBIOS_memory_device_memory_type_detail_Invalid			= 0,
	__SMBIOS_memory_device_memory_type_detail_Other				= (1U << 1),
	__SMBIOS_memory_device_memory_type_detail_Unknown			= (1U << 2),
	__SMBIOS_memory_device_memory_type_detail_Fast_Paged		= (1U << 3),
	__SMBIOS_memory_device_memory_type_detail_Static_Column	= (1U << 4),
	__SMBIOS_memory_device_memory_type_detail_Pseudo_Static	= (1U << 5),
	__SMBIOS_memory_device_memory_type_detail_RAMBUS			= (1U << 6),
	__SMBIOS_memory_device_memory_type_detail_Synchoronous	= (1U << 7),
	__SMBIOS_memory_device_memory_type_detail_CMOS				= (1U << 8),
	__SMBIOS_memory_device_memory_type_detail_EDO				= (1U << 9),
	__SMBIOS_memory_device_memory_type_detail_Window_DRAM		= (1U << 10),
	__SMBIOS_memory_device_memory_type_detail_Cache_DRAM		= (1U << 11),
	__SMBIOS_memory_device_memory_type_detail_Nonvolatile		= (1U << 12),
	__SMBIOS_memory_device_memory_type_detail_Buffered			= (1U << 13),
	__SMBIOS_memory_device_memory_type_detail_Unbuffered		= (1U << 14),
	__SMBIOS_memory_device_memory_type_detail_LRDIMM			= (1U << 15),
} __subsystem_SMBIOS_memory_device_Memory_Type_Details_t;

typedef enum __subsystem_SMBIOS_memory_device_Memory_Technology {
	__SMBIOS_memory_device_memory_technology_Invalid			= 0,
	__SMBIOS_memory_device_memory_technology_Other				= 0x01,
	__SMBIOS_memory_device_memory_technology_Unknown			= 0x02,
	__SMBIOS_memory_device_memory_technology_DRAM				= 0x03,
	__SMBIOS_memory_device_memory_technology_NVDIMM_N			= 0x04,
	__SMBIOS_memory_device_memory_technology_NVDIMM_F			= 0x05,
	__SMBIOS_memory_device_memory_technology_NVDIMM_P			= 0x06,
	__SMBIOS_memory_device_memory_technology_Intel_Optane		= 0x07,	/* Intel® Optane™ DC Persistent Memory */
	__SMBIOS_memory_device_memory_nr_technologies,
} __subsystem_SMBIOS_memory_device_Memory_Technology_t;

typedef enum __subsystem_SMBIOS_memory_device_Operating_Modes {
	__SMBIOS_memory_device_memory_oper_mode_Invalid							= 0,
	__SMBIOS_memory_device_memory_oper_mode_Other							= (1U << 1),
	__SMBIOS_memory_device_memory_oper_mode_Unknown							= (1U << 2),
	__SMBIOS_memory_device_memory_oper_mode_Volatile						= (1U << 3),
	__SMBIOS_memory_device_memory_oper_mode_Byte_Access_Persistent		= (1U << 4),
	__SMBIOS_memory_device_memory_oper_mode_Block_Access_Persistent	= (1U << 5),
} __subsystem_SMBIOS_memory_device_Operating_Modes_t;

/*
 * Memory Array Mapped Address (Type 19) - DTMF Reference Specification DSP0134 section §7.20 (page 106)
 * -----------------------------------------------------------------------------------------------------------------
 * This structure provides the address mapping for a Physical Memory Array.
 * One structure is present for each contiguous address range.
 */
typedef struct __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address {

	/* [00h] Type: Memory Array Mapped Address indicator (value is 19) */
	/* [01h] Length: 15 bytes for v2.1, 31 bytes for v2.7+ */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint32_t	starting_address;						/* [04h] v2.1+ Physical address, in kilobytes, of a range of memory mapped to
																				the specified Physical Memory Array. */
	uint32_t	ending_address;						/* [08h] v2.1+ Physical ending address of the last kilobyte of a range
																				of addresses mapped to the specified Physical Memory Array. */
	uint16_t	memory_array_handle;					/* [0Ch] v2.1+ Handle associated with the Physical Memory Array */
	uint8_t	partition_width;						/* [0Eh] v2.1+ Number of Memory Devices that form a single row of memory
																				for the address partition */
	uint8_t	extended_starting_address[8];		/* [0Fh] v2.7+ Physical address, in bytes, of a range of memory mapped to
																				the specified Physical Memory Array. */
	uint8_t	extended_ending_address[8];		/* [17h] v2.7+ Physical ending address, in bytes, of the last of a range of
																				addresses mapped to the specified Physical Memory Array. */

} __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, header.type,						0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, header.length,					0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, header.handle,					0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, starting_address,				0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, ending_address,					0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, memory_array_handle,			0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, partition_width,				0x0E);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, extended_starting_address,	0x0F);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t, extended_ending_address,		0x17);

/*
 * Memory Device Mapped Address (Type 20) - DTMF Reference Specification DSP0134 section §7.21 (page 107)
 * -----------------------------------------------------------------------------------------------------------------
 * This structure maps memory address space usually to a device-level granularity.
 * One structure is present for each contiguous address range.
 */
typedef struct __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address {

	/* [00h] Type: Memory Device Mapped Address indicator (value is 20) */
	/* [01h] Length: 19 bytes for v2.1, 35 bytes for v2.7+ */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint32_t	starting_address;				/* [04h] v2.1+ Physical address, in kilobytes, of a range of memory mapped to
																		the referenced Memory Device. */
	uint32_t	ending_address;				/* [08h] v2.1+ Physical ending address of the last kilobyte of a range
																		of addresses mapped to the referenced Memory Device. */
	uint16_t	memory_device_handle;					/* [0Ch] v2.1+ Handle associated with the Memory Device. */
	uint16_t	memory_array_mapped_address_handle;	/* [0Eh] v2.1+ Handle associated with the Physical Memory Array. */
	uint8_t	partition_row_position;					/* [10h] v2.1+ Position of the referenced Memory Device in a row of the
																					address partition. */
	uint8_t	interleave_position;			/* [11h] v2.1+ Position of the referenced Memory Device in an interleave. */
	uint8_t	interleaved_data_depth;		/* [12h] v2.1+ Maximum number of consecutive rows from the referenced Memory
																		Device that are accessed in a single interleaved transfer. */
	uint8_t	extended_starting_address[8];		/* [13h] v2.7+ Physical address, in bytes, of a range of memory mapped to
																		the referenced Memory Device. */
	uint8_t	extended_ending_address[8];		/* [1Bh] v2.7+ Physical ending address, in bytes, of the last of a range of
																		addresses mapped to the referenced Memory Device. */

} __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, header.type,					0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, header.length,					0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, header.handle,					0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, starting_address,				0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, ending_address,				0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, memory_device_handle,		0x0C);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, memory_array_mapped_address_handle,	0x0E);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, partition_row_position,		0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, interleave_position,			0x11);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, interleaved_data_depth,		0x12);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, extended_starting_address,	0x13);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t, extended_ending_address,	0x1B);

/*
 * Out-of-Band Remote Access (Type 30) - DTMF Reference Specification DSP0134 section §7.31 (page 121)
 * -----------------------------------------------------------------------------------------------------------------
 * This structure describes the attributes and policy settings of a hardware facility that may be used to gain
 * remote access to a hardware system when the operating system is not available due to power-down status, hardware
 * failures, or boot failures
 */
typedef struct __subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access {

	/* [00h] Type: System Configuration Options indicator (value is 30) */
	/* [01h] Length: 6 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t manufacturer_string_index;		/* [04h] String number of the OOB Access Manufacturer name string */
	uint8_t connections;							/* [05h] Current remote-access connections */

} __subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t, header.type,					0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t, header.length,					0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t, header.handle,					0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t, manufacturer_string_index,	0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t, connections,					0x05);

/*
 * System Boot Information (Type 32) - DTMF Reference Specification DSP0134 section §7.33 (page 122)
 * -----------------------------------------------------------------------------------------------------------------
 * The client system firmware (for example, BIOS) communicates the System Boot Status to the client's Preboot
 * Execution Environment (PXE) boot image or OS-present management application through this structure.
 */
typedef struct __subsystem_SMBIOS_Structure_System_Boot_Information {

	/* [00h] Type: System Boot Information indicator (value is 32) */
	/* [01h] Length: >= 11 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t	reserved[6];						/* [04h] Reserved */
	uint8_t	boot_status[];						/* [0Ah] Status and Additional Data fields that identify the boot status */

} __subsystem_SMBIOS_Structure_System_Boot_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Boot_Information_t, header.type,		0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Boot_Information_t, header.length,	0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Boot_Information_t, header.handle,	0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Boot_Information_t, reserved,			0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_System_Boot_Information_t, boot_status,		0x0A);

typedef enum __subsystem_SMBIOS_system_boot_status {

	__SMBIOS_system_boot_status_OK									= 0,
	__SMBIOS_system_boot_status_No_Bootable_Media				= 1,
	__SMBIOS_system_boot_status_OS_Load_Failed					= 2,
	__SMBIOS_system_boot_status_FW_HW_Failure						= 3,
	__SMBIOS_system_boot_status_OS_HW_Failure						= 4,
	__SMBIOS_system_boot_status_User_Boot							= 5,
	__SMBIOS_system_boot_status_System_Security_Violation		= 6,
	__SMBIOS_system_boot_status_Previously_Requested_Image	= 7,
	__SMBIOS_system_boot_status_System_Watchdog_Expired		= 8,
	__SMBIOS_system_boot_status_Vendor_OEM_Specific_START		= 128,
	__SMBIOS_system_boot_status_Vendor_OEM_Specific_END		= 191,
	__SMBIOS_system_boot_status_Product_Specific_START			= 192,
	__SMBIOS_system_boot_status_Product_Specific_END			= 255,

} __subsystem_SMBIOS_system_boot_status_t;

/*
 * IPMI Device Information (Type 38) - DTMF Reference Specification DSP0134 section §7.39 (page 127)
 * -----------------------------------------------------------------------------------------------------------------
 * The information in this structure defines the attributes of an Intelligent Platform Management Interface (IPMI)
 * Baseboard Management Controller (BMC).
 * Refer to the Intelligent Platform Management Interface (IPMI) Interface Specification for full documentation
 * of IPMI and additional information on the use of this structure.
 */
typedef struct __subsystem_SMBIOS_Structure_IPMI_Device_Information {

	/* [00h] Type: IPMI Device Information indicator (value is 38) */
	/* [01h] Length: >= 16 bytes */
	/* [02h] Handle */
	__subsystem_SMBIOS_Structure_Header_t	header;

	uint8_t	interface_type;					/* [04h] Baseboard Management Controller (BMC) interface type
																	- See `__subsystem_SMBIOS_IPMI_BMC_interface_type' below. */
	uint8_t	ipmi_specification_revision;	/* [05h] IPMI specification revision, in BCD format, to which the BMC was designed */
	uint8_t	i2c_slave_address;				/* [06h] Slave address on the I2C bus of this BMC */
	uint8_t	nv_storage_device_address;		/* [07h] Bus ID of the NV storage device */
	uint64_t	base_address;						/* [08h] Base address (either memory-mapped or I/O) of the BMC */
	uint8_t	base_addr_modifier_intr_info;	/* [10h] Base Address Modifier and Interrupt Information */
	uint8_t	interrupt_number;					/* [11h] Interrupt number for IPMI System Interface */

} __subsystem_SMBIOS_Structure_IPMI_Device_Information_t;

_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, header.type,							0);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, header.length,						0x01);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, header.handle,						0x02);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, interface_type,						0x04);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, ipmi_specification_revision,		0x05);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, i2c_slave_address,					0x06);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, nv_storage_device_address,		0x07);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, base_address,							0x08);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, base_addr_modifier_intr_info,	0x10);
_Static_assert_struct_layout(__subsystem_SMBIOS_Structure_IPMI_Device_Information_t, interrupt_number,					0x11);

typedef enum __subsystem_SMBIOS_IPMI_BMC_interface_type {
	__SMBIOS_IPMI_BMC_interface_Unknown	= 0,
	__SMBIOS_IPMI_BMC_interface_KCS		= 0x01,	/* Keyboard Controller Style (KCS) */
	__SMBIOS_IPMI_BMC_interface_SMIC		= 0x02,	/* Server Management Interface Chip (SMIC) */
	__SMBIOS_IPMI_BMC_interface_BT		= 0x03,	/* Block Transfer (BT) */
	__SMBIOS_IPMI_BMC_interface_SSIF		= 0x04,	/* SMBus System InterFace (SSIF) */
	__SMBIOS_IPMI_BMC_nr_interfaces,
} __subsystem_SMBIOS_IPMI_BMC_interface_type_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_SMBIOS_STRUCTURES_H__ */
