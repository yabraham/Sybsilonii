
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    process.h                                                                       **
 **  Description: This is the abstract base class of all other process device classes.            **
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
#if !defined ( __SYBSILONII_HAL_CLASSES_PROCESS_H__ )
#define __SYBSILONII_HAL_CLASSES_PROCESS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <runtime-type-system.h>
#include <machine.h>
#include <memory-management.h>
#include <assertion.h>

/* ------------------------------------------------------------------------------------------------- */

#ifndef __mm_process_class_Alignment
#	ifndef __cacheline_aligned
#		error Either define the CPU object class alignment (__mm_process_class_Alignment) or the cache line size (CACHE_LINE_SIZE)
#	endif /* !CACHE_LINE_SIZE */
#	define __mm_process_class_Alignment	__cacheline_aligned
#endif /* __mm_process_class_Alignment */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct process process_t;

/*
 * struct process - the fundamental process_device type structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct process {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object_t __mm_process_class_Alignment _baseclass_;		/* process : object (process is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	unsigned long		pid;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

} process_t;

#define __hal_to_process(_obj) 	(upcast(process_t,__class_Process,(_obj)))
#define __object_is_process(_obj)	(dynamic_cast(object_t,__class_Process,(_obj)) != NULL)

typedef struct __oca_process_construction_arguments {
	__oca_object_construction_arguments_t	oca;	/* object constructor's arguments */
} __oca_process_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const process_t *const __class_Process;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline process_t* process_allocate
	(const void *const process_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline process_t* process_initialize
	(void *const process, const_string name, const void *const process_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* process_type_of (const void *const process);
static inline const_string process_name (const void *const process);
static inline const reference_counter_t* process_refcounter (const void *const process);
static inline const object* process_parent (const void *const process);
static inline void* process_context_pointer (const void *const process);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : process_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new process object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new process object.
 * Return        : The newly created process object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline process_t*
process_allocate (const void *const process_class, const_string name, const memory_allocator_t *const A,
						status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("process_class=%p,name=%p,A=%p,status=%p,parent=%p,cookie=%p",
		process_class, name, A, status, parent, cookie);

	function_precondition ( process_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Process, process_class) );

	__oca_process_construction_arguments_t pca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return new (process_class, A, status, &pca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : process_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a process object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new process object.
 * Return        : The newly created process object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline process_t*
process_initialize (void *const process, const_string name, const void *const process_class,
						  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("process=%p,name=%p,process_class=%p,status=%p,parent=%p,cookie=%p",
		process, name, process_class, status, parent, cookie);

	function_precondition ( process != NULL );
	function_precondition ( process_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_Process, process_class) );

	__oca_process_construction_arguments_t pca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	return init (process, process_class, status, &pca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : process_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a process object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @process - The process object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
process_delete (void *const process)
{
	debug_printf_function_trace("process=%p", process);
	object_delete(process);
}

static inline const object*
process_type_of (const void *const process)
{
 return object_type_of(process);
}

static inline const_string
process_name (const void *const process)
{
	return object_name(process);
}

static inline const reference_counter_t*
process_refcounter (const void *const process)
{
	return object_reference_counter(process);
}

static inline const object*
process_parent (const void *const process)
{
	return object_parent(process);
}

static inline void*
process_context_pointer (const void *const process)
{
	return object_context_pointer(process);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_CLASSES_PROCESS_H__ */
