
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    subsystems/acpi/address_space.c                                                 **
 **  Description: The address space assoicated with the ACPI subsystem.                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPI subsystem support is based on the EFI ACPI specifications, the Intel ACPI Component **
 **  Architecture (ACPICA) software library and the OS API and glue code.                         **
 **                                                                                               **
 **  The Advanced Configuration and Power Interface (ACPI) specification establishes industry co- **
 **  -mmon interfaces enabling the operating system (OS) to control and configure the platform's  **
 **  devices and power management.                                                                **
 **  The ACPI specification defines hardware and software interfaces and ACPI data structures.    **
 **                                                                                               **
 **  The ACPICA Subsystem implements the low level or fundamental aspects of the ACPI specificat- **
 **  ion. Included are an AML parser/interpreter, ACPI namespace management, ACPI table and devi- **
 **  ce support, and event handling. Since the ACPICA subsystem provides low-level system servic- **
 **  -es, it also requires low-level operating system services such as memory management, synchr- **
 **  -onization, scheduling, and I/O.                                                             **
 **                                                                                               **
 **  The ACPICA Subsystem consists of two major software components:                              **
 **  ○ The basic kernel-resident ACPICA Subsystem provides the fundamental ACPI services that     **
 **    are independent of any particular operating system.                                        **
 **  ○ The OS Services Layer (OSL) provides the conversion layer that interfaces the OS-indepen-  **
 **    dent ACPICA Subsystem to a particular host operating system.                               **
 **                                                                                               **
 **  (description taken from the ACPICA User and Reference Guide)                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “Advanced Configuration and Power Interface (ACPI) specifications -    **
 **  ACPI Specification Version 6.5” (released August 2022) governed by the ACPI Forum of the     **
 **  Extensible Firmware Interface (EFI) organization.                                            **
 **  A copy of the specification is available at https://uefi.org/specifications.                 **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <time.h>
#include <thread.h>
#include <drivers.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <system/physmemzones.h>
#include <schedulers/thread_schedulers.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* The ACPI subsystem ring-1 address space. */
static system_address_space_t __cacheline_aligned __sys_subsystem_ACPI_addrspace__;
system_address_space_t __cacheline_aligned *const __sys_subsystem_ACPI_addrspace = &__sys_subsystem_ACPI_addrspace__;

static status_t page_table_allocate (const mm_page_table_allocator_t* allocator, unsigned int nr_tables, phys_addr_t* out_phys_addr, void** out_virt_addr);
static void page_table_free (const mm_page_table_allocator_t* allocator, void* pgtbl);

const mm_page_table_allocator_t __subsys_acpi_page_table_allocator__ = {
	.name			= "__subsys_ACPI_page_table_allocator",
	.allocate	= page_table_allocate,
	.free			= page_table_free,
};

const mm_page_table_allocator_t *const __subsys_acpi_page_table_allocator = &__subsys_acpi_page_table_allocator__;

mm_memory_segment_t __sys_subsystems_ACPI_addrspace_segments[] = { };

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_init_subsystem_ACPI_address_space
 * Description   : Setup up and initialize the ACPI address space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
__sys_init_subsystem_ACPI_address_space (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_subsystem_ACPI_addrspace == (void *) &__sys_subsystem_ACPI_addrspace__ );

	system_address_space_t *acpi_addrspace =
		system_address_space_initialize(__sys_subsystem_ACPI_addrspace, "ACPI", 2, __subsys_acpi_page_table_allocator, __sys_kernel_addrspace, NULL);

	if ( unlikely ( acpi_addrspace == NULL || _isError(acpi_addrspace) ) )
		return (acpi_addrspace == NULL) ? __sys_Status_ERROR_General_Fault : _status_of_Error(acpi_addrspace);

	assert ( reference_counter_read(mm_addrspace_refcounter(__sys_subsystem_ACPI_addrspace)) == 1 );

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_page_table_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a page table to be used in tandem with the Memory Management Unit (MMU).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @allocator     - The page table allocator.
 *                 @out_phys_addr - Will receive the physical address of the page table.
 *                 @out_virt_addr - Will receive the virtual address of the page table.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

static status_t
page_table_allocate (const mm_page_table_allocator_t* allocator, unsigned int nr_tables, phys_addr_t* out_phys_addr, void** out_virt_addr)
{
	debug_printf_function_trace("allocator=%p,nr_tables=%p,out_phys_addr=%p,out_virt_addr=%p",
		allocator, nr_tables, out_phys_addr, out_virt_addr);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->allocate != NULL );
	function_precondition ( out_phys_addr != NULL );
	function_precondition ( out_virt_addr != NULL );

	const mm_physpage_t *const page =  __physpage_zallocate(__sys_mm_physmemzone_normal, nr_tables);

	if ( unlikely ( page == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	*out_virt_addr = mm_page_virtual_address(page);
	*out_phys_addr = mm_page_physical_address(page);

	return SUCCESS;
}

static void
page_table_free (const mm_page_table_allocator_t* allocator, void* pgtbl)
{
	debug_printf_function_trace("pgtbl=%p", pgtbl);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->free != NULL );

	physpage_free(__sys_mm_physmemzone_normal, pgtbl);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
