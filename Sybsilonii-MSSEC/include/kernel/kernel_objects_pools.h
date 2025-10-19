
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel_objects_pool.h                                                          **
 **  Description : The Kernel standard general-purpose memory allocators.                         **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_KERNEL_OBJECTS_POOL_H__ )
#define __SYBSILONII_KERNEL_OBJECTS_POOL_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management.h>
#include <system/physmemzones.h>
#include <error-handling/error.h>
#include <boot/kernel_bootstrap_parameters.h>

/* --------------------------------------------------------------------------------------------------- */

enum {
	__sys_KERNEL_OBJSPOOL_KTHREADS,
	__sys_KERNEL_OBJSPOOL_SYS_THREADS,
	__sys_KERNEL_OBJSPOOL_DRV_THREADS,
	__sys_KERNEL_OBJSPOOL_USER_THREADS,
	__sys_KERNEL_OBJSPOOL_MEMORY_SEGMENTS,
	__sys_KERNEL_OBJSPOOL_PROGRAM_SEGMENTS,
};

extern const objects_pool_cache_descriptor_t __sys_mm_kernel_objects_pool_descrtable[];
extern const unsigned int __sys_mm_kernel_objects_pool_nr_descriptors;

static inline void* __objpool_allocate_kernel_thread (void) { return objects_pool_cache_allocate(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_KTHREADS]); }
static inline void __objpool_free_kernel_thread (void* kthread) { objects_pool_cache_free(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_KTHREADS], kthread); }

static inline void* __objpool_allocate_system_thread (void) { return objects_pool_cache_allocate(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_SYS_THREADS]); }
static inline void __objpool_free_system_thread (void* sys_thread) { objects_pool_cache_free(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_SYS_THREADS], sys_thread); }

static inline void* __objpool_allocate_driver_thread (void) { return objects_pool_cache_allocate(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_DRV_THREADS]); }
static inline void __objpool_free_driver_thread (void* drv_thread) { objects_pool_cache_free(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_DRV_THREADS], drv_thread); }

static inline void* __objpool_allocate_userland_thread (void) { return objects_pool_cache_allocate(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_USER_THREADS]); }
static inline void __objpool_free_userland_thread (void* usr_thread) { objects_pool_cache_free(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_USER_THREADS], usr_thread); }

static inline void* __objpool_allocate_memory_segment (void) { return objects_pool_cache_allocate(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_MEMORY_SEGMENTS]); }
static inline void __objpool_free_memory_segment (void* memseg) { objects_pool_cache_free(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_MEMORY_SEGMENTS], memseg); }

static inline void* __objpool_allocate_program_segment (void) { return objects_pool_cache_allocate(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_PROGRAM_SEGMENTS]); }
static inline void __objpool_free_program_segment (void* prg_seg) { objects_pool_cache_free(&__sys_mm_physmemzone_normal->objects_pools_cache[__sys_KERNEL_OBJSPOOL_PROGRAM_SEGMENTS], prg_seg); }


/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_OBJECTS_POOL_H__ */
