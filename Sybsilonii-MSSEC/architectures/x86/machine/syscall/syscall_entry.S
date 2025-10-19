
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/syscall/syscall_entry.S                                                 **
 **  Description: The (assembly) entry point for the system call mechanism                        **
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

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/system.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/assembly.h>
#include <architecture/machine/syscall/syscall_handling.h>
#include <architecture/kernel/segments.h>
#include <architecture/system/parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define SHUFFLE_ARGUMENTS

	.extern __arch_x86_kernel_SYSCALL_handler
	.extern __arch_x86_kernel_SYSCALL_prologue_handler
	.extern __arch_x86_kernel_SYSCALL_epilogue_handler
	.extern __arch_x86_syscall_return_processing
	.extern __sys_kernel_page_tables_physaddr
	.extern __asm_syscall_starting_system_call
	.extern __asm_syscall_ending_system_call

	.section .text, "ax", @progbits

#if defined __x86_64__
#	define PUSH	pushq
#elif defined __i386__ ││ defined __x86_32__
#	define PUSH	pushl
#else
#	error ERROR: Could not detect the target x86 architecture.
#endif /* __x86_64__ */

#define SYSTEM_CALL_PROLOGUE																							\
		;																														\
	/* External interrupts are maksed here (EFLAGS.IF=0). */												;	\
		;																													;	\
	/* Set up a "clean" kernel environment independant of the previous one. */						;	\
	/* Clear some of EFLAGS status flags */																	;	\
	cld							/* clears DF */																	;	\
	lea	1, %reg_ax																									;	\
	test	%reg_ax, %reg_ax	/* clears SF, ZF, AF, PF, CF */												;	\
		;	\
	swapgs	/* Access the kernel's per-CPU system parameters block									;	\
				   __asm_PERCPU_SYS_STATE via the GS_BASE register. */									;	\
		;	\
	/* Save the pointer to the interrupted context frame */												;	\
	mov	%reg_sp, __asm_PERCPU_SYS_STATE(scratch_space)													;	\
	/*																														;	\
	 * Set up the system calls stack of the current thread. */											;	\
	/* %reg_sp <- __mm_percpu(__arch_x86_syscall_stack_pointers, __sys_current_cpu->index) */	;	\
	mov	__asm_PERCPU_SYS_STATE(syscall_stack), %reg_sp													;	\
		;																													;	\
	/* Save the pointer to the interrupted context frame */												;	\
	push	__asm_PERCPU_SYS_STATE(scratch_space)																;	\
	/* Store the caller thread's execution context */														;	\
	__arch_x86_asm_push_GPRs_macro																				;	\
	/* Save the active address space pointer (the CR3 register) */										;	\
	mov	%cr3, %reg_di																								;	\
	push	%reg_di																										;	\
		;	\
	/* Load the kernel address space (its CR3 register) if needed */									;	\
	cmp	__sys_kernel_page_tables_physaddr, %reg_di														;	\
	je		1f																												;	\
	mov	(__sys_kernel_page_tables_physaddr), %reg_di														;	\
	mov	%reg_di, %cr3																								;	\
1:	__arch_x86_asm_return_current_cpu_macro(%reg_di)														;	\
	call	__asm_syscall_starting_system_call /* (cpuidx=%reg_di) */									;	\
	__arch_x86_asm_restore_volatile_registers_macro(%reg_sp, 												\
																	(__x86_NR_CALLEE_SAVE_GPRS + 1) *				\
																	 __x86_GPR_SIZE)

#define SYSTEM_CALL_EPILOGUE																							\
		;																														\
	/* External interrupts are maksed here (EFLAGS.IF=0). */												;	\
		;																													;	\
	__arch_x86_asm_return_current_cpu_macro(%reg_di)														;	\
	call	__asm_syscall_ending_system_call /* (cpuidx=%reg_di) */										;	\
	call	__arch_x86_syscall_return_processing																;	\
		;																													;	\
	/* Restore the interrupted address space (load its CR3 register) if needed */					;	\
	pop	%reg_ax																										;	\
	cmp	__sys_kernel_page_tables_physaddr, %reg_ax														;	\
	je		2f																												;	\
	mov	%reg_ax, %cr3																								;	\
2:	/* Restore the interrupted execution context saved on the thread's syscalls stack. */		;	\
	__arch_x86_asm_pop_GPRs_macro																					;	\
	/* Restore the system call caller thread's runtime stack. */										;	\
	pop	%reg_sp																										;	\
	swapgs	/* Restore previous GS_BASE register. */														;	\
	/* Must return to the previous context via either: SYSRET, SYSEXIT or IRET.

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System call interface implementation ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define _SYSCALL_ALIGNMENT	8

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_SYSCALL_entry
 * Description   : Entry point for SYSCALL syscall from userspace (privilege ring 3)
 *******************************************************************************************************/

/*
 * extern void __arch_x86_kernel_SYSCALL_entry (long function, long argument1, long argument2, long argument3,
																long argument4, long argument5, ...);
 */
	.globl __arch_x86_kernel_SYSCALL_entry
	.type __arch_x86_kernel_SYSCALL_entry, @function
	.align _SYSCALL_ALIGNMENT
__arch_x86_kernel_SYSCALL_entry:
/*
 * The parameters passed from the caller (the issuer of the SYSCALL instruction):
 *
 *  @reg_di  = @function   : The service index (function) associated with the system call.
 *  @reg_cx  = @[E/R]IP    : The saved Program Counter where execution should return to).
 *  @reg_r11 = @[E/R]FLAGS : The saved state of the [E/R]FLAGS register.
 *  @reg_sp  = @vargs      : The rest of the arguments (if any) are pushed on the caller's runtime stack.
 *  @reg_si  = @argument1  : The 2nd argument to the system call (value and type depended on @function above).
 *  @reg_dx  = @argument2  : The 3rd argument to the system call (value and type depended on @function above).
 *  @reg_r10 = @argument3  : The 4th argument to the system call (value and type depended on @function above).
 *  @reg_r8  = @argument4  : The 5th argument to the system call (value and type depended on @function above).
 *  @reg_r9  = @argument5  : The 6th argument to the system call (value and type depended on @function above).
 *
 * (See also the userland API for the SYSCALL trap at `architectures/x86/userland/uapi/syscall_[x86_64|i386].S')
 */
	SYSTEM_CALL_PROLOGUE
	/*
	 * Store the system call context saved by the processor of the caller user thread:
	 * The userland %rip is loaded into %rcx and the user %rflags into %r11 by the processor.
	 * The processor already loaded the kernel %cs and %ss, but no other segment or register is.
	 */
	/* Save the [R/E]FLAGS of the user's execution environment */
	push	%reg_r11	/* __x86_SYSCALL_CTXFRM_OFFSET_flags(%reg_sp) */
	/* Save the address of the user's next instruction (the return's target [E/R]IP) */
	push	%reg_cx	/* __x86_SYSCALL_CTXFRM_OFFSET_ip(%reg_sp) */
/*
 * The parameters accepted by the `__arch_x86_kernel_SYSCALL_handler' function call below:
 *
 * On x86-64:
 *  @reg_di = @function : The service index (function) associated with the system call.
 *  @reg_si = @ctx      : The SYSCALL execution context frame (always available regardless of @function above).
 *  @reg_dx = @vargs    : Stack based variable-length arguments list that is highly depended upon @function above.
 *
 * On i386:
 *  @reg_di = @function : The service index (function) associated with the system call.
 *  @reg_si = @ctx      : The SYSCALL execution context frame (always available regardless of @function above).
 *  @reg_dx = @vargs    : Stack based variable-length arguments list that is highly depended upon @function above.
 */
	/* Set up the the system call execution context frame */
	mov	%reg_sp, %reg_si	/* [E/R]SI <- @ctx */
	mov	%reg_r8, __x86_SYSCALL_CTXFRM_cx(%reg_si)	/* Caller's original [E/R]CX */
#ifdef SHUFFLE_ARGUMENTS
	/* Shuffle the SYSCALL handler argument to match the expected C std System-V ABI */
	mov	%reg_r9, __x86_SYSCALL_CTXFRM_r8(%reg_si)	/* R8 <- R9 (the caller's original R8) */
	mov	%reg_r10, __x86_SYSCALL_CTXFRM_r9(%reg_si)	/* R9 <- R10 (the caller's original R9) */
#endif /* SHUFFLE_ARGUMENTS */
	mov	__asm_PERCPU_SYS_STATE(scratch_space), %reg_dx	/* The rest of the arguments are on stack ([E/R]DX <- @vargs) */
	add	$__x86_GPR_SIZE, %reg_dx	/* Skip passed the return address ([E/R]IP) */
	sti
	/* --- Call the (general) system call handler: --- */
	call	__arch_x86_kernel_SYSCALL_handler
	/* Complete the SYSCALL trap and exit back to userland.
	 */
	cli
#ifdef SHUFFLE_ARGUMENTS
	/* Unshuffle the SYSCALL arguments back to their original order. */
	mov	__x86_SYSCALL_CTXFRM_r9(%reg_sp), %reg_ax
	mov	%reg_ax, __x86_SYSCALL_CTXFRM_r10(%reg_sp)	/* the caller's original R10 */
	mov	__x86_SYSCALL_CTXFRM_r8(%reg_sp), %reg_ax
	mov	%reg_ax, __x86_SYSCALL_CTXFRM_r9(%reg_sp)		/* the caller's original R9 */
	mov	__x86_SYSCALL_CTXFRM_cx(%reg_sp), %reg_ax
	mov	%reg_ax, __x86_SYSCALL_CTXFRM_r8(%reg_sp)		/* the caller's original R8 */
#endif /* SHUFFLE_ARGUMENTS */
	pop	(__x86_SYSCALL_CTXFRM_cx - __x86_GPR_SIZE)(%reg_sp)		/* the address of the caller's next instruction ([E/R]IP) */
	pop	(__x86_SYSCALL_CTXFRM_r11 - 2 * __x86_GPR_SIZE)(%reg_sp)	/* the caller's [E/R]FLAGS */
	SYSTEM_CALL_EPILOGUE
	/* Enforce interrupts enabled in userland in all circumstances. */
	or	$__arch_x86_FLAGS_IF, %reg_r11
	sysret

	.size __arch_x86_kernel_SYSCALL_entry, . - __arch_x86_kernel_SYSCALL_entry

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_SYSENTER_entry
 * Description   : Entry point for SYSENTER syscall from userspace (privilege ring 3)
 *******************************************************************************************************/

	.globl __arch_x86_kernel_SYSENTER_entry
	.type __arch_x86_kernel_SYSENTER_entry, @function
	.align _SYSCALL_ALIGNMENT
__arch_x86_kernel_SYSENTER_entry:
	SYSTEM_CALL_PROLOGUE
	sti
	/* --- Call the system call handler: --- */
	call	__arch_x86_kernel_SYSENTER_handler
	/* Complete the SYSCALL trap and exit back to userland.
	 */
	cli
	SYSTEM_CALL_EPILOGUE
	sysexit
	.size __arch_x86_kernel_SYSENTER_entry, . - __arch_x86_kernel_SYSENTER_entry

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
