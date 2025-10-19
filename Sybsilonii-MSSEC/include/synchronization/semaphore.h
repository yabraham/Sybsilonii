
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    semaphore.h                                                                     **
 **  Description: Definition of the semaphore counting lock lock.                                 **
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

#if !defined ( __SYBSILONII_SYNCHRONIZATION_SEMAPHORE_H__ )
#define __SYBSILONII_SYNCHRONIZATION_SEMAPHORE_H__ __FILE__

#include <types.h>
#include <types/timeout.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct semaphore {
	unsigned long	value;
} semaphore_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : semaphore_initialize
 * Description   : Initialize a semaphore.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @semaphore - The semaphore to initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void semaphore_initialize (semaphore_t* semaphore);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : semaphore_allocate
 * Description   : Dynamically allocate and initialize a semaphore.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @allocator - The memory allocator to use to allocate the memory for the semaphore
 *                              (pass NULL as usual for the `__sys_kmem' kernel standard memory allocator).
 * Return        : A new semaphore or NULL if out of memory.
 ************************************************************************************************************/

static inline semaphore_t* semaphore_allocate (const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : semaphore_delete
 * Description   : Free dynamically allocated semaphore previously allocated with `semaphore_allocate'.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     @allocator - The memory allocator to use to deallocate the memory of the semaphore
 *                             (must be the same allocator passed to `semaphore_allocate').
 * Return        : None.
 *******************************************************************************************************/

static inline void semaphore_delete (semaphore_t* semaphore, const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : semaphore_lock / _unlock / _post
 * Description   : Try locking a semaphore blocking until successful / Unlock a semaphore.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @semaphore - The semaphore to lock / unlock.
 * Return        : None.
 *******************************************************************************************************/

static inline void semaphore_lock (semaphore_t* semaphore);

static inline void semaphore_unlock (semaphore_t* semaphore);
static inline void semaphore_post (semaphore_t* semaphore);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : semaphore_try_lock
 * Description   : Try to lock a semaphore without blocking (returning immediately on failure).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @semaphore - The semaphore to try locking.
 * Return        : true - If the lock was successfully locked (taken), false - otherwise.
 *******************************************************************************************************/

static inline bool semaphore_try_lock (semaphore_t* semaphore);
static inline bool semaphore_timed_wait (semaphore_t* semaphore, const timeout_t* timeout);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : semaphore_is_locked
 * Description   : Test whether the given semaphore is locked or not.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @semaphore - The semaphore to test for locking status.
 * Return        : true - if the lock is locked, false - otherwise.
 *******************************************************************************************************/

static inline bool semaphore_is_locked (const semaphore_t* semaphore);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
semaphore_initialize (semaphore_t *const semaphore)
{
	debug_printf_function_trace("semaphore=%p", semaphore);
	function_precondition ( semaphore != NULL );
}

static inline semaphore_t*
semaphore_allocate (const memory_allocator_t *const A)
{
	debug_printf_function_trace("allocator=%p", A);

	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	semaphore_t* semaphore = (A == NULL) ?
										kmemallocate(sizeof(semaphore_t))			:
										A->allocate(A, sizeof(semaphore_t));

	if ( likely ( semaphore != NULL ) )
		semaphore_initialize(semaphore);

	return semaphore;
}

static inline void
semaphore_delete (semaphore_t* semaphore, const memory_allocator_t *const A)
{
	debug_printf_function_trace("semaphore=%p,allocator=%p", semaphore, A);

	function_precondition ( (A != NULL && A->free != NULL) || A == NULL );

	if ( A == NULL )	kmemfree(semaphore);
	else					A->free(A, semaphore);
}

static inline bool
semaphore_try_lock (semaphore_t *const semaphore)
{
	debug_printf_function_trace("semaphore=%p", semaphore);
	function_precondition ( semaphore != NULL );
	return false;
}

static inline void
semaphore_lock (semaphore_t *const semaphore)
{
	debug_printf_function_trace("semaphore=%p", semaphore);
	function_precondition ( semaphore != NULL );
}

static inline bool
semaphore_timed_wait (semaphore_t *const semaphore, const timeout_t *const timeout)
{
	debug_printf_function_trace("semaphore=%p,timeout=%p", semaphore, timeout);
	function_precondition ( semaphore != NULL );
	function_precondition ( timeout != NULL );
	return false;
}

static inline void
semaphore_unlock (semaphore_t *const semaphore)
{
	debug_printf_function_trace("semaphore=%p", semaphore);
	function_precondition ( semaphore != NULL );
}

static inline void
semaphore_post (semaphore_t *const semaphore)
{
	semaphore_unlock(semaphore);
}

static inline bool
semaphore_is_locked (const semaphore_t* semaphore)
{
	debug_printf_function_trace("semaphore=%p", semaphore);
	function_precondition ( semaphore != NULL );
	return false;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYNCHRONIZATION_SEMAPHORE_H__ */

