
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_types.h                                                                     **
 **  Description: This is the header file defines some PCI_TYPES-specific types.                  **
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
#if !defined ( __SYBSILONII_BUS_PCI_TYPES_H__ )
#define __SYBSILONII_BUS_PCI_TYPES_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>

/* ------------------------------------------------------------------------------------------------- */

typedef uint8_t bus_pci_header_type_value_t;

typedef uint16_t bus_pci_vendor_id_t;
typedef uint16_t bus_pci_device_id_t;

typedef uint16_t bus_pci_command_value_t;
typedef uint16_t bus_pci_status_value_t;

typedef uint8_t bus_pci_class_t[3];
typedef uint8_t bus_pci_subclass_t;
typedef uint8_t bus_pci_interface_t;
typedef uint8_t bus_pci_revision_t;

typedef uint8_t bus_pci_interrupt_latency_t;
typedef uint8_t bus_pci_interrupt_grant_t;
typedef uint8_t bus_pci_interrupt_pin_t;
typedef uint8_t bus_pci_interrupt_line_t;

typedef uint8_t bus_pci_power_state_t;

/* Based on the PCI Express Specifications */
typedef enum bus_pcie_link_width {
	PCIe_Link_x1		= 0x01,
	PCIe_Link_x2		= 0x02,
	PCIe_Link_x4		= 0x04,
	PCIe_Link_x8		= 0x08,
	PCIe_Link_x12		= 0x0C,
	PCIe_Link_x16		= 0x10,
	PCIe_Link_x32		= 0x20,
	PCIe_Link_Unknown	= 0xFF,
} bus_pcie_link_width_t;

/* Based on the PCI Hotplug Specifications */
typedef enum bus_pci_bus_speed {
	PCI_Speed_33MHz				= 0x00,
	PCI_Speed_66MHz				= 0x01,
	PCI_Speed_66MHz_PCIX			= 0x02,
	PCI_Speed_100MHz_PCIX		= 0x03,
	PCI_Speed_133MHz_PCIX		= 0x04,
	PCI_Speed_66MHz_PCIX_ECC	= 0x05,
	PCI_Speed_100MHz_PCIX_ECC	= 0x06,
	PCI_Speed_133MHz_PCIX_ECC	= 0x07,
	PCI_Speed_66MHz_PCIX_266	= 0x09,
	PCI_Speed_100MHz_PCIX_266	= 0x0a,
	PCI_Speed_133MHz_PCIX_266	= 0x0b,
	AGP_Unknown						= 0x0c,
	AGP_1X							= 0x0d,
	AGP_2X							= 0x0e,
	AGP_4X							= 0x0f,
	AGP_8X							= 0x10,
	PCI_Speed_66MHz_PCIX_533	= 0x11,
	PCI_Speed_100MHz_PCIX_533	= 0x12,
	PCI_Speed_133MHz_PCIX_533	= 0x13,
	PCIE_Speed_2_5GT				= 0x14,
	PCIE_Speed_5_0GT				= 0x15,
	PCIE_Speed_8_0GT				= 0x16,
	PCI_Speed_Unknown				= 0xff,
} bus_pci_bus_speed_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BUS_PCI_TYPES_H__ */
