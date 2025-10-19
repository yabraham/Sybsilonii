
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/drivercall/drivercall_entry.S                                           **
 **  Description: The (assembly) entry point for the driver call mechanism                        **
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
#include <architecture/machine/drivercall/drivercall_handling.h>
#include <architecture/kernel/segments.h>
#include <architecture/system/parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

	.extern __arch_x86_kernel_drivercall_handler
	.extern __arch_x86_drivercall_return_processing
	.extern __sys_kernel_page_tables_physaddr
	.extern __asm_syscall_starting_system_call
	.extern __asm_syscall_ending_system_call

	.section .text, "ax", @progbits

#if defined __x86_64__
#	define PUSH	pushq
#	define OR	orq
#elif defined __i386__ ││ defined __x86_32__
#	define PUSH	pushl
#	define OR	orl
#else
#	error ERROR: Could not detect the target x86 architecture.
#endif /* __x86_64__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Driver call interface implementation ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define _DRIVERCALL_ALIGNMENT	8

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_drivercall_entry
 * Description   : Entry point for drivercall from driverland (privilege ring 3)
 *******************************************************************************************************/

/*
 * extern void __arch_x86_kernel_drivercall_entry (long function, long argument1, long argument2, long argument3,
																	long argument4, long argument5, ...);
 */
	.globl __arch_x86_kernel_drivercall_entry
	.type __arch_x86_kernel_drivercall_entry, @function
	.align _DRIVERCALL_ALIGNMENT
__arch_x86_kernel_drivercall_entry:
/*
 * The parameters passed from the caller driver (the issuer of the INT instruction):
 *
 * On x86-64:
 *  @rdi = @function  : The service index (function) associated with the driver call.
 *  @rsi = @argument1 : The 2nd argument to the driver call (value and type depended on @function above).
 *  @rdx = @argument2 : The 3rd argument to the driver call (value and type depended on @function above).
 *  @r10 = @argument3 : The 4th argument to the driver call (value and type depended on @function above).
 *  @r8  = @argument4 : The 5th argument to the driver call (value and type depended on @function above).
 *  @r9  = @argument5 : The 6th argument to the driver call (value and type depended on @function above).
 *  @rsp = @vargs     : The rest of the arguments (if any) are pushed on the caller driver's runtime stack.
 *
 * On i386:
 *  @edi = @function  : The service index (function) associated with the driver call.
 *  @esi = @argument1 : The 2nd argument to the driver call (value and type depended on @function above).
 *  @edx = @argument2 : The 3rd argument to the driver call (value and type depended on @function above).
 *  @esp = @vargs     : The rest of the arguments (if any) are pushed on the caller driver's runtime stack.
 *
 * (See also the driver API for the drivercall trap at `architectures/x86/driverland/api/drivercall.S')
 */
	/* External interrupts are maksed here (EFLAGS.IF=0). */
	/* Set up a "clean" kernel environment independant of the previous one. */
	cld							/* clears DF */
	lea	1, %reg_ax
	test	%reg_ax, %reg_ax	/* clears SF, ZF, AF, PF, CF */
	/* Store the driver thread's execution context */
	__arch_x86_asm_push_GPRs_macro
	/* Save the active address space pointer (the CR3 register) */
	mov	%cr3, %reg_di
	push	%reg_di
	/* Load the kernel address space (its CR3 register) if needed */
	cmp	__sys_kernel_page_tables_physaddr, %reg_di
	je		1f
	mov	(__sys_kernel_page_tables_physaddr), %reg_di
	mov	%reg_di, %cr3
1:	__arch_x86_asm_return_current_cpu_macro(%reg_di)
	call	__asm_syscall_starting_system_call /* (cpuidx=%reg_di) */
	/* Set up a clean function context independant from the caller's. */
	xor	%reg_ax, %reg_ax
	xor	%reg_cx, %reg_cx
#ifdef __x86_64__
	xor	%reg_r8, %reg_r8
	xor	%reg_r9, %reg_r9
	xor	%reg_r10, %reg_r10
	xor	%reg_r11, %reg_r11
	xor	%reg_r12, %reg_r12
	xor	%reg_r13, %reg_r13
	xor	%reg_r14, %reg_r14
	xor	%reg_r15, %reg_r15
#endif
	xor	%reg_bx, %reg_bx
	xor	%reg_bp, %reg_bp
/*
 * The parameters accepted by the `__arch_x86_kernel_drivercall_handler' function call below:
 *
 *  @reg_di = @function : The service index (function) associated with the system call.
 *  @reg_si = @ctx      : The SYSCALL execution context frame (always available regardless of @function above).
 *  @reg_dx = @vargs    : Stack based variable-length arguments list that is highly depended upon @function above.
 */
	/* Set up the the driver call execution context frame */
	mov	%reg_sp, %reg_si	/* [E/R]SI <- @ctx */
	mov	__x86_DRIVERCALL_CTXFRM_function(%reg_sp), %reg_di		/* [E/R]DI <- drivercall_function */
	mov	__x86_DRIVERCALL_CTXFRM_OFFSET_sp(%reg_sp), %reg_dx	/* [E/R]DX <- (&IRET_frame)->sp */
	add	$__x86_GPR_SIZE, %reg_dx	/* Skip passed the return address ([E/R]IP) */
	sti
	/* --- Call the (general) driver call handler: --- */
	call	__arch_x86_kernel_drivercall_handler
	cli
	__arch_x86_asm_return_current_cpu_macro(%reg_di)
	call	__asm_syscall_ending_system_call /* (cpuidx=%reg_di) */
	call	__arch_x86_drivercall_return_processing
	/* Restore the interrupted address space (load its CR3 register) if needed */
	pop	%reg_ax
	cmp	__sys_kernel_page_tables_physaddr, %reg_ax
	je		2f
	mov	%reg_ax, %cr3
2:	/* Restore the interrupted execution context saved on the thread's drivercall stack. */
	__arch_x86_asm_pop_GPRs_macro
	/* Enforce interrupts enabled in all circumstances. */
	OR	$__arch_x86_FLAGS_IF, __x86_IRET_CTXFRM_OFFSET_flags(%reg_sp)
	iret

	.size __arch_x86_kernel_drivercall_entry, . - __arch_x86_kernel_drivercall_entry

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
