
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    interrupt_scheduler.h                                                           **
 **  Description: This is the abstract base class of the interrupt scheduler classes.             **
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
#if !defined ( __SYBSILONII_SCHEDULERS_INTERRUPT_SCHEDULER_H__ )
#define __SYBSILONII_SCHEDULERS_INTERRUPT_SCHEDULER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <runtime-type-system.h>
#include <timer.h>
#include <classes/cpu.h>
#include <classes/interrupt.h>
#include <schedulers/scheduler_class.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <context-switch.h>
#include <syslogger.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct interrupt_scheduler interrupt_scheduler_t;

/* per-interrupt information used by the interrupt scheduler. */
typedef struct interrupt_scheduler_context interrupt_scheduler_context_t;

typedef enum {
	Schedinterrupt_Status_X_AlreadyAttachedRunqueue		= 1,
	Schedinterrupt_Status_X_AlreadyAttachedCPU			= 2,
} interrupt_scheduler_status_code_t;

typedef struct interrupt_scheduler {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const scheduler_t _baseclass_;	/* interrupt_scheduler : scheduler (interrupt_scheduler is a scheduler) */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

	/* pick the next interrupt handler to be dispatched (executed) on the attached cpu @attached_cpu */
	status_t	(*const dispatch_next_handler)	(interrupt_scheduler_t* scheduler);

	/* attach to/detach a runqueue */
	status_t	(*const attach_runqueue)	(interrupt_scheduler_t* scheduler, scheduler_runqueue_t* runqueue);
	status_t	(*const detach_runqueue)	(interrupt_scheduler_t* scheduler);

} interrupt_scheduler_t;

#define __sched_to_interrupt_scheduler(_sched)	upcast(interrupt_scheduler_t,__class_InterruptScheduler,(_sched))
#define __ooc_is_interrupt_scheduler(_obj)		(dynamic_cast(object_t,__class_InterruptScheduler,(_obj)) != NULL)

typedef struct __oca_interrupt_scheduler_construction_arguments {
	__oca_scheduler_construction_arguments_t	sca;
} __oca_interrupt_scheduler_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const interrupt_scheduler_t *const __class_InterruptScheduler;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline interrupt_scheduler_t* interrupt_scheduler_allocate
	(const void* type, const_string name, const memory_allocator_t* A, status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline interrupt_scheduler_t* interrupt_scheduler_initialize
	(interrupt_scheduler_t* scheduler, const void* type, status_t* status OPTIONAL, const_string name, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void interrupt_scheduler_delete (void *const scheduler);

static inline status_t interrupt_scheduler_attach_cpu (void* _scheduler, void* _cpu);
static inline status_t interrupt_scheduler_detach_cpu (void* scheduler);
static inline cpu_t* interrupt_scheduler_get_attached_cpu (const void* scheduler);

static inline status_t interrupt_scheduler_attach_runqueue (void* scheduler, void* runqueue);
static inline status_t interrupt_scheduler_detach_runqueue (void* scheduler);
static inline scheduler_runqueue_t* interrupt_scheduler_get_runqueue (const void* runqueue);

static inline status_t interrupt_scheduler_dispatch_next_handler (void* scheduler);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t	__interrupt_scheduler_attach_cpu (interrupt_scheduler_t* scheduler, cpu_t* cpu);
static inline status_t	__interrupt_scheduler_detach_cpu (interrupt_scheduler_t* scheduler);
static inline cpu_t*		__interrupt_scheduler_get_attached_cpu (const interrupt_scheduler_t* scheduler);

static inline status_t __interrupt_scheduler_attach_runqueue (interrupt_scheduler_t* scheduler, scheduler_runqueue_t* runqueue);
static inline status_t __interrupt_scheduler_detach_runqueue (interrupt_scheduler_t* scheduler);
static inline scheduler_runqueue_t* __interrupt_scheduler_get_runqueue (const interrupt_scheduler_t* runqueue);

static inline status_t __interrupt_scheduler_dispatch_next_handler (interrupt_scheduler_t* scheduler);

extern void interrupt_schedule(void);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_scheduler_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new @class interrupt scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *               : @type - The class of the requested interrupt scheduler.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created interrupt_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline interrupt_scheduler_t*
interrupt_scheduler_allocate (const void *const type, const_string name, const memory_allocator_t *const A, status_t* status OPTIONAL,
									void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("type=%p, name=%p,allocator=%p,status=%p,parent=%p,cookie=%p",
										 type, name, A, status, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	__oca_interrupt_scheduler_construction_arguments_t isca = {
		.sca = {
				.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (type, A, status, &isca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_scheduler_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated DWRR interrupt scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *               : @type - The class of the requested interrupt scheduler.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created interrupt_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline interrupt_scheduler_t*
interrupt_scheduler_initialize (interrupt_scheduler_t* scheduler, const void* const type, status_t* status OPTIONAL, const_string name,
									  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("scheduler=%p,type=%p,status=%p,name=%p,parent=%p,cookie=%p",
										 scheduler, type, status, name, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( scheduler != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_interrupt_scheduler_construction_arguments_t isca = {
		.sca = {
				.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (scheduler, type, status, &isca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_scheduler_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a DWRR interrupt scheduler releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The DWRR interrupt scheduler object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
interrupt_scheduler_delete (void *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	object_delete(scheduler);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __interrupt_scheduler_attach_cpu
 * Description   : Ask the interrupt scheduler @scheduler to attach to a given CPU.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to attached to the cpu @cpu (see below).
 *                 @cpu       - The cpu to attach to.
 *****************************************************************************************************************/

static inline status_t
__interrupt_scheduler_attach_cpu (interrupt_scheduler_t *const scheduler, cpu_t* cpu)
{
	debug_printf_function_trace("scheduler=%p,cpu=%p", scheduler, cpu);

	function_precondition ( scheduler != NULL );
	function_precondition ( cpu != NULL );

	if ( unlikely ( cpu->scheduler != NULL ) ) {
   	define_function_error(Schedinterrupt_Status_X_AlreadyAttachedCPU, "The interrupt scheduler is already attached to a CPU");
   	return function_error_reference(Schedinterrupt_Status_X_AlreadyAttachedCPU);
	}

	scheduler->cpu	= cpu;
	cpu->interrupt_scheduler = scheduler;

	memory_barrier(memory,write);

	object_increment_reference_counter(cpu);
	object_increment_reference_counter(scheduler);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __interrupt_scheduler_detach_cpu
 * Description   : Ask the interrupt scheduler @scheduler to detach itself from its CPU.
 * Parameters    : @scheduler - The scheduler to detach its cpu.
 *****************************************************************************************************************/

static inline status_t
__interrupt_scheduler_detach_cpu (interrupt_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );

	cpu_t *const cpu = scheduler->cpu;

	if ( likely ( scheduler->cpu != NULL ) )
		scheduler->cpu->scheduler = NULL;
	scheduler->cpu = NULL;

	memory_barrier(memory,write);

	object_decrement_reference_counter(scheduler);
	object_decrement_reference_counter(cpu);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __interrupt_scheduler_get_attached_cpu
 * Description   : Return the CPU that the interrupt scheduler @scheduler is attached to.
 * Parameters    : @scheduler - The scheduler that the attached CPU should be returned.
 *****************************************************************************************************************/

static inline cpu_t*
__interrupt_scheduler_get_attached_cpu (const interrupt_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	function_precondition ( scheduler != NULL );
	return scheduler->cpu;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __interrupt_scheduler_attach_runqueue
 * Description   : Ask the interrupt scheduler @scheduler to attach to a given runqueue.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to attached to the cpu @cpu (see below).
 *                 @runqueue  - The runqueue to attach to.
 *****************************************************************************************************************/

static inline status_t
__interrupt_scheduler_attach_runqueue (interrupt_scheduler_t *const scheduler, scheduler_runqueue_t *const runqueue)
{
	debug_printf_function_trace("scheduler=%p,runqueue=%p", scheduler, runqueue);

	function_precondition ( scheduler != NULL );
	function_precondition ( runqueue != NULL );

	if ( unlikely ( scheduler->runqueue != NULL ) ) {
   	define_function_error(Schedinterrupt_Status_X_AlreadyAttachedRunqueue, "The interrupt scheduler is already attached to a runqueue");
   	return function_error_reference(Schedinterrupt_Status_X_AlreadyAttachedRunqueue);
	}

	/* runqueue can be referenced by at most single CPU and a signle interrupt scheduler */
	function_precondition (
			reference_counter_value(object_reference_counter(runqueue)) == 1
		|| reference_counter_value(object_reference_counter(runqueue)) == 2 );


	object_increment_reference_counter(runqueue);
	object_increment_reference_counter(scheduler);

	runqueue->scheduler = scheduler;

	/* runqueue can be referenced by at most single CPU and a signle interrupt scheduler */
	function_postcondition (
			reference_counter_value(object_reference_counter(runqueue)) == 2
		|| reference_counter_value(object_reference_counter(runqueue)) == 3 );

	return scheduler->attach_runqueue != NULL
		? scheduler->attach_runqueue(scheduler, runqueue)
		: SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __interrupt_scheduler_detach_runqueue
 * Description   : Ask the interrupt scheduler @scheduler to detach itself from its runqueue.
 * Parameters    : @scheduler - The scheduler to detach its runqueue.
 *****************************************************************************************************************/

static inline status_t
__interrupt_scheduler_detach_runqueue (interrupt_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );

	scheduler_runqueue_t *const runqueue = scheduler->runqueue;

	if ( likely ( scheduler->runqueue != NULL ) )
		scheduler->runqueue->scheduler = NULL;
	scheduler->runqueue = NULL;

	memory_barrier(memory,write);

	object_decrement_reference_counter(scheduler);
	object_decrement_reference_counter(runqueue);

	/* runqueue can be referenced by at most single CPU and a signle interrupt scheduler */
	function_postcondition (
			reference_counter_value(object_reference_counter(runqueue)) == 1
		|| reference_counter_value(object_reference_counter(runqueue)) == 2 );

	return scheduler->detach_runqueue != NULL
		? scheduler->detach_runqueue(scheduler)
		: SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __interrupt_scheduler_get_runqueue
 * Description   : Return the runqueue that the interrupt scheduler @scheduler is attached to.
 * Parameters    : @scheduler - The scheduler that the attached runqueue should be returned.
 *****************************************************************************************************************/

static inline scheduler_runqueue_t*
__interrupt_scheduler_get_runqueue (const interrupt_scheduler_t* scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	function_precondition ( scheduler != NULL );
	return scheduler->runqueue;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __interrupt_scheduler_dispatch_next_handler
 * -----------------------------------------------------------------------------------------------------------------
 * Description   : Pick the next interrupt handler to be executed by following the underlying interrupt scheduling
 *                 algorithm and the attached runqueue's dequeuing algorithm.
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to use to dispatch an interrupt handler.
 *******************************************************************************************************************/

static inline status_t
__interrupt_scheduler_dispatch_next_interrupt (interrupt_scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);

	function_precondition ( scheduler != NULL );
	function_precondition ( scheduler->dispatch_next_interrupt != NULL );

	return scheduler->dispatch_next_handler(scheduler);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
interrupt_scheduler_attach_cpu (void* _scheduler, void* _cpu)
{
	function_precondition ( _scheduler != NULL );
	function_precondition ( _cpu != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	cpu_t *const cpu = upcast(cpu_t,__class_CPU,_cpu);

	function_precondition ( scheduler != NULL );
	function_precondition ( cpu != NULL );

	return __interrupt_scheduler_attach_cpu(scheduler, cpu);
}

static inline status_t
interrupt_scheduler_detach_cpu (void* _scheduler)
{
	function_precondition ( _scheduler != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __interrupt_scheduler_detach_cpu(scheduler);
}

static inline cpu_t*
interrupt_scheduler_get_attached_cpu (const void* _scheduler)
{
	function_precondition ( _scheduler != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __interrupt_scheduler_get_attached_cpu(scheduler);
}

static inline status_t
interrupt_scheduler_attach_runqueue (void* _scheduler, void* _runqueue)
{
	function_precondition ( _scheduler != NULL );
	function_precondition ( _runqueue != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	scheduler_runqueue_t *const runqueue = upcast(scheduler_runqueue_t,__class_SchedulerRunqueue,_runqueue);

	function_precondition ( scheduler != NULL );
	function_precondition ( runqueue != NULL );

	return __interrupt_scheduler_attach_runqueue(scheduler, runqueue);
}

static inline status_t
interrupt_scheduler_detach_runqueue (void* _scheduler)
{
	function_precondition ( _scheduler != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __interrupt_scheduler_detach_runqueue(scheduler);
}

static inline scheduler_runqueue_t *
interrupt_scheduler_get_runqueue (const void* _scheduler)
{
	function_precondition ( _scheduler != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __interrupt_scheduler_get_runqueue(scheduler);
}

static inline status_t
interrupt_scheduler_dispatch_next_handler (void* _scheduler)
{
	function_precondition ( _scheduler != NULL );

	interrupt_scheduler_t *const scheduler = upcast(interrupt_scheduler_t,__class_InterruptScheduler,_scheduler);
	function_precondition ( scheduler != NULL );

	return __interrupt_scheduler_dispatch_next_handler(scheduler);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const void*
interrupt_scheduler_type_of (const void *const interrupt_scheduler)
{
	return object_type_of(interrupt_scheduler);
}

static inline const_string
interrupt_scheduler_name (const void *const interrupt_scheduler)
{
	return object_name(interrupt_scheduler);
}

static inline const reference_counter_t*
interrupt_scheduler_refcounter (const void *const interrupt_scheduler)
{
	return object_reference_counter(interrupt_scheduler);
}

static inline const void*
interrupt_scheduler_parent (const void *const interrupt_scheduler)
{
	return object_parent(interrupt_scheduler);
}

static inline void*
interrupt_scheduler_context_pointer (const void *const interrupt_scheduler)
{
	return object_context_pointer(interrupt_scheduler);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULERS_INTERRUPT_SCHEDULER_H__ */
