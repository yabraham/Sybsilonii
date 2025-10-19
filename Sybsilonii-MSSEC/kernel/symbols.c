
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/symbols.c                                                                **
 **  Description: Definition of kernel symbol type, symbols table and symbols directory.          **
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
#include <library/algorithms/qsort.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_symbols_table.h>
#include <driver/symbols_table.h>
#include <memory-management/address_space.h>
#include <memory-management/mm_page_descriptor.h>
#include <memory-management/mm_memory_allocator.h>
#include <memory-management/translation.h>
#include <system/system_configuration.h>
#include <error-handling/error.h>
#ifdef DIAGNOSTICS
#	include <printf.h>
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

symbols_table_t __sys_kernel_symbols_table = {
	.st_name						= ".ksymstab",
	.st_symbols_table			= (symbol_t *) ((char *) &__kernel_symbols_table__ + sizeof(ksyms_symbols_table_header_t)),
	.st_symbols_directory	= &__sys_kernel_symbols_directory,
	.st_strings_table			= (char *) &__kernel_strings_table__,
};

symbols_directory_t __sys_kernel_symbols_directory = {
	.sd_name				= ".ksymsdir",
	.sd_symbols_table	= &__sys_kernel_symbols_table,
	.sd_addresses		= (ksyms_symbol_address_directory_entry_t *) &__kernel_symbols_directory__,
};

symbols_table_t __sys_kernel_core_symbols_table = {
	.st_name				= ".kcoresymstab",
	.st_strings_table	= (char *) &__kernel_strings_table__,
};

symbols_table_t __sys_kernel_library_symbols_table = {
	.st_name				= ".klibsymstab",
	.st_strings_table	= (char *) &__kernel_strings_table__,
};

symbols_table_t __sys_kernel_hal_symbols_table = {
	.st_name				= ".khalsymstab",
	.st_strings_table	= (char *) &__kernel_strings_table__,
};

symbols_table_t __sys_drivers_symbols_table = {
	.st_name					 = ".kdrvsymstab",
	.st_symbols_directory = &__sys_drivers_symbols_directory,
};

symbols_directory_t __sys_drivers_symbols_directory = {
	.sd_name				= ".kdrvsymsdir",
	.sd_symbols_table	= &__sys_drivers_symbols_table,
};

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t create_sectionals_symbols_table (symbols_table_t* ksymstab, const char* section_names[], unsigned int nr_sections);
static void delete_sectional_symbols_table (symbols_table_t* ksymstab);
static int _qsort_symbols_compare (const void* e1, const void* e2, void* thunk);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_kernel_symbols_table
 * Description   : Set up the kernel's symbols table.
 *******************************************************************************************************/

extern status_t
initialize_kernel_symbols_table (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	debug_printf_trace("__kernel_symbols_table_start__=%p", &__kernel_symbols_table_start__);
	debug_printf_trace("__kernel_symbols_table_end__=%p", &__kernel_symbols_table_end__);
	debug_printf_trace("__kernel_symbols_table__=%p", &__kernel_symbols_table__);
	debug_printf_trace("__kernel_strings_table__=%p", &__kernel_strings_table__);

	const ksyms_symbols_table_header_t *const sym_header = (ksyms_symbols_table_header_t *) &__kernel_symbols_table__;
	const char *const strtab = __sys_kernel_symbols_table.st_strings_table;

	__compile_time_symbol_t *const symtab = (__compile_time_symbol_t *) __sys_kernel_symbols_table.st_symbols_table;

	__sys_kernel_symbols_table.st_nr_symbols = sym_header->sth_nr_symbols;

	debug_printf_trace("__sys_kernel_symbols_table=%p", &__sys_kernel_symbols_table);
	debug_printf_trace("__sys_kernel_symbols_table.st_name=‘%s’", __sys_kernel_symbols_table.st_name);
	debug_printf_trace("__sys_kernel_symbols_table.st_symbols_table=%p", __sys_kernel_symbols_table.st_symbols_table);
	debug_printf_trace("__sys_kernel_symbols_table.st_symbols_directory=%p", __sys_kernel_symbols_table.st_symbols_directory);
	debug_printf_trace("__sys_kernel_symbols_table.st_strings_table=%p", __sys_kernel_symbols_table.st_strings_table);
	debug_printf_trace("__sys_kernel_symbols_table.st_nr_symbols=%lu", __sys_kernel_symbols_table.st_nr_symbols);

	/* Remap the kernel symbols table read and write to update it.
	 */
	mm_unmap_memory_segment(__sys_kernel_symbols_table_segment, __sys_kernel_addrspace);
	__mm_segment_add_permissions_mask(__sys_kernel_symbols_table_segment, mm_segment_access_Writable);
	mm_map_memory_segment(__sys_kernel_symbols_table_segment, __sys_kernel_addrspace);

	for ( unsigned long symidx = 0; symidx < __sys_kernel_symbols_table.st_nr_symbols; ++symidx ) {

		const objfmt_elf_sym_t elfsym = symtab[symidx].elf;
		symbol_t *const kernel_symbol = &symtab[symidx].kernel;

		kernel_symbol->sym_name			= &strtab[elfsym.st_name];
		kernel_symbol->sym_size			= elfsym.st_size;
		kernel_symbol->sym_type			= objfmt_elf_ELF64_ST_TYPE(elfsym.st_info);
		kernel_symbol->sym_bind			= objfmt_elf_ELF64_ST_BIND(elfsym.st_info);
		kernel_symbol->sym_visibility = objfmt_elf_ELF64_ST_VISIBILITY(elfsym.st_other);
		kernel_symbol->sym_section		= elfsym.st_shndx;
	}

	/* Remap the kernel symbols table to make it read-only again.
	 */
	mm_unmap_memory_segment(__sys_kernel_symbols_table_segment, __sys_kernel_addrspace);
	__mm_segment_del_permissions_mask(__sys_kernel_symbols_table_segment, mm_segment_access_Writable);
	mm_map_memory_segment(__sys_kernel_symbols_table_segment, __sys_kernel_addrspace);

	ON_DEBUG (__dbg_ksymbols_table_print_table(&__sys_kernel_symbols_table, "Kernel symbols"));

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_kernel_symbols_directory
 * Description   : Set up the kernel's symbols directory.
 *******************************************************************************************************/

extern status_t
initialize_kernel_symbols_directory (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	debug_printf_trace("__kernel_symbols_directory__=%p", &__kernel_symbols_directory__);

#ifdef CONFIG_KERNEL_DEBUGGING_DWARF_LINE
#	define _LINE_TITLE_FMT	"%7s "
#	define _LINE_TITLE_VAL	"Lidx",
#	define _LINE_INFO_FMT	"%7x "
#	define _LINE_INFO_VAL	(sym_dirent->stde_dwarf_lineinfo_offset),
#else	/* !CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
#	define _LINE_TITLE_FMT
#	define _LINE_TITLE_VAL
#	define _LINE_INFO_FMT
#	define _LINE_INFO_VAL
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

#ifdef __ARCH_64BIT__
#	define PRF_ADDRW	"16"
#else
#	define PRF_ADDRW	"8"
#endif /* __ARCH_64BIT__ */

#if defined(FUNCTION_TRACE) && defined(DEBUG_VERBOSE)
	/* Print the symbols directory */
	debugv_printf_trace("Kernel symbols directory (%s)", ".ksymsdir");
	debugv_printf_trace(" contains %u entries:", __sys_kernel_symbols_table.st_nr_symbols);
	debugv_printf_trace("%6s %-13s %7s %3s " _LINE_TITLE_FMT "%4s", "Idx", "Address", "Sidx", "Ndx", _LINE_TITLE_VAL "Name");
	debugv_puts_trace("----------------------------------------------------------------------------------------------------");

	for ( unsigned int direntidx = 0; direntidx < __sys_kernel_symbols_table.st_nr_symbols; ++direntidx ) {

		const ksyms_symbol_address_directory_entry_t *const sym_dirent = &__sys_kernel_symbols_directory.sd_addresses[direntidx];
		const symbol_t *const symbol = &__sys_kernel_symbols_table.st_symbols_table[sym_dirent->stde_symtab_index];
		char buf[8];

		debugv_printf_trace("%6u %" PRF_ADDRW "." PRF_ADDRW "lx %4zu %-4s" _LINE_INFO_FMT "%s",
								  direntidx, sym_dirent->stde_sym_address, sym_dirent->stde_symtab_index,
								  (symbol->sym_section == ~0u) ? "#" : (snprintf(buf, sizeof(buf), "%u", symbol->sym_section), buf),
								  _LINE_INFO_VAL symbol->sym_name);
	}

	debugv_printf_trace("%s", "----------------------------------------------------------------------------------------------------" __CONSOLE_ENDL);
#endif /* FUNCTION_TRACE && DEBUG_VERBOSE */

#undef _LINE_TITLE_FMT
#undef _LINE_TITLE_VAL
#undef _LINE_INFO_FMT
#undef _LINE_INFO_VAL
#undef PRF_ADDRW

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : initialize_kernel_section_symbols_table
 * Description   : Some of the kernel sections (e.g. the .lib.text) get their own symbols table for
 *                 special purposes like driver interfacing. Those are created by this function.
 *******************************************************************************************************/

extern status_t
initialize_kernel_section_symbols_table (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		{	/* Kernel Core Symbols */
			const char* section_names[] = { __SECT_START_SYM_CORE, };
			BREAK_ON_FUNCTION_ERROR ( create_sectionals_symbols_table(&__sys_kernel_core_symbols_table,
																						 section_names, array_capacity(section_names)), status, );
		}

		{	/* Kernel Library and Utility Symbols */
			const char* section_names[] = { __SECT_START_SYM_LIB, };
			BREAK_ON_FUNCTION_ERROR ( create_sectionals_symbols_table(&__sys_kernel_library_symbols_table,
																						 section_names, array_capacity(section_names)), status, );
		}

		{	/* HAL Symbols */
			const char* section_names[] = { __SECT_START_SYM_HAL_TEXT, __SECT_START_SYM_HAL_DATA, };
			BREAK_ON_FUNCTION_ERROR ( create_sectionals_symbols_table(&__sys_kernel_hal_symbols_table,
																						 section_names, array_capacity(section_names)), status, );
		}

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {	/* rollback */
		delete_sectional_symbols_table(&__sys_kernel_library_symbols_table);
		delete_sectional_symbols_table(&__sys_kernel_core_symbols_table);
		return status;
	}

	ON_DEBUG (__dbg_ksymbols_table_print_table(&__sys_kernel_core_symbols_table, "Kernel core symbols"));
	ON_DEBUG (__dbg_ksymbols_table_print_table(&__sys_kernel_library_symbols_table, "Kernel library symbols"));
	ON_DEBUG (__dbg_ksymbols_table_print_table(&__sys_kernel_hal_symbols_table, "Kernel HAL framework symbols"));

	initialize_driverspace_symbols_table(sysconfig);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __format_symbol_for_printing
 * Description   : Return a formatted string describing the name and size of the instruction or variable at
 *                 @addr as well as the offset of that address into the function body or variable block.
 *                 The string is formatted as “<FUNC_or_DATA>+<OFF>/<SIZE>”.
 **************************************************************************************************************/

extern void
__format_symbol_for_printing (const unsigned long addr, const char** name, unsigned int* offset, unsigned int* size)
{
	function_precondition ( name != NULL );
	function_precondition ( offset != NULL );
	function_precondition ( size != NULL );

	*name = NULL;
	*offset = 0;
	*size = 0;

	const symbol_t *const symbol = ksymstab_lookup_symbol_by_address(addr, &__sys_kernel_symbols_table);

	if ( symbol == NULL )
		return;

	const char *const sym_name	  = symbol->sym_name;
	const unsigned long sym_addr = symbol->sym_address;
	const unsigned int sym_size  = symbol->sym_size;

	assert ( addr >= sym_addr );

	*name = sym_name;
	*size = sym_size;
	*offset = addr - sym_addr;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************************
 * Function Name : create_sectionals_symbols_table
 * Description   : Build symbols table contrained to a specific list of kernel sections such as the core and library text.
 **************************************************************************************************************************/

static status_t
create_sectionals_symbols_table (symbols_table_t *const ksymstab, const char* section_names[], unsigned int nr_sections)
{
	debug_printf_function_trace("ksymstab=%p,section_names=%p,nr_sections=%u", ksymstab, section_names, nr_sections);

	function_precondition ( ksymstab != NULL );
	function_precondition ( ksymstab->st_symbols_table == NULL );	/* avoid memory leak */
	function_precondition ( section_names != NULL );
	function_precondition ( nr_sections > 0 );

	unsigned long nr_syms = 0;

	for ( unsigned int sect_idx = 0; sect_idx < nr_sections; ++sect_idx ) {

		function_precondition ( section_names[sect_idx] != NULL );
		function_precondition ( section_names[sect_idx][0] != '\0' );

		const char *const classifying_symbol_name = section_names[sect_idx];
		const symbol_t *const classifying_symbol = ksymstab_lookup_symbol_by_name(classifying_symbol_name, &__sys_kernel_symbols_table);

		if ( classifying_symbol == NULL ) {
			debug_printf_trace("ERROR: Could not find the kernel section symbol - ‘%s’.", classifying_symbol_name);
			define_function_error(0, "Could not find the required classifying kernel symbol in the kernel symbols table");
			return function_error_reference(0);
		}

		/* Calculate the number of symbols in order to create the symbols table. */
		for ( unsigned long symidx = 0; symidx < __sys_kernel_symbols_table.st_nr_symbols; ++symidx ) {
			const symbol_t *const kernel_symbol = &__sys_kernel_symbols_table.st_symbols_table[symidx];
			if ( kernel_symbol->sym_section == classifying_symbol->sym_section )
				nr_syms++;
		}

	} /* for */

	if ( nr_syms == 0 )
		return SUCCESS;

	debug_printf_trace("Generating the symbols table ‘%s’ at %p...", ksymstab->st_name, ksymstab);

	ksymstab->st_symbols_table = kmemallocate(sizeof(*ksymstab->st_symbols_table) * nr_syms);

	if ( unlikely ( ksymstab->st_symbols_table == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate memory for the kernel symbols table ‘%s’ at %p: Out of memory.",
								 ksymstab->st_name, ksymstab);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	/* Duplicate the symbols...
	 */

	symbol_t* new_symtab = ksymstab->st_symbols_table;

	for ( unsigned int sect_idx = 0; sect_idx < nr_sections; ++sect_idx ) {
		const symbol_t* const classifying_symbol = ksymstab_lookup_symbol_by_name(section_names[sect_idx], &__sys_kernel_symbols_table);
		for ( unsigned long symidx = 0; symidx < __sys_kernel_symbols_table.st_nr_symbols; ++symidx ) {
			const symbol_t *const kernel_src_symbol = &__sys_kernel_symbols_table.st_symbols_table[symidx];
			if ( kernel_src_symbol->sym_section == classifying_symbol->sym_section ) {
				assert ( new_symtab < &ksymstab->st_symbols_table[nr_syms] );
				*new_symtab++ = *kernel_src_symbol;
			}
		}

	} /* for */

	ksymstab->st_nr_symbols = nr_syms;

	/* ... And sort them in case two or more sections were merged into it. */
	qsort (ksymstab->st_symbols_table, nr_syms, sizeof(symbol_t), _qsort_symbols_compare, NULL);

	debug_printf_trace("SUCCESS: The symbols table ‘%s’ allocated at %p with total of %lu symbols and size of %'zu bytes.",
							 ksymstab->st_name, ksymstab->st_symbols_table, ksymstab->st_nr_symbols,
							 ksymstab->st_nr_symbols * sizeof(*ksymstab->st_symbols_table));

	return SUCCESS;
}

static void
delete_sectional_symbols_table (symbols_table_t *const ksymstab)
{
	debug_printf_function_trace("ksymstab=%p", ksymstab);
	kmemfree(ksymstab->st_symbols_table), ksymstab->st_symbols_table = NULL;
}

static int
_qsort_symbols_compare (const void*e1, const void* e2, void* thunk)
{
	const symbol_t* s1 = (symbol_t *) e1;
	const symbol_t* s2 = (symbol_t *) e2;
	return strncmp(s1->sym_name, s2->sym_name, strlen(s1->sym_name));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
