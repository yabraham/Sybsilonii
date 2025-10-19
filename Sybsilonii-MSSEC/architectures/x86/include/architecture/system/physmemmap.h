
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: physmemmap.h                                                                       **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_PHYSMEMMAP_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_PHYSMEMMAP_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/memory-management/mm_page_descriptor.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/*
 * Low memory reservations:
 * Page 0: BIOS data area (BDA)
 * Page 1: BIOS service functions
 * Page 2: MP bootstrap (e.g. Intel MPS v1.1/4)
 * Page 3: ACPI wakeup code
 * Page 4: Temporary page table for 0MB-4MB
 * Page 5: Temporary page directory
 * Page 6: Temporary page map level 3
 * Page 7: Temporary page map level 4
 */

/* BIOS data area (BDA) */
#define __x86_BIOS_DATA_PPN					0
#define __x86_BIOS_DATA_PHYSADDR				(__x86_BIOS_DATA_PPN << PAGE_SHIFT)

/* BIOS service functions */
#define __x86_BIOS_SERVICES_PPN				1
#define __x86_BIOS_SERVICES_PHYSADDR		(__x86_BIOS_SERVICES_PPN << PAGE_SHIFT)

/* Intel v1.1/4 MPS MP Application Processor (AP) bootstrap code */
#define __x86_MP_BOOTSTRAP_PPN				2
#define __x86_MP_BOOTSTRAP_PHYSADDR			(__x86_MP_BOOTSTRAP_PPN << PAGE_SHIFT)

/* ACPI wakeup code */
#define __x86_ACPI_WAKEUP_CODE_PPN			3
#define __x86_ACPI_WAKEUP_CODE_PHYSADDR	(__x86_ACPI_WAKEUP_CODE_PPN << PAGE_SHIFT)

/* Application Processor (AP) temporary page table (page map level 1) */
#define __x86_MP_AP_TEMP_PGTBL_PPN			4
#define __x86_MP_AP_TEMP_PGTBL_PHYSADDR	(__x86_MP_AP_TEMP_PGTBL_PPN << PAGE_SHIFT)

/* Application Processor (AP) temporary page directory (page map level 2) */
#define __x86_MP_AP_TEMP_PGDIR_PPN			5
#define __x86_MP_AP_TEMP_PGDIR_PHYSADDR	(__x86_MP_AP_TEMP_PGDIR_PPN << PAGE_SHIFT)

/* Application Processor (AP) temporary page directory pointer table (page map level 3) */
#define __x86_MP_AP_TEMP_PDPT_PPN			6
#define __x86_MP_AP_TEMP_PDPT_PHYSADDR		(__x86_MP_AP_TEMP_PDPT_PPN << PAGE_SHIFT)

/* Application Processor (AP) temporary page map level 4 table (page map level 4) */
#define __x86_MP_AP_TEMP_PML4T_PPN			7
#define __x86_MP_AP_TEMP_PML4T_PHYSADDR	(__x86_MP_AP_TEMP_PML4T_PPN << PAGE_SHIFT)

/* BIOS Extended Data Area (EBDA) */
#define __x86_BIOS_EBDA_PHYSADDR				0x80000
#define __x86_BIOS_EBDA_PPN					(__x86_BIOS_EBDA_PHYSADDR >> PAGE_SHIFT)
#define __x86_BIOS_EBDA_SIZE					Size_128KiB

/* Low (<1MiB) Conventional RAM */
#define __x86_LOW_RAM				0x08000
#define __x86_LOW_RAM_PPN			(__x86_LOW_RAM >> PAGE_SHIFT)
#define __x86_LOW_RAM_SIZE			0x78200

#define RESERVED_AREA_BASE	0
#define RESERVED_AREA_SIZE	0x100000	/* 1MiB */
/*#define RESERVED_AREA_SIZE (CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR + CONFIG_KERNEL_BOOT_PAGE_TABLE_SIZE)*/

#if RESERVED_AREA_SIZE < (8 * 4096)
#	error The reserved low memory area must above the first 8 memory pages (32,768/8000h)
#endif

#define RESERVE_MEMORY_AREA



/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_PHYSMEMMAP_H__ */
