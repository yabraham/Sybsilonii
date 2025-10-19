
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: Startup.h                                                                          **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_STARTUP_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_STARTUP_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <error-handling/error.h>
#include <system/parameters.h>
#include <architecture/kernel/stack.h>

extern status_t __x86_arch_init (const system_configuration_t *const sysconfig);
#define arch_init __x86_arch_init

extern status_t __x86_arch_early_init (const system_configuration_t *const sysconfig);
#define arch_early_init __x86_arch_early_init

extern status_t __x86_arch_late_init (const system_configuration_t *const sysconfig);
#define arch_late_init __x86_arch_late_init

extern status_t __arch_x86_probe_bootcpu (const system_configuration_t *const sysconfig);
#define __arch_probe_bootcpu __arch_x86_probe_bootcpu

#ifdef PLATFORM

extern status_t __x86_platform_init(const system_configuration_t *const sysconfig);
#define platform_init __x86_platform_init

extern status_t __x86_platform_early_init(const system_configuration_t *const sysconfig);
#define platform_early_init __x86_platform_early_init

extern status_t __x86_platform_late_init(const system_configuration_t *const sysconfig);
#define platform_late_init __x86_platform_late_init

#endif /* PLATFORM */

extern status_t __arch_x86_setup_physical_memory_map (const system_configuration_t *const sysconfig);
#define __arch_setup_physical_memory_map	__arch_x86_setup_physical_memory_map

extern status_t __arch_x86_establish_kernel_address_space (const system_configuration_t *const sysconfig);
#define __arch_establish_kernel_address_space	__arch_x86_establish_kernel_address_space

extern status_t __arch_x86_setup_virtual_memory_map (const system_configuration_t *const sysconfig);
#define __arch_setup_virtual_memory_map 	__arch_x86_setup_virtual_memory_map

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_STARTUP_H__ */
