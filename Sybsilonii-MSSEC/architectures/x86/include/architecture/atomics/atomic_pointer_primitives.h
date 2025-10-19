
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_pointer_primitives.h                                                     **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_ATOMIC_POINTER_PRIMITIVES_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_ATOMIC_POINTER_PRIMITIVES_H__ __FILE__

#ifndef __ASSEMBLY__
#	include <types.h>
#	include <system/configuration.h>
#	include <architecture/atomics/atomic_types.h>
#	include <atomics/atomic_add_subtract_primitives.h>
#	include <assembly/function_linkage.h>
#	include <debugging/function_invariants.h>
#	include <debug/debug_trace_print.h>
#	include <assertion.h>
#endif /* __ASSEMBLY__ */

#define __ARCH_HAS_ATOMIC_POINTER_LOAD_SUPPORT__					/* atomic_pointer_load */
#define __ARCH_HAS_ATOMIC_POINTER_STORE_SUPPORT__					/* atomic_pointer_store */
#define __ARCH_HAS_ATOMIC_POINTER_COMPARE_EXCHANGE_SUPPORT__	/* atomic_pointer_compare_exchange */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void* __arch_x86_atomic_pointer_load (const void* atomic_ptr);
static inline void  __arch_x86_atomic_pointer_store (void *restrict atomic_ptr, const void *restrict const ptr);

extern asmlinkage leafcall bool __arch_x86_atomic_pointer_compare_exchange
	(void* V, const void *restrict expected, const void *restrict desired) __asmlinkage __leafcall;

#define __arch_atomic_pointer_load		__arch_x86_atomic_pointer_load
#define __arch_atomic_pointer_store		__arch_x86_atomic_pointer_store
#define __arch_atomic_pointer_compare_exchange	__arch_x86_atomic_pointer_compare_exchange

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void*
__arch_x86_atomic_pointer_load (const void* atomic_ptr)
{
	debugv_printf_function_trace("atomic_ptr=%p", atomic_ptr);
	function_precondition ( atomic_ptr != NULL );
	assert ( ((ulong)atomic_ptr & (sizeof(atomic_ptr) - 1)) == 0 );
	return (void *) * ((volatile void **) atomic_ptr);
}

static inline void
__arch_x86_atomic_pointer_store (void *restrict atomic_ptr, const void *restrict const ptr)
{
	debugv_printf_function_trace("atomic_ptr=%p,ptr=%p", atomic_ptr, ptr);
	function_precondition ( atomic_ptr != NULL );
	assert ( ((ulong)atomic_ptr & (sizeof(atomic_ptr) - 1)) == 0 );
	* ((volatile const void **) atomic_ptr) = ptr;
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_ATOMIC_POINTER_PRIMITIVES_H__ */
