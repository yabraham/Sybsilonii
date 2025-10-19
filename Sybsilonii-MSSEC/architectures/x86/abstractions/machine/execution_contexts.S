
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    execution_contexts.S                                                            **
 **  Description: Implementation of execution context save and restore rounties for saving and    **
 **               restoring of both kernel-mode threads and user-space application threads called **
 **               during various context switch situations.                                       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volume 1: Basic Architecture.                                                              **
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

/* --------------------------------------------------------------------------------------------------- */

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <machine/execution_contexts.h>

/* --------------------------------------------------------------------------------------------------- */

#ifdef __x86_64__
#	define WSZ	8
#else
#	define WSZ	4
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                   _                                       ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Supporting Macros ░░░▒▒▓█  |                                                        //
 //  V                                     V                                      ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Parameters:
 *  @reg_di : the execution context pointer (either kernel, driver or userland).
 *  @reg_si : the context switch frame pointer (common).
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : save|restore_function_context_macro
 * Description : Record/restore all execution context associated with the C language implementation of
                 a function such as the stackframe pointer.
 *******************************************************************************************************/

MACRO(save_function_context_macro)
	mov	%reg_ax, __x86_CTXFRM_OFFSET_ax(%reg_di)		/* ctx->ax <- %{r|e}ax */
	/* save the stack pointer */
	mov	%reg_sp, __x86_CTXFRM_OFFSET_sp(%reg_di)		/* ctx->sp <- %{r|e}sp */
	/* save return address (IP) */
	mov	(%reg_sp),	%reg_ax									/* %{r|e}ax <- %{r|e}ip */
	mov	%reg_ax,	__x86_CTXFRM_OFFSET_ip(%reg_di)		/* ctx->ip <- %{r|e}ax */
	mov	__x86_CTXFRM_OFFSET_ax(%reg_di), %reg_ax		/* restore %{r|e}ax */
	/* save the stack frame pointer */
	mov	%reg_bp, __x86_CTXFRM_OFFSET_bp(%reg_di)		/* ctx->bp <- %{r|e}bp */
	mov	%reg_bx, __x86_CTXFRM_OFFSET_bx(%reg_di)		/* ctx->bx <- %{r|e}bx */
	mov	%reg_si, __x86_CTXFRM_OFFSET_si(%reg_di)		/* ctx->si <- %{r|e}si */
#ifdef __x86_64__
	mov	%reg_r8, __x86_CTXFRM_OFFSET_r8(%reg_di)		/* ctx->r8 <- r8 */
	mov	%reg_r9, __x86_CTXFRM_OFFSET_r9(%reg_di)		/* ctx->r9 <- r9 */
	mov	%reg_r10, __x86_CTXFRM_OFFSET_r10(%reg_di)	/* ctx->r10 <- r10 */
	mov	%reg_r11, __x86_CTXFRM_OFFSET_r11(%reg_di)	/* ctx->r11 <- r11 */
	mov	%reg_r12, __x86_CTXFRM_OFFSET_r12(%reg_di)	/* ctx->r12 <- r12 */
	mov	%reg_r13, __x86_CTXFRM_OFFSET_r13(%reg_di)	/* ctx->r13 <- r13 */
	mov	%reg_r14, __x86_CTXFRM_OFFSET_r14(%reg_di)	/* ctx->r14 <- r14 */
	mov	%reg_r15, __x86_CTXFRM_OFFSET_r15(%reg_di)	/* ctx->r15 <- r15 */
#endif /* __x86_64__ */
	mov	%reg_cx, __x86_CTXFRM_OFFSET_cx(%reg_di)		/* ctx->cx <- %{r|e}cx */
	mov	%reg_dx, __x86_CTXFRM_OFFSET_dx(%reg_di)		/* ctx->dx <- %{r|e}dx */
	mov	%reg_di, __x86_CTXFRM_OFFSET_di(%reg_di)		/* ctx->di <- %{r|e}di */
ENDM(save_function_context_macro)

MACRO(restore_function_context_macro)
	/* restore the stack pointer */
	mov	__x86_CTXFRM_OFFSET_sp(%reg_di), %reg_sp		/* %{r|e}sp <- ctx->sp */
	/* restore the stack frame pointer */
	mov	__x86_CTXFRM_OFFSET_bp(%reg_di), %reg_bp		/* %{r|e}bp <- ctx->bp */
	mov	__x86_CTXFRM_OFFSET_bx(%reg_di), %reg_bx		/* %{r|e}bx <- ctx->bx */
	mov	__x86_CTXFRM_OFFSET_si(%reg_di), %reg_si		/* %{r|e}si <- ctx->si */
#ifdef __x86_64__
	mov	__x86_CTXFRM_OFFSET_r8(%reg_di), %reg_r8		/* r8 <- ctx->r8 */
	mov	__x86_CTXFRM_OFFSET_r9(%reg_di), %reg_r9		/* r9 <- ctx->r9 */
	mov	__x86_CTXFRM_OFFSET_r10(%reg_di), %reg_r10	/* r10 <- ctx->r10 */
	mov	__x86_CTXFRM_OFFSET_r11(%reg_di), %reg_r11	/* r11 <- ctx->r11 */
	mov	__x86_CTXFRM_OFFSET_r12(%reg_di), %reg_r12	/* r12 <- ctx->r12 */
	mov	__x86_CTXFRM_OFFSET_r13(%reg_di), %reg_r13	/* r13 <- ctx->r13 */
	mov	__x86_CTXFRM_OFFSET_r14(%reg_di), %reg_r14	/* r14 <- ctx->r14 */
	mov	__x86_CTXFRM_OFFSET_r15(%reg_di), %reg_r15	/* r15 <- ctx->r15 */
#endif /* __x86_64__ */
	mov	__x86_CTXFRM_OFFSET_cx(%reg_di), %reg_cx		/* %{r|e}cx <- ctx->cx */
	mov	__x86_CTXFRM_OFFSET_dx(%reg_di), %reg_dx		/* %{r|e}dx <- ctx->dx */
	/* restore return address (IP) */
	mov	__x86_CTXFRM_OFFSET_ip(%reg_di), %reg_ax		/* %{r|e}ip <- ctx->ip */
	mov	%reg_ax, (%reg_sp)	/* restore return address in ${r|e}ip onto the current stack for the ending `ret' */
	mov	__x86_CTXFRM_OFFSET_ax(%reg_di), %reg_ax		/* %{r|e}ax <- ctx->ax */
	restore_machine_state_macro		/* restore driver machine state */
	/* NOTE: %reg_di (%{r|e}di) register points to the base address of the
    * saved context block and so should be the last one to be restored. */
	mov	__x86_CTXFRM_OFFSET_di(%reg_di), %reg_di		/* %{r|e}di <- ctx->di */
ENDM(restore_function_context_macro)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : save|restore_machine_context_macro
 * Description : Record/restore all machine execution context registers.
 *******************************************************************************************************/

MACRO(save_machine_context_macro)
	sgdt	__x86_CTXFRM_OFFSET_gdtr(%reg_di)	/* ctx->gdtr <- GDTR */
	sidt	__x86_CTXFRM_OFFSET_idtr(%reg_di)	/* ctx->idtr <- IDTR */
	sldt	__x86_CTXFRM_OFFSET_ldtr(%reg_di)	/* ctx->ldtr <- LDTR */
	push	%reg_ax
	/* CR0 controls system operating mode and states of the processor */
	mov	%cr0, %reg_ax
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr0(%reg_di)		/* ctx->cr0 <- %CR0 */
	/* CR1 is reserved */
	/* CR2 contains the last address which caused a page fault exception */
	mov	%cr2, %reg_ax
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr2(%reg_di)		/* ctx->cr2 <- %CR2 */
	/* CR3 points to the physical address of the page mapping structure */
	mov	%cr3, %reg_ax
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr3(%reg_di)		/* ctx->cr3 <- %CR3 */
	/* CR4 contains several architecture extensions */
	mov	%cr4, %reg_ax
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr4(%reg_di)		/* ctx->cr4 <- %CR4 */
	/* CR8 access the Task Priority Register for read and write */
#if 0
//	rex mov	%cr8, %reg_ax
//	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr8(%reg_di)		/* ctx->cr8 <- %CR8 */
#endif
	pop	%reg_ax
ENDM(save_machine_context_macro)

MACRO(restore_machine_context_macro)
	lgdt	__x86_CTXFRM_OFFSET_gdtr(%reg_di)	/* GDTR <- ctx->gdtr */
	lidt	__x86_CTXFRM_OFFSET_idtr(%reg_di)	/* IDTR <- ctx->idtr */
	lldt	__x86_CTXFRM_OFFSET_ldtr(%reg_di)	/* LDTR <- ctx->ldtr */
	push	%reg_ax
	/* CR0 controls system operating mode and states of the processor */
	mov	__x86_CTXFRM_OFFSET_cr0(%reg_di), %reg_ax
	mov	%reg_ax, %cr0									/* %CR0 <- ctx->cr0 */
	/* CR1 is reserved */
	/* CR2 contains the last address which caused a page fault exception */
	mov	__x86_CTXFRM_OFFSET_cr2(%reg_di), %reg_ax
	mov	%reg_ax, %cr2									/* %CR2 <- ctx->cr2 */
	/* CR3 points to the physical address of the page mapping structure */
#if 0
//	mov	__x86_CTXFRM_OFFSET_cr3(%reg_di), %reg_ax
//	mov	%reg_ax, %cr3									/* %CR3 <- ctx->cr3 */
#endif
	/* CR4 contains several architecture extensions */
	mov	__x86_CTXFRM_OFFSET_cr4(%reg_di), %reg_ax
	mov	%reg_ax, %cr4									/* %CR4 <- ctx->cr4 */
	/* CR8 access the Task Priority Register for read and write */
#if 0
//	rex mov	__x86_CTXFRM_OFFSET_cr8(%reg_di), %reg_ax
//	mov	%reg_ax, %cr8									/* %CR8 <- ctx->cr8 */
#endif
	pop	%reg_ax
ENDM(restore_machine_context_macro)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : save|restore_machine_state_macro
 * Description : Record/restore the machine state by saving/loading machine state registers (e.g. the
 *               flags register and maybe other model-specific registers)
 *******************************************************************************************************/

MACRO(save_machine_state_macro)
#ifdef __x86_64__
	pushfq
#else
	pushf
#endif /* __x86_64__ */
	pop	__x86_CTXFRM_OFFSET_flags(%reg_di)	/* ctx->flags <- eflags */
ENDM(save_machine_state_macro)

MACRO(restore_machine_state_macro)
	push	__x86_CTXFRM_OFFSET_flags(%reg_di)
#ifdef __x86_64__
	popfq		/* eflags <- ctx->flags */
#else
	popf		/* flags <- ctx->flags */
#endif /* __x86_64__ */
ENDM(restore_machine_state_macro)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : save|restore_segment_context_macro
 * Description : Record/restore all segment registers context.
 *******************************************************************************************************/

MACRO(save_segment_context_macro)
	mov	%reg_cs, __x86_CTXFRM_OFFSET_cs(%reg_di)	/* ctx->cs <- %cs */
	mov	%reg_ss, __x86_CTXFRM_OFFSET_ss(%reg_di)	/* ctx->ss <- %ss */
	mov	%reg_ds, __x86_CTXFRM_OFFSET_ds(%reg_di)	/* ctx->ds <- %ds */
	mov	%reg_es, __x86_CTXFRM_OFFSET_es(%reg_di)	/* ctx->es <- %es */
	mov	%reg_fs, __x86_CTXFRM_OFFSET_fs(%reg_di)	/* ctx->fs <- %fs */
	mov	%reg_gs, __x86_CTXFRM_OFFSET_gs(%reg_di)	/* ctx->gs <- %gs */
ENDM(save_segment_context_macro)

MACRO(restore_segment_context_macro)
#if 0
//	mov	__x86_CTXFRM_OFFSET_cs(%reg_di), %cs	/* %cs <- ctx->cs */
//	mov	__x86_CTXFRM_OFFSET_ss(%reg_di), %ss	/* %ss <- ctx->ss */
#endif
	mov	__x86_CTXFRM_OFFSET_ds(%reg_di), %ds	/* %ds <- ctx->ds */
	mov	__x86_CTXFRM_OFFSET_es(%reg_di), %es	/* %es <- ctx->es */
#if 0
//	mov	__x86_CTXFRM_OFFSET_fs(%reg_di), %fs	/* %fs <- ctx->fs */
//	mov	__x86_CTXFRM_OFFSET_gs(%reg_di), %gs	/* %gs <- ctx->gs */
#endif
ENDM(restore_segment_context_macro)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

		.text

/*
 * extern void __arch_x86_save_machine_execution_context (machine_execution_context_t* ctx);
 */
	.globl __arch_x86_save_machine_execution_context
	.type	__arch_x86_save_machine_execution_context, @function
__arch_x86_save_machine_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the machine execution context (@ctx) where current machine context should be stored.
 */
	save_machine_state_macro			/* save machine state first to avoid any side-effects */
	save_function_context_macro		/* save machine thread's function backtrace */
	save_segment_context_macro			/* save all segment registers */
	save_machine_context_macro			/* save all machine-specific context registers */
	/* restore the machine state last in order to avoid any side-effects the instructions
    * carried out by this context restore procedure on the flags to propagate beyond it. */
	restore_machine_state_macro		/* restore machine state */
	ret
	.size __arch_x86_save_machine_execution_context, . - __arch_x86_save_machine_execution_context

/*
 * extern void __arch_x86_restore_machine_execution_context (const machine_execution_context_t* ctx);
 */
	.globl __arch_x86_restore_machine_execution_context
	.type	__arch_x86_restore_machine_execution_context, @function
__arch_x86_restore_machine_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the machine execution context (@ctx) to restore.
 */
	restore_segment_context_macro			/* restore all segment registers */
	restore_machine_context_macro			/* restore all machine-specific context registers */
	restore_function_context_macro		/* restore machine thread's function backtrace */
	/* restore the machine state last in order to avoid any side-effects the instructions
    * carried out by this context restore procedure on the flags to propagate beyond it. */
	ret
	.size __arch_x86_restore_machine_execution_context, . - __arch_x86_restore_machine_execution_context

/*
 * extern void __arch_x86_save_kernel_execution_context (kernel_execution_context_t* ctx);
 */
	.globl __arch_x86_save_kernel_execution_context
	.type	__arch_x86_save_kernel_execution_context, @function
__arch_x86_save_kernel_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the kernel execution context (@ctx) where current kernel
 *            thread context should be stored.
 */
	save_machine_state_macro		/* save kernel machine state first to avoid any side-effects */
	save_function_context_macro	/* save kernel thread's machine function registers */
	ret
	.size __arch_x86_save_kernel_execution_context, . - __arch_x86_save_kernel_execution_context

/*
 * extern void __arch_x86_restore_kernel_execution_context (const kernel_execution_context_t* ctx);
 */
	.globl __arch_x86_restore_kernel_execution_context
	.type	__arch_x86_restore_kernel_execution_context, @function
__arch_x86_restore_kernel_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the kernel execution context (@ctx) to restore.
 */
	/* restore the machine state last in order to avoid any side-effects the instructions
    * carried out by this context restore procedure on the flags to propagate beyond it. */
	restore_function_context_macro	/* restore kernel thread's machine function registers */
	ret
	.size __arch_x86_restore_kernel_execution_context, . - __arch_x86_restore_kernel_execution_context

/*
 * extern void __arch_x86_save_interrupt_thread_execution_context (interrupt_thread_execution_context_t* ctx);
 */
	.globl __arch_x86_save_interrupt_thread_execution_context
	.type	__arch_x86_save_interrupt_thread_execution_context, @function
__arch_x86_save_interrupt_thread_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the interrupt execution context (@ctx) where current interrupt
 *            thread context should be stored.
 */
	save_machine_state_macro		/* save interrupt machine state first to avoid any side-effects */
	save_function_context_macro	/* save interrupt thread's machine function registers */
	ret
	.size __arch_x86_save_interrupt_thread_execution_context, . - __arch_x86_save_interrupt_thread_execution_context

/*
 * extern void __arch_x86_restore_interrupt_thread_execution_context (const interrupt_thread_execution_context_t* ctx);
 */
	.globl __arch_x86_restore_interrupt_thread_execution_context
	.type	__arch_x86_restore_interrupt_thread_execution_context, @function
__arch_x86_restore_interrupt_thread_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the interrupt execution context (@ctx) to restore.
 */
	/* restore the machine state last in order to avoid any side-effects the instructions
    * carried out by this context restore procedure on the flags to propagate beyond it. */
	restore_function_context_macro	/* restore interrupt thread's machine function registers */
	ret
	.size __arch_x86_restore_interrupt_thread_execution_context, . - __arch_x86_restore_interrupt_thread_execution_context

/*
 * extern void __arch_x86_save_system_execution_context (system_execution_context_t* ctx);
 */
	.globl __arch_x86_save_system_execution_context
	.type	__arch_x86_save_system_execution_context, @function
__arch_x86_save_system_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the system execution context (@ctx) where current system
 *            thread context should be stored.
 */
	save_machine_state_macro		/* save system machine state first to avoid any side-effects */
	save_function_context_macro	/* save system thread's function backtrace */
	ret
	.size __arch_x86_save_system_execution_context, . - __arch_x86_save_system_execution_context

/*
 * extern void __arch_x86_restore_system_execution_context (const system_execution_context_t* ctx);
 */
	.globl __arch_x86_restore_system_execution_context
	.type	__arch_x86_restore_system_execution_context, @function
__arch_x86_restore_system_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the system execution context (@ctx) to restore.
 */
	/* restore the machine state last in order to avoid any side-effects the instructions
    * carried out by this context restore procedure on the flags to propagate beyond it. */
	restore_function_context_macro	/* restore system thread's function backtrace */
	ret
	.size __arch_x86_restore_system_execution_context, . - __arch_x86_restore_system_execution_context

/*
 * extern void __arch_x86_save_driver_execution_context (driver_execution_context_t* ctx);
 */
	.globl __arch_x86_save_driver_execution_context
	.type	__arch_x86_save_driver_execution_context, @function
__arch_x86_save_driver_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the driver execution context (@ctx) where current driver thread context
 *            should be stored.
 */
	save_machine_state_macro		/* save driver machine state first to avoid any side-effects */
	save_function_context_macro	/* save driver thread's machine function registers */
	ret
	.size __arch_x86_save_driver_execution_context, . - __arch_x86_save_driver_execution_context

/*
 * extern void __arch_x86_restore_driver_execution_context (const driver_execution_context_t* ctx);
 */
	.globl __arch_x86_restore_driver_execution_context
	.type	__arch_x86_restore_driver_execution_context, @function
__arch_x86_restore_driver_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the driver execution context (@ctx) to restore.
 */
	/* restore the machine state last in order to avoid any side-effects the instructions
    * carried out by this context restore procedure on the flags to propagate beyond it. */
	restore_function_context_macro	/* restore driver thread's function backtrace */
	ret
	.size __arch_x86_restore_driver_execution_context, . - __arch_x86_restore_driver_execution_context

/*
 * extern void __arch_x86_save_userland_execution_context (userland_execution_context_t* app_tx);
 */
	.globl __arch_x86_save_userland_execution_context
	.type	__arch_x86_save_userland_execution_context, @function
__arch_x86_save_userland_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the userland execution context (@ctx) where current userland
 *            thread context should be stored.
 */
	save_machine_state_macro			/* save userland machine state first to avoid any side-effects */
	save_function_context_macro		/* save userland thread's function backtrace */
	ret
	.size __arch_x86_save_userland_execution_context, . - __arch_x86_save_userland_execution_context

/*
 * extern void __arch_x86_restore_userland_execution_context (const userland_execution_context_t* ctx);
 */
	.globl __arch_x86_restore_userland_execution_context
	.type	__arch_x86_restore_userland_execution_context, @function
__arch_x86_restore_userland_execution_context:
/*
 * Parameters:
 *  @reg_di : pointer to the userland execution context to restore (@ctx).
 */
	restore_function_context_macro		/* save userland thread's function backtrace */
	ret
	.size __arch_x86_restore_userland_execution_context, . - __arch_x86_restore_userland_execution_context

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
