
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/status.c                                                                 **
 **  Description: System-wide global predefined error status objects.                             **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <error-handling/error.h>
#include <system/system_global_errors.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* General Fault */
static const define_system_error(Status_Code_ERROR_General_Fault, "General fault");
const status_t __sys_Status_ERROR_General_Fault = system_error_reference(Status_Code_ERROR_General_Fault);

/* Out of Memory */
static const define_system_error(Status_Code_ERROR_Out_Of_Memory, "Out of memory");
const status_t __sys_Status_ERROR_Out_Of_Memory = system_error_reference(Status_Code_ERROR_Out_Of_Memory);

/* Overflow */
static const define_system_error(Status_Code_ERROR_Overflow, "Arithmetic result overflow");
const status_t __sys_Status_ERROR_Overflow = system_error_reference(Status_Code_ERROR_Overflow);

/* Timeout */
static const define_system_error(Status_Code_ERROR_Timeout, "Timeout");
const status_t __sys_Status_ERROR_Timeout = system_error_reference(Status_Code_ERROR_Timeout);

/* Out of Memory */
static const define_system_error(Status_Code_ERROR_Entry_Not_Found, "Entry not found");
const status_t __sys_Status_ERROR_Entry_Not_Found = system_error_reference(Status_Code_ERROR_Entry_Not_Found);

/* Out of range */
static const define_system_error(Status_Code_ERROR_Out_Of_Range, "Out of Range");
const status_t __sys_Status_ERROR_Out_Of_Range = system_error_reference(Status_Code_ERROR_Out_Of_Range);

/* Out of bounds */
static const define_system_error(Status_Code_ERROR_Out_Of_Bounds, "Out of Bounds");
const status_t __sys_Status_ERROR_Out_Of_Bounds = system_error_reference(Status_Code_ERROR_Out_Of_Bounds);

/* Operation not permitted due to inproper permissions */
static const define_system_error(Status_Code_ERROR_Permission_Denied, "Permission denied");
const status_t __sys_Status_ERROR_Permission_Denied = system_error_reference(Status_Code_ERROR_Permission_Denied);

/* Access Denied */
static const define_system_error(Status_Code_ERROR_Access_Denied, "Access denied");
const status_t __sys_Status_ERROR_Access_Denied = system_error_reference(Status_Code_ERROR_Access_Denied);

/* Invalid Object */
static const define_system_error(Status_Code_ERROR_Invalid_Object, "Invalid object");
const status_t __sys_Status_ERROR_Invalid_Object = system_error_reference(Status_Code_ERROR_Invalid_Object);

/* Invalid Argument */
static const define_system_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument");
const status_t __sys_Status_ERROR_Invalid_Argument = system_error_reference(Status_Code_ERROR_Invalid_Argument);

/* Object already exists */
static const define_system_error(Status_Code_ERROR_Object_Exist, "Object already exists");
const status_t __sys_Status_ERROR_Object_Exist = system_error_reference(Status_Code_ERROR_Object_Exist);

/* Resource Contention */
static const define_system_error(Status_Code_ERROR_Resource_Contention, "Resource contention");
const status_t __sys_Status_ERROR_Resource_Contention = system_error_reference(Status_Code_ERROR_Resource_Contention);

/* Generic invalid system call */
static const define_system_error(Status_Code_ERROR_System_Call, "General system call error");
const status_t __sys_Status_ERROR_System_Call = system_error_reference(Status_Code_ERROR_System_Call);

/* Invalid or unrecognized system call */
static const define_system_error(Status_Code_ERROR_Invalid_Syscall_Function, "Invalid or unsupported system call function");
const status_t __sys_Status_ERROR_Invalid_Syscall_Function = system_error_reference(Status_Code_ERROR_Invalid_Syscall_Function);

/* Invalid system call's parameters */
static const define_system_error(Status_Code_ERROR_Invalid_Syscall_Parameters, "Invalid parameters passed to the system call");
const status_t __sys_Status_ERROR_Invalid_Syscall_Parameters = system_error_reference(Status_Code_ERROR_Invalid_Syscall_Parameters);

/* EINTR (Interrupted system call) */
static const define_system_error(Status_Code_ERROR_Interrupted_Syscall, "System call was interrupted");
const status_t __sys_Status_ERROR_Interrupted_Syscall = system_error_reference(Status_Code_ERROR_Interrupted_Syscall);

/* Input/output error */
static const define_system_error(Status_Code_ERROR_EIO, "I/O error");
const status_t __sys_Status_ERROR_IO = system_error_reference(Status_Code_ERROR_EIO);

/* Device not configured */
static const define_system_error(Status_Code_ERROR_Device_Not_Configured, "Device is not configured");
const status_t __sys_Status_ERROR_Device_Not_Configured = system_error_reference(Status_Code_ERROR_Device_Not_Configured);

/* (EBUSY) Device busy */
static const define_system_error(Status_Code_ERROR_Device_Busy, "Device is currently busy");
const status_t __sys_Status_ERROR_Device_Busy = system_error_reference(Status_Code_ERROR_Device_Busy);

/* Feature not supported */
static const define_system_error(Status_Code_ERROR_Feature_Not_Supported, "Feature is not supported");
const status_t __sys_Status_ERROR_Feature_Not_Supported = system_error_reference(Status_Code_ERROR_Feature_Not_Supported);

/* Operation not supported by device */
static const define_system_error(Status_Code_ERROR_Operation_Not_Supported, "Operation is not supported");
const status_t __sys_Status_ERROR_Operation_Not_Supported = system_error_reference(Status_Code_ERROR_Operation_Not_Supported);

/* File too large */
static const define_system_error(Status_Code_ERROR_File_Too_Big, "File is too big");
const status_t __sys_Status_ERROR_File_Too_Big = system_error_reference(Status_Code_ERROR_File_Too_Big);

/* No space left on device */
static const define_system_error(Status_Code_ERROR_No_Storage_Space, "No storage space available");
const status_t __sys_Status_ERROR_No_Storage_Space = system_error_reference(Status_Code_ERROR_No_Storage_Space);

/* Unaligned access */
static const define_system_error(Status_Code_ERROR_Unaligned_Address, "Access to unaligned memory address");
const status_t __sys_Status_ERROR_Unaligned_Address = system_error_reference(Status_Code_ERROR_Unaligned_Address);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
