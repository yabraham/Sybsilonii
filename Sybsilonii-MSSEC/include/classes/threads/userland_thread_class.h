
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    classes/threads/userland_thread.h                                               **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_USERLAND_THREAD_H__ )
#define __SYBSILONII_HAL_CLASSES_USERLAND_THREAD_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <runtime-type-system.h>
#include <machine.h>
#include <cache.h>
#include <classes/cpu.h>
#include <classes/thread.h>
#include <classes/threads/userland_thread_class.h>
#include <machine/execution_contexts/userland_execution_context.h>
#include <memory-management/address_spaces/program/userland_address_space.h>
#include <kernel/stack.h>
#include <memory-management.h>
#include <library/containers/list.h>
#include <library/containers/queue.h>
#include <library/bitmap.h>
#include <architecture/machine/thread.h>
#include <assertion.h>

/* ------------------------------------------------------------------------------------------------- */

#ifndef __mm_userland_thread_class_Alignment
#	ifdef __mm_thread_class_Alignment
#		define __mm_userland_thread_class_Alignment	__mm_thread_class_Alignment
#	elif defined __cacheline_aligned
#		define __mm_userland_thread_class_Alignment	__cacheline_aligned
#	else
#		error Either define the CPU object class alignment (__mm_thread_class_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#endif /* __mm_thread_class_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Userland thread is a userspace mode thread with and is the most limited
 * thread in the system in terms of system priviliges and control. It is also
 * the most fat thread in the systems because of its relatively big context
 * that it carries.
 */
typedef struct userland_thread {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const thread_t __mm_userland_thread_class_Alignment _baseclass_;		/* userland_thread : thread (userland_thread is a thread) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	userland_execution_context_t	execution_context;	/* machine context (e.g. registers, stack, etc.) */

} userland_thread_t;

#define __hal_to_userland_thread(_obj)		(upcast(userland_thread_t,__class_UserlandThread,(_obj)))
#define __object_is_userland_thread(_obj)	(dynamic_cast(userland_thread_t,__class_UserlandThread,(_obj)) != NULL)

typedef struct __oca_userland_thread_construction_arguments {
	__oca_thread_construction_arguments_t	thr_oca;
	machine_stack_descriptor_t					syscalls_stack_descriptor;
} __oca_userland_thread_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const userland_thread_t *const __class_UserlandThread;	/* Userspace application thread */
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline thread_handle_t userland_thread_allocate
	(const_string name, const memory_allocator_t *const A, userland_address_space_t* addrspace, void* parent OPTIONAL, void* cookie OPTIONAL,
	 thread_entry_function_t entry_function, void* context, machine_stack_descriptor_t stack, machine_stack_descriptor_t syscalls_stack, thread_priority_t priority);

static inline thread_handle_t userland_thread_initialize
	(userland_thread_t* thread, const_string name, userland_address_space_t* addrspace, void* parent OPTIONAL, void* cookie OPTIONAL,
	 thread_entry_function_t entry_function, void* context, machine_stack_descriptor_t stack, machine_stack_descriptor_t syscalls_stack, thread_priority_t priority);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : userland_thread_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new userland thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name            - The name of the new system thread to create.
 *                 @entry_function  - The entry point (function) for the thread.
 *                 @param           - User-defined parameter that will be passed to @entry_function upon
 *                                    executing the userland thread.
 *                 @priority        - The priority to assign to the newly created thread.
 * Return        : The newly created system thread or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline thread_handle_t
userland_thread_allocate (const_string name, const memory_allocator_t *const A, userland_address_space_t *const addrspace, void* parent OPTIONAL, void* cookie OPTIONAL,
								  thread_entry_function_t entry_function, void* context, machine_stack_descriptor_t stack, machine_stack_descriptor_t syscalls_stack, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,allocator=%p,addrspace=%p,parent=%p,cookie=%p,entry_function=%p,context=%p,stack=%p,syscalls_stack=%p,priority=%d",
		name, A, addrspace, parent, cookie, entry_function, context, stack.stack_pointer, syscalls_stack.stack_pointer, priority);

	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( entry_function != NULL );
	function_precondition ( stack.stack_pointer != NULL );
	function_precondition ( stack.stack_size > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_userland_thread_construction_arguments_t user_throca = {
		.thr_oca = {
			.oca = {
				.name = name, /* thread name */
				.parent = parent,	/* thread owner */
				.cookie = cookie,
			},
			.function			= entry_function,	/* entry point function */
			.context				= context,	/* function context param */
			.addrspace			= __mm_to_addrspace(addrspace),
			.stack_descriptor	= stack,	/* runtime stack descriptor */
			.priority			= priority,
		},
		.syscalls_stack_descriptor = syscalls_stack,
	};

	userland_thread_t *const usr_thread = new (__class_UserlandThread, A, &status, &user_throca);

	if ( likely ( usr_thread != NULL && status == SUCCESS ) )
		status = initiate(usr_thread);

	return ( likely ( usr_thread != NULL && status == SUCCESS ) ) ? usr_thread : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : userland_thread_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize an userland thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name            - The name of the new system thread to create.
 *                 @entry_function  - The entry point (function) for the thread.
 *                 @param           - User-defined parameter that will be passed to @entry_function upon
 *                                    executing the userland thread.
 *                 @priority        - The priority to assign to the newly created thread.
 * Return        : The newly created system thread or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline thread_handle_t
userland_thread_initialize (userland_thread_t* thread, const_string name, userland_address_space_t *const addrspace, void* parent OPTIONAL, void* cookie OPTIONAL,
									 thread_entry_function_t entry_function, void* context, machine_stack_descriptor_t stack, machine_stack_descriptor_t syscalls_stack, thread_priority_t priority)
{
	debug_printf_function_trace("thread=%p,name=%p,addrspace=%p,parent=%p,cookie=%p,entry_function=%p,param=%p,stack=%p,syscalls_stack=%p,priority=%d",
		thread, name, addrspace, parent, cookie, entry_function, context, stack.stack_pointer, syscalls_stack.stack_pointer, priority);

	function_precondition ( thread != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( entry_function != NULL );
	function_precondition ( stack.stack_pointer != NULL );
	function_precondition ( stack.stack_size > 0 );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_userland_thread_construction_arguments_t user_throca = {
		.thr_oca = {
			.oca = {
				.name = name, /* thread name */
				.parent = parent,	/* thread owner */
				.cookie = cookie,
			},
			.function			= entry_function,	/* entry point function */
			.context				= context,	/* function context param */
			.addrspace			= __mm_to_addrspace(addrspace),
			.stack_descriptor	= stack,	/* runtime stack descriptor */
			.priority			= priority,
		},
		.syscalls_stack_descriptor = syscalls_stack,
	};

	userland_thread_t *const usr_thread = init (thread, __class_UserlandThread, &status, &user_throca);

	if ( likely ( usr_thread != NULL && status == SUCCESS ) )
		status = initiate(usr_thread);

	return ( likely ( usr_thread != NULL && status == SUCCESS ) ) ? usr_thread : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_USERLAND_THREAD_H__ */
