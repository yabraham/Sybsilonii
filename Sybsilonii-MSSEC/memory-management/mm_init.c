
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_init.c                                                     **
 **  Description: Bootstrap and initialize the memory management subsystem.                       **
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
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <system.h>
#include <system/configuration.h>
#include <system/parameters.h>
#include <library/containers/map.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_init.h>
#include <architecture/memory-management/mm_init.h>
#include <architecture/system/physmemmap.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/translation.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <memory-management/mm_physical_memory_allocator.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <memory-management/mm_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_memory_pools.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/objects.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <utilities/round_up_down.h>
#include <utilities/humanize_number.h>
#include <utilities/ilog2.h>
#include <boot/boot_print.h>
#include <boot/boot_progressbar.h>
#include <memory.h>
#include <time.h>
#include <debugging.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_KERNEL_VIRTMEMORY_ZONE_NAME
#	define KERNEL_VIRTMEMZONE_NAME CONFIG_KERNEL_VIRTMEMORY_ZONE_NAME
#else
#	define KERNEL_VIRTMEMZONE_NAME "kvmemzone"
#endif /* CONFIG_KERNEL_VIRTMEMORY_ZONE_NAME */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t init_kernel_memory_allocators (const system_configuration_t *const sysconfig);

#ifdef __arch_VIRTUAL_ADDRESS_RANGES_MAPS
#	define __VIRTUAL_ADDRESS_RANGES_MAPS	__arch_VIRTUAL_ADDRESS_RANGES_MAPS
#else	/* !__arch_VIRTUAL_ADDRESS_RANGES_MAPS */
#	ifdef __ARCH_64BIT__
#		define __VIRTUAL_ADDRESS_RANGES_MAPS								\
					{ 1 * Size_1MiB		, 0x00007FFFFFFFFFFF	, },		\
					{ 0xFFFF800000000000	, 0xFFFFFFFFFFFFE000	, },
#	else	/* __ARCH_32BIT__ */
#		define __VIRTUAL_ADDRESS_RANGES_MAPS								\
					{ 1 * Size_1MiB		, 0xFFFFFFFF			, },
#	endif /* __ARCH_64BIT__ */
#endif /* __arch_VIRTUAL_ADDRESS_RANGES_MAPS */

#ifdef DEBUG
static inline bool debug_validate_pageblock_free (const mm_physpage_t *const page, const physical_memory_zone_t *const physmemzone);
#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : memory_management_initialize
 * Description   : Initialize the memory management subsystem.
 ******************************************************************************************/

extern status_t
memory_management_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_system_parameters.Memory_Size > 0 );

	bootmemory_allocator_t *const bootmemalloc = &__sys_mm_bootmemory_allocator;
	assert ( bootmemalloc != NULL );

	debug_printf_trace("bootstrap_memory_allocator=%p.", bootmemalloc);
	debug_printf_trace("sizeof(mm_physpage_t)=%zu.", sizeof(mm_physpage_t));
	debug_printf_trace("alignof(mm_physpage_t)=%zu.", alignof(mm_physpage_t));
	debug_printf_trace("sizeof(physical_memory_zone_t)=%zu.", sizeof(physical_memory_zone_t));
	debug_printf_trace("alignof(physmemory_zone_y)=%zu.", alignof(physical_memory_zone_t));
	debug_printf_trace("__sys_system_parameters.Memory_Size=%lu.", __sys_system_parameters.Memory_Size);
	debug_printf_trace("__sys_system_parameters.nr_Memory_Pages=%lu.", __sys_system_parameters.nr_Memory_Pages);
	debug_printf_trace("__sys_system_parameters.Page_Size=%lu.", __sys_system_parameters.Page_Size);
	debug_printf_trace("__sys_system_parameters.Page_Mask=0x%lx.", __sys_system_parameters.Page_Mask);
	debug_printf_trace("__sys_system_parameters.Cache_Size=%lu.", __sys_system_parameters.Cache_Size);
	debug_printf_trace("__sys_system_parameters.Cache_Line_Size=%lu.", __sys_system_parameters.Cache_Line_Size);
	debug_printf_trace("__sys_system_parameters.nr_MemPage_Colors=%u.", __sys_system_parameters.nr_MemPage_Colors);
	debug_printf_trace("__sys_system_parameters.MemPage_Colormask=0x%lx.", __sys_system_parameters.MemPage_Colormask);
	debug_printf_trace("__sys_system_parameters.nr_Pageblock_Levels=%u.", __sys_system_parameters.nr_Pageblock_Levels);
	debug_printf_trace("__sys_system_parameters.nr_Page_Alignment_Levels=%u.", __sys_system_parameters.nr_Page_Alignment_Levels);

	status_t status = physmemzones_init(sysconfig);

	if ( status != SUCCESS )
		return status;

	status = __arch_memory_management_initialize(sysconfig);

	if ( status != SUCCESS )
		return status;

	/* _____________________________________________________________________________________________
	 * Initialize the physical memory zones.
	 */

#ifdef DEBUG_VERBOSE
	size_t total_free_pages = 0;
#endif /* DEBUG_VERBOSE */

	physical_memory_zone_t* physmemzone;

#if 0
	char buffer[180];

	boot_progressbar_ctx_t progressbar;

	for ( int j = 10; j < 170; ++j ) {

		boot_progressbar_create(&progressbar, buffer, sizeof(buffer), BOOTLOG_LEVEL_NORMAL, j, true, true, true);

		boot_printf_normal("Progress: ");
		boot_progressbar_print(&progressbar);

		int n = 100 / j;
		n = n == 0 ? 1 : n;

		for ( int i = 0; i <= 100; i += n ) {
			boot_progressbar_print_progress(&progressbar, i);
			__arch_x86_TSC_delay_cycles(100000000);
		}

		boot_progressbar_print_progress(&progressbar, 100);
		__arch_x86_TSC_delay_cycles(120000000);
		boot_progressbar_finalize(&progressbar, true);

		boot_puts(BOOTLOG_LEVEL_NORMAL, "EoF" __CONSOLE_ENDL);
	}
#endif

	int fdt_mem_node;
	status = __fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory", &fdt_mem_node);

	if ( status != SUCCESS ) {
		status = __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "memory", &fdt_mem_node);
		if ( status != SUCCESS )
			return status;
	}

	assert ( fdt_mem_node >= 0 );

	int fdt_physmemzones_node;
	status = __fdt_add_subnode(__sys_system_devices_tree.device_tree, fdt_mem_node, "physical-memory-zones",
										&fdt_physmemzones_node);

	if ( status != SUCCESS )
		return status;

	assert ( fdt_physmemzones_node >= 0 );

	status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	for_each_physmemzone_in_system (physmemzone) {

		assert ( physmemzone->physmemmap != NULL );

		const char *const zone_name = mm_physmemzone_name(physmemzone);
		const Physical_MemoryMap_table_t *const physmemmap = physmemzone->physmemmap;

		boot_printf(BOOTLOG_LEVEL_NORMAL, BOOT_PRF_PREFIX(memory) "Setting up the physical memory zone ‘" __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET "’ - ",
						zone_name);

		extern const memory_allocator_t *const __sys_bootstrap_memory_allocator;

		status = __mm_physical_memory_zone_initialize(physmemzone, physmemmap, zone_name, __sys_bootstrap_memory_allocator,
																	 __sys_system_parameters.nr_Pageblock_Levels, __sys_system_parameters.nr_Page_Alignment_Levels, __sys_machine, NULL);

		if ( unlikely ( status != SUCCESS ) ) {
			boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
			continue;
		}

		boot_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "[%.8lxh-%.8lxh]" __CONSOLE_ANSI_SEQ_RESET ": "
								 __CONSOLE_ANSI_SEQ_UNDERLINE "%'lu pages" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_UNDERLINE "size %.9ZHu" __CONSOLE_ANSI_SEQ_RESET "... ",
								 physmemzone->start_physaddr, physmemzone->end_physaddr, physmemzone->nr_pages, physmemzone->size);

		assert ( physmemmap->map != NULL );
		assert ( physmemmap->nr_regions > 0 );

		const mm_ppn_t first_ppn = mm_ppn_of_physaddr(physmemzone->start_physaddr);
		const mm_ppn_t last_ppn = mm_ppn_of_physaddr(physmemzone->end_physaddr);

		debug_printf_trace("The first ppn is %lu (physical address %pa).", first_ppn, mm_physaddr_of_ppn(first_ppn));
		debug_printf_trace("The last ppn is %lu (physical address %pa).", last_ppn, mm_physaddr_of_ppn(last_ppn));

		int fdt_curr_physmemzone_node;
		_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, fdt_physmemzones_node,
															  mm_physmemzone_name(physmemzone), &fdt_curr_physmemzone_node),
										  break, status, error_stage );

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_uint(__sys_system_devices_tree.device_tree, fdt_curr_physmemzone_node, "start",
																cpu_to_fdt(physmemzone->start_physaddr)),
									  break, status, error_stage );

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_uint(__sys_system_devices_tree.device_tree, fdt_curr_physmemzone_node, "end",
																cpu_to_fdt(physmemzone->end_physaddr)),
									  break, status, error_stage );

		mm_ppn_t ppn, ppn_e;

		/*
		 * Scan the system's physical memory map and initialize the system page descriptors table:
		 * Go over the bootstrap memory allocator's freelist to reflect all the memory that is already allocated
		 * and build the phyiscal page allocator's freelists.
		 */

		for_each_free_physmem_region_from (bootmemalloc, first_ppn, ppn, ppn_e) {

			if ( ppn > last_ppn )
				break;

			const phys_addr_t region_base_physaddr = mm_physaddr_of_ppn(ppn);
			const phys_addr_t region_end_physaddr = mm_physaddr_of_ppn(ppn_e) - 1;
			const size_t region_size = region_end_physaddr - region_base_physaddr + 1;

			debug_printf_trace("Adding memory region (phys:[%pa,%pa],ppn:[%lu,%lu],size:%zu) to physmemzone ‘%s’ (%p) from physmemmap %p... ",
									 region_base_physaddr, region_base_physaddr + region_size - 1, ppn, ppn_e - 1, (ppn_e - ppn) * PAGE_SIZE,
									 mm_physmemzone_name(physmemzone), physmemzone, physmemmap);

			/* Add the memory region as free memory to the physical memory zone @physmemzone */
			status = physmemzone_add_memregion_to_global_freelists(physmemzone, region_base_physaddr, region_size);

			if ( unlikely ( status != SUCCESS ) ) {
				debug_printf_trace("ERROR: Could not add memory region (phys:[%pa,%pa],ppn:[%lu,%lu],size:%zu) to the physical memory zone ‘%s’ (%p)... ",
										 region_base_physaddr, region_base_physaddr + region_size - 1, ppn, ppn_e, (ppn_e - ppn) * PAGE_SIZE,
										 mm_physmemzone_name(physmemzone), physmemzone);
				break;
			}

			/* Take these pages away from the bootstrap memory allocator:
			 * They belong to the page allocator from now on. */
			status = bootmemory_allocator_remove_region(bootmemalloc, region_base_physaddr, region_size);

			if ( unlikely ( status != SUCCESS ) ) {
				debug_printf_trace("ERROR: Out of allocatable memory space in the physical memory zone ‘%s’ (%p)... ",
										 mm_physmemzone_name(physmemzone), physmemzone);
				break;
			}

			address_space_t *const kern_addrspace = upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace);

			assert ( kern_addrspace != NULL );

			/* Map the physical memory region into the kernel virtual address space on virtual memory architectures. */
			status = mm_map_physical_address(kern_addrspace, region_base_physaddr, region_size,
														__mm_to_page_permissions(mm_page_access_Readable | mm_page_access_Writable),
														__mm_to_page_attributes(mm_page_attribute_Cacheable | mm_page_attribute_Protected), NULL);

			if ( unlikely ( status != SUCCESS ) )
				break;

		} /* for_each_free_physmem_region_from */

		if ( unlikely ( status != SUCCESS ) ) {
			boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
			continue;
		}

		boot_puts(BOOTLOG_LEVEL_NORMAL, "OK " __CONSOLE_ENDL);
		boot_printf(BOOTLOG_LEVEL_DEBUG, " The page block allocator of physmemzone ‘%s’ is tuned to %u levels => [%zHu - %zHu]. " __CONSOLE_ENDL,
			object_name(physmemzone), mm_physmemzone_nr_block_levels(physmemzone), PAGE_SIZE,
			(1UL << mm_physmemzone_nr_block_levels(physmemzone)) * PAGE_SIZE);

	} /* for_each_physmemzone_in_system */

	if ( unlikely ( status != SUCCESS ) )
		return status;

	function_precondition ( __sys_memory != NULL );

	/* Update the system memory object with the table of all physical memory zones. */
	__sys_memory->physmemzones = __sys_mm_physical_memory_zones;
	__sys_memory->nr_physmemzones = __sys_mm_nr_physical_memory_zones;

	/* Initialize the physical page allocator for page-sized memory allocation services. */
	status = __mm_physical_page_allocator_initialize(bootmemalloc);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	boot_puts_normal(__CONSOLE_ENDL);

#ifdef DEBUG_VERBOSE
	boot_printf(BOOTLOG_LEVEL_DEBUG, "Availability of system memory is %u.%u%% of total RAM. " __CONSOLE_ENDL,
		(total_free_pages * PAGE_SIZE * 100) / __sys_system_parameters.Memory_Size,
		((total_free_pages * PAGE_SIZE * 10000) / __sys_system_parameters.Memory_Size) % 100);
	debug_printf_trace("The free physical memory availability is approximately %u.%u%% of the total system RAM.",
		(total_free_pages * PAGE_SIZE * 100) / __sys_system_parameters.Memory_Size,
		((total_free_pages * PAGE_SIZE * 10000) / __sys_system_parameters.Memory_Size) % 100);
#endif /* DEBUG_VERBOSE */

	/* _____________________________________________________________________________________________
	 * Initialize the kernel general purpose memory allocators (e.g. memory pools)
	 */

#ifdef DEBUG
	physmemzone_debug_validate_init(__sys_mm_physmemzone_normal);
#endif /* DEBUG */

	/* Initialize all kernel general-purpose memory allocators (kmemalloc, memory_pools, dma_memalloc, etc.) */
	status = init_kernel_memory_allocators(sysconfig);

	if ( status != SUCCESS )
		return status;

#ifdef DEBUG
	physmemzone_debug_validate_freelists(__sys_mm_physmemzone_normal);
#endif /* DEBUG */

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

	boot_puts_verbose(__CONSOLE_ENDL);

	/* _____________________________________________________________________________________________
	 * Initialize the kernel's virtual memory zone.
	 */

	boot_printf(BOOTLOG_LEVEL_NORMAL, BOOT_PRF_PREFIX(memory) "Setting up the kernel virtual address space ‘" __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET "’ - ",
					KERNEL_VIRTMEMZONE_NAME);

	/* _______________________________________________________________________________________________________
	 * Reserve (pre-allocate) the virtual pages that makes up the kernel virtual address space by
	 * reserving the whole kernel image (system image) addresses so future virtual page and memory
	 * allocation will not allocate memory that overlapps wholely or partially with the kernel loaded image.
	 */
	status = __mm_addrspace_allocate_virtpage_blocks_freelist(__sys_kernel_addrspace, __sys_kmem,
																				 __sys_ARCH_BITS - PAGE_SHIFT + 1, PAGE_SHIFT);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	boot_printf_normal(__CONSOLE_ANSI_SEQ_UNDERLINE "[%.16llxh-%.16llxh]" __CONSOLE_ANSI_SEQ_RESET ": ",
							 mm_virtaddr_of_vpn(__virtpage_alloc_ADDRSPACE_LOW), mm_virtaddr_of_vpn(__virtpage_alloc_ADDRSPACE_HIGH) + (PAGE_SIZE - 1));

	const struct { virt_addr_t base, end; } virtaddr_ranges[] = { __VIRTUAL_ADDRESS_RANGES_MAPS };

	for ( unsigned int idx = 0; idx < array_capacity(virtaddr_ranges); idx++ ) {
		debugv_printf_trace("Adding the virtual address range [%p, %p] to the kernel address space...", virtaddr_ranges[idx].base, virtaddr_ranges[idx].end);
		status = __mm_addrspace_virtpage_add_address_range(__sys_kernel_addrspace, virtaddr_ranges[idx].base, virtaddr_ranges[idx].end, NULL);
		if ( unlikely ( status != SUCCESS ) ) break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return status;
	}

#	ifdef __platform_VIRTUAL_ADDRESS_RANGES_MAPS

	const struct { virt_addr_t base, end; } plat_virtaddr_ranges[] = { __platform_VIRTUAL_ADDRESS_RANGES_MAPS };

	for ( unsigned int idx = 0; idx < array_capacity(plat_virtaddr_ranges); idx++ ) {
		debugv_printf_trace("Adding the virtual address range [%p, %p] to the kernel address space...", plat_virtaddr_ranges[idx].base, plat_virtaddr_ranges[idx].end);
		status = __mm_addrspace_virtpage_add_address_range(__sys_kernel_addrspace, plat_virtaddr_ranges[idx].base, plat_virtaddr_ranges[idx].end, NULL);
		if ( unlikely ( status != SUCCESS ) ) break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return status;
	}

#	endif /* __platform_VIRTUAL_ADDRESS_RANGES_MAPS */

#	ifdef __arch_VIRTUAL_ADDRESS_RANGES_EXCLUSIONS

	const struct { virt_addr_t base, end; } virtaddr_xranges[] = { __arch_VIRTUAL_ADDRESS_RANGES_EXCLUSIONS };

	for ( unsigned int idx = 0; idx < array_capacity(virtaddr_xranges); idx++ ) {
		debugv_printf_trace("Removing the virtual address range [%p, %p] from the kernel address space...", virtaddr_xranges[idx].base, virtaddr_xranges[idx].end);
		status = __mm_addrspace_virtpage_remove_address_range(__sys_kernel_addrspace, virtaddr_xranges[idx].base, virtaddr_xranges[idx].end, NULL);
		if ( unlikely ( status != SUCCESS ) ) break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return status;
	}

#	endif /* __arch_VIRTUAL_ADDRESS_RANGES_EXCLUSIONS */

#	ifdef __platform_VIRTUAL_ADDRESS_RANGES_EXCLUSIONS

	const struct { virt_addr_t base, end; } plat_virtaddr_xranges[] = { __platform_VIRTUAL_ADDRESS_RANGES_EXCLUSIONS };

	for ( unsigned int idx = 0; idx < array_capacity(plat_virtaddr_xranges); idx++ ) {
		debugv_printf_trace("Removing the virtual address range [%p, %p] from the kernel address space...", plat_virtaddr_xranges[idx].base, plat_virtaddr_xranges[idx].end);
		status = __mm_addrspace_virtpage_remove_address_range(__sys_kernel_addrspace, plat_virtaddr_xranges[idx].base, plat_virtaddr_xranges[idx].end, NULL);
		if ( unlikely ( status != SUCCESS ) ) break;
	}

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return status;
	}

#	endif /* __platform_VIRTUAL_ADDRESS_RANGES_EXCLUSIONS */

	debugv_printf_trace("Removing the kernel virtual image range [%p, %p] from available kernel address space...",
							  &__system_image_start__, &__system_image_end__);

	/* Remove the virtual pages occupying the kernel virtual image. */
	status = __mm_addrspace_virtpage_remove_address_range(__sys_kernel_addrspace,
																			(virt_addr_t) &__system_image_start__ - PAGE_SIZE,
																			(virt_addr_t) &__system_image_end__ + PAGE_SIZE, NULL);

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return status;
	}

#	ifdef DEBUG
	__mm_addrspace_debug_validate_freelists_init(__sys_kernel_addrspace);
#	endif /* DEBUG */

	status = __mm_virtual_page_allocator_initialize (__sys_kernel_addrspace,
																	 __virtpage_alloc_ADDRSPACE_LOW, __virtpage_alloc_ADDRSPACE_HIGH);

	if ( likely ( status == SUCCESS ) ) {
		debug_printf(__CONSOLE_ANSI_SEQ_RESET "... %s " __CONSOLE_ENDL, "OK");
		boot_printf_verbose(__CONSOLE_ANSI_SEQ_RESET "%s ", "OK");
	} else {
		boot_printf(BOOTLOG_LEVEL_ERROR, "FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
		return status;
	}

	boot_puts_verbose(__CONSOLE_ENDL);

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

	/* _____________________________________________________________________________________________
	 * Join all the system's physical memory zones into the system physical memory zone set.
	 */

	extern physical_memory_zones_set_t *const __sys_mm_physmemzones_set;
	__mm_physical_memory_zone_set_entry_t* entry = NULL;

	for_each_physmemzone_in_system (physmemzone) {
		entry = __mm_physmemzone_set_add(physmemzone, __sys_mm_physmemzones_set);
		if ( unlikely ( entry == NULL || _isError(entry) ) ) {
			status = _status_of_Error(entry);
			break;
		}
	} /* for_each_physmemzone_in_system */

	if ( unlikely ( status != SUCCESS ) )
 		return status;

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY

	for_each_physmemzone_in_system (physmemzone) {

		if ( physmemzone->nr_pages == 0 )
			continue;

		const mm_vpn_t exclude_vpn_base = mm_pageblock_vpn(&physmemzone->page_descriptors[0]);
		const mm_vpn_t exclude_vpn_end = mm_pageblock_vpn(&physmemzone->page_descriptors[physmemzone->nr_pages - 1]);

		debug_printf_trace("Removing the virtual address range [%p, %p] vpns [%lu, %lu] from the kernel address space... ",
								 mm_virtaddr_of_vpn(exclude_vpn_base), mm_virtaddr_of_vpn(exclude_vpn_end),
								 exclude_vpn_base, exclude_vpn_end);

		__mm_addrspace_virtpage_remove_address_range(__sys_kernel_addrspace,
																	mm_virtaddr_of_vpn(exclude_vpn_base), mm_virtaddr_of_vpn(exclude_vpn_end), NULL);

	} /* for_each_physmemzone_in_system */

#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

#ifdef FUNCTION_TRACE
	unsigned int idx = 0;
	list_foreach(entry, &__sys_mm_physmemzones_set->pmzs_list, pmzse_entry)
		debug_printf_trace("physmemzoneset ‘%s’ (%p): physmemzone [%u]: ‘%s’ at %p.",
								 object_name(__sys_mm_physmemzones_set), &__sys_mm_physmemzones_set,
								 idx++, mm_physmemzone_name(entry->pmzse_physmemzone), entry->pmzse_physmemzone);
#endif /* DEBUG */

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                            _                                                                //
 //  |  Boot memory initialization  |                                                               //
 //  V                              V                                                               //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
setup_bootstrap_memory_allocator (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );

	debug_puts_trace("Setting up the bootstrap memory allocator... ");

	const bootstrap_parameters_t *const boot_params = sysconfig->boot_parameters;
	const physical_memory_region_t *const mem_map = boot_params->Physical_MemoryMap_Table;
	assert ( mem_map != NULL );

	const size_t total_size = __sys_system_parameters.Memory_Size;

	if ( unlikely ( total_size == 0 ) ) {
		define_function_error(Status_Code_ERROR_Out_Of_Memory, "There is no memory available for startup");
		return function_error_reference(Status_Code_ERROR_Out_Of_Memory);
	}

	const phys_addr_t highest_physaddr =
		mem_map[boot_params->nr_physmem_regions - 1].base_addr + mem_map[boot_params->nr_physmem_regions - 1].size - 1;

	const size_t bootmemalloc_self_size = bootmemory_allocator_required_prealloc_size(highest_physaddr);

	debug_printf_trace("The total memory size is %'lu bytes (%'luMiB).", total_size, total_size / Size_1MiB);
	debug_printf_trace("The required memory size for the physmemory allocator is %'lu bytes.", bootmemalloc_self_size);
	debug_printf_trace("The highest physical memory page address is %pa.", highest_physaddr);

	assert ( bootmemalloc_self_size > 0 );

	/*
	 * Scan the system memory map to find the best fit for allocating memory for the bootstrap
	 * bootstrap memory allocator itself. This will be the very first allocation in the physmemory.
	 */

#ifdef RESERVE_MEMORY_AREA
	const uint64_t reserved_mem_start	= RESERVED_AREA_BASE / PAGE_SIZE;
	const uint64_t reserved_mem_end		= align_up_to(RESERVED_AREA_BASE + RESERVED_AREA_SIZE - 1, PAGE_SIZE) - 1;
	const uint64_t	reserved_mem_size		= reserved_mem_end - reserved_mem_start + 1;

	assert ( reserved_mem_end >= reserved_mem_start );

	debug_printf_trace("reserved physical memory base address is 0x%0lx.", reserved_mem_start);
	debug_printf_trace("reserved physical memory end address is 0x%0lx.", reserved_mem_end);
#endif /* RESERVED_AREA_SIZE */

	size_t min_mem_size = ~0LLU;
	phys_addr_t base_physaddr = 0;
#ifdef RESERVE_MEMORY_AREA
#ifdef DEBUG
	phys_addr_t end_physaddr = 0;
#endif /* DEBUG */
#endif /* RESERVED_AREA_SIZE */
	bool found = false;

	for ( size_t index = 0; index < boot_params->nr_physmem_regions; ++index ) {

		phys_addr_t	base_addr		= mem_map[index].base_addr;
		const phys_addr_t	mem_size	= mem_map[index].size;
#ifdef RESERVE_MEMORY_AREA
		phys_addr_t	end_addr			= base_addr + mem_size;
#endif /* RESERVED_AREA_SIZE */

		if ( mem_map[index].type != mm_PhysMem_Type_RAM )
			continue;	/* do not add non-allocatable physical memory areas */

#ifdef RESERVE_MEMORY_AREA
		if ( base_addr >= reserved_mem_start && end_addr <= reserved_mem_end )
			continue;	/* this memory area is completely within the reserved area */
		else if ( base_addr <= reserved_mem_start && end_addr >= reserved_mem_start && reserved_mem_start > 0 )
			end_addr = reserved_mem_start - 1;
		else if ( base_addr >= reserved_mem_start && base_addr <= reserved_mem_end && end_addr >= reserved_mem_end )
			base_addr = reserved_mem_end + 1;

		const size_t left_size = end_addr - base_addr;

		if ( left_size >= bootmemalloc_self_size ) {
			base_physaddr = base_addr;
#ifdef RESERVE_MEMORY_AREA
#ifdef DEBUG
			end_physaddr = base_physaddr + left_size;
#endif /* DEBUG */
#endif /* RESERVED_AREA_SIZE */
			min_mem_size = left_size;
			found = true;
			break;
		}
#endif /* RESERVED_AREA_SIZE */

		if ( min_mem_size > mem_size ) {	/* prefer the smallest area that fits (best-fit) */
			min_mem_size = mem_size;
			base_physaddr = base_addr;
#ifdef RESERVE_MEMORY_AREA
#ifdef DEBUG
			end_physaddr = base_physaddr + mem_size;
#endif /* DEBUG */
#endif /* RESERVE_MEMORY_AREA */
			found = true;
		}
	} /* for */

	if ( unlikely ( !found ) ) {
		debug_printf_trace("physmemory: FATAL ERROR: Could not allocate memory for the bootstrap memory allocator (%'zu bytes).",
								 bootmemalloc_self_size);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	debug_printf_trace("physmemory: Found memory starting at physical address %pa of %'zu bytes for the bootstrap memory allocator (%'zu bytes).",
							 base_physaddr, min_mem_size, bootmemalloc_self_size);

#ifdef RESERVE_MEMORY_AREA
	assert ( base_physaddr > reserved_mem_end || end_physaddr < reserved_mem_start );
#endif /* RESERVE_MEMORY_AREA */

	/*
	 * Set up the physical memory and reserve some or all of system memory as available for
	 * boot-time memory allocations.
	 */
	status_t status =
		bootmemory_allocator_initialize(&__sys_mm_bootmemory_allocator, highest_physaddr, base_physaddr);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	__sys_system_resources.bootstrap_memory_allocator = &__sys_mm_bootmemory_allocator;

	/*
	 * Scan through the BIOS system memory map and add memory to the bootstrap memory allocator.
	 */
	for ( size_t index = 0; index < boot_params->nr_physmem_regions; ++index ) {

		const uint64_t	base_addr	= mem_map[index].base_addr;
		const uint64_t	mem_size		= mem_map[index].size;
#ifdef RESERVE_MEMORY_AREA
		const phys_addr_t	end_addr	= base_addr + mem_size;
#endif /* RESERVED_AREA_SIZE */

		if ( mem_map[index].type != mm_PhysMem_Type_RAM )
			continue;	/* do not add non-allocatable physical memory areas */

#ifdef RESERVE_MEMORY_AREA
		if ( reserved_mem_start >= base_addr ) {
			const size_t left_size = reserved_mem_start - base_addr;
			if ( left_size > 0 )
				bootmemory_allocator_add_region(&__sys_mm_bootmemory_allocator, base_addr, left_size);
			if ( reserved_mem_end <= end_addr ) {
				const size_t right_size = end_addr - reserved_mem_end;
				if ( right_size > 0 ) {
					bootmemory_allocator_add_region(&__sys_mm_bootmemory_allocator, base_addr + (mem_size - right_size), right_size);
					continue;
				}
			} else {
				continue;
			}
		}
#endif /* RESERVED_AREA_SIZE */

		bootmemory_allocator_add_region(&__sys_mm_bootmemory_allocator, base_addr, mem_size);
	}

	/*
	 * Obviously, remove the kernel image from the physical memory available to the bootstrap memory allocator.
	 */
	const size_t sysimg_size = ((char*) &__system_image_end__ - (char*) &__system_image_start__) + 1;
	status = bootmemory_allocator_remove_region(&__sys_mm_bootmemory_allocator, mm_virt_to_phys_addr(&__system_image_start__), sysimg_size);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Out of allocatable memory space in the boot memory allocator %p. ", &__sys_mm_bootmemory_allocator);
		return status;
	}

	/*
	 * ... and the kernel's stacks plus the guard pages.
	 */
	const size_t stack_size = CONFIG_KERNEL_BOOT_STACK_SIZE;
	extern const phys_addr_t __sys_boot_stack_physical_address;
	extern const virt_addr_t __sys_boot_stack_virtual_pointer;

	if ( unlikely ( __ulong_check_for_addition_overflow(PAGE_SIZE, stack_size) ) )
		return __sys_Status_ERROR_Overflow;
	if ( unlikely ( __ulong_check_for_addition_overflow(PAGE_SIZE + stack_size, PAGE_SIZE) ) )
		return __sys_Status_ERROR_Overflow;

	status = bootmemory_allocator_remove_region(&__sys_mm_bootmemory_allocator, __sys_boot_stack_physical_address - PAGE_SIZE,
		PAGE_SIZE + stack_size + PAGE_SIZE);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Out of allocatable memory space in the boot memory allocator %p. ", &__sys_mm_bootmemory_allocator);
		return status;
	}

	/* remove also the physical address that is the mapping of the virtual address of the kernel boot stack so
	 * that physical memory allocation would not return it as a virtual address. */
	status = bootmemory_allocator_remove_region(&__sys_mm_bootmemory_allocator, mm_virt_to_phys_addr(__sys_boot_stack_virtual_pointer) - PAGE_SIZE,
															  PAGE_SIZE + stack_size + PAGE_SIZE);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Out of allocatable memory space in the boot memory allocator %p. ", &__sys_mm_bootmemory_allocator);
		return status;
	}

	/*
	 * ... and also remove the reserved memory area (if one is defined).
	 */
#ifdef RESERVE_MEMORY_AREA
	status = bootmemory_allocator_remove_region(&__sys_mm_bootmemory_allocator, reserved_mem_start, reserved_mem_size);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Out of allocatable memory space in the boot memory allocator %p. ", &__sys_mm_bootmemory_allocator);
		return status;
	}
#endif /* RESERVED_AREA_SIZE */

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : init_kernel_memory_allocators
 * Description   : Initialize the kernel's general purpose memory allocators.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - System configuration.
 * Return        : Status (SUCCESS, or __sys_Status_ERROR_xxxx in case of an error)
 *******************************************************************************************************/

static status_t
init_kernel_memory_allocators (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	assert ( sysconfig != NULL );

	physical_memory_zone_t* physmemzone;
	status_t status = SUCCESS;

	/*
	 * Initialize the kernel memory allocators for each physical memory zone.
	 */

   for_each_physmemzone_in_system (physmemzone) {

		memory_pools_cache_t *const	mempool_cache	= physmemzone->memory_pools_cache;
		percpu_memory_t *const 			percpu_mem		= physmemzone->percpu_memory;

		if ( mempool_cache == NULL && percpu_mem == NULL )
			continue;

		if ( __sys_logger->log_level <= BOOTLOG_LEVEL_INFO )
			boot_printf_verbose(BOOT_PRF_PREFIX(memory) "Initializing the kernel memory allocators for the physical memory zone ‘%s’... ",
									  mm_physmemzone_name(physmemzone));
		else
			boot_printf_debug(__CONSOLE_ANSI_SEQ_RESET "Setting up memory pools for physical memory zone ‘%s’ (%p)... ",
									mm_physmemzone_name(physmemzone), physmemzone);

#if 0
		/* ____________________________________________________________________________
		 * Per-CPU memory allocator.
		 */

		do {

			if ( percpu_mem == NULL )
				break;

			boot_printf_debug(__CONSOLE_ANSI_SEQ_RESET "Setting up per-CPU memory areas for physmemzone ‘%s’ (%p)... ",
									mm_physmemzone_name(physmemzone), physmemzone);

			status =
				percpu_memory_initialize(percpu_mem, __sys_mm_physmemzone_normal, mm_physmemzone_name(__sys_mm_physmemzone_normal));

			if ( unlikely ( status != SUCCESS ) ) {
				boot_printf_error("FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
				break;
			}

			boot_printf_debug(__CONSOLE_ANSI_SEQ_UNDERLINE "(nr_percpu_memareas=%u)" __CONSOLE_ANSI_SEQ_RESET " OK " __CONSOLE_ENDL, __sys_max_CPUs);
		} while (0);
#endif

		/*
		 * Initialize the memory pools and object pools cache. */

		do {

			/* ____________________________________________________________________________
			 * Initialize the kernel memory pools cache.
			 */

			status =
				memory_pools_cache_initialize_bootstrap(mempool_cache, physmemzone, mm_physmemzone_name(physmemzone),
																	 mempool_cache->descriptors, mempool_cache->nr_descriptors, __sys_mm_kernel_memory_pools);

			if ( unlikely ( status != SUCCESS ) ) {
				boot_printf_error("FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
				break;
			}

			/* ‘Warm’ the cache by priming it with free elements */
			status = memory_pools_cache_prime_default(mempool_cache);

			if ( unlikely ( status != SUCCESS ) ) {
				boot_printf_error("FAILED! (%s)" __CONSOLE_ENDL, _error_description(status));
				break;
			}

			/* ____________________________________________________________________________
			 * Initialize the kernel objects pool cache.
			 */

			if ( unlikely ( __ulong_check_for_multiplication_overflow(sizeof(objects_pool_cache_t), __sys_mm_kernel_objects_pool_nr_descriptors)) )
				return __sys_Status_ERROR_Overflow;

			objects_pool_cache_t* objspools_cache =
				kmemallocate(sizeof(*objspools_cache) * __sys_mm_kernel_objects_pool_nr_descriptors);

			if ( unlikely ( objspools_cache == NULL ) )
				break;

			physmemzone->objects_pools_cache = objspools_cache;

			unsigned int pool = 0;

			for ( ; pool < __sys_mm_kernel_objects_pool_nr_descriptors; ++pool ) {
				const objects_pool_cache_descriptor_t *const desc = &__sys_mm_kernel_objects_pool_descrtable[pool];
				status = objects_pool_cache_initialize (&objspools_cache[pool], physmemzone, desc->opd_mem_allocator,
																	 desc->opd_label, desc->opd_type, desc->opd_count);
				if ( unlikely ( status != SUCCESS ) )
					break;
			}

			if ( unlikely ( status != SUCCESS ) )
				break;

#if 0
			/* TODO: Drain and properly delete memory pools. */
			if ( unlikely ( pool == 0 ) )
				kmemfree(objspool_cache), objspool_cache = NULL;
#endif

			physmemzone->nr_objects_pools = pool;

		} while (0);

		if ( status == SUCCESS && __sys_logger->log_level <= BOOTLOG_LEVEL_INFO ) {
			boot_printf_verbose(__CONSOLE_ANSI_SEQ_RESET "OK " __CONSOLE_ENDL BOOT_PRF_PREFIX_CONT(memory) " : ");
			boot_printf_verbose(__CONSOLE_ANSI_SEQ_RESET "(" __CONSOLE_ANSI_SEQ_UNDERLINE "nr_memory_pools=%'u" __CONSOLE_ANSI_SEQ_RESET ", "
									  __CONSOLE_ANSI_SEQ_UNDERLINE "nr_percpu_memory_areas=%'u" __CONSOLE_ANSI_SEQ_RESET ", "
									  __CONSOLE_ANSI_SEQ_UNDERLINE "nr_object_pools=%'u" __CONSOLE_ANSI_SEQ_RESET ")" __CONSOLE_ENDL,
				(mempool_cache != NULL ? mm_mempoolcache_nr_descriptors(mempool_cache) : 0),
				(percpu_mem != NULL) ? __sys_max_CPUs : 0,
				physmemzone->nr_objects_pools);
		}

	} /* for_each_physmemzone_in_system */

	return status;
}

#ifdef DEBUG

static inline bool
debug_validate_pageblock_free (const mm_physpage_t *const page, const physical_memory_zone_t *const physmemzone)
{
	function_postcondition ( page != NULL );
	function_postcondition ( physmemzone != NULL );
	function_postcondition ( mm_page_is_valid(page) );

	const unsigned long blklen = mm_pageblock_length(page);

	for ( unsigned long idx = 0; idx < blklen; ++idx )
		if ( unlikely ( !mm_page_is_free(page + idx ) ) )
			return false;

	return true;
}

#endif /* DEBUG */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
