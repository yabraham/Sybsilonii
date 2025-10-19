
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    time/timer_handling.h                                                           **
 **  Description: Time management handlers.                                                       **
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

#if !defined ( __SYBSILONII_KERNEL_TIMER_HANDLING_H__ )
#define __SYBSILONII_KERNEL_TIMER_HANDLING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <time.h>
#include <boot/kernel_bootstrap_parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_add_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a timer expiration to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @out_handle   - The handle to the new timer.
 *               : @timeout_spec - The timeout of @timer, i.e. when the timer should expire.
 *               : @attributes   - Attributes of the new @timer.
 *               : @function     - The function to call when @timer is expired.
 *               : @cookie       - A pointer argument to pass to @function when it is called.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

extern status_t __timer_add_timer (timer_handle_t* out_handle, const timeout_specifier_t *const timeout_spec, timer_expiration_attributes_t attributes,
											  const timer_expiration_callback_t function, void* cookie OPTIONAL);

/*
 * Helper functions for easier creation of oneshot and periodic (aka interval) timers. */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_add_oneshot_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a oneshot timer expiration to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @out_handle   - The handle to the new timer.
 *               : @timeout_spec - The timeout of @timer, i.e. when the timer should expire.
 *               : @function     - The function to call when @timer is expired.
 *               : @cookie       - A pointer argument to pass to @function when it is called.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

extern status_t __timer_add_oneshot_timer (timer_handle_t* out_handle, const timeout_specifier_t *const timeout_spec,
														 const timer_expiration_callback_t function, void* cookie OPTIONAL);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __timer_add_periodic_timer
 * -----------------------------------------------------------------------------------------------------------------
 * Description   : Add a periodic (aka interval) timer to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------------------
 * Parameters    : @out_handle    - The handle to the new timer.
 *               : @start_spec    - (OPTIONAL) The start of when @timer should expire.
 *                                  if NULL then now, i.e. the expiration will be @interval_usec from when the
 *                                  call is made.
 *               : @interval_usec - The interval of @timer, i.e. when the timer should expire after @start_spec.
 *               : @function      - The function to call when @timer is expired.
 *               : @cookie        - A pointer argument to pass to @function when it is called.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************************/

extern status_t __timer_add_periodic_timer (timer_handle_t* out_handle, const timeout_specifier_t *const start OPTIONAL, unsigned long long interval_usec,
														  const timer_expiration_callback_t function, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_cancel_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove a timer from the kernel timer queues, effectively cancelling the timer, _BUT_
 *                 only if the given timer has not yet been expired.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer - The handle to the timer to cancel.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The given timer will be canceled _only_ if it has not been expired yet.
 *******************************************************************************************************/

extern status_t __timer_cancel_timer (timer_handle_t timer);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_modify_timer_timeout
 * Description   : Modify the timeout of a given @timer that is in the timer @queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer       - The handle to the timer to modify.
 *               : @new_timeout - The new timeout to assign to @timer.
 * -----------------------------------------------------------------------------------------------------
 * Return        : Status (SUCCESS for successful amendment, otherwise __sys_Status_ERROR_xxxx).
 *******************************************************************************************************/

extern status_t __timer_modify_timer_timeout (timer_handle_t timer, timeout_t new_timeout);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_handle_timout
 * Description   : Return the timeout associated with the the timer handle @timer_handle.
 * Return        : Timeout.
 *******************************************************************************************************/

extern timeout_t __timer_handle_timeout (const timer_handle_t timer);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __timer_handle_time_until_timout
 * Description   : Return the time until @timer is to expire.
 * Return        : Time.
 *******************************************************************************************************/

extern long long __timer_handle_time_until_timeout (const timer_handle_t timer);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_TIMER_HANDLING_H__ */
