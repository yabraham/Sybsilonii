
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architectures/x86/multiprocessor/mptrampoline.S                                 **
 **  Description: This is the trampoline code used to bring up the Application Processors (APs)   **
 **               on a multiprocessor x86 system. The trampoline is a special code segment that   **
 **               is the bootstrap code (the very first instructions) that the Appplication Proc- **
 **               essors execute to configure and initialize themselves. The Bootstrap Processor  **
 **               (BSP) is responsible for preparing the trampoline and pointing the (warm) reset **
 **               vector of each and every AP to it before initiating their boot sequence.        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual” and     **
 **  version 1.4 of the Intel MPS:                                                                **
 **    Intel MultiProcessor Specification version 1.4 (May 1997).                                 **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The Intel MultiProcessor Specification v1.4 covers PC/AT-compatible MP platform designs bas- **
 **  ed on Intel processor architectures and Advanced Programmable Interrupt Controller (APIC)    **
 **  architectures.                                                                               **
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
#include <architecture/machine/assembly.h>
#include <architecture/multiprocessor/mpbootstrap_parameters.h>
#include <architecture/configurations/x86mp_trampoline_binfile.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/msr.h>

	.extern __arch_x86_mp_AP_main
	.extern __arch_x86_kernel_gdt_pointer
	.extern __sys_kernel_page_tables_physaddr
	.extern __arch_x86_assign_current_cpu
	.extern __asm_x86_mm_phys_to_virt_addr

	.text

	.globl __arch_x86_mp_trampoline_start
	.type __arch_x86_mp_trampoline_start, @object
	.size __arch_x86_mp_trampoline_start, 1

	.globl __arch_x86_mp_trampoline_end
	.type __arch_x86_mp_trampoline_end, @object
	.size __arch_x86_mp_trampoline_end, 1

__arch_x86_mp_trampoline_start:
/* MP_TRAMPOLINE_BINARY_FILE is a blob product of the bootstrap code under x86/multiprocessor/bootstrap */
.incbin MP_TRAMPOLINE_BINARY_FILE
__arch_x86_mp_trampoline_end:

/*
 * extern void __arch_x86_mp_ap_startup (const __arch_x86_MP_boot_parameters_t* mpboot_params);
 */
	.globl __arch_x86_mp_ap_startup
	.type __arch_x86_mp_ap_startup, @function
__arch_x86_mp_ap_startup:
/*
 * Parameter:
 *  %reg_di = @mpboot_params (__arch_x86_MP_boot_parameters_t*)
 */

	cli		/* inhibit external interrupts during mode change */
	cld		/* forward direction for string instructions */
	wbinvd	/* clean up any AP's cache residues */

	/*
	 * Set up the AP kernel Global Descriptors Table (GDT)
	 */
__mp_lm64bit_setup_AP_GDT:
	lea	__arch_x86_kernel_gdt_pointer, %reg_ax
	lgdt	(%reg_ax)

	/*
	 * Set up the AP kernel boot stack.
	 */
__mp_lm64bit_setup_AP_kernel_stack:
	/* Set up the kernel stack and the first stack frame for the AP. */
	mov	__x86_MPBOOT_PARAMS_OFFSET_kernel_stack_address(%reg_di), %reg_sp
	mov	%reg_sp, %reg_bp

	/*
	 * Assign the AP CPU %fs register to point to the HAL CPU object pointer representing
	 * this application processor (AP).
	 */
__mp_lm64bit_assign_AP_cpu_object:
	mov	__x86_MPBOOT_PARAMS_OFFSET_percpu_sysstate_pointer(%reg_di), %reg_ax
	mov	__x86_MPBOOT_PARAMS_OFFSET_cpu_object_pointer(%reg_di), %reg_bx
	/* actual set up of the %fs register is done after kernel page tables are set up */

	/*
	 * Establish the kernel virtual address space for this AP:
	 * Point the AP's %CR3 register to the kernel page tables to set up its
	 * TLBs for the kernel address space.
	 */
__mp_lm64bit_setup_AP_kernel_page_tables:
	mov	__sys_kernel_page_tables_physaddr, %reg_si
	mov	%reg_si, %cr3

	/* Set up the kernel per-CPU global parameters for this AP.
	 */
__mp_lm64bit_setup_AP_percpu_parameters:
	movl	$__arch_x86_IA32_KERNEL_GS_BASE, %ecx
#ifdef __x86_64__
	mov	%rax, %rdx
	shrq	$32, %rdx
#else	/* __i386__ */
	xorq	%edx, %edx
#endif /* __x86_64__ */
	wrmsr

	swapgs

	/* Translate the physical address of the MP bootstrap parameters in register %reg_di
	 * into the (kernel) virtual address. */
	call	__asm_x86_mm_phys_to_virt_addr
	mov	%reg_ax, %reg_di

	/* %reg_di now points to the virtual address of the MP bootstrap parameters block. */

	/* Save the stack base address so that AP world can start with completely new stack
	   (by rewinding and discard all the init data stuff on the stack) */
	push	%reg_bp

	/* Start up with a clean environment */
	push	$0
	popf
	cld
	cli /* Interrupts cannot be serviced by the AP until the AP is initialized properly. */

__mp_lm64bit_setup_AP_init_stage:
	/* Jump to the application processor C initialization code in the kernel. */
	call	__arch_x86_mp_AP_init
	mov	%reg_ax, %reg_di	/* The virtual address pointer to the bootstrap parameters (Not the MP bootstrap parameters!) */

__mp_lm64bit_setup_AP_main_stage:
	/* Restore the stack base address so that AP world can start with completely new stack
	   (by rewinding and discard all the init data stuff on the stack) */
	pop	%reg_bp
	mov	%reg_bp, %reg_sp

	/* Start up with a clean environment for the world */
	push	$0
	popf
	cli		/* inhibit external interrupts until C code re-enabled them */
	cld		/* forward direction for string instructions */
	wbinvd	/* clean up any AP's cache residues */

	xor	%reg_ax, %reg_ax
	xor	%reg_cx, %reg_cx
	xor	%reg_dx, %reg_dx
	xor	%reg_si, %reg_si
	xor	%reg_bx, %reg_bx

	xor	%r8, %r8
	xor	%r9, %r9
	xor	%r10, %r10
	xor	%r11, %r11
	xor	%r12, %r12
	xor	%r13, %r13
	xor	%r14, %r14
	xor	%r15, %r15

	/* %reg_di: The bootstrap parameters block. */
	/* Finally: Jump to the application processor C runtime entry point in the kernel. */
	jmp	__arch_x86_mp_AP_main

1:
	sti
	hlt
	pause
	jmp	1b

	.size __arch_x86_mp_ap_startup, . - __arch_x86_mp_ap_startup

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
