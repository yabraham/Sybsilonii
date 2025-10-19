
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/symbols/ksymbols_directory.c                                             **
 **  Description: Kernel symbols directory querying and manipulating.                             **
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
#include <kernel/kernel_symbols_table.h>
#include <symbols/ksymbol.h>
#include <symbols/ksymbols_table.h>
#include <symbols/ksymbols_directory.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_memory_allocator.h>
#include <memory-management/translation.h>
#include <library/algorithms/binary_search.h>
#include <error-handling/error.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int _compare_symbol_by_address (const void* key_address, const void* symbol, void* ksymsdir);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_symbols_directory_init
 * Description   : Initialize the kernel symbols directory @ksymsdir.
 *******************************************************************************************************/

extern status_t
kernel_symbols_directory_init (symbols_directory_t* ksymsdir, const char* name,
										 symbols_table_t* symstab, ksyms_symbol_address_directory_entry_t* symaddrs)
{
	debug_printf_function_trace("ksymsdir=%p,name=%p,symstab=%p,symaddrs=%p", ksymsdir, name, symstab, symaddrs);

	function_precondition ( ksymsdir != NULL );
	function_precondition ( name != NULL );
	function_precondition ( symstab != NULL );
	function_precondition ( symaddrs != NULL );

	memset(ksymsdir, 0, sizeof(*ksymsdir));

	ksymsdir->sd_name				= name;
	ksymsdir->sd_symbols_table	= symstab;
	ksymsdir->sd_addresses		= symaddrs;

	return SUCCESS;
}

extern ksyms_symbol_address_directory_entry_t *
ksymsdir_lookup_entry_by_name (const char* sym_name, const symbols_directory_t* ksymsdir)
{
	debug_printf_function_trace("sym_name=%p,ksymsdir=%p", sym_name, ksymsdir);

	function_precondition ( sym_name != NULL );
	function_precondition ( ksymsdir != NULL );

	return NULL;
}

extern ksyms_symbol_address_directory_entry_t *
ksymsdir_lookup_entry_by_address (virt_addr_t sym_address, const symbols_directory_t* ksymsdir)
{
	debug_printf_function_trace("sym_address=%p,ksymsdir=%p", sym_address, ksymsdir);

	function_precondition ( ksymsdir != NULL );
	function_precondition ( ksymsdir->sd_symbols_table != NULL );
	function_precondition ( ksymsdir->sd_symbols_table->st_symbols_table != NULL );
	function_precondition ( ksymsdir->sd_addresses != NULL );

	/* Binary search the directory for the requested symbol address @sym_address */
	ksyms_symbol_address_directory_entry_t *const symdirent =
		binary_search ((void *) sym_address, ksymsdir->sd_addresses, ksymsdir->sd_symbols_table->st_nr_symbols,
							sizeof(ksymsdir->sd_addresses[0]), _compare_symbol_by_address, (void *) ksymsdir);

	assert ( (symdirent != NULL && ksymsdir->sd_symbols_table->st_symbols_table[symdirent->stde_symtab_index].sym_address <= sym_address
				&& (ksymsdir->sd_symbols_table->st_symbols_table[symdirent->stde_symtab_index].sym_address
						+ ksymsdir->sd_symbols_table->st_symbols_table[symdirent->stde_symtab_index].sym_size) > sym_address)
				|| symdirent == NULL );

	return symdirent;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int
_compare_symbol_by_address (const void* _key_address, const void* _symdirent, void* _ksymsdir)
{
	debug_printf_function_trace("key_address=%p,symdirent=%p,ksymsdir=%p", _key_address, _symdirent, _ksymsdir);

	function_precondition ( _symdirent != NULL );
	function_precondition ( _ksymsdir != NULL );

	const virt_addr_t key_address												= (virt_addr_t) _key_address;
	const ksyms_symbol_address_directory_entry_t *const symdirent	= _symdirent;

	const virt_addr_t symdirent_address	= symdirent->stde_sym_address;
	const size_t		symdirent_size		= symdirent->stde_sym_size > 0 ? symdirent->stde_sym_size : 1;

	/* Each symbol has a starting address (base) and an ending address (base + symbol's size)
	 * The list to search is an array of form [base0..end0], [base1..end1], ..., [baseN..endN],
	 * so a match is a key (key_address) that is within a [baseX..endX]. */
	return ( symdirent_address > key_address ) ? -1 : ( (symdirent_address + symdirent_size - 1) < key_address ) ? 1 : 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
