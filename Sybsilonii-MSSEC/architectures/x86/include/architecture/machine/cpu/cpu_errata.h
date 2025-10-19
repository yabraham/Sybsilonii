
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpu_errata.h                                                                    **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_ERRATA_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_ERRATA_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <sysconfig.h>
#ifndef __ASSEMBLY__
#	include <types.h>
#	include <architecture/types.h>
#	include <machine/cpu_errata_mask.h>
#	include <library/bitmap.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define ERRATA_BITMAP_LEN	(sizeof(long) * BITS_IN_BYTE)

#ifndef __ASSEMBLY__

typedef struct __arch_x86_cpu __arch_x86_cpu_t;

typedef enum __x86_cpu_erratum {

	__x86_erratum_F00F					= 1,	/* Intel F00F */
	__x86_erratum_FDIV,							/* FPU FDIV */
	__x86_erratum_11AP,							/* Bad local APIC aka 11AP */
	__x86_erratum_FXSAVE_LEAK, 				/* FXSAVE leaks FOP/FIP/FOP */
	__x86_erratum_NULL_SEG,						/* Nulling a selector preserves the base */
	__x86_erratum_MONITOR,						/* IPI required to wake up remote CPU */
	__x86_erratum_CPU_MELTDOWN,				/* CPU is affected by meltdown attack and needs kernel page table isolation */
	__x86_erratum_SPECTRE_V1,					/* CPU is affected by Spectre variant 1 attack with conditional branches */
	__x86_erratum_SPECTRE_V2,					/* CPU is affected by Spectre variant 2 attack with indirect branches */
	__x86_erratum_SPEC_STORE_BYPASS,			/* CPU is affected by speculative store bypass attack */

	__x86_cpu_NR_errata,

} __x86_cpu_erratum_t;

#define declare_static_x86cpu_errata_mask(_name,_nr_errata)		\
	declare_static_cpu_capabilities_mask((_name), (_nr_errata))

#define define_static_x86cpu_errata_mask(_name,_nr_errata)	\
	define_static_cpu_cabilities_mask((_name), (_nr_errata))

typedef cpu_errata_mask_t __arch_x86_cpu_errata_mask_t;
typedef dynamic_cpu_errata_mask_t __arch_x86_dynamic_cpu_errata_mask_t;

#define __x86_cpu_errata_mask_numof_errata(name)	\
	cpu_capabilities_mask_numof_errata(name)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : __arch_x86_cpu_errata_mask_init
 * Description : Initialize an x86 CPU errata set @x86cpu_errata.
 *******************************************************************************************************/

#define __arch_x86_cpu_errata_mask_init(x86cpu_errata)		\
	static_bitmap_init((x86cpu_errata));							\
	bitmap_clear_all_bits((x86cpu_errata))

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_detect_cpu_errata
 * Description   : Detect the erratas known to exist on the given x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t __arch_x86_detect_cpu_errata (__arch_x86_cpu_t* x86cpu);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Names : __arch_x86_cpu_erratum_set / __arch_x86_cpu_erratum_clear
 * Description    : Set / unset a specific erratum/bug @erratum in the given in the CPU capabilities set
 *                  @x86cpu_capabilities.
 **********************************************************************************************************/

enum { __x86_Status_X_CPU_Invalid_Erratum, };
static inline status_t __arch_x86_cpu_errata_mask (__arch_x86_cpu_errata_mask_t* x86cpu_capabilities, __x86_cpu_erratum_t erratum);
static inline status_t __arch_x86_cpu_errata_clear (__arch_x86_cpu_errata_mask_t* x86cpu_capabilities, __x86_cpu_erratum_t erratum);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_erratum_is_exist
 * Description   : Check whether or not a given CPU erratum @erratum is existed on the current CPU or not.
 * Return        : True if @erratum is exist, false otherwise.
 ********************************************************************************************************/

static inline bool __arch_x86_cpu_erratum_is_exist (const __arch_x86_cpu_errata_mask_t* x86cpu_errata, __x86_cpu_erratum_t erratum);

 ///////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║  //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█  //
//                                                                                                 //
 ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
__arch_x86_cpu_errata_mask (__arch_x86_cpu_errata_mask_t *const x86cpu_errata, __x86_cpu_erratum_t erratum)
{
	function_precondition ( x86cpu_errata != NULL );

	if ( unlikely ( erratum >= bitmap_numofbits(x86cpu_errata) ) ) {
		define_function_error(__x86_Status_X_CPU_Invalid_Erratum, "CPU erratum is unknown");
		return function_error_reference(__x86_Status_X_CPU_Invalid_Erratum);
	}

	return bitmap_set_bit(x86cpu_errata, erratum);
}

static inline status_t
__arch_x86_cpu_errata_clear (__arch_x86_cpu_errata_mask_t *const x86cpu_errata, __x86_cpu_erratum_t erratum)
{
	function_precondition ( x86cpu_errata != NULL );

	if ( unlikely ( erratum >= bitmap_numofbits(x86cpu_errata) ) ) {
		define_function_error(__x86_Status_X_CPU_Invalid_Erratum, "CPU erratum is unknown");
		return function_error_reference(__x86_Status_X_CPU_Invalid_Erratum);
	}

	return bitmap_clear_bit(x86cpu_errata, erratum);
}

static inline bool
__arch_x86_cpu_erratum_is_exist (const __arch_x86_cpu_errata_mask_t *const x86cpu_errata, __x86_cpu_erratum_t erratum)
{
	function_precondition ( x86cpu_errata != NULL );

	if ( unlikely ( erratum >= bitmap_numofbits(x86cpu_errata) ) )
		return false;

	return bitmap_test_bit_set(x86cpu_errata, erratum);
}

#endif /* ! __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_ERRATA_H__ */
