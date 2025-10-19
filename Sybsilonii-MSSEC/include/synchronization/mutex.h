
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mutex.h                                                                         **
 **  Description: Definition of the mutex synchronization lock.                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **    Spinlock is a type of synchronization mechanism in which the thread attempting to get hold **
 **  of it (locking it) is looping endlessy in a tight loop ("spinning") until the lock is relea- **
 **  sed and which it point it might acquire it if no other thread has successfully acquired alr- **
 **  eady in between. The test for the lock availability is implemented by repeatedly checking if **
 **  it is available in each and every iteration of the loop thus the thread trying to acquire    **
 **  the mutex is kept active (busy) executing on the CPU and does not make any other useful      **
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

#if !defined ( __SYBSILONII_SYNCHRONIZATION_MUTEX_H__ )
#define __SYBSILONII_SYNCHRONIZATION_MUTEX_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

//#include <architecture/synchronization/mutex.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct mutex_lock {
	unsigned long		raw_lock;
} mutex_lock_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mutex_lock_initialize
 * Description   : Initialize a mutex lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mutex - The mutex lock to initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void mutex_lock_initialize (mutex_lock_t* mutex);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : mutex_allocate
 * Description   : Dynamically allocate and initialize a mutex lock.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @allocator - The memory allocator to use to allocate the memory for the mutex lock
 *                              (pass NULL as usual for the `__sys_kmem' kernel standard memory allocator).
 * Return        : A new mutex lock or NULL if out of memory.
 ************************************************************************************************************/

static inline mutex_lock_t* mutex_lock_allocate (const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mutex_lock_delete
 * Description   : Free dynamically allocated mutex previously allocated with `mutex_lock_allocate'.
 * -----------------------------------------------------------------------------------------------------
 * Parameters     @allocator - The memory allocator to use to deallocate the memory of the mutex lock
 *                             (must be the same allocator passed to `mutex_lock_allocate').
 * Return        : None.
 *******************************************************************************************************/

static inline void mutex_lock_delete (mutex_lock_t* spinlock, const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mutex_try_lock
 * Description   : Try to lock a mutex without blocking (returning immediately on failure).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mutex - The mutex lock to try locking.
 * Return        : true - If the mutex was successfully locked (taken), false - otherwise.
 *******************************************************************************************************/

static inline bool mutex_try_lock (mutex_lock_t* mutex);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mutex_lock / unlock
 * Description   : Try locking a mutex blocking until successful / Unlock a mutex.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mutex - The mutex to lock / unlock.
 * Return        : None.
 *******************************************************************************************************/

static inline void mutex_lock (mutex_lock_t* mutex);
static inline void mutex_unlock (mutex_lock_t* mutex);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mutex_is_locked
 * Description   : Test whether a given mutex is locked or not.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @mutex - The mutex to test for locking status.
 * Return        : true - if the lock is locked, false - otherwise.
 *******************************************************************************************************/

static inline bool mutex_is_locked (const mutex_lock_t* mutex);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
mutex_lock_initialize (mutex_lock_t *const mutex)
{
	debug_printf_function_trace("mutex=%p", mutex);
	function_precondition ( mutex != NULL );
}

static inline mutex_lock_t*
mutex_lock_allocate (const memory_allocator_t *const A)
{
	debug_printf_function_trace("allocator=%p", A);

	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	mutex_lock_t* mutex = (A == NULL) ?
									kmemallocate(sizeof(*mutex))			:
								 	A->allocate(A, sizeof(*mutex));

	if ( likely ( mutex != NULL ) )
		mutex_lock_initialize(mutex);

	return mutex;
}

static inline void
mutex_lock_delete (mutex_lock_t *const mutex, const memory_allocator_t *const A)
{
	debug_printf_function_trace("mutex=%p,allocator=%p", mutex, A);

	function_precondition ( (A != NULL && A->free != NULL) || A == NULL );

	if ( A == NULL )	kmemfree(mutex);
	else					A->free(A, mutex);
}

static inline bool
mutex_try_lock (mutex_lock_t *const mutex)
{
	debug_printf_function_trace("mutex=%p", mutex);
	function_precondition ( mutex != NULL );
	return false;
}

static inline void
mutex_lock (mutex_lock_t *const mutex)
{
	debug_printf_function_trace("mutex=%p", mutex);
	function_precondition ( mutex != NULL );
}

static inline void
mutex_unlock (mutex_lock_t *const mutex)
{
	debug_printf_function_trace("mutex=%p", mutex);
	function_precondition ( mutex != NULL );
}

static inline bool
mutex_is_locked (const mutex_lock_t* mutex)
{
	debug_printf_function_trace("mutex=%p", mutex);
	function_precondition ( mutex != NULL );
	return false;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYNCHRONIZATION_MUTEX_H__ */
