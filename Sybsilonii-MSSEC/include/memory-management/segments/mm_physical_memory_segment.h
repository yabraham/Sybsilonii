
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mm_physical_memory_segment.h                                                    **
 **  Description: Memory segment artificat for physical memory areas.                             **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_SEGMENT_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_SEGMENT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_physical_page_allocator.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct mm_physical_segment - memory management's physical memory segment abstraction
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: Page segment is a subdivision of the machine page allowing finer
 * allocation of memory over the machine pages. Each segment status (allocated/freed) is kept
 * as part of its (mm_physpage_t) page metadata.
 *
 */

typedef struct mm_physical_memory_segment {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const mm_memory_segment_t _baseclass_;		/* mm_physical_memory_segment : mm_memory_segment (mm_physical_memory_segment is a memory_segment) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

} mm_physical_memory_segment_t;

#define __mm_to_physical_memory_segment(_segment) (upcast(mm_physical_memory_segment_t,__class_PhysicalMemorySegment,(_segment)))
#define __mm_is_physical_memory_segment(_segment) (dynamic_cast(mm_physical_memory_segment_t,__class_PhysicalMemorySegment,(_segment)) != NULL)

typedef struct __oca_physical_memory_segment_construction_arguments {
	__oca_memory_segment_construction_arguments_t	msca;
	phys_addr_t													physical_base_address;
} __oca_physical_memory_segment_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const mm_physical_memory_segment_t *const __class_PhysicalMemorySegment;
/* --------------------------------------------------------------------------------------------------- */

#define mm_physical_segment_name(_segment)				(object_name(_segment))
#define mm_physical_segment_refcounter(_segment)		(object_reference_counter(_segment))
#define mm_physical_segment_type(_segment)				mm_physical_segment_type_of(_segment)
#define mm_physical_segment_typename(_segment)			mm_physical_segment_typename_of(_segment)
#define mm_physical_segment_backend_memory(_segment)	(((mm_memory_segment_t*)(_segment))->backend_memory)
#define mm_physical_segment_phys_base_addr(_segment)	(((mm_memory_segment_t*)(_segment)(_segment)->physical.base)
#define mm_physical_segment_phys_end_addr(_segment)	(((mm_memory_segment_t*)(_segment)(_segment)->physical.end)

static inline const void* 	mm_physical_memory_segment_type_of (const void* memory_segment);
static inline const char* 	mm_physical_memory_segment_typename_of (const void* memory_segment);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline mm_physical_memory_segment_t * mm_physical_memory_segment_allocate
	(physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name,
	 phys_addr_t phys_base, unsigned long seg_size, unsigned long seg_alignment,
	 mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes);

static inline mm_physical_memory_segment_t * mm_physical_memory_segment_initialize
	(mm_physical_memory_segment_t* memseg, physical_memory_zone_t* physmemzone, const memory_allocator_t* A, const char* name,
	 phys_addr_t phys_base, unsigned long seg_size, unsigned long seg_alignment,
	 mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes);

static inline void mm_physical_memory_segment_free (mm_physical_memory_segment_t* memseg);
static inline void mm_physical_memory_segment_deinit (mm_physical_memory_segment_t* memseg);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : mm_physical_memory_segment_initialize
 * Description   : Initialize a memory segment @memseg over the given physical address and map it to .
 **************************************************************************************************************/

static inline mm_physical_memory_segment_t *
mm_physical_memory_segment_initialize (mm_physical_memory_segment_t* memseg, physical_memory_zone_t* physmemzone,
													const memory_allocator_t* A, const char* name, phys_addr_t phys_base, unsigned long seg_size,
									 				unsigned long seg_alignment, mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes)
{
	debug_printf_function_trace("memseg=%p,physmemzone=%p,allocator=%p,name=%p,phys_base=%lu,seg_size=%lu,seg_alignment=%lu,permissions=0x%lx,attributes=%lx",
		memseg, physmemzone, A, name, phys_base, seg_size, seg_alignment, permissions, attributes);

	function_precondition ( memseg != NULL );
	function_precondition ( physmemzone != NULL );
	function_precondition ( A != NULL );
	function_precondition ( seg_size > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physical_memory_segment_construction_arguments_t pmsca = {
		.msca = {
			.oca = {
				.name = name,
				.parent = physmemzone,
				.cookie = NULL,
			},
			.physmemzone		= physmemzone,
			.memory_allocator	= A,
			.seg_size			= seg_size,
			.seg_alignment		= seg_alignment,
			.permissions		= permissions,
			.attributes			= attributes,
		},
		.physical_base_address = phys_base,
	};

	mm_physical_memory_segment_t *const _memseg = init(memseg, __class_PhysicalMemorySegment, &status, &pmsca);

	return ( likely ( status == SUCCESS ) ) ? _memseg : _MkError(status);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mm_physical_memory_segment_allocate
 * Description   : Allocate a new memory segment of size @seg_size with the given virtual address base @seg_base.
 ******************************************************************************************************************/

static inline mm_physical_memory_segment_t *
mm_physical_memory_segment_allocate (physical_memory_zone_t* physmemzone,	const memory_allocator_t* A, const char* name,
												 phys_addr_t phys_base, unsigned long seg_size, unsigned long seg_alignment,
												 mm_memory_segment_permissions_t permissions, mm_memory_segment_attributes_t attributes)
{
	debug_printf_function_trace("physmemzone=%p,allocator=%p,name=%p,phys_base=%lu,seg_size=%lu,seg_alignment=%lu,permissions=0x%lx,attributes=0x%lx",
		physmemzone, A, name, phys_base, seg_size, seg_alignment, permissions, attributes);

	function_precondition ( physmemzone != NULL );
	function_precondition ( A != NULL );
	function_precondition ( seg_size > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_physical_memory_segment_construction_arguments_t pmsca = {
		.msca = {
			.oca = {
				.name = name,
				.parent = physmemzone,
				.cookie = NULL,
			},
			.physmemzone		= physmemzone,
			.memory_allocator	= A,
			.seg_size			= seg_size,
			.seg_alignment		= seg_alignment,
			.permissions		= permissions,
			.attributes			= attributes,
		},
		.physical_base_address = phys_base,
	};

	mm_physical_memory_segment_t *const memseg = new (__class_PhysicalMemorySegment, A, &status, &pmsca);

	return ( likely ( status == SUCCESS ) ) ? memseg : _MkError(status);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mm_physical_memory_segment_free / mm_physical_memory_segment_deinit
 * Description   : Free a segment and release all of its associated resources such as pages and MMU mappings.
 ******************************************************************************************************************/

extern void
mm_physical_memory_segment_free (mm_physical_memory_segment_t* physmemseg)
{
	delete(physmemseg);
}

extern void
mm_physical_memory_segment_deinit (mm_physical_memory_segment_t* memseg)
{
	deinit(memseg);
}

static inline const void* 	mm_physical_memory_segment_type_of (const void *const memory_segment) { return object_type_of(memory_segment); }
static inline const char* 	mm_physical_memory_segment_typename_of (const void *const memory_segment) { return object_typename_of(memory_segment); }

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PHYSICAL_MEMORY_SEGMENT_H__ */
