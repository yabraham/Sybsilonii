
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_envrionment.c                                               **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for ACPI environment setup.           **
 **               These interfaces are required in order to compile the ASL compiler and the      **
 **               various ACPICA tools under Sybsilonii.                                          **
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
#include <accommon.h>
#include <acglobal.h>
#include <acdebug.h>
#include <printf.h>
#include <stdarg.h>
#include <assertion.h>
#include <acpica/osl/acpica_osl_memory-management.h>
//#include <semaphore.h>
#include <error-handling/error.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_environment")

bool __acpi_osl_is_early_init = true;

/* Buffer used by AcpiOsVprintf */
#define ACPI_VPRINTF_BUFFER_SIZE    512
#define _ASCII_NEWLINE              '\n'

/* ACPI subsystem error  */
enum { Status_Code_ERROR_ACPI_init_error = AE_ERROR };
static define_system_error(Status_Code_ERROR_ACPI_init_error, "ACPI subsystem initialization error");
const status_t __sys_Status_ERROR_ACPI_init_error = system_error_reference(Status_Code_ERROR_ACPI_init_error);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsInitialize
 * Description    : Initialize the ACPI subsystem.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : None.
 * Return         : Status (ACPI_STATUS).
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsInitialize (void)
{
	debug_printf_function_trace0();

	if ( acpi_osl_memory_management_init() != SUCCESS )
		return AE_NO_MEMORY;

	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsTerminate
 * Description    : Terminate the ACPI subsystem.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : None.
 * Return         : Status (ACPI_STATUS).
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsTerminate (void)
{
	debug_printf_function_trace0();
	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsGetTimer
 * Description    : Get the current system time.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : None.
 * Return         : Current time in 100 nanosecond units.
 *******************************************************************************************************/

extern UINT64
AcpiOsGetTimer (void)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsGetThreadId
 * Description    : Get the ID of the current (running) thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : None.
 * Return         : Id of the running thread.
 *******************************************************************************************************/

extern ACPI_THREAD_ID
AcpiOsGetThreadId (void)
{
    return ACPI_CAST_PTHREAD_T(1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsExecute
 * Description    : Execute a new thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : @Type     - Type of execution.
 *                  @Function - Address of the function to execute.
 *                  @Context  - Passed as a parameter to the function.
 * Return         : Status.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsExecute (ACPI_EXECUTE_TYPE Type, ACPI_OSD_EXEC_CALLBACK Function, void* Context)
{
	debug_printf_function_trace("Type=0x%lx,Function=%pf,Context=%p", Type, Function, Context);
	Function(Context);
	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsWaitEventsComplete
 * Description    : Wait for all asynchronous events to complete.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : None.
 * Return         : None.
 *******************************************************************************************************/

extern void
AcpiOsWaitEventsComplete (void)
{
	debug_printf_function_trace0();
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsSignal
 * Description    : Send a signal to the host OS.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : @Function - ACPI A signal function code.
 *                  @Info     - Pointer to function-dependent structure.
 * Return         : Status.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsSignal (UINT32 Function, void* Info)
{
	debug_printf_function_trace("Function=0x%lx,Info=%p", Function, Info);

	switch ( Function ) {
	case ACPI_SIGNAL_FATAL:
		break;
	case ACPI_SIGNAL_BREAKPOINT:
		break;
	default:
		break;
	} /* switch */

	return AE_OK;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
