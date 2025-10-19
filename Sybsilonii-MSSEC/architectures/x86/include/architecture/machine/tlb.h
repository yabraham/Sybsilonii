
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tlb.h                                                                           **
 **  Description: Intel x86 architecture Translation Lookaside-Buffer (TLB) operations.           **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_TLB__H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_TLB__H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#ifndef __ASSEMBLY__
#include <types.h>
#include <architecture/types.h>
#endif /* __ASSEMBLY__ */
#include <architecture/machine/machine_registers.h>

/* ___________________________________________________________________________________________________ */

#define __ARCH_HAS_TLB_INVALIDATE_ADDRESS_SUPPORT__

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_tlb_type_t {
	__x86_tlb_type_Invalid		= 0,
	__x86_tlb_type_L1_iTLB		= 1,	/* Instruction TLB (4K pages) */
	__x86_tlb_type_L1_iTLB2,			/* Instruction TLB (2/4M pages) */
	__x86_tlb_type_L1_dTLB,				/* Data TLB (4K pages) */
	__x86_tlb_type_L1_dTLB2,			/* Data TLB (2/4M pages) */
	__x86_tlb_type_L1_1GB_iTLB,		/* L1 1GB Page instruction TLB */
	__x86_tlb_type_L1_1GB_dTLB,		/* L1 1GB Page data TLB */
	__x86_tlb_type_L2_1GB_iTLB,		/* L2 1GB Page instruction TLB */
	__x86_tlb_type_L2_1GB_dTLB,		/* L2 1GB Page data TLB */
	__x86_tlb_type_L2_iTLB,				/* L2 Instruction TLB (4K pages) */
	__x86_tlb_type_L2_iTLB2,			/* L2 Instruction TLB (2/4M pages) */
	__x86_tlb_type_L2_dTLB,				/* L2 Data TLB (4K pages) */
	__x86_tlb_type_L2_dTLB2,			/* L2 Data TLB (2/4M pages) */
	__x86_tlb_type_L2_sTLB,				/* Shared L2 TLB (4K pages) */
	__x86_tlb_type_L2_sTLB2,			/* Shared L2 TLB (4K/2M pages) */
	__x86_tlb_type_NR_types,
} __arch_x86_tlb_type_t;

typedef enum __arch_x86_tlb_level {
	__x86_tlb_level_Invalid		= 0,
	__x86_tlb_level_L1			= 1,
	__x86_tlb_level_L2,
	__x86_tlb_level_L3,
	__x86_tlb_level_NR_levels,
} __arch_x86_tlb_level_t;

typedef struct __arch_x86_tlb_information {
	__arch_x86_tlb_type_t	ti_type;
	__arch_x86_tlb_level_t	ti_level;
	unsigned char				ti_associativity;
	size_t						ti_page_size;
	unsigned short				ti_nr_entries;
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
	const char				*	ti_text_description;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
} __arch_x86_tlb_information_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* !__ASSEMBLY__ */

#define _INIT_TLB_INFO_ENTRY(_type, _index, _assoc, _pagesize, _nr_entries)								\
	.ti_type = (_type),				.ti_descriptor_index = (_index),	.ti_associativity = (_assoc), 	\
	.ti_page_size = (_pagesize),	.ti_nr_entries = (_nr_entries)

#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
#	define INIT_TLB_INFO_ENTRY(_type, _index, _assoc, _linesize, _totalsize, _description)		\
		_INIT_TLB_INFO_ENTRY((_type), (_index), (_assoc), (_linesize), (_totalsize)), 			\
		.ti_text_description = (_description),
#else /* !CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
#	define INIT_TLB_INFO_ENTRY(_type, _index, _assoc, _linesize, _totalsize, _description)		\
		_INIT_TLB_INFO_ENTRY((_type), (_index), (_assoc), (_linesize), (_totalsize)),
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */

#ifndef __ASSEMBLY__

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_tlb_invalidate_address
 * -----------------------------------------------------------------------------------------------------
 * Description   : Invalidates from every level of the cache hierarchy in the cache coherence domain the
 *                 cache line that contains the linear address specified with the memory operand. If
 *                 that cache line contains modified data at any level of the cache hierarchy, that data
 *                 is written back to memory.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_tlb_invalidate_address (const void *restrict mem_addr) __asmlinkage __leafcall;
#define __arch_mm_tlb_invalidate_address __arch_x86_tlb_invalidate_address

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_TLB__H__ */
