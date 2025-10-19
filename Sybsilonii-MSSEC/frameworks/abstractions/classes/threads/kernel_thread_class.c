
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hal/classes/threads/kernel_thread.c                                             **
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
#include <syslogger.h>
#include <classes/threads/thread_classes.h>
#include <kernel/kernel_address_space.h>
#include <architecture/thread.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <system/physmemzones.h>
#include <kernel/kernel_objects_pools.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	kernel_thread_constructor	(void * self, status_t * status, va_list * vargs);
static void		kernel_thread_destructor	(void * self);

static kernel_thread_t* kernel_thread_init
	(kernel_thread_t * kernel_thread, const __oca_kernel_thread_construction_arguments_t* creation_arguments);

static status_t execute_kernel_thread		(thread_t * thread);
static status_t suspend_kernel_thread		(thread_t * thread);
static status_t resume_kernel_thread		(thread_t * thread);
static status_t terminate_kernel_thread	(thread_t * thread);

static void switch_kernel_thread_context (const __context_switch_program_t* ctx_prog, thread_t* new_kernel_thread, const __sys_thread_type_t old_thread_type);
static void prepare_kernel_thread_context_switch (thread_t *restrict active_thread, thread_t *restrict new_thread,
																  const __execution_context_caller_frame_context_t* caller_ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_t _ThreadClass_;

const kernel_thread_t _KernelThreadClass_ = {
	._baseclass_ = {
		._baseclass_ = {
			.name				= "kernel_thread",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= kernel_thread_constructor,
				.destruct	= kernel_thread_destructor,
				.size			= sizeof(kernel_thread_t),
				.alignment	= alignof(kernel_thread_t),
				.base			= (type_descriptor_t *) &_ThreadClass_,
				.Type			= &_KernelThreadClass_,
			},
		},
		.type							= __sys_thread_type_KERNEL,
		.switch_context			= switch_kernel_thread_context,
		.prepare_context_switch	= prepare_kernel_thread_context_switch,
		.execute_thread			= execute_kernel_thread,
		.terminate_thread			= terminate_kernel_thread,
		.suspend_thread			= suspend_kernel_thread,
		.resume_thread				= resume_kernel_thread,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const kernel_thread_t *const __class_KernelThread = &_KernelThreadClass_;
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
 * Function Name : kernel_thread_init
 * Description   : Initialize a newly allocated kernel_thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @kernel_thread - The instance of the kernel_thread class to be initialized.
 * Return        : A pointer to the initialized kernel_thread @kernel_thread
 *                 or NULL on error (out-of-memory).
 *******************************************************************************************************/

static kernel_thread_t *
kernel_thread_init (kernel_thread_t *const kernel_thread, const __oca_kernel_thread_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("kernel_thread=%p,creation_arguments=%p", kernel_thread, creation_arguments);

	function_precondition ( kernel_thread != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( __ooc_is_object(kernel_thread) );

	status_t status = __sys_Status_ERROR_General_Fault;

	if ( unlikely ( (status = __arch_preinit_kernel_thread(kernel_thread)) != SUCCESS ) )
		return _MkError(status);

	thread_t *const thread = upcast(thread_t,__class_Thread,kernel_thread);

	thread->type = __sys_thread_type_KERNEL;
	memset(&kernel_thread->execution_context, 0, sizeof(kernel_thread->execution_context));

	if ( unlikely ( (status = __arch_init_kernel_thread(kernel_thread)) != SUCCESS ) )
		return _MkError(status);

	thread->address_space = (program_address_space_t *) __sys_kernel_addrspace;
	thread->execution_context = &kernel_thread->execution_context;

	/* Allocate the machine runtime stack and map it into the kernel address space.
	 */

	mm_memory_segment_t* kern_stack_seg = __objpool_allocate_memory_segment();

	if ( unlikely ( kern_stack_seg == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	const machine_stack_descriptor_t *const stack_descriptor = &__hal_to_thread(kernel_thread)->stack_descriptor;
	const memory_allocator_t *const memory_allocator = memory_allocator_of(kernel_thread);

	mm_memory_segment_initialize(kern_stack_seg, __sys_mm_physmemzone_normal, memory_allocator, ".kthread.stack", stack_descriptor->stack_size, 1 /*alignment*/,
										  __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable | mm_segment_access_Kernel),
										  __mm_to_memory_segment_attributes(mm_segment_attribute_Cacheable));

	kern_stack_seg->seg_address.virtual.base.pointer	= stack_descriptor->stack_pointer;
	kern_stack_seg->seg_address.virtual.end.pointer		= (char*) stack_descriptor->stack_pointer + stack_descriptor->stack_size;
	kern_stack_seg->seg_address.physical.base.address	= stack_descriptor->stack_physical_address;
	kern_stack_seg->seg_address.physical.end.address	= stack_descriptor->stack_physical_address + stack_descriptor->stack_size;

	/* Map in the runtime stack page(s) into the kernel address space. */
#if 0
	status = mm_map_memory_segment(kern_stack_seg, __sys_kernel_addrspace);

	if ( unlikely ( status != SUCCESS ) ) {
		__objpool_free_memory_segment(kern_stack_seg);
		return _MkError(status);
	}
#else
	mm_map_memory_segment(kern_stack_seg, __sys_kernel_addrspace);
#endif

	__arch_init_kernel_thread_execution_context(kernel_thread);

	if ( unlikely ( (status = __arch_postinit_kernel_thread(kernel_thread)) != SUCCESS ) )
		return _MkError(status);

	return kernel_thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : execute_kernel_thread
 * Description   : Execute a kernel thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @thread - The kernel thread to execute.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
execute_kernel_thread (thread_t *const thread)
{
	debug_printf_function_trace("thread=%p", thread);
	function_precondition ( thread != NULL );
	__thread_switch_to(thread);
	return thread->exit_status;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : suspend_kernel_thread
 * Description   : Suspend (temporarily stop) a kernel thread execution.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @kernel_thread - The kernel thread to suspend.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
suspend_kernel_thread (thread_t *const kernel_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : resume_kernel_thread
 * Description   : Resume the execution of a kernel thread that was previously suspended.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @kernel_thread - The kernel thread to resume.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
resume_kernel_thread (thread_t *const kernel_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : terminate_kernel_thread
 * Description   : Terminate a running or suspended kernel thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @kernel_thread - The kernel thread to terminate.
 * Return        : The return status code of the thread @thread, if and when, it exits.
 *******************************************************************************************************/

static status_t
terminate_kernel_thread (thread_t *const kernel_thread)
{
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : switch_kernel_thread_context
 * Description   : Perform context switch from a kernel thread to different thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @old_thread - The old thread to switch from.
 *                 @new_thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @new_thread).
 *******************************************************************************************************/

static void
switch_kernel_thread_context (const __context_switch_program_t *const ctx_prog,
										thread_t *const new_thread, const __sys_thread_type_t old_thread_type)
{
	debug_printf_function_trace("ctx_prog=%p,new_thread=%p,old_thread_type=%d", ctx_prog, new_thread, old_thread_type);

	function_precondition ( ctx_prog != NULL );
	function_precondition ( new_thread != NULL );

	const kernel_execution_context_t *const kxc = (kernel_execution_context_t*) ctx_prog->execution_context;

	restore_kernel_execution_context(kxc);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : prepare_kernel_thread_context_switch
 * Description   : Prepare the kernel thread to a context switch to a different thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @active_thread - The currently active (kernel) thread switching from.
 *                 @new_thread    - Then new thread switching to.
 *******************************************************************************************************/

static void
prepare_kernel_thread_context_switch (thread_t *const restrict active_thread, thread_t *const restrict new_thread,
												  const __execution_context_caller_frame_context_t *const caller_ctx)
{
	debug_printf_function_trace("active_thread=%p,new_thread=%p,caller_ctx=%p", active_thread, new_thread, caller_ctx);

	function_precondition ( active_thread != NULL );
	function_precondition ( new_thread != NULL ); /* should have already been verified by thread_context_switch() */
	function_precondition ( active_thread != new_thread ); /* should have already been verified by thread_context_switch() */
	function_precondition ( active_thread->execution_context != NULL );
	function_precondition ( new_thread->execution_context != NULL );
	function_precondition ( typeid(active_thread) == __class_KernelThread );
	function_precondition ( caller_ctx != NULL );

	function_precondition ( IS_VALID_THREAD_OBJECT(active_thread) );
	function_precondition ( IS_VALID_THREAD_OBJECT(new_thread) );

	debug_printf_trace(__CTX_SWITCH_PREFIX " Preparing the kernel thread ‘%s’ (%p) to context switch to %s ‘%s’ (%p)... ",
		thread_name(active_thread), active_thread, thread_typename(new_thread), thread_name(new_thread), new_thread);

	((kernel_execution_context_t *) active_thread->execution_context)->kxc_caller_ctx = *caller_ctx;
	save_kernel_execution_context(active_thread->execution_context);

	cache_prefetch_explicit_read(new_thread->execution_context, sizeof(kernel_execution_context_t));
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
 * Function Name : kernel_thread_constructor (kernel_thread::constructor)
 * Description   : This is the constructor function for the class kernel_thread.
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
kernel_thread_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	kernel_thread_t *const self_thread = self;

	const __oca_kernel_thread_construction_arguments_t *const creation_arguments =
		(__oca_kernel_thread_construction_arguments_t *) vargs;

	/* construction of the thread's part of the object */
	kernel_thread_t *const thread = kernel_thread_init (self_thread, creation_arguments);

	if ( unlikely ( _isError(thread) ) && status != NULL )
		*status = _status_of_Error(thread);

	return thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_thread_destructor (kernel_thread::destructor)
 * Description   : This is the destructor function for the class kernel_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the thread class to be destroyed.
 * Return        : A pointer to a constructed thread (thread whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the kernel.
 *******************************************************************************************************/

static void
kernel_thread_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	debug_printf_trace("deleted the kernel thread object @ %p successfully.", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
