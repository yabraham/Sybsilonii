
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    thread_management/system.c                                                      **
 **  Description: System thread management.                                                       **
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
#include <thread.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <system/thread.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/kernel_page_table_allocators.h>
#include <system/physmemzones.h>
#include <schedulers/thread_schedulers.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Macros and preprocessor symbols  |                                                          //
 //  V                                   V                                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * ---------------------------------------------------------------------------------------
 * Default system stack size
 */
#ifdef CONFIG_SYSTEM_THREAD_STACK_SIZE_NR_PAGES
#	define STACK_NR_PAGES		(PAGE_SIZE * CONFIG_SYSTEM_THREAD_STACK_SIZE_NR_PAGES)
#else /* !CONFIG_SYSTEM_THREAD_STACK_SIZE_NR_PAGES */
#	define STACK_NR_PAGES		1
#endif /* CONFIG_SYSTEM_THREAD_STACK_SIZE_NR_PAGES */

/*
 * ---------------------------------------------------------------------------------------
 * Default system stack alignment
 */
#ifdef CONFIG_SYSTEM_THREAD_STACK_ALIGNMENT_NR_PAGES
#	define STACK_ALIGNMENT		(PAGE_SIZE * CONFIG_SYSTEM_THREAD_STACK_ALIGNMENT_NR_PAGES)
#else /* !CONFIG_SYSTEM_THREAD_STACK_ALIGNMENT_NR_PAGES */
#	define STACK_ALIGNMENT		PAGE_SIZE
#endif /* CONFIG_SYSTEM_THREAD_STACK_ALIGNMENT_NR_PAGES */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __create_system_thread
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a system thread and add it to the CPU runqueue. The caller or the CPU thread
 *                 scheduler are responsible for actually executing it. However, it is discourage for
 *                 the caller to directly execute the thread. This is best left to the CPU scheduler.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new thread. If NULL a default name will be given.
 *                 @function   - The thread entry function that will be called on thread execution.
 *                 @scheduler  - The thread scheduler that will dictate the scheduling policy of this
 *                               system thread's execution (unless changed).
 *                 @context    - The argument that will be passed as parameter to @function as if called
 *                               directly as @function(@context).
 *                 @stack      - The stack descriptor that describe the runtime stack to be assigned to
 *                               the new thread. If NULL a stack will be created for it.
 *                 @priority   - The priority of the new thread.
 *                 @parent_obj - The parent object of the new thread (can be NULL).
 * Return        : A system thread object is successfull, otherwise NULL.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : Refrain from directly execute the new thread. The thread will be executed by the
 *                 CPU thread scheduler whenever it decides (considering its priority.) according to
 *                 the scheduler's policy.
 *************************************************************************************************************/

extern system_thread_t *
__create_system_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void* context,
									  const memory_allocator_t* memory_allocator, machine_stack_descriptor_t stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,memory_allocator=%p,stack_desc=%p,priority=%d",
		name, function, scheduler, context, memory_allocator, stack_desc, priority);

	function_precondition ( function != NULL );
	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( stack_desc.stack_pointer != NULL );
	function_precondition ( stack_desc.stack_size > 0 );

	/* Create a new system thread from the threads pool cache. */
	system_thread_t* sys_thread = __objpool_allocate_system_thread();

	if ( unlikely ( sys_thread == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	if ( name == NULL || name[0] == '\0' ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (the system thread's name must be valid)");
		return _MkError(function_error_reference(Status_Code_ERROR_Invalid_Argument));
	}

	system_address_space_t *const sys_addrspace =
		system_address_space_allocate(name, __KERNEL_ASID, memory_allocator, __sys_page_table_allocator, __sys_current_cpu, NULL);

	if ( unlikely ( sys_addrspace == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	/* Initialize the new system thread. */
	sys_thread = system_thread_initialize(sys_thread, name, sys_addrspace, /*parent object*/ __sys_current_cpu, /*cookie*/ NULL,
													  /*entry point*/ function, context, stack_desc, priority);

	if ( unlikely ( sys_thread == NULL || _isError(sys_thread) ) ) {
		__objpool_free_system_thread(sys_thread);
		return (sys_thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : sys_thread;
	}

	upcast(thread_t,__class_Thread,sys_thread)->scheduler = scheduler;

	function_postcondition ( typeid(sys_thread) == __class_SystemThread );

	return sys_thread;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __create_and_execute_system_thread
 * Description   : Same as `__create_system_thread' function but the thread is executed immediately
 *                 after its creation.
 **********************************************************************************************************/

extern system_thread_t *
__create_and_execute_system_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void* context,
												const memory_allocator_t *const memory_allocator, machine_stack_descriptor_t stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,memory_allocator=%p,stack_desc=%p,priority=%d",
		name, function, scheduler, context, memory_allocator, stack_desc, priority);

	system_thread_t* thread =
		__create_system_thread(name, function, scheduler, context, memory_allocator, stack_desc, priority);

	if ( unlikely ( thread == NULL || _isError(thread) ) )
		return (thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : create_system_thread
 * Description   : A shorter version of the `__create_system_thread' with some defaults parameters.
 * Return        : A system thread object is successfull, otherwise NULL.
 ***********************************************************************************************************/

extern system_thread_t *
create_system_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void* context, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,priority=%d", name, function, scheduler, context, priority);

	mm_page_t *const stack = __mm_page_zallocate_pageblk(__sys_mm_physmemzone_normal, STACK_NR_PAGES);

	if ( unlikely ( stack == NULL || _isError(stack) ) )
		return (stack == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : stack;

	const machine_stack_descriptor_t stack_desc = {
		.stack_pointer				= mm_page_virtual_address(stack),
		.stack_physical_address	= mm_page_physical_address(stack),
		.stack_size					= STACK_NR_PAGES * PAGE_SIZE,
		.stack_page_descriptor	= stack,
	};

	return __create_system_thread(name, function, scheduler, context, __sys_kmem, stack_desc, priority);
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : create_and_execute_system_thread
 * Description   : A shorter version of the `__create_and_execute_system_thread' with some defaults parameters.
 * Return        : A system thread object is successfull, otherwise NULL.
 **********************************************************************************************************************/

extern system_thread_t *
create_and_execute_system_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void* context,
											 thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,priority=%d", name, function, scheduler, context, priority);

	system_thread_t* thread = create_system_thread(name, function, scheduler, context, priority);

	if ( unlikely ( thread == NULL || _isError(thread) ) )
		return (thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
