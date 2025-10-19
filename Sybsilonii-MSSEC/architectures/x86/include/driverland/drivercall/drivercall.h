
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    drivercall.h                                                                    **
 **  Description: Macros for system call mechanism for kernel drivers.                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
 **  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           **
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

/* ____________________________________________________________________________________________________ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_DRIVERLAND_DRIVERCALL_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_DRIVERLAND_DRIVERCALL_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#define __arch_x86_DRIVERCALL_IDT_VECTOR	250

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __ASSEMBLY__

/* ____________________________________________________________________________________________________ */
/*******************************************************************************************************
 * Subroutine Name : __arch_x86_DRIVERCALL_trap
 * Description     : Userspace system call trap into the kernel for invoking kernel services.
 * -----------------------------------------------------------------------------------------------------
 * Input           : @function - The service function number to service.
 *                   ...     - ...
 *                   @PARAM2 - DESCRIPTION OF PARAMn
 * Output          : The results of the system call is depended upon @function.
 * -----------------------------------------------------------------------------------------------------
 * Notes           : ADD YOUR NOTES HERE
 *******************************************************************************************************/

extern long __arch_x86_driver_DRIVERCALL_trap (long function, ...);
#define drivercall __arch_x86_driver_DRIVERCALL_trap

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_DRIVERLAND_DRIVERCALL_H__ */
