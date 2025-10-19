
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/exceptions/exception_entry.S                                            **
 **  Description: This is the (assembly) kernel's exception handlers entry point.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Interrupt Descriptor Table (IDT) to be able to respond to       **
 **  exception, faults, aborts, traps and external interrupts.                                    **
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
 **  The following summarizes the possible exceptions on the x86/x86-64 architectures:            **
 **                                                                                               **
 **  VEC | Mnemonic | Description     | Type       | ECode | Source                               **
 **  ----+----------+-----------------+------------+-------+------------------------------------- **
 **   0  | #DE      | Divide Error    | Fault      | No    | DIV and IDIV instructions.           **
 **   1  | #DB      | Debug Exception | Fault/Trap | No    | Instruction/data/I/O breakpoints;    **
 **      |          |                 |            |       | single-step; and others.             **
 **   2  |   -      | NMI Interrupt   | Interrupt  | No    | Nonmaskable external interrupt.      **
 **   3  | #BP      | Breakpoint      | Trap       | No    | INT 3 instruction.                   **
 **   4  | #OF      | Overflow        | Trap       | No    | INTO instruction.                    **
 **   5  | #BR      | BOUND Range     | Fault      | No    | BOUND instruction.                   **
 **      |          | Exceeded        |            |       |                                      **
 **   6  | #UD      | Invalid Opcode  | Fault      | No    | UD2 instruction or reserved opcode.  **
 **      |          | Undefined Opcode|            |       |                                      **
 **   7  | #NM      | Device Not Ava- | Fault      | No    | Floating-Point or WAIT/FWAIT         **
 **      |          | ilable (No Math |            |       | instructions.                        **
 **      |          | Coprocessor)    |            |       |                                      **
 **   8  | #DF      | Double Fault    | Abort      | Yes   | Any instruction that can generate an **
 **      |          |                 |            | (zero)| exception, an NMI, or an INTR.       **
 **   9  | Coprocessor Segment Overrun| Fault      | No    | Floating-point instruction.          **
 **      | (reserved)                 |            |       |                                      **
 **   10 | #TS      | Invalid TSS     | Fault      | Yes   | Task switch or TSS access.           **
 **   11 | #NP      | Segment Not     | Fault      | Yes   | Loading segment registers or         **
 **      |          | Present         |            |       | accessing system segments.           **
 **   12 | #SS      | Stack-Segment   | Fault      | Yes   | Stack operations and SS register     **
 **      |          | Fault           |            |       | loads.                               **
 **   13 | #GP      | General         | Fault      | Yes   | Any memory reference and other       **
 **      |          | Protection      |            |       | protection checks.                   **
 **   14 | #PF      | Page Fault      | Fault      | Yes   | Any memory reference.                **
 **   16 | #MF      | x87 FPU         | Fault      | No    | x87 FPU floating-point or WAIT/FWAIT **
 **      |          | Floating-Point  |            |       | instruction.                         **
 **      |          | (Math Fault)    |            |       |                                      **
 **   17 | #AC      | Alignment Check | Fault      | Yes   | Any data reference in memory.        **
 **      |          |                 |            | (Zero)|                                      **
 **   18 | #MC      | Machine Check   | Abort      | No    | Error codes (if any) and source are  **
 **   19 | #XM      | SIMD Floating-  | Fault      | No    | model dependent SSE/SSE2/SSE3        **
 **      |          | Point Exception |            |       | floating-point instructions.         **
 **   20 | #VE      | Virtualization  | Fault      | No    | EPT violations.                      **
 **      |          | Exception       |            |       |                                      **
 **   21 | #CP      | Control-Flow    | Fault      | Yes   | Violation of the control flow        **
 **      |          | Protection      |            |       | enforcement technology constraints.  **
 **  -------------------------------------------------------------------------------------------- **
 **                                                                                               **
 **  The interrupts and exceptions are prioritized according to the table:                        **
 **                                                                                               **
 **              +----------------------------------------------------------------+               **
 **              |              |                                                 |               **
 **              |   Priority   | Description                                     |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Hardware Reset and Machine Checks               |               **
 **              |      1       | - RESET                                         |               **
 **              |              | - Machine Check                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Trap on Task Switch                             |               **
 **              |      2       | - T flag in TSS is set                          |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | External Hardware Interventions                 |               **
 **              |              | - FLUSH                                         |               **
 **              |      3       | - STOPCLK                                       |               **
 **              |              | - SMI                                           |               **
 **              |              | - INIT                                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Traps on the Previous Instruction               |               **
 **              |      4       | - Breakpoints                                   |               **
 **              |              | - Debug Trap Exceptions                         |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      5       | Nonmaskable Interrupts                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      6       | Maskable Hardware Interrupts                    |               **
 **              +--------------+-------------------------------------------------+               **
 **              |      7       | Code Breakpoint Fault                           |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Fetching Next Instruction           |               **
 **              |      8       | Code-Segment Limit Violation                    |               **
 **              |              | Code Page Fault                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Decoding the Next Instruction       |               **
 **              |              | Instruction length > 15 bytes                   |               **
 **              |      9       | Invalid Opcode                                  |               **
 **              |              | Coprocessor Not Available                       |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults on Executing an Instruction              |               **
 **              |              | Overflow                                        |               **
 **              |              | Bound error                                     |               **
 **              |              | Invalid TSS                                     |               **
 **              |              | Segment Not Present                             |               **
 **              |      10      | Stack fault                                     |               **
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
 * Rreg_distribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Rreg_distributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Rreg_distributions in binary form must reproduce the above copyright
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
#include <architecture/assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/system.h>
#include <architecture/machine/segment.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/machine/assembly.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

	.extern __arch_x86_kernel_Exception_trapfault_DE_DivideError
	.extern __arch_x86_kernel_Exception_trap_DB_Debug
	.extern __arch_x86_kernel_Exception_NMI
	.extern __arch_x86_kernel_Exception_trap_BP_Breakpoint
	.extern __arch_x86_kernel_Exception_trap_OF_Overflow
	.extern __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded
	.extern __arch_x86_kernel_Exception_fault_UD_InvalidOpcode
	.extern __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable
	.extern __arch_x86_kernel_Exception_abort_DF_DoubleFault
	.extern __arch_x86_kernel_Exception_abort_CoprocessorError
	.extern __arch_x86_kernel_Exception_fault_TS_InvalidTSS
	.extern __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent
	.extern __arch_x86_kernel_Exception_fault_SS_StackFault
	.extern __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault
	.extern __arch_x86_kernel_Exception_fault_PF_PageFault
	.extern __arch_x86_kernel_Exception_fault_MF_FPUError
	.extern __arch_x86_kernel_Exception_fault_AC_AlignmentCheck
	.extern __arch_x86_kernel_Exception_abort_MC_MachineCheck
	.extern __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint
	.extern __arch_x86_kernel_Exception_fault_VE_Virtualization
	.extern __sys_kernel_page_tables_physaddr

/*
 *              x86-32 (i386)               x86-64 (IA32e/AMD-64)
 *      ___________________________      ___________________________
 *     |                           |    |                           |
 *     |            ...            |    |            ...            |
 *      ___________________________      ___________________________
 *     |                           |    |                           |
 * +20 |    Stack Segment (SS)     |    |    Stack Segment (SS)     | +40
 *     |___________________________|    |___________________________|
 *     |                           |    |                           |
 * +16 |    Stack Pointer (ESP)    |    |     Stack Pointer (RSP)   | +32
 *     |___________________________|    |___________________________|
 *     |                           |    |                           |
 * +12 |      Flags (EFLAGS)       |    |      Flags (RFLAGS)       | +24
 *     |___________________________|    |___________________________|
 *     |                           |    |                           |
 *  +8 |     Code Segment (CS)     |    |     Code Segment (CS)     | +16
 *     |___________________________|    |___________________________|
 *     |                           |    |                           |
 *  +4 | Instruction Pointer (EIP) |    | Instruction Pointer (RIP) | +8
 *     |___________________________|    |___________________________|
 *     |                           |    |                           |
 *     |        Error Code         |    |       Error Code          | +__x86_EXCPTCTX_size + 8(on i386)/16(on 64)
 *     |___________________________|    |___________________________| <--- Stack Pointer (SP) after transfer to handler
 *     |                           |    |                           |
 *     |    Stack Pointer (ESP)    |    |    Stack Pointer (RSP)    |
 *     |___________________________|    |___________________________|
 *     |                           |    |                           |
 *     |            EDI            |    |           RDI             |
 *     |___________________________|    |___________________________| +__x86_EXCPTCTX_size
 *     |                           |    |                           |
 *     |                           |    |                           |
 *     |                           |    |                           |
 *     |    __x86_EXCPTCTX_size    |    |                           |
 *     |                           |    |                           |
 *     |                           |    |   __x86_EXCPTCTX_size     |
 *     |___________________________| 0  |                           |
 *                                   ^  |                           |
 *                                   |  |                           |
 *                                   |  |                           |
 *                                   |  |___________________________|	0 <--- Stack Pointer (SP) after transfer to C handler
 *                                    \______________________________________/
 *
 */

/*
 * Macros for exception entry, call to handler, and exit.
 */

#ifdef __x86_64__
#	define PUSH_X86_64_R8_to_R11_CALLER_SAVE_REIGSTERS				\
	push	%reg_r8		/* save caller-save register */			;	\
	push	%reg_r9		/* save caller-save register */			;	\
	push	%reg_r10		/* save caller-save register */			;	\
	push	%reg_r11		/* save caller-save register */
#else
#	define PUSH_X86_64_R8_to_R11_CALLER_SAVE_REIGSTERS
#endif /* __x86_64__ */

#ifdef __x86_64__
#	define POP_X86_64_R8_to_R11_CALLER_SAVE_REIGSTERS				\
	push	%reg_r11		/* restore caller-save register */		;	\
	push	%reg_r10		/* restore caller-save register */		;	\
	push	%reg_r9		/* restore caller-save register */		;	\
	push	%reg_r8		/* restore caller-save register */
#else
#	define POP_X86_64_R8_to_R11_CALLER_SAVE_REIGSTERS
#endif /* __x86_64__ */

#define MACHINE_EXCEPTION_PROLOGUE_PREFIX																		\
		;																													\
	cld																												;	\
	/* Check whether the faulting context was in userspace... */									;	\
	testb	$__arch_x86_SEGMENT_CPL_MASK, __x86_IRET_CTXFRM_OFFSET_cs(%reg_sp)					;	\
	jz	1f																												;	\
	/* ... So the previous context was indeed in userspace */										;	\
1:	swapgs	/* Access the kernel's per-CPU system parameters block								;	\
				   (via the GS_BASE register. */																;	\
		;	\
	push	%reg_sp																									;	\
	push	%reg_di																									;	\
	sub	$__x86_EXCPTCTX_size, %reg_sp																		;	\
	mov	%reg_sp, %reg_di																						;	\
	/* Save caller-save registers */																			;	\
	push	%reg_di	/* save caller-save register */														;	\
	push	%reg_si	/* save caller-save register */														;	\
	push	%reg_ax	/* save caller-save register */														;	\
	push	%reg_cx	/* save caller-save register */														;	\
	push	%reg_dx	/* save caller-save register */														;	\
	/* Save the faulting address space */																	;	\
	/* CR3 points to the physical address of the page mapping structure */						;	\
	mov	%cr3, %reg_dx																							;	\
	push	%reg_dx	/* push CR3 */																				;	\
	/* Restore the kernel address space (load its page tables) */									;	\
	mov	(__sys_kernel_page_tables_physaddr), %reg_dx													;	\
	mov	%reg_dx, %cr3																							;	\
	mov	__x86_register_size(%reg_sp), %reg_dx															;	\
	/* Save the current execution context */																;	\
	call	__arch_x86_save_exception_context																;	\
	/* Save the faulting address space (continue) */													;	\
	pop	%reg_ax	/* pop the saved CR3 (saved above) */												;	\
	mov	%reg_ax, __x86_CTXFRM_OFFSET_cr3(%reg_di)		/* ctx->cr3 <- %CR3 */					;	\
	/* Restore the caller-save registers */																;	\
	pop	%reg_dx	/* restore caller-save register */													;	\
	pop	%reg_cx	/*	restore caller-save register */													;	\
	pop	%reg_ax	/*	restore caller-save register */													;	\
	pop	%reg_si	/*	restore caller-save register */													;	\
	pop	%reg_di	/*	restore caller-save register */													;	\
	mov	__x86_EXCPTCTX_size(%reg_sp), %reg_ax															;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_di)(%reg_di)	;	\
	mov	(__x86_EXCPTCTX_size + __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_sp)(%reg_di)	;	\
	__arch_x86_asm_return_current_cpu_macro(%reg_ax)													;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_cpu + __x86_CTXFRM_OFFSET_sp)(%reg_di)

#define MACHINE_EXCEPTION_PROLOGUE																					\
		;																														\
	MACHINE_EXCEPTION_PROLOGUE_PREFIX																			;	\
	mov	(__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ax)(%reg_di), %reg_ax

#define MACHINE_EXCEPTION_SAVED_PC_PROLOGUE																		\
		;																														\
	MACHINE_EXCEPTION_PROLOGUE_PREFIX																			;	\
	mov	(__x86_EXCPTCTX_size + 2 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ip)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ax)(%reg_di), %reg_ax

#define MACHINE_EXCEPTION_ERROR_CODE_PROLOGUE																	\
		;																														\
	MACHINE_EXCEPTION_PROLOGUE_PREFIX																			;	\
	mov	(__x86_EXCPTCTX_size + 7 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ss)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_size + 6 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_sp)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_size + 5 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_flags)(%reg_di)	;	\
	mov	(__x86_EXCPTCTX_size + 4 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, __x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_cs(%reg_di)			;	\
	mov	(__x86_EXCPTCTX_size + 3 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, (__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ip)(%reg_di)		;	\
	mov	(__x86_EXCPTCTX_size + 2 * __x86_register_size)(%reg_sp), %reg_ax							;	\
	mov	%reg_ax, __x86_EXCPTCTX_OFFSET_error_code(%reg_di)												;	\
	mov	(__x86_EXCPTCTX_OFFSET_machine_ctx + __x86_CTXFRM_OFFSET_ax)(%reg_di), %reg_ax

#define MACHINE_EXCEPTION_NO_SAVE_PROLOGUE			\
	MACHINE_EXCEPTION_PROLOGUE

#define MACHINE_EXCEPTION_EPILOGUE																\
	add	$__x86_EXCPTCTX_size, %reg_sp														;	\
	jmp	__arch_x86_exception_halt															;	\
	/* Check whether returning to userspace... */										;	\
	testb	$__arch_x86_SEGMENT_CPL_MASK, __x86_IRET_CTXFRM_OFFSET_cs(%reg_sp)	;	\
	jz	2f																								;	\
	/* ... So returning back to userspace it is */										;	\
	swapgs	/* Restore the faulting context's GS_BASE register. */				;	\
2:	iret

	.section .text, "ax", @progbits

#define _EXCEPTION_ALIGNMENT	8

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Exceptions Service Routines Implementation ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trapfault_DE_DivideError_entry
 * Description   : This is the entry point for the kernel's x86 Divide Error (#DE) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_trapfault_DE_DivideError_entry
	.type __arch_x86_kernel_Exception_trapfault_DE_DivideError_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_trapfault_DE_DivideError_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_trapfault_DE_DivideError
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_trapfault_DE_DivideError_entry, . - __arch_x86_kernel_Exception_trapfault_DE_DivideError_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_DB_Debug_entry
 * Description   : This is the entry point for the kernel's x86 Debug (#DB) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_trap_DB_Debug_entry
	.type __arch_x86_kernel_Exception_trap_DB_Debug_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_trap_DB_Debug_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_trap_DB_Debug
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_trap_DB_Debug_entry, . - __arch_x86_kernel_Exception_trap_DB_Debug_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_NMI
 * Description   : This is the entry point for the kernel's x86 Nonmaskable Interrupt (NMI) handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_NMI_entry
	.type __arch_x86_kernel_Exception_NMI_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_NMI_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_NMI
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_NMI_entry, . - __arch_x86_kernel_Exception_NMI_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_BP_Breakpoint_entry
 * Description   : This is the entry point for the kernel's x86 Breakpoint (#BP) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_trap_BP_Breakpoint_entry
	.type __arch_x86_kernel_Exception_trap_BP_Breakpoint_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_trap_BP_Breakpoint_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_trap_BP_Breakpoint
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_trap_BP_Breakpoint_entry, . - __arch_x86_kernel_Exception_trap_BP_Breakpoint_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_OF_Overflow_entry
 * Description   : This is the entry point for the kernel's x86 Overflow (#OF) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_trap_OF_Overflow_entry
	.type __arch_x86_kernel_Exception_trap_OF_Overflow_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_trap_OF_Overflow_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_trap_OF_Overflow
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_trap_OF_Overflow_entry, . - __arch_x86_kernel_Exception_trap_OF_Overflow_entry

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry
 * Description   : This is the entry point for the kernel's x86 BOUND Range Exceeded (#BR) exception handler.
 **************************************************************************************************************/

	.globl __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry
	.type __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry, . - __arch_x86_kernel_Exception_trap_BR_BOUND_range_exceeded_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry
 * Description   : This is the entry point for the kernel's x86 Invalid Opcode (#UD) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry
	.type __arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_UD_InvalidOpcode
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry, . - __arch_x86_kernel_Exception_fault_UD_InvalidOpcode_entry

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry
 * Description   : This is the entry point for the kernel's x86 Device Not Available (#NM) exception handler.
 *************************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry
	.type __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry, . - __arch_x86_kernel_Exception_fault_NM_DeviceNotAvailable_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_abort_DF_DoubleFault_entry
 * Description   : This is the entry point for the kernel's x86 Double Fault (#DF) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_abort_DF_DoubleFault_entry
	.type __arch_x86_kernel_Exception_abort_DF_DoubleFault_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_abort_DF_DoubleFault_entry:
	MACHINE_EXCEPTION_NO_SAVE_PROLOGUE
	call	__arch_x86_kernel_Exception_abort_DF_DoubleFault
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_abort_DF_DoubleFault_entry, . - __arch_x86_kernel_Exception_abort_DF_DoubleFault_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_abort_CoprocessorError_entry
 * Description   : This is the entry point for the kernel's x86 Coprocessor Error exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_abort_CoprocessorError_entry
	.type __arch_x86_kernel_Exception_abort_CoprocessorError_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_abort_CoprocessorError_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_abort_CoprocessorError
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_abort_CoprocessorError_entry, . - __arch_x86_kernel_Exception_abort_CoprocessorError_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry
 * Description   : This is the entry point for the kernel's x86 Invalid TSS (#TS) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry
	.type __arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_TS_InvalidTSS
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry, . - __arch_x86_kernel_Exception_fault_TS_InvalidTSS_entry

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry
 * Description   : This is the entry point for the kernel's x86 Segment Not Present (#NP) exception handler.
 *************************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry
	.type __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_NP_SegmentNotPresent
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry, . - __arch_x86_kernel_Exception_fault_NP_SegmentNotPresent_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_SS_StackFault_entry
 * Description   : This is the entry point for the kernel's x86 Stack Fault (#SS) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_SS_StackFault_entry
	.type __arch_x86_kernel_Exception_fault_SS_StackFault_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_SS_StackFault_entry:
	MACHINE_EXCEPTION_SAVED_PC_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_SS_StackFault
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_SS_StackFault_entry, . - __arch_x86_kernel_Exception_fault_SS_StackFault_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry
 * Description   : This is the entry point for the kernel's x86 General Protection (#GP) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry
	.type __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry:
	MACHINE_EXCEPTION_ERROR_CODE_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry, . - __arch_x86_kernel_Exception_fault_GP_GeneralProtectionFault_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_PF_PageFault_entry
 * Description   : This is the entry point for the kernel's x86 Page Fault (#PF) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_PF_PageFault_entry
	.type __arch_x86_kernel_Exception_fault_PF_PageFault_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_PF_PageFault_entry:
	MACHINE_EXCEPTION_ERROR_CODE_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_PF_PageFault
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_PF_PageFault_entry, . - __arch_x86_kernel_Exception_fault_PF_PageFault_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_MF_FPUError_entry
 * Description   : This is the entry point for the kernel's x86 FPU Error (#MF) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_MF_FPUError_entry
	.type __arch_x86_kernel_Exception_fault_MF_FPUError_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_MF_FPUError_entry:
	MACHINE_EXCEPTION_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_MF_FPUError
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_MF_FPUError_entry, . - __arch_x86_kernel_Exception_fault_MF_FPUError_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry
 * Description   : This is the entry point for the kernel's x86 Alignment Check (#AC) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry
	.type __arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry:
	MACHINE_EXCEPTION_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_AC_AlignmentCheck
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry, . - __arch_x86_kernel_Exception_fault_AC_AlignmentCheck_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_abort_MC_MachineCheck_entry
 * Description   : This is the entry point for the kernel's x86 Machine Check (#MC) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_abort_MC_MachineCheck_entry
	.type __arch_x86_kernel_Exception_abort_MC_MachineCheck_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_abort_MC_MachineCheck_entry:
	MACHINE_EXCEPTION_NO_SAVE_PROLOGUE
	call	__arch_x86_kernel_Exception_abort_MC_MachineCheck
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_abort_MC_MachineCheck_entry, . - __arch_x86_kernel_Exception_abort_MC_MachineCheck_entry

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry
 * Description   : This is the entry point for the kernel's x86 SIMD Floating-Point (#XM) exception handler.
 *************************************************************************************************************/
	.globl __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry
	.type __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry:
	MACHINE_EXCEPTION_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry, . - __arch_x86_kernel_Exception_fault_XM_SIMDFloatingPoint_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_VE_Virtualization_entry
 * Description   : This is the entry point for the kernel's x86 Virtualization (#VE) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_VE_Virtualization_entry
	.type __arch_x86_kernel_Exception_fault_VE_Virtualization_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_VE_Virtualization_entry:
	MACHINE_EXCEPTION_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_VE_Virtualization
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_VE_Virtualization_entry, . - __arch_x86_kernel_Exception_fault_VE_Virtualization_entry

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry
 * Description   : This is the entry point for the kernel's x86 Control Protection (#CP) exception handler.
 ***********************************************************************************************************/

	.globl __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry
	.type __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry, @function
	.align _EXCEPTION_ALIGNMENT
__arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry:
	MACHINE_EXCEPTION_PROLOGUE
	call	__arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation
	MACHINE_EXCEPTION_EPILOGUE
	.size __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry, . - __arch_x86_kernel_Exception_fault_CP_ControlProtectionViolation_entry

__arch_x86_exception_halt:
	hlt
	jmp __arch_x86_exception_halt

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
