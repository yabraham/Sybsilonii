
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_PIT_i8254.h                                                               **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_PIT_i8254_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_PIT_i8254_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/machine/delay.h>
#include <architecture/machine/ioports.h>
#include <classes/timer.h>

#define __x86_IOPORT_orig(x)	__x86_IOPORT(x)

#undef __x86_IOPORT
#define __x86_IOPORT(x)	x

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef CONFIG_ARCH_x86_i8254_TIMER_FREQUENCY
#	define CONFIG_ARCH_x86_i8254_TIMER_FREQUENCY	1193182
#endif

#define __arch_x86_i8253_SELCOUNTER_0		0x00
#define __arch_x86_i8253_SELCOUNTER_1		0x40
#define __arch_x86_i8253_SELCOUNTER_2		0x80
#define __arch_x86_i8254_SELCOUNTER_3		0x20
#define __arch_x86_i8254_MODE_TERMCOUNT	0x00	/* Mode 0: Interrupt on terminal count */
#define __arch_x86_i8254_MODE_ONESHOT		0x02	/* Mode 1: Programmable one-shot timer */
#define __arch_x86_i8254_MODE_RATEGEN		0x04	/* Mode 2: Rate generator timer */
#define __arch_x86_i8254_MODE_SQWAVE		0x06	/* Mode 3: Square wave timer */
#define __arch_x86_i8254_MODE_SWSTROBE		0x08	/* Mode 4: Software-triggered strobe */
#define __arch_x86_i8254_MODE_HWSTROBE		0x0A	/* Mode 5: Hardware-triggered strobe */
#define __arch_x86_i8254_LATCH				0x00	/* Latch counter for reading */
#define __arch_x86_i8254_16BIT				0x30	/* 16bit counter, LSB first */
#define __arch_x86_i8254_BCD					0x01	/* Count in Binary-Coded Decimal (BCD) */
#define __arch_x86_i8254_LSB					0x10	/* The Least Significant Byte (LSB) comes first */
#define __arch_x86_i8254_MSB					0x20	/* The Most Significant Byte (MSB) comes first */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_PIT_i8254_counter {
	__arch_x86_PIT_i8254_counter_invalid	= 0,
	__arch_x86_i8254_counter_0					= __arch_x86_IO_TIMER_i8253_COUNTER_0,
	__arch_x86_i8254_counter_1					= __arch_x86_IO_TIMER_i8253_COUNTER_1,
	__arch_x86_i8254_counter_2					= __arch_x86_IO_TIMER_i8253_COUNTER_2,
	__arch_x86_i8254_counter_3					= __arch_x86_IO_TIMER_i8254_COUNTER_3,
	__arch_x86_i8254_nr_counters,
} __arch_x86_PIT_i8254_counter_t;

typedef enum __arch_x86_PIT_i8254_mode {
	__arch_x86_i8254_mode_Invalid			= 0,
	__arch_x86_i8254_mode_Terminal_Count	= __arch_x86_i8254_MODE_TERMCOUNT,	/* Mode 0: Interupt on terminal count */
	__arch_x86_i8254_mode_OneShot				= __arch_x86_i8254_MODE_ONESHOT,		/* Mode 1: Programmable one-shot timer */
	__arch_x86_i8254_mode_Rate_Generator	= __arch_x86_i8254_MODE_RATEGEN ,	/* Mode 2: Rate generator timer */
	__arch_x86_i8254_mode_Square_Wave		= __arch_x86_i8254_MODE_SQWAVE,		/* Mode 3: Square wave timer */
	__arch_x86_i8254_mode_SW_Strobe			= __arch_x86_i8254_MODE_SWSTROBE,	/* Mode 4: Software-triggered strobe */
	__arch_x86_i8254_mode_HW_Strobe			= __arch_x86_i8254_MODE_HWSTROBE,	/* Mode 5: Hardware-triggered strobe */
	__arch_x86_i8254_mode_16bit				= __arch_x86_i8254_16BIT,				/* 16bit counter, LSB first */
	__arch_x86_i8254_mode_BCD					= __arch_x86_i8254_BCD,					/* Count in Binary-Coded Decimal (BCD) */
	__arch_x86_i8254_mode_LSB					= __arch_x86_i8254_LSB,					/* The Least Significant Byte (LSB) comes first */
	__arch_x86_i8254_mode_MSB					= __arch_x86_i8254_MSB,					/* The Most Significant Byte (MSB) comes first */
	__arch_x86_i8254_nr_modes,
} __arch_x86_PIT_i8254_mode_t;

typedef enum __x86_i8254_PIT_status_code {
	__x86_Status_X_i8254_PIT_Status_Invalid	= 0,
	__x86_Status_X_i8254_PIT_Counter_Invalid	= 1,	/* Counter is not available */
	__x86_Status_X_i8254_PIT_Mode_Invalid,				/* Mode is invalid (unrecognized) */
	__x86_Status_X_i8254_PIT_nr_modes,
} __x86_i8254_PIT_status_code_t;

#undef __x86_IOPORT
#define __x86_IOPORT(x)	__x86_mk_IOPORT(x)

/*
 * struct __arch_x86_PIT_i8254 - The abstraction for a x86 i8254 Programmable Interval Timer (PIT)
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_PIT_i8254 {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const timer_t _baseclass_;	/* __arch_x86_i8254_PIT : timer (__arch_x86_i8254_PIT is a timer) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	unsigned long	base_frequency;
	unsigned int	countdown_base;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_PIT_i8254_t;

#define __arch_x86_hal_to_PIT_i8254_timer(_obj)		(upcast(__arch_x86_PIT_i8254_t,__arch_x86_class_PIT_i8254,(_obj)))
#define __arch_x86_object_is_PIT_i8254_timer(_obj)	(dynamic_cast(__arch_x86_PIT_i8254_t,__arch_x86_class_PIT_i8254,(_obj)) != NULL)

typedef struct __arch_x86_oca_PIT_i8254_construction_arguments {
	__oca_timer_construction_arguments_t	tca;
	unsigned long									base_frequency;
} __arch_x86_oca_PIT_i8254_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __arch_x86_class_PIT_i8254;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __arch_x86_PIT_i8254_t*
	__arch_x86_PIT_i8254_allocate (const_string name, const memory_allocator_t* A, status_t* status OPTIONAL,
		unsigned long base_frequency, void* parent OPTIONAL, void* cookie OPTIONAL);

static inline __arch_x86_PIT_i8254_t*
	__arch_x86_PIT_i8254_initialize (__arch_x86_PIT_i8254_t* i8254timer, const char* name, status_t* status OPTIONAL,
		const unsigned long base_frequency, void* parent OPTIONAL, void *const cookie OPTIONAL);

/* ____________________________________________________________________________________________________________________
 * Utility functions */

static inline status_t __arch_x86_PIT_i8254_delay
	(const __arch_x86_PIT_i8254_t* i8254timer, __arch_x86_PIT_i8254_counter_t counter, unsigned long microseconds);

static inline status_t __arch_x86_PIT_i8254_get_tick
	(const __arch_x86_PIT_i8254_t* i8254timer, __arch_x86_PIT_i8254_counter_t counter, unsigned long* tick);

static inline status_t __arch_x86_PIT_i8254_set_mode
	(__arch_x86_PIT_i8254_t* i8254timer, __arch_x86_PIT_i8254_counter_t counter, __arch_x86_PIT_i8254_mode_t mode);

static inline status_t __arch_x86_PIT_i8254_set_counter
	(__arch_x86_PIT_i8254_t* i8254timer, __arch_x86_PIT_i8254_counter_t counter, unsigned long value);

static inline status_t __arch_x86_PIT_i8254_reset_counter (__arch_x86_PIT_i8254_t* i8254timer, __arch_x86_PIT_i8254_counter_t counter);

static inline unsigned long __arch_x86_PIT_i8254_gettick_c0 (const __arch_x86_PIT_i8254_t* i8254timer);
static inline unsigned long __arch_x86_PIT_i8254_gettick_c1 (const __arch_x86_PIT_i8254_t* i8254timer);
static inline unsigned long __arch_x86_PIT_i8254_gettick_c2 (const __arch_x86_PIT_i8254_t* i8254timer);
static inline unsigned long __arch_x86_PIT_i8254_gettick_c3 (const __arch_x86_PIT_i8254_t* i8254timer);

static inline status_t __arch_x86_PIT_i8254_delay_c0(const __arch_x86_PIT_i8254_t* i8254timer, unsigned long microseconds);
static inline status_t __arch_x86_PIT_i8254_delay_c1(const __arch_x86_PIT_i8254_t* i8254timer, unsigned long microseconds);
static inline status_t __arch_x86_PIT_i8254_delay_c2(const __arch_x86_PIT_i8254_t* i8254timer, unsigned long microseconds);
static inline status_t __arch_x86_PIT_i8254_delay_c3(const __arch_x86_PIT_i8254_t* i8254timer, unsigned long microseconds);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_allocate
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Create a new Programmable Interval Time (PIT) i8254 timer and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new PIT i8254 timer.
 * Return        : The newly created PIT i8254 timer or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline __arch_x86_PIT_i8254_t*
__arch_x86_PIT_i8254_allocate (const_string name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
										 const unsigned long base_frequency, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,status=%p,base_frequency=%lu,parent=%p,cookie=%p",
		name, A, status, base_frequency, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__arch_x86_oca_PIT_i8254_construction_arguments_t x86PIT_i8254_ca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.base_frequency = base_frequency,
	};

	return new (__arch_x86_class_PIT_i8254, A, status, &x86PIT_i8254_ca);
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_initialize
 * -----------------------------------------------------------------------------------------------------------
 * Description   : Initialize a Programmable Interval Time (PIT) i8254 timer and allocate required resources.
 * -----------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the PIT i8254 timer.
 * Return        : The initialized PIT i8254 timer or NULL in case of insufficient allocator's space.
 *************************************************************************************************************/

static inline __arch_x86_PIT_i8254_t*
__arch_x86_PIT_i8254_initialize (__arch_x86_PIT_i8254_t* i8254timer, const char* name, status_t *const status OPTIONAL,
											const unsigned long base_frequency, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("i8254timer=%p,name=%p,status=%p,base_frequency=%lu,parent=%p,cookie=%p",
		i8254timer, name, status, base_frequency, parent, cookie);

	function_precondition ( i8254timer != NULL );
	function_precondition ( name != NULL );

	__arch_x86_oca_PIT_i8254_construction_arguments_t x86PIT_i8254_ca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.base_frequency = base_frequency,
	};

	return init (i8254timer, __arch_x86_class_PIT_i8254, status, &x86PIT_i8254_ca);
}

static inline void
__arch_x86_PIT_i8254_delete (__arch_x86_PIT_i8254_t *const i8254timer)
{
	delete(i8254timer);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                               _                                             //
 //  |  Utility and control functions implementation   |                                            //
 //  V                                                 V                                            //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_get_tick
 * Description   : Return the current tick value of the counter @counter of the i8254 PIT timer @i8254timer into @tick.
 * Return        : SUCCESS if everything went well, otherwise __x86_Status_X_i8254_PIT_Counter_Invalid if the given
 *                 @counter is invalid (not supported).
 ***********************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_get_tick (const __arch_x86_PIT_i8254_t *const i8254timer, const __arch_x86_PIT_i8254_counter_t counter,
										 unsigned long *const tick)
{
	debug_printf_function_trace("i8254timer=%p", i8254timer);

	function_precondition ( i8254timer != NULL );

	define_function_error(__x86_Status_X_i8254_PIT_Counter_Invalid, "The requested counter of the i8254 PIT is invalid");

	switch ( counter ) { /* Select the appropriate counter register */

	case __arch_x86_i8254_counter_0: *tick = __arch_x86_PIT_i8254_gettick_c0(i8254timer); break;
	case __arch_x86_i8254_counter_1: *tick = __arch_x86_PIT_i8254_gettick_c1(i8254timer); break;
	case __arch_x86_i8254_counter_2: *tick = __arch_x86_PIT_i8254_gettick_c2(i8254timer); break;
	case __arch_x86_i8254_counter_3: *tick = __arch_x86_PIT_i8254_gettick_c3(i8254timer); break;

	default:
		return function_error_reference(__x86_Status_X_i8254_PIT_Counter_Invalid);

	} /* switch */

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_delay
 * Description   : Delay execution for a specific number of milliseconds with counter @counter of the i8254
 *                 PIT timer @i8254timer.
 *************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_delay (const __arch_x86_PIT_i8254_t *const i8254timer, const __arch_x86_PIT_i8254_counter_t counter,
									 unsigned long microseconds)
{
	debug_printf_function_trace("i8254timer=%p,counter=%u,microseconds=%lu", i8254timer, counter, microseconds);

	function_precondition ( i8254timer != NULL );

	register long delay = (microseconds * i8254timer->base_frequency) / 1000000;
	unsigned long initial_tick, current_tick;

	status_t status = __arch_x86_PIT_i8254_get_tick(i8254timer, counter, &initial_tick);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	debug_printf_trace("i8254_timer=%p: counter %u: initial_tick=%ld, delay=%ld.",
		i8254timer, counter, initial_tick, delay);

	while ( delay > 1 ) {
		__arch_x86_PIT_i8254_get_tick(i8254timer, counter, &current_tick);
		/* take care of wrap around cases */
		if ( current_tick > initial_tick )	delay -= i8254timer->countdown_base - (current_tick - initial_tick);
		else											delay -= initial_tick - current_tick;
		initial_tick = current_tick;
		__arch_x86_cpu_pause();
	}

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_gettick_c0
 * Description   : Return the current tick value of counter 0 of i8254 PIT @i8254timer.
 *************************************************************************************************************/

static inline unsigned long
__arch_x86_PIT_i8254_gettick_c0 (const __arch_x86_PIT_i8254_t *const i8254timer)
{
	debug_printf_function_trace("i8254timer=%p", i8254timer);

	function_precondition ( i8254timer != NULL );

	/* Select the counter 0 and latch it for reading */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_MODE_012, __arch_x86_i8253_SELCOUNTER_0 | __arch_x86_i8254_LATCH);

	/* Read the counter's current (latched) value:
	 * . First I/O Read contains the least significant byte (LSB)
	 * . Second I/O Read contains the most significant byte (MSB) */
	const unsigned int counter_l = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_0);
	const unsigned int counter_h = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_0);

	return (counter_h << 8) | counter_l;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_gettick_c1
 * Description   : Return the current tick value of counter 1 of i8254 PIT @i8254timer.
 *************************************************************************************************************/

static inline unsigned long
__arch_x86_PIT_i8254_gettick_c1 (const __arch_x86_PIT_i8254_t *const i8254timer)
{
	debug_printf_function_trace("i8254timer=%p", i8254timer);

	function_precondition ( i8254timer != NULL );

	/* Select the counter 1 and latch it for reading */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_MODE_012, __arch_x86_i8253_SELCOUNTER_1 | __arch_x86_i8254_LATCH);

	/* Read the counter's current (latched) value:
	 * . First I/O Read contains the least significant byte (LSB)
	 * . Second I/O Read contains the most significant byte (MSB) */
	const unsigned int counter_l = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_1);
	const unsigned int counter_h = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_1);

	return (counter_h << 8) | counter_l;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_gettick_c2
 * Description   : Return the current tick value of counter 2 of i8254 PIT @i8254timer.
 *************************************************************************************************************/

static inline unsigned long
__arch_x86_PIT_i8254_gettick_c2 (const __arch_x86_PIT_i8254_t *const i8254timer)
{
	debug_printf_function_trace("i8254timer=%p", i8254timer);

	function_precondition ( i8254timer != NULL );

	/* Select the counter 2 and latch it for reading */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_MODE_012, __arch_x86_i8253_SELCOUNTER_2 | __arch_x86_i8254_LATCH);

	/* Read the counter's current (latched) value:
	 * . First I/O Read contains the least significant byte (LSB)
	 * . Second I/O Read contains the most significant byte (MSB) */
	const unsigned int counter_l = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_2);
	const unsigned int counter_h = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_2);

	return (counter_h << 8) | counter_l;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_gettick_c3
 * Description   : Return the current tick value of counter 3 of i8254 PIT @i8254timer.
 *************************************************************************************************************/

static inline unsigned long
__arch_x86_PIT_i8254_gettick_c3 (const __arch_x86_PIT_i8254_t *const i8254timer)
{
	debug_printf_function_trace("i8254timer=%p", i8254timer);

	function_precondition ( i8254timer != NULL );

	/* Select the counter 3 and latch it for reading */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8254_MODE_3, __arch_x86_i8254_SELCOUNTER_3 | __arch_x86_i8254_LATCH);

	/* Read the counter's current (latched) value:
	 * . First I/O Read contains the least significant byte (LSB)
	 * . Second I/O Read contains the most significant byte (MSB) */
	const unsigned int counter_l = __x86_ioport_inb(__arch_x86_IO_TIMER_i8254_COUNTER_3);
	const unsigned int counter_h = __x86_ioport_inb(__arch_x86_IO_TIMER_i8254_COUNTER_3);

	return (counter_h << 8) | counter_l;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_delay_c0
 * Description   : Delay execution for a specific number of milliseconds with counter 0 of the i8254 PIT @i8254timer.
 *********************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_delay_c0 (const __arch_x86_PIT_i8254_t *const i8254timer, unsigned long microseconds)
{
	debug_printf_function_trace("i8254timer=%p,microseconds=%lu", i8254timer, microseconds);

	function_precondition ( i8254timer != NULL );

	register long delay = (microseconds * i8254timer->base_frequency) / 1000000;
	unsigned long initial_tick = __arch_x86_PIT_i8254_gettick_c0(i8254timer);

	debug_printf_trace("i8254_timer=%p: initial_tick=%ld, delay=%ld.", i8254timer, initial_tick, delay);

	while ( delay > 1 ) {
		unsigned long current_tick = __arch_x86_PIT_i8254_gettick_c0(i8254timer);
		/* take care of wrap around cases */
		if ( current_tick > initial_tick )	delay -= i8254timer->countdown_base - (current_tick - initial_tick);
		else											delay -= initial_tick - current_tick;
		initial_tick = current_tick;
		__arch_x86_cpu_pause();
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_delay_c1
 * Description   : Delay execution for a specific number of milliseconds with counter 1 of the i8254 PIT @i8254timer.
 *********************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_delay_c1 (const __arch_x86_PIT_i8254_t *const i8254timer, unsigned long microseconds)
{
	debug_printf_function_trace("i8254timer=%p,microseconds=%lu", i8254timer, microseconds);

	function_precondition ( i8254timer != NULL );

	register long delay = (microseconds * i8254timer->base_frequency) / 1000000;
	unsigned long initial_tick = __arch_x86_PIT_i8254_gettick_c1(i8254timer);

	debug_printf_trace("i8254_timer=%p: initial_tick=%ld, delay=%ld.", i8254timer, initial_tick, delay);

	while ( delay > 1 ) {
		unsigned long current_tick = __arch_x86_PIT_i8254_gettick_c1(i8254timer);
		/* take care of wrap around cases */
		if ( current_tick > initial_tick )	delay -= i8254timer->countdown_base - (current_tick - initial_tick);
		else											delay -= initial_tick - current_tick;
		initial_tick = current_tick;
		__arch_x86_cpu_pause();
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_delay_c2
 * Description   : Delay execution for a specific number of milliseconds with counter 2 of the i8254 PIT @i8254timer.
 *********************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_delay_c2 (const __arch_x86_PIT_i8254_t *const i8254timer, unsigned long microseconds)
{
	debug_printf_function_trace("i8254timer=%p,microseconds=%lu", i8254timer, microseconds);

	function_precondition ( i8254timer != NULL );

	register long delay = (microseconds * i8254timer->base_frequency) / 1000000;
	unsigned long initial_tick = __arch_x86_PIT_i8254_gettick_c2(i8254timer);

	debug_printf_trace("i8254_timer=%p: initial_tick=%ld, delay=%ld.", i8254timer, initial_tick, delay);

	while ( delay > 1 ) {
		unsigned long current_tick = __arch_x86_PIT_i8254_gettick_c2(i8254timer);
		/* take care of wrap around cases */
		if ( current_tick > initial_tick )	delay -= i8254timer->countdown_base - (current_tick - initial_tick);
		else											delay -= initial_tick - current_tick;
		initial_tick = current_tick;
		__arch_x86_cpu_pause();
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_delay_c3
 * Description   : Delay execution for a specific number of milliseconds with counter 3 of the i8254 PIT @i8254timer.
 *********************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_delay_c3 (const __arch_x86_PIT_i8254_t *const i8254timer, unsigned long microseconds)
{
	debug_printf_function_trace("i8254timer=%p,microseconds=%lu", i8254timer, microseconds);

	function_precondition ( i8254timer != NULL );

	register long delay = (microseconds * i8254timer->base_frequency) / 1000000;
	unsigned long initial_tick = __arch_x86_PIT_i8254_gettick_c3(i8254timer);

	debug_printf_trace("i8254_timer=%p: initial_tick=%ld, delay=%ld.", i8254timer, initial_tick, delay);

	while ( delay > 1 ) {
		unsigned long current_tick = __arch_x86_PIT_i8254_gettick_c3(i8254timer);
		/* take care of wrap around cases */
		if ( current_tick > initial_tick )	delay -= i8254timer->countdown_base - (current_tick - initial_tick);
		else											delay -= initial_tick - current_tick;
		initial_tick = current_tick;
		__arch_x86_cpu_pause();
	}

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_set_counter
 * Description   : Set counter @count of the i8254 PIT @i8254timer to the value @value.
 * Return        : SUCCESS if everything went well, otherwise __x86_Status_X_i8254_PIT_Counter_Invalid if
 *                 the given @counter is invalid (not supported).
 *************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_set_counter (__arch_x86_PIT_i8254_t *const i8254timer, const __arch_x86_PIT_i8254_counter_t counter,
											 const unsigned long value)
{
	debug_printf_function_trace("i8254timer=%p,counter=%u,value=%lu", i8254timer, counter, value);

	function_precondition ( i8254timer != NULL );

	define_function_error(__x86_Status_X_i8254_PIT_Counter_Invalid, "The requested counter of the i8254 PIT is invalid");

	switch ( counter ) {

	case __arch_x86_i8254_counter_0:
	case __arch_x86_i8254_counter_1:
	case __arch_x86_i8254_counter_2:
	case __arch_x86_i8254_counter_3:
		break;

	default:
		return function_error_reference(__x86_Status_X_i8254_PIT_Counter_Invalid);

	} /* switch */

	/* Set up the i8254 PIT's counter:
	 * . First I/O Write sets the least significant byte (LSB)
	 * . Second I/O Write sets the most significant byte (MSB) */
	__x86_ioport_outb(__x86_mk_IOPORT(counter), value & 0xff);
	__x86_ioport_outb(__x86_mk_IOPORT(counter), (value >> 8) & 0xff);

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_set_mode
 * Description   : Set the triggering mode of counter @count of i8254 PIT timer @i8254timer to @mode.
 * Return        : SUCCESS if everything went well, otherwise __x86_Status_X_i8254_PIT_Counter_Invalid if
 *                 the given @counter is invalid (not supported) or __x86_Status_X_i8254_PIT_Mode_Invalid if
 *                 the requested @mode is not recognized (not supported).
 *************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_set_mode (__arch_x86_PIT_i8254_t *const i8254timer, const __arch_x86_PIT_i8254_counter_t counter,
										 const __arch_x86_PIT_i8254_mode_t mode)
{
	debug_printf_function_trace("i8254timer=%p,mode=%u", i8254timer, mode);

	function_precondition ( i8254timer != NULL );

	define_function_error(__x86_Status_X_i8254_PIT_Counter_Invalid, "The requested counter of the i8254 PIT is invalid");
	define_function_error(__x86_Status_X_i8254_PIT_Mode_Invalid, "The requested mode of the i8254 PIT is invalid (unrecognized)");

	__arch_x86_ioport_t mode_port;
	unsigned int counter_select;

	switch ( counter ) { /* Select the appropriate counter register */

	case __arch_x86_i8254_counter_0:
		mode_port = __arch_x86_IO_TIMER_i8253_MODE_012;
		counter_select = __arch_x86_i8253_SELCOUNTER_0;
		break;

	case __arch_x86_i8254_counter_1:
		mode_port = __arch_x86_IO_TIMER_i8253_MODE_012;
		counter_select = __arch_x86_i8253_SELCOUNTER_1;
		break;

	case __arch_x86_i8254_counter_2:
		mode_port = __arch_x86_IO_TIMER_i8253_MODE_012;
		counter_select = __arch_x86_i8253_SELCOUNTER_2;
		break;

	case __arch_x86_i8254_counter_3:
		mode_port = __arch_x86_IO_TIMER_i8254_MODE_3;
		counter_select = __arch_x86_i8254_SELCOUNTER_3;
		break;

	default:
		return function_error_reference(__x86_Status_X_i8254_PIT_Counter_Invalid);

	} /* switch */

	/* Validate the appropriate triggering mode */
	switch ( mode ) {

	case __arch_x86_i8254_mode_Terminal_Count:	/* Mode 0: Interrupt on terminal count */
	case __arch_x86_i8254_mode_OneShot:				/* Mode 1: Programmable one-shot timer */
	case __arch_x86_i8254_mode_Rate_Generator:	/* Mode 2: Rate generator timer */
	case __arch_x86_i8254_mode_Square_Wave:		/* Mode 3: Square wave timer */
	case __arch_x86_i8254_mode_SW_Strobe:			/* Mode 4: Software-triggered strobe */
	case __arch_x86_i8254_mode_HW_Strobe:			/* Mode 5: Hardware-triggered strobe */
		break;

	default:
		return function_error_reference(__x86_Status_X_i8254_PIT_Mode_Invalid);

	} /* switch */

	/* Select the mode of the specified counter */
	__x86_ioport_outb(mode_port, counter_select | mode);

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_PIT_i8254_reset_counter
 * Description   : Reset counter @counter of the i8254 PIT @i8254timer to 0.
 ************************************************************************************************************/

static inline status_t
__arch_x86_PIT_i8254_reset_counter (__arch_x86_PIT_i8254_t *const i8254timer, const __arch_x86_PIT_i8254_counter_t counter)
{
	debug_printf_function_trace("i8254timer=%p,counter=%u", i8254timer, counter);
	function_precondition ( i8254timer != NULL );
	return __arch_x86_PIT_i8254_set_counter(i8254timer, counter, 0);
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_PIT_i8254_H__ */
