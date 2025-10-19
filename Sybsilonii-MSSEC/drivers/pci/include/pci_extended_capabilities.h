
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_extended_capabilities.h                                                     **
 **  Description: This header file defines PCI Extended Capabilities Structures.                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  PCI Express Extended Capability registers are located in Configuration Space at offsets 256  **
 **  or greater as shown in or in the Root Complex Register Block (RCRB). These registers when    **
 **  located in the Configuration Space are accessible using only the PCI Express Enhanced Confi- **
 **  -guration Access Mechanism (ECAM).                                                           **
 **  PCI Express Extended Capability structures are allocated using a linked list of optional or  **
 **  required PCI Express Extended Capabilities following a format resembling PCI Capability str- **
 **  -uctures. The first DWORD of the Capability structure identifies the Capability and version  **
 **  and points to the next Capability.                                                           **
 **                                                                                               **
 **  NOTE: Extended Capabilities in Configuration Space always begin at offset 100h with a PCI    **
 **        Express Extended Capability header (bus_pci_extended_capability_header_t).             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **    PCI Express (PCIe) is a high-speed, serial computer bus invented originally by Intel®. The **
 ** standard itself is now designed by the PCI-SIG organization to replace legacy parallel PCI    **
 ** architecture. It operates on a point-to-point topology, where each device connects directly   **
 ** to the host through dedicated lanes.                                                          **
 ** The electrical specifications, including voltage levels, impedance, and timing margins, are   **
 ** defined by PCI-SIG to guarantee interoperability across platforms. Each lane consists of a    **
 ** pair of differential signaling paths, allowing simultaneous two-way communication at extreme- **
 ** -ly high speeds.                                                                              **
 **    PCI Express is engineered as a layered, high-speed serial interface that tightly integrat- **
 ** -es both hardware and software elements to enable efficient communication between a host sys- **
 *  -tem and peripheral devices. From a software perspective, PCIe maintains compatibility with   **
 ** legacy PCI programming models while introducing advanced features through its configuration   **
 ** and protocol layers. The transaction layer handles packet generation for memory, I/O, and co- **
 ** -nfiguration accesses, while the data link layer ensures reliable delivery using CRC checks   **
 ** and acknowledgment protocols. Software interacts with PCIe devices via memory-mapped I/O and  **
 ** standardized configuration space registers, enabling enumeration, resource allocation, and    **
 ** interrupt management. Extended capabilities such as MSI/MSI-X, Advanced Error Reporting (AER) **
 ** and Scalable I/O Virtualization (SIOV) enhance software control and flexibility of PCIe.      **
 **   Modern implementations scale from x1 to x16 lanes, with PCIe 6.0 offering up to 64 GT/s and **
 ** PCIe 7.0 pushing boundaries to 128 GT/s. Data is transmitted in packets through a layered pr- **
 ** -otocol stack, with distinct transaction, data link, and physical layers that handle routing, **
 ** reliability, and electrical signaling, respectively.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the PCI SIG specifications.                                                **
 **  The specifications and other documents are accessible to members at https://pcisig.com/      **
 **                                                                                               **
 **  The PCI Express (PCIe) specifications developed by the PCI Special Interest Group (PCI-SIG)  **
 **  define the architecture, protocols, electrical characteristics, and programming interfaces   **
 **  required for designing interoperable PCIe devices and systems.                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_BUS_PCI_EXTENDED_CAPABILITIES_H__ )
#define __SYBSILONII_BUS_PCI_EXTENDED_CAPABILITIES_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include "pci_types.h"

/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ PCI Express Extended Capability ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* bus_pci_extended_capability_header
 * All PCI Express Extended Capabilities begin with a PCI Express Extended Capability Header. */
typedef struct bus_pci_extended_capability_header {
	/* Extended Capability ID - Indicates the PCI Express Extended Capability structure.
	 * This field must return a Capability ID of 10h indicating that this is a PCI Express Capability structure. */
	uint16_t	extended_capability_id;			/* Capability ID [00:15] */
	/* Capability Version - This field is a PCI-SIG defined version number that indicates the version of the
	 * Capability structure present. */
	uint32_t	capability_version		: 4;	/* Capability ID [16:19] */
	/* Next Capability Pointer - This field contains the offset to the next PCI Extended Capability structure or 00h
	 * if no other elements exist in the linked list of Capabilities. */
	uint32_t	next_capability_pointer	: 12;	/* Next Capability Pointer [20:31] */
} bus_pci_extended_capability_header_t;

_Static_assert_struct_layout(bus_pci_extended_capability_header_t, extended_capability_id, 0);
_Static_assert_struct_sizeof(bus_pci_extended_capability_header_t, sizeof(uint32_t));

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BUS_PCI_EXTENDED_CAPABILITIES_H__ */
