
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/timer.h                                                                  **
 **  Description: Kernel timer management (e.g. create, cancel, amend)                            **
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

#if !defined ( __SYBSILONII_KERNEL_TIMER_H__ )
#define __SYBSILONII_KERNEL_TIMER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <system/configuration.h>
#include <architecture/check_arch.h>
#include <types.h>
#include <time.h>
#include <machine/interrupt_handling.h>
#include <classes/timer.h>
#include <hal/classes.h>
#include <kernel/cpu.h>
#include <kernel/stack.h>
#include <time/timer_handling.h>
#include <architecture/system/objects.h>
#include <boot/kernel_bootstrap_parameters.h>

/* --------------------------------------------------------------------------------------------------- */

__declare_static_percpu_type(timer_queue_t*) __sys_percpu_timer_queues_t;
extern __sys_percpu_timer_queues_t __sys_percpu_Timer_queues;

__declare_static_percpu_type(kernel_thread_t*) __sys_percpu_timer_thread_t;
extern __sys_percpu_timer_thread_t __kthread_percpu_Timer_processors;

extern status_t __sys_timers_initialize (const system_configuration_t *const sysconfig);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : add_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a timer expiration to the kernel timer queues.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timeout_spec - The cpu object to add to the CPUs system table.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

static inline status_t add_timer (timer_handle_t *const out_handle, const timeout_specifier_t *const timeout_spec,
											 const timer_expiration_attributes_t attributes, const timer_expiration_callback_t function, void* cookie OPTIONAL)
{
	return __timer_add_timer(out_handle, timeout_spec, attributes, function, cookie);
}

static inline status_t add_periodic_timer (timer_handle_t *const out_handle, const timeout_specifier_t *const start OPTIONAL, unsigned long long interval_usec,
														 const timer_expiration_callback_t function, void* cookie OPTIONAL)
{
	return __timer_add_periodic_timer(out_handle, start, interval_usec, function, cookie);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cancel_timer
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove a timer from the kernel timer queues, effectively cancelling the timer, _BUT_
 *                 only if the given timer has not yet been expired.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @timer - The timer handle of the timer to cancel.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The given timer will be canceled _only_ if it has not been expired yet.
 *******************************************************************************************************/

static inline status_t cancel_timer (const timer_handle_t timer)
{
	return __timer_cancel_timer(timer);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_Timer_handler
 * Description   : The kernel timer handler (common to all architectures.)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ctx   - The timer interrupt context.
 *               : @timer - The timer that ticked.
 * Return        : Interrupt status code.
 *******************************************************************************************************/

extern interrupt_return_status_t __sys_Timer_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, timer_t* timer);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __kthread_Timer_queue_processor
 * -----------------------------------------------------------------------------------------------------
 * Description   : Kernel thread that processes timers queue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ctx - Specific context parameter passed to the thread.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

extern status_t __kthread_Timer_queue_processor (void* ctx);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_TIMER_H__ */
