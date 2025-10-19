
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/execution_contexts/interrupt_execution_context.h                        **
 **  Description: Definition of the architecure-agnostic interrupt thread execution context.      **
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

#if !defined ( __SYBSILONII_MACHINE_EXECUTION_CONTEXTS_INTERRUPT_H__ )
#define __SYBSILONII_MACHINE_EXECUTION_CONTEXTS_INTERRUPT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <architecture/machine/execution_contexts.h>
#include <architecture/kernel/stack.h>
#include <machine/execution_contexts.h>
#include <kernel/stack.h>

/* --------------------------------------------------------------------------------------------------- */

typedef struct interrupt_thread_execution_context {
	__arch_interrupt_thread_execution_context_t			ixc_architecture_ctx;	/*  MUST BE THE FIRST ELEMENT! */
	__execution_context_caller_frame_context_t	ixc_caller_ctx;
} interrupt_thread_execution_context_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : save_interrupt_thread_execution_context / restore_interrupt_thread_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a interrupt thread.
 ********************************************************************************************************/

static inline void save_interrupt_thread_execution_context (interrupt_thread_execution_context_t* intr_ctx);
static inline void restore_interrupt_thread_execution_context (const interrupt_thread_execution_context_t* intr_ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
save_interrupt_thread_execution_context (interrupt_thread_execution_context_t* ctx)
{
	assert ( ctx != NULL );
	__arch_save_interrupt_thread_execution_context(ctx);
}

static inline void
restore_interrupt_thread_execution_context (const interrupt_thread_execution_context_t* ctx)
{
	assert ( ctx != NULL );
	__arch_restore_interrupt_thread_execution_context(ctx);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MACHINE_EXECUTION_CONTEXTS_INTERRUPT_H__ */
