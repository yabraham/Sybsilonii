
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/interrupts/interrupts_entry.S                                           **
 **  Description: The (assembly) entry point for external interrupts service routines (ISRs).     **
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

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/system.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/segment.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/assembly.h>
#include <architecture/kernel/segments.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

	.extern __sys_kernel_page_tables_physaddr

#if defined __x86_64__
#	define PUSH	pushq
#elif defined __i386__ ││ defined __x86_32__
#	define PUSH	pushl
#else
#	error ERROR: Could not detect the target x86 architecture.
#endif /* __x86_64__ */

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Names : INTERRUPT_PROLOGUE_PREFIX
 * Description    : All registered IRQ handlers have common logic on entry: This is it.
 * -------------------------------------------------------------------------------------------------------
 * Notes          : 1. This constitutes the very initial code of every interrupt handler.
 *                  2. The PUSH [E/R]SP instruction pushes the value of the [R/E]SP register as it
 *                     existed before the instruction (i.e. the original value of the stack pointer).
 *********************************************************************************************************/

#define INTERRUPT_PROLOGUE_PREFIX														\
		;																							\
	/* The CPU pushed an IRET frame into the top of the kernel INT stack	;	\
	 * comprises E/RIP, CS, EFLAGS, E/RSP and SS in that order of the 	;	\
	 * interrupted execution context (the point to return after the		;	\
	 * interrupt has been handled). */												;	\
	/* The runtime stack has been switched by the CPU and so the [E/R]SP	;	\
	 * register points to it. */ 														;	\
	/* External interrupts are maksed here (EFLAGS.IF=0). */					;	\
		;	\
	/* Clear some of EFLAGS status flags */										;	\
	cld							/* clears DF */										;	\
	lea	1, %reg_ax																		;	\
	test	%reg_ax, %reg_ax	/* clears SF, ZF, AF, PF, CF */					;	\
		;	\
	/* Check whether the interrupted context was in userspace... */		;	\
	testb	$__arch_x86_SEGMENT_CPL_MASK,													\
			__x86_IRET_CTXFRM_OFFSET_cs(%reg_sp)									;	\
	jz	1f																						;	\
	/* ... So the previous context was indeed in userspace */				;	\
	swapgs	/* Access the kernel's per-CPU system state descriptor		;	\
				   via the GS_BASE register. */										;	\
		;	\
1:	/* Save (store) the interrupted execution context */						;	\
	__arch_x86_asm_push_GPRs_macro													;	\
	/* Save the active address space pointer (the CR3 register) */			;	\
	mov	%cr3, %reg_di																	;	\
	push	%reg_di																			;	\
	push	%reg_sp	/* Save a pointer to the interrupt context frame */	;	\
	add	$__x86_GPR_SIZE, (%reg_sp)	/* Adjust the pointer (exclude CR3	;	\
													from the context frame)				;	\
		;	\
	/* Load the kernel address space (its CR3 register) if needed */		;	\
	cmp	__sys_kernel_page_tables_physaddr, %reg_di							;	\
	je		2f																					;	\
	mov	(__sys_kernel_page_tables_physaddr), %reg_di							;	\
	mov	%reg_di, %cr3																	;	\
2:

	/*
	 *          Kernel Interrupt (IRQ) Stack:
	 *
	 *                             ____
	 *                    ____    /    \
	 *           .-.     /    \__/      \
	 *           │  \___/                │
	 *           │                       │
	 *           ├───────────────────────┤
	 *           │          SS           │ <────┐
	 *           ├───────────────────────┤      │
	 *           │        [E/R]SP        │ <────│── Interrupted (previous) stack
	 *           ├───────────────────────┤      │
	 *           │        EFLAGS         │      │─> IRET
	 *           ├───────────────────────┤      │   stackframe
	 *           │          CS           │      │
	 *           ├───────────────────────┤      │
	 *           │        [E/R]IP        │ <────┘── IRET
	 *           ├───────────────────────┤          framepointer ([E/R]DI)
	 *           │                       │
	 *           │                       │
	 *           │       Saved GPRs      │ <───┬── [E/R]SI
	 *           │                       │     │
	 *           │                       │     │
	 *           ├───────────────────────┤     │
	 *           │       Saved CR3       │     │
	 *           ├───────────────────────┤     │
	 * TOS ────> │   Saved CTX Pointer   │ ────┘
	 * ([E/R]SP) └───────────────────────┘
	 *
	 */

#define INTERRUPT_PROLOGUE_SUFFIX	\
		;																									\
	pop	%reg_di	/* Get the pointer to the interrupt context frame */

#define SYSTEM_INTERRUPT_PROLOGUE																		\
		;																											\
	push	%reg_sp	/* dummy IRQ vector */															;	\
	INTERRUPT_PROLOGUE_PREFIX																			;	\
	/* Load the current CPU pointer */																;	\
	__arch_x86_asm_return_current_cpu_macro(%reg_di)											;	\
	call	__arch_x86_lapic_EOI_cpu	/* __arch_x86_lapic_EOI_cpu(cpuobj=%reg_di) */	;	\
	INTERRUPT_PROLOGUE_SUFFIX

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Names : SYSTEM_EOI_INTERRUPT_PROLOGUE
 * Description    : All registered IRQ handlers which requires acknowledging the APIC (EOI) have this
 *                  code as their initial handling.
 *******************************************************************************************************/

#define SYSTEM_EOI_INTERRUPT_PROLOGUE	\
	SYSTEM_INTERRUPT_PROLOGUE

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Names : SYSTEM_NO_EOI_INTERRUPT_PROLOGUE
 * Description    : Some IRQ handlers (such as the APIC's Spurious interrupt) do NOT require acknowledging
 *                  the APIC (EOI). They have this code as part of their initial handling.
 **********************************************************************************************************/

#define SYSTEM_NO_EOI_INTERRUPT_PROLOGUE			\
		;														\
	push	%reg_sp	/* dummy IRQ vector */		;	\
	INTERRUPT_PROLOGUE_PREFIX						;	\
	INTERRUPT_PROLOGUE_SUFFIX

#define EXTERNAL_INTERRUPT_PROLOGUE																		\
		;																											\
	INTERRUPT_PROLOGUE_PREFIX																			;	\
	/* Load the current CPU pointer */																;	\
	__arch_x86_asm_return_current_cpu_macro(%reg_di)											;	\
	call	__arch_x86_lapic_EOI_cpu	/* __arch_x86_lapic_EOI_cpu(cpuobj=%reg_di) */	;	\
	INTERRUPT_PROLOGUE_SUFFIX																			;	\
	mov	%reg_di, %reg_si																				;	\
	mov ((__x86_NR_GPRS + 1) * __x86_GPR_SIZE)(%reg_sp), %reg_di

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Names : INTERRUPT_EPILOGUE_PREFIX
 * Description    : All registered IRQ handlers have common logic on exit: This is it.
 *********************************************************************************************************/

#define INTERRUPT_EPILOGUE_PREFIX																			\
		;																												\
	/* Call scheduler handlers and other post-interrupt processing */							;	\
	call	__arch_x86_interrupt_return_processing														;	\
		;	\
	/* Restore the interrupted address space (load its CR3 register) if needed */			;	\
	pop	%reg_ax																								;	\
	cmp	__sys_kernel_page_tables_physaddr, %reg_ax												;	\
	je		3f																										;	\
	mov	%reg_ax, %cr3																						;	\
		;	\
3:	__arch_x86_asm_pop_GPRs_macro																			;	\
	add	$__x86_GPR_SIZE, %reg_sp /* discard the IRQ vector number or dummy */			;	\
		;	\
	/* Finish interrupt processing (return from interrupt): */									;	\
	/* On entering the interrupt vector, the CPU pushed an IRET frame into the top of	;	\
	 * the stack comprises the E/RIP, CS, EFLAGS, E/RSP and SS in that order of the 		;	\
	 * interrupted execution context (thread).														;	\
	 * The following IRET restores those registers and return back to the interruped		;	\
	 * thread. */																								;	\
	/* Check whether returning to userspace... */													;	\
	testb	$__arch_x86_SEGMENT_CPL_MASK, __x86_IRET_CTXFRM_OFFSET_cs(%reg_sp)				;	\
	jz	4f																											;	\
	/* ... So returning back to userspace it is */													;	\
	swapgs	/* Restore the interrupted context's GS_BASE register. */						;	\
	/* Enforce interrupts enabled in all circumstances */											;	\
4:	orl	$__arch_x86_FLAGS_IF, __x86_IRET_CTXFRM_OFFSET_flags(%reg_sp)						;	\
	iret

#define INTERRUPT_EPILOGUE_SUFFIX

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Names : SYSTEM_INTERRUPT_EPILOGUE
 * Description    : This are the handlers' common code on exit.
 * Notes          : This constitutes the last code of every interrupt handler, just before IRET.
 *********************************************************************************************************/

#define SYSTEM_INTERRUPT_EPILOGUE				\
	INTERRUPT_EPILOGUE_PREFIX					;	\
	INTERRUPT_EPILOGUE_SUFFIX

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Names : EXTERNAL_INTERRUPT_EPILOGUE
 * Description    : This are the handlers' common code on exit.
 * Notes          : This constitutes the last code of every interrupt handler, just before IRET.
 *********************************************************************************************************/

#define EXTERNAL_INTERRUPT_EPILOGUE				\
	cli												;	\
	INTERRUPT_EPILOGUE_PREFIX					;	\
	INTERRUPT_EPILOGUE_SUFFIX

	.extern __arch_x86_interrupt_return_processing
	.extern __arch_x86_lapic_EOI_cpu

#define _INTERRUPT_ALIGNMENT 8

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                             //
 //   _                                                                                _      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ System-level Interrupts Service Routines (ISRs) Implementation ░░░▒▒▓█  |                       //
 //  V                                                                                  V     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

	.extern __arch_x86_kernel_System_IRQ_lapic_Timer
	.extern __arch_x86_kernel_System_IRQ_lapic_Error
	.extern __arch_x86_kernel_System_IRQ_lapic_Spurious

	.section .text, "ax", @progbits

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_System_IRQ_lapic_Timer
 * Description   : This is the architecture defined system timer (IRQ0) provided by the local APIC.
 *******************************************************************************************************/

	.globl __arch_x86_kernel_System_IRQ_lapic_Timer_entry
	.type __arch_x86_kernel_System_IRQ_lapic_Timer_entry, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_kernel_System_IRQ_lapic_Timer_entry:
	SYSTEM_INTERRUPT_PROLOGUE
	call	__arch_x86_kernel_System_IRQ_lapic_Timer
	SYSTEM_INTERRUPT_EPILOGUE
	.size __arch_x86_kernel_System_IRQ_lapic_Timer_entry, . - __arch_x86_kernel_System_IRQ_lapic_Timer_entry

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_System_IRQ_lapic_Error
 * Description   : This is the architecture-defined IRQ error interrupt provided by the local APIC.
 *******************************************************************************************************/

	.globl __arch_x86_kernel_System_IRQ_lapic_Error_entry
	.type __arch_x86_kernel_System_IRQ_lapic_Error_entry, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_kernel_System_IRQ_lapic_Error_entry:
	SYSTEM_INTERRUPT_PROLOGUE
	call	__arch_x86_kernel_System_IRQ_lapic_Error
	SYSTEM_INTERRUPT_EPILOGUE
	.size __arch_x86_kernel_System_IRQ_lapic_Error_entry, . - __arch_x86_kernel_System_IRQ_lapic_Error_entry

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_kernel_System_IRQ_lapic_Spurious
 * Description   : This is the architecture-defined spurious IRQ interrupt provided by the local APIC.
 * NOTE          : Spurious interrupts generated by the local APIC do not end with EOI.
 *******************************************************************************************************/

	.globl __arch_x86_kernel_System_IRQ_lapic_Spurious_entry
	.type __arch_x86_kernel_System_IRQ_lapic_Spurious_entry, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_kernel_System_IRQ_lapic_Spurious_entry:
	/* "A spurious vector ISR does not do an EOI."
	 * (See section 10.9 (SPURIOUS INTERRUPT) in Intel 64 and IA-32 Architecture Software Developer Manual Volume 3)" */
	SYSTEM_NO_EOI_INTERRUPT_PROLOGUE
	call	__arch_x86_kernel_System_IRQ_lapic_Spurious
	SYSTEM_INTERRUPT_EPILOGUE
	.size __arch_x86_kernel_System_IRQ_lapic_Spurious_entry, . - __arch_x86_kernel_System_IRQ_lapic_Spurious_entry

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                             //
 //   _                                                                            _          ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ External Interrupts Service Routines (ISRs) Implementation ░░░▒▒▓█  |                           //
 //  V                                                                              V         ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                             //
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

	.extern __arch_x86_External_IRQ_General_Interrupt_handler
	.extern __arch_x86_External_IRQ_Spurious_Interrupt_handler
	.extern __arch_x86_External_IRQ_Inactive_Interrupt_handler

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_External_IRQ_General_Interrupt_handler_entry
 * Description   : Entry point for all general IRQs' interrupt handling functions (ISRs).
 *******************************************************************************************************/

	.globl __arch_x86_External_IRQ_General_Interrupt_handler_entry
	.type __arch_x86_External_IRQ_General_Interrupt_handler_entry, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_External_IRQ_General_Interrupt_handler_entry:
	EXTERNAL_INTERRUPT_PROLOGUE
	call	__arch_x86_External_IRQ_General_Interrupt_handler
	EXTERNAL_INTERRUPT_EPILOGUE
	.size __arch_x86_External_IRQ_General_Interrupt_handler_entry, . - __arch_x86_External_IRQ_General_Interrupt_handler_entry

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_External_IRQ_Spurious_Interrupt_handler_entry
 * Description   : Entry point for all general IRQs' interrupt handling functions (ISRs).
 *******************************************************************************************************/

	.globl __arch_x86_External_IRQ_Spurious_Interrupt_handler_entry
	.type __arch_x86_External_IRQ_Spurious_Interrupt_handler_entry, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_External_IRQ_Spurious_Interrupt_handler_entry:
	EXTERNAL_INTERRUPT_PROLOGUE
	call	__arch_x86_External_IRQ_Spurious_Interrupt_handler
	EXTERNAL_INTERRUPT_EPILOGUE
	.size __arch_x86_External_IRQ_Spurious_Interrupt_handler_entry, . - __arch_x86_External_IRQ_Spurious_Interrupt_handler_entry

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __arch_x86_External_IRQ_Inactive_Interrupt_handler_entry
 * Description   : Entry point for interrupts which do not have a handler associated with them yet (e.g.
 *                 because no driver has register any of them yet) or otherwise unsupported interrupts.
 *********************************************************************************************************/

	.globl __arch_x86_External_IRQ_Inactive_Interrupt_handler_entry
	.type __arch_x86_External_IRQ_Inactive_Interrupt_handler_entry, @function
	.align _INTERRUPT_ALIGNMENT
__arch_x86_External_IRQ_Inactive_Interrupt_handler_entry:
	EXTERNAL_INTERRUPT_PROLOGUE
	call	__arch_x86_External_IRQ_Inactive_Interrupt_handler
	EXTERNAL_INTERRUPT_EPILOGUE
	.size __arch_x86_External_IRQ_Inactive_Interrupt_handler_entry, . - __arch_x86_External_IRQ_Inactive_Interrupt_handler_entry

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
