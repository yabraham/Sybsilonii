
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hal/classes/threads/interrupt_thread.c                                             **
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

#include <system.h>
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

static void*	interrupt_thread_constructor	(void * self, status_t * status, va_list * vargs);
static void		interrupt_thread_destructor	(void * self);

static interrupt_thread_t* interrupt_thread_init
	(interrupt_thread_t * interrupt_thread, const __oca_interrupt_thread_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const thread_t _ThreadClass_;

const interrupt_thread_t _InterruptThreadClass_ = {
	._baseclass_ = {
		._baseclass_ = {
			.name				= "interrupt_thread",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= interrupt_thread_constructor,
				.destruct	= interrupt_thread_destructor,
				.size			= sizeof(interrupt_thread_t),
				.alignment	= alignof(interrupt_thread_t),
				.base			= (type_descriptor_t *) &_ThreadClass_,
				.Type			= &_InterruptThreadClass_,
			},
		},
		.type = __sys_thread_type_INTERRUPT,
	},
};

/* ---------------------------------------------------------------------------------------------------- */
const interrupt_thread_t *const __class_InterruptThread = &_InterruptThreadClass_;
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
 * Function Name : interrupt_thread_init
 * Description   : Initialize a newly allocated interrupt_thread object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @interrupt_thread - The instance of the interrupt_thread class to be initialized.
 * Return        : A pointer to the initialized interrupt_thread @interrupt_thread
 *                 or NULL on error (out-of-memory).
 *******************************************************************************************************/

static interrupt_thread_t *
interrupt_thread_init (interrupt_thread_t *const interrupt_thread, const __oca_interrupt_thread_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("interrupt_thread=%p,creation_arguments=%p", interrupt_thread, creation_arguments);

	function_precondition ( interrupt_thread != NULL );
	function_precondition ( creation_arguments != NULL );
	function_precondition ( __ooc_is_object(interrupt_thread) );

	status_t status = __sys_Status_ERROR_General_Fault;

	thread_t *const thread = upcast(thread_t,__class_Thread,interrupt_thread);

	thread->type = __sys_thread_type_INTERRUPT;

	memset(&interrupt_thread->execution_context, 0, sizeof(interrupt_thread->execution_context));

	thread->address_space = (program_address_space_t *) __sys_kernel_addrspace;
	thread->execution_context = &interrupt_thread->execution_context;

	/* Allocate the machine runtime stack and map it into the kernel address space.
	 */

	mm_memory_segment_t* kern_stack_seg = __objpool_allocate_memory_segment();

	if ( unlikely ( kern_stack_seg == NULL ) )
		return _MkError(__sys_Status_ERROR_Out_Of_Memory);

	const machine_stack_descriptor_t *const stack_descriptor = &__hal_to_thread(interrupt_thread)->stack_descriptor;
	const memory_allocator_t *const memory_allocator = memory_allocator_of(interrupt_thread);

	mm_memory_segment_initialize(kern_stack_seg, __sys_mm_physmemzone_normal, memory_allocator, ".irqthread.stack", stack_descriptor->stack_size, 1 /*alignment*/,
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

	if ( unlikely ( (status = __arch_init_interrupt_thread(interrupt_thread)) != SUCCESS ) )
		return _MkError(status);

	return interrupt_thread;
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
 * Function Name : interrupt_thread_constructor (interrupt_thread::constructor)
 * Description   : This is the constructor function for the class interrupt_thread.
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
interrupt_thread_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	interrupt_thread_t *const self_thread = self;

	const __oca_interrupt_thread_construction_arguments_t *const creation_arguments =
		(__oca_interrupt_thread_construction_arguments_t *) vargs;

	/* construction of the thread's part of the object */
	interrupt_thread_t *const thread = interrupt_thread_init (self_thread, creation_arguments);

	if ( unlikely ( _isError(thread) ) && status != NULL )
		*status = _status_of_Error(thread);

	return thread;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : interrupt_thread_destructor (interrupt_thread::destructor)
 * Description   : This is the destructor function for the class interrupt_thread.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self - The instance of the thread class to be destroyed.
 * Return        : A pointer to a constructed thread (thread whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the kernel.
 *******************************************************************************************************/

static void
interrupt_thread_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	debug_printf_trace("deleted the kernel thread object @ %p successfully.", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
