
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    registers_save_restore.S                                                        **
 **  Description: Utility routines to save and restore group of machine registers.                **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>

	.text

/*
 * IMPORTANT NOTICE!!                                   (registers_save_restore.S)
 * -----------------------------------------------------------------------------------
 * The order of the fields in these structures is very important and matches
 * how the assembly code of various register tables defined machine_register.h.
 * DO NOT alter this order arbitrarily without modifying the assembly code above
 * accordingly!
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * extern void __arch_x86_save_gprs (__arch_x86_gprs* gpr_tbl);
 */
	.globl __arch_x86_save_gprs
	.type	__arch_x86_save_gprs, @function
__arch_x86_save_gprs:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the GPRs are to be saved at.
 */
	mov %reg_si, __x86_GPR_TBL_OFFSET_si(%reg_di)	/* gpr_tbl->reg_si <- %{r|e}si */
	mov %reg_di, __x86_GPR_TBL_OFFSET_di(%reg_di)	/* gpr_tbl->reg_di <- %{r|e}di */
	mov %reg_ax, __x86_GPR_TBL_OFFSET_ax(%reg_di)	/* gpr_tbl->reg_ax <- %{r|e}ax */
	mov %reg_bx, __x86_GPR_TBL_OFFSET_bx(%reg_di)	/* gpr_tbl->reg_bx <- %{r|e}bx */
	mov %reg_cx, __x86_GPR_TBL_OFFSET_cx(%reg_di)	/* gpr_tbl->reg_cx <- %{r|e}cx */
	mov %reg_dx, __x86_GPR_TBL_OFFSET_dx(%reg_di)	/* gpr_tbl->reg_dx <- %{r|e}dx */
#ifdef __x86_64__
	mov %reg_r8, __x86_GPR_TBL_OFFSET_r8(%reg_di)	/* gpr_tbl->reg_r8 <- r8 */
	mov %reg_r9, __x86_GPR_TBL_OFFSET_r9(%reg_di)	/* gpr_tbl->reg_r9 <- r9 */
	mov %reg_r10, __x86_GPR_TBL_OFFSET_r10(%reg_di)	/* gpr_tbl->reg_r10 <- r10 */
	mov %reg_r11, __x86_GPR_TBL_OFFSET_r11(%reg_di)	/* gpr_tbl->reg_r11 <- r11 */
	mov %reg_r12, __x86_GPR_TBL_OFFSET_r12(%reg_di)	/* gpr_tbl->reg_r12 <- r12 */
	mov %reg_r13, __x86_GPR_TBL_OFFSET_r13(%reg_di)	/* gpr_tbl->reg_r13 <- r13 */
	mov %reg_r14, __x86_GPR_TBL_OFFSET_r14(%reg_di)	/* gpr_tbl->reg_r14 <- r14 */
	mov %reg_r15, __x86_GPR_TBL_OFFSET_r15(%reg_di)	/* gpr_tbl->reg_r15 <- r15 */
#endif /* __x86_64__ */
	ret
	.size __arch_x86_save_gprs, . - __arch_x86_save_gprs

/*
 * extern void __arch_x86_restore_gprs (const __arch_x86_gprs* gpr_tbl);
 */
	.globl __arch_x86_restore_gprs
	.type	__arch_x86_restore_gprs, @function
__arch_x86_restore_gprs:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area holding the table to restore the GPRs from.
 */
	mov __x86_GPR_TBL_OFFSET_si(%reg_di), %reg_si	/* %{r|e}si <- gpr_tbl->reg_si */
	mov __x86_GPR_TBL_OFFSET_di(%reg_di), %reg_di	/* %{r|e}di <- gpr_tbl->reg_di */
	mov __x86_GPR_TBL_OFFSET_ax(%reg_di), %reg_ax	/* %{r|e}ax <- gpr_tbl->reg_ax */
	mov __x86_GPR_TBL_OFFSET_bx(%reg_di), %reg_bx	/* %{r|e}bx <- gpr_tbl->reg_bx */
	mov __x86_GPR_TBL_OFFSET_cx(%reg_di), %reg_cx	/* %{r|e}cx <- gpr_tbl->reg_cx */
	mov __x86_GPR_TBL_OFFSET_dx(%reg_di), %reg_dx	/* %{r|e}dx <- gpr_tbl->reg_dx */
#ifdef __x86_64__
	mov __x86_GPR_TBL_OFFSET_r8(%reg_di), %reg_r8	/* r8 <- gpr_tbl->reg_r8 */
	mov __x86_GPR_TBL_OFFSET_r9(%reg_di), %reg_r9	/* r9 <- gpr_tbl->reg_r9 */
	mov __x86_GPR_TBL_OFFSET_r10(%reg_di), %reg_r10	/* r10 <- gpr_tbl->reg_r10 */
	mov __x86_GPR_TBL_OFFSET_r11(%reg_di), %reg_r11	/* r11 <- gpr_tbl->reg_r11 */
	mov __x86_GPR_TBL_OFFSET_r12(%reg_di), %reg_r12	/* r12 <- gpr_tbl->reg_r12 */
	mov __x86_GPR_TBL_OFFSET_r13(%reg_di), %reg_r13	/* r13 <- gpr_tbl->reg_r13 */
	mov __x86_GPR_TBL_OFFSET_r14(%reg_di), %reg_r14	/* r14 <- gpr_tbl->reg_r14 */
	mov __x86_GPR_TBL_OFFSET_r15(%reg_di), %reg_r15	/* r15 <- gpr_tbl->reg_r15 */
#endif /* __x86_64__ */
	ret
	.size __arch_x86_restore_gprs, . - __arch_x86_restore_gprs

/*
 * extern void __arch_x86_save_segment_registers (__arch_x86_segment_registers* sr_tbl);
 */
	.globl __arch_x86_save_segment_registers
	.type	__arch_x86_save_segment_registers, @function
__arch_x86_save_segment_registers:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the segment registers are to be saved at.
 */
	mov %reg_cs, __x86_SR_TBL_OFFSET_cs(%reg_di)	/* sr_tbl->reg_cs <- cs */
	mov %reg_ds, __x86_SR_TBL_OFFSET_ds(%reg_di)	/* sr_tbl->reg_ds <- ds */
	mov %reg_ss, __x86_SR_TBL_OFFSET_ss(%reg_di)	/* sr_tbl->reg_ss <- ss */
	mov %reg_es, __x86_SR_TBL_OFFSET_es(%reg_di)	/* sr_tbl->reg_es <- es */
	mov %reg_fs, __x86_SR_TBL_OFFSET_fs(%reg_di)	/* sr_tbl->reg_fs <- fs */
	mov %reg_gs, __x86_SR_TBL_OFFSET_gs(%reg_di)	/* sr_tbl->reg_gs <- gs */
	ret
	.size __arch_x86_save_segment_registers, . - __arch_x86_save_segment_registers

/*
 * extern void __arch_x86_restore_segment_registers (const __arch_x86_segment_registers* sr_tbl);
 */
	.globl __arch_x86_restore_segment_registers
	.type	__arch_x86_restore_segment_registers, @function
__arch_x86_restore_segment_registers:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area holding the table to restore the segment registers from.
 */
	mov __x86_SR_TBL_OFFSET_cs(%reg_di), %reg_cs	/* cs <- sr_tbl->reg_cs */
	mov __x86_SR_TBL_OFFSET_ds(%reg_di), %reg_ds	/* ds <- sr_tbl->reg_ds */
	mov __x86_SR_TBL_OFFSET_ss(%reg_di), %reg_ss	/* ss <- sr_tbl->reg_ss */
	mov __x86_SR_TBL_OFFSET_es(%reg_di), %reg_es	/* es <- sr_tbl->reg_es */
	mov __x86_SR_TBL_OFFSET_fs(%reg_di), %reg_fs	/* fs <- sr_tbl->reg_fs */
	mov __x86_SR_TBL_OFFSET_gs(%reg_di), %reg_gs	/* gs <- sr_tbl->reg_gs */
	ret
	.size __arch_x86_restore_segment_registers, . - __arch_x86_restore_segment_registers

/*
 * extern void __arch_x86_save_extended_registers (__arch_x86_extended_registers* extregs_tbl);
 */
	.globl __arch_x86_save_extended_registers
	.type	__arch_x86_save_extended_registers, @function
__arch_x86_save_extended_registers:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the extended registers are to be saved at.
 */
#ifdef __x86_64__
	rex.w xsave (%reg_di)
#else
	xsave (%reg_di)
#endif
	ret
	.size __arch_x86_save_extended_registers, . - __arch_x86_save_extended_registers

/*
 * extern void __arch_x86_save_extended_registers_optimized (__arch_x86_extended_registers_optimized* extregs_tbl);
 */
	.globl __arch_x86_save_extended_registers_optimized
	.type	__arch_x86_save_extended_registers_optimized, @function
__arch_x86_save_extended_registers_optimized:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the extended registers are to be saved at.
 */
#ifdef __x86_64__
	rex.w xsaveopt (%reg_di)
#else
	xsaveopt (%reg_di)
#endif
	ret
	.size __arch_x86_save_extended_registers_optimized, . - __arch_x86_save_extended_registers_optimized

/*
 * extern void __arch_x86_restore_extended_registers (const __arch_x86_extended_registers* extregs_tbl);
 */
	.globl __arch_x86_restore_extended_registers
	.type	__arch_x86_restore_extended_registers, @function
__arch_x86_restore_extended_registers:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the extended registers are to be restored from.
 */
#ifdef __x86_64__
	rex.w xrstor (%reg_di)
#else
	xrstor (%reg_di)
#endif
	ret
	.size __arch_x86_restore_extended_registers, . - __arch_x86_restore_extended_registers

#ifndef __x86_64__

/*
 * extern void __arch_x86_push_all_gprs_to_stack (void);
 */
	.globl __arch_x86_push_all_gprs_to_stack
	.type	__arch_x86_push_all_gprs_to_stack, @function
__arch_x86_push_all_gprs_to_stack:
	pusha
	.size __arch_x86_push_all_gprs_to_stack, . - __arch_x86_push_all_gprs_to_stack

/*
 * extern void __arch_x86_pop_all_gprs_from_stack (void);
 */
	.globl __arch_x86_pop_all_gprs_from_stack
	.type	__arch_x86_pop_all_gprs_from_stack, @function
__arch_x86_pop_all_gprs_from_stack:
	popa
	.size __arch_x86_pop_all_gprs_from_stack, . - __arch_x86_pop_all_gprs_from_stack

#endif

/*
 * extern void __arch_x86_save_vector_registers (__arch_x86_vector_registers* vec_tbl);
 */
	.globl __arch_x86_save_vector_registers
	.type	__arch_x86_save_vector_registers, @function
__arch_x86_save_vector_registers:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the vector registers are to be saved at.
 */
	fxsave (%reg_di)
	ret
	.size __arch_x86_save_vector_registers, . - __arch_x86_save_vector_registers

/*
 * extern void __arch_x86_restore_vector_registers (const __arch_x86_vector_registers* vec_tbl);
 */
	.globl __arch_x86_restore_vector_registers
	.type	__arch_x86_restore_vector_registers, @function
__arch_x86_restore_vector_registers:
/*
 * Parameters:
 *  @reg_di : pointer to the memory area where the vector registers are to be restored from.
 */
	fxrstor (%reg_di)
	ret
	.size __arch_x86_restore_vector_registers, . - __arch_x86_restore_vector_registers

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
