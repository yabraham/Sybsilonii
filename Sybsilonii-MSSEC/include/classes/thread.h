
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    classes/thread.h                                                                **
 **  Description: This is the abstract base class for threads also known as light-weight process  **
 **               (LWP) in other operating systems.                                               **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_THREAD_H__ )
#define __SYBSILONII_HAL_CLASSES_THREAD_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system.h>
#include <machine.h>
#include <syscall.h>
#include <cache.h>
#include <classes/cpu.h>
#include <memory-management.h>
#include <library/list.h>
#include <library/containers/stack.h>
#include <library/containers/queue.h>
#include <library/bitmap.h>
#include <machine/stack.h>
#include <architecture/machine/thread.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <assertion.h>

/* ------------------------------------------------------------------------------------------------- */

#ifndef __mm_thread_class_Alignment
#	ifndef __cacheline_aligned
#		error Either define the CPU object class alignment (__mm_thread_class_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mm_thread_class_Alignment	__cacheline_aligned
#endif /* __mm_thread_class_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __context_switch_program __context_switch_program_t;

typedef enum __sys_thread_type {
	__sys_thread_type_KERNEL			= 1,
	__sys_thread_type_INTERRUPT,
	__sys_thread_type_SYSTEM,
	__sys_thread_type_DRIVER,
	__sys_thread_type_USER,
} __sys_thread_type_t;

typedef struct thread_scheduler_context thread_scheduler_context_t;
typedef status_t (* thread_entry_function_t) (void* context);
typedef void* thread_handle_t;

#define invalid_thread NULL

typedef enum {
	Thread_State_Running			= 1,
	Thread_State_Ready,
	Thread_State_Suspended,
	Thread_State_BlockedOnIO,
} thread_execution_state_t;

typedef enum {
	Thread_Priority_Highest	= 0,
	Thread_Priority_High		= 10,
	Thread_Priority_Medium	= 128,
	Thread_Priority_Low		= 200,
	Thread_Priority_Lowest	= 255,
	Thread_Priority_Mask		= Thread_Priority_Lowest,
} thread_priority_t;

#define __timer_priority_mask(_prio)	((_prio) & Thread_Priority_Mask)

/*
 * struct thread - the fundamental thread abstration of the hw processor thread
 * -------------------------------------------------------------------------------------------------
 */

typedef struct thread {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object_t __mm_thread_class_Alignment _baseclass_;		/* thread : object (thread is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	__sys_thread_type_t				type;			/* For a quick switch classification of the thread. */

	tid_t									tid;			/* Thread ID */
	thread_execution_state_t		state;		/* execution state: running, suspended, waiting, etc. */
	thread_priority_t					priority;	/* system-wide relative importance of the thread */

	cpu_t								*	cpu;			/* the cpu currently executing this thread */
	address_space_t				*	active_address_space;	/* The currently address space this thread is executing in
																			 * (e.g. during system call processing a thread is in kernel space
																			 * instead of its own until completion of the system call) */
	const __syscall_table_t		*	syscalls_table;	/* The system calls table attached to this particular thread. */
	void								*	syscalls_stack;	/* Runtime stack for system calls while in kernel space. */
	machine_stack_descriptor_t		syscalls_stack_descriptor;		/* the stack information of @syscalls_stack */


	thread_scheduler_t			*	scheduler;				/* The CPU scheduler controlling this thread. */
	thread_scheduler_context_t	*	scheduling_context;	/* thread information consulted by the thread scheduler. */

	thread_entry_function_t				entry_function;		/* the thread entry point where code starts */
	void									*	context_argument;		/* user-defined argument passed to the thread function @entry_function */

	program_address_space_t			*	address_space;			/* address space associated with the thread */
	void									*	execution_context;	/* machine-specific execution context (e.g. registers, runtime stack, etc.) */
	machine_stack_descriptor_t			stack_descriptor;		/* the runtime stack information allocated for the thread */
	private_memory_desc_t				tls;						/* thread-local storage (TLS) memory area */

	const void	* 	program_counter;	/* the thread's current program counter (PC) */
	void			*	stackpointer;		/* the stack pointer */
	size_t			stack_size;			/* ... and its current size */

	const queue		*	block_queue;
	unsigned long		wait_chain_routine_address;

	declare_static_cpumask(cpu_affinity_cpumask, __sys_max_CPUs);	/* cpu affinity bitmask */
	declare_static_cpumask(cpu_allowed_cpumask, __sys_max_CPUs);	/* bitmask of allowed cpus to dispatch to (execute on) */

	list_entry_t(thread)	schedrunq_thread_entry;

	list_head_t(thread_t)	childrens;	/* other threads directly decended from this thread */
	list_head_t(thread_t)	siblings;	/* other threads whose parent is also the parent of this thread */

	atomic_counter_t		preemption_disabled_counter;	/* no-preemption counter for this thread */
	status_t					exit_status;	/* the status code of the thread on exit */

	unsigned long long	preemption_counter;			/* Involuntary context switch (preemption) */
	unsigned long long	yielding_counter;				/* Voluntary context switch (yielding) */
/*	unsigned long long	context_switch_counter	=	@preemption_count + @yielding_counter */
	unsigned long long	suspension_counter;
	unsigned long long	wakeup_counter;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* thread context switching */
	void			(*const switch_context)				(const __context_switch_program_t*, thread_t*, __sys_thread_type_t);
	void			(*const prepare_context_switch)	(thread_t*, thread_t*, const __execution_context_caller_frame_context_t*);

	/* execution control */
	status_t		(*const execute_thread)				(thread_t* thread);
	status_t		(*const terminate_thread)			(thread_t* thread);
	status_t		(*const suspend_thread)				(thread_t* thread);
	status_t		(*const resume_thread)				(thread_t* thread);

} thread_t;

#define __hal_to_thread(_threadobj) (upcast(thread_t,__class_Thread,(_threadobj)))
#define __object_is_thread(_obj)		(dynamic_cast(thread_t,__class_Thread,(_obj)) != NULL)

typedef struct __oca_thread_construction_arguments {
	__oca_object_construction_arguments_t		oca;					/* object constructor's arguments */
	tid_t													tid;					/* Thread ID */
	thread_priority_t          					priority;			/* priority of the thread for scheduling */
	thread_entry_function_t   					 	function;			/* thread entry point function */
	void												*	context;				/* the parameter passed to @function when executed */
	address_space_t								*	addrspace;			/* the associated address space in which the thread runs */
	machine_stack_descriptor_t						stack_descriptor;	/* runtime stack details for the thread */
} __oca_thread_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const thread_t *const __class_Thread;	/* Generic abstract base class for threads */
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void thread_delete (thread_handle_t thread);
extern void thread_migrate_to_cpu (thread_handle_t thread, cpu_t* cpu);
extern status_t thread_set_exception_handling (thread_handle_t thread);

static inline const_string thread_name (const void* thread);
static inline __sys_thread_type_t thread_type (const void* thread);
static inline const_string thread_typename (const void* thread);
static inline reference_counter_t* thread_refcounter (const void* thread);
static inline object* thread_parent (const void* thread);
static inline void* thread_context_pointer (const void* thread);

static inline tid_t thread_tid (const void *const thread);
static inline tid_t tidof (thread_handle_t thread) { return thread_tid(thread); }

static inline thread_priority_t interrupt_to_thread_priority(interrupt_priority_t priority);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : thread_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a stopped thread and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to delete.
 * Return        : None.
 * Notes         : The thread to be deleted MUST be in a stopped state before deleting it.
 *******************************************************************************************************/

static inline void
thread_delete (thread_handle_t thread)
{
	debug_printf_function_trace("thread=%p", thread);
	object_delete(thread);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Utility functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const_string
thread_name (const void *const thread)
{
	return object_name(thread);
}

static inline __sys_thread_type_t
thread_type (const void *const thread)
{
	return __hal_to_thread(thread)->type;
}

static inline const_string
thread_typename (const void *const thread)
{
	function_precondition ( __object_is_thread(thread) );

	switch ( __hal_to_thread(thread)->type ) {
	case __sys_thread_type_KERNEL:	 return "kernel";
	case __sys_thread_type_INTERRUPT: return "interrupt";
	case __sys_thread_type_SYSTEM:	 return "system";
	case __sys_thread_type_DRIVER:	 return "driver";
	case __sys_thread_type_USER:		 return "user";
	}

	return NULL;
}

static inline reference_counter_t *
thread_refcounter (const void *const thread)
{
	return object_reference_counter(thread);
}

static inline object *
thread_parent (const void *const thread)
{
	return object_parent(thread);
}

static inline void *
thread_context_pointer (const void *const thread)
{
	return object_context_pointer(thread);
}

static inline tid_t
thread_tid (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->tid;
}

static inline tid_t
thread_set_tid (thread_handle_t thread, tid_t tid)
{
	function_precondition ( thread != NULL );
	upcast(thread_t,__class_Thread,thread)->tid = tid;
	return tid;
}

static inline cpu_t *
thread_get_cpu (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->cpu;
}

static inline status_t
thread_get_exit_status (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->exit_status;
}

static inline thread_execution_state_t
thread_state_of (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->state;
}

static inline void
thread_set_state (thread_handle_t thread, thread_execution_state_t state)
{
	function_precondition ( thread != NULL );
	upcast(thread_t,__class_Thread,thread)->state = state;
}

static inline thread_priority_t
thread_get_priority (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->priority;
}

static inline void
thread_set_priority (thread_handle_t thread, thread_priority_t priority)
{
	function_precondition ( thread != NULL );
	upcast(thread_t,__class_Thread,thread)->priority = priority;
}

static inline program_address_space_t *
thread_get_address_space (const void *const _thread)
{
	function_precondition ( _thread != NULL );
	const thread_t *const thread = upcast(thread_t,__class_Thread,_thread);
	return thread->address_space;
}

static inline program_address_space_t *
thread_set_address_space (void *const _thread, program_address_space_t *const new_addrspace)
{
	function_precondition ( _thread != NULL );

	thread_t *const thread = upcast(thread_t,__class_Thread,_thread);
	function_precondition ( thread != NULL );
	program_address_space_t *const old_addrspace = thread->address_space;

	thread->address_space = new_addrspace;

	return old_addrspace;
}

static inline thread_scheduler_context_t *
thread_get_scheduler_context (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->scheduling_context;
}

static inline thread_entry_function_t
thread_get_entry_function (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->entry_function;
}

static inline void *
thread_get_function_argument (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->context_argument;
}

static inline cpu_t *
thread_cpu (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->cpu;
}

static inline bitmap_t*
thread_get_cpu_affinity_mask (const void *const thread)
{
	function_precondition ( thread != NULL );
	return (bitmap_t*) &upcast(thread_t,__class_Thread,thread)->cpu_affinity_cpumask;
}

static inline void
thread_set_cpu_affinity_mask (thread_handle_t thread, const unsigned long* cpu_mask, int cpu_mask_len)
{
	function_precondition ( thread != NULL );
	bitmap_copy_from_bitmask(&upcast(thread_t,__class_Thread,thread)->cpu_affinity_cpumask, cpu_mask, cpu_mask_len);
}

static inline bitmap_t*
thread_get_cpu_allowed_mask (const void *const thread)
{
	function_precondition ( thread != NULL );
	return (bitmap_t*) &upcast(thread_t,__class_Thread,thread)->cpu_allowed_cpumask;
}

static inline void
thread_define_cpu_allowed_mask (thread_handle_t thread, const unsigned long* cpu_mask, int cpu_mask_len)
{
	function_precondition ( thread != NULL );
	bitmap_copy_from_bitmask(&upcast(thread_t,__class_Thread,thread)->cpu_allowed_cpumask, cpu_mask, cpu_mask_len);
}

static inline const void* thread_get_program_counter (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->program_counter;
}

static inline void thread_setup_stack (thread_handle_t thread, void *const stack)
{
	function_precondition ( thread != NULL );
	upcast(thread_t,__class_Thread,thread)->stackpointer = stack;
}

static inline void* thread_get_stackpointer (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->stackpointer;
}

static inline void* thread_get_stackframe (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->stack_descriptor.stack_pointer;
}

static inline size_t thread_get_stack_size (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->stack_size;
}

static inline private_memory_desc_t thread_get_tls (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->tls;
}

static inline const queue* thread_get_block_queue (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->block_queue;
}

static inline unsigned long thread_get_wait_chain_routine (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->wait_chain_routine_address;
}

static inline list_head_t(thread)* thread_get_childrens (const void *const thread)
{
	function_precondition ( thread != NULL );
//	return &upcast(thread_t,__class_Thread,thread)->childrens;
	return NULL;
}

static inline list_head_t(thread_t)* thread_get_siblings (const void *const thread)
{
	function_precondition ( thread != NULL );
//	return &upcast(thread_t,__class_Thread,thread)->siblings;
	return NULL;
}

static inline unsigned long long thread_get_context_switch_counter (const void *const _thread)
{
	function_precondition ( _thread != NULL );
	const thread_t *const thread = upcast(thread_t,__class_Thread,_thread);
	return thread->preemption_counter + thread->yielding_counter;
}

static inline unsigned long long thread_get_preemption_counter (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->preemption_counter;
}

static inline unsigned long long thread_get_yieding_counter (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->yielding_counter;
}

static inline unsigned long long thread_get_suspend_counter (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->suspension_counter;
}

static inline unsigned long long thread_get_wakeup_counter (const void *const thread)
{
	function_precondition ( thread != NULL );
	return upcast(thread_t,__class_Thread,thread)->wakeup_counter;
}

static inline thread_priority_t
interrupt_to_thread_priority(const interrupt_priority_t priority)
{
	assert ( (unsigned int)Thread_Priority_Highest <= (unsigned int)Interrupt_Priority_Highest );
	assert ( (unsigned int)Thread_Priority_Lowest >= (unsigned int)Interrupt_Priority_Lowest );

	return (unsigned int)priority % ((unsigned int)Interrupt_Priority_Lowest + 1);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_THREAD_H__ */
