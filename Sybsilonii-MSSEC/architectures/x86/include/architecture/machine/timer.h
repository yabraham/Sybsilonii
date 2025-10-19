
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer.h                                                                         **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_TIMER_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_TIMER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <cache.h>
#include <architecture/types.h>
#include <architecture/machine/interrupts/interrupt.h>
#include <timer.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __arch_x86_cpu __arch_x86_cpu_t;

typedef enum __arch_x86_timer_mode {

	__x86_Timer_One_Shot			= 1,	/* One time timer */
	__x86_Timer_Periodic			= 2,	/* Periodic, self-reloading timer */
	__x86_Timer_Types_NR			= __x86_Timer_Periodic,

} __arch_x86_timer_mode_t;

/*
 * struct __arch_x86_timer - The abstraction for a x86-specific CPU.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_timer {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const timer_t	__cacheline_aligned _baseclass_;		/* __arch_x86_timer : timer (__arch_x86_timer is a timer object) */

} __arch_x86_timer_t;

typedef __arch_x86_timer_t arch_timer_t;

#define __arch_x86_hal_to_timer(_obj)		(upcast(__arch_x86_timer_t,__arch_x86_class_Timer,(_obj)))
#define __arch_x86_object_is_timer(_obj)	(dynamic_cast(__arch_x86_timer_t,__arch_x86_class_Timer,(_obj)) != NULL)

typedef struct __arch_x86_oca_timer_construction_arguments {
	__oca_timer_construction_arguments_t tca;
} __arch_x86_oca_timer_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const timer_t *const __arch_x86_class_Timer;
/* ------------------------------------------------------------------------------------------------- */

#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __arch_x86_interrupt_context __arch_x86_interrupt_context_t;

static inline status_t __arch_x86_timer_start (__arch_x86_timer_t* timer);
static inline status_t __arch_x86_timer_stop (__arch_x86_timer_t* timer);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : FUNCTION_NAME
 * Description   : DESCRIPTION OF FUNCTION_NAME AND ITS PURPOSE
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCRIPTION OF OUTPUT
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ADD YOUR NOTES HERE
 *******************************************************************************************************/

static inline status_t
__arch_x86_timer_start (__arch_x86_timer_t* timer)
{
	return timer_start(upcast(timer_t,__class_Timer,timer));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : FUNCTION_NAME
 * Description   : DESCRIPTION OF FUNCTION_NAME AND ITS PURPOSE
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCRIPTION OF OUTPUT
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ADD YOUR NOTES HERE
 *******************************************************************************************************/

static inline status_t
__arch_x86_timer_stop (__arch_x86_timer_t* timer)
{
	return timer_stop(upcast(timer_t,__class_Timer,timer));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_TIMER_H__ */
