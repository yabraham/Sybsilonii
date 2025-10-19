
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <time.h>
#include <thread.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <driver/address_space.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <system/physmemzones.h>
#include <schedulers/thread_schedulers.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern kernel_address_space_t __sys_kernel_addrspace__;
extern const mm_memory_segment_t _MemorySegmentClass_;
extern const object _Object_Type_;

static const type_descriptor_t __driver_memory_segment_init_object = {
	.size			= sizeof(mm_memory_segment_t),
	.alignment	= alignof(mm_memory_segment_t),
	.base			= (type_descriptor_t *) &_Object_Type_,
	.Type			= &_MemorySegmentClass_,
};

/*
 * ___ Driver interface memory segments ___________________________________________________________ */

#define __DRIVER_SEGMENT_ENTRY(_index, _name, _vbase, _vend, _permissions, _attributes)													\
	[_index] = {																																					\
		._baseclass_._baseclass_					 = __driver_memory_segment_init_object,														\
		._baseclass_.name								 = _name,																								\
		._baseclass_.parent							 = & __sys_kernel_addrspace__,																	\
		.seg_address.virtual.base.pointer_const = &_vbase,																								\
		.seg_address.virtual.end.pointer_const	 = &_vend,																								\
		.seg_address.physical.base.address		 = mm_virt_to_phys_addr(&_vbase),																\
		.seg_address.physical.end.address		 = mm_virt_to_phys_addr(&_vend),																	\
		.seg_permissions								 = __mm_SEGMENT_PERMISSIONS_INIT(__mm_SEGMENT_PERMISSIONS_ ## _permissions),		\
		.seg_attributes								 = __mm_SEGMENT_ATTRIBUTES_INIT(__mm_SEGMENT_ATTRIBUTES_ ## _attributes),			\
	}

mm_memory_segment_t __sys_driverland_addrspace_segments [] = {
	__DRIVER_SEGMENT_ENTRY(__DRIVER_SEG_TEXT, "drivers.text", __kernel_drivers_text_start__, __kernel_drivers_text_end__, 3 (Driver,Readable,Executable), 2 (Protected,Cacheable)),
	__DRIVER_SEGMENT_ENTRY(__DRIVER_SEG_DATA, "drivers.data", __kernel_drivers_data_start__, __kernel_drivers_data_end__, 3 (Driver,Readable,Writable), 	2 (Protected,Cacheable)),
	__DRIVER_SEGMENT_ENTRY(__KERNEL_SEG_LIBRARY_TEXT,  "kernel/library.text",	__kernel_library_text_start__,		  __kernel_library_text_end__,		  3 (Driver,Readable,Executable), 2 (Protected,Cacheable)),
	__DRIVER_SEGMENT_ENTRY(__DRIVER_SEG_FRAMEWORK_KDDF, "framework/kddf.text",	__kernel_framework_kddf_text_start__, __kernel_framework_kddf_text_end__, 3 (Driver,Readable,Executable), 2 (Protected,Cacheable)),
};

__mm_memory_segments_list_t __sys_kernel_library_segments_for_drivers;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_initialize_drivers_address_space
 * Description   : Initialize the common address space of kernel drivers.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - The bootstrap parameters block.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
__sys_initialize_drivers_address_space (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	unsigned int seg_i;

	for ( seg_i = 0; seg_i < array_capacity(__sys_driverland_addrspace_segments); ++seg_i ) {

		__sys_driverland_addrspace_segments[seg_i].seg_size	=
			  __sys_driverland_addrspace_segments[seg_i].seg_address.virtual.end.address
			- __sys_driverland_addrspace_segments[seg_i].seg_address.virtual.base.address;

		__mm_memory_segment_entry_t *const memseg = kmemallocate(sizeof(*memseg));

		if ( unlikely ( memseg == NULL ) )
			break;

		memseg->mse_segment = &__sys_driverland_addrspace_segments[seg_i];
		mm_memory_segment_add_to_list(&__sys_kernel_library_segments_for_drivers, memseg);
	}

	if ( seg_i < array_capacity(__sys_driverland_addrspace_segments) ) {	/* failure? */

		__mm_memory_segment_entry_t* memseg_iter, * saved_memseg;
		for_each_memory_segment_safe (&__sys_kernel_library_segments_for_drivers, memseg_iter, saved_memseg) {
			mm_memory_segment_remove_from_list(&__sys_kernel_library_segments_for_drivers, memseg_iter);
			kmemfree(memseg_iter);
		}

		return __sys_Status_ERROR_Out_Of_Memory;
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
