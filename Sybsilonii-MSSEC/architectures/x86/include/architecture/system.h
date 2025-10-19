
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system.h                                                                        **
 **  Description: Header file for including all Sybsilonii-defined and underlying hardware system **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_SYSTEM_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_SYSTEM_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#if !defined __ASSEMBLY__
#include <types.h>
#include <cpu.h>
#include <types/cpumask.h>
#include <classes/thread.h>
#include <system/configuration.h>
#include <system/byte_ordering.h>
#include <system/system_features.h>
#include <architecture/architecture.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/thread.h>
#include <compiler/features.h>
#endif
#include <system/system_running_state.h>
#include <architecture/system/parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __ARCH_HAS_RETURN_CURRENT_THREAD_SUPPORT__
#define __ARCH_HAS_ASSIGN_CURRENT_THREAD_SUPPORT__

#define __arch_return_program_counter()	((void *) __arch_x86_read_instruction_pointer())
#define __arch_return_frame_pointer()		((void *) __arch_x86_read_bp())
#define __arch_return_stack_pointer()		((void *) __arch_x86_read_sp())

#ifdef DEBUG
#	define __check_for_interrupts_disabled																	\
	{	if ( unlikely ( (__arch_x86_read_flags_register() & __arch_x86_FLAGS_IF) != 0 ) )	\
			__arch_x86_undefined_instruction(); }
#else /* DEBUG */
#	define __check_for_interrupts_disabled	{;}
#endif /* !DEBUG */

/*************************************************************************************************
 * NOTES: It should be obvious, without encoding in the name of it, that a function which do not *
 *        accept a pointer to a CPU object (__arch_x86_cpu_t) acts on the current CPU.           *
 *************************************************************************************************/

#define __arch_x86_asm_return_current_cpu_index_macro				\
	mov	__asm_PERCPU_SYS_STATE(current_cpu_index), %reg_ax

#define __arch_x86_asm_return_current_cpu_macro(_reg)				\
	mov	__asm_PERCPU_SYS_STATE(current_cpu), _reg

#define __arch_x86_asm_return_current_thread_macro          	\
	mov   __asm_PERCPU_SYS_STATE(current_thread), %reg_ax

#define __arch_x86_current_cpu		__arch_x86_return_current_cpu()
#define __arch_return_current_cpu	__arch_x86_return_current_cpu

#define __arch_x86_current_cpu_index		__arch_x86_return_current_cpu_index()
#define __arch_return_current_cpu_index	__arch_x86_return_current_cpu_index

#define __arch_return_current_thread	__arch_x86_return_current_thread

#if !defined __ASSEMBLY__

/*
#if defined __COMPILER_HAS_BUILTIN_X86_READ_GSBASE_FUNCTION__
#	define __arch_x86_return_current_cpu_index()	(* ((cpuidx_t *) __compiler_builtin_x86_read_gsbase_register()))
#else
*/
extern cpuidx_t __arch_x86_return_current_cpu_index (void);

static inline __arch_x86_cpu_t* __arch_x86_return_current_cpu (void)
{
	__percpu_system_running_state_t *const pcpu_context_state = &__mm_percpu(__sys_percpu_system_running_state, __arch_x86_current_cpu_index);
	return (__arch_x86_cpu_t *) pcpu_context_state->pcpu_systate_current_cpu;
}

static inline thread_t* __arch_x86_return_current_thread (void)
{
	__percpu_system_running_state_t *const pcpu_context_state = &__mm_percpu(__sys_percpu_system_running_state, __arch_x86_current_cpu_index);
	return pcpu_context_state->pcpu_systate_current_thread;
}

#endif /* ! __ASSEMBLY__ */

#define __arch_assign_current_cpu	__arch_x86_assign_current_cpu

/*************************************************************************************************
 * NOTES: It should be obvious, without encoding in the name of it, that a function which do not *
 *        accept a pointer to a thread object (thread_t) acts on the current thread.             *
 *************************************************************************************************/

#if !defined __ASSEMBLY__

static inline void __arch_x86_assign_current_cpu (__arch_x86_cpu_t* cpu)
{
	__percpu_system_running_state_t *const pcpu_context_state = &__mm_percpu(__sys_percpu_system_running_state, __arch_x86_current_cpu_index);
	pcpu_context_state->pcpu_systate_current_cpu = upcast(cpu_t,__class_CPU,cpu);
}

static inline void __arch_x86_assign_current_thread (thread_t* thread)
{
	__percpu_system_running_state_t *const pcpu_context_state = &__mm_percpu(__sys_percpu_system_running_state, __arch_x86_current_cpu_index);
	pcpu_context_state->pcpu_systate_current_thread = thread;
	pcpu_context_state->pcpu_systate_syscall_stack = (ulong) thread->syscalls_stack;    /* might be NULL for non-userland and non-driver threads */
}

#endif /* ! __ASSEMBLY__ */

#define __arch_assign_current_thread __arch_x86_assign_current_thread

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_SYSTEM_H__ */
