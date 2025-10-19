
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/virtual_page_descriptor.c                                     **
 **  Description: Implementation of architecture-independent virtual page descriptor.             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <string.h>
#include <system.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_virtual_page_descriptor.h>
#include <synchronization/memory_barriers.h>
#include <system/parameters.h>
#include <utilities/function_macros.h>
#include <utilities/compare_exchange.h>
#include <utilities/alignment.h>
#include <utilities/ilog2.h>
#include <debug/debug_trace_print.h>
#include <stacktrace.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_virtpage_init
 * Description   : Initialize a virtual page descriptor @virtpage.
 * Parameters    : @virtpage - The virtual page descriptor to initialize.
 ******************************************************************************************************/

extern void
mm_virtpage_init (mm_virtpage_t* virtpage)
{
	debugv_printf_function_trace("virtpage=%p", virtpage);
	function_precondition ( virtpage != NULL );
	virtpage->physical_backend = NULL;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_virtpage_pending_operation_initialize
 * ----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pending operation descriptor @op_desc and associate (i.e. on which to
 *                 perform the operation) it with @pagelist.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc - The pending operation descriptor to initialize.
 *                 @pagelist - The pagelist to associate with @op_desc.
 ******************************************************************************************************/

extern void
mm_virtpage_pending_operation_initialize (mm_virtpage_pending_op_descriptor_t *const op_desc, mm_virtpage_pagelist_t *const pagelist)
{
	debugv_printf_function_trace("op_desc=%p,pagelist=%p", op_desc, pagelist);

	function_precondition ( op_desc != NULL );
	function_precondition ( pagelist != NULL );

	* (__mm_page_pagelist_t **) &op_desc->pagelist = pagelist;

	op_desc->push_ctrl.page = NULL;
	op_desc->push_ctrl.pagelist = NULL;
	op_desc->push_ctrl.page_was_snatched = false;

	op_desc->pick_ctrl.pagelist = NULL;

	op_desc->remove_ctrl.new_previous = op_desc->remove_ctrl.new_next = NULL;
	op_desc->remove_ctrl.old_previous = op_desc->remove_ctrl.old_next = NULL;

	op_desc->in_progress	= false;
	op_desc->completed	= false;
	op_desc->stop			= false;
}

extern void
mm_virtpage_pending_operation_reinit (mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	function_precondition ( op_desc != NULL );
	function_precondition ( op_desc->pagelist != NULL );

	op_desc->in_progress	= false;
	op_desc->completed	= false;
	op_desc->stop			= false;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : mm_virtpage_publish_pending_operation
 * ----------------------------------------------------------------------------------------------------
 * Description   : Publish (make it available to any concurrent thread) a pagelist operation that the
 *                 calling thread cannot complete immediately (and so is blocked on it) so that other
 *                 concurrent (aka foreign) threads can complete it on behalf of the calling thead and
 *                 so unblock it.
 * ----------------------------------------------------------------------------------------------------
 * Parameters    : @pagelist - The page link of which pending operation is to be published.
 *                 @op_desc  - The pending operation descriptor of the current thread's.
 * ----------------------------------------------------------------------------------------------------
 * Return        : true - The pending operation published successfully, otherwise false.
 ******************************************************************************************************/

extern bool
mm_virtpage_publish_pending_operation (mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	function_precondition ( op_desc != NULL );
	function_precondition ( op_desc->pagelist != NULL );
	function_precondition ( (((long)op_desc) & 1) == 0 );

	function_precondition ( op_desc->type > __mm_virtpage_pending_op_valid && op_desc->type < __mm_virtpage_pending_op_invalid );
	function_precondition ( op_desc->pagelist != NULL );

	if ( (op_desc->completed | op_desc->stop | op_desc->in_progress) )
		return false;

	return atomic_pointer_compare_exchange(&op_desc->pagelist->pending_op_descriptor, NULL, op_desc);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : mm_virtpage_unpublish_pending_operation
 * Description   : Remove a published operation description from a pagelist.
 * Return        : true - The pending operation description was removed (unpublished) successfully, otherwise false.
 *********************************************************************************************************************/

extern bool
mm_virtpage_unpublish_pending_operation (mm_virtpage_pending_op_descriptor_t* op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	if ( ((void *)((long)op_desc & ~1UL)) == NULL )
		return false;

	op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)op_desc & ~1UL);
	assert ( op_desc != NULL );

	function_precondition ( op_desc != NULL );
	function_precondition ( (((long)op_desc) & 1) == 0 );
	function_precondition ( op_desc->pagelist != NULL );

	atomic_write(&op_desc->stop, true);

	const mm_virtpage_pending_op_descriptor_t *const untagged_op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)op_desc & ~1UL);
	const mm_virtpage_pending_op_descriptor_t *const NULL_op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)NULL | 1UL);

	return atomic_pointer_compare_exchange(&op_desc->pagelist->pending_op_descriptor, untagged_op_desc, NULL_op_desc);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : mm_virtpage_reference_pending_operation
 * ---------------------------------------------------------------------------------------------------------
 * Description   : Return a pointer to a pending operation descriptor of @pagelist by a foreign (i.e.
 *                 the thread other than the thread that created the pending operation descriptpr @op_desc
 *                 so that in can be processed by it.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc  - The pending operation descriptor to get a reference to.
 *                 @pagelist - The pagelist whose pending operation descriptor is to be taken.
 * ---------------------------------------------------------------------------------------------------------
 * Return        : A pointer to the operation descriptor that can be used by a foreign thread.
 ***********************************************************************************************************/

extern mm_virtpage_pending_op_descriptor_t*
mm_virtpage_reference_pending_operation (mm_virtpage_pagelist_t *const pagelist)
{
	debugv_printf_function_trace("pagelist=%p", pagelist);

	function_precondition ( pagelist != NULL );

	mm_virtpage_pending_op_descriptor_t *const pending_op_descriptor = atomic_pointer_read(&pagelist->pending_op_descriptor);
	mm_virtpage_pending_op_descriptor_t *const op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)pending_op_descriptor & ~1UL);

	assert ( ((long)op_desc & 1) == 0 );

	if ( op_desc == NULL )
		return NULL;

	const mm_virtpage_pending_op_descriptor_t *const untagged_op_desc = (void *) ((long)pending_op_descriptor & ~1UL);
	const mm_virtpage_pending_op_descriptor_t *const tagged_op_desc = (void *) ((long)pending_op_descriptor | 1UL);
	const mm_virtpage_pending_op_descriptor_t *const NULL_op_desc = (void *) ((long)NULL | 1UL);

	assert ( op_desc != NULL && op_desc != (void*) ((long)NULL | 1) );
	assert ( untagged_op_desc != NULL && untagged_op_desc != (void *) ((long)NULL | 1) );
	assert ( tagged_op_desc != (void*) ((long)NULL | 1) );

	if ( !atomic_pointer_compare_exchange(&pagelist->pending_op_descriptor, untagged_op_desc, tagged_op_desc) )
		return NULL;

	assert ( ((long)op_desc & 1) == 0 );

	if ( atomic_read(&op_desc->stop) ) {
		atomic_pointer_compare_exchange(&pagelist->pending_op_descriptor, tagged_op_desc, NULL_op_desc);
		return NULL;
	}

	function_postcondition ( ((long)op_desc & 1) == 0 );
	function_postcondition ( op_desc->pagelist != NULL );
	function_postcondition ( ((long)pagelist->pending_op_descriptor & 1UL) == 1 );
	function_postcondition ( ((long)op_desc->pagelist->pending_op_descriptor & 1UL) == 1 );
	function_postcondition ( op_desc->pagelist->pending_op_descriptor == tagged_op_desc );
	function_postcondition ( op_desc->pagelist == pagelist );

	return op_desc;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : mm_virtpage_dereference_pending_operation
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Remove the reference to a pending operation descriptor of a foreign thread (i.e. the thread
 *                 other than the thread that created the pending operation descriptpr @op_desc) so that it can
 *                 be discarded and recycled.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc - The pending operation descriptor to remove the reference to.
 ***************************************************************************************************************/

extern mm_virtpage_pending_op_descriptor_t*
mm_virtpage_dereference_pending_operation (mm_virtpage_pending_op_descriptor_t* op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	if ( ((mm_virtpage_pending_op_descriptor_t *)((long)op_desc & ~1UL)) == NULL )
		return NULL;

	function_precondition ( op_desc != NULL );

	op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)op_desc & ~1UL);

	assert ( ((long)op_desc & 1) == 0 );

	function_precondition ( op_desc != NULL );
	function_precondition ( op_desc->pagelist != NULL );
	function_precondition ( ((long)op_desc->pagelist->pending_op_descriptor & 1) == 1 );
	function_precondition ( (mm_virtpage_pending_op_descriptor_t *) ((long)op_desc->pagelist->pending_op_descriptor & ~1UL) != NULL );

	const mm_virtpage_pending_op_descriptor_t *const tagged_op_desc = (void *) ((long)op_desc->pagelist->pending_op_descriptor | 1UL);
	const mm_virtpage_pending_op_descriptor_t *const NULL_op_desc = (void *) ((long)NULL | 1UL);

	if ( !atomic_pointer_compare_exchange(&op_desc->pagelist->pending_op_descriptor, tagged_op_desc, NULL_op_desc) )
		return NULL;

	function_postcondition ( ((long)op_desc & 1) == 0 );

	return op_desc;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : mm_virtpage_start_pending_operation
 * -------------------------------------------------------------------------------------------------------------
 * Description   : Start processing the pending operation described by @op_desc with potentially completing and
 *                 committing or aborting that operation.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc - The pending operation descriptor of the operation to start.
 ***************************************************************************************************************/

extern bool
mm_virtpage_start_pending_operation (mm_virtpage_pending_op_descriptor_t *const op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	function_precondition ( op_desc != NULL );

	if ( atomic_read(&op_desc->completed) || atomic_read(&op_desc->stop) ) {
		atomic_write(&op_desc->in_progress, false);
		return false;
	}

	return atomic_compare_exchange(&op_desc->in_progress, false, true);
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : mm_virtpage_wait_pending_operation
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Wait for the operation described by @op_desc to be either committed or aborted by any foreign
 *                 thread that might got hold of the pending operation descriptor @op_desc.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @op_desc - The pending operation descriptor of the operation to wait for completion or abortion.
 ********************************************************************************************************************/

extern void
mm_virtpage_wait_pending_operation (mm_virtpage_pending_op_descriptor_t* op_desc)
{
	debugv_printf_function_trace("op_desc=%p", op_desc);

	if ( ((void *)((long)op_desc & ~1UL)) == NULL )
		return;

	op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)op_desc & ~1UL);

	assert ( ((long)op_desc & 1) == 0 );

	function_precondition ( op_desc != NULL );
	function_precondition ( op_desc->pagelist != NULL );
	function_precondition ( atomic_read(&op_desc->stop) );

	const mm_virtpage_pending_op_descriptor_t *const NULL_op_desc = (mm_virtpage_pending_op_descriptor_t *) ((long)NULL | 1UL);

	while ( mm_virtpage_pending_operation_is_in_progress(op_desc)														||
			  !atomic_pointer_compare_exchange(&op_desc->pagelist->pending_op_descriptor, NULL_op_desc, NULL) ) __cpu_pause();

	atomic_write(&op_desc->stop, false);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
