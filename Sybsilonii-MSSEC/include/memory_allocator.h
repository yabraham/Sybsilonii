
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory_allocator.h                                                              **
 **  Description: The memory allocator is an abstract interface facility that allows acquiring of **
 **               and manipulation of memory buffers without knowing the actual memory allocator  **
 **               (the facility that allocates and manages the memory space of which the buffers  **
 **               belong).                                                                        **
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

#if !defined ( __SYBSILONII_SYS_MEMORY_ALLOCATOR_H__ )
#define __SYBSILONII_SYS_MEMORY_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_memory_allocator.h>
#include <string.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern const memory_allocator_t __sys_kmem_allocator;
extern const memory_allocator_t __sys_kzmem_allocator;

/* The standard general-purpose kernel memory allocator. */
extern const memory_allocator_t *const __sys_kmem;
/* The standard general-purpose kernel zero memory allocator. */
extern const memory_allocator_t *const __sys_kzmem;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kmemallocate / kmemzallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) contiguous memory from the kernel's virtual memory store and
 *                 clear its content to zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size - The required size of the memory.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* kmemallocate (size_t size);
extern void* kmemzallocate (size_t size);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : vmemallocate / vmemzallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (physically) non-contiguous memory from the kernel's virtual memory store
 *                 and clear its content to zero (for vmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size - The required size of the memory.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* vmemallocate (size_t size);
extern void* vmemzallocate (size_t size);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kmemreallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 kmemalloc or kmemzalloc.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p    - The memory of which size is to be changed.
 * Parameters    : @size - The new memory size required (can be smaller or larger than the original)
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 *******************************************************************************************************/

extern void* kmemreallocate (void* p, size_t new_size);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kmemfree
 * -----------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by kmemalloc, kmemzalloc or kmemrealloc and
 *                 return it back to the system, making it available to other parts in the kernel.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @size           - The memory to be released back to the system.
 * Return        : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes         :
 *******************************************************************************************************/

extern void kmemfree (void* p);

static inline void * __kmemclone(void *dest, const void *src, size_t size);

#define kmemclone(_orig_obj)	__kmemclone(kmemallocate(sizeof(_orig_obj)), _orig_obj, sizeof(_orig_obj))

static inline void *
__kmemclone(void *dest, const void *src, const size_t size)
{
	function_precondition ( src != NULL && size > 0 );
	if ( unlikely ( dest == NULL ) ) return NULL;
	return memcpy(dest, src, size);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_MEMORY_ALLOCATOR_H__ */
