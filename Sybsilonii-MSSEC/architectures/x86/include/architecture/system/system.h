
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system.h                                                                        **
 **  Description: Header file for including all Sybsilonii-defined and underlying hardware system **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_SYSTEM_SYSTEM_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_SYSTEM_SYSTEM_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <cpu.h>
#include <types/cpumask.h>
#include <system/configuration.h>
#include <system/byte_ordering.h>
#include <system/system_features.h>
#include <architecture/architecture.h>
#include <architecture/machine/registers_accessors.h>
#include <compiler/features.h>
#include <system.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define for_each_x86_cpu(_cpu,_cpu_idx)							\
 	for_each_cpu_cast((_cpu), (_cpu_idx), __arch_x86_cpu_of)

#define for_each_x86_cpu_in_mask(_cpu,_cpu_idx,_mask)									\
 	for_each_cpu_in_mask_cast((_cpu), (_cpu_idx), (_mask), __arch_x86_cpu_of)

#define for_each_online_x86cpu(_cpu,_cpu_idx)													\
	for_each_x86_cpu_in_mask((_cpu), (_cpu_idx), (*__sys_online_processors_mask))

#define for_each_offline_x86cpu(_cpu,_cpu_idx)													\
	for_each_x86_cpu_in_mask((_cpu), (_cpu_idx), (*__sys_offline_processors_mask))

#define for_each_suspended_x86cpu(_cpu,_cpu_idx)												\
	for_each_x86_cpu_in_mask((_cpu), (_cpu_idx), (*__sys_suspended_processors_mask))

#define for_each_faulty_x86cpu(_cpu,_cpu_idx)													\
	for_each_x86_cpu_in_mask((_cpu), (_cpu_idx), (*__sys_faulty_processors_mask))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_SYSTEM_SYSTEM_H__ */
