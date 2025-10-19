
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer.c                                                                         **
 **  Description: This is the implementation of the x86 timer class.                              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <classes/timer.h>
#include <architecture/machine/timer.h>
#include <library/containers/dynamic_table.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	__x86_timer_constructor	(void *const self, status_t *const status OPTIONAL, va_list* vargs);
static void		__x86_timer_destructor	(void *const self);

static __arch_x86_timer_t* __x86_timer_init
	(__arch_x86_timer_t *const timer, const __arch_x86_oca_timer_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const timer_t _TimerClass_;

const timer_t __arch_x86_Timer_Class__ = {
	._baseclass_._baseclass_ = {
		.name				= "x86-timer",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= __x86_timer_constructor,
			.destruct	= __x86_timer_destructor,
			.size			= sizeof(__arch_x86_timer_t),
			.alignment	= alignof(__arch_x86_timer_t),
			.base			= (type_descriptor_t*) &_TimerClass_,
			.Type			= &__arch_x86_Timer_Class__,
		},
	},
};

const timer_t *const __arch_x86_class_Timer = &__arch_x86_Timer_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_constructor (timer::constructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the constructor function for the timer class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class timer to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed timer.
 *                 @parent - The parent of the constructed timer or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the timer.
 * Return        : A pointer to the newly initialized timer.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed timer, therefore the memory for the timer (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__x86_timer_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_timer_t *const self_timer = self;

	const __arch_x86_oca_timer_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_timer_construction_arguments_t *) vargs;

	/* construction of the timer's part of the object */
	return __x86_timer_init (self_timer, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : timer_destructor (timer::destructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the destructor function for the class timer.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the timer class to be destroyed.
 * Return        : A pointer to a constructed timer (timer whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
__x86_timer_destructor (void *const self)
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
 * Function Name : __x86_timer_init
 * Description   : Initialize a newly allocated timer and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new timer.
 ******************************************************************************************/

static __arch_x86_timer_t*
__x86_timer_init (__arch_x86_timer_t *const timer, const __arch_x86_oca_timer_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("timer=%p,creation_arguments=%p", timer, creation_arguments);

	function_precondition ( timer != NULL );
	function_precondition ( creation_arguments != NULL );

	return timer;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
