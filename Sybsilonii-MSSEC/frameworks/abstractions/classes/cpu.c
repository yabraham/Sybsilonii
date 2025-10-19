
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpu.c                                                                           **
 **  Description: This is the implementation of the cpu class.                                    **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <classes/cpu.h>
#include <assertion.h>
#include <library/containers/dynamic_table.h>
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

static void*	cpu_constructor	(void *const self, status_t *const status, va_list* vargs);
static void		cpu_destructor		(void *const self);

static cpu_t* cpu_init (cpu_t *const cpu, status_t* status, const __oca_cpu_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object _Object_Type_;

const cpu_t _CPU_Class_ = {
	._baseclass_ = {
		.name				= "cpu",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= cpu_constructor,
			.destruct	= cpu_destructor,
			.size			= sizeof(cpu_t),
			.alignment	= alignof(cpu_t),
			.base			= (type_descriptor_t *) &_Object_Type_,
			.Type			= &_CPU_Class_,
		},
	},
};

const cpu_t *const __class_CPU = &_CPU_Class_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : cpu_init
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a newly allocated cpu and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for the new cpu.
 ******************************************************************************************/

static cpu_t*
cpu_init (cpu_t *const cpu, status_t *const status, const __oca_cpu_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("cpu=%p,status=%p,creation_arguments=%p", cpu, status, creation_arguments);

	function_precondition ( cpu != NULL );
	function_precondition ( creation_arguments != NULL );

#ifdef STANDALONE
	const type_descriptor_t *const td = static_cast(type_descriptor_t*,cpu);
	cpu->cpulocal_memory.A = td->A;
	cpu->cpushared_memory.A = td->A;
#endif

	cpu->index = creation_arguments->cpu_index;

	debug_printf_trace("cpu=%p,cpu_index=%lu", cpu, creation_arguments->cpu_index);

	cpu->schedulers = NULL;
	cpu->interrupts_runqueue	= NULL;
	cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q] = NULL;
#ifdef CONFIG_SYSTEM_DEFERRABLE_TIMERS
	cpu->timers_queues[__CPU_TMQ_DEFERRABLE_TIMERS_Q] = NULL;
#endif /* CONFIG_SYSTEM_DEFERRABLE_TIMERS */

	cpu->idle_thread = NULL;
	atomic_pointer_init(&cpu->current_thread);
	atomic_pointer_init(&cpu->switchto_thread);

	atomic_write(&cpu->scheduling_enabled, true);		/* thread scheduling is the default state of affairs... */
	atomic_write(&cpu->interrupt_in_progress, false);	/* raised during interrupt handler (ISR) processing */
	atomic_write(&cpu->process_expired_timers, false);	/* raised after timers processing found at least one that expired. */

	cpu_set_powered_down(cpu);
	cpu_set_suspended(cpu);
	cpu_set_offline(cpu);

	spinlock_initialize(&cpu->spinlock);
	semaphore_initialize(&cpu->semaphore);

	return cpu;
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
 * Function Name : cpu_constructor (cpu::constructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the constructor function for the cpu class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class cpu to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed cpu.
 *                 @parent - The parent of the constructed cpu or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the cpu.
 * Return        : A pointer to the newly initialized cpu.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed cpu, therefore the memory for the cpu (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
cpu_constructor (void *const self, status_t *const status, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	cpu_t *const self_cpu = self;

	const __oca_cpu_construction_arguments_t *const creation_arguments =
		(__oca_cpu_construction_arguments_t *) vargs;

	/* construction of the cpu's part of the object */
	return cpu_init (self_cpu, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_destructor (cpu::destructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the destructor function for the class cpu.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the cpu class to be destroyed.
 * Return        : A pointer to a constructed cpu (cpu whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
cpu_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
