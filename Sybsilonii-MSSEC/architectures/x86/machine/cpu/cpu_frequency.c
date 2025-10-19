
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : machine/cpu_frequency.c                                                        **
 **  Description : Detection of a x86 CPU core and bus frequencies ratings.                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The CPU frequency can be detected using several mechanisms:                                  **
 **                                                                                               **
 **   ○ CPUID: Using CPUID Processor Frequency Information Leaf 16h: The information returned by  **
 **     CPUID leaf 16 is the Processor Base Frequency, the Maximum Frequency and the Bus (Refere- **
 **     nce) Frequency, all given in unit of MHz.                                                 **
 **                                                                                               **
 **   ○ TSC: Using the TimeStamp Counter timer: The Intel 64 and IA-32 architectures (beginning   **
 **     with the Pentium processor) define a time-stamp counter mechanism that can be used to mo- **
 **     nitor and identify the relative time occurrence of processor events.                      **
 **     The TSC can be read by the RDTSC instruction which reads the time-stamp counter and is g- **
 **     uaranteed to return a monotonically increasing unique value whenever executed, except for **
 **     a 64-bit counter wraparound.                                                              **
 **                                                                                               **
 **   ○ HPET: Using the High-Precision Event Timer (HPET):                                        **
 **                                                                                               **
 **   ○ SMBIOS: The System Management BIOS (SMBIOS) specifications address how system vendors of  **
 **     Intel architecture platforms provide their management information in a DTMF standard for- **
 **     mat that can be read and parsed by operating systems. To that end, the SMBIOS Processor   **
 **     Information (type 4) structure of the SMBIOS tables which describe some features of the   **
 **     processor has three entries that can be retreived in relation to the CPU clock frequency: **
 **     The Bus (External) Clock Frequency, the Maximum CPU Clock Frequency and the Current CPU   **
 **     Clock Frequency, all given in unit of MHz.                                                **
 **                                                                                               **
 **   ○ PIT: The i8254 Programmable Interval Timer (PIT): the one shot mode (0x34) mode of PIT,   **
 **     in which the PIT will decrease a counter at its top speed (1.19318 MHz) until its counter **
 **     reaches zero.                                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **    Volume 4: Model-Specific Registers.                                                        **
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
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 4, list and desc- **
 **  ribe all available Model-Specific Registers (MSRs).                                          **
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

#include <types.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cpuid.h>
#include <architecture/machine/timers/timer_PIT_i8254.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/cpu_vendors.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <locale/symbols.h>

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_detect_frequency_via_CPUID
 * Description   : (Attempt to) Detect the CPU core base and maximum, and bus clock frequencies using
 *                 the CPUID instruction leaf 16 and encode the details into @frequency.
 * Return        : Status (SUCCESS if frequency was successfully detected, __sys_Status_X_* otherwise)
 ********************************************************************************************************/

extern status_t
__arch_x86_cpu_detect_frequency_via_CPUID (__arch_x86_cpu_frequency_information_t *const frequency)
{
	debug_printf_function_trace("frequency=%p", frequency);
	function_precondition ( frequency != NULL );

	define_function_error(__x86_Status_X_CPU_Frequency_CPUID_Not_Available,
								 "Detection of CPU clock frequencies via CPUID instruction is not available");

	return function_error_reference(__x86_Status_X_CPU_Frequency_CPUID_Not_Available);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_detect_frequency_via_i8254_PIT
 * Description   : (Attempt to) Detect the CPU core clock frequency using the system PIT i8254-type
 *                 Programmable Interval Timer (PIT) @i8254timer and encode the details into @frequency.
 * Return        : Status (SUCCESS if frequency was successfully detected, __sys_Status_X_* otherwise)
 ********************************************************************************************************/

extern status_t
__arch_x86_cpu_detect_frequency_via_i8254_PIT (__arch_x86_cpu_frequency_information_t *const frequency,
															  __arch_x86_PIT_i8254_t *const i8254timer)
{
	debug_printf_function_trace("frequency=%p,i8254timer=%p", frequency, i8254timer);

	function_precondition ( frequency != NULL );
	function_precondition ( i8254timer != NULL );

	/* Set up the i8254 PIT's counter no. 0 to 16bit counter width, LSB first, one-shot. */
	__arch_x86_PIT_i8254_set_mode(i8254timer, __arch_x86_i8254_counter_0,
		__arch_x86_i8254_mode_16bit | __arch_x86_i8254_mode_LSB | __arch_x86_i8254_mode_OneShot);

	__arch_x86_read_timestamp_counter();
	__arch_x86_PIT_i8254_gettick_c0(i8254timer);

	/*
	 * Step 1: Compute the time overhead of the i8254 timer reading op. */

	volatile unsigned long long i8254timer_reading_overhead = __arch_x86_read_timestamp_counter();

	for ( register volatile unsigned long iter = 0; iter < 128; ++iter )
		__arch_x86_PIT_i8254_gettick_c0(i8254timer);

	i8254timer_reading_overhead = (__arch_x86_read_timestamp_counter() - i8254timer_reading_overhead) >> 7;

	/*
	 * Step 2: Compute the time overhead of the i8254 timer reset op. */

	volatile unsigned long long i8254timer_reset_overhead = __arch_x86_read_timestamp_counter();

	for ( register volatile unsigned long iter = 0; iter < 128; ++iter )
		__arch_x86_PIT_i8254_reset_counter(i8254timer, __arch_x86_i8254_counter_0);

	i8254timer_reset_overhead = (__arch_x86_read_timestamp_counter() - i8254timer_reset_overhead) >> 7;

	/*
	 * Final Step: Compute the processor core frequency. */

	const volatile unsigned long long initial_timestamp = __arch_x86_read_timestamp_counter();

	__arch_x86_PIT_i8254_reset_counter(i8254timer, __arch_x86_i8254_counter_0);

	for ( register volatile unsigned long iter = 0; iter < 1000000; ++iter );

	const volatile unsigned long counter = __arch_x86_PIT_i8254_gettick_c0(i8254timer);
	const volatile unsigned long long end_timestamp = __arch_x86_read_timestamp_counter();

	if ( unlikely ( counter == 0 ) ) {
		define_function_error(__x86_Status_X_CPU_Frequency_PIT_Not_Available,
									 "Detection of CPU clock frequency via the i8254 PIT is not supported");
		return function_error_reference(__x86_Status_X_CPU_Frequency_PIT_Not_Available);
	}

	volatile unsigned long long timestamp_diff =
		(end_timestamp >= initial_timestamp) ?
			end_timestamp - initial_timestamp : ~0ULL - initial_timestamp + end_timestamp;

	assert ( timestamp_diff >= i8254timer_reading_overhead + i8254timer_reset_overhead );
	timestamp_diff -= i8254timer_reading_overhead + i8254timer_reset_overhead;

	frequency->cpu_core_nominal_frequency =
		(timestamp_diff * i8254timer->base_frequency) / (0xFFFF /*16bit*/ - counter);

	return SUCCESS;
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_detect_frequency_via_TSC
 * Description   : (Attempt to) Detect the CPU core clock frequency using the TimeStamp Counter (TSC)
 *                 instruction RDTSC and encode the details into @frequency.
 * Return        : Status (SUCCESS if frequency was successfully detected, __sys_Status_X_* otherwise)
 ********************************************************************************************************/

extern status_t
__arch_x86_cpu_detect_frequency_via_TSC (__arch_x86_cpu_frequency_information_t *const frequency)
{
	debug_printf_function_trace("frequency=%p", frequency);
	function_precondition ( frequency != NULL );

	define_function_error(__x86_Status_X_CPU_Frequency_TSC_Not_Available,
								 "Detection of CPU frequency via the TSC clock (RDTSC instruction) is not available");

	return function_error_reference(__x86_Status_X_CPU_Frequency_TSC_Not_Available);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_detect_frequency_via_HPET
 * Description   : (Attempt to) Detect the CPU core clock frequency using the High-Precision Event Timer
 *                 (HPET) and encode the details into @frequency.
 * Return        : Status (SUCCESS if frequency was successfully detected, __sys_Status_X_* otherwise)
 ********************************************************************************************************/

extern status_t
__arch_x86_cpu_detect_frequency_via_HPET (__arch_x86_cpu_frequency_information_t *const frequency)
{
	debug_printf_function_trace("frequency=%p", frequency);
	function_precondition ( frequency != NULL );

	define_function_error(__x86_Status_X_CPU_Frequency_HPET_Not_Available,
								 "Detection of CPU frequency via the HPET timer is not available");

	return function_error_reference(__x86_Status_X_CPU_Frequency_HPET_Not_Available);
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_detect_cpu_clock_frequencies
 * Description   : Detect the (nominal, maximum and minimum) core and bus frequencies of the given
 *                 x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t
__arch_x86_detect_cpu_clock_frequencies (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	if ( x86cpu->information.frequencies.cpu_core_base_frequency == 0 )
		__arch_x86_cpu_detect_frequency_via_TSC(&x86cpu->information.frequencies);

	if ( x86cpu->information.frequencies.cpu_core_nominal_frequency == 0 )
		__arch_x86_cpu_detect_frequency_via_i8254_PIT(&x86cpu->information.frequencies, __arch_x86_PIT_timer);

	cpu_set_nominal_frequency_rating(x86cpu, x86cpu->information.frequencies.cpu_core_nominal_frequency);
	cpu_set_maximum_frequency_rating(x86cpu, x86cpu->information.frequencies.cpu_core_maximum_frequency);
	cpu_set_minimum_frequency_rating(x86cpu, x86cpu->information.frequencies.cpu_core_minimum_frequency);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
