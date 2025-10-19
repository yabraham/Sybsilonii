
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler_class.c                                                               **
 **  Description: This is the implementation of the scheduler superclass and methods.             **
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
#include <process.h>
#include <classes/cpu.h>
#include <schedulers/scheduler_class.h>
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

static void*	scheduler_constructor	(void *const self, status_t *const status, va_list * vargs);
static void		scheduler_destructor	(void *const self);

static inline scheduler_t* scheduler_init	(scheduler_t *const scheduler);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const scheduler_t _SchedulerClass_ = {
	._baseclass_ = {
		.name				= "scheduler",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= scheduler_constructor,
			.destruct	= scheduler_destructor,
			.size			= sizeof(scheduler_t),
			.base			= (type_descriptor_t*) &_Object_Type_,
			.Type			= &_SchedulerClass_,
		},
	},
};

const scheduler_t *const __class_Scheduler = &_SchedulerClass_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                    _                                      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Status definitions ░░░▒▒▓█  |                                                       //
 //  V                                      V                                     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

enum {
	__subsys_Scheduler_Status_Code_NoRunnableThreads	= 1,
};

static const define_subsystem_error(Scheduler, __subsys_Scheduler_Status_Code_NoRunnableThreads, "No runnable threads in the runqueue");
const status_t __subsys_Scheduler_Status_NoRunnableThreads = subsystem_error_reference(Scheduler, __subsys_Scheduler_Status_Code_NoRunnableThreads);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : scheduler_init
 * Description   : Initialize a newly allocated scheduler and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new scheduler.
 ******************************************************************************************/

static inline scheduler_t*
scheduler_init (scheduler_t *const scheduler)
{
	debug_printf_function_trace("scheduler=%p", scheduler);
	function_precondition ( scheduler != NULL );
	return scheduler;
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_constructor (scheduler::constructor)
 * Description   : This is the constructor function for the class scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the scheduler class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed scheduler.
 *                 @parent - The parent of the constructed scheduler or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the scheduler.
 * Return        : A pointer to the newly initialized scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed schedulers, therefore the memory for the scheduler (@self)
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
scheduler_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	scheduler_t *const self_scheduler = self;

	/* construction of the scheduler's part of the object */
	return scheduler_init (self_scheduler);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : scheduler_destructor (scheduler::destructor)
 * Description   : This is the destructor function for the class scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the scheduler class to be destroyed.
 * Return        : A pointer to a constructed scheduler (scheduler whose constructor was
 *                 called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
scheduler_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
	function_precondition ( static_cast(scheduler_t*,self) != &_SchedulerClass_ );
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
