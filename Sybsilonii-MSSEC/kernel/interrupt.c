
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    interrupts.c                                                                    **
 **  Description: This file defines interrupt control API, such registering and unregistering     **
 **               interrupt service routine (ISR) for an external hardware interrupt.             **
 ** _____________________________________________________________________________________________ **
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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <system.h>
#include <thread.h>
#include <kernel/interrupt.h>
#include <classes/interrupt.h>
#include <devices/interrupt_controller.h>
#include <classes/threads/interrupt_thread_class.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <boot/boot_print.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

#define IRQ_NAME_SIZE	32

#ifdef __arch_BASE_HWIRQ_VECTOR
#	define BASE_HWIRQ_VECTOR	__arch_BASE_HWIRQ_VECTOR
#else /* !__arch_BASE_HWIRQ_VECTOR */
#	define BASE_HWIRQ_VECTOR	0
#endif /* __arch_BASE_HWIRQ_VECTOR */

#ifdef __arch_BASE_IRQ_VECTOR
#	define BASE_IRQ_VECTOR	__arch_BASE_IRQ_VECTOR
#else /* !__arch_BASE_IRQ_VECTOR */
#	define BASE_IRQ_VECTOR	32
#endif /* __arch_BASE_IRQ_VECTOR */

#ifdef __arch_NR_HWIRQS
#	define NR_HWIRQS	__arch_NR_HWIRQS
#else /* !__arch_NR_HWIRQS */
#	define NR_HWIRQS	512
#endif /* __arch_NR_HWIRQS */

#ifdef __arch_NR_IRQS
#	define NR_IRQS	__arch_NR_IRQS
#else /* !__arch_NR_IRQS */
#	define NR_IRQS	512
#endif /* __arch_NR_IRQS */

#ifdef DEBUG
const char* irq_type_to_string_table[] = {
	[IRQ_Type_Polled]						= "Poll",
	[IRQ_Type_Level_Sensitive]			= "Level",
	[IRQ_Type_LevelHigh_Sensitive]	= "Lvl/Hi",
	[IRQ_Type_LevelLow_Sensitive]		= "Lvl/Lo",
	[IRQ_Type_Edge_Triggered]			= "Edge",
	[IRQ_Type_EdgeRising_Triggered]	= "Edge/R",
	[IRQ_Type_EdgeFalling_Triggered]	= "Edge/F",
	[IRQ_Type_EdgeDual_Triggered]		= "Edge/FR",
};

#define __irq_type_to_string(_irq_type)	\
	( (_irq_type) < 0 || (_irq_type) >= array_capacity(irq_type_to_string_table) ) ? "unknown" : irq_type_to_string_table[_irq_type]

#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ General interrupt management implementation ░░░▒▒▓█  |                              //
 //  V                                                               V            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_interrupt_subsystem_initialize
 * Description   : Initialize the interrupt subsystem.
 *******************************************************************************************************/

extern status_t
__sys_interrupt_subsystem_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	boot_printf_normal(BOOT_PRF_PREFIX(sys) "Initializing the hardware interrupts management subsystem... ");

	interrupt_domain_t* intrdom = NULL;

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		_fnerr_QUIT_ON_ERROR ( (intrdom = interrupt_domain_initialize(__sys_interrupt_domain, "system-interrupt-domain", BASE_IRQ_VECTOR, NR_IRQS, __sys_machine, NULL)),
									  break, status, error_stage );

		_fnerr_QUIT_ON_ERROR ( interrupt_controllers_domain_initialize(__sys_interrupt_controllers_domain, "interrupt-controllers-domain", NR_HWIRQS, intrdom, NULL),
									  break, status, error_stage );

		status = SUCCESS;

	} while ( 0 );

	/* Rollback in case of an error.
	 */
	if ( unlikely ( status != SUCCESS ) ) {
		_fnerr_ROLLBACK_ON_ERROR_2 (error_stage,
			interrupt_controllers_domain_deinitialize(__sys_interrupt_controllers_domain),
			interrupt_domain_deinitialize(intrdom)
		)
		return status;
	}

	__intrdom_set_controller_domain(__sys_interrupt_domain, __sys_interrupt_controllers_domain);

	boot_printf_normal("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE "nr_hwirqs: %'lu" __CONSOLE_ANSI_SEQ_RESET ")." __CONSOLE_ENDL, NR_HWIRQS);

	return SUCCESS;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __intr_register_interrupt
 * Description   : Register a interrupt and associate a handler (ISR).
 * ------------------------------------------------------------------------------------------------------ ░░░▒▒▓█
 * Parameters    : @irq           - The (logical) interrupt number to register.
 *                 @type          - The type of IRQ (level/edge, active-high/active-low)
 *                 @priority      - The interrupt priority (low, high, std, etc.)
 *                 @affinity_mask - (OPTIONAL) Mask of CPUs which the interrupt events should be processed on.
 *                                  If NULL then all the online processors in the system.
 *                 @fn_handler    - The handler for that interrupt (a.k.a ISR) invoked when the
 *                                  external hardware IRQ is asserted and the interrupt triggers.
 *                 @fn_argument   - (OPTIONAL: can be NULL) The argument to pass to @fastpath_fn_handler when
 *                                  it is called.
 *                 @srcname       - (OPTIONAL: can be NULL) - Short textual description of the source for
 *                                  the interrupt, e.g. device name.
 *                 @device        - (OPTIONAL: can be NULL) - The device which is the source of the interrupt.
 * Return        : Status.
 ***************************************************************************************************************/

extern status_t
__intr_register_interrupt (hwirq_num_t irq, irq_type_t type, interrupt_priority_t priority, const cpumask_t* affinity_mask OPTIONAL,
									interrupt_handler_t fn_handler, void* fn_argument OPTIONAL, interrupt_slowpath_service_t *const slowpath_handler OPTIONAL,
									const char* srcname OPTIONAL, const void* device OPTIONAL, interrupt_t **OUT out_interrupt OPTIONAL)
{
	debug_printf_function_trace("irq=%u,type=0x%x,priority=%u,fn_handler=%p,fn_argument=%p,slowpath_handler=%p,srcname=%p,device=%p,out_interrupt=%p",
										 irq, type, priority, fn_handler, fn_argument, slowpath_handler, srcname, device, out_interrupt);

	function_precondition ( fn_handler != NULL );
	function_precondition ( type >= IRQ_Type_first_valid && type <= IRQ_Type_last_valid );
	function_precondition ( (device != NULL && __object_is_device(device)) || device == NULL );

	if ( affinity_mask == NULL )
		affinity_mask = __sys_online_processors_mask;

	char* irqname = kmemallocate(IRQ_NAME_SIZE);

	if ( unlikely ( irqname == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	if ( srcname != NULL && srcname[0] != '\0' )
		snprintf(irqname, IRQ_NAME_SIZE, "IRQ%u/%s", irq, srcname);
	else
		snprintf(irqname, IRQ_NAME_SIZE, "IRQ%u", irq);

	/* Allocate the interrupt in the system interrupts domain.
	 */
	interrupt_t *const interrupt = __intrdom_allocate_interrupt(__sys_interrupt_domain, irq, type, priority, affinity_mask,
																					fn_handler, fn_argument, slowpath_handler, irqname);

	if ( unlikely ( _isErrorOrNull(interrupt) ) ) {
		debug_printf_trace("ERROR: Could not allocate a new interrupt %u type %s (%d): %s.\n",
								 irq, __irq_type_to_string(type), type, _error_description(interrupt));
		kmemfree(irqname);
		return _status_of_Error(interrupt);
	}

	if ( out_interrupt != NULL )
		*out_interrupt = interrupt;

	syslog_printf_verbose(SYSLOG_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_C_BRWHITE "(IRQM)" __CONSOLE_ANSI_SEQ_RESET " Registered the "			\
		__CONSOLE_ANSI_SEQ_UNDERLINE "interrupt vector %u" __CONSOLE_ANSI_SEQ_RESET " and mapped it to " __CONSOLE_ANSI_SEQ_UNDERLINE			\
		"IRQ#%u (%s)%s%s"	__CONSOLE_ANSI_SEQ_RESET " type " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET 							\
		" in interrupt domain ‘" __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "’." __CONSOLE_ENDL,
								 interrupt_number_of(interrupt), interrupt_hardware_number_of(interrupt), interrupt_name(interrupt),
								 (interrupt_device_of(interrupt) != NULL) ? " of " : "",
								 (interrupt_device_of(interrupt) != NULL) ? device_name(interrupt_device_of(interrupt)) : "",
								 __irq_type_to_string(type), interrupt_domain_name(interrupt_domain_of(interrupt)));

	return SUCCESS;
}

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

extern status_t
__intr_unregister_interrupt (irqnum_t irq)
{
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ General interrupt handlers implementation ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_general_interrupt_handler
 * Description   : The general interrupt handler (ISR).
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @hwirq - The hardware interrupt vector number.
 *                 @ctx   - Machine-specific context block.
 * Return        : Status.
 *******************************************************************************************************/

extern __interrupt_return_t
__sys_general_interrupt_handler (hwirq_num_t hwirq, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("hwirq=%u,ctx=%p", hwirq, ctx);

	[[maybe_unused]] cpu_t *const cpu = __sys_current_cpu;
	function_precondition ( cpu != NULL );

	ON_DEBUG (syslog_printf_debug(__HWINTR_HANDLER_PREFIX " External hardware IRQ %d asserted on CPU #%u (%s)." __CONSOLE_ENDL,
											hwirq, cpu_index(cpu), cpu_name(cpu)));

	interrupt_controller_t *const intr_ctrl = __intrctrldom_return_controller(__sys_interrupt_controllers_domain, hwirq);

	if ( unlikely ( _isErrorOrNull(intr_ctrl) ) ) {
		debug_printf_trace("ERROR: No interrupt controller is associated with the hardware IRQ %u in the controllers domain ‘%s’.",
								 hwirq, interrupt_controllers_domain_name(__sys_interrupt_controllers_domain));
		return __intret_Interrupt_ERROR_Unallocated_Vector;
	}

	assert ( __object_is_interrupt_controller(intr_ctrl) );
	assert ( __object_is_scheduler_runqueue(cpu->interrupts_runqueue) );

	interrupt_t *const intr = __interrupt_controller_return_interrupt(intr_ctrl, hwirq);

	if ( unlikely ( _isErrorOrNull(intr) ) ) {
		debug_printf_trace("ERROR: No interrupt is associated with the hardware IRQ %u in the controllers domain ‘%s’.",
								 hwirq, interrupt_controllers_domain_name(__sys_interrupt_controllers_domain));
		return __intret_Interrupt_ERROR_Unallocated_Vector;
	}

	assert ( __object_is_interrupt_thread(intr->irq_handler_thread) );

	debug_printf_trace("%s: The interrupt ‘%s’ (%p) on interrupt controller ‘%s’ (%p) is associated with the hardware IRQ %u.",
							 interrupt_controllers_domain_name(__sys_interrupt_controllers_domain),
							 interrupt_name(intr), intr, interrupt_controller_name(intr_ctrl), intr_ctrl, hwirq);

	atomic_write(&cpu->interrupt_in_progress, true);

	/* Push the handler thread's for this interrupt into the interrupts runqueue. */
	scheduler_runqueue_enqueue_thread(cpu->interrupts_runqueue, intr->irq_handler_thread);

	return __intret_Interrupt_HANDLED_Successfully;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_general_interrupt_exit
 * Description   : The general interrupt exit logic.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @hwirq - The hardware interrupt vector number.
 * Return        : Status.
 *******************************************************************************************************/

extern _Noreturn void
__sys_general_interrupt_exit (void)
{
	debug_printf_function_trace0();

	thread_t *const thread = __sys_current_thread;

	function_precondition ( __object_is_interrupt_thread(thread) );
	function_precondition ( static_cast(thread_t*,thread) != __class_Thread );
	function_precondition ( static_cast(thread_t*,thread) != (thread_t *) __class_InterruptThread );

	cpu_t *const current_cpu = __sys_current_cpu;
	interrupt_thread_t *const intr_thread = downcast(interrupt_thread_t,__class_InterruptThread,thread);

	assert ( __object_is_scheduler_runqueue(current_cpu->interrupts_runqueue) );

	scheduler_runqueue_remove_thread(current_cpu->interrupts_runqueue, intr_thread);

	thread_t* switchto_thread = atomic_pointer_read(&current_cpu->switchto_thread);

	if ( switchto_thread == NULL )
		switchto_thread = (thread_t *) __sys_syskthread;

	debug_printf_trace("Switching to thread ‘%s’ (ctx=%p)... ",
							 thread_name(switchto_thread), switchto_thread->execution_context);

	__thread_execute(switchto_thread);	/* should not return */

	debug_printf_trace("ERROR: Could not switch to thread ‘%s’ (ctx=%p) ! Trying to switch to the system thread ‘%s’ (%p)... ",
							 thread_name(switchto_thread), switchto_thread->execution_context, thread_name(__sys_syskthread), __sys_syskthread);

	__thread_execute(__sys_syskthread);	/* should not return */

	for(;;) __cpu_halt();
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_interrupt_error_handler
 * Description   : Interrupt handler (ISR) for handling erroneous interrupt events.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @hwirq - The hardware interrupt vector number.
 *                 @ctx   - Machine-specific context block.
 * Return        : Status.
 *******************************************************************************************************/

extern __interrupt_return_t
__sys_interrupt_error_handler (interrupt_t* interrupt, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("interrupt=%p,ctx=%p", interrupt, ctx);

	[[maybe_unused]] cpu_t *const cpu = __sys_current_cpu;
	function_precondition ( cpu != NULL );

	ON_DEBUG (syslog_printf_debug(__HWINTR_HANDLER_PREFIX " WARNING: Erronous IRQ %d on CPU #%u (%s)." __CONSOLE_ENDL,
											interrupt_hardware_number_of(interrupt), cpu_index(cpu), cpu_name(cpu)) );

	return __intret_Interrupt_HANDLED_Successfully;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_spurious_interrupt_handler
 * Description   : Interrupt handler (ISR) for handling spurious IRQs.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @hwirq - The hardware interrupt vector number.
 *                 @ctx   - Machine-specific context block.
 * Return        : Status.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : A spurious interrupt is an unexpected or unintended interrupt that does not come
 *                 from a known source (device). Usually the IRQ line may trigger due to electrical
 *                 and physical phenomenoms like noise, glitches and hardware bugs.
 *******************************************************************************************************/

extern __interrupt_return_t
__sys_spurious_interrupt_handler (interrupt_t* interrupt, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("interrupt=%p,ctx=%p", interrupt, ctx);

	[[maybe_unused]] cpu_t *const cpu = __sys_current_cpu;
	function_precondition ( cpu != NULL );

	ON_DEBUG (syslog_printf_debug(__HWINTR_HANDLER_PREFIX " WARNING: Spurious IRQ %d on CPU #%u (%s)." __CONSOLE_ENDL,
											interrupt_hardware_number_of(interrupt), cpu_index(cpu), cpu_name(cpu)) );

	return __intret_Interrupt_HANDLED_Successfully;
}

extern __interrupt_return_t
__sys_Generic_spurious_interrupt_handler (const hwirq_num_t hwirq, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("hwirq=%u,ctx=%p", hwirq, ctx);

	[[maybe_unused]] cpu_t *const cpu = __sys_current_cpu;
	function_precondition ( cpu != NULL );

	ON_DEBUG (syslog_printf_debug(__HWINTR_HANDLER_PREFIX " WARNING: External hardware spurious IRQ %d on CPU #%u (%s)." __CONSOLE_ENDL,
											hwirq, cpu_index(cpu), cpu_name(cpu)) );

	return __intret_Interrupt_HANDLED_Successfully;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __sys_inactive_interrupt_handler
 * Description   : Interrupts which do not have a handler associated with them yet (e.g. because no driver
 *                 has register any of them yet) or otherwise unsupported interrupts.
 * Notes         : This is the default general ISR for unregistered interrupts / unclaimed IRQ vectors.
 ***********************************************************************************************************/

extern asmlinkage __interrupt_return_t
__sys_inactive_interrupt_handler (const hwirq_num_t hwirq, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("hwirq=%d,ctx=%p", hwirq, ctx);
	return __intret_Interrupt_HANDLED_Successfully;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __sys_level_sensitive_interrupt_handler
 * Description   : Interrupt handler (ISR) specifically for handling level-sensitive IRQs.
 * ------------------------------------------------------------------------------------------------------ ░░░▒▒▓█
 * Parameters    : @hwirq - The hardware interrupt vector number.
 *                 @ctx   - Machine-specific context block.
 * Return        : Status.
 ****************************************************************************************************************/

extern __interrupt_return_t
__sys_level_sensitive_interrupt_handler (interrupt_t *const interrupt, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("interrupt=%p,ctx=%p", interrupt, ctx);

	[[maybe_unused]] cpu_t *const cpu = __sys_current_cpu;
	function_precondition ( cpu != NULL );

	ON_DEBUG (syslog_printf_debug(__HWINTR_HANDLER_PREFIX " External IRQ level-sensitive hardware IRQ %d on CPU #%u (%s)." __CONSOLE_ENDL,
											interrupt->irq_hwirq, cpu_index(cpu), cpu_name(cpu)) );

	return __intret_Interrupt_HANDLED_Successfully;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __sys_edge_triggered_interrupt_handler
 * Description   : Interrupt handler (ISR) specifically for handling edge-triggered IRQs.
 * ------------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @hwirq - The hardware interrupt vector number.
 *                 @ctx   - Machine-specific context block.
 * Return        : Status.
 ***********************************************************************************************************/

extern __interrupt_return_t
__sys_edge_triggered_interrupt_handler (interrupt_t *const interrupt, const interrupt_context_t *const ctx)
{
	debug_printf_function_trace("interrupt=%p,ctx=%p", interrupt, ctx);

	[[maybe_unused]] cpu_t *const cpu = __sys_current_cpu;
	function_precondition ( cpu != NULL );

	ON_DEBUG (syslog_printf_debug(__HWINTR_HANDLER_PREFIX " External IRQ edge-triggered hardware IRQ %d on CPU #%u (%s)." __CONSOLE_ENDL,
											interrupt->irq_hwirq, cpu_index(cpu), cpu_name(cpu)) );

	return __intret_Interrupt_HANDLED_Successfully;
}

extern status_t
__sys_interrupt_handler_thread_entry (void* context)
{
	function_precondition ( context != NULL );
	function_precondition ( __object_is_interrupt(context) );

	interrupt_t *const interrupt = context;

	function_precondition ( interrupt->irq_handler_function != NULL );
	debug_printf_trace("interrupt_handler=%p(argument=%p)", interrupt->irq_handler_function, interrupt->irq_fn_argument);

	interrupt->irq_handler_function(interrupt, NULL, interrupt->irq_fn_argument);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
