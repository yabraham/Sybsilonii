
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/execution_contexts.h                                                    **
 **  Description: Definition of the byte order data type and related endianness information.      **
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

#if !defined ( __SYBSILONII_MACHINE_EXECUTION_CONTEXTS_H__ )
#define __SYBSILONII_MACHINE_EXECUTION_CONTEXTS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture.h>
#include <architecture/machine/execution_contexts.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef union execution_context execution_context_t;

typedef union execution_context {
	void		*	xc_pointer;
	struct {
		size_t	xc_size;
		size_t	xc_context[];
	};
} execution_context_t;

typedef struct __execution_context_caller_frame_context {
	unsigned long	program_counter;
	unsigned long	stack_pointer;
} __execution_context_caller_frame_context_t;

#endif /* __ASSEMBLY__ */

#define 	__CTXSWT_FRM_OFFSET_program_counter			0
#ifdef __ARCH_64BIT__
#	define 	__CTXSWT_FRM_OFFSET_stack_pointer		8
#elif defined __ARCH_32BIT__
#	define 	__CTXSWT_FRM_OFFSET_stack_pointer		4
#else
#	error Could not determine target architecture word length.
#endif /* __ARCH_64_BIT__ */

#ifndef __ASSEMBLY__

typedef struct machine_execution_context {
	__arch_machine_execution_context_t				mxc_machine_ctx;
	__execution_context_caller_frame_context_t	mxc_caller_ctx;
} machine_execution_context_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : save_machine_execution_context / restore_machine_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a machine thread.
 ********************************************************************************************************/

static inline void save_machine_execution_context (machine_execution_context_t* machine_ctx);
static inline void restore_machine_execution_context (const machine_execution_context_t* machine_ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
save_machine_execution_context (machine_execution_context_t* machine_ctx)
{
	assert ( machine_ctx != NULL );
	__arch_save_machine_execution_context(&machine_ctx->mxc_machine_ctx);
}

static inline void
restore_machine_execution_context (const machine_execution_context_t* machine_ctx)
{
	assert ( machine_ctx != NULL );
	__arch_restore_machine_execution_context(&machine_ctx->mxc_machine_ctx);
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MACHINE_EXECUTION_CONTEXTS_H__ */
