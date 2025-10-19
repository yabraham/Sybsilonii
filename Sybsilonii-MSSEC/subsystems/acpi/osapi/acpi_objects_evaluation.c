
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/acpi/acpi_objects_evaluation.c                                      **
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
#include <subsystems/acpi.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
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

#ifndef METHOD_NAME__RST
#	define METHOD_NAME__RST "_RST"
#endif /* !METHOD_NAME__RST */

#ifndef METHOD_NAME__HRV
#	define METHOD_NAME__HRV "_HRV"
#endif /* !METHOD_NAME__HRV */

#ifndef METHOD_NAME__OSC
#	define METHOD_NAME__OSC "_OSC"
#endif /* !METHOD_NAME__OSC */

#ifndef METHOD_NAME__DSM
#	define METHOD_NAME__DSM "_DSM"
#endif /* !METHOD_NAME__DSM */

#ifndef METHOD_NAME__OST
#	define METHOD_NAME__OST "_OST"
#endif /* !METHOD_NAME__OST */

#ifndef METHOD_NAME__EJ0
#	define METHOD_NAME__EJ0 "_EJ0"
#endif /* !METHOD_NAME__EJ0 */

#ifndef METHOD_NAME__LCK
#	define METHOD_NAME__LCK "_LCK"
#endif /* !METHOD_NAME__LCK */

#ifndef METHOD_NAME__STR
#	define METHOD_NAME__STR "_STR"
#endif /* !METHOD_NAME__STR */

#ifndef METHOD_NAME__SUN
#	define METHOD_NAME__SUN "_SUN"
#endif /* !METHOD_NAME__SUN */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                 _                           //
 //  |  ACPI Control Method execution functions implementation (public)  |                          //
 //  V                                                                   V                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __acpi_evaluate_object
 * Description   : Execute an ACPI Control Method with a variable number of ACPI reference arguments.
 ******************************************************************************************************/

extern status_t
__acpi_evaluate_object (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t _handle, const char* pathname,
								__subsys_acpi_object_t *IN _arguments, unsigned int nr_args, __subsys_acpi_buffer_t *OUT _output)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,pathname=%p,arguments=%p,nr_args=%u,output=%p",
										 acpi_desc, _handle, pathname, _arguments, nr_args, _output);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( pathname != NULL );

	const ACPI_HANDLE handle = (ACPI_HANDLE) _handle;

	ACPI_BUFFER* output = NULL, acpi_output;

	if ( _output != NULL ) {
		acpi_output.Pointer = _output->acpibuff_pointer;
		acpi_output.Length  = _output->acpibuff_length;
		output = &acpi_output;
	}

	ACPI_OBJECT_LIST* arguments = NULL, acpi_arguments;

	if ( _arguments != NULL ) {
		acpi_arguments.Pointer = (ACPI_OBJECT *) _arguments;
		acpi_arguments.Count	  = nr_args;
		arguments = &acpi_arguments;
	}

	return __subsys_ACPI_Status (AcpiEvaluateObject(handle, (char *) pathname, arguments, output));
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_evaluate_object_simple
 * Description   : Execute an ACPI Control Method requiring a single integer argument.
 ****************************************************************************************************/

extern status_t
__acpi_evaluate_object_integer (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
										  __subsys_acpi_object_t *IN arguments, unsigned int nr_args, unsigned long *OUT out_integer)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,pathname=%p,arguments=%p,nr_args=%u,out_integer=%p",
										 acpi_desc, handle, pathname, arguments, nr_args, out_integer);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( pathname != NULL );
	function_precondition ( sizeof(*out_integer) >= sizeof(((ACPI_OBJECT*)0)->Integer.Value) );

	_Static_assert ( sizeof(*out_integer) >= sizeof(((ACPI_OBJECT*)0)->Integer.Value) );

	__subsys_acpi_buffer_t output = {
		.acpibuff_pointer = out_integer,
		.acpibuff_length	= sizeof(*out_integer),
	};

	return __acpi_evaluate_object(acpi_desc, handle, pathname, arguments, nr_args,
											( out_integer != NULL ) ? &output : NULL );
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_evaluate_object_string
 * Description   : Execute an ACPI Control Method requiring a single string argument.
 ****************************************************************************************************/

extern status_t
__acpi_evaluate_object_string (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
										 __subsys_acpi_object_t *IN arguments, unsigned int nr_args, __subsys_acpi_string_t *OUT out_string)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,pathname=%p,arguments=%p,nr_args=%u,out_string=%p",
										 acpi_desc, handle, pathname, arguments, nr_args, out_string);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( pathname != NULL );
	function_precondition ( sizeof(out_string->acpistr_pointer) >= sizeof(((ACPI_OBJECT*)0)->String.Pointer) );
	function_precondition ( sizeof(out_string->acpistr_length) >= sizeof(((ACPI_OBJECT*)0)->String.Length) );

	_Static_assert ( sizeof(out_string->acpistr_pointer) >= sizeof(((ACPI_OBJECT*)0)->String.Pointer) );
	_Static_assert ( sizeof(out_string->acpistr_length) >= sizeof(((ACPI_OBJECT*)0)->String.Length) );

	__subsys_acpi_buffer_t output = {
		.acpibuff_pointer = NULL,
		.acpibuff_length	= ACPI_ALLOCATE_BUFFER,
	};

	status_t status = __acpi_evaluate_object(acpi_desc, handle, pathname, arguments, nr_args,
														  ( out_string != NULL ) ? &output : NULL);

	if ( status == SUCCESS && out_string != NULL ) {

		const ACPI_OBJECT* object = output.acpibuff_pointer;

		if ( object->Type != ACPI_TYPE_STRING || object->String.Type != ACPI_TYPE_STRING )
			return __subsys_ACPI_Status(AE_TYPE);

		out_string->acpistr_pointer = object->String.Pointer;
		out_string->acpistr_length = object->String.Length;
	}

	return status;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_evaluate_object_buffer
 * Description   : Execute an ACPI Control Method requiring a single generic buffer argument.
 ****************************************************************************************************/

extern status_t
__acpi_evaluate_object_buffer (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
										 __subsys_acpi_object_t *IN arguments, unsigned int nr_args, __subsys_acpi_buffer_t *OUT out_buffer)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,pathname=%p,arguments=%p,nr_args=%u,out_buffer=%p",
										 acpi_desc, handle, pathname, arguments, nr_args, out_buffer);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( pathname != NULL );
	function_precondition ( sizeof(out_buffer->acpibuff_pointer) >= sizeof(((ACPI_OBJECT*)0)->String.Pointer) );
	function_precondition ( sizeof(out_buffer->acpibuff_length) >= sizeof(((ACPI_OBJECT*)0)->String.Length) );

	_Static_assert ( sizeof(out_buffer->acpibuff_pointer) >= sizeof(((ACPI_OBJECT*)0)->String.Pointer) );
	_Static_assert ( sizeof(out_buffer->acpibuff_length) >= sizeof(((ACPI_OBJECT*)0)->String.Length) );

	__subsys_acpi_buffer_t output = {
		.acpibuff_pointer = NULL,
		.acpibuff_length	= ACPI_ALLOCATE_BUFFER,
	};

	status_t status = __acpi_evaluate_object(acpi_desc, handle, pathname, arguments, nr_args,
														  ( out_buffer != NULL ) ? &output : NULL);

	if ( status == SUCCESS && out_buffer != NULL ) {

		const ACPI_OBJECT* object = output.acpibuff_pointer;

		if ( object->Type != ACPI_TYPE_BUFFER || object->Package.Type != ACPI_TYPE_BUFFER )
			return __subsys_ACPI_Status(AE_TYPE);

		out_buffer->acpibuff_pointer = object->Buffer.Pointer;
		out_buffer->acpibuff_length = object->Buffer.Length;
	}

	return status;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_evaluate_object_package
 * Description   : Execute an ACPI Control Method requiring a single ACPI package argument.
 ****************************************************************************************************/

extern status_t
__acpi_evaluate_object_package (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
										  __subsys_acpi_object_t *IN arguments, unsigned int nr_args, __subsys_acpi_package_t *OUT out_package)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,pathname=%p,arguments=%p,nr_args=%u,out_package=%p",
										 acpi_desc, handle, pathname, arguments, nr_args, out_package);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( pathname != NULL );
	function_precondition ( sizeof(out_package->acpipkg_elements) >= sizeof(((ACPI_OBJECT*)0)->Package.Elements) );
	function_precondition ( sizeof(out_package->acpipkg_count) >= sizeof(((ACPI_OBJECT*)0)->Package.Count) );

	_Static_assert ( sizeof(out_package->acpipkg_elements) >= sizeof(((ACPI_OBJECT*)0)->Package.Elements) );
	_Static_assert ( sizeof(out_package->acpipkg_count) >= sizeof(((ACPI_OBJECT*)0)->Package.Count) );

	__subsys_acpi_buffer_t output = {
		.acpibuff_pointer = NULL,
		.acpibuff_length	= ACPI_ALLOCATE_BUFFER,
	};

	status_t status = __acpi_evaluate_object(acpi_desc, handle, pathname, arguments, nr_args,
														  ( out_package != NULL ) ? &output : NULL);

	if ( status == SUCCESS && out_package != NULL ) {

		const ACPI_OBJECT* object = output.acpibuff_pointer;

		if ( object->Type != ACPI_TYPE_PACKAGE || object->Package.Type != ACPI_TYPE_PACKAGE )
			return __subsys_ACPI_Status(AE_TYPE);

		out_package->acpipkg_elements = object->Package.Elements;
		out_package->acpipkg_count = object->Package.Count;
	}

	return status;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_evaluate_object_reference
 * Description   : Execute an ACPI Control Method requiring a single ACPI reference argument.
 ****************************************************************************************************/

extern status_t
__acpi_evaluate_object_reference (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const char* pathname,
											 __subsys_acpi_object_t *IN arguments, unsigned int nr_args, __subsys_acpi_reference_t *OUT out_reference)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,pathname=%p,arguments=%p,nr_args=%u,out_reference=%p",
										 acpi_desc, handle, pathname, arguments, nr_args, out_reference);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( pathname != NULL );
	function_precondition ( sizeof(out_reference->acpiref_type) >= sizeof(((ACPI_OBJECT*)0)->Reference.ActualType) );
	function_precondition ( sizeof(out_reference->acpiref_handle) >= sizeof(((ACPI_OBJECT*)0)->Reference.Handle) );

	_Static_assert ( sizeof(out_reference->acpiref_type) >= sizeof(((ACPI_OBJECT*)0)->Reference.ActualType) );
	_Static_assert ( sizeof(out_reference->acpiref_handle) >= sizeof(((ACPI_OBJECT*)0)->Reference.Handle) );

	__subsys_acpi_buffer_t output = {
		.acpibuff_pointer = out_reference,
		.acpibuff_length	= sizeof(*out_reference),
	};

	status_t status = __acpi_evaluate_object(acpi_desc, handle, pathname, arguments, nr_args,
														  ( out_reference != NULL ) ? &output : NULL );

	if ( status == SUCCESS && out_reference != NULL ) {

		const ACPI_OBJECT* object = output.acpibuff_pointer;

		if ( object->Type != ACPI_TYPE_LOCAL_REFERENCE || object->Package.Type != ACPI_TYPE_LOCAL_REFERENCE )
			return __subsys_ACPI_Status(AE_TYPE);

		out_reference->acpiref_type = object->Reference.ActualType;
		out_reference->acpiref_handle = object->Reference.Handle;
	}

	return status;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_integers
 * Description   : Execute an ACPI control method requiring several integer arguments.
 ****************************************************************************************************/

extern status_t
__acpi_execute_method_integers (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t _handle, const char* method,
										  unsigned long arguments[], const unsigned int nr_arguments, void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,method=%p,arguments=%p,nr_arguments=%u,output_buffer=%p,out_buffer_len=%p",
										 acpi_desc, _handle, method, arguments, nr_arguments, output_buffer, out_buffer_len);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( method != NULL );
	function_precondition ( _handle != NULL );

	ACPI_OBJECT* objects = ( nr_arguments > 0 ) ? kmemallocate(sizeof(objects) * nr_arguments) : NULL;

	if ( nr_arguments > 0 && unlikely ( objects == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	for ( unsigned int i = 0; i < nr_arguments; ++i) {
		objects[i].Type			 = ACPI_TYPE_INTEGER;
		objects[i].Integer.Value = arguments[i];
	}

	const ACPI_HANDLE handle = (ACPI_HANDLE) _handle;
	ACPI_OBJECT_LIST arguments_list = { .Pointer = objects, .Count = nr_arguments };
	ACPI_BUFFER acpi_output = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };

	ACPI_STATUS status = AcpiEvaluateObject(handle, (char *) method, ( nr_arguments > 0 ) ? &arguments_list : NULL,
														 ( output_buffer != NULL ) ? &acpi_output : NULL);

	if ( output_buffer != NULL )
		*output_buffer = acpi_output.Pointer;
	if ( out_buffer_len != NULL )
		*out_buffer_len = acpi_output.Length;

	return __subsys_ACPI_Status(status);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_strings
 * Description   : Execute an ACPI control method requiring several string arguments.
 ****************************************************************************************************/

extern status_t
__acpi_execute_method_strings (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t _handle, const char* method,
										 char* arguments[], const unsigned int args_lengths[], const unsigned int nr_arguments,
										 void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,method=%p,arguments=%p,args_lengths=%p,nr_arguments=%u,output_buffer=%p,out_buffer_len=%p",
										 acpi_desc, _handle, method, arguments, args_lengths, nr_arguments, output_buffer, out_buffer_len);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( method != NULL );
	function_precondition ( _handle != NULL );

	ACPI_OBJECT* objects = ( nr_arguments > 0 ) ? kmemallocate(sizeof(objects) * nr_arguments) : NULL;

	if ( nr_arguments > 0 && unlikely ( objects == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	for ( unsigned int i = 0; i < nr_arguments; ++i) {
		objects[i].Type			  = ACPI_TYPE_STRING;
		objects[i].String.Length  = args_lengths[i],
		objects[i].String.Pointer = arguments[i];
	}

	const ACPI_HANDLE handle = (ACPI_HANDLE) _handle;
	ACPI_OBJECT_LIST arguments_list = { .Pointer = objects, .Count = nr_arguments };
	ACPI_BUFFER acpi_output = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };

	ACPI_STATUS status = AcpiEvaluateObject(handle, (char *) method, ( nr_arguments > 0 ) ? &arguments_list : NULL,
														 ( output_buffer != NULL ) ? &acpi_output : NULL);

	if ( output_buffer != NULL )
		*output_buffer = acpi_output.Pointer;
	if ( out_buffer_len != NULL )
		*out_buffer_len = acpi_output.Length;

	return __subsys_ACPI_Status(status);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_execute_method_buffers
 * Description   : Execute an ACPI control method requiring context-free buffer arguments.
 ****************************************************************************************************/

extern status_t
__acpi_execute_method_buffers (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t _handle, const char* method,
										 void* arguments[], const unsigned int args_lengths[], const unsigned int nr_arguments,
										 void **OUT output_buffer, size_t *OUT out_buffer_len)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,method=%p,arguments=%p,args_lengths=%p,nr_arguments=%u,output_buffer=%p,out_buffer_len=%p",
										 acpi_desc, _handle, method, arguments, args_lengths, nr_arguments, output_buffer, out_buffer_len);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( method != NULL );
	function_precondition ( _handle != NULL );

	ACPI_OBJECT* objects = ( nr_arguments > 0 ) ? kmemallocate(sizeof(objects) * nr_arguments) : NULL;

	if ( nr_arguments > 0 && unlikely ( objects == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	for ( unsigned int i = 0; i < nr_arguments; ++i) {
		objects[i].Type			  = ACPI_TYPE_BUFFER;
		objects[i].Buffer.Length  = args_lengths[i],
		objects[i].Buffer.Pointer = arguments[i];
	}

	const ACPI_HANDLE handle = (ACPI_HANDLE) _handle;
	ACPI_OBJECT_LIST arguments_list = { .Pointer = objects, .Count = nr_arguments };
	ACPI_BUFFER acpi_output = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };

	ACPI_STATUS status = AcpiEvaluateObject(handle, (char *) method, ( nr_arguments > 0 ) ? &arguments_list : NULL,
														 ( output_buffer != NULL ) ? &acpi_output : NULL);

	if ( output_buffer != NULL )
		*output_buffer = acpi_output.Pointer;
	if ( out_buffer_len != NULL )
		*out_buffer_len = acpi_output.Length;

	return __subsys_ACPI_Status(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_return_device_status
 * Description   : Execute status method (_STA) to return the current status of an ACPI device.
 *****************************************************************************************************/

extern status_t
__acpi_return_device_status (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long *OUT out_status)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_status=%p", acpi_desc, handle, out_status);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_status != NULL );

	ACPI_BUFFER buffer = { .Pointer = out_status, .Length = sizeof(*out_status) };
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__INI, NULL, &buffer, ACPI_TYPE_INTEGER);

	return __subsys_ACPI_Status(status);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_system_identifier
 * Description   : Return the ACPI address (_ADR) attribute of an ACPI object.
 ****************************************************************************************************/

extern status_t
__acpi_return_local_address (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long long *OUT out_addr)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_addr=%p", acpi_desc, handle, out_addr);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_addr != NULL );

	ACPI_BUFFER buffer = { .Pointer = out_addr, .Length = sizeof(*out_addr) };
	/* Evaluate the _ADR attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__ADR, NULL, &buffer, ACPI_TYPE_INTEGER);

	return __subsys_ACPI_Status(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_return_hardware_identifier
 * Description   : Evaluate the Hardware ID (_HID) attribute of an ACPI namespace's object.
 *****************************************************************************************************/

extern status_t
__acpi_return_hardware_identifier (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, __subsys_acpi_object_id_t *OUT out_id)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_id=%p", acpi_desc, handle, out_id);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_id != NULL );

	ACPI_BUFFER buffer = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };
	/* Evaluate the _HID attribute of @handle if available. */
	ACPI_STATUS acpi_status = AcpiEvaluateObject(handle, METHOD_NAME__HID, NULL, &buffer);

	const ACPI_OBJECT* result = (ACPI_OBJECT *) buffer.Pointer;

	if ( ACPI_SUCCESS(acpi_status) ) {
		switch ( result->Type ) {
		case ACPI_TYPE_INTEGER:
			out_id->id_numeric_value = * (unsigned long long *) result->Integer.Value;
			break;
		case ACPI_TYPE_STRING:
			out_id->id_string = result->String.Pointer;
			out_id->id_length = result->String.Length;
			break;
		default:
			acpi_status = AE_TYPE;
		} /* switch */
	}

	return __subsys_ACPI_Status(acpi_status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************
 * Function Name : __acpi_return_unique_identifier
 * Description   : Evaluate the Unique ID attribute (_UID) of an ACPI namespace's object.
 *****************************************************************************************************/

extern status_t
__acpi_return_unique_identifier (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, __subsys_acpi_object_id_t *OUT out_id)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_id=%p", acpi_desc, handle, out_id);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_id != NULL );

	ACPI_BUFFER buffer = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };
	/* Evaluate the _UID attribute of @handle if available. */
	ACPI_STATUS acpi_status = AcpiEvaluateObject(handle, METHOD_NAME__UID, NULL, &buffer);

	const ACPI_OBJECT* result = (ACPI_OBJECT *) buffer.Pointer;

	if ( ACPI_SUCCESS(acpi_status) ) {
		switch ( result->Type ) {
		case ACPI_TYPE_INTEGER:
			out_id->id_numeric_value = * (unsigned long long *) result->Integer.Value;
			break;
		case ACPI_TYPE_STRING:
			out_id->id_string = result->String.Pointer;
			out_id->id_length = result->String.Length;
			break;
		default:
			acpi_status = AE_TYPE;
		} /* switch */
	}

	return __subsys_ACPI_Status(acpi_status);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_system_identifier
 * Description   : Return the ACPI system identifier string attribute (_SUB) of an ACPI object.
 ****************************************************************************************************/

extern status_t
__acpi_return_system_identifier (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, char **OUT out_string)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_string=%p", acpi_desc, handle, out_string);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_string != NULL );

	ACPI_BUFFER buffer = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };
	/* Evaluate the _SUB attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__SUB, NULL, &buffer, ACPI_TYPE_STRING);

	if ( ACPI_FAILURE(status) )
		return __subsys_ACPI_Status(status);

	const ACPI_OBJECT* object = buffer.Pointer;
	*out_string = object->String.Pointer;

	return SUCCESS;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __acpi_return_physical_location
 * Description   : Return the ACPI Physical Location of Device string attribute (_PLD) of an ACPI object.
 *********************************************************************************************************/

extern status_t
__acpi_return_physical_location (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, __subsystem_ACPI_PLD_Information_t *OUT out_pldinfo)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_pldinfo=%p", acpi_desc, handle, out_pldinfo);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_pldinfo != NULL );

	ACPI_BUFFER buffer = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };
	/* Evaluate the _PLD attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__PLD, NULL, &buffer, ACPI_TYPE_PACKAGE);

	if ( ACPI_FAILURE(status) )
		return __subsys_ACPI_Status(status);

	ACPI_OBJECT* object = buffer.Pointer;
	ACPI_PLD_INFO* acpi_pld_info;

	status = AcpiDecodePldBuffer(
		object->Package.Elements[0].Buffer.Pointer,
		object->Package.Elements[0].Buffer.Length,
		&acpi_pld_info
	);

	out_pldinfo->acpipld_revision					= acpi_pld_info->Revision;
	out_pldinfo->acpipld_vertical_position		= acpi_pld_info->VerticalPosition;
	out_pldinfo->acpipld_horizontal_position	= acpi_pld_info->HorizontalPosition;
	out_pldinfo->acpipld_vertical_offset		= acpi_pld_info->VerticalOffset;
	out_pldinfo->acpipld_horizontal_offset		= acpi_pld_info->HorizontalOffset;
	out_pldinfo->acpipld_height					= acpi_pld_info->Height;
	out_pldinfo->acpipld_shape						= acpi_pld_info->Shape;
	out_pldinfo->acpipld_dock						= acpi_pld_info->Dock;
	out_pldinfo->acpipld_lid						= acpi_pld_info->Lid;
	out_pldinfo->acpipld_panel						= acpi_pld_info->Panel;
	out_pldinfo->acpipld_user_visible			= acpi_pld_info->UserVisible;
	out_pldinfo->acpipld_group_orientation		= acpi_pld_info->GroupOrientation;
	out_pldinfo->acpipld_group_token				= acpi_pld_info->GroupToken;
	out_pldinfo->acpipld_group_position			= acpi_pld_info->GroupPosition;
	out_pldinfo->acpipld_bay						= acpi_pld_info->Bay;
	out_pldinfo->acpipld_ejectable				= acpi_pld_info->Ejectable;
	out_pldinfo->acpipld_ospm_eject_required	= acpi_pld_info->OspmEjectRequired;
	out_pldinfo->acpipld_cabinet_number			= acpi_pld_info->CabinetNumber;
	out_pldinfo->acpipld_card_cage_number		= acpi_pld_info->CardCageNumber;
	out_pldinfo->acpipld_reference				= acpi_pld_info->Reference;
	out_pldinfo->acpipld_rotation					= acpi_pld_info->Rotation;
	out_pldinfo->acpipld_order						= acpi_pld_info->Order;

	AcpiOsFree(buffer.Pointer);

	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_device_string
 * Description   : Return the ACPI Device String attribute (_STR) of an ACPI object.
 ****************************************************************************************************/

extern status_t
__acpi_return_device_string (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, wchar_t **OUT out_string)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p", acpi_desc, handle);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_string != NULL );

	ACPI_BUFFER buffer = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };
	/* Evaluate the _STR attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__STR, NULL, &buffer, ACPI_TYPE_STRING);

	if ( ACPI_FAILURE(status) )
		return __subsys_ACPI_Status(status);

	const ACPI_OBJECT* object = buffer.Pointer;
	*out_string = (wchar_t *) object->Buffer.Pointer;

	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_hardware_revision
 * Description   : Return the ACPI Hardware Revision (_HRV) attribute of an ACPI object.
 ****************************************************************************************************/

extern status_t
__acpi_return_hardware_revision (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long *OUT out_hwrev)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_hwrev=%p", acpi_desc, handle, out_hwrev);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_hwrev != NULL );

	ACPI_BUFFER buffer = { .Pointer = out_hwrev, .Length = sizeof(*out_hwrev), };
	/* Evaluate the _HRV attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__HRV, NULL, &buffer, ACPI_TYPE_INTEGER);

	return __subsys_ACPI_Status(status);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_slot_user_number
 * Description   : Return the ACPI Slot User Number (_SUN) attribute.
 ****************************************************************************************************/

extern status_t
__acpi_return_slot_user_number (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned long *OUT out_sun)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,out_sun=%p", acpi_desc, handle, out_sun);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_sun != NULL );

	ACPI_BUFFER buffer = { .Pointer = out_sun, .Length = sizeof(*out_sun), };
	/* Evaluate the _SUN attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__SUN, NULL, &buffer, ACPI_TYPE_INTEGER);

	return __subsys_ACPI_Status(status);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __acpi_return_DOS_device_name
 * Description   : Return the ACPI DOS Device Name (_DDN) attribute of an ACPI device.
 ****************************************************************************************************/

extern status_t
__acpi_return_DOS_device_name (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, char **OUT out_string)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p", acpi_desc, handle);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( out_string != NULL );

	ACPI_BUFFER buffer = { .Length = ACPI_ALLOCATE_BUFFER, .Pointer = NULL };
	/* Evaluate the _DDN attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__DDN, NULL, &buffer, ACPI_TYPE_STRING);

	if ( ACPI_FAILURE(status) )
		return __subsys_ACPI_Status(status);

	const ACPI_OBJECT* object = buffer.Pointer;
	*out_string = object->String.Pointer;

	return SUCCESS;
}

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

extern status_t
__acpi_execute_INIT (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p", acpi_desc, handle);
	function_precondition ( acpi_desc != NULL );
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__INI, NULL, NULL);
	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_RESET (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p", acpi_desc, handle);
	function_precondition ( acpi_desc != NULL );
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__RST, NULL, NULL);
	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_OST (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle,
						  unsigned long source_event, unsigned long source_code, __subsys_acpi_buffer_t* out_status)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,source_event=%lu,source_code=%lu,out_status=%p",
										 acpi_desc, handle, source_event, source_code, out_status);

	function_precondition ( acpi_desc != NULL );

	ACPI_OBJECT objects[] = {
		[0] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = source_event, },
		[1] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = source_code, },
		[2] = { .Type = ACPI_TYPE_INTEGER, .Buffer.Pointer = NULL, }
	};

	if ( out_status != NULL ) {
		objects[2].Buffer.Pointer	= out_status->acpibuff_pointer;
		objects[2].Buffer.Length	= out_status->acpibuff_length;
	}

	ACPI_OBJECT_LIST arguments = { .Pointer = objects, .Count = array_capacity(objects), };

	/* Evaluate the _OST attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__OST, &arguments, NULL);

	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_EJ0 (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p", acpi_desc, handle);

	function_precondition ( acpi_desc != NULL );

	ACPI_OBJECT object = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = 1, };
	ACPI_OBJECT_LIST argument = { .Pointer = &object, .Count = 1, };

	/* Evaluate the _EJ0 attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__EJ0, &argument, NULL);

	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_LOCK (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, bool lock)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,lock=%d", acpi_desc, handle, lock);

	function_precondition ( acpi_desc != NULL );

	ACPI_OBJECT object = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = !!lock, };
	ACPI_OBJECT_LIST argument = { .Pointer = &object, .Count = 1, };

	/* Evaluate the _LCK attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__LCK, &argument, NULL);

	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_REG (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, unsigned int space_id, unsigned long function)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,space_id=%u,function=%lu", acpi_desc, handle, space_id, function);

	function_precondition ( acpi_desc != NULL );

	ACPI_OBJECT objects[] = {
		[0] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = space_id, },
		[1] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = function, },
	};

	ACPI_OBJECT_LIST arguments = { .Pointer = objects, .Count = array_capacity(objects), };

	/* Evaluate the _REG attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__REG, &arguments, NULL);

	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_OSC (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const uuid_t* uuid, unsigned long revision_id,
						  unsigned int capbufflen, uint32_t cap_buffers[])
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,uuid=%p,revision_id=%lu,capbufflen=%u,cap_buffers=%p",
		acpi_desc, handle, uuid, revision_id, capbufflen, cap_buffers);

	function_precondition ( acpi_desc != NULL );
	function_precondition ( capbufflen > 0 );
	function_precondition ( cap_buffers != NULL );

	ACPI_BUFFER output = { .Pointer = NULL, .Length = ACPI_ALLOCATE_BUFFER, };

	ACPI_OBJECT objects[] = {
		[0] = { .Type = ACPI_TYPE_BUFFER, .Buffer.Pointer = (uint8_t *) uuid, .Buffer.Length = sizeof(*uuid), },
		[1] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = revision_id, },
		[2] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = capbufflen, },
		[3] = { .Type = ACPI_TYPE_BUFFER, .Buffer.Pointer = (uint8_t *) cap_buffers, .Buffer.Length = capbufflen * sizeof(cap_buffers[0]), },
	};

	ACPI_OBJECT_LIST arguments = { .Pointer = objects, .Count = array_capacity(objects), };

	/* Evaluate the _OSC attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObject(handle, METHOD_NAME__OSC, &arguments, &output);

	return __subsys_ACPI_Status(status);
}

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

extern status_t
__acpi_execute_DSM (__subsystem_ACPI_descriptor_t* acpi_desc, const __subsys_acpi_handle_t handle, const uuid_t* uuid, unsigned long revision_id,
						  unsigned long function, void* _package, int _type)
{
	debug_printf_function_trace("acpi_desc=%p,handle=%p,uuid=%p,revision_id=%lu,function=%lu,package=%p,type=%d",
		acpi_desc, handle, uuid, revision_id, function, _package, _type);

	function_precondition ( acpi_desc != NULL );

	ACPI_OBJECT* package = _package;
	ACPI_OBJECT_TYPE type = _type;

	ACPI_BUFFER output = { .Pointer = NULL, .Length = ACPI_ALLOCATE_BUFFER, };

	ACPI_OBJECT objects[] = {
		[0] = { .Type = ACPI_TYPE_BUFFER, .Buffer.Pointer = (uint8_t *) uuid, .Buffer.Length = sizeof(*uuid), },
		[1] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = revision_id, },
		[2] = { .Type = ACPI_TYPE_INTEGER, .Integer.Value = function, },
		[3] = { .Type = ACPI_TYPE_PACKAGE, .Package.Count = 0, .Package.Elements = NULL, },
	};

	if ( package != NULL )
		objects[3] = *package;

	ACPI_OBJECT_LIST arguments = { .Pointer = objects, .Count = array_capacity(objects), };

	/* Evaluate the _DSM attribute of @handle if available. */
	ACPI_STATUS status = AcpiEvaluateObjectTyped(handle, METHOD_NAME__DSM, &arguments, &output, type);

	return __subsys_ACPI_Status(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
