
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device-drivers/ksymbols.c                                                       **
 **  Description: Definition of device drivers symbols table and symbols directory.               **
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
#include <system/configuration.h>
#include <library/formats/elf.h>
#include <ksymbols.h>
#include <driver/symbols_table.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_memory_allocator.h>
#include <memory-management/translation.h>
#include <error-handling/error.h>
#ifdef DIAGNOSTICS
#include <printf.h>
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static const symbols_table_t* driver_exported_symtabs [] = {
	&__sys_kernel_core_symbols_table,
	&__sys_kernel_library_symbols_table,
	&__sys_kernel_hal_symbols_table,
};

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

__symbols_table_list_t __sys_kernel_exported_driver_symbols_tables;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_driverspace_symbols_table
 * Description   : Set up the drivers namespace's symbols table.
 *******************************************************************************************************/

extern status_t
initialize_driverspace_symbols_table (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	__symbols_table_list_init(&__sys_kernel_exported_driver_symbols_tables);

	unsigned int symtab_i = 0;

	while ( symtab_i < array_capacity(driver_exported_symtabs) ) {

		__symbols_table_entry_t* symtab_entry = kmemallocate(sizeof(*symtab_entry));

		if ( unlikely ( symtab_entry == NULL ) )
			break;

		symtab_entry->symtabe_symtable_const = driver_exported_symtabs[symtab_i++];
		__symbols_table_add_to_list(&__sys_kernel_exported_driver_symbols_tables, symtab_entry);
	}

	/* Rollback in case of an error.
	 */
	if ( unlikely ( symtab_i < array_capacity(driver_exported_symtabs) ) ) {

		__symbols_table_entry_t* symtab_entry, *symtab_next;

		for_each_symbols_table_safe (&__sys_kernel_exported_driver_symbols_tables, symtab_entry, symtab_next) {
			__symbols_table_remove_from_list(&__sys_kernel_exported_driver_symbols_tables, symtab_entry);
			kmemfree(symtab_entry), symtab_entry = NULL;
		}

		return __sys_Status_ERROR_Out_Of_Memory;
	}

#ifdef DEBUG
	{
		const __symbols_table_entry_t* symtab_entry;
		for_each_symbols_table (&__sys_kernel_exported_driver_symbols_tables, symtab_entry)
			__dbg_ksymbols_table_print_table(symtab_entry->symtabe_symtable, "Driverland symbols");
	}
#endif /* DEBUG */

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_driverspace_symbols_directory
 * Description   : Set up the drivers namespace's symbols directory.
 *******************************************************************************************************/

extern status_t
initialize_driverspace_symbols_directory (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);
	function_precondition ( sysconfig != NULL );
//	debug_printf_trace("__drivers_symbols_directory__=%p", &__drivers_symbols_directory__);
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
