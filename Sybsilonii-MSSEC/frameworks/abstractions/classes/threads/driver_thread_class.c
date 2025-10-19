
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hal/classes/threads/driver_thread.c                                             **
 **  Description: This is the implementation of the thread class's methods (the constructor       **
 **               and destructor, etc.)                                                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <thread.h>
#include <context-switch.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_page_table_allocators.h>
#include <kernel/objects.h>
#include <architecture/thread.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <system/physmemzones.h>
#include <kernel/kernel_objects_pools.h>
#include <syscall/driver/syscall_table.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	driver_thread_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		driver_thread_destructor	(void *const self);

static driver_thread_t* driver_thread_init
	(driver_thread_t *const driver_thread, const __oca_driver_thread_construction_arguments_t* creation_arguments);

static status_t execute_driver_thread		(thread_t *const driver_thread);
static status_t suspend_driver_thread		(thread_t *const driver_thread);
static status_t resume_driver_thread		(thread_t *const driver_thread);
static status_t terminate_driver_thread	(thread_t *const driver_thread);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_t _ThreadClass_;

const driver_thread_t _DriverThreadClass_ = {
	._baseclass_ = {
		._baseclass_ = {
			.name				= "driver_thread",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= driver_thread_constructor,
				.destruct	= driver_thread_destructor,
				.size			= sizeof(driver_thread_t),
				.alignment	= alignof(driver_thread_t),
				.base			= (type_descriptor_t *) &_ThreadClass_,
				.Type			= &_DriverThreadClass_,
			},
		},
		.type					= __sys_thread_type_DRIVER,
		.execute_thread 	= execute_driver_thread,
		.terminate_thread	= terminate_driver_thread,
		.suspend_thread	= suspend_driver_thread,
		.resume_thread		= resume_driver_thread,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const driver_thread_t *const __class_DriverThread = &_DriverThreadClass_;
/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : driver_thread_init
 * Description   : Initialize a newly allocated driver_thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @driver_thread - The instance of the driver_thread class to be initialized.
 * Return        : A pointer to the initialized driver_thread @driver_thread
 *                 or NULL on error (out-of-memory).
 *******************************************************************************************************/

static driver_thread_t *
driver_thread_init (driver_thread_t *const driver_thread, const __oca_driver_thread_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("driver_thread=%p,creation_arguments=%p", driver_thread, creation_arguments);

	function_precondition ( __ooc_is_object(driver_thread) );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( creation_arguments->syscalls_stack_descriptor.stack_pointer != NULL );
	function_precondition ( creation_arguments->syscalls_stack_descriptor.stack_physical_address != 0 );
	function_precondition ( 	 creation_arguments->syscalls_stack_descriptor.stack_size >= PAGE_SIZE
									&& (creation_arguments->syscalls_stack_descriptor.stack_size % PAGE_SIZE) == 0 );

	const machine_stack_descriptor_t syscalls_stack_desc = creation_arguments->syscalls_stack_descriptor;

	status_t status = __sys_Status_ERROR_General_Fault;

	thread_t *const thread = upcast(thread_t,__class_Thread,driver_thread);

	assert ( thread != NULL );

	if ( thread->address_space == NULL )
		return _MkError(__sys_Status_ERROR_Invalid_Argument);

	thread->type = __sys_thread_type_DRIVER;

	memset(&driver_thread->execution_context, 0, sizeof(driver_thread->execution_context));

	if ( unlikely ( (status = __arch_init_driver_thread(driver_thread)) != SUCCESS ) )
		return _MkError(status);

	thread->execution_context = (char *) thread->stack_descriptor.stack_pointer;

	/* Allocate the machine runtime stack for the driver thread and map it into its address space.
	 */

	mm_memory_segment_t* kdrv_stack_seg = __objpool_allocate_memory_segment();
	mm_memory_segment_t* kdrv_syscalls_stack_seg = __objpool_allocate_memory_segment();

	if ( unlikely ( kdrv_stack_seg == NULL || kdrv_syscalls_stack_seg == NULL ) ) {
		__objpool_free_memory_segment(kdrv_syscalls_stack_seg);
		__objpool_free_memory_segment(kdrv_stack_seg);
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);
	}

	/* Set up the runtime stack for systems calls.
	 */
	thread->syscalls_stack_descriptor = syscalls_stack_desc;
#ifdef __ARCH_ADJUST_STACKPOINTER
	thread->syscalls_stack = __ARCH_ADJUST_STACKPOINTER(syscalls_stack_desc.stack_pointer, syscalls_stack_desc.stack_size);
#else /* !__ARCH_ADJUST_STACKPOINTER */
	thread->syscalls_stack = syscalls_stack_desc.stack_pointer;
#endif /* __ARCH_ADJUST_STACKPOINTER */

	address_space_t *const addrspace = __mm_to_addrspace(thread->address_space);

	const machine_stack_descriptor_t *const stack_descriptor = &__hal_to_thread(driver_thread)->stack_descriptor;

	kdrv_stack_seg->seg_address.virtual.base.pointer	= stack_descriptor->stack_pointer;
	kdrv_stack_seg->seg_address.virtual.end.pointer		= (char*) stack_descriptor->stack_pointer + stack_descriptor->stack_size;
	kdrv_stack_seg->seg_address.physical.base.address	= stack_descriptor->stack_physical_address;
	kdrv_stack_seg->seg_address.physical.end.address	= stack_descriptor->stack_physical_address + stack_descriptor->stack_size;
	kdrv_stack_seg->seg_size									= stack_descriptor->stack_size;
	kdrv_stack_seg->seg_permissions							= __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Driver);
	kdrv_stack_seg->seg_attributes							= __mm_to_memory_segment_attributes(mm_segment_attribute_Cacheable);

	object_rename(kdrv_stack_seg, ".kdriver.stack");

	const machine_stack_descriptor_t *const syscalls_stack_descriptor = &__hal_to_thread(driver_thread)->syscalls_stack_descriptor;

	kdrv_syscalls_stack_seg->seg_address.virtual.base.pointer  = syscalls_stack_descriptor->stack_pointer;
	kdrv_syscalls_stack_seg->seg_address.virtual.end.pointer	  = (char*) syscalls_stack_descriptor->stack_pointer + syscalls_stack_descriptor->stack_size;
	kdrv_syscalls_stack_seg->seg_address.physical.base.address = syscalls_stack_descriptor->stack_physical_address;
	kdrv_syscalls_stack_seg->seg_address.physical.end.address  = syscalls_stack_descriptor->stack_physical_address + syscalls_stack_descriptor->stack_size;
	kdrv_syscalls_stack_seg->seg_size								  = syscalls_stack_descriptor->stack_size;
	kdrv_syscalls_stack_seg->seg_permissions						  = __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Driver);
	kdrv_syscalls_stack_seg->seg_attributes						  = __mm_to_memory_segment_attributes(mm_segment_attribute_Cacheable);

	object_rename(kdrv_syscalls_stack_seg, ".kdriver.syscalls_stack");

	status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		/* Add the runtime and syscalls stack segments to the driver thread's address space. */
		_fnerr_QUIT_ON_ERROR ( address_space_add_segment(addrspace, kdrv_stack_seg),
									  break, status, error_stage );
		_fnerr_QUIT_ON_ERROR ( address_space_add_segment(addrspace, kdrv_syscalls_stack_seg),
									  break, status, error_stage );

		/* Map in the runtime stack page(s) into the driver thread's address space. */
		_fnerr_QUIT_ON_ERROR ( mm_map_memory_segment(kdrv_stack_seg, addrspace),
									  break, status, error_stage );
		/* Map in the system calls stack page(s) into the driver thread's address space. */
		_fnerr_QUIT_ON_ERROR ( mm_map_memory_segment(kdrv_syscalls_stack_seg, addrspace),
									  break, status, error_stage );

		status = SUCCESS;

	} while ( 0 );

	if ( unlikely ( status != SUCCESS ) ) {

		_fnerr_ROLLBACK_ON_ERROR_5 (error_stage,
			mm_unmap_memory_segment(kdrv_syscalls_stack_seg, addrspace),
			mm_unmap_memory_segment(kdrv_stack_seg, addrspace),
			address_space_remove_segment(addrspace, kdrv_syscalls_stack_seg),
			address_space_remove_segment(addrspace, kdrv_stack_seg),
			;
		);

		__objpool_free_memory_segment(kdrv_syscalls_stack_seg);
		__objpool_free_memory_segment(kdrv_stack_seg);

		return _MkError(status);
	}

	__arch_init_driver_thread_execution_context(driver_thread);

	__hal_to_thread(driver_thread)->syscalls_table = __syscall_drivercalls_table;

	return driver_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : execute_driver_thread
 * Description   : Execute a driver thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The driver thread to execute.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
execute_driver_thread (thread_t *const thread)
{
	debug_printf_function_trace("thread=%p", thread);

	function_precondition ( thread != NULL );
	function_precondition ( typeid(thread) == __class_DriverThread );

	context_switch(thread, __sys_current_thread);

	return thread->exit_status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : suspend_driver_thread
 * Description   : Suspend (temporarily stop) a driver thread execution.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @driver_thread - The driver thread to suspend.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
suspend_driver_thread (thread_t *const driver_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resume_driver_thread
 * Description   : Resume the execution of a driver thread that was previously suspended.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @driver_thread - The driver thread to resume.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
resume_driver_thread (thread_t *const driver_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : terminate_driver_thread
 * Description   : Terminate a running or suspended driver thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @driver_thread - The driver thread to terminate.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
terminate_driver_thread (thread_t *const driver_thread)
{
	return 0;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : driver_thread_constructor (driver_thread::constructor)
 * Description   : This is the constructor function for the class driver_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the thread class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed thread.
 *                 @parent - The parent of the constructed thread or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the thread.
 * Return        : A pointer to the newly initialized thread.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed threads, therefore the memory for the thread (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void *
driver_thread_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	driver_thread_t *const self_thread = self;

	const __oca_driver_thread_construction_arguments_t *const creation_arguments =
		(__oca_driver_thread_construction_arguments_t *) vargs;

	/* construction of the thread's part of the object */
	driver_thread_t *const thread = driver_thread_init (self_thread, creation_arguments);

	if ( unlikely ( _isError(thread) ) && status != NULL )
		*status = _status_of_Error(thread);

	return thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : driver_thread_destructor (driver_thread::destructor)
 * Description   : This is the destructor function for the class driver_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the thread class to be destroyed.
 * Return        : A pointer to a constructed thread (thread whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the driver.
 *******************************************************************************************************/

static void
driver_thread_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	debug_printf_trace("deleted the driver thread object @ %p successfully.", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
