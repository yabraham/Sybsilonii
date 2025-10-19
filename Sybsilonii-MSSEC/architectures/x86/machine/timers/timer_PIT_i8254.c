
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_PIT_i8254.c                                                               **
 **  Description: Interface to the x86 i8253/4 Programmable Interval Timer (PIT) controller.      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The Intel 8253 and 8254 are Programmable Interval Timers (PITs), which perform timing and c- **
 **  -ounting functions using three independent 16-bit counters, each capabale of handling clock  **
 **  of up to 10MHz. All mods are software programmable. The i8254 is a superset of the i8253.    **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 8253/8253-5/8254 Programmable Interval Timer (PIT) datasheet.    **
 **  and also the following Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:    **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <architecture/machine/timers/timer_PIT_i8254.h>
#include <architecture/primitives/ioport.h>
#include <architecture/machine/ioports.h>
#include <memory-management/mm_mmio.h>
#include <boot/boot_print.h>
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

static void*	__x86_PIT_i8254_constructor	(void* self, status_t* status OPTIONAL, va_list * vargs);
static void		__x86_PIT_i8254_destructor	(void* self);

static __arch_x86_PIT_i8254_t* __x86_PIT_i8254_init
	(__arch_x86_PIT_i8254_t* timer, status_t* status OPTIONAL, unsigned long base_frequency);

static status_t init_i8254_PIT_clock (__arch_x86_PIT_i8254_t* timer, unsigned long base_frequency);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const timer_t __arch_x86_Timer_Class__;

const object __arch_x86_PIT_i8254_Class__ = {
	.name				= "x86-PIT_i8253/4",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= __x86_PIT_i8254_constructor,
		.destruct	= __x86_PIT_i8254_destructor,
		.size			= sizeof(__arch_x86_PIT_i8254_t),
		.alignment	= alignof(__arch_x86_PIT_i8254_t),
		.base			= (type_descriptor_t *) &__arch_x86_Timer_Class__,
		.Type			= &__arch_x86_PIT_i8254_Class__,
	},
};

const object *const __arch_x86_class_PIT_i8254 = &__arch_x86_PIT_i8254_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __x86_PIT_i8254_init
 * Description   : Initialize a newly allocated __x86_PIT_i8254 object.
 * --------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough interrupt_controller for the new __x86_PIT_i8254.
 ****************************************************************************************************/

static __arch_x86_PIT_i8254_t*
__x86_PIT_i8254_init (__arch_x86_PIT_i8254_t *const timer, status_t *const status OPTIONAL, const unsigned long base_frequency)
{
	debug_printf_function_trace("timer=%p,status=%p,base_frequency=%lu", timer, status, base_frequency);

	function_precondition ( timer != NULL );
	function_precondition ( base_frequency > 0 );

	timer->base_frequency = base_frequency;
	timer->countdown_base = 0xFFFF;

	debug_printf_trace("The parent %s of the i8254 PIT timer ‘%s’ (%p) is (‘%s’ @ %p).",
							 object_typename_of(timer_parent(timer)), timer_name(timer), timer,
							 object_name(timer_parent(timer)), timer_parent(timer));

	/* initialize the i8254 PIT clock hardware */
	status_t result = init_i8254_PIT_clock(timer, base_frequency);

	if ( unlikely ( result != SUCCESS ) ) {
		if ( status != NULL ) *status = result;
		return NULL;
	}

	if ( status != NULL )
		*status = SUCCESS;

	return timer;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t
init_i8254_PIT_clock (__arch_x86_PIT_i8254_t *const timer, const unsigned long base_frequency)
{
	debug_printf_function_trace("timer=%p,base_frequency=%lu", timer, base_frequency);

	function_precondition ( timer != NULL );

	unsigned long timer_value = (base_frequency * 2) / 100UL;
	timer_value = (timer_value / 2) + (timer_value & 0x1);

	/* Initialize the i8253/4 PIT clock */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_MODE_012,
							__arch_x86_i8253_SELCOUNTER_0 | __arch_x86_i8254_MODE_RATEGEN | __arch_x86_i8254_16BIT);

	/* Correct rounding error for more precision */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_COUNTER_0, timer_value % 256);	/* 1st byte */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_COUNTER_0, timer_value / 256);	/* 2nd byte */

	return SUCCESS;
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
 * Function Name : __x86_PIT_i8254_constructor (__x86_PIT_i8254::constructor)
 * Description   : This is the constructor function for the __x86_PIT_i8254 class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __x86_PIT_i8254 to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __x86_PIT_i8254.
 *                 @parent - The parent of the constructed __x86_PIT_i8254 or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __x86_PIT_i8254.
 * Return        : A pointer to the newly initialized __x86_PIT_i8254.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __x86_PIT_i8254 and make it a
 *                 constructed __x86_PIT_i8254, therefore the __x86_PIT_i8254 for the __x86_PIT_i8254 (@self) itself
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__x86_PIT_i8254_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_PIT_i8254_t *const self_x86_PIT_i8254 = self;

	const __arch_x86_oca_PIT_i8254_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_PIT_i8254_construction_arguments_t *) vargs;

	const unsigned long base_freq = creation_arguments->base_frequency;

	/* construction of the __x86_PIT_i8254's part of the object */
	return __x86_PIT_i8254_init (self_x86_PIT_i8254, status, base_freq);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __x86_PIT_i8254_destructor (__x86_PIT_i8254::destructor)
 * Description   : This is the destructor function for the class __x86_PIT_i8254.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __x86_PIT_i8254 class to be destroyed.
 * Return        : A pointer to a constructed __x86_PIT_i8254 (__x86_PIT_i8254 whose constructor was called successfully)
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __x86_PIT_i8254 allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 ***************************************************************************************************************/

static void
__x86_PIT_i8254_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
