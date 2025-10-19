
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_capabilities.h                                                              **
 **  Description: This header file defines PCI Capabilities Structures.                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  PCI Express defines a Capability structure in PCI-compatible Configuration Space (first 256  **
 **  bytes). This structure allows identification of a PCI Express device Function and indicates  **
 **  support for new PCI Express features. Every PCI Express device Function requires a Capabil-  **
 **  -ity structure.                                                                              **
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
#if !defined ( __SYBSILONII_BUS_PCI_CAPABILITIES_H__ )
#define __SYBSILONII_BUS_PCI_CAPABILITIES_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include "pci_types.h"

/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                        _                                  ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ PCI Express Capability ░░░▒▒▓█  |                                                   //
 //  V                                          V                                 ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* bus_pci_capability_header
 * All PCI Express Capabilities begin with a PCI Express Capability Header. */
typedef struct bus_pci_capability_header {
	/* Capability ID - Indicates the PCI Express Capability structure.
	 * This field must return a Capability ID of 10h indicating that this is a PCI Express Capability structure. */
	uint8_t	capability_id;					/* Capability ID [00:07] */
	/* Next Capability Pointer - This field contains the offset to the next PCI Capability structure or 00h if no other elements exist
	 * in the linked list of Capabilities. */
	uint8_t	next_capability_pointer;	/* Next Capability Pointer [08:15] */
} bus_pci_capability_header_t;

_Static_assert_struct_layout(bus_pci_capability_header_t, capability_id,				 0);
_Static_assert_struct_layout(bus_pci_capability_header_t, next_capability_pointer, 0x1);
_Static_assert_struct_sizeof(bus_pci_capability_header_t, sizeof(uint16_t));

/* PCI Express Capabilities Register (Offset 02h)
 * The PCI Express Capabilities Register identifies PCI Express device Function type and associated capabilities.
 */
typedef struct bus_pci_capability_register {
	/* Capability Version - Indicates PCI-SIG defined PCI Express Capability structure version number. */
	uint16_t	capability_version			: 4;	/* Capability Version [00:03] RO */
	/*
	 * Device/Port Type - Indicates the specific type of this PCI Express Function. Note that different
	 * Functions in a Multi-Function Device can generally be of different types.
	 *
	 * Defined encodings for Functions that implement a Type 00h PCI Configuration Space header are:
	 * 0000b PCI Express Endpoint
	 * 0001b Legacy PCI Express Endpoint
	 * 1001b RCiEP
	 * 1010b Root Complex Event Collector
	 *
	 * Defined encodings for Functions that implement a Type 01h PCI Configuration Space header are:
	 * 0100b Root Port of PCI Express Root Complex
	 * 0101b Upstream Port of PCI Express Switch
	 * 0110b Downstream Port of PCI Express Switch
	 * 0111b PCI Express to PCI/PCI-X Bridge
	 * 1000b PCI/PCI-X to PCI Express Bridge */
	uint16_t	device_port_type				: 4;	/* Device/Port Type [04:07] RO */
	/*
	 * Slot Implemented - When Set, this bit indicates that the Link associated with this Port is connected to a
	 * slot (as compared to being connected to a system-integrated device or being disabled). */
	uint16_t	slot_implemented				: 1;	/* Slot Implemented [08:08] HwInit */
	/*
	* Interrupt Message Number - This field indicates which MSI/MSI-X vector is used for the interrupt
	* message generated in association with any of the status bits of this Capability structure.
	* For MSI, the value in this field indicates the offset between the base Message Data and the interrupt
	* message that is generated. Hardware is required to update this field so that it is correct if the number of
	* MSI Messages assigned to the Function changes when software writes to the Multiple Message Enable
	* field in the Message Control Register for MSI.
	* For MSI-X, the value in this field indicates which MSI-X Table entry is used to generate the interrupt
	* message. The entry must be one of the first 32 entries even if the Function implements more than 32
	* entries. For a given MSI-X implementation, the entry must remain constant. */
	uint16_t	interrupt_message_number	: 5;	/* Interrupt Message Number [09:13] RO */
	/*
	 * Undefined - The value read from this bit is undefined. In previous versions of this specification, this bit
	 * was used to indicate support for TCS Routing. System software should ignore the value read from this
	 * bit. System software is permitted to write any value to this bit. */
	uint16_t	undefined						: 1;	/* Undefined [14:14] RO */
	/*
	 * Flit Mode Supported – When Set, indicates support for Flit Mode. Must be Set by all implementations
	 * that support Flit Mode. Must be Clear by implementations that do not support Flit Mode. */
	uint16_t	flit_mode_supported			: 1;	/* Flit Mode Supported [15:15] HwInit */
} bus_pci_capability_register_t;

_Static_assert_struct_sizeof(bus_pci_capability_register_t, sizeof(uint16_t));

/* Device Capabilities Register (Offset 04h)
 * The Device Capabilities Register identifies PCI Express device Function specific capabilities.
 */
typedef struct bus_pci_device_capabilities_register {
	/*
	 * Max_Payload_Size Supported - This field indicates the maximum payload size that the Function can
	 * support for TLPs.
	 * If the Rx_MPS_Fixed bit is Set, the Function's Rx_MPS_Limit is fixed with the value indicated by this
	 * (Max_Payload_Size Supported) field. Otherwise, the Rx_MPS_Limit is determined by the
	 * Max_Payload_Size field (the "MPS setting") in one or more Functions.
	 *
	 * Defined encodings are:
	 * 000b 128 bytes max payload size
	 * 001b 256 bytes max payload size
	 * 010b 512 bytes max payload size
	 * 011b 1024 bytes max payload size
	 * 100b 2048 bytes max payload size
	 * 101b 4096 bytes max payload size
	 * 110b Reserved
	 * 111b Reserved */
	uint32_t	max_payload_size_supported			: 3;	/* Max Payload Size Supported */
	/*
	 * Phantom Functions Supported - This field indicates the support for use of unclaimed Function Numbers
	 * to extend the number of outstanding transactions allowed by logically combining unclaimed Function
	 * Numbers (called Phantom Functions) with the Tag identifier.
	 *
	 * Defined encodings are:
	 * 00b No Function Number bits are used for Phantom Functions. Multi-Function Devices are
	 *	    permitted to implement up to 8 independent Functions.
	 * 01b The most significant bit of the Function number in Requester ID is used for Phantom
	 *     Functions; a Multi-Function Device is permitted to implement Functions 0-3. Functions 0, 1, 2,
	 *     and 3 are permitted to use Function Numbers 4, 5, 6, and 7 respectively as Phantom Functions.
	 * 10b The two most significant bits of Function Number in Requester ID are used for Phantom
	 *     Functions; a Multi-Function Device is permitted to implement Functions 0-1. Function 0 is
	 *     permitted to use Function Numbers 2, 4, and 6 for Phantom Functions. Function 1 is
	 *     permitted to use Function Numbers 3, 5, and 7 as Phantom Functions.
	 * 11b All 3 bits of Function Number in Requester ID used for Phantom Functions. The device
	 *     must have a single Function 0 that is permitted to use all other Function Numbers as
	 *     Phantom Functions. */
	uint32_t	phantom_functions_supported		: 2;	/* Phantom Functions Supported */
	/*
	 * Extended Tag Field Supported - This bit, in combination with the 10-Bit Tag Requester Supported bit
	 * and the 14-Bit Tag Requester Supported bit, indicates the maximum supported size of the Tag field as a
	 * Requester.
	 *
	 * Defined encodings are:
	 * 0b 5-bit Tag Requester capability supported.
	 * 1b 8-bit Tag Requester capability supported. */
	uint32_t	extended_tag_field_supported		: 1;	/* Extended Tag Field Supported */
	/*
	 * Endpoint L0s Acceptable Latency - This field indicates the acceptable total latency that an Endpoint can
	 * withstand due to the transition from L0s state to the L0 state. It is essentially an indirect measure of the
	 * Endpoint’s internal buffering.
	 *
	 * Defined encodings are:
	 * 000b Maximum of 64 ns
	 * 001b Maximum of 128 ns
	 * 010b Maximum of 256 ns
	 * 011b Maximum of 512 ns
	 * 100b Maximum of 1 μs
	 * 101b Maximum of 2 μs
	 * 110b Maximum of 4 μs
	 * 111b No limit */
	uint32_t endpoint_l0s_acceptable_latency	: 3;	/* Endpoint L0s Acceptable Latency */
	/*
	 * Endpoint L1 Acceptable Latency - This field indicates the acceptable latency that an Endpoint can
	 * withstand due to the transition from L1 state to the L0 state. It is essentially an indirect measure of the
	 * Endpoint’s internal buffering.
	 *
	 * Defined encodings are:
	 * 000b Maximum of 1 μs
	 * 001b Maximum of 2 μs
	 * 010b Maximum of 4 μs
	 * 011b Maximum of 8 μs
	 * 100b Maximum of 32 μs
	 * 101b Maximum of 32 μs
	 * 110b Maximum of 64 μs
	 * 111b No limit */
	uint32_t	endpoint_l1s_acceptable_latency	: 3;	/* Endpoint L1s Acceptable Latency */
	uint32_t	undefined								: 3;	/* Undefined */
	/*
	 * Role-Based Error Reporting - When Set, this bit indicates that the Function implements the
	 * functionality originally defined in the Error Reporting ECN. */
	uint32_t	role_based_error_reporting			: 1;	/* Role-Based Error Reporting */
	/*
	 * ERR_COR Subclass Capable - When Set, this bit indicates that the Function supports the ERR_COR
	 * Subclass field in ERR_COR Messages, allowing different subclasses to be distinguished. */
	uint32_t err_cor_subclass_capable			: 1;	/* ERR_COR Subclass Capable */
	/*
	 * Rx_MPS_Fixed – When Set, the Function's Rx_MPS_Limit is fixed with the value indicated by the
	 * Max_Payload_Size Supported field. */
	uint32_t rx_mps_fixed							: 1;	/* Rx_MPS_Fixed */
	/*
	 * Captured Slot Power Limit Value (Upstream Ports only) - In combination with the Captured Slot Power
	 * Limit Scale value, specifies the upper limit on power available to the adapter. */
	uint32_t captured_slot_power_limit_value	: 8;	/* Captured Slot Power Limit Value */
	/*
	 * Captured Slot Power Limit Scale (Upstream Ports only) - Specifies the scale used for the Slot Power Limit Value.
	 * Range of Values:
	 * 00b 1.0x
	 * 01b 0.1x
	 * 10b 0.01x
	 * 11b 0.001x */
	uint32_t captured_slot_power_limit_scale	: 2;	/* Captured Slot Power Limit Scale */
	/*
	 * Function Level Reset Capability - A value of 1b indicates the Function supports the optional Function
	 * Level Reset mechanism. */
	uint32_t function_level_reset_capability	: 1;	/* Function Level Reset Capability */
	/*
	 * Mixed_MPS_Supported – When Set, the Function must have an implementation specific mechanism
	 * capable of supporting different MPS settings for different targets. */
	uint32_t mixed_mps_supported					: 1;	/* Mixed_MPS_Supported */
	uint32_t _RsvdP									: 2;
} bus_pci_device_capabilities_register_t;

_Static_assert_struct_sizeof(bus_pci_device_capabilities_register_t, sizeof(uint32_t));

/* Device Control Register (Offset 08h)
 * The Device Control Register controls PCI Express device specific parameters.
 */
typedef struct bus_pci_device_control_register {
	uint16_t	correctable_error_reporting_enable		: 1;	/* Correctable Error Reporting Enable */
	uint16_t	non_fatal_error_reporting_enable			: 1;	/* Non-Fatal Error Reporting Enable */
	uint16_t	fatal_error_reporting_enable				: 1;	/* Fatal Error Reporting Enable */
	uint16_t	unsupported_request_reporting_enable	: 1;	/* Unsupported Request Reporting Enable */
	uint16_t	enable_relaxed_ordering						: 1;	/* Enable Relaxed Ordering */
	uint16_t	max_payload_size								: 3;	/* Max_Payload_Size (MPS) */
	uint16_t	extended_tag_field_enable					: 1;	/* Extended Tag Field Enable */
	uint16_t	phantom_functions_enable					: 1;	/* Phantom Functions Enable */
	uint16_t	aux_power_pm_enable							: 1;	/* Aux Power PM Enable */
	uint16_t	enable_no_snoop								: 1;	/* Enable No Snoop */
	uint16_t	max_read_request_size						: 3;	/* Max_Read_Request_Size */
	uint16_t	bcfgrenable_ifunclvlreset					: 1;	/* Bridge Configuration Retry Enable / Initiate Function Level Reset */
} bus_pci_device_control_register_t;

_Static_assert_struct_sizeof(bus_pci_device_control_register_t, sizeof(uint16_t));

/* Device Status Register (Offset 0Ah)
 * The Device Status Register provides information about PCI Express device (Function) specific parameters.
 */
typedef struct bus_pci_device_status_register {
	uint16_t	correctable_error_detected				: 1;	/* Correctable Error Detected */
	uint16_t nonfatal_error_detected					: 1;	/* Non-Fatal Error Detected */
	uint16_t fatal_error_detected						: 1;	/* Fatal Error Detected */
	uint16_t unsupported_request_detected			: 1;	/* Unsupported Request Detected */
	uint16_t aux_power_detected						: 1;	/* AUX Power Detected */
	uint16_t transactions_pending						: 1;	/* Transactions Pending */
	uint16_t emergency_power_reduction_detected	: 1;	/* Emergency Power Reduction Detected */
	uint16_t _RsvdZ										: 9;
} bus_pci_device_status_register_t;

_Static_assert_struct_sizeof(bus_pci_device_status_register_t, sizeof(uint16_t));

/* Link Capabilities Register (Offset 0Ch)
 * The Link Capabilities Register identifies PCI Express Link specific capabilities.
 */
typedef struct bus_pci_link_capabilities_register {
	uint32_t	max_link_speed												: 4;	/* Max Link Speed */
	uint32_t	maximum_link_width										: 6;	/* Maximum Link Width */
	uint32_t	aspm_support												: 2;	/* ASPM Support */
	uint32_t	l0s_exit_latency											: 3;	/* L0s Exit Latency */
	uint32_t	l1_exit_latency											: 3;	/* L1 Exit Latency */
	uint32_t	clock_power_management									: 1;	/* Clock Power Management */
	uint32_t	surprise_down_error_Reporting_Capable				: 1;	/* Surprise Down Error Reporting Capable */
	uint32_t	data_link_layer_link_active_reporting_capable	: 1;	/* Data Link Layer Link Active Reporting Capable */
	uint32_t	link_bandwidth_notification_capability				: 1;	/* Link Bandwidth Notification Capability */
	uint32_t	aspm_optionality_compliance							: 1;	/* ASPM Optionality Compliance */
	uint32_t _RsvdP														: 1;
	uint8_t	port_number;
} bus_pci_link_capabilities_register_t;

_Static_assert_struct_layout(bus_pci_link_capabilities_register_t, port_number, 3);
_Static_assert_struct_sizeof(bus_pci_link_capabilities_register_t, sizeof(uint32_t));

/* Link Control Register (Offset 10h)
 * The Link Control Register controls PCI Express Link specific parameters.
 */
typedef struct bus_pci_link_control_register {
	uint16_t	aspm_control													: 2;	/* ASPM Control */
	uint16_t	ptm_propagation_delay_adaptation_interpretation_B	: 1;	/* PTM Propagation Delay Adaptation Interpretation B */
	uint16_t	read_completion_boundary									: 1;	/* Read Completion Boundary */
	uint16_t	link_disable													: 1;	/* Link Disable */
	uint16_t	retrain_link													: 1;	/* Retrain Link */
	uint16_t	common_clock_configuration									: 1;	/* Common Clock Configuration */
	uint16_t	extended_synch													: 1;	/* Extended Synch */
	uint16_t	enable_clock_power_management								: 1;	/* Enable Clock Power Management */
	uint16_t	hardware_autonomous_width_disable						: 1;	/* Hardware Autonomous Width Disable */
	uint16_t	link_bandwidth_management_interrupt_enable			: 1;	/* Link Bandwidth Management Interrupt Enable */
	uint16_t	link_autonomous_bandwidth_interrupt_enable			: 1;	/* Link Autonomous Bandwidth Interrupt Enable */
	uint16_t	sris_clocking													: 1;	/* SRIS Clocking */
	uint16_t	flit_mode_disable												: 1;	/* Flit Mode Disable */
	uint16_t	drs_signaling_control										: 2;	/* DRS Signaling Control */
} bus_pci_link_control_register_t;

_Static_assert_struct_sizeof(bus_pci_link_control_register_t, sizeof(uint16_t));

/* Link Status Register (Offset 12h)
 * The Link Status Register provides information about PCI Express Link specific parameters.
 */
typedef struct bus_pci_link_status_register {
	uint16_t	current_link_speed					: 1;	/* Current Link Speed */
	uint16_t	negotiated_link_width				: 1;	/* Negotiated Link Width */
	uint16_t	undefined								: 1;	/* Undefined */
	uint16_t	link_training							: 1;	/* Link Training */
	uint16_t	slot_clock_configuration			: 1;	/* Slot Clock Configuration */
	uint16_t	data_link_layer_link_active		: 1;	/* Data Link Layer Link Active */
	uint16_t	link_bandwidth_management_status	: 1;	/* Link Bandwidth Management Status */
	uint16_t	link_autonomous_bandwidth_status	: 1;	/* Link Autonomous Bandwidth Status */
} bus_pci_link_status_register_t;

_Static_assert_struct_sizeof(bus_pci_link_status_register_t, sizeof(uint16_t));

/* Slot Capabilities Register (Offset 14h)
 * The Slot Capabilities Register identifies PCI Express slot specific capabilities.
 */
typedef struct bus_pci_slot_capabilities_register {
	uint32_t	attention_button_present				: 1;	/* Attention Button Present */
	uint32_t	power_controller_present				: 1;	/* Power Controller Present */
	uint32_t	mrl_sensor_present						: 1;	/* MRL Sensor Present */
	uint32_t	attention_indicator_present			: 1;	/* Attention Indicator Present */
	uint32_t	power_indicator_present					: 1;	/* Power Indicator Present */
	uint32_t	hotplug_surprise							: 1;	/* Hot-Plug Surprise */
	uint32_t	hotplug_capable							: 1;	/* Hot-Plug Capable */
	uint32_t	slot_Power_limit_value					: 8;	/* Slot Power Limit Value */
	uint32_t	slot_Power_limit_scale					: 2;	/* Slot Power Limit Scale */
	uint32_t	electromechanical_interlock_present	: 1;	/* Electromechanical Interlock Present */
	uint32_t	no_command_completed_support			: 1;	/* No Command Completed Support */
	uint32_t	physical_slot_number						: 13;	/* Physical Slot Number */
} bus_pci_slot_capabilities_register_t;

_Static_assert_struct_sizeof(bus_pci_slot_capabilities_register_t, sizeof(uint32_t));

/* Slot Control Register (Offset 18h)
 * The Slot Control Register controls PCI Express Slot specific parameters.
 */
typedef struct bus_pci_slot_control_register {
	uint16_t	attention_button_pressed_enable			: 1;	/* Attention Button Pressed Enable */
	uint16_t	power_fault_detected_enable				: 1;	/* Power Fault Detected Enable */
	uint16_t	mrl_sensor_changed_enable					: 1;	/* MRL Sensor Changed Enable */
	uint16_t	presence_detect_changed_enable			: 1;	/* Presence Detect Changed Enable */
	uint16_t	command_completed_interrupt_enable		: 1;	/* Command Completed Interrupt Enable */
	uint16_t	hotplug_interrupt_enable					: 1;	/* Hot-Plug Interrupt Enable */
	uint16_t	attention_indicator_control				: 2;	/* Attention Indicator Control */
	uint16_t	power_indicator_control						: 2;	/* Power Indicator Control */
	uint16_t	power_controller_control					: 1;	/* Power Controller Control */
	uint16_t	electromechanical_interlock_control		: 1;	/* Electromechanical Interlock Control */
	uint16_t	data_link_layer_state_changed_enable	: 1;	/* Data Link Layer State Changed Enable */
	uint16_t	auto_slot_power_limit_disable				: 1;	/* Auto Slot Power Limit Disable */
	uint16_t	inband_pd_disable								: 1;	/* In-Band PD Disable */
	uint16_t	_RsvdP											: 1;	/* RsvdP */
} bus_pci_slot_control_register_t;

_Static_assert_struct_sizeof(bus_pci_slot_control_register_t, sizeof(uint16_t));

/* Slot Status Register (Offset 12h)
 * The Slot Status Register provides information about PCI Express Slot specific parameters.
 */
typedef struct bus_pci_slot_status_register {
	uint16_t	attention_button_pressed				: 1;	/* Attention Button Pressed */
	uint16_t	power_fault_detected						: 1;	/* Power Fault Detected */
	uint16_t	mrl_sensor_changed						: 1;	/* MRL Sensor Changed */
	uint16_t	presence_detect_changed					: 1;	/* Presence Detect Changed */
	uint16_t	command_completed							: 1;	/* Command Completed */
	uint16_t	mrl_sensor_state							: 1;	/* MRL Sensor State */
	uint16_t	presence_detect_state					: 1;	/* Presence Detect State */
	uint16_t	electromechanical_interlock_status	: 1;	/* Electromechanical Interlock Status */
	uint16_t	data_link_layer_state_changed			: 1;	/* Data Link Layer State Changed */
} bus_pci_slot_status_register_t;

_Static_assert_struct_sizeof(bus_pci_slot_status_register_t, sizeof(uint16_t));

/* Root Capabilities Register (Offset 1Eh)
 * The Root Capabilities Register identifies PCI Express Root Port specific capabilities.
 */
typedef struct bus_pci_root_capabilities_register {
	uint16_t configuration_rrs_software_visibility	: 1;	/* Configuration RRS Software Visibility */
	uint16_t _RsvdP											: 15;
} bus_pci_root_capabilities_register_t;

_Static_assert_struct_sizeof(bus_pci_root_capabilities_register_t, sizeof(uint16_t));

/* Root Control Register (Offset 1Ch)
 * The Root Control Register controls PCI Express Root Complex specific parameters.
 */
typedef struct bus_pci_root_control_register {
	uint16_t	system_error_on_correctable_error_enable		: 1;	/* System Error on Correctable Error Enable */
	uint16_t	system_error_on_non_fatal_error_Enable			: 1;	/* System Error on Non-Fatal Error Enable */
	uint16_t	system_error_on_fatal_error_enable				: 1;	/* System Error on Fatal Error Enable */
	uint16_t	pme_interrupt_enable									: 1;	/* PME Interrupt Enable */
	uint16_t	configuration_rrs_software_visibility_enable	: 1;	/* Configuration RRS Software Visibility Enable */
	uint16_t	no_nfm_subtree_below_this_root_port				: 1;	/* No NFM Subtree Below This Root Port */
} bus_pci_root_control_register_t;

_Static_assert_struct_sizeof(bus_pci_root_control_register_t, sizeof(uint16_t));

/* Root Status Register (Offset 20h)
 * The Root Status Register provides information about PCI Express device specific parameters.
 */
typedef struct bus_pci_root_status_register {
	uint16_t pme_requester_id;			/* PME Requester ID */
	uint32_t pme_status			: 1;	/* PME Status */
	uint32_t pme_pending			: 1;	/* PME Pending */
	uint32_t _RsvdZ				: 14;
} bus_pci_root_status_register_t;

_Static_assert_struct_sizeof(bus_pci_root_status_register_t, sizeof(uint32_t));

/* Device Capabilities 2 Register (Offset 24h)
 * The Device Capabilities 2 Register identifies PCI Express device specific capabilities.
 */
typedef struct bus_pci_device_capabilities_2_register {
	uint32_t	completion_timeout_ranges_supported						: 4;	/* Completion Timeout Ranges Supported */
	uint32_t	completion_timeout_disable_supported					: 1;	/* Completion Timeout Disable Supported */
	uint32_t	ari_forwarding_supported									: 1;	/* ARI Forwarding Supported */
	uint32_t	atomicop_routing_supported									: 1;	/* AtomicOp Routing Supported */
	uint32_t	_32bit_atomicop_completer_supported						: 1;	/* 32-bit AtomicOp Completer Supported */
	uint32_t	_64bit_atomicop_completer_supported						: 1;	/* 64-bit AtomicOp Completer Supported */
	uint32_t	_128bit_cas_completer_supported							: 1;	/* 12-8bit CAS Completer Supported */
	uint32_t	no_ro_enabled_pr_pr_passing								: 1;	/* No RO-enabled PR-PR Passing */
	uint32_t	ltr_mechanism_supported										: 1;	/* LTR Mechanism Supported */
	uint32_t	tph_completer_supported										: 2;	/* TPH Completer Supported */
	uint32_t	undefined														: 2;	/* Undefined */
	uint32_t	_10_bit_tag_completer_supported							: 1;	/* 10-Bit Tag Completer Supported */
	uint32_t	_10_bit_tag_requester_supported							: 1;	/* 10-Bit Tag Requester Supported */
	uint32_t	obff_supported													: 2;	/* OBFF Supported */
	uint32_t	extended_fmt_field_supported								: 1;	/* Extended Fmt Field Supported */
	uint32_t	end_end_tlp_prefix_supported								: 1;	/* End-End TLP Prefix Supported */
	uint32_t	max_end_end_tlp_prefixes									: 2;	/* Max End-End TLP Prefixes */
	uint32_t	emergency_power_reduction_supported						: 2;	/* Emergency Power Reduction Supported */
	uint32_t	emergency_power_reduction_initialization_required	: 1;	/* Emergency Power Reduction Initialization Required */
	uint32_t	_RsvdP															: 1;	/* _RsvdP */
	uint32_t	dmwr_completer_supported									: 1;	/* DMWr Completer Supported */
	uint32_t	dmwr_lengths_supported										: 2;	/* DMWr Lengths Supported */
	uint32_t	frs_supported													: 1;	/* FRS Supported */
} bus_pci_device_capabilities_2_register_t;

_Static_assert_struct_sizeof(bus_pci_device_capabilities_2_register_t, sizeof(uint32_t));

/* Device Control 2 Register (Offset 28h)
 * The Device Control 2 Register controls PCI Express Slot specific parameters.
 */
typedef struct bus_pci_device_control_2_register {
	uint16_t	completion_timeout_value				: 1;	/* Completion Timeout Value */
	uint16_t	completion_timeout_disable				: 1;	/* Completion Timeout Disable */
	uint16_t	ari_forwarding_enable					: 1;	/* ARI Forwarding Enable */
	uint16_t	atomic_op_requester_enable				: 1;	/* AtomicOp Requester Enable */
	uint16_t	atomic_op_egress_blocking				: 1;	/* AtomicOp Egress Blocking */
	uint16_t	ido_request_enable						: 1;	/* IDO Request Enable */
	uint16_t	ido_completion_enable					: 1;	/* IDO Completion Enable */
	uint16_t	ltr_mechanism_enable						: 1;	/* LTR Mechanism Enable */
	uint16_t	emergency_power_reduction_request	: 1;	/* Emergency Power Reduction Request */
	uint16_t	_10bit_tag_requester_enable			: 1;	/* 10-Bit Tag Requester Enable */
	uint16_t	obff_enable									: 1;	/* OBFF Enable */
	uint16_t	end_end_tlp_prefix_blocking			: 1;	/* End-End TLP Prefix Blocking */
} bus_pci_device_control_2_register_t;

_Static_assert_struct_sizeof(bus_pci_device_control_2_register_t, sizeof(uint16_t));

/* Device Status 2 Register (Offset 2Ah)
 * The Device Status 2 Register provides information about PCI Express Slot specific parameters.
 */
typedef struct bus_pci_device_status_2_register {
	uint16_t	_RsvdZ;
} bus_pci_device_status_2_register_t;

_Static_assert_struct_sizeof(bus_pci_device_status_2_register_t, sizeof(uint16_t));

/* Link Capabilities 2 Register (Offset 2Ah)
 * The Link Capabilities 2 Register identifies PCI Express link specific capabilities.
 */
typedef struct bus_pci_link_capabilities_2_register {
	uint32_t	_RsvdP_0														: 1;	/*_RsvdP_*/
	uint32_t	supported_link_speeds_vector							: 7;	/*_Supported_Link_Speeds_Vector_*/
	uint32_t	crosslink_supported										: 1;	/*_Crosslink_Supported_*/
	uint32_t	lower_skp_os_generation_supported_speeds_vector	: 7;	/*_Lower_SKP_OS_Generation_Supported_Speeds_Vector_*/
	uint32_t	lower_skp_os_reception_supported_speeds_vector	: 7;	/*_Lower_SKP_OS_Reception_Supported_Speeds_Vector_*/
	uint32_t	retimer_presence_detect_supported					: 1;	/*_Retimer_Presence_Detect_Supported_*/
	uint32_t	two_retimers_presence_detect_supported				: 1;	/*_Two_Retimers_Presence_Detect_Supported_*/
	uint32_t	_RsvdP_1														: 6;	/*_RsvdP_*/
	uint32_t	drs_supported												: 1;	/*_DRS_Supported_*/
} bus_pci_link_capabilities_2_register_t;

_Static_assert_struct_sizeof(bus_pci_link_capabilities_2_register_t, sizeof(uint32_t));

/* Link Control 2 Register (Offset 18h)
 * The Link Control 2 Register controls PCI Express Slot specific parameters.
 */
typedef struct bus_pci_link_control_2_register {
	uint16_t	target_link_speed							: 1;	/*_Target_Link_Speed_*/
	uint16_t	enter_compliance							: 1;	/*_Enter_Compliance_*/
	uint16_t	hardware_autonomous_speed_disable	: 1;	/*_Hardware_Autonomous_Speed_Disable_*/
	uint16_t	selectable_de_emphasis					: 1;	/*_Selectable_De-emphasis_*/
	uint16_t	transmit_margin							: 1;	/*_Transmit_Margin_*/
	uint16_t	enter_modified_compliance				: 1;	/*_Enter_Modified_Compliance_*/
	uint16_t	compliance_sos								: 1;	/*_Compliance_SOS_*/
	uint16_t	compliance_preset_deemphasis			: 1;	/*_Compliance_Preset/De-emphasis_*/
} bus_pci_link_control_2_register_t;

_Static_assert_struct_sizeof(bus_pci_link_control_2_register_t, sizeof(uint16_t));

/* Link Status 2 Register (Offset 12h)
 * The Link Status 2 Register provides information about PCI Express Slot specific parameters.
 */
typedef struct bus_pci_link_status_2_register {
	uint16_t	current_deemphasis_level						: 1;	/*_Current De-emphasis Level_*/
	uint16_t	equalization_8_0_gtps_complete				: 1;	/*_Equalization 8.0_GT/s Complete_*/
	uint16_t	equalization_8_0_gtps_phase_1_successful	: 1;	/*_Equalization 8.0_GT/s Phase 1 Successful_*/
	uint16_t	equalization_8_0_gtps_phase_2_successful	: 1;	/*_Equalization 8.0_GT/s Phase 2 Successful_*/
	uint16_t	equalization_8_0_gtps_phase_3_successful	: 1;	/*_Equalization 8.0_GT/s Phase 3 Successful_*/
	uint16_t	link_equalization_request_8_0_gtps			: 1;	/*_Link Equalization Request_8.0 GT/s_*/
	uint16_t	retimer_presence_detected						: 1;	/*_Retimer Presence Detected_*/
	uint16_t	two_retimers_presence_detected				: 1;	/*_Two Retimers Presence Detected_*/
	uint16_t	crosslink_resolution								: 1;	/*_Crosslink Resolution_*/
	uint16_t	flit_mode_status									: 1;	/*_Flit Mode Status_*/
	uint16_t	rsvdz													: 1;	/*_RsvdZ_*/
	uint16_t	downstream_component_presence					: 1;	/*_Downstream Component Presence_*/
	uint16_t	drs_message_received								: 1;	/*_DRS Message Received_*/
} bus_pci_link_status_2_register_t;

_Static_assert_struct_sizeof(bus_pci_link_status_2_register_t, sizeof(uint16_t));

/* Slot Capabilities Register (Offset 14h)
 * The Slot Capabilities Register identifies PCI Express slot specific capabilities.
 */
typedef struct bus_pci_slot_capabilities_2_register {
	uint32_t	inband_pd_disable_supported	: 1;	/* In-Band PD Disable Supported */
	uint32_t	_RsvdP								: 31;
} bus_pci_slot_capabilities_2_register_t;

_Static_assert_struct_sizeof(bus_pci_slot_capabilities_2_register_t, sizeof(uint32_t));

/* Slot Control Register (Offset 18h)
 * The Slot Control Register controls PCI Express Slot specific parameters.
 */
typedef struct bus_pci_slot_control_2_register {
	uint16_t _RsvdZ;
} bus_pci_slot_control_2_register_t;

_Static_assert_struct_sizeof(bus_pci_slot_control_2_register_t, sizeof(uint16_t));

/* Slot Status Register (Offset 12h)
 * The Slot Status Register provides information about PCI Express Slot specific parameters.
 */
typedef struct bus_pci_slot_status_2_register {
	uint16_t _RsvdZ;
} bus_pci_slot_status_2_register_t;

_Static_assert_struct_sizeof(bus_pci_slot_status_2_register_t, sizeof(uint16_t));

typedef struct bus_pci_capability_structure {

	bus_pci_capability_header_t	header;						/* PCI Express Capability header */
	bus_pci_capability_register_t	capabilities_register;	/* PCI Express Capability register */

	bus_pci_device_capabilities_register_t		device_capabilities;		/* Device Capabilities */
	bus_pci_device_control_register_t			device_control;			/* Device Control */
	bus_pci_device_status_register_t				device_status;				/* Device Status */

	bus_pci_link_capabilities_register_t		link_capabilities;		/* Link Capabilities */
	bus_pci_link_control_register_t				link_control;				/* Link Control */
	bus_pci_link_status_register_t				link_status;				/* Link Status */

	bus_pci_slot_capabilities_register_t		slot_capabilities;		/* Slot Capabilities */
	bus_pci_slot_control_register_t				slot_control;				/* Slot Control */
	bus_pci_slot_status_register_t				slot_status;				/* Slot Status */

	bus_pci_root_control_register_t				root_control;				/* Root Control */
	bus_pci_root_capabilities_register_t		root_capabilities;		/* Root Capabilities */
	bus_pci_root_status_register_t				root_status;				/* Root Status */

	bus_pci_device_capabilities_2_register_t	device_capabilities_2;	/* Device Capabilities 2 */
	bus_pci_device_control_2_register_t			device_control_2;			/* Device Control 2 */
	bus_pci_device_status_2_register_t			device_status_2;			/* Device Status 2 */

	bus_pci_link_capabilities_2_register_t		link_capabilities_2;		/* Link Capabilities 2 */
	bus_pci_link_control_2_register_t			link_control_2;			/* Link Control 2 */
	bus_pci_link_status_2_register_t				link_status_2;				/* Link Status 2 */

	bus_pci_slot_capabilities_2_register_t		slot_capabilities_2;		/* Slot Capabilities 2 */
	bus_pci_slot_control_2_register_t			slot_control_2;			/* Slot Control 2 */
	bus_pci_slot_status_2_register_t				slot_status_2;				/* Slot Status 2 */

} bus_pci_capability_structure_t;

_Static_assert_struct_layout(bus_pci_capability_structure_t, header,						  0);
_Static_assert_struct_layout(bus_pci_capability_structure_t, capabilities_register, 0x02);
_Static_assert_struct_layout(bus_pci_capability_structure_t, device_capabilities,	0x04);
_Static_assert_struct_layout(bus_pci_capability_structure_t, device_control,			0x08);
_Static_assert_struct_layout(bus_pci_capability_structure_t, device_status,			0x0A);
_Static_assert_struct_layout(bus_pci_capability_structure_t, link_capabilities,		0x0C);
_Static_assert_struct_layout(bus_pci_capability_structure_t, link_control,				0x10);
_Static_assert_struct_layout(bus_pci_capability_structure_t, link_status,				0x12);
_Static_assert_struct_layout(bus_pci_capability_structure_t, slot_capabilities,		0x14);
_Static_assert_struct_layout(bus_pci_capability_structure_t, slot_control,				0x18);
_Static_assert_struct_layout(bus_pci_capability_structure_t, slot_status,				0x1A);
_Static_assert_struct_layout(bus_pci_capability_structure_t, root_control,				0x1C);
_Static_assert_struct_layout(bus_pci_capability_structure_t, root_capabilities,		0x1E);
_Static_assert_struct_layout(bus_pci_capability_structure_t, root_status,				0x20);
_Static_assert_struct_layout(bus_pci_capability_structure_t, device_capabilities_2,	0x24);
_Static_assert_struct_layout(bus_pci_capability_structure_t, device_control_2,		0x28);
_Static_assert_struct_layout(bus_pci_capability_structure_t, device_status_2,			0x2A);
_Static_assert_struct_layout(bus_pci_capability_structure_t, link_capabilities_2,	0x2C);
_Static_assert_struct_layout(bus_pci_capability_structure_t, link_control_2,			0x30);
_Static_assert_struct_layout(bus_pci_capability_structure_t, link_status_2,			0x32);
_Static_assert_struct_layout(bus_pci_capability_structure_t, slot_capabilities_2,	0x34);
_Static_assert_struct_layout(bus_pci_capability_structure_t, slot_control_2,			0x38);
_Static_assert_struct_layout(bus_pci_capability_structure_t, slot_status_2,			0x3A);
_Static_assert_struct_sizeof(bus_pci_capability_structure_t, 15 * sizeof(uint32_t));

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ PCIe Power Management Capability ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct bus_pci_capability_power_management_PMC {
	uint16_t	version							: 3;	/* Version [00:02] */
	uint16_t	pme_clock						: 1;	/* PME Clock [03:03] */
	uint16_t	immediate_readiness_on_d0	: 1;	/* Immediate Readiness on Return to D0 [04:04] */
	uint16_t	device_specific_init			: 1;	/* Device Specific Initialization [05:05] */
	uint16_t	aux_current						: 3;	/* Aux Current [06:08] */
	uint16_t	d1_support						: 1;	/* D1 Support [09:09] */
	uint16_t	d2_support						: 1;	/* D2 Support [10:10] */
	uint16_t	pme_support						: 5;	/* PME Support [11:15] */
} bus_pci_capability_power_management_PMC_t;

_Static_assert_struct_sizeof(bus_pci_capability_power_management_PMC_t, sizeof(uint16_t));

typedef struct bus_pci_capability_power_management_PMCSR {
	uint8_t	power_state		: 2;	/* Version [00:02] */
	uint8_t	_RsvdP_0			: 1;	/* Reserved and Preserve [03:03] */
	uint8_t	no_soft_reset	: 1;	/* Immediate Readiness on Return to D0 [04:04] */
	uint8_t	_RsvdP_1			: 4;	/* Reserved and Preserve [04:07] */
	uint8_t	pme_en			: 1;	/* PME Enable [08:08] */
	uint8_t	data_select		: 4;	/* Data Select [09:12] */
	uint8_t	data_scale		: 2;	/* Data Scale [13:14] */
	uint8_t	pme_status		: 1;	/* PME Status [15:15] */
	uint8_t	_RsvdP_2			: 6;	/* Reserved and Preserve [16:21] */
	uint8_t	undefined		: 2;	/* Undefined [22:23] */
} bus_pci_capability_power_management_PMCSR_t;

_Static_assert_struct_sizeof(bus_pci_capability_power_management_PMCSR_t, 3 * sizeof(uint8_t));

typedef struct bus_pci_capability_power_management {
	bus_pci_capability_header_t						header;	/* Header [00:15] */
	bus_pci_capability_power_management_PMC_t		pmc;		/* Power Management Capabilities [16:31] */
	bus_pci_capability_power_management_PMCSR_t	pmcsr;	/* Power Management Control and Status [32:47] */
	uint8_t													data;		/* Data [55:63] */
} bus_pci_capability_power_management_t;

_Static_assert_struct_layout(bus_pci_capability_power_management_t, header,	0);
_Static_assert_struct_layout(bus_pci_capability_power_management_t, pmc,		2);
_Static_assert_struct_layout(bus_pci_capability_power_management_t, pmcsr,		4);
_Static_assert_struct_layout(bus_pci_capability_power_management_t, data,		7);
_Static_assert_struct_sizeof(bus_pci_capability_power_management_t, 2 * sizeof(uint32_t));

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BUS_PCI_CAPABILITIES_H__ */
