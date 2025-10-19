
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_pci.c                                                       **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for PCI bus access.                   **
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

#include <types.h>
#include <acpi.h>
#include <memory-management/mm_types.h>
#include <memory-management/translation.h>
#include <kernel/kernel_address_space.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_pci")

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsReadPciConfiguration
 * Description   : Read data from PCI configuration space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PciId       - Seg/Bus/Dev.
 *                 @PciRegister - Device Register.
 *                 @Value       - Buffer where value is placed.
 *                 @Width       - Number of bits.
 * Return        : Status.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsReadPciConfiguration (ACPI_PCI_ID* PciId, UINT32 PciRegister, UINT64* Value, UINT32 Width)
{
	debug_printf_function_trace("PciId=%p,PciRegister=0x%lx,Value=%p,Width=%u", PciId, PciRegister, Value, Width);
	*Value = 0;
	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsWritePciConfiguration
 * Description   : Write data to PCI configuration space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PciId       - Seg/Bus/Dev.
 *                 @PciRegister - Device Register.
 *                 @Value       - Value to be written.
 *                 @Width       - Number of bits.
 * Return        : Status.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsWritePciConfiguration (ACPI_PCI_ID* PciId, UINT32 PciRegister, UINT64 Value, UINT32 Width)
{
	debug_printf_function_trace("PciId=%p,PciRegister=0x%lx,Value=0x%lx,Width=%u", PciId, PciRegister, Value, Width);
	return AE_OK;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
