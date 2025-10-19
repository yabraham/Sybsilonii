
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename    : kernel/memory-management/kernel_address_space.c                                **
 **  Description : DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                    **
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

/* ----------------------------------------------------------------------------------------------------- */

#include <system/configuration.h>
#include <architecture/system/Startup.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_page_table_allocators.h>
#include <kernel/objects.h>
#include <memory-management.h>
#include <memory-management/address_spaces/program_address_space.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <architecture/boot/bootaddrs.h>
#include <boot/boot_print.h>

/* ----------------------------------------------------------------------------------------------------- */

/* The global kernel ring-0 address space. */
kernel_address_space_t __cacheline_aligned __sys_kernel_addrspace__;
address_space_t __cacheline_aligned *const __sys_kernel_addrspace = (address_space_t *) &__sys_kernel_addrspace__;

/* The physical address of the kernel's page tables (__sys_kernel_page_tables_physaddr) is located in `exported.c' */

const char *const __kernel_code_start = (char *) &__kernel_text_start__;
const char *const __kernel_code_end	  = (char *) &__kernel_text_end__;
const char *const __kernel_data_star  = (char *) &__kernel_data_start__;
const char *const __kernel_data_end	  = (char *) &__kernel_data_end__;

const char *const __kernel_library_code_start = (char *) &__kernel_library_text_start__;
const char *const __kernel_library_code_end	 = (char *) &__kernel_library_text_end__;
const char *const __kernel_library_data_start = (char *) &__kernel_library_data_start__;
const char *const __kernel_library_data_end	 = (char *) &__kernel_library_data_end__;

#ifdef CONFIG_KERNEL_SYMBOLS
const char *const __kernel_symbols_table 		= (char *) &__kernel_symbols_table_start__;
const char *const __kernel_symbols_table_end	= (char *) &__kernel_symbols_table_end__;
#endif /* CONFIG_KERNEL_SYMBOLS */

#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
const char *const __kernel_stack_unwind_info 	 = (char *) &__kernel_stackunwind_info_start__;
const char *const __kernel_stack_unwind_info_end = (char *) &__kernel_stackunwind_info_end__;
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */

const char *const __kernel_exceptions_code_start = (char *) &__kernel_exceptions_text_start__;
const char *const __kernel_exceptions_code_end	 = (char *) &__kernel_exceptions_text_end__;
const char *const __kernel_exceptions_data_start = (char *) &__kernel_exceptions_data_start__;
const char *const __kernel_exceptions_data_end	 = (char *) &__kernel_exceptions_data_end__;

const char *const __kernel_interrupts_code_start = (char *) &__kernel_interrupts_text_start__;
const char *const __kernel_interrupts_code_end	 = (char *) &__kernel_interrupts_text_end__;
const char *const __kernel_interrupts_data_start = (char *) &__kernel_interrupts_data_start__;
const char *const __kernel_interrupts_data_end	 = (char *) &__kernel_interrupts_data_end__;

const char *const __kernel_syscalls_code_start = (char *) &__kernel_syscalls_text_start__;
const char *const __kernel_syscalls_code_end	  = (char *) &__kernel_syscalls_text_end__;
const char *const __kernel_syscalls_data_star  = (char *) &__kernel_syscalls_data_start__;
const char *const __kernel_syscalls_data_end	  = (char *) &__kernel_syscalls_data_end__;

const char *const __kernel_init_code_start = (char *) &__kernel_init_text_start__;
const char *const __kernel_init_code_end	 = (char *) &__kernel_init_text_end__;
const char *const __kernel_init_data_start = (char *) &__kernel_init_data_start__;
const char *const __kernel_init_data_end	 = (char *) &__kernel_init_data_end__;

const char *const __kernel_framework_kddf_code_start = (char *) &__kernel_framework_kddf_text_start__;
const char *const __kernel_framework_kddf_code_end	  = (char *) &__kernel_framework_kddf_text_end__;
const char *const __kernel_framework_kddf_data_start = (char *) &__kernel_framework_kddf_data_start__;
const char *const __kernel_framework_kddf_data_end	  = (char *) &__kernel_framework_kddf_data_end__;

const char *const __kernel_vmap_addrspace = (char *) &__kernel_vmap_addrspace__;

/*
 * ___ Kernel memory segments ___________________________________________________________ */

enum {

	__KERNEL_SEG_IMAGE = 0,

	__KERNEL_SEG_TEXT,
	__KERNEL_SEG_DATA,

	__KERNEL_SEG_LIBRARY_TEXT,
	__KERNEL_SEG_LIBRARY_DATA,

	__KERNEL_SEG_EXCEPTION_TEXT,
	__KERNEL_SEG_EXCEPTION_DATA,
	__KERNEL_SEG_INTERRUPTS_TEXT,
	__KERNEL_SEG_INTERRUPTS_DATA,
	__KERNEL_SEG_SYSCALLS_TEXT,
	__KERNEL_SEG_SYSCALLS_DATA,

	__KERNEL_SEG_CORE_TEXT,
	__KERNEL_SEG_CORE_DATA,

#ifdef CONFIG_KERNEL_SYMBOLS
	__KERNEL_SEG_KERNEL_SYMBOLS,
#endif /* CONFIG_KERNEL_SYMBOLS */

	__KERNEL_SEG_FRAMEWORK_KDDF_TEXT,
	__KERNEL_SEG_FRAMEWORK_KDDF_DATA,

	__KERNEL_SEG_MODULES_OBJECTS,
	__KERNEL_SEG_DRIVERS_OBJECTS,
	__KERNEL_SEG_USER_PROGRAMS_OBJECTS,

	__KERNEL_SEG_VMAP_ADDRSPACE,

};

extern const mm_memory_segment_t _MemorySegmentClass_;
extern const object _Object_Type_;

static const type_descriptor_t __memory_segment_init_object = {
	.size		  = sizeof(mm_memory_segment_t),
	.alignment = alignof(mm_memory_segment_t),
	.base		  = (type_descriptor_t *) &_Object_Type_,
	.Type		  = &_MemorySegmentClass_,
};

#define __KERNEL_SEGMENT_ENTRY(_index, _name, _vbase, _vend, _permissions, _attributes)													\
	[_index] = {																																					\
		._baseclass_._baseclass_					 = __memory_segment_init_object,																	\
		._baseclass_.name								 = _name,																								\
		._baseclass_.parent							 = __sys_kernel_addrspace,																			\
		.seg_address.virtual.base.pointer_const = &_vbase,																								\
		.seg_address.virtual.end.pointer_const	 = &_vend,																								\
		.seg_address.physical.base.address		 = mm_virt_to_phys_addr(&_vbase),																\
		.seg_address.physical.end.address		 = mm_virt_to_phys_addr(&_vend),																	\
		.seg_permissions								 = __mm_SEGMENT_PERMISSIONS_INIT(__mm_SEGMENT_PERMISSIONS_ ## _permissions),		\
		.seg_attributes								 = __mm_SEGMENT_ATTRIBUTES_INIT(__mm_SEGMENT_ATTRIBUTES_ ## _attributes),			\
	}

mm_memory_segment_t __sys_kernel_addrspace_segments [] = {
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_IMAGE, 			  "system.image",				 __system_image_start__, 			  __system_image_end__, 			 2 (Kernel,Readable),				2 (Protected,NotMapped)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_TEXT, 			  "kernel.text", 				 __kernel_text_start__, 			  __kernel_text_end__, 				 3 (Kernel,Readable,Executable), 2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_DATA, 			  "kernel.data", 				 __kernel_data_start__, 			  __kernel_data_end__, 				 3 (Kernel,Readable,Writable),   2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_LIBRARY_TEXT,	  "kernel/library.text", 	 __kernel_library_text_start__, 	  __kernel_library_text_end__, 	 3 (Kernel,Readable,Executable), 2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_LIBRARY_DATA,	  "kernel/library.data",	 __kernel_library_data_start__, 	  __kernel_library_data_end__,	 3 (Kernel,Readable,Writable),   2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_EXCEPTION_TEXT,  "kernel/execptions.text", __kernel_exceptions_text_start__, __kernel_exceptions_text_end__, 3 (Kernel,Readable,Executable), 2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_EXCEPTION_DATA,  "kernel/execptions.data", __kernel_exceptions_data_start__, __kernel_exceptions_data_end__, 3 (Kernel,Readable,Writable),   2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_INTERRUPTS_TEXT, "kernel/interrupts.text", __kernel_interrupts_text_start__, __kernel_interrupts_text_end__, 3 (Kernel,Readable,Executable), 2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_INTERRUPTS_DATA, "kernel/interrupts.data", __kernel_interrupts_data_start__, __kernel_interrupts_data_end__, 3 (Kernel,Readable,Writable),   2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_SYSCALLS_TEXT,   "kernel/syscalls.text", 	 __kernel_syscalls_text_start__,	  __kernel_syscalls_text_end__,	 3 (Kernel,Readable,Executable), 2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_SYSCALLS_DATA,   "kernel/syscalls.data", 	 __kernel_syscalls_data_start__,	  __kernel_syscalls_data_end__,	 3 (Kernel,Readable,Writable),   2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_CORE_TEXT,		  "kernel/core.text", 		 __kernel_core_text_start__,		  __kernel_core_text_end__, 		 3 (Kernel,Readable,Executable), 2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_CORE_DATA, 		  "kernel/core.data", 		 __kernel_core_data_start__,		  __kernel_core_data_end__,		 3 (Kernel,Readable,Writable),	2 (Protected,Cacheable)),
#ifdef CONFIG_KERNEL_SYMBOLS
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_KERNEL_SYMBOLS,  "kernel/symbols",	__kernel_symbols_table_start__,	 __kernel_symbols_table_end__,	 2 (Kernel,Readable),				2 (Protected,Cacheable)),
#endif /* CONFIG_KERNEL_SYMBOLS */
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_VMAP_ADDRSPACE,		  "kvmap",				  __kernel_vmap_addrspace__, 						 *((char *) &__kernel_vmap_addrspace__ + Size_32MiB),	3 (Kernel,Readable,Writable),	  	2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_FRAMEWORK_KDDF_TEXT,   "kddf.text",			  __kernel_framework_kddf_text_start__,		 __kernel_framework_kddf_text_end__,						3 (Kernel,Readable,Executable),	2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_FRAMEWORK_KDDF_DATA,   "kddf.data",			  __kernel_framework_kddf_data_start__,		 __kernel_framework_kddf_data_end__,						3 (Kernel,Readable,Writable),		2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_MODULES_OBJECTS,		  "modules/objects",	  __kernel_modules_objects_start__,				 __kernel_modules_objects_end__,								2 (Kernel,Readable),					2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_DRIVERS_OBJECTS,		  "drivers/objects",	  __kernel_drivers_objects_start__,				 __kernel_drivers_objects_end__,								3 (Kernel,Readable,Executable),	2 (Protected,Cacheable)),
	__KERNEL_SEGMENT_ENTRY(__KERNEL_SEG_USER_PROGRAMS_OBJECTS, "uprograms/objects", __kernel_userland_programs_objects_start__, __kernel_userland_programs_objects_end__,				2 (Kernel,Readable),					2 (Protected,Cacheable)),
};

const mm_memory_segment_t* __sys_kernel_addrspace_segment_pointers[] = {
	[__KERNEL_SEG_IMAGE]						 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_IMAGE],						/* Kernel image (text+data) segment */
	[__KERNEL_SEG_TEXT] 						 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT],							/* Text (code) segment */
	[__KERNEL_SEG_DATA]						 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA],							/* Data segment */
	[__KERNEL_SEG_LIBRARY_TEXT]			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_LIBRARY_TEXT],				/* Exported library code segment */
	[__KERNEL_SEG_LIBRARY_DATA]			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_LIBRARY_DATA],				/* Exported library data segment */
	[__KERNEL_SEG_EXCEPTION_TEXT]			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_EXCEPTION_TEXT],			/* Kernel exception handlers */
	[__KERNEL_SEG_EXCEPTION_DATA]			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_EXCEPTION_DATA], 			/* Kernel exception handlers' data */
	[__KERNEL_SEG_INTERRUPTS_TEXT] 		 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_INTERRUPTS_TEXT],			/* Kernel interrupts handlers */
	[__KERNEL_SEG_INTERRUPTS_DATA] 		 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_INTERRUPTS_DATA], 			/* Kernel interrupts handlers' data */
	[__KERNEL_SEG_SYSCALLS_TEXT] 			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_SYSCALLS_TEXT],				/* Kernel system call handlers */
	[__KERNEL_SEG_SYSCALLS_DATA] 			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_SYSCALLS_DATA], 			/* Kernel system call handlers' data */
	[__KERNEL_SEG_CORE_TEXT]				 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_CORE_TEXT],					/* Kernel processor mode switch core functionality */
	[__KERNEL_SEG_CORE_DATA]				 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_CORE_DATA],					/* Kernel processor mode switch core data */
#ifdef CONFIG_KERNEL_SYMBOLS
	[__KERNEL_SEG_KERNEL_SYMBOLS]			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_KERNEL_SYMBOLS],			/* Kernel symbols */
#endif /* CONFIG_KERNEL_SYMBOLS */
	[__KERNEL_SEG_FRAMEWORK_KDDF_TEXT] 	 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_FRAMEWORK_KDDF_TEXT], 	/* Kernel KDDF code */
	[__KERNEL_SEG_FRAMEWORK_KDDF_DATA] 	 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_FRAMEWORK_KDDF_DATA], 	/* Kernel KDDF data */
	[__KERNEL_SEG_MODULES_OBJECTS] 		 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_MODULES_OBJECTS],			/* ELF objects of kernel loadable modules */
	[__KERNEL_SEG_DRIVERS_OBJECTS] 		 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_DRIVERS_OBJECTS],			/* ELF objects of kernel loadable drivers */
	[__KERNEL_SEG_USER_PROGRAMS_OBJECTS] = & __sys_kernel_addrspace_segments[__KERNEL_SEG_USER_PROGRAMS_OBJECTS],	/* ELF objects of userland program objects */
	[__KERNEL_SEG_VMAP_ADDRSPACE]			 = & __sys_kernel_addrspace_segments[__KERNEL_SEG_VMAP_ADDRSPACE], 			/* Kernel virtual pages mapping area */
};

__mm_memory_segments_list_t __sys_kernel_core_segments_for_system;
__mm_memory_segments_list_t __sys_kernel_core_segments_for_drivers;
__mm_memory_segments_list_t __sys_kernel_core_segments_for_userland;

static __mm_addrspace_segment_t __kaddrspace_segments[array_capacity(__sys_kernel_addrspace_segments)];

#define KERNEL_ADDRSPACE_NR_SEGMENTS array_capacity(__sys_kernel_addrspace_segments)

mm_memory_segment_t *const __sys_kernel_image_segment					  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_IMAGE];
mm_memory_segment_t *const __sys_kernel_text_segment					  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_TEXT];
mm_memory_segment_t *const __sys_kernel_data_segment					  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_DATA];
mm_memory_segment_t *const __sys_kernel_library_text_segment		  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_LIBRARY_TEXT];
mm_memory_segment_t *const __sys_kernel_library_data_segment		  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_LIBRARY_DATA];
mm_memory_segment_t *const __sys_kernel_core_text_segment			  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_CORE_TEXT];
mm_memory_segment_t *const __sys_kernel_core_data_segment			  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_CORE_DATA];
mm_memory_segment_t *const __sys_kernel_exceptions_text_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_EXCEPTION_TEXT];
mm_memory_segment_t *const __sys_kernel_exceptions_data_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_EXCEPTION_DATA];
mm_memory_segment_t *const __sys_kernel_interrupts_text_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_INTERRUPTS_TEXT];
mm_memory_segment_t *const __sys_kernel_interrupts_data_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_INTERRUPTS_DATA];
mm_memory_segment_t *const __sys_kernel_syscalls_text_segment		  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_SYSCALLS_TEXT];
mm_memory_segment_t *const __sys_kernel_syscalls_data_segment		  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_SYSCALLS_DATA];
#ifdef CONFIG_KERNEL_SYMBOLS
mm_memory_segment_t *const __sys_kernel_symbols_table_segment		  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_KERNEL_SYMBOLS];
#endif /* CONFIG_KERNEL_SYMBOLS */
mm_memory_segment_t *const __sys_kernel_framework_kddf_text_segment = &__sys_kernel_addrspace_segments [__KERNEL_SEG_FRAMEWORK_KDDF_TEXT];
mm_memory_segment_t *const __sys_kernel_framework_kddf_data_segment = &__sys_kernel_addrspace_segments [__KERNEL_SEG_FRAMEWORK_KDDF_DATA];
mm_memory_segment_t *const __sys_kernel_modules_objects_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_MODULES_OBJECTS];
mm_memory_segment_t *const __sys_kernel_drivers_objects_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_DRIVERS_OBJECTS];
mm_memory_segment_t *const __sys_kernel_uprograms_objects_segment	  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_USER_PROGRAMS_OBJECTS];
mm_memory_segment_t *const __sys_kernel_vmap_segment					  = &__sys_kernel_addrspace_segments [__KERNEL_SEG_VMAP_ADDRSPACE];

virt_addr_t __sys_boot_stack_virtual_pointer;
phys_addr_t __sys_boot_stack_physical_address;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_establish_kernel_address_space
 * Description   : Bring up and initialize the address space of the kernel.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - The bootstrap parameters block.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
__sys_establish_kernel_address_space (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( __sys_kernel_addrspace == (void *) &__sys_kernel_addrspace__ );

	debug_printf_trace("__sys_kernel_addrspace=%p.", __sys_kernel_addrspace);
	debug_printf_trace("__kthread_bootcpu_System_thread=%p.", __sys_kthread_bootcpu);

	for ( unsigned int seg_i = 0; seg_i < array_capacity(__sys_kernel_addrspace_segments); ++seg_i ) {

		__sys_kernel_addrspace_segments[seg_i].seg_size	=
			__sys_kernel_addrspace_segments[seg_i].seg_address.virtual.end.address - __sys_kernel_addrspace_segments[seg_i].seg_address.virtual.base.address;

		__kaddrspace_segments[seg_i].mse_segment = &__sys_kernel_addrspace_segments[seg_i];

		debug_printf_trace("Added memory segment %p-%p (%s) to kernel addrspace memory segments set.",
			__sys_kernel_addrspace_segments[seg_i].seg_address.virtual.base.address,
			__sys_kernel_addrspace_segments[seg_i].seg_address.virtual.end.address,
			object_name(&__sys_kernel_addrspace_segments[seg_i]));
	}

	status_t status = __sys_Status_ERROR_General_Fault;

	kernel_address_space_t *const kernspace =
		kernel_address_space_bootstrap(&__sys_kernel_addrspace__, "kernel", __kaddrspace_segments, array_capacity(__kaddrspace_segments),
												 __sys_page_table_allocator, __sys_machine, NULL);

	if ( unlikely ( kernspace == NULL || _isError(kernspace) ) )
		return (kernspace == NULL) ? __sys_Status_ERROR_General_Fault : _status_of_Error(kernspace);

	assert ( reference_counter_read(mm_addrspace_refcounter(__sys_kernel_addrspace)) == 1 );

	/* Call the architecture's kernel address space setup code to do all the
	 * architecture-specific initialization needed. */
	status = __arch_establish_kernel_address_space(sysconfig);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	boot_printf(BOOTLOG_LEVEL_NORMAL, "Kernel physical addrspace - Text: %lxh/+%lxh, Data: %lxh/+%lxh, Stack: %lxh/-%lxh. " __CONSOLE_ENDL,
		__sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.physical.base.address, __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_size,
		__sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.physical.base.address, __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_size,
		__sys_boot_stack_physical_address + CONFIG_KERNEL_BOOT_STACK_SIZE, CONFIG_KERNEL_BOOT_STACK_SIZE);

	boot_printf(BOOTLOG_LEVEL_NORMAL, "Kernel virtual addrspace - Text: %lxh/+%lxh, Data: %lxh/+%lxh, Stack: %lxh/-%lxh. " __CONSOLE_ENDL,
		__sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address, __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_size,
		__sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address, __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_size,
		__sys_boot_stack_virtual_pointer + CONFIG_KERNEL_BOOT_STACK_SIZE, CONFIG_KERNEL_BOOT_STACK_SIZE);

	boot_printf(BOOTLOG_LEVEL_DEBUG, "Kernel KDDF addrspace - Text: %lxh/+%lxh, Data: %lxh/+%lxh. " __CONSOLE_ENDL,
		__sys_kernel_addrspace_segments[__KERNEL_SEG_FRAMEWORK_KDDF_TEXT].seg_address.virtual.base.address, __sys_kernel_addrspace_segments[__KERNEL_SEG_FRAMEWORK_KDDF_TEXT].seg_size,
		__sys_kernel_addrspace_segments[__KERNEL_SEG_FRAMEWORK_KDDF_DATA].seg_address.virtual.base.address, __sys_kernel_addrspace_segments[__KERNEL_SEG_FRAMEWORK_KDDF_DATA].seg_size);

	/* ________________________________________________________________________________________________________________________
	 * Validate non-overlapping kernel segments in both physical and virtual addresss spaces.
	 */

	/* Virtual address space */

	function_postcondition ( (__sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address < __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address
		&& __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_size - 1 < __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address)
		|| __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address > __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_size - 1 );

	function_postcondition ( (__sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address < __sys_boot_stack_virtual_pointer
		&& __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_size - 1 < __sys_boot_stack_virtual_pointer)
		|| __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_address.virtual.base.address > __sys_boot_stack_virtual_pointer + CONFIG_KERNEL_BOOT_STACK_SIZE - 1 );

	function_postcondition ( (__sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address < __sys_boot_stack_virtual_pointer
		&& __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_size - 1 < __sys_boot_stack_virtual_pointer)
		|| __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_address.virtual.base.address > __sys_boot_stack_virtual_pointer + CONFIG_KERNEL_BOOT_STACK_SIZE - 1 );

	function_postcondition_loop (
		for ( unsigned int seg_i = 0; seg_i < KERNEL_ADDRSPACE_NR_SEGMENTS; ++seg_i ),
			__sys_kernel_addrspace_segments[seg_i].seg_size	== __sys_kernel_addrspace_segments[seg_i].seg_address.virtual.end.address - __sys_kernel_addrspace_segments[seg_i].seg_address.virtual.base.address );

	/* Physical address space */

	function_postcondition ( (__sys_kernel_text_segment->seg_address.physical.base.address < __sys_kernel_data_segment->seg_address.physical.base.address
		&& __sys_kernel_text_segment->seg_address.physical.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_size - 1 < __sys_kernel_data_segment->seg_address.physical.base.address)
		|| __sys_kernel_text_segment->seg_address.physical.base.address > __sys_kernel_data_segment->seg_address.physical.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_size - 1 );

	function_postcondition ( (__sys_kernel_text_segment->seg_address.physical.base.address < __sys_boot_stack_physical_address
		&& __sys_kernel_text_segment->seg_address.physical.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_TEXT].seg_size - 1 < __sys_boot_stack_physical_address)
		|| __sys_kernel_text_segment->seg_address.physical.base.address > __sys_boot_stack_physical_address + CONFIG_KERNEL_BOOT_STACK_SIZE - 1 );

	function_postcondition ( (__sys_kernel_data_segment->seg_address.physical.base.address < __sys_boot_stack_physical_address
		&& __sys_kernel_data_segment->seg_address.physical.base.address + __sys_kernel_addrspace_segments[__KERNEL_SEG_DATA].seg_size - 1 < __sys_boot_stack_physical_address)
		|| __sys_kernel_data_segment->seg_address.physical.base.address > __sys_boot_stack_physical_address + CONFIG_KERNEL_BOOT_STACK_SIZE - 1 );

	function_postcondition ( typeid(&__sys_kernel_addrspace__) == __class_KernelAddressSpace );
	function_postcondition ( __sys_kernel_addrspace == (void*) &__sys_kernel_addrspace__ );

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
