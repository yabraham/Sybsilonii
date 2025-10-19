
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/symbols/ksymbols_table.c                                                 **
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
#include <library/algorithms/binary_search.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_memory_allocator.h>
#include <memory-management/address_space.h>
#include <memory-management/translation.h>
#include <error-handling/error.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int _compare_symbol_by_name (const void* key_name, const void* symbol, void*);
static int _compare_symbol_by_address (const void* key_address, const void* symbol, void* param);
static inline int _strcmp (const char* str1, const char* str2);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_symbols_table_init
 * Description   : Initialize the kernel symbols table @ksymstab.
 *******************************************************************************************************/

extern status_t
kernel_symbols_table_init (symbols_table_t* ksymstab, const char* name,
									symbol_t* symstab, const char* strstab, unsigned int nr_syms)
{
	debug_printf_function_trace("ksymstab=%p,name=%p,symstab=%p,strstab=%p,nr_syms=%u",
		ksymstab, name, symstab, strstab, nr_syms);

	function_precondition ( ksymstab != NULL );
	function_precondition ( name != NULL );
	function_precondition ( symstab != NULL );
	function_precondition ( strstab != NULL );
	function_precondition ( nr_syms > 0 );

	memset(ksymstab, 0, sizeof(*ksymstab));

	ksymstab->st_name				= name;
	ksymstab->st_symbols_table	= symstab;
	ksymstab->st_strings_table	= strstab;
	ksymstab->st_nr_symbols		= nr_syms;

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymbols_lookup_symbol_by_name
 * Description   : Return a reference to the symbol name @name in the symbols table @ksymtbl.
 *******************************************************************************************************/

extern symbol_t*
ksymstab_lookup_symbol_by_name (const char* sym_name, const symbols_table_t* ksymstbl)
{
	debug_printf_function_trace("sym_name=%p,ksymstbl=%p", sym_name, ksymstbl);

	function_precondition ( sym_name != NULL );
	function_precondition ( ksymstbl != NULL );
	function_precondition ( ksymstbl->st_symbols_table != NULL );
	function_precondition ( ksymstbl->st_strings_table != NULL );
	function_precondition ( ksymstbl->st_nr_symbols > 0 );

	return binary_search (sym_name, ksymstbl->st_symbols_table, ksymstbl->st_nr_symbols, sizeof(symbol_t),
								 _compare_symbol_by_name, NULL);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : ksymstab_lookup_symbol_by_address
 * Description   : Return a reference to the symbol in the symbols table @ksymtbl given its @sym_addessr address.
 *****************************************************************************************************************/

extern symbol_t*
ksymstab_lookup_symbol_by_address (virt_addr_t sym_address, const symbols_table_t* ksymstbl)
{
	debug_printf_function_trace("sym_address=%p,ksymstbl=%p", sym_address, ksymstbl);

	function_precondition ( ksymstbl != NULL );
	function_precondition ( ksymstbl->st_symbols_directory != NULL );
	function_precondition ( ksymstbl->st_symbols_directory->sd_addresses != NULL );
	function_precondition ( ksymstbl->st_symbols_directory->sd_symbols_table != NULL );
	function_precondition ( ksymstbl->st_symbols_directory->sd_symbols_table == ksymstbl );

	if ( unlikely ( (void *) sym_address == NULL ) )
		return NULL;

	const symbols_directory_t *const ksymsdir = ksymstbl->st_symbols_directory;

	const ksyms_symbol_address_directory_entry_t *const symdirent =
		binary_search ((void *) sym_address, ksymsdir->sd_addresses, ksymsdir->sd_symbols_table->st_nr_symbols,
							sizeof(ksymsdir->sd_addresses[0]), _compare_symbol_by_address, (void *) ksymstbl);

	assert ( (symdirent != NULL && ksymstbl->st_symbols_table[symdirent->stde_symtab_index].sym_address <= sym_address
				&& (ksymstbl->st_symbols_table[symdirent->stde_symtab_index].sym_address
						+ ksymstbl->st_symbols_table[symdirent->stde_symtab_index].sym_size) >= sym_address)
				|| symdirent == NULL );

	return ( symdirent != NULL ) ? &ksymstbl->st_symbols_table[symdirent->stde_symtab_index] : NULL;
}

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : ksymstab_lookup_symbols_by_address
 * Description   : Return all references to the symbols in the symbols table @ksymtbl which are at @sym_addessr address.
 * ----------------------------------------------------------------------------------------------******------------------
 * Parameters    : @sym_address - The address associated with the symbol to search for.
 *               : @ksymstbl    - The symbols table to look for the symbol.
 * Return        : Pointer to the symbol at address @sym_address if found, otherwise NULL.
 ************************************************************************************************************************/

extern status_t
ksymstab_lookup_symbols_by_address (virt_addr_t sym_address, const symbols_table_t* ksymstbl, range_t* out_found_range)
{
	debug_printf_function_trace("sym_address=%p,ksymstbl=%p,out_found_range=%p", sym_address, ksymstbl, out_found_range);

	function_precondition ( ksymstbl != NULL );
	function_precondition ( ksymstbl->st_symbols_directory != NULL );
	function_precondition ( ksymstbl->st_symbols_directory->sd_addresses != NULL );
	function_precondition ( ksymstbl->st_symbols_directory->sd_symbols_table != NULL );
	function_precondition ( ksymstbl->st_symbols_directory->sd_symbols_table == ksymstbl );
	function_precondition ( out_found_range != NULL );

	if ( unlikely ( (void *) sym_address == NULL ) )
		return NULL;

	const symbols_directory_t *const ksymsdir = ksymstbl->st_symbols_directory;

	{
		const ksyms_symbol_address_directory_entry_t *const symdirent =
			binary_search_range ((void *) sym_address, ksymsdir->sd_addresses, ksymsdir->sd_symbols_table->st_nr_symbols, sizeof(ksymsdir->sd_addresses[0]),
										out_found_range, _compare_symbol_by_address, (void *) ksymstbl);

		if ( symdirent == NULL )
			return __sys_Status_ERROR_Entry_Not_Found;
	}

#ifdef DIAGNOSTICS
	const ksyms_symbol_address_directory_entry_t * _symdirent = out_found_range->base_p;

	while ( _symdirent != out_found_range->end_p ) {
		assert ( (_symdirent != NULL && ksymstbl->st_symbols_table[_symdirent->stde_symtab_index].sym_address <= sym_address
					&& (ksymstbl->st_symbols_table[_symdirent->stde_symtab_index].sym_address
							+ ksymstbl->st_symbols_table[_symdirent->stde_symtab_index].sym_size) >= sym_address)
					|| _symdirent == NULL );
		_symdirent++;
	}
#endif

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymstab_call_fn_for_each_symbol
 * Description   : Call user-supplied callback function on each symbol in the symbols table @ksymstabl
 *******************************************************************************************************/

extern void
ksymstab_call_fn_for_each_symbol (const symbols_table_t* ksymstbl,
											 ksymstab_symbol_action_fn_t function, void * parameter)
{
	debug_printf_function_trace("ksymstbl=%p,function=%p,parameters=%p", ksymstbl, function, parameter);

	function_precondition ( ksymstbl != NULL );
	function_precondition ( ksymstbl->st_symbols_table != NULL );
	function_precondition ( ksymstbl->st_nr_symbols > 0 );

	for ( unsigned int symidx = 0; symidx < ksymstbl->st_nr_symbols; ++symidx ) {
		symbol_t *const symbol = &ksymstbl->st_symbols_table[symidx];
		if ( (*function) (symbol, ksymstbl, parameter) != 0 )
			break;
	}
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ksymbol_convert_elf_type_to_cstring
 * Description   : Convert the given ELF symbol @type to a textual character string.
 *******************************************************************************************************/

extern const char *
ksymbol_convert_elf_type_to_cstring (unsigned int type)
{
	switch ( type ) {
	case objfmt_elf_STT_NOTYPE:	return "NOTYPE";
	case objfmt_elf_STT_OBJECT:	return "OBJECT";
	case objfmt_elf_STT_FUNC:		return "FUNC";
	case objfmt_elf_STT_SECTION:	return "SECTION";
	case objfmt_elf_STT_FILE:		return "FILE";
	case objfmt_elf_STT_COMMON:	return "COMMON";
	} /* switch */
	return "Unknown";
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : ksymbol_convert_elf_bind_to_cstring
 * Description   : Convert the given ELF symbol attribute @bind (local/global/etc.) to a textual character string.
 *******************************************************************************************************************/

extern const char *
ksymbol_convert_elf_bind_to_cstring (unsigned int bind)
{
	switch ( bind ) {
	case objfmt_elf_STB_LOCAL:		return "LOCAL";
	case objfmt_elf_STB_GLOBAL:	return "GLOBAL";
	case objfmt_elf_STB_WEAK:		return "WEAK";
	default:
		if ( bind >= objfmt_elf_STB_LOOS && bind <= objfmt_elf_STB_HIOS )
			return "OS";
		else if ( bind >= objfmt_elf_STB_LOPROC && bind <= objfmt_elf_STB_HIPROC )
			return "PROC";
	} /* switch */
	return "Unknown";
}


/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : ksymbol_convert_elf_visibility_to_cstring
 * Description   : Convert the given ELF symbol visibility attribute @vis to a textual character string.
 *********************************************************************************************************/

extern const char *
ksymbol_convert_elf_visibility_to_cstring (unsigned int vis)
{
	switch ( vis ) {
	case objfmt_elf_STV_DEFAULT:		return "DEFAULT";
	case objfmt_elf_STV_INTERNAL:		return "INTERNAL";
	case objfmt_elf_STV_HIDDEN:		return "HIDDEN";
	case objfmt_elf_STV_PROTECTED:	return "PROTECTED";
	} /* switch */
	return "Unknown";
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : ksymbol_convert_elf_shndx_to_cstring
 * Description   : Convert the given ELF symbol section header index @shndx to a textual character string.
 ***********************************************************************************************************/

extern const char *
ksymbol_convert_elf_shndx_to_cstring (unsigned int shndx)
{
	switch ( shndx ) {
	case objfmt_elf_SHN_UNDEF:		return "UND";
	case objfmt_elf_SHN_ABS:		return "ABS";
	case objfmt_elf_SHN_COMMON:	return "COM";
	} /* switch */
	return NULL;
}

#ifdef DEBUG

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __dbg_ksymbols_table_print_table
 * Description   : Print out the symbols in @ksymstab to the console for debugging purposes.
 ***********************************************************************************************************/

extern void
__dbg_ksymbols_table_print_table (const symbols_table_t *const ksymstab, const char* module_name)
{
	function_precondition ( ksymstab != NULL );
	function_precondition ( module_name != NULL );

#if defined(FUNCTION_TRACE) && defined(debug_printf_trace)

#ifdef __ARCH_64BIT__
#	define PRF_ADDRW	"16"
#else
#	define PRF_ADDRW	"8"
#endif

	char buf[32];

	/* Print the symbols table */
	debug_printf_trace("%s%s%s",
		(( module_name != NULL && module_name[0] != '\0' ) ? module_name : ""), (( module_name != NULL && module_name[0] != '\0' ) ? ": " : ""),
		 "----------------------------------------------------------------------------------------------------");
	debug_printf_trace("%s%s%s symbols table (%s)",
		(( module_name != NULL && module_name[0] != '\0' ) ? module_name : ""), (( module_name != NULL && module_name[0] != '\0' ) ? ": " : ""),
		module_name, ksymstab->st_name);

	debug_printf_trace("%s%s contains %u entries:",
		(( module_name != NULL && module_name[0] != '\0' ) ? module_name : ""), (( module_name != NULL && module_name[0] != '\0' ) ? ": " : ""),
		ksymstab->st_nr_symbols);
	debug_printf_trace("%s%s%5s %-13s %8s %-6s %-6s %-7s %-5s",
		(( module_name != NULL && module_name[0] != '\0' ) ? module_name : ""), (( module_name != NULL && module_name[0] != '\0' ) ? ": " : ""),
		"Num", "Value", "Size", "Type", "Bind", "Vis", "Ndx", "Name");
	debug_printf_trace("%s%s%s",
		(( module_name != NULL && module_name[0] != '\0' ) ? module_name : ""), (( module_name != NULL && module_name[0] != '\0' ) ? ": " : ""),
		"----------------------------------------------------------------------------------------------------");

	for ( unsigned int symidx = 0; symidx < ksymstab->st_nr_symbols; ++symidx ) {
		const symbol_t *const symbol = &ksymstab->st_symbols_table[symidx];
		debug_printf_trace("%s%s%5u %" PRF_ADDRW "." PRF_ADDRW "lx %5u %-6s %-6s %-7s %-3.3s %*s",
								 (( module_name != NULL && module_name[0] != '\0' ) ? module_name : ""), (( module_name != NULL && module_name[0] != '\0' ) ? ": " : ""),
								 symidx, symbol->sym_address, symbol->sym_size,
								 ksymbol_convert_elf_type_to_cstring(symbol->sym_type), ksymbol_convert_elf_bind_to_cstring(symbol->sym_bind),
								 ksymbol_convert_elf_visibility_to_cstring(symbol->sym_visibility),
								 (symbol->sym_section == ~0u) ? "-" : (snprintf(buf, sizeof(buf), "%u", symbol->sym_section), buf),
								 ( symbol->sym_name != NULL ) ? strnlen(symbol->sym_name, 128) : 0, symbol->sym_name);
	}

	debug_printf_trace("%s", "----------------------------------------------------------------------------------------------------");

#undef PRF_ADDRW
#endif
}

#endif /* DEBUG */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int
_compare_symbol_by_name (const void* key_name, const void* _symbol, void*)
{
	debug_printf_function_trace("key_name=%p,symbol=%p", key_name, _symbol);

	function_precondition ( key_name != NULL );
	function_precondition ( _symbol != NULL );

	const symbol_t *const symbol = _symbol;

	return _strcmp(key_name, symbol->sym_name);
}

static int
_compare_symbol_by_address (const void* _key_address, const void* _symdirent, void* _ksymstbl)
{
	debug_printf_function_trace("key_address=%p,symdirent=%p,ksymstbl=%p", _key_address, _symdirent, _ksymstbl);

	function_precondition ( _symdirent != NULL );
	function_precondition ( _ksymstbl != NULL );

	const virt_addr_t key_address											  = (virt_addr_t) _key_address;
	const ksyms_symbol_address_directory_entry_t *const symdirent = _symdirent;

	const virt_addr_t symdirent_address	= symdirent->stde_sym_address;
	const size_t		symdirent_size		= symdirent->stde_sym_size > 0 ? symdirent->stde_sym_size : 1;

	/* Each symbol has a starting address (base) and an ending address (base + symbol's size)
	 * The list to search is an array of form [base0..end0], [base1..end1], ..., [baseN..endN],
	 * so a match is a key (key_address) that is within a [baseX..endX]. */
	return ( symdirent_address > key_address ) ? -1 : ( (symdirent_address + symdirent_size - 1) < key_address ) ? 1 : 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : _strcmp
 * Description   : Compare two strings. It returns an integer less than, equal to, or greater than zero
 *                 if s1 is found, respectively, to be less than, to match, or be greater than s2.
 * Notes         : The reason of not using the library's strcmp() is so the exact algorithm is used by
 *                 both the kernel symbols table generation (in tools/genksymstab) and by the kernel.
 *******************************************************************************************************/

static inline int
_strcmp (const char* s1, const char* s2)
{
	int c1, c2;

	while ( *s1 != '\0' && (c1 = *s1) - (c2 = *s2) == 0 ) {
		s1++;
		s2++;
	}

	return (c1 = *s1) - (c2 = *s2);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
