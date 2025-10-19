
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cache.S                                                                         **
 **  Description: Processor cache operation functions.                                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

#include <assembler.h>
#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/cache.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * ________________________________________________________________________________________________________________
 * Fetches the line of data from memory that contains the byte specified with the source operand to a location
 * in the cache hierarchy specified by a locality hint:
 *   T0 (temporal data) prefetch data into all levels of the cache hierarchy.
 *   T1 (temporal data with respect to first level cache misses) prefetch data into level 2 cache and higher.
 *   T2 (temporal data with respect to second level cache misses) prefetch data into level 3 cache and higher, or
 * an implementation-specific choice.
 *   NTA (non-temporal data with respect to all cache levels) prefetch data into non-temporal cache structure and
 * into a location close to the processor, minimizing cache pollution.
 * The source operand is a byte memory location. (The locality hints are encoded into the machine level instruction
 * using bits 3 through 5 of the ModR/M byte.)
 * If the line selected is already present in the cache hierarchy at a level closer to the processor, no data movement
 * occurs. Prefetches from uncacheable or WC memory are ignored.
 * The PREFETCHh instruction is merely a hint and does not affect program behavior. If executed, this instruction
 * moves data closer to the processor in anticipation of future use.
 */

/*
 * extern void __arch_x86_cache_prefetch_all_levels (const char* line);
 */
	.globl __arch_x86_cache_prefetch_all_levels
	.type	__arch_x86_cache_prefetch_all_levels, @function
__arch_x86_cache_prefetch_all_levels:
/*
 * Parameters:
 *  @reg_di = @line : the memory line to be prefetched.
 */
	prefetcht0 (%reg_di)
	ret
	.size __arch_x86_cache_prefetch_all_levels, . - __arch_x86_cache_prefetch_all_levels

/*
 * extern void __arch_x86_cache_prefetch_to_l2l1 (const char* line);
 */
	.globl __arch_x86_cache_prefetch_to_l2l1
	.type	__arch_x86_cache_prefetch_to_l2l1, @function
__arch_x86_cache_prefetch_to_l2l1:
/*
 * Parameters:
 *  @reg_di = @line : the memory line to be prefetched.
 */
	prefetcht1 (%reg_di)
	ret
	.size __arch_x86_cache_prefetch_to_l2l1, . - __arch_x86_cache_prefetch_to_l2l1

/*
 * extern void __arch_x86_cache_prefetch_to_l3l2l1 (const char* line);
 */
	.globl __arch_x86_cache_prefetch_to_l3l2l1
	.type	__arch_x86_cache_prefetch_to_l3l2l1, @function
__arch_x86_cache_prefetch_to_l3l2l1:
/*
 * Parameters:
 *  @reg_di = @line : the memory line to be prefetched.
 */
	prefetcht2 (%reg_di)
	ret
	.size __arch_x86_cache_prefetch_to_l3l2l1, . - __arch_x86_cache_prefetch_to_l3l2l1

/*
 * ________________________________________________________________________________________________________________
 * Fetches the cache line of data from memory that contains the byte specified with the source operand to a location
 * in the 1st or 2nd level cache and invalidates other cached instances of the line.
 * The source operand is a byte memory location. If the line selected is already present in the lowest level cache
 * and is already in an exclusively owned state, no data movement occurs. Prefetches from non-writeback memory are
 * ignored.
 * The PREFETCHW instruction is merely a hint and does not affect program behavior. If executed, this instruction
 * moves data closer to the processor and invalidates other cached copies in anticipation of the line being written to
 * in the future.
 */

/*
 * extern void __arch_x86_cache_prefetch_write_to_l2l1 (const char* line);
 */
	.globl __arch_x86_cache_prefetch_write_to_l3l2l1
	.type	__arch_x86_cache_prefetch_write_to_l3l2l1, @function
__arch_x86_cache_prefetch_write_to_l3l2l1:
/*
 * Parameters:
 *  @reg_di = @line : the memory line to be prefetched.
 */
	prefetchw (%reg_di)
	ret
	.size __arch_x86_cache_prefetch_write_to_l3l2l1, . - __arch_x86_cache_prefetch_write_to_l3l2l1

/*
 * ________________________________________________________________________________________________________________
 *
 * Invalidates from every level of the cache hierarchy in the cache coherence domain the cache line that contains the
 * linear address specified with the memory operand. If that cache line contains modified data at any level of the
 * cache hierarchy, that data is written back to memory. The source operand is a byte memory location.
 *
 * Executions of the CLFLUSH instruction are ordered with respect to each other and with respect to writes,
 * locked read-modify-write instructions, fence instructions, and executions of CLFLUSHOPT to the same cache line.
 * They are not ordered with respect to executions of CLFLUSHOPT to different cache lines.
 * The CLFLUSH instruction can be used at all privilege levels and is subject to all permission
 * checking and faults associated with a byte load (and in addition, a CLFLUSH instruction is allowed
 * to flush a linear address in an executeonly segment). Like a load, the CLFLUSH instruction sets the A
 * bit but not the D bit in the page tables.
 * In some implementations, the CLFLUSH instruction may always cause transactional abort with Transactional
 * Synchronization Extensions (TSX). The CLFLUSH instruction is not expected to be commonly used inside typical
 * transactional regions. However, programmers must not rely on CLFLUSH instruction to force a transactional
 * abort, since whether they cause transactional abort is implementation dependent.
 *
 * The availability of CLFLUSH is indicated by the presence of the CPUID feature f *lag CLFSH
 * (CPUID.01H:EDX[bit 19]). The aligned cache line size affected is also indicated with the CPUID instruction
 * (bits 8 through 15 of the EBX register when the initial value in the EAX register is 1).
 */

/*
 * extern void __arch_x86_writeback_invalidate_cacheline (unsigned long addr);
 */
	.globl __arch_x86_writeback_invalidate_cacheline
	.type	__arch_x86_writeback_invalidate_cacheline, @function
__arch_x86_writeback_invalidate_cacheline:
/*
 * Parameters:
 *  @reg_di : the memory address in the cache line to be invalidated.
 */
	clflush (%reg_di)
	ret
	.size __arch_x86_writeback_invalidate_cacheline, . - __arch_x86_writeback_invalidate_cacheline

/*
 * ___________________________________________________________________________________________________________
 * Invalidates from every level of the cache hierarchy in the cache coherence domain the cache line
 * that contains the linear address specified with the memory operand. If that cache line contains modified
 * data at any level of the cache hierarchy, that data is written back to memory. The source operand is a
 * byte memory location.
 */

/*
 * extern void __arch_x86_writeback_inv_cacheline_optimized (unsigned long addr);
 */
	.globl __arch_x86_invalidate_cacheline_optimized
	.type	__arch_x86_invalidate_cacheline_optimized, @function
__arch_x86_invalidate_cacheline_optimized:
/*
 * Parameters:
 *  @reg_di : the memory address in the cache line to be invalidated.
 */
	clflushopt (%reg_di)
	ret
	.size __arch_x86_invalidate_cacheline_optimized, . - __arch_x86_invalidate_cacheline_optimized

/*
 * ________________________________________________________________________________________________________________
 * CLWB writes back to memory the cache line (if modified) that contains the linear address specified with the memory
 * operand from any level of the cache hierarchy in the cache coherence domain. The line may be retained in the
 * cache hierarchy in non-modified state. Retaining the line in the cache hierarchy is a performance optimization
 * (treated as a hint by hardware) to reduce the possibility of cache miss on a subsequent access. Hardware may
 * choose to retain the line at any of the levels in the cache hierarchy, and in some cases, may invalidate the line from
 * the cache hierarchy.
 * The availability of CLWB instruction is indicated by the presence of the CPUID feature flag CLWB (bit 24 of the EBX
 * register, see `CPUID - CPU Identification'). The aligned cache line size affected is also indicated
 * with the CPUID instruction (bits 8 through 15 of the EBX register when the initial value in the EAX register is 1).
 */

/*
 * extern void __arch_x86_writeback_cacheline (unsigned long addr);
 */
	.globl __arch_x86_writeback_cacheline
	.type	__arch_x86_writeback_cacheline, @function
__arch_x86_writeback_cacheline:
/*
 * Parameters:
 *  @reg_di : the memory address in the cache line to be written back.
 */
	clwb	(%reg_di)
	ret
	.size __arch_x86_writeback_cacheline, . - __arch_x86_writeback_cacheline

/*
 * extern void __arch_x86_invalidate_internal_caches (void);
 */
	.globl __arch_x86_invalidate_internal_caches
	.type	__arch_x86_invalidate_internal_caches, @function
__arch_x86_invalidate_internal_caches:
/*
 * ________________________________________________________________________________________________________________
 * INVD invalidates (flushes) the processor's internal caches and issues a special-function bus cycle that directs
 * external caches to also flush themselves. Data held in internal caches is not written back to main memory.
 * After executing this instruction, the processor does not wait for the external caches to complete their flushing
 * operation before proceeding with instruction execution. It is the responsibility of hardware to respond to the
 * cache flush signal.
 * Use this instruction with care. Data cached internally and not written back to main memory will be lost.
 * Note that any data from an external device to main memory (for example, via a PCIWrite) can be temporarily
 * stored in the caches; these data can be lost when an INVD instruction is executed. Unless there is a specific
 * requirement or benefit to flushing caches without writing back modified cache lines (for example, temporary memory,
 * testing, or fault recovery where cache coherency with main memory is not a concern), software should instead use the
 * WBINVD instruction.
 */
	invd
	ret
	.size __arch_x86_invalidate_internal_caches, . - __arch_x86_invalidate_internal_caches

/*
 * extern void __arch_x86_writeback_invalidate_cache (void);
 */
	.globl __arch_x86_writeback_invalidate_cache
	.type	__arch_x86_writeback_invalidate_cache, @function
__arch_x86_writeback_invalidate_cache:
/*
 * ________________________________________________________________________________________________________________
 * Writes back all modified cache lines in the processor's internal cache to main memory and invalidates (flushes)
 * the internal caches. The instruction then issues a special-function bus cycle that directs external caches to
 * also write back modified data and another bus cycle to indicate that the external caches should be invalidated.
 * After executing this instruction, the processor does not wait for the external caches to complete their write-back
 * and flushing operations before proceeding with instruction execution. It is the responsibility of hardware to
 * respond to the cache write-back and flush signals. The amount of time or cycles for WBINVD to complete will
 * vary due to size and other factors of different cache hierarchies. As a consequence, the use of the WBINVD
 * instruction can have an impact on logical processor interrupt/event response time. Additional information of
 * WBINVD behavior in a cache hierarchy with hierarchical sharing topology can be found in Chapter 2 of the Intel
 * 64 and IA-32 Architectures Software Developer's Manual, Volume 3A.
 */
	wbinvd
	ret
	.size __arch_x86_writeback_invalidate_cache, . - __arch_x86_writeback_invalidate_cache

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
