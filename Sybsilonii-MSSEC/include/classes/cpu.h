
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpu.h                                                                           **
 **  Description: This is the HAL cpu class representing (surprisingly!) a logical CPU, i.e.      **
 **               hardware thread execution unit.                                                 **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_CPU_H__ )
#define __SYBSILONII_HAL_CLASSES_CPU_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <object.h>
#include <library/bitmap.h>
#include <memory-management/mm_types.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/mm_memory_segment.h>
#include <time/timerqueue.h>
#include <locks.h>
#ifdef CONFIG_SUBSYSTEM_SMBIOS
#	include <subsystems/smbios.h>
#endif /* CONFIG_SUBSYSTEM_SMBIOS */
#include <assertion.h>

/* ---------------------------------------------------------------------------------------------------- */

#ifndef __mm_cpu_class_Alignment
#	ifndef __cacheline_aligned
#		error Either define the CPU object class alignment (__mm_cpu_class_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mm_cpu_class_Alignment	__cacheline_aligned
#endif /* __mm_cpu_class_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct cpu cpu_t;
typedef unsigned long cpuid_t;
typedef struct thread thread_t;

typedef struct thread_scheduler thread_scheduler_t;
typedef struct interrupt_scheduler interrupt_scheduler_t;
typedef struct scheduler_runqueue scheduler_runqueue_t;
typedef struct memory_scheduler memory_scheduler_t;

/* Deferrable timers are timers which, unlike regular timers, do _not_ wake up the
 * CPU after their expiration (i.e. they are suspendable) to run them but instead
 * they are deferred to run when the CPU wakes up because of other events.
 * (For further information follow the frameworks/time/ subdirectory.)
 */
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
#	define __CPU_TMQ_NR_TIMER_QUEUES	2
#else	/* !CONFIG_SYSTEM_DEFERRABLE_TIMERS */
#	define __CPU_TMQ_NR_TIMER_QUEUES	1
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */

#define __CPU_TMQ_REGULAR_TIMERS_Q		0
#define __CPU_TMQ_DEFERRABLE_TIMERS_Q	1

/*
 * struct cpu - The fundamental abstraction for a CPU.
 * -------------------------------------------------------------------------------------------------
 */

typedef struct cpu {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object __mm_cpu_class_Alignment _baseclass_;		/* cpu : object (cpu is an object) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned int index;					/* linear system-wide index of this cpu object */

	thread_t				*	idle_thread;		/* The idle thread scheduled iff no other threads are runnable */
	atomic_pointer_t		current_thread;	/* the currently executing (running) thread on this CPU */
	atomic_pointer_t		switchto_thread;	/* the thread to switch over to or NULL (usually set by the scheduler) */

	atomic_bool_t	scheduling_enabled;		/* call the scheduler on the first opportunity */
	atomic_bool_t	interrupt_in_progress;	/* interrupt handler (ISR) is currently executing */
	/* if, during timers queue processing, at least one expired, this
	 * flag is raised so that immediately after interrupt service completed
	 * the timers processor kthread should be executed so that the timer
	 * could be run (i.e. its callback called.) */
	atomic_bool_t	process_expired_timers;	/* run expired timers */

	private_memory_desc_t	cpulocal_memory;		/* private CPU-local memory region */
	shared_memory_desc_t		cpushared_memory;		/* global CPU memory region shared by all CPUs */

	thread_scheduler_t	**	schedulers;			/* vector of attached CPU thread schedulers */
	unsigned int				nr_schedulers;		/* number of schedulers in the vector @schedulers */

	scheduler_runqueue_t 	*	interrupts_runqueue;		/* interrupts runqueue */

	volatile unsigned long long	nr_clk_ticks;		/* The number of clock ticks passed since timer was first established. */

	/* Deferrable timers are timers which, unlike regular timers, do _not_ wake up the
	 * CPU after their expiration (i.e. they are suspendable) to run them but instead
	 * they are deferred to run to when the CPU wakes up because of other events.
	 * (For further information follow the frameworks/time/ subdirectory.)
	 *
	 * Regular timers queue - __CPU_TMQ_REGULAR_TIMERS_Q
	 * Deferrable timers queue - __CPU_TMQ_DEFERRABLE_TIMERS_Q.
	 */
	timer_queue_t	*	timers_queues [__CPU_TMQ_NR_TIMER_QUEUES];	/* the CPU timers queue(s) - regular and possible deferrable */

	struct {	/* System memory segments */
		__mm_memory_segments_list_t __cacheline_aligned	exception_stacks_memsegs_list;
		__mm_memory_segments_list_t							interrupt_stacks_memsegs_list;
	} memory_segments;

#if 0
	physmemzone_freelist_t	**	pgfl_percpu;		/* The per-cpu page freelist for this cpu for each
																	physmemzone in the system */
#endif

	unsigned int					nr_pgfl_percpu;	/* The number of per-cpu page freelists for this cpu
																	(which is also the number of physmemzones in the system) */
#ifdef CONFIG_MACHINE_MEMORY_SCHEDULER
	memory_scheduler_t		*	memory_scheduler;	/* for machines with memory QoS unit */
#endif /* CONFIG_MACHINE_MEMORY_SCHEDULER */

	volatile struct {
		unsigned char		is_online				: 1;		/* powered on and ready */
		unsigned char		is_powered_down		: 1;		/* powered down */
		unsigned char		is_suspended			: 1;		/* halted, in low power and waiting */
		unsigned char		is_interrupts_masked	: 1;		/* masked from receiving interrupts */
	} __cacheline_aligned state;

	unsigned long			cache_size;				/* the size of the attached cache unit (probably L1) */
	unsigned long 			cache_alignment;		/* the alignment requirement of the attached cache unit */

	struct {
		unsigned short		last_page_color;
	} mm;

	spinlock_t		spinlock;
	semaphore_t		semaphore;

	struct {
		const_string	cpu_vendor_name;
		const_string	cpu_model_name;
	} id;

	struct {

		frequency_t	cpu_nominal_frequency;									/* cpu nominal frequency rating */
		frequency_t	cpu_maximum_frequency, cpu_minimum_frequency;	/* frequency ratings */
		frequency_t	cpu_mips_rating;											/* cpu performance in terms of MIPS (Millions Instructions Per Second) */

#ifdef CONFIG_SUBSYSTEM_SMBIOS
		/* All information gathered from the SMBIOS framework (see `/subsystems/smbios' directory) */
		__subsystem_SMBIOS_Processor_Information_t	*	ci_smbios;
#endif /* CONFIG_SUBSYSTEM_SMBIOS */

	} information;

#ifdef CONFIG_COLLECT_CPU_STATISTICS
	struct {
		unsigned long long nr_traps;				/* traps counter */
		unsigned long long nr_ctx_switches;		/* context switch counter */
		unsigned long long nr_page_faults;		/* page faults counter */
		unsigned long long nr_exceptions;		/* exceptions counter */
		unsigned long long nr_interrupts;		/* interrupts counter */
		unsigned long long nr_ipi;					/* inter-processor interrupts (IPI) */
		unsigned long long nr_tlb_shootdowns;	/* remote request for tlb flush (shootdown) */
	} __cacheline_aligned statistics;
#endif /* CONFIG_COLLECT_CPU_STATISTICS */

} cpu_t;

__declare_static_percpu_type(cpu_t*) percpu_cpu_pointer_t;

#define __hal_to_cpu(_cpu) 	(upcast(cpu_t,__class_CPU,(_cpu)))
#define __object_is_cpu(_obj)	(dynamic_cast(object_t,__class_CPU,(_obj)) != NULL)

typedef struct __oca_cpu_construction_arguments {
	__oca_object_construction_arguments_t	oca;
	unsigned long									cpu_index;
} __oca_cpu_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const cpu_t *const __class_CPU;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline cpu_t* cpu_allocate
	(const void *const cpu_class, const_string name, const memory_allocator_t* A, status_t* status OPTIONAL,
	unsigned long index, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline cpu_t* cpu_initialize
	(cpu_t* cpu, const_string name, const void* cpu_class, status_t* status OPTIONAL,
	 unsigned long index, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void cpu_delete (void* cpu);

static inline unsigned int cpu_index (const void* cpu);

static inline void cpu_set_switchto_thread (void* cpu, thread_t* thread);
static inline thread_t* cpu_get_running_thread (const void* cpu);

static inline bool cpu_is_online (const void* cpu);
static inline bool cpu_is_offline (const void* cpu);
static inline bool cpu_is_powered_down (const void* cpu);
static inline bool cpu_is_suspended (const void* cpu);
static inline bool cpu_is_interrupts_masked (const void* cpu);

static inline bool cpu_set_online (void* cpu);
static inline bool cpu_set_offline (void* cpu);
static inline bool cpu_set_suspended (void* cpu);
static inline bool cpu_set_interrupts_masked (void* cpu);

static inline bool cpu_clear_online (void* cpu);
static inline bool cpu_clear_suspended (void* cpu);
static inline bool cpu_clear_interrupts_masked (void* cpu);

static inline frequency_t cpu_get_nominal_frequency_rating (const void* cpu);
static inline frequency_t cpu_get_maximum_frequency_rating (const void* cpu);
static inline frequency_t cpu_get_minimum_frequency_rating (const void* cpu);
static inline frequency_t cpu_frequency(const void* cpu);

static inline unsigned long long cpu_get_mips_rating (const void* cpu);
static inline unsigned long cpu_get_cache_size (const void* cpu);
static inline unsigned long cpu_get_cache_alignment (const void* cpu);

#ifdef CONFIG_COLLECT_CPU_STATISTICS
static inline unsigned long long cpu_get_traps_count (const void* cpu);
static inline unsigned long long cpu_get_context_switch_count (const void* cpu);
static inline unsigned long long cpu_get_page_faults_count (const void* cpu);
static inline unsigned long long cpu_get_interrupts_count (const void* cpu);
static inline unsigned long long cpu_get_exceptions_count (const void* cpu);
static inline unsigned long long cpu_get_ipi_count (const void* cpu);
static inline unsigned long long cpu_get_tlb_shootdowns_count (const void* cpu);
#endif /* CONFIG_COLLECT_CPU_STATISTICS */

#if 0
static inline cpuid_t cpu_hw_id (const void* cpu);
static inline cpuid_t cpu_vendor_id (const void* cpu);
static inline cpuid_t cpu_model_id (const void* cpu);
#endif
static inline const_string cpu_vendor_name (const void* cpu);
static inline const_string cpu_set_vendor_name (const void* cpu, const char* vendor);
static inline const_string cpu_model_name (const void* cpu);
static inline const_string cpu_set_model_name (const void* cpu, const char* model);

static inline const void* cpu_type_of (const void *const cpu);
static inline const_string cpu_name (const void *const cpu);
static inline const reference_counter_t* cpu_refcounter (const void *const cpu);
static inline const void* cpu_parent (const void *const cpu);
static inline void* cpu_context_pointer (const void *const cpu);

 ///////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                 //
//   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
//  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
//  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
//                                                                                                 //
 ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline cpu_t*
cpu_allocate (const void *const cpu_class, const_string name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
				  const unsigned long index, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("cpu_class=%p,name=%p,A=%p,status=%p,index=%lu,parent=%p,cookie=%p",
		cpu_class, name, A, status, index, parent, cookie);

	function_precondition ( cpu_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_CPU, cpu_class) );

	__oca_cpu_construction_arguments_t cca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.cpu_index = index,
	};

	return new (cpu_class, A, status, &cca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline cpu_t*
cpu_initialize (cpu_t *const cpu, const_string name, const void *const cpu_class, status_t *const status OPTIONAL,
					 const unsigned long index, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("cpu=%p,name=%p,cpu_class=%p,status=%p,index=%lu,parent=%p,cookie=%p",
		cpu, name, cpu_class, status, index, parent, cookie);

	function_precondition ( cpu != NULL );
	function_precondition ( cpu_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_CPU, cpu_class) );

	__oca_cpu_construction_arguments_t cca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.cpu_index = index,
	};

	return init (cpu, cpu_class, status, &cca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a CPU object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cpu - The cpu object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
cpu_delete (void *const cpu)
{
	debug_printf_function_trace("cpu=%p", cpu);
	object_delete(cpu);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline unsigned int
cpu_index (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->index;
}

static inline void
cpu_set_switchto_thread (void* cpu, thread_t* thread)
{
	function_precondition ( cpu != NULL );
	function_precondition ( thread != NULL );
	atomic_pointer_write(&upcast(cpu_t,__class_CPU,cpu)->switchto_thread, thread);
}

static inline thread_t *
cpu_get_switchto_thread (void* cpu)
{
	function_precondition ( cpu != NULL );
	return atomic_pointer_read(&upcast(cpu_t,__class_CPU,cpu)->switchto_thread);
}

static inline thread_t*
cpu_get_running_thread (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return atomic_pointer_read(&upcast(cpu_t,__class_CPU,cpu)->current_thread);
}

static inline bool
cpu_is_online (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile const cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_online != 0;
}

static inline bool
cpu_is_offline (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile const cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_online == 0;
}

static inline bool cpu_is_powered_down (const void* cpu)
{
	function_precondition ( cpu != NULL );
	volatile const cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_powered_down != 0;
}

static inline bool cpu_is_powered_up (const void* cpu)
{
	function_precondition ( cpu != NULL );
	volatile const cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_powered_down == 0;
}

static inline bool
cpu_is_suspended (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile const cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_suspended != 0;
}

static inline bool
cpu_is_interrupts_masked (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile const cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_interrupts_masked != 0;
}

static inline bool
cpu_set_online (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_online = 1;
}

static inline bool
cpu_set_offline (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_online = 0;
}

static inline bool
cpu_set_suspended (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_suspended = 1;
}

static inline bool
cpu_set_powered_down (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_powered_down = 1;
}

static inline bool
cpu_set_powered_up (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_powered_down = 0;
}

static inline bool
cpu_set_interrupts_masked (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_interrupts_masked = 1;
}

static inline bool
cpu_clear_online (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_online = 0;
}

static inline bool
cpu_clear_suspended (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_suspended = 0;
}

static inline bool
cpu_clear_powered_down (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_powered_down = 0;
}

static inline bool
cpu_clear_interrupts_masked (void *const cpu)
{
	function_precondition ( cpu != NULL );
	volatile cpu_t *const cpuobj = upcast(cpu_t,__class_CPU,cpu);
	return cpuobj->state.is_interrupts_masked = 0;
}

static inline frequency_t
cpu_get_nominal_frequency_rating (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_nominal_frequency;
}

static inline frequency_t
cpu_get_maximum_frequency_rating (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_maximum_frequency;
}

static inline frequency_t
cpu_get_minimum_frequency_rating (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_minimum_frequency;
}

static inline frequency_t
cpu_frequency(const void* cpu)
{
	return cpu_get_nominal_frequency_rating(cpu);
}

static inline frequency_t
cpu_set_nominal_frequency_rating (void *const cpu, frequency_t frequency)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_nominal_frequency = frequency;
}

static inline frequency_t
cpu_set_maximum_frequency_rating (void *const cpu, frequency_t frequency)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_maximum_frequency = frequency;
}

static inline frequency_t
cpu_set_minimum_frequency_rating (void *const cpu, frequency_t frequency)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_minimum_frequency = frequency;
}

static inline unsigned long long
cpu_get_mips_rating (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->information.cpu_mips_rating;
}

static inline unsigned long
cpu_get_cache_size (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->cache_size;
}

static inline unsigned long
cpu_get_cache_alignment (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->cache_alignment;
}

#ifdef CONFIG_COLLECT_CPU_STATISTICS

static inline unsigned long long
cpu_get_traps_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_traps;
}

static inline unsigned long long
cpu_get_context_switch_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_ctx_switches;
}

static inline unsigned long long
cpu_get_page_faults_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_page_faults;
}

static inline unsigned long long
cpu_get_interrupts_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_interrupts;
}

static inline unsigned long long
cpu_get_exceptions_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_exceptions;
}

static inline unsigned long long
cpu_get_ipi_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_ipis;
}

static inline unsigned long long
cpu_get_tlb_shootdowns_count (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->nr_tlb_shootdowns;
}

#endif /* CONFIG_COLLECT_CPU_STATISTICS */

#if 0
static inline cpuid_t
cpu_hw_id (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_hw_id;
}

static inline cpuid_t
cpu_vendor_id (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_vendor_id;
}

static inline cpuid_t
cpu_model_id (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_model_id;
}
#endif

static inline const_string
cpu_vendor_name (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_vendor_name;
}

static inline const_string
cpu_set_vendor_name (const void *const cpu, const char *const vendor)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_vendor_name = vendor;
}

static inline const_string
cpu_model_name (const void *const cpu)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_model_name;
}

static inline const_string
cpu_set_model_name (const void *const cpu, const char *const model)
{
	function_precondition ( cpu != NULL );
	return upcast(cpu_t,__class_CPU,cpu)->id.cpu_model_name = model;
}

static inline const void*
cpu_type_of (const void *const cpu)
{
	return object_type_of(cpu);
}

static inline const_string
cpu_name (const void *const cpu)
{
	return object_name(cpu);
}

static inline const reference_counter_t*
cpu_refcounter (const void *const cpu)
{
	return object_reference_counter(cpu);
}

static inline const void*
cpu_parent (const void *const cpu)
{
	return object_parent(cpu);
}

static inline void*
cpu_context_pointer (const void *const cpu)
{
	return object_context_pointer(cpu);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_CPU_H__ */
