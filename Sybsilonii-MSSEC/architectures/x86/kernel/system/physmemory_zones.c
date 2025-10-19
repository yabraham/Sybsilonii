
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/system_memory_allocators.c                                               **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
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

#include <system/configuration.h>
#include <memory-management.h>
#include <memory-management/mm_init.h>
#include <architecture/system/physmemzones.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/kernel_memory_pools.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/objects.h>
#include <utilities/function_macros.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static physical_memory_region_t physmemregions[] = {
	{
		.base_addr	= 0,
		.size			= 640 * Size_1KiB,
		.type			= mm_PhysMem_Type_RAM,
	},
	{
		.base_addr	= 640 * Size_1KiB,
		.size			= 1 * Size_1MiB - 640 * Size_1KiB,
		.type			= mm_PhysMem_Type_RAM,
	},
	{
		.base_addr	= 1 * Size_1MiB,
		.size			= 0,	/* adjusted in __x86_physmemzones_init() */
		.type			= mm_PhysMem_Type_RAM,
	},
};

static Physical_MemoryMap_table_t physmemmap[] = {
	{ .map = &physmemregions[0], .nr_regions = 1, },
	{ .map = &physmemregions[1], .nr_regions = 1, },
	{ .map = &physmemregions[2], .nr_regions = 1, },
};

physical_memory_zone_t __arch_x86_mm_physical_memory_zones[array_capacity(physmemmap)];
const unsigned int __arch_x86_mm_nr_physical_memory_zones = array_capacity(__arch_x86_mm_physical_memory_zones);
physical_memory_zone_t *const __sys_mm_physmemzone_normal = &__arch_x86_mm_physical_memory_zones[2];

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
__x86_physmemzones_init (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( sysconfig->boot_parameters->nr_physmem_regions > 0 );

	((object *)(&__arch_x86_mm_physical_memory_zones[0]))->name = "Low-Memory_640KiB";
	__arch_x86_mm_physical_memory_zones[0].physmemmap = &physmemmap[0];

	((object *)(&__arch_x86_mm_physical_memory_zones[1]))->name = "DMAable-Low-Memory_1MiB";
	__arch_x86_mm_physical_memory_zones[1].physmemmap = &physmemmap[1];

	((object *)(__sys_mm_physmemzone_normal))->name = "Normal-Memory";
	__sys_mm_physmemzone_normal->physmemmap = &physmemmap[2];

	const bootstrap_parameters_t *const boot_params = sysconfig->boot_parameters;

	unsigned long rgnidx = boot_params->nr_physmem_regions;

	while ( rgnidx > 0 ) {
		if ( boot_params->Physical_MemoryMap_Table[--rgnidx].type == mm_PhysMem_Type_RAM )
			break;
	}

	const phys_addr_t end_physaddr =
		boot_params->Physical_MemoryMap_Table[rgnidx].base_addr + boot_params->Physical_MemoryMap_Table[rgnidx].size - 1;

	__sys_mm_physmemzone_normal->physmemmap->map->size =
		end_physaddr - __sys_mm_physmemzone_normal->physmemmap->map->base_addr + 1;

	__sys_mm_physmemzone_normal->memory_pools_cache	= &__sys_mm_kernel_memory_pools_cache;
	__sys_mm_physmemzone_normal->percpu_memory		= &__sys_mm_percpu_memory;

	function_precondition ( __sys_memory != NULL );

	__sys_memory->physmemmap = physmemmap;
	__sys_memory->nr_physmemmap_entries = array_capacity(physmemmap);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
