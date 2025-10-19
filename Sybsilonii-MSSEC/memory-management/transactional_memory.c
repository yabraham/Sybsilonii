
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/transactional_memory.c                                        **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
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

#include <assertion.h>
#include <memory-management/transactional_memory.h>
#include <library/bitmap.h>
#include <library/containers/dynamic_table.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct tm_transaction_descr_t tm_transaction_descr_t;
typedef struct tm_object_reference_t tm_object_reference_t;

typedef enum {
	TM_Transaction_State_Allocated 	= 0,
	TM_Transaction_State_Active 		= 1,
	TM_Transaction_State_Committed,
	TM_Transaction_State_Aborted,
} TM_Transaction_State_t;

typedef struct tm_transaction_descr {		/* Transactional memory descriptor */
	TM_Transaction_State_t	state;											/* the current state of the transaction */
	dynamic_table_t			ro_objects_table, rw_objects_table;		/* table of the associated transactional objects */
	size_t						ro_obj_table_size, rw_obj_table_size;	/* current index into the table of objects above */
	memory_allocator			allocator;
} tm_transaction_descr_t;

typedef struct tm_object_descr {				/* Transactional object descriptor */
	union {
		const void		*	ro_current_version;
		void				*	rw_current_version;
	};
	union {
		const void		*	ro_old_version;
		void				*	rw_old_version;
	};
} tm_object_descr_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern tm_transaction_descr_t*
tm_allocate_transaction (memory_allocator allocator)
{
	debug_printf_function_trace("allocator=%p", (void*)allocator);

	function_precondition ( allocator != NULL );
	function_precondition ( allocator->allocate != NULL );
	function_precondition ( allocator->free != NULL );

	tm_transaction_descr_t *const transaction = allocator->allocate(allocator->context, sizeof(*transaction));

	if ( unlikely ( transaction == NULL ) )
		return NULL;

	transaction->state		= TM_Transaction_State_Allocated;
	transaction->allocator 	= allocator;

	dynamic_table_init(&transaction->ro_objects_table, "tm_transaction_objects", allocator, 0);
	dynamic_table_init(&transaction->rw_objects_table, "tm_transaction_objects", allocator, 0);

	transaction->ro_obj_table_size = 0;
	transaction->rw_obj_table_size = 0;

	return transaction;
}

extern void
tm_delete_transaction (tm_transaction_descr_t *const transaction)
{
	debug_printf_function_trace("transaction=%p", (void*)transaction);

	function_precondition ( transaction->allocator != NULL );
	function_precondition ( transaction->allocator->free != NULL );

	assert ( transaction->state != TM_Transaction_State_Active );

	memory_allocator allocator = transaction->allocator;
	allocator->free(allocator->context, transaction);
}

extern tm_transaction_descr_t*
tm_start_transaction (tm_transaction_descr_t *const transaction)
{
	debug_printf_function_trace("transaction=%p", (void*)transaction);
	transaction->state = TM_Transaction_State_Active;
	return transaction;
}

extern const void*
tm_access_object_for_reading (tm_transaction_descr_t *const transaction, tm_object_descr_t *const object)
{
	debug_printf_function_trace("transaction=%p,object=%p", (void*)transaction, (void*)object);

	function_precondition ( transaction != NULL );
	function_precondition ( object != NULL );

	if ( dynamic_table_put_e_at(&transaction->ro_objects_table, object, transaction->ro_obj_table_size) != NULL )
		return NULL;

	transaction->ro_obj_table_size++;

	return object->ro_current_version;
}

extern void*
tm_access_object_for_writing (tm_transaction_descr_t *const transaction, tm_object_descr_t *const object)
{
	debug_printf_function_trace("transaction=%p,object=%p", (void*)transaction, (void*)object);

	function_precondition ( transaction != NULL );
	function_precondition ( object != NULL );

	if ( dynamic_table_put_e_at(&transaction->rw_objects_table, object, transaction->rw_obj_table_size) != NULL )
		return NULL;

	transaction->rw_obj_table_size++;

	return object->rw_current_version;
}

extern void
tm_commit_transaction (tm_transaction_descr_t *const transaction)
{
	debug_printf_function_trace("transaction=%p", (void*)transaction);
}

extern void
tm_abort_transaction (tm_transaction_descr_t *const transaction)
{
	debug_printf_function_trace("transaction=%p", (void*)transaction);
}

extern bool
tm_validate_transaction (tm_transaction_descr_t *const transaction)
{
	debug_printf_function_trace("transaction=%p", (void*)transaction);
	return false;
}

extern tm_object_descr_t*
tm_attach_object (tm_transaction_descr_t *const transaction, object_t *const object)
{
	debug_printf_function_trace("transaction=%p,object=%p", (void*)transaction, (void*)object);
	return NULL;
}

extern tm_object_descr_t*
tm_detach_object (tm_object_descr_t *const object)
{
	debug_printf_function_trace("tm_object=%p", (void*)object);
	return object;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
