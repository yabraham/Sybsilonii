
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi.h                                                          **
 **  Description: Master header file for Advanced Configuration and Power Interface (ACPI) and    **
 **               the ACPI Component Architecture (ACPICA) subsystem.                             **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <library/list.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __subsys_acpi_buffer {
	void				*	acpibuff_pointer;
	unsigned long 		acpibuff_length;
} __subsys_acpi_buffer_t;

typedef struct __subsys_acpi_package {
	void				*	acpipkg_elements;
	unsigned long 		acpipkg_count;
} __subsys_acpi_package_t;

typedef struct __subsys_acpi_string {
	char				*	acpistr_pointer;
	size_t				acpistr_length;
} __subsys_acpi_string_t;

typedef struct __subsys_acpi_reference {
	int					acpiref_type;
	void				*	acpiref_handle;
} __subsys_acpi_reference_t;

typedef struct __subsys_acpi_object_id {

	union {

		unsigned long long							id_numeric_value;	/* ACPI PNP ID as an integer value */

		struct {
			char										*	id_string;	/* the ACPI PNP object ID string */
			unsigned int 								id_length;	/* the number of characters in @objid_string including NULL */
		};

	};

	list_entry_t(__subsys_acpi_object_id)		id_entry;	/* list entry */

} __subsys_acpi_object_id_t;

typedef void __subsystem_ACPI_table_t;
typedef void __subsystem_ACPI_subtable_t;
typedef void* __subsys_acpi_handle_t;
typedef void __subsys_acpi_object_t;
typedef void* __subsys_acpi_object_type_t;

/*
 * struct __subsystem_ACPI_descriptor - ACPI subsystem descriptor.
 * ------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_ACPI_descriptor {
	const void		*	acpi_rsdp;		/* The virtual base address of the ACPI tables */
	unsigned char		acpi_major_version;		/* Major version of the ACPI specification */
	unsigned char		acpi_minor_version;		/* Minor version of the ACPI specification */
	unsigned int		acpi_acpica_version;		/* The version of the Intel(R) ACPI-CA library */
	unsigned long		acpi_timer_resolution;
	unsigned long		acpi_debug_level;
	unsigned long		acpi_debug_layer;
} __subsystem_ACPI_descriptor_t;

enum {
	__subsystem_ACPI_IRQ_MODEL_PIC	= 0,
	__subsystem_ACPI_IRQ_MODEL_APIC	= 1,
	__subsystem_ACPI_IRQ_MODEL_SAPIC	= 2,
};

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_H__ */
