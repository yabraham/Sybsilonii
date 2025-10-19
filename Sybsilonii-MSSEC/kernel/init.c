
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/init.c                                                                   **
 **  Description: Kernel general and architecture-independent initialization procedure.           **
 **  ___________________________________________________________________________________________  **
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
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/resources.h>
#include <memory-management.h>
#include <hal/classes.h>
#include <system.h>
#include <system/physmemzones.h>
#include <kernel/kernel_address_space.h>
#include <driver/address_space.h>
#include <kernel/objects.h>
#include <kernel/stack.h>
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
#	include <debugging/eh_frame.h>
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */
#include <init/cpus_init.h>
#include <init/machine_init.h>
#include <init/timers_init.h>
#include <architecture/init/environment_init.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

system_resources_t __sys_system_resources;
system_parameters_t __sys_system_parameters;
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
eh_frame_descriptor_t __sys_kernel_eh_frame_descriptor;
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */

#if defined CONFIG_SYSTEM_NR_PAGEBLOCK_LEVELS
#	define NR_PAGEBLOCK_LEVELS	CONFIG_SYSTEM_NR_PAGEBLOCK_LEVELS
#else
#	define NR_PAGEBLOCK_LEVELS	11
#endif /* CONFIG_SYSTEM_NR_PAGEBLOCK_LEVELS */

#if defined CONFIG_SYSTEM_NR_PAGE_ALIGNMENT_LEVELS
#	define NR_PAGE_ALIGNMENT_LEVELS	CONFIG_SYSTEM_NR_PAGE_ALIGNMENT_LEVELS
#else
#	define NR_PAGE_ALIGNMENT_LEVELS	8
#endif /* CONFIG_SYSTEM_NR_PAGE_ALIGNMENT_LEVELS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
initialize_system_resources (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

#if 0
	status_t status = __arch_init_system_resources(sysconfig);

	if ( unlikely ( status != SUCCESS ) )
		return status;
#endif

	return SUCCESS;
}

extern status_t
initialize_machine (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_machine != NULL );

	/*
	 * The number of logical CPUs in the system will be updated to the real number of (physical + logical)
	 * CPUs in case the architecture init and setup code detects a multiprocessor machine, in
	 * which case the number will equal the number of CPUs probed by the multiprocessor code,
	 * usually lives under the `architectures/ARCH/multiprocessor' directory.
	 */
	__sys_system_parameters.nr_lCPUs = 1;
	__arch_init_machine(&__sys_system_parameters);
	__sys_machine->nr_lCPUs = __sys_system_parameters.nr_lCPUs;

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "architecture",
																  __sys_system_parameters.architecture_descriptive_name),
										  break, status, error_stage );

		int fdt_machine_node = fdt_path_offset(__sys_system_devices_tree.device_tree, "/machine");

		if ( fdt_machine_node < 0 )
			_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "machine", &fdt_machine_node),
										  break, status, error_stage );

		/* The vendor and models of the machine */
		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "vendor",
																  __sys_machine_vendor()),
									  break, status, error_stage );

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "model",
																  __sys_machine_model()),
									  break, status, error_stage );

		int fdt_mem_node = fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory");

		if ( fdt_mem_node < 0 ) 
			_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "memory", &fdt_mem_node),
										  break, status, error_stage );

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_uint(__sys_system_devices_tree.device_tree,
															 fdt_mem_node, "memory-size", __sys_system_parameters.Memory_Size),
									  break, status, error_stage );

		const int addrcellsz = sizeof(void*) / sizeof(fdt32_t);
		const int sizecellsz = sizeof(long) / sizeof(fdt32_t);

		_fnerr_QUIT_ON_ERROR ( __fdt_set_address_cells(__sys_system_devices_tree.device_tree, fdt_mem_node, addrcellsz),
									  break, status, error_stage );
		_fnerr_QUIT_ON_ERROR ( __fdt_set_size_cells(__sys_system_devices_tree.device_tree, fdt_mem_node, sizecellsz),
									  break, status, error_stage );

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not populate the system devices tree with basic machine details -- error code %d.",
								 _error_description(status));
		return status;
	}

	[[maybe_unused]] typeof(__sys_system_parameters.Memory_Size) memsize;

	debugv_printf_trace("memory-size: %'zu bytes.",
		fdt_getprop_integer(__sys_system_devices_tree.device_tree,
								  fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory"), "memory-size", &memsize));

	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory") >= 0 );
	function_postcondition ( memcmp(fdt_getprop(__sys_system_devices_tree.device_tree,
															  fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory"),
															  "memory-size", NULL),
												&__sys_system_parameters.Memory_Size, sizeof(__sys_system_parameters.Memory_Size)) == 0 );

	return SUCCESS;
}

extern status_t
__sys_kernel_init_complete (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_processors_mask != NULL );

	cpuidx_t cpu_idx;

	/* Release all the CPUs waiting for kernel basic initialization completion. */
	for_each_cpu_index_in_mask (cpu_idx, *__sys_online_processors_mask)
		spinlock_unlock(&__mm_percpu(__sys_cpus, cpu_idx)->spinlock);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_kernel_frame_unwind_handling
 * Description   : Initialize the kernel stackframe unwinding mechanism
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : Status (SUCCESS if completed successfully, otherwise __sys_Status_ERROR_xxx)
 *******************************************************************************************************/

extern status_t
initialize_kernel_frame_unwind_handling (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);
	function_precondition ( sysconfig != NULL );
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
	define_function_error(__eh_frame_status_X_Invalid_EH_frame_header, "the .eh_frame_hdr section is invalid");

	eh_frame_descriptor_t *ehfrmdesc =
		eh_frame_descriptor_init(&__sys_kernel_eh_frame_descriptor, (eh_frame_header_t*) &__kernel_eh_frame_hdr_start__);

	return (ehfrmdesc != NULL) ? SUCCESS : function_error_reference(__eh_frame_status_X_Invalid_EH_frame_header);
#else
	return SUCCESS;
#endif
}

extern void
init_system_memory_parameters (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( __sys_memory != NULL );

	mm_memory_segments_list_init(&__sys_kernel_core_segments_for_system);
	mm_memory_segments_list_init(&__sys_kernel_core_segments_for_drivers);
	mm_memory_segments_list_init(&__sys_kernel_library_segments_for_drivers);
	mm_memory_segments_list_init(&__sys_kernel_core_segments_for_userland);

	const physical_memory_region_t *const mem_map = sysconfig->boot_parameters->Physical_MemoryMap_Table;
	assert ( mem_map != NULL );

#ifdef FUNCTION_TRACE
	phys_addr_t	phys_mem_end_addr = 0;
#endif /* FUNCTION_TRACE */

	size_t total_size = 0;

	/*
	 * Compute the size of available system memory before setting up the bootstrap memory allocator
	 * because the allocator needs to know the size of system memory (in terms of # of pages) in advance.
	 */
	for ( size_t index = 0; index < sysconfig->boot_parameters->nr_physmem_regions; ++index ) {

#ifdef DEBUG
		const phys_addr_t base_addr			= mem_map[index].base_addr;
#endif /* DEBUG */
		const size_t mem_size					= mem_map[index].size;
		const mm_physmem_region_type_t type	= mem_map[index].type;

		if ( type != mm_PhysMem_Type_RAM )
			continue;

		assert ( (mem_size > 1 && base_addr + mem_size - 1 > base_addr) || mem_size == 1 );

#ifdef FUNCTION_TRACE
		phys_mem_end_addr = base_addr + mem_size - 1;
#endif /* FUNCTION_TRACE */
		total_size += mem_size;
	}

	const size_t kernel_image_size =
			(size_t) &__kernel_text_end__ - (size_t) &__kernel_text_start__
		+	(size_t) &__kernel_data_end__ - (size_t) &__kernel_data_start__
		+	(size_t) CONFIG_KERNEL_BOOT_STACK_SIZE;

//	__sys_system_parameters.Physical_MemoryMap_Table.map = sysconfig.boot_parameters.Physical_MemoryMap_Table;
//	__sys_system_parameters.Physical_MemoryMap_Table.nr_regions = sysconfig.boot_parameters.nr_physmem_regions;

	__sys_system_parameters.Memory_Size			= total_size;
	__sys_system_parameters.Free_Memory_Size	= total_size - kernel_image_size;
	__sys_system_parameters.nr_Memory_Pages	= total_size / PAGE_SIZE;
	__sys_system_parameters.Page_Size			= PAGE_SIZE;
	__sys_system_parameters.Page_Mask			= PAGE_SIZE - 1;

	if ( __sys_system_parameters.Cache_Size == 0 )
		__sys_system_parameters.Cache_Size = CONFIG_MACHINE_L1_CACHE_SIZE;

	if ( __sys_system_parameters.Cache_Line_Size == 0 )
		__sys_system_parameters.Cache_Line_Size = CONFIG_MACHINE_CACHE_LINE_SIZE;

	if ( __sys_system_parameters.nr_MemPage_Colors == 0 ) {
#ifdef CONFIG_MACHINE_CACHE_ASSOCIATIVITY
		__sys_system_parameters.nr_MemPage_Colors =
			__sys_system_parameters.Cache_Size / (__sys_system_parameters.Page_Size * CONFIG_MACHINE_CACHE_ASSOCIATIVITY);
		if ( __sys_system_parameters.nr_MemPage_Colors == 0 )
#endif
			__sys_system_parameters.nr_MemPage_Colors = 1;
	}

	if ( __sys_system_parameters.MemPage_Colormask == 0 )
		__sys_system_parameters.MemPage_Colormask = __sys_system_parameters.nr_MemPage_Colors - 1;

	assert ( (__sys_system_parameters.MemPage_Colormask & __sys_system_parameters.nr_MemPage_Colors) == 0 );

	debug_printf_trace("Physical memory ends at %pa (total RAM of %'lu bytes).", phys_mem_end_addr, __sys_system_parameters.Memory_Size);
	debug_printf_trace("System has a page size of %'zuKiB and a total of %'zu pages.", PAGE_SIZE / 1024, __sys_system_parameters.nr_Memory_Pages);
	debug_printf_trace("System has %u page color(s) and a mask of 0x%lx.", __sys_system_parameters.nr_MemPage_Colors, __sys_system_parameters.MemPage_Colormask);

	__sys_system_parameters.nr_Pageblock_Levels = NR_PAGEBLOCK_LEVELS;
	__sys_system_parameters.nr_Page_Alignment_Levels = NR_PAGE_ALIGNMENT_LEVELS;

	debug_printf_trace("System is configured to %u levels of page buddies [%zHu - %zHu].",
		__sys_system_parameters.nr_Pageblock_Levels, PAGE_SIZE, (1 << __sys_system_parameters.nr_Pageblock_Levels) * PAGE_SIZE);

	__sys_memory->size = __sys_system_parameters.Memory_Size;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
