
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi_errors_and_warnings.c                                      **
 **  Description: ACPICA subsystem specific errors and warnings. ACPICA has a common and consist- **
 **               ent set of return codes is used throughout the ACPICA subsystem.                **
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
	#error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <acpi.h>
#include <subsystems/acpi.h>
#include <system/configuration.h>
#include <system/parameters.h>
#include <system/system_global_errors.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define SUBSYSTEM_NAME "ACPI"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

enum {
	__subsys_ACPI_Status_Code_NotSupported 					= 1,
	__subsys_ACPI_Status_Code_Table_Mismatch_Signature,
};

static const define_subsystem_error(ACPI, __subsys_ACPI_Status_Code_NotSupported, "ACPI is not supported on this system");
const status_t __subsys_ACPI_Status_NotSupported = subsystem_error_reference(ACPI, __subsys_ACPI_Status_Code_NotSupported);

static const define_subsystem_error(ACPI, AE_ERROR, "Unspecified error");
const status_t __subsys_ACPI_Status_AE_ERROR = subsystem_error_reference(ACPI, AE_ERROR);

static const define_subsystem_error(ACPI, __subsys_ACPI_Status_Code_Table_Mismatch_Signature, "Table signature mismatch expected signature");
const status_t __subsys_ACPI_Status_Table_Mismatch_Signature = subsystem_error_reference(ACPI, __subsys_ACPI_Status_Code_Table_Mismatch_Signature);

static const define_subsystem_error(ACPI, AE_NO_ACPI_TABLES, "ACPI tables could not be found");
const status_t __subsys_ACPI_Status_AE_NO_ACPI_TABLES = subsystem_error_reference(ACPI, AE_NO_ACPI_TABLES);

static const define_subsystem_error(ACPI, AE_NO_NAMESPACE, "namespace has not been loaded");
const status_t __subsys_ACPI_Status_AE_NO_NAMESPACE = subsystem_error_reference(ACPI, AE_NO_NAMESPACE);

static const define_subsystem_error(ACPI, AE_NO_MEMORY, "Insufficient dynamic memory");
const status_t __subsys_ACPI_Status_AE_NO_MEMORY = subsystem_error_reference(ACPI, AE_NO_MEMORY);

static const define_subsystem_error(ACPI, AE_NOT_FOUND, "The requested entity could not found");
const status_t __subsys_ACPI_Status_AE_NOT_FOUND = subsystem_error_reference(ACPI, AE_NOT_FOUND);

static const define_subsystem_error(ACPI, AE_NOT_EXIST, "The required entity does not exist");
const status_t __subsys_ACPI_Status_AE_NOT_EXIST = subsystem_error_reference(ACPI, AE_NOT_EXIST);

static const define_subsystem_error(ACPI, AE_ALREADY_EXISTS, "The entity already exists");
const status_t __subsys_ACPI_Status_AE_ALREADY_EXISTS = subsystem_error_reference(ACPI, AE_ALREADY_EXISTS);

static const define_subsystem_error(ACPI, AE_TYPE, "The object type is incorrect");
const status_t __subsys_ACPI_Status_AE_TYPE = subsystem_error_reference(ACPI, AE_TYPE);

static const define_subsystem_error(ACPI, AE_NULL_OBJECT, "Required object was missing");
const status_t __subsys_ACPI_Status_AE_NULL_OBJECT = subsystem_error_reference(ACPI, AE_NULL_OBJECT);

static const define_subsystem_error(ACPI, AE_NULL_ENTRY, "The requested object does not exist");
const status_t __subsys_ACPI_Status_AE_NULL_ENTRY = subsystem_error_reference(ACPI, AE_NULL_ENTRY);

static const define_subsystem_error(ACPI, AE_BUFFER_OVERFLOW, "The buffer provided is too small");
const status_t __subsys_ACPI_Status_AE_BUFFER_OVERFLOW = subsystem_error_reference(ACPI, AE_BUFFER_OVERFLOW);

static const define_subsystem_error(ACPI, AE_STACK_OVERFLOW, "An internal stack overflowed");
const status_t __subsys_ACPI_Status_AE_STACK_OVERFLOW = subsystem_error_reference(ACPI, AE_STACK_OVERFLOW);

static const define_subsystem_error(ACPI, AE_STACK_UNDERFLOW, "An internal stack underflowed");
const status_t __subsys_ACPI_Status_AE_STACK_UNDERFLOW = subsystem_error_reference(ACPI, AE_STACK_UNDERFLOW);

static const define_subsystem_error(ACPI, AE_NOT_IMPLEMENTED, "The feature is not implemented");
const status_t __subsys_ACPI_Status_AE_NOT_IMPLEMENTED = subsystem_error_reference(ACPI, AE_NOT_IMPLEMENTED);

static const define_subsystem_error(ACPI, AE_SUPPORT, "The feature is not supported");
const status_t __subsys_ACPI_Status_AE_SUPPORT = subsystem_error_reference(ACPI, AE_SUPPORT);

static const define_subsystem_error(ACPI, AE_LIMIT, "A prestatic const defined limit was exceeded");
const status_t __subsys_ACPI_Status_AE_LIMIT = subsystem_error_reference(ACPI, AE_LIMIT);

static const define_subsystem_error(ACPI, AE_TIME, "A time limit or timeout expired");
const status_t __subsys_ACPI_Status_AE_TIME = subsystem_error_reference(ACPI, AE_TIME);

static const define_subsystem_error(ACPI, AE_ACQUIRE_DEADLOCK, "Internal error, attempt was made to acquire a mutex in improper order");
const status_t __subsys_ACPI_Status_AE_ACQUIRE_DEADLOCK = subsystem_error_reference(ACPI, AE_ACQUIRE_DEADLOCK);

static const define_subsystem_error(ACPI, AE_RELEASE_DEADLOCK, "Internal error, attempt was made to release a mutex in improper order");
const status_t __subsys_ACPI_Status_AE_RELEASE_DEADLOCK = subsystem_error_reference(ACPI, AE_RELEASE_DEADLOCK);

static const define_subsystem_error(ACPI, AE_NOT_ACQUIRED, "An attempt to release a mutex or Global Lock without a previous acquire");
const status_t __subsys_ACPI_Status_AE_NOT_ACQUIRED = subsystem_error_reference(ACPI, AE_NOT_ACQUIRED);

static const define_subsystem_error(ACPI, AE_ALREADY_ACQUIRED, "Internal error, attempt was made to acquire a mutex twice");
const status_t __subsys_ACPI_Status_AE_ALREADY_ACQUIRED = subsystem_error_reference(ACPI, AE_ALREADY_ACQUIRED);

static const define_subsystem_error(ACPI, AE_NO_HARDWARE_RESPONSE, "Hardware did not respond after an I/O operation");
const status_t __subsys_ACPI_Status_AE_NO_HARDWARE_RESPONSE = subsystem_error_reference(ACPI, AE_NO_HARDWARE_RESPONSE);

static const define_subsystem_error(ACPI, AE_NO_GLOBAL_LOCK, "There is no FACS Global Lock");
const status_t __subsys_ACPI_Status_AE_NO_GLOBAL_LOCK = subsystem_error_reference(ACPI, AE_NO_GLOBAL_LOCK);

static const define_subsystem_error(ACPI, AE_ABORT_METHOD, "A control method was aborted");
const status_t __subsys_ACPI_Status_AE_ABORT_METHOD = subsystem_error_reference(ACPI, AE_ABORT_METHOD);

static const define_subsystem_error(ACPI, AE_SAME_HANDLER, "Attempt was made to install the same handler that is already installed");
const status_t __subsys_ACPI_Status_AE_SAME_HANDLER = subsystem_error_reference(ACPI, AE_SAME_HANDLER);

static const define_subsystem_error(ACPI, AE_NO_HANDLER, "A handler for the operation is not installed");
const status_t __subsys_ACPI_Status_AE_NO_HANDLER = subsystem_error_reference(ACPI, AE_NO_HANDLER);

static const define_subsystem_error(ACPI, AE_OWNER_ID_LIMIT, "There are no more Owner IDs available for ACPI tables or control methods");
const status_t __subsys_ACPI_Status_AE_OWNER_ID_LIMIT = subsystem_error_reference(ACPI, AE_OWNER_ID_LIMIT);

static const define_subsystem_error(ACPI, AE_NOT_CONFIGURED, "The interface is not part of the current subsystem configuration");
const status_t __subsys_ACPI_Status_AE_NOT_CONFIGURED = subsystem_error_reference(ACPI, AE_NOT_CONFIGURED);

static const define_subsystem_error(ACPI, AE_ACCESS, "Permission denied for the requested operation");
const status_t __subsys_ACPI_Status_AE_ACCESS = subsystem_error_reference(ACPI, AE_ACCESS);

static const define_subsystem_error(ACPI, AE_IO_ERROR, "An I/O error occurred");
const status_t __subsys_ACPI_Status_AE_IO_ERROR = subsystem_error_reference(ACPI, AE_IO_ERROR);

static const define_subsystem_error(ACPI, AE_NUMERIC_OVERFLOW, "Overflow during string-to-integer conversion");
const status_t __subsys_ACPI_Status_AE_NUMERIC_OVERFLOW = subsystem_error_reference(ACPI, AE_NUMERIC_OVERFLOW);

static const define_subsystem_error(ACPI, AE_HEX_OVERFLOW, "Overflow during ASCII hex-to-binary conversion");
const status_t __subsys_ACPI_Status_AE_HEX_OVERFLOW = subsystem_error_reference(ACPI, AE_HEX_OVERFLOW);

static const define_subsystem_error(ACPI, AE_DECIMAL_OVERFLOW, "Overflow during ASCII decimal-to-binary conversion");
const status_t __subsys_ACPI_Status_AE_DECIMAL_OVERFLOW = subsystem_error_reference(ACPI, AE_DECIMAL_OVERFLOW);

static const define_subsystem_error(ACPI, AE_OCTAL_OVERFLOW, "Overflow during ASCII octal-to-binary conversion");
const status_t __subsys_ACPI_Status_AE_OCTAL_OVERFLOW = subsystem_error_reference(ACPI, AE_OCTAL_OVERFLOW);

static const define_subsystem_error(ACPI, AE_BAD_PARAMETER, "A parameter is out of range or invalid");
const status_t __subsys_ACPI_Status_AE_BAD_PARAMETER = subsystem_error_reference(ACPI, AE_BAD_PARAMETER);

static const define_subsystem_error(ACPI, AE_BAD_CHARACTER, "An invalid character was found in a name");
const status_t __subsys_ACPI_Status_AE_BAD_CHARACTER = subsystem_error_reference(ACPI, AE_BAD_CHARACTER);

static const define_subsystem_error(ACPI, AE_BAD_PATHNAME, "An invalid character was found in a pathname");
const status_t __subsys_ACPI_Status_AE_BAD_PATHNAME = subsystem_error_reference(ACPI, AE_BAD_PATHNAME);

static const define_subsystem_error(ACPI, AE_BAD_DATA, "A package or buffer contained incorrect data");
const status_t __subsys_ACPI_Status_AE_BAD_DATA = subsystem_error_reference(ACPI, AE_BAD_DATA);

static const define_subsystem_error(ACPI, AE_BAD_HEX_CONSTANT, "Invalid character in a Hex constant");
const status_t __subsys_ACPI_Status_AE_BAD_HEX_CONSTANT = subsystem_error_reference(ACPI, AE_BAD_HEX_CONSTANT);

static const define_subsystem_error(ACPI, AE_BAD_OCTAL_CONSTANT, "Invalid character in an Octal constant");
const status_t __subsys_ACPI_Status_AE_BAD_OCTAL_CONSTANT = subsystem_error_reference(ACPI, AE_BAD_OCTAL_CONSTANT);

static const define_subsystem_error(ACPI, AE_BAD_DECIMAL_CONSTANT, "Invalid character in a Decimal constant");
const status_t __subsys_ACPI_Status_AE_BAD_DECIMAL_CONSTANT = subsystem_error_reference(ACPI, AE_BAD_DECIMAL_CONSTANT);

static const define_subsystem_error(ACPI, AE_MISSING_ARGUMENTS, "Too few arguments were passed to a control method");
const status_t __subsys_ACPI_Status_AE_MISSING_ARGUMENTS = subsystem_error_reference(ACPI, AE_MISSING_ARGUMENTS);

static const define_subsystem_error(ACPI, AE_BAD_SIGNATURE, "The ACPI table has an invalid signature");
const status_t __subsys_ACPI_Status_AE_BAD_SIGNATURE = subsystem_error_reference(ACPI, AE_BAD_SIGNATURE);

static const define_subsystem_error(ACPI, AE_BAD_HEADER, "Invalid field in an ACPI table header");
const status_t __subsys_ACPI_Status_AE_BAD_HEADER = subsystem_error_reference(ACPI, AE_BAD_HEADER);

static const define_subsystem_error(ACPI, AE_BAD_CHECKSUM, "The ACPI table checksum is not correct");
const status_t __subsys_ACPI_Status_AE_BAD_CHECKSUM = subsystem_error_reference(ACPI, AE_BAD_CHECKSUM);

static const define_subsystem_error(ACPI, AE_BAD_VALUE, "An invalid value was found in a table");
const status_t __subsys_ACPI_Status_AE_BAD_VALUE = subsystem_error_reference(ACPI, AE_BAD_VALUE);

static const define_subsystem_error(ACPI, AE_AML_BAD_OPCODE, "Invalid AML opcode encountered");
const status_t __subsys_ACPI_Status_AE_AML_BAD_OPCODE = subsystem_error_reference(ACPI, AE_AML_BAD_OPCODE);

static const define_subsystem_error(ACPI, AE_AML_NO_OPERAND, "A required operand is missing");
const status_t __subsys_ACPI_Status_AE_AML_NO_OPERAND = subsystem_error_reference(ACPI, AE_AML_NO_OPERAND);

static const define_subsystem_error(ACPI, AE_AML_OPERAND_TYPE, "An operand of an incorrect type was encountered");
const status_t __subsys_ACPI_Status_AE_AML_OPERAND_TYPE = subsystem_error_reference(ACPI, AE_AML_OPERAND_TYPE);

static const define_subsystem_error(ACPI, AE_AML_OPERAND_VALUE, "The operand had an inappropriate or invalid value");
const status_t __subsys_ACPI_Status_AE_AML_OPERAND_VALUE = subsystem_error_reference(ACPI, AE_AML_OPERAND_VALUE);

static const define_subsystem_error(ACPI, AE_AML_UNINITIALIZED_LOCAL, "Method tried to use an uninitialized local variable");
const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_LOCAL = subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_LOCAL);

static const define_subsystem_error(ACPI, AE_AML_UNINITIALIZED_ARG, "Method tried to use an uninitialized argument");
const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_ARG = subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_ARG);

static const define_subsystem_error(ACPI, AE_AML_UNINITIALIZED_ELEMENT, "Method tried to use an empty package element");
const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_ELEMENT = subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_ELEMENT);

static const define_subsystem_error(ACPI, AE_AML_NUMERIC_OVERFLOW, "Overflow during BCD conversion or other");
const status_t __subsys_ACPI_Status_AE_AML_NUMERIC_OVERFLOW = subsystem_error_reference(ACPI, AE_AML_NUMERIC_OVERFLOW);

static const define_subsystem_error(ACPI, AE_AML_REGION_LIMIT, "Tried to access beyond the end of an Operation Region");
const status_t __subsys_ACPI_Status_AE_AML_REGION_LIMIT = subsystem_error_reference(ACPI, AE_AML_REGION_LIMIT);

static const define_subsystem_error(ACPI, AE_AML_BUFFER_LIMIT, "Tried to access beyond the end of a buffer");
const status_t __subsys_ACPI_Status_AE_AML_BUFFER_LIMIT = subsystem_error_reference(ACPI, AE_AML_BUFFER_LIMIT);

static const define_subsystem_error(ACPI, AE_AML_PACKAGE_LIMIT, "Tried to access beyond the end of a package");
const status_t __subsys_ACPI_Status_AE_AML_PACKAGE_LIMIT = subsystem_error_reference(ACPI, AE_AML_PACKAGE_LIMIT);

static const define_subsystem_error(ACPI, AE_AML_DIVIDE_BY_ZERO, "During execution of AML Divide operator");
const status_t __subsys_ACPI_Status_AE_AML_DIVIDE_BY_ZERO = subsystem_error_reference(ACPI, AE_AML_DIVIDE_BY_ZERO);

static const define_subsystem_error(ACPI, AE_AML_BAD_NAME, "An ACPI name contains invalid character(s)");
const status_t __subsys_ACPI_Status_AE_AML_BAD_NAME = subsystem_error_reference(ACPI, AE_AML_BAD_NAME);

static const define_subsystem_error(ACPI, AE_AML_NAME_NOT_FOUND, "Could not resolve a named reference");
const status_t __subsys_ACPI_Status_AE_AML_NAME_NOT_FOUND = subsystem_error_reference(ACPI, AE_AML_NAME_NOT_FOUND);

static const define_subsystem_error(ACPI, AE_AML_INTERNAL, "An internal error within the interpreter");
const status_t __subsys_ACPI_Status_AE_AML_INTERNAL = subsystem_error_reference(ACPI, AE_AML_INTERNAL);

static const define_subsystem_error(ACPI, AE_AML_INVALID_SPACE_ID, "An Operation Region SpaceID is invalid");
const status_t __subsys_ACPI_Status_AE_AML_INVALID_SPACE_ID = subsystem_error_reference(ACPI, AE_AML_INVALID_SPACE_ID);

static const define_subsystem_error(ACPI, AE_AML_STRING_LIMIT, "String is longer than 200 characters");
const status_t __subsys_ACPI_Status_AE_AML_STRING_LIMIT = subsystem_error_reference(ACPI, AE_AML_STRING_LIMIT);

static const define_subsystem_error(ACPI, AE_AML_NO_RETURN_VALUE, "A method did not return a required value");
const status_t __subsys_ACPI_Status_AE_AML_NO_RETURN_VALUE = subsystem_error_reference(ACPI, AE_AML_NO_RETURN_VALUE);

static const define_subsystem_error(ACPI, AE_AML_METHOD_LIMIT, "A control method reached the maximum reentrancy limit of 255");
const status_t __subsys_ACPI_Status_AE_AML_METHOD_LIMIT = subsystem_error_reference(ACPI, AE_AML_METHOD_LIMIT);

static const define_subsystem_error(ACPI, AE_AML_NOT_OWNER, "A thread tried to release a mutex that it does not own");
const status_t __subsys_ACPI_Status_AE_AML_NOT_OWNER = subsystem_error_reference(ACPI, AE_AML_NOT_OWNER);

static const define_subsystem_error(ACPI, AE_AML_MUTEX_ORDER, "Mutex SyncLevel release mismatch");
const status_t __subsys_ACPI_Status_AE_AML_MUTEX_ORDER = subsystem_error_reference(ACPI, AE_AML_MUTEX_ORDER);

static const define_subsystem_error(ACPI, AE_AML_MUTEX_NOT_ACQUIRED, "Attempt to release a mutex that was not previously acquired");
const status_t __subsys_ACPI_Status_AE_AML_MUTEX_NOT_ACQUIRED = subsystem_error_reference(ACPI, AE_AML_MUTEX_NOT_ACQUIRED);

static const define_subsystem_error(ACPI, AE_AML_INVALID_RESOURCE_TYPE, "Invalid resource type in resource list");
const status_t __subsys_ACPI_Status_AE_AML_INVALID_RESOURCE_TYPE = subsystem_error_reference(ACPI, AE_AML_INVALID_RESOURCE_TYPE);

static const define_subsystem_error(ACPI, AE_AML_INVALID_INDEX, "Invalid Argx or Localx (x too large)");
const status_t __subsys_ACPI_Status_AE_AML_INVALID_INDEX = subsystem_error_reference(ACPI, AE_AML_INVALID_INDEX);

static const define_subsystem_error(ACPI, AE_AML_REGISTER_LIMIT, "Bank value or Index value beyond range of register");
const status_t __subsys_ACPI_Status_AE_AML_REGISTER_LIMIT = subsystem_error_reference(ACPI, AE_AML_REGISTER_LIMIT);

static const define_subsystem_error(ACPI, AE_AML_NO_WHILE, "Break or Continue without a While");
const status_t __subsys_ACPI_Status_AE_AML_NO_WHILE = subsystem_error_reference(ACPI, AE_AML_NO_WHILE);

static const define_subsystem_error(ACPI, AE_AML_ALIGNMENT, "Non-aligned memory transfer on platform that does not support this");
const status_t __subsys_ACPI_Status_AE_AML_ALIGNMENT = subsystem_error_reference(ACPI, AE_AML_ALIGNMENT);

static const define_subsystem_error(ACPI, AE_AML_NO_RESOURCE_END_TAG, "No End Tag in a resource list");
const status_t __subsys_ACPI_Status_AE_AML_NO_RESOURCE_END_TAG = subsystem_error_reference(ACPI, AE_AML_NO_RESOURCE_END_TAG);

static const define_subsystem_error(ACPI, AE_AML_BAD_RESOURCE_VALUE, "Invalid value of a resource element");
const status_t __subsys_ACPI_Status_AE_AML_BAD_RESOURCE_VALUE = subsystem_error_reference(ACPI, AE_AML_BAD_RESOURCE_VALUE);

static const define_subsystem_error(ACPI, AE_AML_CIRCULAR_REFERENCE, "Two references refer to each other");
const status_t __subsys_ACPI_Status_AE_AML_CIRCULAR_REFERENCE = subsystem_error_reference(ACPI, AE_AML_CIRCULAR_REFERENCE);

static const define_subsystem_error(ACPI, AE_AML_BAD_RESOURCE_LENGTH, "The length of a Resource Descriptor in the AML is incorrect");
const status_t __subsys_ACPI_Status_AE_AML_BAD_RESOURCE_LENGTH = subsystem_error_reference(ACPI, AE_AML_BAD_RESOURCE_LENGTH);

static const define_subsystem_error(ACPI, AE_AML_ILLEGAL_ADDRESS, "A memory, I/O, or PCI configuration address is invalid");
const status_t __subsys_ACPI_Status_AE_AML_ILLEGAL_ADDRESS = subsystem_error_reference(ACPI, AE_AML_ILLEGAL_ADDRESS);

static const define_subsystem_error(ACPI, AE_AML_LOOP_TIMEOUT, "An AML While loop exceeded the maximum execution time");
const status_t __subsys_ACPI_Status_AE_AML_LOOP_TIMEOUT = subsystem_error_reference(ACPI, AE_AML_LOOP_TIMEOUT);

static const define_subsystem_error(ACPI, AE_AML_UNINITIALIZED_NODE, "A namespace node is uninitialized or unresolved");
const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_NODE = subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_NODE);

static const define_subsystem_error(ACPI, AE_AML_TARGET_TYPE, "A target operand of an incorrect type was encountered");
const status_t __subsys_ACPI_Status_AE_AML_TARGET_TYPE = subsystem_error_reference(ACPI, AE_AML_TARGET_TYPE);

static const define_subsystem_error(ACPI, AE_AML_PROTOCOL, "Violation of a fixed ACPI protocol");
const status_t __subsys_ACPI_Status_AE_AML_PROTOCOL = subsystem_error_reference(ACPI, AE_AML_PROTOCOL);

static const define_subsystem_error(ACPI, AE_CTRL_RETURN_VALUE, "A Method returned a value");
const status_t __subsys_ACPI_Status_AE_CTRL_RETURN_VALUE = subsystem_error_reference(ACPI, AE_CTRL_RETURN_VALUE);

static const define_subsystem_error(ACPI, AE_CTRL_PENDING, "Method is calling another method");
const status_t __subsys_ACPI_Status_AE_CTRL_PENDING = subsystem_error_reference(ACPI, AE_CTRL_PENDING);

static const define_subsystem_error(ACPI, AE_CTRL_TERMINATE, "Terminate the executing method");
const status_t __subsys_ACPI_Status_AE_CTRL_TERMINATE = subsystem_error_reference(ACPI, AE_CTRL_TERMINATE);

static const define_subsystem_error(ACPI, AE_CTRL_TRUE, "An If or While predicate result");
const status_t __subsys_ACPI_Status_AE_CTRL_TRUE = subsystem_error_reference(ACPI, AE_CTRL_TRUE);

static const define_subsystem_error(ACPI, AE_CTRL_FALSE, "An If or While predicate result");
const status_t __subsys_ACPI_Status_AE_CTRL_FALSE = subsystem_error_reference(ACPI, AE_CTRL_FALSE);

static const define_subsystem_error(ACPI, AE_CTRL_DEPTH, "Maximum search depth has been reached");
const status_t __subsys_ACPI_Status_AE_CTRL_DEPTH = subsystem_error_reference(ACPI, AE_CTRL_DEPTH);

static const define_subsystem_error(ACPI, AE_CTRL_END, "An If or While predicate is false");
const status_t __subsys_ACPI_Status_AE_CTRL_END = subsystem_error_reference(ACPI, AE_CTRL_END);

static const define_subsystem_error(ACPI, AE_CTRL_TRANSFER, "Transfer control to called method");
const status_t __subsys_ACPI_Status_AE_CTRL_TRANSFER = subsystem_error_reference(ACPI, AE_CTRL_TRANSFER);

static const define_subsystem_error(ACPI, AE_CTRL_BREAK, "A Break has been executed");
const status_t __subsys_ACPI_Status_AE_CTRL_BREAK = subsystem_error_reference(ACPI, AE_CTRL_BREAK);

static const define_subsystem_error(ACPI, AE_CTRL_CONTINUE, "A Continue has been executed");
const status_t __subsys_ACPI_Status_AE_CTRL_CONTINUE = subsystem_error_reference(ACPI, AE_CTRL_CONTINUE);

static const define_subsystem_error(ACPI, AE_CTRL_PARSE_CONTINUE, "Used to skip over bad opcodes");
const status_t __subsys_ACPI_Status_AE_CTRL_PARSE_CONTINUE = subsystem_error_reference(ACPI, AE_CTRL_PARSE_CONTINUE);

/*
 * Conversion table from ACPI error status to Sybsilonii subsystem error status.
 */
const status_t __subsys_ACPI_Status_Map[] = {

	[AE_OK]									= SUCCESS,
	[AE_ERROR]								= subsystem_error_reference(ACPI, AE_ERROR),
	[AE_NO_ACPI_TABLES]					= subsystem_error_reference(ACPI, AE_NO_ACPI_TABLES),
	[AE_NO_NAMESPACE]						= subsystem_error_reference(ACPI, AE_NO_NAMESPACE),
	[AE_NO_MEMORY]							= subsystem_error_reference(ACPI, AE_NO_MEMORY),
	[AE_NOT_FOUND]							= subsystem_error_reference(ACPI, AE_NOT_FOUND),
	[AE_NOT_EXIST]							= subsystem_error_reference(ACPI, AE_NOT_EXIST),
	[AE_ALREADY_EXISTS]					= subsystem_error_reference(ACPI, AE_ALREADY_EXISTS),
	[AE_TYPE]								= subsystem_error_reference(ACPI, AE_TYPE),
	[AE_NULL_OBJECT]						= subsystem_error_reference(ACPI, AE_NULL_OBJECT),
	[AE_NULL_ENTRY]						= subsystem_error_reference(ACPI, AE_NULL_ENTRY),
	[AE_BUFFER_OVERFLOW]					= subsystem_error_reference(ACPI, AE_BUFFER_OVERFLOW),
	[AE_STACK_OVERFLOW]					= subsystem_error_reference(ACPI, AE_STACK_OVERFLOW),
	[AE_STACK_UNDERFLOW]					= subsystem_error_reference(ACPI, AE_STACK_UNDERFLOW),
	[AE_NOT_IMPLEMENTED]					= subsystem_error_reference(ACPI, AE_NOT_IMPLEMENTED),
	[AE_SUPPORT]							= subsystem_error_reference(ACPI, AE_SUPPORT),
	[AE_LIMIT]								= subsystem_error_reference(ACPI, AE_LIMIT),
	[AE_TIME]								= subsystem_error_reference(ACPI, AE_TIME),
	[AE_ACQUIRE_DEADLOCK]				= subsystem_error_reference(ACPI, AE_ACQUIRE_DEADLOCK),
	[AE_RELEASE_DEADLOCK]				= subsystem_error_reference(ACPI, AE_RELEASE_DEADLOCK),
	[AE_NOT_ACQUIRED]						= subsystem_error_reference(ACPI, AE_NOT_ACQUIRED),
	[AE_ALREADY_ACQUIRED]				= subsystem_error_reference(ACPI, AE_ALREADY_ACQUIRED),
	[AE_NO_HARDWARE_RESPONSE]			= subsystem_error_reference(ACPI, AE_NO_HARDWARE_RESPONSE),
	[AE_NO_GLOBAL_LOCK]					= subsystem_error_reference(ACPI, AE_NO_GLOBAL_LOCK),
	[AE_ABORT_METHOD]						= subsystem_error_reference(ACPI, AE_ABORT_METHOD),
	[AE_SAME_HANDLER]						= subsystem_error_reference(ACPI, AE_SAME_HANDLER),
	[AE_NO_HANDLER]						= subsystem_error_reference(ACPI, AE_NO_HANDLER),
	[AE_OWNER_ID_LIMIT]					= subsystem_error_reference(ACPI, AE_OWNER_ID_LIMIT),
	[AE_NOT_CONFIGURED]					= subsystem_error_reference(ACPI, AE_NOT_CONFIGURED),
	[AE_ACCESS]								= subsystem_error_reference(ACPI, AE_ACCESS),
	[AE_IO_ERROR]							= subsystem_error_reference(ACPI, AE_IO_ERROR),
	[AE_NUMERIC_OVERFLOW]				= subsystem_error_reference(ACPI, AE_NUMERIC_OVERFLOW),
	[AE_HEX_OVERFLOW]						= subsystem_error_reference(ACPI, AE_HEX_OVERFLOW),
	[AE_DECIMAL_OVERFLOW]				= subsystem_error_reference(ACPI, AE_DECIMAL_OVERFLOW),
	[AE_OCTAL_OVERFLOW]					= subsystem_error_reference(ACPI, AE_OCTAL_OVERFLOW),
	[AE_BAD_PARAMETER]					= subsystem_error_reference(ACPI, AE_BAD_PARAMETER),
	[AE_BAD_CHARACTER]					= subsystem_error_reference(ACPI, AE_BAD_CHARACTER),
	[AE_BAD_PATHNAME]						= subsystem_error_reference(ACPI, AE_BAD_PATHNAME),
	[AE_BAD_DATA]							= subsystem_error_reference(ACPI, AE_BAD_DATA),
	[AE_BAD_HEX_CONSTANT]				= subsystem_error_reference(ACPI, AE_BAD_HEX_CONSTANT),
	[AE_BAD_OCTAL_CONSTANT]				= subsystem_error_reference(ACPI, AE_BAD_OCTAL_CONSTANT),
	[AE_BAD_DECIMAL_CONSTANT]			= subsystem_error_reference(ACPI, AE_BAD_DECIMAL_CONSTANT),
	[AE_MISSING_ARGUMENTS]				= subsystem_error_reference(ACPI, AE_MISSING_ARGUMENTS),
	[AE_BAD_SIGNATURE]					= subsystem_error_reference(ACPI, AE_BAD_SIGNATURE),
	[AE_BAD_HEADER]						= subsystem_error_reference(ACPI, AE_BAD_HEADER),
	[AE_BAD_CHECKSUM]						= subsystem_error_reference(ACPI, AE_BAD_CHECKSUM),
	[AE_BAD_VALUE]							= subsystem_error_reference(ACPI, AE_BAD_VALUE),
	[AE_AML_BAD_OPCODE]					= subsystem_error_reference(ACPI, AE_AML_BAD_OPCODE),
	[AE_AML_NO_OPERAND]					= subsystem_error_reference(ACPI, AE_AML_NO_OPERAND),
	[AE_AML_OPERAND_TYPE]				= subsystem_error_reference(ACPI, AE_AML_OPERAND_TYPE),
	[AE_AML_OPERAND_VALUE]				= subsystem_error_reference(ACPI, AE_AML_OPERAND_VALUE),
	[AE_AML_UNINITIALIZED_LOCAL]		= subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_LOCAL),
	[AE_AML_UNINITIALIZED_ARG]			= subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_ARG),
	[AE_AML_UNINITIALIZED_ELEMENT]	= subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_ELEMENT),
	[AE_AML_NUMERIC_OVERFLOW]			= subsystem_error_reference(ACPI, AE_AML_NUMERIC_OVERFLOW),
	[AE_AML_REGION_LIMIT]				= subsystem_error_reference(ACPI, AE_AML_REGION_LIMIT),
	[AE_AML_BUFFER_LIMIT]				= subsystem_error_reference(ACPI, AE_AML_BUFFER_LIMIT),
	[AE_AML_PACKAGE_LIMIT]				= subsystem_error_reference(ACPI, AE_AML_PACKAGE_LIMIT),
	[AE_AML_DIVIDE_BY_ZERO]				= subsystem_error_reference(ACPI, AE_AML_DIVIDE_BY_ZERO),
	[AE_AML_BAD_NAME]						= subsystem_error_reference(ACPI, AE_AML_BAD_NAME),
	[AE_AML_NAME_NOT_FOUND]				= subsystem_error_reference(ACPI, AE_AML_NAME_NOT_FOUND),
	[AE_AML_INTERNAL]						= subsystem_error_reference(ACPI, AE_AML_INTERNAL),
	[AE_AML_INVALID_SPACE_ID]			= subsystem_error_reference(ACPI, AE_AML_INVALID_SPACE_ID),
	[AE_AML_STRING_LIMIT]				= subsystem_error_reference(ACPI, AE_AML_STRING_LIMIT),
	[AE_AML_NO_RETURN_VALUE]			= subsystem_error_reference(ACPI, AE_AML_NO_RETURN_VALUE),
	[AE_AML_METHOD_LIMIT]				= subsystem_error_reference(ACPI, AE_AML_METHOD_LIMIT),
	[AE_AML_NOT_OWNER]					= subsystem_error_reference(ACPI, AE_AML_NOT_OWNER),
	[AE_AML_MUTEX_ORDER]					= subsystem_error_reference(ACPI, AE_AML_MUTEX_ORDER),
	[AE_AML_MUTEX_NOT_ACQUIRED]		= subsystem_error_reference(ACPI, AE_AML_MUTEX_NOT_ACQUIRED),
	[AE_AML_INVALID_RESOURCE_TYPE]	= subsystem_error_reference(ACPI, AE_AML_INVALID_RESOURCE_TYPE),
	[AE_AML_INVALID_INDEX]				= subsystem_error_reference(ACPI, AE_AML_INVALID_INDEX),
	[AE_AML_REGISTER_LIMIT]				= subsystem_error_reference(ACPI, AE_AML_REGISTER_LIMIT),
	[AE_AML_NO_WHILE]						= subsystem_error_reference(ACPI, AE_AML_NO_WHILE),
	[AE_AML_ALIGNMENT]					= subsystem_error_reference(ACPI, AE_AML_ALIGNMENT),
	[AE_AML_NO_RESOURCE_END_TAG]		= subsystem_error_reference(ACPI, AE_AML_NO_RESOURCE_END_TAG),
	[AE_AML_BAD_RESOURCE_VALUE]		= subsystem_error_reference(ACPI, AE_AML_BAD_RESOURCE_VALUE),
	[AE_AML_CIRCULAR_REFERENCE]		= subsystem_error_reference(ACPI, AE_AML_CIRCULAR_REFERENCE),
	[AE_AML_BAD_RESOURCE_LENGTH]		= subsystem_error_reference(ACPI, AE_AML_BAD_RESOURCE_LENGTH),
	[AE_AML_ILLEGAL_ADDRESS]			= subsystem_error_reference(ACPI, AE_AML_ILLEGAL_ADDRESS),
	[AE_AML_LOOP_TIMEOUT]				= subsystem_error_reference(ACPI, AE_AML_LOOP_TIMEOUT),
	[AE_AML_UNINITIALIZED_NODE]		= subsystem_error_reference(ACPI, AE_AML_UNINITIALIZED_NODE),
	[AE_AML_TARGET_TYPE]					= subsystem_error_reference(ACPI, AE_AML_TARGET_TYPE),
	[AE_AML_PROTOCOL]						= subsystem_error_reference(ACPI, AE_AML_PROTOCOL),
	[AE_CTRL_RETURN_VALUE]				= subsystem_error_reference(ACPI, AE_CTRL_RETURN_VALUE),
	[AE_CTRL_PENDING]						= subsystem_error_reference(ACPI, AE_CTRL_PENDING),
	[AE_CTRL_TERMINATE]					= subsystem_error_reference(ACPI, AE_CTRL_TERMINATE),
	[AE_CTRL_TRUE]							= subsystem_error_reference(ACPI, AE_CTRL_TRUE),
	[AE_CTRL_FALSE]						= subsystem_error_reference(ACPI, AE_CTRL_FALSE),
	[AE_CTRL_DEPTH]						= subsystem_error_reference(ACPI, AE_CTRL_DEPTH),
	[AE_CTRL_END]							= subsystem_error_reference(ACPI, AE_CTRL_END),
	[AE_CTRL_TRANSFER]					= subsystem_error_reference(ACPI, AE_CTRL_TRANSFER),
	[AE_CTRL_BREAK]						= subsystem_error_reference(ACPI, AE_CTRL_BREAK),
	[AE_CTRL_CONTINUE]					= subsystem_error_reference(ACPI, AE_CTRL_CONTINUE),
	[AE_CTRL_PARSE_CONTINUE]			= subsystem_error_reference(ACPI, AE_CTRL_PARSE_CONTINUE),

};	/* __subsys_ACPI_Status_Conversion_Table */

const unsigned int __subsys_ACPI_Status_Map_length = array_capacity(__subsys_ACPI_Status_Map);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
