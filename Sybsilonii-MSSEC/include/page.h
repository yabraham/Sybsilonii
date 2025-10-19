
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    page.h                                                                          **
 **  Description: Special macros and utility function relating to memory pages.                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_SYS_PAGE_H__ )
#define __SYBSILONII_SYS_PAGE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <macros.h>
#include <architecture/page.h>

/* ____________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef PAGE_SIZE
#	define PAGE_SIZE	CONFIG_MACHINE_PAGE_SIZE
#endif /* PAGE_SIZE */

#ifndef PAGE_SIZE
#	error ERROR: Could not detect the machine page size. Define CONFIG_MACHINE_PAGE_SIZE in the system configuration file.
#endif /* !PAGE_SIZE */

#ifndef __sys_page_size
#	define __sys_page_size	PAGE_SIZE
#endif /* __sys_page_size */

#ifndef __page_aligned
#	define __page_aligned	alignas(PAGE_SIZE)
#endif /* __page_aligned */

typedef struct __sys_page {
	union {
		unsigned long word [PAGE_SIZE / sizeof(long)];
		unsigned char byte [PAGE_SIZE];
	};
} __sys_page_t;

typedef struct __sys_page_aligned {
	union {
		unsigned long __page_aligned word [PAGE_SIZE / sizeof(long)];
		unsigned char __page_aligned byte [PAGE_SIZE];
	};
} __sys_page_aligned_t;

_Static_assert(sizeof(__sys_page_t) == PAGE_SIZE, "ERROR: sizeof(__sys_page_t) must be equal to PAGE_SIZE");
_Static_assert(sizeof(__sys_page_aligned_t) == PAGE_SIZE, "ERROR: sizeof(__sys_page_aligned_t) must be equal to PAGE_SIZE");
_Static_assert(alignof(__sys_page_aligned_t) == PAGE_SIZE, "ERROR: alignof(__sys_page) must be equal to PAGE_SIZE");

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_PAGE_H__ */
