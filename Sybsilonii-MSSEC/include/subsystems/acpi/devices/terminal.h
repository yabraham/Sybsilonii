
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/devices/terminal.h                                                         **
 **  Description: This is the abstract base class of all ACPI terminal_device device classes.    **
 **                                                                                               **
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
 * ARE DISCLAIMED.  IN NO EVENT SACPIL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_ACPI_DEVICE_TERMINAL_H__ )
#define __SYBSILONII_ACPI_DEVICE_TERMINAL_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <devices/terminal.h>
#include <subsystems/acpi/acpi_device.h>
#include <assertion.h>


  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if 0
typedef struct __subsys_acpi_terminal_device {
	__subsys_acpi_device_t	_baseclass_;			/* ACPI_terminal_device : __subsys_acpi_device (ACPI_terminal_device is an ACPI device) */
	terminal_device_t			_baseclass_terminaldev_;	/* ACPI_terminal_device : terminal_device (ACPI_terminal_device is a terminal_device) */
} __subsys_acpi_terminal_device_t;
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __subsys_acpi_terminal_device_initialize
 * Description   : Initialize an ACPI terminal device @termdev.
 **************************************************************************************************************/

static inline __subsys_acpi_device_t *
__subsys_acpi_terminal_device_initialize (__subsys_acpi_device_t* termdev, const char* name,
														void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("termdev=%p,name=%p,parent=%p,cookie=%p", termdev, name, parent, cookie);

	function_precondition ( termdev != NULL );

	return __subsys_acpi_device_initialize (termdev, name, __class_TerminalDevice, parent, cookie,
														 name, parent, cookie, /*vsegs*/ NULL, /*nr_vsegs*/ 0);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __subsys_acpi_terminal_device_allocate
 * Description   : Allocate a new ACPI terminal device.
 ******************************************************************************************************************/

static inline __subsys_acpi_device_t *
__subsys_acpi_terminal_device_allocate (const memory_allocator_t* A, const char* name,
													 void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,name=%p,parent=%p,cookie=%p", A, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	return  __subsys_acpi_device_allocate (__class_TerminalDevice, name, A, parent, cookie,
														name, parent, cookie, /*vsegs*/ NULL, /*nr_vsegs*/ 0);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ACPI_DEVICE_TERMINAL_H__ */
