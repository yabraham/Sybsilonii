
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_virtual_memory_allocator.h                                 **
 **  Description: This is the implementation of the dynamic virtual memory allocator providing    **
 **               virtual memory allocation services on a first-fit basis during runtime.         **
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
#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_MEMORY_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_MEMORY_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/address_space.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : virtual_memory_allocate / virtual_memory_zallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate (virtually) contiguous memory from the kernel's virtual memory store and
 *                 clear its content to zero (for kmemzalloc)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @virtmemalloc - The virtual memory allocator to satisfy the request.
 *                 @size         - The required size in bytes of memory.
 *                 @alignment    - The required alignment of the memory block.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 *******************************************************************************************************/

extern void* virtual_memory_allocate (address_space_t* addrspace, size_t size, int alignment);
static inline void* virtual_memory_zallocate (address_space_t* addrspace, size_t size, int alignment);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : virtual_memory_reallocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Modify the memory size (either increase or decrease it) previously allocated with
 *                 virtual_memory_allocate or virtual_memory_zallocate.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @virtmemalloc - The virtual memory allocator to satisfy the request.
 *                 @p            - The memory of which size is to be changed.
 *                 @size         - The new memory size required (can be smaller or larger than the original)
 *                 @align        - The required alignment of the memory block.
 * Return        : A pointer to the newly allocate memory or NULL if the request could not be satisfied
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The call might cause the old memory to be invalidated (released back to the system)
 *                 and a new memory to be returned instead.
 *******************************************************************************************************/

extern void* virtual_memory_reallocate (address_space_t* addrspace, void* p, size_t new_size, int alignment);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : virtual_memory_free
 * --------------------------------------------------------------------------------------------------------------
 * Description   : Release the memory previously allocated by virtual_memory_allocate, virtual_memory_zallocate
 *                 or virtual_memory_reallocate and return it back to the system, making it available to other
 *                 parts in the kernel.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @p - The memory to be released back to the system.
 * Return        : None.
 * --------------------------------------------------------------------------------------------------------------
 * Notes         :
 ****************************************************************************************************************/

extern void virtual_memory_free (address_space_t* addrspace, void* p, size_t size);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void*
virtual_memory_zallocate (address_space_t *const addrspace, size_t size, int alignment)
{
	void *const p = virtual_memory_allocate(addrspace, size, alignment);

	if ( likely ( p != NULL ) )
		memset(p, 0, size);

	return p;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_VIRTUAL_MEMORY_ALLOCATOR_H__ */
