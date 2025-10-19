
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/kernel_system_tables.c                                                   **
 **  Description: This code sets up the kernel's Interrupt Descriptors Table (IDT) and the Global **
 **               Descriptor Table (GDT).                                                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Global Descriptors Table (GDT) and the Interrupt Descriptor Ta- **
 **  ble (IDT) to be able to respond to exception, faults, aborts, traps and external interrupts. **
 **                                                                                               **
 **  The Global Descriptor Table (GDT) is a data structure used by x86 processors to define the   **
 **  characteristics of the various memory areas used during program execution, including the ba- **
 **  -se address, the size, and access privileges like executability and writability. These memo- **
 **  -ry areas are called segments.                                                               **
 **  The GDT can hold other descriptors than segment descriptors such as Task State Segment (TSS) **
 **  descriptors, Local Descriptor Table (LDT) descriptors, or Call Gate descriptors.             **
 **                                                                                               **
 **  The interrupt descriptor table (IDT) associates each exception or interrupt vector with a    **
 **  gate descriptor for the procedure or task used to service the associated exception or        **
 **  interrupt. Like the GDT and LDTs, the IDT is an array of 8-byte descriptors (in protected    **
 **  mode). Unlike the GDT, the first entry of the IDT may contain a descriptor. To form an index **
 **  into the IDT, the processor scales the exception or interrupt vector by eight (the number of **
 **  bytes in a gate descriptor). Because there are only 256 interrupt or exception vectors, the  **
 **  IDT need not contain more than 256 descriptors. It can contain fewer than 256 descriptors,   **
 **  because descriptors are required only for the interrupt and exception vectors that may       **
 **  occur. All empty descriptor slots in the IDT should have the present flag for the descriptor **
 **  set to 0.                                                                                    **
 **                                                                                               **
 **  The base addresses of the IDT should be aligned on an 8-byte boundary to maximize            **
 **  performance of cache line fills. The limit value is expressed in bytes and is added to the   **
 **  base address to get the address of the last valid byte. A limit value of 0 results in        **
 **  exactly 1 valid byte. Because IDT entries are always eight bytes long, the limit should      **
 **  always be one less than an integral multiple of eight (that is, 8N - 1).                     **
 **  The IDT may reside anywhere in the linear address space. As shown in Figure 6-1, the         **
 **  processor locates the IDT using the IDTR register. This register holds both a 32-bit base    **
 **  address and 16-bit limit for the IDT.                                                        **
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

/* ---------------------------------------------------------------------------------------------------- */

#include <architecture/system/system.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/kernel/tables.h>
#include <memory-management/mm_static_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <utilities/function_macros.h>
#include <string.h>
#include <ctype.h>
#include "../init/debug/include/UART.h"
#include "../init/debug/include/printf.h"

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Kernel Global Descriptors Table (GDT)  |                                                    //
 //  V                                         V                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* The kernel GDT segment descriptors */
__arch_x86_gdt_descriptor_t alignas(CACHE_LINE_SIZE) __arch_x86_kernel_gdt_table [__arch_x86_GDT_NR_ENTRIES] = {

/*0*/	[0]	= { 0 },

		/* --------------------------------------------------------------------------------------------------------------------------------------- */

		/* __KERNEL_CS: 64bit long-mode CS, Ro/X, base 0 limit 4GiB */
/*1*/	[GDT_ENTRY_KERNEL_CS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
												 .type = __arch_x86_SEG_CODE_XR, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_KERNEL, },
		/* __KERNEL_DS: 64bit long-mode DS, R/W, base 0 limit 4GiB */
/*2*/	[GDT_ENTRY_KERNEL_DS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
												 .type = __arch_x86_SEG_DATA_RW, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_KERNEL, },
		/* __KERNEL_TSS: 64bit long-mode TSS, R/W, base 0 limit 4GiB */
/*3*/	[GDT_ENTRY_KERNEL_TSS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
												 .type = __arch_x86_SEG_DATA_R, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_KERNEL, },

/*4*/ [GDT_ENTRY_KERNEL_TSS_IDX + 1] = { 0 }, /* __KERNEL_TSS (GDT_ENTRY_KERNEL_TSS_IDX) occupies two GDT entries */

		/* --------------------------------------------------------------------------------------------------------------------------------------- */

		/* __SYSTEM_CS: 64bit long-mode CS, Ro/X, base 0 limit 4GiB */
/*5*/	[GDT_ENTRY_SYSTEM_CS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
												 .type = __arch_x86_SEG_CODE_XR, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_SYSTEM, },
		/* __SYSTEM_DS: 64bit long-mode DS, R/W, base 0 limit 4GiB */
/*6*/	[GDT_ENTRY_SYSTEM_DS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
												 .type = __arch_x86_SEG_DATA_RW, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_SYSTEM, },
/*7*/	[GDT_ENTRY_SYSTEM_TSS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
												 .type = __arch_x86_SEG_DATA_R, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_SYSTEM, },

/*8*/ [GDT_ENTRY_SYSTEM_TSS_IDX + 1] = { 0 }, /*  __SYSTEM_TSS (GDT_ENTRY_SYSTEM_TSS_IDX) occupies two GDT entries */

		/* --------------------------------------------------------------------------------------------------------------------------------------- */

		/* __DRIVERLAND_CS: 64bit long-mode CS, Ro/X, base 0 limit 4GiB */
/*9*/	[GDT_ENTRY_DRIVERLAND_CS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
													 .type = __arch_x86_SEG_CODE_XR, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_DRIVER, },
		/* __DRIVERLAND_DS: 64bit long-mode DS, R/W, base 0 limit 4GiB */
/*10*/ [GDT_ENTRY_DRIVERLAND_DS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
														 .type = __arch_x86_SEG_DATA_RW, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_DRIVER, },
		/* __DRIVERLAND_TSS: 64bit long-mode TSS, R/W, base 0 limit 4GiB */
/*11*/ [GDT_ENTRY_DRIVERLAND_TSS_IDX] = { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
														.type = __arch_x86_SEG_DATA_R, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_DRIVER, },

/*12*/ [GDT_ENTRY_DRIVERLAND_TSS_IDX + 1] = { 0 }, /* _DRIVERLAND_TSS (GDT_ENTRY_DRIVERLAND_TSS_IDX) occupies two GDT entries */

		/* --------------------------------------------------------------------------------------------------------------------------------------- */

	/*
	 * NOTE:
	 * The order of the USERLAND segment descriptors adheres the order as expected
	 * by the SYSCALL and SYSRET instructions (please refer to the system programming guide). */

		/* __USERLAND_CS: Userspace 64bit long-mode CS, Ro/X, base 0 limit 4GiB */
/*13*/ [GDT_ENTRY_USERLAND_CS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
													 .type = __arch_x86_SEG_CODE_XR, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_USER, },
		/* __USERLAND_32BIT_CS: Userspace 32bit protected-mode CS, Ro/X, base 0 limit 4GiB */
/*14*/ [GDT_ENTRY_USERLAND_CS_32BIT_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
															 .type = __arch_x86_SEG_CODE_XR, .p = 1, .l = 0, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_USER, },
		/* __USERLAND_DS: Userspace 64bit long-mode DS, R/W, base 0 limit 4GiB */
/*15*/ [GDT_ENTRY_USERLAND_DS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
													 .type = __arch_x86_SEG_DATA_RW, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 1, .dpl = __arch_x86_DPL_USER, },
		/* __USERLAND_CS_64BIT_CS: Userspace 64bit long-mode CS, Ro/X, base 0 limit 4GiB
		 * NOTE - Should be exactly the same as GDT_TABLE[GDT_ENTRY_USERLAND_CS_IDX] above. */
/*16*/ [GDT_ENTRY_USERLAND_CS_64BIT_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
															 .type = __arch_x86_SEG_CODE_XR, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 0, .dpl = __arch_x86_DPL_USER, },
		/* __USERLAND_TSS: Userspace 64bit long-mode TSS, R/W, base 0 limit 4GiB */
/*17*/ [GDT_ENTRY_USERLAND_TSS_IDX]	= { .base_0_15 = 0, .base_16_23 = 0, .base_24_31 = 0, .limit_0_15 = 0xffff, .limit_16_19 = 0xf,
													 .type = __arch_x86_SEG_DATA_R, .p = 1, .l = 1, .g = 1, .s = 1, .d_b = 1, .dpl = __arch_x86_DPL_USER, },

/*18*/ [GDT_ENTRY_USERLAND_TSS_IDX + 1] = { 0 }, /*_USERLAND_TSS (GDT_ENTRY_USERLAND_TSS_IDX) occupies two GDT entries */

};

__arch_x86_gdt_descriptor_pointer_t __arch_x86_kernel_gdt_pointer;

//* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                         _                                                   //
 //  |  Kernel Interrupt Descriptor Table (IDT)  |                                                  //
 //  V                                           V                                                  //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* The kernel TSS tables */
__arch_x86_percpu_tss_t __arch_x86_kernel_tss_tables = { __static_percpu_initializer(__x86_boot_cpu_index) = { 0 } };

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
