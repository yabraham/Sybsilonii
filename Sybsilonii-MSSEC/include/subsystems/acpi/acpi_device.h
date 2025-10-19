
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi_device.h                                                   **
 **  Description: ACPI device representation.                                                     **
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

#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_DEVICE_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_DEVICE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <classes/device.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct acpi_pnp_device_id __subsys_acpi_ACPI_PNP_DEVICE_ID;
typedef struct acpi_pnp_device_id_list __subsys_acpi_ACPI_PNP_DEVICE_ID_LIST;

#define __subsys_acpi_IS_PNP_DEVICE_ID_VALID(_devid) ((_devid)->id_string != NULL)

/*
 * struct __subsys_acpi_device - ACPI subsystem device representation.
 * ------------------------------------------------------------------------------------------------- */
typedef struct __subsys_acpi_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;	/* __subsys_acpi_device : device (acpi_device is a device) */

	/* The backend device. Actual type determined during device enumeration and probing. */
	device_t	*const device;

	/* device ACPI identification: Hardware ID (HID), Unique ID (UID), Class (CLS) and Compatible ID (CID) */

	__subsys_acpi_object_id_t					hardware_id;			/* ACPI `_HID' value */
	__subsys_acpi_object_id_t					unique_id;				/* ACPI `_UID' value */
	__subsys_acpi_object_id_t					class_code;				/* ACPI `_CLS' value */
	list_head_t(__subsys_acpi_object_id)	compatible_id_list;	/* ACPI `_CID' list */

	const char		*	namespace_path;		/* The path in the ACPI namespace leading to the device. */
	char				*	system_identifier;	/* derived from ACPI `_SUB' String attribute. */
	unsigned long		hardware_revision;	/* derived from ACPI `_HRV' Integer attribute. */
	wchar_t			*	device_string;			/* derived from ACPI `_STR' Unicode String attribute. */
	char				*	device_DOS_name;		/* derived from ACPI `_DDN' String attribute. */

} __subsys_acpi_device_t;

#define __subsys_acpi_to_acpi_device(_obj)	(upcast(__subsys_acpi_device_t,__class_ACPI_Device,(_obj)))
#define __object_is_acpi_device(_obj)			(upcast(__subsys_acpi_device_t,__class_ACPI_Device,(_obj)))

typedef struct __oca_acpi_device_construction_arguments {
	__oca_device_construction_arguments_t				dca;
	const void												*	device_class;
	const __subsys_acpi_ACPI_PNP_DEVICE_ID			*	hardware_id;			/* ACPI ‘_HID’ ACPI_PNP_DEVICE_ID */
	const __subsys_acpi_ACPI_PNP_DEVICE_ID			*	unique_id;				/* ACPI ‘_UID’ ACPI_PNP_DEVICE_ID */
	const __subsys_acpi_ACPI_PNP_DEVICE_ID			*	class_code;				/* ACPI ‘_CLS’ ACPI_PNP_DEVICE_ID */
	const __subsys_acpi_ACPI_PNP_DEVICE_ID_LIST	*	compatible_id_list;	/* ACPI ‘_CID’ ACPI_PNP_DEVICE_ID list */
} __oca_acpi_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const __subsys_acpi_device_t *const __class_ACPI_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void* __subsys_acpi_device_initialize
	(void *const acpi_device, const_string name, const void *const device_class,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL,
	 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	hardware_id,			/* ACPI `_HID' value */
	 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	unique_id,				/* ACPI `_UID' value */
	 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	class_code,				/* ACPI `_CLS' value */
	 __subsys_acpi_ACPI_PNP_DEVICE_ID_LIST	*	compatible_id_list	/* ACPI `_CID' list */ );

static inline void* __subsys_acpi_device_allocate
	(const void *const device_class, const_string name, const memory_allocator_t *const A,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL,
	 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	hardware_id,			/* ACPI `_HID' value */
	 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	unique_id,				/* ACPI `_UID' value */
	 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	class_code,				/* ACPI `_CLS' value */
	 __subsys_acpi_ACPI_PNP_DEVICE_ID_LIST	*	compatible_id_list	/* ACPI `_CID' list */ );

static inline void __subsys_acpi_device_free (void* acpi_device);
static inline void __subsys_acpi_device_deinit (void* acpi_device);

static inline const object* __subsys_acpi_device_type_of (const void *const __subsys_acpi_device);
static inline const_string __subsys_acpi_device_name (const void *const __subsys_acpi_device);
static inline const reference_counter_t* __subsys_acpi_device_refcounter (const void *const __subsys_acpi_device);
static inline const object* __subsys_acpi_device_parent (const void *const __subsys_acpi_device);
static inline void* __subsys_acpi_device_cookie (const void *const __subsys_acpi_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsys_acpi_device_allocate
 * Description   : Allocate a new ACPI device of specific underlying class of @device_class.
 *******************************************************************************************************/

static inline void *
__subsys_acpi_device_allocate (const void *const device_class, const_string name, const memory_allocator_t *const A,
										 void *const parent OPTIONAL, void *const cookie OPTIONAL,
										 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	hardware_id,			/* ACPI `_HID' value */
										 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	unique_id,				/* ACPI `_UID' value */
										 __subsys_acpi_ACPI_PNP_DEVICE_ID		*	class_code,				/* ACPI `_CLS' value */
										 __subsys_acpi_ACPI_PNP_DEVICE_ID_LIST	*	compatible_id_list	/* ACPI `_CID' list */ )
{
	debug_printf_function_trace("device_class=%p,name=%p,A=%p,parent=%p,cookie=%p,hardware_id=%p,unique_id=%p,class_code=%p,compatible_id_list=%p",
										 device_class, name, A, parent, cookie, hardware_id, unique_id, class_code, compatible_id_list);

	function_precondition ( device_class != NULL );
	function_precondition ( __ooc_check_cast(__class_Device, device_class) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_acpi_device_construction_arguments_t adca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = NULL,
			.dev_nr_mmio_segs = 0,
		},
		.device_class 		  = device_class,
		.hardware_id  		  = hardware_id,			/* ACPI ‘_HID’ ACPI_PNP_DEVICE_ID */
		.unique_id	  		  = unique_id,				/* ACPI ‘_UID’ ACPI_PNP_DEVICE_ID */
		.class_code			  = class_code,			/* ACPI ‘_CLS’ ACPI_PNP_DEVICE_ID */
		.compatible_id_list = compatible_id_list,	/* ACPI ‘_CID’ ACPI_PNP_DEVICE_ID list */
	};

	__subsys_acpi_device_t *const dev = new (__class_ACPI_Device, A, &status, &adca);

	return ( likely ( dev != NULL && status == SUCCESS ) ) ? dev : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsys_acpi_device_initialize
 * Description   : Initialize an existing ACPI device of specific underlying class of @device_class.
 *******************************************************************************************************/

static inline void *
__subsys_acpi_device_initialize (void *const acpi_device, const_string name, const void *const device_class,
											void *const parent OPTIONAL, void *const cookie OPTIONAL,
											__subsys_acpi_ACPI_PNP_DEVICE_ID			*	hardware_id,			/* ACPI `_HID' value */
											__subsys_acpi_ACPI_PNP_DEVICE_ID			*	unique_id,				/* ACPI `_UID' value */
											__subsys_acpi_ACPI_PNP_DEVICE_ID			*	class_code,				/* ACPI `_CLS' value */
											__subsys_acpi_ACPI_PNP_DEVICE_ID_LIST	*	compatible_id_list	/* ACPI `_CID' list */ )
{
	debug_printf_function_trace("acpi_device=%p,name=%p,device_class=%p,parent=%p,cookie=%p,hardware_id=%p,unique_id=%p,class_code=%p,compatible_id_list=%p",
										 acpi_device, name, device_class, parent, cookie, hardware_id, unique_id, class_code, compatible_id_list);

	function_precondition ( acpi_device != NULL );
	function_precondition ( device_class != NULL );
	function_precondition ( __ooc_check_cast(__class_Device, device_class) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_acpi_device_construction_arguments_t adca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = NULL,
			.dev_nr_mmio_segs = 0,
		},
		.device_class 		  = device_class,
		.hardware_id  		  = hardware_id,			/* ACPI ‘_HID’ ACPI_PNP_DEVICE_ID */
		.unique_id	  		  = unique_id,				/* ACPI ‘_UID’ ACPI_PNP_DEVICE_ID */
		.class_code			  = class_code,			/* ACPI ‘_CLS’ ACPI_PNP_DEVICE_ID */
		.compatible_id_list = compatible_id_list,	/* ACPI ‘_CID’ ACPI_PNP_DEVICE_ID list */
	};

	__subsys_acpi_device_t *const dev = init (acpi_device, __class_ACPI_Device, &status, &adca);

	return ( likely ( dev != NULL && status == SUCCESS ) ) ? dev : _MkError(status);
}

static inline void
__subsys_acpi_device_free (void *const acpi_device)
{
	object_delete(acpi_device);
}

extern void
__subsys_acpi_device_deinit (void *const acpi_device)
{
	deinit(acpi_device);
}

static inline const object*
__subsys_acpi_device_type_of (const void *const acpi_device)
{
	return object_type_of(acpi_device);
}

static inline const_string
__subsys_acpi_device_name (const void *const acpi_device)
{
	return object_name(acpi_device);
}

static inline const reference_counter_t*
__subsys_acpi_device_refcounter (const void *const acpi_device)
{
	return object_reference_counter(acpi_device);
}

static inline const object*
__subsys_acpi_device_parent (const void *const acpi_device)
{
	return object_parent(acpi_device);
}

static inline void*
__subsys_acpi_device_cookie (const void *const acpi_device)
{
	return object_cookie(acpi_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_ACPI_DEVICE_H__ */
