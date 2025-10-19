
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/kernel_address_space.c                                        **
 **  Description: The memory allocator facility abstract class.                                   **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space kernel!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <system.h>
#include <resource.h>
#include <assertion.h>
#include <memory-management/address_space.h>
#include <memory-management/address_spaces/kernel_address_space.h>
#include <memory-management/mm_physical_memory_zone.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <memory-management/mm_page_descriptor.h>
#include <utilities/function_macros.h>
#include <kernel/kernel_address_space.h>
#include <syslogger.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	kernel_address_space_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		kernel_address_space_destructor	(void *const self);

static status_t kernel_address_space_initiate	(void *const self);
static status_t kernel_address_space_terminate	(void *const self);

static kernel_address_space_t* kernel_address_space_init
	(kernel_address_space_t* kas, const __oca_kernel_address_space_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const program_address_space_t _ProgramAddressSpaceClass_;

const address_space_t _KernelAddressSpaceClass_ = {
	._baseclass_ = {
		.name				= "kernel_address_space",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= kernel_address_space_constructor,
			.destruct	= kernel_address_space_destructor,
			.size			= sizeof(kernel_address_space_t),
			.alignment	= alignof(kernel_address_space_t),
			.base			= (type_descriptor_t *) &_ProgramAddressSpaceClass_,
			.Type			= &_KernelAddressSpaceClass_,
		},
		.initiate		= kernel_address_space_initiate,
		.terminate		= kernel_address_space_terminate,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const address_space_t *const __class_KernelAddressSpace = &_KernelAddressSpaceClass_;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : kernel_address_space_bootstrap
 * Description   : Initialize a newly allocated kernel_address_space and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new kernel_address_space.
 ******************************************************************************************/

extern kernel_address_space_t *
kernel_address_space_bootstrap (kernel_address_space_t *const kas, const char* name, __mm_addrspace_segment_t *const ksegslist, const unsigned int nr_ksegs,
										  const mm_page_table_allocator_t* pgtblalloc, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("kas=%p,name=%p,ksegslist=%p,nr_ksegs=%u,pgtblalloc=%p,parent=%p,cookie=%p",
										 kas, name, ksegslist, nr_ksegs, pgtblalloc, parent, cookie);

	function_precondition ( kas != NULL );
	function_precondition ( (nr_ksegs > 0 && ksegslist != NULL) || nr_ksegs == 0 );

	/* Note: The memory pool allocator might not be available, so pass no segment descriptors to
	 *       the init code because it will try to dynamically allocate memory for them (by calling
	 *       the memory pool allocator).  The segments are statically allocated and are accessible
	 *       via the @ksegslist parameter. Assign the address space's its segment right after init. */

	memcpy(kas, __class_KernelAddressSpace, ((type_descriptor_t*)__class_KernelAddressSpace)->size);

	address_space_t *const addrspace = __mm_to_addrspace(kas);

	list_init(&addrspace->as_segments.msl_segments);
	__mm_to_addrspace(kas)->as_page_tables.pgtab_allocator = pgtblalloc;

	((object*)kas)->name = name;
	((object*)kas)->parent = parent;
	((object*)kas)->cookie = cookie;

	object_reference_counter_init(kas);

	__mm_to_program_addrspace(kas)->pas_type = __mm_prog_addrspace_type_KERNEL;
	__mm_to_program_asid_addrspace(kas)->pas_asid = 0;

	if ( nr_ksegs > 0 ) {
		address_space_t *const as = (address_space_t *) kas;
		for ( unsigned int seg_i = 0; seg_i < nr_ksegs; ++seg_i )
			list_append(&as->as_segments.msl_segments, &ksegslist[seg_i], mse_seglentry);
	}

#ifdef __arch_SUPPORT_VIRTUAL_MEMORY
	mm_virtpage_pagelist_init(&addrspace->as_vpgblk_pagelist);
	assert ( mm_virtpage_pagelist_is_empty(&addrspace->as_vpgblk_pagelist));
#endif /* __arch_SUPPORT_VIRTUAL_MEMORY */

	return kas;
}

  /////////////////////////////////////////////////////////////////////////////////////////////////n
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_address_space_constructor (kernel_address_space::constructor)
 * Description   : This is the constructor function for the class kernel_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the kernel_address_space class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed kernel_address_space.
 *                 @parent - The parent of the constructed kernel_address_space or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the kernel_address_space.
 * Return        : A pointer to the newly initialized kernel_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed kernel_address_spaces, therefore the memory for the kernel_address_space (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
kernel_address_space_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );

	kernel_address_space_t *const self_kernel_address_space = self;
	const __oca_kernel_address_space_construction_arguments_t *const creation_arguments = (__oca_kernel_address_space_construction_arguments_t *) vargs;

	/* construction of the kernel_address_space's part of the object */
	kernel_address_space_t *const kas = kernel_address_space_init (self_kernel_address_space, creation_arguments);

	if ( unlikely ( kas == NULL || _isError(kas) ) )
		if ( status )
			*status = (kas == NULL) ? __sys_Status_ERROR_Out_Of_Memory : _status_of_Error(kas);

	return _RmError(kas);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_address_space_destructor (kernel_address_space::destructor)
 * Description   : This is the destructor function for the class kernel_address_space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the kernel_address_space class to be destroyed.
 * Return        : A pointer to a constructed kernel_address_space (kernel_address_space whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
kernel_address_space_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(address_space_t*,self) != &_KernelAddressSpaceClass_ );
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : kernel_address_space_initiate (kernel_address_space::initiate)
 * Description   : This is method starts up (initiate) any logic and mechanisms that required by an
 *                 object of a kernel address space class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the kernel_address_space class to be initiated.
 * Return        : A pointer to a constructed kernel_address_space (kernel_address_space whose constructor
 *                 was called successfully)
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The initiator does -NOT- construct the object or allocated memory for it but rather
 *                 expectes the passed object to be well constructed. Call either new or init on the object
 *                 for properly allocating and initializing the object respectively.
 ************************************************************************************************************/

static status_t
kernel_address_space_initiate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( typeid(self) == __class_KernelAddressSpace );
	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : kernel_address_space_terminate (kernel_address_space::terminate)
 * Description   : This is method calls any logic and mechanisms that required in order to shut down (terminate)
 *                 an object of a kernel address space class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the kernel_address_space class to be terminated.
 * Return        : A pointer to a constructed kernel_address_space (kernel_address_space whose constructor
 *                 was called successfully)
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The terminator does -NOT- destroy the object or release memory back to the system but rather
 *                 expectes the passed object to be well constructed. Call either delete or deinit on the object
 *                 for properly releasing and de-initializing the object respectively _after_ the call to the
 *                 terminate method.
 ****************************************************************************************************************/

static status_t
kernel_address_space_terminate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( typeid(self) == __class_KernelAddressSpace );
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static kernel_address_space_t*
kernel_address_space_init (kernel_address_space_t *const kas, const __oca_kernel_address_space_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("kas=%p,creation_arguments=%p", kas, creation_arguments);

	function_precondition ( kas != NULL );
	function_precondition ( typeid(kas) == __class_KernelAddressSpace );
	function_precondition ( creation_arguments != NULL );

	status_t status = __arch_kernel_address_space_init(kas);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	return kas;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
