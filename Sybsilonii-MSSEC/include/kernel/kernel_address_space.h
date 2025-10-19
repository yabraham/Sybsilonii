
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel_address_space.h                                                         **
 **  Description : Definition of the kernel address space.                                        **
 ** _____________________________________________________________________________________________ **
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

#if !defined ( __SYBSILONII_KERNEL_ADDRESS_SPACE_H__ )
#define __SYBSILONII_KERNEL_ADDRESS_SPACE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#if !defined __ASSEMBLY__
#	include <types.h>
#	include <sysconfig.h>
#	include <memory-management/address_space.h>
#	include <memory-management/address_spaces/kernel_address_space.h>
#	include <memory-management/mm_memory_segment.h>
#	include <memory-management/segments/mm_physical_memory_segment.h>
#	include <memory-management/segments/mm_device_memory_segment.h>
#	include <memory-management/segments/mm_program_memory_segment.h>
#	include <boot/kernel_bootstrap_parameters.h>
#endif /* !__ASSEMBLY__ */

/* --------------------------------------------------------------------------------------------------- */

#define __KERNEL_ASID	0

#define __SECT_START_SYM_STARTUP		"__startup_text_start__"
#define __SECT_START_SYM_PARAMETERS	"__kernel_parameters_start__"
#define __SECT_START_SYM_EXCEPTION	"__kernel_exceptions_text_start__"
#define __SECT_START_SYM_INTERRUPTS	"__kernel_interrupts_text_start__"
#define __SECT_START_SYM_SYSCALLS	"__kernel_syscalls_text_start__"
#define __SECT_START_SYM_CORE			"__kernel_core_text_start__"
#define __SECT_START_SYM_LIB			"__kernel_library_text_start__"
#define __SECT_START_SYM_FRAMEWORKS	"__kernel_frameworks_text_start__"
#define __SECT_START_SYM_HAL_TEXT	"__kernel_frameworks_hal_text_start__"
#define __SECT_START_SYM_HAL_DATA	"__kernel_frameworks_hal_data_start__"

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern address_space_t *const __sys_kernel_addrspace;
extern program_address_space_t *const __sys_kernel_progaddrspace;

extern const unsigned long __system_image_start__;
extern const unsigned long __system_image_end__;

extern const unsigned long __kernel_image_start__;
extern const unsigned long __kernel_image_end__;

extern const unsigned long __kernel_text_start__;
extern const unsigned long __kernel_text_end__;

extern const unsigned long __kernel_data_start__;
extern const unsigned long __kernel_data_end__;

extern const unsigned long __kernel_bss_start__;
extern const unsigned long __kernel_bss_end__;

extern const unsigned long __kernel_library_text_start__;
extern const unsigned long __kernel_library_text_end__;

extern const unsigned long __kernel_library_data_start__;
extern const unsigned long __kernel_library_data_end__;

extern const unsigned long __startup_text_start__;
extern const unsigned long __startup_text_end__;

extern const unsigned long __kernel_parameters_start__;
extern const unsigned long __kernel_parameters_end__;

#ifdef CONFIG_KERNEL_SYMBOLS
extern const unsigned long __kernel_symbols_table_start__;
extern const unsigned long __kernel_symbols_table_end__;
#endif /* CONFIG_KERNEL_SYMBOLS */

#ifdef CONFIG_KERNEL_SYMBOLS
extern const char *const __kernel_symbols_table;
extern const char *const __kernel_symbols_table_end;
#endif /* CONFIG_KERNEL_SYMBOLS */

#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
extern const char *const __kernel_stack_unwind_info;
extern const char *const __kernel_stack_unwind_info_end;
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */

extern const unsigned long __kernel_eh_frame_hdr_start__;
extern const unsigned long __kernel_eh_frame_hdr_end__;
extern const unsigned long __kernel_eh_frame_start__;
extern const unsigned long __kernel_eh_frame_end__;

extern const unsigned long __kernel_exceptions_text_start__;
extern const unsigned long __kernel_exceptions_text_end__;
extern const unsigned long __kernel_exceptions_data_start__;
extern const unsigned long __kernel_exceptions_data_end__;

extern const char *const __kernel_exceptions_code_start;
extern const char *const __kernel_exceptions_code_end;
extern const char *const __kernel_exceptions_data_start;
extern const char *const __kernel_exceptions_data_end;

extern const unsigned long __kernel_interrupts_text_start__;
extern const unsigned long __kernel_interrupts_text_end__;
extern const unsigned long __kernel_interrupts_data_start__;
extern const unsigned long __kernel_interrupts_data_end__;

extern const char *const __kernel_interrupts_code_start;
extern const char *const __kernel_interrupts_code_end;
extern const char *const __kernel_interrupts_data_start;
extern const char *const __kernel_interrupts_data_end;

extern const unsigned long __kernel_syscalls_text_start__;
extern const unsigned long __kernel_syscalls_text_end__;
extern const unsigned long __kernel_syscalls_data_start__;
extern const unsigned long __kernel_syscalls_data_end__;

extern const char *const __kernel_syscalls_code_start;
extern const char *const __kernel_syscalls_code_end;
extern const char *const __kernel_syscalls_data_start;
extern const char *const __kernel_syscalls_data_end;

extern const unsigned long __kernel_core_text_start__;
extern const unsigned long __kernel_core_text_end__;

extern const unsigned long __kernel_percpu_core_text_start__;
extern const unsigned long __kernel_percpu_core_text_end__;

extern const unsigned long __kernel_core_data_start__;
extern const unsigned long __kernel_core_data_end__;

extern const unsigned long __kernel_exceptions_start__;
extern const unsigned long __kernel_exceptions_end__;

extern const unsigned long __kernel_interrupts_start__;
extern const unsigned long __kernel_interrupts_end__;

extern const unsigned long __kernel_init_text_start__;
extern const unsigned long __kernel_init_text_end__;

extern const char *const __kernel_init_code_start;
extern const char *const __kernel_init_code_end;

extern const unsigned long __kernel_init_data_start__;
extern const unsigned long __kernel_init_data_end__;

extern const char *const __kernel_init_data_start;
extern const char *const __kernel_init_data_end;

extern const unsigned long __kernel_stackunwind_info_start__;
extern const unsigned long __kernel_stackunwind_info_end__;

#ifdef CONFIG_KERNEL_DEBUGGING
extern const unsigned long __kernel_debugging_information_start__;
extern const unsigned long __kernel_debugging_information_end__;
#endif /* CONFIG_KERNEL_DEBUGGING */

#ifdef CONFIG_KERNEL_DEBUGGING_DWARF

/* DWARF .debug_frame */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_FRAME
extern const unsigned long __kernel_dwarf_frame_start__;
extern const unsigned long __kernel_dwarf_frame_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_FRAME */

/* DWARF .debug_info */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_INFO
extern const unsigned long __kernel_dwarf_info_start__;
extern const unsigned long __kernel_dwarf_info_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_INFO */

/* DWARF .debug_line */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_LINE
extern const unsigned long __kernel_dwarf_line_start__;
extern const unsigned long __kernel_dwarf_line_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

/* DWARF .debug_loc */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_LOC
extern const unsigned long __kernel_dwarf_loc_start__;
extern const unsigned long __kernel_dwarf_loc_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LOC */

/* DWARF .debug_ranges */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_RANGES
extern const unsigned long __kernel_dwarf_ranges_start__;
extern const unsigned long __kernel_dwarf_ranges_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_RANGES */

/* DWARF .debug_abbrev */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_ABBREV
extern const unsigned long __kernel_dwarf_abbrev_start__;
extern const unsigned long __kernel_dwarf_abbrev_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_ABBREV */

/* DWARF .debug_aranges */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_ARANGES
extern const unsigned long __kernel_dwarf_aranges_start__;
extern const unsigned long __kernel_dwarf_aranges_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_ARANGES */

/* DWARF .debug_str */
#	ifdef CONFIG_KERNEL_DEBUGGING_DWARF_STR
extern const unsigned long __kernel_dwarf_str_start__;
extern const unsigned long __kernel_dwarf_str_end__;
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_STR */

#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */

extern const unsigned long __kernel_system_text_start__;
extern const unsigned long __kernel_system_text_end__;
extern const unsigned long __kernel_system_data_start__;
extern const unsigned long __kernel_system_data_end__;

extern const unsigned long __kernel_drivers_text_start__;
extern const unsigned long __kernel_drivers_text_end__;
extern const unsigned long __kernel_drivers_data_start__;
extern const unsigned long __kernel_drivers_data_end__;

#ifdef PLATFORM
extern const unsigned long __platform_specific_init_text_start__;
extern const unsigned long __platform_specific_init_text_end__
extern const unsigned long __platform_specific_init_data_start__;
extern const unsigned long __platform_specific_init_data_end__;
#endif

extern const unsigned long __cpu_specific_init_start__;
extern const unsigned long __cpu_specific_init_end__;

extern const unsigned long __cpu_family_specific_init_table_start__;
extern const unsigned long __cpu_family_specific_init_table_end__;
extern const unsigned long __cpu_model_specific_init_table_start__;
extern const unsigned long __cpu_model_specific_init_table_end__;

extern const unsigned long __cpu_family_specific_init_code_start__;
extern const unsigned long __cpu_family_specific_init_code_end__;
extern const unsigned long __cpu_model_specific_init_code_start__;
extern const unsigned long __cpu_model_specific_init_code_end__;

extern const unsigned long __cpu_family_specific_init_data_start__;
extern const unsigned long __cpu_family_specific_init_data_end__;
extern const unsigned long __cpu_model_specific_init_data_start__;
extern const unsigned long __cpu_model_specific_init_data_end__;

extern const unsigned long __platform_specific_init_start__;
extern const unsigned long __platform_specific_init_end__;

extern const unsigned long __kernel_framework_kddf_text_start__;
extern const unsigned long __kernel_framework_kddf_text_end__;
extern const unsigned long __kernel_framework_kddf_data_start__;
extern const unsigned long __kernel_framework_kddf_data_end__;

extern const unsigned long __kernel_framework_mosee_text_start__;
extern const unsigned long __kernel_framework_mosee_text_end__;
extern const unsigned long __kernel_framework_mosee_data_start__;
extern const unsigned long __kernel_framework_mosee_data_end__;

extern const unsigned long __kernel_framework_osal_text_start__;
extern const unsigned long __kernel_framework_osal_text_end__;
extern const unsigned long __kernel_framework_osal_data_start__;
extern const unsigned long __kernel_framework_osal_data_end__;

extern const unsigned long __kernel_modules_directory_start__;
extern const unsigned long __kernel_modules_directory_end__;
extern const unsigned long __kernel_modules_objects_start__;
extern const unsigned long __kernel_modules_objects_end__;

extern const unsigned long __kernel_drivers_directory_start__;
extern const unsigned long __kernel_drivers_directory_end__;
extern const unsigned long __kernel_drivers_objects_start__;
extern const unsigned long __kernel_drivers_objects_end__;

extern const unsigned long __kernel_userland_programs_directory_start__;
extern const unsigned long __kernel_userland_programs_directory_end__;
extern const unsigned long __kernel_userland_programs_objects_start__;
extern const unsigned long __kernel_userland_programs_objects_end__;

extern const unsigned long __kernel_vmap_addrspace__;
extern const char *const __kernel_vmap_addrspace;

/* ___________________________________________________________________________
 * Segments: */

extern mm_memory_segment_t *const __sys_kernel_image_segment;

extern mm_memory_segment_t *const __sys_kernel_text_segment;
extern mm_memory_segment_t *const __sys_kernel_data_segment;

extern mm_memory_segment_t *const __sys_kernel_library_text_segment;
extern mm_memory_segment_t *const __sys_kernel_library_data_segment;

extern mm_memory_segment_t *const __sys_kernel_core_text_segment;
extern mm_memory_segment_t *const __sys_kernel_core_data_segment;

extern mm_memory_segment_t *const __sys_kernel_exceptions_text_segment;
extern mm_memory_segment_t *const __sys_kernel_exceptions_data_segment;
extern mm_memory_segment_t *const __sys_kernel_interrupts_text_segment;
extern mm_memory_segment_t *const __sys_kernel_interrupts_data_segment;
extern mm_memory_segment_t *const __sys_kernel_syscalls_text_segment;
extern mm_memory_segment_t *const __sys_kernel_syscalls_data_segment;

#ifdef CONFIG_KERNEL_SYMBOLS
extern mm_memory_segment_t __sys_kernel_addrspace_segments[];
extern mm_memory_segment_t *const __sys_kernel_symbols_table_segment;
#endif /* CONFIG_KERNEL_SYMBOLS */

extern mm_memory_segment_t *const __sys_kernel_framework_kddf_text_segment;
extern mm_memory_segment_t *const __sys_kernel_framework_kddf_data_segment;
extern mm_memory_segment_t *const __sys_kernel_modules_objects_segment;
extern mm_memory_segment_t *const __sys_kernel_drivers_objects_segment;
extern mm_memory_segment_t *const __sys_kernel_uprograms_objects_segment;

extern mm_memory_segment_t *const __sys_kernel_vmap_segment;

extern mm_memory_segment_t *const __sys_driver_library_text_segment;
extern mm_memory_segment_t *const __sys_driver_framework_kddf_text_segment;

extern __mm_memory_segments_list_t __sys_kernel_core_segments_for_system;
extern __mm_memory_segments_list_t __sys_kernel_core_segments_for_userland;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t __sys_establish_kernel_address_space (const system_configuration_t *const sysconfig);
extern status_t __sys_init_kernel_modules_objects (const system_configuration_t *const sysconfig);

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KERNEL_ADDRESS_SPACE_H__ */
