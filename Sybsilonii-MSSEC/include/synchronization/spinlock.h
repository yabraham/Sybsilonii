
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    spinlock.h                                                                      **
 **  Description: Definition of the spinlock synchronization lock.                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **    Spinlock is a type of synchronization mechanism in which the thread attempting to get hold **
 **  of it (locking it) is looping endlessy in a tight loop ("spinning") until the lock is relea- **
 **  sed and which it point it might acquire it if no other thread has successfully acquired alr- **
 **  eady in between. The test for the lock availability is implemented by repeatedly checking if **
 **  it is available in each and every iteration of the loop thus the thread trying to acquire    **
 **  the spinlock is kept active (busy) executing on the CPU and does not make any other useful   **
 **  task.                                                                                        **
 **                                                                                               **
 **    Spinlocks are to be used only with (very) short time durations because they keep the CPU   **
 **  from servicing other threads while not contributing to system progress and achieving basica- **
 **  lly nothing. Spinlocks can also be easily contribute to deadlock situations if not used car- **
 **  efully.                                                                                      **
 **  ___________________________________________________________________________________________  **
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

#if !defined ( __SYBSILONII_SYNCHRONIZATION_SPINLOCK_H__ )
#define __SYBSILONII_SYNCHRONIZATION_SPINLOCK_H__ __FILE__

#include <types.h>
#include <types/timeout.h>
#include <architecture/synchronization/spinlock.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct spinlock {
	__arch_spinlock_t	lock;
} spinlock_t;

#ifndef __arch_spinlock_STATIC_INIT
#	error architecture-specific initializer of spinlock is missing.
#endif

#define __spinlock_STATIC_INIT	{ .lock = __arch_spinlock_STATIC_INIT, }

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : spinlock_initialize
 * Description   : Initialize a spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The spinlock to initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void spinlock_initialize (spinlock_t* spinlock);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : spinlock_allocate
 * Description   : Dynamically allocate and initialize a spinlock.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @allocator - The memory allocator to use to allocate the memory for the spinlock
 *                              (pass NULL as usual for the `__sys_kmem' kernel standard memory allocator).
 * Return        : A new spinlock or NULL if out of memory.
 ************************************************************************************************************/

static inline spinlock_t* spinlock_allocate (const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : spinlock_delete
 * Description   : Free dynamically allocated spinlock previously allocated with `spinlock_allocate'.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     @allocator - The memory allocator to use to deallocate the memory of the spinlock
 *                             (must be the same allocator passed to `spinlock_allocate').
 * Return        : None.
 *******************************************************************************************************/

static inline void spinlock_delete (spinlock_t* spinlock, const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : spinlock_lock / unlock
 * Description   : Try locking a spinlock blocking until successful / Unlock a spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The spinlock to lock / unlock.
 * Return        : None.
 *******************************************************************************************************/

static inline void spinlock_lock (spinlock_t* spinlock);
static inline void spinlock_unlock (spinlock_t* spinlock);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : spinlock_try_locking
 * Description   : Try to lock a spinlock without blocking (returning immediately on failure).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The spinlock to try locking.
 * Return        : true - If the lock was successfully locked (taken), false - otherwise.
 *******************************************************************************************************/

static inline bool spinlock_try_locking (spinlock_t* spinlock);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : spinlock_try_locking_timed
 * Description   : Try to lock a spinlock blocking for specified duration of time.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The spinlock to try locking.
 *                 @deadline - The timeout used to limit the blocking duration.
 * Return        : true - If the lock was successfully locked (taken), false - otherwise.
 *******************************************************************************************************/

static inline bool spinlock_try_locking_timed (spinlock_t* spinlock, const timeout_t* timeout);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : spinlock_is_locked
 * Description   : Test whether the given spinlock is locked or not.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The spinlock to test for locking status.
 * Return        : true - if the lock is locked, false - otherwise.
 *******************************************************************************************************/

static inline bool spinlock_is_locked (const spinlock_t* spinlock);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
spinlock_initialize (spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	__arch_spinlock_initialize(&spinlock->lock);
}

static inline spinlock_t*
spinlock_allocate (const memory_allocator_t *const A)
{
	debug_printf_function_trace("allocator=%p", A);

	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	spinlock_t* spinlock = (A == NULL) ?
									kmemallocate(sizeof(spinlock_t))			:
									A->allocate(A, sizeof(spinlock_t));

	if ( likely ( spinlock != NULL ) )
		spinlock_initialize(spinlock);

	return spinlock;
}

static inline void
spinlock_delete (spinlock_t* spinlock, const memory_allocator_t *const A)
{
	debug_printf_function_trace("spinlock=%p,allocator=%p", spinlock, A);

	function_precondition ( (A != NULL && A->free != NULL) || A == NULL );

	if ( A == NULL )	kmemfree(spinlock);
	else					A->free(A, spinlock);
}

static inline void
spinlock_lock (spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	__arch_spinlock_lock(&spinlock->lock);
}

static inline bool
spinlock_try_locking (spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	return __arch_spinlock_try_locking(&spinlock->lock);
}

static inline bool
spinlock_try_locking_timed (spinlock_t *const spinlock, const timeout_t *const timeout)
{
	debug_printf_function_trace("spinlock=%p,timeout=%p", spinlock, timeout);
	function_precondition ( spinlock != NULL );
	function_precondition ( timeout != NULL );
	return __arch_spinlock_try_locking(&spinlock->lock);
}

static inline void
spinlock_unlock (spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	__arch_spinlock_unlock(&spinlock->lock);
}

static inline bool
spinlock_is_locked (const spinlock_t* spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	return __arch_spinlock_is_locked(&spinlock->lock);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYNCHRONIZATION_SPINLOCK_H__ */
