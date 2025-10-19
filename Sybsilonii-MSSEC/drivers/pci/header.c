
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
#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii loadable kernel device driver (KDRV) and should NOT be compiled as any other type.
#endif

#include <kdriver.h>
#include <utilities/stringify.h>
#include "include/header.h"

const __kmod_kernel_module_header_t __kmod_KERNEL_MODULE_HEADER(KDRV) = {
	.module_version 	  = 0x00'01'00'00,							/* 5088dca6-8875-4b5d-a049-ac0e0151d87e */
	.module_signature	  = __kmod_header_mk_module_signature(50,88,dc,a6,88,75,4b,5d,a0,49,ac,0e,01,51,d8,7e),
	.driver_name		  = __stringify(KDRV),
	.driver_description = __stringify(KDRV_DESCRIPTION),
	.driver_entry		  = __kdrv_header_mk_driver_entry(pci_driver_main),
	.driver_init		  = __kdrv_header_mk_driver_init(pci_driver_init),
	.driver_exit		  = __kdrv_header_mk_driver_exit(pci_driver_unload),
};

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
