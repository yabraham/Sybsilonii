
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

#if !defined ( __SYBSILONII_SYNCHRONIZATION_MEMORY_BARRIERS_H__ )
#define __SYBSILONII_SYNCHRONIZATION_MEMORY_BARRIERS_H__ __FILE__

#include <types.h>
#include <architecture/synchronization/memory_barriers.h>
#include <compiler/synchronization/memory_barriers.h>

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Macro name  : memory_barrier_full
 * ------------------------------------------------------------------------------------------------------
 * Description : Enforce all memory and memory-mapped I/O loads (reads) and stores (writes) to complete
 *               at the point of the barrier and have the effects of them visible after the barrier.
 ********************************************************************************************************/

#ifndef __ARCH_HAS_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_full
#	define __arch_memory_barrier_full	{;}
#endif /* !__ARCH_HAS_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_full
#	ifdef __ARCH_HAS_FULL_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_full	__arch_memory_barrier_full
#	else
#		define __arch_smp_memory_barrier_full	{;}
#	endif /* __ARCH_HAS_FULL_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_FULL_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_full
#	define __compiler_builtin_memory_barrier_full	{;}
#endif /* !__COMPILER_HAS_BUILTIN_FULL_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_full	__compiler_builtin_memory_barrier_full

#define memory_barrier_full							\
	{	__compiler_builtin_memory_barrier_full;	\
		__arch_memory_barrier_full;	}

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_full_mp						\
	{	__compiler_builtin_memory_barrier_full;	\
		__arch_smp_memory_barrier_full;	}
#else
#	define memory_barrier_full_mp						\
		__compiler_builtin_memory_barrier_full
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_read
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory and memory-mapped I/O loads (reads) to complete at the point of
 *               the barrier and have the effects of the reads visible after the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_read
#	define __arch_memory_barrier_read	{;}
#endif /* !__ARCH_HAS_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_read
#	ifdef __ARCH_HAS_LOAD_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_read	__arch_memory_barrier_read
#	else
#		define __arch_smp_memory_barrier_read	{;}
#	endif	/* __ARCH_HAS_LOAD_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_LOAD_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_read
#	define __compiler_builtin_memory_barrier_read	{;}
#endif /* !__COMPILER_HAS_BUILTIN_LOAD_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_read	__compiler_builtin_memory_barrier_read

#define memory_barrier_memory_read				\
	__compiler_builtin_memory_barrier_read;	\
	__arch_memory_barrier_read

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_memory_read_mp 			\
		__compiler_builtin_memory_barrier_read;	\
		__arch_smp_memory_barrier_read
#else
#	define memory_barrier_memory_read_mp			\
		__compiler_builtin_memory_barrier_read
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

#define memory_barrier_read memory_barrier_memory_read

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_write
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory and memory-mapped I/O stores (writes) to complete at the point of
 *               the barrier and have the effects of the writes visible after the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_write
#	define __arch_memory_barrier_write	{;}
#endif /* !__ARCH_HAS_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_write
#	ifdef __ARCH_HAS_STORE_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_write	__arch_memory_barrier_write
#	else
#		define __arch_smp_memory_barrier_write	{;}
#	endif	/* __ARCH_HAS_STORE_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_STORE_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_write
#	define __compiler_builtin_memory_barrier_write	{;}
#endif /* !__COMPILER_HAS_BUILTIN_STORE_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_write	__compiler_builtin_memory_barrier_write

#define memory_barrier_memory_write					\
	{	__compiler_builtin_memory_barrier_write;	\
		__arch_memory_barrier_write;	}

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_memory_write_mp			\
	{	__compiler_builtin_memory_barrier_write;	\
		__arch_smp_memory_barrier_write;	}
#else
#	define memory_barrier_memory_write_mp			\
		__compiler_builtin_memory_barrier_write
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

#define memory_barrier_write memory_barrier_memory_write

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_mmio_full
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory-mapped I/O loads (reads) and stores (writes) to complete at the
 *               point of the barrier and have the effects of the fulls visible after the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_MMIO_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_mmio_full
#	define __arch_memory_barrier_mmio_full	{;}
#endif /* !__ARCH_HAS_MMIO_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_MMIO_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_mmio_full
#	ifdef __ARCH_HAS_MMIO_FULL_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_mmio_full	__arch_memory_barrier_mmio_full
#	else
#		define __arch_smp_memory_barrier_mmio_full	{;}
#	endif /* __ARCH_HAS_MMIO_FULL_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_MMIO_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_MMIO_FULL_MEMORY_BARRIER__
# 	undef __compiler_builtin_memory_barrier_mmio_full
# 	define __compiler_builtin_memory_barrier_mmio_full	{;}
#endif /* !__COMPILER_HAS_BUILTIN_MMIO_FULL_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_mmio_full	__compiler_builtin_memory_barrier_mmio_full

#define memory_barrier_mmio_full								\
	__compiler_builtin_memory_barrier_mmio_full;			\
	__arch_memory_barrier_mmio_full

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_mmio_full_mp						\
		__compiler_builtin_memory_barrier_mmio_full;		\
		__arch_smp_memory_barrier_mmio_full
#else
#	define memory_barrier_mmio_full_mp						\
		__compiler_builtin_memory_barrier_mmio_full
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_mmio_read
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory-mapped I/O loads (reads) to complete at the point of the barrier
 *               and have the effects of the reads visible after the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_MMIO_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_mmio_read
#	define __arch_memory_barrier_mmio_read	{;}
#endif /* !__ARCH_HAS_MMIO_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_MMIO_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_mmio_read
#	ifdef __ARCH_HAS_MMIO_LOAD_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_mmio_read	__arch_memory_barrier_mmio_read
#	else
#		define __arch_smp_memory_barrier_mmio_read	{;}
#	endif /* __ARCH_HAS_MMIO_LOAD_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_MMIO_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_MMIO_LOAD_MEMORY_BARRIER__
# 	undef __compiler_builtin_memory_barrier_mmio_read
# 	define __compiler_builtin_memory_barrier_mmio_read	{;}
#endif /* !__COMPILER_HAS_BUILTIN_MMIO_LOAD_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_mmio_read	__compiler_builtin_memory_barrier_mmio_read

#define memory_barrier_mmio_read								\
	__compiler_builtin_memory_barrier_mmio_read;			\
	__arch_memory_barrier_mmio_read

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_mmio_read_mp						\
		__compiler_builtin_memory_barrier_mmio_read;		\
		__arch_smp_memory_barrier_mmio_read
#else
#	define memory_barrier_mmio_read_mp						\
		__compiler_builtin_memory_barrier_mmio_read
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Macro name  : memory_barrier_mmio_write
 * ------------------------------------------------------------------------------------------------------
 * Description : Enforce all memory-mapped I/O stores (writes) to complete at the point of the barrier
 *               and have the effects of the writes visible after the barrier.
 ********************************************************************************************************/

#ifndef __ARCH_HAS_MMIO_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_mmio_write
#	define __arch_memory_barrier_mmio_write	{;}
#endif /* !__ARCH_HAS_MMIO_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_MMIO_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_mmio_write
#	ifdef __ARCH_HAS_MMIO_STORE_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_mmio_write	__arch_memory_barrier_mmio_write
#	else
#		define __arch_smp_memory_barrier_mmio_write	{;}
#	endif /* __ARCH_HAS_MMIO_STORE_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_MMIO_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef  __COMPILER_HAS_BUILTIN_MMIO_STORE_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_mmio_write
#	define __compiler_builtin_memory_barrier_mmio_write	{;}
#endif /* !__COMPILER_HAS_BUILTIN_MMIO_STORE_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_mmio_write	__compiler_builtin_memory_barrier_mmio_write

#define memory_barrier_mmio_write							\
	__compiler_builtin_memory_barrier_mmio_write;		\
	__arch_memory_barrier_mmio_write

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_mmio_write_mp						\
		__compiler_builtin_memory_barrier_mmio_write;	\
		__arch_smp_memory_barrier_mmio_write
#else
#	define memory_barrier_mmio_write_mp						\
		__compiler_builtin_memory_barrier_mmio_write
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_mmio_acquire / memory_barrier_mmio_release
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory and memory-mapped I/O reads and writes (LOADs and STOREs) to
 *               be completed between the acquire and release memory barriers.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_ACQ_REL_MEMORY_BARRIER_INSTRUCTION__
#  if defined(__arch_memory_barrier_acquire) && !defined(__arch_memory_barrier_release)
#     error ERROR: The architecture-specific memory_barrier_release primitive (__arch_memory_barrier_release) is not available.
#	endif
#  if defined(__arch_memory_barrier_release) && !defined(__arch_memory_barrier_acquire)
#     error ERROR: The architecture-specific memory_barrier_acquire primitive (__arch_memory_barrier_acquire) is not available.
#	endif
#else
#	define __arch_memory_barrier_acquire	{;}
#	define __arch_memory_barrier_release	{;}
#endif /* __ARCH_HAS_ACQ_REL_MEMORY_BARRIER_INSTRUCTION__ */

#ifdef __ARCH_HAS_SMP_ACQ_REL_MEMORY_BARRIER_INSTRUCTION__
#  if defined(__arch_smp_memory_barrier_acquire) && !defined(__arch_smp_memory_barrier_release)
#     error ERROR: The architecture-specific smp_memory_barrier_release primitive (__arch_smp_memory_barrier_release) is not available.
#	endif
#  if defined(__arch_smp_memory_barrier_release) && !defined(__arch_smp_memory_barrier_acquire)
#     error ERROR: The architecture-specific smp_memory_barrier_acquire primitive (__arch_smp_memory_barrier_acquire) is not available.
#	endif
#elif defined __ARCH_HAS_ACQ_REL_MEMORY_BARRIER_INSTRUCTION__
#	define __arch_smp_memory_barrier_acquire	__arch_memory_barrier_acquire
#	define __arch_smp_memory_barrier_release	__arch_memory_barrier_release
#else
#	define __arch_smp_memory_barrier_acquire	{;}
#	define __arch_smp_memory_barrier_release	{;}
#endif /* __ARCH_HAS_SMP_ACQ_REL_MEMORY_BARRIER_INSTRUCTION__ */

#if defined(__COMPILER_HAS_BUILTIN_ACQ_REL_MEMORY_BARRIER__)
#  if defined(__compiler_builtin_memory_barrier_acquire) && !defined(__compiler_builtin_memory_barrier_release)
#     error ERROR: The compiler builtin memory_barrier_release primitive (__compiler_builtin_memory_barrier_release) is not available.
#	endif
#  if defined(__compiler_builtin_memory_barrier_release) && !defined(__compiler_builtin_memory_barrier_acquire)
#     error ERROR: The compiler builtin memory_barrier_acquire primitive (__compiler_builtin_memory_barrier_acquire) is not available.
#	endif
#else
# 	define __compiler_builtin_memory_barrier_acquire	{;}
# 	define __compiler_builtin_memory_barrier_release	{;}
#endif /* __COMPILER_HAS_BUILTIN_ACQ_REL_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_acquire	__compiler_builtin_memory_barrier_acquire
#define __compiler_memory_barrier_release	__compiler_builtin_memory_barrier_release

#define memory_barrier_memory_acquire					\
	__compiler_builtin_memory_barrier_acquire;		\
	__arch_memory_barrier_acquire

#define memory_barrier_memory_release					\
	__compiler_builtin_memory_barrier_release;		\
	__arch_memory_barrier_release

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_memory_acquire_mp			\
		__compiler_builtin_memory_barrier_acquire;	\
		__arch_smp_memory_barrier_acquire
#	define memory_barrier_memory_release_mp			\
		__compiler_builtin_memory_barrier_release;	\
		__arch_smp_memory_barrier_release
#else
#	define memory_barrier_memory_release_mp			\
		__compiler_builtin_memory_barrier_release
#	define memory_barrier_memory_acquire_mp			\
		__compiler_builtin_memory_barrier_acquire
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_dma_full
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all DMA-accessible memory-mapped I/O loads (reads) and stores to complete at
 *               the point of the barrier and have the effects of the fulls visible after the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_DMA_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_dma_full
#	define __arch_memory_barrier_dma_full	{;}
#endif /* !__ARCH_HAS_DMA_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_DMA_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_dma_full
#	ifdef __ARCH_HAS_DMA_FULL_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_dma_full	__arch_memory_barrier_dma_full
#	else
#		define __arch_smp_memory_barrier_dma_full	{;}
#	endif /* __ARCH_HAS_DMA_FULL_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_DMA_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_DMA_FULL_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_dma_full
#	define __compiler_builtin_memory_barrier_dma_full	{;}
#endif /* !__COMPILER_HAS_BUILTIN_DMA_FULL_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_dma_full __compiler_builtin_memory_barrier_dma_full

#define memory_barrier_dma_full							\
	__compiler_builtin_memory_barrier_dma_full;		\
	__arch_memory_barrier_dma_full

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_dma_full_mp					\
		__compiler_builtin_memory_barrier_dma_full;	\
		__arch_smp_memory_barrier_dma_full
#else
#	define memory_barrier_dma_full_mp					\
		__compiler_builtin_memory_barrier_dma_full
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_dma_read
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory-mapped I/O loads (reads) to complete at the point of the barrier
 *               and have the effects of the reads visible after the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_DMA_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_dma_read
#	define __arch_memory_barrier_dma_read	{;}
#endif /* !__ARCH_HAS_DMA_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_DMA_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_dma_read
#	ifdef __ARCH_HAS_DMA_LOAD_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_dma_read	__arch_memory_barrier_dma_read
#	else
#		define __arch_smp_memory_barrier_dma_read	{;}
#	endif /* __ARCH_HAS_DMA_LOAD_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_DMA_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_DMA_LOAD_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_dma_read
#	define __compiler_builtin_memory_barrier_dma_read	{;}
#endif /* !__COMPILER_HAS_BUILTIN_DMA_LOAD_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_dma_read __compiler_builtin_memory_barrier_dma_read

#define memory_barrier_dma_read							\
	__compiler_builtin_memory_barrier_dma_read;		\
	__arch_memory_barrier_dma_read

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_dma_read_mp					\
		__compiler_builtin_memory_barrier_dma_read;	\
		__arch_smp_memory_barrier_dma_read
#else
#	define memory_barrier_dma_read_mp					\
		__compiler_builtin_memory_barrier_dma_read
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Macro name  : memory_barrier_dma_write
 * ------------------------------------------------------------------------------------------------------
 * Description : Enforce all memory-mapped I/O stores (writes) to complete at the point of the barrier
 *               and have the effects of the writes visible after the barrier.
 ********************************************************************************************************/

#ifndef __ARCH_HAS_DMA_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_dma_write
#	define __arch_memory_barrier_dma_write	{;}
#endif /* !__ARCH_HAS_DMA_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_DMA_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_dma_write
#	ifdef __ARCH_HAS_DMA_STORE_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_dma_write	__arch_memory_barrier_dma_write
#	else
#		define __arch_smp_memory_barrier_dma_write	{;}
#	endif /* __ARCH_HAS_DMA_STORE_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_DMA_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_BUILTIN_DMA_STORE_MEMORY_BARRIER__
#	define __compiler_builtin_memory_barrier_dma_write	{;}
#endif /* !__COMPILER_HAS_BUILTIN_DMA_STORE_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_dma_write __compiler_builtin_memory_barrier_dma_write

#define memory_barrier_dma_write							\
	__compiler_builtin_memory_barrier_dma_write;		\
	__arch_memory_barrier_dma_write

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_dma_write_mp					\
		__compiler_builtin_memory_barrier_dma_write; \
		__arch_smp_memory_barrier_dma_write
#else
#	define memory_barrier_dma_write_mp					\
		__compiler_builtin_memory_barrier_dma_write
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_datadep_full (probably only meaningful for DEC Alphas)
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory loads (reads) and stores (writes) for dependant data to complete
 *               at the point of the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_DATADEP_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_datadep_full
#	define __arch_memory_barrier_datadep_full	{;}
#endif /* !__ARCH_HAS_DATADEP_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_DATADEP_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_datadep_full
#	ifdef __ARCH_HAS_DATADEP_FULL_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_datadep_full	__arch_memory_barrier_datadep_full
#	else
#		define __arch_smp_memory_barrier_datadep_full	{;}
#	endif /* __ARCH_HAS_DATADEP_FULL_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_DATADEP_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_DATADEP_FULL_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_datadep_full
#	define __compiler_builtin_memory_barrier_datadep_full	{;}
#endif /* !__COMPILER_HAS_DATADEP_FULL_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_datadep_full __compiler_builtin_memory_barrier_datadep_full

#define memory_barrier_data_depend_full					\
	__compiler_builtin_memory_barrier_datadep_full;		\
	__arch_memory_barrier_datadep_full

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_data_depend_full_mp				\
		__compiler_builtin_memory_barrier_datadep_full; \
		__arch_smp_memory_barrier_datadep_full
#else
#	define memory_barrier_data_depend_full_mp				\
		__compiler_builtin_memory_barrier_datadep_full
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_datadep_read (probably only meaningful for DEC Alphas)
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory loads (reads) for dependant data to complete at the point of
 *               the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_DATADEP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_datadep_read
#	define __arch_memory_barrier_datadep_read	{;}
#endif /* !__ARCH_HAS_DATADEP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_DATADEP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_datadep_read
#	ifdef __ARCH_HAS_DATADEP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_datadep_read	__arch_memory_barrier_datadep_read
#	else
#		define __arch_smp_memory_barrier_datadep_read	{;}
#	endif /* __ARCH_HAS_DATADEP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_DATADEP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_DATADEP_LOAD_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_datadep_read
#	define __compiler_builtin_memory_barrier_datadep_read	{;}
#endif /* !__COMPILER_HAS_DATADEP_LOAD_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_datadep_read __compiler_builtin_memory_barrier_datadep_read

#define memory_barrier_data_depend_read					\
	__compiler_builtin_memory_barrier_datadep_read;		\
	__arch_memory_barrier_datadep_read

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_data_depend_read_mp				\
		__compiler_builtin_memory_barrier_datadep_read; \
		__arch_smp_memory_barrier_datadep_read
#else
#	define memory_barrier_data_depend_read_mp				\
		__compiler_builtin_memory_barrier_datadep_read
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_datadep_write (probably only meaningful for DEC Alphas)
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory stores (writes) for dependant data to complete at the point of
 *               the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_DATADEP_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_datadep_write
#	define __arch_memory_barrier_datadep_write	{;}
#endif /* !__ARCH_HAS_DATADEP_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_DATADEP_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_datadep_write
#	ifdef __ARCH_HAS_DATADEP_STORE_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_datadep_write	__arch_memory_barrier_datadep_write
#	else
#		define __arch_smp_memory_barrier_datadep_write	{;}
#	endif /* __ARCH_HAS_DATADEP_STORE_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_DATADEP_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_DATADEP_STORE_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_datadep_write
#	define __compiler_builtin_memory_barrier_datadep_write	{;}
#endif /* !__COMPILER_HAS_DATADEP_STORE_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_datadep_write __compiler_builtin_memory_barrier_datadep_write

#define memory_barrier_data_depend_write						\
	__compiler_builtin_memory_barrier_datadep_write;		\
	__arch_memory_barrier_datadep_write

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_data_depend_write_mp				\
		__compiler_builtin_memory_barrier_datadep_write;	\
		__arch_smp_memory_barrier_datadep_write
#else
#	define memory_barrier_data_depend_write_mp				\
		__compiler_builtin_memory_barrier_datadep_write
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_ctrldep_full
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory loads (reads) and stores (writes) for flow control data dependant
 *               to complete at the point of the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_CTRLDEP_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_ctrldep_full
#	define __arch_memory_barrier_ctrldep_full	{;}
#endif /* !__ARCH_HAS_CTRLDEP_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_CTRLDEP_FULL_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_ctrldep_full
#	ifdef __ARCH_HAS_CTRLDEP_FULL_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_ctrldep_full	__arch_memory_barrier_ctrldep_full
#	else
#		define __arch_smp_memory_barrier_ctrldep_full	{;}
#	endif /* __ARCH_HAS_CTRLDEP_FULL_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_CTRLDEP_FULL_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_CTRLDEP_FULL_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_ctrldep_full
#	define __compiler_builtin_memory_barrier_ctrldep_full	{;}
#endif /* !__COMPILER_HAS_CTRLDEP_FULL_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_datadep_ctrldep_full __compiler_builtin_memory_barrier_ctrldep_full

#define memory_barrier_ctrl_depend_full					\
	__compiler_builtin_memory_barrier_ctrldep_full; 	\
	__arch_memory_barrier_ctrldep_full

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_ctrl_depend_full_mp				\
		__compiler_builtin_memory_barrier_ctrldep_full;	\
		__arch_smp_memory_barrier_ctrldep_full
#else
#	define memory_barrier_ctrl_depend_full_mp				\
		__compiler_builtin_memory_barrier_ctrldep_full
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_ctrldep_read
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory loads (reads) for flow control data dependant to complete at the
 *               point of the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_CTRLDEP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_ctrldep_read
#	define __arch_memory_barrier_ctrldep_read	{;}
#endif /* !__ARCH_HAS_CTRLDEP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_CTRLDEP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_ctrldep_read
#	ifdef __ARCH_HAS_CTRLDEP_LOAD_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_ctrldep_read	__arch_memory_barrier_ctrldep_read
#	else
#		define __arch_smp_memory_barrier_ctrldep_read	{;}
#	endif /* __ARCH_HAS_CTRLDEP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_CTRLDEP_LOAD_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_CTRLDEP_LOAD_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_ctrldep_read
#	define __compiler_builtin_memory_barrier_ctrldep_read	{;}
#endif /* !__COMPILER_HAS_CTRLDEP_LOAD_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_datadep_ctrldep_read __compiler_builtin_memory_barrier_ctrldep_read

#define memory_barrier_ctrl_depend_read					\
	__compiler_builtin_memory_barrier_ctrldep_read;		\
	__arch_memory_barrier_ctrldep_read

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_ctrl_depend_read_mp				\
		__compiler_builtin_memory_barrier_ctrldep_read;	\
		__arch_smp_memory_barrier_ctrldep_read
#else
#	define memory_barrier_ctrl_depend_read_mp				\
		__compiler_builtin_memory_barrier_ctrldep_read
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro name  : memory_barrier_ctrldep_write
 * -----------------------------------------------------------------------------------------------------
 * Description : Enforce all memory stores (writes) for flow control data dependant to complete at
 *               the point of the barrier.
 *******************************************************************************************************/

#ifndef __ARCH_HAS_CTRLDEP_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_memory_barrier_ctrldep_write
#	define __arch_memory_barrier_ctrldep_write	{;}
#endif /* !__ARCH_HAS_CTRLDEP_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __ARCH_HAS_SMP_CTRLDEP_STORE_MEMORY_BARRIER_INSTRUCTION__
#	undef __arch_smp_memory_barrier_ctrldep_write
#	ifdef __ARCH_HAS_CTRLDEP_STORE_MEMORY_BARRIER_INSTRUCTION__
#		define __arch_smp_memory_barrier_ctrldep_write	__arch_memory_barrier_ctrldep_write
#	else
#		define __arch_smp_memory_barrier_ctrldep_write	{;}
#	endif /* __ARCH_HAS_CTRLDEP_STORE_MEMORY_BARRIER_INSTRUCTION__ */
#endif /* !__ARCH_HAS_SMP_CTRLDEP_STORE_MEMORY_BARRIER_INSTRUCTION__ */

#ifndef __COMPILER_HAS_CTRLDEP_STORE_MEMORY_BARRIER__
#	undef __compiler_builtin_memory_barrier_ctrldep_write
#	define __compiler_builtin_memory_barrier_ctrldep_write	{;}
#endif /* !__COMPILER_HAS_CTRLDEP_STORE_MEMORY_BARRIER__ */

#define __compiler_memory_barrier_datadep_ctrldep_write __compiler_builtin_memory_barrier_ctrldep_write

#define memory_barrier_ctrl_depend_write					\
	__compiler_builtin_memory_barrier_ctrldep_write;	\
	__arch_memory_barrier_ctrldep_write

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_ctrl_depend_write_mp				\
		__compiler_builtin_memory_barrier_ctrldep_write;	\
		__arch_smp_memory_barrier_ctrldep_write
#else
#	define memory_barrier_ctrl_depend_write_mp				\
		__compiler_builtin_memory_barrier_ctrldep_write
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/* memory_barrier_all_ACCESS macros
 * access - read, write or full
 */

#define memory_barrier_all_full			\
	memory_barrier_full;						\
	memory_barrier_mmio_full;				\
	memory_barrier_data_depend_full;		\
	memory_barrier_ctrl_depend_full

#define memory_barrier_all_read			\
	memory_barrier_read;						\
	memory_barrier_mmio_read;				\
	memory_barrier_data_depend_read;		\
	memory_barrier_ctrl_depend_read

#define memory_barrier_all_write			\
	memory_barrier_write;					\
	memory_barrier_mmio_write;				\
	memory_barrier_data_depend_write;	\
	memory_barrier_ctrl_depend_write

#define memory_barrier_smp_all_full			\
	memory_barrier_smp_full;					\
	memory_barrier_smp_mmio_full;				\
	memory_barrier_smp_data_depend_full;	\
	memory_barrier_smp_ctrl_depend_full

#define memory_barrier_smp_all_read			\
	memory_barrier_smp_read;					\
	memory_barrier_smp_mmio_read;				\
	memory_barrier_smp_data_depend_read;	\
	memory_barrier_smp_ctrl_depend_read

#define memory_barrier_smp_all_write		\
	memory_barrier_smp_write;					\
	memory_barrier_smp_mmio_write;			\
	memory_barrier_smp_data_depend_write;	\
	memory_barrier_smp_ctrl_depend_write

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/* memory_barrier / memory_barrier_smp generic macros
 * type   - memory, mmio, dma, data_depend, ctrl_depend or all
 * access - read, write or full
 */
#define memory_barrier(type,access) memory_barrier_ ## type ## _ ## access
#define memory_barrier_memory_full memory_barrier_full

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#	define memory_barrier_mp(type,access) memory_barrier_smp_ ## type ## _ ## access
#else
#	define memory_barrier_mp(type,access)	{;}
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYNCHRONIZATION_MEMORY_BARRIERS_H__ */
