
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_acpi_tables.c                                               **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for ACPI tables.                      **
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
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <acpi.h>
#include <accommon.h>
#include <amlcode.h>
#include <acparser.h>
#include <acdebug.h>

#include <stdarg.h>
#include <assertion.h>
//#include <semaphore.h>
#include <error-handling/error.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_acpi_tables")

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsGetRootPointer
 * Description   : Return the ACPI root pointer (RSDP) in physical address space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : None.
 * Return        : RSDP physical address.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : (from OSDev) The ACPI specification is highly portable specification, however, it
 *                 has a static part which is generally non-portable: the location of the Root System
 *                 Descriptor Pointer.
 *                 This pointer may be found in many different ways depending on the chipset.
 *                 On PC-compatible computers (without EFI) it is located in lower memory generally
 *                 somewhere between 0x80000 and 0x100000. However, even within the PC compatible
 *                 platform, an EFI-enabled board will export the RSDP to the OS on when it loads it
 *                 through the EFI system tables.
 *                 Other boards on server machines which are not PC-compatibles, like embedded and
 *                 handheld devices which implement ACPI will again, not all be expected to position
 *                 the RSDP in the same place as any other board.
 *                 The RSDP is therefore located in a chipset-specific manner; From the time the OS has
 *                 the RSDP, the rest of ACPI is completely portable. However, the way the RSDP is
 *                 found is not. This would be the reason that the ACPICA code wouldn't try to provide
 *                 routines to expressly find the RSDP in a portable manner.
 *******************************************************************************************************/

extern ACPI_PHYSICAL_ADDRESS
AcpiOsGetRootPointer (void)
{
	debug_printf_function_trace0();
//	return __arch_subsystem_ACPI_find_root_pointer();
	ACPI_PHYSICAL_ADDRESS rsdp = 0;
	AcpiFindRootPointer(&rsdp);
	debug_printf_trace("RSDP found at %pa.", rsdp);
	return rsdp;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : AcpiOsPredefinedOverride
 * Description   : Allow the OS to override predefined names.  This function allows the host to override
 *                 the predefined objects in the ACPI namespace. It is called when a new object is found
 *                 in the ACPI namespace.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @InitVal - Initial value of the predefined object
 *                 @NewVal  - The new value for the object
 * Return        : Status and a pointer to value. Null pointer returned if not overriding.
 **********************************************************************************************************/

extern ACPI_STATUS
AcpiOsPredefinedOverride (const ACPI_PREDEFINED_NAMES* InitVal, ACPI_STRING* NewVal)
{
	debug_printf_function_trace("InitVal=%p,NewVal=%p", InitVal, NewVal);

	if ( InitVal == NULL || NewVal == NULL )
		return AE_BAD_PARAMETER;

	*NewVal = NULL;

	return AE_OK;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : AcpiOsTableOverride
 * Description   : Return a different version of a table if one is available in the ACPI namespace.
 *                 (The same of AcpiOsPredefinedOverride but for entire ACPI tables.)
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @ExistingTable - Header of current table (probably firmware)
 *                 @NewTable      - Where an entire new table is returned.
 * Return        : Status and pointer to new table. Null pointer returned if no table is available to
                   override
 **********************************************************************************************************/

extern ACPI_STATUS
AcpiOsTableOverride (ACPI_TABLE_HEADER* ExistingTable, ACPI_TABLE_HEADER** NewTable)
{
	debug_printf_function_trace("ExistingTable=%p,NewTable=%p", ExistingTable, NewTable);

	if ( ExistingTable == NULL || NewTable == NULL )
		return AE_BAD_PARAMETER;

	*NewTable = NULL;

#ifdef ACPI_EXEC_APP
	AeTableOverride(ExistingTable, NewTable);
	return AE_OK;
#else
	return AE_NO_ACPI_TABLES;
#endif
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : AcpiOsPhysicalTableOverride
 * Description   : Returns AE_SUPPORT, function not used in user space.
 * --------------------------------------------------------------------------------------------------------
 * PARAMETERS    : @ExistingTable  - Header of current table (probably firmware).
 *                 @NewAddress     - Where new table address is returned in physical address space.
 *                 @NewTableLength - Where new table length is returned.
 * RETURN        : Status and address/length of new table. Null pointer returned if no table is available
 *                 to override.
 **********************************************************************************************************/

extern ACPI_STATUS
AcpiOsPhysicalTableOverride (ACPI_TABLE_HEADER* ExistingTable, ACPI_PHYSICAL_ADDRESS* NewAddress, UINT32* NewTableLength)
{
	debug_printf_function_trace("ExistingTable=%p,NewAddress=%p,NewTableLength=%p", ExistingTable, NewAddress, NewTableLength);
	return AE_SUPPORT;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
