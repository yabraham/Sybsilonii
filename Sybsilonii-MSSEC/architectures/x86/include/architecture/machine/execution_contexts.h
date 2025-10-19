
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architectures/x86/machine/execution_contexts.h                                  **
 **  Description: Definition of the byte order data type and related endianess information.       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_EXECUTION_CONTEXT_REGISTERS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_EXECUTION_CONTEXT_REGISTERS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#if !defined(__ASSEMBLY__)
#	include <types.h>
#	include <assembly/function_linkage.h>
#	include <architecture/memory-management/mm_page_descriptor.h>
#	include <machine/stack.h>
#endif /* !__ASSEMBLY__ */
#include <architecture/machine/processor.h>

#ifndef CACHE_LINE_SIZE
#	ifndef CONFIG_MACHINE_CACHE_LINE_SIZE
#		error CONFIG_MACHINE_CACHE_LINE_SIZE is not defined!
#	else
#		define CACHE_LINE_SIZE	CONFIG_MACHINE_CACHE_LINE_SIZE
#	endif
#endif


#ifdef __x86_64__
#elif defined __i386__
#else
#	error ERROR: Could not detect the target x86 architecture.
#endif

#ifndef CONFIG_KERNEL_STACK_SIZE
#	define CONFIG_KERNEL_STACK_SIZE PAGE_SIZE
#endif

/*
 * IMPORTANT NOTICE!!                                        (execution_context.S)
 * -----------------------------------------------------------------------------------
 * The order of the fields in these structures is very important and matches
 * how the assembly code of execution context save/restore and switching routines
 * expect to find them which is according to the #define macros below (__x86_CTXFRM_OFFSET_xxx).
 * The mentioned routines can be found in the assembly file at:
 *       `architectures/x86/library/machine/execution_contexts.S'.
 * DO NOT alter this order arbitrarily without modifying the assembly code above
 * accordingly!
 */

#if !defined(__ASSEMBLY__)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct thread thread_t;
typedef struct __execution_context_caller_frame_context __execution_context_caller_frame_context_t;

typedef struct __arch_x86_machine_execution_context {
	/* Stack and frame pointers */
	unsigned long	sp;
	unsigned long	bp;
	/* Return address program counter (Instruction Pointer) */
	unsigned long	ip;
	/* General purpose registers (GPRs) */
	unsigned long	bx;
#ifdef __x86_64__
	unsigned long	r8;
	unsigned long	r9;
	unsigned long	r10;
#endif /* __x86_64__ */
	/* Machine Flags register */
	unsigned long	flags;
	/* Index registers */
	unsigned long	di;
	unsigned long	si;
	/* The FS segment selector register acts as the current CPU pointer */
	unsigned long	fs;
	/* The GS segment selector register acts as the current executing thread pointer */
	unsigned long	gs;
	/* Other General purpose registers (GPRs) */
	unsigned long	ax;
	unsigned long	cx;
	unsigned long	dx;
#ifdef __x86_64__
	unsigned long	r11;
	unsigned long	r12;
	unsigned long	r13;
	unsigned long	r14;
	unsigned long	r15;
#endif /* __x86_64__ */
	/* The segment descriptor registers */
	unsigned long	cs;	/* Code Segment (CS) */
	unsigned long	ss;	/* Stack Segment (SS) */
	unsigned long	ds;	/* Data Segment (DS) */
	unsigned long	es;	/* Extra Segment (ES) */
	/* Control registers (CRs) */
	unsigned long	cr0;
	unsigned long	cr2;
	unsigned long	cr3;
	unsigned long	cr4;
	unsigned long	cr8;
	/* Segment descriptor registers */
#ifdef __x86_64__
	unsigned long 	gdtr[2];		/* Global Descriptor Table (GDT) register */
	unsigned long	ldtr;			/* Local Descriptor Table (LDT) register */
	unsigned long	idtr[2];		/* Interrupt Descriptor Table (IDT) register */
#else /* __i386__ */
	unsigned long 	gdtr[4];		/* Global Descriptor Table (GDT) register */
	unsigned long	ldtr[2];		/* Local Descriptor Table (LDT) register */
	unsigned long	idtr[4];		/* Interrupt Descriptor Table (IDT) register */
#endif /* __x86_64__ */
	/* Floating-point registers (FPRs) */
	/* SIMD vector registers (MMX/SSE/AVX, etc.) */
} __arch_x86_machine_execution_context_t;

typedef struct machine_execution_context machine_execution_context_t;

extern void __arch_x86_context_switch_on_request
	(thread_t* new_thread, thread_t* new_thrad, machine_execution_context_t* new_thread_ctx, machine_execution_context_t* active_thread_ctx);
#define __arch_context_switch __arch_x86_context_switch_on_request

extern void __arch_x86_execute_thread (thread_t* new_thread, machine_execution_context_t* new_thread_ctx);
#define __arch_execute_thread __arch_x86_execute_thread

#define __arch_x86_save_stackpointer(_thread)																\
	{																														\
		thread_t *const thread = static_cast(thread_t*,_thread);											\
		__arch_x86_machine_execution_context_t *const ctx = thread->execution_context;			\
		thread->stackpointer = (void*) ctx->sp;																\
	}
#define __arch_save_stackpointer __arch_x86_save_stackpointer

#endif /* !__ASSEMBLY__ */

/*
 * These #defines are the (byte) offsets (indices) from the beginning of -
 *
 *    kernel_execution_context_t
 *    interrupt_thread_execution_context_t
 *    system_execution_context_t
 *    driver_execution_context_t
 *    userland_execution_context_t
 *
 * structures above used by the assembly code to save/restore/switch thread execution contexts.
 * NOTE: These #defines must match the layout of these structures mentioned above.
 */

#ifdef __x86_64__
#	define __x86_CTXFRM_OFFSET_sp			0
#	define __x86_CTXFRM_OFFSET_bp			8
#	define __x86_CTXFRM_OFFSET_ip			16
#	define __x86_CTXFRM_OFFSET_bx			24
#	define __x86_CTXFRM_OFFSET_r8			32
#	define __x86_CTXFRM_OFFSET_r9			40
#	define __x86_CTXFRM_OFFSET_r10		48
#	define __x86_CTXFRM_OFFSET_flags		56
#	define __x86_CTXFRM_OFFSET_di			64
#	define __x86_CTXFRM_OFFSET_si			72
#	define __x86_CTXFRM_OFFSET_fs			80
#	define __x86_CTXFRM_OFFSET_gs			88
#	define __x86_CTXFRM_OFFSET_ax			96
#	define __x86_CTXFRM_OFFSET_cx			104
#	define __x86_CTXFRM_OFFSET_dx			112
#	define __x86_CTXFRM_OFFSET_r11		120
#	define __x86_CTXFRM_OFFSET_r12		128
#	define __x86_CTXFRM_OFFSET_r13		136
#	define __x86_CTXFRM_OFFSET_r14		144
#	define __x86_CTXFRM_OFFSET_r15		152
#	define __x86_CTXFRM_OFFSET_cs			160
#	define __x86_CTXFRM_OFFSET_ss			168
#	define __x86_CTXFRM_OFFSET_ds			176
#	define __x86_CTXFRM_OFFSET_es			184
#	define __x86_CTXFRM_OFFSET_cr0		192
#	define __x86_CTXFRM_OFFSET_cr2		200
#	define __x86_CTXFRM_OFFSET_cr3		208
#	define __x86_CTXFRM_OFFSET_cr4		216
#	define __x86_CTXFRM_OFFSET_cr8		224
#	define __x86_CTXFRM_OFFSET_gdtr		232
#	define __x86_CTXFRM_OFFSET_ldtr		248
#	define __x86_CTXFRM_OFFSET_idtr		256
#	define __x86_CTXFRM_size				(256 + 2 * 8)
#else /* __i386__ */
#	define __x86_CTXFRM_OFFSET_sp			0
#	define __x86_CTXFRM_OFFSET_bp			4
#	define __x86_CTXFRM_OFFSET_ip			8
#	define __x86_CTXFRM_OFFSET_bx			12
#	define __x86_CTXFRM_OFFSET_flags		16
#	define __x86_CTXFRM_OFFSET_di			20
#	define __x86_CTXFRM_OFFSET_si			24
#	define __x86_CTXFRM_OFFSET_fs			28
#	define __x86_CTXFRM_OFFSET_gs			32
#	define __x86_CTXFRM_OFFSET_ax			36
#	define __x86_CTXFRM_OFFSET_cx			40
#	define __x86_CTXFRM_OFFSET_dx			44
#	define __x86_CTXFRM_OFFSET_cs			48
#	define __x86_CTXFRM_OFFSET_ss			52
#	define __x86_CTXFRM_OFFSET_ds			56
#	define __x86_CTXFRM_OFFSET_es			60
#	define __x86_CTXFRM_OFFSET_cr0		64
#	define __x86_CTXFRM_OFFSET_cr2		68
#	define __x86_CTXFRM_OFFSET_cr3		72
#	define __x86_CTXFRM_OFFSET_cr4		76
#	define __x86_CTXFRM_OFFSET_cr8		80
#	define __x86_CTXFRM_OFFSET_gdtr		84
#	define __x86_CTXFRM_OFFSET_ldtr		100
#	define __x86_CTXFRM_OFFSET_idtr		108
#	define __x86_CTXFRM_size				(108 + 4 * 4)
#endif

#if !defined(__ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, sp, 		__x86_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, bp, 		__x86_CTXFRM_OFFSET_bp);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, ip, 		__x86_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, bx, 		__x86_CTXFRM_OFFSET_bx);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r8,		__x86_CTXFRM_OFFSET_r8);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r9,		__x86_CTXFRM_OFFSET_r9);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r10,		__x86_CTXFRM_OFFSET_r10);
#endif /* __x86_64__ */
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, flags,	__x86_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, di, 		__x86_CTXFRM_OFFSET_di);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, si, 		__x86_CTXFRM_OFFSET_si);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, fs, 		__x86_CTXFRM_OFFSET_fs);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, gs, 		__x86_CTXFRM_OFFSET_gs);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, ax, 		__x86_CTXFRM_OFFSET_ax);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cx, 		__x86_CTXFRM_OFFSET_cx);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, dx, 		__x86_CTXFRM_OFFSET_dx);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r11,	 	__x86_CTXFRM_OFFSET_r11);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r12,	 	__x86_CTXFRM_OFFSET_r12);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r13,	 	__x86_CTXFRM_OFFSET_r13);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r14,	 	__x86_CTXFRM_OFFSET_r14);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, r15,	 	__x86_CTXFRM_OFFSET_r15);
#endif /* __x86_64__ */
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cs, 		__x86_CTXFRM_OFFSET_cs);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, ss, 		__x86_CTXFRM_OFFSET_ss);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, ds, 		__x86_CTXFRM_OFFSET_ds);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, es, 		__x86_CTXFRM_OFFSET_es);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cr0,	 	__x86_CTXFRM_OFFSET_cr0);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cr2,	 	__x86_CTXFRM_OFFSET_cr2);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cr3,	 	__x86_CTXFRM_OFFSET_cr3);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cr4,	 	__x86_CTXFRM_OFFSET_cr4);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, cr8,	 	__x86_CTXFRM_OFFSET_cr8);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, gdtr, 	__x86_CTXFRM_OFFSET_gdtr);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, ldtr, 	__x86_CTXFRM_OFFSET_ldtr);
_Static_assert_struct_layout(__arch_x86_machine_execution_context_t, idtr, 	__x86_CTXFRM_OFFSET_idtr);
_Static_assert_struct_sizeof(__arch_x86_machine_execution_context_t, 			__x86_CTXFRM_size);

/* This is the function call context which defines the layout on which the registers state
 * are saved on a function call and it is layed out as specified by the Intel/AMD64 ABI 1.0 (Feb 22 2024)
 */
typedef struct __arch_x86_function_call_context {

	union {
		__arch_x86_gprs_t	gprs;
		struct {
			unsigned long fp;
#ifdef __x86_64__
			unsigned long p1;
			unsigned long p2;
			unsigned long p3;
			unsigned long p4;
#endif /* __x86_64__ */
			unsigned long p0;
			unsigned long a0;
#ifdef __x86_64__
			unsigned long a4;
			unsigned long a5;
			unsigned long v1;
			unsigned long v2;
#endif /* __x86_64__ */
			unsigned long a2;
			unsigned long a3;
			unsigned long ret;
			unsigned long a1;
		};
	};

} __arch_x86_function_call_context_t;

typedef __arch_x86_function_call_context_t __syscall_function_context_t;

#endif /* !__ASSEMBLY__ */

#define __x86_FUNCALL_CTXFRAME_OFFSET_fp		0
#define __x86_FUNCALL_CTXFRAME_OFFSET_a0		__x86_GPRS_FRM_OFFSET_di
#define __x86_FUNCALL_CTXFRAME_OFFSET_a1		__x86_GPRS_FRM_OFFSET_si
#define __x86_FUNCALL_CTXFRAME_OFFSET_a2		__x86_GPRS_FRM_OFFSET_dx
#define __x86_FUNCALL_CTXFRAME_OFFSET_a3		__x86_GPRS_FRM_OFFSET_cx
#ifdef __x86_64__
#	define __x86_FUNCALL_CTXFRAME_OFFSET_a4	__x86_FUNCALL_CTXFRAME_OFFSET_r8
#	define __x86_FUNCALL_CTXFRAME_OFFSET_a5	__x86_FUNCALL_CTXFRAME_OFFSET_r9
#	define __x86_FUNCALL_CTXFRAME_OFFSET_ret	(__x86_FUNCALL_CTXFRAME_OFFSET_a3 + 8)
#else	/* __i386__ */
#	define __x86_FUNCALL_CTXFRAME_OFFSET_ret	(__x86_FUNCALL_CTXFRAME_OFFSET_a3 + 4)
#endif /* __x86_x64__ */
#	define __x86_FUNCALL_CTXFRAME_size					__x86_GPRS_FRM_size

#if !defined(__ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_function_call_context_t, fp, 	__x86_FUNCALL_CTXFRAME_OFFSET_fp);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, ret, 	__x86_FUNCALL_CTXFRAME_OFFSET_ret);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a0, 	__x86_FUNCALL_CTXFRAME_OFFSET_a0);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a1, 	__x86_FUNCALL_CTXFRAME_OFFSET_a1);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a2, 	__x86_FUNCALL_CTXFRAME_OFFSET_a2);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a3, 	__x86_FUNCALL_CTXFRAME_OFFSET_a3);

_Static_assert_struct_layout(__arch_x86_function_call_context_t, fp, 	__x86_GPRS_FRM_OFFSET_bp);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, ret, 	__x86_GPRS_FRM_OFFSET_ax);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a0, 	__x86_GPRS_FRM_OFFSET_di);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a1, 	__x86_GPRS_FRM_OFFSET_si);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a2, 	__x86_GPRS_FRM_OFFSET_dx);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a3, 	__x86_GPRS_FRM_OFFSET_cx);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, p0, 	__x86_GPRS_FRM_OFFSET_bx);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a4, __x86_GPRS_FRM_OFFSET_r8);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, a5, __x86_GPRS_FRM_OFFSET_r9);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, v1, __x86_GPRS_FRM_OFFSET_r10);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, v2, __x86_GPRS_FRM_OFFSET_r11);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, p1, __x86_GPRS_FRM_OFFSET_r12);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, p2, __x86_GPRS_FRM_OFFSET_r13);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, p3, __x86_GPRS_FRM_OFFSET_r14);
_Static_assert_struct_layout(__arch_x86_function_call_context_t, p4, __x86_GPRS_FRM_OFFSET_r15);
#endif /* __x86_64__ */

_Static_assert_struct_sizeof(__arch_x86_function_call_context_t,	__x86_GPRS_FRM_size);
_Static_assert_struct_sizeof(__arch_x86_function_call_context_t,	member_sizeof(__arch_x86_function_call_context_t, gprs));

/*
 * Interrupt stackframe for interupts where the processor DO NOT pushes error code. */
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 * NOTE: The layout of `__arch_x86_interrupt_execution_context' structure must match the
 * exact same layout that is produced by the `__arch_x86_asm_push_GPRs_macro' and `__arch_x86_asm_pop_GPRs_macro'
 * macros in file architecture/machine/processor.h and the interrupt entry assembly code in machine/interrupts/interrupt_entry.S
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 */
typedef struct __arch_x86_interrupt_execution_context {
	__arch_x86_gprs_t	ixc_gprs;			/* The set of all General-Purpose Registers (e.g. [E/R]AX, [E/R]BX, ...) */
	unsigned long		ixc_reg_ip;			/* [E/R]IP    - Instruction Pointer */
	unsigned long		ixc_reg_cs;			/* CS         - Code Segment */
	unsigned long		ixc_reg_flags;		/* [E/R]FLAGS - Processor mode flags */
	unsigned long		ixc_reg_sp;			/* [E/R]SP    - Stack Pointer */
	unsigned long		ixc_reg_ss;			/* SS         - Stack Segment */
} __arch_x86_interrupt_execution_context_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_interrupt_execution_context_t' above. */
#ifdef __x86_64__
#	define __x86_INTR_CTXFRM_OFFSET_gprs					0
#	define __x86_INTR_CTXFRM_OFFSET_ip						(__x86_INTR_CTXFRM_OFFSET_gprs	+ __x86_GPRS_FRM_size)
#	define __x86_INTR_CTXFRM_OFFSET_cs						(__x86_INTR_CTXFRM_OFFSET_ip		+ 8)
#	define __x86_INTR_CTXFRM_OFFSET_flags					(__x86_INTR_CTXFRM_OFFSET_cs		+ 8)
#	define __x86_INTR_CTXFRM_OFFSET_sp						(__x86_INTR_CTXFRM_OFFSET_flags	+ 8)
#	define __x86_INTR_CTXFRM_OFFSET_ss						(__x86_INTR_CTXFRM_OFFSET_sp		+ 8)
#	define __x86_INTR_CTXFRM_size								(__x86_INTR_CTXFRM_OFFSET_ss		+ 8)
#else	/* __i386__ */
#	define __x86_INTR_CTXFRM_OFFSET_gprs					0
#	define __x86_INTR_CTXFRM_OFFSET_ip						(__x86_INTR_CTXFRM_OFFSET_gprs	+ __x86_GPRS_FRM_size)
#	define __x86_INTR_CTXFRM_OFFSET_cs						(__x86_INTR_CTXFRM_OFFSET_ip		+ 4)
#	define __x86_INTR_CTXFRM_OFFSET_flags					(__x86_INTR_CTXFRM_OFFSET_cs		+ 4)
#	define __x86_INTR_CTXFRM_OFFSET_sp						(__x86_INTR_CTXFRM_OFFSET_flags	+ 4)
#	define __x86_INTR_CTXFRM_OFFSET_ss						(__x86_INTR_CTXFRM_OFFSET_sp		+ 4)
#	define __x86_INTR_CTXFRM_size								(__x86_INTR_CTXFRM_OFFSET_ss		+ 4)
#endif /* __x86_64__ */

#if !defined(__ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_interrupt_execution_context_t, ixc_gprs,			__x86_INTR_CTXFRM_OFFSET_gprs);
_Static_assert_struct_layout(__arch_x86_interrupt_execution_context_t, ixc_reg_ip,		__x86_INTR_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_interrupt_execution_context_t, ixc_reg_cs,		__x86_INTR_CTXFRM_OFFSET_cs);
_Static_assert_struct_layout(__arch_x86_interrupt_execution_context_t, ixc_reg_flags,	__x86_INTR_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_interrupt_execution_context_t, ixc_reg_sp,		__x86_INTR_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_interrupt_execution_context_t, ixc_reg_ss,		__x86_INTR_CTXFRM_OFFSET_ss);
_Static_assert_struct_sizeof(__arch_x86_interrupt_execution_context_t,						__x86_INTR_CTXFRM_size);

/* interrupt stackframe for interupts where the processor pushes error code. */
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 * NOTE: The layout of `__arch_x86_interrupt_with_error_execution_context_t' structure must match the
 * exact same layout that is produced by the `__arch_x86_asm_push_GPRs_macro' and `__arch_x86_asm_pop_GPRs_macro'
 * macros in file architecture/machine/processor.h and the interrupt entry assembly code in machine/interrupts/interrupt_entry.S
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 */
typedef struct __arch_x86_interrupt_with_error_execution_context {
	__arch_x86_gprs_t	ixc_gprs;			/* The set of all General-Purpose Registers (e.g. [E/R]AX, [E/R]BX, ...) */
	unsigned long		ixc_error_code;	/* Exception code */
	unsigned long		ixc_reg_ip;			/* [E/R]IP    - Instruction Pointer */
	unsigned long		ixc_reg_cs;			/* CS         - Code Segment */
	unsigned long		ixc_reg_flags;		/* [E/R]FLAGS - Processor mode flags */
	unsigned long		ixc_reg_sp;			/* [E/R]SP    - Stack Pointer */
	unsigned long		ixc_reg_ss;			/* SS         - Stack Segment */
} __arch_x86_interrupt_with_error_execution_context_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_interrupt_with_error_execution_context_t' above. */
#ifdef __x86_64__
#	define __x86_INTR_WERR_CTXFRM_OFFSET_gprs				0
#	define __x86_INTR_WERR_CTXFRM_OFFSET_error_code		(__x86_INTR_WERR_CTXFRM_OFFSET_gprs			+ __x86_GPRS_FRM_size)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_ip				(__x86_INTR_WERR_CTXFRM_OFFSET_error_code	+ 8)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_cs				(__x86_INTR_WERR_CTXFRM_OFFSET_ip			+ 8)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_flags			(__x86_INTR_WERR_CTXFRM_OFFSET_cs			+ 8)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_sp				(__x86_INTR_WERR_CTXFRM_OFFSET_flags		+ 8)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_ss				(__x86_INTR_WERR_CTXFRM_OFFSET_sp			+ 8)
#	define __x86_INTR_WERR_CTXFRM_size						(__x86_INTR_WERR_CTXFRM_OFFSET_ss			+ 8)
#else	/* __i386__ */
#	define __x86_INTR_WERR_CTXFRM_OFFSET_gprs				0
#	define __x86_INTR_WERR_CTXFRM_OFFSET_error_code		(__x86_INTR_WERR_CTXFRM_OFFSET_gprs			+ __x86_GPRS_FRM_size)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_ip				(__x86_INTR_WERR_CTXFRM_OFFSET_error_code	+ 4)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_cs				(__x86_INTR_WERR_CTXFRM_OFFSET_ip			+ 4)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_flags			(__x86_INTR_WERR_CTXFRM_OFFSET_cs			+ 4)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_sp				(__x86_INTR_WERR_CTXFRM_OFFSET_flags		+ 4)
#	define __x86_INTR_WERR_CTXFRM_OFFSET_ss				(__x86_INTR_WERR_CTXFRM_OFFSET_sp			+ 4)
#	define __x86_INTR_WERR_CTXFRM_size						(__x86_INTR_WERR_CTXFRM_OFFSET_ss			+ 4)
#endif /* __x86_64__ */

#if !defined( __ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_gprs,			__x86_INTR_WERR_CTXFRM_OFFSET_gprs);
_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_error_code,	__x86_INTR_WERR_CTXFRM_OFFSET_error_code);
_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_reg_ip,		__x86_INTR_WERR_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_reg_cs,		__x86_INTR_WERR_CTXFRM_OFFSET_cs);
_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_reg_flags,	__x86_INTR_WERR_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_reg_sp,		__x86_INTR_WERR_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_interrupt_with_error_execution_context_t, ixc_reg_ss,		__x86_INTR_WERR_CTXFRM_OFFSET_ss);
_Static_assert_struct_sizeof(__arch_x86_interrupt_with_error_execution_context_t,						__x86_INTR_WERR_CTXFRM_size);

typedef __arch_x86_machine_execution_context_t		__arch_machine_execution_context_t;
typedef __arch_x86_interrupt_execution_context_t	__arch_interrupt_execution_context_t;

/*
 * Interrupt stackframe for external interupts where vector stubs push the IRQ vector number
 * between the saved GPRs frame and the IRET frame.
 */
typedef struct __arch_x86_external_interrupt_execution_context {
	__arch_x86_gprs_t	xixc_gprs;			/* The set of all General-Purpose Registers (e.g. [E/R]AX, [E/R]BX, ...) */
	unsigned long		xixc_vector;		/* The IRQ vector # (pushed by each IRQ handler's stub) */
	unsigned long		xixc_reg_ip;		/* [E/R]IP    - Instruction Pointer */
	unsigned long		xixc_reg_cs;		/* CS         - Code Segment */
	unsigned long		xixc_reg_flags;	/* [E/R]FLAGS - Processor mode flags */
	unsigned long		xixc_reg_sp;		/* [E/R]SP    - Stack Pointer */
	unsigned long		xixc_reg_ss;		/* SS         - Stack Segment */
} __arch_x86_external_interrupt_execution_context_t;

typedef __arch_x86_external_interrupt_execution_context_t	__arch_external_interrupt_execution_context_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_external_interrupt_execution_context_t' above. */
#ifdef __x86_64__
#	define __x86_EXT_INTR_CTXFRM_OFFSET_gprs					0
#	define __x86_EXT_INTR_CTXFRM_OFFSET_vector				(__x86_EXT_INTR_CTXFRM_OFFSET_gprs	 + __x86_GPRS_FRM_size)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_ip						(__x86_EXT_INTR_CTXFRM_OFFSET_vector + 8)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_cs						(__x86_EXT_INTR_CTXFRM_OFFSET_ip		 + 8)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_flags					(__x86_EXT_INTR_CTXFRM_OFFSET_cs		 + 8)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_sp						(__x86_EXT_INTR_CTXFRM_OFFSET_flags	 + 8)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_ss						(__x86_EXT_INTR_CTXFRM_OFFSET_sp		 + 8)
#	define __x86_EXT_INTR_CTXFRM_size							(__x86_EXT_INTR_CTXFRM_OFFSET_ss		 + 8)
#else	/* __i386__ */
#	define __x86_EXT_INTR_CTXFRM_OFFSET_gprs					0
#	define __x86_EXT_INTR_CTXFRM_OFFSET_vector				(__x86_EXT_INTR_CTXFRM_OFFSET_gprs	 + __x86_GPRS_FRM_size)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_ip						(__x86_EXT_INTR_CTXFRM_OFFSET_vector + 4)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_cs						(__x86_EXT_INTR_CTXFRM_OFFSET_ip		 + 4)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_flags					(__x86_EXT_INTR_CTXFRM_OFFSET_cs		 + 4)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_sp						(__x86_EXT_INTR_CTXFRM_OFFSET_flags	 + 4)
#	define __x86_EXT_INTR_CTXFRM_OFFSET_ss						(__x86_EXT_INTR_CTXFRM_OFFSET_sp		 + 4)
#	define __x86_EXT_INTR_CTXFRM_size							(__x86_EXT_INTR_CTXFRM_OFFSET_ss		 + 4)
#endif /* __x86_64__ */

#if !defined(__ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_gprs,		__x86_EXT_INTR_CTXFRM_OFFSET_gprs);
_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_vector,		__x86_EXT_INTR_CTXFRM_OFFSET_vector);
_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_reg_ip,		__x86_EXT_INTR_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_reg_cs,		__x86_EXT_INTR_CTXFRM_OFFSET_cs);
_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_reg_flags,	__x86_EXT_INTR_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_reg_sp,		__x86_EXT_INTR_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_external_interrupt_execution_context_t, xixc_reg_ss,		__x86_EXT_INTR_CTXFRM_OFFSET_ss);
_Static_assert_struct_sizeof(__arch_x86_external_interrupt_execution_context_t,						__x86_EXT_INTR_CTXFRM_size);

/*
 * SYSCALL instruction stackframe for system calls. */
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 * NOTE: layout is tightly-coupled with the syscall assembly code in architectures/x86/machine/syscall/syscall_entry.S.
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 */
typedef struct __arch_x86_SYSCALL_execution_context {
	unsigned long		sxc_reg_ip;			/* [E/R]IP    - Instruction Pointer */
	unsigned long		sxc_reg_flags;		/* [E/R]FLAGS - Processor mode flags */
	unsigned long		sxc_reg_cr3;		/* CR3        - Processor page tables physical pointer */
	__arch_x86_gprs_t	sxc_gprs;			/* The set of all General-Purpose Registers (e.g. [E/R]AX, [E/R]BX, ...) */
} __arch_x86_SYSCALL_execution_context_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_SYSCALL_execution_context_t' above. */
#ifdef __x86_64__
#	define __x86_SYSCALL_CTXFRM_OFFSET_ip		0
#	define __x86_SYSCALL_CTXFRM_OFFSET_flags	(__x86_SYSCALL_CTXFRM_OFFSET_ip	  + 8)
#	define __x86_SYSCALL_CTXFRM_OFFSET_cr3		(__x86_SYSCALL_CTXFRM_OFFSET_flags + 8)
#	define __x86_SYSCALL_CTXFRM_OFFSET_gprs	(__x86_SYSCALL_CTXFRM_OFFSET_cr3	  + 8)
#	define __x86_SYSCALL_CTXFRM_size				(__x86_SYSCALL_CTXFRM_OFFSET_gprs  + __x86_GPRS_FRM_size)
#else	/* __i386__ */
#	define __x86_SYSCALL_CTXFRM_OFFSET_ip		0
#	define __x86_SYSCALL_CTXFRM_OFFSET_flags	(__x86_SYSCALL_CTXFRM_OFFSET_ip	  + 4)
#	define __x86_SYSCALL_CTXFRM_OFFSET_cr3		(__x86_SYSCALL_CTXFRM_OFFSET_flags + 4)
#	define __x86_SYSCALL_CTXFRM_OFFSET_gprs	(__x86_SYSCALL_CTXFRM_OFFSET_cr3	  + 4)
#	define __x86_SYSCALL_CTXFRM_size				(__x86_SYSCALL_CTXFRM_OFFSET_gprs  + __x86_GPRS_FRM_size)
#endif /* __x86_64__ */

#	define __x86_SYSCALL_CTXFRM_bp	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_bp)
#	define __x86_SYSCALL_CTXFRM_r12	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r12)
#	define __x86_SYSCALL_CTXFRM_r13	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r13)
#	define __x86_SYSCALL_CTXFRM_r14	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r14)
#	define __x86_SYSCALL_CTXFRM_r15	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r15)
#	define __x86_SYSCALL_CTXFRM_bx	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_bx)
#	define __x86_SYSCALL_CTXFRM_di	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_di)
#	define __x86_SYSCALL_CTXFRM_r8	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r8)
#	define __x86_SYSCALL_CTXFRM_r9	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r9)
#	define __x86_SYSCALL_CTXFRM_r10	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r10)
#	define __x86_SYSCALL_CTXFRM_r11	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r11)
#	define __x86_SYSCALL_CTXFRM_dx	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_dx)
#	define __x86_SYSCALL_CTXFRM_cx	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_cx)
#	define __x86_SYSCALL_CTXFRM_x		(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_ax)
#	define __x86_SYSCALL_CTXFRM_s		(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_si)

#	define __x86_SYSCALL_CTXFRM_function		(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_di)
#	define __x86_SYSCALL_CTXFRM_1st_argument	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_si)
#	define __x86_SYSCALL_CTXFRM_2nd_argument	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_dx)
#	define __x86_SYSCALL_CTXFRM_3rd_argument	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_cx)
#	define __x86_SYSCALL_CTXFRM_4th_argument	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r8)
#	define __x86_SYSCALL_CTXFRM_5th_argument	(__x86_SYSCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r9)

#if !defined(__ASSEMBLY__)

#	define sxc_reg_ip		sxc_reg_ip
#	define sxc_reg_flags	sxc_reg_flags
#	define sxc_reg_cr3	sxc_reg_cr3
#	define sxc_function	sxc_gprs.reg_di
#	define sxc_a0			sxc_gprs.reg_si
#	define sxc_a1			sxc_gprs.reg_dx
#	define sxc_a2			sxc_gprs.reg_cx
#	define sxc_a3			sxc_gprs.reg_r8
#	define sxc_a4			sxc_gprs.reg_r9

_Static_assert_struct_layout(__arch_x86_SYSCALL_execution_context_t, sxc_reg_ip,		__x86_SYSCALL_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_SYSCALL_execution_context_t, sxc_reg_flags,	__x86_SYSCALL_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_SYSCALL_execution_context_t, sxc_reg_cr3,	__x86_SYSCALL_CTXFRM_OFFSET_cr3);
_Static_assert_struct_layout(__arch_x86_SYSCALL_execution_context_t, sxc_gprs,		__x86_SYSCALL_CTXFRM_OFFSET_gprs);
_Static_assert_struct_sizeof(__arch_x86_SYSCALL_execution_context_t,						__x86_SYSCALL_CTXFRM_size);

#define __SYSCALL_argument(_ctx,_vargs,_type,_argN)	((_type) ((__arch_x86_SYSCALL_execution_context_t*)(ctx))->dxc_a ## _argN)

/* SYSENTER instruction stackframe for system calls. */
typedef struct __arch_x86_SYSENTER_execution_context {
	unsigned long		sxc_reg_ip;			/* [E/R]IP    - Instruction Pointer */
	unsigned long		sxc_reg_flags;		/* [E/R]FLAGS - Processor mode flags */
	unsigned long		sxc_reg_sp;			/* [E/R]SP    - Stack */
	__arch_x86_gprs_t	sxc_gprs;			/* The set of all General-Purpose Registers (e.g. [E/R]AX, [E/R]BX, ...) */
} __arch_x86_SYSENTER_execution_context_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_SYSENTER_execution_context_t' above. */
#ifdef __x86_64__
#	define __x86_SYSENTER_CTXFRM_OFFSET_ip				0
#	define __x86_SYSENTER_CTXFRM_OFFSET_flags			(__x86_SYSENTER_CTXFRM_OFFSET_ip		+ 8)
#	define __x86_SYSENTER_CTXFRM_OFFSET_sp				(__x86_SYSENTER_CTXFRM_OFFSET_flags	+ 8)
#	define __x86_SYSENTER_CTXFRM_OFFSET_gprs			(__x86_SYSENTER_CTXFRM_OFFSET_sp		+ 8)
#	define __x86_SYSENTER_CTXFRM_size					(__x86_SYSENTER_CTXFRM_OFFSET_gprs	+ __x86_GPRS_FRM_size)
#else	/* __i386__ */
#	define __x86_SYSENTER_CTXFRM_OFFSET_ip				0
#	define __x86_SYSENTER_CTXFRM_OFFSET_flags			(__x86_SYSENTER_CTXFRM_OFFSET_ip		+ 4)
#	define __x86_SYSENTER_CTXFRM_OFFSET_sp				(__x86_SYSENTER_CTXFRM_OFFSET_flags	+ 4)
#	define __x86_SYSENTER_CTXFRM_OFFSET_gprs			(__x86_SYSENTER_CTXFRM_OFFSET_sp		+ 4)
#	define __x86_SYSENTER_CTXFRM_size					(__x86_SYSENTER_CTXFRM_OFFSET_gprs	+ __x86_GPRS_FRM_size)
#endif /* __x86_64__ */

#if !defined(__ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_SYSENTER_execution_context_t, sxc_reg_ip,		__x86_SYSENTER_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_SYSENTER_execution_context_t, sxc_reg_flags,	__x86_SYSENTER_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_SYSENTER_execution_context_t, sxc_reg_sp,		__x86_SYSENTER_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_SYSENTER_execution_context_t, sxc_gprs,			__x86_SYSENTER_CTXFRM_OFFSET_gprs);
_Static_assert_struct_sizeof(__arch_x86_SYSENTER_execution_context_t,						__x86_SYSENTER_CTXFRM_size);

typedef struct __arch_x86_kernel_execution_context {
	__arch_x86_machine_execution_context_t	kec_machine_ctx;
} __arch_x86_kernel_execution_context_t;

typedef struct __arch_x86_interrupt_thread_execution_context {
	__arch_x86_machine_execution_context_t	iec_machine_ctx;
} __arch_x86_interrupt_thread_execution_context_t;

typedef struct __arch_x86_system_execution_context {
	__arch_x86_machine_execution_context_t	sec_machine_ctx;
} __arch_x86_system_execution_context_t;

typedef struct __arch_x86_driver_execution_context {
	__arch_x86_machine_execution_context_t	dec_machine_ctx;
} __arch_x86_driver_execution_context_t;

typedef struct __arch_x86_userland_execution_context {
	__arch_x86_machine_execution_context_t	uec_machine_ctx;
} __arch_x86_userland_execution_context_t;

typedef __arch_x86_kernel_execution_context_t				__arch_kernel_execution_context_t;
typedef __arch_x86_interrupt_thread_execution_context_t	__arch_interrupt_thread_execution_context_t;
typedef __arch_x86_system_execution_context_t				__arch_system_execution_context_t;
typedef __arch_x86_driver_execution_context_t				__arch_driver_execution_context_t;
typedef __arch_x86_userland_execution_context_t				__arch_userland_execution_context_t;

typedef struct __arch_x86_IRET_stackframe {
	unsigned long instruction_pointer;	/* {e|r}ip    - Instruction Pointer */
	unsigned long code_segment;			/* {e|r}cs    - Code Segment */
	unsigned long flags;						/* {e|r}flags - Flags */
	unsigned long stack_pointer;			/* {e|r}sp    - Stack Pointer */
	unsigned long stack_segment;			/* {e|r}ss    - Stack Segment */
} __arch_x86_IRET_stackframe_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_IRET_stackframe_t' above. */
#ifdef __x86_64__
#	define __x86_IRET_CTXFRM_OFFSET_ip			0
#	define __x86_IRET_CTXFRM_OFFSET_cs			(__x86_IRET_CTXFRM_OFFSET_ip		+ 8)
#	define __x86_IRET_CTXFRM_OFFSET_flags		(__x86_IRET_CTXFRM_OFFSET_cs		+ 8)
#	define __x86_IRET_CTXFRM_OFFSET_sp			(__x86_IRET_CTXFRM_OFFSET_flags	+ 8)
#	define __x86_IRET_CTXFRM_OFFSET_ss			(__x86_IRET_CTXFRM_OFFSET_sp		+ 8)
#	define __x86_IRET_CTXFRM_size					(__x86_IRET_CTXFRM_OFFSET_ss		+ 8)
#else	/* __i386__ */
#	define __x86_IRET_CTXFRM_OFFSET_ip			0
#	define __x86_IRET_CTXFRM_OFFSET_cs			(__x86_IRET_CTXFRM_OFFSET_ip		+ 4)
#	define __x86_IRET_CTXFRM_OFFSET_flags		(__x86_IRET_CTXFRM_OFFSET_cs		+ 4)
#	define __x86_IRET_CTXFRM_OFFSET_sp			(__x86_IRET_CTXFRM_OFFSET_flags	+ 4)
#	define __x86_IRET_CTXFRM_OFFSET_ss			(__x86_IRET_CTXFRM_OFFSET_sp		+ 4)
#	define __x86_IRET_CTXFRM_size					(__x86_IRET_CTXFRM_OFFSET_ss		+ 4)
#endif /* __x86_64__ */

#if !defined( __ASSEMBLY__)

_Static_assert_struct_layout(__arch_x86_IRET_stackframe_t, instruction_pointer,	__x86_IRET_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_IRET_stackframe_t, code_segment,			__x86_IRET_CTXFRM_OFFSET_cs);
_Static_assert_struct_layout(__arch_x86_IRET_stackframe_t, flags,						__x86_IRET_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_IRET_stackframe_t, stack_pointer,			__x86_IRET_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_IRET_stackframe_t, stack_segment,			__x86_IRET_CTXFRM_OFFSET_ss);
_Static_assert_struct_sizeof(__arch_x86_IRET_stackframe_t,								__x86_IRET_CTXFRM_size);

/*
 * Driver call stackframe. */
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 * NOTE: layout is tightly-coupled with the drivercall assembly code in architectures/x86/machine/drivercall/drivercall_entry.S.
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 */
typedef struct __arch_x86_drivercall_execution_context {
	unsigned long						dxc_reg_cr3;		/* CR3 - Processor page tables physical pointer */
	__arch_x86_gprs_t					dxc_gprs;			/* The set of all General-Purpose Registers (e.g. [E/R]AX, [E/R]BX, ...) */
	__arch_x86_IRET_stackframe_t	dxc_iret_frame;
} __arch_x86_drivercall_execution_context_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_drivercall_execution_context_t' above. */
#define __x86_DRIVERCALL_CTXFRM_OFFSET_cr3	0
#ifdef __x86_64__
#	define __x86_DRIVERCALL_CTXFRM_OFFSET_gprs	(__x86_DRIVERCALL_CTXFRM_OFFSET_cr3 + 8)
#else /* __i386__ */
#	define __x86_DRIVERCALL_CTXFRM_OFFSET_gprs	(__x86_DRIVERCALL_CTXFRM_OFFSET_cr3 + 4)
#endif /* __x86_64__ */
#define __x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_size)
#define __x86_DRIVERCALL_CTXFRM_size					(__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame + __x86_IRET_CTXFRM_size)

#	define __x86_DRIVERCALL_CTXFRM_OFFSET_ip		(__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame + __x86_IRET_CTXFRM_OFFSET_ip)
#	define __x86_DRIVERCALL_CTXFRM_OFFSET_cs		(__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame + __x86_IRET_CTXFRM_OFFSET_cs)
#	define __x86_DRIVERCALL_CTXFRM_OFFSET_flags	(__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame + __x86_IRET_CTXFRM_OFFSET_flags)
#	define __x86_DRIVERCALL_CTXFRM_OFFSET_sp		(__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame + __x86_IRET_CTXFRM_OFFSET_sp)
#	define __x86_DRIVERCALL_CTXFRM_OFFSET_ss		(__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame + __x86_IRET_CTXFRM_OFFSET_ss)

#	define __x86_DRIVERCALL_CTXFRM_bp	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_bp)
#	define __x86_DRIVERCALL_CTXFRM_r12	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r12)
#	define __x86_DRIVERCALL_CTXFRM_r13	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r13)
#	define __x86_DRIVERCALL_CTXFRM_r14	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r14)
#	define __x86_DRIVERCALL_CTXFRM_r15	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r15)
#	define __x86_DRIVERCALL_CTXFRM_bx	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_bx)
#	define __x86_DRIVERCALL_CTXFRM_di	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_di)
#	define __x86_DRIVERCALL_CTXFRM_r8	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r8)
#	define __x86_DRIVERCALL_CTXFRM_r9	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r9)
#	define __x86_DRIVERCALL_CTXFRM_r10	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r10)
#	define __x86_DRIVERCALL_CTXFRM_r11	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r11)
#	define __x86_DRIVERCALL_CTXFRM_dx	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_dx)
#	define __x86_DRIVERCALL_CTXFRM_cx	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_cx)
#	define __x86_DRIVERCALL_CTXFRM_ax	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_ax)
#	define __x86_DRIVERCALL_CTXFRM_si	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_si)

#	define __x86_DRIVERCALL_CTXFRM_function		(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_di)
#	define __x86_DRIVERCALL_CTXFRM_1st_argument	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_si)
#	define __x86_DRIVERCALL_CTXFRM_2nd_argument	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_dx)
#	define __x86_DRIVERCALL_CTXFRM_3rd_argument	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_cx)
#	define __x86_DRIVERCALL_CTXFRM_4th_argument	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r8)
#	define __x86_DRIVERCALL_CTXFRM_5th_argument	(__x86_DRIVERCALL_CTXFRM_OFFSET_gprs + __x86_GPRS_FRM_OFFSET_r9)

#if !defined(__ASSEMBLY__)

#	define dxc_reg_cr3		dxc_reg_cr3
#	define dxc_reg_ip			dxc_iret_frame.instruction_pointer
#	define dxc_reg_cs			dxc_iret_frame.code_segment
#	define dxc_reg_flags		dxc_iret_frame.flags
#	define dxc_reg_sp			dxc_iret_frame.stack_pointer
#	define dxc_reg_ss			dxc_iret_frame.stack_segment
#	define dxc_function		dxc_gprs.reg_di
#	define dxc_1st_argument	dxc_gprs.reg_si
#	define dxc_2nd_argument	dxc_gprs.reg_dx
#	define dxc_3rd_argument	dxc_gprs.reg_cx
#	define dxc_4th_argument	dxc_gprs.reg_r8
#	define dxc_5th_argument	dxc_gprs.reg_r9
#	define dxc_a0	dxc_1st_argument
#	define dxc_a1	dxc_2nd_argument
#	define dxc_a2	dxc_3rd_argument
#	define dxc_a3	dxc_4th_argument
#	define dxc_a4	dxc_5th_argument

_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_iret_frame, 							__x86_DRIVERCALL_CTXFRM_OFFSET_iret_frame);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_iret_frame.instruction_pointer, __x86_DRIVERCALL_CTXFRM_OFFSET_ip);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_iret_frame.code_segment, 			__x86_DRIVERCALL_CTXFRM_OFFSET_cs);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_iret_frame.flags, 					__x86_DRIVERCALL_CTXFRM_OFFSET_flags);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_iret_frame.stack_pointer, 		__x86_DRIVERCALL_CTXFRM_OFFSET_sp);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_iret_frame.stack_segment, 		__x86_DRIVERCALL_CTXFRM_OFFSET_ss);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_reg_cr3,								__x86_DRIVERCALL_CTXFRM_OFFSET_cr3);
_Static_assert_struct_layout(__arch_x86_drivercall_execution_context_t, dxc_gprs,									__x86_DRIVERCALL_CTXFRM_OFFSET_gprs);
_Static_assert_struct_sizeof(__arch_x86_drivercall_execution_context_t,													__x86_DRIVERCALL_CTXFRM_size);

#define __drivercall_argument(_ctx,_vargs,_type,_argN)	((_type) ((__arch_x86_drivercall_execution_context_t*)(ctx))->dxc_a ## _argN)

#endif /* !__ASSEMBLY__ */

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_save_machine_execution_context / __arch_x86_restore_machine_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a machine thread.
 *************************************************************************************************************/

extern asmlinkage void __arch_x86_save_machine_execution_context (__arch_x86_machine_execution_context_t* ctx) __asmlinkage;
extern asmlinkage void __arch_x86_restore_machine_execution_context (const __arch_x86_machine_execution_context_t* ctx) __asmlinkage;

#define __arch_save_machine_execution_context		__arch_x86_save_machine_execution_context
#define __arch_restore_machine_execution_context	__arch_x86_restore_machine_execution_context

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __arch_x86_save_interrupt_execution_context / __arch_x86_restore_interrupt_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a interrupt thread.
 *****************************************************************************************************************/

extern asmlinkage void __arch_x86_save_interrupt_execution_context (__arch_x86_interrupt_execution_context_t* ctx) __asmlinkage;
extern asmlinkage void __arch_x86_restore_interrupt_execution_context (const __arch_x86_interrupt_execution_context_t* ctx) __asmlinkage;

#define __arch_save_interrupt_execution_context		__arch_x86_save_interrupt_execution_context
#define __arch_restore_interrupt_execution_context	__arch_x86_restore_interrupt_execution_context

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function name : __arch_x86_save_kernel_execution_context / __arch_x86_restore_kernel_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a kernel thread.
 **********************************************************************************************************/

typedef struct kernel_execution_context kernel_execution_context_t;

extern asmlinkage void __arch_x86_save_kernel_execution_context (kernel_execution_context_t* kctx) __asmlinkage;
extern asmlinkage void __arch_x86_restore_kernel_execution_context (const kernel_execution_context_t* kctx) __asmlinkage;

#define __arch_save_kernel_execution_context		__arch_x86_save_kernel_execution_context
#define __arch_restore_kernel_execution_context	__arch_x86_restore_kernel_execution_context

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************************
 * Function name : __arch_x86_save_interrupt_thread_execution_context / __arch_x86_restore_interrupt_thread_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a interrupt thread.
 ******************************************************************************************************************************/

typedef struct interrupt_thread_execution_context interrupt_thread_execution_context_t;

extern asmlinkage void __arch_x86_save_interrupt_thread_execution_context (interrupt_thread_execution_context_t* kctx) __asmlinkage;
extern asmlinkage void __arch_x86_restore_interrupt_thread_execution_context (const interrupt_thread_execution_context_t* kctx) __asmlinkage;

#define __arch_save_interrupt_thread_execution_context		__arch_x86_save_interrupt_thread_execution_context
#define __arch_restore_interrupt_thread_execution_context	__arch_x86_restore_interrupt_thread_execution_context

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function name : __arch_x86_save_system_execution_context / __arch_x86_restore_system_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a system thread.
 **********************************************************************************************************/

typedef struct system_execution_context system_execution_context_t;

extern asmlinkage void __arch_x86_save_system_execution_context (system_execution_context_t* sctx) __asmlinkage;
extern asmlinkage void __arch_x86_restore_system_execution_context (const system_execution_context_t* sctx) __asmlinkage;

#define __arch_save_system_execution_context		__arch_x86_save_system_execution_context
#define __arch_restore_system_execution_context	__arch_x86_restore_system_execution_context

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function name : __arch_x86_save_driver_execution_context / __arch_x86_restore_driver_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a driver thread.
 **********************************************************************************************************/

typedef struct driver_execution_context driver_execution_context_t;

extern asmlinkage void __arch_x86_save_driver_execution_context (driver_execution_context_t* dctx) __asmlinkage;
extern asmlinkage void __arch_x86_restore_driver_execution_context (const driver_execution_context_t* dctx) __asmlinkage;

#define __arch_save_driver_execution_context		__arch_x86_save_driver_execution_context
#define __arch_restore_driver_execution_context	__arch_x86_restore_driver_execution_context

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function name : __arch_x86_save_userland_execution_context / __arch_x86_restore_userland_execution_context
 * Description   : Save and restore the execution environment (i.e. context) of a (userspace) userland thread.
 *******************************************************************************************************************/

typedef struct userland_execution_context userland_execution_context_t;

extern asmlinkage void __arch_x86_save_userland_execution_context (userland_execution_context_t* uctx);
extern asmlinkage void __arch_x86_restore_userland_execution_context (const userland_execution_context_t* uctx) __asmlinkage;

#define __arch_save_userland_execution_context		__arch_x86_save_userland_execution_context
#define __arch_restore_userland_execution_context	__arch_x86_restore_userland_execution_context

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function name : __arch_x86_switch_kernel_execution_context / __arch_x86_switch_userland_execution_context
 * Description   : Perform a context switch of a kernel / userland thread.
 ***************************************************************************************************************/

extern asmlinkage void __arch_x86_switch_kernel_execution_context
	(__arch_x86_kernel_execution_context_t* from_kctx, __arch_x86_kernel_execution_context_t* to_kctx) __asmlinkage;

extern asmlinkage void __arch_x86_switch_userland_execution_context
	(__arch_x86_userland_execution_context_t* from_ctx, __arch_x86_userland_execution_context_t* to_ctx) __asmlinkage;

#define __arch_switch_kernel_execution_context		__arch_x86_switch_kernel_execution_context
#define __arch_switch_userland_execution_context	__arch_x86_switch_userland_execution_context

extern void __x86_print_machine_execution_context (const __arch_x86_machine_execution_context_t *const machine_ctx);

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_EXECUTION_CONTEXT_REGISTERS_H__ */
