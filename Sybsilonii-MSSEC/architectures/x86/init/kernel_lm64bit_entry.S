
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    init/kernel_lm64bit_entry.S                                                     **
 **  Description: The kernel entry point for x86 64bit architecture.                              **
 **               This code starts the initialization sequence; switch the processor operational  **
 **               mode to x86-64bit long mode (AMD's x86-64 or Intel's EM64T), and prepares the   **
 **               environment for kernel execution.                                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This is a setup code to switch the x86 processor into 64bit long mode of operation and to    **
 **  get the kernel loaded and started from its linked-time address.                              **
 **  This code also set up the Memory Management Unit (MMU) for initial boot-up purposes and also **
 **  enable paging until the kernel takes over the MMU and memory management.                     **
 **                                                                                               **
 **  Paging is the process of translating linear addresses so that they can be used to access     **
 **  memory or I/O devices (MMIO). Paging translates each linear address to a physical address    **
 **  and determines, for each translation, what accesses to the linear address are allowed (the   **
 **  address access rights) and the type of caching used for such accesses.                       **
 **  In x86-64 long mode the page mapping is hierarchical in structure and comprise 4-levels of   **
 **  paging. Each entry is 64 bits (8 bytes); there are thus 512 entries in each structure. (PAE  **
 **  paging includes one exception, a paging structure that is 32 bytes in size, containing 4     **
 **  64-bit entries.)                                                                             **
 **  Each paging-structure entry contains a physical address, which is either the address of      **
 **  another paging structure or the address of a page frame. Paging consists of a Page-Map Level **
 **  4 (PML4) table that references a Page Directory Pointer (PDP) table that in turn references  **
 **  the Page Directory (PD) which finally references the Page Table (PT) with Page Table Entries **
 **  (PTEs) pointing to page frames (PFs). Each page frame is 4096 bytes long.                    **
 **  The CR3 register is used to locate the first paging-structure, the PML4 table.               **
 **                                                                                               **
 **  The 4-level page hierarchy structure:                                                        **
 **                                                                                               **
 **      PML4 Table              PDP Table                PD Table             Page Table (PT)    **
 **  .----------------.      .----------------.      .----------------.      .----------------.   **
 **  |                |      |                |      |                |      |                |   **
 **  |                |      |                |      |                |      |                |   **
 **  |________________|      |                |      |                |      |                |   **
 **  |     PML4E      |--\   |                |      |                |      |                |   **
 **  |________________|  |   |                |      |                |      |                |   **
 **  |                |  |   |________________|      |                |      |                |   **
 **  |                |  |   |      PDPTE     |--\   |                |      |                |   **
 **  |                |  |   |________________|  |   |________________|      |                |   **
 **  |                |  |   |                |  |   |       PDE      |--\   |________________|   **
 **  |                |  |   |                |  |   |________________|  |   |      PTE       |_  **
 **  |                |  |   |                |  |   |                |  |   |________________| | **
 **.>+----------------+  \-> +----------------+  \-> +----------------+  \-> +----------------+ | **
 ** |   .------------------.                                                                    | **
 ** \---|   CR3 Register   |                                                                    | **
 **     .------------------.                                                                    | **
 **   /-----------------------------------------------------------------------------------------/ **
 **   |                                                                                           **
 **   |       0                           4096-Byte Page in Memory                     4095       **
 **    \--> +--------------------------------------+------+-----------------------------+         **
 **         |                                      |      |                             |         **
 **         |               ...                    |      |            ...              |         **
 **         |                                      |      |                             |         **
 **         |                                      |      |                             |         **
 **         +--------------------------------------+------+-----------------------------+         **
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

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/boot/mmu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/msr.h>
#include <architecture/kernel/segments.h>
#include <architecture/kernel/address_space.h>
#include <utilities/alignment.h>
#include <console.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef CONFIG_KERNEL_START_PHYSADDR
#	error ERROR: The kernel start physical address (CONFIG_KERNEL_START_PHYSADDR) is not defined in the configuration file.
#endif
#ifndef CONFIG_BOOTSTRAP_START_PHYSADDR
#	error ERROR: The bootstrap start physical address (CONFIG_BOOTSTRAP_START_PHYSADDR) is not defined in the configuration file.
#endif
#ifndef CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR
#	error ERROR: The kernel start address (CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR) is not defined in the configuration file.
#endif

#if (CONFIG_BOOTSTRAP_START_PHYSADDR + 0x8000) >= CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR
#	error ERROR: The setting the bootstrap start physical address (CONFIG_BOOTSTRAP_START_PHYSADDR) to the same address as the kernel's will overwrite the required exception handlers table used during startup.
#endif

#define BOOTSTRAP_START_PHYSADDR CONFIG_BOOTSTRAP_START_PHYSADDR

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE
#	ifdef CONFIG_BOOTSTRAP_UART_CONSOLE_COMPORT
#		define UART_CONSOLE_COMPORT	CONFIG_BOOTSTRAP_UART_CONSOLE_COMPORT
#	else
#		define UART_CONSOLE_COMPORT	COM1
#	endif
#endif

#ifdef CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE
#	define SIO_CONSOLE_BAUDRATE	CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE
#else
#	define SIO_CONSOLE_BAUDRATE	115200
#endif

#ifdef CONFIG_MACHINE_VIDEO_FRAME_BUFFER
#	ifdef CONFIG_VIDEO_FRAME_BUFFER_ADDR
#		define VIDEO_FRAME_BUFFER	CONFIG_VIDEO_FRAME_BUFFER_ADDR
#	else
#		define VIDEO_FRAME_BUFFER	0xb8000
#	endif
#endif /* CONFIG_MACHINE_VIDEO_FRAME_BUFFER */

#define FLAGS_CPUID	(1 << 21)
#define CPUID_LMODE	(1 << 29)

#define BOOT_PAGE_TABLE			CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR
#define BOOT_PAGE_TABLE_SIZE	(7 * PAGE_SIZE)

#define BOOT_PGTABLE_PML4	0												/* Page-Map Level 4 Table */
#define BOOT_PDP_TABLE		(BOOT_PGTABLE_PML4	+ PAGE_SIZE)	/* Page Directory Pointer Table */
#define BOOT_PD_TABLE		(BOOT_PDP_TABLE		+ PAGE_SIZE)	/* Page Directory Table */
#define BOOT_PG_TABLE		(BOOT_PD_TABLE			+ PAGE_SIZE)	/* Page Table */

	.extern __arch_x86_setup_boot_exceptions_handling
	.extern __arch_x86_setup_boot_external_interrupts_handling
	.extern __arch_x86_assign_current_cpu
	.extern debug_puts

	.section .startup, "ax", @progbits
	.align 8

	.globl __Start_kernel_64bit_long_mode
	.type __Start_kernel_64bit_long_mode, @function
__Start_kernel_64bit_long_mode:
.code32

	jmp	.L0

	.byte 0x08, 0x11, 0x19, 0x80
	.ascii "Sybsilonii-MSSEC"

.align 8
.L0:

	cli	/* inhibit external interrupts during mode change */
	cld	/* forward direction for string instructions */

	/* register %eax holds the pointer to the bootstrap parameters */
	movl	%eax, %esi

	/*
	 * Copy the kernel bootstrap parameters from the previous bootstrap stage before
	 * its memory is overwritten and reclaimed by the bootstrap memory allocator.
	 */
	movl	$START_PHYSADDR, %edi
	leal	__arch_x86_bootstrap_parameters, %ecx
	subl	$__system_image_start__, %ecx
	addl	%ecx, %edi
	movl	$__kernel_parameters_end__, %ecx
	subl	$__kernel_parameters_start__, %ecx
	shrl	$2, %ecx
	rep movsl

	/* register %edx holds the pointer to the bootstrap exception table descriptor */
	movl	$START_PHYSADDR, %edi
	leal	bootstrap_idt_descriptor, %ecx
	subl	$__system_image_start__, %ecx
	addl	%ecx, %edi
	movl	%edx, (%edi)

__boot_sequence_64bit_long_mode:

	/* Disable paging if previously enabled */
	mov	%CR0, %eax
	andl	$(~__arch_x86_CR0_PG), %eax
	mov	%eax ,%CR0

	call	check_CPUID_support
	jc		__boot_sequence_64bit_long_mode.error_CPUID_not_supported
	call	check_longmode_support
	jc		__boot_sequence_64bit_long_mode.error_longmode_not_supported

__adjust_kernel_stack:
	movl	$START_PHYSADDR, %eax		/* %eax to point to the physical address of kernel_stack_phys_ptr */
	leal	kernel_stack_phys_ptr, %ecx
	subl	$__system_image_start__, %ecx
	addl	%ecx, %eax

	movl	$START_PHYSADDR, %ebx		/* %ebx to point to the physical address of kernel_stack_virt_ptr */
	leal	kernel_stack_virt_ptr, %ecx
	subl	$__system_image_start__, %ecx
	addl	%ecx, %ebx

	movl	$START_PHYSADDR, %edx		/* %edx to point to the physical address of the kernel boot stack */
	movl	$__system_image_end__, %ecx
	subl	$__system_image_start__, %ecx
	addl	%ecx, %edx
	addl	$(PAGE_SIZE - 1), %edx				/* round up to a 4KiB page */
	andl	$(~(PAGE_SIZE - 1)), %edx			/*          - " -          */
	movl	%edx, (%eax)	/* update kernel_stack_phys_ptr */

	movl	$__system_image_end__, %edx
	addl	$(PAGE_SIZE_2MiB - 1), %edx
	andl	$(~(PAGE_SIZE_2MiB - 1)), %edx
	movl	%edx, (%ebx)	/* update kernel_stack_virt_ptr */

	/* clean environment */
	pushl	$0
	popfl

	/*
	 * ________________________________________________________________
	 * Prepare the initial identity boot page tables:
	 */
__setup_page_tables:

/*
 * The paging tables structure on 4-level PAE paging mode:
 *
 *	Paging Structure              | Entry Name  | Physical Address | Bits  | Region Size | Entry Page Mapping
 *	------------------------------+-------------+------------------+-------+--------------------------------------
 *	 PML4 table PML4E             | 4-level     | CR3              | 47:39 | 512GiB      | N/A (PS must be 0)
 *	 Page-directory-pointer table | PDPTE       | PML4E            | 38:30 | 1GiB        | 1-GByte page if PS=1
 *	 Page directory               | PDE         | PDPTE            | 29:21 | 2MiB        | 2-MByte page if PS=1
 *	 Page table                   | PTE         | PDE              | 20:12 | 4KiB        | 4-KByte page
 *	------------------------------+-------------+------------------+-------+--------------------------------------
 *
 * Bits [0:20] (of the physical address) are used as the page offset in a 2MiB page setting
 * employed by this code.
*/

	/* Clear the initial boot page table */
__setup_page_tables.clear_tables:
	leal	BOOT_PAGE_TABLE, %edi
	xorl	%eax, %eax
	movl	$(BOOT_PAGE_TABLE_SIZE / 4), %ecx
	cld
	rep stosl

#define install_page_entries_loop(page_size, flags)					\
	jz		2f							;												\
1:	orl	$flags, %eax			;	/* Set the required flags */		\
	movl	%eax, (%edi)			;	/* Install the entry */				\
	movl	$0, 4(%edi)				;	/* Clear the upper 32 bits */		\
	addl	$page_size, %eax		;												\
	addl	$8, %edi					;	/* Next entry */						\
	decl	%ecx						;												\
	jnz	1b							;												\
2:

	/*
	 * Build the boot startup page tables.
	 */
__setup_page_tables.build_startup_mapping_tables:

	/* %ebx is used to locate the start of the boot page tables */
	leal	BOOT_PAGE_TABLE, %ebx

	/*
	 * Page Map Level 4 (PML4) Table (table of PML4Es).
	 */
	/* map the first 512GiB of the Intel x86-64's 52bit physical address space */
	leal	BOOT_PGTABLE_PML4(%ebx), %edi	/* %edi holds the physical address of the Page Map Level 4 (PML4) Table */
	leal	BOOT_PDP_TABLE(%ebx), %eax		/* link to the physical address of the Page Directory Pointer Table (BOOT_PDP_TABLE) */
	orl	$(PG_F_V | PG_F_RW), %eax		/* Present and Read/Write */
	mov	%eax, (%edi)						/* install the PML4E */

	leal	BOOT_PDP_TABLE(%ebx), %edi		/* %edi holds the physical address of the Page Directory Pointer (PDP) Table */
	leal	BOOT_PD_TABLE(%ebx), %eax		/* link to the physical address of the Page Directory Table (BOOT_PD_TABLE) */
	movl	$__system_image_start__, %edx
	shrl	$PAGE_SHIFT_1GiB, %edx			/* 1GiB PPN */
	andl	$0x1FF, %edx
	shll	$3, %edx								/* index entry into the PDPT */
	addl	%edx, %edi
	movl	$__system_image_end__, %ecx
	subl	$__system_image_start__, %ecx
	addl	$BOOT_PAGE_TABLE_SIZE, %ecx
	addl	$(CONFIG_KERNEL_BOOT_STACK_SIZE + PAGE_SIZE), %ecx
	addl	$(PAGE_SIZE_1GiB - 1), %ecx	/* divide and round up to a 1GiB page */
	shrl	$PAGE_SHIFT_1GiB, %ecx			/*               - " -                */
	install_page_entries_loop(PAGE_SIZE, PG_F_V | PG_F_RW)	/* Present, Read/Write */

	/*
	 * Map the startup and page tables in the physical memory.
	 */
	leal	BOOT_PD_TABLE(%ebx), %edi		/* %edi holds the physical address of the Page Directory Table */
	movl	$START_PHYSADDR, %eax
	movl	%eax, %edx
	shrl	$PAGE_SHIFT_2MiB, %edx			/* 2MiB PPN */
	andl	$0x1FF, %edx
	shll	$3, %edx								/* index entry into the Page Table Directory */
	addl	%edx, %edi
	movl	$__startup_text_end__, %ecx
	subl	$__startup_text_start__, %ecx
	addl	$(PAGE_SIZE_2MiB - 1), %ecx	/* divide and round up to a 2MiB page */
	shrl	$PAGE_SHIFT_2MiB, %ecx			/*               - " -                */
	install_page_entries_loop(PAGE_SIZE_2MiB, PG_F_V | PG_F_PSE | PG_F_RW)	/* Present, 2MiB Page, Read/Write */

	/*
	 * Map the system image pages in virtual address space.
	 */
	leal	BOOT_PD_TABLE(%ebx), %edi		/* %edi holds the physical address of the Page Directory (PD) Table */
	movl	$START_PHYSADDR, %eax			/* %eax holds the physical address of the system image */
	movl	$__system_image_start__, %edx
	shrl	$PAGE_SHIFT_2MiB, %edx			/* 2MiB PPN */
	andl	$0x1FF, %edx
	shll	$3, %edx								/* index entry into the PDT */
	addl	%edx, %edi
	movl	$__system_image_end__, %ecx
	subl	$__system_image_start__, %ecx
	addl	$(PAGE_SIZE_2MiB - 1), %ecx	/* divide and round up to a 2MiB page */
	shrl	$PAGE_SHIFT_2MiB, %ecx			/*              - " -                 */
	install_page_entries_loop(PAGE_SIZE_2MiB, PG_F_V | PG_F_PSE | PG_F_RW)	/* Present, 2MiB Page, Read/Write */

	/*
	 * Map the kernel stack into the kernel virtual address space.
	 */
	leal	BOOT_PD_TABLE(%ebx), %edi		/* %rdi holds the physical address of the Page Directory (PD) Table */
	leal	BOOT_PG_TABLE(%ebx), %eax
	movl	$START_PHYSADDR, %ecx			/* %ecx to point to the physical address of kernel_stack_virt_ptr */
	leal	kernel_stack_virt_ptr, %edx
	subl	$__system_image_start__, %edx
	addl	%edx, %ecx
	movl	(%ecx), %edx
	addl	$(PAGE_SIZE_2MiB - 1), %edx
	shrl	$PAGE_SHIFT_2MiB, %edx
	andl	$0x1FF, %edx
	shll	$3, %edx								/* index entry into the PDT */
	addl	%edx, %edi
	movl	$CONFIG_KERNEL_BOOT_STACK_SIZE, %ecx
	addl	$(PAGE_SIZE_2MiB - 1), %ecx	/* divide and round up to a 2MiB page */
	shrl	$PAGE_SHIFT_2MiB, %ecx			/*               - " -                */
	install_page_entries_loop(PAGE_SIZE, PG_F_V | PG_F_RW)	/* Present, Read/Write */

	leal	BOOT_PG_TABLE(%ebx), %edi
	movl	$START_PHYSADDR, %ecx			/* %ecx to point to the physical address of kernel_stack_phys_ptr */
	leal	kernel_stack_phys_ptr, %edx
	subl	$__system_image_start__, %edx
	addl	%edx, %ecx
	movl	(%ecx), %eax
	movl	$START_PHYSADDR, %ecx			/* %ecx to point to the physical address of kernel_stack_virt_ptr */
	leal	kernel_stack_virt_ptr, %edx
	subl	$__system_image_start__, %edx
	addl	%edx, %ecx
	movl	(%ecx), %edx
//	addl	$PAGE_SIZE, %edx					/* guard page */
	shrl	$PAGE_SHIFT, %edx
	andl	$0x1FF, %edx
	shll	$3, %edx								/* index entry into the PDT */
	addl	%edx, %edi
	movl	$CONFIG_KERNEL_BOOT_STACK_SIZE, %ecx
	addl	$(PAGE_SIZE - 1), %ecx			/* divide and round up to a page */
	shrl	$PAGE_SHIFT, %ecx					/*            - " -              */
	install_page_entries_loop(PAGE_SIZE, PG_F_V | PG_F_RW)	/* Present, Read/Write */

	/* Enable IA-32e mode operation (IA32_EFER.LME) in the Extended Features Enable Register (EFER).
	 * Also enable syscall extensions and page access restriction. */
	movl	$__arch_x86_MSR_EFER, %ecx
	rdmsr
	orl	$(__arch_x86_MSR_EFER_LME | __arch_x86_MSR_EFER_NXE | __arch_x86_MSR_EFER_SCE), %eax
	wrmsr

	/* Enable Physical Address Extension (PAE) and SSE */
	movl	%CR4, %eax
	/* Enable the features: Physical Address Extension (PAE), Operating System Support for FXSAVE and FXRSTOR instructions (OSFXSR),
	 *                      Operating System Support for Unmasked SIMD Floating-Point Exceptions (OSXMMEXCPT),
	 *                      Page Size Extensions (PSE) - 4-MByte pages, Machine-Check Enable (MCE), Page Global Enable (PGE)
	 *                      PCID-Enable Bit (PCIDE) and User-Mode Instruction Prevention (UMIP). */
	orl	$(__arch_x86_CR4_PAE | __arch_x86_CR4_OSFXSR | __arch_x86_CR4_OSXMMEXCPT | __arch_x86_CR4_PSE | __arch_x86_CR4_DE | \
			  __arch_x86_CR4_MCE | __arch_x86_CR4_PGE | __arch_x86_CR4_PCIDE | __arch_x86_CR4_UMIP | __arch_x86_CR4_FSGSBASE), %eax
	movl	%eax, %CR4

	/* Enable paging */
	movl	%ebx, %eax
	andl	$~__arch_x86_CR3_PCID_MASK, %eax
	orl	$__arch_x86_KERNEL_PCID, %eax
	andl	$~(__arch_x86_CR3_PWT | __arch_x86_CR3_PCD), %eax
	mov	%eax, %CR3	/* CR3 is used to locate the first paging-structure, the PML4 table. */

	/* Enable the features: Protection Enable, Paging, Write-Protect, Numeric Error, Monitor Coprocessor, Alignment Mask */
	mov	%CR0, %eax
	orl	$(__arch_x86_CR0_PE | __arch_x86_CR0_PG | __arch_x86_CR0_WP | __arch_x86_CR0_NE	\
				| __arch_x86_CR0_MP | __arch_x86_CR0_AM), %eax
	/* Turn paging on */
	mov	%eax, %CR0

	jmp	__setup_64bit_long_mode

	.align 8
__setup_64bit_long_mode:

	/* Check IA32_EFER.LMA is set as a result of turning
	 * on IA32_EFER.LME and enabling paging */
	movl	$__arch_x86_MSR_EFER, %ecx
	rdmsr
	andl	$__arch_x86_MSR_EFER_LMA, %eax
	jz		__setup_64bit_long_mode.error

	/*
	 * __________________________________________________________________________
	 * IA32e compatibility 4-level paging mode is now active.
	 * Now in an identity mapped virtual address space (virt = phys).
	 */

	/* Load the boot time 64bit long-mode segment descriptors */
	lgdtl	bootstrap_lm64bit_GDT_descriptor
	lidtl	bootstrap_lm64bit_IDT_descriptor

	/* Jump to the 64bit long mode boot code segment */
	ljmpl $__KERNEL_CS, $__64bit_long_mode

	.align 8
	.code64
__64bit_long_mode:

	/*
	 * __________________________________________________________________________________________________
	 * Finally in 64bit long mode and in the virtual address space!
	 * (No longer in identity mapping, i.e. virt might != phys)
	 */

	xor	%reg_ax, %reg_ax
	ltr	%ax
	lldt	%ax

	movl	$__arch_x86_MSR_EFER, %ecx
	rdmsr
	andl	$__arch_x86_MSR_EFER_LMA, %eax
	testl	%eax, %eax
	jz		__64bit_long_mode.error

	/* Set up segments */
	xorl	%eax, %eax
	movl	%eax, %ss
	movl	%eax, %es
	movl	%eax, %ds
	movl	%eax, %fs
	movl	%eax, %gs

	/* position the stack beyond the guard page */
//	addl	$PAGE_SIZE, kernel_stack_virt_ptr

	/* clear up the kernel boot stack */
__lmode64bit_clear_kernel_stack:
	movq	kernel_stack_virt_ptr, %rdi
	movq	$CONFIG_KERNEL_BOOT_STACK_SIZE, %rcx
	shr	$3, %rcx
	xor	%rax, %rax
	cld
	rep stosq

	/* Set up the 64bit long mode stack */
__lmode64bit_setup_kernel_stack:
	movq	%rdi, %rsp
	movq	%rsp, %rbp

#ifdef CONFIG_BOOTSTRAP_DEBUG
	leaq	Sw64BitBootBanner, %rdi
	callq	debug_puts
#endif /* CONFIG_BOOTSTRAP_DEBUG */

__lmode64bit_clear_bss:
	movq	$__kernel_bss_start__, %rdi
	movq	$__kernel_bss_end__, %rcx
	subq	%rdi, %rcx
	shrq	$3, %rcx
	xorq	%rax, %rax
	cld
	rep stosq

	/*
	 * Set up the Interrupt Descriptor Table (IDT) --
	 * Install the bootstrap exception and (external) interrupt handlers.
	 */
__lmode64bit_setup_exceptions_and_interrupts_handling:
	callq	__arch_x86_setup_boot_exceptions_handling
	callq	__arch_x86_setup_boot_external_interrupts_handling

	/*
	 * Print OK to notify about completion of the 64bit long mode bootstrap.
	*/
	leaq	OKStr, %rdi
	callq	debug_puts

#ifdef CONFIG_BOOTSTRAP_DEBUG
	leaq	JumpDebugMsg, %rdi
	leaq	__kernel_Start, %rsi
	callq	printf
#endif /* CONFIG_BOOTSTRAP_DEBUG */

	/* Set up the kernel per-CPU system parameters.
	 */
__lmode64bit_setup_AP_percpu_system_state:
	movl	$__arch_x86_IA32_KERNEL_GS_BASE, %ecx
	mov	$__sys_percpu_system_running_state, %reg_ax
#ifdef __x86_64__
	movq	%rax, %rdx
	shrq	$32, %rdx
#else
	xorq	%edx, %edx
#endif /* __x86_64__ */
	wrmsr

	swapgs

	/*
	 * Assign the HAL CPU object pointer `__arch_x86_boot_cpu' to point to this
	 * bootstrap processor (BSP).
	 */
__lmode64bit_assign_cpu_object:
	movq	__arch_x86_boot_cpu, %rdi
	mov	%reg_di, __asm_PERCPU_SYS_STATE(current_cpu)

	/* start with clean environment */
	pushq	$0
	popfq

	/*
	 * Finally, start the kernel by jumping to its __kernel_Start routine.
	 * This loads and initializes all needs frameworks, initializes and starts all required subsystems
	 * probes and loads the drivers for all detected devices, and sets up the runtime environment
	 * for both kerel and user space code. After __kernel_Start finishes the machine is properly
	 * under the OS control.
	 * Obviously, should not return.
	 */
__lmode64bit_start_kernel:
	leaq	__kernel_bootstrap_parameters, %rax
	pushq	%rax
	movq	%rax, %rdi
	xorq	%rax, %rax
	jmp	__kernel_Start
	jmp	__64bit_long_mode.error

	/* If we got here then initialization coud not be completed to a point that
	 * the system cannot perform anything useful. */

	.align 8
__64bit_long_mode.error:
	stc	/* raise an error */
	leaq	FatalErrorStr, %rdi
	callq	debug_puts
	jmp	__64bit_long_mode.error_loop

__setup_64bit_long_mode.error:
	/* TODO: Handle the error as appropriate */
	jmp	__64bit_long_mode.error_loop

__boot_sequence_64bit_long_mode.error_CPUID_not_supported:
	/* TODO: Handle the error as appropriate */
	jmp	__64bit_long_mode.error_loop

__boot_sequence_64bit_long_mode.error_longmode_not_supported:
	/* TODO: Handle the error as appropriate */
	jmp	__64bit_long_mode.error_loop

__64bit_long_mode.arch_init_error:
	jmp	__64bit_long_mode.error_loop
__64bit_long_mode.platform_init_error:
	jmp	__64bit_long_mode.error_loop

	.align 8
__64bit_long_mode.error_loop:
	hlt
	jmp	__64bit_long_mode.error_loop

	.size __Start_kernel_64bit_long_mode, . - __Start_kernel_64bit_long_mode

/*
 * ________________________________________________________________________
 * Check whether or not the processor supports the CPUID instruction.
 */
	.align 4
	.code32
check_CPUID_support:
	pushfl
	popl	%eax
	mov	%eax, %ecx	/* save original flags register for later restore */
	xorl	$FLAGS_CPUID, %eax
	pushl	%eax
	popfl
	pushfl
	popl	%eax
	/* restore original flags register */
	pushl	%ecx
	popfl
	cmp	%eax, %ecx
	je		check_CPUID_support.not_supported
check_CPUID_support.supported:
	clc
	ret
check_CPUID_support.not_supported:
	stc
	ret

/*
 * ________________________________________________________________________
 * Ensure the processor indeed supports long mode.
 */
	.align 4
	.code32
check_longmode_support:
	mov	$0x80000000, %eax
	cpuid
	cmp	$0x80000001, %eax
	jb		check_longmode_support.no_lmode_support
	mov	$0x80000001, %eax
	cpuid
	test	$CPUID_LMODE, %edx
	jz		check_longmode_support.no_lmode_support
	clc
	ret
check_longmode_support.no_lmode_support:
	stc
	ret

	.globl __load_idt
	.type	__load_idt, @function
__load_idt:
	lidtl	(%eax)
	ret
	.size __load_idt, . - __load_idt

	.align 16	/* following Intel's recommendation for GDT to be aligned on a 16 byte boundary */
	.type	bootstrap_lm64bit_GDT, @object
bootstrap_lm64bit_GDT:
/* The segment descriptors on x86-64 are 8 bytes long:
 *	word_0 : limit[0:15]
 *	word_1 : base[0:15]
 *	word_2 : base[16:23],  type, s, dpl, p
 *	word_3 : limit[16:19], avl,  l, d,   g, base[24:31]
 * And so do the following GDT segment descriptor entries: */
bootstrap_lm64bit_GDT.NULL:	.word 0, 0, 0, 0  					/* The NULL descriptor */
bootstrap_lm64bit_GDT.L_CODE:	.word 0xffff, 0x0, 0x9A00, 0xEF 	/* __KERNEL_CS: 64bit long-mode CS, R/O, base 0 limit 4GiB */
bootstrap_lm64bit_GDT.L_DATA:	.word 0xffff, 0x0, 0x9200, 0xCF 	/* __KERNEL_DS: 64bit long-mode DS, R/W, base 0 limit 4GiB */
bootstrap_lm64bit_GDT_End:
	.size bootstrap_lm64bit_GDT, . - bootstrap_lm64bit_GDT

	.type bootstrap_lm64bit_GDT_descriptor, @object
bootstrap_lm64bit_GDT_descriptor:
	.word bootstrap_lm64bit_GDT_End - bootstrap_lm64bit_GDT - 1	/* Limit (size - 1 as 0 designates 1 byte) */
	.long	bootstrap_lm64bit_GDT		/* Base Address */
	.size bootstrap_lm64bit_GDT_descriptor, . - bootstrap_lm64bit_GDT_descriptor

	.type bootstrap_lm64bit_IDT_descriptor, @object
bootstrap_lm64bit_IDT_descriptor:
	.word 0
	.long	0
	.size bootstrap_lm64bit_IDT_descriptor, . - bootstrap_lm64bit_IDT_descriptor

	.align 4
OKStr:					.asciz	"OK " __CONSOLE_ENDL "\n"
FailedStr:				.asciz	"FAILED! " __CONSOLE_ENDL
FatalErrorStr:			.asciz	"\rERROR: BOOT: Fatal executional error occurred while in 64bit long mode." __CONSOLE_ENDL "Cannot continue with bootstrap - SYSTEM HALTED." __CONSOLE_ENDL
#ifdef CONFIG_BOOTSTRAP_DEBUG
Sw64BitBootBanner:	.asciz	"\rDEBUG: BOOT: Entered x86-64 long mode execution environment. " __CONSOLE_ENDL "\n"
JumpDebugMsg:			.asciz	"DEBUG: BOOT: Jumping to the kernel code base address at 0x%lx... " __CONSOLE_ENDL
#endif /* CONFIG_BOOTSTRAP_DEBUG */

	.section .startup.data, "a"

	.align 8
bootstrap_idt_descriptor:	.quad 0

	.globl kernel_stack_virt_ptr
	.type kernel_stack_virt_ptr, @object
kernel_stack_virt_ptr:	.quad 0
	.size kernel_stack_virt_ptr, . - kernel_stack_virt_ptr

	.globl kernel_stack_phys_ptr
	.type kernel_stack_phys_ptr, @object
kernel_stack_phys_ptr:	.quad 0
	.size kernel_stack_phys_ptr, . - kernel_stack_phys_ptr

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
