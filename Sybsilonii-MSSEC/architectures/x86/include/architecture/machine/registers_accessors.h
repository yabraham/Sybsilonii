
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    registers_accessors.h                                                           **
 **  Description: Access routines that read from and write into machine registers such as the     **
 **               purpose registers (GPRs) and model-specific registers (MSRs).                   **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_REGISTERS_ACCESSORS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_REGISTERS_ACCESSORS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine/machine_registers.h>

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_instruction_pointer
 * Description   : Read the x86 processor's Instruction Pointer (IP) register.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_instruction_pointer (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_flags_register / __arch_x86_write_flags_register
 * Description   : Read from and write to the x86 processor's flags register E/RFLAGS.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_flags_register (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_write_flags_register (unsigned long flags) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_gpr_ax/bx/cx/dx
 * Description   : Read the x86 processor's {e/r}ax/bx/cx/dx registers.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_gpr_ax (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_gpr_bx (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_gpr_cx (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_gpr_dx (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_sp/bp / __arch_x86_set_sp/bp
 * Description   : Read and set the x86 processor's {e/r}sp/bp registers.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_sp (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_write_sp (void* sp) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_bp (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_write_bp (void* bp) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_segment_ss/ds/es/fs/gs
 * Description   : Read the x86 processor's segment {e/r}cs/ss/ds/es/fs/gs registers.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_segment_cs (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_segment_ss (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_segment_ds (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_segment_es (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_segment_fs (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_segment_gs (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_msr / __arch_x86_write_msr
 * Description   : Read from and write to the x86 processor's Model-Specific Registers (MSR).
 ********************************************************************************************************/

extern asmlinkage uint64_t __arch_x86_read_msr (unsigned long msr) __asmlinkage;
extern asmlinkage void __arch_x86_write_msr (unsigned long msr, uint64_t value) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_control_register_0/1/2/3/4/8
 * Description   : Read the x86 processor control register CR0/1/2/3/4/8.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_control_register_0 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_control_register_1 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_control_register_2 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_control_register_3 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_control_register_4 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_control_register_8 (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_write_control_register_0/1/2/3/4/8
 * Description   : Write to the x86 processor control register CR0/1/2/3/4/8.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_write_control_register_0 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_control_register_1 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_control_register_2 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_control_register_3 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_control_register_4 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_control_register_8 (unsigned long value) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_debug_register_0/1/2/3/4/6/7
 * Description   : Read the x86 processor debug register DR0/1/2/3/4/6/7.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_debug_register_0 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_debug_register_1 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_debug_register_2 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_debug_register_3 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_debug_register_6 (void) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_read_debug_register_7 (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_write_debug_register_0/1/2/3/4/6/7
 * Description   : Read the x86 processor debug register DR0/1/2/3/4/6/7.
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_write_debug_register_0 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_debug_register_1 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_debug_register_2 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_debug_register_3 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_debug_register_4 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_debug_register_6 (unsigned long value) __asmlinkage;
extern asmlinkage void __arch_x86_write_debug_register_7 (unsigned long value) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_xcr / __arch_x86_write_xcr
 * Description   : Read from and write to the x86 processor's XCR register.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_xcr (unsigned long num) __asmlinkage;
extern asmlinkage unsigned long __arch_x86_write_xcr (unsigned long num, unsigned long xcr) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_mxcsr / __arch_x86_write_mxcsr
 * Description   : Read from and write to the x86 processor's MXCSR register.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_mxcsr (unsigned long* mxcsr) __asmlinkage;
extern asmlinkage void __arch_x86_write_mxcsr (const unsigned long* mxcsr) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_performance_counters.
 * Description   : Read the x86 processor performance-monitoring counters (RDPMC machine instruction).
 ********************************************************************************************************/

extern asmlinkage unsigned long long __arch_x86_read_performance_counters (unsigned long counter) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_protection_keys.
 * Description   : Read the x86 processor protection keys rights for user pages (RDPKRU machine instruction).
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_protection_keys (void) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_access_rights.
 * Description   : Read the x86 processor access rights byte for the specified segment.
 ********************************************************************************************************/

extern asmlinkage unsigned char __arch_x86_read_access_rights (unsigned long segment_descr) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_read_pmc
 * Description   : Read the x86 processor's PMC register.
 ********************************************************************************************************/

extern asmlinkage unsigned long __arch_x86_read_pmc (void) __asmlinkage;

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_REGISTERS_ACCESSORS_H__ */
