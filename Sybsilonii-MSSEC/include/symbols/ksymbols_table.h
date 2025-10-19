
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ksymbols_table.h                                                                **
 **  Description: Kernel symbols table querying and manipulating.                                 **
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

#if !defined ( __SYBSILONII_SYMBOLS_KERNEL_SYMBOLS_TABLE_H__ )
#define __SYBSILONII_SYMBOLS_KERNEL_SYMBOLS_TABLE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <library/formats/elf.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <symbols/ksymstab_header.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct symbol symbol_t;
typedef struct symbols_directory symbols_directory_t;

typedef struct symbols_table {
	const char				*	st_name;						/* The table name */
	symbol_t					*	st_symbols_table;			/* The symbols table */
	symbols_directory_t	*	st_symbols_directory;	/* Point back to the symbols directory */
	const char				*	st_strings_table;			/* The associated strings table */
	unsigned int				st_nr_symbols;				/* Number of symbols in the symbols table @st_symbols_table */
} symbols_table_t;

typedef struct __symbols_table_entry {
	union {
		symbols_table_t						*	symtabe_symtable;
		const symbols_table_t				*	symtabe_symtable_const;
	};
	list_entry_t(__symbols_table_entry)		symtabe_symtabentry;
} __symbols_table_entry_t;

typedef struct __symbols_table_list {
	list_head_t(__symbols_table_entry)	symtabl_symtabs_list;
	unsigned int								symtabl_nr_symtabs;
} __symbols_table_list_t;

static inline void __symbols_table_list_init (__symbols_table_list_t* symtablist);
static inline bool __symbols_table_list_is_empty (const __symbols_table_list_t* symtablist);
static inline void __symbols_table_add_to_list (__symbols_table_list_t* symtablist, __symbols_table_entry_t* symtab_entry);
static inline void __symbols_table_remove_from_list (__symbols_table_list_t* symtablist, __symbols_table_entry_t* symtab_entry);

#define for_each_symbols_table(_symtablist, _symtabentry)											\
	list_foreach(_symtabentry, &(_symtablist)->symtabl_symtabs_list, symtabe_symtabentry)

#define for_each_symbols_table_safe(_symtablist, _symtabentry, _symtab_next)											\
	list_foreach_safe(_symtabentry, &(_symtablist)->symtabl_symtabs_list, symtabe_symtabentry, _symtab_next)

typedef int (*ksymstab_symbol_action_fn_t) (symbol_t* sym, const symbols_table_t* symstab, void * parameter);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_symbols_table_init
 * Description   : Initialize the kernel symbols table @ksymstbl.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ksymstbl - The kernel symbols table descriptor to initialize.
 *               : @name     - The name to assign to the symbols table @ksymtbl.
 *               : @symstab  - The associated symbols table.
 *               : @strtab   - The associated strings table where names for @symtab can be found.
 *               : @nr_syms  - The number of symbols in the table pointed to by @symstab.
 * Return        : Pointer to the symbol named @sym_name if found, otherwise NULL.
 *******************************************************************************************************/

extern status_t kernel_symbols_table_init (symbols_table_t* ksymtbl, const char* name,
														 symbol_t* symstab, const char* strtab, unsigned int nr_syms);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymstab_lookup_symbol_by_name
 * Description   : Return a reference to the symbol name @name in the symbols table @ksymtbl.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @sym_name - The symbol name to search for.
 *               : @ksymtbl  - The symbols table to look for the symbol name @name.
 * Return        : Pointer to the symbol named @sym_name if found, otherwise NULL.
 *******************************************************************************************************/

extern symbol_t* ksymstab_lookup_symbol_by_name (const char* sym_name, const symbols_table_t* ksymstbl);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : ksymstab_lookup_symbol_by_address
 * Description   : Return a reference to the symbol in the symbols table @ksymtbl given its @sym_addessr address.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @sym_address - The address associated with the symbol to search for.
 *               : @ksymstbl    - The symbols table to look for the symbol.
 * Return        : Pointer to the symbol at address @sym_address if found, otherwise NULL.
 ******************************************************************************************************************/

extern symbol_t* ksymstab_lookup_symbol_by_address (virt_addr_t sym_addr, const symbols_table_t* ksymstbl);

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : ksymstab_lookup_symbols_by_address
 * Description   : Return all references to the symbols in the symbols table @ksymtbl which are at @sym_addessr address.
 * ----------------------------------------------------------------------------------------------******------------------
 * Parameters    : @sym_address - The address associated with the symbol to search for.
 *               : @ksymstbl    - The symbols table to look for the symbol.
 * Return        : Pointer to the symbol at address @sym_address if found, otherwise NULL.
 ************************************************************************************************************************/

extern status_t ksymstab_lookup_symbols_by_address (virt_addr_t sym_addr, const symbols_table_t* ksymstbl, range_t* out_found_range);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymbols_add_symbols_table
 * Description   : Add a symbols table to the symbols table @ksymtbl.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @symtbl_base   - The symbol name to add.
 *               : @symtbl_length - The symbols table to look for the symbol name @name.
 * Return        : @out_ksymp - Pointer to the symbol if found, otherwise __status_ERROR_XXX.
 *******************************************************************************************************/

extern status_t ksymbol_add_symbols_table (virt_addr_t symtbl_baseaddr, size_t symtbl_size, symbols_table_t* ksymstbl);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymstab_call_fn_for_each_symbol
 * Description   : Call user-supplied callback function on each symbol in the symbols table @ksymstabl
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @ksymstbl - The symbols table to cal the callback @function on.
 *               : @function - The user-supplied function callback that will be called for each symbol
 *                             in the symbols table @ksymstbl with user-supplied parameter @parameter.
 *                 @parameters - Opaque user-supplied parameter that will be passed pristine to the
 *                               callback function.
 * Return        : None.
 *******************************************************************************************************/

extern void ksymstab_call_fn_for_each_symbol
	(const symbols_table_t* ksymstbl, ksymstab_symbol_action_fn_t function, void * parameter);

extern void __dbg_ksymbols_table_print_table (const symbols_table_t* ksymstab, const char* module_name);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                    _      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbol tables list manipulation functions (public) ░░░▒▒▓█  |                       //
 //  V                                                                      V     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__symbols_table_add_to_list (__symbols_table_list_t* list, __symbols_table_entry_t* symtable)
{
	function_precondition ( list != NULL );
	function_precondition ( symtable != NULL );
	list_append(&list->symtabl_symtabs_list, symtable, symtabe_symtabentry);
	list->symtabl_nr_symtabs++;
}

static inline void
__symbols_table_remove_from_list (__symbols_table_list_t* list, __symbols_table_entry_t* symtable)
{
	function_precondition ( list != NULL );
	function_precondition ( symtable != NULL );
	list->symtabl_nr_symtabs--;
	list_remove(&list->symtabl_symtabs_list, symtable, symtabe_symtabentry);
}

static inline void
__symbols_table_list_init (__symbols_table_list_t* symtabslist)
{
	function_precondition ( symtabslist != NULL );
	list_init(&symtabslist->symtabl_symtabs_list);
	symtabslist->symtabl_nr_symtabs = 0;
}

static inline bool
__symbols_table_list_is_empty (const __symbols_table_list_t* symtabslist)
{
	function_precondition ( symtabslist != NULL );
	return list_is_empty(&symtabslist->symtabl_symtabs_list);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYMBOLS_KERNEL_SYMBOLS_TABLE_H__ */
