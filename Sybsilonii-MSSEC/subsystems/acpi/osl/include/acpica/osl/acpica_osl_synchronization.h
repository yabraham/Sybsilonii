
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/include/osl/acpica/acpica_osl_synchronization.h                        **
 **  Description: Header file for ACPICA Sybsilonii OS Services Layer (OSL) for synchronization.  **
 **               These interfaces are required in order to compile the ASL compiler and the      **
 **               various ACPICA tools under Sybsilonii.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** The ACPI Component Architecture (also referred to by the term “ACPICA” in this document)      **
 ** defines and implements a group of software components that together create an implementation  **
 ** of the ACPI specification. A major goal of the architecture is to isolate all operating syst- **
 ** -em dependencies to a relatively small translation or conversion layer (the OS Services Laye- **
 ** -r) so that the bulk of the ACPICA code is independent of any individual operating system.    **
 ** Therefore, hosting the ACPICA code on new operating systems requires no source changes within **
 ** the ACPICA code itself.                                                                       **
 **                                                                                               **
 ** The components of the architecture include:                                                   **
 **                                                                                               **
 ** o) An OS-independent, kernel-resident ACPICA Subsystem component that provides the            **
 **    fundamental ACPI services such as the AML interpreter and namespace management.            **
 ** o) An OS-dependent OS Services Layer for each host operating system to provide OS support     **
 **    for the OS-independent ACPICA Subsystem.                                                   **
 ** o) An ASL compiler-disassembler for translating ASL code to AML byte code and for             **
 **    disassembling existing binary ACPI tables back to ASL source code.                         **
 ** o) Several ACPI utilities for executing the interpreter in ring 3 user space, extracting bin- **
 **    -ary ACPI tables from the output of the AcpiDump utility, and translating the ACPICA sour- **
 **    -ce code to Linux/Unix format.                                                             **
 **                                                                                               **
 **  (description taken from ACPICA Reference Manual - https://www.acpica.org/documentation       **
 ** ____________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “ACPI Component Architecture User Guide and Programmer Reference,      **
 **  OS-IndependentKernel Subsystem, Debugger, and Utilities.” guide from https://acpica.org.     **
 ** _____________________________________________________________________________________________ **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_SUBSYSTEMS_ACPI_OSL_SYNCHRONIZATION_H__ )
#define __SYBSILONII_SUBSYSTEMS_ACPI_OSL_SYNCHRONIZATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <synchronization.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct acpi_spinlock {
	spinlock_t lock;
} acpi_spinlock_t;

typedef struct acpi_semaphore_lock {
	semaphore_t lock;
} acpi_semaphore_lock_t;

typedef struct acpi_mutex_lock {
	mutex_lock_t lock;
} acpi_mutex_lock_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : acpi_[spinlock/semaphore_lock/mutex_lock]_initialize
 * Description   : Initialize an  ACPI spinlock / semaphore / mutex lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The ACPI spinlock / semaphore /mutex lock to initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void acpi_spinlock_initialize (acpi_spinlock_t* spinlock);
static inline void acpi_semaphore_lock_initialize (acpi_semaphore_lock_t* spinlock);
static inline void acpi_mutex_lock_initialize (acpi_mutex_lock_t* spinlock);

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : acpi_[spinlock/semaphore_lock/mutex_lock]_allocate
 * Description   : Dynamically allocate and initialize a spinlock / semaphore / mutex lock.
 * -----------------------------------------------------------------------------------------------------------------
 * Parameters    : @allocator - The memory allocator to use to allocate the memory for the spinlock / semaphore /
 *                              mutex lock (pass NULL as usual for the `__sys_kmem' kernel standard memory
 *                              allocator).
 * Return        : A new spinlock / semaphore / mutex lock or NULL if out of memory.
 *******************************************************************************************************************/

static inline acpi_spinlock_t* acpi_spinlock_allocate (const memory_allocator_t* allocator);
static inline acpi_semaphore_lock_t* acpi_semaphore_lock_allocate (const memory_allocator_t* allocator);
static inline acpi_mutex_lock_t* acpi_mutex_lock_allocate (const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : acpi_[spinlock/semaphore_lock/mutex]_delete
 * Description   : Free dynamically allocated ACPI spinlock / semaphore / mutex lock previously allocated with
 *                `acpi_spinlock_allocate' / `acpi_semaphore_lock_allocate' / `acpi_mutex_lock_allocate' res-
 *                 pectively.
 * ------------------------------------------------------------------------------------------------------------
 * Parameters     @allocator - The memory allocator to use to deallocate the memory of the ACPI spinlock
 *                             (must be the same allocator passed to `acpi_spinlock_allocate').
 * Return        : None.
 **************************************************************************************************************/

static inline void acpi_spinlock_delete (acpi_spinlock_t* spinlock, const memory_allocator_t* allocator);
static inline void acpi_semaphore_lock_delete (acpi_semaphore_lock_t* semlock, const memory_allocator_t* allocator);
static inline void acpi_mutex_lock_delete (acpi_mutex_lock_t* mtxlock, const memory_allocator_t* allocator);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : acpi_[spinlock/mutex_lock]_lock
 * Description   : Try locking an ACPI spinlock / mutex lock blocking until successful.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @acpi_[spin/mtx]lock - The ACPI spinlock / mutex lock to lock.
 * Return        : None.
 *******************************************************************************************************/

static inline void acpi_spinlock_lock (acpi_spinlock_t* spinlock);
static inline status_t acpi_mutex_lock (acpi_mutex_lock_t* mtxlock, time_t timeout);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : acpi_[spinlock/semaphore_lock/acpi_lock]_unlock
 * Description   : Unlock a spinlock / semaphore / mutex lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @acpi_[spin/mtx]lock - The ACPI spinlock / semaphore / mutex lock to unlock.
 * Return        : None.
 *******************************************************************************************************/

static inline void acpi_spinlock_unlock (acpi_spinlock_t* spinlock);
static inline void acpi_mutex_unlock (acpi_mutex_lock_t* mtxlock);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : acpi_semaphore_lock_down
 * Description   : Try locking an ACPI semaphore lock blocking until successful or timeout.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @acpi_semlock - The ACPI semaphore lock to lock.
 *                 @units        - The number of units to lock.
 *                 @timeout      - Grace time attempting to lock the semaphore.
 * Return        : SUCCESS - if @units of lock were successfully taken, or
 *                 __sys_Status_ERROR_Timeout - in case of a timeout.
 *******************************************************************************************************/

static inline status_t acpi_semaphore_lock_down (acpi_semaphore_lock_t* semlock, unsigned int units, time_t timeout);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : acpi_semaphore_lock_up
 * Description   : Unlock semaphore lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @acpi_semlock - The ACPI semaphore lock to unlock.
 *                 @units        - The number of units to signal.
 * Return        : None.
 *******************************************************************************************************/

static inline void acpi_semaphore_lock_up (acpi_semaphore_lock_t* semlock, unsigned int units);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * ____________________________________________________________________________
 * ACPI lock initialization functions.
 */

static inline void
acpi_spinlock_initialize (acpi_spinlock_t *const acpi_spinlock)
{
	debug_printf_function_trace("acpi_spinlock=%p", acpi_spinlock);
	function_precondition ( acpi_spinlock != NULL );
	spinlock_initialize(&acpi_spinlock->lock);
}

static inline void
acpi_semaphore_lock_initialize (acpi_semaphore_lock_t *const acpi_semlock)
{
	debug_printf_function_trace("acpi_semlock=%p", acpi_semlock);
	function_precondition ( acpi_semlock != NULL );
	semaphore_initialize(&acpi_semlock->lock);
}

static inline void
acpi_mutex_lock_initialize (acpi_mutex_lock_t *const acpi_mtxlock)
{
	debug_printf_function_trace("acpi_mtxlock=%p", acpi_mtxlock);
	function_precondition ( acpi_mtxlock != NULL );
	mutex_lock_initialize(&acpi_mtxlock->lock);
}

/*
 * ____________________________________________________________________________
 * ACPI lock allocation functions.
 */

static inline acpi_spinlock_t*
acpi_spinlock_allocate (const memory_allocator_t *const A)
{
	debug_printf_function_trace("allocator=%p", A);

	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	acpi_spinlock_t* acpi_spinlock =
		(A == NULL)
			? kmemallocate(sizeof(*acpi_spinlock))
			: A->allocate(A, sizeof(*acpi_spinlock));

	if ( likely ( acpi_spinlock != NULL ) )
		acpi_spinlock_initialize(acpi_spinlock);

	return acpi_spinlock;
}

static inline acpi_semaphore_lock_t*
acpi_semaphore_lock_allocate (const memory_allocator_t *const A)
{
	debug_printf_function_trace("allocator=%p", A);

	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	acpi_semaphore_lock_t* acpi_semlock =
		(A == NULL)
			? kmemallocate(sizeof(acpi_semaphore_lock_t))
			: A->allocate(A, sizeof(acpi_semaphore_lock_t));

	if ( likely ( acpi_semlock != NULL ) )
		acpi_semaphore_lock_initialize(acpi_semlock);

	return acpi_semlock;
}

static inline acpi_mutex_lock_t*
acpi_mutex_lock_allocate (const memory_allocator_t *const A)
{
	debug_printf_function_trace("allocator=%p", A);

	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	acpi_mutex_lock_t* acpi_mtxlock =
		(A == NULL)
			? kmemallocate(sizeof(acpi_mutex_lock_t))
			: A->allocate(A, sizeof(acpi_mutex_lock_t));

	if ( likely ( acpi_mtxlock != NULL ) )
		acpi_mutex_lock_initialize(acpi_mtxlock);

	return acpi_mtxlock;
}

/*
 * ____________________________________________________________________________
 * ACPI lock deletion functions.
 */

static inline void
acpi_spinlock_delete (acpi_spinlock_t* acpi_spinlock, const memory_allocator_t *const A)
{
	debug_printf_function_trace("acpi_spinlock=%p,allocator=%p", acpi_spinlock, A);

	function_precondition ( (A != NULL && A->free != NULL) || A == NULL );

	if ( A == NULL )
		kmemfree(acpi_spinlock);
	else
		A->free(A, acpi_spinlock);
}

static inline void
acpi_semaphore_lock_delete (acpi_semaphore_lock_t* acpi_semlock, const memory_allocator_t *const A)
{
	debug_printf_function_trace("acpi_semlock=%p,allocator=%p", acpi_semlock, A);

	function_precondition ( (A != NULL && A->free != NULL) || A == NULL );

	if ( A == NULL )
		kmemfree(acpi_semlock);
	else
		A->free(A, acpi_semlock);
}

static inline void
acpi_mutex_lock_delete (acpi_mutex_lock_t* acpi_mtxlock, const memory_allocator_t *const A)
{
	debug_printf_function_trace("acpi_mtxlock=%p,allocator=%p", acpi_mtxlock, A);

	function_precondition ( (A != NULL && A->free != NULL) || A == NULL );

	if ( A == NULL )
		kmemfree(acpi_mtxlock);
	else
		A->free(A, acpi_mtxlock);
}

/*
 * ____________________________________________________________________________
 * ACPI locking functions.
 */

static inline void
acpi_spinlock_lock (acpi_spinlock_t *const acpi_spinlock)
{
	debug_printf_function_trace("acpi_spinlock=%p", acpi_spinlock);
	function_precondition ( acpi_spinlock != NULL );
	spinlock_lock(&acpi_spinlock->lock);
}

static inline status_t
acpi_mutex_lock (acpi_mutex_lock_t *const acpi_mtxlock, const time_t timeout)
{
	debug_printf_function_trace("acpi_mtxlock=%p,timeout=%pT", acpi_mtxlock, &timeout);
	/* TODO: Remove this once early ACPI init works */
	if ( acpi_mtxlock == NULL )
		return SUCCESS;
	function_precondition ( acpi_mtxlock != NULL );
//	mutex_lock_lock(&acpi_mtxlock->lock);
	return SUCCESS;
}

static inline status_t
acpi_semaphore_lock_down (acpi_semaphore_lock_t *const acpi_semlock, unsigned int units, const time_t timeout)
{
	debug_printf_function_trace("acpi_semlock=%p,units=%u,timeout=%pT", acpi_semlock, units, &timeout);
	function_precondition ( acpi_semlock != NULL );
//	semaphore_lock_lock(&acpi_semlock->lock);
	return SUCCESS;
}

/*
 * ____________________________________________________________________________
 * ACPI unlocking functions.
 */

static inline void
acpi_spinlock_unlock (acpi_spinlock_t *const acpi_spinlock)
{
	debug_printf_function_trace("acpi_spinlock=%p", acpi_spinlock);
	function_precondition ( acpi_spinlock != NULL );
	spinlock_unlock(&acpi_spinlock->lock);
}

static inline void
acpi_mutex_unlock (acpi_mutex_lock_t *const acpi_mtxlock)
{
	debug_printf_function_trace("acpi_mtxlock=%p", acpi_mtxlock);
	/* TODO: Remove this once early ACPI init works */
	if ( acpi_mtxlock == NULL )
		return;
	function_precondition ( acpi_mtxlock != NULL );
//	mutex_lock_unlock(&acpi_mtxlock->lock);
}

static inline void
acpi_semaphore_lock_up (acpi_semaphore_lock_t *const acpi_semlock, unsigned int units)
{
	debug_printf_function_trace("acpi_semlock=%p,units=%u", acpi_semlock, units);
	function_precondition ( acpi_semlock != NULL );
//	semaphore_lock_unlock(&acpi_semlock ->lock);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SUBSYSTEMS_ACPI_OSL_SYNCHRONIZATION_H__ */
