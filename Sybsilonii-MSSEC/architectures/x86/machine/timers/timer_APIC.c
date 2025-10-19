
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_APIC.c                                                                    **
 **  Description: Interface to the x86 Local APIC Timer facility.                                 **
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

#include <architecture/machine/timers/timer_APIC.h>
#include <architecture/machine/timers/timer_PIT_i8254.h>
#include <architecture/machine/apics/lapic.h>
#include <architecture/machine/interrupts/interrupt_handlers.h>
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

static void*	__x86_APIC_timer_constructor	(void* self, status_t* status OPTIONAL, va_list * vargs);
static void		__x86_APIC_timer_destructor	(void* self);

static __arch_x86_APIC_timer_t* __x86_APIC_timer_init
	(__arch_x86_APIC_timer_t* apic_timer, __arch_x86_lapic_t * lapic, frequency_t frequency, __arch_x86_apic_timer_mode_t mode);

static status_t apic_timer_calibrate (__arch_x86_APIC_timer_t* apic_timer, frequency_t base_frequency, frequency_t tick_frequency);

static status_t apic_timer_start (timer_t* timer);
static status_t apic_timer_stop (timer_t* timer);
static status_t apic_timer_set_frequency (timer_t* timer, frequency_t frequency);
static status_t apic_timer_program_timeout (timer_t* timer, timeout_t timeout);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const timer_t __arch_x86_Timer_Class__;

const __arch_x86_timer_t __arch_x86_APIC_Timer_Class__ = {
	._baseclass_ = {
		._baseclass_._baseclass_ = {
			.name				= "x86-APIC_Timer",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= __x86_APIC_timer_constructor,
				.destruct	= __x86_APIC_timer_destructor,
				.size			= sizeof(__arch_x86_APIC_timer_t),
				.alignment	= alignof(__arch_x86_APIC_timer_t),
				.base			= (type_descriptor_t *) &__arch_x86_Timer_Class__,
				.Type			= &__arch_x86_APIC_Timer_Class__,
			},
		},
		.start_timer			= apic_timer_start,
		.stop_timer				= apic_timer_stop,
		.set_tick_frequency	= apic_timer_set_frequency,
		.program_timeout		= apic_timer_program_timeout,
	},
};

const __arch_x86_timer_t *const __arch_x86_class_APIC_Timer = &__arch_x86_APIC_Timer_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_apic_timer_start
 * Description   : Start the given local APIC Timer @timer after it was properly initialized.
 ********************************************************************************************************/

extern status_t
__arch_x86_apic_timer_start (__arch_x86_APIC_timer_t *const timer)
{
	debug_printf_function_trace("timer=%p", timer);

	function_precondition ( timer != NULL );

	uint32_t lvt_timer_reg = __arch_x86_lapic_read(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER);
	lvt_timer_reg &= ~__arch_x86_LAPIC_LVT_MASK;
	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER, lvt_timer_reg);

	memory_barrier_mmio_full;

#define POLL_TIMEOUT_USEC 	(10 uSec)
#define POLL_INTERVAL_USEC	(2 uSec)

	unsigned long timeout_usec = POLL_TIMEOUT_USEC;

	do {

		lvt_timer_reg = __arch_x86_lapic_read(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER);

		if ( !(lvt_timer_reg & __arch_x86_LAPIC_LVT_MASK) )
			break;

		extern __arch_x86_PIT_i8254_t *const __arch_x86_PIT_timer;
		__arch_x86_PIT_i8254_delay(__arch_x86_PIT_timer, __arch_x86_i8254_counter_0, POLL_INTERVAL_USEC);

	} while ( (timeout_usec -= min(timeout_usec, POLL_INTERVAL_USEC)) > 0 );

	lvt_timer_reg = __arch_x86_lapic_read(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER);

	if ( lvt_timer_reg & __arch_x86_LAPIC_LVT_MASK ) {
		define_function_error(__x86_Status_X_lapic_timer_Init_Timedout, "Could not initialize the local APIC timer (timed out)");
		syslog_printf_debug("The APIC Timer ‘%s’ of CPU (‘%s’, index %u) could not be started due to a timeout.\n",
			timer_name(timer), cpu_name(timer->tmr_local_apic->cpu), cpu_index(timer->tmr_local_apic->cpu));
		return function_error_reference(__x86_Status_X_lapic_timer_Init_Timedout);
	}

	const uint32_t esr = __arch_x86_lapic_read(timer->tmr_local_apic, __arch_x86_LAPIC_REG_ESR);

	if ( esr & __arch_x86_LAPIC_ESR_MASK ) {
		define_function_error(__x86_Status_X_lapic_timer_Init_ESR_Error, "Could not initialize the local APIC timer (ESR error)");
		syslog_printf_debug("The APIC Timer ‘%s’ of CPU (‘%s’, index %u) could not be started due to an ESR error (%xh).\n",
			timer_name(timer), cpu_name(timer->tmr_local_apic->cpu), cpu_index(timer->tmr_local_apic->cpu), esr);
		return function_error_reference(__x86_Status_X_lapic_timer_Init_ESR_Error);
	}

	syslog_printf_debug("The APIC Timer ‘%s’ of CPU (‘%s’, index %u) was started successfully.\n",
		timer_name(timer), cpu_name(timer->tmr_local_apic->cpu), cpu_index(timer->tmr_local_apic->cpu));

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_apic_timer_stop
 * Description   : Stop the given local APIC Timer @timer.
 ********************************************************************************************************/

extern status_t
__arch_x86_apic_timer_stop (__arch_x86_APIC_timer_t *const timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	/* A write of 0 to the initial-count register effectively stops the local APIC timer, in both one-shot and periodic mode. */
	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT, 0);
	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_apic_timer_set_frequency
 * Description   : Change the current frequency rating of a given timer @timer to the frequency @frequency.
 ***********************************************************************************************************/

extern status_t
__arch_x86_apic_timer_set_frequency (__arch_x86_APIC_timer_t* timer, const frequency_t frequency)
{
	debug_printf_function_trace("timer=%p,frequency=%llu", timer, frequency);
	function_precondition ( timer != NULL );

	define_function_error(__x86_Status_X_lapic_timer_Frequency_Set_Failure, "Could not set the frequency of the local APIC timer");

	if ( unlikely (  frequency > 0xFFFF'FFFF ) )
		return __sys_Status_ERROR_Out_Of_Range;

	unsigned long saved_intr_state;
	__arch_x86_disable_interrupts_save_state(&saved_intr_state);

	status_t status = apic_timer_calibrate(timer, timer->tmr_base_frequency, frequency);

	/* Calibrate the timer: Compute the DCR and tune in to @frequency. */
	if ( unlikely ( status != SUCCESS ) )
		status = function_error_reference(__x86_Status_X_lapic_timer_Frequency_Set_Failure);

	__arch_x86_restore_interrupts_saved_state(&saved_intr_state);

	return status;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_apic_timer_program_timeout
 * Description   : Program the timer @timer to trigger a timeout even (usually an interrupt) at @timeout.
 ***********************************************************************************************************/

extern status_t
__arch_x86_apic_timer_program_timeout (__arch_x86_APIC_timer_t* timer, const timeout_t timeout)
{
	debug_printf_function_trace("timer=%p,timeout=%llu", timer, timeout);
	function_precondition ( timer != NULL );

	if ( unlikely (  __timeout_value(&timeout) > __time_value(__TIME_INIT(0xFFFF'FFFF)) ) )
		return __sys_Status_ERROR_Out_Of_Range;

	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT,
								  __time_value(timeout_to_time(&timeout)) & 0xFFFF'FFFF);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_apic_timer_set_mode
 * Description   : Change the current mode of a given timer @timer to the new mode @mode.
 ********************************************************************************************************/

extern status_t
__arch_x86_apic_timer_set_mode (__arch_x86_APIC_timer_t* timer, __arch_x86_apic_timer_mode_t mode)
{
	debug_printf_function_trace("timer=%p,mode=%u", timer, mode);

	function_precondition ( timer != NULL );

	uint32_t lvt_timer_reg = __arch_x86_lapic_read(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER);
	const bool was_enabled = lvt_timer_reg & __arch_x86_LAPIC_LVT_MASK;

	/* Mask the timer before changing its mode */
	lvt_timer_reg |= __arch_x86_LAPIC_LVT_MASK;
	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER, lvt_timer_reg);

	/* Set the timer mode (one-shot, periodic, etc.) */
	switch ( mode ) {
	case x86_APIC_Timer_One_Shot: 	 lvt_timer_reg |= __arch_x86_LAPIC_LVT_TIMER_MODE(__arch_x86_LAPIC_TIMER_MODE_ONESHOT); break;
	case x86_APIC_Timer_Periodic: 	 lvt_timer_reg |= __arch_x86_LAPIC_LVT_TIMER_MODE(__arch_x86_LAPIC_TIMER_MODE_PERIODIC); break;
	case x86_APIC_Timer_TSC_Deadline: lvt_timer_reg |= __arch_x86_LAPIC_LVT_TIMER_MODE(__arch_x86_LAPIC_TIMER_MODE_DEADLINE); break;
	default: {
			define_function_error(__x86_Status_X_lapic_timer_Invalid_Mode, "Invalid timer mode");
			return function_error_reference(__x86_Status_X_lapic_timer_Invalid_Mode);
		}
	} /* switch */

	timer->tmr_mode = mode;

	/* Set the new timer mode */
	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER, lvt_timer_reg);

	syslog_printf_debug("The mode of the APIC Timer ‘%s’ of CPU (‘%s’, index %u) was changed to %s (%d).\n",
		timer_name(timer), cpu_name(timer->tmr_local_apic->cpu), cpu_index(timer->tmr_local_apic->cpu),
		__arch_x86_apic_timer_convert_mode_cstring(mode), mode);

	if ( was_enabled ) {
		lvt_timer_reg &= ~__arch_x86_LAPIC_LVT_MASK;
		__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER, lvt_timer_reg);
	}

	return SUCCESS;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_apic_timer_convert_mode_cstring
 * Description   : Convert the given .eh_frame encoding format @encoding_fmt to a textual character string.
 ***********************************************************************************************************/

extern const char *
__arch_x86_apic_timer_convert_mode_cstring (const __arch_x86_apic_timer_mode_t mode)
{
	switch ( mode ) {
	case x86_APIC_Timer_One_Shot:		 return "one-shot";
	case x86_APIC_Timer_Periodic:		 return "periodic";
	case x86_APIC_Timer_TSC_Deadline: return "deadline";
	} /* switch */

	return NULL;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __x86_APIC_timer_init
 * Description   : Initialize a newly allocated __x86_APIC_Timer object.
 **********************************************************************************************************/

static __arch_x86_APIC_timer_t*
__x86_APIC_timer_init (__arch_x86_APIC_timer_t *const apic_timer, __arch_x86_lapic_t *const lapic,
							  const frequency_t frequency, const __arch_x86_apic_timer_mode_t mode)
{
	debug_printf_function_trace("apic_timer=%p,lapic=%p,frequency=%llu,mode=%u", apic_timer, lapic, frequency, mode);

	function_precondition ( apic_timer != NULL );
	function_precondition ( lapic != NULL );

	unsigned long saved_intr_state;
	__arch_x86_disable_interrupts_save_state(&saved_intr_state);

	apic_timer->tmr_local_apic = lapic;

	debug_printf_trace("The associated local APIC of timer ‘%s’ (%p) is (‘%s’ @ %p).",
		timer_name(apic_timer), apic_timer, object_name(apic_timer->tmr_local_apic), apic_timer->tmr_local_apic);

	debug_printf_trace("The parent %s of the APIC timer ‘%s’ (%p) is (‘%s’ @ %p).",
		object_typename_of(timer_parent(apic_timer)), timer_name(apic_timer), apic_timer, object_name(timer_parent(apic_timer)), timer_parent(apic_timer));

	timer_t *const timer = upcast(timer_t,__class_Timer,apic_timer);
	assert ( timer != NULL );

	timer->tmr_tick_interval = 0;

	/* Mask the LVT Timer interrupt on the local APIC until it is properly set up. */
	__arch_x86_lapic_write(apic_timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER,		__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(apic_timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT, 0);

	/* _____________________________________________________________________________________
	 * Set up the APIC Timer interrupt as IRQ x86_IRQ_Vector_APIC_Timer (IRQ0).
	 * Postpone starting of timer to function `__arch_x86_apic_timer_start'.
	 */

	uint32_t lvt_timer_reg = __arch_x86_LAPIC_LVT_VECTOR(x86_IRQ_Vector_APIC_Timer);

	/* Set the timer mode (one-shot, periodic, etc.) */
	switch ( mode ) {
	case x86_APIC_Timer_One_Shot:		 lvt_timer_reg |= __arch_x86_LAPIC_LVT_TIMER_MODE(__arch_x86_LAPIC_TIMER_MODE_ONESHOT); break;
	case x86_APIC_Timer_Periodic:		 lvt_timer_reg |= __arch_x86_LAPIC_LVT_TIMER_MODE(__arch_x86_LAPIC_TIMER_MODE_PERIODIC); break;
	case x86_APIC_Timer_TSC_Deadline: lvt_timer_reg |= __arch_x86_LAPIC_LVT_TIMER_MODE(__arch_x86_LAPIC_TIMER_MODE_DEADLINE); break;
	default: {
			__arch_x86_restore_interrupts_saved_state(&saved_intr_state);
			define_function_error(__x86_Status_X_lapic_timer_Invalid_Mode, "Invalid timer mode");
			return _MkError(function_error_reference(__x86_Status_X_lapic_timer_Invalid_Mode));
		}
	} /* switch */

	apic_timer->tmr_mode = mode;

	const cpu_t *const cpu = upcast(cpu_t,__class_CPU,lapic->cpu);
	assert ( cpu != NULL );

	/*
	 * Decide which clock is fed to the local APIC timer (either bus clock or core crystal clock)
		and compute its frequency. */

	frequency_t base_frequency = cpu_get_nominal_frequency_rating(cpu);
	apic_timer->tmr_base_frequency_type = x86_APIC_Timer_Core_Crystal_Frequency;

	if ( base_frequency == 0 ) {
		base_frequency = cpu_get_maximum_frequency_rating(cpu);
		if ( base_frequency == 0 ) {
			base_frequency = cpu_get_minimum_frequency_rating(cpu);
			if ( base_frequency == 0 ) {
				__arch_x86_restore_interrupts_saved_state(&saved_intr_state);
				define_function_error(__x86_Status_X_lapic_timer_Invalid_Input_Frequency, "Invalid input frequency (neither bus nor CPU core clock)");
				return _MkError(function_error_reference(__x86_Status_X_lapic_timer_Invalid_Input_Frequency));
			}
		}
	}

	apic_timer->tmr_base_frequency = base_frequency;

	status_t status = __sys_Status_ERROR_General_Fault;

	/* Calibrate the timer: Compute the DCR and tune in to @frequency. */
	if ( unlikely ( (status = apic_timer_calibrate(apic_timer, base_frequency, frequency)) != SUCCESS ) ) {

		define_function_error(__x86_Status_X_lapic_timer_Init_Calibration_Failure,
									 "Could not initialize the local APIC timer due to calibration failure");

		syslog_printf_debug("The APIC Timer ‘%s’ of CPU (‘%s’, index %u) could not be initialized due to calibration failure.\n",
			timer_name(apic_timer), cpu_name(apic_timer->tmr_local_apic->cpu), cpu_index(apic_timer->tmr_local_apic->cpu));

		__arch_x86_restore_interrupts_saved_state(&saved_intr_state);

		return _MkError(function_error_reference(__x86_Status_X_lapic_timer_Init_Calibration_Failure));
	}

	/* Set the timer mode and IRQ vector */
	__arch_x86_lapic_write(apic_timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER, lvt_timer_reg | __arch_x86_LAPIC_LVT_MASK);
	/* Set the clock frequency divider - Divide Configuration Register (DCR) */
	__arch_x86_lapic_write(apic_timer->tmr_local_apic, __arch_x86_LAPIC_REG_DIVCFG, __x86_lapic_DCR_divide_by_1);
	/* Program the timer's count-down counter - Initial Counter Register (ICR). */
	assert ( timer->tmr_tick_interval > 0 );
	__arch_x86_lapic_write(apic_timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT, timer->tmr_tick_interval);

	syslog_printf_debug("The APIC Timer ‘%s’ of CPU (‘%s’, index %u) has been initialized successfully.\n",
		timer_name(timer), cpu_name(cpu), cpu_index(cpu));

	__arch_x86_restore_interrupts_saved_state(&saved_intr_state);

	function_postcondition ( upcast(timer_t,__class_Timer,timer)->tmr_tick_interval > 0 );

	return apic_timer;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : apic_timer_calibrate
 * Description   : Calibrate the APIC timer @timer and tune it to the frequency @frequency.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @timer          - The timer to calibrate.
 *                 @base_frequency - The source clock frequency that the timer is run at.
 *                 @tick_frequency - The required clock tick frequency.
 **********************************************************************************************************/

static status_t
apic_timer_calibrate (__arch_x86_APIC_timer_t *const timer, const frequency_t base_frequency, const frequency_t tick_frequency)
{
	debug_printf_function_trace("timer=%p,base_frequency=%llu,tick_frequency=%llu", timer, base_frequency, tick_frequency);

	function_precondition ( timer != NULL );
	function_precondition ( base_frequency > 0 );
	function_precondition ( timer->tmr_local_apic != NULL );

	__arch_x86_disable_interrupts();

	/* Program the timer's count-down counter - Initial Counter Register (ICR). */
	/* @clock_ticks_per_second is zero means disabling the local APIC timer. */
	if ( tick_frequency == 0 ) {
		__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER,		 __arch_x86_LAPIC_LVT_MASK);
		__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT, 0);
		/* leave interrupts disabled. */
		return SUCCESS;
	}

	/*
	 * Set up the local APIC timer @timer for a calibration one-shot run with timer interrupts masked. */

	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_LVT_TIMER,		 __arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_DIVCFG,			 __x86_lapic_DCR_divide_by_1);
	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT, 0xFFFFFFFF);

	__arch_x86_memory_barrier_mmio_full();

	/*
	 * Compute the frequency of the local APIC timer in clock ticks per second. */

	__arch_x86_read_timestamp_counter();
	__arch_x86_lapic_timer_current_counter(timer->tmr_local_apic);

	volatile unsigned long long initial_tsc_counter = __arch_x86_read_timestamp_counter();
	volatile unsigned long long initial_tick_counter = __arch_x86_lapic_timer_current_counter(timer->tmr_local_apic);

	extern __arch_x86_PIT_i8254_t *const __arch_x86_PIT_timer;
	__arch_x86_PIT_i8254_delay(__arch_x86_PIT_timer, __arch_x86_i8254_counter_0, 50000 uSec);

	volatile unsigned long long end_tsc_counter = __arch_x86_read_timestamp_counter();
	volatile unsigned long long end_tick_counter = __arch_x86_lapic_timer_current_counter(timer->tmr_local_apic);

	__arch_x86_memory_barrier_mmio_full();

	__arch_x86_lapic_write(timer->tmr_local_apic, __arch_x86_LAPIC_REG_INITIAL_COUNT, 0);

	if ( unlikely ( end_tsc_counter == initial_tsc_counter ) ) {
		define_function_error(__x86_Status_X_lapic_timer_Calibration_Failure_TSC_Unavailable,
									 "Could not calibrate the local APIC timer using the CPU TSC");
		return function_error_reference(__x86_Status_X_lapic_timer_Calibration_Failure_TSC_Unavailable);
	}

	if ( unlikely ( end_tick_counter == initial_tick_counter ) ) {
		define_function_error(__x86_Status_X_lapic_timer_Calibration_Failure_LAPIC_Timer_Unavailable,
									 "Could not calibrate the local APIC timer because it seems to be unavailable");
		return function_error_reference(__x86_Status_X_lapic_timer_Calibration_Failure_LAPIC_Timer_Unavailable);
	}

	volatile unsigned long long timestamp_diff =
		(end_tsc_counter >= initial_tsc_counter) ?
			end_tsc_counter - initial_tsc_counter : ~0ULL - initial_tsc_counter + end_tsc_counter;

	/* The formulas below were taken from the NetBSD project (www.netbsd.org) file `sys/arch/x86/x86/lapic.c'. */
	/* NOTE: The order in the first subtraction of the clock ticks is due to the local APIC being a count-down timer.
	 */
	unsigned long long lapic_ticks_per_second = (initial_tick_counter - end_tick_counter) * base_frequency / ((timestamp_diff + 1) >> 1);
	lapic_ticks_per_second = ((lapic_ticks_per_second + 500) / 1000) * 1000;

	unsigned long long clock_tick_interval = (lapic_ticks_per_second * 2) / tick_frequency;
	clock_tick_interval = (clock_tick_interval / 2) + (clock_tick_interval & 1);

	/* Update this timer frequencies in Hz */
	upcast(timer_t,__class_Timer,timer)->tmr_tick_interval = clock_tick_interval;
	timer->tmr_base_frequency = lapic_ticks_per_second;

	unsigned long long lapic_frac_usec_per_cycle = (1000000 * 1ULL << 32) / lapic_ticks_per_second;
	lapic_frac_usec_per_cycle = (lapic_ticks_per_second * 1ULL << 32) / 1000000;

	timer->tmr_lapic_frac_usec_per_cycle = lapic_frac_usec_per_cycle;

	syslog_printf_debug("The APIC Timer ‘%s’ was calibrated to clock interval of %'lluusec from base frequency of %'lluHz.\n",
							  timer_name(timer), clock_tick_interval, lapic_ticks_per_second);

	function_postcondition ( (tick_frequency * clock_tick_interval) == lapic_ticks_per_second );

	/* leave interrupts disabled. */
	return SUCCESS;
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : apic_timer_start
 * Description   : (re)Start a properly initialized local API timer.
 * Parameters    : @timer - The timer to start.
 **********************************************************************************************************/

static status_t
apic_timer_start (timer_t* timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	return __arch_x86_apic_timer_start (dynamic_cast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,timer));
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : apic_timer_stop
 * Description   : Stop a running local API timer.
 * Parameters    : @timer - The timer to stop.
 **********************************************************************************************************/

static status_t
apic_timer_stop (timer_t* timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	return __arch_x86_apic_timer_stop (dynamic_cast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,timer));
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : apic_timer_set_frequency
 * Description   : Tune the frequency of the APIC timer @timer to @frequency.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @timer     - The timer to tune its frequency.
 *                 @frequency - The frequency that the timer is to run at.
 **********************************************************************************************************/

static status_t
apic_timer_set_frequency (timer_t *const timer, const frequency_t frequency)
{
	debug_printf_function_trace("timer=%p,frequency=%llu", timer, frequency);
	function_precondition ( timer != NULL );
	return __arch_x86_apic_timer_set_frequency(dynamic_cast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,timer), frequency);
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : apic_timer_program_timeout
 * Description   : Program a timeout on the timer @timer to be triggered at specific @timeout.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @timer   - The timer to program a timeout.
 *                 @timeout - The timeout at which to have the timeout event.
 **********************************************************************************************************/

static status_t
apic_timer_program_timeout (timer_t *const timer, const timeout_t timeout)
{
	debug_printf_function_trace("timer=%p,timeout=%llu", timer, timeout);
	function_precondition ( timer != NULL );
	return __arch_x86_apic_timer_program_timeout(dynamic_cast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,timer), timeout);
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
 * Function Name : __x86_APIC_timer_constructor (__x86_APIC_timer::constructor)
 * Description   : This is the constructor function for the __x86_APIC_timer class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __x86_APIC_timer to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __x86_APIC_timer.
 *                 @parent - The parent of the constructed __x86_APIC_timer or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __x86_APIC_timer.
 * Return        : A pointer to the newly initialized __x86_APIC_timer.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __x86_APIC_timer and
 *                 make it a constructed __x86_APIC_timer, therefore the __x86_APIC_timer for the
 *                 __x86_APIC_timer (@self) itself should have already been allocated before the
 *                 constructor is called!
 ***********************************************************************************************************/

static void*
__x86_APIC_timer_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_APIC_timer_t *const self_x86_APIC_timer = self;

	const __arch_x86_oca_APIC_timer_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_APIC_timer_construction_arguments_t *) vargs;

	__arch_x86_lapic_t *const local_apic		= creation_arguments->local_apic;
	const frequency_t frequency					= creation_arguments->base_frequency;
	const __arch_x86_apic_timer_mode_t mode	= creation_arguments->timer_mode;

	/* construction of the __x86_APIC_timer's part of the object */
	return __x86_APIC_timer_init (self_x86_APIC_timer, local_apic, frequency, mode);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __x86_APIC_timer_destructor (__x86_APIC_timer::destructor)
 * Description   : This is the destructor function for the class __x86_APIC_timer.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __x86_APIC_timer class to be destroyed.
 * Return        : A pointer to a constructed __x86_APIC_timer (__x86_APIC_timer whose constructor was called
 *                 successfully)
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __x86_APIC_timer allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 ***************************************************************************************************************/

static void
__x86_APIC_timer_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
