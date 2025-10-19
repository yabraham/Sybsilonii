
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/module/init.c                                                            **
 **  Description: Initialization of the builtin (i.e. embedded within the image) kernel modules.  **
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
#include <modules.h>
#include <module/kmod.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <kernel/thread.h>
#include <library/containers/HAT-trie.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <boot/boot_print.h>

/* ---------------------------------------------------------------------------------------------------- */

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_init_kernel_modules_objects
 * Description   : Scan the list of kernel loadable module (KLM) in the kernel system imaqge and
 *                 prepare them for loading and execution by perform address binding and relocation.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @boot_params - The bootstrap parameters block.
 * Return        : Result of the operation (SUCCESS for success or Status_ERROR_xxx on error).
 *******************************************************************************************************/

extern status_t
__sys_init_kernel_modules_objects (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	const __kmod_kernel_modules_directory_entry_t *const kmoddir = (void *) &__kernel_modules_directory_start__;
	const unsigned long kmoddir_sz = (unsigned long) ((char *) &__kernel_modules_directory_end__ - (char *) &__kernel_modules_directory_start__);
	const unsigned long kmoddir_nr_modules = kmoddir_sz / sizeof(*kmoddir);

	const char *const modules = (char *) &__kernel_modules_objects_start__;

	assert ( (kmoddir_sz % sizeof(__kmod_kernel_modules_directory_entry_t)) == 0 );

	__kmod_kernel_modules_directory_t *const syskmoddir =
		__kmod_kernel_modules_directory_init (&__sys_kernel_modules_directory, "Kernel Modules Directory", kmoddir, kmoddir_nr_modules);

	if ( _isErrorOrNull(syskmoddir) )
		return syskmoddir != NULL ? _GetStatus(syskmoddir) : __sys_Status_ERROR_General_Fault;

	unsigned int nr_loaded_modules = 0;
	unsigned int nr_failed_modules = 0;

	boot_puts_normal(BOOT_PRF_PREFIX(sys) "KMOD_init: " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Loading builtin kernel modules (in order of dependencies) -- " __CONSOLE_ANSI_SEQ_RESET);

	if ( __sys_kernel_modules_objects_segment->seg_size == 0 ) {
		boot_puts_normal(__CONSOLE_ANSI_SEQ_C_BRWHITE "OK" __CONSOLE_ANSI_SEQ_RESET " (No kernel module is available)." __CONSOLE_ENDL);
		return SUCCESS;
	}

	boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

#if 0
	HAT_Trie_t *const ksymbols_trie = HAT_Trie_allocate("__sys_kernel_modules_symbols", __sys_kmem, 1, sizeof(void*));

	if ( unlikely ( ksymbols_trie == NULL || _isError(ksymbols_trie) ) ) {
		status_t error = ( ksymbols_trie == NULL ) ? __sys_Status_ERROR_Out_Of_Memory : _GetStatus(ksymbols_trie);
		boot_printf_error(BOOT_PRF_PREFIX(sys) "KMOD_init: " __CONSOLE_ANSI_SEQ_ERROR "FAILED:" __CONSOLE_ANSI_SEQ_RESET " Error occured during kernel modules symbols table allocation: %s. " __CONSOLE_ANSI_SEQ_RESET
								"(See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL, _error_description(error));
		debug_printf_trace("(!) ERROR: Failed to allocate the kernel modules symbols table: .", _error_description(error));
		return error;
	}
#endif

	/* Map in the the kernel module ELF objects. */
	mm_unmap_memory_segment(__sys_kernel_modules_objects_segment, __sys_kernel_addrspace);
	__mm_segment_add_permissions_mask(__sys_kernel_modules_objects_segment, mm_segment_access_Writable);
	mm_map_memory_segment(__sys_kernel_modules_objects_segment, __sys_kernel_addrspace);

	/* Scan the kernel modules directory and generates for each one a kernel module
	 * representation and an ELF object.
	 */

	for ( unsigned long module_i = 0; module_i < kmoddir_nr_modules; ++module_i) {

		void *const elfobjimage = (objfmt_elf_t *) (modules + kmoddir[module_i].kmod_image_offset);
		const size_t elfobjsz = kmoddir[module_i].kmod_image_size;

		debug_printf_trace("Loading the kernel module ‘%s’ %s%s%sat offset %lu and size %zu located at %p... ",
								 kmoddir[module_i].kmod_name,
								 ( kmoddir[module_i].kmod_description[0] != '\0' ) ? "("														 : "",
								 ( kmoddir[module_i].kmod_description[0] != '\0' ) ? (char *) kmoddir[module_i].kmod_description : "",
								 ( kmoddir[module_i].kmod_description[0] != '\0' ) ? ") "													 : "",
								 kmoddir[module_i].kmod_image_offset, elfobjsz, elfobjimage);

		boot_printf_verbose(BOOT_PRF_PREFIX(module) __CONSOLE_ANSI_SEQ_C_BRWHITE "•" __CONSOLE_ANSI_SEQ_RESET " Loading the kernel module " __CONSOLE_ANSI_SEQ_C_BRWHITE "%s" __CONSOLE_ANSI_SEQ_RESET "%s%s%s... ",
								  kmoddir[module_i].kmod_name,
								  ( kmoddir[module_i].kmod_description[0] != '\0' ) ? " ("													  : "",
								  ( kmoddir[module_i].kmod_description[0] != '\0' ) ? (char *) kmoddir[module_i].kmod_description : "",
								  ( kmoddir[module_i].kmod_description[0] != '\0' ) ? ")"													  : "");

		status_t status = __sys_Status_ERROR_General_Fault;

		objfmt_elf_kernel_module_t* elfobjkmod = NULL;
		const __kmod_kernel_module_header_t* kmodhdr = NULL;
		__kmod_elf_kernel_module_t* kmod_elf = NULL;

		/* Create an ELF object from the memory image @elfobjimage.
		 */

		do {

			/* Create an ELF kernel module from the ELF object image @ elfobjimage.
			 */
			elfobjkmod = objfmt_elf_create_kernel_module_from_memory_image(elfobjimage, elfobjsz, __sys_kmem);

			if ( _isError(elfobjkmod) ) {
				status = _MkError(elfobjkmod);
				break;
			}

			kmodhdr = elfobjkmod->oekm_module_header;

			/* Create an ELF kernel module from the ELF object @elfobjkmod.
			 */
			kmod_elf = __kmod_elf_kernel_module_allocate(__sys_kmem, (char *) kmodhdr->module_name, elfobjkmod, __sys_kernel_addrspace, NULL);

			if ( _isError(kmod_elf) ) {
				status = _MkError(kmod_elf);
				break;
			}

			assert ( __kmod_to_kernel_module(kmod_elf) != NULL );
			assert ( kmodhdr != NULL );

			/* Bind the callable procedures from the module's header block.
			 */

			__kmod_kernel_module_t *const kmod =  __kmod_to_kernel_module(kmod_elf);

			kmod->kmod_init  = (kmod_init_method_t) kmodhdr->kmod_init;
			kmod->kmod_entry = (kmod_entry_method_t) kmodhdr->kmod_entry;
			kmod->kmod_exit  = (kmod_exit_method_t) kmodhdr->kmod_exit;

			debug_printf_trace("Kernel module ‘%s’ initialization point is %pf (%p).", __kmod_module_name(kmod), kmod->kmod_init, kmod->kmod_init);
			debug_printf_trace("Kernel module ‘%s’ entry point is %pf (%p).", __kmod_module_name(kmod), kmod->kmod_entry, kmod->kmod_entry);
			debug_printf_trace("Kernel module ‘%s’ exit point is %pf (%p).", __kmod_module_name(kmod), kmod->kmod_exit, kmod->kmod_exit);

			/* Set up the kernel module before execution within the kernel address space.
			 */
			status = objfmt_elf_remap_object(__objfmt_to_elf(elfobjkmod), __sys_kernel_addrspace);

			if ( status != SUCCESS ) {
#if !defined DEBUG
				status = __kmod_Status_ERROR_Mapping_Failed;
#endif /* !DEBUG */
				break;
			}

			status = __kmoddir_insert_module(kmod, &__sys_kernel_modules_directory);

			if ( status != SUCCESS )
				break;

			status = SUCCESS;

//			status = __kmod_to_kernel_module(kmod_elf)->kmod_init(NULL);

		} while (0);

		if ( status != SUCCESS ) {
			debug_printf_trace("(!) ERROR: Failed to load the kernel module at %p: %s", elfobjimage,_error_description(status));
			boot_printf_error(__CONSOLE_ANSI_SEQ_ERROR "(!) ERROR: Failed to load the kernel module: %s !" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
									_error_description(status));
			nr_failed_modules++;
			continue;
		}

		assert ( elfobjkmod != NULL );
		assert ( kmodhdr != NULL );
		assert ( kmod_elf != NULL );

		boot_printf_verbose("OK (version " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u.%u.%u" __CONSOLE_ANSI_SEQ_RESET ") " __CONSOLE_ENDL,
								  __kmod_MODULE_VERSION_MAJOR(kmodhdr->module_version), __kmod_MODULE_VERSION_MINOR(kmodhdr->module_version),
								  __kmod_MODULE_VERSION_PATCH(kmodhdr->module_version));

		debug_printf_trace("The kernel module ‘%s’ at %p has been loaded successfully at %p.",
								 kmoddir[module_i].kmod_name, elfobjimage, __objfmt_to_elf(elfobjkmod)->elf_image);
		debugv_printf_trace("Kernel module [kmod_name=‘%s’] information: kmod_version=0x%lx, kmod_init=%p, kmod_exit=%p",
								  kmodhdr->module_name, kmodhdr->module_version, kmodhdr->kmod_init, kmodhdr->kmod_exit);

		ON_DEBUG (__dbg_ksymbols_table_print_table(__kmod_to_kernel_module(kmod_elf)->kmod_symbols_table,
																 __kmod_module_name(__kmod_to_kernel_module(kmod_elf))));

		nr_loaded_modules++;

	} /* for */

	mm_unmap_memory_segment(__sys_kernel_modules_objects_segment, __sys_kernel_addrspace);
	__mm_segment_del_permissions_mask(__sys_kernel_modules_objects_segment, mm_segment_access_Writable);
	mm_map_memory_segment(__sys_kernel_modules_objects_segment, __sys_kernel_addrspace);

	if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE ) {
		if ( nr_loaded_modules > 0 ) {
			if ( nr_failed_modules == 0 )
				boot_printf_normal(BOOT_PRF_PREFIX(sys) "KMOD_init: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "The kernel builtin modules have been loaded successfully. " __CONSOLE_ANSI_SEQ_RESET);
			else
				boot_printf_normal(BOOT_PRF_PREFIX(sys) "KMOD_init: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "Some kernel modules have been loaded successfully others failed. " __CONSOLE_ANSI_SEQ_RESET);
			boot_printf_normal("(# loaded: " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u"  __CONSOLE_ANSI_SEQ_RESET " | # failed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "%u"
									 __CONSOLE_ANSI_SEQ_RESET ") " __CONSOLE_ENDL, nr_loaded_modules, nr_failed_modules);
			if ( nr_failed_modules > 0 )
				boot_printf_normal(BOOT_PRF_PREFIX_CONT(sys) "                      " "(See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		} else {
			if ( nr_failed_modules == kmoddir_nr_modules )
				boot_puts_normal(BOOT_PRF_PREFIX(sys) "KMOD_init: " __CONSOLE_ANSI_SEQ_ERROR "FAILED:" __CONSOLE_ANSI_SEQ_RESET " Error occured during kernel modules loading." __CONSOLE_ENDL
									  BOOT_PRF_PREFIX_CONT(sys) "           " "No kernel module has been loaded. (See the console messages above for details)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
			else
				boot_puts_normal(BOOT_PRF_PREFIX(sys) "KMOD_init: Completed: " __CONSOLE_ANSI_SEQ_C_BRWHITE "No kernel module was found. " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		}
	} else {
		if ( nr_loaded_modules > 0 )
			boot_puts_normal("OK. " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
		else
			boot_puts_normal("OK (no kernel module has been found). " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	}

#ifdef DEBUG
	{
		__kmod_kernel_module_t *const kmod = __kmoddir_lookup_module_by_name ("template", &__sys_kernel_modules_directory);
		assert ( kmod == NULL || strncmp(object_name(kmod), "template", sizeof("template")) == 0 );
	}
#endif /* DEBUG */

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
