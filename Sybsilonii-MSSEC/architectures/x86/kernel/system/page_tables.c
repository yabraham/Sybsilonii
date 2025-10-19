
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
 **	Paging Structure        | Entry Name  | Address | Bits  | Size   | Entry Page Mapping       **
 **	------------------------+-------------+---------+-------+--------------------------------   **
 **	 PML4 table             | 4-level     | CR3     | 47:39 | 512GiB | N/A (PS must be 0)       **
 **	 Page-directory-pointer | PDPTE       | PML4E   | 38:30 | 1GiB   | 1-GByte page if PS=1     **
 **	 Page directory         | PDE         | PDPTE   | 29:21 | 2MiB   | 2-MByte page if PS=1     **
 **	 Page table             | PTE         | PDE     | 20:12 | 4KiB   | 4-KByte page             **
 **	------------------------+-------------+---------+-------+---------------------------------  **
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
#include <architecture/kernel/segments.h>
#include <architecture/kernel/stack.h>
#include <architecture/machine/descriptors.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <memory-management.h>
#include <kernel/kernel_address_space.h>
#include <system/physmemzones.h>
#include <library/bitmap.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef __x86_64__
#	if KERNEL_PAGE_TABLE_MAX_ENTRIES < 4
#		error ERROR: The KERNEL_PAGE_TABLE_MAX_ENTRIES must be >= 4
#	endif /* KERNEL_PAGE_TABLE_MAX_ENTRIES */
#else /* __i386__ */
#	if KERNEL_PAGE_TABLE_MAX_ENTRIES < 2
#		error ERROR: The KERNEL_PAGE_TABLE_MAX_ENTRIES must be >= 2
#	endif /* KERNEL_PAGE_TABLE_MAX_ENTRIES */
#endif /* __x86_64__ */

__arch_x86_page_table_t __arch_x86_kernel_page_tables [KERNEL_PAGE_TABLE_MAX_ENTRIES];

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __x86_64__
__arch_x86_pml4_table_t			*const	__sys_kernel_pml4_table		= (__arch_x86_pml4_table_t *) &__arch_x86_kernel_page_tables[0];
#else /* __i386__ */
__arch_x86_page_directory_t	*const 	__sys_kernel_pgdir_table	= (__arch_x86_page_directory_t *) &__arch_x86_kernel_page_tables[0];
#endif /* __x86_64__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
