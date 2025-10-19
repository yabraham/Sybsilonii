
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler_runqueue_class.c                                                      **
 **  Description: This is the implementation of the scheduler runqueue base class.                **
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

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <schedulers/runqueue/scheduler_runqueue_class.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	scheduler_runqueue_constructor	(void* self, status_t* status, va_list * vargs);
static void		scheduler_runqueue_destructor		(void* self);

static inline scheduler_runqueue_t* scheduler_runqueue_init
	(scheduler_runqueue_t *const scheduler, const memory_allocator_t* A, const void* config);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const object _SchedulerRunqueueClass_ = {
	.name				= "scheduler-runqueue",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= scheduler_runqueue_constructor,
		.destruct	= scheduler_runqueue_destructor,
		.size			= sizeof(scheduler_runqueue_t),
		.alignment	= alignof(scheduler_runqueue_t),
		.base			= (type_descriptor_t*) &_Object_Type_,
		.Type			= &_SchedulerRunqueueClass_,
	},
};

const object *const __class_SchedulerRunqueue = &_SchedulerRunqueueClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_runqueue_constructor (scheduler_runqueue::constructor)
 * Description   : This is the constructor function for the class scheduler_runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the scheduler_runqueue class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed scheduler_runqueue.
 *                 @parent - The parent of the constructed scheduler_runqueue or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the scheduler_runqueue.
 * Return        : A pointer to the newly initialized scheduler_runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed scheduler_runqueues, therefore the memory for the scheduler_runqueue (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
scheduler_runqueue_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	scheduler_runqueue_t *const self_scheduler_runqueue = self;

	const __oca_scheduler_runqueue_construction_arguments_t *const creation_arguments =
		(__oca_scheduler_runqueue_construction_arguments_t *) vargs;

	const memory_allocator_t *const A = creation_arguments->memory_allocator;
	const void *const config = creation_arguments->configuration;

	assert ( A != NULL );
	assert ( A->allocate != NULL );
	assert ( A->free != NULL );

	/* construction of the scheduler_runqueue's part of the object */
	return scheduler_runqueue_init (self_scheduler_runqueue, A, config);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_runqueue_destructor (scheduler_runqueue::destructor)
 * Description   : This is the destructor function for the class scheduler_runqueue.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the scheduler_runqueue class to be destroyed.
 * Return        : A pointer to a constructed scheduler_runqueue (scheduler_runqueue whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
scheduler_runqueue_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : scheduler_runqueue_init
 * Description   : Initialize a newly allocated scheduler_runqueue and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new scheduler_runqueue.
 ******************************************************************************************/

static scheduler_runqueue_t*
scheduler_runqueue_init (scheduler_runqueue_t *const runqueue, const memory_allocator_t *const A, const void* config)
{
	debug_printf_function_trace("runqueue=%p,A=%p,config=%p", runqueue, A, config);

	function_precondition ( runqueue != NULL );

	runqueue->A = A;
	runqueue->config = config;

	return runqueue;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
