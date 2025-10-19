
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device-drivers/address_space.c                                                  **
 **  Description: The address space assoicated with any driver thread.                            **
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
#include <drivers.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/address_spaces/program/driver_address_space.h>
#include <system/physmemzones.h>
#include <driver/kdrv.h>
#include <driver/symbols_table.h>
#include <schedulers/thread_schedulers.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_init_kernel_device_driver_modules
 * Description   : Setup up and initialize the driverland address space.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - The bootstrap parameters block.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
__sys_init_kernel_device_driver_modules (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	const unsigned long text_segsize =
			__sys_driverland_addrspace_segments[__DRIVER_SEG_TEXT].seg_address.virtual.end.address
		-  __sys_driverland_addrspace_segments[__DRIVER_SEG_TEXT].seg_address.virtual.base.address;

	__sys_driverland_addrspace_segments[__DRIVER_SEG_TEXT].seg_size = text_segsize;

	const unsigned long data_segsize =
			__sys_driverland_addrspace_segments[__DRIVER_SEG_DATA].seg_address.virtual.end.address
		-  __sys_driverland_addrspace_segments[__DRIVER_SEG_DATA].seg_address.virtual.base.address;

	__sys_driverland_addrspace_segments[__DRIVER_SEG_DATA].seg_size = data_segsize;

	boot_puts_normal(BOOT_PRF_PREFIX(sys) "KDRV_init: " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Loading kernel driver modules (in order of dependencies) -- " __CONSOLE_ANSI_SEQ_RESET);

	if ( __sys_kernel_drivers_objects_segment->seg_size == 0 ) {
		boot_puts_normal(__CONSOLE_ANSI_SEQ_C_BRWHITE "OK" __CONSOLE_ANSI_SEQ_RESET " (No driver module is available)." __CONSOLE_ENDL);
		return SUCCESS;
	}

	boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	const __kmod_kernel_modules_directory_entry_t *const kmoddir = (void *) &__kernel_drivers_directory_start__;
	const unsigned long kmoddir_sz = (unsigned long) ((char *) &__kernel_drivers_directory_end__ - (char *) &__kernel_drivers_directory_start__);
	const unsigned long kmoddir_nr_modules = kmoddir_sz / sizeof(*kmoddir);

	const char *const drivers_modules = (char *) &__kernel_drivers_objects_start__;

	assert ( (kmoddir_sz % sizeof(__kmod_kernel_modules_directory_entry_t)) == 0 );

	unsigned int nr_loaded_modules = 0;
	unsigned int nr_failed_modules = 0;

	/* Map in the the kernel driver ELF objects. */
	mm_unmap_memory_segment(__sys_kernel_drivers_objects_segment, __sys_kernel_addrspace);
	__mm_segment_add_permissions_mask(__sys_kernel_drivers_objects_segment, mm_segment_access_Writable);
	mm_map_memory_segment(__sys_kernel_drivers_objects_segment, __sys_kernel_addrspace);

	/* Scan the driver modules directory and generates for each one a kernel driver
	 * representation (ELF object, kernel module and a driver thread).
	 */

	for ( unsigned long module_i = 0; module_i < kmoddir_nr_modules; ++module_i) {

		void *const elfobjimage = (objfmt_elf_t *) (drivers_modules + kmoddir[module_i].kmod_image_offset);
		const size_t elfobjsz = kmoddir[module_i].kmod_image_size;

		debug_printf_trace("Loading the kernel driver module ‘%s’ %s%s%sat offset %lu and size %zu located at %p... ",
								 kmoddir[module_i].kmod_name,
								 ( kmoddir[module_i].kmod_description[0] != '\0' ) ? "("														 : "",
								 ( kmoddir[module_i].kmod_description[0] != '\0' ) ? (char *) kmoddir[module_i].kmod_description : "",
								 ( kmoddir[module_i].kmod_description[0] != '\0' ) ? ") "													 : "",
								 kmoddir[module_i].kmod_image_offset, elfobjsz, elfobjimage);

		boot_printf_verbose(BOOT_PRF_PREFIX(driver) __CONSOLE_ANSI_SEQ_C_BRWHITE "•" __CONSOLE_ANSI_SEQ_RESET " Loading the kernel driver module " __CONSOLE_ANSI_SEQ_C_BRWHITE "%s" __CONSOLE_ANSI_SEQ_RESET "%s%s%s... ",
								  kmoddir[module_i].kmod_name,
								  ( kmoddir[module_i].kmod_description[0] != '\0' ) ? " ("													  : "",
								  ( kmoddir[module_i].kmod_description[0] != '\0' ) ? (char *) kmoddir[module_i].kmod_description : "",
								  ( kmoddir[module_i].kmod_description[0] != '\0' ) ? ")"													  : "");

		/* Create an ELF object from the memory image @elfobjimage.
		 */

		objfmt_elf_driver_module_t *const elfobjkdrv =
			objfmt_elf_create_driver_module_from_memory_image(elfobjimage, elfobjsz, __sys_kmem);

		if ( _isError(elfobjkdrv) ) {
			debug_printf_trace("(!) ERROR: Could not load the kernel driver module ‘%s’ at %p: %s",
									 kmoddir[module_i].kmod_name, kmoddir[module_i].kmod_description, elfobjimage, _error_description(elfobjkdrv));
			boot_printf_verbose(__CONSOLE_ANSI_SEQ_BOOT_WARNING "Failed!" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRF_PREFIX_CONT(sys) "    " BOOT_PRF_CONT __CONSOLE_ANSI_SEQ_ERROR "(!) ERROR:" __CONSOLE_ANSI_SEQ_RESET " Could not load the kernel driver module ‘%s’ (%s) !" __CONSOLE_ENDL,
									  kmoddir[module_i].kmod_name, _error_description(elfobjkdrv));
			nr_failed_modules++;
			continue;
		}

		/* Create a kernel driver module from the ELF object @elfobj.
		 */

		const __kmod_kernel_module_header_t *const kdrvhdr = __objfmt_elf_to_kernel_module(elfobjkdrv)->oekm_module_header;

		__kdrv_elf_driver_module_t *const drv_kmod =
			__kdrv_elf_driver_module_allocate(__sys_kmem, (char *) kdrvhdr->module_name, elfobjkdrv, __sys_kernel_addrspace, NULL);

		if ( _isError(drv_kmod) ) {
			debug_printf_trace("(!) ERROR: Could not load the kernel driver module ‘%s’ at %p: %s",
									 kdrvhdr->module_name, elfobjimage,_error_description(drv_kmod));
			boot_printf_verbose(__CONSOLE_ANSI_SEQ_BOOT_WARNING "Failed!" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRF_PREFIX_CONT(sys) "    " BOOT_PRF_CONT __CONSOLE_ANSI_SEQ_ERROR "(!) ERROR: " __CONSOLE_ANSI_SEQ_RESET "Could not load the kernel driver module ‘%s’ (%s) !" __CONSOLE_ENDL,
									  kdrvhdr->module_name, _error_description(drv_kmod));
			nr_failed_modules++;
			continue;
		}

		assert ( __kmod_to_kernel_module(drv_kmod) != NULL );
		assert ( kdrvhdr != NULL );

		__kmod_kernel_module_t *const kdrv =  __kmod_to_kernel_module(drv_kmod);

		kdrv->kmod_init  = (kmod_init_method_t) kdrvhdr->kmod_init;
		kdrv->kmod_entry = (kmod_entry_method_t) kdrvhdr->kmod_entry;
		kdrv->kmod_exit  = (kmod_exit_method_t) kdrvhdr->kmod_exit;

		debug_printf_trace("Driver module ‘%s’ initialization point is %p.", __kmod_module_name(kdrv), kdrv->kmod_init);
		debug_printf_trace("Driver module ‘%s’ entry point is %p.", __kmod_module_name(kdrv), kdrv->kmod_entry);
		debug_printf_trace("Driver module ‘%s’ exit point is %p.", __kmod_module_name(kdrv), kdrv->kmod_exit);

		assert ( __kdrv_to_driver_module(drv_kmod) != NULL );

		driver_thread_t *const driver_thread =
			create_driver_thread(object_name(elfobjkdrv), __kdrv_to_driver_module(drv_kmod), __sys_current_cpu->schedulers[0],
										(void*)0xab12c, Thread_Priority_Low);

		if ( unlikely ( _isErrorOrNull(driver_thread) ) ) {
			if ( _isError(driver_thread ) ) {
				debug_printf_trace("(!) ERROR: Could not create the kernel driver thread ‘%s’ at %p: %s", kdrvhdr->module_name, elfobjimage,_error_description(driver_thread));
				boot_printf_verbose(__CONSOLE_ANSI_SEQ_BOOT_WARNING "Failed!" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL BOOT_PRF_PREFIX_CONT(sys) "    " BOOT_PRF_CONT __CONSOLE_ANSI_SEQ_ERROR "(!) ERROR:" __CONSOLE_ANSI_SEQ_RESET " Could not create the kernel driver thread ‘%s’: %s !" __CONSOLE_ENDL,
										  kdrvhdr->module_name, _error_description(driver_thread));
			}
			delete(drv_kmod);
			delete(elfobjkdrv);
			nr_failed_modules++;
			continue;
		}

		/* `Add' the driver thread to the system: Push it to the CPU scheduler's runq. */
//		scheduler_enqueue_thread(driver_thread);

		nr_loaded_modules++;

		boot_printf_verbose("OK (version " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u.%u.%u" __CONSOLE_ANSI_SEQ_RESET ") " __CONSOLE_ENDL,
								  __kmod_MODULE_VERSION_MAJOR(kdrvhdr->module_version), __kmod_MODULE_VERSION_MINOR(kdrvhdr->module_version),
								  __kmod_MODULE_VERSION_PATCH(kdrvhdr->module_version));

		boot_printf_debug(BOOT_PRF_PREFIX(driver) "Kernel driver module ‘%s’ has been loaded at %p.", kdrvhdr->module_name, kdrv);

		debug_printf_trace("The kernel driver module ‘%s’ at %p has been loaded successfully.",
								 kmoddir[module_i].kmod_name, elfobjimage, __objfmt_to_elf(elfobjkdrv)->elf_image);
		debugv_printf_trace("Kernel driver module [kmod_name=‘%s’] information: kmod_version=0x%lx, kmod_init=%p, kmod_exit=%p",
								  kdrvhdr->module_name, kdrvhdr->module_version, kdrvhdr->kmod_init, kdrvhdr->kmod_exit);

		ON_DEBUG (__dbg_ksymbols_table_print_table(kdrv->kmod_symbols_table, __kmod_module_name(drv_kmod)));

	} /* for */

	mm_unmap_memory_segment(__sys_kernel_drivers_objects_segment, __sys_kernel_addrspace);
	__mm_segment_del_permissions_mask(__sys_kernel_drivers_objects_segment, mm_segment_access_Writable);
	mm_map_memory_segment(__sys_kernel_drivers_objects_segment, __sys_kernel_addrspace);

	if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE ) {
		if ( nr_loaded_modules > 0 ) {
			if ( nr_failed_modules == 0 )
				boot_printf_normal(BOOT_PRF_PREFIX(sys) "KDRV_init: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "The driver modules have been loaded successfully. " __CONSOLE_ANSI_SEQ_RESET);
			else
				boot_printf_normal(BOOT_PRF_PREFIX(sys) "KDRV_init: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "Some driver modules have been loaded successfully others failed. " __CONSOLE_ANSI_SEQ_RESET);
			boot_printf_normal("(# loaded: " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u"  __CONSOLE_ANSI_SEQ_RESET " | # failed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u"
									 __CONSOLE_ANSI_SEQ_RESET ") " __CONSOLE_ENDL, nr_loaded_modules, nr_failed_modules);
			if ( nr_failed_modules > 0 )
				boot_printf_normal(BOOT_PRF_PREFIX_CONT(sys) "                      " "(See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		} else {
			if ( nr_failed_modules == kmoddir_nr_modules )
				boot_puts_normal(BOOT_PRF_PREFIX(sys) "KDRV_init: " __CONSOLE_ANSI_SEQ_ERROR "FAILED:" __CONSOLE_ANSI_SEQ_C_BRWHITE " Error occured during driver module loading." __CONSOLE_ENDL
									  BOOT_PRF_PREFIX_CONT(sys) "           " "No driver module has been loaded. (See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
			else
				boot_puts_normal(BOOT_PRF_PREFIX(sys) "KDRV_init: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "No driver module was found. " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		}
	} else {
		if ( nr_loaded_modules > 0 )
			boot_puts_normal("OK. " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		else
			boot_puts_normal("OK (no driver module has been found). " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
