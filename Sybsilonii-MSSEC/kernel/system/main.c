
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : system/main.c                                                                  **
 **  Description : Main entry point for system thread.                                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The __kernel_Start function establishes the kernel run-time environment and brings up the    **
 **  system: Initializing the architectural operating environment, configuring and bringing up    **
 **  the host processors, setting up the kernel address space, initializing the kernel OS data    **
 **  structures, system objects and low-level kernel subsystems, setting up the interrupt hardwa- **
 **  re and handling functionality, initializing the system timer, loading device and bus drivers **
 **  and perform peripheral devices enumeration, configuration and initialization and finally st- **
 **  arts up the user interfaces.                                                                 **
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
#include <architecture/system/Startup.h>
#include <memory-management/translation.h>
#include <memory-management/mm_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/objects.h>
#include <kernel/kernel_symbols_table.h>
#include <ksymbols.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <memory.h>
#include <system/thread.h>
#include <machine/interrupt_handling.h>
#include <utilities/alignment.h>
#include <boot/boot_print.h>
#include <locale/symbols.h>
#include <compiler.h>
#include <stacktrace.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                  _                                                          //
 //  |  The driver runtime main function  |                                                         //
 //  V                                    V                                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
__system (void* context)
{
	for(;;);
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
