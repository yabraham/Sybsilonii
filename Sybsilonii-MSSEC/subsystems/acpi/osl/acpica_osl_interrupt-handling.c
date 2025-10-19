
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_interrupt-handling.c                                        **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for interrupt handling.               **
 **               These interfaces are required in order to compile the ASL compiler and the      **
 **               various ACPICA tools under Sybsilonii.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** In order to support the OS-independent interrupt handler that is implemented within the ACPI- **
 ** -CA Subsystem, the OSL must provide a local interrupt handler whose interface conforms to the **
 ** requirements of the host operating system. This local interrupt handler is a wrapper for the  **
 ** OS-independent handler; it is the actual handler that is installed for the given interrupt l- **
 ** -evel. The task of this wrapper is to handle incoming interrupts and dispatch them to the OS- **
 ** independent handler via the OS-independent handler interface. When the handler returns, the   **
 ** wrapper performs any necessary cleanup and exits the interrupt.                               **
 **                                                           (from the ACPICA Reference Manual)  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** The ACPI Component Architecture (also referred to by the term “ACPICA” in this document)      **
 ** defines and implements a group of software components that together create an implementation  **
 ** of the ACPI specification. A major goal of the architecture is to isolate all operating syst- **
 ** -em dependencies to a relatively small translation or conversion layer (the OS Services Laye- **
 ** -r) so that the bulk of the ACPICA code is independent of any individual operating system.    **
 ** Therefore, hosting the ACPICA code on new operating systems requires no source changes within **
 ** the ACPICA code itself.                                                                       **
 **                                                                                               **
 ** The components of the architecture include:                                                   **
 **                                                                                               **
 ** ○ An OS-independent, kernel-resident ACPICA Subsystem component that provides the             **
 **   fundamental ACPI services such as the AML interpreter and namespace management.             **
 ** ○ An OS-dependent OS Services Layer for each host operating system to provide OS support      **
 **   for the OS-independent ACPICA Subsystem.                                                    **
 ** ○ An ASL compiler-disassembler for translating ASL code to AML byte code and for              **
 **   disassembling existing binary ACPI tables back to ASL source code.                          **
 ** ○ Several ACPI utilities for executing the interpreter in ring 3 user space, extracting bin-  **
 **   -ary ACPI tables from the output of the AcpiDump utility, and translating the ACPICA sour-  **
 **   -ce code to Linux/Unix format.                                                              **
 **                                                                                               **
 **  (description taken from ACPICA Reference Manual - https://www.acpica.org/documentation       **
 ** ____________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “ACPI Component Architecture User Guide and Programmer Reference,      **
 **  OS-IndependentKernel Subsystem, Debugger, and Utilities.” guide from https://acpica.org.     **
 ** _____________________________________________________________________________________________ **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <acpi.h>
#include <interrupt.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_interrupt-handling")

static __interrupt_return_t __acpi_osl_generic_interurpt_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsInstallInterruptHandler
 * Description   : Install an interrupt handler. Used to install the ACPI OS-independent handler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @InterruptNumber - Level handler should respond to.
 *                 @Isr             - Address of the ACPI interrupt handler.
 *                 @ExceptPtr       - Where status is returned.
 * Return        : Handle to the newly installed handler.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ACPICA take care of all ACPI-triggered interrupts.
 *******************************************************************************************************/

extern UINT32
AcpiOsInstallInterruptHandler (UINT32 InterruptNumber, ACPI_OSD_HANDLER ServiceRoutine, void* Context)
{
	debug_printf_function_trace("InterruptNumber=%lu,ServiceRoutine=%pf,Context=%p", InterruptNumber, ServiceRoutine, Context);

	function_precondition ( ServiceRoutine != NULL );

	status_t status = __intr_register_interrupt_simple(InterruptNumber, IRQ_Type_LevelHigh_Sensitive, "ACPI",
																		__acpi_osl_generic_interurpt_handler, Context);
	if ( unlikely ( status != SUCCESS ) )
		return AE_NO_MEMORY;

	ON_FUNCTION_TRACE (AcpiOsPrintf("Installed the handler %p for IRQ %u with context pointer %p.\n", ServiceRoutine, InterruptNumber, Context));

	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsRemoveInterruptHandler
 * Description   : Uninstalls an interrupt handler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - Returned when handler was installed.
 * Return        : Status.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsRemoveInterruptHandler (UINT32 InterruptNumber, ACPI_OSD_HANDLER ServiceRoutine)
{
	debug_printf_function_trace("InterruptNumber=%lu,ServiceRoutine=%pf", InterruptNumber, ServiceRoutine);
	function_precondition ( ServiceRoutine != NULL );
	status_t status = __intr_unregister_interrupt(InterruptNumber);
	ON_FUNCTION_TRACE (AcpiOsPrintf("Removed the handler %p of IRQ %u.\n", ServiceRoutine, InterruptNumber));
	return likely ( status == SUCCESS ) ? AE_OK : AE_NOT_FOUND;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __acpi_osl_generic_interurpt_handler
 * Description   : A trampoline interrupt handler function that merely calls the original handler passed
 *                 to the ACPI OSL function `AcpiOsInstallInterruptHandler' @ServiceRoutine above.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - Returned when handler was installed.
 * Return        : Status.
 ********************************************************************************************************/

static __interrupt_return_t
__acpi_osl_generic_interurpt_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	debug_printf_function_trace("interrupt=%p,ctx=%p,argument=%p", interrupt, ctx, argument);

	function_precondition ( interrupt != NULL );

	/* The original ACPI interrupt handler (@ServiceRoutine) in `AcpiOsInstallInterruptHandler' function
	 * above is stored in @interrupt descriptor's cookie: Extract it.
	 */
	const ACPI_OSD_HANDLER acpi_handler = object_cookie(interrupt);
	function_precondition ( acpi_handler != NULL );

	/* Call the ACPI interrupt handler. */
	acpi_handler(argument);

	return __intret_Interrupt_HANDLED_Successfully;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
