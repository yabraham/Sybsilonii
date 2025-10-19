
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    reference_counter.h                                                             **
 **  Description: This is the definition of the reference count data type.                        **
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
#if !defined ( __SYBSILONII_SYSTEM_REFERENCE_COUNT_H__ )
#define __SYBSILONII_SYSTEM_REFERENCE_COUNT_H__ __FILE__

#include <types.h>
#include <atomic.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct reference_counter {
	atomic_counter_t counter;
} reference_counter_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void reference_counter_init (reference_counter_t* refcount_variable);
static inline void reference_counter_reset (reference_counter_t* refcount_variable);

static inline const reference_counter_t* reference_counter_set (reference_counter_t* refcount_variable, unsigned long value);
static inline const atomic_counter_t* reference_counter_get (const reference_counter_t* refcount_variable);
static inline unsigned long reference_counter_value (const reference_counter_t* refcount_variable);

static inline unsigned long reference_counter_increment (reference_counter_t* refcount_variable);
static inline unsigned long reference_counter_decrement (reference_counter_t* refcount_variable);

static inline bool reference_counter_compare_exchange
	(reference_counter_t* refcount_variable, unsigned long expected, unsigned long desired);

static inline bool reference_counter_is_zero (reference_counter_t* refcount_variable);

#define reference_counter_read(refcount_variable)	reference_counter_value(refcount_variable)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : reference_counter_init
 * Description   : Initialize a reference counter @refcount_variable.
 *******************************************************************************************************/

static inline void
reference_counter_init (reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	atomic_counter_init(&refcount_variable->counter, 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : reference_counter_reset
 * Description   : Reset a given reference counter @refcount_variable to zero (0).
 *******************************************************************************************************/

static inline void
reference_counter_reset (reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	atomic_counter_init(&refcount_variable->counter, 0);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : reference_counter_set
 * Description   : Set a given reference counter @refcount_variable to a specific @value.
 *******************************************************************************************************/

static inline const reference_counter_t*
reference_counter_set (reference_counter_t *const restrict refcount_variable, unsigned long value)
{
	assert ( refcount_variable != NULL );
	atomic_counter_write(&refcount_variable->counter, value);
	return refcount_variable;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : reference_counter_get / reference_counter_value
 * Description   : Return the current value of the reference counter @refcount_variable.
 *******************************************************************************************************/

static inline const atomic_counter_t*
reference_counter_get (const reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	return &refcount_variable->counter;
}

static inline unsigned long
reference_counter_value (const reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	return atomic_counter_read(&refcount_variable->counter);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : reference_counter_increment
 * Description   : Increment (add one (1)) atomically to the reference counter @refcount_variable and
 *                 return the value just before the addition.
 * ------------------------------------------------------------------------------------------------------
 * Notes         : Performed atomically using the target's ISA.
 ********************************************************************************************************/

static inline unsigned long
reference_counter_increment (reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	const unsigned long prev_value = atomic_counter_increment(&refcount_variable->counter);
	assert ( prev_value < ~0ul );
	return prev_value;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : reference_counter_decrement
 * Description   : Decrement (subtract one (1)) atomically from the reference counter @refcount_variable
 *                 and return the value just before the subtraction.
 * ------------------------------------------------------------------------------------------------------
 * Notes         : Performed atomically using the target's ISA.
 ********************************************************************************************************/

static inline unsigned long
reference_counter_decrement (reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	const unsigned long prev_value = atomic_counter_decrement(&refcount_variable->counter);
	assert ( prev_value > 0 );
	return prev_value;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : reference_counter_compare_exchange
 * Description   : Perform atomic CAS (Compare-And-Exchange) operation on the given reference counter.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @refcount_variable - The reference counter to perform the CAS on.
 *                 @expected          - The expected value of @refcount_variable to compare against.
 *                 @desired           - The value to assign to @refcount_variable in case its value is
 *                                      indeed @expected at the time of operation.
 * ------------------------------------------------------------------------------------------------------
 * Return        : True in case the value of the reference counter @refcount_variable was @expected and
 *                 was thus changed to @desired, false otherwise.
 * ------------------------------------------------------------------------------------------------------
 * Notes         : Performed either CAS or LL/SC depending on the target's ISA.
 ********************************************************************************************************/

static inline bool
reference_counter_compare_exchange (reference_counter_t* refcount_variable, unsigned long expected, unsigned long desired)
{
	return atomic_counter_compare_exchange(&refcount_variable->counter, &expected, &desired);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : reference_counter_is_zero
 * Description   : Test whether the current value of the reference counter @refcount_variable iz zero.
 * Return        : True in case @refcount_variable is zero (== 0), false otherwise (> 0).
 * ------------------------------------------------------------------------------------------------------
 * Notes         : Performed atomically using the target's ISA.
 *******************************************************************************************************/

static inline bool
reference_counter_is_zero (reference_counter_t *const restrict refcount_variable)
{
	assert ( refcount_variable != NULL );
	return atomic_counter_read(&refcount_variable->counter) == 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_REFERENCE_COUNT_H__ */
