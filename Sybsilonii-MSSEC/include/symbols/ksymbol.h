
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    symbols/ksymbol.h                                                               **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYMBOLS_KERNEL_SYMBOL_H__ )
#define __SYBSILONII_SYMBOLS_KERNEL_SYMBOL_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#if !defined __HOST__
#	include <types.h>
#	include <library/formats/elf.h>
#	include <symbols/ksymbols_table.h>
#	include <memory-management/address_space.h>
#	include <memory-management/mm_page_descriptor.h>
#	include <memory-management/mm_memory_allocator.h>
#	include <memory-management/translation.h>
#endif /* !__HOST__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct symbol {

	const char	*	sym_name;

	union {
		void				*	sym_pointer;
		unsigned long		sym_address;
	};

	size_t sym_size;

	unsigned char sym_type;			/* Symbol type (function, object, section or data) */
	unsigned char sym_bind;			/* Symbol bind (local or global) */
	unsigned char sym_visibility;	/* Symbol visibility */
	unsigned char sym_section;		/* Symbol section index */

} symbol_t;

#if defined __HOST__
typedef GElf_Sym __compile_time_elf_sym_t;
#else /* !__HOST__ */
typedef objfmt_elf_sym_t __compile_time_elf_sym_t;
#endif /* __HOST__ */

/* The compiled symbol definition within the kernel image and the kernel runtime
 * symbol definition are different: The definition within the image is the ELF symbol
 * definition (‘GElf_Sym’) while the kernel runtime one is ‘symbol_t’.
 * SO, the struct below is to ensure the symbol definition in the compiled table
 * within the kernel image is at least as large as the kernel's runtime symbol definition.
 */
typedef union __compile_time_symbol {
	__compile_time_elf_sym_t elf;
	symbol_t						 kernel;
} __compile_time_symbol_t;

extern const char * ksymbol_convert_elf_type_to_cstring (unsigned int type);
extern const char * ksymbol_convert_elf_bind_to_cstring (unsigned int bind);
extern const char * ksymbol_convert_elf_visibility_to_cstring (unsigned int vis);
extern const char * ksymbol_convert_elf_shidx_to_cstring (unsigned int shndx);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYMBOLS_KERNEL_SYMBOL_H__ */
