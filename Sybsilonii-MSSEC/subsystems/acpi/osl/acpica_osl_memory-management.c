
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_memory-management.c                                         **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for memory management.                **
 **               These interfaces are required in order to compile the ASL compiler and the      **
 **               various ACPICA tools under Sybsilonii.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The ACPICA subsystem has no garbage collection mechansim and instead perform object managem- **
 **  -ent relying on the memory services of the OS.                                               **
 **  Creation and deletion of all internal objects are managed such that garbage collection is n- **
 **  -ever required or performed. Objects are deleted deterministicatlly when they are no longer  **
 **  needed. This is achieved through the use of object reference counts and object trees.        **
 **  Internal object caches allow the reuse of commonly used objects without burdening the OS     **
 **  free space manager. This greatly improves the performance of the entire subsystem.           **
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
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <memory-management/address_space.h>
#include <library/list.h>
#include <library/containers/map.h>
#include <hal/mmio.h>
#include <kernel/kernel_address_space.h>
#include <system/physmemzones.h>
#include <acpica/osl/acpica_osl_memory-management.h>
#include <acpica/osl/acpica_osl_environment.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_memory-management")

typedef struct __acpi_addrmap_list {
	list_head_t(__acpi_addrmap_entry) aml_list;
} __acpi_addrmap_list_t;

static __acpi_addrmap_list_t __acpi_osl_addrmap_list;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* early_AcpiOsMapMemory (ACPI_PHYSICAL_ADDRESS where, ACPI_SIZE length);
static void early_AcpiOsUnmapMemory (void* where, ACPI_SIZE length);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsMapMemory
 * Description   : Map physical memory into caller's address space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @where  - Physical address of memory to be mapped.
 *                 @length - How much memory to map.
 * Return        : Pointer to mapped memory. Null on error.
 *******************************************************************************************************/

extern void*
AcpiOsMapMemory (const ACPI_PHYSICAL_ADDRESS where, const ACPI_SIZE length)
{
	debug_printf_function_trace("where=%pa,length=%zu", where, length);

	function_precondition ( length > 0 );

	if ( unlikely ( __acpi_osl_is_early_init ) )
		return early_AcpiOsMapMemory(where, length);

	__acpi_addrmap_entry_t* addrmap_entry = NULL;

	/* Look for an existing mapping that is contained (not just partially overlapping)
	 * the region requested [@where, @where+length).
	 */
	list_foreach(addrmap_entry, &__acpi_osl_addrmap_list.aml_list, amle_entry)
		if (		(where >= addrmap_entry->amle_physaddr)
				&& (where + length) <= addrmap_entry->amle_physaddr + addrmap_entry->amle_length )
			break;

	if ( addrmap_entry != NULL ) {

		assert ( addrmap_entry->amle_virtaddr != NULL );

		debug_printf_trace("Found an existing matching entry for physaddr %pa in the ACPI OSL vmap container -> %p (virtaddr=[%p..%p),physaddr=[%pa..%pa),virtpage=%p,refcount=%lu).",
			where, addrmap_entry, addrmap_entry->amle_virtaddr, addrmap_entry->amle_virtaddr + addrmap_entry->amle_length,
			addrmap_entry->amle_physaddr, addrmap_entry->amle_physaddr + addrmap_entry->amle_length,
			addrmap_entry->amle_virtpage, addrmap_entry->amle_refcount);

		addrmap_entry->amle_refcount++;
		assert ( addrmap_entry->amle_refcount > 0 );

		assert ( where >= addrmap_entry->amle_physaddr );
		void* ret_p = addrmap_entry->amle_virtaddr + (where - addrmap_entry->amle_physaddr);

		debug_printf_function_output_trace("ret_p=%p", "refcount(entry=%p)=%lu",
			ret_p, addrmap_entry, addrmap_entry->amle_refcount);

		return ret_p;
	}

	addrmap_entry = kmemallocate(sizeof(*addrmap_entry));

	if ( unlikely ( addrmap_entry == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %zu bytes for the ACPI OSL addrmap entry.", sizeof(*addrmap_entry));
		return NULL;
	}

	const unsigned long nr_pages = divide_round_up(
		  round_up(where + length, __sys_PAGE_SIZE)
		- round_down(where, __sys_PAGE_SIZE),
		PAGE_SIZE
	);

	mm_virtpage_t *const virtpage = __virtpage_allocate(__sys_kernel_addrspace, nr_pages);

	if ( unlikely ( virtpage == NULL || _isError(virtpage) ) ) {
		debug_printf_trace("FAILURE: Could not allocate %'lu virtual page(s) from address space ‘%s’ (%p) %s%s! ",
			nr_pages, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace,
			_isError(virtpage) ? "- " : "", _isError(virtpage) ? _error_description(virtpage) : "");
		kmemfree(addrmap_entry);
		return NULL;
	}

	assert ( mm_virtpage_length(virtpage) >= nr_pages );

	void* ret_p = NULL;

	/* Map the virtual address into the kernel address space. */
	status_t status =
		mm_map_virtual_address(__sys_kernel_addrspace, mm_virtpage_virtual_addressp(virtpage), where, length,
										__mm_to_page_permissions(mm_page_access_Readable | mm_page_access_Writable),
										__mm_to_page_attributes(mm_page_attribute_Cacheable | mm_page_attribute_Protected), &ret_p);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("FAILURE: Could not map %'lu virtual page(s) based at (vaddr=%p,vpn=%lu) into address space ‘%s’ (%p) - %s ! ",
			mm_virtpage_length(virtpage), mm_virtpage_virtual_address(virtpage), mm_virtpage_vpn(virtpage),
			mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace, _error_description(status));
		__virtpage_free(virtpage);
		kmemfree(addrmap_entry);
		return NULL;
	}

	__mm_tlb_invalidate_address(ret_p);

	debug_printf_trace("The physical range address (physaddr=[%pa..%pa],length=%zu) has been mapped to the virtual address range [%p..%p] (nr_pages=%lu,virtpage=%p,vpn=%lu) of address space ‘%s’ (%p).",
							 where, where + length - 1, length, ret_p, ret_p + length - 1,
							 mm_virtpage_length(virtpage), virtpage, mm_virtpage_vpn(virtpage),
							 mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace);

	assert ( addrmap_entry != NULL );

	addrmap_entry->amle_virtpage	= virtpage;
	addrmap_entry->amle_virtaddr	= mm_virtpage_virtual_addressp(virtpage);
	addrmap_entry->amle_physaddr	= (phys_addr_t) ((unsigned long) where & ~PAGE_MASK);
	addrmap_entry->amle_length		= mm_virtpage_length(virtpage) * PAGE_SIZE;
	addrmap_entry->amle_refcount	= 1;

	list_append(&__acpi_osl_addrmap_list.aml_list, addrmap_entry, amle_entry);

	debug_printf_trace("Added an entry %p (virtaddr=%p,vpn=%lu,physaddr=%pa,ppn=%lu,length=%zu,refcount=%lu) to ACPI OSL address map table %p.",
		addrmap_entry, addrmap_entry->amle_virtaddr, mm_vpn_of_virtaddr(addrmap_entry->amle_virtaddr),
		addrmap_entry->amle_physaddr, mm_ppn_of_physaddr(addrmap_entry->amle_physaddr),
		addrmap_entry->amle_length, addrmap_entry->amle_refcount, &__acpi_osl_addrmap_list);

	debug_printf_function_output_trace0("ret_p=%p", ret_p);

	return ret_p;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsUnmapMemory
 * Description   : Delete a previously created mapping. Where and Length must correspond to a previous
 *                 mapping exactly.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @where  - Logical address of memory to be unmapped.
 *                 @length - How much memory to unmap.
 * Return        : None.
 *******************************************************************************************************/

extern void
AcpiOsUnmapMemory (void* where, ACPI_SIZE length)
{
	debug_printf_function_trace("where=%p,length=%zu", where, length);

	function_precondition ( where != NULL );
	function_precondition ( length > 0 );

	if ( unlikely ( __acpi_osl_is_early_init ) )
		return early_AcpiOsUnmapMemory(where, length);

	__acpi_addrmap_entry_t* addrmap_entry = NULL;

	list_foreach(addrmap_entry, &__acpi_osl_addrmap_list.aml_list, amle_entry)
		if ( 		(where >= addrmap_entry->amle_virtaddr)
				&& (where + length) <= (addrmap_entry->amle_virtaddr + addrmap_entry->amle_length) )
			break;

	if ( unlikely ( addrmap_entry == NULL ) ) {
		debug_printf_trace("WARNING: The virtual address (virtaddr=%p,length=%zu) could not be found in the ACPI OSL vmap container %p.",
			where, length, &__acpi_osl_addrmap_list);
		return;
	}

	debug_printf_trace("Found an ACPI OSL vmap entry %p (virtaddr=%p,physaddr=%pa,length=%lu,refcount=%lu) containing (virtaddr=%p,length=%lu) in the ACPI OSL vmap container %p.",
		addrmap_entry, addrmap_entry->amle_virtaddr, addrmap_entry->amle_physaddr, addrmap_entry->amle_length,
		addrmap_entry->amle_refcount, where, length, &__acpi_osl_addrmap_list);

	assert ( addrmap_entry->amle_refcount > 0 );

	if ( --addrmap_entry->amle_refcount > 0 ) {
		debug_printf_function_output_trace("refcount(entry=%p)", "refcount=%lu", addrmap_entry, addrmap_entry->amle_refcount);
		return;
	}

	assert ( addrmap_entry != NULL );
	assert ( addrmap_entry->amle_refcount == 0 );

	list_remove(&__acpi_osl_addrmap_list.aml_list, addrmap_entry, amle_entry);

	debug_printf_trace("Removed the entry %p (physaddr=%pa,virtaddr=%p,length=%zu,refcount=%lu) from the ACPI OSL address map table %p.",
		addrmap_entry, addrmap_entry->amle_physaddr, addrmap_entry->amle_virtaddr, addrmap_entry->amle_length,
		addrmap_entry->amle_refcount, &__acpi_osl_addrmap_list);

	/* Unmap the virtual address from the kernel address space.  */
	[[maybe_unused]] status_t status =
		mm_unmap_virtual_address(__sys_kernel_addrspace, addrmap_entry->amle_virtaddr, addrmap_entry->amle_length);

	__mm_tlb_invalidate_address(addrmap_entry->amle_virtaddr);

	kmemfree(addrmap_entry), addrmap_entry = NULL;

#ifdef FUNCTION_TRACE
	if ( status == SUCCESS ) {
		debug_printf_trace("The virtual address range [%p..%p] (length=%zu) was unmapped from address space ‘%s’ (%p).",
			where, where + length - 1, length, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace);
	} else {
		debug_printf_trace("ERROR: Could not unmap the virtual address range [%p..%p] (length=%zu) from address space ‘%s’ (%p).",
			where, where + length - 1, length, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace);
	}
#endif /* FUNCTION_TRACE */
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsAllocate
 * Description   : Allocate memory.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size - Amount to allocate, in bytes.
 * Return        : Pointer to the new allocation. Null on error.
 *******************************************************************************************************/

extern void*
AcpiOsAllocate (ACPI_SIZE size)
{
	debug_printf_function_trace("size=%zu", size);
	function_precondition ( !__acpi_osl_is_early_init );
	return kmemallocate(size);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsAllocateZeroed
 * Description   : Allocate and zero memory. Algorithm is dependent on the OS.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Size - Amount to allocate, in bytes.
 * Return        : Pointer to the new allocation. Null on error.
 *******************************************************************************************************/

extern void*
AcpiOsAllocateZeroed (ACPI_SIZE size)
{
	debug_printf_function_trace("size=%zu", size);
	function_precondition ( !__acpi_osl_is_early_init );
	return kmemzallocate(size);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsFree
 * Description   : Free memory allocated via AcpiOsAllocate.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mem - Pointer to previously allocated memory.
 * Return        : None.
 *******************************************************************************************************/

extern void
AcpiOsFree (void* mem)
{
	debug_printf_function_trace("mem=%p", mem);
	function_precondition ( !__acpi_osl_is_early_init );
	kmemfree(mem);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsReadMemory
 * Description   : Read data from a physical memory address.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Address - Physical Memory Address to read.
 *                 @Value   - Where value is placed.
 *                 @Width   - Number of bits (8,16,32, or 64).
 * Return        : Value read from physical memory address. Always returned as a 64-bit integer,
 *                 regardless of the read width.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsReadMemory (const ACPI_PHYSICAL_ADDRESS Address, UINT64* Value, const UINT32 Width)
{
	debug_printf_function_trace("Address=%pa,Value=%p,Width=%u", Address, Value, Width);

	void* VirtAddress = NULL;

	status_t status =
		mm_map_physical_address(__sys_kernel_addrspace, Address, Width / BITS_IN_BYTE,
										__mm_to_page_permissions(mm_page_access_Readable | mm_page_access_Kernel), __mm_page_default_attributes,
										&VirtAddress);

	if ( unlikely ( status != SUCCESS ) )
		return AE_BAD_ADDRESS;

	__mm_tlb_invalidate_address(VirtAddress);

	switch (Width) {
	case 32:	* (uint32_t *) Value = mmio_read_32bits_uncached(VirtAddress);	break;
	case  8:	* (uint8_t *)  Value = mmio_read_8bits_uncached(VirtAddress);	break;
	case 64:	* (uint64_t *) Value = mmio_read_64bits_uncached(VirtAddress);	break;
	case 16:	* (uint16_t *) Value = mmio_read_16bits_uncached(VirtAddress);	break;
	default:
		return AE_BAD_PARAMETER;
	} /* switch */

	mm_unmap_physical_address(__sys_kernel_addrspace, Address, Width / BITS_IN_BYTE);

	__mm_tlb_invalidate_address(VirtAddress);

	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsWriteMemory
 * Description   : Write data to a physical memory address.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Address - Physical Memory Address to write.
 *                 @Value   - Value to write.
 *                 @Width   - Number of bits (8,16,32, or 64).
 * Return        : None.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsWriteMemory (const ACPI_PHYSICAL_ADDRESS Address, const UINT64 Value, const UINT32 Width)
{
	debug_printf_function_trace("Address=%pa,Value=0x%llx,Width=%u", Address, Value, Width);

	void* VirtAddress = NULL;

	status_t status =
		mm_map_physical_address(__sys_kernel_addrspace, Address, Width / BITS_IN_BYTE,
										__mm_to_page_permissions(mm_page_access_Writable | mm_page_access_Kernel), __mm_page_default_attributes,
										&VirtAddress);

	if ( unlikely ( status != SUCCESS ) )
		return AE_BAD_ADDRESS;

	__mm_tlb_invalidate_address(VirtAddress);

	switch (Width) {
	case 32:	mmio_write_32bits_uncached(VirtAddress, Value);	break;
	case  8:	mmio_write_8bits_uncached(VirtAddress, Value);	break;
	case 64:	mmio_write_64bits_uncached(VirtAddress, Value);	break;
	case 16:	mmio_write_16bits_uncached(VirtAddress, Value);	break;
	default:
		return AE_BAD_PARAMETER;
	} /* switch */

	mm_unmap_physical_address(__sys_kernel_addrspace, Address, Width / BITS_IN_BYTE);

	__mm_tlb_invalidate_address(VirtAddress);

	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsReadable
 * Description   : Verify that a pointer is valid for reading.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Pointer - Area to be verified.
 *                 @Length  - Size of area.
 * Return        : TRUE if readable for entire length, FALSE otherwise.
 *******************************************************************************************************/

extern BOOLEAN
AcpiOsReadable (void* Pointer, ACPI_SIZE Length)
{
	debug_printf_function_trace("Pointer=%pa,Length=%zu", Pointer, Length);
	function_precondition ( __sys_kernel_addrspace != NULL );
	return mm_physpage_check_access(mm_physpage_descriptor_of_virtual_address(__sys_kernel_addrspace, Pointer),
											  __mm_to_physpage_permissions(mm_physpage_access_Readable));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsWritable
 * Description   : Verify that a pointer is valid for writing.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Pointer - Area to be verified.
 *                 @Length  - Size of area.
 * Return        : TRUE if writable for entire length, FALSE otherwise.
 *******************************************************************************************************/

extern BOOLEAN
AcpiOsWritable (void* Pointer, ACPI_SIZE Length)
{
	debug_printf_function_trace("Pointer=%pa,Length=%zu", Pointer, Length);
	function_precondition ( __sys_kernel_addrspace != NULL );
	return mm_physpage_check_access(mm_physpage_descriptor_of_virtual_address(__sys_kernel_addrspace, Pointer),
											  __mm_to_physpage_permissions(mm_physpage_access_Writable));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsGetPhysicalAddress:
 * Description   : Translate a logical address to a physical address.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Pointer - Area to be verified.
 *                 @Length  - Size of area.
 * Return        : TRUE if writable for entire length, FALSE otherwise.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsGetPhysicalAddress(void* LogicalAddress, ACPI_PHYSICAL_ADDRESS* PhysicalAddress)
{
	debug_printf_function_trace("LogicalAddress=%p,&PhysicalAddress=%p", LogicalAddress, PhysicalAddress);
	function_precondition ( PhysicalAddress != NULL );
	function_precondition ( __sys_kernel_addrspace != NULL );
	*PhysicalAddress = mm_virtual_to_physical_address(LogicalAddress, __sys_kernel_addrspace);
	return AE_OK;
}

extern status_t
acpi_osl_memory_management_init (void)
{
	debug_printf_function_trace0();
	list_init(&__acpi_osl_addrmap_list.aml_list);
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*
early_AcpiOsMapMemory (const ACPI_PHYSICAL_ADDRESS where, const ACPI_SIZE length)
{
	debug_printf_function_trace("where=%pa,length=%zu", where, length);

	function_precondition ( length > 0 );

	unsigned int slot = 0;

	phys_addr_t region_where = where;
	size_t region_length = length;
	unsigned long refcount = 1;

	bool update = false;

	while ( slot < ACPI_MAX_TABLES ) {

		__acpi_addrmap_entry_t *const addrmap_entry = &__acpi_osl_early_addrmap_table[slot];

		if ( addrmap_entry->amle_refcount > 0 ) {
			if ( 		(where >= addrmap_entry->amle_physaddr)
					&& (where + length) <= (addrmap_entry->amle_physaddr + addrmap_entry->amle_length) )
			{
				region_where  = addrmap_entry->amle_physaddr;
				region_length = addrmap_entry->amle_length;
				refcount		  = addrmap_entry->amle_refcount + 1;
				update = true;
				break;
			} else if (		(where <= addrmap_entry->amle_physaddr + addrmap_entry->amle_length)
							&& (where + length) >= (addrmap_entry->amle_physaddr + addrmap_entry->amle_length) )
			{
				assert ( where + length >= (addrmap_entry->amle_physaddr + addrmap_entry->amle_length) );
				region_length += where + length - (addrmap_entry->amle_physaddr + addrmap_entry->amle_length);
				region_where  = addrmap_entry->amle_physaddr;
				refcount		  = addrmap_entry->amle_refcount + 1;
				update = true;
				break;
			} else if (		(where <= addrmap_entry->amle_physaddr)
							&& (where + length) >= addrmap_entry->amle_physaddr )
			{
				assert ( addrmap_entry->amle_physaddr >= where );
				region_length += addrmap_entry->amle_physaddr - where;
				region_where  = where;
				refcount		  = addrmap_entry->amle_refcount + 1;
				update = true;
				break;
			}
		}

		slot++;
	}

	if ( !update ) {
		slot = 0;
		while ( slot < ACPI_MAX_TABLES ) {
			__acpi_addrmap_entry_t *const addrmap_entry = &__acpi_osl_early_addrmap_table[slot];
			if ( addrmap_entry->amle_refcount == 0 ) break;
			slot++;
		}
	}

	if ( slot == ACPI_MAX_TABLES ) {
		boot_printf_error("ERROR: Could not map physical address %pa of size %'zu bytes: The ACPI OSL early vmap table is full.",
								where, length);
		return NULL;
	}

	const unsigned long nr_pages = divide_round_up(
		round_up(region_where + region_length, __sys_PAGE_SIZE)
			- round_down(region_where, __sys_PAGE_SIZE),
		PAGE_SIZE
	);

	__acpi_addrmap_entry_t *const addrmap_entry = &__acpi_osl_early_addrmap_table[slot];

	addrmap_entry->amle_physaddr = (phys_addr_t) ((unsigned long) region_where & ~PAGE_MASK);
	addrmap_entry->amle_length	  = nr_pages * PAGE_SIZE;
	addrmap_entry->amle_refcount = refcount;

	void* ret_p = NULL;

	/* Map the virtual address into the kernel address space. */
	status_t status =
		mm_map_physical_address_overlap(__sys_kernel_addrspace, where, length,
												  __mm_to_page_permissions(mm_page_access_Readable | mm_page_access_Writable),
												  __mm_to_page_attributes(mm_page_attribute_Protected), &ret_p);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("FAILURE: Could not map the physical address (physaddr=%pa,size=%zu) into address space ‘%s’ (%p) - %s ! ",
								 where, length, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace, _error_description(status));
		return NULL;
	}

	__mm_tlb_invalidate_address(ret_p);

	debug_printf_trace("The physical range address [%pa..%pa] (length=%zu) has been mapped to the virtual address range [%p..%p] of address space ‘%s’ (%p).",
		where, where + length - 1, length, ret_p, ret_p + length - 1, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace);

	if ( !update || mm_vpn_of_virtaddr(ret_p) <= mm_vpn_of_virtaddr(addrmap_entry->amle_virtaddr) )
		addrmap_entry->amle_virtaddr = (void *) (mm_vpn_of_virtaddr(ret_p) * PAGE_SIZE);

	debug_printf_trace("%s an entry %u (virtaddr=%p,vpn=%lu,physaddr=%pa,ppn=%lu,length=%zu,refcount=%lu) to ACPI OSL early vmap table %p.",
		update ? "Updated" : "Added", slot, addrmap_entry->amle_virtaddr, mm_vpn_of_virtaddr(addrmap_entry->amle_virtaddr),
		addrmap_entry->amle_physaddr, mm_ppn_of_physaddr(addrmap_entry->amle_physaddr),
		addrmap_entry->amle_length, addrmap_entry->amle_refcount, __acpi_osl_early_addrmap_table);

	return ret_p;
}

static void
early_AcpiOsUnmapMemory (void* where, ACPI_SIZE length)
{
	debug_printf_function_trace("where=%p,length=%zu", where, length);

	unsigned int slot = 0;

#if 0
	while ( slot < ACPI_MAX_TABLES ) {
		if ( where == __acpi_osl_early_addrmap_table[slot].amle_virtaddr ) break;
		slot++;
	}
#endif

	while ( slot < ACPI_MAX_TABLES ) {

		const __acpi_addrmap_entry_t *const addrmap_entry = &__acpi_osl_early_addrmap_table[slot];

		if ( 		(where >= addrmap_entry->amle_virtaddr)
				&& (where + length) <= (addrmap_entry->amle_virtaddr + addrmap_entry->amle_length) )
			break;

		slot++;
	}

	if ( unlikely ( slot == ACPI_MAX_TABLES ) ) {
		debug_printf_trace("WARNING: The virtual address (virtaddr=%p,length=%zu) could not be found in the ACPI OSL early vmap table %p.",
								 where, length, __acpi_osl_early_addrmap_table);
		return;
	}

	assert ( slot < array_capacity(__acpi_osl_early_addrmap_table) );
	__acpi_addrmap_entry_t *const addrmap_entry = &__acpi_osl_early_addrmap_table[slot];

	assert ( addrmap_entry->amle_refcount > 0 );

	if ( --addrmap_entry->amle_refcount > 0 )
		return;

	/* Unmap the virtual address from the kernel address space.  */
	[[maybe_unused]] status_t status =
		mm_unmap_virtual_address(__sys_kernel_addrspace, addrmap_entry->amle_virtaddr, addrmap_entry->amle_length);

	__mm_tlb_invalidate_address(addrmap_entry->amle_virtaddr);

#ifdef FUNCTION_TRACE
	if ( status == SUCCESS ) {
		debug_printf_trace("The virtual address range [%p..%p] (length=%zu) was unmapped from address space ‘%s’ (%p).",
			addrmap_entry->amle_virtaddr, addrmap_entry->amle_virtaddr + addrmap_entry->amle_length - 1,
			addrmap_entry->amle_length, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace);
	} else {
		debug_printf_trace("ERROR: Could not unmap the virtual address range [%p..%p] (length=%zu) from address space ‘%s’ (%p).",
								 addrmap_entry->amle_virtaddr, addrmap_entry->amle_virtaddr + addrmap_entry->amle_length - 1,
								 addrmap_entry->amle_length, mm_addrspace_name(__sys_kernel_addrspace), __sys_kernel_addrspace);
	}
#endif /* FUNCTION_TRACE */

	debug_printf_trace("Removed the entry %u (physaddr=%pa,virtaddr=%p,length=%zu,refcount=%lu) from the ACPI OSL early vmap table %p.",
		slot, addrmap_entry->amle_physaddr, addrmap_entry->amle_virtaddr, addrmap_entry->amle_length,
		addrmap_entry->amle_refcount, &__acpi_osl_addrmap_list);

	/* Remove the entry from the table. */
	addrmap_entry->amle_refcount = 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
