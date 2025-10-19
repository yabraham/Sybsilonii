
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/interrupt.h                                                              **
 **  Description: Kernel interrupt management (e.g. create, cancel, amend)                        **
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

#if !defined ( __SYBSILONII_KERNEL_INTERRUPT_H__ )
#define __SYBSILONII_KERNEL_INTERRUPT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <system.h>
#include <time.h>
#include <interrupt/interrupt-domain.h>
#include <machine/interrupt_handling.h>
#include <interrupt.h>
#include <kernel/cpu.h>
#include <kernel/stack.h>
#include <kernel/objects.h>
#include <architecture/system/objects.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <boot/kernel_bootstrap_parameters.h>

/* --------------------------------------------------------------------------------------------------- */

extern interrupt_domain_t *const __sys_interrupt_domain;
extern interrupt_controllers_domain_t *const __sys_interrupt_controllers_domain;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_interrupt_subsystem_initialize
 * Description   : Initialize the interrupt subsystem.
 *******************************************************************************************************/

extern status_t __sys_interrupt_subsystem_initialize (const system_configuration_t* sysconfig);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __intr_register_interrupt
 * Description   : Register a interrupt and associate a handler (ISR).
 * ------------------------------------------------------------------------------------------------------ ░░░▒▒▓█
 * Parameters    : @irq           - The (logical) interrupt number to register.
 *                 @type          - The type of IRQ (level/edge, active-high/active-low)
 *                 @priority      - The interrupt priority (low, high, std, etc.)
 *                 @affinity_mask - Mask of CPUs which the interrupt events should be processed on.
 *                 @fn_handler    - The handler for that interrupt (a.k.a ISR) invoked when the
 *                                  external hardware IRQ is asserted and the interrupt triggers.
 *                 @fn_argument   - (OPTIONAL: can be NULL) The argument to pass to @fastpath_fn_handler when
 *                                  it is called.
 *                 @srcname       - (OPTIONAL: can be NULL) - Short textual description of the source for
 *                                  the interrupt, e.g. device name.
 *                 @device        - (OPTIONAL: can be NULL) - The device which is the source of the interrupt.
 * Return        : Status.
 ***************************************************************************************************************/

extern status_t __intr_register_interrupt (hwirq_num_t irq, irq_type_t type, interrupt_priority_t priority, const cpumask_t* affinity_mask OPTIONAL,
														 interrupt_handler_t fn_handler, void* fn_argument OPTIONAL, interrupt_slowpath_service_t* slowpath_handler,
														 const char* srcname OPTIONAL, const void* device OPTIONAL, interrupt_t **OUT OPTIONAL out_interrupt);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __intr_register_interrupt_simple
 * Description   : Simple version of ‘__intr_register_interrupt’.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @irq      - The (logical) interrupt number to register.
 *                 @type     - The type of IRQ (level/edge, active-high/active-low)
 *                 @srcname  - (OPTIONAL: can be NULL) - Short textual description of the source for
 *                             the interrupt, e.g. device name.
 *                 @handler  - The handler for that interrupt (a.k.a ISR) invoked when the
 *                             external hardware IRQ is asserted and the interrupt triggers.
 *                 @argument - The argument to pass to @fastpath_fn_handler when it is called.
 * Return        : Status.
 *******************************************************************************************************/

static inline status_t __intr_register_interrupt_simple (hwirq_num_t irq, irq_type_t type, const char* srcname OPTIONAL,
																			interrupt_handler_t handler, void* argument);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __intr_unregister_interrupt
 * Description   : Unregister an interrupt, deassociate it from a handler (ISR) and release memory.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @irq      - The logical interrupt number to unregister.
 *                 @handler  - The handler for that interrupt (a.k.a ISR) invoked when the
 *                             external hardware IRQ is asserted and the interrupt triggers.
 *                 @argument - A argument to be passed to @handler when it is called.
 * Return        : Status.
 *******************************************************************************************************/

extern status_t __intr_unregister_interrupt (irqnum_t irq);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ General interrupt handlers ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern __interrupt_return_t __sys_general_interrupt_handler (hwirq_num_t hwirq, const interrupt_context_t* ctx);
extern void __sys_general_interrupt_exit (void);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_interrupt_error_handler
 * Description   : The kernel interrupt error handler (common to all architectures if not overriden by
 *                 architecture- or platform-specific handler).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt - The interrupt descriptor.
 *               : @ctx       - The interrupt execution environment context.
 * Return        : Interrupt status code.
 *******************************************************************************************************/

extern __interrupt_return_t __sys_interrupt_error_handler (interrupt_t* interrupt, const interrupt_context_t* ctx);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_spurious_interrupt_handler
 * Description   : The kernel spurious interrupt handler (common to all architectures if not overriden
 *                 by architecture- or platform-specific handler).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt - The interrupt descriptor.
 *               : @ctx       - The interrupt execution environment context.
 * Return        : Interrupt status code.
 *******************************************************************************************************/

extern __interrupt_return_t __sys_spurious_interrupt_handler (interrupt_t* interrupt, const interrupt_context_t* ctx);
extern __interrupt_return_t __sys_Generic_spurious_interrupt_handler (hwirq_num_t hwirq, const interrupt_context_t* ctx);

extern __interrupt_return_t __sys_inactive_interrupt_handler (hwirq_num_t hwirq, const interrupt_context_t* ctx);
extern __interrupt_return_t __sys_level_sensitive_interrupt_handler (interrupt_t* interrupt, const interrupt_context_t* ctx);
extern __interrupt_return_t __sys_edge_triggered_interrupt_handler (interrupt_t* interrupt, const interrupt_context_t* ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
__intr_register_interrupt_simple (hwirq_num_t irq, irq_type_t type, const char* srcname OPTIONAL,
											 interrupt_handler_t handler, void* argument)
{
	return __intr_register_interrupt(irq, type, Interrupt_Priority_Standard, __sys_online_processors_mask,
												handler, argument, /*slowpath*/ NULL, srcname, /*device*/NULL, /*out_interrupt*/NULL);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_INTERRUPT_H__ */
