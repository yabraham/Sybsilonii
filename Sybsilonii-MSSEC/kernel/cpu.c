
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/cpu.c                                                                    **
 **  Description: Kernel CPU objects manipulation and information.                                **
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

#include <types.h>
#include <time.h>
#include <cpu.h>
#include <thread.h>
#include <scheduling.h>
#include <interrupt.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <system/physmemzones.h>
#include <system/system_running_state.h>
#include <kernel/objects.h>
#include <kernel/scheduler.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <machine/interrupt_handling.h>
#include <schedulers/thread_schedulers.h>
#include <init/cpus_init.h>
#include <init/machine_init.h>
#include <init/timers_init.h>
#include <architecture/init/environment_init.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define DEFAULT_THREAD_SCHEDULER_CLASS				__sys_KERNEL_THREADSCHED_CLASS_DWRR
#define DEFAULT_SCHEDULER_THREAD_RUNQUEUE_CLASS	__sys_KERNEL_SCHED_THR_RUNQ_CLASS_PRIORITY
#define DEFAULT_SCHEDULER_IRQ_RUNQUEUE_CLASS		__sys_KERNEL_SCHED_IRQ_RUNQ_CLASS_PRIORITY

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* This is a system-wide global table of fixed CPUs available in the system */
percpu_cpu_pointer_t __sys_cpus = { __static_percpu_initializer(__sys_boot_cpu_index) = static_cast(cpu_t*, &__arch_boot_cpu), };

#ifdef CONFIG_SYSTEM_HOTSWAP_PLUGGABLE_CPUS_SUPPORT
/* This is a system-wide global table of attached hotswap-pluggable CPU modules */
static dynamic_table_t __sys_hotswap_CPUs_table__;
size_t __sys_hotswap_CPUs_number;
#endif /* CONFIG_SYSTEM_HOTSWAP_PLUGGABLE_CPUS_SUPPORT */

unsigned int __sys_max_cpus_count = __sys_max_CPUs /* will be + __sys_hotswap_CPUs_number, whenever hotswap CPU is added */;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t __system_init_cpus (const system_configuration_t *const sysconfig);
static status_t init_common_percpu_system_parameters (const system_configuration_t *const sysconfig);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpus_init
 * Description   : System-wide initialization of all the online host processors.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system global configuration tables.
 * Return        : Status (SUCCESS if completed successfully, otherwise __sys_Status_ERROR_xxx)
 *******************************************************************************************************/

extern status_t
cpus_init (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	boot_print_initializing_system_processors(BOOTLOG_LEVEL_NORMAL, BOOT_PRF_PREFIX(sys) "CPU_init: ");

	status_t status = __sys_Status_ERROR_General_Fault;

	if ( unlikely ( (status = init_common_percpu_system_parameters(sysconfig)) != SUCCESS ) )
		return status;

	/* Initialize the runtime environment parameters. */
	if ( unlikely ( (status = __arch_init_execution_environment(sysconfig)) != SUCCESS ) )
		return status;

	/* Architecture-specific CPU initialization. */
	if ( unlikely ( (status = __arch_init_cpus(sysconfig)) != SUCCESS ) )
		return status;

	/* Platform-specific CPU initialization. */
#if defined PLATFORM && defined __platform_init_cpus
	if ( unlikely ( (status = __platform_init_cpus(sysconfig)) != SUCCESS ) )
		return status;
#endif /* PLATFORM && __platform_init_cpus */

	/* System-wide CPU initialization. */
	if ( unlikely ( (status = __system_init_cpus(sysconfig)) != SUCCESS ) )
		return status;

	boot_printf_verbose(BOOT_PRF_PREFIX(sys) "CPU_init: (For features description refer to the file “architectures/%s/documentation/features_description.text”)" __CONSOLE_ENDL,
		__sys_system_parameters.architecture_name);

	boot_print_system_processors_initialized(BOOTLOG_LEVEL_NORMAL, BOOT_PRF_PREFIX(sys) "CPU_init: Completed: ");

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_add_cpu
 * -----------------------------------------------------------------------------------------------------
 * Description   : Add a CPU object and add it into the system global table of CPU objects.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cpu - The cpu object to add to the CPUs system table.
 * Return        : true if successful, false if the the slot in the system table is already taken.
 *******************************************************************************************************/

extern status_t
__sys_add_cpu (void* _cpu)
{
	debug_printf_function_trace("cpu=%p", _cpu);

	cpu_t *const cpu = __hal_to_cpu(_cpu);

	function_precondition ( cpu != NULL );

	if ( cpu->index >= __static_percpu_variable_capacity(__sys_cpus) )
		return __sys_Status_ERROR_Out_Of_Memory;

	if ( unlikely ( __mm_percpu(__sys_cpus, cpu->index) != NULL ) )
		return __sys_Status_ERROR_Object_Exist;

	/* Update the system CPUs table */
	__mm_percpu(__sys_cpus, cpu->index) = cpu;

	memory_barrier(memory,write);

	function_precondition ( cpumask_test_index_cleared(__sys_processors_mask, cpu->index) );
	cpumask_set_idx(__sys_processors_mask, cpu->index);

	/*
	 * Inform this new cpu about its neighbors --
	 */

	uidx_t next_index = cpu->index + 1;
	uidx_t prev_index = cpu->index;

	if ( next_index == __static_percpu_variable_capacity(__sys_cpus) )
		next_index = 0;

	if ( prev_index == 0 )
		prev_index = __static_percpu_variable_capacity(__sys_cpus);

	assert ( prev_index > 0 );
	prev_index--;

	assert ( next_index < __static_percpu_variable_capacity(__sys_cpus) );
	assert ( prev_index < __static_percpu_variable_capacity(__sys_cpus) );

//	cpu->next		= __sys_cpus[next_index];
//	cpu->previous	= __sys_cpus[prev_index];
	memory_barrier(memory,write);

#if 0
	cpu_t* next_cpu = cpu->next;
	cpu_t* prev_cpu = cpu->previous;

	/* Update neighboring cpus (if any) about this new cpu */
	if ( prev_cpu ) prev_cpu->next = cpu;
	if ( next_cpu ) next_cpu->previous = cpu;
#endif

	__sys_system_parameters.nr_lCPUs++;

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_remove_cpu
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove a CPU object from the system global table of CPU objects.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cpu - The cpu object to remove from the CPUs system table.
 * Return        : None.
 *******************************************************************************************************/

extern void
__sys_remove_cpu (void* _cpu)
{
	debug_printf_function_trace("cpu=%p", _cpu);

	function_precondition ( _cpu != NULL );

	cpu_t *const cpu = __hal_to_cpu(_cpu);

	assert ( /*cpu->index >= 0 &&*/ cpu->index < __static_percpu_variable_capacity(__sys_cpus) );

	atomic_pointer_write(&__mm_percpu(__sys_cpus, cpu->index), NULL);
	memory_barrier(memory,write);

	__sys_system_parameters.nr_lCPUs--;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __sys_init_cpu
 * Description   : Perform a CPU initialization.
 * Notes         : Executed by each (logical) processor in the system (@cpu points to the correct CPU object).
 **************************************************************************************************************/

extern status_t
__sys_init_cpu (void* _cpu)
{
	debug_printf_function_trace("cpu=%p", _cpu);

	function_precondition ( _cpu != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	cpu_t *const cpu = __hal_to_cpu(_cpu);
	const cpuidx_t cpu_idx = cpu_index(cpu);

	char subject[45];
	snprintf(subject, sizeof(subject) - 1, "cpu%u: ", cpu_idx);

	/* ___________________________________________________________________________
	 * Initialize the CPU scheduler and runqueues. */

	cpu->schedulers = kmemallocate(__sys_thread_scheduler_numof_classes * sizeof(*cpu->schedulers));

	if ( unlikely ( cpu->schedulers == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %u thread scheduling class descriptors for CPU %u: Out of memory.",
								 __sys_thread_scheduler_numof_classes, cpu_idx);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	thread_scheduler_t* scheduler = NULL;

	boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" BOOT_PRF_PREFIX(scheduling)
							  __CONSOLE_ANSI_SEQ_RESET "Setting up the thread schedulers and runqueues... ", sizeof(subject), subject);

	boot_printf_verbose("OK " __CONSOLE_ANSI_SEQ_UNDERLINE "("__CONSOLE_ANSI_SEQ_BOLD "Classes:" __CONSOLE_ANSI_SEQ_RESET " ");

	for ( unsigned int sched_class_index = 0;
			sched_class_index < __sys_thread_scheduler_numof_classes;
			++sched_class_index )
	{
		const thread_scheduler_class_descriptor_t *const thread_scheduler_class = &__sys_thread_scheduler_classes[sched_class_index];

#define scheduler_name_len			sizeof("cpuXXXXXXXX_scheduler")
#define scheduler_name_template	"cpu%u_scheduler"

		char* scheduler_name = kmemallocate(scheduler_name_len);

		if ( likely ( scheduler_name != NULL ) )
			snprintf(scheduler_name, scheduler_name_len, scheduler_name_template, cpu_idx);

#undef scheduler_name_len
#undef scheduler_name_template

		scheduler = thread_scheduler_allocate(thread_scheduler_class->scd_class,
														  ( scheduler_name != NULL && scheduler_name[0] != '\0' ) ? scheduler_name : "scheduler",
														  thread_scheduler_class->scd_config, thread_scheduler_class->scd_memory_allocator,
														  /*parent object*/ __sys_machine, /*cookie*/ NULL);

		if ( unlikely ( _isError(scheduler) ) ) {
			kmemfree(scheduler_name);
			continue;
		}

		scheduler->cpu = cpu;
		cpu->schedulers[sched_class_index] = scheduler;
		cpu->nr_schedulers++;

		assert ( __object_is_thread_scheduler(cpu->schedulers[sched_class_index]) );

		boot_printf_verbose(__CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET "%s",
								  thread_scheduler_typename(cpu->schedulers[sched_class_index]), 
								  ( sched_class_index < __sys_thread_scheduler_numof_classes - 1 ) ? ", " : "");

	} /* for */

	boot_printf_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_UNDERLINE ")" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	/* ___________________________________________________________________________
	 * Initialize the interrupt scheduler and runqueues. */

	scheduler_runqueue_t* interrupts_runqueue = NULL;

	do {

		const scheduler_runqueue_descriptor_t *const irq_runq_desc =
			&__sys_scheduler_runqueue_classes[DEFAULT_SCHEDULER_IRQ_RUNQUEUE_CLASS];

		boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" BOOT_PRF_PREFIX(interrupt)
								  __CONSOLE_ANSI_SEQ_RESET "Setting up the interrupt scheduler and runqueues... ", sizeof(subject), subject);

#define interrupts_runqueue_name_len		sizeof("cpuXXXXXXXX_interrupts_runqueue")
#define interrupts_runqueue_name_template	"cpu%u_interrupts_runqueue"

		char* interrupts_runqueue_name = kmemallocate(interrupts_runqueue_name_len);

		if ( likely ( interrupts_runqueue_name != NULL ) )
			snprintf(interrupts_runqueue_name, interrupts_runqueue_name_len, interrupts_runqueue_name_template, cpu_idx);

#undef interrupts_runqueue_name_len
#undef interrupts_runqueue_name_template

		interrupts_runqueue =
			scheduler_runqueue_allocate(irq_runq_desc->srd_class,
												 ( interrupts_runqueue_name != NULL && interrupts_runqueue_name[0] != '\0' ) ? interrupts_runqueue_name : "interrupts_runqueue",
												 irq_runq_desc->srd_config, irq_runq_desc->srd_memory_allocator, /*parent object*/ scheduler, /*cookie*/ NULL );

		if ( unlikely ( _isError(interrupts_runqueue) ) ) {
			kmemfree(interrupts_runqueue_name);
			break;
		}

		cpu->interrupts_runqueue = interrupts_runqueue;

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {
		if ( __sys_loglevel <= BOOTLOG_LEVEL_VERBOSE )
			boot_printf_normal("FAILED! :" __CONSOLE_ANSI_SEQ_BOOT_ERROR " %s [%s] " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
									 _error_description(status), _error_code_name(status));
		return status;
	}

	assert ( __object_is_scheduler_runqueue(cpu->interrupts_runqueue) );

	boot_printf_verbose("OK " __CONSOLE_ANSI_SEQ_UNDERLINE "(" __CONSOLE_ANSI_SEQ_BOLD "RunQ:" __CONSOLE_ANSI_SEQ_RESET " "
							  __CONSOLE_ANSI_SEQ_UNDERLINE "%s)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
							  object_name(typeid((cpu->interrupts_runqueue))));

	/*
	 * Creating and initializing the runtime stack for the kernel system thread. */

	assert ( __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_pointer == NULL );
	assert ( __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_size == 0 );

	extern physical_memory_zone_t *const __sys_mm_physmemzone_normal;

	const unsigned int nr_stack_pages = divide_round_up(sizeof(__arch_kernel_stack_t), __sys_PAGE_SIZE);
	void * stack_top = physpage_zallocate(__sys_mm_physmemzone_normal, nr_stack_pages);
	size_t stack_size = nr_stack_pages * __sys_PAGE_SIZE;

	if ( unlikely ( stack_top == NULL ) )
		return __sys_Status_ERROR_Overflow;

	__mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_pointer				= stack_top;
	__mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_physical_address	= mm_virt_to_phys_addr(stack_top);
	__mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_size					= stack_size;

	assert ( __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_pointer != NULL );
	assert ( __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_size != 0 );

	debug_printf_trace("The syskthread thread's runtime stack of cpu%u is located at %p and is %lu bytes long." __CONSOLE_ENDL,
							 cpu_idx, __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_pointer,
							 __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_size);

	assert ( __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_pointer != NULL );
	assert ( __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx).stack_size > 0 );

	/*
	 * Creating and initializing the kernel system thread. */

#define thread_name_len			sizeof("syskthread/cpuXXXXXXXX")
#define thread_name_template	"syskthread/cpu%u"

	char* syskthread_name = kmemallocate(thread_name_len);

	if ( likely ( syskthread_name != NULL ) )
		snprintf(syskthread_name, thread_name_len, thread_name_template, cpu_idx);

#undef thread_name_len
#undef thread_name_template

	boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" BOOT_PRF_PREFIX(sys)
							  __CONSOLE_ANSI_SEQ_RESET "Spawning the kernel system thread ‘" __CONSOLE_ANSI_SEQ_UNDERLINE "%s"
							  __CONSOLE_ANSI_SEQ_RESET "’... ", sizeof(subject), subject, syskthread_name);

	extern _Noreturn status_t __kernel_Main (void*);

	kernel_thread_t* syskthread = NULL;

	if ( __mm_percpu(__sys_percpu_kthreads, cpu_idx) != NULL ) {
		syskthread = kernel_thread_initialize(
				__mm_percpu(__sys_percpu_kthreads, cpu_idx),
				/*thread name*/ likely ( syskthread_name != NULL && syskthread_name[0] != '\0' ) ? syskthread_name : "syskthread",
				downcast(kernel_address_space_t,__class_KernelAddressSpace,__sys_kernel_addrspace),
				/*parent object*/ (object*) __mm_percpu(__sys_cpus, cpu_idx), /*cookie*/ NULL,
				/*entry point*/ __kernel_Main, /*context*/ (void*) 0xdeafBEE5,
				/*stack desc*/ __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx),
				/*priority*/ Thread_Priority_Lowest);
	} else {
		syskthread = __mm_percpu(__sys_percpu_kthreads, cpu_idx) =
			kernel_thread_allocate(
				/*thread name*/ likely ( syskthread_name != NULL && syskthread_name[0] != '\0' ) ? syskthread_name : "syskthread",
				/*allocator*/ __sys_kmem, downcast(kernel_address_space_t,__class_KernelAddressSpace,__sys_kernel_addrspace),
				/*parent object*/ (object*) __mm_percpu(__sys_cpus, cpu_idx), /*cookie*/ NULL,
				/*entry point*/ __kernel_Main, /*context*/ (void*) 0xdeafBEE5,
				/*stack desc*/ __mm_percpu(__sys_syskthread_percpu_stack_descriptors, cpu_idx),
				/*priority*/ Thread_Priority_Lowest);
	}

	assert ( object_type_of(__mm_percpu(__sys_percpu_kthreads, cpu_idx)) == __class_KernelThread );

	status = _status_of_Error(syskthread);

	if ( unlikely ( (status == SUCCESS || !_status_is_warning(status)) && syskthread != NULL ) ) {
		boot_printf_verbose("OK " __CONSOLE_ENDL);
	} else {
		boot_printf_normal("FAILED! :" __CONSOLE_ANSI_SEQ_BOOT_ERROR " %s [%s] " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
								 _error_description(status), _error_code_name(status));
		return status;
	}

	assert ( __object_is_thread(syskthread) );

	cpu->idle_thread = upcast(thread_t,__class_Thread,syskthread);

	function_postcondition ( upcast(thread_t,__class_Thread,__mm_percpu(__sys_percpu_kthreads, cpu_idx))->address_space == (void *) __sys_kernel_addrspace );

	function_postcondition ( typeid(__mm_percpu(__sys_percpu_kthreads, cpu_idx)) == __class_KernelThread );
	function_postcondition ( upcast(thread_t,__class_Thread,__mm_percpu(__sys_percpu_kthreads, cpu_idx)) != NULL );
	function_postcondition ( upcast(thread_t,__class_Thread,__mm_percpu(__sys_percpu_kthreads, cpu_idx))->address_space == (program_address_space_t *) __sys_kernel_addrspace );

	function_postcondition ( cpu->schedulers != NULL );
	function_postcondition ( __object_is_thread(cpu->idle_thread) );

	function_postcondition_loop (
		for (unsigned int sched_i = 0; sched_i < cpu->nr_schedulers; ++sched_i ),
			__object_is_thread_scheduler(cpu->schedulers[sched_i]) );

	function_postcondition_loop (
		for (unsigned int sched_i = 0; sched_i < cpu->nr_schedulers; ++sched_i ),
			__object_is_cpu(cpu->schedulers[sched_i]->cpu) );

	function_postcondition ( cpu->interrupts_runqueue != NULL );

	/* Cause the current CPU to block until signaled to continue,
	 * most probably when kernel basic initialization has been completed. */
	spinlock_lock(&cpu->spinlock);

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __system_init_cpus
 * Description   : High-level system-wide initialization of CPU objects.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sysconfig - The system global configuration tables.
 * Return        : Status (SUCCESS if completed successfully, otherwise __sys_Status_ERROR_xxx)
 *******************************************************************************************************/

static status_t
__system_init_cpus (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);
	function_precondition ( sysconfig != NULL );

#if 0
	status_t status = __sys_Status_ERROR_General_Fault;
	cpuidx_t cpuidx;

	for_each_cpu_index_in_system(cpuidx) {
	}
#endif

	return SUCCESS;
}

static status_t
init_common_percpu_system_parameters (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);
	function_precondition ( sysconfig != NULL );
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
