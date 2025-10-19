
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi_objects_evaluation.h                                       **
 **  Description: Utilities for evaluating ACPI objects and executing ACPI Control Methods.       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPI method evaluation mechanism is how the operating system or device drivers interact  **
 **  with firmware-defined control methods to query or configure hardware.                        **
 **  Method evaluation is the process of executing a control method (like _STA and _INI) defined  **
 **  in the ACPI namespace. These methods can return data, perform actions, or change device sta- **
 **  -tes as normal function calls do.                                                            **
 **  Roughly speaking evaluating a method is divided into three stages:                           **
 **                                                                                               **
 **  1. The ACPI subsystem sends a request to evaluate a method using the ACPI AcpiEvaluateObject **
 **     function or the OSAPI functions defined in this file.                                     **
 **  2. The ACPI driver interprets the AML and executes the method.                               **
 **  3. Input arguments may be passed, and output values may be returned.                         **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_OBJECTS_EVALUATION_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_OBJECTS_EVALUATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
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
 //   _                                                _                                            //
 //  |  ACPI Symbols and typedefs definitions (public)  |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __subsystem_ACPI_descriptor __subsystem_ACPI_descriptor_t;
typedef struct __subsystem_ACPI_information_collection __subsystem_ACPI_information_collection_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                   _                                         //
 //  |  ACPI Control Method execution functions prototype  |                                        //
 //  V                                                     V                                        //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __acpi_evaluate_object_*
 * Description   : Evaluate an ACPI object or execute an ACPI control method with optional arguments.
 *******************************************************************************************************/

extern status_t __acpi_evaluate_object_integer (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																const char* pathname, __subsys_acpi_object_t *IN arguments, unsigned int nr_args,
																unsigned long *OUT out_integer);

extern status_t __acpi_evaluate_object_string (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
															  const char* pathname, __subsys_acpi_object_t *IN arguments, unsigned int nr_args,
															  __subsys_acpi_string_t *OUT out_string);

extern status_t __acpi_evaluate_object_buffer (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
															  const char* pathname, __subsys_acpi_object_t *IN arguments, unsigned int nr_args,
															  __subsys_acpi_buffer_t *OUT out_buffer);

extern status_t __acpi_evaluate_object_package (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																const char* pathname, __subsys_acpi_object_t *IN arguments, unsigned int nr_args,
																__subsys_acpi_package_t *OUT out_package);

extern status_t __acpi_evaluate_object_reference (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																  const char* pathname, __subsys_acpi_object_t *IN arguments, unsigned int nr_args,
																	__subsys_acpi_reference_t *OUT out_reference);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __acpi_evaluate_simple_object_*
 * Description   : Evaluate an ACPI object or execute an ACPI control method requiring no arguments.
 *******************************************************************************************************/

static inline status_t __acpi_evaluate_simple_object_integer (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																				  const char* pathname, unsigned long *OUT out_integer);

static inline status_t __acpi_evaluate_simple_object_string (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																				 const char* pathname, __subsys_acpi_string_t *OUT out_string);

static inline status_t __acpi_evaluate_simple_object_buffer (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																				 const char* pathname, __subsys_acpi_buffer_t *OUT out_buffer);

static inline status_t __acpi_evaluate_simple_object_package (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																				  const char* pathname, __subsys_acpi_package_t *OUT out_package);

static inline status_t __acpi_evaluate_simple_object_reference (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
																					 const char* pathname, __subsys_acpi_reference_t *OUT out_reference);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_integers
 * Description   : Execute an ACPI control method requiring several integer arguments.
 ****************************************************************************************************/

extern status_t __acpi_execute_method_integers
	(__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
	 unsigned long IN arguments[], const unsigned int nr_arguments, void **OUT output_buffer, size_t *OUT out_buffer_len);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_strings
 * Description   : Execute an ACPI control method requiring several string arguments.
 ****************************************************************************************************/
extern status_t __acpi_execute_method_strings
	(__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
	 char *IN arguments[], const unsigned int args_lengths[], unsigned int nr_arguments, void **OUT output_buffer, size_t *OUT out_buffer_len);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_buffers
 * Description   : Execute an ACPI control method requiring context-free buffer arguments.
 ****************************************************************************************************/

extern status_t __acpi_execute_method_buffers
	(__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
	 void *IN arguments[], const unsigned int args_lengths[], unsigned int nr_arguments, void **OUT output_buffer, size_t *OUT out_buffer_len);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_[1,2,3]_arguments
 * Description   : Execute an ACPI control method requiring one, two or three integer argument(s).
 ****************************************************************************************************/

static inline status_t __acpi_execute_method_1_argument (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
																			unsigned long argument, void **OUT output_buffer, size_t *OUT out_buffer_len);

static inline status_t __acpi_execute_method_2_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
																			unsigned long argument1, unsigned long argument2, void **OUT output_buffer, size_t *OUT out_buffer_len);

static inline status_t __acpi_execute_method_3_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
																			 unsigned long argument1, unsigned long argument2, unsigned long argument3,
																			 void **OUT output_buffer, size_t *OUT out_buffer_len);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_simple_method_[1,2,3]_arguments
 * Description   : Exactly like __acpi_execute_method_[1,2,3]_arguments but discard return value.
 ****************************************************************************************************/

static inline status_t __acpi_execute_simple_method_1_argument (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																					 const char* pathname, unsigned long argument);

static inline status_t __acpi_execute_simple_method_2_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																					  const char* pathname, unsigned long argument1, unsigned long argument2);

static inline status_t __acpi_execute_simple_method_3_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																					  const char* pathname, unsigned long argument1, unsigned long argument2, unsigned long argument3);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_return_unique_identifier
 *****************************************************************************************************/

extern status_t __acpi_return_unique_identifier
	(__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, __subsys_acpi_object_id_t *OUT out_id);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_return_hardware_identifier
 *****************************************************************************************************/

extern status_t __acpi_return_hardware_identifier
	(__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, __subsys_acpi_object_id_t *OUT out_id);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_return_device_status
 * Description   : Execute status method (_STA) to return the current status of a device.
 *****************************************************************************************************/

extern status_t __acpi_return_device_status (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long *OUT out_status);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_system_identifier
 * Description   : Return the ACPI address (_ADR) attribute.
 ****************************************************************************************************/

extern status_t __acpi_return_local_address (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long long *OUT out_addr);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_system_identifier
 * Description   : Return the ACPI system identifier string.
 ****************************************************************************************************/

extern status_t __acpi_return_system_identifier (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, char **OUT out_string);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_subsystem_identifier
 * Description   : Return the ACPI subsystem identifier (_SUB) string.
 ****************************************************************************************************/

extern status_t __acpi_return_subsystem_identifier (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, char **OUT out_string);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_physical_location
 * Description   : Evaluate the Physical Location of Device (_PLD) method and return a general
 *                 description of the physical location of a device’s external connection point.
 *                 The _PLD may be child object for any ACPI Namespace object the system wants to
 *                 describe. This information can be used by system software to describe to the user
 *                 which specific connector or device input mechanism may be used for a given task
 *                 or may need user intervention for correct operation.
 * --------------------------------------------------------------------------------------------------
 * Notes         : The _PLD should only be evaluated when its parent device is present as indicated
 *                 by the device’s presence mechanism (i.e. _STA or other)
 ****************************************************************************************************/

extern status_t __acpi_return_physical_location (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																 __subsystem_ACPI_PLD_Information_t *OUT out_pldinfo);

extern status_t __acpi_return_hardware_revision (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long *OUT hwrev);
extern status_t __acpi_return_device_string (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, wchar_t **OUT out_string);
extern status_t __acpi_return_DOS_device_name (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, char **OUT out_string);
extern status_t __acpi_return_slot_user_number (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long *OUT out_sun);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_device_compatible_id
 * Description   : Return the ACPI Plug and Play Compatible Device ID (CID)
 * --------------------------------------------------------------------------------------------------
 * Notes         : 1. The _CID object is valid only within a Full Device Descriptor.
 *                 2. An _HID object must also be present.
 ****************************************************************************************************/

extern status_t __acpi_return_device_compatible_id (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __acpi_return_class_code
 * Description   : Return the PCI-defined base-class, sub-class and programming interface for a device.
 *******************************************************************************************************/

extern status_t __acpi_return_class_code (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, uint32_t codes[3]);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_device_compatible_id
 * Description   : Return a logical device ID that does not change across reboots.
 * --------------------------------------------------------------------------------------------------
 * Notes         : This object is optional, but is required when the device has no other way to
 *                 report a persistent unique device ID. The _UID must be unique across all devices
 *                 with either a common _HID or _CID.
 ****************************************************************************************************/

extern status_t __acpi_return_device_unique_id (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_processor_clock_domain
 * Description   : Evaluate the ACPI Clock Domain (_CDM) and return the processor clock domain to
 *                 which a processor belongs.
 * --------------------------------------------------------------------------------------------------
 * Notes         : A processor clock domain is a unique identifier representing the hardware clock
 *                source providing the input clock for a given set of processors. This clock source
 *                drives software accessible internal counters, such as the Time Stamp Counter, in
 *                each processor.
 ****************************************************************************************************/

extern status_t __acpi_return_processor_clock_domain (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																		unsigned long OUT* out_clockdom_id);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_device_compatible_id
 * Description   : Evaluate the ACPI Current Resource Settings (_CRS) method and return byte stream
 *                 that describes the system resources currently allocated to a device.
 * --------------------------------------------------------------------------------------------------
 * Notes         : The format of the data contained in a _CRS object follows the formats defined in
 *                 the “Resource Data Types for ACPI”, in the extension of the “Plug and Play BIOS
 *                 Specification”
 ****************************************************************************************************/

extern status_t __acpi_return_current_resource_settings (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																			char* resource_descriptor);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_direct_memory_access
 * Description   : Evaluate the ACPI Direct Memory Access (_DMA) method and return a byte stream in
 *                 the same format as a _CRS object (see ‘__acpi_return_current_resource_settings’)
 * --------------------------------------------------------------------------------------------------
 * Notes         : _DMA is only defined under devices that represent buses. It specifies the ranges
 *                 the bus controller (bridge) decodes on the child-side of its interface.
 ****************************************************************************************************/

extern status_t __acpi_return_direct_memory_access (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
																	 char* dma_decriptor);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_device_specific_data
 * Description   : Evaluate the ACPI Device Specific Data (_DSD) method and return additional device
 *                 properties and information.
 * --------------------------------------------------------------------------------------------------
 * Notes         : _DSD returns a variable-length package containing a list of Device Data Descriptor
 *                 structures each consisting of a UUID (see Universally Unique Identifiers (UUIDs))
 *                 and a package (Data Structure).
 ****************************************************************************************************/

extern status_t __acpi_return_device_specific_data (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_hot_plug_parameters
 * Description   : Evaluate the ACPI Hot Plug Parameters (_HPP) method which provides an ACPI package
 *                 containing the cache-line size, latency timer, SERR enable, and PERR enable values
 *                 to be used when configuring a PCI device inserted into a hot-plug slot or for
 *                 performing configuration of a PCI devices not configured by the platform boot
 *                 firmware at system boot.
 ****************************************************************************************************/

extern status_t __acpi_return_hot_plug_parameters (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_hot_plug_parameter_extensions
 * Description   : Evaluate the ACPI Hot Plug Parameter Extensions (_HPX) method which provides
 *                platform-specific information to the OSPM PCI driver component responsible for
 *                configuring PCI, PCI-X, or PCI Express Functions.
 ****************************************************************************************************/

extern status_t __acpi_return_hot_plug_parameter_extensions (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __acpi_execute_INIT
 * Description   : Execute the Initialization (_INI) method to performs device specific initialization and setup.
 * Notes         : • Executes initialization logic for a device when the OS loads its ACPI tables.
 *                   Typically used to prepare hardware, set default states, or configure internal registers.
 *                   Called once per device during ACPI namespace loading (right after ‘_STA’ method executions
 *                   confirms that the device is indeed present.)
 *                 • No arguments allowed—it must be defined with zero parameters.
 *                 • Not guaranteed to run on devices discovered via PCI or other buses.
 ******************************************************************************************************************/

extern status_t __acpi_execute_INIT (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_execute_RESET
 * Description   : Execute the Device Reset (_RST) method to reset device to perform a platform-level
 *                 reset of an ACPU device either individually or as part of a shared power resource.
 * Notes         : • If the method is defined inside a device object, it resets only that device.
 *                 • If the method is defined inside a Power Resource object, it resets all devices
 *                   that reference that resource via their _PRR (Power Resource for Reset) object.
 *                 • If part of a PCIe, the device may prefer native reset mechanisms unless _RST is
 *                   explicitly defined and supported.
 *****************************************************************************************************/

extern status_t __acpi_execute_RESET (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __acpi_execute_OST
 * Description   : Evaluate OSPM Status Indication (_OST) method to report the outcome of platform-directed
 *                 operations—especially hotplug events—back to the firmware, such as device plugging,
 *                 ejection and error recovery.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCRIPTION OF OUTPUT
 * ----------------------------------------------------------------------------------------------------------
 * Notes         : • Helps the platform (e.g., firmware or management controller) track success or failure
 *                   of OS-level actions.
 *                 • Can be used for logging, diagnostics, or user notifications on enterprise systems.
 ************************************************************************************************************/

extern status_t __acpi_execute_OST (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
												unsigned long source_event, unsigned long source_code, __subsys_acpi_buffer_t *OUT out_status);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __acpi_execute_LOCK
 * Description   : Evaluate the Lock (_LCK) method which is an optional control method defined in the
 *                 ACPI specification, used for devices that support a software-controlled hardware
 *                 locking mechanism.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @lock - If true lock the device otherwise unlock.
 * Return        : None.
 * ----------------------------------------------------------------------------------------------------
 * Notes         : This method ensures safe access or removal of the device by preventing physical or
 *                 electrical damage.
 ******************************************************************************************************/

extern status_t __acpi_execute_LOCK (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, bool lock);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __acpi_execute_OSC
 * Descrption    : Execute the Operating System Capabilities (_OSC) control method which is a control method
 *                 that allows the operating system to negotiate control of platform features with the system
 *                 firmware. It allows the kernel to coordinate advanced hardware features like PCI Express, power
 *                 management, and error reporting.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @uuid        - Identifies the feature group (e.g., PCI Express, CPU power management).
 *                 @revision_id - Indicates the version of the capability format.
 *                 @capbufflen  - Number of DWORDs in the capability buffer @cap_buffers below.
 *                 @cap_buffers - Bitmask of requested features.
 * Return        : Success or failure an possibly modified capability bits based on what the firmware supports
 *                 or allows.
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : • _OSC supersedes older methods like _PDC for capability negotiation.
 *                 • Misconfiguration or lack of _OSC support can lead to missing features or reduced performance.
 *                 • The UUID must match the expected value for the feature group; otherwise, the method may
 *                   reject the request.
 ****************************************************************************************************************/

extern status_t __acpi_execute_OSC (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const uuid_t* uuid,
												unsigned long revision_id, unsigned int capbufflen, uint32_t cap_buffers[]);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __acpi_execute_DSM
 * Descrption    : Execute the Device-Specific Control (_DSM) control method which is a control method that allows
 *                 firmware to expose custom functionality for a device—beyond what’s defined in standard ACPI methods.
 *                 It’s especially useful for supporting vendor-specific features or extending hardware capabilities in
 *                 a way that avoids namespace conflicts.
 * ---------------------------------------------------------------------------------------------------------------------
 * Parameters    : @uuid        - Identifies the features set.
 *                 @revision_id - Integer indicating the version of the interface.
 *                 @function    - Integer selecting the specific function to invoke.
 *                 @package     - Parameters for the selected function.
 *                 @type        - The ACPI package type of @package above.
 * Return        : • Function Index 0: Returns a buffer bitfield indicating which functions are supported.
 *                 • Other Indexes: Return type and value depend on the UUID and revision—could be integers, buffers,
 *                   strings, etc.
 * ---------------------------------------------------------------------------------------------------------------------
 * Notes         : • Only the UUID issuer can define new functions or revisions for that UUID.
 *                 • Drivers must query function 0 first to discover supported features.
 *                 • Supports custom interfaces for technologies like USB, SATA, GPIO, thermal zones, and more.
 ***********************************************************************************************************************/

extern status_t __acpi_execute_DSM (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const uuid_t* uuid,
												unsigned long revision_id, unsigned long function, void* package, int type);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __acpi_execute_REG
 * Descrption    : Execute the _REG control method used in the ACPI specification to manage access to operation
 *                 regions areas of system memory or I/O space that firmware and drivers use to communicate.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @space_id - Region Space ID (e.g., EmbeddedControl, SystemMemory, etc.)
 *                 @function - Connection Status (1 for connect, 0 for disconnect)
 * Return        : None.
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : • _REG is executed before other device configuration methods like _ADR, _CID, _HID, _SUN,
 *                   and _UID.
 *                 • Control methods like _INI must not access operation regions unless _REG has indicated they
 *                   are available.
 ****************************************************************************************************************/

extern status_t __acpi_execute_REG (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned int space_id,
												unsigned long function);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_execute_EJ0
 * Description   : Evaluate the Eject (_EJ0) method which is a standardized control method used to
 *                 eject or remove a device from the system — typically in hotplug scenarios like
 *                 docking stations, PCI devices, or memory modules.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : None.
 * Return        : SUCCESS in case the ejection was succeeded, __status_ERRROR_XXXX otherwise.
 * ----------------------------------------------------------------------------------------------------
 * Notes         : • Not all devices implement _EJ0; it's only required for hotpluggable or removable
 *                   hardware.
 *                 • If the method is missing, the OS may assume the device is non-removable.
 *****************************************************************************************************/

extern status_t __acpi_execute_EJ0 (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                       _                                     //
 //  |  ACPI Simple Method execution function implementations  |                                    //
 //  V                                                         V                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
__acpi_evaluate_simple_object_integer (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
													const char* pathname, unsigned long *OUT out_integer)
{
	return __acpi_evaluate_object_integer(acpi_desc, handle, pathname, NULL, 0, out_integer);
}

static inline status_t
__acpi_evaluate_simple_object_string (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
												  const char* pathname, __subsys_acpi_string_t *OUT out_string)
{
	return __acpi_evaluate_object_string(acpi_desc, handle, pathname, NULL, 0, out_string);
}

static inline status_t
__acpi_evaluate_simple_object_buffer (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
												  const char* pathname, __subsys_acpi_buffer_t *OUT out_buffer)
{
	return __acpi_evaluate_object_buffer(acpi_desc, handle, pathname, NULL, 0, out_buffer);
}

static inline status_t
__acpi_evaluate_simple_object_package (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
													const char* pathname, __subsys_acpi_package_t *OUT out_package)
{
	return __acpi_evaluate_object_package(acpi_desc, handle, pathname, NULL, 0, out_package);
}

static inline status_t
__acpi_evaluate_simple_object_reference (__subsystem_ACPI_descriptor_t* acpi_desc, __subsys_acpi_handle_t handle,
													  const char* pathname, __subsys_acpi_reference_t *OUT out_reference)
{
	return __acpi_evaluate_object_reference(acpi_desc, handle, pathname, NULL, 0, out_reference);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                        _                                    //
 //  |  ACPI Control Method execution function implementations  |                                   //
 //  V                                                          V                                   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
__acpi_execute_method (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
							  void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	return __acpi_execute_method_integers(acpi_desc, handle, pathname, NULL, 0, output_buffer, out_buffer_len);
}

static inline status_t
__acpi_execute_simple_method (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname)
{
	return __acpi_execute_method_integers(acpi_desc, handle, pathname, NULL, 0, NULL, NULL);
}

static inline status_t
__acpi_execute_method_1_argument (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
											 unsigned long argument, void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	return __acpi_execute_method_integers(acpi_desc, handle, pathname, &argument, 1, output_buffer, out_buffer_len);
}

static inline status_t
__acpi_execute_method_2_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
											  unsigned long argument1, unsigned long argument2, void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	unsigned long arguments[] = { argument1, argument2 };
	return __acpi_execute_method_integers(acpi_desc, handle, pathname, arguments, 2, output_buffer, out_buffer_len);
}

static inline status_t
__acpi_execute_method_3_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
											  unsigned long argument1, unsigned long argument2, unsigned long argument3,
											  void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	unsigned long arguments[] = { argument1, argument2, argument3 };
	return __acpi_execute_method_integers(acpi_desc, handle, pathname, arguments, 3, output_buffer, out_buffer_len);
}

static inline status_t
__acpi_execute_simple_method_1_argument (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
													  const char* pathname, unsigned long argument)
{
	return __acpi_execute_method_1_argument(acpi_desc, handle, pathname, argument, NULL, NULL);
}

static inline status_t
__acpi_execute_simple_method_2_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
													   const char* pathname, unsigned long argument1, unsigned long argument2)
{
	return __acpi_execute_method_2_arguments(acpi_desc, handle, pathname, argument1, argument2, NULL, NULL);
}

static inline status_t
__acpi_execute_simple_method_3_arguments (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
													   const char* pathname, unsigned long argument1, unsigned long argument2, unsigned long argument3)
{
	return __acpi_execute_method_3_arguments(acpi_desc, handle, pathname, argument1, argument2, argument3, NULL, NULL);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_OBJECTS_EVALUATION_H__ */
