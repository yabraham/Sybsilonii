
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mm_page.h                                                                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The i386 MMU is a two-level MMU which maps 4GB of virtual memory. The pagesize is 4K (4096   **
 **  [0x1000] bytes), although newer pentium processors can support a 4MB pagesize as well.       **
 **  The first level table (segment table?) is called a "page directory" and it contains 1024     **
 **  page directory entries (PDEs).  Each PDE is 4 bytes (an int), so a PD fits in a single 4K    **
 **  page.  This page is the page directory page (PDP).  each PDE in a PDP maps 4MB of space      **
 **  (1024 * 4MB = 4GB).   a PDE contains the physical address of the second level table: the     **
 **  page table.  Or, if 4MB pages are being used, then the PDE contains the PA of the 4MB page   **
 **  being mapped.                                                                                **
 **                                                                                               **
 **  A page table consists of 1024 page table entries (PTEs).  each PTE is 4 bytes (an int), so a **
 **  page table also fits in a single 4K page. A 4K page being used as a page table is called a   **
 **  page table page (PTP).  Each PTE in a PTP maps one 4K page (1024 * 4K = 4MB).                **
 **  A PTE contains the physical address of the page it maps and some flag bits (described below) **
 **  The processor has a special register, CR3, which points to the the PDP which is currently    **
 **  controlling the mappings of the virtual address space.                                       **
 **                                                                                               **
 **  the following picture shows the translation process for a 4K page:                           **
 **  %CR3 register [PA of PDP]                                                                    **
 **       |                                                                                       **
 **       |                                                                                       **
 **       |   bits <31-22> of VA         bits <21-12> of VA   bits <11-0>                         **
 **       |   index the PDP (0 - 1023)   index the PTP        are the page offset                 **
 **       |         |                           |                  |                              **
 **       |         v                           |                  |                              **
 **       +--->+----------+                     |                  |                              **
 **            | PD Page  |   PA of             v                  |                              **
 **            |          |---PTP-------->+------------+           |                              **
 **            | 1024 PDE |               | page table |--PTE--+   |                              **
 **            | entries  |               | (aka PTP)  |       |   |                              **
 **            +----------+               | 1024 PTE   |       |   |                              **
 **                                       | entries    |       |   |                              **
 **                                       +------------+       |   |                              **
 **                                                            |   |                              **
 **                                                 bits <31-12>   bits <11-0>                    **
 **                                                 p h y s i c a l  a d d r                      **
 **                                                                                               **
 **  The i386 caches PTEs in a TLB.   it is important to flush out old TLB mappings when making a **
 **  change to a mappings. Writing to the %CR3 will flush the entire TLB. Newer processors also   **
 **  have an instruction that will invalidate the mapping of a single page (which is useful if    **
 **  you are changing a single mappings because it preserves all the cached TLB entries).         **
 **                                                                                               **
 **  As shows, bits 31-12 of the PTE contain PA of the page being mapped. The rest of the PTE is  **
 **  defined as follows:                                                                          **
 **                                                                                               **
 **   Bit#	Name	Use                                                                             **
 **   11		n/a	available for OS use, hardware ignores it                                       **
 **   10		n/a	available for OS use, hardware ignores it                                       **
 **   9		n/a	available for OS use, hardware ignores it                                       **
 **   8		G	   global bit (see discussion below)                                               **
 **   7		PS	   page size [for PDEs] (0=4k, 1=4M <if supported>)                                **
 **   6		D	   dirty (modified) page                                                           **
 **   5		A	   accessed (referenced) page                                                      **
 **   4		PCD	cache disable                                                                   **
 **   3		PWT	prevent write through (cache)                                                   **
 **   2		U/S	user/supervisor bit (0=supervisor only, 1=both u&s)                             **
 **   1		R/W	read/write bit (0=read only, 1=read-write)                                      **
 **   0		P	   present (valid)                                                                 **
 **                                                                                               **
 **  Notes:                                                                                       **
 **   - PS is only supported on newer processors                                                  **
 **   - PTEs with the G bit are global in the sense that they are not                             **
 **     flushed from the TLB when %CR3 is written (to flush, use the                              **
 **     "flush single page" instruction).   This is only supported on                             **
 **     newer processors.    This bit can be used to keep the kernel's                            **
 **     TLB entries around while context switching.   since the kernel                            **
 **     is mapped into all processes at the same place it does not make                           **
 **     sense to flush these entries when switching from one process'                             **
 **     pmap to another.                                                                          **
 **                                                                                               **
 **  The PAE extension extends the size of the PTE to 64 bits (52bits physical                    **
 **  address) and is compatible with the amd64 PTE format. The first level                        **
 **  maps 2M, the second 1G, so a third level page table is introduced to                         **
 **  map the 4GB virtual address space. This PD has only 4 entries.                               **
 **  We cannot use recursive mapping at level 3 to map the PD pages, as this                      **
 **  would eat one GB of address space. In addition, Xen imposes restrictions                     **
 **  on the entries we put in the L3 page (for example, the page pointed to by                    **
 **  the last slot cannot be shared among different L3 pages), which makes                        **
 **  handling this L3 page in the same way we do for L2 on i386 (or L4 on amd64)                  **
 **  difficult. For most things we'll just pretend to have only 2 levels,                         **
 **  with the 2 high bits of the L2 index being in fact the index in the                          **
 **  L3.                                                                                          **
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
 **  ___________________________________________________________________________________________  **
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
#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MM_PAGE_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MM_PAGE_H__ __FILE__

#if !defined(__ASSEMBLY__) && !defined(__LINKER_SCRIPT__)
#include <memory-management/mm_types.h>
#endif /* !__LINKER_SCRIPT__ && !__ASSEMBLY__*/

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/*
 * Various page sizes in the different page table levels (PML4T/PDPT/PDT/PT).
 */
/* Page Directory Entry (PTE) */
#define PAGE_SHIFT			12		/* 4KiB */
#if defined(__LINKER_SCRIPT__)
#	define PAGE_SIZE				(1 << PAGE_SHIFT)
#else
#	define PAGE_SIZE				(CONCAT_TYPE_SUFFIX(1,ul) << PAGE_SHIFT)
#endif /* __LINKER_SCRIPT__ */
#define PAGE_MASK				(PAGE_SIZE - 1)
#define PAGE_SHIFT_4KiB		PAGE_SHIFT
#define PAGE_SIZE_4KiB		PAGE_SIZE
#define PAGE_MASK_4KiB		PAGE_MASK
#define PAGE_SHIFT_PTE		PAGE_SHIFT
#define PAGE_SIZE_PTE		PAGE_SIZE
#define PAGE_MASK_PTE		PAGE_MASK
/* Page Directory Entry (PDE) for x86 with PAE and without */
#define PAGE_SHIFT_2MiB		21		/* 2MiB */
#define PAGE_SIZE_2MiB		(CONCAT_TYPE_SUFFIX(1,ul) << PAGE_SHIFT_2MiB)
#define PAGE_MASK_2MiB		(PAGE_SIZE_2MiB - 1)
#define PAGE_SHIFT_4MiB		22		/* 4MiB */
#define PAGE_SIZE_4MiB		(CONCAT_TYPE_SUFFIX(1,ul) << PAGE_SHIFT_4MiB)
#define PAGE_MASK_4MiB		(PAGE_SIZE_4MiB - 1)
#ifdef CONFIG_MACHINE_X86_PAE
#	define PAGE_SHIFT_PDE	PAGE_SHIFT_2MiB
#	define PAGE_SIZE_PDE		PAGE_SIZE_2MiB
#	define PAGE_MASK_PDE		PAGE_MASK_2MiB
#else	/* !CONFIG_MACHINE_X86_PAE */
#	define PAGE_SHIFT_PDE	PAGE_SHIFT_4MiB
#	define PAGE_SIZE_PDE		PAGE_SIZE_4MiB
#	define PAGE_MASK_PDE		PAGE_MASK_4MiB
#endif /* CONFIG_MACHINE_X86_PAE */
/* Page Directory Pointer Entry (PDPE) */
#define PAGE_SHIFT_1GiB		30		/* 1GiB */
#define PAGE_SIZE_1GiB		(CONCAT_TYPE_SUFFIX(1,ul) << PAGE_SHIFT_1GiB)
#define PAGE_MASK_1GiB		(PAGE_SIZE_1GiB - 1)
#define PAGE_SHIFT_PDPE		PAGE_SHIFT_1GiB
#define PAGE_SIZE_PDPE		PAGE_SIZE_1GiB
#define PAGE_MASK_PDPE		PAGE_MASK_1GiB
/* Page Map Level 4 Entry (PML4E) */
#define PAGE_SHIFT_512GiB	39		/* 512GiB */
#define PAGE_SIZE_512GiB	_BITLLU(PAGE_SHIFT_512GiB)
#define PAGE_MASK_512GiB	(PAGE_SIZE_512GiB - 1)
#define PAGE_SHIFT_PML4E	PAGE_SHIFT_512GiB
#define PAGE_SIZE_PML4E		PAGE_SIZE_512GiB
#define PAGE_MASK_PML4E		PAGE_MASK_512GiB

#ifdef __x86_64__
#	define PAGE_PHYS_SHIFT	46
#	define PAGE_VIRT_SIFT	47
#else /* __x86_32__ */
#	ifdef CONFIG_MACHINE_X86_PAE
#		define PAGE_PHYS_SHIFT	44
#	else
#		define PAGE_PHYS_SHIFT	32
#	endif
#	define PAGE_VIRT_SIFT		32
#endif /* __x86_64__ */

#define PAGE_PHYS_MASK	((CONCAT_TYPE_SUFFIX(1,ull) << PAGE_PHYS_SHIFT) - 1)
#define PAGE_VIRT_MASK	((CONCAT_TYPE_SUFFIX(1,ull) << PAGE_VIRT_SHIFT) - 1)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MM_PAGE_H__ */
