
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel/memory-management/physmemory_zones_setup.c                              **
 **  Description : DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                    **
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

#include <kernel/objects.h>
#include <system/configuration.h>
#include <memory-management.h>
#include <memory-management/mm_init.h>
#include <kernel/kernel_memory_pools.h>
#include <kernel/kernel_objects_pools.h>
#include <utilities/function_macros.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if 0
#ifndef __ARCH_HAS_PHYSICAL_MEMORY_ZONES__

static const physmem_region_t physmemregion_normal_memory = {
	.base_addr	= 0,
	.size			= 0,
	.type			= mm_PhysMem_Type_RAM,
};

Physical_MemoryMap_table_t	physmemmap_normal_memory = {
	.map			= &physmemregion_normal_memory,
	.nr_regions = 1,
};

physical_memory_zone_t __sys_mm_physical_memory_zones [] = {
	{
		.name = "Normal-Memory",
		.physmemmap	= &physmemmap_normal_memory,
	},
};

const unsigned int __sys_mm_nr_physical_memory_zones = array_capacity(__sys_mm_physcal_memory_zones);
physical_memory_zone_t *const __sys_mm_physmemzone_normal = &__sys_mm_physical_memory_zones[0];

#endif /* __ARCH_HAS_PHYSICAL_MEMORY_ZONES__ */
#endif

static physical_memory_zones_set_t __sys_mm_physmemzones_set__;
physical_memory_zones_set_t *const __sys_mm_physmemzones_set = &__sys_mm_physmemzones_set__;

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : physmemzones_init
 * Description   : Initialize the kernel's physical memory zone objects.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - Bootstrap parameters.
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 *******************************************************************************************************/

extern status_t
physmemzones_init (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	/* General memory pools cache */
	__sys_mm_kernel_memory_pools_cache.descriptors		= __sys_mm_kernel_memory_pool_desc_table;
	__sys_mm_kernel_memory_pools_cache.nr_descriptors	= __sys_mm_kernel_memory_pool_nr_descriptors;
	__sys_mm_kernel_memory_pools_cache.memory_pools		= __sys_mm_kernel_memory_pools;

	physical_memory_zones_set_t* set =
		__mm_physical_memory_zones_set_initialize(&__sys_mm_physmemzones_set__, NULL, 0, "physmemzoneset", __sys_machine, NULL);

	if ( unlikely ( set == NULL || _isError(set) ) )
		return (set == NULL) ? __sys_Status_ERROR_General_Fault :_status_of_Error(set);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
