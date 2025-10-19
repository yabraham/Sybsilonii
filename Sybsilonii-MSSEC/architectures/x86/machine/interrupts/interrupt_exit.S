
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/interrupts/interrupts_exit.S                                            **
 **  Description: The (assembly) exit point for external interrupts service routines (ISRs).      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Interrupt Descriptor Table (IDT) to be able to respond to       **
 **  external interrupts.                                                                         **
 **                                                                                               **
 **  The interrupt descriptor table (IDT) associates each exception or interrupt vector with a    **
 **  gate descriptor for the procedure or task used to service the associated exception or        **
 **  interrupt. Like the GDT and LDTs, the IDT is an array of 8-byte descriptors (in protected    **
 **  mode). Unlike the GDT, the first entry of the IDT may contain a descriptor. To form an index **
 **  into the IDT, the processor scales the exception or interrupt vector by eight (the number of **
 **  bytes in a gate descriptor). Because there are only 256 interrupt or exception vectors, the  **
 **  IDT need not contain more than 256 descriptors. It can contain fewer than 256 descriptors,   **
 **  because descriptors are required only for the interrupt and exception vectors that may       **
 **  occur. All empty descriptor slots in the IDT should have the present flag for the descriptor **
 **  set to 0.                                                                                    **
 **                                                                                               **
 **  The interrupts and exceptions are prioritized according to the table:                        **
 **                                                                                               **
 **              +----------------------------------------------------------------+               **
 **              |              |                                                 |               **
 **              |   Priority   | Description                                     |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Hardware Reset and Machine Checks               |               **
 **              |     1        | - RESET                                         |               **
 **              |              | - Machine Check                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Trap on Task Switch                             |               **
 **              |     2        | - T flag in TSS is set                          |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | External Hardware Interventions                 |               **
 **              |              | - FLUSH                                         |               **
 **              |     3        | - STOPCLK                                       |               **
 **              |              | - SMI                                           |               **
 **              |              | - INIT                                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Traps on the Previous Instruction               |               **
 **              |     4        | - Breakpoints                                   |               **
 **              |              | - Debug Trap Exceptions                         |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     5        | Nonmaskable Interrupts                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     6        | Maskable Hardware Interrupts                    |               **
 **              +--------------+-------------------------------------------------+               **
 **              |     7        | Code Breakpoint Fault                           |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Fetching Next Instruction           |               **
 **              |     8        | Code-Segment Limit Violation                    |               **
 **              |              | Code Page Fault                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Decoding the Next Instruction       |               **
 **              |     9        | Instruction length > 15 bytes                   |               **
 **              |              | Invalid Opcode                                  |               **
 **              |              | Coprocessor Not Available                       |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults on Executing an Instruction              |               **
 **              |              | Overflow                                        |               **
 **              |              | Bound error                                     |               **
 **              |              | Invalid TSS                                     |               **
 **              |              | Segment Not Present                             |               **
 **              |     10       | Stack fault                                     |               **
 **              |              | General Protection                              |               **
 **              |              | Data Page Fault                                 |               **
 **              |              | Alignment Check                                 |               **
 **              |              | x87 FPU Floating-point exception                |               **
 **              |              | SIMD floating-point exception                   |               **
 **              |              | Virtualization exception                        |               **
 **              +--------------+-------------------------------------------------+               **
 **                                                                                               **
 **  The base addresses of the IDT should be aligned on an 8-byte boundary to maximize            **
 **  performance of cache line fills. The limit value is expressed in bytes and is added to the   **
 **  base address to get the address of the last valid byte. A limit value of 0 results in        **
 **  exactly 1 valid byte. Because IDT entries are always eight bytes long, the limit should      **
 **  always be one less than an integral multiple of eight (that is, 8N - 1).                     **
 **  The IDT may reside anywhere in the linear address space. As shown in Figure 6-1, the         **
 **  processor locates the IDT using the IDTR register. This register holds both a 32-bit base    **
 **  address and 16-bit limit for the IDT.                                                        **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/system.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/assembly.h>
#include <architecture/system/parameters.h>
#include <architecture/machine/cpu.h>
#include <context-switch.h>

/* ---------------------------------------------------------------------------------------------------- */

#define _INTERRUPT_ALIGNMENT 8

	.extern __sys_Scheduling_return_next_thread
	.extern __arch_x86_context_switch_from_interrupt

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                             //
 //   _                                                                      _                ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System-level Interrupts Service Routines (ISRs) Exit ░░░▒▒▓█  |                                 //
 //  V                                                                        V               ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

	.section .text, "ax", @progbits

/*
 * extern void __arch_x86_interrupt_return_processing (void)
 */
	.globl __arch_x86_interrupt_return_processing
	.type __arch_x86_interrupt_return_processing, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_interrupt_return_processing:
	/* Assuming reg_gs has been set up in the interrupt entry by the 'swapgs' instruction. */
	/* Query the scheduler for any pending rescheduling... */
1:	sub	$__CTXSWT_PARAMS_BLK_size, %reg_sp	/* allocate on-stack memory for the output of `__sys_Scheduling_return_next_thread' */
	__arch_x86_asm_return_current_cpu_macro(%reg_di)
	mov	%reg_sp, %reg_si
	/* __sys_Scheduling_return_next_thread (cpu_t* cpu, __context_switch_parameters_block_t* out_ctx) */
	/* %{e|r}di = @cpu (input)
	 * %{e|r}si = @out_ctx (output) */
	call	__sys_Scheduling_return_next_thread
	test	%reg_ax, %reg_ax
	jz		2f
	/* ... Scheduling is pending so need to switch to the thread that the scheduler has picked. */
/*
 * Parameters for calling __arch_x86_context_switch() below (__CTXSWT_PARAMS_BLK_*):
 *  %{e|r}di: @new_thread:        Pointer to the new thread to switch to.
 *  %{e|r}si: @active_thread:     Pointer to the active thread to switch away from (usually `__sys_current_thread').
 *  %{e|r}dx: @new_thread_ctx:    Pointer to the machine execution context of the new thread.
 *  %{e|r}cx: @active_thread_ctx: Pointer to the machine execution context of the active thread.
 */
	mov	__CTXSWT_PARAMS_BLK_OFFSET_switchto_thread(%reg_sp),		%reg_di
	mov	__CTXSWT_PARAMS_BLK_OFFSET_active_thread(%reg_sp),			%reg_si
	mov	__CTXSWT_PARAMS_BLK_OFFSET_switchto_thread_ctx(%reg_sp),	%reg_dx
	mov	__CTXSWT_PARAMS_BLK_OFFSET_active_thread_ctx(%reg_sp),	%reg_cx
	/* Copy the Saved GPRs into the active thread's saved execution context. */
	__arch_x86_asm_copy_GPRs_to_machine_ctx_macro(%reg_sp, (__CTXSWT_PARAMS_BLK_size				\
																	+ 2 * __x86_GPR_SIZE), %reg_cx, %reg_ax)
	/*
	 *              Kernel INTR Stack:
	 *                                                               ^^^
	 *                             ____                              |||
	 *                    ____    /    \                   [...High Addresses...]
	 *           .-.     /    \__/      \
	 *           │  \___/                │
	 *           │                       │
	 *           ├───────────────────────┤
	 *           │          SS           │ <────┐
	 *           ├───────────────────────┤      │
	 *           │        [E/R]SP        │      │
	 *           ├───────────────────────┤      │
	 *           │        EFLAGS         │      │─> IRET stackframe
	 *           ├───────────────────────┤      │
	 *           │          CS           │      │
	 *           ├───────────────────────┤      │
	 *           │        [E/R]IP        │ <────┘── IRET framepointer
	 *           ├───────────────────────┤
	 *           │  Saved INTR Vector #  │
	 * TOS ────> ├───────────────────────┤
	 * ([E/R]SP) │                       │
	 *           │                       │
	 *           │       Saved GPRs      │
	 *           │                       │
	 *           │                       │
	 *           ├───────────────────────┤
	 *           │       Saved CR3       │
	 *           ├───────────────────────┤
	 *           │  CALL Return Address  │
	 *           ├───────────────────────┤ <────────┐
	 *           │  switchto_thread_ctx  │  [E/R]DX │
	 *           ├───────────────────────┤          │
	 *           │    switchto_thread    │  [E/R]DI │
	 *           ├───────────────────────┤          │─> CTX Switch Params Blk
	 *           │   active_thread_ctx   │  [E/R]CX │   (4 pointers ─ 16/32 bytes on i386/x86─64)
	 *           ├───────────────────────┤          │
	 *           │     active_thread     │  [E/R]SI │
	 *   BOS ──> └───────────────────────┘ <────────┘      [...Low Addresses...]
	 *                                                              |||
	 *                                                              VVV
	 */
	mov	(__CTXSWT_PARAMS_BLK_size + 1 * __x86_GPR_SIZE)(%reg_sp), %reg_ax
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr3(%reg_cx)
	/* Restore the original (processor pushed) IRET stackframe (see diagram above) */
	add	$(__CTXSWT_PARAMS_BLK_size + (2 + __x86_NR_GPRS + 1) * __x86_GPR_SIZE), %reg_sp
	/*
	 * PERFORM THE SWITCH: */
	jmp	__arch_x86_context_switch_from_interrupt /* (%reg_di, %reg_si, %reg_dx, %reg_cx) */
	ud2
	/*
	 * ... No rescheduling is pending so just IRET back to the interrupted thread
	 * (return to the interrupt entry code that will issue the `IRET' instruction.) */
2: add	$__CTXSWT_PARAMS_BLK_size, %reg_sp	/* deallocate the on-stack memory taken by the output of `__sys_Scheduling_return_next_thread' */
	ret
	.size __arch_x86_interrupt_return_processing, . - __arch_x86_interrupt_return_processing

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
