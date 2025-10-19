
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system/system_descriptor.c                                                      **
 **  Description: This is the system descriptor definition which is a table with several system   **
 **               kernel information and details, along with user's executable callbacks that is  **
 **               mapped into the address space of every thread in userland.                      **
 **               The system descriptor holds information and parameters that a user thread can   **
 **               query without the need to trap into the kernel via the system call mechanism.   **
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
#include <page.h>
#include <memory-management/mm_physical_page_allocator.h>
#include <system/physmemzones.h>
#include <system/system_configuration.h>
#include <system/system_description.h>
#include <system/version.h>
#include <error-handling/error.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

system_description_t* __sys_global_system_description;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
__sys_init_global_system_description (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	size_t sysdescsize = divide_round_up(sizeof(*__sys_global_system_description), PAGE_SIZE);

	__sys_global_system_description = bootmemory_allocate(&__sys_mm_bootmemory_allocator,
																			sysdescsize, /* alignment */ PAGE_SIZE, /*map*/ true);

	if ( unlikely ( __sys_global_system_description == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %'zu bytes of memory for the kernel global system description table.", sysdescsize);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	assert ( is_aligned_to(__sys_global_system_description, PAGE_SIZE) );

	/* OS version and build information
	 * ----------------------------------------------------------------------------------------------- */

	* (uint32_t *) &__sys_global_system_description->si_magic = 0x79536962; /* “Sybi” */
	* (unsigned long *) &__sys_global_system_description->si_OS_version = 0x0101;

	/* The start of the variable-length data containing NULL-terminated C strings and other information. */
	char *const sp = (char *) __sys_global_system_description->si_data;
	char* p = sp;

	const struct {
		const unsigned short* offset_ptr;
		const char* string;
	}
	records[] =
	{
		{ & __sys_global_system_description->si_OS_description,		 (const char *) __Sybsilonii_string,				},
		{ & __sys_global_system_description->si_OS_release_date, 	 (const char *) __Sybsilonii_release_date, 		},
		{ & __sys_global_system_description->si_OS_toolchain_string, (const char *) __Sybsilonii_build_toolchain,	},
		{ & __sys_global_system_description->si_OS_build_hostname, 	 (const char *) __Sybsilonii_build_hostname,		},
		{ & __sys_global_system_description->si_OS_build_user, 		 (const char *) __Sybsilonii_build_user,			},
	};

	for ( unsigned int idx = 0; idx < array_capacity(records); ++idx ) {
		unsigned int len = strnlen(records[idx].string, PAGE_SIZE - (p - sp)) + 1;
		p = memcpy(p, records[idx].string, len);
		* (unsigned short *) records[idx].offset_ptr = p - sp;
		p += len;
		*p = '\0';	/* force NULL termination */
	}

	/* Machine specific information (such as page size and cacheline)
	 * ----------------------------------------------------------------------------------------------- */

	* (unsigned long *) &__sys_global_system_description->si_machine_pagesize	= CONFIG_MACHINE_PAGE_SIZE;
	* (unsigned long *) &__sys_global_system_description->si_machine_cacheline	= CONFIG_MACHINE_CACHE_LINE_SIZE;

	/* Align the start of the rest of the variable-length information block (@p)
	 * to word length boundary. */
//	p = (char *) ((ulong)(p + sizeof(long)) & ~(sizeof(long) - 1));

	unsigned long version = cpu_to_fdt(__sys_global_system_description->si_OS_version);

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	/* Global system information (/system)
	 * ------------------------------------------------------------------------------------- */

	do {

		int fdt_sys_node = fdt_path_offset(__sys_system_devices_tree.device_tree, "/system");

		if ( fdt_sys_node < 0 )
			_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree,
																  FDT_ROOT_NODE, "system", &fdt_sys_node),
										  break, status, error_stage );

		assert ( fdt_sys_node >= 0 );

		/* OS description */
		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree,
																  fdt_sys_node, "description", __sys_os_description()),
										  break, status, error_stage );

		/* OS release date string */
		_fnerr_QUIT_ON_ERROR ( __fdt_setprop(__sys_system_devices_tree.device_tree,
														 fdt_sys_node, "version", &version, sizeof(version)),
										  break, status, error_stage );

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree,
																  fdt_sys_node, "release-date", __sys_os_release_date()),
										  break, status, error_stage );

		/* The toolchain vendor and version used to build the OS */
		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree,
																  fdt_sys_node, "build-toolchain", __sys_os_toolchain_string()),
										  break, status, error_stage );

		/* The host name that built the OS */
		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree,
																fdt_sys_node, "build-hostname", __sys_os_build_hostname()),
										  break, status, error_stage );

		/* The user name that built the OS */
		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree,
																  fdt_sys_node, "build-user", __sys_os_build_user()),
										  break, status, error_stage );

		status = SUCCESS;

	} while (0);

	function_postcondition ( __sys_global_system_description != NULL );
	function_postcondition ( is_aligned_to(__sys_global_system_description, PAGE_SIZE) );

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not populate the system devices tree with the system description table -- error code %d.",
								 _error_description(status));
		return status;
	}

	function_postcondition ( __sys_global_system_description != NULL );
	function_postcondition ( is_aligned_to(__sys_global_system_description, PAGE_SIZE) );

	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/system") >= 0 );
	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/non-existent") < 0 );

	debugv_printf_trace("description: ‘%s’.", fdt_getprop(__sys_system_devices_tree.device_tree,
																			fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "description", NULL));
	debugv_printf_trace("version: 0x%lx.", * (uint32_t *) fdt_getprop(__sys_system_devices_tree.device_tree,
																		fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "version", NULL));
	debugv_printf_trace("release-date: ‘%s’.", fdt_getprop(__sys_system_devices_tree.device_tree,
																			 fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "release-date", NULL));
	debugv_printf_trace("build-toolchain: ‘%s’.", fdt_getprop(__sys_system_devices_tree.device_tree,
																				 fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "build-toolchain", NULL));
	debugv_printf_trace("build-hostname: ‘%s’.", fdt_getprop(__sys_system_devices_tree.device_tree,
																				fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "build-hostname", NULL));
	debugv_printf_trace("build-user: ‘%s’.", fdt_getprop(__sys_system_devices_tree.device_tree,
																		  fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "build-user", NULL));

	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "description", NULL) != NULL );
	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "version", NULL) != NULL );
	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "release-date", NULL) != NULL );
	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "build-toolchain", NULL) != NULL );
	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "build-hostname", NULL) != NULL );
	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"), "build-user", NULL) != NULL );

	function_postcondition ( strncmp(fdt_getprop(__sys_system_devices_tree.device_tree,
																fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"),
																"description", NULL),
												__sys_os_description(), strlen(__sys_os_description())) == 0 );
	function_postcondition ( memcmp(fdt_getprop(__sys_system_devices_tree.device_tree,
															  fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"),
															  "version", NULL),
												&version, sizeof(version)) == 0 );
	function_postcondition ( strncmp(fdt_getprop(__sys_system_devices_tree.device_tree,
													 			fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"),
																"release-date", NULL),
												__sys_os_release_date(), strlen(__sys_os_release_date())) == 0 );
	function_postcondition ( strncmp(fdt_getprop(__sys_system_devices_tree.device_tree,
													 			fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"),
																"build-toolchain", NULL),
												__sys_os_toolchain_string(), strlen(__sys_os_toolchain_string())) == 0 );
	function_postcondition ( strncmp(fdt_getprop(__sys_system_devices_tree.device_tree,
													 			fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"),
																"build-hostname", NULL),
												__sys_os_build_hostname(), strlen(__sys_os_build_hostname())) == 0 );
	function_postcondition ( strncmp(fdt_getprop(__sys_system_devices_tree.device_tree,
													 			fdt_path_offset(__sys_system_devices_tree.device_tree, "/system"),
																"build-user", NULL),
												__sys_os_build_user(), strlen(__sys_os_build_user())) == 0 );

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
