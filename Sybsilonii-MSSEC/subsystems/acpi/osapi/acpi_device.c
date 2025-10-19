
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi.c                                                                          **
 **  Description: This is the implementation of the acpi device class's methods (the constructor  **
 **               and destructor, etc.)                                                           **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <acpi.h>
#include <subsystems/acpi.h>
#include <subsystems/acpi/acpi_device.h>
#include <classes/device.h>
#include <acpi.h>
#include <syslogger.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	__subsys_acpi_device_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		__subsys_acpi_device_destructor	(void *const self);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const device_t _DeviceClass_;

const __subsys_acpi_device_t __class_ACPI_Device_ = {
	._baseclass_._baseclass_ = {
		.name				= "__subsys_acpi_device",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= __subsys_acpi_device_constructor,
			.destruct	= __subsys_acpi_device_destructor,
			.size			= sizeof(__subsys_acpi_device_t),
			.alignment	= alignof(__subsys_acpi_device_t),
			.base			= (type_descriptor_t *) &_DeviceClass_,
			.Type			= &__class_ACPI_Device_,
		},
	},
};

const __subsys_acpi_device_t *const __class_ACPI_Device = &__class_ACPI_Device_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsys_acpi_device_constructor (__subsys_acpi_device::constructor)
 * Description   : This is the constructor function for the __subsys_acpi_device class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __subsys_acpi_device to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __subsys_acpi_device.
 *                 @parent - The parent of the constructed __subsys_acpi_device or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __subsys_acpi_device.
 * Return        : A pointer to the newly initialized __subsys_acpi_device.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __subsys_acpi_device and make it a
 *                 constructed __subsys_acpi_device, therefore the __subsys_acpi_device for the __subsys_acpi_device (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
__subsys_acpi_device_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__subsys_acpi_device_t *const self_acpi_dev = self;

	const __oca_acpi_device_construction_arguments_t *const creation_arguments =
		(__oca_acpi_device_construction_arguments_t *) vargs;

	const void *const device_class = creation_arguments->device_class;
	const memory_allocator_t *const A = memory_allocator_of(self);

	function_precondition ( A != NULL );

#ifdef FUNCTION_TRACE
	debug_printf_trace("Creating an ACPI device ‘%s’ of type ‘%s’ (%p)... ",
							 object_name(self_acpi_dev), object_typename_of(device_class), device_class);
#endif /* FUNCTION_TRACE */

	{ /* ACPI `_HID' value */
		const ACPI_PNP_DEVICE_ID *const hid = creation_arguments->hardware_id;	/* ACPI `_HID' value */

		if ( hid != NULL ) {
			if ( likely ( (self_acpi_dev->hardware_id.id_string = A->allocate(A, hid->Length)) != NULL ) ) {
				strncpy(self_acpi_dev->hardware_id.id_string, hid->String, hid->Length);
				self_acpi_dev->hardware_id.id_length = hid->Length;
			}
		} else {
			self_acpi_dev->hardware_id.id_string = NULL;
		}
	}

	{ /* ACPI `_UID' value */
		const ACPI_PNP_DEVICE_ID *const uid = creation_arguments->unique_id;	/* ACPI `_UID' value */

		if ( uid != NULL ) {
			if ( likely ( (self_acpi_dev->unique_id.id_string = A->allocate(A, uid->Length)) != NULL ) ) {
				strncpy(self_acpi_dev->unique_id.id_string, uid->String, uid->Length);
				self_acpi_dev->unique_id.id_length = uid->Length;
			}
		} else {
			self_acpi_dev->unique_id.id_string = NULL;
		}
	}

	{ /* ACPI `_CLS' value */
		const ACPI_PNP_DEVICE_ID *const cls = creation_arguments->class_code;	/* ACPI `_CLS' value */

		if ( cls != NULL ) {
			if ( likely ( (self_acpi_dev->class_code.id_string = A->allocate(A, cls->Length)) != NULL ) ) {
				strncpy(self_acpi_dev->class_code.id_string, cls->String, cls->Length);
				self_acpi_dev->class_code.id_length = cls->Length;
			}
		} else {
			self_acpi_dev->class_code.id_string = NULL;
		}
	}

	list_init(&self_acpi_dev->compatible_id_list);

	{ /* ACPI `_CID' list */
		const ACPI_PNP_DEVICE_ID_LIST *const cid_list = creation_arguments->compatible_id_list;	/* ACPI `_CID' list */

		if ( cid_list != NULL ) for ( unsigned int i = 0; i < cid_list->Count; ++i ) {

			__subsys_acpi_object_id_t* devid = A->allocate(A, sizeof(*devid));

			devid->id_string = strdup(cid_list->Ids[i].String);
			devid->id_length = cid_list->Ids[i].Length;

			list_append(&self_acpi_dev->compatible_id_list, devid, id_entry);
		}
	}

	__oca_device_construction_arguments_t dca = {
		.oca = {
			.name = object_name(self),
			.parent = object_parent(self),
			.cookie = object_cookie(self),
		},
		.dev_mmio_segtab = NULL,
		.dev_nr_mmio_segs = 0,
	};

	device_t *const device = new (device_class, A, status, &dca);

	* ((device_t **) &self_acpi_dev->device) = device;

	if ( likely ( self_acpi_dev->device != NULL ) ) {

		debug_printf_trace("Created an ACPI device ‘%s’ of type ‘%s’: HID=[%.*s] UID=[%.*s] CID=[%.*s].",
								 object_name(self_acpi_dev), object_typename_of(device_class),
								 self_acpi_dev->hardware_id.id_length, self_acpi_dev->hardware_id.id_string,
								 self_acpi_dev->unique_id.id_length, self_acpi_dev->unique_id.id_string,
								 self_acpi_dev->class_code.id_length, self_acpi_dev->class_code.id_string);

		__subsys_acpi_object_id_t* devid_iter = NULL;
		unsigned int count = 0;

		list_foreach(devid_iter, &self_acpi_dev->compatible_id_list, id_entry) {
			syslog_printf_info(SYSLOG_PRF_PREFIX(ACPI) "The device ‘%s’ of type ‘%s’ is compatible with CID[%u]: %.*s." __CONSOLE_ENDL,
									 object_name(self_acpi_dev), object_typename_of(device_class),
									 count++, devid_iter->id_length, devid_iter->id_string);
		}
	} else {
#ifdef FUNCTION_TRACE
		debug_printf_trace("ERROR: Could not create an ACPI device of type ‘%s’ (%p).",
								 object_typename_of(self_acpi_dev), self_acpi_dev);
#endif /* FUNCTION_TRACE */
	}

	return likely ( self_acpi_dev->device != NULL ) ? self : NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __subsys_acpi_device_destructor (__subsys_acpi_device::destructor)
 * Description   : This is the destructor function for the class __subsys_acpi_device.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __subsys_acpi_device class to be destroyed.
 * Return        : A pointer to a constructed __subsys_acpi_device (__subsys_acpi_device whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __subsys_acpi_device allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
__subsys_acpi_device_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
