
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    memory-management/mm_memory_scheduler.h                                         **
 **  Description: This is the memory scheduler header file for configuring the memory hardware    **
 **               on (futuristic) machines that provide memory access QoS.                        **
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
#if !defined ( __SYBSILONII_MEMORY_SCHEDULER_H__ )
#define __SYBSILONII_MEMORY_SCHEDULER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <runtime-type-system.h>
#include <classes/cpu.h>
#include <classes/memory.h>
#include <assertion.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct memory_scheduler memory_scheduler_t;

/* per-memory information used by the memory scheduler */
typedef struct memory_scheduler_context memory_scheduler_context_t;

typedef struct memory_scheduler {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;	/* memory_scheduler : object (memory_scheduler is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	const memory_allocator_t	*	A;						/* the allocator for the scheduler metadata */
	cpu_t								*	attached_cpu;		/* the cpu this scheduler is attached to */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

} memory_scheduler_t;

#define __mm_to_memory_scheduler(_obj) (upcast(memory_scheduler_t,__class_MemoryScheduler,(_obj)))
#define __mm_is_memory_scheduler(_obj) (dynamic_cast(memory_scheduler_t,__class_MemoryScheduler,(_obj)) != NULL)

/*
 * structure ‘__oca_memory_scheduler_construction_arguments’ -
 *   Arguments passed to the memory scheduler's constructor.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __oca_memory_scheduler_construction_arguments {
	__oca_object_construction_arguments_t	oca;
} __oca_memory_scheduler_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const memory_scheduler_t *const __class_MemoryScheduler;
/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void	memory_scheduler_attach_cpu (memory_scheduler_t* scheduler, cpu_t* cpu);
static inline void	memory_scheduler_detach_cpu (memory_scheduler_t* scheduler);
static inline cpu_t*	memory_scheduler_get_attached_cpu (memory_scheduler_t* scheduler);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : memory_scheduler_attach_cpu
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Ask the memory scheduler @scheduler to attach to a given CPU.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to attached to the cpu @cpu (see below).
 *                 @cpu       - The cpu to attach to.
 *****************************************************************************************************************/

static inline void
memory_scheduler_attach_cpu (memory_scheduler_t* memory_scheduler, cpu_t* cpu)
{
	debug_printf_function_trace("memory_scheduler=%p,cpu=%p", (void*)memory_scheduler, (void*)cpu);

	function_precondition ( memory_scheduler != NULL );
	function_precondition ( cpu != NULL );

	memory_scheduler->attached_cpu = cpu;
	cpu->memory_scheduler = memory_scheduler;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : memory_scheduler_attach_cpu
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Ask the memory scheduler @scheduler to deatach itself from its attached CPU.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler to deattach its cpu.
 *****************************************************************************************************************/

static inline void
memory_scheduler_detach_cpu (memory_scheduler_t* memory_scheduler)
{
	debug_printf_function_trace("memory_scheduler=%p", (void*)memory_scheduler);

	function_precondition ( memory_scheduler != NULL );

	if ( likely ( memory_scheduler->attached_cpu != NULL ) )
		memory_scheduler->attached_cpu->memory_scheduler = NULL;
	memory_scheduler->attached_cpu = NULL;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : memory_scheduler_get_attached_cpu
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Return the CPU that the memory scheduler @scheduler is attached to.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @scheduler - The scheduler that the attached CPU should be returned.
 *****************************************************************************************************************/

static inline cpu_t*
memory_scheduler_get_attached_cpu (memory_scheduler_t* memory_scheduler)
{
	debug_printf_function_trace("memory_scheduler=%p", (void*)memory_scheduler);
	function_precondition ( memory_scheduler != NULL );
	return memory_scheduler->attached_cpu;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const object*
memory_scheduler_type_of (const void *const memory_scheduler)
{
	return object_type_of(memory_scheduler);
}

static inline const_string
memory_scheduler_name (const void *const memory_scheduler)
{
	return object_name(memory_scheduler);
}

static inline const reference_counter_t*
memory_scheduler_refcounter (const void *const memory_scheduler)
{
	return object_reference_counter(memory_scheduler);
}

static inline const object*
memory_scheduler_parent (const void *const memory_scheduler)
{
	return object_parent(memory_scheduler);
}

static inline void*
memory_scheduler_context_pointer (const void *const memory_scheduler)
{
	return object_context_pointer(memory_scheduler);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_SCHEDULER_H__ */
