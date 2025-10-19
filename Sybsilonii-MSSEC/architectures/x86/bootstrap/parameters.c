
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    parameters.c                                                                    **
 **  Description: This is a build-time tunable settings for loading and booting the bootable      **
 **               image and starting the kernel. The parameters in this file are hard-coded and   **
 **               are modified by an external program (bootcfg).                                  **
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

#include <system/configuration.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include "include/string.h"

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */


#ifdef CONFIG_BOOTSTRAP_FIXED_KERNEL_ADDRESS
#	ifdef CONFIG_BOOTSTRAP_START_KERNEL_ADDRESS
#		define START_KERNEL_ADDRESS	CONFIG_BOOTSTRAP_START_KERNEL_ADDRESS
#	else
#		error ERROR: Setting CONFIG_BOOTSTRAP_FIXED_KERNEL_ADDRESS requires defining CONFIG_BOOTSTRAP_START_KERNEL_ADDRESS.
#	endif
#else
#	ifdef CONFIG_BOOTSTRAP_START_KERNEL_ADDRESS
#		define START_KERNEL_ADDRESS	CONFIG_BOOTSTRAP_START_KERNEL_ADDRESS
#	else
#		define START_KERNEL_ADDRESS	0x100000
#	endif
#endif

#ifdef CONFIG_BOOTSTRAP_ENV_SIZE
#	define ENV_SIZE	CONFIG_BOOTSTRAP_ENV_SIZE
#else
#	define ENV_SIZE	1
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                                             //
 //  |  Boot image parameters:                                                                      //
 //  |  This is a build-time configurable header containing settings for booting the kernel         //
 //  V                                                                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef CONFIG_BOOTSTRAP_FIXED_KERNEL_ADDRESS
const unsigned long kernel_start_addr = START_KERNEL_ADDRESS;
#endif /* CONFIG_BOOTSTRAP_FIXED_KERNEL_ADDRESS */

__x86_bootstrap_parameters_t x86_bootstrap_parameters;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
