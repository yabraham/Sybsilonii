
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_information.h                                         **
 **  Description : Parsed System Management BIOS (SMBIOS) instrumented information and tables.    **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_SMBIOS_INFORMATION_H__ )
#define __SYBSILONII_SUBSYSTEMS_SMBIOS_INFORMATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <subsystems/smbios/smbios_structures.h>
#include <utilities/round_up_down.h>
#include <utilities/function_macros.h>
#include <types/uuid.h>

/* ---------------------------------------------------------------------------------------------------- */

#define __SMBIOS_UUID_STRING_FMT	"%2.2X%2.2X%2.2X%2.2X-%2.2X%2.2X-%2.2X%2.2X-%2.2X%2.2x-%2.2X%2.2X%2.2X%2.2X%2.2X%2.2X"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                                          //
 //  |  SMBIOS Symbols and typedefs definitions (public)  |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* BIOS Information (Type 0)
 * --------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_BIOS_Information {

	const char	*	BIOS_vendor_name_string;	/* The BIOS Vendor name */
	const char	*	BIOS_version_string;			/* BIOS Version string */
	const char	*	BIOS_release_date_string;	/* BIOS release date string */

	unsigned short		system_BIOS_major_release;			/* The major release of the System BIOS */
	unsigned short		system_BIOS_minor_release;			/* The minor release of the System BIOS */

	/* Defines which functions the BIOS supports */
	unsigned char	BIOS_characteristics[member_sizeof(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_characteristics)];
	/* Defines which extended functions the BIOS supports */
	unsigned char	BIOS_characteristics_ext[member_sizeof(__subsystem_SMBIOS_Structure_BIOS_Information_t, BIOS_characteristics_ext)];

	phys_addr_t 	BIOS_starting_address_segment;	/* Segment location of BIOS starting address */
	size_t			BIOS_ROM_size;							/* The size of the physical device containing the BIOS, in bytes */
	size_t			extended_BIOS_ROM_size;				/* The Extended size of the physical device(s) containing the BIOS, in bytes */

	unsigned short		embedded_ctrlr_fw_major_release;	/* The major release of the embedded controller firmware */
	unsigned short		embedded_ctrlr_fw_minor_release;	/* The minor release of the embedded controller firmware */

	const __subsystem_SMBIOS_Structure_BIOS_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_BIOS_Information_t;

/* System Information (Type 1)
 * --------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_System_Information {

	const char	*	manufacturer_name_string;		/* System Manufacturer */
	const char	*	product_name_string;				/* System Product Name */
	const char	*	family_name_string;				/* System Product Family */
	const char	*	version_string;					/* System Product Version */
	const char	*	serial_number_string;			/* System Product Serial Number */
	const char	*	SKU_string;							/* The particular computer configuration (SKU) */
	uint8_t			UUID[16];							/* Universally-Unique IDentifier (UUID) */
	char				UUID_formatted[64];				/* UUID above in a formatted character string (see __SMBIOS_UUID_STRING_FMT) */

	__subsystem_SMBIOS_system_wakeup_type_t		wakeup_type;	/* The event that caused the system to power up */
	const char											*	wakeup_type_text_description;

	const __subsystem_SMBIOS_Structure_System_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_System_Information_t;

/*
 * Baseboard and Module Information (Type 2)
 * --------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_Baseboard_Information {

	const char	*	manufacturer_name_string;	/* Baseboard Manufacturer string */
	const char	*	product_name_string;			/* Baseboard Product Name string */
	const char	*	version_string;				/* Baseboard Version string */
	const char	*	serial_number_string;		/* Baseboard Serial Number string */
	const char	*	asset_tag_string;				/* Baseboard Asset Tag string */
	const char	*	chassis_location_string;	/* Description of the location of the board */

	__subsystem_SMBIOS_baseboard_features_t	feature_flags;	/* Collection of flags that identify features of the baseboard */
	__subsystem_SMBIOS_baseboard_types_t		board_type;		/* Type of board */
	const char	*										board_type_text_description;	/* Textual string of board type */

	const __subsystem_SMBIOS_Structure_Baseboard_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Baseboard_Information_t;

/*
 * System Enclosue and Chassis Information (Type 3)
 * --------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_System_Enclosure_Information {

	const char	*	manufacturer_name_string;	/* The Enclosure/chassis Manufacturer string */
	const char	*	version_string;				/* Enclosure/chassis Version string */
	const char	*	serial_number_string;		/* Enclosure/chassis Serial Number string */
	const char	*	asset_tag_string;				/* Enclosure/chassis Asset Tag string */
	const char	*	SKU_string;						/* Enclosure/chassis identification */

	__subsystem_SMBIOS_system_enclosure_types_t	enclosure_type;	/* Enclosure/chassis type */
	__subsystem_SMBIOS_system_enclosure_states_t	bootup_state;		/* State of the enclosure when it was last booted */

	__subsystem_SMBIOS_system_enclosure_power_supply_states_t	power_supply_state;	/* State of the enclosure's power supply(ies) */
	__subsystem_SMBIOS_system_enclosure_thermal_states_t			thermal_state;			/* Thermal state of the enclosure on last boot */
	/* Physical security status of the enclosure when last booted */
	__subsystem_SMBIOS_system_enclosure_security_status_t		security_status;

	unsigned int	OEM_defined_information[4];	/* OEM- or BIOS vendor-specific information */
	unsigned char	enclosure_height;					/* Height of the enclosure, in units of Us */
	unsigned char	number_power_cords;				/* Number of power cords associated with the enclosure or chassis */
	unsigned int	contained_element_count;		/* Number of Contained Element records that follow */
	unsigned int	contained_element_record_len;	/* length of each Contained Element record that follows */

	const char	*	enclosure_type_text_description;		/* Textual description of Enclosure Type (@enclosure_type) */

	const __subsystem_SMBIOS_Structure_System_Enclosure_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_System_Enclosure_Information_t;

/*
 * Cache Information (Type 7)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_SMBIOS_Cache_Information {

	const char	*	socket_designation;		/* Reference designation */

	unsigned int	cache_configuration;		/* Cache configuration flags */
	unsigned int	cache_maximum_size;		/* Maximum size that can be installed */
	unsigned int	installed_cache_size;	/* Same format as Max Cache Size field */

	__subsystem_SMBIOS_cache_associativity_t		cache_associativity;		/* The associativity of the cache */
	__subsystem_SMBIOS_system_cache_type_t			system_cache_type;		/* Type of cache */
	__subsystem_SMBIOS_error_correction_type_t	error_correction_type;	/* Error-correction scheme */

	__subsystem_SMBIOS_cache_SRAM_type_t	current_SRAM_type;	/* Current cache's SRAM type */
	__subsystem_SMBIOS_cache_SRAM_type_t	supported_SRAM_type;	/* Supported cache's SRAM types */

	unsigned long	cache_speed;	/* Cache module "speed", in nanoseconds */

	const __subsystem_SMBIOS_Structure_Cache_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Cache_Information_t;

/*
 * Processor Information (Type 4)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_SMBIOS_Processor_Information {

	const char	*	socket_designation;		/* Reference Designation */

	__subsystem_SMBIOS_processor_types_t	processor_type;		/* Processor type */
	__subsystem_SMBIOS_processor_family_t	processor_family;		/* Processor family */
	__subsystem_SMBIOS_processor_family_t	processor_family_2;	/* Processor family */

	const char	*				processor_manufacturer;		/* Processor Manufacturer string */
	unsigned long long		processor_id;					/* Raw processor identification */

	unsigned int	family_id;		/* Family ID encoded in @processor_id */
	unsigned int	model_id;		/* Model ID encoded in @processor_id */
	unsigned int	stepping_id;	/* Stepping ID encoded in @processor_id */

	unsigned long long	external_clock;			/* External Clock Frequency */
	unsigned long long	system_max_speed;			/* Maximum processor speed (frequency) as supported by the system */
	unsigned long long	system_current_speed;	/* Current processor speed (frequency) as supported by the system */

	const char	*	version_string;				/* Processor version */
	const char	*	serial_number_string;		/* Processor Serial Number string */
	const char	*	asset_tag_string;				/* Processor Asset Tag string */
	const char	*	part_number_string;			/* Processor Part Number string */

	__subsystem_SMBIOS_processor_characteristics_t	processor_characteristics;	/* Defines which functions the processor supports */
	__subsystem_SMBIOS_processor_voltage_t				voltage;							/* Voltage rating  (2.9V/3.3V/5V) */
	__subsystem_SMBIOS_processor_upgrade_t				processor_upgrade;			/* Processor upgrade options */

	unsigned int	core_count;			/* Number of cores per processor socket */
	unsigned int	thread_count;		/* Number of threads per processor socket */
	unsigned int	core_enabled;		/* Number of enabled cores per processor socket */

	__subsystem_SMBIOS_Cache_Information_t	l1_cache_specifications;	/* L1 cache information */
	__subsystem_SMBIOS_Cache_Information_t	l2_cache_specifications;	/* L2 cache information */
	__subsystem_SMBIOS_Cache_Information_t	l3_cache_specifications;	/* L3 cache information */

	unsigned char	status;	/* Status flags */

	const char	*	processor_family_text_description;	/* Processor family */
	const char	*	processor_type_text_description;		/* Processor type */

	const __subsystem_SMBIOS_Structure_Processor_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Processor_Information_t;

/*
 * Port Connector Information (Type 8)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_SMBIOS_Port_Connetor_Information {

	const char	*	internal_reference_designator;	/* Internal Reference Designator string */
	const char	*	external_reference_designator;	/* External Reference Designator string */

	__subsystem_SMBIOS_port_type_t		internal_connector_type;	/* Internal connector type */
	__subsystem_SMBIOS_port_type_t		external_connector_type;	/* External connector type */

	__subsystem_SMBIOS_port_function_t	port_type;		/* Describe the function of the port */

	const __subsystem_SMBIOS_Structure_Port_Connector_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Port_Connector_Information_t;

/*
 * System Slots Information (Type 9)
 * ------------------------------------------------------------------------------------------------------ */
typedef struct __subsystem_SMBIOS_System_Slot_Information {

	const char	*	slot_designation;				/* Reference designation string */

	__subsystem_SMBIOS_system_slot_type_t		slot_type;	/* Slot type */
	unsigned int										slot_id;		/* Slot ID */

	__subsystem_SMBIOS_system_slot_characteristcs_1_t	slot_characteristcs_1;	/* Slot characteristics */
	__subsystem_SMBIOS_system_slot_characteristcs_2_t	slot_characteristcs_2;	/* Slot characteristics */

	__subsystem_SMBIOS_system_slot_datawidth_t		slot_databus_width;		/* Slot data bus width */
	__subsystem_SMBIOS_system_slot_current_usage_t	current_usage;				/* Current usage */
	__subsystem_SMBIOS_system_slot_length_t			slot_length;				/* Slot length */

	unsigned int		segment_group_number;	/* Segment group number */
	unsigned int		bus_number;					/* Bus number */
	unsigned int		device_function_number;	/* Device function number */
	unsigned int		databus_width;				/* Data bus width */

	unsigned int		peer_sbdf_width_grouping_count;	/* Number of peer Segment/Bus/Device/Function/Width groups */

	const __subsystem_SMBIOS_Structure_System_Slot_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_System_Slot_Information_t;

/*
 * System Event Log (Type 15)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_System_Event_Log {

	unsigned int	log_area_length;				/* Length, in bytes, of the overall event log area */
	unsigned int	log_header_start_offset;	/* Defines the starting offset within the nonvolatile storage of the event-log's header. */
	unsigned int	log_data_start_offset;		/* Defines the starting offset within the nonvolatile storage of the event-log's data. */
	unsigned long	access_method_address;		/* Address associated with the access method */

	__subsystem_SMBIOS_sys_evtlog_access_method_t	access_method;			/* Defines the Location and Method used to access the log */
	__subsystem_SMBIOS_system_event_log_format_t		log_header_format;	/* Format of the log header area */

	unsigned int	log_desc_length;				/* The length in bytes of each type entry */
	unsigned long	number_log_desc_types;		/* Number of supported event log type descriptors that follow */

	unsigned long	log_change_token;		/* Unique token that is reassigned every time the event log changes */
	unsigned int	log_status;				/* Current status of the system event-log */

	const __subsystem_SMBIOS_Structure_System_Event_Log_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_System_Event_Log_t;

typedef struct __subsystem_SMBIOS_Memory_Device						__subsystem_SMBIOS_Memory_Device_t;
typedef struct	__subsystem_SMBIOS_Memory_Array_Mapped_Address	__subsystem_SMBIOS_Memory_Array_Mapped_Address_t;

/*
 * Physical Memory Array (Type 16)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_Physical_Memory_Array {

	__subsystem_SMBIOS_memory_array_location_t	location;	/* Physical location of the Memory Array */
	__subsystem_SMBIOS_memory_array_function_t	function;	/* Function for which the array is used */

	size_t					maximum_capacity;					/* Maximum memory capacity in bytes */
	unsigned int			nr_memory_devices;				/* Number of slots or sockets available for Memory Devices */

	/* Table of Type 17 Memory Devices associated with this Physical Memory Array */
	__subsystem_SMBIOS_Memory_Device_t	**	memory_devices_table;
	unsigned int									memdevices_table_length;	/* # of devices pointed to by @memory_devices_table */

	/* Table of Type 19 Memory Array Mapped Addresses associated with this Physical Memory Array */
	__subsystem_SMBIOS_Memory_Array_Mapped_Address_t	**	memory_addr_mapping_table;
	/* # of devices pointed to by @memory_addr_mapping_table */
	unsigned int														addr_mapping_table_length;

	/* Primary hardware error correction or detection method */
	__subsystem_SMBIOS_memory_array_error_correction_t	memory_error_correction;

	const char	*	location_text_description;
	const char	*	function_text_description;
	const char	*	error_correction_text_description;

	const __subsystem_SMBIOS_Structure_Physical_Memory_Array_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Physical_Memory_Array_t;

typedef struct	__subsystem_SMBIOS_Memory_Device_Mapped_Address __subsystem_SMBIOS_Memory_Device_Mapped_Address_t;

/*
 * Memory Device (Type 17)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_Memory_Device {

	xsize_t	size;					/* Size of the memory device */
	size_t	total_width;		/* Total width, in bits, including any check or error-correction bits */
	size_t	data_width;			/* Data width in bits */

	unsigned long	maximum_speed;					/* The maximum capable speed in megatransfers per second (MT/s) */
	unsigned long	configured_memory_speed;	/* The configured speed of the memory device in megatransfers per second (MT/s) */

	__subsystem_SMBIOS_memory_device_Form_Factor_t				form_factor;			/* The form factor for this memory device */
	__subsystem_SMBIOS_memory_device_Memory_Type_t				memory_type;			/* Type of memory used */
	__subsystem_SMBIOS_memory_device_Memory_Type_Details_t	memory_type_detail;	/* Additional detail on the memory device type */

	__subsystem_SMBIOS_memory_device_Memory_Technology_t	memory_technology;						/* Memory technology type */
	__subsystem_SMBIOS_memory_device_Operating_Modes_t		memory_operating_mode_capability;	/* The operating modes supported */

	unsigned long	attributes_bitmask;		/* Attribute flags */

	unsigned int	minimum_voltage;			/* Operating voltage in millivolts */
	unsigned int	maximum_voltage;			/* Minimum operating voltage in millivolts */
	unsigned int	configured_voltage;		/* Configured voltage in millivolts */

	unsigned int	device_set;			/* Identifies when the Memory Device is one of a set of Memory Devices */

	/* The Module Manufacturer ID indicates the manufacturer of the memory device.
	 * This field is set to the value of the SPD Module Manufacturer ID Code.
	 * (Refer to JEDEC Standard JEP106AV for the list of manufacturer IDs.) */
	unsigned int	module_manufacturer_id;		/* The two-byte module manufacturer ID found in the SPD (LSB first) */
	/* The Module Product ID is the identifier of the memory device, which is assigned by the manufacturer of
	 * the memory device. This field is set to the value of the SPD Module Product Identifier. */
	unsigned int	module_product_id;			/* The two-byte module product ID found in the SPD (LSB first) */

	/* The Memory Subsystem Controller Manufacturer ID indicates the vendor of the memory subsystem
	 * controller. This field is set to the value of the SPD Memory Subsystem Controller Manufacturer ID Code.
	 * (Refer to JEDEC Standard JEP106AV for the list of manufacturer IDs.) */
	unsigned int	memory_subsystem_controller_manufacturer_id;	/* The two-byte memory subsystem controller
																						manufacturer ID found in the SPD (LSB first) */
	/* The Memory Subsystem Controller Product ID is the identifier of the memory subsystem controller, which
	 * is assigned by the vendor of the memory subsystem controller. This field is set to the value of the
	 * SPD Memory Subsystem Controller Product Identifier. */
	unsigned int	memory_subsystem_controller_product_id;		/* The two-byte memory subsystem controller
																						product ID found in the SPD (LSB first) */

	/* Table of Type 20 Memory Device Mapped Addresses associated with this Memory Device */
	__subsystem_SMBIOS_Memory_Device_Mapped_Address_t	**	memory_addr_mapping_table;
	/* # of devices pointed to by @memory_addr_mapping_table */
	unsigned int														addr_mapping_table_length;

	const char	*	form_factor_description;
	const char	*	memory_type_description;
	const char	*	memory_technology_description;

	const char	*	device_locator_string;	/* Physically-labeled socket or board position string */
	const char	*	bank_locator_string;		/* Physically-labeled bank locator string */

	const char	*	manufacturer_name_string;	/* The memory device Manufacturer string */
	const char	*	serial_number_string;		/* The memory device Serial Number string */
	const char	*	part_number_string;			/* The memory device Part Number string */
	const char	*	asset_tag_string;				/* The memory device Asset Tag string */
	const char	*	firmware_version_string;	/* Firmware version string */

	xsize_t	memory_nonvolatile_size;	/* Size of the Non-volatile portion of the memory device in bytes. */
	xsize_t	memory_volatile_size;		/* Size of the Volatile portion of the memory device in bytes. */
	xsize_t	memory_cache_size;			/* Size of the Cache portion of the memory device in bytes. */
	xsize_t	memory_logical_size;			/* Size of the Logical portion of the memory device in bytes. */

	const __subsystem_SMBIOS_Structure_Memory_Device_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Memory_Device_t;

/*
 * Memory Array Mapped Address (Type 19)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_Memory_Array_Mapped_Address {

	phys_xaddr_t	starting_address;		/* Physical address range of memory mapped to a Physical Memory Array */
	phys_xaddr_t	ending_address;		/* Physical ending address of a range of addresses mapped to a Physical Memory Array */
	unsigned int	partition_width;		/* Number of Memory Devices that form a single row of memory for the address partition */

	const __subsystem_SMBIOS_Structure_Memory_Array_Mapped_Address_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Memory_Array_Mapped_Address_t;

/*
 * Memory Device Mapped Address (Type 20)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_Memory_Device_Mapped_Address {

	phys_xaddr_t	starting_address;		/* Physical address range of memory mapped to a Memory Device */
	phys_xaddr_t	ending_address;		/* Physical ending address of a range of addresses mapped to a Memory Device */

	__subsystem_SMBIOS_Memory_Device_t				*	memory_device;	/* The associated Memory Device */
	__subsystem_SMBIOS_Physical_Memory_Array_t	*	physical_memory_array;	/* The associated Physical Memory Array. */

	unsigned char	partition_row_position;		/* Position of the referenced Memory Device in a row of the address partition. */
	unsigned char	interleave_position;			/* Position of the referenced Memory Device in an interleave. */
	unsigned char	interleaved_data_depth;		/* Maximum number of consecutive rows from the referenced Memory Device that
																are accessed in a single interleaved transfer. */

	const __subsystem_SMBIOS_Structure_Memory_Device_Mapped_Address_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Memory_Device_Mapped_Address_t;

/*
 * Out-of-Band Remote Access (Type 30)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_Out_of_Band_Remote_Access {

	const char		*	manufacturer_name_string;		/* Remote access Manufacturer name */
	unsigned int		connections;						/* Current remote-access connections */

	const __subsystem_SMBIOS_Structure_Out_of_Band_Remote_Access_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_Out_of_Band_Remote_Access_t;

typedef struct __subsystem_SMBIOS_System_Boot_status {
	const char		*	status_description;
	unsigned int		status_code;
} __subsystem_SMBIOS_System_Boot_status_t;

/*
 * System Boot Information (Type 32)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_System_Boot_Information {
	union {
		/* Status and Additional Data fields that identify the boot status */
		__subsystem_SMBIOS_System_Boot_status_t	*	tbl_boot_status;		/* for @nr_entries > 1 */
		__subsystem_SMBIOS_System_Boot_status_t		boot_status;			/* for @nr_entries = 1 */
	};
	unsigned int	nr_entries;		/* Number of boot status records pointed to by @boot_status */
	const __subsystem_SMBIOS_Structure_System_Boot_Information_t	* structure;	/* The SMBIOS Structure */
} __subsystem_SMBIOS_System_Boot_Information_t;

/*
 * IPMI Device Information (Type 38)
 * ----------------------------------------------------------------------------------------------------------------- */
typedef struct __subsystem_SMBIOS_IPMI_Device_Information {

	__subsystem_SMBIOS_IPMI_BMC_interface_type_t		interface_type;	/* Baseboard Management Controller (BMC) interface type */

	phys_addr_t		base_address;						/* Base address (either memory-mapped or I/O) of the BMC */
	unsigned char	i2c_slave_address;				/* Slave address on the I2C bus of this BMC */
	unsigned char	nv_storage_bus_id;				/* Bus ID of the Non-Volatile storage device */
	unsigned int	base_addr_modifier_intr_info;	/* Base Address Modifier and Interrupt Information */
	unsigned int	interrupt_number;					/* Interrupt number for IPMI System Interface */

	unsigned int	ipmi_specification_revision;	/* IPMI specification revision */

	const __subsystem_SMBIOS_Structure_IPMI_Device_Information_t	* structure;	/* The SMBIOS Structure */

} __subsystem_SMBIOS_IPMI_Device_Information_t;

typedef struct __subsystem_SMBIOS_Memory_Information {
	/* Physical Memory Array (Type 16) - __subsystem_SMBIOS_TYPE_PHYSMEMORY_ARRAY */
	__subsystem_SMBIOS_Physical_Memory_Array_t	**	physical_memory_array;
	unsigned int												physmem_array_length;	/* # of entries pointed to by @physmem_array_length */
} __subsystem_SMBIOS_Memory_Information_t;

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
typedef struct __subsystem_SMBIOS_System_Information_Collection {

	__subsystem_SMBIOS_BIOS_Information_t					bios_information;					/* BIOS Information Structure (Type 0) */

	__subsystem_SMBIOS_System_Information_t				system_information; 				/* System Information (Type 1) */
	__subsystem_SMBIOS_System_Boot_Information_t			system_boot_information;		/* System Boot Information (Type 32) */

	__subsystem_SMBIOS_Baseboard_Information_t			baseboard_information;			/* Baseboard and Module Information (Type 2) */
	__subsystem_SMBIOS_System_Enclosure_Information_t	system_enclosure_information; /* System Enclosure or Chassis (Type 3) */

	__subsystem_SMBIOS_System_Event_Log_t					system_event_log;					/* System Evet Log (Type 14) */
	__subsystem_SMBIOS_Out_of_Band_Remote_Access_t		OOB_remote_access;				/* Out-of-Band Remote Access (Type 30) */

#if 0
	__subsystem_SMBIOS_System_Enclosure_Information_t	*	enclosures_information;	/* Enclosures or Chassis (Type 3) */
	unsigned int														nr_enclosure_entries;
	__subsystem_SMBIOS_Baseboard_Information_t			*	modules_information; /* Baseboard and Module Information (Type 2) */
	unsigned int														nr_module_entries;
	__subsystem_SMBIOS_System_Slot_Information_t			*	system_slots_information; /* System Slots (Type 9) */
	unsigned int														nr_slot_entries;
#endif

} __subsystem_SMBIOS_System_Information_Collection_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_SMBIOS_INFORMATION_H__ */
