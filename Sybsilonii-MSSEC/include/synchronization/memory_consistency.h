
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory_consistency.h                                                            **
 **  Description: This files defines the system memory consistency protocols and primitives such  **
 **               as memory barriers based on the underlying processor architecture.              **
 **               Memory barriers enforce partial ordering on the compiler and the CPU (i.e.      **
 **               inhibits them from specific re-ordering of a set of memory accesses) for        **
 **               independent memory accesses that are otherwise performed in random order by the **
 **               CPU to enhance its performance.                                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** There are four fundamental memory barriers:                                                   **
 **                                                                                               **
 ** 1 Store memory access barrier (or memory writes).                                             **
 **   Write memory barrier guarantees that all the STORE accesses (memory writes) -before- the    **
 **   write barrier will be committed (or appear to be commited) to memory and visible to all     **
 **   other processors and I/O devices in the system, -before- all other STORE access that come   **
 **   after the barrier.                                                                          **
 **                                                                                               **
 ** 2 Load memory access barrier (for memory reads).                                              **
 **   Like the store memory barrier but for LOAD accesses (memory reads) in addition to providing **
 **   data dependency barrier (see below.)                                                        **
 **                                                                                               **
 ** 3 Load-Store memory access barrier (for both memory reads and writes).                        **
 **   Guarantees that all the LOAD -and- STORE accesses (memory reads and writes) will be         **
 **   committed (or appear to be committed) to memory -before- all other LOAD and STORE accessess **
 **   that come after the barrier.                                                                **
 **                                                                                               **
 ** 4 Data dependency barrier.                                                                    **
 **   Guarantees that dependant -data- (as opposed to control flow such as branches) such as the  **
 **   following example:                                                                          **
 **                      x <- y                                                                   **
 **                      data_dependency_barrier                                                  **
 **                      z <- [x]                                                                 **
 **   will be performed in the right order (program order). In the example above the load to x    **
 **   will happen -before- the load to z because, as shown, the value to assign to z depends on   **
 **   the content of memory location x which is determined at the previous assignment.            **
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
#if !defined ( __SYBSILONII_SYNCHRONIZATION_MEMORY_CONSISTENCY_H__ )
#define __SYBSILONII_SYNCHRONIZATION_MEMORY_CONSISTENCY_H__ __FILE__

#include <synchronization/memory_barriers.h>
#include <compiler/synchronization/memory_consistency.h>
#include <architecture/synchronization/memory_consistency.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYNCHRONIZATION_MEMORY_CONSISTENCY_H__ */
