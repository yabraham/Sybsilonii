
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/address_spaces/prog_addrspaces/userland_address_space.h       **
 **  Description: Definition of the userland_address_space_t data type.                           **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_USERLAND_ADDRESS_SPACE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_USERLAND_ADDRESS_SPACE_H__ __FILE__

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

typedef struct userland_address_space {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const program_address_space_t _baseclass_;		/* userland_address_space : program_address_space (userland_address_space is a program_address_space) */

} userland_address_space_t;

#define __mm_to_userland_addrspace(_addrspace)	upcast(userland_address_space_t,__class_UserlandAddressSpace,(_addrspace))
#define __mm_is_userland_addrspace(_addrspace)	(dynamic_cast(userland_address_space_t,__class_UserlandAddressSpace,(_addrspace)) != NULL)

typedef struct __oca_userland_address_space_construction_arguments {
	__oca_program_address_space_construction_arguments_t	pasca;
} __oca_userland_address_space_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const program_address_space_t *const __class_UserlandAddressSpace;
/* --------------------------------------------------------------------------------------------------- */

#define mm_userland_addrspace_name(_addrspace)				mm_program_addrspace_name(_addrspace)
#define mm_userland_addrspace_type(_addrspace)				mm_program_addrspace_type(_addrspace)
#define mm_userland_addrspace_asid(_addrspace) 				mm_program_addrspace_asid(_addrspace)
#define mm_userland_addrspace_parent(_addrspace) 			mm_program_addrspace_parent(_addrspace)
#define mm_userland_addrspace_refcounter(_addrspace) 		mm_program_addrspace_refcounter(_addrspace)
#define mm_userland_addrspace_cookie(_addrspace) 			mm_program_addrspace_cookie(_addrspace)

#define mm_userland_addrspace_segments(_addrspace)				mm_program_addrspace_segments(_addrspace)
#define mm_userland_addrspace_IMAGE_segment(_addrspace)		mm_program_addrspace_IMAGE_segment(_addrspace)
#define mm_userland_addrspace_TEXT_segment(_addrspace)		mm_program_addrspace_TEXT_segment(_addrspace)
#define mm_userland_addrspace_DATA_segment(_addrspace)		mm_program_addrspace_DATA_segment(_addrspace)
#define mm_userland_addrspace_RODATA_segment(_addrspace)		mm_program_addrspace_RODATA_segment(_addrspace)
#define mm_userland_addrspace_nr_segments(_addrspace)			mm_program_addrspace_nr_segments(_addrspace)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline userland_address_space_t * userland_address_space_allocate
	(const char* name, asid_t asid, const __mm_memory_segments_list_t* segslist, const memory_allocator_t* A,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline userland_address_space_t * userland_address_space_initialize
	(userland_address_space_t* uas, const char* name, asid_t asid, const __mm_memory_segments_list_t* segslist,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline userland_address_space_t * userland_address_space_allocate2
	(const char* name, asid_t asid, const mm_memory_segment_t** segs_tab, unsigned int nr_segs, const memory_allocator_t* A,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline userland_address_space_t * userland_address_space_initialize2
	(userland_address_space_t* uas, const char* name, asid_t asid, const mm_memory_segment_t** segs_tab, unsigned int nr_segs,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : userland_address_space_allocate
 * Description   : Allocate a new userland_address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new userland_address_space.
 ************************************************************************************************/

static inline userland_address_space_t *
userland_address_space_allocate (const char* name, asid_t asid, const __mm_memory_segments_list_t* segslist, const memory_allocator_t *const A,
											const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,segslist=%p,A=%p,pgtblalloc=%p,asid=0x%lx,parent=%p,cookie=%p",
		name, segslist, A, pgtblalloc, asid, parent, cookie);

	function_precondition ( segslist != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_userland_address_space_construction_arguments_t uasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = segslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_USERSPACE,
			.asid = asid,
		},
	};

	userland_address_space_t *const userland_addrspace = new (__class_UserlandAddressSpace, A, &status, &uasca);

	if ( likely ( userland_addrspace != NULL && status == SUCCESS ) )
		status = initiate(userland_addrspace);

	return ( likely ( userland_addrspace != NULL && status == SUCCESS ) ) ? userland_addrspace : _MkError(status);
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************
 * Function Name : userland_address_space_initialize
 * Description   : Initialize a newly allocated userland_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new userland_address_space.
 *************************************************************************************************/

static inline userland_address_space_t *
userland_address_space_initialize (userland_address_space_t *const uas, const char* name, asid_t asid, const __mm_memory_segments_list_t* segslist,
											  const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("uas=%p,name=%p,segslist=%p,pgtblalloc=%p,asid=0x%lx,parent=%p,cookie=%p",
		uas, name, segslist, pgtblalloc, asid, parent, cookie);

	function_precondition ( uas != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_userland_address_space_construction_arguments_t uasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = segslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_USERSPACE,
			.asid = asid,
		},
	};

	userland_address_space_t *const userland_addrspace = init (uas, __class_UserlandAddressSpace, &status, &uasca);

	if ( likely ( userland_addrspace != NULL && status == SUCCESS ) )
		status = initiate(userland_addrspace);

	return ( likely ( status == SUCCESS ) ) ? userland_addrspace : _MkError(status);
}

/* _____________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : userland_address_space_allocate2
 * Description   : Allocate a new userland_address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new userland_address_space.
 ************************************************************************************************/

static inline userland_address_space_t *
userland_address_space_allocate2 (const char* name, asid_t asid, const mm_memory_segment_t** segs_tab, unsigned int nr_segs, const memory_allocator_t *const A,
											 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,segs_tab=%p,nr_segs=%u,A=%p,pgtblalloc=%p,asid=0x%lx,parent=%p,cookie=%p",
		name, segs_tab, nr_segs, A, pgtblalloc, asid, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__mm_addrspace_segment_list_t *const segslist =	__mm_memory_segment_mklist(segs_tab, nr_segs, A);

	if ( unlikely ( segslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_userland_address_space_construction_arguments_t uasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = segslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_USERSPACE,
			.asid = asid,
		},
	};

	userland_address_space_t *const userland_addrspace = new (__class_UserlandAddressSpace, A, &status, &uasca);

	if ( likely ( userland_addrspace != NULL && status == SUCCESS ) )
		status = initiate(userland_addrspace);

	return ( likely ( userland_addrspace != NULL && status == SUCCESS ) ) ? userland_addrspace : _MkError(status);
}

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************
 * Function Name : userland_address_space_initialize2
 * Description   : Initialize a newly allocated userland_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new userland_address_space.
 *************************************************************************************************/

static inline userland_address_space_t *
userland_address_space_initialize2 (userland_address_space_t *const uas, const char* name, asid_t asid, const mm_memory_segment_t** segs_tab, unsigned int nr_segs,
											   const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("uas=%p,name=%p,segs_tab=%p,nr_segs=%u,pgtblalloc=%p,asid=0x%lx,parent=%p,cookie=%p",
		uas, name, segs_tab, nr_segs, pgtblalloc, asid, parent, cookie);

	function_precondition ( uas != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	const memory_allocator_t *const A = (memory_allocator_of(uas) != NULL) ? memory_allocator_of(uas) : __sys_kmem;
	__mm_addrspace_segment_list_t *const segslist =	__mm_memory_segment_mklist(segs_tab, nr_segs, A);

	if ( unlikely ( segslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_userland_address_space_construction_arguments_t uasca = {
		.pasca = {
			.asca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.segments_list = segslist,
				.page_table_allocator = pgtblalloc,
			},
			.type = __mm_prog_addrspace_type_USERSPACE,
			.asid = asid,
		},
	};

	userland_address_space_t *const userland_addrspace =
		init (uas, __class_UserlandAddressSpace, &status, &uasca);

	if ( likely ( userland_addrspace != NULL && status == SUCCESS ) )
		status = initiate(userland_addrspace);

	return ( likely ( status == SUCCESS ) ) ? userland_addrspace : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_USERLAND_ADDRESS_SPACE_H__ */
