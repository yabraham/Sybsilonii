
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    program_address_space.h                                                         **
 **  Description: Definition of the program_address_space_t data type.                            **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PROGRAM_ADDRESS_SPACE_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PROGRAM_ADDRESS_SPACE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <memory-management/mm_types.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_page_table.h>
#include <memory-management/mm_memory_segment.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/segments/mm_program_memory_segment.h>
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

typedef enum __mm_prog_addrspace_type {
	__mm_prog_addrspace_type_first_valid,
	__mm_prog_addrspace_type_KERNEL			= 1,
	__mm_prog_addrspace_type_SYSTEM,
	__mm_prog_addrspace_type_DRIVER,
	__mm_prog_addrspace_type_USERSPACE,
	__mm_prog_addrspace_type_last_valid,
} __mm_prog_addrspace_type_t;

typedef struct physical_memory_zone physical_memory_zone_t;
typedef struct program_address_space program_address_space_t;

typedef struct __program_address_space_asid {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const address_space_t _baseclass_;		/* program_address_space : address_space (program_address_space is an address_space) */

   /* address space traits
	 * ------------------------------------------------------------------------------------- */

	/* The Address Space ID (ASID) aka PCID (Process Context ID) and Process ID (PID) by some hardware architecures. */
	asid_t	pas_asid;	/* for supporting hardware platforms (e.g. PowerPC where it's called pid) */

} __program_address_space_asid_t;

#define __mm_to_program_asid_addrspace(_addrspace)	upcast(__program_address_space_asid_t,__class_AddressSpace,(_addrspace))

/*
 * struct program_address_space - the global address space abstraction
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: Every address space (threads, interrupt handlers, etc.) is represented and tracked by the
 * program_address_space abstract type.  This is to allow bookkeeping of related address space and memory-related
 * activities such as address space and memory sharing, copy-on-write, etc. as well as keeping statistical
 * and benchmarks concerning address space uses.
 * PARAMETERS:
 * @permissions: The global (i.e. not per page or segment) access permission to the address space.
 * @attributes: The attributes associtaed with the address space.
 * @construct: Method that is called to initialize the address space.
 * @destruct: Method that is called before the memory taken by the address space is returned back to the system.
 *
 */

typedef struct program_address_space {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __program_address_space_asid_t _baseclass_;		/* program_address_space : address_space (program_address_space is an address_space) */

   /* address space traits
	 * ------------------------------------------------------------------------------------- */

	__mm_prog_addrspace_type_t			pas_type;			/* the exact type of program address space, depended on @pas_thread. */

	const mm_memory_segment_t		**	pas_segptrstab;	/* the table of pointers to segments making up the address space. */
	unsigned int							pas_nr_segptrs;

} program_address_space_t;

#define __mm_to_program_addrspace(_addrspace)	upcast(program_address_space_t,__class_ProgramAddressSpace,(_addrspace))
#define __mm_is_program_addrspace(_addrspace)	(dynamic_cast(program_address_space_t,__class_ProgramAddressSpace,(_addrspace)) != NULL)

typedef struct __oca_program_address_space_construction_arguments {
	__oca_address_space_construction_arguments_t	asca;
	__mm_prog_addrspace_type_t							type;
	asid_t													asid;
} __oca_program_address_space_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const program_address_space_t *const __class_ProgramAddressSpace;
/* --------------------------------------------------------------------------------------------------- */

#define mm_program_addrspace_name(_addrspace)			(object_name(_addrspace))
#define mm_program_addrspace_type(_addrspace)			((_addrspace)->pas_type)
#define mm_program_addrspace_asid(_addrspace)			((_addrspace)->pas_asid)
#define mm_program_addrspace_parent(_addrspace)			(object_parent(_addrspace))
#define mm_program_addrspace_refcounter(_addrspace)	(object_reference_counter(_addrspace))
#define mm_program_addrspace_cookie(_addrspace)			(object_cookie(_addrspace))

#define mm_program_addrspace_segments(_addrspace)				(__mm_to_program_addrspace(_addrspace)->pas_segptrstab)
#define mm_program_addrspace_IMAGE_segment(_addrspace)		(__mm_to_program_addrspace(_addrspace)->pas_segptrstab[__mm_prog_addrspace_segment_IMAGE])
#define mm_program_addrspace_TEXT_segment(_addrspace)			(__mm_to_program_addrspace(_addrspace)->pas_segptrstab[__mm_prog_addrspace_segment_TEXT])
#define mm_program_addrspace_DATA_segment(_addrspace)			(__mm_to_program_addrspace(_addrspace)->pas_segptrstab[__mm_prog_addrspace_segment_DATA])
#define mm_program_addrspace_RODATA_segment(_addrspace)		(__mm_to_program_addrspace(_addrspace)->pas_segptrstab[__mm_prog_addrspace_segment_RODATA])
#define mm_program_addrspace_STASK_segment(_addrspace)		(__mm_to_program_addrspace(_addrspace)->pas_segptrstab[__mm_prog_addrspace_segment_STACK])
#define mm_program_addrspace_nr_segments(_addrspace)			mm_addrspace_nr_segments(__mm_to_addrspace(_addrspace))

#define __mm_prog_addrspace_segment_IMAGE			0
#define __mm_prog_addrspace_segment_TEXT			1
#define __mm_prog_addrspace_segment_RODATA		2
#define __mm_prog_addrspace_segment_DATA			3
#define __mm_prog_addrspace_segment_BSS			4
#define __mm_prog_addrspace_segment_STACK			5
#define __mm_prog_addrspace_segment_nr_ROLES		6

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline program_address_space_t * program_address_space_allocate
	(const char* name, __mm_prog_addrspace_type_t type, asid_t asid, const __mm_addrspace_segment_list_t* segslist, const memory_allocator_t* A,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline program_address_space_t * program_address_space_initialize
	(program_address_space_t* as, const char* name, __mm_prog_addrspace_type_t type, asid_t asid, const __mm_addrspace_segment_list_t* segslist,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline program_address_space_t * program_address_space_allocate2
	(const char* name, __mm_prog_addrspace_type_t type, asid_t asid, const mm_memory_segment_t** segs_tab, unsigned int nr_segs, const memory_allocator_t* A,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline program_address_space_t * program_address_space_initialize2
	(program_address_space_t* as, const char* name, __mm_prog_addrspace_type_t type, asid_t asid, const mm_memory_segment_t** segs_tab, unsigned int nr_segs,
	 const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline status_t address_space_add_segment (address_space_t* as, mm_memory_segment_t* segment);
static inline void address_space_remove_segment (address_space_t* as, const mm_memory_segment_t* segment);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : program_address_space_allocate
 * Description   : Allocate a new program_address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new program_address_space.
 ******************************************************************************************/

static inline program_address_space_t *
program_address_space_allocate (const char* name, __mm_prog_addrspace_type_t type, asid_t asid, const __mm_addrspace_segment_list_t* segslist,
										  const memory_allocator_t *const A, const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,type=%u,asid=%lu,segslist=%p,A=%p,pgtblalloc=%p,parent=%p,cookie=%p",
		name, type, asid, segslist, A, pgtblalloc, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_program_address_space_construction_arguments_t pasca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.segments_list = segslist,
			.page_table_allocator = pgtblalloc,
		},
		.type = type,
		.asid = asid,
	};

	program_address_space_t *const program_addrspace = new (__class_ProgramAddressSpace, A, &status, &pasca);

	if ( unlikely ( program_addrspace == NULL || status != SUCCESS ) )
		return _MkError(status);

	if ( likely ( program_addrspace != NULL && status == SUCCESS ) )
		status = initiate(program_addrspace);

#if 0
	const address_space_t *const as = __mm_to_addrspace(program_addrspace);
	const __mm_addrspace_segment_t *segiter = NULL;

	assert ( program_addrspace->pas_segptrstab != NULL );

	list_foreach(segiter, &as->as_segments.msl_segments, mse_seglentry)
		for ( unsigned int seg_role = 0; seg_role < __mm_program_addrspace_segment_nr_ROLES; ++seg_role )
			if ( segiter->mse_segment == segs_tab[seg_role] )
				program_addrspace->pas_segptrstab[seg_role] = segiter->mse_segment;
#endif

	return program_addrspace;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : program_address_space_initialize
 * Description   : Initialize a newly allocated program_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new program_address_space.
 ******************************************************************************************/

static inline program_address_space_t *
program_address_space_initialize (program_address_space_t *const pas, const char* name, __mm_prog_addrspace_type_t type, asid_t asid,
											 const __mm_addrspace_segment_list_t* segslist, const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("pas=%p,name=%p,type=%u,asid=%lu,segslist=%p,pgtblalloc=%p,parent=%p,cookie=%p",
		pas, name, type, asid, segslist, pgtblalloc, parent, cookie);

	function_precondition ( pas != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_program_address_space_construction_arguments_t pasca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.segments_list = segslist,
			.page_table_allocator = pgtblalloc,
		},
		.type = type,
		.asid = asid,
	};

	program_address_space_t *const program_addrspace = init (pas, __class_ProgramAddressSpace, &status, &pasca);

	if ( unlikely ( program_addrspace == NULL || status != SUCCESS ) )
		return _MkError(status);

	if ( likely ( program_addrspace != NULL && status == SUCCESS ) )
		status = initiate(program_addrspace);

#if 0
	const address_space_t *const as = __mm_to_addrspace(program_addrspace);
	const __mm_addrspace_segment_t *segiter = NULL;

	assert ( program_addrspace->pas_segptrstab != NULL );

	list_foreach(segiter, &as->as_segments.msl_segments, mse_seglentry)
		for ( unsigned int seg_role = 0; seg_role < __mm_program_addrspace_segment_nr_ROLES; ++seg_role )
			if ( segiter->mse_segment == segs_tab[seg_role] )
				program_addrspace->pas_segptrstab[seg_role] = segiter->mse_segment;
#endif

	return program_addrspace;
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : program_address_space_allocate2
 * Description   : Allocate a new program_address_space and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new program_address_space.
 ***********************************************************************************************/

static inline program_address_space_t *
program_address_space_allocate2 (const char* name, __mm_prog_addrspace_type_t type, asid_t asid, const mm_memory_segment_t** segs_tab, const unsigned int nr_segs,
										   const memory_allocator_t *const A, const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,type=%u,asid=%lu,segs_tab=%p,nr_segs=%u,A=%p,pgtblalloc=%p,parent=%p,cookie=%p",
		name, type, asid, segs_tab, nr_segs, A, pgtblalloc, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__mm_memory_segments_list_t *const segslist = __mm_memory_segment_mklist(segs_tab, nr_segs, A);

	if ( unlikely ( segslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_program_address_space_construction_arguments_t pasca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.segments_list = segslist,
			.page_table_allocator = pgtblalloc,
		},
		.type = type,
		.asid = asid,
	};

	program_address_space_t *const program_addrspace = new (__class_ProgramAddressSpace, A, &status, &pasca);

	if ( unlikely ( program_addrspace == NULL || status != SUCCESS ) ) {
		A->free(A, segslist);
		return _MkError(status);
	}

	const address_space_t *const as = __mm_to_addrspace(program_addrspace);
	const __mm_addrspace_segment_t *segiter = NULL;

	assert ( program_addrspace->pas_segptrstab != NULL );

	list_foreach(segiter, &as->as_segments.msl_segments, mse_seglentry)
		for ( unsigned int seg_role = 0; seg_role < __mm_prog_addrspace_segment_nr_ROLES; ++seg_role )
			if ( segiter->mse_segment == segs_tab[seg_role] )
				program_addrspace->pas_segptrstab[seg_role] = segiter->mse_segment;

	if ( likely ( program_addrspace != NULL && status == SUCCESS ) )
		status = initiate(program_addrspace);

	return program_addrspace;
}

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************
 * Function Name : program_address_space_initialize2
 * Description   : Initialize a newly allocated program_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new program_address_space.
 ***********************************************************************************************/

static inline program_address_space_t *
program_address_space_initialize2 (program_address_space_t *const pas, const char* name, __mm_prog_addrspace_type_t type, asid_t asid,
											  const mm_memory_segment_t** segs_tab, const unsigned int nr_segs, const mm_page_table_allocator_t* pgtblalloc,
											  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("pas=%p,name=%p,type=%u,asid=%lu,segs_tab=%p,nr_segs=%u,pgtblalloc=%p,parent=%p,cookie=%p",
		pas, name, type, asid, segs_tab, nr_segs, pgtblalloc, parent, cookie);

	function_precondition ( pas != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	const memory_allocator_t *const A = (memory_allocator_of(pas) != NULL) ? memory_allocator_of(pas) : __sys_kmem;
	__mm_addrspace_segment_list_t *const segslist =	__mm_memory_segment_mklist(segs_tab, nr_segs, A);

	if ( unlikely ( segslist == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	__oca_program_address_space_construction_arguments_t pasca = {
		.asca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.segments_list = segslist,
			.page_table_allocator = pgtblalloc,
		},
		.type = type,
		.asid = asid,
	};

	program_address_space_t *const program_addrspace = init (pas, __class_ProgramAddressSpace, &status, &pasca);

	if ( unlikely ( program_addrspace == NULL || status != SUCCESS ) ) {
		A->free(A, segslist);
		return _MkError(status);
	}

	const address_space_t *const as = __mm_to_addrspace(program_addrspace);
	const __mm_addrspace_segment_t *segiter = NULL;

	assert ( program_addrspace->pas_segptrstab != NULL );

	list_foreach(segiter, &as->as_segments.msl_segments, mse_seglentry)
		for ( unsigned int seg_role = 0; seg_role < __mm_prog_addrspace_segment_nr_ROLES; ++seg_role )
			if ( segiter->mse_segment == segs_tab[seg_role] )
				program_addrspace->pas_segptrstab[seg_role] = segiter->mse_segment;

	if ( likely ( program_addrspace != NULL && status == SUCCESS ) )
		status = initiate(program_addrspace);

	return program_addrspace;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PROGRAM_ADDRESS_SPACE_H__ */
