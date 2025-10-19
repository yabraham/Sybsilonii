
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/cpus_init.c                                                              **
 **  Description: This code initializes x86 host CPUs, namely the Bootstrap (BSP) and Application **
 **               Processors (AP).                                                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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

#include <types.h>
#include <error-handling/error.h>
#include <system/configuration.h>
#include <architecture/system/system.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/machine/cpu/cpu_init.h>
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
#include <architecture/multiprocessor/ap-startup.h>
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */
#include <architecture/kernel/tables.h>
#include <architecture/kernel/stack.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <boot/boot_print.h>
#include <utilities/function_macros.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define WAIT_FOR_EACH_CPU	true

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_init_cpus
 * Parameters    : @sysconfig - The system configuration tables.
 * Description   : Initialize all the host x86 CPUs (both the Boostrap and Application Processors)
 ****************************************************************************************************/

extern status_t
__arch_x86_init_cpus (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	bool print_progressbar = ( __sys_logger->log_level == BOOTLOG_LEVEL_NORMAL );

	status_t status = __sys_Status_ERROR_General_Fault;

	/*
	 * Initialize the bootstrap (BSP) CPU: Detect its topology within the system,
	 * probe its features, detect known erratas, etc.
	 * (In case of multiprocessor systems, each Application Processor (AP) will execute
	 * its own initialization sequence triggered by `__arch_x86_mp_initialize_AP_cpus' function.
	 */
	status = __arch_x86_initialize_bootstrap_cpu(__arch_x86_boot_cpu, print_progressbar);
	if ( unlikely ( status != SUCCESS ) )
		return status;

	/*
	 * Initialize the Application Processor (AP) CPUs: Detect its topology within the system,
	 * probe its features, detect known erratas, etc.
	 */
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR
	status = __arch_x86_mp_initialize_AP_cpus(sysconfig, print_progressbar, true, WAIT_FOR_EACH_CPU);
	if ( unlikely ( status != SUCCESS ) )
		return status;
#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

	return SUCCESS;
}

 /* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
