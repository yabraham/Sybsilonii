
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/stack.h                                                                  **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_KERNEL_STACK_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_KERNEL_STACK_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <status.h>
#include <system/configuration.h>
#include <kernel/stack.h>
#include <memory-management/mm_memory_segment.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <architecture/boot/bootstrap_parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct __x86_kernel_stack {
	unsigned long alignas(PAGE_SIZE) stack [CONFIG_KERNEL_STACK_SIZE / sizeof(long)];
} __arch_x86_kernel_stack_t;

typedef __arch_x86_kernel_stack_t __arch_kernel_stack_t;

__declare_static_percpu_type(__arch_x86_kernel_stack_t*) __arch_x86_percpu_kernel_stack_pointers_t;
__declare_static_percpu_type_aligned(__arch_x86_kernel_stack_t) __arch_x86_percpu_stacks_t;

typedef struct __x86_exception_stack {
	unsigned long alignas(PAGE_SIZE) stack [CONFIG_KERNEL_STACK_SIZE / sizeof(long)];
} __arch_x86_exception_stack_t;

__declare_static_percpu_type(__arch_x86_exception_stack_t*) __arch_x86_percpu_exception_stack_pointers_t;
__declare_static_percpu_type_aligned(__arch_x86_exception_stack_t) __arch_x86_percpu_exception_stacks_t;

typedef struct __x86_interrupt_stack {
	unsigned long alignas(PAGE_SIZE) stack [CONFIG_KERNEL_INTERRUPT_STACK_SIZE / sizeof(long)];
} __arch_x86_interrupt_stack_t;

__declare_static_percpu_type(__arch_x86_interrupt_stack_t*) __arch_x86_percpu_interrupt_stack_pointers_t;
__declare_static_percpu_type_aligned(__arch_x86_interrupt_stack_t) __arch_x86_percpu_interrupt_stacks_t;

typedef struct __x86_syscall_stack {
	unsigned long alignas(PAGE_SIZE) stack [CONFIG_KERNEL_STACK_SIZE / sizeof(long)];
} __arch_x86_syscall_stack_t;

extern __arch_x86_percpu_exception_stacks_t* __arch_x86_exception_stacks_memory_blk;
extern __arch_x86_percpu_interrupt_stacks_t* __arch_x86_interrupt_stacks_memory_blk;

extern mm_memory_segment_t __arch_x86_exception_stacks_memory_segment;
extern mm_memory_segment_t __arch_x86_interrupt_stacks_memory_segment;

extern status_t __x86_setup_boot_stack (const system_configuration_t *const sysconfig);
#define __arch_setup_boot_stack __x86_setup_boot_stack

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_KERNEL_STACK_H__ */
