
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_ALLOCATOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_ALLOCATOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system/object.h>
#include <system/system_global_errors.h>
#include <compiler/optimizations.h>
#include <assertion.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef struct memory_allocator memory_allocator_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct memory_allocator {

	/* type descriptor (fixed) must be the first member in the struct, i.e. at offset 0.
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;

	/* class methods
	 * ------------------------------------------------------------------------------------- */
   void	* 	(* allocate)			(const memory_allocator_t* A, size_t size);
   void	* 	(* allocate_aligned)	(const memory_allocator_t* A, size_t size, unsigned long alignment);
   void	*	(* reallocate)			(const memory_allocator_t* A, void* p, size_t new_size);
   void		(* free)					(const memory_allocator_t* A, void* p);

} memory_allocator_t;

#define __mm_to_memory_allocator(_obj) (upcast(memory_allocator_t,__class_MemoryAllocator,(_obj)))
#define __mm_is_memory_allocator(_obj) (dynamic_cast(memory_allocator_t,__class_MemoryAllocator,(_obj)) != NULL)

/*
 * structure ‘__oca_memory_allocator_construction_arguments’ -
 *   Arguments passed to the general memory allocator's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_memory_allocator_construction_arguments {
	__oca_object_construction_arguments_t	oca;
} __oca_memory_allocator_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const object *const __class_MemoryAllocator;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline memory_allocator_t * memory_allocator_initialize
	(memory_allocator_t* memallocator, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void memory_allocator_deinit (memory_allocator_t* memallocator);

static inline const_string	memory_allocator_name (const void *const memory_allocator);

static inline void * memory_allocate (const memory_allocator_t* memory_allocator, size_t size);
static inline void * memory_allocate_aligned (const memory_allocator_t* memory_allocator, size_t size, long alignment);
static inline void * memory_reallocate (const memory_allocator_t* memory_allocator, void* p, size_t new_size);
static inline void memory_free (const memory_allocator_t* memory_allocator, void* p);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : memory_allocator_initialize
 * Description   : Initialize a memory segment @memseg over the given physical address and map it to.
 **************************************************************************************************************/

static inline memory_allocator_t *
memory_allocator_initialize (memory_allocator_t* memory_allocator, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("memory_allocator=%p,name=%p,parent=%p,cookie=%p", memory_allocator, name, parent, cookie);

	function_precondition ( memory_allocator != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_memory_allocator_construction_arguments_t maca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	if ( unlikely ( init (memory_allocator, __class_MemoryAllocator, &status, &maca) == NULL ) )
		return _MkError(status);

	return ( likely ( status == SUCCESS ) ) ? memory_allocator : _MkError(status);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : memory_allocator_deinit
 * Description   : Free a memory allocator and release all of its associated resources.
 ******************************************************************************************************************/

static inline void
memory_allocator_deinit (memory_allocator_t* memory_allocator)
{
	deinit(memory_allocator);
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : memory_allocate
 * Description   : Call the backend memory allocator @memory_allocator to allocate memory of @size bytes.
 **************************************************************************************************************/

static inline void *
memory_allocate (const memory_allocator_t* memory_allocator, size_t size)
{
	debug_printf_function_trace("memory_allocator=%p,size=%zu", memory_allocator, size);

	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );

	return memory_allocator->allocate(memory_allocator, size);
}

static inline void *
memory_zallocate (const memory_allocator_t* memory_allocator, size_t size)
{
	debug_printf_function_trace("memory_allocator=%p,size=%zu", memory_allocator, size);

	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->allocate != NULL );

	void *const p = memory_allocate(memory_allocator, size);

	if ( likely ( p != NULL ) )
		memset(p, 0, size);

	return p;
}

/* ____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************************
 * Function Name : memory_allocate
 * Description   : Call the backend memory allocator @memory_allocator to allocate memory of @size bytes aligned at @alignment.
 *******************************************************************************************************************************/

static inline void *
memory_allocate_aligned (const memory_allocator_t* memory_allocator, size_t size, long alignment)
{
	debug_printf_function_trace("memory_allocator=%p,size=%zu,alignment=%lu", memory_allocator, size, alignment);

	function_precondition ( memory_allocator != NULL );

	if ( memory_allocator->allocate_aligned != NULL )
		return memory_allocator->allocate_aligned(memory_allocator, size, alignment);

	char *const ptr = memory_allocator->allocate(memory_allocator, size + sizeof(void*) + alignment - 1);

	if ( unlikely ( ptr == NULL ) )
		return NULL;

	char *p = (char*) (((unsigned long)((char*)ptr + sizeof(void*) + alignment - 1)) & (~(alignment - 1)));
	*((char**)p - 1) = ptr;

	return ptr;
}

static inline void *
memory_zallocate_aligned (const memory_allocator_t* memory_allocator, size_t size, long alignment)
{
	debug_printf_function_trace("memory_allocator=%p,size=%zu,alignment=%lu", memory_allocator, size, alignment);

	function_precondition ( memory_allocator != NULL );

	void *const p = memory_allocate_aligned(memory_allocator, size, alignment);

	if ( likely ( p != NULL ) )
		memset(p, 0, size);

	return p;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : memory_reallocate
 * Description   : Call the backend memory allocator @memory_allocator to resize the memory at @p by @size bytes.
 ******************************************************************************************************************/

static inline void *
memory_reallocate (const memory_allocator_t* memory_allocator, void* p, size_t new_size)
{
	debug_printf_function_trace("memory_allocator=%p,p=%p,new_size=%zu", memory_allocator, p, new_size);

	function_precondition ( memory_allocator != NULL );
	function_precondition ( memory_allocator->reallocate != NULL );

	return memory_allocator->reallocate(memory_allocator, p, new_size);
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : memory_free
 * Description   : Call the backend memory allocator @memory_allocator to free the memory at @p.
 **************************************************************************************************************/

static inline void
memory_free (const memory_allocator_t* memory_allocator, void* p)
{
	debug_printf_function_trace("memory_allocator=%p,p=%p", memory_allocator, p);
	function_precondition ( memory_allocator->free != NULL );
	memory_allocator->free(memory_allocator, p);
}

static inline const_string
memory_allocator_name (const void *const memory_allocator)
{
	return object_name(memory_allocator);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_MEMORY_ALLOCATOR_H__ */
