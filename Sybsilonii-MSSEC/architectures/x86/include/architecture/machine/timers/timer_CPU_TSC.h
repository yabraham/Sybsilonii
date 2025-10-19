
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_CPU_TSC.h                                                                 **
 **  Description: Interface to the x86 CPU's internal Time-Stamp Counter (TSC) timer/counter.     **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_TSC_TIMER_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_TSC_TIMER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <classes/timer.h>
#include <architecture/machine/timer.h>
#include <architecture/machine/delay.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_cpu_tsc_timer_base_freq {
	x86_CPU_TSC_Timer_Core_Crystal_Frequency	= 1,
	x86_CPU_TSC_Timer_Bus_Frequency,
} __arch_x86_cpu_tsc_timer_base_freq_t;

typedef enum __x86_cpu_tsc_timer_status_code {
	__x86_Status_X_cpu_tsc_timer_Invalid_Mode											= 1,
	__x86_Status_X_cpu_tsc_timer_Init_Timedout,
	__x86_Status_X_cpu_tsc_timer_Init_Calibration_Failure,
	__x86_Status_X_cpu_tsc_timer_Invalid_Input_Clock,
	__x86_Status_X_cpu_tsc_timer_Invalid_Input_Frequency,
	__x86_Status_X_cpu_tsc_timer_Calibration_Failure_TSC_Unavailable,
} __x86_cpu_tsc_timer_status_code_t;

/*
 * struct __arch_x86_CPU_TSC_timer - The abstraction for a x86 CPU TSC Timer/Counter
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_CPU_TSC_timer {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __arch_x86_timer_t _baseclass_;	/* __arch_x86_CPU_TSC_timer : timer (__arch_x86_CPU_TSC_timer is a __arch_x86_timer) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	__arch_x86_cpu_t								*	cpu;
	__arch_x86_cpu_tsc_timer_base_freq_t		tmr_base_frequency_type;
	frequency_t											tmr_base_frequency;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_CPU_TSC_timer_t;

#define __arch_x86_hal_to_CPU_TSC_timer(_obj)		(upcast(__arch_x86_CPU_TSC_timer_t,__arch_x86_class_CPU_TSC_Timer,(_obj)))
#define __arch_x86_object_is_CPU_TSC_timer(_obj)	(dynamic_cast(__arch_x86_CPU_TSC_timer_t,__arch_x86_class_CPU_TSC_Timer,(_obj)) != NULL)

typedef struct __arch_x86_oca_timer_CPU_TSC_construction_arguments {
	__oca_timer_construction_arguments_t	tca;
	__arch_x86_cpu_t							*	cpu;
} __arch_x86_oca_timer_CPU_TSC_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const __arch_x86_timer_t *const __arch_x86_class_CPU_TSC_Timer;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __arch_x86_CPU_TSC_timer_t* __arch_x86_CPU_TSC_timer_allocate
	(const_string name, const memory_allocator_t* A, status_t* status OPTIONAL, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline __arch_x86_CPU_TSC_timer_t* __arch_x86_CPU_TSC_timer_initialize
	(__arch_x86_CPU_TSC_timer_t* timer, const char* name, status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

/* ____________________________________________________________________________________________________________________
 * Utility functions */

static inline void __arch_x86_CPU_TSC_timer_delay (__arch_x86_CPU_TSC_timer_t *const timer, unsigned long long nanoseconds);
static inline unsigned long long __arch_x86_CPU_TSC_timer_get_cycle (const __arch_x86_CPU_TSC_timer_t *const timer);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_CPU_TSC_timer_allocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU_TSC timer and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU_TSC timer.
 * Return        : The newly created CPU_TSC timer or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline __arch_x86_CPU_TSC_timer_t*
__arch_x86_CPU_TSC_timer_allocate (const_string name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
											  void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,status=%p,parent=%p,cookie=%p", name, A, status, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__arch_x86_oca_timer_CPU_TSC_construction_arguments_t x86_CPU_TSC_tca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.cpu = parent,
	};

	return new (__arch_x86_class_CPU_TSC_Timer, A, status, &x86_CPU_TSC_tca);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_CPU_TSC_timer_initialize
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Initialize a CPU_TSC timer and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the CPU_TSC timer.
 * Return        : The initialized CPU_TSC timer or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline __arch_x86_CPU_TSC_timer_t*
__arch_x86_CPU_TSC_timer_initialize (__arch_x86_CPU_TSC_timer_t* timer, const char* name, status_t *const status OPTIONAL,
												 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("timer=%p,name=%p,status=%p,parent=%p,cookie=%p", timer, name, status, parent, cookie);

	function_precondition ( timer != NULL );
	function_precondition ( name != NULL );

	__arch_x86_oca_timer_CPU_TSC_construction_arguments_t x86_CPU_TSC_tca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.cpu = parent,
	};

	return init (timer, __arch_x86_class_CPU_TSC_Timer, status, &x86_CPU_TSC_tca);
}

static inline void
__arch_x86_CPU_TSC_timer_delete (__arch_x86_CPU_TSC_timer_t *const timer)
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
 * Function Name : __arch_x86_CPU_TSC_timer_delay
 * Description   : Delay execution for a specific number of nanoseconds.
 *************************************************************************************************************/

static inline void
__arch_x86_CPU_TSC_timer_delay (__arch_x86_CPU_TSC_timer_t *const timer, const unsigned long long nanoseconds)
{
	debug_printf_function_trace("timer=%p,nanoseconds=%llu", timer, nanoseconds);
	function_precondition ( timer != NULL );
	const unsigned long long nr_cycles = (nanoseconds * timer->tmr_base_frequency) / Frequency_1GHz;
	__arch_x86_tsc_delay_cycles(nr_cycles);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_CPU_TSC_timer_get_cycle
 * Description   : Return the current cycle count of the internal TSC timer.
 *************************************************************************************************************/

static inline unsigned long long
__arch_x86_CPU_TSC_timer_get_cycle (const __arch_x86_CPU_TSC_timer_t *const timer)
{
	debug_printf_function_trace("timer=%p", timer);
	function_precondition ( timer != NULL );
	return __arch_x86_read_timestamp_counter_sync();
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_TSC_TIMER_H__ */
