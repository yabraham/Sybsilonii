
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/timer.c                                                                  **
 **  Description: Kernel timer management.                                                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <timer.h>
#include <time.h>
#include <thread.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <kernel/timer.h>
#include <kernel/objects.h>
#include <kernel/kernel_address_space.h>
#include <time/timer_handling.h>
#include <syslogger.h>
#include <debugging.h>
#include <utilities/function_macros.h>
#include <boot/boot_print.h>

/* -------------------------------------------------------------------------------------------------- */

#define BOOT_PRINTF_PREFIX_timer						"Timer"
#define BOOT_PRINTF_PREFIX_CONTINUATION_timer	"     "

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/**
  * _______________________________________________________________________________________________
  * Kernel system timers queues.
 **/

static timer_queue_t __sys_bootcpu_Timer_queues__;
__sys_percpu_timer_queues_t __cacheline_aligned __sys_percpu_Timer_queues = { __static_percpu_initializer(__sys_boot_cpu_index) = &__sys_bootcpu_Timer_queues__, };

/* Deferrable timers queue */
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
static timer_queue_t __sys_bootcpu_deferrable_Timer_queues__;
__sys_percpu_timer_queues_t __cacheline_aligned __sys_percpu_deferrable_Timer_queues = { __static_percpu_initializer(__sys_boot_cpu_index) = &__sys_bootcpu_deferrable_Timer_queues__, };
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */

/**
  * _______________________________________________________________________________________________
  * Kernel system timers processors.
 **/

static kernel_thread_t __kthread_bootcpu_Timer_processor__;
__sys_percpu_timer_thread_t __cacheline_aligned __kthread_percpu_Timer_processors = { __static_percpu_initializer(__sys_boot_cpu_index) = &__kthread_bootcpu_Timer_processor__, };

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t timerqueue_periodic_timer_handler (cpu_t* cpu, timer_t* timer);
static inline status_t thread_scheduler_periodic_timer_handler (cpu_t* cpu, timer_t* timer);

static status_t initialize_kernel_timer_threads (const system_configuration_t *const sysconfig);
static status_t initialize_kernel_timer_queues (const system_configuration_t *const sysconfig);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_Timer_handler
 * Description   : The kernel timer handler (common to all architectures.)
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ctx   - The timer interrupt context.
 *               : @timer - The timer that ticked.
 * Return        : Interrupt status code.
 *******************************************************************************************************/

extern interrupt_return_status_t
__sys_Timer_handler (interrupt_t *const interrupt, const interrupt_context_t *const ctx, timer_t *const timer)
{
	debug_printf_function_trace("interrupt=%p,ctx=%p,timer=%p", interrupt, ctx, timer);

	function_precondition ( interrupt != NULL );
	function_precondition ( ctx != NULL );
	function_precondition ( timer != NULL );

	cpu_t *const cpu = upcast(cpu_t,__class_CPU,__sys_current_cpu);
	assert ( cpu != NULL );

	atomic_write(&cpu->interrupt_in_progress, true);

	assert ( timer->tmr_tick_interval > 0 );	/* time should always progress! */

	mm_percpu(timer->tmr_tick_count)++;
	cpu->nr_clk_ticks += timer->tmr_tick_interval;

	ON_DEBUG ( syslog_printf_debug(__SYSINTR_HANDLER_PREFIX " Timer interrupt ‘%s’ irq:%lu (hwirq:%lu) was triggered on CPU #%u (%s) by the timer device ‘%s’. " __CONSOLE_ENDL,
											 object_name(interrupt), interrupt_number_of(interrupt), interrupt_hardware_number_of(interrupt),
											 cpu_index(cpu), cpu_name(cpu), timer_name(timer)) );

	thread_t *const current_thread = __sys_current_thread;

	if ( likely ( current_thread != NULL ) )
		__sched_ctx_current_time_quantom(current_thread->scheduling_context) += timer->tmr_tick_interval;

	ON_DEBUG_VERBOSE ( syslog_printf_debug("Timer(CPU#%u:%s) Calling the timer events queue processor... " __CONSOLE_ENDL,
														cpu_index(cpu), timer_name(timer)) );

	/* Process the system timer queues and execute timeout handlers. */
	[[maybe_unused]] status_t status = timerqueue_periodic_timer_handler(cpu, timer);

	ON_DEBUG (
		if ( unlikely ( status != SUCCESS ) )
			syslog_printf_debug("WARNING: The periodic timer queue handler returned status ‘%s’ on CPU #%u (%s) by the timer device ‘%s’. " __CONSOLE_ENDL,
										  _status_description(status), cpu_index(cpu), cpu_name(cpu), timer_name(timer)) );

	ON_DEBUG_VERBOSE ( syslog_printf_debug("Timer(CPU#%u:%s) Calling the attached thread scheduler... " __CONSOLE_ENDL,
														cpu_index(cpu), timer_name(timer)) );

	/* Call the thread scheduler to perform its timely duties. */
	status = thread_scheduler_periodic_timer_handler(cpu, timer);

	ON_DEBUG (
		if ( unlikely ( status != SUCCESS ) )
			syslog_printf_debug("WARNING: The thread scheduling periodic timer handler returned status ‘%s’ on CPU #%u (%s) by the timer device ‘%s’. " __CONSOLE_ENDL,
										  _status_description(status), cpu_index(cpu), cpu_name(cpu), timer_name(timer)) );

	return __intret_Interrupt_HANDLED_Successfully;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __kthread_Timer_queue_processor
 * -----------------------------------------------------------------------------------------------------
 * Description   : Process a timers queue in the context of a kernel thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ctx - Specific context parameter passed to the thread.
 * Return        : SUCCESS if successful, otherwise __sys_Status_ERROR_xxxxx.
 *******************************************************************************************************/

extern status_t
__kthread_Timer_queue_processor (void* ctx)
{
//	timer_t *const timer_device = upcast(timer_t,__class_Timer,ctx);

//	function_precondition ( timer_device != NULL );

	for (;;) {

		timer_expiration_t timer;

		while ( timer_queue_dequeue_expired_timer(__sys_current_cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q], &timer) != NULL ) {
			/* Schedule a call to the timer callback (@timer->function) of @timer. */
			timer.tmoutx_function(&timer.tmoutx_expiration, timer.tmoutx_argument);
		} /* while */

		__sys_yield();
	}

	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __sys_timers_initialize
 * Description   : Start the time management subsystem and initialize timers and timer queues.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : SUCCESS - The time management subsystem was initialized successfully.
 *                 Status_ERROR_xxx - Some error occured during time management initialization and the
 *                                    specific error is described by the respective error status object.
 **********************************************************************************************************/

extern status_t
__sys_timers_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_boot_cpu != NULL );

	/* Disable interrupts to inhibit occurences of timer interrupt while
	 * the subsystem handling these timer interrupts are initialized. */
	unsigned long saved_int_state = 0;
	__cpu_disable_interrupts_save_state(&saved_int_state);

	status_t status = __sys_Status_ERROR_General_Fault;

	boot_printf_normal(BOOT_PRF_PREFIX(time) __CONSOLE_ANSI_SEQ_RESET "Initializing the system time framework and timer queues... ");

	do {

		BREAK_ON_FUNCTION_ERROR ( initialize_kernel_timer_threads(sysconfig), status, );
		BREAK_ON_FUNCTION_ERROR ( initialize_kernel_timer_queues(sysconfig), status, );

		status = SUCCESS;

	} while (0);

	__cpu_restore_interrupts_saved_state(&saved_int_state);

	if ( likely ( status == SUCCESS ) ) {
		if ( __sys_loglevel < BOOTLOG_LEVEL_VERBOSE )
			boot_puts_normal("OK " __CONSOLE_ENDL);
		else
			boot_printf_normal("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE __CONSOLE_ANSI_SEQ_BOLD "# of Queues: " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
				"Regular: "
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */
									 __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%'lu/%'lu | "
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
				"Deferrable: "
									 __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%'lu/%'lu | "
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */
									__CONSOLE_ANSI_SEQ_BOLD "# of Processor Threads: "
									 __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%'lu/%'lu" __CONSOLE_ANSI_SEQ_RESET ")" __CONSOLE_ENDL,
									 __sys_NR_CPUs, __static_percpu_variable_capacity(__sys_percpu_Timer_queues),
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
									 __sys_NR_CPUs, __static_percpu_variable_capacity(__sys_percpu_deferrable_Timer_queues),
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */
									 __sys_NR_CPUs, __static_percpu_variable_capacity(__kthread_percpu_Timer_processors));
	} else {
		boot_printf_normal("FAILED! :" __CONSOLE_ANSI_SEQ_BOOT_ERROR " %s [%s] " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
								 _error_description(status), _error_code_name(status));
		return status;
	}

	[[maybe_unused]] cpuidx_t cpu_idx;

	function_postcondition_loop (
		for_each_cpu_index_in_mask(cpu_idx, *__sys_processors_mask),
			__mm_percpu(__sys_percpu_Timer_queues, cpu_idx) != NULL );

	function_postcondition_loop (
		for_each_cpu_index_in_mask(cpu_idx, *__sys_processors_mask),
			__mm_percpu(__kthread_percpu_Timer_processors, cpu_idx) != NULL );

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : timerqueue_periodic_timer_handler
 * Description   : This is the common entry point for processing the system timers.
 *****************************************************************************************************************/

static inline status_t
timerqueue_periodic_timer_handler (cpu_t *const cpu, timer_t *const timer)
{
	debug_printf_function_trace("cpu=%p,timer=%p", cpu, timer);

	function_precondition ( cpu != NULL );
	function_precondition ( cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q] != NULL );

	const time_t now = __TIME_INIT(READ_FORCED(cpu->nr_clk_ticks));
	const timeout_t timeout = __TIMEOUT_INIT(__time_value(now));

	/* Process the system timer queues and execute the handlers of expired timers. */
	return timer_queue_process_timers(cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q], timeout, timeout, now);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : thread_scheduler_periodic_timer_handler
 * Description   : This is the common entry point for the system periodic timer to call the thread scheduler.
 *****************************************************************************************************************/

static inline status_t
thread_scheduler_periodic_timer_handler (cpu_t *const cpu, timer_t *const timer)
{
	debug_printf_function_trace("cpu=%p,timer=%p", cpu, timer);

	function_precondition ( __object_is_cpu(cpu) );
	function_precondition ( __object_is_timer(timer) );

	cache_prefetch_cacheline_read(cpu->schedulers);

	status_t status = __subsys_Scheduler_Status_NoRunnableThreads;
	thread_scheduler_t* scheduler = NULL;

	/* Scan each schduler class attached to the CPU by order of priority for pending threads in their runqueues.
	 * The first scheduler class that has a pending thread (or more) waiting to run gets the CPU.
	 * In other words no attempt is made to check with other lower priority scheduler classes and the scan is stopped immediately.
	 */
	for_each_thread_scheduler_class (cpu, scheduler) {

		function_precondition ( __object_is_thread_scheduler(scheduler) );
		function_precondition ( scheduler->timer_periodic_handler != NULL );

		ON_DEBUG ( syslog_printf_debug("The timer handler of thread scheduler ‘%s’ type %s was called on CPU #%u (%s) by the timer device ‘%s’. " __CONSOLE_ENDL,
												 scheduler_name(scheduler), thread_scheduler_typename(scheduler), cpu_index(cpu), cpu_name(cpu), timer_name(timer)) );

		/* Run the system scheduler timer handler and select a thread to run or continue
		 * the execution of the current thread. */
		status = thread_scheduler_run_timer_handler(scheduler, timer);

		/* If the current scheduler has a thread ready to run (by returning a SUCCESS status) in its runqueue
		 * then that thread gets the CPU.  Other lower priority level scheduler classes, if available, always
		 * wait for the higher priority scheduler classes to exhaust their runqueues. */
		if ( status == SUCCESS ) {
			ON_DEBUG ( syslog_printf_debug("Thread scheduler ‘%s’ type %s on CPU #%u (%s) has a thread ready to run in its runqueues. " __CONSOLE_ENDL,
													 scheduler_name(scheduler), thread_scheduler_typename(scheduler), cpu_index(cpu), cpu_name(cpu)) );
			break;
		}
	}

	return status;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : initialize_kernel_timer_queues
 * Description   : Create and initialize the kernel timer queues.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : SUCCESS - A page was successfully added to the freelist @bucket.
 *                 Status_ERROR_xxx - Could not add the page to the freelist @bucket because of an error
 *                 described by the respective error status object.
 **********************************************************************************************************/

static status_t
initialize_kernel_timer_queues (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_boot_cpu != NULL );

	boot_printf_info(BOOT_PRF_PREFIX(time) __CONSOLE_ANSI_SEQ_RESET " : Initializing the system timer queues... ");

	cpu_t* cpu;
	cpuidx_t cpu_idx;
	status_t status = __sys_Status_ERROR_General_Fault;

	for_each_cpu_in_mask (cpu, cpu_idx, *__sys_processors_mask) {

		const __timer_queue_configuration_t tmq_config = {
			.tmqcfg_expiration_action = {
				.tqxa_processor_thread = __mm_percpu(__kthread_percpu_Timer_processors, cpu_idx),
			}
		};

		assert ( __object_is_thread(tmq_config.tmqcfg_expiration_action.tqxa_processor_thread) );

#define TIMER_Q_NAME "system_timers_queues"

		if ( __mm_percpu(__sys_percpu_Timer_queues, cpu_idx) != NULL ) {
			BREAK_ON_INIT_FAILURE ( timer_queue_initialize(__mm_percpu(__sys_percpu_Timer_queues, cpu_idx), TIMER_Q_NAME, &tmq_config,
																		  &status, /*parent object*/ __mm_percpu(__sys_cpus, cpu_idx), /*cookie*/ NULL), status, );
		} else {
			BREAK_ON_ALLOCATION_FAILURE ( __mm_percpu(__sys_percpu_Timer_queues, cpu_idx) =
				timer_queue_allocate(TIMER_Q_NAME, &tmq_config, /*allocator*/ __sys_kmem, &status, /*parent object*/ __mm_percpu(__sys_cpus, cpu_idx),
											/*cookie*/ NULL), status, );
		}

#undef TIMER_Q_NAME

		assert ( cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q] == NULL );
		cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q] = __mm_percpu(__sys_percpu_Timer_queues, cpu_idx);

#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS

#define TIMER_Q_NAME "deferrable_timers_queues"

		if ( __mm_percpu(__sys_percpu_deferrable_Timer_queues, cpu_idx) != NULL ) {
			BREAK_ON_INIT_FAILURE ( timer_queue_initialize(__mm_percpu(__sys_percpu_deferrable_Timer_queues, cpu_idx), TIMER_Q_NAME, &tmq_config,
																		  &status, /*parent object*/ __mm_percpu(__sys_cpus, cpu_idx), /*cookie*/ NULL), status, );
		} else {
			BREAK_ON_ALLOCATION_FAILURE ( __mm_percpu(__sys_percpu_deferrable_Timer_queues, cpu_idx) =
				timer_queue_allocate(TIMER_Q_NAME, &tmq_config, /*allocator*/ __sys_kmem, &status, /*parent object*/ __mm_percpu(__sys_cpus, cpu_idx),
											/*cookie*/ NULL), status, );
		}

#undef TIMER_Q_NAME

		assert ( cpu->timers_queues[__CPU_TMQ_DEFERRABLE_TIMERS_Q] == NULL );
		cpu->timers_queues[__CPU_TMQ_DEFERRABLE_TIMERS_Q] = __mm_percpu(__sys_percpu_Timer_queues, cpu_idx);

#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */

	} /* for_each_cpu_index_in_mask */

	if ( likely ( status == SUCCESS ) )
		boot_puts_info("OK " __CONSOLE_ENDL);
	else
		boot_printf_info("FAILED! :" __CONSOLE_ANSI_SEQ_BOOT_ERROR " %s [%s] " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
							  _error_description(status), _error_code_name(status));

	return status;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_kernel_timer_threads
 * Description   : Initialize the timer queues processing threads.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system configuration tables.
 * Return        : Status (SUCCESS if completed successfully, otherwise __sys_Status_ERROR_xxx)
 *******************************************************************************************************/

static status_t
initialize_kernel_timer_threads (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	status_t status = __sys_Status_ERROR_General_Fault;

	boot_printf_info(BOOT_PRF_PREFIX(time) __CONSOLE_ANSI_SEQ_RESET " : Initializing the timer processing kernel threads... ");

	cpu_t* cpu;
	cpuidx_t cpu_idx;

	for_each_cpu_in_mask (cpu, cpu_idx, *__sys_processors_mask) {

		assert ( __object_is_cpu(cpu) );

#define thread_name_len			sizeof("timer_queues_processor/cpuXXXXXXXX")
#define thread_name_template	"timer_queues_processor/cpu%u"

		char* timerqproc_thread_name = kmemallocate(thread_name_len);

		if ( likely ( timerqproc_thread_name != NULL ) )
			snprintf(timerqproc_thread_name, thread_name_len, thread_name_template, cpu_idx);

#undef thread_name_len
#undef thread_name_template

		extern physical_memory_zone_t *const __sys_mm_physmemzone_normal;

		const unsigned int nr_stack_pages = divide_round_up(sizeof(__arch_kernel_stack_t), __sys_PAGE_SIZE);
		const size_t stack_size = nr_stack_pages * __sys_PAGE_SIZE;

		unsigned char* stack_top = physpage_zallocate(__sys_mm_physmemzone_normal, nr_stack_pages);

		if ( unlikely ( stack_top == NULL ) ) {
			status = __sys_Status_ERROR_Out_Of_Memory;
			break;
		}

		assert ( !__ulong_check_for_addition_overflow((long)stack_top, stack_size) );
//		assert ( !__ulong_check_for_addition_underflow((long)stack_top, stack_size) );

		const machine_stack_descriptor_t stack_desc = {
			.stack_pointer = stack_top,
			.stack_size = stack_size,
		};

		kernel_thread_t* kern_thread = NULL;

		if ( __mm_percpu(__kthread_percpu_Timer_processors, cpu_idx) != NULL ) {
			kern_thread = kernel_thread_initialize
				(__mm_percpu(__kthread_percpu_Timer_processors, cpu_idx),
				 /*thread name*/ likely ( timerqproc_thread_name != NULL ) ? timerqproc_thread_name : "timer_queues_processor",
				 /*address space */ downcast(kernel_address_space_t,__class_KernelAddressSpace,__sys_kernel_addrspace),
				 /*parent object*/ cpu, /*cookie*/ NULL, /*entry point*/ __kthread_Timer_queue_processor, /*context*/ __mm_percpu(__sys_cpus, cpu_idx),
				 stack_desc, Thread_Priority_Highest);
		} else {
			kern_thread = __mm_percpu(__kthread_percpu_Timer_processors, cpu_idx) =
				kernel_thread_allocate
					(/*thread name*/ likely ( timerqproc_thread_name != NULL ) ? timerqproc_thread_name : "timer_queues_processor",
					 /*allocator*/ __sys_kmem, downcast(kernel_address_space_t,__class_KernelAddressSpace,__sys_kernel_addrspace),
					 /*parent object*/ cpu, /*cookie*/ NULL, /*entry point*/ __kthread_Timer_queue_processor, /*context*/ __mm_percpu(__sys_cpus, cpu_idx),
					 stack_desc, Thread_Priority_Highest);
		}

		status = _status_of_Error(kern_thread);

		if ( unlikely ( _isError(kern_thread) && !_status_is_warning(status) ) ) {
			if ( likely ( timerqproc_thread_name != NULL ) )
				kmemfree(timerqproc_thread_name);
			break;
		}

	} /* for_each_cpu_index_in_mask */

	if ( likely ( status == SUCCESS ) )
		boot_puts_info("OK " __CONSOLE_ENDL);
	else
		boot_printf_info("FAILED! :" __CONSOLE_ANSI_SEQ_BOOT_ERROR " %s [%s] " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
							  _error_description(status), _error_code_name(status));

	return status;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
