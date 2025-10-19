
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    stacktrace.h                                                                    **
 **  Description: Header file for the stack backtrace mechanism.                                  **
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

#if !defined ( __SYBSILONII_DEBUGGING_STACKTRACE_H__ )
#define __SYBSILONII_DEBUGGING_STACKTRACE_H__ __FILE__

#ifdef CONFIG_KERNEL_DEBUGGING_STACKTRACE

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <status.h>
#include <system.h>
#include <machine/stackframe.h>
#ifdef CONFIG_KERNEL_DEBUGGING_DWARF
#	include <debugging/dwarf.h>
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
#	include <debugging/eh_frame.h>
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */
#ifdef CONFIG_KERNEL_SYMBOLS
#	include <ksymbols.h>
#endif /* CONFIG_KERNEL_SYMBOLS */
#include <printf.h>
#include <console.h>

#if !defined CONFIG_KERNEL_DEBUGGING_EH_FRAME && !defined CONFIG_KERNEL_DEBUGGING_DWARF_FRAME
#	error ERROR: At least one mechanism (either CONFIG_KERNEL_DEBUGGING_EH_FRAME or CONFIG_KERNEL_DEBUGGING_DWARF_FRAME) must be activated for stack unwind (CONFIG_KERNEL_DEBUGGING_STACKTRACE)
#endif

#if defined CONFIG_KERNEL_SYMBOLS
#		define _STACKTRACE_UNWIND_NO_LINE_INFO_FMT \
			__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_BRGREEN "%s%u" __CONSOLE_ANSI_SEQ_RESET " [pc:%*.*lxh] in " \
			__CONSOLE_ANSI_SEQ_BOLD "%s()+%xh/%xh" __CONSOLE_ANSI_SEQ_RESET " (fp:%*.*lxh) "
#	if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
#		define _STACKTRACE_UNWIND_FMT \
					__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_BRGREEN "%s%u" __CONSOLE_ANSI_SEQ_RESET " [pc:%*.*lxh] in "	\
					__CONSOLE_ANSI_SEQ_BOLD "%s()+%xh/%xh" __CONSOLE_ANSI_SEQ_RESET " (fp:%*.*lxh) at " __CONSOLE_ANSI_SEQ_BOLD "%s:%u"						\
					__CONSOLE_ANSI_SEQ_RESET " "
#	else /* !CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
#		define _STACKTRACE_UNWIND_FMT \
			__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_BRGREEN "%s%u" __CONSOLE_ANSI_SEQ_RESET " [pc:%*.*lxh] in " \
			__CONSOLE_ANSI_SEQ_BOLD "%s()+%xh/%xh" __CONSOLE_ANSI_SEQ_RESET " (fp:%*.*lxh) "
#	endif
#else /* !CONFIG_KERNEL_SYMBOLS */
#	define _STACKTRACE_UNWIND_NO_LINE_INFO_FMT \
		__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_BRGREEN "%s%u" __CONSOLE_ANSI_SEQ_RESET " " __CONSOLE_ANSI_SEQ_BOLD "pc:%*.*lxh" \
		__CONSOLE_ANSI_SEQ_RESET " fp:%*.*lxh"
#	if defined CONFIG_KERNEL_DEBUGGING_DWARF_LINE
#		define _STACKTRACE_UNWIND_FMT \
					__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_BRGREEN "%s%u" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_BOLD " [pc:%*.*lxh]" 	\
					__CONSOLE_ANSI_SEQ_RESET " at " __CONSOLE_ANSI_SEQ_BOLD "%s:%u" __CONSOLE_ANSI_SEQ_RESET " (fp:%*.*lxh) "
#	else /* !CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
#		define _STACKTRACE_UNWIND_FMT	_STACKTRACE_UNWIND_NO_LINE_INFO_FMT
#	endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */
#endif /* CONFIG_KERNEL_SYMBOLS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct stackframe_unwind_context {
	stackframe_t								suc_stackframe;
#ifdef CONFIG_KERNEL_DEBUGGING_EH_FRAME
	eh_frame_descriptor_t 				*	suc_eh_frame_descriptor;
	eh_frame_cfi_registers_table_t	*	suc_eh_frame_cfi_regstable;
#endif /* CONFIG_KERNEL_DEBUGGING_EH_FRAME */
#ifdef CONFIG_KERNEL_DEBUGGING_DWARF
	dwarf_cfi_registers_table_t		*	suc_dwarf_cfi_regstable;
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */
} stackframe_unwind_context_t;

extern eh_frame_descriptor_t __sys_kernel_eh_frame_descriptor;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void stackframe_unwind_ehframe_init
	(stackframe_unwind_context_t* frame_unw_context, unsigned long PC, unsigned long SP,
	 eh_frame_descriptor_t* ehfrmdesc, eh_frame_cfi_registers_table_t* ehfrm_cfi_regstable);

extern void stackframe_unwind_single_ehframe (stackframe_unwind_context_t* frame_unw_context);
extern void satckframe_unwind_single (stackframe_unwind_context_t* frame_context);
extern const char* stackframe_return_line_information
	(const ksyms_symbol_address_directory_entry_t* entry, virt_addr_t address, const char** filename, unsigned int* lineno);

extern void __sys_print_thread_stacktrace (const thread_t* thread);
static inline void __sys_print_stacktrace (void);

static inline void
stackframe_unwind_ehframe_init_kernel (stackframe_unwind_context_t* frame_unw_context, unsigned long PC, unsigned long SP,
													eh_frame_cfi_registers_table_t* ehfrm_cfi_regstable)
{
	stackframe_unwind_ehframe_init(frame_unw_context, PC, SP, &__sys_kernel_eh_frame_descriptor, ehfrm_cfi_regstable);
}

static inline void __sys_print_stacktrace (void)
{
	__sys_print_thread_stacktrace(NULL);
}

#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DEBUGGING_STACKTRACE_H__ */
