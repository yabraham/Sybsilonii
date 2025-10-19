
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system_global_errors.h                                                          **
 **  Description: Header file for including all Sybsilonii system-wide error objects.             **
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

#if !defined ( __SYBSILONII_SYSTEM_GLOBAL_ERRORS_H__ )
#define __SYBSILONII_SYSTEM_GLOBAL_ERRORS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <system/configuration.h>
#include <system/error_codes.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern const status_t __sys_Status_ERROR_General_Fault;
extern const status_t __sys_Status_ERROR_Out_Of_Memory;
extern const status_t __sys_Status_ERROR_Overflow;
extern const status_t __sys_Status_ERROR_Timeout;
extern const status_t __sys_Status_ERROR_Entry_Not_Found;
extern const status_t __sys_Status_ERROR_Out_Of_Range;
extern const status_t __sys_Status_ERROR_Out_Of_Bounds;
extern const status_t __sys_Status_ERROR_Permission_Denied;
extern const status_t __sys_Status_ERROR_Access_Denied;
extern const status_t __sys_Status_ERROR_Resource_Contention;
extern const status_t __sys_Status_ERROR_System_Call;
extern const status_t __sys_Status_ERROR_Invalid_Syscall_Function;
extern const status_t __sys_Status_ERROR_Invalid_Syscall_Parameters;
extern const status_t __sys_Status_ERROR_Invalid_Object;
extern const status_t __sys_Status_ERROR_Invalid_Argument;
extern const status_t __sys_Status_ERROR_IO;
extern const status_t __sys_Status_ERROR_Object_Exist;
extern const status_t __sys_Status_ERROR_Device_Busy;
extern const status_t __sys_Status_ERROR_Device_Not_Configured;
extern const status_t __sys_Status_ERROR_Feature_Not_Supported;
extern const status_t __sys_Status_ERROR_Operation_Not_Supported;
extern const status_t __sys_Status_ERROR_No_Storage_Space;
extern const status_t __sys_Status_ERROR_Unaligned_Address;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_GLOBAL_ERRORS_H__ */
