
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hal/classes/threads/userland_thread.c                                           **
 **  Description: This is the implementation of the thread class's methods (the constructor and   **
 **               destructor, etc.)                                                               **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <thread.h>
#include <context-switch.h>
#include <architecture/thread.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/address_spaces/program/userland_address_space.h>
#include <system/physmemzones.h>
#include <kernel/kernel_objects_pools.h>
#include <kernel/kernel_address_space.h>
#include <syscall.h>
#include <syscall/user/syscalls.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	userland_thread_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		userland_thread_destructor		(void *const self);

static userland_thread_t* userland_thread_init
	(userland_thread_t* userland_thread, const __oca_userland_thread_construction_arguments_t* creation_arguments);

static status_t userland_thread_initiate	(void *const self);
static status_t userland_thread_terminate	(void *const self);

static status_t execute_userland_thread	(thread_t *const userland_thread);
static status_t suspend_userland_thread	(thread_t *const userland_thread);
static status_t resume_userland_thread		(thread_t *const userland_thread);
static status_t terminate_userland_thread	(thread_t *const userland_thread);

static void switch_userland_thread_context (const __context_switch_program_t* ctx_prog, thread_t* new_thread, __sys_thread_type_t old_thread_type);
static void prepare_userland_thread_context_switch (thread_t *const restrict active_thread, thread_t *const restrict new_thread,
																	 const __execution_context_caller_frame_context_t* caller_ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_t _ThreadClass_;

const userland_thread_t _UserlandThreadClass_ = {
	._baseclass_ = {
		._baseclass_ = {
			.name				= "userland_thread",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= userland_thread_constructor,
				.destruct	= userland_thread_destructor,
				.size			= sizeof(userland_thread_t),
				.alignment	= alignof(userland_thread_t),
				.base			= (type_descriptor_t *) &_ThreadClass_,
				.Type			= &_UserlandThreadClass_,
			},
			.initiate		= userland_thread_initiate,
			.terminate		= userland_thread_terminate,
		},
		.type							= __sys_thread_type_USER,
		.switch_context			= switch_userland_thread_context,
		.prepare_context_switch	= prepare_userland_thread_context_switch,
		.execute_thread			= execute_userland_thread,
		.suspend_thread			= suspend_userland_thread,
		.resume_thread				= resume_userland_thread,
		.terminate_thread			= terminate_userland_thread,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const userland_thread_t *const __class_UserlandThread = &_UserlandThreadClass_;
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
 * Function Name : userland_thread_init
 * Description   : Initialize a newly allocated userland_thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @userland_thread - The instance of the userland_thread class to be initialized.
 * Return        : A pointer to the initialized userland thread @userland_thread
 *                 or NULL on error (out-of-memory).
 *******************************************************************************************************/

static userland_thread_t *
userland_thread_init (userland_thread_t *const userland_thread, const __oca_userland_thread_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("userland_thread=%p,creation_arguments=%p", userland_thread, creation_arguments);

	function_precondition ( userland_thread != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( __ooc_is_object(userland_thread) );
	function_precondition ( creation_arguments->syscalls_stack_descriptor.stack_pointer != NULL );
	function_precondition ( creation_arguments->syscalls_stack_descriptor.stack_physical_address != 0 );
	function_precondition ( 	creation_arguments->syscalls_stack_descriptor.stack_size >= PAGE_SIZE
									&& (creation_arguments->syscalls_stack_descriptor.stack_size % PAGE_SIZE) == 0 );

	const machine_stack_descriptor_t syscalls_stack_desc = creation_arguments->syscalls_stack_descriptor;

	status_t status = __sys_Status_ERROR_General_Fault;
	thread_t *const thread = upcast(thread_t,__class_Thread,userland_thread);

	assert ( thread != NULL );

	if ( thread->address_space == NULL )
		return _MkError(__sys_Status_ERROR_Invalid_Argument);

	thread->type = __sys_thread_type_USER;

	memset(&userland_thread->execution_context, 0, sizeof(userland_thread->execution_context));

	if ( unlikely ( (status = __arch_init_userland_thread(userland_thread)) != SUCCESS ) )
		return _MkError(status);

	thread->execution_context = (char *) thread->stack_descriptor.stack_pointer;

	/* Allocate the machine runtime stack segment descriptor (not the stack itself!) for
	 * the userland thread and map it into its address space.
	 */

	mm_memory_segment_t* user_runtime_stack_seg = __objpool_allocate_memory_segment();
	mm_memory_segment_t* user_syscalls_stack_seg = __objpool_allocate_memory_segment();

	if ( unlikely ( user_runtime_stack_seg == NULL || user_syscalls_stack_seg == NULL ) ) {
		__objpool_free_memory_segment(user_syscalls_stack_seg);
		__objpool_free_memory_segment(user_runtime_stack_seg);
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

	const machine_stack_descriptor_t *const stack_descriptor = &__hal_to_thread(userland_thread)->stack_descriptor;

	user_runtime_stack_seg->seg_address.virtual.base.pointer	 = stack_descriptor->stack_pointer;
	user_runtime_stack_seg->seg_address.virtual.end.pointer	 = (char*) stack_descriptor->stack_pointer + stack_descriptor->stack_size;
	user_runtime_stack_seg->seg_address.physical.base.address = stack_descriptor->stack_physical_address;
	user_runtime_stack_seg->seg_address.physical.end.address	 = stack_descriptor->stack_physical_address + stack_descriptor->stack_size;
	user_runtime_stack_seg->seg_size									 = stack_descriptor->stack_size;
	user_runtime_stack_seg->seg_permissions						 = __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Userland);
	user_runtime_stack_seg->seg_attributes							 = __mm_to_memory_segment_attributes(mm_segment_attribute_Cacheable);

	object_rename(user_runtime_stack_seg, ".userland.runtime_stack");

	const machine_stack_descriptor_t *const syscalls_stack_descriptor = &__hal_to_thread(userland_thread)->syscalls_stack_descriptor;

	user_syscalls_stack_seg->seg_address.virtual.base.pointer  = syscalls_stack_descriptor->stack_pointer;
	user_syscalls_stack_seg->seg_address.virtual.end.pointer	  = (char*) syscalls_stack_descriptor->stack_pointer + syscalls_stack_descriptor->stack_size;
	user_syscalls_stack_seg->seg_address.physical.base.address = syscalls_stack_descriptor->stack_physical_address;
	user_syscalls_stack_seg->seg_address.physical.end.address  = syscalls_stack_descriptor->stack_physical_address + syscalls_stack_descriptor->stack_size;
	user_syscalls_stack_seg->seg_size								  = syscalls_stack_descriptor->stack_size;
	user_syscalls_stack_seg->seg_permissions						  = __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Kernel);
	user_syscalls_stack_seg->seg_attributes						  = __mm_to_memory_segment_attributes(mm_segment_attribute_Cacheable);

	object_rename(user_runtime_stack_seg, ".userland.syscalls_stack");

	status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		/* Add the runtime and syscalls stack segments to the userland thread's address space. */
		_fnerr_QUIT_ON_ERROR ( address_space_add_segment(addrspace, user_runtime_stack_seg),
									  break, status, error_stage );
		_fnerr_QUIT_ON_ERROR ( address_space_add_segment(addrspace, user_syscalls_stack_seg),
									  break, status, error_stage );

		/* Map in the runtime stack page(s) into the userland thread's address space. */
		_fnerr_QUIT_ON_ERROR ( mm_map_memory_segment(user_runtime_stack_seg, addrspace),
									  break, status, error_stage );
		/* Map in the system calls stack page(s) into the userland thread's address space. */
		_fnerr_QUIT_ON_ERROR ( mm_map_memory_segment(user_syscalls_stack_seg, addrspace),
									  break, status, error_stage );

		status = SUCCESS;

	} while ( 0 );

	if ( unlikely ( status != SUCCESS ) ) {

		_fnerr_ROLLBACK_ON_ERROR_5 (error_stage,
			mm_unmap_memory_segment(user_syscalls_stack_seg, addrspace),
			mm_unmap_memory_segment(user_runtime_stack_seg, addrspace),
			address_space_remove_segment(addrspace, user_syscalls_stack_seg),
			address_space_remove_segment(addrspace, user_runtime_stack_seg),
			;
		);

		__objpool_free_memory_segment(user_syscalls_stack_seg);
		__objpool_free_memory_segment(user_runtime_stack_seg);

		return _MkError(status);
	}

	__arch_init_userland_thread_execution_context(userland_thread);

	__hal_to_thread(userland_thread)->syscalls_table = __syscall_user_syscalls_table;

	return userland_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : execute_userland_thread
 * Description   : Execute an userland thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The userland thread to execute.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
execute_userland_thread (thread_t *const thread)
{
	debug_printf_function_trace("thread=%p", thread);
	function_precondition ( thread != NULL );
	context_switch(thread, __sys_current_thread);
	return thread->exit_status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : suspend_userland_thread
 * Description   : Suspend (temporarily stop) an userland thread execution.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @userland_thread - The userland_thread to suspend.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
suspend_userland_thread (thread_t *const userland_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resume_userland_thread
 * Description   : Resume the execution of an userland thread that was previously suspended.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @userland_thread - The userland_thread to resume.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
resume_userland_thread (thread_t *const userland_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : terminate_userland_thread
 * Description   : Terminate a running or suspended userland thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @userland_thread - The userland thread to terminate.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
terminate_userland_thread (thread_t *const userland_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : switch_userland_thread_context
 * Description   : Perform context switch from an userland thread to different thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @old_thread - The old thread to switch from.
 *                 @new_thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @new_thread).
 *******************************************************************************************************/

static void
switch_userland_thread_context (const __context_switch_program_t* ctx_prog, thread_t* new_thread, __sys_thread_type_t old_thread_type)
{
	debug_printf_function_trace("ctx_prog=%p,new_thread=%p,old_thread_type=%d", ctx_prog, new_thread, old_thread_type);

	function_precondition ( ctx_prog != NULL );
	function_precondition ( new_thread != NULL );

	const userland_execution_context_t *const uxc = (userland_execution_context_t*) ctx_prog->execution_context;

	restore_userland_execution_context(uxc);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : prepare_userland_thread_context_switch
 * Description   : Prepare the userspace thread to a context switch to a different thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @active_thread - The currently active (userspace) thread switching from.
 *                 @new_thread    - Then new thread switching to.
 *******************************************************************************************************/

static void
prepare_userland_thread_context_switch (thread_t *const restrict active_thread, thread_t *const restrict new_thread,
													 const __execution_context_caller_frame_context_t* caller_ctx)
{
	debug_printf_function_trace("active_thread=%p,new_thread=%p,caller_ctx=%p", active_thread, new_thread, caller_ctx);

	function_precondition ( active_thread != NULL );
	function_precondition ( new_thread != NULL ); /* should have already been verified by thread_context_switch() */
	function_precondition ( active_thread != new_thread ); /* should have already been verified by thread_context_switch() */
	function_precondition ( active_thread->execution_context != NULL );
	function_precondition ( new_thread->execution_context != NULL );
	function_precondition ( typeid(active_thread) == __class_UserlandThread );
	function_precondition ( caller_ctx != NULL );

	function_precondition ( IS_VALID_THREAD_OBJECT(active_thread) );
	function_precondition ( IS_VALID_THREAD_OBJECT(new_thread) );

	debug_printf_trace(__CTX_SWITCH_PREFIX " Preparing the userland thread ‘%s’ (%p) to context switch to %s ‘%s’ (%p)... ",
		thread_name(active_thread), active_thread, thread_typename(new_thread), thread_name(new_thread), new_thread);

	((userland_execution_context_t *) active_thread->execution_context)->uxc_caller_ctx = *caller_ctx;
	save_userland_execution_context(active_thread->execution_context);

	cache_prefetch_explicit_read(new_thread->execution_context, sizeof(userland_execution_context_t));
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
 * Function Name : userland_thread_constructor (userland_thread::constructor)
 * Description   : This is the constructor function for the class userland_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the thread class to be initialized (constructed).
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
userland_thread_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	userland_thread_t *const self_thread = self;

	const __oca_userland_thread_construction_arguments_t *const creation_arguments =
		(__oca_userland_thread_construction_arguments_t *) vargs;

	/* construction of the thread's part of the object */
	userland_thread_t *const thread = userland_thread_init (self_thread, creation_arguments);

	if ( unlikely ( _isError(thread) ) && status != NULL )
		*status = _status_of_Error(thread);

	return thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : userland_thread_destructor (userland_thread::destructor)
 * Description   : This is the destructor function for the class userland_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the thread class to be destroyed.
 * Return        : A pointer to a constructed thread (thread whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the userland.
 *******************************************************************************************************/

static void
userland_thread_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	debug_printf_trace("deleted the userland thread object @ %p successfully.", self);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : userland_thread_initiate (userland_thread::initiate)
 * Description   : This is method starts up (initiate) any logic and mechanisms that required by an
 *                 object of a userland address space class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the userland_thread class to be initiated.
 * Return        : A pointer to a constructed userland_thread (userland_thread whose constructor
 *                 was called successfully)
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The initiator does -NOT- construct the object or allocated memory for it but rather
 *                 expectes the passed object to be well constructed. Call either new or init on the object
 *                 for properly allocating and initializing the object respectively.
 ************************************************************************************************************/

static status_t
userland_thread_initiate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( typeid(self) == __class_UserlandThread );
	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : userland_thread_terminate (userland_thread::terminate)
 * Description   : This is method calls any logic and mechanisms that required in order to shut down (terminate)
 *                 an object of a userland address space class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the userland_thread class to be terminated.
 * Return        : A pointer to a constructed userland_thread (userland_thread whose constructor
 *                 was called successfully)
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The terminator does -NOT- destroy the object or release memory back to the system but rather
 *                 expectes the passed object to be well constructed. Call either delete or deinit on the object
 *                 for properly releasing and de-initializing the object respectively _after_ the call to the
 *                 terminate method.
 ****************************************************************************************************************/

static status_t
userland_thread_terminate (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( typeid(self) == __class_UserlandThread );
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
