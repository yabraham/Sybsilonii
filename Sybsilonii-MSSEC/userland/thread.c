
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    thread_management/userland.c                                                    **
 **  Description: Applicative (userland) thread management.                                       **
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
#include <system/system_description.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/kernel_page_table_allocators.h>
#include <system/physmemzones.h>
#include <uprogram.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macros and preprocessor symbols ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * ---------------------------------------------------------------------------------------
 * Default userland thread stack size
 */
#ifdef CONFIG_USERLAND_THREAD_STACK_SIZE_NR_PAGES
#	define STACK_NR_PAGES		(PAGE_SIZE * CONFIG_USERLAND_THREAD_STACK_SIZE_NR_PAGES)
#else /* !CONFIG_USERLAND_THREAD_STACK_SIZE_NR_PAGES */
#	define STACK_NR_PAGES		1
#endif /* CONFIG_USERLAND_THREAD_STACK_SIZE_NR_PAGES */

/*
 * ---------------------------------------------------------------------------------------
 * Default userland thread stack alignment
 */
#ifdef CONFIG_USERLAND_THREAD_STACK_ALIGNMENT_NR_PAGES
#	define STACK_ALIGNMENT		(PAGE_SIZE * CONFIG_USERLAND_THREAD_STACK_ALIGNMENT_NR_PAGES)
#else /* !CONFIG_USERLAND_THREAD_STACK_ALIGNMENT_NR_PAGES */
#	define STACK_ALIGNMENT		PAGE_SIZE
#endif /* CONFIG_USERLAND_THREAD_STACK_ALIGNMENT_NR_PAGES */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __create_userland_thread
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a userland thread and add it to the CPU runqueue. The caller or the CPU thread
 *                 scheduler are responsible for actually executing it. However, it is discourage for
 *                 the caller to directly execute the thread. This is best left to the CPU scheduler.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new thread. If NULL a default name will be given.
 *                 @function   - The thread entry function that will be called on thread execution.
 *                 @context    - The argument that will be passed as parameter to @function as if called
 *                               directly as @function(@context).
 *                 @stack      - The stack descriptor that describe the runtime stack to be assigned to
 *                               the new thread. If NULL a stack will be created for it.
 *                 @priority   - The priority of the new thread.
 *                 @parent_obj - The parent object of the new thread (can be NULL).
 * Return        : A userland thread object is successfull, otherwise NULL.
 * -----------------------------------------------------------------------------------------------------------
 * Notes         : Refrain from directly execute the new thread. The thread will be executed by the
 *                 CPU thread scheduler whenever it decides (considering its priority.) according to
 *                 the scheduler's policy.
 *************************************************************************************************************/

extern userland_thread_t *
__create_userland_thread (const char* name, userland_program_t *const program, thread_scheduler_t* scheduler, void *const context,
								  const memory_allocator_t *const memory_allocator, machine_stack_descriptor_t stack_desc,
								  machine_stack_descriptor_t syscalls_stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,program=%p,scheduler=%p,context=%p,memory_allocator=%p,stack=%p,syscalls_stack=%p,priority=%d",
										 name, program, scheduler, context, memory_allocator, stack_desc.stack_pointer, syscalls_stack_desc.stack_pointer, priority);

	function_precondition ( program != NULL );
	function_precondition ( program->uprog_segments_list != NULL );
	function_precondition ( program->uprog_segments_list->msl_nr_segments > 0 );
	function_precondition ( stack_desc.stack_pointer != NULL );
	function_precondition ( stack_desc.stack_size > 0 );
	function_precondition ( syscalls_stack_desc.stack_pointer != NULL );
	function_precondition ( syscalls_stack_desc.stack_size > 0 );
	function_precondition (__sys_mm_physmemzone_normal->objects_pools_cache != NULL );

	/* Create a new userland thread from the threads pool cache. */
	userland_thread_t* user_thread = __objpool_allocate_userland_thread();

	if ( unlikely ( user_thread == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	debug_printf_trace("Allocated a userland thread at %p.", user_thread);

	if ( name == NULL || name[0] == '\0' ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (the userland thread's name must be valid)");
		return _MkError(function_error_reference(Status_Code_ERROR_Invalid_Argument));
	}

	mm_physpage_t* thr_sys_desc_pg = __physpage_zallocate(__sys_mm_physmemzone_normal,
																			divide_round_up(sizeof(__sys_per_thread_system_description_t), PAGE_SIZE));

	if ( unlikely ( thr_sys_desc_pg == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %u page of memory for the thread system description.",
								 divide_round_up(sizeof(__sys_per_thread_system_description_t), PAGE_SIZE));
		__objpool_free_userland_thread(user_thread);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	/* Allocate and set up an address space for the userland initial thread (process). */
	userland_address_space_t *const usr_addrspace =
		userland_address_space_allocate(name, 2 /*ASID*/, program->uprog_segments_list,
												  memory_allocator, __sys_page_table_allocator, user_thread, NULL);

	if ( unlikely ( _isErrorOrNull(usr_addrspace) ) ) {
		__physpage_free(thr_sys_desc_pg);
		__objpool_free_userland_thread(user_thread);
		return (usr_addrspace == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : usr_addrspace;
	}

	thr_sys_desc_pg->permissions = __mm_to_physpage_permissions(mm_physpage_access_Readonly);
	thr_sys_desc_pg->attributes = __mm_physpage_default_attributes;

	address_space_t *const addrspace = __mm_to_addrspace(usr_addrspace);

	/* TODO: Change the fixed address below (0x2000) !!! */
	mm_map_physpage_at(addrspace, (void *) 0x2000, thr_sys_desc_pg);

	/* Initialize the new userland thread. */
	user_thread =
		userland_thread_initialize(user_thread, name, usr_addrspace, /*parent object*/ __sys_current_cpu, /*cookie*/ NULL,
											/*entry point*/ program->uprog_program_entry, /*context*/ context, stack_desc, syscalls_stack_desc,
											/*priority*/ priority);

	if ( unlikely ( _isErrorOrNull(user_thread) ) ) {
		delete(usr_addrspace);
		__physpage_free(thr_sys_desc_pg);
		__objpool_free_userland_thread(user_thread);
		return (user_thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : user_thread;
	}

	upcast(thread_t,__class_Thread,user_thread)->scheduler = scheduler;

	/* Set up the per-thread R/O kernel-shared system description page(s).
	 */
	__sys_per_thread_system_description_t* thr_sys_desc = mm_page_virtual_address(thr_sys_desc_pg);
	memcpy(thr_sys_desc, __sys_global_system_description, sizeof(*__sys_global_system_description));

	thr_sys_desc->si_CPU = __sys_current_cpu_index;
	thr_sys_desc->si_TID = tid_value(thread_tid(user_thread));

	function_postcondition ( typeid(user_thread) == __class_UserlandThread );

	return user_thread;
}

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __create_and_execute_userland_thread
 * Description   : Same as `__create_userland_thread' function but the thread is executed immediately
 *                 after its creation.
 **********************************************************************************************************/

extern userland_thread_t *
__create_and_execute_userland_thread (const char* name, userland_program_t *const program, thread_scheduler_t* scheduler, void *const context,
												  const memory_allocator_t *const memory_allocator, machine_stack_descriptor_t stack_desc,
												  machine_stack_descriptor_t syscalls_stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,program=%p,scheduler=%p,context=%p,memory_allocator=%p,stack=%p,syscalls_stack=%p,priority=%d",
		name, program, scheduler, context, memory_allocator, stack_desc.stack_pointer, syscalls_stack_desc.stack_pointer, priority);

	userland_thread_t* thread =
		__create_userland_thread(name, program, scheduler, context, memory_allocator, stack_desc, syscalls_stack_desc, priority);

	if ( unlikely ( thread == NULL || _isError(thread) ) )
		return (thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : create_userland_thread
 * Description   : A shorter version of the `__create_userland_thread' with some defaults parameters.
 * Return        : A userland thread object is successfull, otherwise NULL.
 ***********************************************************************************************************/

extern userland_thread_t *
create_userland_thread (const char* name, userland_program_t* program, thread_scheduler_t* scheduler, void* context,
								thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,program=%p,scheduler=%p,context=%p,priority=%d", name, program, scheduler, context, priority);

	mm_page_t *const stack = __mm_page_zallocate_pageblk(__sys_mm_physmemzone_normal, STACK_NR_PAGES);

	if ( unlikely ( stack == NULL || _isError(stack) ) )
		return stack == NULL ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : stack;

	mm_page_t *const syscalls_stack = __mm_page_zallocate_pageblk(__sys_mm_physmemzone_normal, 1);

	if ( unlikely ( syscalls_stack == NULL || _isError(syscalls_stack) ) ) {
		__mm_page_free(stack);
		return syscalls_stack == NULL ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : syscalls_stack;
	}

	const machine_stack_descriptor_t stack_desc = {
		.stack_pointer				= mm_page_virtual_address(stack),
		.stack_physical_address	= mm_page_physical_address(stack),
		.stack_size					= STACK_NR_PAGES * PAGE_SIZE,
		.stack_page_descriptor = stack,
	};

	const machine_stack_descriptor_t syscalls_stack_desc = {
		.stack_pointer				= mm_page_virtual_address(syscalls_stack),
		.stack_physical_address	= mm_page_physical_address(syscalls_stack),
		.stack_size					= PAGE_SIZE,
		.stack_page_descriptor = syscalls_stack,
	};

	userland_thread_t* thread = __create_userland_thread(name, program, scheduler, context,
																		  __sys_kmem, stack_desc, syscalls_stack_desc, priority);

	if ( unlikely ( _isError(thread) ) ) {
		__mm_page_free(syscalls_stack);
		__mm_page_free(stack);
	}

	return thread;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : create_and_execute_userland_thread
 * Description   : A shorter version of the `__create_and_execute_userland_thread' with some defaults parameters.
 * Return        : A userland thread object is successfull, otherwise NULL.
 **********************************************************************************************************************/

extern userland_thread_t *
create_and_execute_userland_thread (const char* name, userland_program_t* program, thread_scheduler_t* scheduler, void* context,
												thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,program=%p,scheduler=%p,context=%p,priority=%d", name, program, scheduler, context, priority);

	userland_thread_t* thread = create_userland_thread(name, program, scheduler, context, priority);

	if ( unlikely ( thread == NULL || _isError(thread) ) )
		return thread == NULL ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
