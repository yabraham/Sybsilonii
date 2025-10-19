
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_RTC_mc146818.c                                                            **
 **  Description: Interface to the x86 mc146818 Real-Time Clock (RTC) controller.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The MC146818 is a Real-Time Clock (RTC) timer with three distinct freatures:                 **
 **                                                                                               **
 **   ○ A time of day clock with alaram.                                                          **
 **   ○ A periodic interrupt and square wave generator.                                           **
 **   ○ Low power static RAM (SRAM) of 50 bytes.                                                  **
 **                                                                                               **
 **  The static RAM of the MC146818 consists of 50 general purpose addressable bytes, 10 bytes    **
 **  of which the timer, calendar and alarm data are stored and kept, and 4 control and status    **
 **  bytes. All 64 bytes are directly addressable and accessable by the host processor.           **
 **  The host processor can obtain the time and calendar information and initialize the time,     **
 **  calendar and alarm data by reading and writing to speific RAM locations within the MC146818. **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual” and     **
 **  version 1.4 of the Intel MPS:                                                                **
 **    MultiProcessor Specification version 1.4.                                                  **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The Intel MultiProcessor Specification v1.4 covers PC/AT-compatible MP platform designs bas- **
 **  ed on Intel processor architectures and Advanced Programmable Interrupt Controller (APIC)    **
 **  architectures.                                                                               **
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

#include <architecture/machine/timers/timer_RTC_mc146818.h>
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

static void*	__x86_RTC_mc146818_constructor	(void* self, status_t* status OPTIONAL, va_list * vargs);
static void		__x86_RTC_mc146818_destructor		(void* self);

static inline __arch_x86_RTC_mc146818_t* __x86_RTC_mc146818_init
	(__arch_x86_RTC_mc146818_t* timer, status_t* status OPTIONAL, __arch_x86_mc146818_timebase_t timebase_frequency,
		__arch_x86_mc146818_intr_rate_t int_rate, unsigned long config);

static inline status_t init_mc146818_RTC_clock
	(__arch_x86_RTC_mc146818_t* timer, __arch_x86_mc146818_timebase_t timebase_frequency,
		__arch_x86_mc146818_intr_rate_t int_rate, unsigned long config);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const timer_t __arch_x86_Timer_Class__;

const object __arch_x86_RTC_mc146818_Class__ = {
	.name				= "x86-RTC_mc146818",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= __x86_RTC_mc146818_constructor,
		.destruct	= __x86_RTC_mc146818_destructor,
		.size			= sizeof(__arch_x86_RTC_mc146818_t),
		.alignment	= alignof(__arch_x86_RTC_mc146818_t),
		.base			= (type_descriptor_t *) &__arch_x86_Timer_Class__,
		.Type			= &__arch_x86_RTC_mc146818_Class__,
	},
};

const object *const __arch_x86_class_RTC_mc146818 = &__arch_x86_RTC_mc146818_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __x86_RTC_mc146818_init
 * Description   : Initialize a newly allocated __x86_RTC_mc146818 object.
 * --------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough interrupt_controller for the new __x86_RTC_mc146818.
 ****************************************************************************************************/

static inline __arch_x86_RTC_mc146818_t*
__x86_RTC_mc146818_init (__arch_x86_RTC_mc146818_t *const timer, status_t *const status OPTIONAL,
								 const __arch_x86_mc146818_timebase_t timebase_frequency, const __arch_x86_mc146818_intr_rate_t int_rate,
								 const unsigned long config)
{
	debug_printf_function_trace("timer=%p,status=%p,timebase_frequency=%lu,int_rate=%lu,config=0x%lx",
		timer, status, timebase_frequency, int_rate, config);

	function_precondition ( timer != NULL );

	timer->timebase_frequency = timebase_frequency;
	timer->interrupt_rate = int_rate;

	debug_printf_trace("The parent %s of the mc146818 RTC timer ‘%s’ (%p) is (‘%s’ @ %p).",
		object_typename_of(timer_parent(timer)), timer_name(timer), timer, object_name(timer_parent(timer)), timer_parent(timer));

	/* initialize the mc46818 timer hardware */
	status_t result = init_mc146818_RTC_clock(timer, timebase_frequency, int_rate, config);

	if ( unlikely ( result != SUCCESS ) ) {
		if ( status != NULL ) *status = result;
		return NULL;
	}

	debug_printf_trace("The timebase frequency of RTC mc146818 timer ‘%s’ is %luHz.", timer_name(timer), timer->timebase_frequency);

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

static inline status_t
init_mc146818_RTC_clock (__arch_x86_RTC_mc146818_t *const timer,
								 const __arch_x86_mc146818_timebase_t timebase_frequency, const __arch_x86_mc146818_intr_rate_t int_rate,
								 const unsigned long config)
{
	debug_printf_function_trace("timer=%p,timebase_frequency=%lu,int_rate=%lu,config=0x%lx",
		timer, timebase_frequency, int_rate, config);

	function_precondition ( timer != NULL );

#if 0
	const uint8_t bios_diag_code =
		__x86_RTC_mc146818_read(timer, __arch_x86_mc146818_REG_NVRAM_START_OFFSET);

/* taken from the NetBSD® project's (www.netbsd.rog) source code. */
#define NVRAM_DIAG_BITS    "\020\010clock_battery\007ROM_cksum\006config_unit\005memory_size\004fixed_disk\003invalid_time"
	if ( unlikely ( bios_diag_code != 0 ) ) {
		char msgbuff[128];
		snprintf(msgbuff, sizeof(msgbuff), NVRAM_DIAG_BITS, bios_diag_code);
		boot_printf_error("Timer: ERROR: RTC mc146818 BIOS diagnostics code error: %s.\n", msgbuff);
	}
#endif

	/*
	 * Initialize the mc146818 according to the given configuration and start it up.
	 */

	__x86_RTC_mc146818_write(timer, __arch_x86_mc146818_REG_CTRL_B, __arch_x86_mc146818_REG_CTRL_B_24H_AMPM);
	__x86_RTC_mc146818_write(timer, __arch_x86_mc146818_REG_CTRL_A, timebase_frequency | int_rate);
	__x86_RTC_mc146818_write(timer, __arch_x86_mc146818_REG_CTRL_B,
		__x86_RTC_mc146818_read(timer, __arch_x86_mc146818_REG_CTRL_B)
		| __arch_x86_mc146818_REG_CTRL_B_PIE | __arch_x86_mc146818_REG_CTRL_B_BINARY);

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
 * Function Name : __x86_RTC_mc146818_constructor (__x86_RTC_mc146818::constructor)
 * Description   : This is the constructor function for the __x86_RTC_mc146818 class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __x86_RTC_mc146818 to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __x86_RTC_mc146818.
 *                 @parent - The parent of the constructed __x86_RTC_mc146818 or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __x86_RTC_mc146818.
 * Return        : A pointer to the newly initialized __x86_RTC_mc146818.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __x86_RTC_mc146818 and make it a
 *                 constructed __x86_RTC_mc146818, therefore the __x86_RTC_mc146818 for the __x86_RTC_mc146818 (@self) itself
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__x86_RTC_mc146818_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_RTC_mc146818_t *const self_x86_RTC_mc146818 = self;

	const __arch_x86_oca_RTC_mc146818_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_RTC_mc146818_construction_arguments_t *) vargs;

	const __arch_x86_mc146818_timebase_t	timebase_frequency	= creation_arguments->timebase_frequency;
	const __arch_x86_mc146818_intr_rate_t	int_rate					= creation_arguments->interrupt_rate;
	const unsigned long							config					= creation_arguments->configuration;

	/* construction of the __x86_RTC_mc146818's part of the object */
	return __x86_RTC_mc146818_init (self_x86_RTC_mc146818, status, timebase_frequency, int_rate, config);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __x86_RTC_mc146818_destructor (__x86_RTC_mc146818::destructor)
 * Description   : This is the destructor function for the class __x86_RTC_mc146818.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __x86_RTC_mc146818 class to be destroyed.
 * Return        : A pointer to a constructed __x86_RTC_mc146818 (__x86_RTC_mc146818 whose constructor was called successfully)
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __x86_RTC_mc146818 allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 ***************************************************************************************************************/

static void
__x86_RTC_mc146818_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
