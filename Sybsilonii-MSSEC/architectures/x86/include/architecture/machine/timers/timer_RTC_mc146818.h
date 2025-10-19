
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    timer_RTC_mc146818.h                                                            **
 **  Description: Interface to the x86 mc146818 Real-Time Clock (RTC) controller.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The MC146818 is a Real-Time Clock (RTC) timer with three distinct freatures:                 **
 **                                                                                               **
 **   1. A time of day clock with alaram.                                                         **
 **   2. A periodic interrupt and square wave generator.                                          **
 **   3. Low power static RAM (SRAM) of 50 bytes.                                                 **
 **                                                                                               **
 **  The static RAM of the MC146818 consists of 50 general purpose addressable bytes, 10 bytes    **
 **  of which the timer, calendar and alarm data are stored and kept, and 4 control and status    **
 **  bytes. All 64 bytes are directly addressable and accessable by the host processor.           **
 **  The host processor can obtain the time and calendar information and initialize the time,     **
 **  calendar and alarm data by reading and writing to speific RAM locations within the MC146818. **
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
#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_RTC_MC146818_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_RTC_MC146818_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/primitives/ioport.h>
#include <architecture/machine/ioports.h>
#include <classes/timer.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/*
 * Time registers
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_mc146818_REG_SECONDS			0x00	/* Time of year - Seconds (0-59) */
#define __arch_x86_mc146818_REG_MINUTES			0x02	/* Time of year - Minutes (0-59) */
#define __arch_x86_mc146818_REG_HOURS				0x04	/* Time of year - Hours (0-23) */
#define __arch_x86_mc146818_REG_ALARM_SECS		0x01	/* Alarm - Seconds */
#define __arch_x86_mc146818_REG_ALARM_MINS		0x03	/* Alarm - Minutes */
#define __arch_x86_mc146818_REG_ALARM_HOURS		0x05	/* Alaram - Hours */
#define __arch_x86_mc146818_REG_DAY_OF_WEEK		0x06	/* Time of year - Day of week (1-7) */
#define __arch_x86_mc146818_REG_DAY_OF_MONTH		0x07	/* Time of year - Day of month (1-31) */
#define __arch_x86_mc146818_REG_MONTH				0x08	/* Time of year - Month of year (1-12) */
#define __arch_x86_mc146818_REG_YEAR				0x09	/* Time of year - Years in century (0-99) */

/*
 * Control Register A
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_mc146818_REG_CTRL_A						0x0A	/* Control register A */
#define __arch_x86_mc146818_REG_CTRL_A_RATE_MASK		0x0F	/* Control register A - interrupt rate select mask */
#define __arch_x86_mc146818_REG_CTRL_A_DIV_MASK			0x70	/* Control register A - divisor select mask */
#define __arch_x86_mc146818_REG_CTRL_A_UIP				0x80	/* Control register A - update in prograss (RO) */

/*
 * Control Register B
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_mc146818_REG_CTRL_B					0x0B	/* Control register B */
#define __arch_x86_mc146818_REG_CTRL_B_DSTE			0x01	/* Control register B - 1b: Daylight Savings Time Enable */
#define __arch_x86_mc146818_REG_CTRL_B_24H_AMPM		0x02	/* Control register B - 1b: 24-hour mode (0b: AM/PM) */
#define __arch_x86_mc146818_REG_CTRL_B_BINARY		0x04	/* Control register B - 1b: Binary mode (0b: BCD) */
#define __arch_x86_mc146818_REG_CTRL_B_SQWEN			0x08	/* Control register B - 1b: Square Wave Enable */
#define __arch_x86_mc146818_REG_CTRL_B_UEIE			0x10	/* Control register B - 1b: Update End Interrupt Enable */
#define __arch_x86_mc146818_REG_CTRL_B_AIE			0x20	/* Control register B - 1b: Alaram Interrupt Enable */
#define __arch_x86_mc146818_REG_CTRL_B_PIE			0x40	/* Control register B - 1b: Periodic Interrupt Enable */
#define __arch_x86_mc146818_REG_CTRL_B_SET			0x80	/* Control register B - 1b: Time set enable (0b: No update) */

/*
 * Control Register C
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_mc146818_REG_CTRL_C					0x0B	/* Control register C (RO) */
#define __arch_x86_mc146818_REG_CTRL_C_UEIF			0x10	/* Control register C - Update End Interrupt Flag */
#define __arch_x86_mc146818_REG_CTRL_C_AIF			0x20	/* Control register C - Alaram Interrupt Flag */
#define __arch_x86_mc146818_REG_CTRL_C_PIF			0x40	/* Control register C - Periodic Interrupt Flag */
#define __arch_x86_mc146818_REG_CTRL_C_IRQF			0x80	/* Control register C - Interrupt Request Pending Flag */

/*
 * Control Register D
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_mc146818_REG_CTRL_D					0x0C	/* Control register D (RO) */
#define __arch_x86_mc146818_REG_CTRL_D_VRT			0x10	/* Control register D - Valid RAM and Time */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Timebase (divider selector)
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef enum __arch_x86_mc146818_timebase {
	__arch_x86_mc146818_Timebase_4MHz	=	0x00,	/* 4 MHz */
	__arch_x86_mc146818_Timebase_1MHz	=	0x10,	/* 1 MHz */
	__arch_x86_mc146818_Timebase_32KHz	=	0x20,	/* 32 KHz */
	__arch_x86_mc146818_Timebase_None	=	0x60,
	__arch_x86_mc146818_Timebase_Reset	=	0x70,
} __arch_x86_mc146818_timebase_t;

/*
 * Periodic interrupt rate selector
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef enum __arch_x86_mc146818_intr_rate {
	__arch_x86_mc146818_INT_Rate_None		=	0x00,	/* No interrupt */
	__arch_x86_mc146818_INT_Rate_1			=	0x01,
	__arch_x86_mc146818_INT_Rate_2			=	0x02,
	__arch_x86_mc146818_INT_Rate_8192Hz		=	0x03,	/* 8192 Hz */
	__arch_x86_mc146818_INT_Rate_4096Hz		=	0x04,	/* 4096 Hz */
	__arch_x86_mc146818_INT_Rate_2048Hz		=	0x05,	/* 2048 Hz */
	__arch_x86_mc146818_INT_Rate_1024Hz		=	0x06,	/* 1024 Hz */
	__arch_x86_mc146818_INT_Rate_512Hz		=	0x07,	/* 512 Hz */
	__arch_x86_mc146818_INT_Rate_256Hz		=	0x08,	/* 256 Hz */
	__arch_x86_mc146818_INT_Rate_128Hz		=	0x09,	/* 128 Hz */
	__arch_x86_mc146818_INT_Rate_64Hz		=	0x0A,	/* 64 Hz */
	__arch_x86_mc146818_INT_Rate_32Hz		=	0x0B,	/* 32 Hz */
	__arch_x86_mc146818_INT_Rate_16Hz		=	0x0C,	/* 16 Hz */
	__arch_x86_mc146818_INT_Rate_8Hz			=	0x0D,	/* 8 Hz */
	__arch_x86_mc146818_INT_Rate_4Hz			=	0x0E,	/* 4 Hz */
	__arch_x86_mc146818_INT_Rate_2Hz			=	0x0F,	/* 2 Hz */
} __arch_x86_mc146818_intr_rate_t;

/*
 * CMOS NVRAM
 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_mc146818_REG_NVRAM_START_OFFSET		0x0E	/* Start offset of CMOS NVRAM */
#define __arch_x86_mc146818_REG_NVRAM_SIZE				50		/* Size in bytes of CMOS NVRAM (50 bytes) */

#ifndef __ASSEMBLY__

typedef volatile struct __arch_x86_RTC_mc146818_MMIO_registers {

	/*
	 * Time registers
	 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

			uint8_t reg_Seconds;			/* 0x00 - Time of year - Seconds (0-59) */
			uint8_t reg_Alarm_Secs;		/* 0x01 - Alarm - Seconds */
			uint8_t reg_Minutes;			/* 0x02 - Time of year - Minutes (0-59) */
			uint8_t reg_Alarm_Mins;		/* 0x03 - Alarm - Minutes */
			uint8_t reg_Hours;			/*	0x04 - Time of year - Hours (0-23) */
			uint8_t reg_Alarm_Hours;	/*	0x05 - Alaram - Hours */
			uint8_t reg_Day_of_Week;	/*	0x06 - Time of year - Day of week (1-7) */
			uint8_t reg_Day_of_Month;	/*	0x07 - Time of year - Day of month (1-31) */
			uint8_t reg_Month;			/*	0x08 - Time of year - Month of year (1-12) */
			uint8_t reg_Year;				/* 0x09- Time of year - Years in century (0-99) */

	/*
	 * Control registers
	 * ___________________________________________________________________________________________ ░░░▒▒▓█ */

			uint8_t reg_Ctrl_A;			/* 0x0A - Control register A */
			uint8_t reg_Ctrl_B;			/* 0x0B - Control register B */
	const uint8_t reg_Ctrl_C;			/* 0x0B - Control register C (RO) */
	const uint8_t reg_Ctrl_D;			/* 0x0C - Control register D (RO) */

} __arch_x86_RTC_mc146818_MMIO_registers_t;

/*
 * struct __arch_x86_RTC_mc146818 - The abstraction for a x86 mc146818 Real-Time Clock (RTC)
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_RTC_mc146818 {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const timer_t _baseclass_;	/* __arch_x86_mc146818_RTC : timer (__arch_x86_mc146818_RTC is a timer) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	volatile __arch_x86_RTC_mc146818_MMIO_registers_t	*	reg_space;

	__arch_x86_mc146818_timebase_t								timebase_frequency;
	__arch_x86_mc146818_intr_rate_t								interrupt_rate;
	unsigned long														configuration;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_RTC_mc146818_t;

#define __arch_x86_hal_to_RTC_mc146818_timer(_obj)		(upcast(__arch_x86_RTC_mc146818_t,__arch_x86_class_RTC_mc146818,(_obj)))
#define __arch_x86_object_is_RTC_mc146818_timer(_obj)	(dynamic_cast(__arch_x86_RTC_mc146818_t,__arch_x86_class_RTC_mc146818,(_obj)) != NULL)

typedef struct __arch_x86_oca_RTC_mc146818_construction_arguments {
	__oca_timer_construction_arguments_t	tca;
	__arch_x86_mc146818_timebase_t			timebase_frequency;
	__arch_x86_mc146818_intr_rate_t			interrupt_rate;
	unsigned long									configuration;
} __arch_x86_oca_RTC_mc146818_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __arch_x86_class_RTC_mc146818;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __arch_x86_RTC_mc146818_t*
	__arch_x86_RTC_mc146818_allocate (const_string name, const memory_allocator_t* A, status_t* status OPTIONAL,
		__arch_x86_mc146818_timebase_t timebase_frequency, __arch_x86_mc146818_intr_rate_t, unsigned long config,
		void* parent OPTIONAL, void* cookie OPTIONAL);

static inline __arch_x86_RTC_mc146818_t*
	__arch_x86_RTC_mc146818_initialize (__arch_x86_RTC_mc146818_t* timer, const char* name, status_t* status OPTIONAL,
		__arch_x86_mc146818_timebase_t timebase_frequency, __arch_x86_mc146818_intr_rate_t, unsigned long config,
		void* parent OPTIONAL, void *const cookie OPTIONAL);

static inline uint8_t __x86_RTC_mc146818_read (__arch_x86_RTC_mc146818_t *const timer, unsigned int reg);
static inline void __x86_RTC_mc146818_write (__arch_x86_RTC_mc146818_t *const timer, unsigned int reg, uint8_t value);

extern unsigned long __x86_RTC_mc146818_tmbase2freq (__arch_x86_mc146818_timebase_t timebase);
extern unsigned long __x86_RTC_mc146818_intrate2freq (__arch_x86_mc146818_intr_rate_t intr_rate);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __arch_x86_RTC_mc146818_allocate
 * --------------------------------------------------------------------------------------------------------
 * Description   : Create a new mc146818 Real-Time Clock (RTC) timer and allocate required resources.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new mc146818 RTC timer.
 * Return        : The newly created mc146818 RTC timer or NULL in case of insufficient allocator's space.
 **********************************************************************************************************/

static inline __arch_x86_RTC_mc146818_t*
__arch_x86_RTC_mc146818_allocate (const_string name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
											 const __arch_x86_mc146818_timebase_t timebase_frequency,
											 const __arch_x86_mc146818_intr_rate_t int_rate, const unsigned long config,
											 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,status=%p,timebase_frequency=%lu,int_rate=%lu,config=0x%lx,parent=%p,cookie=%p",
		name, A, status, timebase_frequency, int_rate, config, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__arch_x86_oca_RTC_mc146818_construction_arguments_t x86RTC_mc146818_ca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.timebase_frequency = timebase_frequency,
		.interrupt_rate = int_rate,
		.configuration = config,
	};

	return new (__arch_x86_class_RTC_mc146818, A, status, &x86RTC_mc146818_ca);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Name : __arch_x86_RTC_mc146818_initialize
 * --------------------------------------------------------------------------------------------------------
 * Description   : Initialize a mc146818 Real-Time Clock (RTC) timer and allocate required resources.
 * --------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the mc146818 RTC timer.
 * Return        : The initialized mc146818 RTC timer or NULL in case of insufficient allocator's space.
 **********************************************************************************************************/

static inline __arch_x86_RTC_mc146818_t*
__arch_x86_RTC_mc146818_initialize (__arch_x86_RTC_mc146818_t* timer, const char* name, status_t *const status OPTIONAL,
												const __arch_x86_mc146818_timebase_t timebase_frequency,
												const __arch_x86_mc146818_intr_rate_t int_rate, const unsigned long config,
												void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("timer=%p,name=%p,timebase_frequency=%lu,int_rate=%lu,config=0x%lx,parent=%p,cookie=%p",
		timer, name, timebase_frequency, int_rate, config, parent, cookie);

	function_precondition ( timer != NULL );
	function_precondition ( name != NULL );

	__arch_x86_oca_RTC_mc146818_construction_arguments_t x86RTC_mc146818_ca = {
		.tca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
		.timebase_frequency = timebase_frequency,
		.interrupt_rate = int_rate,
		.configuration = config,
	};

	return init (timer, __arch_x86_class_RTC_mc146818, status, &x86RTC_mc146818_ca);
}

static inline void
__arch_x86_RTC_mc146818_delete (__arch_x86_RTC_mc146818_t *const timer)
{
	delete(timer);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  Accessor and control functions implementation   |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline uint8_t
__x86_RTC_mc146818_read (__arch_x86_RTC_mc146818_t *const timer, const unsigned int reg)
{
	debug_printf_function_trace("timer=%p,reg=0x%x", timer, reg);

	function_precondition ( timer != NULL );

	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC, reg);
	return __x86_ioport_inb(__arch_x86_IO_CMOS_RTC_DATA_PORT);
}

static inline void
__x86_RTC_mc146818_write (__arch_x86_RTC_mc146818_t *const timer, const unsigned int reg, const uint8_t value)
{
	debug_printf_function_trace("timer=%p,reg=0x%x,value=0x%x", timer, reg, value);

	function_precondition ( timer != NULL );

	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC, reg);
	__x86_ioport_outb(__arch_x86_IO_CMOS_RTC_DATA_PORT, value);
}

static inline unsigned long
__x86_RTC_mc146818_tmbase2frequency (__arch_x86_mc146818_timebase_t timebase)
{
	debug_printf_function_trace("timebase=%lu", timebase);

	switch ( timebase ) {

	case __arch_x86_mc146818_Timebase_4MHz:	return 4 * 1000 * 1000;
	case __arch_x86_mc146818_Timebase_1MHz:	return 1 * 1000 * 1000;
	case __arch_x86_mc146818_Timebase_32KHz:	return 32 * 1000;
	default:
		return 0;

	} /* switch */

	return 0;
}

static inline unsigned long
__x86_RTC_mc146818_intrate2frequency (__arch_x86_mc146818_intr_rate_t intr_rate)
{
	debug_printf_function_trace("intr_rate=%lu", intr_rate);

	switch ( intr_rate ) {

	case __arch_x86_mc146818_INT_Rate_8192Hz:	return 8 * 1024;
	case __arch_x86_mc146818_INT_Rate_4096Hz:	return 4 * 1024;
	case __arch_x86_mc146818_INT_Rate_2048Hz:	return 2 * 1024;
	case __arch_x86_mc146818_INT_Rate_1024Hz:	return 1 * 1024;
	case __arch_x86_mc146818_INT_Rate_512Hz:	return 512;
	case __arch_x86_mc146818_INT_Rate_256Hz:	return 256;
	case __arch_x86_mc146818_INT_Rate_128Hz:	return 128;
	case __arch_x86_mc146818_INT_Rate_64Hz:	return 64;
	case __arch_x86_mc146818_INT_Rate_32Hz:	return 32;
	case __arch_x86_mc146818_INT_Rate_16Hz:	return 16;
	case __arch_x86_mc146818_INT_Rate_8Hz:		return 8;
	case __arch_x86_mc146818_INT_Rate_4Hz:		return 4;
	case __arch_x86_mc146818_INT_Rate_2Hz:		return 2;
	default:
		return 0;

	} /* switch */

	return 0;
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_RTC_MC146818_H__ */
