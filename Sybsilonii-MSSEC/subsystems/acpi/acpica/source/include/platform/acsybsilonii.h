/******************************************************************************
 *
 * Name: acsybsilonii.h - OS specific defines, etc. for Sybsilonii
 *
 *****************************************************************************/

/******************************************************************************
 *
 * 1. Copyright Notice
 *
 * Some or all of this work - Copyright (c) 1999 - 2021, Intel Corp.
 * All rights reserved.
 *
 * 2. License
 *
 * 2.1. This is your license from Intel Corp. under its intellectual property
 * rights. You may have additional license terms from the party that provided
 * you this software, covering your right to use that party's intellectual
 * property rights.
 *
 * 2.2. Intel grants, free of charge, to any person ("Licensee") obtaining a
 * copy of the source code appearing in this file ("Covered Code") an
 * irrevocable, perpetual, worldwide license under Intel's copyrights in the
 * base code distributed originally by Intel ("Original Intel Code") to copy,
 * make derivatives, distribute, use and display any portion of the Covered
 * Code in any form, with the right to sublicense such rights; and
 *
 * 2.3. Intel grants Licensee a non-exclusive and non-transferable patent
 * license (with the right to sublicense), under only those claims of Intel
 * patents that are infringed by the Original Intel Code, to make, use, sell,
 * offer to sell, and import the Covered Code and derivative works thereof
 * solely to the minimum extent necessary to exercise the above copyright
 * license, and in no event shall the patent license extend to any additions
 * to or modifications of the Original Intel Code. No other license or right
 * is granted directly or by implication, estoppel or otherwise;
 *
 * The above copyright and patent license is granted only if the following
 * conditions are met:
 *
 * 3. Conditions
 *
 * 3.1. Redistribution of Source with Rights to Further Distribute Source.
 * Redistribution of source code of any substantial portion of the Covered
 * Code or modification with rights to further distribute source must include
 * the above Copyright Notice, the above License, this list of Conditions,
 * and the following Disclaimer and Export Compliance provision. In addition,
 * Licensee must cause all Covered Code to which Licensee contributes to
 * contain a file documenting the changes Licensee made to create that Covered
 * Code and the date of any change. Licensee must include in that file the
 * documentation of any changes made by any predecessor Licensee. Licensee
 * must include a prominent statement that the modification is derived,
 * directly or indirectly, from Original Intel Code.
 *
 * 3.2. Redistribution of Source with no Rights to Further Distribute Source.
 * Redistribution of source code of any substantial portion of the Covered
 * Code or modification without rights to further distribute source must
 * include the following Disclaimer and Export Compliance provision in the
 * documentation and/or other materials provided with distribution. In
 * addition, Licensee may not authorize further sublicense of source of any
 * portion of the Covered Code, and must include terms to the effect that the
 * license from Licensee to its licensee is limited to the intellectual
 * property embodied in the software Licensee provides to its licensee, and
 * not to intellectual property embodied in modifications its licensee may
 * make.
 *
 * 3.3. Redistribution of Executable. Redistribution in executable form of any
 * substantial portion of the Covered Code or modification must reproduce the
 * above Copyright Notice, and the following Disclaimer and Export Compliance
 * provision in the documentation and/or other materials provided with the
 * distribution.
 *
 * 3.4. Intel retains all right, title, and interest in and to the Original
 * Intel Code.
 *
 * 3.5. Neither the name Intel nor any other trademark owned or controlled by
 * Intel shall be used in advertising or otherwise to promote the sale, use or
 * other dealings in products derived from or relating to the Covered Code
 * without prior written authorization from Intel.
 *
 * 4. Disclaimer and Export Compliance
 *
 * 4.1. INTEL MAKES NO WARRANTY OF ANY KIND REGARDING ANY SOFTWARE PROVIDED
 * HERE. ANY SOFTWARE ORIGINATING FROM INTEL OR DERIVED FROM INTEL SOFTWARE
 * IS PROVIDED "AS IS," AND INTEL WILL NOT PROVIDE ANY SUPPORT, ASSISTANCE,
 * INSTALLATION, TRAINING OR OTHER SERVICES. INTEL WILL NOT PROVIDE ANY
 * UPDATES, ENHANCEMENTS OR EXTENSIONS. INTEL SPECIFICALLY DISCLAIMS ANY
 * IMPLIED WARRANTIES OF MERCHANTABILITY, NONINFRINGEMENT AND FITNESS FOR A
 * PARTICULAR PURPOSE.
 *
 * 4.2. IN NO EVENT SHALL INTEL HAVE ANY LIABILITY TO LICENSEE, ITS LICENSEES
 * OR ANY OTHER THIRD PARTY, FOR ANY LOST PROFITS, LOST DATA, LOSS OF USE OR
 * COSTS OF PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES, OR FOR ANY INDIRECT,
 * SPECIAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THIS AGREEMENT, UNDER ANY
 * CAUSE OF ACTION OR THEORY OF LIABILITY, AND IRRESPECTIVE OF WHETHER INTEL
 * HAS ADVANCE NOTICE OF THE POSSIBILITY OF SUCH DAMAGES. THESE LIMITATIONS
 * SHALL APPLY NOTWITHSTANDING THE FAILURE OF THE ESSENTIAL PURPOSE OF ANY
 * LIMITED REMEDY.
 *
 * 4.3. Licensee shall not export, either directly or indirectly, any of this
 * software or system incorporating such software without first obtaining any
 * required license or other approval from the U. S. Department of Commerce or
 * any other agency or department of the United States Government. In the
 * event Licensee exports any such software from the United States or
 * re-exports any such software from a foreign destination, Licensee shall
 * ensure that the distribution and export/re-export of the software is in
 * compliance with all laws, regulations, orders, or other restrictions of the
 * U.S. Export Administration Regulations. Licensee agrees that neither it nor
 * any of its subsidiaries will export/re-export any technical data, process,
 * software, or service, directly or indirectly, to any country for which the
 * United States government or any agency thereof requires an export license,
 * other governmental approval, or letter of assurance, without first obtaining
 * such license, approval or letter.
 *
 *****************************************************************************
 *
 * Alternatively, you may choose to be licensed under the terms of the
 * following license:
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions, and the following disclaimer,
 *    without modification.
 * 2. Redistributions in binary form must reproduce at minimum a disclaimer
 *    substantially similar to the "NO WARRANTY" disclaimer below
 *    ("Disclaimer") and any redistribution must be conditioned upon
 *    including a substantially similar Disclaimer requirement for further
 *    binary redistribution.
 * 3. Neither the names of the above-listed copyright holders nor the names
 *    of any contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * Alternatively, you may choose to be licensed under the terms of the
 * GNU General Public License ("GPL") version 2 as published by the Free
 * Software Foundation.
 *
 *****************************************************************************/

/* ____________________________________________________________________________________________________ */
#if !defined ( __SYBSILONII_ACPI_ACSYBSILONII_H__ )
#define __SYBSILONII_ACPI_ACSYBSILONII_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <string.h>
#include <console.h>
#include <acpica/osl/acpica_osl_synchronization.h>
#include <machine/interrupt_handling.h>
#include <compiler/stdarg.h>
#include <ctype.h>
#include <stdint.h>
#include <console.h>

/* ____________________________________________________________________________________________________ */

#if defined(STANDALONE)
/* Not building kernel code, so use libc */
#	define ACPI_USE_STANDARD_HEADERS
#endif /* STANDALONE */

#define ACPI_UINTPTR_T          uintptr_t
#define ACPI_USE_LOCAL_CACHE
#define ACPI_CAST_PTHREAD_T(x)  ((ACPI_THREAD_ID) ACPI_TO_INTEGER (x))

#ifndef ACPI_INLINE
#define ACPI_INLINE inline
#endif /* ACPI_INLINE */

#ifdef __ARCH_64BIT__
#	define ACPI_MACHINE_WIDTH      64
#elif defined(__ARCH_32BIT__)
#	define ACPI_MACHINE_WIDTH      32
#else
#	error ACPI: architecture bit width is not defined!
#endif

#undef ACPI_EXPORT_SYMBOL

#define COMPILER_DEPENDENT_INT64  int64_t
#define COMPILER_DEPENDENT_UINT64 uint64_t

#define ACPI_CHECKSUM_ABORT	true
#define ACPI_REDUCED_HARDWARE	false

#ifdef DEBUG
#	define ACPI_DEBUG_OUTPUT
#endif /* DEBUG */

#define CONSOLE_PRINTF_PREFIX_ACPI			"ACPI"
#define ACPI_MSG_HEADER							CONSOLE_PRF_PREFIX(ACPI)

#define CONSOLE_PRINTF_PREFIX_ACPI_EARLY	CONSOLE_PRINTF_PREFIX_ACPI
#define ACPI_EARLY_MSG_HEADER					ACPI_MSG_HEADER

#define ACPI_MSG_INFO			__CONSOLE_ANSI_SEQ_BOOT_INFO "Info" __CONSOLE_ANSI_SEQ_RESET ": "
#define ACPI_MSG_ERROR			__CONSOLE_ANSI_SEQ_BOOT_ERROR "Error" __CONSOLE_ANSI_SEQ_RESET ": "
#define ACPI_MSG_WARNING		__CONSOLE_ANSI_SEQ_BOOT_WARNING "Warning" __CONSOLE_ANSI_SEQ_RESET ": "
#define ACPI_MSG_DEBUG			__CONSOLE_ANSI_SEQ_RESET "DEBUG: "
#define ACPI_MSG_BIOS_INFO		__CONSOLE_ANSI_SEQ_BOOT_INFO "Firmware Info" __CONSOLE_ANSI_SEQ_RESET ": "
#define ACPI_MSG_BIOS_ERROR	__CONSOLE_ANSI_SEQ_BOOT_WARNING "Firmware Error" __CONSOLE_ANSI_SEQ_RESET ": "
#define ACPI_MSG_BIOS_WARNING	__CONSOLE_ANSI_SEQ_BOOT_WARNING "Firmware Warning" __CONSOLE_ANSI_SEQ_RESET ": "
#define ACPI_MSG_BIOS_DEBUG	__CONSOLE_ANSI_SEQ_RESET "Firmware: DEBUG: "

#ifdef CONFIG_SUBSYSTEM_ACPI_DEBUGGER
#	define ACPI_DEBUGGER
#	define ACPI_DEBUG_OUTPUT
#	define ACPI_DISASSEMBLER
#endif /* CONFIG_SUBSYSTEM_ACPI_DEBUGGER */

#ifdef CONFIG_SUBSYSTEM_ACPI_DISASSEMBLER
#	define ACPI_DISASSEMBLER
#endif /* CONFIG_SUBSYSTEM_ACPI_DISASSEMBLER */

#define USE_NATIVE_ALLOCATE_ZEROED

#define ACPI_USE_NATIVE_DIVIDE
#define ACPI_USE_NATIVE_MATH64

#define ACPI_SYSTEM_XFACE
#define ACPI_EXTERNAL_XFACE
#define ACPI_INTERNAL_XFACE
#define ACPI_INTERNAL_VAR_XFACE

#ifdef ACPI_DEBUG
#	define ACPI_DEBUG_OUTPUT
#	define ACPI_DBG_TRACK_ALLOCATIONS
#		ifdef DEBUGGER_THREADING
#		undef DEBUGGER_THREADING
#	endif /* DEBUGGER_THREADING */
#	define DEBUGGER_THREADING 0    /* integrated with DDB */
#	include "opt_ddb.h"
#endif /* ACPI_DEBUG */

#define __cli()	__sys_disable_interrupts()
#define __sti()	__sys_enable_interrupts()
#define __cdecl

/* Always use Sybsilonii code over our local versions */
#define ACPI_USE_SYSTEM_CLIBRARY
#define ACPI_USE_NATIVE_DIVIDE
#define ACPI_USE_NATIVE_MATH64

#define ACPI_MUTEX_TYPE	ACPI_OSL_MUTEX

#define ACPI_SPINLOCK	acpi_spinlock_t*
#define ACPI_SEMAPHORE	acpi_semaphore_lock_t*
#define ACPI_MUTEX		acpi_mutex_lock_t*

/* ___________________________________________________________________________________________________ */
#endif /* __SYBSILONII_ACPI_ACSYBSILONII_H__ */
