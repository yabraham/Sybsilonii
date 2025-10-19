
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_devices_enumeration.c                                     **
 **  Description : Enumeration of the ACPI devices found in the ACPI namespace.                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPI subsystem support is based on the EFI ACPI specifications, the Intel ACPI Component **
 **  Architecture (ACPICA) software library and the OS API and glue code.                         **
 **                                                                                               **
 **  The Advanced Configuration and Power Interface (ACPI) specification establishes industry co- **
 **  -mmon interfaces enabling the operating system (OS) to control and configure the platform's  **
 **  devices and power management.                                                                **
 **  The ACPI specification defines hardware and software interfaces and ACPI data structures.    **
 **                                                                                               **
 **  The ACPICA Subsystem implements the low level or fundamental aspects of the ACPI specificat- **
 **  ion. Included are an AML parser/interpreter, ACPI namespace management, ACPI table and devi- **
 **  ce support, and event handling. Since the ACPICA subsystem provides low-level system servic- **
 **  -es, it also requires low-level operating system services such as memory management, synchr- **
 **  -onization, scheduling, and I/O.                                                             **
 **                                                                                               **
 **  The ACPICA Subsystem consists of two major software components:                              **
 **  ○ The basic kernel-resident ACPICA Subsystem provides the fundamental ACPI services that     **
 **    are independent of any particular operating system.                                        **
 **  ○ The OS Services Layer (OSL) provides the conversion layer that interfaces the OS-indepen-  **
 **    dent ACPICA Subsystem to a particular host operating system.                               **
 **                                                                                               **
 **  (description taken from the ACPICA User and Reference Guide)                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “Advanced Configuration and Power Interface (ACPI) specifications -    **
 **  ACPI Specification Version 6.5” (released August 2022) governed by the ACPI Forum of the     **
 **  Extensible Firmware Interface (EFI) organization.                                            **
 **  A copy of the specification is available at https://uefi.org/specifications.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <acpi.h>
#include <subsystems/acpi/acpi_devices_enumeration.h>
#include <subsystems/acpi.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <system/system_devices_tree.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
#include <kernel/objects.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <error-handling/status_information_stackable.h>
#include <memory-management/translation.h>
#include <locale/symbols.h>
#include <syslogger.h>
#include <console.h>
#include <stacktrace.h>
#include <debugging.h>
#include <debug/debug_trace_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

//static bool check_valid_acpi_version (unsigned char major, unsigned char minor);

static ACPI_STATUS acpiwalk_enumerate_devices (ACPI_HANDLE object, UINT32 nesting_level, void* context, void** return_value);

typedef struct {
	__subsystem_ACPI_descriptor_t				* acpi_descriptor;
	__subsystem_ACPI_devices_collection_t	* acpi_devices;
} __namespace_walking_callback_argument_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : subsystem_ACPI_enumerate_devices
 * Description   : Enumerate ACPI devices by walking the ACPI namespace and probing devices found.
 ****************************************************************************************************/

extern status_t
subsystem_ACPI_enumerate_devices (__subsystem_ACPI_descriptor_t *const acpi_desc, __subsystem_ACPI_devices_collection_t *const out_devices)
{
	debug_printf_function_trace("acpi_desc=%p,out_devices=%p", acpi_desc, out_devices);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_devices != NULL );

	syslog_puts_normal(SYSLOG_PRF_PREFIX(ACPI) __CONSOLE_ANSI_SEQ_BOLD "• Scanning the ACPI namespace for attached devices... " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	status_t status = __sys_Status_ERROR_General_Fault;

	/* _______________________________________________________________________________________________
	 * Enumerate devices by the ACPI subsystem. */

#define BREAK_ON_ERROR(func_call)																	\
		{																										\
			status = func_call;																			\
			if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) )		\
				break;																						\
		}

#define WARNING_ON_ERROR(func_call)																																		\
		{																																											\
			status = func_call;																																				\
			if ( unlikely ( (status) != SUCCESS && _status_is_warning(status) ) )																			\
				syslog_printf_warning(SYSLOG_PRF_PREFIX(ACPI) 																										\
					SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(status, "ACPI namespace scanning and device enumeration produced a warning."));		\
		}

	ACPI_STATUS acpi_status;

	__namespace_walking_callback_argument_t nswlkctx = {
		.acpi_descriptor = acpi_desc,
		.acpi_devices = out_devices,
	};

	do {

		acpi_status = AcpiWalkNamespace (ACPI_TYPE_DEVICE, ACPI_ROOT_OBJECT, UINT32_MAX,
												   acpiwalk_enumerate_devices, NULL, &nswlkctx, NULL);

		if ( ACPI_FAILURE(acpi_status) ) {
			status = __subsys_ACPI_Status(acpi_status);
			break;
		}

		status = SUCCESS;

	} while (0);

#undef BREAK_ON_ERROR

	if ( status != SUCCESS && !_status_is_warning(status) ) {
		syslog_printf_warning(SYSLOG_PRF_PREFIX(ACPI) SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(status, "ACPI devices enumeration was aborted due to an error."));
		return status;
	}

	syslog_puts_normal(SYSLOG_PRF_PREFIX(ACPI) "DONE: Scanning of devices in the ACPI namespace completed." __CONSOLE_ENDL);

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : acpiwalk_enumerate_devices
 * Description   : Enumerate all the devices encoded in the ACPI namespace.
 ****************************************************************************************************/

static ACPI_STATUS
acpiwalk_enumerate_devices (const ACPI_HANDLE device_handle, UINT32 nesting_level, void* context, void** return_value)
{
	debug_printf_function_trace("device_handle=%p,nesting_level=%u,context=%p,return_value=%p",
										 device_handle, nesting_level, context, return_value);

	const __namespace_walking_callback_argument_t *const nswlkctx = context;

	__subsystem_ACPI_descriptor_t *const acpi_desc = nswlkctx->acpi_descriptor;
	__subsystem_ACPI_devices_collection_t *const devices_list = nswlkctx->acpi_devices;

	function_postcondition ( __object_is_map_container(&devices_list->acpi_namespace_map) );

	ACPI_DEVICE_INFO* devinfo = NULL;
	ACPI_STATUS acpi_status = AcpiGetObjectInfo(device_handle, &devinfo);

	if ( ACPI_FAILURE(acpi_status) || devinfo == NULL )
		return AE_OK;	/* keep walking the namespace. */

	ACPI_BUFFER acpi_devname_buffer = { .Length = ACPI_ALLOCATE_BUFFER, };
	ACPI_BUFFER acpi_devpathname_buffer = { .Length = ACPI_ALLOCATE_BUFFER, };

	acpi_status = AcpiGetName(device_handle, ACPI_SINGLE_NAME, &acpi_devname_buffer);
	acpi_status = AcpiGetName(device_handle, ACPI_FULL_PATHNAME, &acpi_devpathname_buffer);

	ACPI_HANDLE parent_device_handle = NULL;
	ACPI_BUFFER acpi_parentdevname_buffer = { .Length = ACPI_ALLOCATE_BUFFER, };
	ACPI_BUFFER acpi_parentdevpathname_buffer = { .Length = ACPI_ALLOCATE_BUFFER, };

	acpi_status = AcpiGetParent(device_handle, &parent_device_handle);

	if ( ACPI_SUCCESS(acpi_status) ) {
		acpi_status = AcpiGetName(parent_device_handle, ACPI_SINGLE_NAME, &acpi_parentdevname_buffer);
		acpi_status = AcpiGetName(parent_device_handle, ACPI_FULL_PATHNAME, &acpi_parentdevpathname_buffer);
	} else {
		parent_device_handle = NULL;
	}

	char pr_buffer[32];

	syslog_printf_verbose(SYSLOG_PRF_PREFIX(ACPI) "Device [" __CONSOLE_ANSI_SEQ_C_BRWHITE "%.*s" __CONSOLE_ANSI_SEQ_RESET "] found at %.*s%s"
								 __CONSOLE_ANSI_SEQ_C_BRWHITE "%s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%.*s" __CONSOLE_ANSI_SEQ_RESET
								 __CONSOLE_ANSI_SEQ_C_BRWHITE "%s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%.*s" __CONSOLE_ANSI_SEQ_RESET
								 __CONSOLE_ANSI_SEQ_C_BRWHITE "%s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%.*s" __CONSOLE_ANSI_SEQ_RESET,
								 acpi_devname_buffer.Length, acpi_devname_buffer.Pointer,
								 acpi_devpathname_buffer.Length, acpi_devpathname_buffer.Pointer,
								 (devinfo->Valid & (ACPI_VALID_HID | ACPI_VALID_UID | ACPI_VALID_CLS)) ? ": " : "",
								 (devinfo->Valid & ACPI_VALID_HID) ? "HID: " : "", devinfo->HardwareId.Length, (devinfo->Valid & ACPI_VALID_HID) ? devinfo->HardwareId.String : "",
								 (devinfo->Valid & ACPI_VALID_UID) ? " UID: " : "", devinfo->UniqueId.Length, (devinfo->Valid & ACPI_VALID_UID) ? devinfo->UniqueId.String : "",
								 (devinfo->Valid & ACPI_VALID_CLS) ? " Class: " : "", devinfo->ClassCode.Length, (devinfo->Valid & ACPI_VALID_CLS) ? devinfo->ClassCode.String : "");

	syslog_printf_info(__CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRWHITE "Address: " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET,
							 (devinfo->Valid & ACPI_VALID_ADR) ? (snprintf(pr_buffer, sizeof(pr_buffer), "%pa", devinfo->Address), pr_buffer) : "(none)");

	wchar_t* devstr = NULL;		__acpi_return_device_string(acpi_desc, device_handle, &devstr);
	char* sysid = NULL;			__acpi_return_system_identifier(acpi_desc, device_handle, &sysid);
	unsigned long hwrev = 0;	__acpi_return_hardware_revision(acpi_desc, device_handle, &hwrev);
	char* devddn = NULL;			__acpi_return_DOS_device_name(acpi_desc, device_handle, &devddn);

#if 0
	char buffer[100];
	ACPI_BUFFER Buffer = { .Length = sizeof(buffer), .Pointer = buffer, };
	ACPI_OBJECT *obj = (void *) buffer;

	ACPI_STATUS ae;
//	ae = AcpiEvaluateObject(device_handle, "_ADR", NULL, &Buffer);
//	if ( obj.Type == ACPI_TYPE_INTEGER )
//		printf("%s status=%u, AcpiEvaluateObject(_ADR)=%pa." __CONSOLE_ENDL, __func__, ae, obj.Integer.Value);

	ae = AcpiEvaluateObject(device_handle, "_HID", NULL, &Buffer);
	if ( ACPI_SUCCESS(ae) ) {
		if ( obj->Type == ACPI_TYPE_STRING )
			printf("%s status=%u, AcpiEvaluateObject(_HID)=(%d,%u,%s)." __CONSOLE_ENDL, __func__, ae, obj->String.Type, obj->String.Length, obj->String.Pointer);
		else if ( obj->Type == ACPI_TYPE_INTEGER )
			printf("%s status=%u, AcpiEvaluateObject(_HID)=(0x%x)." __CONSOLE_ENDL, __func__, ae, obj->Integer.Value);
	} else {
		printf("%s (_HID) status=%u." __CONSOLE_ENDL, __func__, ae);
	}

	ae = AcpiEvaluateObject(device_handle, "_UID", NULL, &Buffer);
	if ( ACPI_SUCCESS(ae) ) {
		if ( obj->Type == ACPI_TYPE_STRING )
			printf("%s status=%u, AcpiEvaluateObject(_UID)=(%d,%u,%s)." __CONSOLE_ENDL, __func__, ae, obj->String.Type, obj->String.Length, obj->String.Pointer);
		else if ( obj->Type == ACPI_TYPE_INTEGER )
			printf("%s status=%u, AcpiEvaluateObject(_UID)=(0x%x)." __CONSOLE_ENDL, __func__, ae, obj->Integer.Value);
	} else {
		printf("%s (_UID) status=%u." __CONSOLE_ENDL, __func__, ae);
	}

	ae = AcpiEvaluateObject(device_handle, "_CID", NULL, &Buffer);
	if ( ACPI_SUCCESS(ae) ) {
		if ( obj->Type == ACPI_TYPE_STRING )
			printf("%s status=%u, AcpiEvaluateObject(_CID)=(%d,%u,%s)." __CONSOLE_ENDL, __func__, ae, obj->String.Type, obj->String.Length, obj->String.Pointer);
		else if ( obj->Type == ACPI_TYPE_INTEGER )
			printf("%s status=%u, AcpiEvaluateObject(_CID)=(0x%x)." __CONSOLE_ENDL, __func__, ae, obj->Integer.Value);
	} else {
		printf("%s (_CID) status=%u." __CONSOLE_ENDL, __func__, ae);
	}
#endif

	/* __________________________________________________________________________________________________________
	 * Create an ACPI device object handle:
	 */

	status_t status = __sys_Status_ERROR_General_Fault;
	device_t* parent_device = map_at(&devices_list->acpi_namespace_map, acpi_parentdevpathname_buffer.Pointer);

#if 0
	if ( parent_device == NULL )
		parent_device = (device_t *) __sys_machine;
#endif

	__subsys_acpi_device_t* dev =
		__subsys_acpi_device_allocate(__class_Device, acpi_devname_buffer.Pointer, __sys_kmem,
												/*parent*/ parent_device, /*cookie*/ device_handle,
												(devinfo->Valid & ACPI_VALID_HID) ? &devinfo->HardwareId : NULL,
												(devinfo->Valid & ACPI_VALID_UID) ? &devinfo->UniqueId : NULL,
												(devinfo->Valid & ACPI_VALID_CLS) ? &devinfo->ClassCode : NULL,
												(devinfo->Valid & ACPI_VALID_CID) ? &devinfo->CompatibleIdList : NULL);

	if ( likely ( _isValid(dev) ) ) {

		//	fdt_get_path(__sys_system_devices_tree.device_tree, fdt_parent_node, fdt_path, sizeof(fdt_path));

		dev->device_string		= devstr;
		dev->system_identifier	= sysid;
		dev->hardware_revision	= hwrev;
		dev->device_DOS_name		= devddn;

		/* Associate the ACPI name to the kernel device object. */
		assert ( acpi_parentdevpathname_buffer.Pointer != NULL );
		map_insert(&devices_list->acpi_namespace_map, acpi_devpathname_buffer.Pointer, dev);

		syslog_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		debug_printf_trace( "Device [" __CONSOLE_ANSI_SEQ_C_BRWHITE "%.*s" __CONSOLE_ANSI_SEQ_RESET "] at %.*s: _STR: [%s], _SUB: [%s], _HRV: [0x%lx], _DDN: [%s]" __CONSOLE_ANSI_SEQ_RESET,
								 acpi_devname_buffer.Length, acpi_devname_buffer.Pointer,
								 acpi_devpathname_buffer.Length, acpi_devpathname_buffer.Pointer,
								 dev->device_string, dev->system_identifier, dev->hardware_revision, dev->device_DOS_name);

		/* Finally, add the device to the kernel devices tree. */
		status = __sys_add_device_to_system(dev);

	} else {
		status = (void *) dev;
	}

	if ( status != SUCCESS )
		syslog_printf_verbose(__CONSOLE_ANSI_SEQ_RESET ": " __CONSOLE_ANSI_SEQ_ERROR "An error occured -- %s" __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,
									 _error_description(status));

	return AE_OK;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
