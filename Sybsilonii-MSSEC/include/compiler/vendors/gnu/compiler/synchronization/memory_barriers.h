
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory_barriers.h                                                               **
 **  Description: Memory barriers enforce specific order to independant memory and memory-mapped  **
 **               I/O load and store operations that are otherwise usually done in random order   **
 **               by instruction reordering, speculative execution and caching units to enhance   **
 **               and boost the processor's performance.                                          **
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

#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_GNU_SYNCHRONIZATION_MEMORY_BARRIERS_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_GNU_SYNCHRONIZATION_MEMORY_BARRIERS_H__ __FILE__

#include <types.h>
#include <assertion.h>

#define __compiler_builtin_memory_barrier_full	__builtin_barrier
//#define __COMPILER_HAS_BUILTIN_FULL_MEMORY_BARRIER__

#define __compiler_builtin_memory_barrier_read	__builtin_rmb
//#define __COMPILER_HAS_BUILTIN_LOAD_MEMORY_BARRIER__

//#define __compiler_builtin_memory_barrier_write	__builtin_wmb
//#define __COMPILER_HAS_BUILTIN_STORE_MEMORY_BARRIER__

#define __compiler_builtin_memory_barrier_data_read	__builtin_data_read
#define __COMPILER_HAS_BUILTIN_DATA_READ_MEMORY_BARRIER__

#define __compiler_builtin_memory_barrier_data_write	__builtin_data_write
#define __COMPILER_HAS_BUILTIN_DATA_STORE_MEMORY_BARRIER__

#if 0
#define __compiler_builtin_memory_barrier_mmio_read	__builtin_mmio_rmb
#define __COMPILER_HAS_BUILTIN_MMIO_LOAD_MEMORY_BARRIER__

#define __compiler_builtin_memory_barrier_mmio_write	__builtin_mmio_wmb
#define __COMPILER_HAS_BUILTIN_MMIO_STORE_MEMORY_BARRIER__
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_COMPILER_VENDOR_GNU_SYNCHRONIZATION_MEMORY_BARRIERS_H__ */
