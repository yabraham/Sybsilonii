
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/sytem/interrupts.c                                                       **
 **  Description: This code inititializes and sets up the kernel's IRQ handlers (aka ISRs).       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Interrupt Descriptor Table (IDT) to be able to respond to       **
 **  external interrupts.                                                                         **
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

#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/interrupts/interrupt_handlers.h>
#include <architecture/kernel/tables.h>
#include <memory-management/mm_percpu_memory.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>
#include <syslogger.h>
#include <string.h>
#include <ctype.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define IDT_TYPE_INTERRUPT __arch_x86_IDT_TYPE_INTERRUPT

#define IDT_IST_KERNEL		__arch_x86_IDT_IST_KERNEL
#define IDT_IST_INTERRUPT	__arch_x86_IDT_IST_INTERRUPT

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * There are 256 IDT entries in x86 architecture which are classified as:
 *
 *  Vectors   0 ...  31 : System exceptions and traps (see `exception_handling_setup.c')
 *  Vectors  32 ... 127 : External device interrupts (this file)
 */

static void
__arch_x86_install_kernel_external_interrupts_handlers (__arch_x86_idt_descriptor_t* idt_table)
{
	debug_printf_function_trace("idt_table=%p", idt_table);

	function_precondition ( idt_table != NULL );

	__arch_x86_idt_descriptor_t idt_desc;

	/* ____________________________________________________________________________________________
	 * System interrupts handlers (handlers for architecturally-defined interrupts.)
	 */

	/* Local APIC timer handler */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_INTERRUPT,
												__arch_x86_kernel_System_IRQ_lapic_Timer_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_IRQ_Vector_APIC_Timer, &idt_desc, idt_table);

	/* Local APIC error handler */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_INTERRUPT,
												__arch_x86_kernel_System_IRQ_lapic_Error_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_IRQ_Vector_APIC_Error, &idt_desc, idt_table);

	/* Local APIC spurious interrupt handler */
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_INTERRUPT,
												__arch_x86_kernel_System_IRQ_lapic_Spurious_entry, &idt_desc);
	__arch_x86_install_idt_descriptor(x86_IRQ_Vector_APIC_Spurious, &idt_desc, idt_table);

	/* ____________________________________________________________________________________________
	 * All the other I/O ISRs - default (currently unassigned) interrupt handlers.
	 */

#define INSTALL_EXTERNAL_IRQ_HANDLER(_vector, _name, _idt_desc, _idt_table)																\
	extern asmlinkage void __arch_x86_External_IRQ_ ## _vector ## _ ## _name ## _handler_entry(void) __asmlinkage;				\
	__arch_x86_create_idt_descriptor(__KERNEL_CS, IDT_TYPE_INTERRUPT, IDT_DPL_KERNEL, IDT_IST_INTERRUPT,							\
												__arch_x86_External_IRQ_ ## _vector ## _ ## _name ## _handler_entry, &(_idt_desc));		\
	__arch_x86_install_idt_descriptor((_vector), &(_idt_desc), (_idt_table))

#if CONFIG_SYSTEM_NR_IOAPICS > 0
	INSTALL_EXTERNAL_IRQ_HANDLER ( 34, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 35, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 36, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 37, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 38, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 39, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 40, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 41, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 42, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 43, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 44, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 45, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 46, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 47, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 48, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 49, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 50, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 51, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 52, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 53, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 54, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 55, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 56, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 57, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 58, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 59, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 60, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 61, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 62, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 63, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 64, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 65, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 66, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 67, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 68, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 69, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 70, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 71, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 72, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 73, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 74, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 75, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 76, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 77, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 78, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 79, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 80, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 81, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 82, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 83, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 84, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 85, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 86, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 87, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 88, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 89, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 90, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 91, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 92, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 93, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 94, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 95, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 96, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 97, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 98, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER ( 99, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (100, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (101, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (102, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (103, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (104, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (105, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (106, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (107, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (108, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (109, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (110, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (111, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (112, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (113, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (114, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (115, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (116, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (117, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (118, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (119, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (120, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (121, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (122, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (123, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (124, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (125, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (126, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (127, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (128, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (129, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (130, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (131, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (132, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (133, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (134, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (135, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (136, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (137, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (138, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (139, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (140, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (141, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (142, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (143, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (144, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (145, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (146, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (147, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (148, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (149, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (150, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (151, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (152, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (153, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (154, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (155, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (156, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (157, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (158, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (159, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (160, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (161, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (162, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (163, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (164, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (165, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (166, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (167, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (168, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (169, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (170, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (171, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (172, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (173, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (174, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (175, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (176, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (177, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (178, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (179, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (180, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (181, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (182, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (183, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (184, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (185, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (186, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (187, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (188, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (189, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (190, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (191, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (192, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (193, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (194, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (195, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (196, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (197, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (198, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (199, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (200, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (201, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (202, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (203, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (204, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (205, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (206, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (207, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (208, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (209, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (210, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (211, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (212, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (213, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (214, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (215, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (216, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (217, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (218, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (219, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (220, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (221, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (222, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (223, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (224, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (225, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (226, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (227, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (228, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (229, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (230, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (231, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (232, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (233, IOAPIC, idt_desc, idt_table);
	INSTALL_EXTERNAL_IRQ_HANDLER (234, IOAPIC, idt_desc, idt_table);
#endif /* CONFIG_SYSTEM_NR_IOAPICS */
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
__arch_x86_setup_kernel_external_interrupts_handling (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );
	function_precondition ( x86cpu->system_descriptors.kernel_idt_table != NULL );
	function_precondition ( x86cpu->system_descriptors.kernel_idt_pointer != NULL );
	function_precondition ( array_capacity(*x86cpu->system_descriptors.kernel_idt_table) >= CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS );

	__arch_x86_idt_descriptor_t *const idt_desc_table = (__arch_x86_idt_descriptor_t *) x86cpu->system_descriptors.kernel_idt_table;

	__arch_x86_install_kernel_external_interrupts_handlers(idt_desc_table);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
