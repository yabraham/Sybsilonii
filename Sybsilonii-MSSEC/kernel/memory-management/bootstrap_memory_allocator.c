
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel/memory-management/bootstrap_memory_allocator.c                          **
 **  Description : The kernel bootstrap memory allocator wrapper.                                 **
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
#include <memory-management/bootstrap_memory_allocator.h>
#include <kernel/kernel_standard_memory_allocators.h>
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

bootmemory_allocator_t __sys_mm_bootmemory_allocator;

static void* __bootstrap_memory_allocate (const memory_allocator_t* A, size_t size);
static void* __bootstrap_memory_allocate_aligned (const memory_allocator_t* A, size_t size, unsigned long alignment);
static void* __bootstrap_memory_reallocate (const memory_allocator_t* A, void* p, size_t new_size);
static void __bootstrap_memory_free (const memory_allocator_t* A, void* p);

/*
 * The kernel bootstrap memory allocator wrapper.
 */

const memory_allocator_t __bootstrap_memory_allocator = {
	._baseclass_ = {
		.name			= "bootstrap_memory_allocator",
	},
	.allocate			= __bootstrap_memory_allocate,
	.allocate_aligned	= __bootstrap_memory_allocate_aligned,
	.reallocate			= __bootstrap_memory_reallocate,
	.free					= __bootstrap_memory_free,
};

const memory_allocator_t *const __sys_bootstrap_memory_allocator = &__bootstrap_memory_allocator;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : bootstrap_memory_allocator_initialize
 * Description   : Bring up and initialize the bootstrap memory allocator (__bootstrap_memory_allocator).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - The bootstrap parameters block.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
bootstrap_memory_allocator_initialize (memory_allocator_t *const bootmemalloc)
{
	debug_printf_function_trace("bootmemalloc=%p", bootmemalloc);
	assert ( bootmemalloc != NULL );
	return SUCCESS;
}

static void*
__bootstrap_memory_allocate (const memory_allocator_t *const A, const size_t size)
{
	debug_printf_function_trace("A=%p,size=%zu", A, size);
	return bootmemory_zallocate(&__sys_mm_bootmemory_allocator, size, 1, /*map?*/ true);
}

static void*
__bootstrap_memory_allocate_aligned (const memory_allocator_t *const A, const size_t size, const unsigned long alignment)
{
	debug_printf_function_trace("A=%p,size=%zu,alignment=0x%lx", A, size, alignment);
	return bootmemory_allocate(&__sys_mm_bootmemory_allocator, size, alignment, /*map?*/ true);
}

static void*
__bootstrap_memory_reallocate (const memory_allocator_t *const A, void *const p, const size_t new_size)
{
	debug_printf_function_trace("A=%p,p=%p,new_size=%zu", A, p, new_size);
	return bootmemory_reallocate(&__sys_mm_bootmemory_allocator, p, new_size, 1, /*map?*/ true);
}

static void
__bootstrap_memory_free (const memory_allocator_t *const A, void *const p)
{
	debug_printf_function_trace("A=%p,p=%p", A, p);
	/* TODO: !!!!!!!!!! change to real size!!!! */
	bootmemory_free(&__sys_mm_bootmemory_allocator, p, 0, /*unmap?*/ true);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
