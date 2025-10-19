
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/tables/madt.h                                                  **
 **  Description : Parsed ACPI Multiple APIC Description Table (MADT) subtables.                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPI Multiple APIC Description Table (MADT) describes all interrupt controllers and      **
 **  interrupts for the entire system in a uniform interrupt model implementation.                **
 **  All addresses in the MADT are processor-relative physical addresses.                         **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_TABLE_MADT_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_TABLE_MADT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <subsystems/acpi/acpi.h>
#include <library/list.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

/*
 * MADT Local APIC Information (MADT Type 0 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Local_APIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned char	apic_id;
	bool				is_enabled;
	unsigned char	acpi_processor_uid;
	list_entry_t(__subsystem_ACPI_MADT_Local_APIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The local ACPI table in the ACPI namespace */
} __subsystem_ACPI_MADT_Local_APIC_Information_t;

/*
 * MADT I/O APIC Information (MADT Type 1 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_IO_APIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned char	apic_id;
	unsigned int	gsi_base;
	list_entry_t(__subsystem_ACPI_MADT_IO_APIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The IO ACPI table in the ACPI namespace */
} __subsystem_ACPI_MADT_IO_APIC_Information_t;

/*
 * MADT Interrupt Source Override Information (MADT Type 2 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_IntSrc_Override_Information {
	list_entry_t(__subsystem_ACPI_MADT_IntSrc_Override_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The MADT Int Source Override ACPI table in the ACPI namespace */
} __subsystem_ACPI_MADT_IntSrc_Override_Information_t;

/*
 * MADT Non-Maskable Interrupt (NMI) Information (MADT Type 3 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_NMI_Information {
	list_entry_t(__subsystem_ACPI_MADT_NMI_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_NMI_Information_t;

/*
 * MADT Local APIC Non-Maskable Interrupt (NMI) Information (MADT Type 4 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Local_APIC_NMI_Information {
	list_entry_t(__subsystem_ACPI_MADT_Local_APIC_NMI_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Local_APIC_NMI_Information_t;

/*
 * MADT Local APIC Address Override Information (MADT Type 5 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Local_APIC_Address_Override_Information {
	phys_addr_t	physbaseaddr;
	list_entry_t(__subsystem_ACPI_MADT_Local_APIC_Address_Override_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Local_APIC_Address_Override_Information_t;

/*
 * MADT I/O SAPIC Information (MADT Type 6 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_IO_SAPIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned char	apic_id;
	unsigned int	gsi_base;
	list_entry_t(__subsystem_ACPI_MADT_IO_SAPIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_IO_SAPIC_Information_t;

/*
 * MADT Local SAPIC Information (MADT Type 7 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Local_SAPIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned char	sapic_id, sapic_eid;
	bool				is_enabled;
	unsigned char	acpi_processor_id;
	unsigned int	acpi_processor_uid;
	char				acpi_processor_uid_string;
	list_entry_t(__subsystem_ACPI_MADT_Local_SAPIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Local_SAPIC_Information_t;

/*
 * MADT Platform Interrupt Source Information (MADT Type 8 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Platform_Int_Srcs_Information {
	list_entry_t(__subsystem_ACPI_MADT_Platform_Int_Srcs_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Platform_Int_Srcs_Information_t;

/*
 * MADT Local x2APIC Information (MADT Type 9 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Local_x2APIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned long	x2apic_id;
	bool				is_enabled;
	unsigned int	acpi_processor_uid;
	list_entry_t(__subsystem_ACPI_MADT_Local_x2APIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Local_x2APIC_Information_t;

/*
 * MADT Local x2APIC NMI Information (MADT Type 10 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Local_x2APIC_NMI_Information {
	list_entry_t(__subsystem_ACPI_MADT_Local_x2APIC_NMI_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Local_x2APIC_NMI_Information_t;

/*
 * MADT GIC Interrupt Information (MADT Type 11 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_GIC_Interrupt_Information {
	phys_addr_t	 	physbaseaddr;
	phys_addr_t	 	parked_address;
	phys_addr_t		gicv_physbaseaddr;
	phys_addr_t		gich_physbaseaddr;
	phys_addr_t		gicr_physbaseaddr;
	unsigned int 	cpu_iface_number;
	unsigned int 	acpi_processor_uid;
	unsigned int 	flags;
	unsigned int 	parking_protocol_version;
	unsigned int 	gsiv;
	unsigned int	vgic_interrupt;
	unsigned long	mpidr;
	unsigned char	power_efficiency_class;
	unsigned short	spe_overflow_interrupt;
	unsigned short	trbe_interrupt;
	list_entry_t(__subsystem_ACPI_MADT_GIC_Interrupt_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_GIC_Interrupt_Information_t;

/*
 * MADT GIC Distributer Information (MADT Type 12 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_GIC_Distributer_Information {
	phys_addr_t	 	physbaseaddr;
	unsigned int 	gic_id;
	unsigned char	gic_version;
	unsigned int 	global_vector_base;
	list_entry_t(__subsystem_ACPI_MADT_GIC_Distributer_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_GIC_Distributer_Information_t;

/*
 * MADT GIC MSI Frame Information (MADT Type 13 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_GIC_MSI_Frame_Information {
	phys_addr_t	 	physbaseaddr;
	unsigned int 	msi_frame_id;
	unsigned int 	flags;
	unsigned short	spi_base;
	unsigned short	spi_count;
	list_entry_t(__subsystem_ACPI_MADT_GIC_MSI_Frame_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_GIC_MSI_Frame_Information_t;

/*
 * MADT GIC MSI Frame Information (MADT Type 14 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_GIC_Redistributer_Information {
	phys_addr_t	 	physbaseaddr;
	unsigned int 	length;
	list_entry_t(__subsystem_ACPI_MADT_GIC_Redistributer_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_GIC_Redistributer_Information_t;

/*
 * MADT GIC Translator Information (MADT Type 15 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_GIC_Translator_Information {
	phys_addr_t	 	physbaseaddr;
	unsigned int 	gic_its_id;
	list_entry_t(__subsystem_ACPI_MADT_GIC_Translator_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_GIC_Translator_Information_t;

/*
 * MADT MultiProcessor Wakeup Information (MADT Type 16 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_MultiProcessor_Wakeup_Information {
	phys_addr_t	 	physbaseaddr;
	unsigned int 	mailbox_version;
	list_entry_t(__subsystem_ACPI_MADT_MultiProcessor_Wakeup_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_MultiProcessor_Wakeup_Information_t;

/*
 * MADT Core PIC Information (MADT Type 17 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Core_PIC_Information {
	unsigned int 	acpi_processor_id;
	unsigned int 	physical_processor_id;
	unsigned int 	flags;
	list_entry_t(__subsystem_ACPI_MADT_Core_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Core_PIC_Information_t;

/*
 * MADT Legacy I/O PIC Information (MADT Type 18 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Legacy_IO_PIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned short	length;
	unsigned short	cascade_vector;
	unsigned long	cascade_mapping;
	list_entry_t(__subsystem_ACPI_MADT_Legacy_IO_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Legacy_IO_PIC_Information_t;

/*
 * MADT HyperTransport PIC Information (MADT Type 19 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_HyperTransport_PIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned short	length;
	unsigned long	cascade_vector;
	list_entry_t(__subsystem_ACPI_MADT_HyperTransport_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_HyperTransport_PIC_Information_t;

/*
 * MADT Extended I/O PIC Information (MADT Type 20 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Extended_IO_PIC_Information {
	unsigned char	cascade_vector;
	unsigned char	node;
	unsigned long	node_map;
	list_entry_t(__subsystem_ACPI_MADT_Extended_IO_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Extended_IO_PIC_Information_t;

/*
 * MADT MSI PIC Information (MADT Type 21 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_MSI_PIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned int	start;
	unsigned int	count;
	list_entry_t(__subsystem_ACPI_MADT_MSI_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_MSI_PIC_Information_t;

/*
 * MADT Bridge IO PIC Information (MADT Type 22 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_Bridge_IO_PIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned int	length;
	unsigned int	hwid;
	unsigned int	gsi_base;
	list_entry_t(__subsystem_ACPI_MADT_Bridge_IO_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_Bridge_IO_PIC_Information_t;

/*
 * MADT LPC PIC Information (MADT Type 23 APIC_SIG_MADT table)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_ACPI_MADT_LPC_PIC_Information {
	phys_addr_t		physbaseaddr;
	unsigned int	length;
	unsigned short	cascade_vector;
	list_entry_t(__subsystem_ACPI_MADT_LPC_PIC_Information)	list_entry;
	const __subsystem_ACPI_subtable_t	*	ACPI_table;	/* The ACPI MADT table in the ACPI namespace */
} __subsystem_ACPI_MADT_LPC_PIC_Information_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_TABLE_MADT_H__ */
