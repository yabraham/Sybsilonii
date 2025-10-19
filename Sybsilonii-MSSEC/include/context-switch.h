
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    context-switch.h                                                                **
 **  Description: This is the hardware abstracted implementation of the context-switch primitive  **
 **               which, as the name suggests, switch between the two contexts (cpu registers,    **
 **               machine state, address space regions, TLB loading, etc.) of two threads.        **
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
#if !defined ( __SYBSILONII_CONTEXT_SWITCH_H__ )
#define __SYBSILONII_CONTEXT_SWITCH_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#ifndef __ASSEMBLY__
#	include <types.h>
#	include <system.h>
#	include <machine/execution_contexts.h>
#	include <classes/thread.h>
#	include <classes/threads/thread_classes.h>
#	include <utilities/function_macros.h>
#	include <machine/interrupt_handling.h>
#	include <syslogger.h>
#	include <assertion.h>
#endif
#include <architecture.h>

/* ---------------------------------------------------------------------------------------------------- */

#ifndef __ASSEMBLY__

typedef struct __execution_context_caller_frame_context __execution_context_caller_frame_context_t;
typedef struct __context_switch_program __context_switch_program_t;

/* information passed between an active context and a new context during context switching. */
typedef struct __context_switch_program {
	void								(*const switch_context)	(const __context_switch_program_t*, thread_t*, __sys_thread_type_t);
	const execution_context_t	* execution_context;
} __context_switch_program_t;

typedef struct thread thread_t;

typedef struct __context_switch_parameters_block {
	thread_t							*	active_thread;
	const execution_context_t	*	active_thread_ctx;
	thread_t							*	switchto_thread;
	const execution_context_t	*	switchto_thread_ctx;
} __context_switch_parameters_block_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__context_switch_parameters_block_t' above. */
#ifdef __ARCH_64BIT__
#	define __CTXSWT_PARAMS_BLK_OFFSET_active_thread				0
#	define __CTXSWT_PARAMS_BLK_OFFSET_active_thread_ctx		8
#	define __CTXSWT_PARAMS_BLK_OFFSET_switchto_thread			16
#	define __CTXSWT_PARAMS_BLK_OFFSET_switchto_thread_ctx		24
#	define __CTXSWT_PARAMS_BLK_size									32
#elif defined __ARCH_32BIT__
#	define __CTXSWT_PARAMS_BLK_OFFSET_active_thread				0
#	define __CTXSWT_PARAMS_BLK_OFFSET_active_thread_ctx		4
#	define __CTXSWT_PARAMS_BLK_OFFSET_switchto_thread			8
#	define __CTXSWT_PARAMS_BLK_OFFSET_switchto_thread_ctx		12
#	define __CTXSWT_PARAMS_BLK_size									16
#else
#	error Could not detected architecure word length.
#endif /* __ARCH_64BIT__ */

#if !defined( __ASSEMBLY__)

_Static_assert_struct_layout(__context_switch_parameters_block_t, active_thread,			__CTXSWT_PARAMS_BLK_OFFSET_active_thread);
_Static_assert_struct_layout(__context_switch_parameters_block_t, active_thread_ctx,	__CTXSWT_PARAMS_BLK_OFFSET_active_thread_ctx);
_Static_assert_struct_layout(__context_switch_parameters_block_t, switchto_thread,		__CTXSWT_PARAMS_BLK_OFFSET_switchto_thread);
_Static_assert_struct_layout(__context_switch_parameters_block_t, switchto_thread_ctx,	__CTXSWT_PARAMS_BLK_OFFSET_switchto_thread_ctx);
_Static_assert_struct_sizeof(__context_switch_parameters_block_t,								__CTXSWT_PARAMS_BLK_size);

#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if !defined( __ASSEMBLY__)

/* see `hal/primitives/context_switch.c' */
extern asmlinkage void __context_switch (thread_t *restrict new_thread, thread_t *restrict old_thread) __asmlinkage;

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : context_switch
 * Description   : Perform context switch from one thread to another.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @old_thread - The old thread to switch from.
 *                 @new_thread - Then new thread to switch to.
 * Return        : Never return (control is passed to @new_thread) unless @new_thread==@old_thread.
 *******************************************************************************************************/

#if !defined __perform_context_switch
#	define __perform_context_switch(____NEW_THREAD,____OLD_THREAD)																										\
		/* __arch_context_switch() calls in turn to the architecure-indendent __context_switch() */															\
		__arch_context_switch((____NEW_THREAD), (____OLD_THREAD), (____NEW_THREAD)->execution_context, (____OLD_THREAD)->execution_context)
#endif /* __perform_context_switch */

#define context_switch(_new_thread,_old_thread)																										\
	{																																								\
		thread_t *const ____NEW_THREAD = (thread_t*)(_new_thread), *const ____OLD_THREAD = (thread_t*)(_old_thread);			\
		/* Switch the processor context to a new thread (@____NEW_THREAD) from the current thread (@____OLD_THREAD) */			\
		assert ( IS_VALID_THREAD_OBJECT(____NEW_THREAD) );																							\
		assert ( IS_VALID_THREAD_OBJECT(____OLD_THREAD) );																							\
		/* __perform_context_switch() will call the architecure-indendent __context_switch() indirectly. */						\
		__perform_context_switch(____NEW_THREAD, ____OLD_THREAD);																				\
	}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : address_space_switch
 * Description   : Switch to the new address space @new_addrspace from @active_addrspace.
 * Notes         : Return status object on error (SUCCESS if successful).
 ******************************************************************************************/

extern asmlinkage address_space_t * __address_space_switch (address_space_t* new_addrspace, address_space_t* active_addrspace) __asmlinkage;

/* _______________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : address_space_switch_to
 * Description   : Switch to the new address space @addrspace without saving the information of
 *                 the active address space before as it is done by address_space_switch
 * Notes         : Return status object on error (SUCCESS if successful).
 **************************************************************************************************/

extern asmlinkage address_space_t * __address_space_switch_to (address_space_t* addrspace) __asmlinkage;

static inline void __context_switch_to (void* new_thread)	{ context_switch(new_thread, __sys_current_thread); }
static inline void __thread_switch_to (void* new_thread)		{ context_switch(new_thread, __sys_current_thread); }

#ifndef __arch_begin_program_addrspace_switch
#	define __arch_begin_program_addrspace_switch(_new_addrspace, _active_addrspace)
#endif /* !__arch_begin_program_addrspace_switch */

#ifndef __arch_finish_program_addrspace_switch
#	define __arch_finish_program_addrspace_switch(_new_addrspace, _active_addrspace)
#endif /* !__arch_finish_program_addrspace_switch */

#ifndef __arch_begin_program_addrspace_switch_to
#	define __arch_begin_program_addrspace_switch_to(_addrspace)	{;}
#endif /* !__arch_begin_program_addrspace_to */

#ifndef __arch_finish_program_addrspace_switch_to
#	define __arch_finish_program_addrspace_switch_to(_addrspace)	{;}
#endif /* !__arch_finish_program_addrspace_switch_to */

#ifndef PLATFORM
#	define	__platform_begin_program_addrspace_switch(new_addrspace, active_addrspace)		{;}
#	define	__platform_finish_program_addrspace_switch(new_addrspace, active_addrspace)	{;}
#	define	__platform_begin_program_addrspace_switch_to(addrspace)	{;}
#	define	__platform_finish_program_addrspace_switch_to(addrspace)	{;}
#endif /* !PLATFORM */

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_CONTEXT_SWITCH_H__ */
