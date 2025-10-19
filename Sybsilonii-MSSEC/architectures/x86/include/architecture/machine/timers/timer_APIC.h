
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_APIC.h                                                                    **
 **  Description: Interface to the x86 APIC Timer.                                                **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_APIC_TIMER_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_APIC_TIMER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <classes/timer.h>
#include <architecture/machine/timer.h>
#include <architecture/machine/apics/lapic.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_apic_timer_base_freq {
	x86_APIC_Timer_Core_Crystal_Frequency	= 1,
	x86_APIC_Timer_Bus_Frequency,
} __arch_x86_apic_timer_base_freq_t;

typedef enum __arch_x86_apic_timer_mode {
	x86_APIC_Timer_One_Shot			= 1,
	x86_APIC_Timer_Periodic,
	x86_APIC_Timer_TSC_Deadline,
} __arch_x86_apic_timer_mode_t;

typedef enum __x86_lapic_timer_status_code {
	__x86_Status_X_lapic_timer_Invalid_Mode											= 1,
	__x86_Status_X_lapic_timer_Init_Timedout,
	__x86_Status_X_lapic_timer_Init_Calibration_Failure,
	__x86_Status_X_lapic_timer_Invalid_Input_Clock,
	__x86_Status_X_lapic_timer_Invalid_Input_Frequency,
	__x86_Status_X_lapic_timer_Init_ESR_Error,
	__x86_Status_X_lapic_timer_Calibration_Failure_TSC_Unavailable,
	__x86_Status_X_lapic_timer_Calibration_Failure_LAPIC_Timer_Unavailable,
	__x86_Status_X_lapic_timer_Frequency_Set_Failure,
} __x86_lapic_timer_status_code_t;

/*
 * struct __arch_x86_APIC_timer - The abstraction for a x86 APIC Timer
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_APIC_timer {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __arch_x86_timer_t _baseclass_;	/* __arch_x86_APIC_timer : timer (__arch_x86_APIC_timer is a __arch_x86_timer) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	__arch_x86_lapic_t	*	tmr_local_apic;

	__arch_x86_apic_timer_mode_t			tmr_mode;
	__arch_x86_apic_timer_base_freq_t	tmr_base_frequency_type;
	frequency_t									tmr_base_frequency;
	unsigned long long						tmr_lapic_frac_usec_per_cycle;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_APIC_timer_t;

#define __arch_x86_hal_to_APIC_timer(_obj)		(upcast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,(_obj)))
#define __arch_x86_object_is_APIC_timer(_obj)	(dynamic_cast(__arch_x86_APIC_timer_t,__arch_x86_class_APIC_Timer,(_obj)) != NULL)

typedef struct __arch_x86_oca_APIC_timer_construction_arguments {
	__oca_timer_construction_arguments_t	tca;
	__arch_x86_lapic_t						*	local_apic;
	__arch_x86_apic_timer_mode_t				timer_mode;
	__arch_x86_apic_timer_base_freq_t		base_frequency_type;
	frequency_t										base_frequency;
	unsigned long long							frac_usec_per_cycle;
} __arch_x86_oca_APIC_timer_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const __arch_x86_timer_t *const __arch_x86_class_APIC_Timer;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __arch_x86_APIC_timer_t* __arch_x86_APIC_timer_allocate
	(const_string name, const memory_allocator_t* A, __arch_x86_lapic_t* local_apic, frequency_t frequency, __arch_x86_apic_timer_mode_t mode,
	 void* parent OPTIONAL, void* cookie OPTIONAL);

static inline __arch_x86_APIC_timer_t* __arch_x86_APIC_timer_initialize
	(__arch_x86_APIC_timer_t* timer, const char* name, __arch_x86_lapic_t* local_apic, frequency_t frequency, __arch_x86_apic_timer_mode_t mode,
	 void *const parent OPTIONAL, void *const cookie OPTIONAL);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_apic_timer_start
 * Description   : Start the given local APIC Timer @timer after it was properly initialized.
 ********************************************************************************************************/

extern status_t __arch_x86_apic_timer_start (__arch_x86_APIC_timer_t* timer);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_apic_timer_set_frequency
 * Description   : Change the current frequency rating of a given timer @timer to the frequency @frequency.
 ***********************************************************************************************************/

extern status_t __arch_x86_apic_timer_set_frequency (__arch_x86_APIC_timer_t* timer, frequency_t frequency);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_apic_timer_program_timeout
 * Description   : Program the timer @timer to trigger a timeout even (usually an interrupt) at @timeout.
 ***********************************************************************************************************/

extern status_t __arch_x86_apic_timer_program_timeout (__arch_x86_APIC_timer_t* timer, timeout_t timeout);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_apic_timer_set_mode
 * Description   : Change the current mode of a given timer @timer to the new mode @mode.
 ********************************************************************************************************/

extern status_t __arch_x86_apic_timer_set_mode (__arch_x86_APIC_timer_t* timer, __arch_x86_apic_timer_mode_t mode);

extern const char * __arch_x86_apic_timer_convert_mode_cstring (const __arch_x86_apic_timer_mode_t mode);

/* ____________________________________________________________________________________________________________________
 * Utility functions */

static inline void __arch_x86_APIC_timer_delay (__arch_x86_APIC_timer_t *const timer, unsigned long microseconds);
static inline unsigned long __arch_x86_APIC_timer_get_tick (__arch_x86_APIC_timer_t *const timer);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_APIC_timer_allocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a new APIC timer and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new APIC timer.
 * Return        : The newly created APIC timer or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline __arch_x86_APIC_timer_t*
__arch_x86_APIC_timer_allocate (const_string name, const memory_allocator_t *const A, __arch_x86_lapic_t *const local_apic,
										  const frequency_t frequency, const __arch_x86_apic_timer_mode_t mode, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,local_apic=%p,frequency=%llu,mode=%u,parent=%p,cookie=%p",
		name, A, local_apic, frequency, mode, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_APIC_timer_construction_arguments_t x86_APIC_tca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.local_apic		 = local_apic,
		.timer_mode		 = mode,
		.base_frequency = frequency,
	};

	return new (__arch_x86_class_APIC_Timer, A, &status, &x86_APIC_tca);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_APIC_timer_initialize
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Initialize a APIC timer and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the APIC timer.
 * Return        : The initialized APIC timer or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline __arch_x86_APIC_timer_t*
__arch_x86_APIC_timer_initialize (__arch_x86_APIC_timer_t* timer, const char* name, __arch_x86_lapic_t *const local_apic,
											 const frequency_t frequency, const __arch_x86_apic_timer_mode_t mode, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("timer=%p,name=%p,local_apic=%p,mode=%u,parent=%p,frequency=%pf,cookie=%p",
		timer, name, local_apic, mode, parent, &frequency, cookie);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_APIC_Timer, timer) );
	function_precondition ( name != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_APIC_timer_construction_arguments_t x86_APIC_tca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.local_apic		 = local_apic,
		.timer_mode		 = mode,
		.base_frequency = frequency,
	};

	return init (timer, __arch_x86_class_APIC_Timer, &status, &x86_APIC_tca);
}

static inline void
__arch_x86_APIC_timer_delete (__arch_x86_APIC_timer_t *const timer)
{
	delete(timer);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                               _                                             //
 //  |  Utility and control functions implementation   |                                            //
 //  V                                                 V                                            //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_APIC_timer_delay
 * Description   : Delay execution for a specific number of milliseconds.
 *************************************************************************************************************/

static inline void
__arch_x86_APIC_timer_delay (__arch_x86_APIC_timer_t *const timer, unsigned long microseconds)
{
	debug_printf_function_trace("timer=%p,microseconds=%lu", timer, microseconds);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_APIC_Timer, timer) );

	const unsigned long long interval = upcast(timer_t,__class_Timer,timer)->tmr_tick_interval;

	long long delay			 = (timer->tmr_lapic_frac_usec_per_cycle * microseconds) >> 32;
	unsigned long start_tick = __arch_x86_APIC_timer_get_tick(timer);

	while ( delay > 0 ) {
		const unsigned long current_tick = __arch_x86_APIC_timer_get_tick(timer);
		if ( current_tick > start_tick ) delay -= interval - (current_tick - start_tick);
		else										delay -= start_tick - current_tick;
		start_tick = current_tick;
		__arch_x86_cpu_pause();
	}
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_APIC_timer_get_tick
 * Description   : Return the current tick value of the timer.
 *************************************************************************************************************/

static inline unsigned long
__arch_x86_APIC_timer_get_tick (__arch_x86_APIC_timer_t *const timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_APIC_Timer, timer) );
	return __arch_x86_lapic_timer_current_counter(timer->tmr_local_apic);
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_APIC_TIMER_H__ */
