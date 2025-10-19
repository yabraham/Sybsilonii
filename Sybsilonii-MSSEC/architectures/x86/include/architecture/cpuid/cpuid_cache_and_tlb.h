
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpuid_cache_and_tlb.h                                                           **
 **  Description: This file contains macros and definitions specific to CPUID Leaf 2H (Cache and  **
 **               TLB information).                                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   with CPUID Leaf 2h the processor returns information about the processor's internal TLBs    **
 **   cache and prefetch hardware.                                                                **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_CPUID_CACHE_AND_TLB_INFORMATION_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_CPUID_CACHE_AND_TLB_INFORMATION_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

enum {
	__x86_CPUID_Null_descriptor																			= 0x00,
	__x86_CPUID_iTLB_4_KB_pages_4_way_set_32_entries												= 0x01,
	__x86_CPUID_iTLB_4_MB_pages_fully_2_entries														= 0x02,
	__x86_CPUID_dTLB_4_KB_pages_4_way_set_64_entries												= 0x03,
	__x86_CPUID_dTLB_4_MB_pages_4_way_set_8_entries													= 0x04,
	__x86_CPUID_dTLB1_4_MB_pages_4_way_set_32_entries												= 0x05,
	__x86_CPUID_Cache_L1_iCache_8_KBs_4_way_set_32_byte_line_size								= 0x06,
	__x86_CPUID_Cache_L1_iCache_16_KBs_4_way_set_32_byte_line_size								= 0x08,
	__x86_CPUID_Cache_L1_iCache_32KBs_4_way_set_64_byte_line_size								= 0x09,
	__x86_CPUID_Cache_L1_dCache_8_KBs_2_way_set_32_byte_line_size								= 0x0A,
	__x86_CPUID_iTLB_4_MB_pages_4_way_set_4_entries													= 0x0B,
	__x86_CPUID_Cache_L1_dCache_16_KBs_4_way_set_32_byte_line_size								= 0x0C,
	__x86_CPUID_Cache_L1_dCache_16_KBs_4_way_set_64_byte_line_size								= 0x0D,
	__x86_CPUID_Cache_L1_dCache_24_KBs_6_way_set_64_byte_line_size								= 0x0E,
	__x86_CPUID_Cache_L2_cache_128_KBs_2_way_set_64_byte_line_size								= 0x1D,
	__x86_CPUID_Cache_L2_cache_256_KBs_8_way_set_64_byte_line_size								= 0x21,
	__x86_CPUID_Cache_L3_cache_512_KBs_4_way_set_64_byte_line_size_2_lines_per_sector	= 0x22,
	__x86_CPUID_Cache_L3_cache_1_MBs_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x23,
	__x86_CPUID_Cache_L2_cache_1_MBs_16_way_set_64_byte_line_size								= 0x24,
	__x86_CPUID_Cache_L3_cache_2_MBs_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x25,
	__x86_CPUID_Cache_L3_cache_4_MBs_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x29,
	__x86_CPUID_Cache_L1_dCache_32_KBs_8_way_set_64_byte_line_size								= 0x2C,
	__x86_CPUID_Cache_L1_iCache_32_KBs_8_way_set_64_byte_line_size								= 0x30,
	__x86_CPUID_Cache_L2_cache_128_KBs_4_way_set_32_byte_line_size								= 0x41,
	__x86_CPUID_Cache_L2_cache_256_KBs_4_way_set_32_byte_line_size								= 0x42,
	__x86_CPUID_Cache_L2_cache_512_KBs_4_way_set_32_byte_line_size								= 0x43,
	__x86_CPUID_Cache_L2_cache_1_MB_4_way_set_32_byte_line_size									= 0x44,
	__x86_CPUID_Cache_L2_cache_2_MB_4_way_set_32_byte_line_size									= 0x45,
	__x86_CPUID_Cache_L3_cache_4_MB_4_way_set_64_byte_line_size									= 0x46,
	__x86_CPUID_Cache_L3_cache_8_MB_8_way_set_64_byte_line_size									= 0x47,
	__x86_CPUID_Cache_L2_cache_3MB_12_way_set_64_byte_line_size									= 0x48,
	__x86_CPUID_Cache_L3_cache_4MB_16_way_set_64_byte_line_size									= 0x49,
	__x86_CPUID_L2_cache_4_MB_16_way_set_64_byte_line_size										= 0x49,
	__x86_CPUID_Cache_L3_cache_6MB_12_way_set_64_byte_line_size									= 0x4A,
	__x86_CPUID_Cache_L3_cache_8MB_16_way_set_64_byte_line_size									= 0x4B,
	__x86_CPUID_Cache_L3_cache_12MB_12_way_set_64_byte_line_size								= 0x4C,
	__x86_CPUID_Cache_L3_cache_16MB_16_way_set_64_byte_line_size								= 0x4D,
	__x86_CPUID_Cache_L2_cache_6MB_24_way_set_64_byte_line_size									= 0x4E,
	__x86_CPUID_iTLB_4_KB_pages_32_entries																= 0x4F,
	__x86_CPUID_iTLB_4_KB_and_2_MB_or_4_MB_pages_64_entries										= 0x50,
	__x86_CPUID_iTLB_4_KB_and_2_MB_or_4_MB_pages_128_entries										= 0x51,
	__x86_CPUID_iTLB_4_KB_and_2_MB_or_4_MB_pages_256_entries										= 0x52,
	__x86_CPUID_iTLB_2_MB_or_4_MB_pages_fully_7_entries											= 0x55,
	__x86_CPUID_dTLB0_4_MB_pages_4_way_set_16_entries												= 0x56,
	__x86_CPUID_dTLB0_4_KB_pages_4_way_16_entries													= 0x57,
	__x86_CPUID_dTLB0_4_KB_pages_fully_16_entries													= 0x59,
	__x86_CPUID_dTLB0_2_MB_or_4_MB_pages_4_way_set_32_entries									= 0x5A,
	__x86_CPUID_dTLB_4_KB_and_4_MB_pages_64_entries													= 0x5B,
	__x86_CPUID_dTLB_4_KB_and_4_MB_pages_128_entries												= 0x5C,
	__x86_CPUID_dTLB_4_KB_and_4_MB_pages_256_entries												= 0x5D,
	__x86_CPUID_Cache_L1_dCache_16_KB_8_way_set_64_byte_line_size								= 0x60,
	__x86_CPUID_iTLB_4_KB_pages_fully_48_entries														= 0x61,
	__x86_CPUID_dTLB_2_MB_or_4_MB_pages_4_way_set_32_entries										= 0x63,
	__x86_CPUID_dTLB_4_KB_pages_4_way_set_512_entries												= 0x64,
	__x86_CPUID_Cache_L1_dCache_8_KB_4_way_set_64_byte_line_size								= 0x66,
	__x86_CPUID_Cache_L1_dCache_16_KB_4_way_set_64_byte_line_size								= 0x67,
	__x86_CPUID_Cache_L1_dCache_32_KB_4_way_set_64_byte_line_size								= 0x68,
	__x86_CPUID_Cache_uTLB_4_KB_pages_8_way_set_64_entries										= 0x6A,
	__x86_CPUID_Cache_DTLB_4_KB_pages_8_way_set_256_entries										= 0x6B,
	__x86_CPUID_Cache_DTLB_2M_4M_pages_8_way_set_128_entries										= 0x6C,
	__x86_CPUID_Cache_DTLB_1_GByte_pages_fully_16_entries											= 0x6D,
	__x86_CPUID_Cache_Trace_12_K_uop_8_way_set_associative										= 0x70,
	__x86_CPUID_Cache_Trace_16_K_uop_8_way_set_associative										= 0x71,
	__x86_CPUID_Cache_Trace_32_K_uop_8_way_set_associative										= 0x72,
	__x86_CPUID_iTLB_2M_4M_pages_fully_8_entries														= 0x76,
	__x86_CPUID_Cache_L2_cache_1_MB_4_way_set_64byte_line_size									= 0x78,
	__x86_CPUID_Cache_L2_cache_128_KB_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x79,
	__x86_CPUID_Cache_L2_cache_256_KB_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x7A,
	__x86_CPUID_Cache_L2_cache_512_KB_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x7B,
	__x86_CPUID_Cache_L2_cache_1_MB_8_way_set_64_byte_line_size_2_lines_per_sector		= 0x7C,
	__x86_CPUID_Cache_L2_cache_2_MB_8_way_set_64byte_line_size									= 0x7D,
	__x86_CPUID_Cache_L2_cache_512_KB_2_way_set_64_byte_line_size								= 0x7F,
	__x86_CPUID_Cache_L2_cache_512_KB_8_way_set_64_byte_line_size								= 0x80,
	__x86_CPUID_Cache_L2_cache_256_KB_8_way_set_32_byte_line_size								= 0x82,
	__x86_CPUID_Cache_L2_cache_512_KB_8_way_set_32_byte_line_size								= 0x83,
	__x86_CPUID_Cache_L2_cache_1_MB_8_way_set_32_byte_line_size									= 0x84,
	__x86_CPUID_Cache_L2_cache_2_MB_8_way_set_32_byte_line_size									= 0x85,
	__x86_CPUID_Cache_L2_cache_512_KB_4_way_set_64_byte_line_size								= 0x86,
	__x86_CPUID_Cache_L2_cache_1_MB_8_way_set_64_byte_line_size									= 0x87,
	__x86_CPUID_DTLB_DTLB_4k_pages_fully_32_entries													= 0xA0,
	__x86_CPUID_iTLB_4_KB_pages_4_way_set_128_entries												= 0xB0,
	__x86_CPUID_iTLB_2M_pages_4_way_8_entries_or_4M_pages_4_way_4_entries					= 0xB1,
	__x86_CPUID_iTLB_4KB_pages_4_way_set_64_entries													= 0xB2,
	__x86_CPUID_dTLB_4_KB_pages_4_way_set_128_entries												= 0xB3,
	__x86_CPUID_dTLB1_4_KB_pages_4_way_256_entries													= 0xB4,
	__x86_CPUID_iTLB_4KB_pages_8_way_set_64_entries													= 0xB5,
	__x86_CPUID_iTLB_4KB_pages_8_way_set_128_entries												= 0xB6,
	__x86_CPUID_dTLB1_4_KB_pages_4_way_64_entries													= 0xBA,
	__x86_CPUID_dTLB_4_KB_and_4_MB_pages_4_way_8_entries											= 0xC0,
	__x86_CPUID_STLB_Shared_L2_TLB_4_KB_2MB_pages_8_way_1024_entries							= 0xC1,
	__x86_CPUID_DTLB_DTLB_4_KB_2_MB_pages_4_way_16_entries										= 0xC2,
	__x86_CPUID_STLB_Shared_L2_TLB_4_KB_2_MB_pages_6_way_1536_entries							= 0xC3,
	__x86_CPUID_DTLB_DTLB_2M_4M_Byte_pages_4_way_32_entries										= 0xC4,
	__x86_CPUID_STLB_Shared_L2_TLB_4_KB_pages_4_way_512_entries									= 0xCA,
	__x86_CPUID_Cache_L3_cache_512_KB_4_way_set_64_byte_line_size								= 0xD0,
	__x86_CPUID_Cache_L3_cache_1_MB_4_way_set_64_byte_line_size									= 0xD1,
	__x86_CPUID_Cache_L3_cache_2_MB_4_way_set_64_byte_line_size									= 0xD2,
	__x86_CPUID_Cache_L3_cache_1_MB_8_way_set_64_byte_line_size									= 0xD6,
	__x86_CPUID_Cache_L3_cache_2_MB_8_way_set_64_byte_line_size									= 0xD7,
	__x86_CPUID_Cache_L3_cache_4_MB_8_way_set_64_byte_line_size									= 0xD8,
	__x86_CPUID_Cache_L3_cache_1.5_MB_12_way_set_64_byte_line_size								= 0xDC,
	__x86_CPUID_Cache_L3_cache_3_MB_12_way_set_64_byte_line_size								= 0xDD,
	__x86_CPUID_Cache_L3_cache_6_MB_12_way_set_64_byte_line_size								= 0xDE,
	__x86_CPUID_Cache_L3_cache_2_MB_16_way_set_64_byte_line_size								= 0xE2,
	__x86_CPUID_Cache_L3_cache_4_MB_16_way_set_64_byte_line_size								= 0xE3,
	__x86_CPUID_Cache_L3_cache_8_MB_16_way_set_64_byte_line_size								= 0xE4,
	__x86_CPUID_Cache_L3_cache_12MB_24_way_set_64_byte_line_size								= 0xEA,
	__x86_CPUID_Cache_L3_cache_18MB_24_way_set_64_byte_line_size								= 0xEB,
	__x86_CPUID_Cache_L3_cache_24MB_24_way_set_64_byte_line_size								= 0xEC,
	__x86_CPUID_Prefetch_64_Byte_prefetching															= 0xF0,
	__x86_CPUID_Prefetch_128_Byte_prefetching															= 0xF1,
};

#endif /* !__ASSEMBLY__ */

#endif /* __SYBSILONII_ARCHITECTURE_X86_CPUID_CACHE_AND_TLB_INFORMATION_H__ */
