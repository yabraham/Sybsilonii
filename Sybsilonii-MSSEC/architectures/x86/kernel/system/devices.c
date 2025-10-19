
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    devices.c                                                                       **
 **  Description: Devices that are part of the x86 architecture (such as I/O and local APICs).    **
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
#include <system/configuration.h>
#include <classes/cpu.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/timers/timer_PIT_i8254.h>
#include <architecture/machine/timers/timer_RTC_mc146818.h>
#include <architecture/machine/apics/ioapic.h>
#include <architecture/machine/apics/lapic.h>
#include <architecture/machine/apics/x2apic.h>
#include <kernel/objects.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

__arch_x86_cpu_t __arch_x86_boot_cpu__;
__arch_x86_cpu_t *const __arch_x86_boot_cpu = &__arch_x86_boot_cpu__;

__arch_x86_PIT_i8254_t __arch_x86_PIT_timer__;
__arch_x86_PIT_i8254_t *const __arch_x86_PIT_timer = &__arch_x86_PIT_timer__;

__arch_x86_RTC_mc146818_t __arch_x86_RTC_timer__;
__arch_x86_RTC_mc146818_t *const __arch_x86_RTC_timer = &__arch_x86_RTC_timer__;

__arch_x86_ioapic_t* __arch_x86_ioapics [CONFIG_SYSTEM_NR_IOAPICS];
static unsigned int __arch_x86_nr_ioapics = 0;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
__arch_x86_add_ioapic (__arch_x86_ioapic_t *const ioapic)
{
	if ( __arch_x86_nr_ioapics >= array_capacity(__arch_x86_ioapics) )
		return __sys_Status_ERROR_Out_Of_Memory;

	status_t status = __sys_add_device_to_system(ioapic);

	if ( status == SUCCESS )
		__arch_x86_ioapics[__arch_x86_nr_ioapics++] = ioapic;

	return status;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
