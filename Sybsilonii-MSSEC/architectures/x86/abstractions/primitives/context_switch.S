
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    context_switch.S                                                                **
 **  Description: Support functions for implementing context switching on i386/x86-64 platforms.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmer's Manuals”:             **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmer's Manuals Volume 1 (Application Programming)“ describes   **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmer's Manuals Volume 2 (System Programming)“    **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmer's Manuals Volume Volume 3 (General-Purpose and System               **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/segment.h>
#include <architecture/machine/assembly.h>
#include <machine/execution_contexts.h>
#include <machine/stack.h>

/* ---------------------------------------------------------------------------------------------------- */

	.extern __context_switch

	.text
	.align CACHE_LINE_SIZE

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * extern void __arch_x86_context_switch_on_request
		(thread_t* switchto_thread, thread_t* active_thread,	machine_execution_context_t* switchto_thread_ctx, machine_execution_context_t* active_thread_ctx);
 */
	.globl __arch_x86_context_switch_on_request
	.type	__arch_x86_context_switch_on_request, @function
	.align 8
__arch_x86_context_switch_on_request:
	/* _______________________________________________________________________________________________
	 * NOTICE: The stack frame and the execution context was already set up by one of the
	 * thread init functions - __arch_x86_init_*_thread_execution_context().
	 * Here the code just save needed state and swap the active stack for the new thread. */
/*
 * Parameters:
 *  %{e|r}di: @switchto_thread:     Pointer to the new thread to switch to.
 *  %{e|r}si: @active_thread:       Pointer to the active thread to switch away from (usually `__sys_current_thread').
 *  %{e|r}dx: @switchto_thread_ctx: Pointer to the machine execution context of the new thread.
 *  %{e|r}cx: @active_thread_ctx:   Pointer to the machine execution context of the active thread.
 */
	cli	/* prevent the timer interrupt from context switching concurrently with this one */
	/* Save (store) the execution context of the active thread (@active_thread_ctx). */
	__arch_x86_asm_save_GPRs_to_machine_ctx_macro(%reg_cx)
	mov	%reg_sp, __x86_CTXFRM_OFFSET_sp(%reg_cx)
	/* Switch to the new thread's stack. */
	mov	__x86_CTXFRM_OFFSET_sp(%reg_dx), %reg_sp
	/* The thread entry point @entry_function (%reg_ax) and its sole parameter (%reg_di) have been set up by the
	 * function `__arch_x86_init_kernel|system|driver|userland_thread_execution_context' when the thread was created.
	 * (See `architectures/x86/include/architecture/machine/execution_contexts.h' for the format of the IRET frame.) */
	/* Set up an IRET frame on the stack for the new thread. */
	push	__x86_CTXFRM_OFFSET_ss(%reg_dx)
	push	__x86_CTXFRM_OFFSET_sp(%reg_dx)
	push	__x86_CTXFRM_OFFSET_flags(%reg_dx)
	orl	$__arch_x86_FLAGS_IF, (%reg_sp)	/* enforce interrupts enabled for non-kernel modes in [E|R]FLAGS */
	push	__x86_CTXFRM_OFFSET_cs(%reg_dx)
	push	__x86_CTXFRM_OFFSET_ip(%reg_dx)
	push	%reg_dx
	/* The generic architecture-independent context switching. */
	/* __context_switch() expects its parameters [%reg_di, %reg_si] as [@switchto_thread, @active_thread] respectively,
	 * so these registers should not be modified (or properly restored from stack before the call.) */
	call	__context_switch
	pop	%reg_dx
	/* Set up the initial registers state of @switchto_thread.
	 * (Refer to `architecture/x86/documentation/machine_register.text'). */
	__arch_x86_asm_restore_state_on_context_switch_macro(%reg_dx)
	/* Note: %reg_dx is no longer pointing at @switchto_thread_ctx (machine execution context of the new thread. */
	/* Switch to the new thread and finish interrupt processing (return from interrupt) */
	iret /* pass control to the new thread */
	.size __arch_x86_context_switch_on_request, . - __arch_x86_context_switch_on_request

/*
 * extern void __arch_x86_context_switch_from_interrupt (thread_t* switchto_thread, thread_t* active_thread,
																			machine_execution_context_t* switchto_thread_ctx, machine_execution_context_t* active_thread_ctx);
 */
	.globl __arch_x86_context_switch_from_interrupt
	.type	__arch_x86_context_switch_from_interrupt, @function
	.align 8
__arch_x86_context_switch_from_interrupt:
	/* _______________________________________________________________________________________________
	 * NOTICE: The stack frame and the execution context was already set up by one of the
	 * thread init functions - __arch_x86_init_*_thread_execution_context().
	 * Here the code save all the machine execution state of the active thread and swap the active stack for the new thread. */
/*
 * Parameters:
 *  %{e|r}di: @switchto_thread:     Pointer to the new thread to switch to.
 *  %{e|r}si: @active_thread:       Pointer to the active thread to switch away from (usually `__sys_current_thread').
 *  %{e|r}dx: @switchto_thread_ctx: Pointer to the machine execution context of the new thread.
 *  %{e|r}cx: @active_thread_ctx:   Pointer to the machine execution context of the active thread.
 */
1:
#ifdef DEBUG
	test	%reg_di, %reg_di /* validate non-NULL @switchto_thread */
	jnz	2f
	ud2
2:	test	%reg_dx, %reg_dx /* validate non-NULL @switchto_thread_ctx */
	jnz	3f
	ud2
#endif /* DEBUG */
3:	/* Save the IRET stackframe of the active thread. */
	mov	__x86_IRET_CTXFRM_OFFSET_ip(%reg_sp), %reg_ax		/* the active thread's current Program Counter ([E|R]IP) */
	mov	%reg_ax, __x86_CTXFRM_OFFSET_ip(%reg_cx)				/* active_thread_ctx->ip <- iret_stackframe->ip */
	mov	__x86_IRET_CTXFRM_OFFSET_cs(%reg_sp), %reg_ax		/* the active thread's current Code Segment (CS) */
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cs(%reg_cx)				/* active_thread_ctx->cs <- iret_stackframe->cs */
	mov	__x86_IRET_CTXFRM_OFFSET_flags(%reg_sp), %reg_ax	/* the active thread's current flags ([E|R]FLAGS) */
	mov	%reg_ax, __x86_CTXFRM_OFFSET_flags(%reg_cx)			/* active_thread_ctx->flags <- iret_stackframe->flags */
	mov	__x86_IRET_CTXFRM_OFFSET_sp(%reg_sp), %reg_ax		/* the active thread's curretn Stack Pointer ([E|R]SP) */
	mov	%reg_ax, __x86_CTXFRM_OFFSET_sp(%reg_cx)				/* active_thread_ctx->sp <- iret_stackframe->sp */
	mov	__x86_IRET_CTXFRM_OFFSET_ss(%reg_sp), %reg_ax		/* the active thread's current Stack Segment (SS) */
	mov	%reg_ax, __x86_CTXFRM_OFFSET_ss(%reg_cx)				/* active_thread_ctx->ss <- iret_stackframe->ss */
	/* Switch to the new thread's stack. */
	mov	__x86_CTXFRM_OFFSET_sp(%reg_dx), %reg_sp
	/* Restore the IRET stackframe of the new thread. */
	push	__x86_CTXFRM_OFFSET_ss(%reg_dx)		/* the new thread's Stack Segment (SS) */
	push	__x86_CTXFRM_OFFSET_sp(%reg_dx)		/* the new thread's Stack Pointer ([E|R]SP) */
	push	__x86_CTXFRM_OFFSET_flags(%reg_dx)	/* the new thread's flags ([E|R]FLAGS) */
	orl	$__arch_x86_FLAGS_IF, (%reg_sp)		/* enforce interrupts enabled for non-kernel modes in [E|R]FLAGS */
	push	__x86_CTXFRM_OFFSET_cs(%reg_dx)		/* the new thread's Code Segment (CS) */
#if 0
	/* Check the privilege mode the processor is going to switch over to. */
	mov	(%reg_sp), %reg_ax
	andb	$SEGMENT_SELECTOR_RPL_MASK, %al
	/* Interrupts (esp. the timer) are non-maskable in all privilege modes lower
	 * than kernel mode (numerically greater than 0). */
	testb	%al, %al
	jz		4f
#endif
4:	push	__x86_CTXFRM_OFFSET_ip(%reg_dx)		/* the new thread's Program Counter ([E|R]IP) */
	push	%reg_dx
	/* The generic architecture-independent context switching. */
	/* __context_switch() expects its parameters [%reg_di, %reg_si] as [@switchto_thread, @active_thread] respectively,
	 * so these registers should not be modified (or properly restored from stack before the call.)
	 * Also, loads the @switchto_thread's CR3. */
	call	__context_switch
	/* Restore the rest of the context registers of the new thread. */
#if __x86_64__
	xor	%reg_dx, %reg_dx
	mov	%reg_dx, %ds
	mov	%reg_dx, %es
#endif /* __x86_64__ */
	pop	%reg_dx
	/* Restore the Saved GPRs into the new active thread's execution context. */
	__arch_x86_asm_restore_state_on_context_switch_macro(%reg_dx)
	/* Note: %reg_dx is no longer pointing at @switchto_thread_ctx (machine execution context of the new thread. */
	/* Switch to the new thread and finish interrupt processing (return from interrupt) */
	iret /* pass control to the new thread */
	.size __arch_x86_context_switch_from_interrupt, . - __arch_x86_context_switch_from_interrupt

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
