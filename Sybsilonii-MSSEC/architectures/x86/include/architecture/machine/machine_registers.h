
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine_registers.h                                                             **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_REGISTERS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_REGISTERS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/check_arch.h>
#include <assembly/function_linkage.h>

#ifdef __ASSEMBLY__

#	ifdef __x86_64__
#		define __x86_register_size	8
#	else
#		define __x86_register_size	4
#	endif /* __x86_64__ */

/*
 * Parameters:
 * @reg_di - The first parameter.
 * @reg_si - The second parameter.
 * @reg_dx - The third parameter.
 * Return:
 * @reg_ax - Return value.
 */

#	ifdef __x86_64__
#		define reg_sp		rsp
#		define reg_bp		rbp
#		define reg_di		rdi
#		define reg_si		rsi
#		define reg_ax		rax
#		define reg_bx		rbx
#		define reg_cx		rcx
#		define reg_dx		rdx
#		define reg_r8		r8
#		define reg_r9		r9
#		define reg_r10		r10
#		define reg_r11		r11
#		define reg_r12		r12
#		define reg_r13		r13
#		define reg_r14		r14
#		define reg_r15		r15
#		define reg_r16		r16
#		define reg_flags	rflags
#	else
#		define reg_sp		esp
#		define reg_bp		ebp
#		define reg_di		edi
#		define reg_si		esi
#		define reg_ax		eax
#		define reg_bx		ebx
#		define reg_cx		ecx
#		define reg_dx		edx
#		define reg_flags	eflags
#	endif

#	define reg_cs		cs
#	define reg_ds		ds
#	define reg_ss		ss
#	define reg_es		es
#	define reg_fs		fs
#	define reg_gs		gs

#	define reg_cr0	cr0
#	define reg_cr2	cr2
#	define reg_cr3	cr3
#	define reg_cr4	cr4
#	define reg_cr8	cr8

#endif /* __ASSEMBLY__ */

#define MACHINE_FUNCALL_P0_REG	reg_di
#define MACHINE_FUNCALL_P1_REG	reg_si
#define MACHINE_FUNCALL_P2_REG	reg_dx
#define MACHINE_FUNCALL_P3_REG	reg_cx
#define MACHINE_FUNCALL_RET_REG	reg_ax
#define MACHINE_TLS_PTR_REG		reg_fs
#define MACHINE_PERCPU_PTR_REG	reg_gs

#define reg_p0 MACHINE_FUNCALL_P0_REG
#define reg_p1	MACHINE_FUNCALL_P1_REG
#define reg_p2	MACHINE_FUNCALL_P2_REG
#define reg_p3	MACHINE_FUNCALL_P3_REG

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* General purpose registers (accumulator, counter, etc.) */
typedef struct {
	unsigned long	si;
	unsigned long	di;
	unsigned long	ax;
	unsigned long	bx;
	unsigned long	cx;
	unsigned long	dx;
#ifdef __x86_64__
	unsigned long	r8;
	unsigned long	r9;
	unsigned long	r10;
	unsigned long	r11;
	unsigned long	r12;
	unsigned long	r13;
	unsigned long	r14;
	unsigned long	r15;
#endif /* __x86_64__ */
} __arch_x86_gprs;

#endif /* !__ASSEMBLY__ */

#ifdef __x86_64__
#	define __x86_GPR_TBL_OFFSET_si	0
#	define __x86_GPR_TBL_OFFSET_di	8
#	define __x86_GPR_TBL_OFFSET_ax	16
#	define __x86_GPR_TBL_OFFSET_bx	24
#	define __x86_GPR_TBL_OFFSET_cx	32
#	define __x86_GPR_TBL_OFFSET_dx	40
#	define __x86_GPR_TBL_OFFSET_r8	48
#	define __x86_GPR_TBL_OFFSET_r9	56
#	define __x86_GPR_TBL_OFFSET_r10	64
#	define __x86_GPR_TBL_OFFSET_r11	72
#	define __x86_GPR_TBL_OFFSET_r12	80
#	define __x86_GPR_TBL_OFFSET_r13	88
#	define __x86_GPR_TBL_OFFSET_r14	96
#	define __x86_GPR_TBL_OFFSET_r15	104
#	define __x86_GPR_TBL_SIZE			112
#else
#	define __x86_GPR_TBL_OFFSET_si	0
#	define __x86_GPR_TBL_OFFSET_di	4
#	define __x86_GPR_TBL_OFFSET_ax	8
#	define __x86_GPR_TBL_OFFSET_bx	12
#	define __x86_GPR_TBL_OFFSET_cx	16
#	define __x86_GPR_TBL_OFFSET_dx	20
#	define __x86_GPR_TBL_SIZE			24
#endif /* __x86_64__ */

#if !defined __ASSEMBLY__

/* Segment registers */
typedef struct {
	unsigned long	cs;
	unsigned long	ds;
	unsigned long	ss;
	unsigned long	es;
	unsigned long	fs;
	unsigned long	gs;
} __arch_x86_segment_registers;

#endif /* !__ASSEMBLY__ */

#ifdef __x86_64__
#	define __x86_SR_TBL_OFFSET_cs		0
#	define __x86_SR_TBL_OFFSET_ds		8
#	define __x86_SR_TBL_OFFSET_ss		16
#	define __x86_SR_TBL_OFFSET_es		24
#	define __x86_SR_TBL_OFFSET_fs		32
#	define __x86_SR_TBL_OFFSET_gs		40
#	define __x86_SR_TBL_SIZE			48
#else
#	define __x86_SR_TBL_OFFSET_cs		0
#	define __x86_SR_TBL_OFFSET_ds		4
#	define __x86_SR_TBL_OFFSET_ss		8
#	define __x86_SR_TBL_OFFSET_es		12
#	define __x86_SR_TBL_OFFSET_fs		16
#	define __x86_SR_TBL_OFFSET_gs		20
#	define __x86_SR_TBL_SIZE			24
#endif /* __x86_64__ */

#if !defined __ASSEMBLY__

/* Floating point according to the IEEE Standard 754 format */
typedef struct {
	uint64_t	mantissa;			/* floating-point mantissa */
	uint16_t	exponent_sign;		/* exponent and sign */
} __arch_x86_fprs;

/* The Intel SSE (Streaming SIMD Extensions) SIMD registers (XMM) are 128 bits wide */
typedef struct {
	union {
		uint8_t	xmm_bytes[16];
		uint16_t	xmm_words[8];
		uint32_t	xmm_longs[4];
	};
} __arch_x86_sse_regs;

/* The Intel AVX (Advanced Vector Extensions) SIMD registers (YMM) are 256 bits wide */
typedef struct {
	union {
		__arch_x86_sse_regs	xmm_regs;	/* the lower 128 bits of a YMM register is the XMM registers */
		uint8_t					ymm_bytes[32];
		uint16_t					ymm_words[16];
		uint32_t					ymm_longs[8];
		uint64_t					ymm_quads[4];
	};
} __arch_x86_avx_regs;

#ifdef __x86_64__
typedef __arch_x86_avx_regs __arch_x86_vector_registers;
#else
typedef __arch_x86_sse_regs __arch_x86_vector_registers;
#endif

#endif /* !__ASSEMBLY__ */

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_gprs / __arch_x86_restore_gprs
 * Description   : Save and restore the processor's general purpose registers (GPRs).
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_gprs (__arch_x86_gprs* gpr_tbl) __asmlinkage;
extern asmlinkage void __arch_x86_restore_gprs (const __arch_x86_gprs* gpr_tbl) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_segment_registers / __arch_x86_restore_segment_registers
 * Description   : Save and restore the processor's segment registers.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_segment_registers (__arch_x86_segment_registers* sr_tbl) __asmlinkage;
extern asmlinkage void __arch_x86_restore_segment_registers (const __arch_x86_segment_registers* sr_tbl) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_vector_registers / __arch_x86_restore_vector_registers
 * Description   : Save and restore the processor' SIMD SSE/AVX vector register (XMM/YMM).
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_vector_registers (__arch_x86_vector_registers* vec_tbl) __asmlinkage;
extern asmlinkage void __arch_x86_restore_vector_registers (const __arch_x86_vector_registers* vec_tbl) __asmlinkage;

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_REGISTERS_H__ */
