
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tm_primitives.h                                                                 **
 **  Description: This is the abstract base class of transactional memory objects.                **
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
#if !defined ( __SYBSILONII_TRANSACTIONAL_MEMORY_PRIMITIVES_H__ )
#define __SYBSILONII_TRANSACTIONAL_MEMORY_PRIMITIVES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <memory-management/transactional-memory/tm_types.h>
#include <assertion.h>
#include <utilities/function_macros.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct tm_transaction_descr_t tm_transaction_descr_t;
typedef struct tm_object_descr_t tm_object_descr_t;

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : tm_allocate_transaction / tm_delete_transaction / tm_start_transaction
 * -------------------------------------------------------------------------------------------------------
 * Description   : Create and start a new memory transaction /
 *                 Destroy a memory transaction releasing all memory associated with the transaction
 *                  including stored objects /
 *                 Start a given transaction from which point objects can be associated (linked) and
 *                  accessed for either reading, writing or both.
 * -------------------------------------------------------------------------------------------------------
 * Parameters    : @allocator - The memory allocator to use to allocate the transaction and its assoicated
 *                 meta information.
 *                 @transaction - The transaction to delete / start.
 * Return        : A newly created transaction referred by a descriptor or NULL if no memory is available.
 *                 The descriptor returned can be used to manage the transaction and whenever access
 *                 to the objects for reading and/or updating is needed.
 *********************************************************************************************************/

extern tm_transaction_descr_t* tm_allocate_transaction (memory_allocator_t* allocator);
extern void tm_delete_transaction (tm_transaction_descr_t *const transaction);
extern tm_transaction_descr_t* tm_start_transaction (tm_transaction_descr_t *const transaction);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : tm_access_object_for_reading / tm_access_object_for_writing
 * -----------------------------------------------------------------------------------------------------
 * Description   : Access the associated objects of given transaction for reading and/or writing.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @transaction_descr - The transaction involved that is in-progress (activated).
 *                 @object_desc       - The object to access.
 * Return        : A machine pointer (word) to the object that can be directly accessed by user code.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : 1. The objects returned are safe to access -until- the transaction either commits or
 *                 aborts.
 *                 2. The object returned by tm_access_for_reading cannot be used for updates.
 *******************************************************************************************************/

extern const void* tm_access_object_for_reading (tm_transaction_descr_t *const transaction, tm_object_descr_t *const object);
extern void* tm_access_object_for_writing (tm_transaction_descr_t *const transaction, tm_object_descr_t *const object);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : tm_commit_transaction / tm_abort_transaction
 * -----------------------------------------------------------------------------------------------------
 * Description   : Attempt to commit an active transaction by trying to update all of its associated
 *                 objects in a consistent way. If the transaction commits successfully then all updates
 *                 to the associated objects become atomically visible, otherwise if not all of the
 *                 objects are consistent then the transaction fails
 *                 / Abort an active transaction and release all associated objects. All updates done
 *                 during the transaction are lost.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @transaction_descr - The transaction to delete.
 * Return        : A newly created transaction referred by a descriptor or NULL in case of an error.
 *                 The descriptor returned can be used to manage the transaction and whenever access
 *                 to the objects for reading and/or updating is needed.
 *******************************************************************************************************/

extern void tm_commit_transaction (tm_transaction_descr_t *const transaction);
extern void tm_abort_transaction (tm_transaction_descr_t *const transaction);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : tm_validate_transaction
 * -----------------------------------------------------------------------------------------------------
 * Description   : Checks a given active transaction for consistency.  This determines if the given
 *                 transaction can possibly commit successfully or if it will definitely fail to commit
 *                 successfully.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @transaction - The transaction to validate.
 * Return        : true if the transaction is in a consistent state, otherwise false.
 *******************************************************************************************************/

extern bool tm_validate_transaction (tm_transaction_descr_t *const transaction);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : tm_allocate_transaction / tm_delete_transaction
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create and start a new memory transaction / Destroy a memory transaction releasing
 *                 all memory associated with the transaction including stored objects.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCIPTION OF OUTPUT
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ADD YOUR NOTES HERE
 *******************************************************************************************************/

extern tm_object_descr_t* tm_attach_object (tm_transaction_descr_t *const transaction, object_t *const object);
extern tm_object_descr_t* tm_detach_object (tm_object_descr_t *const object);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TRANSACTIONAL_MEMORY_PRIMITIVES_H__ */
