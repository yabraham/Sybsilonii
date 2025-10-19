
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/kernel_page_tables.c                                                     **
 **  Description: This code initialize and set up the kernel's own x86 MMU page tables to establ- **
 **               ish the kernel isolated and protected virtual address space.                    **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 ** The paging tables structure on 4-level PAE paging mode:                                       **
 **                                                                                               **
 **   Paging Structure        | Entry Name  | Address | Bits  | Size   | Entry Page Mapping       **
 **   ------------------------+-------------+---------+-------+--------------------------------   **
 **    PML4 table             | 4-level     | CR3     | 47:39 | 512GiB | N/A (PS must be 0)       **
 **    Page-directory-pointer | PDPTE       | PML4E   | 38:30 | 1GiB   | 1-GByte page if PS=1     **
 **    Page directory         | PDE         | PDPTE   | 29:21 | 2MiB   | 2-MByte page if PS=1     **
 **    Page table             | PTE         | PDE     | 20:12 | 4KiB   | 4-KByte page             **
 **   ------------------------+-------------+---------+-------+---------------------------------  **
 **                                                                                               **
 **  Bits [0:20] (of the physical address) are used as the page offset in a 2MiB page setting     **
 **  employed by this code.                                                                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <system/configuration.h>
#include <utilities/alignment.h>
#include <utilities/function_macros.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/mmu.h>
#include <architecture/memory-management.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/boot/boot_page_tables.h>
#include <architecture/kernel/page_tables.h>
#include <architecture/kernel/address_space.h>
#include <architecture/kernel/segments.h>
#include <architecture/kernel/tables.h>
#include <architecture/kernel/stack.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/machine/descriptors.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <memory-management.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <system/physmemzones.h>
#include <library/bitmap.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

#ifdef __x86_64__
extern __arch_x86_pml4_table_t			*const	__sys_kernel_pml4_table;
#else	/* i386 */
extern __arch_x86_page_directory_t		*const 	__sys_kernel_pgdir_table;
#endif /* __x86_64__ */

static __x86_kernel_page_table_reserve_t __x86_kernel_page_table_reserve;
extern phys_addr_t __sys_kernel_page_tables_physaddr;

#ifdef CONFIG_MACHINE_VIDEO_FRAME_BUFFER
#	ifdef CONFIG_VIDEO_FRAME_BUFFER_ADDR
#		define VIDEO_FRAME_BUFFER	CONFIG_VIDEO_FRAME_BUFFER_ADDR
#	else
#		define VIDEO_FRAME_BUFFER	0xb8000
#	endif
#endif /* CONFIG_MACHINE_VIDEO_FRAME_BUFFER */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

const char *const startup_text_start = (char *) &__startup_text_start__;
const char *const startup_text_end	 = (char *) &__startup_text_end__;

const char *const kernel_parameters_start	= (char *) &__kernel_parameters_start__;
const char *const kernel_parameters_end	= (char *) &__kernel_parameters_end__;

extern const unsigned long kernel_stack_virt_ptr;
extern const phys_addr_t kernel_stack_phys_ptr;

extern unsigned long __sys_boot_stack_virtual_pointer;
extern phys_addr_t __sys_boot_stack_physical_address;

const char *const __x86_cpu_family_specific_init_dispatch_table		 = (char *) &__cpu_family_specific_init_table_start__;
const char *const __x86_cpu_family_specific_init_endof_dispatch_table = (char *) &__cpu_family_specific_init_table_end__;
const char *const __x86_cpu_model_specific_init_dispatch_table			 = (char *) &__cpu_model_specific_init_table_start__;
const char *const __x86_cpu_model_specific_init_endof_dispatch_table	 = (char *) &__cpu_model_specific_init_table_end__;

const char *const __x86_cpu_family_specific_init_code		 = (char *) &__cpu_family_specific_init_code_start__;
const char *const __x86_cpu_family_specific_init_code_end = (char *) &__cpu_family_specific_init_code_end__;
const char *const __x86_cpu_model_specific_init_code		 = (char *) &__cpu_model_specific_init_code_start__;
const char *const __x86_cpu_model_specific_init_code_end	 = (char *) &__cpu_model_specific_init_code_end__;

const char *const __x86_cpu_family_specific_init_data		 = (char *) &__cpu_family_specific_init_data_start__;
const char *const __x86_cpu_family_specific_init_data_end = (char *) &__cpu_family_specific_init_data_end__;
const char *const __x86_cpu_model_specific_init_data		 = (char *) &__cpu_model_specific_init_data_start__;
const char *const __x86_cpu_model_specific_init_data_end	 = (char *) &__cpu_model_specific_init_data_end__;

#ifdef PLATFORM
const char *const __x86_platform_specific_init		= (char *) &__platform_specific_init_text_start__;
const char *const __x86_platform_specific_init_end	= (char *) &__platform_specific_init_text_end__
const char *const __x86_platform_specific_data		= (char *) &__platform_specific_init_data_start__;
const char *const __x86_platform_specific_data_end	= (char *) &__platform_specific_init_data_end__;
#endif

static inline unsigned long __arch_x86_segment_perms_attribs_to_x86_flags (mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_setup_virtual_memory_map
 * -----------------------------------------------------------------------------------------------------
 * Description   : Install all kernel pages and set up its virtual address space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : None.
 *******************************************************************************************************/

extern status_t
__arch_x86_setup_virtual_memory_map (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	memset(&__x86_kernel_page_table_reserve, 0, sizeof(__x86_kernel_page_table_reserve));	/* paranoia... */

	__x86_kernel_page_table_reserve.pgtbls_array	= __arch_x86_kernel_page_tables;
	__x86_kernel_page_table_reserve.nr_pgtables	= array_capacity(__arch_x86_kernel_page_tables);

	/* initialize the boot-time kernel page table allocator.
	 */
	status_t status =
		__x86_init_boot_page_table_allocator(&__x86_kernel_page_table_reserve.allocator);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	static_bitmap_init(&__x86_kernel_page_table_reserve.pgtblfl_bitmap);
	bitmap_set_all_bits(&__x86_kernel_page_table_reserve.pgtblfl_bitmap);

#ifdef __x86_64__
	/* The first table is reserved for the PML4 table */
	bitmap_clear_bit(&__x86_kernel_page_table_reserve.pgtblfl_bitmap, 0);
	__x86_kernel_page_table_reserve.nr_pgtables--;
	__x86_kernel_page_table_reserve.alloc_bitidx_hint = 1;
#endif /* __x86_64__ */

	__sys_boot_stack_virtual_pointer	= kernel_stack_virt_ptr;
	__sys_boot_stack_physical_address = kernel_stack_phys_ptr;

	__mm_percpu(__sys_kernel_percpu_stack_pointers_top, __sys_boot_cpu_index) = (unsigned long *) (__sys_boot_stack_virtual_pointer + sizeof(__arch_x86_kernel_stack_t));
	__mm_percpu(__sys_kernel_percpu_stack_pointers_bottom, __sys_boot_cpu_index) = (unsigned long *) __sys_boot_stack_virtual_pointer;

	/* ________________________________________________________________________________
	 * Kernel image segment (text+data+stack) -- NOT MAPPED!
	 * (Used mainly for MP bootstrap during Application Processors (APs) bring up)
	 */

	{
		function_precondition ( __sys_kernel_image_segment != NULL );
		size_t image_size = __sys_kernel_image_segment->seg_address.virtual.end.address - __sys_kernel_image_segment->seg_address.virtual.base.address;

		__sys_kernel_image_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_image_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_image_segment->seg_address.physical.end.address = __sys_kernel_image_segment->seg_address.physical.base.address + image_size - 1;
	}

	/* _________________________________________________________________________
	 * Text segment
	 */

	{
		function_precondition ( __sys_kernel_text_segment != NULL );
		const size_t text_size = __sys_kernel_text_segment->seg_address.virtual.end.address - __sys_kernel_text_segment->seg_address.virtual.base.address;

		__sys_kernel_text_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_text_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_text_segment->seg_address.physical.end.address = __sys_kernel_text_segment->seg_address.physical.base.address + text_size - 1;
	}

	/* _________________________________________________________________________
	 * Data segment
	 */

	{
		function_precondition ( __sys_kernel_data_segment != NULL );
		const size_t data_size = __sys_kernel_data_segment->seg_address.virtual.end.address - __sys_kernel_data_segment->seg_address.virtual.base.address;

		__sys_kernel_data_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_data_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_data_segment->seg_address.physical.end.address = __sys_kernel_data_segment->seg_address.physical.base.address + data_size - 1;
	}

	/* _________________________________________________________________________
	 * Kernel's exported mode and context switch code segment
	 */
	{
		function_precondition ( __sys_kernel_core_text_segment != NULL );
		const size_t image_size = __sys_kernel_core_text_segment->seg_address.virtual.end.address - __sys_kernel_core_text_segment->seg_address.virtual.base.address;
		__sys_kernel_core_text_segment->seg_address.physical.base.address = mm_virt_to_phys_addr(__sys_kernel_core_text_segment->seg_address.virtual.base.address);
		__sys_kernel_core_text_segment->seg_address.physical.end.address = __sys_kernel_core_text_segment->seg_address.physical.base.address + image_size - 1;
	}

	/* _________________________________________________________________________
	 * Kernel's exported mode and context switch data segment
	 */
	{
		function_precondition ( __sys_kernel_core_data_segment != NULL );
		const size_t image_size = __sys_kernel_core_data_segment->seg_address.virtual.end.address - __sys_kernel_core_data_segment->seg_address.virtual.base.address;
		__sys_kernel_core_data_segment->seg_address.physical.base.address = mm_virt_to_phys_addr(__sys_kernel_core_data_segment->seg_address.virtual.base.address);
		__sys_kernel_core_data_segment->seg_address.physical.end.address = __sys_kernel_core_data_segment->seg_address.physical.base.address + image_size - 1;
	}

	/* _________________________________________________________________________
	 * Exported library text segment
	 */
	{
		function_precondition ( __sys_kernel_library_text_segment != NULL );
		const size_t lib_text_size = __sys_kernel_library_text_segment->seg_address.virtual.end.address - __sys_kernel_library_text_segment->seg_address.virtual.base.address;

		__sys_kernel_library_text_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_library_text_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_library_text_segment->seg_address.physical.end.address = __sys_kernel_library_text_segment->seg_address.physical.base.address + lib_text_size - 1;
	}

	/* _________________________________________________________________________
	 * Exported library data segment
	 */
	{
		function_precondition ( __sys_kernel_library_data_segment != NULL );
		const size_t lib_data_size = __sys_kernel_library_data_segment->seg_address.virtual.end.address - __sys_kernel_library_data_segment->seg_address.virtual.base.address;

		__sys_kernel_library_data_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_library_data_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_library_data_segment->seg_address.physical.end.address = __sys_kernel_library_data_segment->seg_address.physical.base.address + lib_data_size - 1;
	}

	/* _________________________________________________________________________
	 * Execption handlers segment
	 */
	{
		function_precondition ( __sys_kernel_exceptions_text_segment != NULL );
		const size_t exception_text_size = __sys_kernel_exceptions_text_segment->seg_address.virtual.end.address - __sys_kernel_exceptions_text_segment->seg_address.virtual.base.address;

		__sys_kernel_exceptions_text_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_exceptions_text_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_exceptions_text_segment->seg_address.physical.end.address = __sys_kernel_exceptions_text_segment->seg_address.physical.base.address + exception_text_size - 1;
	}

	/* _________________________________________________________________________
	 * Execption data segment
	 */
	{
		function_precondition ( __sys_kernel_exceptions_data_segment != NULL );
		const size_t exception_data_size = __sys_kernel_exceptions_data_segment->seg_address.virtual.end.address - __sys_kernel_exceptions_data_segment->seg_address.virtual.base.address;

		__sys_kernel_exceptions_data_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_exceptions_data_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_exceptions_data_segment->seg_address.physical.end.address = __sys_kernel_exceptions_data_segment->seg_address.physical.base.address + exception_data_size - 1;
	}

	/* _________________________________________________________________________
	 * Interrupts handlers segment
	 */
	{
		function_precondition ( __sys_kernel_interrupts_text_segment != NULL );
		const size_t intr_text_size = __sys_kernel_interrupts_text_segment->seg_address.virtual.end.address - __sys_kernel_interrupts_text_segment->seg_address.virtual.base.address;

		__sys_kernel_interrupts_text_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_interrupts_text_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_interrupts_text_segment->seg_address.physical.end.address = __sys_kernel_interrupts_text_segment->seg_address.physical.base.address + intr_text_size - 1;
	}

	/* _________________________________________________________________________
	 * Interrupts data segment
	 */
	{
		function_precondition ( __sys_kernel_interrupts_data_segment != NULL );
		const size_t intr_data_size = __sys_kernel_interrupts_data_segment->seg_address.virtual.end.address - __sys_kernel_interrupts_data_segment->seg_address.virtual.base.address;

		__sys_kernel_interrupts_data_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_interrupts_data_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_interrupts_data_segment->seg_address.physical.end.address = __sys_kernel_interrupts_data_segment->seg_address.physical.base.address + intr_data_size - 1;
	}

	/* _________________________________________________________________________
	 * Syscalls handlers segment
	 */
	{
		function_precondition ( __sys_kernel_syscalls_text_segment != NULL );
		const size_t syscall_text_size = __sys_kernel_syscalls_text_segment->seg_address.virtual.end.address - __sys_kernel_syscalls_text_segment->seg_address.virtual.base.address;

		__sys_kernel_syscalls_text_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_syscalls_text_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_syscalls_text_segment->seg_address.physical.end.address = __sys_kernel_syscalls_text_segment->seg_address.physical.base.address + syscall_text_size - 1;
	}

	/* _________________________________________________________________________
	 * Syscalls data segment
	 */
	{
		function_precondition ( __sys_kernel_syscalls_data_segment != NULL );
		const size_t syscall_data_size = __sys_kernel_syscalls_data_segment->seg_address.virtual.end.address - __sys_kernel_syscalls_data_segment->seg_address.virtual.base.address;

		__sys_kernel_syscalls_data_segment->seg_address.physical.base.address = (phys_addr_t) START_PHYSADDR
				+ (__sys_kernel_syscalls_data_segment->seg_address.virtual.base.address - (virt_addr_t) &__system_image_start__);
		__sys_kernel_syscalls_data_segment->seg_address.physical.end.address = __sys_kernel_syscalls_data_segment->seg_address.physical.base.address + syscall_data_size - 1;
	}

	function_precondition ( __sys_boot_stack_virtual_pointer != 0 );

	debug_printf_trace("Text segment: Virtual [%p, %p] -> Physical [%pa, %pa].",
		__sys_kernel_text_segment->seg_address.virtual.base.address, __sys_kernel_text_segment->seg_address.virtual.end.address,
		__sys_kernel_text_segment->seg_address.physical.base.address, __sys_kernel_text_segment->seg_address.physical.end.address);

	debug_printf_trace("Data segment: Virtual [%p, %p] -> Physical [%pa, %pa].",
		__sys_kernel_data_segment->seg_address.virtual.base.address, __sys_kernel_data_segment->seg_address.virtual.end.address,
		__sys_kernel_data_segment->seg_address.physical.base.address, __sys_kernel_data_segment->seg_address.physical.end.address);

	debug_printf_trace("Stack segment: Virtual [%p, %p] -> Physical [%pa, %pa].",
		__sys_boot_stack_virtual_pointer, __sys_boot_stack_virtual_pointer + CONFIG_KERNEL_BOOT_STACK_SIZE,
		__sys_boot_stack_physical_address, __sys_boot_stack_physical_address + CONFIG_KERNEL_BOOT_STACK_SIZE);

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_establish_kernel_address_space
 * -----------------------------------------------------------------------------------------------------
 * Description   : Called by the generic kernel startup code to perform any architecture-specific init
 *                 for establishing the kernel address space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : Status.
 *******************************************************************************************************/

extern status_t
__arch_x86_establish_kernel_address_space (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	function_precondition ( __sys_kernel_text_segment != NULL );
	function_precondition ( __sys_kernel_data_segment != NULL );
#ifdef CONFIG_KERNEL_SYMBOLS
	function_precondition ( __kernel_symbols_table != NULL );
#endif /* CONFIG_KERNEL_SYMBOLS */

	function_precondition ( ((unsigned long) __sys_kernel_text_segment->seg_address.virtual.base.address & PAGE_MASK) == 0 );
	function_precondition ( ((unsigned long) __sys_kernel_data_segment->seg_address.virtual.base.address & PAGE_MASK) == 0 );
	function_precondition ( ((unsigned long) __sys_boot_stack_virtual_pointer & PAGE_MASK) == 0 );

#ifdef CONFIG_KERNEL_SYMBOLS
	function_precondition ( ((unsigned long) __kernel_symbols_table & PAGE_MASK) == 0);
#endif /* CONFIG_KERNEL_SYMBOLS */

	debug_printf_trace("system image starts at physical addr %pa.", START_PHYSADDR);
	debug_printf_trace("system image ends at physical addr %pa.",
		START_PHYSADDR + (phys_addr_t)((char *)&__system_image_end__ - (char *)&__system_image_start__));
	debug_printf_trace("system image starts at virtual addr %p.", &__system_image_start__);
	debug_printf_trace("system image ends at virtual addr %p.", &__system_image_end__);

	memset(__arch_x86_kernel_page_tables, 0, sizeof(__arch_x86_kernel_page_tables));

	address_space_t *const kern_addrspace = upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace);

	kern_addrspace->as_page_tables.pgtab_pointer = __arch_x86_kernel_page_tables;
	kern_addrspace->as_page_tables.pgtab_allocator = (mm_page_table_allocator_t *) &__x86_kernel_page_table_reserve;

	debug_printf_trace("system page tables is at virtual addr %p (initial size is %lu bytes).",
		kern_addrspace->as_page_tables.pgtab_pointer, sizeof(__arch_x86_kernel_page_tables));

	debug_printf_trace("system page tables is at physical addr %p.", __x86_mm_virt_to_phys_addr(kern_addrspace->as_page_tables.pgtab_pointer));
	debug_printf_trace("system page tables reserve has %u free page tables.", __x86_kernel_page_table_reserve.nr_pgtables);

	const phys_addr_t kern_pgtables_phys =
		__x86_mm_virt_to_phys_addr(kern_addrspace->as_page_tables.pgtab_pointer)
		& ~(__arch_x86_CR3_PWT | __arch_x86_CR3_PCD);

	unsigned long startup_virt = 0;
	size_t startup_size = 0;

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		/* ________________________________________________________________________________________________________
		 * Map the kernel's code and read-only (.text + .rodata) pages into the kernel virtual address space.
		 */
		{
			const virt_addr_t text_virt = __sys_kernel_text_segment->seg_address.virtual.base.address;
			const size_t text_size		 = __sys_kernel_text_segment->seg_address.virtual.end.address -
														__sys_kernel_text_segment->seg_address.virtual.base.address;
			const phys_addr_t text_phys = __sys_kernel_text_segment->seg_address.physical.base.address;

			const unsigned long text_flags =
				__arch_x86_segment_perms_attribs_to_x86_flags(__sys_kernel_text_segment->seg_permissions,
																			 __sys_kernel_text_segment->seg_attributes) | PG_F_G | PG_F_X | PG_F_RO | PG_F_V;

			assert ( text_flags == (PG_F_RO | PG_F_X | PG_F_G | PG_F_V) );

			debug_printf_trace("kernel text: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size=%zu.",
				text_virt, text_virt + text_size - 1, text_phys, text_phys + text_size - 1, text_flags, text_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, text_virt, text_phys, text_size, text_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel's data (.data + .bss) pages into the kernel virtual address space.
		 */
		{
			const virt_addr_t data_virt = __sys_kernel_data_segment->seg_address.virtual.base.address;
			const size_t data_size		 = __sys_kernel_data_segment->seg_address.virtual.end.address -
														__sys_kernel_data_segment->seg_address.virtual.base.address;
			const phys_addr_t data_phys = __sys_kernel_data_segment->seg_address.physical.base.address;

			const unsigned long data_flags =
				__arch_x86_segment_perms_attribs_to_x86_flags(__sys_kernel_data_segment->seg_permissions,
																			 __sys_kernel_data_segment->seg_attributes) | PG_F_G | PG_F_V;

			assert ( data_flags == (PG_F_RW | PG_F_NX | PG_F_G | PG_F_V) );

			debug_printf_trace("kernel data: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size=%zu.",
				data_virt, data_virt + data_size - 1, data_phys, data_phys + data_size - 1, data_flags, data_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, data_virt, data_phys, data_size, data_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel exception handlers and setup code into the kernel virtual address space.
		 */
		{
			const phys_addr_t exceptions_code_phys		= (phys_addr_t) START_PHYSADDR + (__kernel_exceptions_code_start - (char *) &__system_image_start__);
			const unsigned long exceptions_code_virt	= (unsigned long) __kernel_exceptions_code_start;
			const unsigned long exceptions_code_size	= (unsigned long) (__kernel_exceptions_code_end - __kernel_exceptions_code_start);
			const unsigned long exceptions_code_flags = PG_F_RO | PG_F_X | PG_F_G | PG_F_V;

			debug_printf_trace("kernel exceptions code: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size: %zu.",
				exceptions_code_virt, exceptions_code_virt + exceptions_code_size - 1,
				exceptions_code_phys, exceptions_code_phys + exceptions_code_size - 1, exceptions_code_flags, exceptions_code_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, exceptions_code_virt, exceptions_code_phys, exceptions_code_size, exceptions_code_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel interrupt handlers and setup code into the kernel virtual address space.
		 */
		{
			const phys_addr_t interrupts_code_phys		= (phys_addr_t) START_PHYSADDR + (__kernel_interrupts_code_start - (char *) &__system_image_start__);
			const unsigned long interrupts_code_virt	= (unsigned long) __kernel_interrupts_code_start;
			const unsigned long interrupts_code_size	= (unsigned long) (__kernel_interrupts_code_end - __kernel_interrupts_code_start);
			const unsigned long interrupts_code_flags	= PG_F_RO | PG_F_X | PG_F_G | PG_F_V;

			debug_printf_trace("kernel interrupts code: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size: %zu.",
				interrupts_code_virt, interrupts_code_virt + interrupts_code_size - 1,
				interrupts_code_phys, interrupts_code_phys + interrupts_code_size - 1, interrupts_code_flags, interrupts_code_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, interrupts_code_virt, interrupts_code_phys, interrupts_code_size, interrupts_code_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel system call handlers and setup code into the kernel virtual address space.
		 */
		{
			const phys_addr_t syscalls_code_phys	 = (phys_addr_t) START_PHYSADDR + (__kernel_syscalls_code_start - (char *) &__system_image_start__);
			const unsigned long syscalls_code_virt	 = (unsigned long) __kernel_syscalls_code_start;
			const unsigned long syscalls_code_size	 = (unsigned long) (__kernel_syscalls_code_end - __kernel_syscalls_code_start);
			const unsigned long syscalls_code_flags = PG_F_RO | PG_F_X | PG_F_G | PG_F_V;

			debug_printf_trace("kernel syscalls code: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size: %zu.",
				syscalls_code_virt, syscalls_code_virt + syscalls_code_size - 1,
				syscalls_code_phys, syscalls_code_phys + syscalls_code_size - 1, syscalls_code_flags, syscalls_code_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, syscalls_code_virt, syscalls_code_phys, syscalls_code_size, syscalls_code_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel's mode switch entry and exit code as well as read-only (.core.text + .core.rodata) pages into the kernel virtual address space.
		 */
		{
			const virt_addr_t core_text_virt	= __sys_kernel_core_text_segment->seg_address.virtual.base.address;
			const size_t core_text_size		= __sys_kernel_core_text_segment->seg_address.virtual.end.address -
																__sys_kernel_core_text_segment->seg_address.virtual.base.address;
			const phys_addr_t core_text_phys	= __sys_kernel_core_text_segment->seg_address.physical.base.address;

			const unsigned long core_text_flags =
				__arch_x86_segment_perms_attribs_to_x86_flags(__sys_kernel_core_text_segment->seg_permissions,
																			 __sys_kernel_core_text_segment->seg_attributes) | PG_F_G | PG_F_X | PG_F_RO | PG_F_V;

			assert ( core_text_flags == (PG_F_RO | PG_F_X | PG_F_G | PG_F_V) );

			debug_printf_trace("kernel core text: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size=%zu.",
				core_text_virt, core_text_virt + core_text_size - 1, core_text_phys, core_text_phys + core_text_size - 1, core_text_flags, core_text_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, core_text_virt, core_text_phys, core_text_size, core_text_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel's mode switch entry and exit data (.core.data + .core.bss) pages into the kernel virtual address space.
		 */
		{
			const virt_addr_t core_data_virt	= __sys_kernel_core_data_segment->seg_address.virtual.base.address;
			const size_t core_data_size		= __sys_kernel_core_data_segment->seg_address.virtual.end.address -
															__sys_kernel_core_data_segment->seg_address.virtual.base.address;
			const phys_addr_t core_data_phys	= __sys_kernel_core_data_segment->seg_address.physical.base.address;

			const unsigned long core_data_flags =
				__arch_x86_segment_perms_attribs_to_x86_flags(__sys_kernel_core_data_segment->seg_permissions,
																			 __sys_kernel_core_data_segment->seg_attributes) | PG_F_G | PG_F_V;

			assert ( core_data_flags == (PG_F_RW | PG_F_NX | PG_F_G | PG_F_V) );

			debug_printf_trace("kernel core data: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size: %zu.",
				core_data_virt, core_data_virt + core_data_size - 1, core_data_phys, core_data_phys + core_data_size - 1, core_data_flags, core_data_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, core_data_virt, core_data_phys, core_data_size, core_data_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel's exported library code and read-only (.library.text + .library.rodata) pages into the kernel virtual address space.
		 */
		{
			const virt_addr_t text_virt = __sys_kernel_library_text_segment->seg_address.virtual.base.address;
			const size_t text_size		 = __sys_kernel_library_text_segment->seg_address.virtual.end.address -
														__sys_kernel_library_text_segment->seg_address.virtual.base.address;
			const phys_addr_t text_phys = __sys_kernel_library_text_segment->seg_address.physical.base.address;

			const unsigned long text_flags =
				__arch_x86_segment_perms_attribs_to_x86_flags(__sys_kernel_library_text_segment->seg_permissions,
																			 __sys_kernel_library_text_segment->seg_attributes) | PG_F_G | PG_F_X | PG_F_RO | PG_F_V;

			assert ( text_flags == (PG_F_RO | PG_F_X | PG_F_G | PG_F_V) );

			debug_printf_trace("kernel library text: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size=%zu.",
				text_virt, text_virt + text_size - 1, text_phys, text_phys + text_size - 1, text_flags, text_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, text_virt, text_phys, text_size, text_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel's exported library data (.data + .bss) pages into the kernel virtual address space.
		 */
		{
			const virt_addr_t data_virt = __sys_kernel_library_data_segment->seg_address.virtual.base.address;
			const size_t data_size		 = __sys_kernel_library_data_segment->seg_address.virtual.end.address -
														__sys_kernel_library_data_segment->seg_address.virtual.base.address;
			const phys_addr_t data_phys = __sys_kernel_library_data_segment->seg_address.physical.base.address;

			const unsigned long data_flags =
				__arch_x86_segment_perms_attribs_to_x86_flags(__sys_kernel_library_data_segment->seg_permissions,
																			 __sys_kernel_library_data_segment->seg_attributes) | PG_F_G | PG_F_V;

			assert ( data_flags == (PG_F_RW | PG_F_NX | PG_F_G | PG_F_V) );

			debug_printf_trace("kernel library data: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size=%zu.",
				data_virt, data_virt + data_size - 1, data_phys, data_phys + data_size - 1, data_flags, data_size);

			status = __arch_x86_map_virtual_address(kern_addrspace, data_virt, data_phys, data_size, data_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel stack unwind information into the kernel virtual address space (if available).
		 */
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
		{
			const phys_addr_t kstackunwinfo_phys	= (phys_addr_t) START_PHYSADDR + (__kernel_stack_unwind_info - (char *) &__system_image_start__);
			const unsigned long kstackunwinfo_virt	= (unsigned long) __kernel_stack_unwind_info;
			const unsigned long kstackunwinfo_size	= (unsigned long) (__kernel_stack_unwind_info_end - __kernel_stack_unwind_info);

			debug_printf_trace("kernel stack unwind info: virt: [%p..%p] -> phys: [%pa..%pa].",
				kstackunwinfo_virt, kstackunwinfo_virt + kstackunwinfo_size - 1, kstackunwinfo_phys,
				kstackunwinfo_phys + kstackunwinfo_size - 1);

			if ( kstackunwinfo_size > 0 )
				status = __arch_x86_map_virtual_address(kern_addrspace, kstackunwinfo_virt, kstackunwinfo_phys, kstackunwinfo_size, PG_F_RO | PG_F_G | PG_F_V);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */

		/* ________________________________________________________________________________________________________
		 * Map the kernel symbols table into the kernel virtual address space (if available).
		 */
#ifdef CONFIG_KERNEL_SYMBOLS
		{
			const phys_addr_t ksymstab_phys	 = (phys_addr_t) START_PHYSADDR + (__kernel_symbols_table - (char *) &__system_image_start__);
			const unsigned long ksymstab_virt = (unsigned long) __kernel_symbols_table;
			const unsigned long ksymstab_size = (unsigned long) (__kernel_symbols_table_end - __kernel_symbols_table);

			debug_printf_trace("kernel symbols table: virt: [%p..%p] -> phys: [%pa..%pa].",
				ksymstab_virt, ksymstab_virt + ksymstab_size - 1, ksymstab_phys, ksymstab_phys + ksymstab_size - 1);

			if ( ksymstab_size > 0 )
				status = __arch_x86_map_virtual_address(kern_addrspace, ksymstab_virt, ksymstab_phys, ksymstab_size, PG_F_RO | PG_F_G | PG_F_V);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}
#endif /* CONFIG_KERNEL_SYMBOLS */

		/* ________________________________________________________________________________________________________
		 * Map the kernel initialization code (if exist) into the kernel virtual address space.
		 */
		{
			const phys_addr_t init_code_phys		= (phys_addr_t) START_PHYSADDR + (__kernel_init_code_start - (char *) &__system_image_start__);
			const unsigned long init_code_virt	= (unsigned long) __kernel_init_code_start;
			const unsigned long init_code_size	= (unsigned long) (__kernel_init_code_end - __kernel_init_code_start);
			const unsigned long init_code_flags	= PG_F_RO | PG_F_X | PG_F_V;

			if ( init_code_size > 1 ) {

				debug_printf_trace("kernel initialization text: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size: %zu.",
					init_code_virt, init_code_virt + init_code_size - 1, init_code_phys, init_code_phys + init_code_size - 1, init_code_flags, init_code_size);

				status = __arch_x86_map_virtual_address(kern_addrspace, init_code_virt, init_code_phys, init_code_size, init_code_flags);

				if ( unlikely ( status != SUCCESS ) )
					break;
			}
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel initialization data (if exist) into the kernel virtual address space.
		 */
		{
			const phys_addr_t init_data_phys		= (phys_addr_t) START_PHYSADDR + (__kernel_init_data_start - (char *) &__system_image_start__);
			const unsigned long init_data_virt	= (unsigned long) __kernel_init_data_start;
			const unsigned long init_data_size	= (unsigned long) (__kernel_init_data_end - __kernel_init_data_start);
			const unsigned long init_data_flags	= PG_F_RW | PG_F_V;

			if ( init_data_size > 1 ) {

				debug_printf_trace("kernel initialization data: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx], size: %zu.",
					init_data_virt, init_data_virt + init_data_size - 1, init_data_phys, init_data_phys + init_data_size - 1, init_data_flags, init_data_size);

				status = __arch_x86_map_virtual_address(kern_addrspace, init_data_virt, init_data_phys, init_data_size, init_data_flags);

				if ( unlikely ( status != SUCCESS ) )
					break;
			}
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel debugging information tables into the kernel virtual address space (if available).
		 */
#if 0
#ifdef CONFIG_KERNEL_DEBUGGING
		{
			const phys_addr_t kdbginfo_phys	 = (phys_addr_t) START_PHYSADDR + ((char *) &__kernel_debugging_information_start__ - (char *) &__system_image_start__);
			const unsigned long kdbginfo_virt = (unsigned long) &__kernel_debugging_information_start__;
			const unsigned long kdbginfo_size = (char *) &__kernel_debugging_information_end__ - (char *) &__kernel_debugging_information_start__;

			debug_printf_trace("kernel debugging information: virt: [%p..%p] -> phys: [%pa..%pa].",
				kdbginfo_virt, kdbginfo_virt + kdbginfo_size - 1, kdbginfo_phys, kdbginfo_phys + kdbginfo_size - 1);

			if ( kdbginfo_size > 0 )	/* TODO: FIX THE PROBLEM OF WRONG KGDB SIZE CALCULATION! */
				status = __arch_x86_map_virtual_address(kern_addrspace, kdbginfo_virt, kdbginfo_phys, kdbginfo_size,
																	 PG_F_RO | PG_F_G | PG_F_V);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}
#endif /* CONFIG_KERNEL_DEBUGGING */
#endif

		/* ________________________________________________________________________________________________________
		 * Map the kernel parameters block into the kernel virtual address space.
		 * (Will be discarded later after boot completes)
		 */
		{
			const phys_addr_t parameters_block_phys	= (phys_addr_t) START_PHYSADDR + (kernel_parameters_start - (char *) &__system_image_start__);
			const unsigned long parameters_block_virt	= (unsigned long) kernel_parameters_start;
			const unsigned long parameters_block_size	= (unsigned long) (kernel_parameters_end - kernel_parameters_start);

			debug_printf_trace("kernel parameters block: virt: [%p..%p] -> phys: [%pa..%pa].",
				parameters_block_virt, parameters_block_virt + parameters_block_size - 1,
				parameters_block_phys, parameters_block_phys + parameters_block_size - 1);

			status = __arch_x86_map_virtual_address(kern_addrspace, parameters_block_virt, parameters_block_phys, parameters_block_size,
																 PG_F_RW | PG_F_NX | PG_F_V);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the startup code pages (for the startup code's GDT) into the kernel virtual address space.
		 * (Will be discarded later after boot completes)
		 */
		{
			const phys_addr_t startup_phys = (phys_addr_t) START_PHYSADDR + (startup_text_start - (char *) &__system_image_start__);

			startup_virt = (unsigned long) startup_text_start;
			startup_size = (unsigned long) (startup_text_end - startup_text_start + 1);

			debug_printf_trace("kernel startup code: virt: [%p..%p] -> phys: [%pa..%pa].",
				startup_virt, startup_virt + startup_size - 1, startup_phys, startup_phys + startup_size - 1);

			status = __arch_x86_map_virtual_address(kern_addrspace, startup_virt, startup_phys, startup_size, PG_F_RW | PG_F_V);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}

		/* ________________________________________________________________________________________________________
		 * Map the kernel's boot stack and guard pages into the kernel virtual address space.
		 */
		{
			const unsigned long stack_virt  = __sys_boot_stack_virtual_pointer;
			const size_t stack_size			  = CONFIG_KERNEL_BOOT_STACK_SIZE;
			const phys_addr_t stack_phys	  = __sys_boot_stack_physical_address;
			const unsigned long stack_flags = PG_F_RW | PG_F_NX | PG_F_V;

			debug_printf_trace("__sys_boot_stack_physical_address=0x%lx.", __sys_boot_stack_physical_address);
			debug_printf_trace("__sys_boot_stack_virtual_pointer=0x%lx.", __sys_boot_stack_virtual_pointer);
			debug_printf_trace("kernel stack: virt: [%p..%p] -> phys: [%pa..%pa], flags: [0x%lx].",
				stack_virt, stack_virt + stack_size - 1, stack_phys, stack_phys + stack_size - 1, stack_flags);

			status = __arch_x86_map_virtual_address(kern_addrspace, stack_virt, stack_phys, stack_size, stack_flags);

			if ( unlikely ( status != SUCCESS ) )
				break;

			/*
			 * Set up the stack's top and bottom guard pages.
			 */
			{
				const unsigned long stack_end_virt			  = __sys_boot_stack_virtual_pointer + CONFIG_KERNEL_BOOT_STACK_SIZE;
				const unsigned long stack_guard_top_virt	  = align_down_to(stack_virt - PAGE_SIZE, PAGE_SIZE);
				const unsigned long stack_guard_bottom_virt = align_up_to(stack_end_virt, PAGE_SIZE);

				debug_printf_trace("kernel_stack_guard_virt_top=0x%lx.", stack_guard_top_virt);
				debug_printf_trace("kernel_stack_guard_virt_bottom=0x%lx.", stack_guard_bottom_virt);

				status = __arch_x86_unmap_virtual_address(kern_addrspace, stack_guard_top_virt, PAGE_SIZE);
				if ( unlikely ( status != SUCCESS ) )
					break;

				status = __arch_x86_unmap_virtual_address(kern_addrspace, stack_guard_bottom_virt, PAGE_SIZE);
				if ( unlikely ( status != SUCCESS ) )
					break;
			}
		}

#if 0
		/* ________________________________________________________________________________________________________
		 * Map in the kernel virtual mapping area.
		 */
		{
			const phys_addr_t kvmap_phys	 = (phys_addr_t) START_PHYSADDR + (__kernel_vmap_addrspace - (char *) &__system_image_start__);
			const unsigned long kvmap_virt = (unsigned long) __kernel_vmap_addrspace;
			const unsigned long kvmap_size = Size_32MiB;

			debug_printf_trace("kernel virtual mapping area: virt: [%p..%p] -> phys: [%pa..%pa].",
				kvmap_virt, kvmap_virt + kvmap_size - 1, kvmap_phys, kvmap_phys + kvmap_size - 1);

			status = __arch_x86_map_virtual_address(kern_addrspace, kvmap_virt, kvmap_phys, kvmap_size, PG_F_RW | PG_F_NX | PG_F_V);

			if ( unlikely ( status != SUCCESS ) )
				break;
		}
#endif

#ifdef CONFIG_MACHINE_VIDEO_FRAME_BUFFER
		/* Map the video frame buffer into the kernel virtual address space */
		const phys_addr_t framebuffer = VIDEO_FRAME_BUFFER;

		status = __arch_x86_map_virtual_address(kern_addrspace, framebuffer, framebuffer, PAGE_SIZE, PG_F_RW | PG_F_NX | PG_F_V);

		if ( unlikely(status != SUCCESS) )
			break;
#endif /* CONFIG_MACHINE_VIDEO_FRAME_BUFFER */

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf_error("ERROR: Could not set up the kernel address space: %s.", _error_description(status));
		return status;
	}

	/* __________________________________________________________________________________________________________
	 * Load the the page tables into the CR3 register to make the kernel virtual address space effective.
	 */

	__sys_kernel_page_tables_physaddr = kern_pgtables_phys;
	kern_addrspace->as_page_tables.pgtab_physical_address = __sys_kernel_page_tables_physaddr;

	debug_printf_trace("Loading the kernel page tables at (virt=%p,phys=%pa)...",
		__arch_x86_kernel_page_tables, __sys_kernel_page_tables_physaddr);

	__arch_x86_load_page_tables(__sys_kernel_page_tables_physaddr);

	debug_printf_trace("Successfuly loaded the kernel page tables at (virt=%p,phys=%pa).",
		__arch_x86_kernel_page_tables, __sys_kernel_page_tables_physaddr);

	/*
	 * Copy the startup code's GDT to the kernel's GDT, (re)load it and discard the startup's GDT segment.
	 */

	__arch_x86_kernel_gdt_pointer =
		__arch_x86_create_gdt_descriptor_pointer((uint64_t) __arch_x86_kernel_gdt_table, sizeof(__arch_x86_kernel_gdt_table));

	__arch_x86_load_gdt(&__arch_x86_kernel_gdt_pointer);
	kern_addrspace->as_arch_addrspace_context.gdt_descriptor_pointer = &__arch_x86_kernel_gdt_pointer;

	/* discard the old (startup's) GDT */
	memset((void *) startup_virt, 0, startup_size);
	__arch_x86_unmap_virtual_address(kern_addrspace, startup_virt, startup_size);

	__arch_x86_flush_tlb_globally();

	/*
	 * Clear .bss sections as per the C standard (and running environment expectations...)
	 * NOTE: The kernel main .bss section has already been cleared by the boot init code in
	 *       the init/ subdirectory by either `kernel_lm64bit_entry.S' or `kernel_pm32bit_entry.S' */

	extern unsigned long __kernel_core_bss_start__,			__kernel_core_bss_end__;
	extern unsigned long __kernel_library_bss_start__,		__kernel_library_bss_end__;
	extern unsigned long __kernel_frameworks_bss_start__,	__kernel_frameworks_bss_end__;
	extern unsigned long __kernel_subsystems_bss_start__,	__kernel_subsystems_bss_end__;
	extern unsigned long __kernel_drivers_bss_start__,		__kernel_drivers_bss_end__;

	memset((char *) &__kernel_core_bss_start__,		  0, (char *) &__kernel_core_bss_end__			- (char *) &__kernel_core_bss_start__);
	memset((char *) &__kernel_library_bss_start__,	  0, (char *) &__kernel_library_bss_end__		- (char *) &__kernel_library_bss_start__);
	memset((char *) &__kernel_frameworks_bss_start__, 0, (char *) &__kernel_frameworks_bss_end__ - (char *) &__kernel_frameworks_bss_start__);
	memset((char *) &__kernel_subsystems_bss_start__, 0, (char *) &__kernel_subsystems_bss_end__ - (char *) &__kernel_subsystems_bss_start__);
	memset((char *) &__kernel_drivers_bss_start__,	  0, (char *) &__kernel_drivers_bss_end__		- (char *) &__kernel_drivers_bss_start__);

	return SUCCESS;
}

static inline unsigned long
__arch_x86_segment_perms_attribs_to_x86_flags (mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes)
{
	debug_printf_function_trace("permissions=0x%lx,attributes=0x%lx", permissions, attributes);

	unsigned long flags = 0;

	if ( __mm_segment_permissions_has_permissions_mask(permissions, mm_segment_access_Writable) )		flags |= PG_F_RW;
	else if ( __mm_segment_permissions_has_permissions_mask(permissions, mm_segment_access_Readable) )	flags |= PG_F_RO;
	if ( !(__mm_segment_permissions_has_permissions_mask(permissions, mm_segment_access_Executable)) )	flags |= PG_F_NX;

	if ( __mm_segment_attributes_has_attributes_mask(attributes, mm_segment_attribute_Uncached) )		flags |= PG_F_NC | PG_F_WT;

	return flags;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
