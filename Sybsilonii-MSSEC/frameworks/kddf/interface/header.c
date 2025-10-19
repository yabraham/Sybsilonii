
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : header.c                                                                       **
 **  Description : Kernel loadable module's header.                                               **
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
#if !defined(__KMOD__) && !defined(STANDALONE)
#  error This is a Sybsilonii loadable kernel module (KMOD) and should NOT be compiled as user space program!
#endif

#include <kmodule.h>
#include <utilities/stringify.h>
#include "include/kddf_kmod.h"

const __kmod_kernel_module_header_t __kmod_KERNEL_MODULE_HEADER(KMOD) = {
//	.module_version	= __Sybsilonii_Version__,
	.module_name		  = __stringify(KMOD),
	.module_description = __stringify(KMOD_DESCRIPTION),		/* d3e8743b-a772-4acc-9b88-4c4af7a8aaeb */
	.module_signature	  = __kmod_header_mk_module_signature(d3,e8,74,3b,a7,72,4a,cc,9b,88,4c,4a,f7,a8,aa,eb),
	.kmod_init			  = __kmod_header_mk_module_init(kddf_kmod_init),
	.kmod_entry			  = __kmod_header_mk_module_entry(kddf_kmod_main),
	.kmod_exit			  = __kmod_header_mk_module_exit(kddf_kmod_unload),
};

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
