
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel_address_space.h                                                         **
 **  Description: Definition of the kernel_address_space_t data type.                            **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_KERNEL_ADDRESS_SPACE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_KERNEL_ADDRESS_SPACE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/mm_page_table.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <system/address_region.h>
#include <library/containers/Bplus-tree.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define __mm_addrspace_asid_KERNEL 0

typedef struct kernel_address_space {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const program_address_space_t _baseclass_;		/* kernel_address_space : __program_address_space_t (kernel_address_space is an __program_address_space_t) */

   /* address space traits
	 * ------------------------------------------------------------------------------------- */

} kernel_address_space_t;

#define __mm_to_kernel_addrspace(_addrspace) (upcast(kernel_address_space_t,__class_KernelAddressSpace,(_addrspace)))
#define __mm_is_kernel_addrspace(_addrspace) (dynamic_cast(kernel_address_space_t,__class_KernelAddressSpace,(_addrspace)) != NULL)

typedef struct __oca_kernel_address_space_construction_arguments {
	__oca_program_address_space_construction_arguments_t		pasca;
} __oca_kernel_address_space_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const address_space_t *const __class_KernelAddressSpace;
/* --------------------------------------------------------------------------------------------------- */

#define mm_kernel_addrspace_name(_kaddrspace)			mm_addrspace_name(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))
#define mm_kernel_addrspace_type(_kaddrspace)			mm_addrspace_type(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))
#define mm_kernel_addrspace_asid(_kaddrspace)			mm_addrspace_asid(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))
#define mm_kernel_addrspace_page_table(_kaddrspace)	mm_addrspace_page_table(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))
#define mm_kernel_addrspace_parent(_kaddrspace)			mm_addrspace_parent(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))
#define mm_kernel_addrspace_refcounter(_kaddrspace)	mm_addrspace_refcounter(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))
#define mm_kernel_addrspace_cookie(_kaddrspace)			mm_addrspace_cookie(upcast(address_space_t,__class_AddressSpace,(_kaddrspace)))

#define __mm_kern_addrspace_segment_IMAGE			__mm_prog_addrspace_segment_IMAGE
#define __mm_kern_addrspace_segment_TEXT			__mm_prog_addrspace_segment_TEXT
#define __mm_kern_addrspace_segment_RODATA		__mm_prog_addrspace_segment_RODATA
#define __mm_kern_addrspace_segment_DATA			__mm_prog_addrspace_segment_DATA
#define __mm_kern_addrspace_segment_BSS			__mm_prog_addrspace_segment_BSS
#define __mm_kern_addrspace_segment_STACK			__mm_prog_addrspace_segment_STACK
#define __mm_kern_addrspace_segment_nr_ROLES		__mm_prog_addrspace_segment_nr_ROLES

#define mm_kernel_addrspace_segments(_kaddrspace)			(__mm_to_addrspace(_kaddrspace)->segments)
#define mm_kernel_addrspace_IMAGE_segment(_kaddrspace)	(&__mm_to_addrspace(_kaddrspace)->segments[__mm_kern_addrspace_segment_IMAGE])
#define mm_kernel_addrspace_TEXT_segment(_kaddrspace)		(&__mm_to_addrspace(_kaddrspace)->segments[__mm_kern_addrspace_segment_TEXT])
#define mm_kernel_addrspace_DATA_segment(_kaddrspace)		(&__mm_to_addrspace(_kaddrspace)->segments[__mm_kern_addrspace_segment_DATA])
#define mm_kernel_addrspace_RODATA_segment(_kaddrspace)	(&__mm_to_addrspace(_kaddrspace)->segments[__mm_kern_addrspace_segment_RODATA])
#define mm_kernel_addrspace_nr_segments(_kaddrspace)		((_kaddrspace)->nr_segments)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline kernel_address_space_t * kernel_address_space_allocate
	(const char* name, const __mm_memory_segments_list_t* ksegslist, const memory_allocator_t* A,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline kernel_address_space_t * kernel_address_space_initialize
	(kernel_address_space_t* as, const char* name, const __mm_memory_segments_list_t* ksegslist,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline kernel_address_space_t * kernel_address_space_allocate2
	(const char* name, const mm_memory_segment_t** ksegs, unsigned int nr_ksegs, const memory_allocator_t* A,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline kernel_address_space_t * kernel_address_space_initialize2
	(kernel_address_space_t* as, const char* name, const mm_memory_segment_t** ksegs, unsigned int nr_ksegs,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : kernel_address_space_bootstrap
 * Description   : Initialize a newly allocated kernel_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new kernel_address_space.
 ******************************************************************************************/

extern kernel_address_space_t *
kernel_address_space_bootstrap (kernel_address_space_t *const kas, const char* name, __mm_addrspace_segment_t *const ksegslist, const unsigned int nr_ksegs,
										  const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : kernel_address_space_allocate
 * Description   : Allocate a new kernel_address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new kernel_address_space.
 ******************************************************************************************/

static inline kernel_address_space_t *
kernel_address_space_allocate (const char* name, const __mm_memory_segments_list_t* ksegslist, const memory_allocator_t *const A,
										 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,ksegslist=%p,A=%p,pgtblalloc=%p,parent=%p,cookie=%p",
										 name, ksegslist, A, pgtblalloc, parent, cookie);

	function_precondition ( ksegslist != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kernel_address_space_construction_arguments_t kasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = ksegslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_KERNEL,
			.asid = __mm_addrspace_asid_KERNEL,
		},
	};

	kernel_address_space_t *const kernel_addrspace = new (__class_KernelAddressSpace, A, &status, &kasca);

	return ( likely ( status == SUCCESS ) ) ? kernel_addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : kernel_address_space_initialize
 * Description   : Initialize a newly allocated kernel_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new kernel_address_space.
 ******************************************************************************************/

static inline kernel_address_space_t *
kernel_address_space_initialize (kernel_address_space_t *const kas, const char* name, const __mm_memory_segments_list_t* ksegslist,
											const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("kas=%p,name=%p,ksegslist=%p,pgtblalloc=%p,parent=%p,cookie=%p",
										 kas, name, ksegslist, pgtblalloc, parent, cookie);

	function_precondition ( kas != NULL );
	function_precondition ( ksegslist != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_kernel_address_space_construction_arguments_t kasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = ksegslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_KERNEL,
			.asid = __mm_addrspace_asid_KERNEL,
		},
	};

	kernel_address_space_t *const kernel_addrspace = init (kas, __class_KernelAddressSpace, &status, &kasca);

	return ( likely ( status == SUCCESS ) ) ? kernel_addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : kernel_address_space_allocate
 * Description   : Allocate a new kernel_address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new kernel_address_space.
 ******************************************************************************************/

static inline kernel_address_space_t *
kernel_address_space_allocate2 (const char* name, const mm_memory_segment_t** ksegs, unsigned int nr_ksegs, const memory_allocator_t *const A,
										  const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,ksegs=%p,nr_ksegs=%u,A=%p,pgtblalloc=%p,parent=%p,cookie=%p",
										 name, ksegs, nr_ksegs, A, pgtblalloc, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__mm_memory_segments_list_t *const ksegslist = __mm_memory_segment_mklist(ksegs, nr_ksegs, A);

	if ( unlikely ( ksegslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_kernel_address_space_construction_arguments_t kasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = ksegslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_KERNEL,
			.asid = __mm_addrspace_asid_KERNEL,
		},
	};

	kernel_address_space_t *const kernel_addrspace = new (__class_KernelAddressSpace, A, &status, &kasca);

	return ( likely ( status == SUCCESS ) ) ? kernel_addrspace : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : kernel_address_space_initialize
 * Description   : Initialize a newly allocated kernel_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new kernel_address_space.
 ******************************************************************************************/

static inline kernel_address_space_t *
kernel_address_space_initialize2 (kernel_address_space_t *const kas, const char* name, const mm_memory_segment_t** ksegs, unsigned int nr_ksegs,
											 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("kas=%p,name=%p,ksegs=%p,nr_ksegs=%u,pgtblalloc=%p,parent=%p,cookie=%p",
										 kas, name, ksegs, nr_ksegs, pgtblalloc, parent, cookie);

	function_precondition ( kas != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	const memory_allocator_t *const A = (memory_allocator_of(kas) != NULL) ? memory_allocator_of(kas) : __sys_kmem;
	__mm_memory_segments_list_t *const ksegslist = __mm_memory_segment_mklist(ksegs, nr_ksegs, A);

	if ( unlikely ( ksegslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_kernel_address_space_construction_arguments_t kasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = ksegslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_KERNEL,
			.asid = __mm_addrspace_asid_KERNEL,
		},
	};

	kernel_address_space_t *const kernel_addrspace = init (kas, __class_KernelAddressSpace, &status, &kasca);

	return ( likely ( status == SUCCESS ) ) ? kernel_addrspace : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_KERNEL_ADDRESS_SPACE_H__ */
