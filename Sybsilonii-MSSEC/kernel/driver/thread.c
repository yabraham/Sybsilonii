
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    thread_management/driver.c                                                      **
 **  Description: Driver thread management.                                                       **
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
#include <drivers.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/kernel_page_table_allocators.h>
#include <driver/kdrv.h>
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
 * Default driver stack size
 */
#ifdef CONFIG_DRIVER_THREAD_STACK_SIZE_NR_PAGES
#	define STACK_NR_PAGES		CONFIG_DRIVER_THREAD_STACK_SIZE_NR_PAGES
#else /* !CONFIG_DRIVER_THREAD_STACK_SIZE_NR_PAGES */
#	define STACK_NR_PAGES		1
#endif /* CONFIG_DRIVER_THREAD_STACK_SIZE_NR_PAGES */

/*
 * ---------------------------------------------------------------------------------------
 * Default system stack alignment
 */
#ifdef CONFIG_DRIVER_THREAD_STACK_ALIGNMENT_NR_PAGES
#	define STACK_ALIGNMENT		(PAGE_SIZE * CONFIG_DRIVER_THREAD_STACK_ALIGNMENT_NR_PAGES)
#else /* !CONFIG_DRIVER_THREAD_STACK_ALIGNMENT_NR_PAGES */
#	define STACK_ALIGNMENT		PAGE_SIZE
#endif /* CONFIG_DRIVER_THREAD_STACK_ALIGNMENT_NR_PAGES */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __create_driver_thread
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a driver thread and add it to the CPU runqueue. The caller or the CPU thread
 *                 scheduler are responsible for actually executing it. However, it is discourage for
 *                 the caller to directly execute the thread. This is best left to the CPU scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new thread. If NULL a default name will be given.
 *                 @driver     - The backend driver module for the thread.
 *                 @scheduler  - The thread scheduler that will dictate the scheduling policy of this
 *                               driver thread's execution (unless changed).
 *                 @context    - The argument that will be passed as parameter to driver entry function
 *                               as if called directly as @unction(@context).
 *                 @stack      - The stack descriptor that describe the runtime stack to be assigned to
 *                               the new thread. If NULL a stack will be created for it.
 *                 @priority   - The priority of the new thread.
 *                 @parent_obj - The parent object of the new thread (can be NULL).
 * Return        : A driver thread object is successfull, otherwise NULL.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Refrain from directly execute the new thread. The thread will be executed by the
 *                 CPU thread scheduler whenever it decides (considering its priority.) according to
 *                 the scheduler's policy.
 *******************************************************************************************************/

extern driver_thread_t *
__create_driver_thread (const char* name, driver_module_t *const driver, thread_scheduler_t* scheduler, void *const context,
								const memory_allocator_t* memory_allocator, machine_stack_descriptor_t stack_desc, machine_stack_descriptor_t syscalls_stack_desc,
								thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,driver=%p,scheduler=%p,context=%p,memory_allocator=%p,stack=%p,syscalls_stack=%p,priority=%d",
		name, driver, scheduler, context, memory_allocator, stack_desc.stack_pointer, syscalls_stack_desc.stack_pointer, priority);

	function_precondition ( driver != NULL );
	function_precondition ( __object_is_thread_scheduler(scheduler) );
	function_precondition ( stack_desc.stack_pointer != NULL );
	function_precondition ( stack_desc.stack_size > 0 );
	function_precondition ( syscalls_stack_desc.stack_pointer != NULL );
	function_precondition ( syscalls_stack_desc.stack_size > 0 );
	function_precondition ( __kmod_to_elf_driver_module(driver) != NULL );
	function_precondition ( __kmod_to_elf_driver_module(driver)->kdrv_elfobj != NULL );

	__kmod_kernel_module_t *const drv_kmod = __kmod_to_kernel_module(driver);

	function_precondition ( drv_kmod != NULL );
	function_precondition ( drv_kmod->kmod_entry != NULL );
	function_precondition ( drv_kmod->kmod_init != NULL );
	function_precondition ( drv_kmod->kmod_exit != NULL );

	if ( name == NULL || name[0] == '\0' ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid argument (the device thread's name must be valid)");
		return _MkError(function_error_reference(Status_Code_ERROR_Invalid_Argument));
	}

	/* _____________________________________________________________________________________________________________
	 * Allocate a driver thread; request for necessary resources (e.g. memory) and objects (memory segments). */

	/* Create a new driver thread from the threads pool cache. */
	driver_thread_t* driver_thread = __objpool_allocate_driver_thread();

	if ( unlikely ( driver_thread == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	objfmt_elf_driver_module_t *const elfobjkmod = __kmod_to_elf_driver_module(driver)->kdrv_elfobj;
	assert ( elfobjkmod != NULL );

	objfmt_elf_t *const elfobj = __objfmt_to_elf(elfobjkmod);
	assert ( elfobj != NULL );

	/* Allocate and set up an address space for the driver thread. */
	driver_address_space_t *const drv_addrspace =
		driver_address_space_allocate(name, 1 /*ASID*/, &__objfmt_elf_segslist_to_memory_segments_list(elfobj->elf_segments_list),
												memory_allocator, __sys_page_table_allocator, driver_thread, NULL);

	if ( unlikely ( _isErrorOrNull(drv_addrspace) ) ) {
		__objpool_free_driver_thread(driver_thread);
		return (drv_addrspace == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : drv_addrspace;
	}

	/* _____________________________________________________________________________________________________________
	 * Initialize the new driver thread and prepare it for execution. */

	debug_printf_trace("The driver is backed by the driver module %p with init point %p, entry point %p and unload point %p.",
							 driver, drv_kmod->kmod_init, drv_kmod->kmod_entry, drv_kmod->kmod_exit);

	/* Initialize the new driver thread. */
	driver_thread =
		driver_thread_initialize (driver_thread, name, __mm_to_program_addrspace(drv_addrspace), /*parent object*/ __sys_current_cpu, /*cookie*/ NULL,
										  /*entry point*/ drv_kmod->kmod_entry, /*context*/ context, /*stack desc*/ stack_desc, syscalls_stack_desc,
										  /*priority*/ priority);

	if ( unlikely ( _isErrorOrNull(driver_thread) ) ) {
		delete(drv_addrspace);
		__objpool_free_driver_thread(driver_thread);
		return (driver_thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : driver_thread;
	}

	upcast(thread_t,__class_Thread,driver_thread)->scheduler = scheduler;

	object_reparenting(drv_addrspace, driver_thread);

	function_postcondition ( typeid(driver_thread) == __class_DriverThread );

	return driver_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __create_and_execute_driver_thread
 * Description   : Same as `__create_driver_thread' function but the thread is executed immediately
 *                 after its creation.
 *******************************************************************************************************/

extern driver_thread_t *
__create_and_execute_driver_thread (const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context,
												const memory_allocator_t *const memory_allocator, machine_stack_descriptor_t stack_desc, 
												machine_stack_descriptor_t syscalls_stack_desc, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,driver=%p,scheduler=%p,context=%p,memory_allocator=%p,stack_ptr=%p,syscalls_stack_ptr=%p,priority=%d",
		name, driver, scheduler, context, memory_allocator, stack_desc.stack_pointer, syscalls_stack_desc.stack_pointer, priority);

	driver_thread_t* driver_thread =
		__create_driver_thread(name, driver, scheduler, context, memory_allocator,
									  stack_desc, syscalls_stack_desc, priority);

	if ( unlikely ( _isErrorOrNull(driver_thread) ) )
		return (driver_thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : driver_thread;	/* return an error status. */

	status_t status = thread_run(driver_thread);

	return likely ( status == SUCCESS ) ? driver_thread : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : create_driver_thread
 * Description   : A shorter version of the `__create_driver_thread' with some defaults parameters.
 * Return        : A driver thread object is successfull, otherwise NULL.
 *******************************************************************************************************/

extern driver_thread_t *
create_driver_thread (const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context, thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,driver=%p,scheduler=%p,context=%p,priority=%d", name, driver, scheduler, context, priority);

	mm_page_t *const stack = __mm_page_zallocate_pageblk(__sys_mm_physmemzone_normal, STACK_NR_PAGES);

	if ( unlikely ( _isErrorOrNull(stack) ) )
		return (stack == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : stack;

	mm_page_t *const syscalls_stack = __mm_page_zallocate_pageblk(__sys_mm_physmemzone_normal, 1);

	if ( unlikely ( _isErrorOrNull(syscalls_stack) ) ) {
		__mm_page_free(stack);
		return (syscalls_stack == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : syscalls_stack;
	}

	const machine_stack_descriptor_t stack_desc = {
		.stack_pointer				= mm_page_virtual_address(stack),
		.stack_physical_address	= mm_page_physical_address(stack),
		.stack_size					= STACK_NR_PAGES * PAGE_SIZE,
		.stack_page_descriptor	= stack,
	};

	const machine_stack_descriptor_t syscalls_stack_desc = {
		.stack_pointer				= mm_page_virtual_address(syscalls_stack),
		.stack_physical_address	= mm_page_physical_address(syscalls_stack),
		.stack_size					= PAGE_SIZE,
		.stack_page_descriptor = syscalls_stack,
	};

	return __create_driver_thread(name, driver, scheduler, context, __sys_kmem,
											stack_desc, syscalls_stack_desc, priority);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : create_and_execute_driver_thread
 * Description   : A shorter version of the `__create_and_execute_driver_thread' with some defaults parameters.
 * Return        : A driver thread object is successfull, otherwise NULL.
 ***************************************************************************************************************/

extern driver_thread_t *
create_and_execute_driver_thread (const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context,
											 thread_priority_t priority)
{
	debug_printf_function_trace("name=%p,driver=%p,scheduler=%p,context=%p,priority=%d", name, driver, scheduler, context, priority);

	driver_thread_t* thread = create_driver_thread(name, driver, scheduler, context, priority);

	if ( unlikely ( _isErrorOrNull(thread) ) )
		return (thread == NULL) ? _MkError(__sys_Status_ERROR_Out_Of_Memory) : thread;

	status_t status = thread_run(thread);

	return likely ( status == SUCCESS ) ? thread : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
