
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system_physmemzones.h                                                           **
 **  Description: Header file for including system-wide physical memory zones.                    **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYSTEM_PHYSMEMZONES_H__ )
#define __SYBSILONII_SYSTEM_PHYSMEMZONES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <memory-management/mm_types.h>
#include <architecture/system/resources.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <architecture/system/physmemzones.h>
#include <memory-management/mm_address_mapping.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <classes/cpu.h>
#include <syslogger.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern physical_memory_zone_t *const __sys_mm_physmemzone_normal;
extern physical_memory_zones_set_t *const __sys_mm_physmemzones_set;

#define for_each_physmemzone_in_system(physmemzone) 															\
   for (																														\
			(physmemzone) = &__sys_mm_physical_memory_zones[0];												\
			(physmemzone) < &__sys_mm_physical_memory_zones[__sys_mm_nr_physical_memory_zones];		\
			++(physmemzone) )

extern status_t physmemzones_init (const system_configuration_t *const sysconfig);

static inline mm_physpage_t * mm_physpage_descriptor_of_physical_address (physical_address_t physaddr);
static inline mm_physpage_t * mm_physpage_descriptor_of_virtual_address (const address_space_t* as, const void* virtaddr);

static inline mm_physpage_t * mm_physpage_descriptor_of_ppn (mm_ppn_t ppn)
{
	const physical_memory_zone_t* physmemzone;
	unsigned long pgidx;

	for_each_physmemzone_in_system(physmemzone)
		if ( physmemzone_ppn_to_page(physmemzone, ppn, &pgidx) != NULL )
			return &physmemzone->page_descriptors[pgidx];

	return NULL;
}

static inline mm_physpage_t * mm_physpage_descriptor_of_physical_address (physical_address_t physaddr)
{
	return mm_physpage_descriptor_of_ppn(mm_ppn_of_physaddr(physaddr));
}

static inline mm_physpage_t * mm_physpage_descriptor_of_virtual_address (const address_space_t *const as, const void* virtaddr)
{
	return mm_physpage_descriptor_of_physical_address(mm_virt_to_phys_addr(virtaddr));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_PHYSMEMZONES_H__ */
