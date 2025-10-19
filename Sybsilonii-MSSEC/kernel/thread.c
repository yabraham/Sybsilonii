
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/thread.c                                                                 **
 **  Description: Kernel thread management.                                                       **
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
#include <kernel/objects.h>
#include <time/timerqueue.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <machine/interrupt_handling.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_objects_pools.h>
#include <system/physmemzones.h>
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
 * Default kernel stack size
 */
#ifdef CONFIG_KERNEL_THREAD_STACK_SIZE_NR_PAGES
#	define STACK_NR_PAGES		CONFIG_KERNEL_THREAD_STACK_SIZE_NR_PAGES
#else /* !CONFIG_KERNEL_THREAD_STACK_SIZE_NR_PAGES */
#	define STACK_NR_PAGES		1
#endif /* CONFIG_KERNEL_THREAD_STACK_SIZE_NR_PAGES */

/*
 * ---------------------------------------------------------------------------------------
 * Default system stack alignment
 */
#ifdef CONFIG_KERNEL_THREAD_STACK_ALIGNMENT_NR_PAGES
#	define STACK_ALIGNMENT		(PAGE_SIZE * CONFIG_KERNEL_THREAD_STACK_ALIGNMENT_NR_PAGES)
#else /* !CONFIG_KERNEL_THREAD_STACK_ALIGNMENT_NR_PAGES */
#	define STACK_ALIGNMENT		PAGE_SIZE
#endif /* CONFIG_KERNEL_THREAD_STACK_ALIGNMENT_NR_PAGES */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __create_kernel_thread
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a kernel thread and add it to the CPU runqueue. The caller or the CPU thread
 *                 scheduler are responsible for actually executing it. However, it is discourage for
 *                 the caller to directly execute the thread. This is best left to the CPU scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new thread. If NULL a default name will be given.
 *                 @function   - The thread entry function that will be called on thread execution.
 *                 @scheduler  - The thread scheduler that will dictate the scheduling policy of this
 *                               kernel thread's execution (unless changed).
 *                 @context    - The argument that will be passed as parameter to @function as if called
 *                               directly as @function(@context).
 *                 @stack      - The stack descriptor that describe the runtime stack to be assigned to
 *                               the new thread. If NULL a stack will be created for it.
 *                 @priority   - The priority of the new thread.
 *                 @parent_obj - The parent object of the new thread (can be NULL).
 * Return        : A kernel thread object is successfull, otherwise NULL.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Refrain from directly execute the new thread. The thread will be executed by the
 *                 CPU thread scheduler whenever it decides (considering its priority.) according to
 *                 the scheduler's policy.
 *******************************************************************************************************/

extern kernel_thread_t *
__create_kernel_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void *const context,
								const memory_allocator_t* memory_allocator, machine_stack_descriptor_t stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,memory_allocator=%p,stack_desc=%p,priority=%d",
										 name, function, scheduler, context, memory_allocator, &stack_desc, priority);

	function_precondition ( function != NULL );
	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( stack_desc.stack_pointer != NULL );
	function_precondition ( stack_desc.stack_size > 0 );
	function_precondition (__sys_mm_physmemzone_normal->objects_pools_cache != NULL );

	if ( name == NULL || name[0] == '\0' ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (the kernel thread's name must be valid)");
		return _MkError(function_error_reference(Status_Code_ERROR_Invalid_Argument));
	}

	/* Create a new kernel thread from the threads pool cache. */
	kernel_thread_t* kern_thread = __objpool_allocate_kernel_thread();

	if ( unlikely ( kern_thread == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	/* Initialize the new kernel thread. */
	kern_thread = kernel_thread_initialize(kern_thread, name, downcast(kernel_address_space_t,__class_KernelAddressSpace,__sys_kernel_addrspace),
														/*parent object*/ __sys_current_cpu, /*cookie*/ NULL, /*entry point*/ function, /*context*/ context,
														/*stack desc*/ stack_desc, /*priority*/ priority);

	if ( unlikely ( kern_thread == NULL || _isError(kern_thread) ) ) {
		__objpool_free_kernel_thread(kern_thread);
		return (kern_thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : _MkError(kern_thread);
	}

	upcast(thread_t,__class_Thread,kern_thread)->scheduler = scheduler;

	function_postcondition ( upcast(thread_t,__class_Thread,kern_thread)->address_space == (program_address_space_t *) __sys_kernel_addrspace );
	function_postcondition ( typeid(kern_thread) == __class_KernelThread );

	return kern_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __create_and_execute_kernel_thread
 * Description   : Same as `__create_kernel_thread' function but the thread is executed immediately
 *                 after its creation.
 *******************************************************************************************************/

extern kernel_thread_t *
__create_and_execute_kernel_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void *const context,
												const memory_allocator_t *const memory_allocator, machine_stack_descriptor_t stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,memory_allocator=%p,stack_desc=%p,priority=%d",
										 name, function, scheduler, context, memory_allocator, stack_desc, priority);

	kernel_thread_t* thread = __create_kernel_thread(name, function, scheduler, context,
																	 memory_allocator, stack_desc, priority);

	if ( unlikely ( thread == NULL ||_isError(thread) ) )
		return (thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : create_kernel_thread
 * Description   : A shorter version of the `__create_kernel_thread' with some defaults parameters.
 * Return        : A kernel thread object is successfull, otherwise NULL.
 *******************************************************************************************************/

extern kernel_thread_t *
create_kernel_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void *const context, thread_priority_t priority)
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

	return __create_kernel_thread(name, function, scheduler, context, __sys_kmem, stack_desc, priority);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : create_and_execute_kernel_thread
 * Description   : A shorter version of the `__create_and_execute_kernel_thread' with some defaults parameters.
 * Return        : A kernel thread object is successfull, otherwise NULL.
 ***************************************************************************************************************/

extern kernel_thread_t *
create_and_execute_kernel_thread (const char* name, thread_entry_function_t function, thread_scheduler_t* scheduler, void* context,
											 thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,function=%p,scheduler=%p,context=%p,priority=%d", name, function, scheduler, context, priority);

	kernel_thread_t* thread = create_kernel_thread(name, function, scheduler, context, priority);

	if ( unlikely ( thread == NULL || _isError(thread) ) )
		return (thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : cancel_thread
 * Description   : Stop a thread execution, wait for it to finish and finally remove it from its runqueue.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to stop and remove from the system.
 * Return        : None.
 **********************************************************************************************************/

extern void
cancel_thread (thread_t* thread)
{
	debug_printf_function_trace("thread=%p", thread);
	function_precondition ( thread != NULL );
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : abort_thread
 * Description   : Stop a thread execution _without_ waiting for it to exit and remove it from its runqueue.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The thread to stop and remove from the system.
 * Return        : None.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : Refrain from using this brute approach instead use `cancel_thread' as much as possible.
 *************************************************************************************************************/

extern void
abort_thread (thread_t* thread)
{
	debug_printf_function_trace("thread=%p", thread);
	function_precondition ( thread != NULL );
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
