
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system_parameters.h                                                             **
 **  Description: Header file for including all underlying platform parameters.                   **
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

#if !defined ( __SYBSILONII_SYSTEM_PARAMETERS_H__ )
#define __SYBSILONII_SYSTEM_PARAMETERS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#ifndef __ASSEMBLY__
#include <types.h>
#include <error-handling/error.h>
#include <architecture/system/parameters.h>
#include <memory-management/mm_types.h>
#include <boot/kernel_bootstrap_parameters.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

typedef struct system_parameters {

	const char						*	architecture_name;
	const char						*	architecture_descriptive_name;
	unsigned long						nr_lCPUs;						/* The number of physical and logical CPUs (SMT). */

	Physical_MemoryMap_table_t		Physical_MemoryMap_Table;	/* The physical memory map of the system */
#ifdef __ARCH_HAS_SYSTEM_PARAMETERS__
	__arch_system_parameters_t		architecture_parameters;	/* Architecture-specific parameters */
#endif /* __ARCH_HAS_SYSTEM_PARAMETERS__ */

	size_t				Memory_Size;					/* Total size of main memory (RAM) in bytes */
	size_t				Free_Memory_Size;				/* Total size of memory deducting kernel allocated space */
	unsigned long		nr_Memory_Pages;				/* The number of physical memory pages of RAM: Memory_Size / PAGE_SIZE */
	unsigned int		Page_Size;						/* The MMU's page size in bytes (basically PAGE_SIZE) */
	unsigned int		Page_Mask;						/* The bitmask of a MMU's page */
	size_t				Cache_Size;						/* The size of the L1 data cache: (cache line size x # of ways x # sets) */
	size_t				Cache_Line_Size;				/* The size of a L1 data cache line */
	unsigned short		nr_MemPage_Colors;			/* The number of colors that a page can be assigned */
	unsigned short		MemPage_Colormask;			/* The bitmask of the PPN that decodes the page color */

	unsigned char		nr_Pageblock_Levels;			/* The number of page buddies level => 2^0*PAGE_SIZE - 2^level*PAGE_SIZE. */
	unsigned char		nr_Page_Alignment_Levels;	/* The number of page alignment levels. */

	bool					arch_Support_MemoryVirtualization;	/* Hardware supports memory virtualization */
	bool					arch_Support_MemoryProtection;		/* Hardware supports memory access protection */
	bool					arch_Support_Multiprocessors;			/* Hardware has multiple logical processors and supports Simultaneous Multithreading */

} system_parameters_t;

/* TODO: Change to an applicable shutdown parameters block */
typedef struct system_shutdown_parameters {
	unsigned long id;
} system_shutdown_parameters_t;

extern system_parameters_t	__sys_system_parameters;

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_PARAMETERS_H__ */
