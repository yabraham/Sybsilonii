
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system_running_state.h                                                          **
 **  Description: Header file of the per-CPU system running state descriptor.                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

#if !defined ( __SYBSILONII_SYSTEM_RUNNING_STATE )
#define __SYBSILONII_SYSTEM_RUNNING_STATE __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#ifndef __ASSEMBLY__
#include <types.h>
#include <memory-management/mm_percpu_memory.h>
#include <classes/cpu.h>
#endif /* ! __ASSEMBLY__ */
#include <architecture/system/parameters.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef struct address_space address_space_t;

typedef struct __percpu_system_running_state {
	unsigned long		pcpu_systate_current_CPU_index;
	unsigned long		pcpu_systate_current_IRQ_level;
	cpu_t				*	pcpu_systate_current_cpu;
	thread_t			*	pcpu_systate_current_thread;
	unsigned long		pcpu_systate_syscall_stack;
	unsigned long		pcpu_systate_scratch_space;
} __percpu_system_running_state_t;

__declare_static_percpu_type(__percpu_system_running_state_t) __sys_percpu_system_running_state_t;
extern __sys_percpu_system_running_state_t __sys_percpu_system_running_state;

#endif /* !__ASSEMBLY__ */

#ifdef __ARCH_64BIT__
#if !defined __ASSEMBLY__
_Static_assert_member_sizeof(pcpu_systate_current_CPU_index, __percpu_system_running_state_t, 8);
_Static_assert_member_sizeof(pcpu_systate_current_IRQ_level, __percpu_system_running_state_t, 8);
_Static_assert_member_sizeof(pcpu_systate_current_cpu,		 __percpu_system_running_state_t, 8);
_Static_assert_member_sizeof(pcpu_systate_current_thread,	 __percpu_system_running_state_t, 8);
_Static_assert_member_sizeof(pcpu_systate_syscall_stack, 	 __percpu_system_running_state_t, 8);
_Static_assert_member_sizeof(pcpu_systate_scratch_space, 	 __percpu_system_running_state_t, 8);
#endif /* !__ASSEMBLY__ */
#	define __PERCPU_SYSSTATE_OFFSET_current_cpu_index			0
#	define __PERCPU_SYSSTATE_OFFSET_current_irq_level			(__PERCPU_SYSSTATE_OFFSET_current_cpu_index	+ 8)
#	define __PERCPU_SYSSTATE_OFFSET_current_cpu					(__PERCPU_SYSSTATE_OFFSET_current_irq_level	+ 8)
#	define __PERCPU_SYSSTATE_OFFSET_current_thread				(__PERCPU_SYSSTATE_OFFSET_current_cpu			+ 8)
#	define __PERCPU_SYSSTATE_OFFSET_syscall_stack				(__PERCPU_SYSSTATE_OFFSET_current_thread		+ 8)
#	define __PERCPU_SYSSTATE_OFFSET_scratch_space				(__PERCPU_SYSSTATE_OFFSET_syscall_stack		+ 8)
#	define __PERCPU_SYSSTATE_size										(__PERCPU_SYSSTATE_OFFSET_scratch_space		+ 8)
#elif defined __ARCH_32BIT__
#if !defined __ASSEMBLY__
_Static_assert_member_sizeof(pcpu_systate_current_CPU_index, __percpu_system_running_state_t, 4);
_Static_assert_member_sizeof(pcpu_systate_current_IRQ_level, __percpu_system_running_state_t, 4);
_Static_assert_member_sizeof(pcpu_systate_current_cpu,		 __percpu_system_running_state_t, 4);
_Static_assert_member_sizeof(pcpu_systate_current_thread,	 __percpu_system_running_state_t, 4);
_Static_assert_member_sizeof(pcpu_systate_syscall_stack, 	 __percpu_system_running_state_t, 4);
_Static_assert_member_sizeof(pcpu_systate_scratch_space, 	 __percpu_system_running_state_t, 4);
#endif /* !__ASSEMBLY__ */
#	define __PERCPU_SYSSTATE_OFFSET_current_cpu_index			0
#	define __PERCPU_SYSSTATE_OFFSET_current_irq_level			(__PERCPU_SYSSTATE_OFFSET_current_cpu_index	+ 4)
#	define __PERCPU_SYSSTATE_OFFSET_current_cpu					(__PERCPU_SYSSTATE_OFFSET_current_irq_level	+ 4)
#	define __PERCPU_SYSSTATE_OFFSET_current_thread				(__PERCPU_SYSSTATE_OFFSET_current_cpu			+ 4)
#	define __PERCPU_SYSSTATE_OFFSET_syscall_stack				(__PERCPU_SYSSTATE_OFFSET_current_thread		+ 4)
#	define __PERCPU_SYSSTATE_OFFSET_scratch_space				(__PERCPU_SYSSTATE_OFFSET_syscall_stack		+ 4)
#	define __PERCPU_SYSSTATE_size										(__PERCPU_SYSSTATE_OFFSET_scratch_space		+ 4)
#else
#	error Could not detect the target architecture!
#endif /* __ARCH_64BIT__ */

#if !defined(__ASSEMBLY__)

_Static_assert_struct_layout(__percpu_system_running_state_t, pcpu_systate_current_CPU_index,  		 __PERCPU_SYSSTATE_OFFSET_current_cpu_index);
_Static_assert_struct_layout(__percpu_system_running_state_t, pcpu_systate_current_IRQ_level,  		 __PERCPU_SYSSTATE_OFFSET_current_irq_level);
_Static_assert_struct_layout(__percpu_system_running_state_t, pcpu_systate_current_cpu,				 __PERCPU_SYSSTATE_OFFSET_current_cpu);
_Static_assert_struct_layout(__percpu_system_running_state_t, pcpu_systate_current_thread,			 __PERCPU_SYSSTATE_OFFSET_current_thread);
_Static_assert_struct_layout(__percpu_system_running_state_t, pcpu_systate_syscall_stack,				 __PERCPU_SYSSTATE_OFFSET_syscall_stack);
_Static_assert_struct_layout(__percpu_system_running_state_t, pcpu_systate_scratch_space,				 __PERCPU_SYSSTATE_OFFSET_scratch_space);
_Static_assert_struct_sizeof(__percpu_system_running_state_t, __PERCPU_SYSSTATE_size);
_Static_assert_struct_sizeof(__mm_percpu(__sys_percpu_system_running_state, 0), __PERCPU_SYSSTATE_size);

#endif /* !__ASSEMBLY__ */

#if !defined __asm_PERCPU_SYS_STATE
#	error: The '__asm_PERCPU_SYS_STATE' macro for accessing per-CPU system state is not defined by the architecture-specific code.
#endif /* !__asm_PERCPU_SYS_STATE */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_RUNNING_STATE */
