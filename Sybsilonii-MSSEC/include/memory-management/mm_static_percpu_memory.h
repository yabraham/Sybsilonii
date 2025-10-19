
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

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_STATIC_PERCPU_MEMORY_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_STATIC_PERCPU_MEMORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <cache.h>
#include <system/configuration.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __sys_max_CPUs
#	ifdef CONFIG_SYSTEM_NR_CPUs
#		define __sys_max_CPUs CONFIG_SYSTEM_NR_CPUS
#	else
#		error ERROR: CONFIG_SYSTEM_NR_CPUS must be defined to use the static per-CPU memory!
#	endif /* CONFIG_SYSTEM_NR_CPUS */
#endif /* __SYS_NR_CPUs */

#if __sys_max_CPUs > 1
#	ifdef __cacheline_aligned
#		define __percpu_cacheline_aligned	__cacheline_aligned
#	elif defined(CACHE_LINE_SIZE)
#		define __percpu_cacheline_aligned	alignas(CACHE_LINE_SIZE)
#	else
#		error ERROR: CACHE_LINE_SIZE must be defined to use the static per-CPU memory framework!
#	endif /* __cacheline_aligned */
#else
#	define __percpu_cacheline_aligned
#endif /* __SYS_NR_CPUS > 1 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Macro and preprocessor utilities (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define __declare_static_percpu_type(_type)													\
	typedef struct {																					\
		struct {																							\
			__percpu_cacheline_aligned	_type	data;												\
		} __percpu_cacheline_aligned	percpu_instances [__sys_max_CPUs];				\
	}

#define __declare_static_percpu_type_aligned(_type)										\
	typedef struct {																					\
		struct {																							\
			alignas(_type)	_type	data;																\
		} alignas(_type) percpu_instances [__sys_max_CPUs];								\
	}

#define __declare_static_percpu_type_unaligned(_type)										\
	typedef struct {																					\
		struct {																							\
			_type	data;																					\
		} percpu_instances [__sys_max_CPUs];													\
	}

#define __define_static_percpu_variable(_type)												\
	struct {																								\
		struct {																							\
			__percpu_cacheline_aligned	_type	data;												\
		} __percpu_cacheline_aligned	percpu_instances [__sys_max_CPUs];				\
	}

#define __define_static_percpu_variable_alignedspec(_type, _align)					\
	struct {																								\
		struct {																							\
			_type	alignas(_align) data;															\
		} alignas(_align) percpu_instances [__sys_max_CPUs];								\
	}

#define __define_static_percpu_variable_aligned(_type)									\
	struct {																								\
		struct {																							\
			_type	alignas(_type) data;																\
		} alignas(_type) percpu_instances [__sys_max_CPUs];								\
	}

#define __define_static_percpu_variable_unaligned(_type)									\
	struct {																								\
		struct {																							\
			_type	data;																					\
		} percpu_instances [__sys_max_CPUs];													\
	}

#define __declare_static_percpu_array_type(_type, _arrlen)								\
	typedef struct {																					\
		struct {																							\
			__percpu_cacheline_aligned	_type	data[_arrlen];									\
		} __percpu_cacheline_aligned	percpu_instances [__sys_max_CPUs];				\
	}

#define __define_static_percpu_array(_type, _arrlen)										\
	struct {																								\
		struct {																							\
			__percpu_cacheline_aligned	_type	data[_arrlen];									\
		} __percpu_cacheline_aligned	percpu_instances [__sys_max_CPUs];				\
	}

#define for_each_percpu(_cpu_idx)																\
	for (	cpuidx_t (_cpu_idx) = 0; (_cpu_idx) < __sys_max_CPUs; ++(_cpu_idx) )

#define __static_percpu_variable(_name,_cpuidx)	((_name).percpu_instances[_cpuidx].data)
#define static_percpu_variable(_name)				__static_percpu_variable((_name), __sys_current_cpu_index)

#define __static_percpu_initializer(_cpuidx)			.percpu_instances[_cpuidx].data
#define __static_percpu_variable_capacity(_name)	array_capacity((_name).percpu_instances)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_STATIC_PERCPU_MEMORY_H__ */
