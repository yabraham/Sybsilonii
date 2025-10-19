
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    dwrr_thread_scheduler.h                                                         **
 **  Description: This is the header of the Distributed Weighted Round-Robin (DWRR) scheduler.    **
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
#if !defined ( __SYBSILONII_SCHEDULERS_THREAD_DWRR_THREAD_SCHEDULER_H__ )
#define __SYBSILONII_SCHEDULERS_THREAD_DWRR_THREAD_SCHEDULER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <schedulers/thread/thread_scheduler_class.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <timer.h>
#include <classes/cpu.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct dwrr_thread_scheduler dwrr_thread_scheduler_t;

typedef unsigned long dwrr_timequantum_t;
typedef unsigned long dwrr_round_t;

typedef struct dwrr_thread_scheduler_config {
	const void	*	dwrrcfg_runqueue_class;
	const void	*	dwrrcfg_runqueue_conf;
} dwrr_thread_scheduler_config_t;

/*
 * dwrr_thread_scheduler - The DWRR thread scheduler.
 * --------------------------------------------------------------------------
 */
typedef struct dwrr_thread_scheduler {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const thread_scheduler_t _baseclass_;		/* dwrr_thread_scheduler : thread_scheduler (dwrr_thread_scheduler is a thread_scheduler) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	dwrr_thread_scheduler_config_t	config;		/* the configuration base */

	scheduler_runqueue_t		*	active_roundq;				/* reference to the actual active round queue */
	scheduler_runqueue_t		*	expired_roundq;			/* reference to the actual expired round queue */

	dwrr_round_t					current_round;				/* current round for this runqueue (i.e. this CPU) */

} dwrr_thread_scheduler_t;

#define __sched_to_dwrr_thread_scheduler(_sched)	upcast(dwrr_thread_scheduler_t,__class_DWRRThreadScheduler,(_sched))
#define __object_is_dwrr_thread_scheduler(_obj)		(dynamic_cast(dwrr_thread_scheduler_t,__class_DWRRThreadScheduler,(_obj)) != NULL)

typedef struct __oca_dwrr_thread_scheduler_construction_arguments {
	__oca_thread_scheduler_construction_arguments_t	tsca;
} __oca_dwrr_thread_scheduler_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const thread_scheduler_t *const DWRR_Thread_Scheduler;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline dwrr_thread_scheduler_t* dwrr_thread_scheduler_allocate
	(const_string name, const memory_allocator_t* A, const dwrr_thread_scheduler_config_t* config, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline dwrr_thread_scheduler_t* dwrr_thread_scheduler_initialize
	(dwrr_thread_scheduler_t* scheduler, const_string name, const dwrr_thread_scheduler_config_t* config, void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dwrr_thread_scheduler_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dwrr_thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline dwrr_thread_scheduler_t *
dwrr_thread_scheduler_allocate (const_string name, const memory_allocator_t *const A, const dwrr_thread_scheduler_config_t* config,
										  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,allocator=%p,config=%p,parent=%p,cookie=%p", name, A, config, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dwrr_thread_scheduler_construction_arguments_t dwrr_tsca = {
		.tsca = {
			.sca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.configuration = config,
			},
		},
	};

	return new (DWRR_Thread_Scheduler, A, &status, &dwrr_tsca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dwrr_thread_scheduler_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created dwrr_thread_scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline dwrr_thread_scheduler_t*
dwrr_thread_scheduler_initialize (dwrr_thread_scheduler_t* scheduler, const_string name, const dwrr_thread_scheduler_config_t* config,
											 void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("scheduler=%p,name=%p,config=%p,parent=%p,cookie=%p", scheduler, name, config, parent, cookie);

	function_precondition ( scheduler != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_dwrr_thread_scheduler_construction_arguments_t dwrr_tsca = {
		.tsca = {
			.sca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
				.configuration = config,
			},
		},
	};

	return init (scheduler, DWRR_Thread_Scheduler, &status, &dwrr_tsca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dwrr_thread_scheduler_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a DWRR thread scheduler releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @dwrr_scheduler - The DWRR thread scheduler object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
dwrr_thread_scheduler_delete (dwrr_thread_scheduler_t *const dwrr_scheduler)
{
	debug_printf_function_trace("dwrr_scheduler=%p", (void*)dwrr_scheduler);
	thread_scheduler_delete(dwrr_scheduler);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dwrr_thread_scheduler_flush.
 * -----------------------------------------------------------------------------------------------------
 * Description   : Remove all threads from the given DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Q - The dwrr_thread_scheduler whose members are to be completely removed.
 * Return        : None.
 *******************************************************************************************************/

extern void dwrr_thread_scheduler_flush (dwrr_thread_scheduler_t* dwrr_scheduler);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : dwrr_thread_scheduler_name
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return the name of the given DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @dwrr_scheduler - The dwrr_thread_scheduler object to return the name of.
 * Return        : Pointer to the read-only string in the containers namespace holding the name of
 *                 the given dwrr_thread_scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The function returns a point to the internal name string representation and
 *                 therefore should not be released (freed).
 *******************************************************************************************************/

extern const_string dwrr_thread_scheduler_name (const dwrr_thread_scheduler_t* dwrr_scheduler);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULERS_THREAD_DWRR_THREAD_SCHEDULER_H__ */
