
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    multiprocessor/ap-startup.h                                                     **
 **  Description: x86 multiple processor bootstrap and initialization code following the Intel(R) **
 **               Multiprocessor Specification (MPS) protocol to boot each Application Processor  **
 **               (AP) available in the system.                                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    MultiProcessor Specification version v1.1 and v1.4.                                        **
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
#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MP_APSTARTUP_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MP_APSTARTUP_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <system/configuration.h>
#include <system/parameters.h>
#include <architecture/machine/cpu.h>
#include <architecture/multiprocessor/mpbootstrap_parameters.h>
#include <architecture/machine/apic.h>
#include <architecture/machine/apics/ioapic.h>
#include <architecture/machine/apics/lapic.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __x86_mpboot_status_code {
	__x86_Status_X_mp_INIT_Assert_Failed					= 1,	/* Failed to assert the INIT IPI of target AP */
	__x86_Status_X_mp_INIT_Deassert_Failed,						/* Failed to de-assert the INIT IP of target AP */
	__x86_Status_X_mp_STARTUP_Assert_Failed,						/* Faled to assert the STARTUP IPI of target AP */
	__x86_Status_X_mp_STARTUP_Deassert_Failed,					/* Failed to de-assert the STARTUP IPI of target AP */
	__x86_Status_X_mp_AP_Wakeup_Timeout,							/* Timed out waking up an AP */
	__x86_Status_X_mp_AP_Acknowledge_Timeout,						/* Timed out waiting for an AP->BSP acknowledge */
	__x86_Status_X_mp_AP_Init_Failed,								/* Generic AP initialization procedure failed */
	__x86_Status_X_mp_AP_Init_Timeout,								/* Timed out waiting for an AP to accept CPU initialization */
	__x86_Status_X_mp_AP_Init_Completion_Timeout,				/* Timed out waiting for an AP to finish CPU initialization */
	__x86_Status_X_mp_All_APs_Init_Completion_Timeout,			/* Timed out waiting for all APs to finish CPU initialization */
} __x86_mpboot_status_code_t;

typedef struct boot_progressbar_ctx boot_progressbar_ctx_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_start_cpu
 * Description   : Start the given CPU bringing it online and preparing it for the workload.
 ********************************************************************************************************************/

extern status_t __arch_x86_mp_start_cpu (const system_configuration_t *const sysconfig, __arch_x86_cpu_t* cpu);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_start_cpus
 * Description   : Start all the available CPUs in the host system and bring them online for work.
 ********************************************************************************************************************/

extern status_t __arch_x86_mp_start_cpus (const system_configuration_t *const sysconfig);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_initialize_cpu
 * Description   : Start the generic CPU initialization sequence for the AP CPU @cpu optionally printing progress
 *                 prompt via @progressbar.
 ********************************************************************************************************************/

extern status_t __arch_x86_mp_initialize_AP_cpu
	(const system_configuration_t *const sysconfig, __arch_x86_cpu_t* cpu, bool print_progressbar, bool wait_completion);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_initialize_cpus
 * Description   : Same as `__arch_x86_mp_initialize_cpu' but initializes all of the online AP CPUs in the system.
 ********************************************************************************************************************/

extern status_t __arch_x86_mp_initialize_AP_cpus
	(const system_configuration_t *const sysconfig, bool print_progressbar, bool wait_completion, bool wait_for_each);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_AP_init
 * Description   : This is the first function each AP in the system executes upon completing the MP bootstrap and
 *                 entering the kernel's C environment.
 ********************************************************************************************************************/

extern const bootstrap_parameters_t * __arch_x86_mp_AP_init (const __arch_x86_MP_boot_parameters_t* mpboot_params);

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_mp_AP_main
 * Description   : This is the first function each AP in the system executes upon completing the MP bootstrap and
 *                 C initialization and entering the kernel's C runtime environment.
 ********************************************************************************************************************/

extern void __arch_x86_mp_AP_main (const system_configuration_t *const sysconfig);

/* The multiprocessor initial startup code for bringing up APs. */
extern asmlinkage void __arch_x86_mp_trampoline (void) __asmlinkage;

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MP_APSTARTUP_H__ */
