
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device_address_space.h                                                          **
 **  Description: Definition of the device_address_space_t data type.                             **
 ** _____________________________________________________________________________________________ **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_DEVICE_ADDRESS_SPACE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_DEVICE_ADDRESS_SPACE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_page_table.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/segments/mm_device_memory_segment.h>
#include <system/address_region.h>
#include <library/containers/Bplus-tree.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct physical_memory_zone physical_memory_zone_t;

/*
 * struct device_address_space - the global address space abstraction
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: Every address space (threads, interrupt handlers, etc.) is represented and tracked by the
 * device_address_space abstract type.  This is to allow bookkeeping of related address space and memory-related
 * activities such as address space and memory sharing, copy-on-write, etc. as well as keeping statistical
 * and benchmarks concerning address space uses.
 * PARAMETERS:
 * @permissions: The global (i.e. not per page or segment) access permission to the address space.
 * @attributes: The attributes associtaed with the address space.
 * @construct: Method that is called to initialize the address space.
 * @destruct: Method that is called before the memory taken by the address space is returned back to the system.
 *
 */

typedef struct device_address_space {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const address_space_t _baseclass_;		/* device_address_space : address_space (device_address_space is an address_space) */

	/* device address space traits
	 * ------------------------------------------------------------------------------------- */

	mm_device_memory_segment_t	**	das_mmio_segtab;
	unsigned int						das_nr_mmio_segs;

} device_address_space_t;

#define __mm_to_device_addrspace(_addrspace) (upcast(device_address_space_t,__class_DeviceAddressSpace,(_addrspace)))
#define __mm_is_device_addrspace(_addrspace) (dynamic_cast(device_address_space_t,__class_DeviceAddressSpace,(_addrspace)) != NULL)

typedef struct __oca_device_address_space_construction_arguments {
	__oca_address_space_construction_arguments_t		asca;
	mm_device_memory_segment_t							*	dev_mmio_segstab;
	unsigned int												dev_nr_mmio_segments;
} __oca_device_address_space_construction_arguments_t;

#define mm_device_addrspace_name(_addrspace)			(object_name(_addrspace))
#define mm_device_addrspace_refcounter(_addrspace)	(object_reference_counter(_addrspace))

#define __ctrl_regspace	0
#define __data_regspace	1

/* --------------------------------------------------------------------------------------------------- */
extern const address_space_t *const __class_DeviceAddressSpace;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline device_address_space_t * device_address_space_initialize
	(device_address_space_t* as, const memory_allocator_t *const A, mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segments, const char* name,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline device_address_space_t * device_address_space_allocate
	(const memory_allocator_t* A, mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segments, const char* name,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : device_address_space_allocate
 * Description   : Allocate new device_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new device_address_space.
 ***********************************************************************************************/

static inline device_address_space_t *
device_address_space_allocate (const memory_allocator_t *const A, mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segments,
										 const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,dev_mmio_segtab=%p,dev_nr_mmio_segments=%u,name=%p,parent=%p,cookie=%p",
		A, dev_mmio_segtab, dev_nr_mmio_segments, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( dev_mmio_segtab != NULL );
	function_precondition ( dev_nr_mmio_segments > 0 );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__mm_memory_segments_list_t *const segslist = A->allocate(A, sizeof(*segslist));

	if ( unlikely ( segslist == NULL ) )
		return NULL;

	if ( dev_nr_mmio_segments > 0 ) {

		__mm_memory_segment_entry_t *const segentry = A->allocate(A, dev_nr_mmio_segments * sizeof(*segentry));

		if ( unlikely ( segentry == NULL ) ) {
			A->free(A, segslist);
			return NULL;
		}

		for ( unsigned int seg_i = 0; seg_i < dev_nr_mmio_segments; ++seg_i ) {
			segentry[seg_i].mse_segment = (void *) &dev_mmio_segtab[seg_i];
			list_append(&segslist->msl_segments, &segentry[seg_i], mse_seglentry);
		}

		segslist->msl_nr_segments = dev_nr_mmio_segments;
	}

	__oca_device_address_space_construction_arguments_t dasca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.segments_list = segslist,
			.page_table_allocator = NULL,
		},
	};

	address_space_t *const dev_addrspace = new (__class_DeviceAddressSpace, A, &status, &dasca);

	return ( likely ( status == SUCCESS ) ) ? dev_addrspace : _MkError(status);
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : device_address_space_initialize
 * Description   : Initialize a newly allocated device_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new device_address_space.
 ***********************************************************************************************/

static inline device_address_space_t *
device_address_space_initialize (device_address_space_t* das, const memory_allocator_t *const A,
											mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segments,
											const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("das=%p,A=%p,dev_mmio_segtab=%p,dev_nr_mmio_segments=%u,name=%p,parent=%p,cookie=%p",
		das, A, dev_mmio_segtab, dev_nr_mmio_segments, name, parent, cookie);

	function_precondition ( das != NULL );
	function_precondition ( A != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__mm_memory_segments_list_t *const segslist = A->allocate(A, sizeof(*segslist));

	if ( unlikely ( segslist == NULL ) )
		return NULL;

	list_init(&segslist->msl_segments);

	if ( dev_nr_mmio_segments > 0 ) {

		__mm_memory_segment_entry_t *const segentry = A->allocate(A, dev_nr_mmio_segments * sizeof(*segentry));

		if ( unlikely ( segentry == NULL ) ) {
			A->free(A, segslist);
			return NULL;
		}

		for ( unsigned int seg_i = 0; seg_i < dev_nr_mmio_segments; ++seg_i ) {
			assert ( typeid(&dev_mmio_segtab[seg_i]) == __class_DeviceMemorySegment );
			segentry[seg_i].mse_segment = (void *) &dev_mmio_segtab[seg_i];
			list_append(&segslist->msl_segments, &segentry[seg_i], mse_seglentry);
		}

		segslist->msl_nr_segments = dev_nr_mmio_segments;
	}

	__oca_device_address_space_construction_arguments_t dasca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.segments_list = segslist,
			.page_table_allocator = NULL,
		},
	};

	device_address_space_t *const dev_addrspace = init (das, __class_DeviceAddressSpace, &status, &dasca);

	return ( likely ( status == SUCCESS ) ) ? dev_addrspace : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_DEVICE_ADDRESS_SPACE_H__ */
