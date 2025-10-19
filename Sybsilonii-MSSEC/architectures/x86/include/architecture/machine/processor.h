
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    processor.h                                                                     **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_PROCESSOR_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_PROCESSOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/check_arch.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/memory-management/mm_page_flags.h>
#ifndef __ASSEMBLY__
#include <types.h>
#include <architecture/types.h>
#include <memory_allocator.h>
#include <utilities/function_macros.h>
#include <assertion.h>
#include <error-handling/error.h>
#include <debug/debug_trace_print.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __ARCH_HAS_CPU_PAUSE_SUPPORT__

#define __arch_x86_FLAGS_IDX_CF		0
#define __arch_x86_FLAGS_IDX_PF		1
#define __arch_x86_FLAGS_IDX_AF		2
#define __arch_x86_FLAGS_IDX_ZF		3
#define __arch_x86_FLAGS_IDX_SF		4
#define __arch_x86_FLAGS_IDX_TF		5
#define __arch_x86_FLAGS_IDX_IF		6
#define __arch_x86_FLAGS_IDX_DF		7
#define __arch_x86_FLAGS_IDX_OF		8
#define __arch_x86_FLAGS_IDX_IOPL	9
#define __arch_x86_FLAGS_IDX_NT		10
#define __arch_x86_FLAGS_IDX_RF		11
#define __arch_x86_FLAGS_IDX_VM		12
#define __arch_x86_FLAGS_IDX_AC		13
#define __arch_x86_FLAGS_IDX_VIF		14
#define __arch_x86_FLAGS_IDX_VIP		15
#define __arch_x86_FLAGS_IDX_ID		16

#ifdef __x86_64__
#	define ARCH_X86_CPU_IDX_flags		0
#else	/* __i386__ */
#	define ARCH_X86_CPU_IDX_flags		0
#endif /* __x86_64__ */

#ifdef __x86_64__
#	define __x86_GPR_SIZE				8
#	define __x86_NR_CALLEE_SAVE_GPRS	6
#	define __x86_NR_CALLER_SAVE_GPRS	9
#else	/* __i386__ */
#	define __x86_GPR_SIZE				4
#	define __x86_NR_CALLEE_SAVE_GPRS	2
#	define __x86_NR_CALLER_SAVE_GPRS	5
#endif /* __x86_64__ */

#define __x86_NR_PRESERVED_GPRS	__x86_NR_CALLEE_SAVE_GPRS
#define __x86_NR_VOLATILE_GPRS	__x86_NR_CALLER_SAVE_GPRS
#define __x86_NR_GPRS				(__x86_NR_CALLEE_SAVE_GPRS + __x86_NR_CALLER_SAVE_GPRS)

/*
 * Flags (E/RFLAGS) register.
 */
#define __arch_x86_FLAGS_CF		(1 << 0)		/* Carry Flag */
#define __arch_x86_FLAGS_PF		(1 <<	2)		/* Parity Flag */
#define __arch_x86_FLAGS_AF		(1	<< 4)		/* Adjust Flag */
#define __arch_x86_FLAGS_ZF		(1	<< 6)		/* Zero Flag */
#define __arch_x86_FLAGS_SF		(1	<< 7)		/* Sign Flag */
#define __arch_x86_FLAGS_TF		(1	<< 8)		/* Trap Flag (single step execution) */
#define __arch_x86_FLAGS_IF		(1	<< 9)		/* Interrupt Enable Flag */
#define __arch_x86_FLAGS_DF		(1	<< 10)	/* Direction Flag */
#define __arch_x86_FLAGS_OF		(1	<< 11)	/* Overflow Flag */
#define __arch_x86_FLAGS_IOPL		(1	<< 12)	/* I/O Privilege Level */
#define __arch_x86_FLAGS_NT		(1	<< 14)	/* Nested Task Flag */
#define __arch_x86_FLAGS_RF		(1	<< 16)	/* Resume Flag */
#define __arch_x86_FLAGS_VM		(1	<< 17)	/* Virtual 8086 Mode Flag */
#define __arch_x86_FLAGS_AC		(1	<< 18)	/* Alignment Check Flag */
#define __arch_x86_FLAGS_VIF		(1	<< 19)	/* Virtual Interrupt Flag */
#define __arch_x86_FLAGS_VIP		(1	<< 20)	/* Virtual Interrupt Pending Flag */
#define __arch_x86_FLAGS_ID		(1	<< 21)	/* CPUID instruction Support Flag */

/* Control registers (CR0, CR2, CR3, and CR4) determine operating mode of the processor and
 * the characteristics of the currently executing task.
 * NOTE on manipulation Conrol Register (CRs): When loading a control register,
 * reserved bits should always be set to the values previously read. */

/*
 * Control Register 0:
 * Contains system control flags that control operating mode and states of the processor.
 */
#define __arch_x86_CR0_PE		(1 << 0)		/* Protection Enable */
#define __arch_x86_CR0_MP		(1 << 1)		/* Monitor Coprocessor */
#define __arch_x86_CR0_EM		(1 << 2)		/* Emulation */
#define __arch_x86_CR0_TS		(1 << 3)		/* Task Switched */
#define __arch_x86_CR0_ET		(1 << 4)		/* Extension Type */
#define __arch_x86_CR0_NE		(1 << 5)		/* Numeric Error */
#define __arch_x86_CR0_WP		(1 << 16)	/* Write Protect */
#define __arch_x86_CR0_AM		(1 << 18)	/* Alignment Mask */
#define __arch_x86_CR0_NW		(1 << 29)	/* Not Write-through */
#define __arch_x86_CR0_CD		(1 << 30)	/*	Cache Disable */
#define __arch_x86_CR0_PG		(1 << 31)	/* Paging */

/* Control Register 2:
 * Contains the page-fault linear address (the linear address that caused a page fault). */

/*
 * Control Register 3:
 * Contains the physical address of the base of the page directory (PDBR) aligned to
 * a page size (4KiB) and two flags (PCD and PWT) which control caching of that paging
 * structure in the processor's internal data caches.
 */
#define __arch_x86_CR3_PCID_MASK		((1ul << 12) - 1)						/* Process Control ID (PCID) mask */
#define __arch_x86_CR3_PCID(value)	((value) & ((1ul << 12) - 1))		/* Process Control ID (PCID) */
#define __arch_x86_CR3_PWT				(1 << 3)									/* Page-level Write-Through */
#define __arch_x86_CR3_PCD				(1 << 4)									/* Page-level Cache Disable */
#define __arch_x86_CR3_PDBP(value)	((value) & ~((1ul << 12) - 1))	/* Page-Directory Base Pointer */

/*
 * Control Register 4:
 * Contains a group of flags that enable several architectural extensions, and indicate
 * operating system or executive support for specific processor capabilities.
 */
#define __arch_x86_CR4_VME				(1 << 0)		/* Virtual-8086 Mode Extension */
#define __arch_x86_CR4_PVI				(1 << 1)		/* Protected-Mode Virtual Interrupt */
#define __arch_x86_CR4_TSD				(1 << 2)		/* Time-Stamp Disable */
#define __arch_x86_CR4_DE				(1 << 3)		/* Debugging Extensions */
#define __arch_x86_CR4_PSE				(1 << 4)		/* Page Size Extensions */
#define __arch_x86_CR4_PAE				(1 << 5)		/* Physical Address Extension */
#define __arch_x86_CR4_MCE				(1 << 6)		/* Machine-Check Enable */
#define __arch_x86_CR4_PGE				(1 << 7)		/* Page Global Enable */
#define __arch_x86_CR4_PCE				(1 << 8)		/* Performance-Monitoring Counter Enable */
#define __arch_x86_CR4_OSFXSR			(1 << 9)		/* Operating System Support for FXSAVE and FXRSTOR instructions */
#define __arch_x86_CR4_OSXMMEXCPT	(1 << 10)	/* Operating System Support for Unmasked SIMD Floating-Point Exceptions */
#define __arch_x86_CR4_UMIP			(1 << 11)	/* User-Mode Instruction Prevention */
#define __arch_x86_CR4_VMXE			(1 << 12)	/* VMX-Enable */
#define __arch_x86_CR4_SMXE			(1 << 14)	/* SMX-Enable */
#define __arch_x86_CR4_FSGSBASE		(1 << 16)	/* FSGSBASE-Enable */
#define __arch_x86_CR4_PCIDE			(1 << 17)	/* PCID-Enable */
#define __arch_x86_CR4_OSXSAVE		(1 << 18)	/* XSAVE and Processor Extended States-Enable */
#define __arch_x86_CR4_SMEP			(1 << 20)	/* SMEP-Enable */
#define __arch_x86_CR4_SMAP			(1 << 21)	/* SMAP-Enable */
#define __arch_x86_CR4_PKE				(1 << 22)	/* Protection Key Enable */

/*
 * Control Register 8:
 * Provides read and write access to the Task Priority Register (TPR). It specifies the
 * priority threshold value that operating systems use to control the priority class of
 * external interrupts allowed to interrupt the processor. This register is available only
 * in 64-bit mode. However, interrupt filtering continues to apply in compatibility mode.
 */
#define __arch_x86_CR8_TPL_SHIFT			4
#define __arch_x86_CR8_TPL_NR_LEVELS	(1ul << __arch_x86_CR8_TPL_SHIFT)
#define __arch_x86_CR8_TPL(value)		((value) & (__arch_x86_CR8_TPL_NR_LEVELS - 1))	/* Task Priority Level */

#	define __arch_x86_asm_restore_CR8(_src,_tmp)			\
		mov	__x86_CTXFRM_OFFSET_cr8(_src), _tmp		;	\
		mov	_tmp, %cr8

/* NOTE: The order of stack pushes and pops done by the assembly macros below (e.g. __arch_x86_asm_push_volatile_registers_macro
 * __arch_x86_asm_pop_preserved_registers_macro) and must follow the indices of the stores and loads versions respectively of these
 * macros (e.g. __arch_x86_asm_store_preserved_registers_macro and __arch_x86_asm_load_preserved_registers_macro).
 * By changing either you must change the other. In other words, both macros should produce the same exact stackframe layout. */

#ifdef __x86_64__

#	define __arch_x86_asm_push_preserved_registers_macro	\
		push	%reg_bx		;	\
		push	%reg_r15		;	\
		push	%reg_r14		;	\
		push	%reg_r13		;	\
		push	%reg_r12		;	\
		push	%reg_bp

#	define __arch_x86_asm_push_volatile_registers_macro	\
		push	%reg_si		;	\
		push	%reg_ax		;	\
		push	%reg_cx		;	\
		push	%reg_dx		;	\
		push	%reg_r11		;	\
		push	%reg_r10		;	\
		push	%reg_r9		;	\
		push	%reg_r8		;	\
		push	%reg_di

#	define __arch_x86_asm_pop_preserved_registers_macro	\
		pop	%reg_bp		;	\
		pop	%reg_r12		;	\
		pop	%reg_r13		;	\
		pop	%reg_r14		;	\
		pop	%reg_r15		;	\
		pop	%reg_bx

#	define __arch_x86_asm_pop_volatile_registers_macro		\
		pop	%reg_di		;	\
		pop	%reg_r8		;	\
		pop	%reg_r9		;	\
		pop	%reg_r10		;	\
		pop	%reg_r11		;	\
		pop	%reg_dx		;	\
		pop	%reg_cx		;	\
		pop	%reg_ax		;	\
		pop	%reg_si

#	define __arch_x86_asm_store_preserved_registers_macro(_reg,_offset)	\
		mov	%reg_bx, 	((_offset) - 0*8)(_reg)		;	\
		mov	%reg_r15,	((_offset) - 1*8)(_reg)		;	\
		mov	%reg_r14,	((_offset) - 2*8)(_reg)		;	\
		mov	%reg_r13,	((_offset) - 3*8)(_reg)		;	\
		mov	%reg_r12,	((_offset) - 4*8)(_reg)		;	\
		mov	%reg_bp, 	((_offset) - 5*8)(_reg)

#	define __arch_x86_asm_store_volatile_registers_macro(_reg,_offset)	\
		mov	%reg_si, 	((_offset) - 0*8)(_reg)		;	\
		mov	%reg_ax, 	((_offset) - 1*8)(_reg)		;	\
		mov	%reg_cx, 	((_offset) - 2*8)(_reg)		;	\
		mov	%reg_dx, 	((_offset) - 3*8)(_reg)		;	\
		mov	%reg_r11,	((_offset) - 4*8)(_reg)		;	\
		mov	%reg_r10,	((_offset) - 5*8)(_reg)		;	\
		mov	%reg_r9,		((_offset) - 6*8)(_reg)		;	\
		mov	%reg_r8, 	((_offset) - 7*8)(_reg)		;	\
		mov	%reg_di, 	((_offset) - 8*8)(_reg)

#	define __arch_x86_asm_restore_preserved_registers_macro(_reg,_offset)	\
		mov	((_offset) + 5*8)(_reg), %reg_bx			;	\
		mov	((_offset) + 4*8)(_reg), %reg_r15		;	\
		mov	((_offset) + 3*8)(_reg), %reg_r14		;	\
		mov	((_offset) + 2*8)(_reg), %reg_r13		;	\
		mov	((_offset) + 1*8)(_reg), %reg_r12		;	\
		mov	((_offset) + 0*8)(_reg), %reg_bp

#	define __arch_x86_asm_restore_volatile_registers_macro(_reg,_offset)		\
		mov	((_offset) + 8*8)(_reg), %reg_si			;	\
		mov	((_offset) + 7*8)(_reg), %reg_ax			;	\
		mov	((_offset) + 6*8)(_reg), %reg_cx			;	\
		mov	((_offset) + 5*8)(_reg), %reg_dx			;	\
		mov	((_offset) + 4*8)(_reg), %reg_r11		;	\
		mov	((_offset) + 3*8)(_reg), %reg_r10		;	\
		mov	((_offset) + 2*8)(_reg), %reg_r9			;	\
		mov	((_offset) + 1*8)(_reg), %reg_r8			;	\
		mov	((_offset) + 0*8)(_reg), %reg_di

#	define __arch_x86_asm_copy_preserved_to_machine_ctx_macro(_src, _offset, _dst, _tmp)	\
		mov	((_offset) + 5*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_bx(_dst)		;	\
		mov	((_offset) + 4*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r15(_dst)		;	\
		mov	((_offset) + 3*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r14(_dst)		;	\
		mov	((_offset) + 2*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r13(_dst)		;	\
		mov	((_offset) + 1*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r12(_dst)		;	\
		mov	((_offset) + 0*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_bp(_dst)

#	define __arch_x86_asm_copy_volatile_to_machine_ctx_macro(_src, _offset, _dst, _tmp)		\
		mov	((_offset) + 8*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_si(_dst)		;	\
		mov	((_offset) + 7*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_ax(_dst)		;	\
		mov	((_offset) + 6*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_cx(_dst)		;	\
		mov	((_offset) + 5*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_dx(_dst)		;	\
		mov	((_offset) + 4*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r11(_dst)		;	\
		mov	((_offset) + 3*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r10(_dst)		;	\
		mov	((_offset) + 2*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r9(_dst)		;	\
		mov	((_offset) + 1*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_r8(_dst)		;	\
		mov	((_offset) + 0*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_di(_dst)

#	define __arch_x86_asm_copy_segment_registers_to_machine_ctx_macro(_src, _offset, _dst, _tmp)	\
		mov	((_offset) + 4*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_ds(_dst)		;	\
		mov	((_offset) + 3*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_es(_dst)		;	\
		mov	((_offset) + 2*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_fs(_dst)		;	\
		mov	((_offset) + 1*8)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_gs(_dst)		;	\
		mov	((_offset) + 0*8)(_src), _tmp

#	define __arch_x86_asm_save_preserved_to_machine_ctx_macro(_dst)		\
		mov	%reg_bx, __x86_CTXFRM_OFFSET_bx(_dst)							;	\
		mov	%reg_r15, __x86_CTXFRM_OFFSET_r15(_dst)						;	\
		mov	%reg_r14, __x86_CTXFRM_OFFSET_r14(_dst)						;	\
		mov	%reg_r13, __x86_CTXFRM_OFFSET_r13(_dst)						;	\
		mov	%reg_r12, __x86_CTXFRM_OFFSET_r12(_dst)						;	\
		mov	%reg_bp, __x86_CTXFRM_OFFSET_bp(_dst)

#	define __arch_x86_asm_save_volatile_to_machine_ctx_macro(_dst)		\
		mov	%reg_si, __x86_CTXFRM_OFFSET_si(_dst)						;	\
		mov	%reg_ax, __x86_CTXFRM_OFFSET_ax(_dst)						;	\
		mov	%reg_cx, __x86_CTXFRM_OFFSET_cx(_dst)						;	\
		mov	%reg_r11, __x86_CTXFRM_OFFSET_r11(_dst)					;	\
		mov	%reg_r10, __x86_CTXFRM_OFFSET_r10(_dst)					;	\
		mov	%reg_r9, __x86_CTXFRM_OFFSET_r9(_dst)						;	\
		mov	%reg_r8, __x86_CTXFRM_OFFSET_r8(_dst)						;	\
		mov	%reg_di, __x86_CTXFRM_OFFSET_di(_dst)						;	\
		mov	%reg_dx, __x86_CTXFRM_OFFSET_dx(_dst)

#	define __arch_x86_asm_save_segment_registers_to_machine_ctx_macro(_dst)		\
		mov	%reg_ds, __x86_CTXFRM_OFFSET_ds(_dst)									;	\
		mov	%reg_es, __x86_CTXFRM_OFFSET_es(_dst)									;	\
		mov	%reg_fs, __x86_CTXFRM_OFFSET_fs(_dst)									;	\
		mov	%reg_gs, __x86_CTXFRM_OFFSET_gs(_dst)

#	define __arch_x86_asm_restore_preserved_from_machine_ctx_macro(_src)		\
		mov	__x86_CTXFRM_OFFSET_bx(_src), %reg_bx		;	\
		mov	__x86_CTXFRM_OFFSET_r15(_src), %reg_r15	;	\
		mov	__x86_CTXFRM_OFFSET_r14(_src), %reg_r14	;	\
		mov	__x86_CTXFRM_OFFSET_r13(_src), %reg_r13	;	\
		mov	__x86_CTXFRM_OFFSET_r12(_src), %reg_r12	;	\
		mov	__x86_CTXFRM_OFFSET_bp(_src), %reg_bp

#	define __arch_x86_asm_restore_volatile_from_machine_ctx_macro(_src)		\
		mov	__x86_CTXFRM_OFFSET_si(_src), %reg_si		;	\
		mov	__x86_CTXFRM_OFFSET_ax(_src), %reg_ax		;	\
		mov	__x86_CTXFRM_OFFSET_cx(_src), %reg_cx		;	\
		mov	__x86_CTXFRM_OFFSET_r11(_src), %reg_r11	;	\
		mov	__x86_CTXFRM_OFFSET_r10(_src), %reg_r10	;	\
		mov	__x86_CTXFRM_OFFSET_r9(_src), %reg_r9		;	\
		mov	__x86_CTXFRM_OFFSET_r8(_src), %reg_r8		;	\
		mov	__x86_CTXFRM_OFFSET_di(_src), %reg_di		;	\
		mov	__x86_CTXFRM_OFFSET_dx(_src), %reg_dx

#	define __arch_x86_asm_restore_segment_registers_from_machine_ctx_macro(_src)	\
		mov	__x86_CTXFRM_OFFSET_ds(_src), %reg_ds		;	\
		mov	__x86_CTXFRM_OFFSET_es(_src), %reg_es		;	\
		mov	__x86_CTXFRM_OFFSET_fs(_src), %reg_fs		;	\
		mov	__x86_CTXFRM_OFFSET_gs(_src), %reg_gs

#	define __arch_x86_asm_clear_preserved_registers_macro	\
		xor	%reg_bx, %reg_bx		;	\
		xor	%reg_r15, %reg_r15	;	\
		xor	%reg_r14, %reg_r14	;	\
		xor	%reg_r13, %reg_r13	;	\
		xor	%reg_r12, %reg_r12	;	\
		xor	%reg_bp, %reg_bp

#	define __arch_x86_asm_clear_volatile_registers_macro	\
		xor	%reg_si, %reg_si		;	\
		xor	%reg_ax,	%reg_ax		;	\
		xor	%reg_cx,	%reg_cx		;	\
		xor	%reg_dx,	%reg_dx		;	\
		xor	%reg_r11, %reg_r11	;	\
		xor	%reg_r10, %reg_r10	;	\
		xor	%reg_r9, %reg_r9		;	\
		xor	%reg_r8, %reg_r8		;	\
		xor	%reg_di, %reg_di

#else /* __i386__ */

#	define __arch_x86_asm_push_preserved_registers_macro	\
		push	%reg_bx		;	\
		push	%reg_bp

#	define __arch_x86_asm_push_volatile_registers_macro	\
		push	%reg_si		;	\
		push	%reg_ax		;	\
		push	%reg_cx		;	\
		push	%reg_dx		;	\
		push	%reg_di

#	define __arch_x86_asm_pop_preserved_registers_macro	\
		pop	%reg_bp		;	\
		pop	%reg_bx

#	define __arch_x86_asm_pop_volatile_registers_macro		\
		pop	%reg_di		;	\
		pop	%reg_dx		;	\
		pop	%reg_cx		;	\
		pop	%reg_ax		;	\
		pop	%reg_si

#	define __arch_x86_asm_store_preserved_registers_macro(_reg,_offset)	\
		mov	%reg_bx, ((_offset) - 0*4)(_reg)		;	\
		mov	%reg_bp, ((_offset) - 1*4)(_reg)

#	define __arch_x86_asm_store_volatile_registers_macro(_reg,_offset)	\
		mov	%reg_di,	((_offset) - 0*4)(_reg)		;	\
		mov	%reg_dx,	((_offset) - 1*4)(_reg)		;	\
		mov	%reg_cx,	((_offset) - 2*4)(_reg)		;	\
		mov	%reg_ax,	((_offset) - 3*4)(_reg)		;	\
		mov	%reg_si,	((_offset) - 4*4)(_reg)

#	define __arch_x86_asm_restore_preserved_registers_macro(_reg,_offset)	\
		mov	((_offset) + 1*4)(_reg), %reg_bx		;	\
		mov	((_offset) + 0*4)(_reg), %reg_bp

#	define __arch_x86_asm_restore_volatile_registers_macro(_reg,_offset)		\
		mov	((_offset) + 4*4)(_reg), %reg_si		;	\
		mov	((_offset) + 3*4)(_reg), %reg_ax		;	\
		mov	((_offset) + 2*4)(_reg), %reg_cx		;	\
		mov	((_offset) + 1*4)(_reg), %reg_dx		;	\
		mov	((_offset) + 0*4)(_reg), %reg_di

#	define __arch_x86_asm_copy_preserved_to_machine_ctx_macro(_src, _offset, _dst, _tmp)	\
		mov	((_offset) + 1*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_bx(_dst)		;	\
		mov	((_offset) + 0*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_bp(_dst)

#	define __arch_x86_asm_copy_volatile_to_machine_ctx_macro(_src, _offset, _dst, _tmp)		\
		mov	((_offset) + 4*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_si(_dst)		;	\
		mov	((_offset) + 3*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_ax(_dst)		;	\
		mov	((_offset) + 2*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_cx(_dst)		;	\
		mov	((_offset) + 1*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_dx(_dst)		;	\
		mov	((_offset) + 0*4)(_src), tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_di(_dst)

#	define __arch_x86_asm_copy_segment_registers_to_machine_ctx_macro(_src, _offset, _dst, _tmp)	\
		mov	((_offset) + 4*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_ds(_dst)		;	\
		mov	((_offset) + 3*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_es(_dst)		;	\
		mov	((_offset) + 2*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_fs(_dst)		;	\
		mov	((_offset) + 1*4)(_src), _tmp				;	\
		mov	_tmp, __x86_CTXFRM_OFFSET_gs(_dst)		;	\
		mov	((_offset) + 0*4)(_src), _tmp

#	define __arch_x86_asm_restore_preserved_from_machine_ctx_macro(_src)	\
		mov	__x86_CTXFRM_OFFSET_bx(_src), %reg_bx		;	\
		mov	__x86_CTXFRM_OFFSET_bp(_src), %reg_bp

#	define __arch_x86_asm_restore_volatile_from_machine_ctx_macro(_src)	\
		mov	__x86_CTXFRM_OFFSET_si(_src), %reg_si		;	\
		mov	__x86_CTXFRM_OFFSET_ax(_src), %reg_ax		;	\
		mov	__x86_CTXFRM_OFFSET_cx(_src), %reg_cx		;	\
		mov	__x86_CTXFRM_OFFSET_dx(_src), %reg_dx		;	\
		mov	__x86_CTXFRM_OFFSET_di(_src), %reg_di

#	define __arch_x86_asm_restore_segment_registers_from_machine_ctx_macro(_src)	\
		mov	__x86_CTXFRM_OFFSET_ds(_src), %reg_ds		;	\
		mov	__x86_CTXFRM_OFFSET_es(_src), %reg_es		;	\
		mov	__x86_CTXFRM_OFFSET_fs(_src), %reg_fs		;	\
		mov	__x86_CTXFRM_OFFSET_gs(_src), %reg_gs

#	define __arch_x86_asm_clear_preserved_registers_macro	\
		xor	%reg_bx, %reg_bx		;	\
		xor	%reg_bp, %reg_bp

#	define __arch_x86_asm_clear_volatile_registers_macro	\
		xor	%reg_si, %reg_si		;	\
		xor	%reg_ax,	%reg_ax		;	\
		xor	%reg_cx,	%reg_cx		;	\
		xor	%reg_dx,	%reg_dx		;	\
		xor	%reg_di, %reg_di

#endif /* __x86_64__ */

/* The stackframe layout produced by this macro should match
 * the same exact layout produced by `__arch_x86_store_GPRs_macro' below.
 */
#	define __arch_x86_asm_push_GPRs_macro					\
	__arch_x86_asm_push_volatile_registers_macro		;	\
	__arch_x86_asm_push_preserved_registers_macro

/* The stackframe layout produced by this macro should match
 * the same exact layout produced by `__arch_x86_restore_GPRs_macro' below.
 */
#	define __arch_x86_asm_pop_GPRs_macro					\
	__arch_x86_asm_pop_preserved_registers_macro		;	\
	__arch_x86_asm_pop_volatile_registers_macro

/* The stackframe layout produced by this macro should match
 * the same exact layout produced by `__arch_x86_push_GPRs_macro' above.
 */
#	define __arch_x86_asm_store_GPRs_macro(_reg,_offset)																				\
	__arch_x86_asm_store_volatile_registers_macro(_reg,_offset)																	;	\
	__arch_x86_asm_store_preserved_registers_macro(_reg,_offset - __x86_NR_CALLER_SAVE_GPRS * __x86_GPR_SIZE)

/* The stack layout produced by the macros `__arch_x86_push_GPRs_macro' and `__arch_x86_store_GPRs_macro' above:

        on x86-64:                                               on i386:

	.-----------------.  <- Bottom of stack ->  .-----------------.
	|       RSI       |     (high address)      |       ESI       |
   |-----------------|                         |-----------------|
   |       RAX       |                         |       EAX       |
   |-----------------|                         |-----------------|
   |       RCX       |                         |       ECX       |
   |-----------------|                         |-----------------|
   |       RDX       |                         |       EDX       |
   |-----------------|                         |-----------------|
   |       R11       |                         |       EDI       |
   |-----------------|                         |-----------------|
   |       R10       |                         |       EBX       |
   |-----------------|                         |-----------------|
   |       R9        |                         |       EBP       |
   |-----------------|                         .-----------------. <- Top of stack (low address)
   |       R8        |
   |-----------------|
   |       RDI       |
   |-----------------|
   |       RBX       |
   |-----------------|
   |       R15       |
   |-----------------|
   |       R14       |
   |-----------------|
   |       R13       |
   |-----------------|
   |       R12       |
   |-----------------|
   |       RBP       |
   .-----------------. <- Top of stack (low address)
*/

/* The stackframe layout produced by this macro should match
 * the same exact layout produced by `__arch_x86_pop_GPRs_macro' above.
 */
#	define __arch_x86_asm_restore_GPRs_macro(_reg,_offset)																				\
	__arch_x86_asm_restore_preserved_registers_macro(_reg,_offset)																	;	\
	__arch_x86_asm_restore_volatile_registers_macro(_reg,_offset + __x86_NR_CALLEE_SAVE_GPRS * __x86_GPR_SIZE)

#	define __arch_x86_asm_copy_GPRs_to_machine_ctx_macro(_src, _offset, _dst, _tmp)																\
	__arch_x86_asm_copy_preserved_to_machine_ctx_macro(_src, _offset, _dst, _tmp)																;	\
	__arch_x86_asm_copy_volatile_to_machine_ctx_macro(_src, _offset + __x86_NR_CALLEE_SAVE_GPRS * __x86_GPR_SIZE, _dst, _tmp)

#	define __arch_x86_asm_save_GPRs_to_machine_ctx_macro(_dst)		\
	__arch_x86_asm_save_preserved_to_machine_ctx_macro(_dst)		;	\
	__arch_x86_asm_save_volatile_to_machine_ctx_macro(_dst)

#	define __arch_x86_asm_restore_machine_ctx_to_GPRs_macro(_src)		\
	__arch_x86_asm_restore_preserved_from_machine_ctx_macro(_src)	;	\
	__arch_x86_asm_restore_volatile_from_machine_ctx_macro(_src)

#	define __arch_x86_asm_clear_GPRs_macro						\
	__arch_x86_asm_clear_volatile_registers_macro		;	\
	__arch_x86_asm_clear_preserved_registers_macro

#	define __arch_x86_asm_restore_state_on_context_switch_macro(_src)			\
	__arch_x86_asm_restore_CR8(_src, %reg_ax)										;	\
	__arch_x86_asm_restore_machine_ctx_to_GPRs_macro(_src)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

/* NOTE: The `__arch_x86_preserved_gprs' structure's layout must match the exact layout that is
 * created by the `__arch_x86_asm_push_preserved_registers_macro' and `__arch_x86_asm_pop_preserved_registers_macro' macros above.
 */
typedef struct __arch_x86_preserved_gprs {	/* callee-save registers */
	unsigned long	reg_bp;
#ifdef __x86_64__
	unsigned long	reg_r12;
	unsigned long	reg_r13;
	unsigned long	reg_r14;
	unsigned long	reg_r15;
#endif /* __x86_64__ */
	unsigned long	reg_bx;
} __arch_x86_preserved_gprs_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_preserved_gprs_t' above. */
#ifdef __x86_64__
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_bp		0
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_r12	(__x86_PRESERVED_GPRS_FRM_OFFSET_bp		+ 8)
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_r13	(__x86_PRESERVED_GPRS_FRM_OFFSET_r12	+ 8)
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_r14	(__x86_PRESERVED_GPRS_FRM_OFFSET_r13	+ 8)
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_r15	(__x86_PRESERVED_GPRS_FRM_OFFSET_r14	+ 8)
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_bx		(__x86_PRESERVED_GPRS_FRM_OFFSET_r15	+ 8)
#	define __x86_PRESERVED_GPRS_FRM_size			(__x86_PRESERVED_GPRS_FRM_OFFSET_bx		+ 8)
#else /* __i386__ */
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_bp		0
#	define __x86_PRESERVED_GPRS_FRM_OFFSET_bx		(__x86_PRESERVED_GPRS_FRM_OFFSET_bp		+ 4)
#	define __x86_PRESERVED_GPRS_FRM_size			(__x86_PRESERVED_GPRS_FRM_OFFSET_bx		+ 4)
#endif /* __x86_64__ */

#ifndef __ASSEMBLY__

_Static_assert_struct_layout(__arch_x86_preserved_gprs_t, reg_bp,		__x86_PRESERVED_GPRS_FRM_OFFSET_bp);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_preserved_gprs_t, reg_r12,	__x86_PRESERVED_GPRS_FRM_OFFSET_r12);
_Static_assert_struct_layout(__arch_x86_preserved_gprs_t, reg_r13,	__x86_PRESERVED_GPRS_FRM_OFFSET_r13);
_Static_assert_struct_layout(__arch_x86_preserved_gprs_t, reg_r14,	__x86_PRESERVED_GPRS_FRM_OFFSET_r14);
_Static_assert_struct_layout(__arch_x86_preserved_gprs_t, reg_r15,	__x86_PRESERVED_GPRS_FRM_OFFSET_r15);
#endif /* __x86_64__ */
_Static_assert_struct_layout(__arch_x86_preserved_gprs_t, reg_bx,		__x86_PRESERVED_GPRS_FRM_OFFSET_bx);
_Static_assert_struct_sizeof(__arch_x86_preserved_gprs_t,				__x86_PRESERVED_GPRS_FRM_size);

/* NOTE: The `__arch_x86_volatile_gprs' structure's layout must match the exact layout that is
 * created by the `__arch_x86_asm_push_volatile_registers_macro' and `__arch_x86_asm_pop_volatile_registers_macro' macros above.
 */
typedef struct __arch_x86_volatile_gprs {		/* caller-save registers */
	unsigned long	reg_di;
#ifdef __x86_64__
	unsigned long	reg_r8;
	unsigned long	reg_r9;
	unsigned long	reg_r10;
	unsigned long	reg_r11;
#endif /* __x86_64__ */
	unsigned long	reg_dx;
	unsigned long	reg_cx;
	unsigned long	reg_ax;
	unsigned long	reg_si;
} __arch_x86_volatile_gprs_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_volatile_gprs_t' above. */
#ifdef __x86_64__
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_di		0
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_r8		(__x86_VOLATILE_GPRS_FRM_OFFSET_di	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_r9		(__x86_VOLATILE_GPRS_FRM_OFFSET_r8	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_r10		(__x86_VOLATILE_GPRS_FRM_OFFSET_r9	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_r11		(__x86_VOLATILE_GPRS_FRM_OFFSET_r10	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_dx		(__x86_VOLATILE_GPRS_FRM_OFFSET_r11	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_cx		(__x86_VOLATILE_GPRS_FRM_OFFSET_dx	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_ax		(__x86_VOLATILE_GPRS_FRM_OFFSET_cx	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_si		(__x86_VOLATILE_GPRS_FRM_OFFSET_ax	+ 8)
#	define __x86_VOLATILE_GPRS_FRM_size				(__x86_VOLATILE_GPRS_FRM_OFFSET_si	+ 8)
#else /* __i386__ */
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_di		0
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_dx		(__x86_VOLATILE_GPRS_FRM_OFFSET_di	+ 4)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_cx		(__x86_VOLATILE_GPRS_FRM_OFFSET_dx	+ 4)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_ax		(__x86_VOLATILE_GPRS_FRM_OFFSET_cx	+ 4)
#	define __x86_VOLATILE_GPRS_FRM_OFFSET_si		(__x86_VOLATILE_GPRS_FRM_OFFSET_ax	+ 4)
#	define __x86_VOLATILE_GPRS_FRM_size				(__x86_VOLATILE_GPRS_FRM_OFFSET_si	+ 4)
#endif /* __x86_64__ */

#ifndef __ASSEMBLY__

_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_di,	__x86_VOLATILE_GPRS_FRM_OFFSET_di);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_r8,	__x86_VOLATILE_GPRS_FRM_OFFSET_r8);
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_r9,	__x86_VOLATILE_GPRS_FRM_OFFSET_r9);
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_r10,	__x86_VOLATILE_GPRS_FRM_OFFSET_r10);
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_r11,	__x86_VOLATILE_GPRS_FRM_OFFSET_r11);
#endif /* __x86_64__ */
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_dx,	__x86_VOLATILE_GPRS_FRM_OFFSET_dx);
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_cx,	__x86_VOLATILE_GPRS_FRM_OFFSET_cx);
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_ax,	__x86_VOLATILE_GPRS_FRM_OFFSET_ax);
_Static_assert_struct_layout(__arch_x86_volatile_gprs_t, reg_si,	__x86_VOLATILE_GPRS_FRM_OFFSET_si);
_Static_assert_struct_sizeof(__arch_x86_volatile_gprs_t,				__x86_VOLATILE_GPRS_FRM_size);

/* NOTE: The `__arch_x86_gprs' structure's layout must match the exact layout that is
 * created by the `__arch_x86_asm_push_GPRs_macro' and `__arch_x86_asm_pop_GPRs_macro' macros above.
 */
typedef struct __arch_x86_gprs {
	unsigned long	reg_bp;
#ifdef __x86_64__
	unsigned long	reg_r12;
	unsigned long	reg_r13;
	unsigned long	reg_r14;
	unsigned long	reg_r15;
#endif /* __x86_64__ */
	unsigned long	reg_bx;
	unsigned long	reg_di;
#ifdef __x86_64__
	unsigned long	reg_r8;
	unsigned long	reg_r9;
	unsigned long	reg_r10;
	unsigned long	reg_r11;
#endif /* __x86_64__ */
	unsigned long	reg_dx;
	unsigned long	reg_cx;
	unsigned long	reg_ax;
	unsigned long	reg_si;
} __arch_x86_gprs_t;

#endif /* !__ASSEMBLY__ */

/* NOTE: Must match the layout of the `__arch_x86_gprs_t' above. */
#ifdef __x86_64__
#	define __x86_GPRS_FRM_OFFSET_bp		0
#	define __x86_GPRS_FRM_OFFSET_r12		(__x86_GPRS_FRM_OFFSET_bp	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r13		(__x86_GPRS_FRM_OFFSET_r12	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r14		(__x86_GPRS_FRM_OFFSET_r13	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r15		(__x86_GPRS_FRM_OFFSET_r14	+ 8)
#	define __x86_GPRS_FRM_OFFSET_bx		(__x86_GPRS_FRM_OFFSET_r15	+ 8)
#	define __x86_GPRS_FRM_OFFSET_di		(__x86_GPRS_FRM_OFFSET_bx	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r8		(__x86_GPRS_FRM_OFFSET_di	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r9		(__x86_GPRS_FRM_OFFSET_r8	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r10		(__x86_GPRS_FRM_OFFSET_r9	+ 8)
#	define __x86_GPRS_FRM_OFFSET_r11		(__x86_GPRS_FRM_OFFSET_r10	+ 8)
#	define __x86_GPRS_FRM_OFFSET_dx		(__x86_GPRS_FRM_OFFSET_r11	+ 8)
#	define __x86_GPRS_FRM_OFFSET_cx		(__x86_GPRS_FRM_OFFSET_dx	+ 8)
#	define __x86_GPRS_FRM_OFFSET_ax		(__x86_GPRS_FRM_OFFSET_cx	+ 8)
#	define __x86_GPRS_FRM_OFFSET_si		(__x86_GPRS_FRM_OFFSET_ax	+ 8)
#	define __x86_GPRS_FRM_size				(__x86_GPRS_FRM_OFFSET_si	+ 8)
#else /* __i386__ */
#	define __x86_GPRS_FRM_OFFSET_bp		0
#	define __x86_GPRS_FRM_OFFSET_bx		(__x86_GPRS_FRM_OFFSET_bp	+ 4)
#	define __x86_GPRS_FRM_OFFSET_di		(__x86_GPRS_FRM_OFFSET_bx	+ 4)
#	define __x86_GPRS_FRM_OFFSET_dx		(__x86_GPRS_FRM_OFFSET_di	+ 4)
#	define __x86_GPRS_FRM_OFFSET_cx		(__x86_GPRS_FRM_OFFSET_dx	+ 4)
#	define __x86_GPRS_FRM_OFFSET_ax		(__x86_GPRS_FRM_OFFSET_cx	+ 4)
#	define __x86_GPRS_FRM_OFFSET_si		(__x86_GPRS_FRM_OFFSET_ax	+ 4)
#	define __x86_GPRS_FRM_size				(__x86_GPRS_FRM_OFFSET_si	+ 4)
#endif /* __x86_64__ */

#ifndef __ASSEMBLY__

_Static_assert_struct_layout(__arch_x86_gprs_t, reg_bp,	__x86_GPRS_FRM_OFFSET_bp);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r12,	__x86_GPRS_FRM_OFFSET_r12);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r13,	__x86_GPRS_FRM_OFFSET_r13);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r14,	__x86_GPRS_FRM_OFFSET_r14);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r15,	__x86_GPRS_FRM_OFFSET_r15);
#endif /* __x86_64__ */
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_bx,	__x86_GPRS_FRM_OFFSET_bx);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_di,	__x86_GPRS_FRM_OFFSET_di);
#ifdef __x86_64__
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r8,	__x86_GPRS_FRM_OFFSET_r8);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r9,	__x86_GPRS_FRM_OFFSET_r9);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r10,	__x86_GPRS_FRM_OFFSET_r10);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_r11,	__x86_GPRS_FRM_OFFSET_r11);
#endif /* __x86_64__ */
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_dx,	__x86_GPRS_FRM_OFFSET_dx);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_cx,	__x86_GPRS_FRM_OFFSET_cx);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_ax,	__x86_GPRS_FRM_OFFSET_ax);
_Static_assert_struct_layout(__arch_x86_gprs_t, reg_si,	__x86_GPRS_FRM_OFFSET_si);
_Static_assert_struct_sizeof(__arch_x86_gprs_t,				__x86_GPRS_FRM_size);

#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

/*************************************************************************************************
 * NOTES: It should be obvious, without encoding in the name of it, that a function which do not *
 *        accept a pointer to a CPU object (__arch_x86_cpu_t) acts on the current CPU.           *
 *************************************************************************************************/

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_processor_id
 * Description   : Read the x86 processor ID (RDPID machine instruction).
 ********************************************************************************************************/

extern asmlinkage leafcall unsigned long __arch_x86_read_processor_id (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_cpu_halt / _with_interrupts
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Halt the current processor and wait for external interrupt (e.g. timer) to wake up.
 ********************************************************************************************************/

extern asmlinkage leafcall unsigned long __arch_x86_cpu_halt (void) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned long __arch_x86_cpu_halt_enable_interrupts (void) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned long __arch_x86_cpu_halt_disable_interrupts (void) __asmlinkage __leafcall;

#define __arch_cpu_halt()							__arch_x86_cpu_halt()
#define __arch_cpu_halt_enable_interrupts()	__arch_x86_cpu_halt_enable_interrupts()
#define __arch_cpu_halt_disable_interrupts()	__arch_x86_cpu_halt_disable_interrupts()

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_cpu_halt_disable_interrupts
 ********************************************************************************************************/

extern asmlinkage leafcall unsigned long __arch_x86_cpu_halt_disable_interrupts (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_cpu_pause
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Improves the performance of spin-wait loops.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_cpu_pause (void) __asmlinkage __leafcall;
#define __arch_cpu_pause()	__arch_x86_cpu_pause()

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __arch_x86_read_timestamp_counter / __arch_x86_read_timestamp_counter_sync
 * ---------------------------------------------------------------------------------------------------------------
 * Description   : Read the current value of the Time-Stamp Counter (TSC), which is a monothonic increasing
 *                 counter that is incremented on every clock cycle, optionally waiting only after all the
 *                 previous instructions have been completed (for the __arch_x86_read_timestamp_counter_sync)
 *                 and returning the processor ID as well ( for the __arch_x86_read_TSC_pid).
 * ---------------------------------------------------------------------------------------------------------------
 * Parameters    : None.
 * Return        : The value of the 64bit time-stamp counter at time of execution.
 *****************************************************************************************************************/

extern asmlinkage leafcall unsigned long long __arch_x86_read_timestamp_counter (void) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned long long __arch_x86_read_timestamp_counter_sync (void) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned long long __arch_x86_read_TSC_pid (unsigned long* processor_id) __asmlinkage __leafcall;

#define __arch_read_cpu_cycles_counter() __arch_x86_read_timestamp_counter_sync()

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_wait
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Improves the performance of spin-wait loops.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_wait (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_cpu_frequency
 * Description   : Return the current CPU working frequency.
 ********************************************************************************************************/

extern asmlinkage unsigned long long __arch_x86_get_cpu_frequency (void) __asmlinkage;

extern asmlinkage void __arch_x86_set_CR0 (unsigned long value) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_get_CR0 (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_set/clear_CR0_task_switched_flag
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Enables / disables paging. When paging is disabled, all linear addresses are treated
 *                 as physical addresses. The PG flag has no effect if the PE flag (bit 0 of register CR0)
 *                 is not also set; setting the PG flag when the PE flag is clear causes a general-
 *                 protection exception (#GP).
 ********************************************************************************************************/

static inline void __arch_x86_enable_CR0_paging_flag (void) { __arch_x86_set_CR0(__arch_x86_get_CR0() | __arch_x86_CR0_PG); }
static inline void __arch_x86_disable_CR0_paging_flag (void) { __arch_x86_set_CR0(__arch_x86_get_CR0() & ~__arch_x86_CR0_PG); }

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_set/clear_CR0_task_switched_flag
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Sets/clears the task-switched (TS) flag in the CR0 register. The processor sets the TS
 *                 flag every time a task switch occurs. The flag is used to synchronize the saving of
 *                 FPU context in multitasking applications.
 ********************************************************************************************************/

static inline void __arch_x86_set_CR0_task_switched_flag (void) { __arch_x86_set_CR0(__arch_x86_get_CR0() | __arch_x86_CR0_TS); }
static inline void __arch_x86_clear_CR0_task_switched_flag (void) { __arch_x86_set_CR0(__arch_x86_get_CR0() & ~__arch_x86_CR0_TS); }

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_monitor / _wait
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Arms address monitoring hardware using a specified address parameter.
 *                 A store to an address within the specified address range triggers the monitoring
 *                 hardware. The state of monitor hardware is used by the __arch_x86_wait function.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_monitor (const void* addr, unsigned long extensions, unsigned long hints) __asmlinkage;
extern asmlinkage void __arch_x86_monitor_wait (unsigned long extensions, unsigned long hints) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_reboot
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Reboot the system.
 ********************************************************************************************************/

extern void __arch_x86_reboot (void);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_poweroff
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Shut down the system and power off.
 ********************************************************************************************************/

extern void __arch_x86_poweroff (void);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_random_number / _word / _doubleword / _quadword
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Read a randomally-generated (word/double-word/quad-word) number from the processor's
 *                 random number generator unit (using the RDRAND machine instruction).
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_read_random_number_word (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_random_number_doubleword (void) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_read_random_number_quadword (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_random_seed / _word / _doubleword / _quadword
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Read a randomally-generated (word/double-word/quad-word) seed from the processor's
 *                 random seed generator unit (using the RDSEED machine instruction).
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_read_random_seed_word (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_random_seed_doubleword (void) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_read_random_seed_quadword (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_check_fp_exceptions
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Check for and handle pending, unmasked, floating-point exceptions before proceeding.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_check_fp_exceptions (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_flush_instruction_pipeline
 * Description   : Flush the instruction pipeline.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_flush_instruction_pipeline (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_flush_mmu_tlb
 * Description   : Flush all of the MMU's TLB entries.
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_flush_mmu_tlb (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_flush_mmu_tlb_global
 * Description   : Flush all of the MMU's TLB entries including the ones which are global (has G flag).
 ********************************************************************************************************/

extern asmlinkage leafcall void __arch_x86_flush_mmu_tlb_global (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_trigger_software_interupt
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Raise a software interrupt @intr on the current CPU.
 ********************************************************************************************************/

extern void __arch_x86_trigger_software_interrupt (int intr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_undefined_instruction
 * ----------------------------------------------------------------------------------------------------- *
 * Description   : Raise undefined exception for debugging purposes.
 ********************************************************************************************************/

extern void __arch_x86_undefined_instruction (void);

#define __arch_undefined_instruction __arch_x86_undefined_instruction

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_PROCESSOR_H__ */
