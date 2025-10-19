
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/acpi_status.h                                                   **
 **  Description: Status objects for ACPI subsystem status.                                       **
 ** _____________________________________________________________________________________________ **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_SUBSYSTEM_ACPI_STATUS_H__ )
#define __SYBSILONII_SUBSYSTEM_ACPI_STATUS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <error-handling/error.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* Mapping between ACPI status to Sybsilonii subsystem error status. */
extern const status_t __subsys_ACPI_Status_Map[];
extern const unsigned int __subsys_ACPI_Status_Map_length;

/* Subsystem status objects associated with their respective ACPI error status. */
extern const status_t __subsys_ACPI_Status_NotSupported;
extern const status_t __subsys_ACPI_Status_Table_Mismatch_Signature;
extern const status_t __subsys_ACPI_Status_AE_ERROR;
extern const status_t __subsys_ACPI_Status_AE_NO_ACPI_TABLES;
extern const status_t __subsys_ACPI_Status_AE_NO_NAMESPACE;
extern const status_t __subsys_ACPI_Status_AE_NO_MEMORY;
extern const status_t __subsys_ACPI_Status_AE_NOT_FOUND;
extern const status_t __subsys_ACPI_Status_AE_NOT_EXIST;
extern const status_t __subsys_ACPI_Status_AE_ALREADY_EXISTS;
extern const status_t __subsys_ACPI_Status_AE_TYPE;
extern const status_t __subsys_ACPI_Status_AE_NULL_OBJECT;
extern const status_t __subsys_ACPI_Status_AE_NULL_ENTRY;
extern const status_t __subsys_ACPI_Status_AE_BUFFER_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_STACK_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_STACK_UNDERFLOW;
extern const status_t __subsys_ACPI_Status_AE_NOT_IMPLEMENTED;
extern const status_t __subsys_ACPI_Status_AE_SUPPORT;
extern const status_t __subsys_ACPI_Status_AE_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_TIME;
extern const status_t __subsys_ACPI_Status_AE_ACQUIRE_DEADLOCK;
extern const status_t __subsys_ACPI_Status_AE_RELEASE_DEADLOCK;
extern const status_t __subsys_ACPI_Status_AE_NOT_ACQUIRED;
extern const status_t __subsys_ACPI_Status_AE_ALREADY_ACQUIRED;
extern const status_t __subsys_ACPI_Status_AE_NO_HARDWARE_RESPONSE;
extern const status_t __subsys_ACPI_Status_AE_NO_GLOBAL_LOCK;
extern const status_t __subsys_ACPI_Status_AE_ABORT_METHOD;
extern const status_t __subsys_ACPI_Status_AE_SAME_HANDLER;
extern const status_t __subsys_ACPI_Status_AE_NO_HANDLER;
extern const status_t __subsys_ACPI_Status_AE_OWNER_ID_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_NOT_CONFIGURED;
extern const status_t __subsys_ACPI_Status_AE_ACCESS;
extern const status_t __subsys_ACPI_Status_AE_IO_ERROR;
extern const status_t __subsys_ACPI_Status_AE_NUMERIC_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_HEX_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_DECIMAL_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_OCTAL_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_BAD_PARAMETER;
extern const status_t __subsys_ACPI_Status_AE_BAD_CHARACTER;
extern const status_t __subsys_ACPI_Status_AE_BAD_PATHNAME;
extern const status_t __subsys_ACPI_Status_AE_BAD_DATA;
extern const status_t __subsys_ACPI_Status_AE_BAD_HEX_CONSTANT;
extern const status_t __subsys_ACPI_Status_AE_BAD_OCTAL_CONSTANT;
extern const status_t __subsys_ACPI_Status_AE_BAD_DECIMAL_CONSTANT;
extern const status_t __subsys_ACPI_Status_AE_MISSING_ARGUMENTS;
extern const status_t __subsys_ACPI_Status_AE_BAD_SIGNATURE;
extern const status_t __subsys_ACPI_Status_AE_BAD_HEADER;
extern const status_t __subsys_ACPI_Status_AE_BAD_CHECKSUM;
extern const status_t __subsys_ACPI_Status_AE_BAD_VALUE;
extern const status_t __subsys_ACPI_Status_AE_AML_BAD_OPCODE;
extern const status_t __subsys_ACPI_Status_AE_AML_NO_OPERAND;
extern const status_t __subsys_ACPI_Status_AE_AML_OPERAND_TYPE;
extern const status_t __subsys_ACPI_Status_AE_AML_OPERAND_VALUE;
extern const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_LOCAL;
extern const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_ARG;
extern const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_ELEMENT;
extern const status_t __subsys_ACPI_Status_AE_AML_NUMERIC_OVERFLOW;
extern const status_t __subsys_ACPI_Status_AE_AML_REGION_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_AML_BUFFER_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_AML_PACKAGE_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_AML_DIVIDE_BY_ZERO;
extern const status_t __subsys_ACPI_Status_AE_AML_BAD_NAME;
extern const status_t __subsys_ACPI_Status_AE_AML_NAME_NOT_FOUND;
extern const status_t __subsys_ACPI_Status_AE_AML_INTERNAL;
extern const status_t __subsys_ACPI_Status_AE_AML_INVALID_SPACE_ID;
extern const status_t __subsys_ACPI_Status_AE_AML_STRING_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_AML_NO_RETURN_VALUE;
extern const status_t __subsys_ACPI_Status_AE_AML_METHOD_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_AML_NOT_OWNER;
extern const status_t __subsys_ACPI_Status_AE_AML_MUTEX_ORDER;
extern const status_t __subsys_ACPI_Status_AE_AML_MUTEX_NOT_ACQUIRED;
extern const status_t __subsys_ACPI_Status_AE_AML_INVALID_RESOURCE_TYPE;
extern const status_t __subsys_ACPI_Status_AE_AML_INVALID_INDEX;
extern const status_t __subsys_ACPI_Status_AE_AML_REGISTER_LIMIT;
extern const status_t __subsys_ACPI_Status_AE_AML_NO_WHILE;
extern const status_t __subsys_ACPI_Status_AE_AML_ALIGNMENT;
extern const status_t __subsys_ACPI_Status_AE_AML_NO_RESOURCE_END_TAG;
extern const status_t __subsys_ACPI_Status_AE_AML_BAD_RESOURCE_VALUE;
extern const status_t __subsys_ACPI_Status_AE_AML_CIRCULAR_REFERENCE;
extern const status_t __subsys_ACPI_Status_AE_AML_BAD_RESOURCE_LENGTH;
extern const status_t __subsys_ACPI_Status_AE_AML_ILLEGAL_ADDRESS;
extern const status_t __subsys_ACPI_Status_AE_AML_LOOP_TIMEOUT;
extern const status_t __subsys_ACPI_Status_AE_AML_UNINITIALIZED_NODE;
extern const status_t __subsys_ACPI_Status_AE_AML_TARGET_TYPE;
extern const status_t __subsys_ACPI_Status_AE_AML_PROTOCOL;
extern const status_t __subsys_ACPI_Status_AE_CTRL_RETURN_VALUE;
extern const status_t __subsys_ACPI_Status_AE_CTRL_PENDING;
extern const status_t __subsys_ACPI_Status_AE_CTRL_TERMINATE;
extern const status_t __subsys_ACPI_Status_AE_CTRL_TRUE;
extern const status_t __subsys_ACPI_Status_AE_CTRL_FALSE;
extern const status_t __subsys_ACPI_Status_AE_CTRL_DEPTH;
extern const status_t __subsys_ACPI_Status_AE_CTRL_END;
extern const status_t __subsys_ACPI_Status_AE_CTRL_TRANSFER;
extern const status_t __subsys_ACPI_Status_AE_CTRL_BREAK;
extern const status_t __subsys_ACPI_Status_AE_CTRL_CONTINUE;
extern const status_t __subsys_ACPI_Status_AE_CTRL_PARSE_CONTINUE;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEM_ACPI_STATUS_H__ */
