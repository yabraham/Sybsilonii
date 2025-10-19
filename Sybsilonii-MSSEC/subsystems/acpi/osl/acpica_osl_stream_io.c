
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_streamio.c                                                  **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for ACPI Stream and console I/O.      **
 **               These interfaces are required in order to compile the ASL compiler and the      **
 **               various ACPICA tools under Sybsilonii.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** The AcpiOsPrintf and AcpiOsVprintf functions can usually be implemented using a kernel-level  **
 ** debug print facility. Kernel printf functions usually output data to a serial port or some o- **
 ** -ther special debug facility. If there is more than one type of debug print routine, use one  **
 ** that can be called from within an interrupt handler so that Fixed Events and General-Purpose  **
 ** events can be traced. (from the ACPICA Reference Manual)                                      **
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
#include <accommon.h>
#include <acglobal.h>
#include <acdebug.h>
#include <printf.h>
#include <stdarg.h>
#include <acpica/osl/acpica_osl_environment.h>
#include <assertion.h>
//#include <semaphore.h>
#include <syslogger.h>
#include <error-handling/error.h>
#include <utilities/hexdump.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_stream")

extern system_logger_t __sys_system_logger;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsPrintf
 * Description    : ACPI subsystem formatted output.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : fmt, ... - Standard printf format.
 * Return         : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes          : Similar to AcpiOsVprintf, changes should be tracked in both functions.
 *******************************************************************************************************/

extern void ACPI_INTERNAL_VAR_XFACE
AcpiOsPrintf (const char* Fmt, ...)
{
	int level = SYSLOG_LEVEL_NORMAL;

	if ( strncmp(Fmt, ACPI_MSG_ERROR, sizeof(ACPI_MSG_ERROR)) == 0 ||
		  strncmp(Fmt, ACPI_MSG_BIOS_ERROR, sizeof(ACPI_MSG_BIOS_ERROR)) == 0 )
		level = SYSLOG_LEVEL_ERROR;
	else if ( strncmp(Fmt, ACPI_MSG_WARNING, sizeof(ACPI_MSG_WARNING)) == 0 ||
				 strncmp(Fmt, ACPI_MSG_BIOS_WARNING, sizeof(ACPI_MSG_BIOS_WARNING)) == 0 )
		level = SYSLOG_LEVEL_WARNING;
	else if ( strncmp(Fmt, ACPI_MSG_INFO, sizeof(ACPI_MSG_INFO)) == 0 ) {
		level = SYSLOG_LEVEL_VERBOSE;
		Fmt += strnlen(ACPI_MSG_INFO, sizeof(ACPI_MSG_INFO));
	} else if ( strncmp(Fmt, ACPI_MSG_BIOS_INFO, sizeof(ACPI_MSG_BIOS_INFO)) == 0 ) {
		level = SYSLOG_LEVEL_VERBOSE;
		Fmt += strnlen(ACPI_MSG_BIOS_INFO, sizeof(ACPI_MSG_BIOS_INFO));
	} else
		level = SYSLOG_LEVEL_VERBOSE;

	va_list Args;

	va_start(Args, Fmt);

	if ( Fmt[0] != '\0' )
		syslog_vprintf(__sys_logger, level, Fmt, Args);

	va_end(Args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsVprintf
 * Description    : ACPI subsystem formatted output with argument list pointer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : @fmt  - Standard printf format.
 *                  @args - Argument list.
 * Return         : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes          : Similar to AcpiOsPrintf, changes should be tracked in both functions.
 *******************************************************************************************************/

extern void
AcpiOsVprintf (const char* Fmt, va_list Args)
{
	int level = SYSLOG_LEVEL_NORMAL;

	if ( strncmp(Fmt, ACPI_MSG_ERROR, sizeof(ACPI_MSG_ERROR)) == 0 ||
		  strncmp(Fmt, ACPI_MSG_BIOS_ERROR, sizeof(ACPI_MSG_BIOS_ERROR)) == 0 )
		level = SYSLOG_LEVEL_ERROR;
	else if ( strncmp(Fmt, ACPI_MSG_WARNING, sizeof(ACPI_MSG_WARNING)) == 0 ||
				 strncmp(Fmt, ACPI_MSG_BIOS_WARNING, sizeof(ACPI_MSG_BIOS_WARNING)) == 0 )
		level = SYSLOG_LEVEL_WARNING;
	else if ( strncmp(Fmt, ACPI_MSG_INFO, sizeof(ACPI_MSG_INFO)) == 0 ) {
		level = SYSLOG_LEVEL_VERBOSE;
		Fmt += strnlen(ACPI_MSG_INFO, sizeof(ACPI_MSG_INFO));
	} else if ( strncmp(Fmt, ACPI_MSG_BIOS_INFO, sizeof(ACPI_MSG_BIOS_INFO)) == 0 ) {
		level = SYSLOG_LEVEL_VERBOSE;
		Fmt += strnlen(ACPI_MSG_BIOS_INFO, sizeof(ACPI_MSG_BIOS_INFO));
	} else
		level = SYSLOG_LEVEL_VERBOSE;

	if ( Fmt[0] != '\0' ) {
		if ( __acpi_osl_is_early_init ) syslog_puts(__sys_logger, level, ACPI_EARLY_MSG_HEADER);
		else									  syslog_puts(__sys_logger, level, ACPI_MSG_HEADER);
		syslog_vprintf(__sys_logger, level, Fmt, Args);
	}
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : AcpiOsRedirectOutput
 * Description    : Causes redirect of AcpiOsPrintf and AcpiOsVprintf.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     : Destination - An open file handle/pointer.
 * Return         : None.
 *******************************************************************************************************/

extern void
AcpiOsRedirectOutput (void* Destination)
{
	debug_printf_function_trace("Destination=%p", Destination);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
