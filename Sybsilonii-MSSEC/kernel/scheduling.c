
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/scheduling.c                                                             **
 **  Description: Kernel thread scheduling interface.                                             **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <time.h>
#include <cpu.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <scheduling.h>
#include <schedulers/scheduling.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <kernel/scheduler.h>
#include <kernel/objects.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <machine/interrupt_handling.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/**
  * _______________________________________________________________________________________________
  * Kernel thread scheduler classess and runqueues.
 **/

#ifdef CONFIG_SYSTEM_MAXIMUM_NR_THREADS
#	define NR_THREADS	CONFIG_SYSTEM_MAXIMUM_NR_THREADS
#elif defined CONFIG_SYSTEM_NR_CPUS
#	define NR_THREADS (CONFIG_SYSTEM_NR_CPUS * 4096)
#else
#	define NR_THREADS 4096
#endif /* CONFIG_SYSTEM_MAXIMUM_NR_THREADS */

static const scheduler_priority_runqueue_config_t thr_runq_def_config = { .sprqc_max_threads_hint = NR_THREADS, .sprqc_nr_priorities = CONFIG_THREAD_SCHEDULER_NR_PRIORITIES, };
static const scheduler_priority_runqueue_config_t irq_runq_def_config = { .sprqc_nr_priorities = CONFIG_IRQ_SCHEDULER_NR_PRIORITIES, };

const scheduler_runqueue_descriptor_t __sys_scheduler_runqueue_classes [] = {
#ifdef CONFIG_SYSTEM_SCHEDULER_RUNQUEUE_PRIORITY
	[__sys_KERNEL_SCHED_THR_RUNQ_CLASS_PRIORITY]	= { .srd_class = &_SchedulerPrioritizedRunqueueClass_,	.srd_memory_allocator = &__sys_kmem_allocator,	.srd_config = &thr_runq_def_config, },
	[__sys_KERNEL_SCHED_IRQ_RUNQ_CLASS_PRIORITY]	= { .srd_class = &_SchedulerPrioritizedRunqueueClass_,	.srd_memory_allocator = &__sys_kmem_allocator,	.srd_config = &irq_runq_def_config, },
#endif /* CONFIG_SYSTEM_SCHEDULER_RUNQUEUE_PRIORITY */
};

const unsigned int __sys_scheduler_numof_nrunqueue_classes = array_capacity(__sys_scheduler_runqueue_classes);

static dwrr_thread_scheduler_config_t thr_sched_dwrr_def_config = {
	.dwrrcfg_runqueue_class = &_SchedulerPrioritizedRunqueueClass_,
	.dwrrcfg_runqueue_conf  = &thr_runq_def_config,
};

const thread_scheduler_class_descriptor_t __sys_thread_scheduler_classes [] = {
#ifdef CONFIG_SYSTEM_SCHEDULER_THREAD_DWRR
	[__sys_KERNEL_THREADSCHED_CLASS_DWRR]	= { 	.scd_class = &_DWRRThreadSchedulerClass_,	.scd_memory_allocator = &__sys_kmem_allocator,
																.scd_config = &thr_sched_dwrr_def_config, },
#endif /* CONFIG_SYSTEM_SCHEDULER_THREAD_DWRR */
#ifdef CONFIG_SYSTEM_SCHEDULER_THREAD_DWRR
	[__sys_KERNEL_THREADSCHED_CLASS_RR]		= { .scd_class = &_RRThreadSchedulerClass_,		.scd_memory_allocator = &__sys_kmem_allocator,	},
#endif /* CONFIG_SYSTEM_SCHEDULER_THREAD_DWRR */
};

const unsigned int __sys_thread_scheduler_numof_classes = array_capacity(__sys_thread_scheduler_classes);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __sys_Scheduling_return_next_thread
 * Description   : On exit from interrupts and system calls this function is called so that the CPU can be given to
 *                 possibly a different runnable thread than that which was interrupted or made the system call.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : None.
 * Return        : The thread to switch to.
 ********************************************************************************************************************/

extern asmlinkage void *
__sys_Scheduling_return_next_thread (cpu_t* cpu, __context_switch_parameters_block_t* out_ctx) __asmlinkage
{
	debug_printf_function_trace("cpu=%p,out_ctx=%p", cpu, out_ctx);

	function_precondition ( __object_is_cpu(cpu) );
	function_precondition ( out_ctx != NULL );
	function_precondition ( cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q] != NULL );
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
	function_precondition ( cpu->timers_queues[__CPU_TMQ_DEFERRABLE_TIMERS_Q] != NULL );
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */
	function_precondition ( __object_is_scheduler_runqueue(cpu->interrupts_runqueue) );
	function_precondition ( __object_is_thread(__sys_current_thread) );

	thread_t* _switchto_thread = NULL;

	if ( atomic_compare_exchange(&cpu->interrupt_in_progress, true, false) ) {

		/* So, an external IRQ was triggered. In that case pick the highest priority interrupt to be
		 * executed next by the CPU bypassing all normal (i.e. kernel, system, driver and user) threads.
		 */
		function_precondition ( __object_is_scheduler_runqueue(cpu->interrupts_runqueue) );
		_switchto_thread = scheduler_runqueue_pick_next_thread(cpu->interrupts_runqueue);

		if ( unlikely ( _switchto_thread == NULL ) )
			_switchto_thread = cpu->idle_thread;

	} else {	/* !interrupt_in_progress */

		/* Scheduling is temporarily disabled -> Return to the interrupted context instead. */
		if ( unlikely ( atomic_read(&cpu->scheduling_enabled) == false ) )
			return NULL;

		_switchto_thread = atomic_pointer_read(&cpu->switchto_thread);

		if ( _switchto_thread == NULL )
			_switchto_thread = cpu->idle_thread;

		assert ( __object_is_thread(_switchto_thread) );
		assert ( !__object_is_interrupt_thread(_switchto_thread) );

		if ( !atomic_pointer_compare_exchange(&cpu->switchto_thread, _switchto_thread, NULL) )
			return NULL;

	}

	assert ( IS_VALID_THREAD_OBJECT(_switchto_thread) );

	/* If the current thread happens to be also the next thread to be executed (picked by the
	 * thread scheduler) then there is no reason to pay the context switch overhead...
	 */
	if ( __sys_current_thread == _switchto_thread )
		return NULL;

	assert ( __object_is_thread(__sys_current_thread) );
	assert ( __object_is_thread(_switchto_thread) );

	debug_printf_trace("Switching the execution context of cpu %u (%s) to the %s thread ‘%s’ (%p) from the %s thread ‘%s’ (%p)... ",
							 cpu_index(cpu), cpu_name(cpu), thread_typename(_switchto_thread), thread_name(_switchto_thread), _switchto_thread,
							 thread_typename(__sys_current_thread), thread_name(__sys_current_thread), __sys_current_thread);

	const __context_switch_parameters_block_t ctx = {
		.active_thread 		= __sys_current_thread,
		.active_thread_ctx 	= __sys_current_thread->execution_context,
		.switchto_thread 		= _switchto_thread,
		.switchto_thread_ctx	= _switchto_thread->execution_context,
	};

	*out_ctx = ctx;

	function_postcondition ( __object_is_thread(out_ctx->active_thread) );
	function_postcondition ( __object_is_thread(out_ctx->switchto_thread) );
	function_postcondition ( out_ctx->active_thread_ctx != NULL );
	function_postcondition ( out_ctx->switchto_thread_ctx != NULL );
	function_postcondition ( out_ctx->switchto_thread != out_ctx->active_thread );

	function_postcondition (	  (atomic_read(&cpu->interrupt_in_progress) && __object_is_interrupt_thread(out_ctx->switchto_thread))
									 || (!atomic_read(&cpu->interrupt_in_progress) && !__object_is_interrupt_thread(out_ctx->switchto_thread)) );

	return _switchto_thread;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __sys_Scheduling_subsystem_initialize
 * Description   : Perform a system-wide thread scheduler subsystem initialization.
 *********************************************************************************************************/

extern status_t
__sys_Scheduling_subsystem_initialize (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	boot_printf_normal(BOOT_PRF_PREFIX(scheduling) __CONSOLE_ANSI_SEQ_RESET "Initializing the system scheduling subsystem... ");

	boot_printf_verbose("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE __CONSOLE_ANSI_SEQ_BOLD "# of Classes: "
		__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%'lu | " __CONSOLE_ANSI_SEQ_BOLD "# of RunQs: "
		__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE "%'lu"__CONSOLE_ANSI_SEQ_RESET ")" __CONSOLE_ENDL,
		array_capacity(__sys_thread_scheduler_classes) , array_capacity(__sys_scheduler_runqueue_classes));

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
