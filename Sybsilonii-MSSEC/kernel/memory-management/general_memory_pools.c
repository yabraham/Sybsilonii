
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel/memory-management/general_memory_pools.c                                **
 **  Description : The kernel standard general memory pools are defined here.                     **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <system/configuration.h>
#include <memory-management.h>
#include <kernel/kernel_objects_pools.h>
#include <classes/thread.h>
#include <classes/threads/thread_classes.h>

/* ---------------------------------------------------------------------------------------------------- */

#if !defined(PAGE_SIZE)
#	error The architecture page size (PAGE_SIZE) is not defined!
#endif /* !__ARCH_DATAPATH_WIDTH__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/**
  * _______________________________________________________________________________________________
  * Kernel objects pools cache.
 **/

extern const kernel_thread_t 					_KernelThreadClass_;				/* Kernel thread */
extern const system_thread_t 					_SystemThreadClass_;				/* System-level kernel-mode thread */
extern const driver_thread_t					_DriverThreadClass_;				/* Driver-level kernel-mode thread */
extern const userland_thread_t				_UserlandThreadClass_;			/* Userspace application thread */
extern const mm_memory_segment_t				_MemorySegmentClass_;			/* Memory segment */
extern const mm_program_memory_segment_t	_ProgramMemorySegmentClass_;	/* Program segment */

const objects_pool_cache_descriptor_t __sys_mm_kernel_objects_pool_descrtable [] = {
	[__sys_KERNEL_OBJSPOOL_KTHREADS]				= { .opd_label = "Kernel_Thread-Objects-Pool", 		.opd_type = &_KernelThreadClass_, 			.opd_count = __sys_max_CPUs,			},
	[__sys_KERNEL_OBJSPOOL_SYS_THREADS]			= { .opd_label = "System_Thread-Objects-Pool", 		.opd_type = &_SystemThreadClass_,			.opd_count = __sys_max_CPUs,			},
	[__sys_KERNEL_OBJSPOOL_DRV_THREADS]			= { .opd_label = "Driver_Thread-Objects-Pool",		.opd_type = &_DriverThreadClass_,			.opd_count = __sys_max_CPUs * 10,	},
	[__sys_KERNEL_OBJSPOOL_USER_THREADS]		= { .opd_label = "Userland_Thread-Objects-Pool",	.opd_type = &_UserlandThreadClass_,			.opd_count = __sys_max_CPUs * 100,	},
	[__sys_KERNEL_OBJSPOOL_MEMORY_SEGMENTS]	= { .opd_label = "Memory-Segments-Pool",				.opd_type = &_MemorySegmentClass_,			.opd_count = __sys_max_CPUs * 10,	},
	[__sys_KERNEL_OBJSPOOL_PROGRAM_SEGMENTS]	= { .opd_label = "Program-Segments-Pool",				.opd_type = &_ProgramMemorySegmentClass_,	.opd_count = __sys_max_CPUs * 100,	},
};

const unsigned int  __sys_mm_kernel_objects_pool_nr_descriptors = array_capacity(__sys_mm_kernel_objects_pool_descrtable);

/* A BIG NOTE:
 * Take into account that each slab hosting pools of larger than a pointer (word length)
 * will also hold almost 32 bytes (for 32bit platforms) or 64 bytes (for 64bit platforms)
 * at the beginning of the page for the slab header. */
const mm_memory_pool_descriptor_t __sys_mm_kernel_memory_pool_desc_table [] = {
	{ .name = "memory_pool-1_byte",		 .size = 1,		 .alignment = (1ul << 0),	},
	{ .name = "memory_pool-2_bytes",		 .size = 2,		 .alignment = (1ul << 1),	},
	{ .name = "memory_pool-4_bytes",		 .size = 4,		 .alignment = (1ul << 2),	},
	{ .name = "memory_pool-6_bytes",		 .size = 6,		 .alignment = (1ul << 2),	},
	{ .name = "memory_pool-8_bytes",		 .size = 8,		 .alignment = (1ul << 3),	},
	{ .name = "memory_pool-12_bytes",	 .size = 12,	 .alignment = (1ul << 3),	},
	{ .name = "memory_pool-16_bytes",	 .size = 16,	 .alignment = (1ul << 4),	},
	{ .name = "memory_pool-20_bytes",	 .size = 20,	 .alignment = (1ul << 4),	},
	{ .name = "memory_pool-24_bytes",	 .size = 24,	 .alignment = (1ul << 4),	},
	{ .name = "memory_pool-28_bytes",	 .size = 28,	 .alignment = (1ul << 4),	},
	{ .name = "memory_pool-32_bytes",	 .size = 32,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-36_bytes",	 .size = 36,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-40_bytes",	 .size = 40,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-44_bytes",	 .size = 44,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-48_bytes",	 .size = 48,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-52_bytes",	 .size = 52,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-56_bytes",	 .size = 56,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-60_bytes",	 .size = 60,	 .alignment = (1ul << 5),	},
	{ .name = "memory_pool-64_bytes",	 .size = 64,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-68_bytes",	 .size = 68,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-72_bytes",	 .size = 72,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-76_bytes",	 .size = 76,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-80_bytes",	 .size = 80,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-84_bytes",	 .size = 84,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-88_bytes",	 .size = 88,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-92_bytes",	 .size = 92,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-96_bytes",	 .size = 96,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-100_bytes",	 .size = 100,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-104_bytes",	 .size = 104,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-108_bytes",	 .size = 108,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-112_bytes",	 .size = 112,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-116_bytes",	 .size = 116,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-120_bytes",	 .size = 120,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-124_bytes",	 .size = 124,	 .alignment = (1ul << 6),	},
	{ .name = "memory_pool-128_bytes",	 .size = 128,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-132_bytes",	 .size = 132,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-136_bytes",	 .size = 136,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-140_bytes",	 .size = 140,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-144_bytes",	 .size = 144,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-148_bytes",	 .size = 148,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-152_bytes",	 .size = 152,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-156_bytes",	 .size = 156,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-160_bytes",	 .size = 160,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-192_bytes",	 .size = 192,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-224_bytes",	 .size = 224,	 .alignment = (1ul << 7),	},
	{ .name = "memory_pool-256_bytes",	 .size = 254,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-384_bytes",	 .size = 384,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-400_bytes",	 .size = 400,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-416_bytes",	 .size = 416,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-448_bytes",	 .size = 448,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-464_bytes",	 .size = 464,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-480_bytes",	 .size = 480,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-496_bytes",	 .size = 496,	 .alignment = (1ul << 8),	},
	{ .name = "memory_pool-512_bytes",	 .size = 512,	 .alignment = (1ul << 9),	},
	{ .name = "memory_pool-640_bytes",	 .size = 640,	 .alignment = (1ul << 9),	},
	{ .name = "memory_pool-768_bytes",	 .size = 768,	 .alignment = (1ul << 9),	},
	{ .name = "memory_pool-896_bytes",	 .size = 896,	 .alignment = (1ul << 9),	},
	{ .name = "memory_pool-960_bytes",	 .size = 960,	 .alignment = (1ul << 9),	},
#if PAGE_SIZE > 1024
	{ .name = "memory_pool-1024_bytes",	 .size = 1024,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1152_bytes",	 .size = 1152,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1280_bytes",	 .size = 1280,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1536_bytes",	 .size = 1536,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1544_bytes",	 .size = 1544,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1552_bytes",	 .size = 1552,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1568_bytes",	 .size = 1568,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1600_bytes",	 .size = 1600,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1616_bytes",	 .size = 1616,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1632_bytes",	 .size = 1632,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1664_bytes",	 .size = 1664,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1680_bytes",	 .size = 1680,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1696_bytes",	 .size = 1696,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1728_bytes",	 .size = 1728,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1792_bytes",	 .size = 1792,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-1892_bytes",	 .size = 1892,	 .alignment = (1ul << 10),	},
#if PAGE_SIZE > 2048
	{ .name = "memory_pool-2032_bytes",	 .size = 2032,	 .alignment = (1ul << 10),	},
	{ .name = "memory_pool-2048_bytes",  .size = 2048,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2080_bytes",  .size = 2080,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2112_bytes",  .size = 2112,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2144_bytes",  .size = 2144,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2176_bytes",  .size = 2176,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2208_bytes",  .size = 2208,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2240_bytes",  .size = 2240,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2272_bytes",  .size = 2272,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2304_bytes",  .size = 2304,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2336_bytes",  .size = 2336,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2368_bytes",  .size = 2368,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2400_bytes",  .size = 2400,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2432_bytes",  .size = 2432,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2464_bytes",  .size = 2464,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2496_bytes",  .size = 2496,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2528_bytes",  .size = 2528,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2560_bytes",  .size = 2560,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2592_bytes",  .size = 2592,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2624_bytes",  .size = 2624,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2656_bytes",  .size = 2656,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2688_bytes",  .size = 2688,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2720_bytes",  .size = 2720,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2752_bytes",  .size = 2752,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2784_bytes",  .size = 2784,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2816_bytes",  .size = 2816,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2848_bytes",  .size = 2848,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2880_bytes",  .size = 2880,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2912_bytes",  .size = 2912,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2944_bytes",  .size = 2944,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-2976_bytes",  .size = 2976,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3008_bytes",  .size = 3008,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3040_bytes",  .size = 3040,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3072_bytes",  .size = 3072,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3104_bytes",  .size = 3104,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3136_bytes",  .size = 3136,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3168_bytes",  .size = 3168,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3200_bytes",  .size = 3200,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3232_bytes",  .size = 3232,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3264_bytes",  .size = 3264,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3296_bytes",  .size = 3296,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3328_bytes",  .size = 3328,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3360_bytes",  .size = 3360,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3392_bytes",  .size = 3392,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3424_bytes",  .size = 3424,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3456_bytes",  .size = 3456,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3488_bytes",  .size = 3488,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3520_bytes",  .size = 3520,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3552_bytes",  .size = 3552,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3584_bytes",  .size = 3584,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3616_bytes",  .size = 3616,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3648_bytes",  .size = 3648,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3680_bytes",  .size = 3680,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3712_bytes",  .size = 3712,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3744_bytes",  .size = 3744,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3776_bytes",  .size = 3776,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3808_bytes",  .size = 3808,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3840_bytes",  .size = 3840,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3872_bytes",  .size = 3872,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3904_bytes",  .size = 3904,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3936_bytes",  .size = 3936,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-3968_bytes",  .size = 3968,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-4000_bytes",  .size = 4000,  .alignment = (1ul << 11),	},
	{ .name = "memory_pool-4032_bytes",  .size = 4032,	 .alignment = (1ul << 11),	},
#if PAGE_SIZE > 4096
	{ .name = "memory_pool-4064_bytes",  .size = 4064,	 .alignment = (1ul << 11),	},
	{ .name = "memory_pool-4096_bytes",  .size = 4096,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4160_bytes",  .size = 4160,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4224_bytes",  .size = 4224,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4288_bytes",  .size = 4288,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4352_bytes",  .size = 4352,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4416_bytes",  .size = 4416,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4480_bytes",  .size = 4480,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4544_bytes",  .size = 4544,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4608_bytes",  .size = 4608,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4672_bytes",  .size = 4672,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4736_bytes",  .size = 4736,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4800_bytes",  .size = 4800,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4864_bytes",  .size = 4864,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4928_bytes",  .size = 4928,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-4992_bytes",  .size = 4992,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5056_bytes",  .size = 5056,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5120_bytes",  .size = 5120,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5184_bytes",  .size = 5184,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5248_bytes",  .size = 5248,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5312_bytes",  .size = 5312,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5376_bytes",  .size = 5376,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5440_bytes",  .size = 5440,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5504_bytes",  .size = 5504,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5568_bytes",  .size = 5568,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5632_bytes",  .size = 5632,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5696_bytes",  .size = 5696,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5760_bytes",  .size = 5760,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5824_bytes",  .size = 5824,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5888_bytes",  .size = 5888,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-5952_bytes",  .size = 5952,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6016_bytes",  .size = 6016,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6080_bytes",  .size = 6080,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6144_bytes",  .size = 6144,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6208_bytes",  .size = 6208,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6272_bytes",  .size = 6272,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6336_bytes",  .size = 6336,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6400_bytes",  .size = 6400,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6464_bytes",  .size = 6464,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6528_bytes",  .size = 6528,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6592_bytes",  .size = 6592,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6656_bytes",  .size = 6656,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6720_bytes",  .size = 6720,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6784_bytes",  .size = 6784,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6848_bytes",  .size = 6848,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6912_bytes",  .size = 6912,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-6976_bytes",  .size = 6976,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7040_bytes",  .size = 7040,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7104_bytes",  .size = 7104,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7168_bytes",  .size = 7168,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7232_bytes",  .size = 7232,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7296_bytes",  .size = 7296,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7360_bytes",  .size = 7360,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7424_bytes",  .size = 7424,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7488_bytes",  .size = 7488,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7552_bytes",  .size = 7552,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7616_bytes",  .size = 7616,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7680_bytes",  .size = 7680,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7744_bytes",  .size = 7744,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7808_bytes",  .size = 7808,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7872_bytes",  .size = 7872,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-7936_bytes",  .size = 7936,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-8000_bytes",  .size = 8000,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-8064_bytes",  .size = 8064,  .alignment = (1ul << 12),	},
#if PAGE_SIZE > 8192
	{ .name = "memory_pool-8128_bytes",  .size = 8128,  .alignment = (1ul << 12),	},
	{ .name = "memory_pool-8192_bytes",  .size = 8192,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8256_bytes",  .size = 8256,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8320_bytes",  .size = 8320,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8384_bytes",  .size = 8384,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8448_bytes",  .size = 8448,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8576_bytes",  .size = 8576,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8704_bytes",  .size = 8704,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8832_bytes",  .size = 8832,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-8960_bytes",  .size = 8960,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9088_bytes",  .size = 9088,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9216_bytes",  .size = 9216,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9344_bytes",  .size = 9344,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9472_bytes",  .size = 9472,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9600_bytes",  .size = 9600,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9728_bytes",  .size = 9728,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9856_bytes",  .size = 9856,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-9984_bytes",  .size = 9984,  .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10112_bytes", .size = 10112, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10240_bytes", .size = 10240, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10368_bytes", .size = 10368, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10496_bytes", .size = 10496, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10624_bytes", .size = 10624, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10752_bytes", .size = 10752, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-10880_bytes", .size = 10880, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11008_bytes", .size = 11008, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11136_bytes", .size = 11136, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11264_bytes", .size = 11264, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11392_bytes", .size = 11392, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11520_bytes", .size = 11520, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11648_bytes", .size = 11648, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11776_bytes", .size = 11776, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-11904_bytes", .size = 11904, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12032_bytes", .size = 12032, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12160_bytes", .size = 12160, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12288_bytes", .size = 12288, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12416_bytes", .size = 12416, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12544_bytes", .size = 12544, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12672_bytes", .size = 12672, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12800_bytes", .size = 12800, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-12928_bytes", .size = 12928, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13056_bytes", .size = 13056, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13184_bytes", .size = 13184, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13312_bytes", .size = 13312, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13440_bytes", .size = 13440, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13568_bytes", .size = 13568, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13696_bytes", .size = 13696, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13824_bytes", .size = 13824, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-13952_bytes", .size = 13952, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14080_bytes", .size = 14080, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14208_bytes", .size = 14208, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14336_bytes", .size = 14336, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14464_bytes", .size = 14464, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14592_bytes", .size = 14592, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14720_bytes", .size = 14720, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14848_bytes", .size = 14848, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-14976_bytes", .size = 14976, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15104_bytes", .size = 15104, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15232_bytes", .size = 15232, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15360_bytes", .size = 15360, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15488_bytes", .size = 15488, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15616_bytes", .size = 15616, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15744_bytes", .size = 15744, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-15872_bytes", .size = 15872, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-16000_bytes", .size = 16000, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-16128_bytes", .size = 16128, .alignment = (1ul << 13),	},
	{ .name = "memory_pool-16256_bytes", .size = 16256, .alignment = (1ul << 13),	},
#if PAGE_SIZE > 16384
	{ .name = "memory_pool-16384_bytes", .size = 16384, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-16640_bytes", .size = 16640, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-16896_bytes", .size = 16896, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-17152_bytes", .size = 17152, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-17408_bytes", .size = 17408, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-17664_bytes", .size = 17664, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-17920_bytes", .size = 17920, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-18176_bytes", .size = 18176, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-18432_bytes", .size = 18432, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-18688_bytes", .size = 18688, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-18944_bytes", .size = 18944, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-19200_bytes", .size = 19200, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-19456_bytes", .size = 19456, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-19712_bytes", .size = 19712, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-19968_bytes", .size = 19968, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-20224_bytes", .size = 20224, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-20480_bytes", .size = 20480, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-20736_bytes", .size = 20736, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-20992_bytes", .size = 20992, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-21248_bytes", .size = 21248, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-21504_bytes", .size = 21504, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-21760_bytes", .size = 21760, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-22016_bytes", .size = 22016, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-22272_bytes", .size = 22272, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-22528_bytes", .size = 22528, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-22784_bytes", .size = 22784, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-23040_bytes", .size = 23040, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-23296_bytes", .size = 23296, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-23552_bytes", .size = 23552, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-23808_bytes", .size = 23808, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-24064_bytes", .size = 24064, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-24320_bytes", .size = 24320, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-24576_bytes", .size = 24576, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-24832_bytes", .size = 24832, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-25088_bytes", .size = 25088, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-25344_bytes", .size = 25344, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-25600_bytes", .size = 25600, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-25856_bytes", .size = 25856, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-26112_bytes", .size = 26112, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-26368_bytes", .size = 26368, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-26624_bytes", .size = 26624, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-26880_bytes", .size = 26880, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-27136_bytes", .size = 27136, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-27392_bytes", .size = 27392, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-27648_bytes", .size = 27648, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-27904_bytes", .size = 27904, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-28160_bytes", .size = 28160, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-28416_bytes", .size = 28416, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-28672_bytes", .size = 28672, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-28928_bytes", .size = 28928, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-29184_bytes", .size = 29184, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-29440_bytes", .size = 29440, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-29696_bytes", .size = 29696, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-29952_bytes", .size = 29952, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-30208_bytes", .size = 30208, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-30464_bytes", .size = 30464, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-30720_bytes", .size = 30720, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-30976_bytes", .size = 30976, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-31232_bytes", .size = 31232, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-31488_bytes", .size = 31488, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-31744_bytes", .size = 31744, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-32000_bytes", .size = 32000, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-32256_bytes", .size = 32256, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-32512_bytes", .size = 32512, .alignment = (1ul << 14),	},
	{ .name = "memory_pool-32768_bytes", .size = 32768, .alignment = (1ul << 14),	},
#endif /* PAGE_SIZE > 16384 */
#endif /* PAGE_SIZE > 8192 */
#endif /* PAGE_SIZE > 4096 */
#endif /* PAGE_SIZE > 2048 */
#endif /* PAGE_SIZE > 1024 */
};

const unsigned int  __sys_mm_kernel_memory_pool_nr_descriptors = array_capacity(__sys_mm_kernel_memory_pool_desc_table);

memory_pools_cache_t __sys_mm_kernel_memory_pools_cache;
memory_pool_t __sys_mm_kernel_memory_pools [array_capacity(__sys_mm_kernel_memory_pool_desc_table)];
const unsigned int __sys_mm_kernel_nr_memory_pools = array_capacity(__sys_mm_kernel_memory_pools);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
