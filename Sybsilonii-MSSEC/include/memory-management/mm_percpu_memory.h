
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_static_percpu_memory.h                                     **
 **  Description: Statically (compile-time) allocated per-CPU memory.                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  In multiprocessor systems accessing memory shared between the processors could be significa- **
 **  ntly more costly if the corresponding cache line is not available in that processor’s cache  **
 **  because not only the cacheline needed to be brought from main memory the cacheline can also  **
 **  bounce between the CPUs L1 caches a phenomenon known as `false sharing'.                     **
 **  The use of per-CPU memory allocator attempts to minimize these effects and even remove them  **
 **  entirely by better managing of cache lines by allowing each CPU to have its own copy of the  **
 **  memory object and allowing faster sharing between CPU-local versions of different memory     **
 **  objects.                                                                                     **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_PERCPU_MEMORY_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_PERCPU_MEMORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <memory-management/mm_static_percpu_memory.h>
#include <memory-management/mm_dynamic_percpu_memory_allocator.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const mm_percpu_memory_descriptor_t * __mm_convert_to_dynamic_percpu (const void* var);

#define __mm_percpu(_name,_cpuidx)																											\
	_Generic((_name),																																\
		mm_percpu_memory_descriptor_t	: mm_percpu_memory(__mm_convert_to_dynamic_percpu((&(_name))), (_cpuidx)),		\
		default								: (_name).percpu_instances[_cpuidx].data													\
	)

#define mm_percpu(_name)	__mm_percpu((_name), __sys_current_cpu_index)

#define __mm_percpu_init(_name,_init)																							\
	for ( unsigned int _cpuidx = 0; _cpuidx < __static_percpu_variable_capacity(_name); ++_cpuidx ) 		\
		__mm_percpu((_name),_cpuidx) = _init

#define for_each_percpu_instance(_pcpuvar,_name,_cpuidx,_datafield)							\
	for (	(_cpuidx) = 0, (_pcpuvar) = __mm_percpu((_name),(_cpuidx))._datafield;			\
			(_cpuidx) < __sys_max_CPUs; 																	\
			++(_cpuidx), (_pcpuvar) = __mm_percpu((_name),(_cpuidx))._datafield )

static inline const mm_percpu_memory_descriptor_t *
__mm_convert_to_dynamic_percpu (const void* var)
{
	return var;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_PERCPU_MEMORY_H__ */
