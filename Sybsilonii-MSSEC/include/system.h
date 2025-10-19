
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system.h                                                                        **
 **  Description: Header file for including all Sybsilonii-defined system symbols.                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_SYSTEM_H__ )
#define __SYBSILONII_SYSTEM_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <sysconfig.h>
#include <types.h>
#include <cpu.h>
#include <types/cpumask.h>
#include <system/configuration.h>
#include <system/byte_ordering.h>
#include <system/system_features.h>
#include <system/system_configuration.h>
#include <system/system_information.h>
#include <system/version.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <system/system_description.h>
#include <system/system_devices_tree.h>
#include <system/system_global_errors.h>
#include <kernel/kernel_address_space.h>
#include <architecture/architecture.h>
#include <architecture/system.h>
#include <hal/classes.h>
#include <hal/devices.h>
#include <hal/mmio.h>
#include <hal/primitives.h>
#include <classes/thread.h>
#include <machine.h>
#include <memory.h>
#include <debugging.h>
#include <tlb.h>
#include <compiler.h>
#include <frameworks.h>
#include <error-handling/status_information.h>
#include <error-handling/error.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define SYSLOG_PRINTF_PREFIX_sys						"System"
#define SYSLOG_PRINTF_PREFIX_CONTINUATION_sys	"      "

#define BOOT_PRINTF_PREFIX_sys					SYSLOG_PRINTF_PREFIX_sys
#define BOOT_PRINTF_PREFIX_CONTINUATION_sys	SYSLOG_PRINTF_PREFIX_CONTINUATION_sys

#ifndef __sys_max_CPUs
#	define __sys_max_CPUs CONFIG_SYSTEM_NR_CPUS
#endif /* __sys_max_CPUs */

typedef struct kernel_thread kernel_thread_t;

extern percpu_cpu_pointer_t __sys_cpus;
extern unsigned int __sys_max_cpus_count;

extern unsigned long __sys_NR_CPUs;
extern cpumask_t *const __sys_processors_mask;
extern cpumask_t *const __sys_online_processors_mask;
extern cpumask_t *const __sys_offline_processors_mask;
extern cpumask_t *const __sys_suspended_processors_mask;
extern cpumask_t *const __sys_faulty_processors_mask;

#ifdef __COMPILER_HAS_BUILTIN_RETURN_PROGRAM_COUNTER_FUNCTION__
#	define __sys_return_program_counter()	__compiler_builtin_return_program_counter
#else
#	define __sys_return_program_counter()	((void *) __arch_return_program_counter())
#endif /* __COMPILER_HAS_BUILTIN_RETURN_PROGRAM_COUNTER_FUNCTION__ */

#ifdef __COMPILER_HAS_BUILTIN_RETURN_ADDRESS_FUNCTION__
#	define __sys_return_address()	__compiler_builtin_return_address()
#else
#	define __sys_return_address()	((void *) __arch_return_address())
#endif /* __COMPILER_HAS_BUILTIN_RETURN_ADDRESS_FUNCTION__ */

#ifdef __COMPILER_HAS_BUILTIN_RETURN_FRAME_POINTER_FUNCTION__
#	define __sys_return_frame_pointer()	__compiler_builtin_return_frame_pointer()
#else
#	define __sys_return_frame_pointer()	((void *)__arch_return_frame_pointer())
#endif /* __COMPILER_HAS_BUILTIN_RETURN_FRAME_POINTER_FUNCTION__ */

#ifdef __COMPILER_HAS_BUILTIN_RETURN_STACK_POINTER_FUNCTION__
#	define __sys_return_stack_pointer()	__compiler_builtin_return_stack_pointer()
#else
#define __sys_return_stack_pointer()	((void *)__arch_return_stack_pointer())
#endif /* __COMPILER_HAS_BUILTIN_RETURN_STACK_POINTER_FUNCTION__ */

#define __sys_current_stackframe		__sys_return_frame_pointer()
#define __sys_current_stackpointer	__sys_return_stack_pointer()

#define for_each_cpu_cast(cpu,cpu_idx,cast_func)												\
	for (	(cpu_idx) = 0, (cpu) = cast_func(__mm_percpu(__sys_cpus, (cpu_idx)));		\
			(cpu) != NULL && (cpu_idx) < __sys_max_cpus_count;									\
			++(cpu_idx), (cpu) = cast_func(__mm_percpu(__sys_cpus, (cpu_idx))) )

#define for_each_cpu(cpu,cpu_idx) for_each_cpu_cast((cpu), (cpu_idx), )

#define for_each_online_cpu(cpu,cpu_idx)													\
	for_each_cpu_in_mask((cpu),(cpu_idx),(*__sys_online_processors_mask))

#define for_each_offline_cpu(cpu,cpu_idx)													\
	for_each_cpu_in_mask((cpu),(cpu_idx),(*__sys_offline_processors_mask))

#define for_each_suspended_cpu(cpu,cpu_idx)												\
	for_each_cpu_in_mask((cpu),(cpu_idx),(*__sys_suspended_processors_mask))

#define for_each_faulty_cpu(cpu,cpu_idx)													\
	for_each_cpu_in_mask((cpu),(cpu_idx),(*__sys_faulty_processors_mask))

static inline cpuidx_t __sys_return_current_cpu_index (void) { return __arch_return_current_cpu_index(); }
static inline cpu_t* __sys_return_current_cpu (void) { return upcast(cpu_t,__class_CPU,__arch_return_current_cpu()); }

#define __sys_current_cpu			(__sys_return_current_cpu())
#define __sys_current_cpu_index	(cpu_index(__sys_return_current_cpu()))
#define __sys_current_cpu_name	(cpu_name(__sys_return_current_cpu()))

static inline void __sys_assign_current_cpu (cpu_t* cpu) { __arch_assign_current_cpu((void*)cpu); }

#ifdef __ARCH_HAS_RETURN_CURRENT_THREAD_SUPPORT__
static inline thread_t * __sys_return_current_thread(void) { return __arch_return_current_thread(); }
#else /* !__ARCH_HAS_RETURN_CURRENT_THREAD_SUPPORT__ */
static inline thread_t * __sys_return_current_thread(void) { return __sys_current_cpu->current_thread; }
#endif /* __ARCH_HAS_RETURN_CURRENT_THREAD_SUPPORT__ */

#define __sys_current_thread			(__sys_return_current_thread())
#define __sys_current_thread_name	(thread_name(__sys_current_thread))

#define __sys_current_addrspace			((likely(__sys_current_thread != NULL)) ? __mm_to_addrspace((__sys_current_thread)->address_space) : __mm_to_addrspace(__sys_kernel_addrspace))
#define __sys_current_addrspace_name	(mm_addrspace_name(__sys_current_addrspace)

static inline void __sys_assign_current_thread (void* thread)
{
#ifdef __ARCH_HAS_ASSIGN_CURRENT_THREAD_SUPPORT__
	__arch_assign_current_thread(thread);
#else /* !__ARCH_HAS_ASSIGN_CURRENT_THREAD_SUPPORT__ */
	__sys_current_cpu->current_thread = thread;
#endif /* __ARCH_HAS_ASSIGN_CURRENT_THREAD_SUPPORT__ */
}

#define __sys_yield()	__sys_yield_current_thread()

static inline long long timer_expiration_time_until_timeout (const timer_expiration_t* timer)
{
	const time_t now = __TIME_INIT(READ_FORCED(__sys_current_cpu->nr_clk_ticks));
	return time_difference(now, timeout_to_time(&timer->tmoutx_expiration));
}

#define __sys_logger (__sys_system_resources.system_logger)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_H__ */
