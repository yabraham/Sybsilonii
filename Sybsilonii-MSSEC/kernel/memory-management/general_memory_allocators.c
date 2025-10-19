
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel/memory-management/general_memory_allocators.c                           **
 **  Description : The kernel standard general-purpose memory allocators are defined here.        **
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
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/kernel_memory_pools.h>
#include <kernel/kernel_objects_pools.h>
#include <system/physmemzones.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

percpu_memory_t __sys_mm_percpu_memory;

static void* __sys_kmem_allocate (const memory_allocator_t* A, size_t size);
static void* __sys_kmem_zallocate (const memory_allocator_t* A, size_t size);
static void* __sys_kmem_reallocate (const memory_allocator_t* A, void* p, size_t new_size);
static void __sys_kmem_free (const memory_allocator_t* A, void* p);

extern const object _MemoryAllocatorClass_;

/*
 * The standard general-purpose kernel memory allocator.
 */

const memory_allocator_t __sys_kmem_allocator = {
	._baseclass_ = {
		._baseclass_ = {
			.Type = &_MemoryAllocatorClass_,
			.size = sizeof(memory_allocator_t),
			.alignment = alignof(memory_allocator_t),
		},
		.name		= "kernel_memory_allocator",
	},
	.allocate	= __sys_kmem_allocate,
	.reallocate	= __sys_kmem_reallocate,
	.free			= __sys_kmem_free,
};

const memory_allocator_t __sys_kzmem_allocator = {
	._baseclass_ = {
		._baseclass_ = {
			.Type = &_MemoryAllocatorClass_,
			.size = sizeof(memory_allocator_t),
			.alignment = alignof(memory_allocator_t),
		},
		.name		= "kernel_zero_memory_allocator",
	},
	.allocate	= __sys_kmem_zallocate,
	.reallocate	= __sys_kmem_reallocate,
	.free			= __sys_kmem_free,
};

const memory_allocator_t *const __sys_kmem = &__sys_kmem_allocator;
const memory_allocator_t *const __sys_kzmem = &__sys_kzmem_allocator;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_memory_allocator_initialize
 * Description   : Bring up and initialize the generic kernel memory allocator (__sys_kmem).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system global configuration tables.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
kernel_memory_allocator_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);
	assert ( sysconfig != NULL );
	return SUCCESS;
}

static void*
__sys_kmem_allocate (const memory_allocator_t *const A, const size_t size)
{
	return kmemallocate(size);
}

static void*
__sys_kmem_zallocate (const memory_allocator_t *const A, const size_t size)
{
	return kmemzallocate(size);
}

static void*
__sys_kmem_reallocate (const memory_allocator_t *const A, void *const p, const size_t new_size)
{
	return kmemreallocate(p, new_size);
}

static void
__sys_kmem_free (const memory_allocator_t *const A, void *const p)
{
	kmemfree(p);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                                      //
 //  |  The standard general-purpose kernel memory allocator  |                                     //
 //  V                                                        V                                     //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void *
kmemallocate (size_t size)
{
	debug_printf_function_trace("size=%lu", size);

	if ( size == 0 )
		return NULL;

#ifdef STANDALONE
	return malloc(size);
#else /* !STANDALONE */
	return memory_pools_cache_allocate(&__sys_mm_kernel_memory_pools_cache, size);
#endif /* STANDALONE */
}

extern void *
kmemzallocate (size_t size)
{
	debug_printf_function_trace("size=%lu", size);

	if ( size == 0 )
		return NULL;

#ifdef STANDALONE
	void *p = malloc(size);
	if ( unlikely ( p == NULL ) )
		return NULL;
	return memset(p, 0, size);
#else /* !STANDALONE */
	return memory_pools_cache_zallocate(&__sys_mm_kernel_memory_pools_cache, size);
#endif /* STANDALONE */
}

extern void*
kmemreallocate (void *const p, size_t new_size)
{
	debug_printf_function_trace("p=%p,size=%lu", p, new_size);
	return memory_pools_cache_reallocate(&__sys_mm_kernel_memory_pools_cache, p, new_size);
}

extern void
kmemfree (void *const p)
{
	debug_printf_function_trace("p=%p", p);

	if ( p == NULL )
		return;

#ifdef STANDALONE
	free(p);
#else /* !STANDALONE */
	memory_pools_cache_free(&__sys_mm_kernel_memory_pools_cache, p);
#endif /* STANDALONE */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
