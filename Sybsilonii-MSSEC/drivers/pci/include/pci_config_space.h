
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_config_space.h                                                              **
 **  Description: This header file defines PCI Configuration Spaces both type 0 and type 1.       **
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
#if !defined ( __SYBSILONII_BUS_PCI_CONFIGURATION_SPACE_H__ )
#define __SYBSILONII_BUS_PCI_CONFIGURATION_SPACE_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include "pci_types.h"
#include "pci_capabilities.h"

/* ------------------------------------------------------------------------------------------------- */

/* Legacy PCI Configuration Space Access Mechanisms Type 1 and 2.
 */

#define PCI_MODE1_ADDRESS_REGISTER	0x0cf8
#define PCI_MODE1_DATA_REGISTER		0x0cfc
#define PCI_MODE1_ENABLE				0x80000000ul

#define PCI_MODE2_FORWARD_REGISTER	0x0cfa
#define PCI_MODE2_ENABLE				0x0cf8	

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct bus_pci_command {
	uint8_t iospace_enable							:	1;	/* I/O Space Enable [00:00] RW */
	uint8_t memspace_enable							:	1;	/* Memory Space Enable [01:01] RW */
	uint8_t bus_master_enable						:	1;	/* Bus Master Enable [02:02] RW */
	uint8_t special_cycle_enable					:	1;	/* Special Cycle Enable [03:03] RO */
	uint8_t memory_write_and_invalidate			:	1;	/* Memory Write and Invalidate [04:04] RO */
	uint8_t vga_palette_snoop						:	1;	/* VGA Palette Snoop [05:05] RO */
	uint8_t parity_error_response					:	1;	/* Parity Error Response [06:06] RW */
	uint8_t idsel_stepping_wait_cycle_ctrl		:	1;	/* IDSEL Stepping/Wait Cycle Control [07:07] RO */
	uint8_t serrn_enable								:	1;	/* SERR# Enable [08:08] RW */
	uint8_t fast_back2back_transaction_enable	:	1;	/* Fast Back-to-Back Transactions Enable [09:09] RO */
	uint8_t interrupt_disable						:	1;	/* Interrupt Disable [10:10] RW */
	uint8_t rsvdp										:	5;	/* Reserved (Zero) */
} bus_pci_command_t;

_Static_assert_struct_sizeof(bus_pci_command_t, sizeof(bus_pci_command_value_t));

typedef struct bus_pci_status {
	uint8_t immediate_readiness					:	1;	/* Immediate Readiness [00:00] RO */
	uint8_t RsvdZ_0									:	2;	/* Reserved (Zero) [01:02] RO */
	uint8_t interrupt_status						:	1;	/* Interrupt Status [03:03] RO */
	uint8_t capabilities_list						:	1;	/* Capabilities List [04:04] RO */
	uint8_t _66mhz_capable							:	1;	/* 66 MHz Capable [05:05] RO */
	uint8_t RsvdZ_1									:	1;	/* Reserved (Zero) [06:06] RO */
	uint8_t fast_back2back_transaction_enable	:	1;	/* Fast Back-to-Back Transactions Capable [07:07] RO */
	uint8_t master_data_parity_error				:	1;	/* Master Data Parity Error [08:08] RW1C */
	uint8_t devsel_timing							:	2; /* DEVSEL Timing [09:10] RO */
	uint8_t signaled_target_abort					:	1; /* Signaled Target Abort [11:11] RW1C */
	uint8_t received_target_abort					:	1; /* Received Target Abort [12:12] RW1C */
	uint8_t received_master_abort					:	1; /* Received Master Abort [13:13] RW1C */
	uint8_t signaled_system_error					:	1; /* Signaled System Error [14:14] RW1C */
	uint8_t detected_parity_error					:	1; /* Detected Parity Error [15:15] RW1C */
} bus_pci_status_t;

_Static_assert_struct_sizeof(bus_pci_status_t, sizeof(uint16_t));

typedef struct bus_pci_secondary_status {
	uint8_t RsvdZ_0									:	5;	/* Reserved (Zero) [00:04] RO */
	uint8_t _66mhz_capable							:	1;	/* 66 MHz Capable [05:05] RO */
	uint8_t RsvdZ_1									:	1;	/* Reserved (Zero) [06:06] RO */
	uint8_t fast_back2back_transaction_enable	:	1;	/* Fast Back-to-Back Transactions Capable [07:07] RO */
	uint8_t master_data_parity_error				:	1;	/* Master Data Parity Error [08:08] RW1C */
	uint8_t devsel_timing							:	2; /* DEVSEL Timing [09:10] RO */
	uint8_t signaled_target_abort					:	1; /* Signaled Target Abort [11:11] RW1C */
	uint8_t received_target_abort					:	1; /* Received Target Abort [12:12] RW1C */
	uint8_t received_master_abort					:	1; /* Received Master Abort [13:13] RW1C */
	uint8_t signaled_system_error					:	1; /* Signaled System Error [14:14] RW1C */
	uint8_t detected_parity_error					:	1; /* Detected Parity Error [15:15] RW1C */
} bus_pci_secondary_status_t;

_Static_assert_struct_sizeof(bus_pci_secondary_status_t, sizeof(uint16_t));

typedef struct bus_pci_class_code {
	uint8_t programming_interface;	/* Programming Interface [0:7] RO */
	uint8_t subclass_code;				/* Subclass Code [8:15] RO */
	uint8_t baseclass_code;				/* Baseclass Code [16:23] RO */
} bus_pci_class_code_t;

_Static_assert_struct_layout(bus_pci_class_code_t, programming_interface, 0x00);
_Static_assert_struct_layout(bus_pci_class_code_t, subclass_code, 0x01);
_Static_assert_struct_layout(bus_pci_class_code_t, baseclass_code, 0x02);
_Static_assert_struct_sizeof(bus_pci_class_code_t, 3 * sizeof(uint8_t));

typedef struct bus_pci_bist {
	uint8_t completion_code	: 4;	/* Completion Code [0:3] RO */
	uint8_t RsvdP				: 2;	/* Reserved and Preserved [4:5] RO */
	uint8_t start				: 1;	/* Start [6:6] RW/RO (based on @bist_capable below) */
	uint8_t bist_capable		: 1;	/* BIST Capable [7:7] HwInit */
} bus_pci_bist_t;

_Static_assert_struct_sizeof(bus_pci_bist_t, sizeof(uint8_t));

typedef struct bus_pci_header_type {
	uint8_t header_layout	: 7;	/* Header Type [0:6] RO */
	uint8_t multi_function	: 1;	/* Multi-Function Device [7:7] RO */
} bus_pci_header_type_t;

_Static_assert_struct_sizeof(bus_pci_header_type_t, sizeof(bus_pci_header_type_value_t));

typedef uint32_t bus_pci_base_address_value_t;

typedef struct bus_pci_base_address_register {
	uint8_t	memory_space_indicator	: 1;	/* Memory Space Indicator [00:00] RO */
	uint8_t	memory_type					: 1;	/* Memory Type [01:02] RO */
	uint8_t	prefetchable				: 1;	/* Prefetchable [03:03] RO */
	uint32_t	base_address				: 28;	/* Base Address [04:31] RW/RO */
} bus_pci_base_address_register_t;

_Static_assert_struct_sizeof(bus_pci_base_address_register_t, sizeof(uint32_t));

typedef struct bus_pci_expansion_rom_base_address {
	uint8_t	enable					: 1;	/* Expansion ROM Enable [00:00] RO/RW */
	uint8_t	validation_status		: 3;	/* Expansion ROM Validation Status [01:03] HwInit/ROS */
	uint8_t	validation_details	: 4;	/* Expansion ROM Validation Details [04:07] HwInit/ROS/RsvdP */
	uint8_t	RsvdP						: 3;	/* Reserved and Preserved [08:10] */
	uint32_t	base_address			: 21;	/* Expansion ROM Base Address [11:31] RW/RO */
} bus_pci_expansion_rom_base_address_t;

_Static_assert_struct_sizeof(bus_pci_expansion_rom_base_address_t, sizeof(uint32_t));

typedef struct bus_pci_type_0_configuration_header {

	bus_pci_vendor_id_t		vendor_id;			/* Vendor ID Register [Offset 00h] */
	bus_pci_device_id_t		device_id;			/* Device ID Register [Offset 02h] */

	bus_pci_command_t			command;				/* Command Register [Offset 04h] */
	bus_pci_status_t			status;				/* Status Register [Offset 06h] */
	bus_pci_revision_t		revision_id;		/* Revision ID Register [Offset 08h] */
	bus_pci_class_t			class_code;			/* Class Code Register [Offset 09h] */
	uint8_t						cacheline_size;	/* Cache Line Size Register [Offset 0Ch] */
	uint8_t						latency_timer;		/* Latency Timer Register [Offset 0Dh] */
	bus_pci_header_type_t	header_type;		/* Header Type Register [Offset 0Eh] */
	bus_pci_bist_t				bist;					/* BIST Register [Offset 0Fh] */

	union {
		uint32_t	base_address_registers_32bit[6];	/* 6 x 32bit Address Registers (BARs) 0-5 [Offsets 010-027h] */
		uint64_t	base_address_registers_64bit[3];	/* 3 x 64bit Base Address Registers (BARs) 0-2 [Offsets 010-027h] */
	};

	uint32_t	cardbus_cis_pointer;				/* Cardbus CIS Pointer [Offset 028h] */
	uint16_t	subsystem_vendor_id;				/* Subsystem Vendor Id [Offset 02Ch] */
	uint16_t	subsystem_id;						/* Subsystem Id [Offset 02Eh] */

	bus_pci_expansion_rom_base_address_t	expansion_rom_base_address;	/* Expansion ROM Base Address [Offset 030h] */

	uint32_t	capabilities_pointer[2];			/* Capabilities Pointer [Offset 034h] */

	uint8_t	interrupt_line;					/* Interrupt Line Register [Offset 3Ch] */
	uint8_t	interrupt_pin;						/* Interrupt Pin Register [Offset 3Dh] */

	uint8_t	min_gnt;
	uint8_t	max_lat;

} bus_pci_type_0_configuration_header_t;

_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, vendor_id, 							0x00);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, device_id, 							0x02);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, command, 								0x04);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, status, 								0x06);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, revision_id, 						0x08);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, class_code, 							0x09);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, cacheline_size, 					0x0C);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, latency_timer,					 	0x0D);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, header_type, 						0x0E);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, bist, 									0x0F);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, base_address_registers_32bit, 	0x10);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, base_address_registers_64bit, 	0x10);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, cardbus_cis_pointer, 				0x28);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, subsystem_vendor_id, 				0x2C);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, subsystem_id, 						0x2E);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, expansion_rom_base_address, 	0x30);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, capabilities_pointer, 			0x34);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, interrupt_line, 					0x3C);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, interrupt_pin, 						0x3D);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, min_gnt, 								0x3E);
_Static_assert_struct_layout(bus_pci_type_0_configuration_header_t, max_lat, 								0x3F);
_Static_assert_struct_sizeof(bus_pci_type_0_configuration_header_t, 64);

typedef struct bus_pci_type_1_configuration_header {

	bus_pci_vendor_id_t		vendor_id;					/* Vendor ID Register [Offset 00h] */
	bus_pci_device_id_t		device_id;					/* Device ID Register [Offset 02h] */

	bus_pci_command_t			command;						/* Command Register [Offset 04h] */
	bus_pci_status_t			status;						/* Status Register [Offset 06h] */
	bus_pci_revision_t		revision_id;				/* Revision ID Register [Offset 08h] */
	bus_pci_class_t			class_code;					/* Class Code Register [Offset 09h] */

	uint8_t						cacheline_size;			/* Cache Line Size Register [Offset 0Ch] */
	uint8_t						primary_latency_timer;	/* Primary Latency Timer Register [Offset 0Dh] */
	bus_pci_header_type_t	header_type;				/* Header Type Register [Offset 0Eh] */
	bus_pci_bist_t				bist;							/* BIST Register [Offset 0Fh] */

	union {
		uint32_t	base_address_registers_32bit[2];	/* 2 x 32bit Address Registers (BARs) 0-1 [Offsets 010-027h] */
		uint64_t	base_address_registers_64bit;		/* 1 x 64bit Base Address Registers (BAR) 0 [Offsets 010-027h] */
	};

	uint8_t	primary_bus_number;			/* Primary Bus Number [Offset 018h] */
	uint8_t	secondary_bus_number;		/* Secondary Bus Number [Offset 019h] */
	uint8_t	subordinate_bus_number;		/* Subordinate Bus Number [Offset 01Ah] */
	uint8_t	secondary_latency_timer;	/* Secodndary Latency Timer [Offset 01Bh] */

	uint8_t	io_base;		/* I/O Base [Offset 01Ch] */
	uint8_t	io_limit;	/* I/O Limit [Offset 01Dh] */

	bus_pci_secondary_status_t	secondary_status;	/* Secondary Status [Offset 01Eh] */

	uint16_t	memory_base;	/* Memory Base [Offset 020h] */
	uint16_t	memory_limit;	/* Memory Base [Offset 022h] */

	uint16_t	prefetchable_memory_base;			/* Prefetchable Memory Base [Offset 024h] */
	uint16_t	prefetchable_memory_limit;			/* Prefetchable Memory Limit [Offset 026h] */
	uint32_t	prefetchable_base_upper_32bits;	/* Prefetchable Base Upper 32bits [Offset 028h] */
	uint32_t	prefetchable_limit_upper_32bits;	/* Prefetchable Base Upper 32bits [Offset 02Ch] */

	uint16_t	io_base_upper_16bits;	/* I/O Base Upper 16bits [Offset 030h] */
	uint16_t	io_base_limit_16bits;	/* I/O Base Upper 16bits [Offset 032h] */

	uint32_t	capabilities_pointer;	/* Capabilities Pointer [Offset 034h] */

	bus_pci_expansion_rom_base_address_t	expansion_rom_base_address;	/* Expansion ROM Base Address [Offset 038h] */

	uint8_t	interrupt_line;	/* Interrupt Line [Offset 03Ch] */
	uint8_t	interrupt_pin;		/* Interrupt Pin [Offset 03Dh] */

	uint16_t	bridge_control;	/* Bridge Control [Offset 03Eh] */

} bus_pci_type_1_configuration_header_t;

_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, vendor_id, 								0x00);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, device_id, 								0x02);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, command, 									0x04);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, status, 									0x06);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, revision_id, 							0x08);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, class_code, 								0x09);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, cacheline_size, 						0x0C);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, primary_latency_timer, 				0x0D);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, header_type, 							0x0E);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, bist, 										0x0F);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, base_address_registers_32bit, 		0x10);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, base_address_registers_64bit, 		0x10);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, primary_bus_number, 					0x18);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, secondary_bus_number, 				0x19);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, subordinate_bus_number, 				0x1A);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, secondary_latency_timer, 			0x1B);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, io_base, 									0x1C);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, io_limit, 								0x1D);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, secondary_status, 						0x1E);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, memory_base, 							0x20);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, memory_limit, 							0x22);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, prefetchable_memory_base, 			0x24);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, prefetchable_memory_limit, 			0x26);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, prefetchable_base_upper_32bits, 	0x28);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, prefetchable_limit_upper_32bits,	0x2C);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, io_base_upper_16bits, 				0x30);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, io_base_limit_16bits, 				0x32);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, capabilities_pointer, 				0x34);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, expansion_rom_base_address, 		0x38);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, interrupt_line, 						0x3C);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, interrupt_pin, 							0x3D);
_Static_assert_struct_layout(bus_pci_type_1_configuration_header_t, bridge_control, 						0x3E);
_Static_assert_struct_sizeof(bus_pci_type_1_configuration_header_t, 64);

typedef struct bus_pci_expansion_ROM {
	bus_pci_vendor_id_t	vendor_id;	/* Vendor ID Register (Offset 00h) */
	bus_pci_device_id_t	device_id;	/* Device ID Register (Offset 02h) */
	uint16_t	VPD_ptr;
	uint16_t	data_length;
	uint8_t	data_revision;
	bus_pci_interface_t	interface;			/* the class reg is 24-bits */
	bus_pci_subclass_t		PCI_subclass;		/* in little endian */
	bus_pci_class_t			PCI_class;
	uint16_t				length;				/* code length / 512 byte */
	uint16_t				revision;			/* code revision level */
	uint8_t				code_type;			/* type of code */
	uint8_t				indicator;
	uint16_t				reserved;
	/* Actual data. */
	uint8_t	data[];
} bus_pci_expansion_ROM_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern uint8_t __bus_pci_legacy_type0_cfgspace_read_8bits (unsigned int segment, unsigned int bus, unsigned int device,
																			  unsigned int function, unsigned long offset);
extern uint16_t __bus_pci_legacy_type0_cfgspace_read_16bits (unsigned int segment, unsigned int bus, unsigned int device,
																				 unsigned int function, unsigned long offset);
extern uint32_t __bus_pci_legacy_type0_cfgspace_read_32bits (unsigned int segment, unsigned int bus, unsigned int device,
																				 unsigned int function, unsigned long offset);

extern uint8_t __bus_pci_legacy_type0_cfgspace_write_8bits (unsigned int segment, unsigned int bus, unsigned int device,
																			  unsigned int function, unsigned long offset, uint8_t value);
extern uint16_t __bus_pci_legacy_type0_cfgspace_write_16bits (unsigned int segment, unsigned int bus, unsigned int device,
																				 unsigned int function, unsigned long offset, uint16_t value);
extern uint32_t __bus_pci_legacy_type0_cfgspace_write_32bits (unsigned int segment, unsigned int bus, unsigned int device,
																				 unsigned int function, unsigned long offset, uint32_t value);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BUS_PCI_CONFIGURATION_SPACE_H__ */
