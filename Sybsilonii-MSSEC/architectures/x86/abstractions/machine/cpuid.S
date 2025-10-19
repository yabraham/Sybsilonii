
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: cpuid.S                                                                            **
 **  Description: CPUID returns the processor identification and feature information.             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  CPUID returns processor identification and feature information such as vendor ID, processor  **
 **  state, version details (e.g. type, family, model), topology, cache and TLB, specific instru- **
 **  ctions support, power management and other architecure-specific details.                     **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/cpuid.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/cpu.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * extern void __arch_x86_CPUID (unsigned int function, unsigned int level, __arch_x86_CPUID_information_t* cpuid);
 */
	.globl __arch_x86_CPUID
	.type	__arch_x86_CPUID, @function
__arch_x86_CPUID:
/*
 * ________________________________________________________________________________________________________________
 * From the Intel 64 and IA-32 Architectures Software Developer Manaul - Volume 3:
 * CPUID returns processor identification and feature information in the EAX, EBX, ECX, and EDX registers.1 The
 * instruction's output is dependent on the contents of the EAX register upon execution (in some cases, ECX as well).
*/
	push	%reg_bx
	mov	%reg_di, %reg_ax
	mov	%reg_si, %reg_cx
	mov	%reg_dx, %reg_di
	cpuid
	movl	%eax, __x86_CPUID_INFO_OFFSET_eax(%reg_di)
	movl	%ebx, __x86_CPUID_INFO_OFFSET_ebx(%reg_di)
	movl	%ecx, __x86_CPUID_INFO_OFFSET_ecx(%reg_di)
	movl	%edx, __x86_CPUID_INFO_OFFSET_edx(%reg_di)
	pop	%reg_bx
	ret
	.size __arch_x86_CPUID, . - __arch_x86_CPUID

	.globl __arch_x86_CPUID_count
	.type	__arch_x86_CPUID_count, @function
__arch_x86_CPUID_count:
	push	%reg_bx
	cpuid
	mov	%reg_bx, %reg_ax
	pop	%reg_bx
	ret
	.size __arch_x86_CPUID_count, . - __arch_x86_CPUID_count

/*
 * extern bool __arch_x86_CPUID_is_supported (void);
 */
	.globl __arch_x86_CPUID_is_supported
	.type	__arch_x86_CPUID_is_supported, @function
__arch_x86_CPUID_is_supported:
	/* From CPUID description in the "Instruction Set Refererence" of the "Intel 64 and IA-32
	 * Architectures Software Developer" Manual Vol. 2 -
	 * The ID flag (bit 21) in the EFLAGS register indicates support for the CPUID instruction.
	 * If a software procedure can set and clear this flag, the processor executing the procedure
	 * supports the CPUID instruction. */
	pushf	/* PROLOGUE: Save original EFLAGS register to be restored on exit */
	xor	%reg_ax, %reg_ax
	/* 1st attempt: Try to set the flag */
	pushf
	pop	%reg_dx
	or		$__arch_x86_FLAGS_ID, %reg_dx
	push	%reg_dx
	popf
	pushf
	pop	%reg_dx
	/* Check if EFLAGS.ID is set or not */
	and	$__arch_x86_FLAGS_ID, %reg_dx
	test	%reg_dx, %reg_dx
	jz		1f
	/* ID flag (bit 21) was successfully set in EFLAGS */
	/* 2nd attempt: Clear the flag */
	pushf
	pop	%reg_dx
	and	$~__arch_x86_FLAGS_ID, %reg_dx
	push	%reg_dx
	popf
	pushf
	pop	%reg_dx
	/* Check if EFLAGS.ID is cleared or not */
	and	$__arch_x86_FLAGS_ID, %reg_dx
	test	%reg_dx, %reg_dx
	jnz	1f
	/* Success: The EFLAGS.ID was successfully set and cleared */
	mov	$1, %reg_ax
1:
	popf	/* EPILOGUE: Restore the saved EFLAGS */
	ret
	.size __arch_x86_CPUID_is_supported, . - __arch_x86_CPUID_is_supported

/*
 * extern void __arch_x86_probe_CPUID_basic_information (__arch_x86_CPUID_basic_info_t* cpu_basic_info);
 */
	.globl __arch_x86_probe_CPUID_basic_information
	.type	__arch_x86_probe_CPUID_basic_information, @function
__arch_x86_probe_CPUID_basic_information:
	push	%reg_bx
	/* Basic CPUID Information */
	mov	$0, %eax
	cpuid
	movl	%eax, __arch_x86_CPUINFO_IDX_MAX_INPUT_VAL(%reg_di)
	movl	%ebx, (__arch_x86_CPUINFO_IDX_VENDOR_NAME)(%reg_di)
	movl	%edx, (__arch_x86_CPUINFO_IDX_VENDOR_NAME + 4)(%reg_di)
	movl	%ecx, (__arch_x86_CPUINFO_IDX_VENDOR_NAME + 8)(%reg_di)
	movb	$0, (__arch_x86_CPUINFO_IDX_VENDOR_NAME + 12)(%reg_di)
	pop	%reg_bx
	ret
	.size __arch_x86_probe_CPUID_basic_information, . - __arch_x86_probe_CPUID_basic_information

/*
 * extern void __arch_x86_probe_CPUID_version_information
		(__arch_x86_CPUID_version_info_t* cpu_ver_info);
 */
	.globl __arch_x86_probe_CPUID_version_information
	.type	__arch_x86_probe_CPUID_version_information, @function
__arch_x86_probe_CPUID_version_information:
	push	%reg_bx
	/* Version Information: Type, Family, Model, and Stepping ID */
	mov	$1, %eax
	cpuid
	mov	%reg_ax, %reg_cx
	/* Stepping ID */
	and	$0xF, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_STEPPING_ID(%reg_di)
	mov	%reg_ax, %reg_cx
	/* Model ID */
	shr	$4, %reg_cx
	and	$0xF, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_MODEL_ID(%reg_di)
	mov	%reg_ax, %reg_cx
	/* Family ID */
	shr	$8, %reg_cx
	and	$0xF, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_FAMILY_ID(%reg_di)
	mov	%reg_ax, %reg_cx
	/* Processor Type */
	shr	$12, %reg_cx
	and	$0x3, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_PROCESSOR_TYPE(%reg_di)
	mov	%reg_ax, %reg_cx
	/* Extended Model ID */
	shr	$16, %reg_cx
	and	$0xF, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_EXT_MODEL_ID(%reg_di)
	mov	%reg_ax, %reg_cx
	/* Extended Family ID */
	shr	$20, %reg_cx
	and	$0xFF, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_EXT_FAMILY_ID(%reg_di)
	mov	%reg_bx, %reg_cx
	/* Brand index */
	and	$0xFF, %reg_cx
	movb	%cl, __arch_x86_CPUINFO_IDX_BRAND_INDEX(%reg_di)
	pop	%reg_bx
	ret
	.size __arch_x86_probe_CPUID_version_information, . - __arch_x86_probe_CPUID_version_information

/*
 * extern void __arch_x86_probe_CPUID_features_information
		(__arch_x86_CPUID_features_info* cpu_features_info);
 */
	.globl __arch_x86_probe_CPUID_features_information
	.type	__arch_x86_probe_CPUID_features_information, @function
__arch_x86_probe_CPUID_features_information:
	push	%reg_bx
	/* Features Information */
	mov	$1, %eax
	cpuid
	mov	%reg_bx, %reg_ax
	/* CLFLUSH line size */
	shr	$8, %reg_ax
	and	$0xFF, %reg_ax
	movb	%al, __arch_x86_CPUINFO_IDX_CLFLUSH_LINE_SZ(%reg_di)
	mov	%reg_bx, %reg_ax
	/* Maximum addressable IDs for logical processors */
	shr	$16, %reg_ax
	and	$0xFF, %reg_ax
	movb	%al, __arch_x86_CPUINFO_IDX_MAX_LOG_ADDR_IDS(%reg_di)
	mov	%reg_bx, %reg_ax
	/* Initial APIC ID */
	shr	$24, %reg_ax
	and	$0xFF, %reg_ax
	movb	%al, __arch_x86_CPUINFO_IDX_INITIAL_APIC_ID(%reg_di)
	/* Features Mask 0 */
	movl	%ecx, __arch_x86_CPUINFO_IDX_FEATURES_MASK_0(%reg_di)
	/* Features Mask 1 */
	movl	%edx, __arch_x86_CPUINFO_IDX_FEATURES_MASK_1(%reg_di)
	pop	%reg_bx
	ret
	.size __arch_x86_probe_CPUID_features_information, . - __arch_x86_probe_CPUID_features_information

/*
 * extern void __arch_x86_probe_CPUID_frequency_information (__arch_x86_CPUID_processor_frequency_info_t* cpu_frequency_info);
 */
	.globl __arch_x86_probe_CPUID_frequency_information
	.type	__arch_x86_probe_CPUID_frequency_information, @function
__arch_x86_probe_CPUID_frequency_information:
	push	%reg_bx
	/* Processor Frequencies Information: Base, Maximum and Bus */
	mov	$0x16, %eax
	cpuid
	/* Base Frequency in MHz */
	movl	%eax, __arch_x86_CPUINFO_IDX_BASE_FREQ(%reg_di)
	/* Maximum Frequency in MHz */
	movl	%ebx, __arch_x86_CPUINFO_IDX_MAX_FREQ(%reg_di)
	/* Bus Frequency in MHz */
	movl	%ecx, __arch_x86_CPUINFO_IDX_BUS_FREQ(%reg_di)
	pop	%reg_bx
	ret
	.size __arch_x86_probe_CPUID_frequency_information, . - __arch_x86_probe_CPUID_frequency_information

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
