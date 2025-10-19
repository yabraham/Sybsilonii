
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    userland/init.c                                                                 **
 **  Description: Starting up OS-builtin userspace programs.                                      **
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
#include <error-handling/error.h>
#include <system/configuration.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_objects_cache.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/address_spaces/program/userland_address_space.h>
#include <system/physmemzones.h>
#include <schedulers/thread_schedulers.h>
#include <uprogram.h>
#include <kernel/objects.h>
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
 * Function Name : __sys_start_userland_programs
 * Description   : Start operating system builtin userspace applications.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - The bootstrap parameters block.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
__sys_start_userland_programs (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

#if 1
//	if ( mm_memory_segment_size(__sys_kernel_uprograms_objects_segment) > 0 ) {
	if ( __sys_kernel_uprograms_objects_segment->seg_size > 0 ) {
		/* Map in the the operating system builtin userspace programs ELF objects. */
		mm_map_memory_segment(__sys_kernel_uprograms_objects_segment, __sys_kernel_addrspace);
	}
#endif

	const kernel_uprograms_directory_entry_t *const uprogsdir = (void *) &__kernel_userland_programs_directory_start__;
	const unsigned long uprogsdir_sz = (unsigned long) ((char *) &__kernel_userland_programs_directory_end__ - (char *) &__kernel_userland_programs_directory_start__);
	const unsigned long uprogsdir_nr_programs = uprogsdir_sz / sizeof(*uprogsdir);

	const char *const uprograms_objects = (char *) &__kernel_userland_programs_objects_start__;

	assert ( (uprogsdir_sz % sizeof(kernel_uprograms_directory_entry_t)) == 0 );

	unsigned int nr_started_uprograms = 0;
	unsigned int nr_failed_uprograms = 0;

	if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE )
		boot_puts_normal(BOOT_PRF_PREFIX(sys) "UPROG_start: " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Running operating system user programs -- " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	else
		boot_puts_normal(BOOT_PRF_PREFIX(sys) "Running operating system user programs... ");

	/* Scan the userland programs directory and generates each one a userspace process
	 * representation (ELF object and a userland thread).
	 */

	for ( unsigned long uprogram_i = 0; uprogram_i < uprogsdir_nr_programs; ++uprogram_i) {

		void *const elfobjimage = (objfmt_elf_t *) (uprograms_objects + uprogsdir[uprogram_i].uprog_image_offset);

		if ( (unsigned long) elfobjimage >= (unsigned long) &__kernel_userland_programs_objects_end__ )
			break;

		debug_printf_trace("Loading the user program ‘%s’ %s%s%sat offset %lu and size %zu located at %p... ",
								 uprogsdir[uprogram_i].uprog_name,
								 ( uprogsdir[uprogram_i].uprog_description[0] != '\0' ) ? "("														 : "",
								 ( uprogsdir[uprogram_i].uprog_description[0] != '\0' ) ? (char *) uprogsdir[uprogram_i].uprog_description : "",
								 ( uprogsdir[uprogram_i].uprog_description[0] != '\0' ) ? ") "													 : "",
								 uprogsdir[uprogram_i].uprog_image_offset, uprogsdir[uprogram_i].uprog_image_size, elfobjimage);

		boot_printf_verbose(BOOT_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_C_BRWHITE "•" __CONSOLE_ANSI_SEQ_RESET " Loading the user program " __CONSOLE_ANSI_SEQ_C_BRWHITE "%s" __CONSOLE_ANSI_SEQ_RESET "%s%s%s... ",
								  uprogsdir[uprogram_i].uprog_name,
								  ( uprogsdir[uprogram_i].uprog_description[0] != '\0' ) ? " ("													  : "",
								  ( uprogsdir[uprogram_i].uprog_description[0] != '\0' ) ? (char *) uprogsdir[uprogram_i].uprog_description : "",
								  ( uprogsdir[uprogram_i].uprog_description[0] != '\0' ) ? ")"													  : "");

		/* ___________________________________________________________________
		 * Create a userland program from the ELF object @elfobj. */

		__uprog_elf_userland_program_t *const elfuprog =
			__uprog_elf_userland_program_create_from_memory_image(elfobjimage, uprogsdir[uprogram_i].uprog_image_size, __sys_kmem, __sys_machine, NULL);

		if ( _isError(elfuprog) ) {
			debug_printf_trace("(!) ERROR: Could not load the user program ‘%s’ at %p: %s" __CONSOLE_ENDL, uprogsdir[uprogram_i].uprog_name, elfobjimage,_error_description(elfuprog));
			boot_printf_verbose("(!) ERROR: Could not load the user program ‘%s’ (%s) !", uprogsdir[uprogram_i].uprog_name, _error_description(elfuprog));
			delete(elfuprog);
			nr_failed_uprograms++;
			continue;
		}

		/* Create the user thread and map-in its address space. */
		userland_thread_t *const userland_thread =
			create_userland_thread(object_name(elfuprog), __uprog_to_userland_program(elfuprog), __sys_current_cpu->schedulers[0],
										  elfuprog, Thread_Priority_Low);

		if ( unlikely ( userland_thread == NULL || _isError(userland_thread) ) ) {
			if ( _isError(userland_thread ) ) {
				debug_printf_trace("(!) ERROR: Could not create a user thread for ‘%s’ at %p: %s" __CONSOLE_ENDL, object_name(elfuprog), elfobjimage,_error_description(userland_thread));
				boot_printf_verbose(__CONSOLE_ANSI_SEQ_BOOT_WARNING "(!) ERROR:" __CONSOLE_ANSI_SEQ_RESET " Could not create the user program thread ‘%s’: %s !" __CONSOLE_ENDL,
										  object_name(elfuprog), _error_description(userland_thread));
			}
			delete(elfuprog);
			nr_failed_uprograms++;
			continue;
		}

		nr_started_uprograms++;

		/* Add the thread to the system: Push it to the CPU scheduler's runq to be scheduled to run whenever. */
//		scheduler_enqueue_thread(userland_thread);

		boot_printf_debug(BOOT_PRF_PREFIX(sys) "User program ‘%s’ started.", object_name(elfuprog));

		assert ( elfuprog->uprog_elfobj != NULL );

		boot_puts_normal("OK" __CONSOLE_ENDL);
		debug_printf_trace("The user progarm ‘%s’ at %p started successfully.", object_name(elfuprog), elfobjimage);

	} /* for */

	if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE ) {
		if ( nr_started_uprograms > 0 ) {
			if ( nr_failed_uprograms == 0 )
				boot_printf_normal(BOOT_PRF_PREFIX(sys) "UPROG_start: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "Successfully started the user programs. " __CONSOLE_ANSI_SEQ_RESET);
			else
				boot_printf_normal(BOOT_PRF_PREFIX(sys) "UPROG_start: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "Some user programs started successfully but others failed. " __CONSOLE_ANSI_SEQ_RESET);
			boot_printf_normal("(# started: " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u"  __CONSOLE_ANSI_SEQ_RESET " | # failed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u"
									 __CONSOLE_ANSI_SEQ_RESET ") " __CONSOLE_ENDL, nr_started_uprograms, nr_failed_uprograms);
			if ( nr_failed_uprograms > 0 )
				boot_printf_normal(BOOT_PRF_PREFIX_CONT(sys) "                      " "(See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		} else {
			if ( nr_failed_uprograms == uprogsdir_nr_programs )
				boot_puts_normal(BOOT_PRF_PREFIX(sys) "UPROG_start: FAILED: " __CONSOLE_ANSI_SEQ_C_BRWHITE "Error occured while loading user program. No user program has been started. " __CONSOLE_ANSI_SEQ_RESET
									  "(See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
			else
				boot_puts_normal(BOOT_PRF_PREFIX(sys) "UPROG_start: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "No user program was found. " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		}
	} else {
		if ( nr_started_uprograms > 0 )
			boot_puts_normal("OK. " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		else
			boot_puts_normal("OK (no user program has been found). " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
