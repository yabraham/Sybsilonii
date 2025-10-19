
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    descriptors.h                                                                   **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_DESCRIPTORS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_DESCRIPTORS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <architecture/machine/exceptions/exception_handling.h>
#include <architecture/assembler.h>

#if !defined __ASSEMBLY__

#include <memory-management/mm_static_percpu_memory.h>
#include <utilities/function_macros.h>
#include <debugging/function_invariants.h>
#include <debug/debug_trace_print.h>
#include <string.h>

#endif /* ! __ASSEMBLY__ */

/* ---------------------------------------------------------------------------------------------------- */

#define IDT_DPL_KERNEL	__arch_x86_DPL_KERNEL

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Descriptor type (S) flag:
 *   Determines if the segment descriptor is for a system segment or a code or data segment.
 * Type field:
 *   Determines the type of code, data, or system segment.
 * Limit field:
 *   Determines the size of the segment, along with the G flag and E flag (for data segments).
 * G flag:
 *   Determines the size of the segment, along with the limit field and E flag (for data segments).
 * E flag:
 *   Determines the size of the segment, along with the limit field and G flag.
 * Descriptor privilege level (DPL) field:
 *   Determines the privilege level of the segment.
 * Requested privilege level (RPL) field:
 *   Specifies the requested privilege level of a segment selector.
 * Current privilege level (CPL) field:
 *   Indicates the privilege level of the currently executing program or procedure. The term current
 *   privilege level (CPL) refers to the setting of this field.
 * User/supervisor (U/S) flag:
 *   Determines the type of page: user or supervisor.
 * Read/write (R/W) flag:
 *   Determines the type of access allowed to a page: read-only or read/write.
 * Execute-disable (XD) flag:
 *   Determines the type of access allowed to a page: executable or not-executable.
 */

typedef struct {
	uint16_t	limit_0_15;
	uint16_t	base_0_15;
	uint16_t	base_16_23  : 8, type : 4, s : 1, dpl : 2, p : 1;
	uint16_t	limit_16_19 : 4, avl  : 1, l : 1, d_b  : 1, g : 1, base_24_31 : 8;
} __arch_x86_segment_descriptor_8byte_t;

_Static_assert_struct_layout(__arch_x86_segment_descriptor_8byte_t, limit_0_15, 0);
_Static_assert_struct_layout(__arch_x86_segment_descriptor_8byte_t, base_0_15, 2);
/*_Static_assert_struct_layout(__arch_x86_segment_descriptor_8byte_t, base_16_23, 4);*/
/*_Static_assert_struct_layout(__arch_x86_segment_descriptor_8byte_t, limit_16_19, 6);*/
_Static_assert_struct_sizeof(__arch_x86_segment_descriptor_8byte_t, 4 * sizeof(uint16_t));

typedef struct {
	uint16_t	offset_0_15;
	uint16_t	segment;
	uint16_t	__reserved0 : 5, zero0 : 3, type : 3, d : 1, zero1 : 1, dpl : 2, p : 1;
	uint16_t	offset_16_31;
} __arch_x86_idt_descriptor_8byte_t;

_Static_assert_struct_layout(__arch_x86_idt_descriptor_8byte_t, segment, 2);
_Static_assert_struct_layout(__arch_x86_idt_descriptor_8byte_t, offset_16_31, 6);
_Static_assert_struct_sizeof(__arch_x86_idt_descriptor_8byte_t, 4 * sizeof(uint16_t));

typedef struct {
	uint16_t	offset_0_15;
	uint16_t	segment;
	uint16_t	ist : 3, zero0 : 5, type : 4, zero1: 1, dpl : 2, p : 1;
	uint16_t	offset_16_31;
	uint32_t	offset_32_63;
	uint32_t	__reserved0;
} __arch_x86_idt_descriptor_16byte_t;

_Static_assert_struct_layout(__arch_x86_idt_descriptor_16byte_t, segment, 2);
_Static_assert_struct_layout(__arch_x86_idt_descriptor_16byte_t, offset_16_31, 6);
_Static_assert_struct_layout(__arch_x86_idt_descriptor_16byte_t, offset_32_63, 8);
_Static_assert_struct_layout(__arch_x86_idt_descriptor_16byte_t, __reserved0, 12);
_Static_assert_struct_sizeof(__arch_x86_idt_descriptor_16byte_t, 4 * sizeof(uint16_t) + 2 * sizeof(uint32_t));

#define __arch_x86_IDT_TYPE_TASK			0x5
#define __arch_x86_IDT_TYPE_TRAP			0x7
#define __arch_x86_IDT_TYPE_CALL			0xC
#define __arch_x86_IDT_TYPE_INTERRUPT	0xE

#ifdef __x86_64__
#	define __arch_x86_GDT_NR_ENTRIES		24
#elif defined __i386__ || __x86_32__
#	define __arch_x86_GDT_NR_ENTRIES		32
#else
#	error Could not detect the target x86 ELF architecture (either i386 or x86-64)
#endif

#ifdef __x86_64__
/* In accordance with section 6.14.5 (Interrupt Stack Table) of the Intel 64 and IA-32 "System Programming Guide",
 * the motivation for the IST mechanism is to provide a method for specific interrupts (such as NMI, double-fault,
 * and machine-check) to always execute on a known good stack.
 */
#	define __arch_x86_IDT_IST_KERNEL			0
#	define __arch_x86_IDT_IST_GENERAL		1
#	define __arch_x86_IDT_IST_MCE				2
#	define __arch_x86_IDT_IST_NMI				3
#	define __arch_x86_IDT_IST_DF				4
#	define __arch_x86_IDT_IST_DB				5
#	define __arch_x86_IDT_IST_INTERRUPT		6
#endif /* __x86_64__ */

typedef struct __arch_x86_16bit_tss {
	uint16_t previous_task_link;
	uint16_t	sp0;
	uint16_t	ss0;
	uint16_t	sp1;
	uint16_t	ss1;
	uint16_t	ss2;
	uint16_t	sp2;
	uint16_t	ip;
	uint16_t	flags;
	uint16_t	ax;
	uint16_t	cx;
	uint16_t	dx;
	uint16_t	bx;
	uint16_t	sp;
	uint16_t	bp;
	uint16_t	si;
	uint16_t	di;
	uint16_t	es_selector;
	uint16_t	cs_selector;
	uint16_t	ss_selector;
	uint16_t	ds_selector;
	uint16_t	task_ldt_selector;
} __arch_x86_16bit_tss_t;

_Static_assert_struct_layout(__arch_x86_16bit_tss_t, previous_task_link, 0);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, sp0, 2);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ss0, 4);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, sp1, 6);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ss1, 8);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ss2, 10);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, sp2, 12);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ip, 14);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, flags, 16);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ax, 18);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, cx, 20);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, dx, 22);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, bx, 24);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, sp, 26);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, bp, 28);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, si, 30);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, di, 32);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, es_selector, 34);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, cs_selector, 36);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ss_selector, 38);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, ds_selector, 40);
_Static_assert_struct_layout(__arch_x86_16bit_tss_t, task_ldt_selector, 42);

_Static_assert_struct_sizeof(__arch_x86_16bit_tss_t, 22 * sizeof(uint16_t));

typedef struct __arch_x86_64bit_tss {
	uint32_t	_reserved0;
	uint32_t	rsp[3][2];
	uint32_t	_reserved1;
	uint32_t	_reserved2;
	uint32_t	ist[7][2];
	uint32_t _reserved3;
	uint32_t _reserved4;
	uint16_t	_reserved5;
	uint16_t	iomap_base_address;
} __arch_x86_64bit_tss_t;

_Static_assert_struct_layout(__arch_x86_64bit_tss_t, _reserved0, 0);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, rsp[0], 4);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, rsp[1], 12);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, rsp[2], 20);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, _reserved1, 28);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, _reserved2, 32);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[0], 36);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[1], 44);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[2], 52);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[3], 60);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[4], 68);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[5], 76);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, ist[6], 84);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, _reserved3, 92);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, _reserved4, 96);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, _reserved5, 100);
_Static_assert_struct_layout(__arch_x86_64bit_tss_t, iomap_base_address, 102);
_Static_assert_struct_sizeof(__arch_x86_64bit_tss_t, 25 * sizeof(uint32_t) + 2 * sizeof(uint16_t));

#ifdef __x86_64__
typedef __arch_x86_64bit_tss_t __arch_x86_tss_t;
#else /* i386 */
typedef __arch_x86_16bit_tss_t __arch_x86_tss_t;
#endif /* __x86_64__ */

__declare_static_percpu_type(__arch_x86_tss_t) __arch_x86_percpu_tss_t;

typedef struct {
	uint16_t	limit_0_15;
	uint16_t	base_0_15;
	uint16_t	base_16_23  : 8, type : 5, dpl : 2, p  : 1;
	uint16_t	limit_16_19 : 4, avl  : 1, __reserved0 : 2, g : 1, base_24_31 : 8;
} __arch_x86_ldt_tss_descriptor_8byte_t;

_Static_assert_struct_layout(__arch_x86_ldt_tss_descriptor_8byte_t, limit_0_15, 0);
_Static_assert_struct_layout(__arch_x86_ldt_tss_descriptor_8byte_t, base_0_15, 2);
_Static_assert_struct_sizeof(__arch_x86_ldt_tss_descriptor_8byte_t, 4 * sizeof(uint16_t));

typedef struct {
	uint16_t	limit_0_15;
	uint16_t	base_0_15;
	uint16_t	base_16_23  : 8, type : 5, dpl         : 2, p : 1;
	uint16_t	limit_16_19 : 4, avl  : 1, __reserved0 : 2, g : 1, base_24_31 : 8;
	uint32_t	base_32_63;
	uint32_t	__reserved1 : 8, zero0 : 5, __reserved2 : 19;
} __arch_x86_ldt_tss_descriptor_16byte_t;

_Static_assert_struct_layout(__arch_x86_ldt_tss_descriptor_16byte_t, limit_0_15, 0);
_Static_assert_struct_layout(__arch_x86_ldt_tss_descriptor_16byte_t, base_0_15, 2);
_Static_assert_struct_layout(__arch_x86_ldt_tss_descriptor_16byte_t, base_32_63, 8);
_Static_assert_struct_sizeof(__arch_x86_ldt_tss_descriptor_16byte_t, 4 * sizeof(uint16_t) + 2 * sizeof(uint32_t));

typedef struct {
	uint16_t	size;
	uint16_t base[2];		/* two uint16_t instead of one uint32_t due to alignment requirement */
} __arch_x86_descriptor_pointer_32bit_t;

_Static_assert_struct_layout(__arch_x86_descriptor_pointer_32bit_t, base, 2);
_Static_assert_struct_sizeof(__arch_x86_descriptor_pointer_32bit_t, 3 * sizeof(uint16_t));

typedef struct {
	uint16_t	size;
	uint16_t	base[4];		/* four uint16_t instead of one uint64_t due to alignment requirement */
} __arch_x86_descriptor_pointer_64bit_t;

_Static_assert_struct_layout(__arch_x86_descriptor_pointer_64bit_t, base, 2);
_Static_assert_struct_sizeof(__arch_x86_descriptor_pointer_64bit_t, 5 * sizeof(uint16_t));

typedef __arch_x86_segment_descriptor_8byte_t	__arch_x86_segment_descriptor_t;
typedef __arch_x86_segment_descriptor_8byte_t	__arch_x86_gdt_descriptor_t;

#ifdef __x86_64__
typedef __arch_x86_idt_descriptor_16byte_t		__arch_x86_idt_descriptor_t;
typedef __arch_x86_ldt_tss_descriptor_16byte_t	__arch_x86_ldt_tss_descriptor_t;
typedef __arch_x86_ldt_tss_descriptor_16byte_t	__arch_x86_ldt_descriptor_t;
typedef __arch_x86_ldt_tss_descriptor_16byte_t	__arch_x86_tss_descriptor_t;
typedef __arch_x86_descriptor_pointer_64bit_t 	__arch_x86_gdt_descriptor_pointer_t;
typedef __arch_x86_descriptor_pointer_64bit_t 	__arch_x86_idt_descriptor_pointer_t;
typedef __arch_x86_descriptor_pointer_64bit_t 	__arch_x86_ldt_descriptor_pointer_t;
typedef __arch_x86_descriptor_pointer_64bit_t 	__arch_x86_tr_descriptor_pointer_t;
#else
typedef __arch_x86_idt_descriptor_8byte_t			__arch_x86_idt_descriptor_t;
typedef __arch_x86_ldt_tss_descriptor_8byte_t	__arch_x86_ldt_tss_descriptor_t;
typedef __arch_x86_ldt_tss_descriptor_8byte_t	__arch_x86_ldt_descriptor_t;
typedef __arch_x86_ldt_tss_descriptor_8byte_t	__arch_x86_tss_descriptor_t;
typedef __arch_x86_descriptor_pointer_32bit_t 	__arch_x86_gdt_descriptor_pointer_t;
typedef __arch_x86_descriptor_pointer_32bit_t 	__arch_x86_idt_descriptor_pointer_t;
typedef __arch_x86_descriptor_pointer_32bit_t 	__arch_x86_ldt_descriptor_pointer_t;
typedef __arch_x86_descriptor_pointer_32bit_t 	__arch_x86_tr_descriptor_pointer_t;
#endif /* __x86_64__ */

typedef __arch_x86_idt_descriptor_t	__arch_x86_interrupt_descriptor_t;
typedef __arch_x86_idt_descriptor_t	__arch_x86_trap_descriptor_t;

__declare_static_percpu_array_type(__arch_x86_idt_descriptor_t, CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS) __arch_x86_percpu_idt_table_t;

__declare_static_percpu_type(__arch_x86_gdt_descriptor_pointer_t) __arch_x86_percpu_gdt_descriptor_pointer_t;
__declare_static_percpu_type(__arch_x86_idt_descriptor_pointer_t) __arch_x86_percpu_idt_descriptor_pointer_t;
__declare_static_percpu_type(__arch_x86_ldt_descriptor_pointer_t) __arch_x86_percpu_ldt_descriptor_pointer_t;
__declare_static_percpu_type(__arch_x86_tr_descriptor_pointer_t) __arch_x86_percpu_tr_descriptor_pointer_t;

__declare_static_percpu_array_type(__arch_x86_gdt_descriptor_t, __arch_x86_GDT_NR_ENTRIES) __arch_x86_percpu_gdt_descriptor_t;
__declare_static_percpu_type(__arch_x86_ldt_descriptor_t) __arch_x86_percpu_ldt_descriptor_t;
__declare_static_percpu_type(__arch_x86_tss_descriptor_t) __arch_x86_percpu_tss_descriptor_t;

_Static_assert ( sizeof(__arch_x86_tss_descriptor_t) <= 2 * sizeof(__arch_x86_gdt_descriptor_t), "Expected TSS segment descriptor to occupy no more than two GDT slots" );

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_gdt / __arch_x86_load_gdt
 * Description   : Save and load the Global Descriptor Table (GDT).
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_gdt (__arch_x86_gdt_descriptor_pointer_t* gdt_desc_ptr) __asmlinkage;
extern asmlinkage void __arch_x86_load_gdt (const __arch_x86_gdt_descriptor_pointer_t* gdt_desc_ptr) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_idt / __arch_x86_load_idt
 * Description   : Save and load the Interrupts Descriptor Table (IDT).
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_idt (__arch_x86_idt_descriptor_pointer_t* idt_desc_ptr) __asmlinkage;
extern asmlinkage void __arch_x86_load_idt (const __arch_x86_idt_descriptor_pointer_t* idt_desc_ptr) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_ldt / __arch_x86_load_ldt
 * Description   : Save and load the Local Descriptor Table (LDT).
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_ldt (uint16_t* ldt_desc_selector) __asmlinkage;
extern asmlinkage void __arch_x86_load_ldt (uint16_t ldt_desc_selector) __asmlinkage;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_save_tr / __arch_x86_load_tr
 * Description   : Save and load the Task Register (TR).
 ********************************************************************************************************/

extern asmlinkage void __arch_x86_save_tr (uint16_t* tr_desc_selector) __asmlinkage;
extern asmlinkage void __arch_x86_load_tr (uint16_t tr_desc_selector) __asmlinkage;

static inline void __arch_x86_create_segment_descriptor
	(	unsigned long base, uint32_t limit, char type, char s, char dpl, char p, char avl, char l, char d, char g,
		__arch_x86_segment_descriptor_t* seg_desc );

static inline uint64_t __arch_x86_create_segment_descriptor_simple (unsigned long base, uint32_t limit, uint16_t flag);

static inline void
__arch_x86_create_8byte_idt_descriptor (	uint16_t segment, uint16_t type, uint16_t dpl,
														__arch_x86_exception_handler_t handler, __arch_x86_idt_descriptor_8byte_t* idt_desc );

static inline void
__arch_x86_create_16byte_idt_descriptor (	uint16_t segment, uint16_t type, uint16_t dpl, uint8_t ist,
														__arch_x86_exception_handler_t handler, __arch_x86_idt_descriptor_16byte_t* idt_desc );

static inline void
__arch_x86_create_8byte_ldt_tss_descriptor (	uint32_t base, uint16_t type, uint16_t dpl, uint32_t limit,
															__arch_x86_ldt_tss_descriptor_8byte_t* ldt_tss_desc );

static inline void
__arch_x86_create_16byte_ldt_tss_descriptor (uint64_t base, uint16_t type, uint16_t dpl, uint32_t limit,
															__arch_x86_ldt_tss_descriptor_16byte_t* ldt_tss_desc);

static inline __arch_x86_descriptor_pointer_32bit_t __arch_x86_create_descriptor_32bit_pointer (uint32_t base, uint16_t size);
static inline __arch_x86_descriptor_pointer_64bit_t __arch_x86_create_descriptor_64bit_pointer (uint64_t base, uint16_t size);

static inline void __arch_x86_create_idt_descriptor (uint16_t segment, uint16_t type, uint16_t dpl, uint8_t ist,
																	  __arch_x86_exception_handler_t handler, __arch_x86_idt_descriptor_t* idt_desc);
static inline void __arch_x86_create_ldt_descriptor (unsigned long base, unsigned int type, unsigned int dpl, unsigned int limit,
																	  __arch_x86_ldt_descriptor_t* ldt_desc);
static inline void __arch_x86_create_tss_descriptor (unsigned long base, unsigned int type, unsigned int dpl, unsigned int limit,
																	  __arch_x86_tss_descriptor_t* tss_desc);

static inline void __arch_x86_add_segment_descriptor (unsigned int index, const void *const seg_desc, unsigned int size,
																		__arch_x86_gdt_descriptor_t *const gdt_table);
static inline void __arch_x86_install_idt_descriptor (unsigned int index, const __arch_x86_idt_descriptor_t *const idt_desc,
																		__arch_x86_idt_descriptor_t *const idt_table);
static inline void __arch_x86_add_tss_descriptor (unsigned int index, const __arch_x86_ldt_tss_descriptor_t *const tss_desc,
																  __arch_x86_gdt_descriptor_t *const gdt_table);

static inline __arch_x86_gdt_descriptor_pointer_t __arch_x86_create_gdt_descriptor_pointer (unsigned long base, unsigned int size);

static inline void
__arch_x86_setup_idt (const __arch_x86_idt_descriptor_t* idt_table, size_t nr_idt_entries,
							 __arch_x86_idt_descriptor_pointer_t* idt_pointer);

static inline uint32_t  __x86_desc_pointer_32bit_base( const __arch_x86_descriptor_pointer_32bit_t* desc_ptr);
static inline uint64_t  __x86_desc_pointer_64bit_base( const __arch_x86_descriptor_pointer_64bit_t* desc_ptr);

static inline uint16_t  __x86_desc_pointer_32bit_size (const __arch_x86_descriptor_pointer_32bit_t* desc_ptr);
static inline uint16_t  __x86_desc_pointer_64bit_size (const __arch_x86_descriptor_pointer_64bit_t* desc_ptr);

static inline unsigned long __x86_gdt_desc_pointer_base (const __arch_x86_gdt_descriptor_pointer_t* desc_ptr);
static inline unsigned long __x86_idt_desc_pointer_base (const __arch_x86_idt_descriptor_pointer_t* desc_ptr);
static inline unsigned long __x86_ldt_desc_pointer_base (const __arch_x86_ldt_descriptor_pointer_t* desc_ptr);
static inline unsigned long __x86_tr_desc_pointer_base (const __arch_x86_tr_descriptor_pointer_t* desc_ptr);

static inline unsigned long __x86_gdt_desc_pointer_size (const __arch_x86_gdt_descriptor_pointer_t* desc_ptr);
static inline unsigned long __x86_idt_desc_pointer_size (const __arch_x86_idt_descriptor_pointer_t* desc_ptr);
static inline unsigned long __x86_ldt_desc_pointer_size (const __arch_x86_ldt_descriptor_pointer_t* desc_ptr);
static inline unsigned long __x86_tr_desc_pointer_size (const __arch_x86_tr_descriptor_pointer_t* desc_ptr);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_segment_descriptor
 * Description   : Helper function to preprare a segment descriptor.
 ***********************************************************************************************************/

static inline void
__arch_x86_create_segment_descriptor (unsigned long base, uint32_t limit, char type, char s, char dpl, char p, char avl,
												  char l, char d_b, char g, __arch_x86_segment_descriptor_t* seg_desc )
{
	function_precondition ( seg_desc != NULL );

	seg_desc->base_0_15		= base & 0xFFFF;
	seg_desc->base_16_23		= (base > 16) & 0xFF;
	seg_desc->base_24_31		= (base > 24) & 0xFF;
	seg_desc->limit_0_15		= limit & 0xFFFF;
	seg_desc->limit_16_19	= (limit >> 16) & 0xF;
	seg_desc->type				= type;
	seg_desc->s					= s;
	seg_desc->dpl				= dpl;
	seg_desc->p					= p;
	seg_desc->avl				= avl;
	seg_desc->l					= l;
	seg_desc->d_b				= d_b;
	seg_desc->g					= g;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_create_segment_descriptor_simple
 * Description   : A simpler version of `__arch_x86_create_segment_descriptor' but with some default values.
 ************************************************************************************************************/

static inline uint64_t
__arch_x86_create_segment_descriptor_simple (unsigned long base, uint32_t limit, uint16_t flag)
{
   uint64_t descriptor;

    // Create the high 32 bit segment
    descriptor  =  limit			& 0x000F0000; // set limit bits 19:16
    descriptor |= (flag <<  8)	& 0x00F0FF00; // set type, p, dpl, s, g, d/b, l and avl fields
    descriptor |= (base >> 16)	& 0x000000FF; // set base bits 23:16
    descriptor |=  base				& 0xFF000000; // set base bits 31:24

    // Shift by 32 to allow for low part of segment
    descriptor <<= 32;

    // Create the low 32 bit segment
    descriptor |= base << 16;			// set base bits 15:0
    descriptor |= limit  & 0x0000FFFF;	// set limit bits 15:0

#ifdef __x86_64__
	descriptor |= base & (0xFFFFFFFFULL << 32);
#endif /* __x86_64__ */

	return descriptor;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_idt_descriptor
 * Description   : Helper function to preprare an Interrupt Descriptor Table (IDT) descriptor for either
 *                 the i386 or x86-64 architecture.
 ***********************************************************************************************************/

static inline void
__arch_x86_create_idt_descriptor (	uint16_t segment, uint16_t type, uint16_t dpl, uint8_t ist,
												__arch_x86_exception_handler_t handler, __arch_x86_idt_descriptor_t* idt_desc )
{
#ifdef __x86_64__
	__arch_x86_create_16byte_idt_descriptor(segment, type, dpl, ist, handler, idt_desc);
#else	/* __i386__ */
	__arch_x86_create_8byte_idt_descriptor(segment, type, dpl, handler, idt_desc);
#endif /* __x86_64__ */
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_ldt_descriptor
 * Description   : Helper function to preprare an Local Descriptor Table (LDT) descriptor for either
 *                 the i386 or x86-64 architecture.
 ***********************************************************************************************************/

static inline void
__arch_x86_create_ldt_descriptor (unsigned long base, unsigned int type, unsigned int dpl, unsigned int limit,
											 __arch_x86_ldt_descriptor_t* ldt_desc)
{
#ifdef __x86_64__
	__arch_x86_create_16byte_ldt_tss_descriptor(base, type, dpl, limit, ldt_desc);
#else	/* __i386__ */
	__arch_x86_create_8byte_ldt_tss_descriptor(base, type, dpl, limit, ldt_desc);
#endif /* __x86_64__ */
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_tss_descriptor
 * Description   : Helper function to preprare an Task State Segment (TSS) descriptor for either
 *                 the i386 or x86-64 architecture.
 ***********************************************************************************************************/

static inline void
__arch_x86_create_tss_descriptor (unsigned long base, unsigned int type, unsigned int dpl, unsigned int limit,
											 __arch_x86_tss_descriptor_t* tss_desc)
{
#ifdef __x86_64__
	__arch_x86_create_16byte_ldt_tss_descriptor(base, type, dpl, limit, tss_desc);
#else	/* __i386__ */
	__arch_x86_create_8byte_ldt_tss_descriptor(base, type, dpl, limit, tss_desc);
#endif	/* __x86_64__ */
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_8byte_idt_descriptor
 * Description   : Helper function to preprare an 8byte IDT descriptor suitable for i386 architecture.
 ***********************************************************************************************************/

static inline void
__arch_x86_create_8byte_idt_descriptor (	uint16_t segment, uint16_t type, uint16_t dpl,
														__arch_x86_exception_handler_t handler, __arch_x86_idt_descriptor_8byte_t* idt_desc )
{
	debug_printf_function_trace("segment=%u,type=%d,dpl=%d,handler=%d,idt_desc=%p",
		segment, type, dpl, handler, idt_desc);

	function_precondition ( idt_desc != NULL );

#ifdef __x86_64__
	uint64_t handler_addr = (uint64_t) handler;
#else	/* __i386__ */
	uint32_t handler_addr = (uint32_t) handler;
#endif /* __x86_64__ */

	const __arch_x86_idt_descriptor_8byte_t desc = {
		.segment			= segment,	/* segment selector */
		.offset_0_15	= handler_addr & 0xffff,
		.offset_16_31	= (handler_addr >> 16) & 0xffff,
		.type				= type,	/* type (interrupt or trap) */
		.dpl				= dpl,	/* descriptor privilege level */
		.d					= 1,		/* size of gate 32bit */
		.p					= 1,		/* present */
	};

	*idt_desc = desc;

	debug_printf_trace("desc=0x%lx", desc);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_16byte_idt_descriptor
 * Description   : Helper function to preprare an 16byte IDT descriptor suitable for x86-64 architecture.
 ***********************************************************************************************************/

static inline void
__arch_x86_create_16byte_idt_descriptor (	uint16_t segment, uint16_t type, uint16_t dpl, uint8_t ist,
														__arch_x86_exception_handler_t handler, __arch_x86_idt_descriptor_16byte_t* idt_desc )
{
	debug_printf_function_trace("segment=%u,type=%d,dpl=%d,handler=%d,idt_desc=%p",
		segment, type, dpl, handler, idt_desc);

	function_precondition ( idt_desc != NULL );

#ifdef __x86_64__
	uint64_t handler_addr = (uint64_t) handler;
#else	/* __i386__ */
	uint32_t handler_addr = (uint32_t) handler;
#endif /* __x86_64__ */

	__arch_x86_idt_descriptor_16byte_t desc = {
		.segment			= segment,	/* segment selector */
		.offset_0_15	= handler_addr & 0xffff,
		.offset_16_31	= (handler_addr >> 16) & 0xffff,
#ifdef __x86_64__
		.offset_32_63	= (handler_addr >> 32) & 0xffffffff,
#endif /* __x86_64__ */
		.type				= type | 0x8,	/* type (interrupt or trap) */
		.dpl				= dpl,			/* descriptor privilege level */
		.ist				= ist,			/* interrupt stack table */
		.p					= 1,				/* present */
	};

	*idt_desc = desc;
}

static inline void
__arch_x86_create_8byte_ldt_tss_descriptor (	uint32_t base, uint16_t type, uint16_t dpl, uint32_t limit,
															__arch_x86_ldt_tss_descriptor_8byte_t* ldt_tss_desc)
{
	debug_printf_function_trace("base=%u,type=%d,dpl=%d,limit=%u,ldt_tss_desc=%p",
		base, type, dpl, limit, ldt_tss_desc);

	function_precondition ( ldt_tss_desc != NULL );

	const __arch_x86_ldt_tss_descriptor_8byte_t desc = {
		.limit_0_15		= limit & 0xffff,
		.limit_16_19	= (limit > 16) & 0xf,
		.base_0_15		= base & 0xffff,
		.base_16_23		= (base >> 16) & 0xff,
		.base_24_31		= (base >> 24) & 0xff,
		.type				= type | 0x8,	/* type (interrupt or trap) */
		.dpl				= dpl,			/* descriptor privilege level */
		.p					= 1,				/* present */
	};

	*ldt_tss_desc = desc;

	debug_printf_trace("desc=0x%lx", desc);
}

static inline void
__arch_x86_create_16byte_ldt_tss_descriptor (uint64_t base, uint16_t type, uint16_t dpl, uint32_t limit,
															__arch_x86_ldt_tss_descriptor_16byte_t* ldt_tss_desc)
{
	debug_printf_function_trace("base=0x%llx,type=%d,dpl=%d,limit=0x%lx,ldt_tss_desc=%p",
		base, type, dpl, limit, ldt_tss_desc);

	function_precondition ( ldt_tss_desc != NULL );

	const __arch_x86_ldt_tss_descriptor_16byte_t desc = {
		.limit_0_15		= limit & 0xffff,
		.limit_16_19	= (limit >> 16) & 0xf,
		.base_0_15		= base & 0xffff,
		.base_16_23		= (base >> 16) & 0xff,
		.base_24_31		= (base >> 24) & 0xff,
		.base_32_63		= (base >> 32) & 0xffffffff,
		.type				= type | 0x8,	/* type (interrupt or trap) */
		.dpl				= dpl,			/* descriptor privilege level */
		.p					= 1,				/* present */
	};

	*ldt_tss_desc = desc;

	debug_printf_trace("desc=0x%llx", desc);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_descriptor_32bit_pointer
 * Description   : Helper function to preprare an descriptor pointer structure for i386 architecture.
 ***********************************************************************************************************/

static inline __arch_x86_descriptor_pointer_32bit_t
__arch_x86_create_descriptor_32bit_pointer (uint32_t base, uint16_t size)
{
	const __arch_x86_descriptor_pointer_32bit_t desc_ptr = {
		.size = size,
		.base[0] = base & 0xFFFF,
		.base[1] = (base >> 16) & 0xFFFF,
	};
	return desc_ptr;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_descriptor_64bit_pointer
 * Description   : Helper function to preprare an descriptor pointer structure for x86-64 architecture.
 ***********************************************************************************************************/

static inline __arch_x86_descriptor_pointer_64bit_t
__arch_x86_create_descriptor_64bit_pointer (uint64_t base, uint16_t size)
{
	const __arch_x86_descriptor_pointer_64bit_t desc_ptr = {
		.size = size,
		.base[0] = base & 0xFFFF,
		.base[1] = (base >> 16) & 0xFFFF,
		.base[2] = (base >> 32) & 0xFFFF,
		.base[3] = (base >> 48) & 0xFFFF,
	};
	return desc_ptr;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_create_gdt_descriptor_pointer
 * Description   : Helper function to preprare a GDT segment descriptor pointer structure.
 ***********************************************************************************************************/

static inline __arch_x86_gdt_descriptor_pointer_t
__arch_x86_create_gdt_descriptor_pointer (unsigned long base, unsigned int size)
{
#ifdef __x86_64__
	return __arch_x86_create_descriptor_64bit_pointer(base, size);
#else	/* __i386__ */
	return __arch_x86_create_descriptor_32bit_pointer(base, size);
#endif /* __x86_64__ */
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_add_gdt_segment_descriptor
 * Description   : Add a segment descriptor entry @seg_desc to the given GDT table @gdt_table at @index.
 ********************************************************************************************************/

static inline void
__arch_x86_add_segment_descriptor (unsigned int index, const void *const seg_desc, unsigned int size,
											  __arch_x86_gdt_descriptor_t *const gdt_table)
{
	debug_printf_function_trace("index=%u,seg_desc=%p,size=%u,gdt_table=%p", index, seg_desc, size, gdt_table);

	function_precondition ( seg_desc != NULL );
	function_precondition ( gdt_table != NULL );
	function_precondition ( size > 0 );

	memcpy(&gdt_table[index], seg_desc, size);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_add_gdt_segment_descriptor
 * Description   : Add a segment descriptor entry @seg_desc to the given GDT table @gdt_table at @index.
 ********************************************************************************************************/

static inline void
__arch_x86_add_tss_descriptor (unsigned int index, const __arch_x86_ldt_tss_descriptor_t *const tss_desc,
										 __arch_x86_gdt_descriptor_t *const gdt_table)
{
	debug_printf_function_trace("index=%u,seg_desc=%p,gdt_table=%p", index, tss_desc, gdt_table);
	__arch_x86_add_segment_descriptor(index, tss_desc, sizeof(*gdt_table), gdt_table);
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_install_idt_descriptor
 * Description   : Add an IDT descriptor entry @idt_desc to the given IDT table @idt_table.
 ********************************************************************************************************/

static inline void
__arch_x86_install_idt_descriptor (unsigned int index, const __arch_x86_idt_descriptor_t *const idt_desc,
											  __arch_x86_idt_descriptor_t *const idt_table)
{
	debug_printf_function_trace("index=%u,idt_desc=%p,idt_table=%p", index, idt_desc, idt_table);
	function_precondition ( idt_desc != NULL );
	function_precondition ( idt_table != NULL );
	idt_table[index] = *idt_desc;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_setup_idt
 * Description   : Modify the IDT pointer @idt_pointer to point to the given IDT table @idt_table and
 *                 load it into the CPU's IDT register making the IDT table @idt_table active.
 ***********************************************************************************************************/

static inline void
__arch_x86_setup_idt (const __arch_x86_idt_descriptor_t *const idt_table, const size_t nr_idt_entries,
							 __arch_x86_idt_descriptor_pointer_t *const idt_pointer)
{
	debug_printf_function_trace("idt_table=%p,nr_idt_entries=%p,idt_pointer=%p", idt_table, nr_idt_entries, idt_pointer);

	function_precondition ( idt_table != NULL );
	function_precondition ( idt_pointer != NULL );
	function_precondition ( nr_idt_entries > 0 );

	idt_pointer->size = nr_idt_entries * sizeof(*idt_table) - 1;
	memcpy(&idt_pointer->base, &idt_table, sizeof(idt_pointer->base));

	__arch_x86_load_idt(idt_pointer);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __x86_desc_pointer_32bit_base / __x86_desc_pointer_64bit_base
 * Description   : Helper function to extract the base pointer from a descriptor pointer structure.
 ***********************************************************************************************************/

static inline uint32_t
__x86_desc_pointer_32bit_base (const __arch_x86_descriptor_pointer_32bit_t *const desc_ptr)
{
	function_precondition ( desc_ptr != NULL );

	const uint32_t base_32bit_addr =
		(uint32_t)desc_ptr->base[0]
		| (uint32_t)desc_ptr->base[1] << 16;

	return base_32bit_addr;
}

static inline uint64_t
__x86_desc_pointer_64bit_base(const __arch_x86_descriptor_pointer_64bit_t *const desc_ptr)
{
	function_precondition ( desc_ptr != NULL );

	const uint32_t base_64bit_addr =
		(uint64_t)desc_ptr->base[0]
		| (uint64_t)desc_ptr->base[1] << 16
		| (uint64_t)desc_ptr->base[2] << 32
		| (uint64_t)desc_ptr->base[3] << 48;

	return base_64bit_addr;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __x86_desc_pointer_32bit_size / __x86_desc_pointer_64bit_size
 * Description   : Helper function to extract the size from a descriptor pointer structure.
 ***********************************************************************************************************/

static inline uint16_t
__x86_desc_pointer_32bit_size (const __arch_x86_descriptor_pointer_32bit_t *const desc_ptr)
{
	function_precondition ( desc_ptr != NULL );
	return desc_ptr->size & 0xFFFF;
}

static inline uint16_t
__x86_desc_pointer_64bit_size(const __arch_x86_descriptor_pointer_64bit_t *const desc_ptr)
{
	function_precondition ( desc_ptr != NULL );
	return desc_ptr->size & 0xFFFF;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __x86_{gdt/idt/ldt/tr}_desc_pointer_base
 * Description   : Helper function to extract the base pointer from a GDT/IDT/LDT/TR descriptor pointer structure.
 ******************************************************************************************************************/

static inline unsigned long
__x86_gdt_desc_pointer_base (const __arch_x86_gdt_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_base(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_base(desc_ptr);
#endif /* __x86_64__ */
}

static inline unsigned long
__x86_idt_desc_pointer_base (const __arch_x86_idt_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_base(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_base(desc_ptr);
#endif /* __x86_64__ */
}

static inline unsigned long
__x86_ldt_desc_pointer_base (const __arch_x86_ldt_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_base(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_base(desc_ptr);
#endif /* __x86_64__ */
}

static inline unsigned long
__x86_tr_desc_pointer_base (const __arch_x86_tr_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_base(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_base(desc_ptr);
#endif /* __x86_64__ */
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function name : __x86_{gdt/idt/ldt/tr}_desc_pointer_size
 * Description   : Helper function to extract the size from a GDT/IDT/LDT/TR descriptor pointer structure.
 ******************************************************************************************************************/

static inline unsigned long
__x86_gdt_desc_pointer_size (const __arch_x86_gdt_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_size(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_size(desc_ptr);
#endif /* __x86_64__ */
}

static inline unsigned long
__x86_idt_desc_pointer_size (const __arch_x86_idt_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_size(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_size(desc_ptr);
#endif /* __x86_64__ */
}

static inline unsigned long
__x86_ldt_desc_pointer_size (const __arch_x86_ldt_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_size(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_size(desc_ptr);
#endif /* __x86_64__ */
}

static inline unsigned long
__x86_tr_desc_pointer_size (const __arch_x86_tr_descriptor_pointer_t *const desc_ptr)
{
#ifdef __x86_64__
	return __x86_desc_pointer_64bit_size(desc_ptr);
#else	/* __i386__ */
	return __x86_desc_pointer_32bit_size(desc_ptr);
#endif /* __x86_64__ */
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_DESCRIPTORS_H__ */
