
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_page_color.h                                               **
 **  Description: Definition of the page color.                                                   **
 ** _____________________________________________________________________________________________ **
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PAGE_COLOR_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PAGE_COLOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <memory-management/mm_types.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <architecture/memory-management/mm_translation.h>
#include <system/parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef CONFIG_SYSTEM_NR_PAGE_COLORS
#	ifndef CONFIG_MACHINE_CACHE_SIZE
#		error Both CONFIG_SYSTEM_NR_PAGE_COLORS and CONFIG_MACHINE_CACHE_SIZE are not defined.
#	endif
#	ifndef CONFIG_MACHINE_CACHE_ASSOCIATIVITY
#		error Both CONFIG_SYSTEM_NR_PAGE_COLORS and CONFIG_MACHINE_CACHE_ASSOCIATIVITY are not defined.
#	endif
#	ifndef CONFIG_MACHINE_PAGE_SIZE
#		error Both CONFIG_SYSTEM_NR_PAGE_COLORS and CONFIG_MACHINE_PAGE_SIZE are not defined.
#	endif
#	define CONFIG_SYSTEM_NR_PAGE_COLORS	(CONFIG_MACHINE_CACHE_SIZE / (CONFIG_MACHINE_CACHE_ASSOCIATIVITY * CONFIG_MACHINE_PAGE_SIZE))
#endif	/* !CONFIG_SYSTEM_NR_PAGE_COLORS */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef mm_pagecolor_of_ppn
#	define mm_pagecolor_of_ppn(ppn)									\
		((ppn) & __sys_system_parameters.MemPage_Colormask)
#endif /* mm_pagecolor_of_ppn */

#ifndef mm_pagecolor_of_physaddr
#	define mm_pagecolor_of_physaddr(phys_addr)					\
		(mm_pagecolor_of_ppn(mm_ppn_of_physaddr(phys_addr)))
#endif /* mm_pagecolor_of_physaddr */

#ifndef mm_pagecolor_of_virtaddr
#	define mm_pagecolor_of_virtaddr(virt_addr)					\
		mm_pagecolor_of_physaddr(mm_virt_to_phys(virt_addr))
#endif /* mm_pagecolor_of_virtaddr */

#ifndef mm_page_color
#	define mm_page_color(page)										\
		mm_pagecolor_of_physaddr(mm_page_physaddr(page))
#endif /* mm_page_color */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PAGE_COLOR_H__ */
