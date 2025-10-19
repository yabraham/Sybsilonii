
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_information.h                                             **
 **  Description : Parsed ACPI object and descriptor tables.                                      **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_INFORMATION_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_INFORMATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <subsystems/acpi/acpi.h>
#include <subsystems/acpi/acpi_tables.h>
#include <library/containers/map.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  ACPI Symbols and typedefs definitions (public)  |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* Boot Information (Type 0)
 * ---------------------------------------------------------------------------------------------------------
 */
typedef struct __subsystem_ACPI_Boot_Information {
	unsigned short								system_Boot_major_release;		/* The major release of the System Boot */
	unsigned short								system_Boot_minor_release;		/* The minor release of the System Boot */
	const __subsystem_ACPI_table_t	*	ACPI_Boot_tabhdr;					/* The ACPI table header */
} __subsystem_ACPI_Boot_Information_t;

/*
 * Multiple APIC Description Table (MADT) Information (parsed from APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------
 */
typedef struct __subsystem_ACPI_MADT_Information {

	list_head_t(__subsystem_ACPI_MADT_Local_APIC_Information)	local_apic_list;
	list_head_t(__subsystem_ACPI_MADT_Local_x2APIC_Information)	local_x2apic_list;
	list_head_t(__subsystem_ACPI_MADT_Local_SAPIC_Information)	local_sapic_list;

	list_head_t(__subsystem_ACPI_MADT_IO_APIC_Information)	io_apic_list;
	list_head_t(__subsystem_ACPI_MADT_IO_SAPIC_Information)	io_sapic_list;

	list_head_t(__subsystem_ACPI_MADT_Core_PIC_Information)				core_pic_list;
	list_head_t(__subsystem_ACPI_MADT_Legacy_IO_PIC_Information)		legacy_iopic_list;
	list_head_t(__subsystem_ACPI_MADT_HyperTransport_PIC_Information)	htpic_list;
	list_head_t(__subsystem_ACPI_MADT_Extended_IO_PIC_Information)		xiopic_list;
	list_head_t(__subsystem_ACPI_MADT_MSI_PIC_Information)				msipic_list;
	list_head_t(__subsystem_ACPI_MADT_Bridge_IO_PIC_Information)		bridgeio_pic_list;
	list_head_t(__subsystem_ACPI_MADT_LPC_PIC_Information)				lpc_pic_list;

	list_head_t(__subsystem_ACPI_MADT_NMI_Information)						nmi_list;
	list_head_t(__subsystem_ACPI_MADT_Local_APIC_NMI_Information)		local_apic_nmi_list;
	list_head_t(__subsystem_ACPI_MADT_Local_x2APIC_NMI_Information)	local_x2apic_nmi_list;

	list_head_t(__subsystem_ACPI_MADT_Local_APIC_Address_Override_Information)	local_apic_addr_override_list;
	list_head_t(__subsystem_ACPI_MADT_IntSrc_Override_Information)					intr_src_override_list;

	list_head_t(__subsystem_ACPI_MADT_Platform_Int_Srcs_Information)	platform_int_srcs;

	list_head_t(__subsystem_ACPI_MADT_GIC_Interrupt_Information)		gic_interrupt_list;
	list_head_t(__subsystem_ACPI_MADT_GIC_Distributer_Information)		gic_distributer_list;
	list_head_t(__subsystem_ACPI_MADT_GIC_Redistributer_Information)	gic_redistributer_list;
	list_head_t(__subsystem_ACPI_MADT_GIC_Translator_Information)		gic_translator_list;
	list_head_t(__subsystem_ACPI_MADT_GIC_MSI_Frame_Information)		gic_msi_frame_list;

	list_head_t(__subsystem_ACPI_MADT_MultiProcessor_Wakeup_Information)	multiprocessor_wakeup_list;

	const __subsystem_ACPI_table_t	*	ACPI_table;	/* The ACPI table in the ACPI namespace */

} __subsystem_ACPI_MADT_Information_t;

typedef struct __subsystem_ACPI_MMCFG_Information {
	list_head_t(__subsystem_ACPI_MMCFG_Allocation_Information) mmcfg_allocation_list;
	const __subsystem_ACPI_table_t	*	ACPI_table;		/* The ACPI table header */
} __subsystem_ACPI_MMCFG_Information_t;

/*
 * ACPI Physical Location Description (PLD) Information.
 * ------------------------------------------------------------------------------------------------------
 * This optional object is a method that conveys to OSPM a general description of the physical location of a device’s
 * external connection point. The _PLD may be child object for any ACPI Namespace object the system wants to
 * describe. This information can be used by system software to describe to the user which specific connector or device
 * input mechanism may be used for a given task or may need user intervention for correct operation.
 * (From the UEFI Forum ACPI Specification release 6.5)
 */
typedef struct __subsystem_ACPI_PLD_Information {
	unsigned char	acpipld_revision;
	unsigned char	acpipld_vertical_position;
	unsigned char	acpipld_horizontal_position;
	unsigned int	acpipld_height;
	unsigned char	acpipld_shape;
	unsigned char	acpipld_dock;
	unsigned char	acpipld_lid;
	unsigned char	acpipld_panel;
	unsigned char	acpipld_user_visible;
	unsigned char	acpipld_group_orientation;
	unsigned char	acpipld_group_token;
	unsigned char	acpipld_group_position;
	unsigned char	acpipld_bay;
	unsigned char	acpipld_ejectable;
	unsigned char	acpipld_ospm_eject_required;
	unsigned char	acpipld_cabinet_number;
	unsigned char	acpipld_card_cage_number;
	unsigned char	acpipld_reference;
	unsigned char	acpipld_rotation;
	unsigned char	acpipld_order;
	unsigned int	acpipld_vertical_offset;
	unsigned int	acpipld_horizontal_offset;
} __subsystem_ACPI_PLD_Information_t;

/*
 * struct __subsystem_ACPI_information_collection_t - The collection of all ACPI information.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __subsystem_ACPI_information_collection {
	__subsystem_ACPI_Boot_Information_t		aic_boot;
	__subsystem_ACPI_MADT_Information_t		aic_madt;
	__subsystem_ACPI_PLD_Information_t		aic_pld;
	__subsystem_ACPI_MMCFG_Information_t	aic_mmcfg;
} __subsystem_ACPI_information_collection_t;

/*
 * struct __subsystem_ACPI_devices_collection_t - The collection of all ACPI devices.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __subsystem_ACPI_devices_collection {
	__map_t(const char*)	acpi_namespace_map;
	unsigned long			nr_devices;
} __subsystem_ACPI_devices_collection_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_INFORMATION_H__ */
