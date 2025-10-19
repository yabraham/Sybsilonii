
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_CPU_TSC.c                                                                 **
 **  Description: Interface to the x86 CPU's TimeStamp Counter (TSC) facility.                    **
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

#include <architecture/machine/timers/timer_CPU_TSC.h>
#include <architecture/machine/delay.h>
#include <memory-management/mm_mmio.h>
#include <syslogger.h>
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

static void*	__x86_CPU_TSC_Timer_constructor	(void* self, status_t* status OPTIONAL, va_list * vargs);
static void		__x86_CPU_TSC_Timer_destructor	(void* self);

static __arch_x86_CPU_TSC_timer_t* __x86_CPU_TSC_Timer_init (__arch_x86_CPU_TSC_timer_t* timer, status_t* status OPTIONAL, __arch_x86_cpu_t* cpu);

static status_t cpu_tsc_timer_calibrate (__arch_x86_CPU_TSC_timer_t* timer, frequency_t base_frequency);
static status_t cpu_tsc_timer_start (timer_t* timer);
static status_t cpu_tsc_timer_stop (timer_t* timer);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const timer_t __arch_x86_Timer_Class__;

const __arch_x86_timer_t __arch_x86_CPU_TSC_Timer_Class__ = {
	._baseclass_ = {
		._baseclass_._baseclass_ = {
			.name				= "x86-CPU-TSC_Timer",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= __x86_CPU_TSC_Timer_constructor,
				.destruct	= __x86_CPU_TSC_Timer_destructor,
				.size			= sizeof(__arch_x86_CPU_TSC_timer_t),
				.alignment	= alignof(__arch_x86_CPU_TSC_timer_t),
				.base			= (type_descriptor_t *) &__arch_x86_Timer_Class__,
				.Type			= &__arch_x86_CPU_TSC_Timer_Class__,
			},
		},
		.start_timer = cpu_tsc_timer_start,
		.stop_timer	 = cpu_tsc_timer_stop,
	},
};

const __arch_x86_timer_t *const __arch_x86_class_CPU_TSC_Timer = &__arch_x86_CPU_TSC_Timer_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __x86_CPU_TSC_Timer_init
 * Description   : Initialize a newly allocated __x86_CPU_TSC_Timer object.
 **********************************************************************************************************/

static __arch_x86_CPU_TSC_timer_t*
__x86_CPU_TSC_Timer_init (__arch_x86_CPU_TSC_timer_t *const timer, status_t *const out_status OPTIONAL, __arch_x86_cpu_t *const cpu)
{
	debug_printf_function_trace("timer=%p,out_status=%p,cpu=%p", timer, out_status, cpu);

	function_precondition ( timer != NULL );
	function_precondition ( cpu != NULL );

	timer->cpu = cpu;

	debug_printf_trace("The associated CPU of TSC timer ‘%s’ (%p) is (‘%s’ @ %p).",
		timer_name(timer), timer, object_name(timer->cpu), timer->cpu);

	debug_printf_trace("The parent %s of the CPU TSC timer ‘%s’ (%p) is (‘%s’ @ %p).",
		object_typename_of(timer_parent(timer)), timer_name(timer), timer, object_name(timer_parent(timer)), timer_parent(timer));

	/*
	 * Decide which clock is fed to the local CPU TSC timer (either bus clock or core crystal clock)
		and compute its frequency. */

	frequency_t sys_frequency = cpu_get_nominal_frequency_rating(cpu);
	timer->tmr_base_frequency_type = x86_CPU_TSC_Timer_Core_Crystal_Frequency;

	if ( sys_frequency == 0 ) {
		sys_frequency = cpu_get_maximum_frequency_rating(cpu);
		if ( sys_frequency == 0 ) {
			sys_frequency = cpu_get_minimum_frequency_rating(cpu);
			if ( sys_frequency == 0 ) {
				define_function_error(__x86_Status_X_cpu_tsc_timer_Invalid_Input_Frequency, "Invalid input frequency (neither bus nor CPU core clock)");
				if ( out_status )
					*out_status = function_error_reference(__x86_Status_X_cpu_tsc_timer_Invalid_Input_Frequency);
				return NULL;
			}
		}
	}

	status_t status = __sys_Status_ERROR_General_Fault;

	if ( unlikely ( (status = cpu_tsc_timer_calibrate(timer, sys_frequency)) != SUCCESS ) ) {
		define_function_error(__x86_Status_X_cpu_tsc_timer_Init_Calibration_Failure,
									 "Could not initialize the CPU TSC timer due to calibration failure");
		syslog_printf_debug("The CPU TSC Timer ‘%s’ of CPU (‘%s’, index %u) could not be initialized due to calibration failure.\n",
			timer_name(timer), cpu_name(timer->cpu), cpu_index(timer->cpu));
		if ( out_status != NULL )
			*out_status = function_error_reference(__x86_Status_X_cpu_tsc_timer_Init_Calibration_Failure);
		return NULL;
	}

	syslog_printf_debug("The CPU_TSC Timer ‘%s’ of CPU (‘%s’, index %u) has been initialized successfully.\n",
		timer_name(timer), cpu_name(timer->cpu), cpu_index(timer->cpu));

	if ( out_status != NULL )
		*out_status = SUCCESS;

	function_postcondition ( upcast(timer_t,__class_Timer,timer)->tmr_tick_interval > 0 );

	return timer;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : cpu_tsc_timer_calibrate
 * Description   : Calibrate the CPU_TSC timer @timer and tune it to the frequency @frequency.
 * ________________________________________________________________________________________________________
 * Parameters    : @timer          - The CPU TSC timer to calibrate.
 *                 @base_frequency - The source clock frequency that the timer is run at.
 **********************************************************************************************************/

static status_t
cpu_tsc_timer_calibrate (__arch_x86_CPU_TSC_timer_t *const timer, const frequency_t base_frequency)
{
	debug_printf_function_trace("timer=%p,base_frequency=%llu", timer, base_frequency);

	function_precondition ( timer != NULL );
	function_precondition ( base_frequency > 0 );

	upcast(timer_t,__class_Timer,timer)->tmr_tick_interval = 0;

	/*
	 * Stage 1: Compute the time overhead of the processor timestamp cycle counter reading op. */

	volatile unsigned long long cpu_tsc_reading_overhead = __arch_x86_read_timestamp_counter();

	for ( volatile unsigned long iter = 0; iter < 128; ++iter )
		__arch_x86_read_timestamp_counter();

	cpu_tsc_reading_overhead = (__arch_x86_read_timestamp_counter() - cpu_tsc_reading_overhead) >> 7;

	/*
	 * Final Stage: Compute the frequency of the CPU TSC timer. */

	volatile unsigned long long initial_cpu_tsc_counter = __arch_x86_read_timestamp_counter();

	extern __arch_x86_PIT_i8254_t *const __arch_x86_PIT_timer;
	__arch_x86_PIT_i8254_delay(__arch_x86_PIT_timer, __arch_x86_i8254_counter_0, 50000 uSec);

	volatile unsigned long long end_cpu_tsc_counter = __arch_x86_read_timestamp_counter();

	if ( unlikely ( end_cpu_tsc_counter == initial_cpu_tsc_counter ) ) {
		define_function_error(__x86_Status_X_cpu_tsc_timer_Calibration_Failure_TSC_Unavailable,
									 "Could not calibrate the CPU TSC timer because it seems to be unavailable");
		return function_error_reference(__x86_Status_X_cpu_tsc_timer_Calibration_Failure_TSC_Unavailable);
	}

	volatile unsigned long long timestamp_diff =
		(end_cpu_tsc_counter >= initial_cpu_tsc_counter) ?
			end_cpu_tsc_counter - initial_cpu_tsc_counter : ~0ULL - initial_cpu_tsc_counter + end_cpu_tsc_counter;

	assert ( timestamp_diff >= cpu_tsc_reading_overhead );
	timestamp_diff -= cpu_tsc_reading_overhead;

	/* Update this timer frequencies in Hz */
	upcast(timer_t,__class_Timer,timer)->tmr_tick_interval = base_frequency;
	timer->tmr_base_frequency = base_frequency;

	syslog_printf_debug("The CPU TSC Timer ‘%s’ was calibrated to %'llu clock ticks per second from base frequency of %'lluHz.\n",
							  timer_name(timer), upcast(timer_t,__class_Timer,timer)->tmr_tick_interval, base_frequency);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : cpu_tsc_timer_start
 ********************************************************************************************************/

static status_t
cpu_tsc_timer_start (timer_t* timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	/* The CPU TSC is always running if it is available. */
	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : cpu_tsc_timer_stop
 ********************************************************************************************************/

static status_t
cpu_tsc_timer_stop (timer_t* timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	/* The CPU TSC is always running if it is available and cannot be stopped. */
	return __sys_Status_ERROR_Operation_Not_Supported;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __x86_CPU_TSC_Timer_constructor (__x86_CPU_TSC_Timer::constructor)
 * Description   : This is the constructor function for the __x86_CPU_TSC_Timer class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __x86_CPU_TSC_Timer to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __x86_CPU_TSC_Timer.
 *                 @parent - The parent of the constructed __x86_CPU_TSC_Timer or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __x86_CPU_TSC_Timer.
 * Return        : A pointer to the newly initialized __x86_CPU_TSC_Timer.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __x86_CPU_TSC_Timer and
 *                 make it a constructed __x86_CPU_TSC_Timer, therefore the __x86_CPU_TSC_Timer for the
 *                 __x86_CPU_TSC_Timer (@self) itself should have already been allocated before the
 *                 constructor is called!
 ***********************************************************************************************************/

static void*
__x86_CPU_TSC_Timer_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_CPU_TSC_timer_t *const self_x86_CPU_TSC_Timer = self;

	const __arch_x86_oca_timer_CPU_TSC_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_timer_CPU_TSC_construction_arguments_t *) vargs;

	__arch_x86_cpu_t *const cpu = creation_arguments->cpu;

	/* construction of the __x86_CPU_TSC_Timer's part of the object */
	return __x86_CPU_TSC_Timer_init (self_x86_CPU_TSC_Timer, status, cpu);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __x86_CPU_TSC_Timer_destructor (__x86_CPU_TSC_Timer::destructor)
 * Description   : This is the destructor function for the class __x86_CPU_TSC_Timer.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __x86_CPU_TSC_Timer class to be destroyed.
 * Return        : A pointer to a constructed __x86_CPU_TSC_Timer (__x86_CPU_TSC_Timer whose constructor was called
 *                 successfully)
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __x86_CPU_TSC_Timer allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 ***************************************************************************************************************/

static void
__x86_CPU_TSC_Timer_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
