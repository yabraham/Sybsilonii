
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ksymbols_directory.h                                                            **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYMBOLS_KERNEL_SYMBOLS_DIRECTORY_H__ )
#define __SYBSILONII_SYMBOLS_KERNEL_SYMBOLS_DIRECTORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <library/formats/elf.h>
#include <classes/machine.h>
#include <classes/memory.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <symbols/ksymbol.h>
#include <symbols/ksymstab_header.h>
#include <symbols/ksymstab_entry.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct symbols_table symbols_table_t;

typedef struct symbols_directory {
	const char										*	sd_name;
	symbols_table_t								*	sd_symbols_table;
	ksyms_symbol_address_directory_entry_t	*	sd_addresses;
} symbols_directory_t;

typedef int (*ksymsdir_symbol_action_fn_t) (symbol_t* sym, const symbols_directory_t* symsdir, void * parameter);

static inline const symbol_t *
ksyms_return_symbol_for_directory_entry (const symbols_directory_t* ksymsdir,
													  const ksyms_symbol_address_directory_entry_t* entry);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_symbols_directory_init
 * Description   : Initialize the kernel symbols directory @ksymsdir.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ksymsdir - The kernel symbols directory to initialize.
 *               : @name     - The name to assign to the symbols directory @ksymsdir.
 *               : @symstab  - The associated symbols table.
 *               : @addrs    - The associated symbol addresses table.
 * Return        : Pointer to the symbol named @sym_name if found, otherwise NULL.
 *******************************************************************************************************/

extern status_t kernel_symbols_directory_init (symbols_directory_t* ksymdir, const char* name,
															  symbols_table_t* symstab, ksyms_symbol_address_directory_entry_t* symaddrs);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymsdir_lookup_symbol_by_name
 * Description   : Return a reference to the symbol name @name in the symbols table @ksymtbl.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sym_name - The symbol name to search for.
 *               : @ksymsdir - The symbols directory to look for the symbol name @name.
 * Return        : Pointer to the symbol named @sym_name if found, otherwise NULL.
 *******************************************************************************************************/

extern symbol_t* ksymsdir_lookup_symbol_by_name (const char* sym_name, const symbols_directory_t* ksymsdir);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : ksymsdir_lookup_symbol_by_address
 * Description   : Return a reference to the symbol in the symbols table @ksymtbl given its @sym_addessr address.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @sym_address - The address associated with the symbol to search for.
 *               : @ksymsdir    - The symbols directory to look for the symbol.
 * Return        : Pointer to the symbol at address @sym_address if found, otherwise NULL.
 ******************************************************************************************************************/

extern symbol_t* ksymsdir_lookup_symbol_by_address (virt_addr_t sym_address, const symbols_directory_t* ksymsdir);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymbols_add_symbols_table
 * Description   : Add a symbols table to the symbols table @ksymtbl.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @symtbl_base    - The symbol name to add.
 *               : @symtbl_length  - The symbols table to look for the symbol name @name.
 * Return        : @out_ksymp - Pointer to the symbol if found, otherwise __status_ERROR_XXX.
 *******************************************************************************************************/

extern ksyms_symbol_address_directory_entry_t * ksymsdir_lookup_entry_by_address
	(virt_addr_t sym_address, const symbols_directory_t* ksymsdir);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymsdir_call_fn_for_each_symbol
 * Description   : Call user-supplied callback function on each symbol in the symbols table @ksymsdir
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ksymstbl - The symbols table to cal the callback @function on.
 *               : @function - The user-supplied function callback that will be called for each symbol
 *                             in the symbols table @ksymstbl with user-supplied parameter @parameter.
 *                 @parameters - Opaque user-supplied parameter that will be passed pristine to the
 *                               callback function.
 * Return        : None.
 *******************************************************************************************************/

extern void ksymsdir_call_fn_for_each_symbol
	(const symbols_directory_t* ksymsdir, ksymsdir_symbol_action_fn_t function, void * parameter);

static inline const symbol_t *
ksyms_return_symbol_for_directory_entry (const symbols_directory_t* ksymsdir,
													  const ksyms_symbol_address_directory_entry_t* entry)
{
	function_precondition ( ksymsdir != NULL );
	function_precondition ( ksymsdir->sd_symbols_table != NULL );
	function_precondition ( ksymsdir->sd_symbols_table->st_symbols_table != NULL );
	function_precondition ( entry != NULL );

	const symbols_table_t *const symstab = ksymsdir->sd_symbols_table;

	if ( entry->stde_symtab_index >= symstab->st_nr_symbols )
		return NULL;

	return &symstab->st_symbols_table[entry->stde_symtab_index];
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYMBOLS_KERNEL_SYMBOLS_DIRECTORY_H__ */
