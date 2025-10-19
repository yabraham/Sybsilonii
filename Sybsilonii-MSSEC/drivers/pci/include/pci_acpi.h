
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    drivers/pci/pci_acpi.h                                                          **
 **  Description: PCI-specific ACPI interfaces and methods as well as related ACPI utilities.     **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_PCI_ACPI_H__ )
#define __SYBSILONII_SUBSYSTEMS_PCI_ACPI_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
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
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __bus_pci_acpi_evaluate_SEG
 * Description   : Execute the PCI Segment Group (_SEG) method which used to identify the PCI segment group that
 *                 a particular PCI device belongs to.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes         : The _SEG method allows to associate devices with the correct segment, ensuring proper
 *                 enumeration and configuration, esp. in platforms with multiple PCIe root ports or host bridges
 *                 where each segment may have its own ECAM (Enhanced Configuration Access Mechanism) region.
 ******************************************************************************************************************/

extern status_t __bus_pci_acpi_evaluate_SEG (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
															unsigned int* OUT out_segment);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_PCI_ACPI_H__ */
