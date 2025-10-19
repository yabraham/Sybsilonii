
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    multiprocessor/mpboot_parameters.h                                              **
 **  Description: This file contains defintions and macros for the Intel x86 descriptors.         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MPBOOTSTRAP_PARAMETERS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MPBOOTSTRAP_PARAMETERS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined __ASSEMBLY__

#include <architecture/machine/descriptors.h>
#include <synchronization/memory_barriers.h>
#include <system/parameters.h>
#include <system/resources.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __arch_x86_MP_boot_parameters {

	/* The very first kernel function in the kernel's virtual address space entered
	 * by each AP in the system after they finish the hardware's and OS's MP bootstrap procedure. */
	uint64_t	kernel_entry_point;

	/* Stack for each AP in the kernel's virtual address space. */
	uint64_t kernel_stack_address;

	/* Each and every AP CPU (or hardware threads in SMT system) in the system gets an object
	 * instance of a HAL CPU class that represents that CPU for the operating system and its
	 * pointer is stored in the %fs register of respective CPU. */
	uint64_t	cpu_object_pointer;

	/* Physical base address of where the trampoline is loaded at by the MP startup code. */
	uint32_t	trampoline_base_address;

	/* Physical addresses of the trampoline page tables used to locate the AP inital page tables
	 * after the BSP has set them up. See `multiprocessor/smpboot.c'. */
	const uint32_t	trampoline_pgtbl_base_address;
	const uint32_t	trampoline_pgtbl_size;

	/* Fixup offsets of pointers and descriptors used during relocation of the MP trampoline
	 * from its base-0 linking address to its load address. */
	struct {
		uint32_t fixup_trampoline_pointer;
		uint32_t fixup_lm64bit_startup_pointer;
		uint32_t fixup_pm32bit_gdt_descriptor;
		uint32_t fixup_lm64bit_gdt_descriptor;
		uint32_t fixup_trampoline_pgtable_pointer;
	} fixups;

	union {
		const uint32_t	trampoline_pml4t_address;	/* for x86-64 (i.e. 64bit long mode) */
		const uint32_t	trampoline_pgdir_address;	/* for i386 (i.e. 32bit protected mode) */
	};

	uint32_t	cpu_index;

	uint64_t	percpu_sysstate_pointer;
	uint64_t	bootstrap_parameters;

} __arch_x86_MP_boot_parameters_t;

#endif /* !__ASSEMBLY__ */

#define __x86_MPBOOT_PARAMS_OFFSET_kernel_entry_point					0
#define __x86_MPBOOT_PARAMS_OFFSET_kernel_stack_address				(__x86_MPBOOT_PARAMS_OFFSET_kernel_entry_point					+ 8)
#define __x86_MPBOOT_PARAMS_OFFSET_cpu_object_pointer					(__x86_MPBOOT_PARAMS_OFFSET_kernel_stack_address				+ 8)
#define __x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address			(__x86_MPBOOT_PARAMS_OFFSET_cpu_object_pointer					+ 8)
#define __x86_MPBOOT_PARAMS_OFFSET_trampoline_pgtbl_base_address	(__x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address			+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_trampoline_pgtbl_size				(__x86_MPBOOT_PARAMS_OFFSET_trampoline_pgtbl_base_address	+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pointer			(__x86_MPBOOT_PARAMS_OFFSET_trampoline_pgtbl_size				+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_fixup_lm64bit_startup_pointer	(__x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pointer			+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_fixup_pm32bit_gdt_descriptor	(__x86_MPBOOT_PARAMS_OFFSET_fixup_lm64bit_startup_pointer	+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_fixup_lm64bit_gdt_descriptor	(__x86_MPBOOT_PARAMS_OFFSET_fixup_pm32bit_gdt_descriptor		+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pgtable_ptr	(__x86_MPBOOT_PARAMS_OFFSET_fixup_lm64bit_gdt_descriptor		+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_trampoline_pml4t_address			(__x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pgtable_ptr		+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_trampoline_pgdir_address			(__x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pgtable_ptr		+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_cpu_index								(__x86_MPBOOT_PARAMS_OFFSET_trampoline_pgdir_address			+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_percpu_sysstate_pointer			(__x86_MPBOOT_PARAMS_OFFSET_cpu_index								+ 4)
#define __x86_MPBOOT_PARAMS_OFFSET_bootstrap_parameters				(__x86_MPBOOT_PARAMS_OFFSET_percpu_sysstate_pointer			+ 8)
#define __x86_MPBOOT_PARAMS_size												(__x86_MPBOOT_PARAMS_OFFSET_bootstrap_parameters				+ 8)

#if !defined __ASSEMBLY__

_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, kernel_entry_point, 							 __x86_MPBOOT_PARAMS_OFFSET_kernel_entry_point);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, kernel_stack_address, 						 __x86_MPBOOT_PARAMS_OFFSET_kernel_stack_address);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, cpu_object_pointer, 							 __x86_MPBOOT_PARAMS_OFFSET_cpu_object_pointer);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, trampoline_base_address, 					 __x86_MPBOOT_PARAMS_OFFSET_trampoline_base_address);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, trampoline_pgtbl_base_address, 			 __x86_MPBOOT_PARAMS_OFFSET_trampoline_pgtbl_base_address);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, trampoline_pgtbl_size, 						 __x86_MPBOOT_PARAMS_OFFSET_trampoline_pgtbl_size);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, fixups.fixup_trampoline_pointer, 			 __x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pointer);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, fixups.fixup_lm64bit_startup_pointer, 	 __x86_MPBOOT_PARAMS_OFFSET_fixup_lm64bit_startup_pointer);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, fixups.fixup_pm32bit_gdt_descriptor, 	 __x86_MPBOOT_PARAMS_OFFSET_fixup_pm32bit_gdt_descriptor);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, fixups.fixup_lm64bit_gdt_descriptor, 	 __x86_MPBOOT_PARAMS_OFFSET_fixup_lm64bit_gdt_descriptor);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, fixups.fixup_trampoline_pgtable_pointer, __x86_MPBOOT_PARAMS_OFFSET_fixup_trampoline_pgtable_ptr);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, trampoline_pml4t_address, 					 __x86_MPBOOT_PARAMS_OFFSET_trampoline_pml4t_address);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, trampoline_pgdir_address, 					 __x86_MPBOOT_PARAMS_OFFSET_trampoline_pgdir_address);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, cpu_index, 										 __x86_MPBOOT_PARAMS_OFFSET_cpu_index);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, percpu_sysstate_pointer,						 __x86_MPBOOT_PARAMS_OFFSET_percpu_sysstate_pointer);
_Static_assert_struct_layout(__arch_x86_MP_boot_parameters_t, bootstrap_parameters,							 __x86_MPBOOT_PARAMS_OFFSET_bootstrap_parameters);
_Static_assert_struct_sizeof(__arch_x86_MP_boot_parameters_t, __x86_MPBOOT_PARAMS_size);

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MPBOOTSTRAP_PARAMETERS_H__ */
