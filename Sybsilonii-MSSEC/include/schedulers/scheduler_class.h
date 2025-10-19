
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler_class.h                                                               **
 **  Description: This is the abstract base class of the CPU scheduler classes.                   **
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
#if !defined ( __SYBSILONII_SCHEDULERS_SCHEDULER_CLASS_H__ )
#define __SYBSILONII_SCHEDULERS_SCHEDULER_CLASS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <runtime-type-system.h>
#include <timer.h>
#include <classes/cpu.h>
#include <classes/thread.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <context-switch.h>
#include <syslogger.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct scheduler scheduler_t;

/* per-thread information used by the thread scheduler. */
typedef struct scheduler_context scheduler_context_t;

typedef struct scheduler {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;	/* scheduler : object (scheduler is an object) */

} scheduler_t;

#define __hal_to_scheduler(_sched)	upcast(scheduler_t,__class_Scheduler,(_sched))
#define __object_is_scheduler(_obj)	(dynamic_cast(object_t,__class_Scheduler,(_obj)) != NULL)

typedef struct __oca_scheduler_construction_arguments {
	__oca_object_construction_arguments_t		oca;
	const void										*	configuration;
} __oca_scheduler_construction_arguments_t;

/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */
extern const scheduler_t *const __class_Scheduler;
/* ------------------------------------------------------------------------------------------- ░░░▒▒▓█ */

extern const status_t __subsys_Scheduler_Status_NoRunnableThreads;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline scheduler_t* scheduler_allocate
	(const void* type, const_string name, const void* config, const memory_allocator_t* A, status_t* status OPTIONAL,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline scheduler_t* scheduler_initialize
	(scheduler_t* scheduler, const void* type, const void* config, status_t* status OPTIONAL, const_string name,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline void scheduler_delete (void *const scheduler);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Allocate a new @class thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *               : @type - The class of the requested thread scheduler.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline scheduler_t*
scheduler_allocate (const void *const type, const_string name, const void *const config, const memory_allocator_t *const A,
						  status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("type=%p,name=%p,config=%p,allocator=%p,status=%p,parent=%p,cookie=%p",
										 type, name, config, A, status, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );

	__oca_scheduler_construction_arguments_t sca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.configuration = config,
	};

	return new (type, A, status, &sca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a pre-allocated DWRR thread scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new queue to create in the containers namespace.
 *               : @type - The class of the requested thread scheduler.
 *                 @A    - The memory allocator to use for allocation and re-allocation.
 * Return        : The newly created scheduler object or NULL in case of insufficient
 *                 allocator's space.
 *******************************************************************************************************/

static inline scheduler_t*
scheduler_initialize (scheduler_t* scheduler, const void* const type, const void *const config, status_t* status OPTIONAL, const_string name,
									  void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("scheduler=%p,type=%p,config=%p,status=%p,name=%p,parent=%p,cookie=%p",
										 scheduler, type, config, status, name, parent, cookie);

	function_precondition ( type != NULL );
	function_precondition ( scheduler != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_scheduler_construction_arguments_t sca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
		.configuration = config,
	};

	return init (scheduler, type, status, &sca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a DWRR thread scheduler releasing all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The DWRR thread scheduler object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
scheduler_delete (void *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	object_delete(scheduler);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const void*
scheduler_type_of (const void *const scheduler)
{
	return object_type_of(scheduler);
}

static inline const_string
scheduler_name (const void *const scheduler)
{
	return object_name(scheduler);
}

static inline const reference_counter_t*
scheduler_refcounter (const void *const scheduler)
{
	return object_reference_counter(scheduler);
}

static inline const void*
scheduler_parent (const void *const scheduler)
{
	return object_parent(scheduler);
}

static inline void*
scheduler_context_pointer (const void *const scheduler)
{
	return object_context_pointer(scheduler);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULERS_SCHEDULER_CLASS_H__ */
