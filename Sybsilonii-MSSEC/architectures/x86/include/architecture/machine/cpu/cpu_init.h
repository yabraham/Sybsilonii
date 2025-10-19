
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architecture/machine/cpu/cpu_init.h                                             **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_INIT_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_INIT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <sysconfig.h>
#ifndef __ASSEMBLY__
#	include <types.h>
#	include <architecture/types.h>
#	include <architecture/machine/cpu.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define BOOT_PRINTF_PREFIX_CPU_init	"CPU_init"

#ifndef __arch_x86_CPUINFO_VENDOR_LEN
#	define __arch_x86_CPUINFO_VENDOR_LEN	32
#endif
#ifndef __arch_x86_CPUINFO_MODEL_LEN
#	define __arch_x86_CPUINFO_MODEL_LEN		64
#endif

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __arch_x86_cpu_model_specific_initialization {

	__arch_x86_CPU_type_t alignas(32) cpu_architecture;

	unsigned short		cpu_vendor_id;
	unsigned short		cpu_family_id;
	unsigned short		cpu_model_id;
	unsigned short		cpu_stepping_id;

#ifdef DEBUG
	/* NOTICE: All data and rodata must be self-contained, i.e. no pointers! */
	const char			cpu_vendor	[__arch_x86_CPUINFO_VENDOR_LEN];
	const char			cpu_model	[__arch_x86_CPUINFO_MODEL_LEN];
#endif /* DEBUG */

	/* Callback functions called during boot for each CPU object in the system */
	status_t	(*const	perform_cpu_initialization)			(__arch_x86_cpu_t* x86cpu);
	status_t	(*const	perform_bsp_cpu_initialization)		(__arch_x86_cpu_t* x86cpu);
	status_t	(*const	perform_early_cpu_initialization)	(__arch_x86_cpu_t* x86cpu);

} __arch_x86_cpu_model_specific_initialization_t;

typedef struct __arch_x86_cpu_vendor_specific_initialization {

	__arch_x86_CPU_type_t alignas(32) cpu_architecture;

	unsigned short	cpu_vendor_id;

#ifdef DEBUG
	/* NOTICE: All data and rodata must be self-contained, i.e. no pointers! */
	const char			cpu_vendor	[__arch_x86_CPUINFO_VENDOR_LEN];
#endif /* DEBUG */

	/* Callback functions called during boot for each CPU object in the system */
	status_t	(*const	perform_cpu_initialization)			(__arch_x86_cpu_t* x86cpu);
	status_t	(*const	perform_bsp_cpu_initialization)		(__arch_x86_cpu_t* x86cpu);
	status_t	(*const	perform_early_cpu_initialization)	(__arch_x86_cpu_t* x86cpu);

} __arch_x86_cpu_vendor_specific_initialization_t;

typedef struct __arch_x86_cpu_family_specific_initialization {

	__arch_x86_CPU_type_t alignas(32) cpu_architecture;

	unsigned short		cpu_vendor_id;
	unsigned short		cpu_family_id;

	/* Callback functions called during boot for each CPU object in the system */
	status_t	(*const	perform_cpu_initialization)			(__arch_x86_cpu_t* x86cpu);
	status_t	(*const	perform_bsp_cpu_initialization)		(__arch_x86_cpu_t* x86cpu);
	status_t	(*const	perform_early_cpu_initialization)	(__arch_x86_cpu_t* x86cpu);

} __arch_x86_cpu_family_specific_initialization_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __arch_x86_initialize_bootstrap_cpu
 * Description   : Initialize the bootstrap processor (BSP).
 *********************************************************************************************************/

extern status_t __arch_x86_initialize_bootstrap_cpu (__arch_x86_cpu_t* x86cpu, bool print_progressbar);

/* _______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : __arch_x86_initialize_AP_cpu
 * Description   : Initialize an Application Processor (AP) after it has been properly booted (completed
 *                 the iMPS1.1/4 bootstrap procedure for MP system).
 *********************************************************************************************************/

#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
extern status_t __arch_x86_initialize_AP_cpu (__arch_x86_cpu_t* x86cpu);
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Macro Name  : __arch_x86_cpu_BSP_initialize_model_specific
 * Description : Perform a CPU BSP model-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *               for each specific processor.
 ***********************************************************************************************************/

extern status_t __arch_x86_cpu_BSP_initialize_model_specific (__arch_x86_cpu_t* x86cpu);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Macro Name  : __arch_x86_cpu_initialize_model_specific
 * Description : Perform a CPU model-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *               for each specific processor.
 ***********************************************************************************************************/

extern status_t __arch_x86_cpu_initialize_model_specific (__arch_x86_cpu_t* x86cpu);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Macro Name  : __arch_x86_cpu_early_initialize_model_specific
 * Description : Perform a bootstrap early CPU model-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *               for each specific processor.
 ***********************************************************************************************************/

extern status_t __arch_x86_cpu_early_initialize_model_specific (__arch_x86_cpu_t* x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Macro Name  : __arch_x86_cpu_BSP_initialize_vendor_specific
 * Description : Perform a CPU BSP vendor-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU vendor-specific initialization code and procedure in the `machine/vendors' subdirectory
 *               for each specific vendor.
 *****************************************************************************************************************/

extern status_t __arch_x86_cpu_BSP_initialize_vendor_specific (__arch_x86_cpu_t* x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Macro Name  : __arch_x86_cpu_initialize_vendor_specific
 * Description : Perform a CPU vendor-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU vendor-specific initialization code and procedure in the `machine/vendors' subdirectory
 *               for each specific vendor.
 *****************************************************************************************************************/

extern status_t __arch_x86_cpu_initialize_vendor_specific (__arch_x86_cpu_t* x86cpu);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Macro Name  : __arch_x86_cpu_early_initialize_vendor_specific
 * Description : Perform a bootstrap early CPU model-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU vendor-specific initialization code and procedure in the `machine/vendors' subdirectory
 *               for each specific vendor.
 ****************************************************************************************************************/

extern status_t __arch_x86_cpu_early_initialize_vendor_specific (__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Macro Name  : __arch_x86_cpu_BSP_initialize_family_specific
 * Description : Perform a CPU BSP family-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU family-specific initialization code and procedure in the `processors' subdirectory
 *               for each specific processor family.
 **************************************************************************************************************/

extern status_t __arch_x86_cpu_BSP_initialize_family_specific (__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Macro Name  : __arch_x86_cpu_initialize_family_specific
 * Description : Perform a CPU family-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU family-specific initialization code and procedure in the `processors' subdirectory
 *               for each specific processor family.
 **************************************************************************************************************/

extern status_t __arch_x86_cpu_initialize_family_specific (__arch_x86_cpu_t* x86cpu);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Macro Name  : __arch_x86_cpu_early_initialize_family_specific
 * Description : Perform a bootstrap early CPU model-specific initialization procedure.
 * --------------------------------------------------------------------------------------------------------------
 * Notes       : See CPU model-specific initialization code and procedure in the `models/' subdirectory
 *               for each specific processor family.
 ***********************************************************************************************************/

extern status_t __arch_x86_cpu_early_initialize_family_specific (__arch_x86_cpu_t* x86cpu);

#endif /* ! __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_INIT_H__ */
