
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    scheduler/scheduling.h                                                          **
 **  Description: This is the header of thread scheduler configuration.                           **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_SCHEDULERS_THREAD_SCHEDULING_H__ )
#define __SYBSILONII_SCHEDULERS_THREAD_SCHEDULING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <schedulers/scheduler_runqueues.h>
#include <schedulers/thread_schedulers.h>
#include <context-switch.h>

/* --------------------------------------------------------------------------------------------------- */

#define __sys_KERNEL_THREADSCHED_CLASS_DWRR			0
#define __sys_KERNEL_THREADSCHED_CLASS_RR				1

typedef struct thread_scheduler_class_descriptor {
	const void						*	scd_class;					/* the scheduling class*/
	const memory_allocator_t	*	scd_memory_allocator;	/* memory allocator to satisfies requests for the metadata */
	const void						*	scd_config;					/* scheduler-specific configuration base */
} thread_scheduler_class_descriptor_t;

#define __sys_KERNEL_SCHED_THR_RUNQ_CLASS_PRIORITY		0
#define __sys_KERNEL_SCHED_IRQ_RUNQ_CLASS_PRIORITY		1

typedef struct scheduler_runqueue_descriptor {
	const void						*	srd_class;					/* the runqueue class type */
	const memory_allocator_t	*	srd_memory_allocator;	/* memory allocator to satisfies requests for the metadata */
	const void						*	srd_config;					/* runqueue-specific configuration base */
} scheduler_runqueue_descriptor_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SCHEDULERS_THREAD_SCHEDULING_H__ */
