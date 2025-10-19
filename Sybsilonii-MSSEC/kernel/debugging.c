
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/debugging.c                                                              **
 **  Description: Kernel debugging control and information.                                       **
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
#include <debugging.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <kernel/debugging.h>
#include <kernel/objects.h>
#include <memory-management/mm_static_percpu_memory.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_KERNEL_DEBUGGING_DWARF

static __define_static_percpu_array(dwarf_cfi_register_entry_t, __arch_dwarf_cfi_NUM_REGS) _exceptions_dwarf_regs_rules;
static __define_static_percpu_array(dwarf_cfi_register_entry_t, __arch_dwarf_cfi_NUM_REGS) _exceptions_dwarf_regs_initial_state;
static __define_static_percpu_array(dwarf_cfi_register_entry_t, __arch_dwarf_cfi_NUM_REGS) _exceptions_dwarf_regs_saved_state;

#	ifdef CONFIG_KERNEL_DEBUGGING_STACKTRACE

_exceptions_stackunwind_regstable_t _exceptions_stackunwind_regstable = {
	__static_percpu_initializer(__sys_boot_cpu_index).rt_registers_rules		= __mm_percpu(_exceptions_dwarf_regs_rules,__sys_boot_cpu_index),
	__static_percpu_initializer(__sys_boot_cpu_index).rt_initial_state		= __mm_percpu(_exceptions_dwarf_regs_initial_state,__sys_boot_cpu_index),
	__static_percpu_initializer(__sys_boot_cpu_index).rt_regs_saved_state	= __mm_percpu(_exceptions_dwarf_regs_saved_state,__sys_boot_cpu_index),
	__static_percpu_initializer(__sys_boot_cpu_index).rt_capacity				= array_capacity(__mm_percpu(_exceptions_dwarf_regs_rules,__sys_boot_cpu_index)),
};

#	endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */

extern void
__init_debugging_DWARF_exception_context (const system_configuration_t *const sysconfig)
{
#	ifdef CONFIG_KERNEL_DEBUGGING_STACKTRACE
	for ( unsigned int cpu_idx = 0; cpu_idx < __static_percpu_variable_capacity(_exceptions_stackunwind_regstable); ++cpu_idx ) {
		__mm_percpu(_exceptions_stackunwind_regstable, cpu_idx).rt_registers_rules		= __mm_percpu(_exceptions_dwarf_regs_rules, cpu_idx);
		__mm_percpu(_exceptions_stackunwind_regstable, cpu_idx).rt_initial_state		= __mm_percpu(_exceptions_dwarf_regs_initial_state, cpu_idx);
		__mm_percpu(_exceptions_stackunwind_regstable, cpu_idx).rt_regs_saved_state	= __mm_percpu(_exceptions_dwarf_regs_saved_state, cpu_idx);
		__mm_percpu(_exceptions_stackunwind_regstable, cpu_idx).rt_capacity				= array_capacity(__mm_percpu(_exceptions_dwarf_regs_rules, cpu_idx));
	}
#	endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */
}

#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */

#if defined(DEBUG)

extern bool __ooc_check_cast (const void *const type_desc, const void *const object)
{
	debugv_printf_function_trace("type_desc=%p,object=%p", type_desc, object);

	function_precondition ( type_desc != NULL );
	function_precondition ( object != NULL );

	const type_descriptor_t *const tdp = (const type_descriptor_t *) type_desc;
	const type_descriptor_t *const object_tdp = ((const type_descriptor_t *)(object))->Type;

	function_precondition ( tdp->size > 0 );

	if ( object_tdp == NULL )
		return false;

	function_precondition ( object_tdp->size > 0 );

	if ( object_tdp == tdp )
		return true;

	if ( object_tdp->base == NULL )
		return false;

	if ( object_tdp->nr_bases == 0 )
		return __ooc_check_cast (type_desc, object_tdp->base->Type);

	for ( unsigned char base_i = 0; base_i < object_tdp->nr_bases; ++base_i ) {

		const type_descriptor_t *const obj_base_tdp = ((type_descriptor_t**) object_tdp->base) [base_i];

		assert ( obj_base_tdp != NULL );
		assert ( obj_base_tdp->size > 0 );

		if ( __ooc_check_cast(type_desc, obj_base_tdp->Type) == true )
			return true;
	}

	return false;
}

#endif /* DEBUG */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
