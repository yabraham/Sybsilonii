
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/lapic.h                                                                 **
 **  Description: Representation of and interface to the x86 i82489/DX Local APIC chip.           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The local APIC is the x86 architectural interrupt controller which performs two primary      **
 **  functions for the x86 processor to which it is attached to:                                  **
 **                                                                                               **
 **  ○ Receives interrupts from the processor's interrupt pins, from internal sources and from    **
 **    an external I/O APIC (or other external interrupt controller). It sends these to the pro-  **
 **    cessor core for handling.                                                                  **
 **  ○ In multiple processor (MP) systems, it sends and receives interprocessor interrupt (IPI)   **
 **    messages to and from other logical processors on the system bus. IPI messages can be used  **
 **    to distribute interrupts among the processors in the system or to execute system wide fu-  **
 **    nctions (such as, booting up processors or distributing work among a group of processors)  **
 **                                                                                               **
 **  The most important interrupts the Local APICs receive are from the following sources:        **
 **                                                                                               **
 **  ○ Locally connected I/O devices -                                                            **
 **    These interrupts originate as an edge or level asserted by an I/O device that is connected **
 **    directly to the processor's local interrupt pins (LINT0 and LINT1) or indirectly via a     **
 **    8259-type interrupt controller.                                                            **
 **                                                                                               **
 **  ○ Externally connected I/O devices -                                                         **
 **    These interrupts originate as an edge or level asserted by an I/O device that is connected **
 **    to the interrupt input pins of an I/O APIC. Interrupts are sent as I/O interrupt messages  **
 **    from the I/O APIC to one or more of the processors in the system.                          **
 **                                                                                               **
 **  ○ Inter-processor interrupts (IPIs) -                                                        **
 **    An Intel 64 or IA-32 processor can use the IPI mechanism to interrupt another processor or **
 **    group of processors on the system bus. IPIs are used for software self-interrupts, interr- **
 **    upt forwarding, or preemptive scheduling.                                                  **
 **                                                                                               **
 **  ○ APIC timer generated interrupts -                                                          **
 **    The local APIC timer can be programmed to send a local interrupt to its associated proces- **
 **    sor when a programmed count is reached (see Section 10.5.4, “APIC Timer”).                 **
 **                                                                                               **
 **  ○ Thermal Sensor interrupts -                                                                **
 **    Pentium 4 and Intel Xeon processors provide the ability to send an interrupt to themselves **
 **    when the internal thermal sensor has been tripped (see Section 14.7.2, “Thermal Monitor”). **
 **                                                                                               **
 **  ○ APIC internal error interrupts -                                                           **
 **    When an error condition is recognized within the local APIC (such as an attempt to access  **
 **    an unimplemented register), the APIC can be programmed to send an interrupt to its associ- **
 **    ated processor (see Section 10.5.3, “Error Handling”).                                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”, Vol 3  **
 **  (“System Programming Guide”), chapter 10 (“Advanced Programmable Interrupt Controller”),     **
 **  the 82093AA I/O Advanced Programmable Interrupt Controller (APIC) datasheet, and the Intel's **
 **  MultiProcessor Specification version 1.4 (May 1997).                                         **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_LAPIC_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_LAPIC_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#if !defined __ASSEMBLY__
#	include <types.h>
#	include <architecture/machine/apic.h>
#	include <architecture/machine/apics/apic_mask.h>
#	include <memory-management/address_spaces/device_address_space.h>
#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                     _                                                       //
 //  |  Hardware registers space definition  |                                                      //
 //  V                                       V                                                      //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define __arch_x86_LAPIC_Intel_MMIO_BASEADDR		0xfee00000
#define __arch_x86_LAPIC_AMD_MMIO_BASEADDR		0xfffffffffee00000ULL
#define __arch_x86_LAPIC_MMIO_SIZE					Size_4KiB

#define __arch_x86_APIC_BASE_MSR						0x1B
#define __arch_x86_APIC_BASE_MSR_global_enable	(1U << 11)
#define __arch_x86_APIC_BASE_MSR_is_bsp			(1U << 8)

#define __arch_x86_SYSTEM_APIC_BASE_ADDR	0xffe00000

#define __arch_x86_LAPIC_REG_ID					0x020		/* Local APIC ID Register (R/W) */
#define __arch_x86_LAPIC_REG_VERSION			0x030		/* Local APIC Version Register (RO) */
#define __arch_x86_LAPIC_REG_TPR					0x080		/* Task Priority Register (TPR) (R/W) */
#define __arch_x86_LAPIC_REG_APR					0x090		/* Arbitration Priority Register (APR) (RO) */
#define __arch_x86_LAPIC_REG_PPR					0x0a0		/* Processor Priority Register (PPR) (RO) */
#define __arch_x86_LAPIC_REG_EOI					0x0b0		/* EOI Register (WO) */
#define __arch_x86_LAPIC_REG_RRD					0x0c0		/* Remote Read Register (RRD) (RO) */
#define __arch_x86_LAPIC_REG_LDR					0x0d0		/* Logical Destination Register (RW) */
#define __arch_x86_LAPIC_REG_DFR					0x0e0		/* Destination Format Register (RW) */
#define __arch_x86_LAPIC_REG_SIVR				0x0f0		/* Spurious Interrupt Vector Register (RW) */
#define __arch_x86_LAPIC_REG_ISR0				0x100		/* In-Service Register (ISR); bits 31:0 (RO) */
#define __arch_x86_LAPIC_REG_ISR1				0x110		/* In-Service Register (ISR); bits 63:32 (RO) */
#define __arch_x86_LAPIC_REG_ISR2				0x120		/* In-Service Register (ISR); bits 95:64 (RO) */
#define __arch_x86_LAPIC_REG_ISR3				0x130		/* In-Service Register (ISR); bits 127:96 (RO) */
#define __arch_x86_LAPIC_REG_ISR4				0x140		/* In-Service Register (ISR); bits 159:128 (RO) */
#define __arch_x86_LAPIC_REG_ISR5				0x150		/* In-Service Register (ISR); bits 191:160 (RO) */
#define __arch_x86_LAPIC_REG_ISR6				0x160		/* In-Service Register (ISR); bits 223:192 (RO) */
#define __arch_x86_LAPIC_REG_ISR7				0x170		/* In-Service Register (ISR); bits 255:224 (RO) */
#define __arch_x86_LAPIC_REG_TMR0				0x180		/* Trigger Mode Register (TMR); bits 31:0 (RO) */
#define __arch_x86_LAPIC_REG_TMR1				0x190		/* Trigger Mode Register (TMR); bits 63:32 (RO) */
#define __arch_x86_LAPIC_REG_TMR2				0x1a0		/* Trigger Mode Register (TMR); bits 95:64 (RO) */
#define __arch_x86_LAPIC_REG_TMR3				0x1b0		/* Trigger Mode Register (TMR); bits 127:96 (RO) */
#define __arch_x86_LAPIC_REG_TMR4				0x1c0		/* Trigger Mode Register (TMR); bits 159:128 (RO) */
#define __arch_x86_LAPIC_REG_TMR5				0x1d0		/* Trigger Mode Register (TMR); bits 191:160 (RO) */
#define __arch_x86_LAPIC_REG_TMR6				0x1e0		/* Trigger Mode Register (TMR); bits 223:192 (RO) */
#define __arch_x86_LAPIC_REG_TMR7				0x1f0		/* Trigger Mode Register (TMR); bits 255:224 (RO) */
#define __arch_x86_LAPIC_REG_IRR0				0x200		/* Interrupt Request Register (IRR); bits 31:0 (RO) */
#define __arch_x86_LAPIC_REG_IRR1				0x210		/* Interrupt Request Register (IRR); bits 63:32 (RO) */
#define __arch_x86_LAPIC_REG_IRR2				0x220		/* Interrupt Request Register (IRR); bits 95:64 (RO) */
#define __arch_x86_LAPIC_REG_IRR3				0x230		/* Interrupt Request Register (IRR); bits 127:96 (RO) */
#define __arch_x86_LAPIC_REG_IRR4				0x240		/* Interrupt Request Register (IRR); bits 159:128 (RO) */
#define __arch_x86_LAPIC_REG_IRR5				0x250		/* Interrupt Request Register (IRR); bits 191:160 (RO) */
#define __arch_x86_LAPIC_REG_IRR6				0x260		/* Interrupt Request Register (IRR); bits 223:192 (RO) */
#define __arch_x86_LAPIC_REG_IRR7				0x270		/* Interrupt Request Register (IRR); bits 255:224 (RO) */
#define __arch_x86_LAPIC_REG_ESR					0x280		/* Error Status Register (RO) */
#define __arch_x86_LAPIC_REG_LVT_CMCI			0x2f0		/* LVT CMCI Register (RW) */
#define __arch_x86_LAPIC_REG_ICRL				0x300		/* Interrupt Command Register (ICR); bits 0-31 (RW) */
#define __arch_x86_LAPIC_REG_ICRH				0x310		/* Interrupt Command Register (ICR); bits 32-63 (RW) */
#define __arch_x86_LAPIC_REG_LVT_TIMER			0x320		/* LVT Timer Register (RW) */
#define __arch_x86_LAPIC_REG_LVT_THERMS		0x330		/* LVT Thermal Sensor Register (RW) */
#define __arch_x86_LAPIC_REG_LVT_PMC			0x340		/* LVT Performance Monitoring Counters Register (RW) */
#define __arch_x86_LAPIC_REG_LVT_LINT0			0x350		/* LVT LINT0 Register (RW) */
#define __arch_x86_LAPIC_REG_LVT_LINT1			0x360		/* LVT LINT1 Register (RW) */
#define __arch_x86_LAPIC_REG_LVT_ERROR			0x370		/* LVT Error Register (RW) */
#define __arch_x86_LAPIC_REG_INITIAL_COUNT	0x380		/* Initial Count Register (for Timer) (RW) */
#define __arch_x86_LAPIC_REG_CURRENT_COUNT	0x390		/* Current Count Register (for Timer) (RO) */
#define __arch_x86_LAPIC_REG_DIVCFG				0x3e0		/* Divide Configuration Register (for Timer) (RW) */

#ifdef __x86_64__
#	define __arch_x86_LAPIC_INTEGRATED(ver)	1
#else
#	define __arch_x86_LAPIC_INTEGRATED(ver)	((ver) & 0xF0U)
#endif /* __x86_64__ */
#define __arch_x86_LAPIC_ICR_DEST(reg)			((reg) << 24)
#define __arch_x86_LAPIC_ICR_GET_DEST(reg)	(((reg) >> 24) & 0xFF)

#define __arch_x86_LAPIC_ID_MASK				(0xF << 24)
#define __arch_x86_LAPIC_PHYSICAL_ID(id)	(((id) & __arch_x86_LAPIC_ID_MASK) >> 24)
#define __arch_x86_LAPIC_LOGICAL_ID(id)	(((id) >> 24) & 0xFF)
#define __arch_x86_LAPIC_VERSION_MASK		(0xFF00FF)
#define __arch_x86_LAPIC_VERSION(id)		((id) & 0xFF)

#define __arch_x86_LAPIC_SPURIOUS_VECTOR(vec)	((vec) & 0xFF)
#define __arch_x86_LAPIC_ENABLED						(1U << 8)
#define __arch_x86_LAPIC_FOCUS_DISABLED			(1U << 9)
#define __arch_x86_LAPIC_EOI_SUPRESS_BROADCAST	(1U << 12)

#define __arch_x86_LAPIC_LVT_VECTOR(vec)					((vec) & 0xFF)
#define __arch_x86_LAPIC_LVT_TIMER_MODE(mode)			(((mode) & 0x3) << 17)
#define 	__arch_x86_LAPIC_TIMER_MODE_ONESHOT				0
#define 	__arch_x86_LAPIC_TIMER_MODE_PERIODIC			(0x1)
#define 	__arch_x86_LAPIC_TIMER_MODE_DEADLINE			(0x2)
#define __arch_x86_LAPIC_LVT_DELIVERY_STATUS_PENDING	(1U << 12)
#define __arch_x86_LAPIC_LVT_MASK							(1U << 16)

#define __arch_x86_LAPIC_ESR_MASK	0xff

/* The STARTUP IPI causes the target processor to start executing in Real Mode from address
 * 000VV000h, where VV is an 8-bit vector that is part of the IPI message. Startup vectors are
 * limited to a 4-kilobyte page boundary in the first megabyte of the address space. */
#define __arch_x86_IPI_STARTUP_VECTOR(vec)	((vec) >> 12)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if !defined __ASSEMBLY__

typedef struct __arch_x86_interrupt __arch_x86_interrupt_t;
typedef volatile struct __arch_x86_lapic_MMIO_registers __arch_x86_lapic_MMIO_registers_t;

/*
 * struct __arch_x86_lapic - The abstraction for a x86 local APIC interrupt controller.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_lapic {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __arch_x86_apic_t _baseclass_;	/* __arch_x86_lapic : __arch_x86_apic (__arch_x86_lapic is a __arch_x86_apic) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	volatile __arch_x86_lapic_MMIO_registers_t	*	reg_space;

	unsigned int	apic_Version;
	unsigned int	apic_ID;

	__arch_x86_cpu_t	*	cpu;

	__arch_x86_interrupt_t	* lapic_timer_irq;
	__arch_x86_interrupt_t	* lapic_error_irq;
	__arch_x86_interrupt_t	* lapic_spurious_irq;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_lapic_t;

#define __arch_x86_to_local_apic(_obj) 			(upcast(__arch_x86_lapic_t,__arch_x86_class_Local_APIC,(_obj)))
#define __arch_x86_object_is_local_apic(_obj)	(dynamic_cast(__arch_x86_lapic_t,__arch_x86_class_Local_APIC,(_obj)) != NULL)

typedef struct __arch_x86_oca_local_apic_construction_arguments {
	__arch_x86_oca_apic_construction_arguments_t	x86aca;
											  unsigned int	local_apic_irq_base;
} __arch_x86_oca_local_apic_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const interrupt_controller_t *const __arch_x86_class_Local_APIC;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_lapic_command {

	__x86_lapic_Command_RESET				= (0x5U << 8),		/* INIT IPI */
	__x86_lapic_Command_INIT				= (0x5U << 8),		/* RESET IPI */
	__x86_lapic_Command_STARTUP			= (0x6U << 8),		/* STARTUP IPI */
	__x86_lapic_Command_SMI					= (0x2U << 8),
	__x86_lapic_Command_NMI					= (0x4U << 8),
	__x86_lapic_Command_Delivery_Status	= (1U << 12),		/* Delivery Status */
	__x86_lapic_Command_Assert_INT		= (1U << 14),		/* Assert interrupt */
	__x86_lapic_Command_Deassert_INT		= 0x00000,			/* De-Assert interrupt */
	__x86_lapic_Command_Level_Sensitive	= (1U << 15),		/* Level triggered */
	__x86_lapic_Command_Edge_Triggered	= 0x00000,			/* Edge triggered */
	__x86_lapic_Command_Self				= (0x1U << 18),	/* Send to to self */
	__x86_lapic_Command_Broadcast_All	= (0x2 << 18),		/* Broadcast: Send to all APICs, including self */
	__x86_lapic_Command_Broadcast			= (0x3 << 18),		/* Broadcast: Send to all APICs, excluding self */
	__x86_lapic_Command_State_Pending	= (1U << 12),		/* Send is pending */
	__x86_lapic_Command_State_Idle		= 0x00000,			/* Idle */
	__x86_lapic_Command_Physical			= 0x00000,			/* Physical destination */
	__x86_lapic_Command_Logical			= (1U << 11),		/* Logical destination */
	__x86_lapic_Command_Fixed				= 0x00000,

} __arch_x86_lapic_command_t;

/* __________________________________________________________________________
 * The layout of the local APIC register.
 */

typedef union { /* APIC ID Register - 0x20 */
	struct {
		uint32_t  __reserved0		: 24;
		uint32_t physical_apic_id	: 4;
		uint32_t __reserved1			: 4;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_id_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_id_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_id_reg_t, sizeof(uint32_t));

typedef union { /* APIC Version Register - 0x30 */
	struct {
		uint32_t	version		: 8;
		uint32_t	__reserved0	: 8;
		uint32_t	max_lvt		: 8;
		uint32_t	__reserved1	: 8;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_version_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_version_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_version_reg_t, sizeof(uint32_t));

typedef union { /* Task Priority Register - 0x80 */
	struct {
		uint32_t	priority		: 8;
		uint32_t	__reserved0	: 24;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_TPR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_TPR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_TPR_reg_t, sizeof(uint32_t));

typedef union { /* Arbitration Priority Register */
	struct {
		uint32_t	priority		: 8;
		uint32_t	__reserved0	: 24;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_APR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_APR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_APR_reg_t, sizeof(uint32_t));

typedef union { /* Processor Priority Register */
	struct {
		uint32_t	priority		: 8;
		uint32_t	__reserved0	: 24;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_PPR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_PPR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_PPR_reg_t, sizeof(uint32_t));

typedef union { /* End Of Interrupt Register - 0xB0 */
	uint32_t	eoi;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_EOI_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_EOI_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_EOI_reg_t, sizeof(uint32_t));

typedef union { /* Logical Destination Register - 0xD0 */
	struct {
		uint32_t	__reserved0				: 24;
		uint32_t	logical_destination	: 8;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LDR_reg_t;

_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LDR_reg_t, sizeof(uint32_t));

/* Destination Format Register - see __arch_x86_lapic_init_DFR() below */
typedef enum __arch_x86_lapic_dfr {
	__x86_lapic_DFR_cluster	= 0,
	__x86_lapic_DFR_flat		= 0xf,
} __arch_x86_lapic_dfr_t;

typedef union { /* Destination Format Register - 0xE0 */
	struct {
		uint32_t	__reserved0	: 28;
		uint32_t	model			: 4;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_DFR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_DFR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_DFR_reg_t, sizeof(uint32_t));

typedef union { /* Spurious Interrupt Vector Register - 0xF0 */
	struct {
		uint32_t	spurious_vector	: 8;
		uint32_t	apic_enabled		: 1;
		uint32_t	focus_cpu			: 1;
		uint32_t	__reserved0			: 22;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_SIVR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_SIVR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_SIVR_reg_t, sizeof(uint32_t));

typedef union { /* In Service Register - 0x100 */
	uint32_t	bitmap;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_ISR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_ISR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_ISR_reg_t, sizeof(uint32_t));

typedef union { /* Trigger Mode Register - 0x180 */
	uint32_t	bitmap;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_TMR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_TMR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_TMR_reg_t, sizeof(uint32_t));

typedef union { /* Interrupt Request Register - 0x200 */
	uint32_t	bitmap;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_IRR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_IRR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_IRR_reg_t, sizeof(uint32_t));

typedef union { /* Error Status Register - 0x280 */
	struct {
		uint32_t	send_cs_error					: 1;
		uint32_t	receive_cs_error				: 1;
		uint32_t	send_accept_error				: 1;
		uint32_t	receive_accept_error			: 1;
		uint32_t	__reserved0						: 1;
		uint32_t	send_illegal_vector			: 1;
		uint32_t	receive_illegal_vector		: 1;
		uint32_t	illegal_register_address	: 1;
		uint32_t	__reserved1						: 24;
	} bits;
	uint32_t	errors;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_ESR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_ESR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_ESR_reg_t, sizeof(uint32_t));

typedef union { /* Interrupt Command Register 1 - 0x300-0x310 */
	struct {
		uint32_t		vector					: 8;
		uint32_t		delivery_mode			: 3;
		uint32_t		destination_mode		: 1;
		uint32_t		delivery_status		: 1;
		uint32_t		__reserved0				: 1;
		uint32_t		level						: 1;
		uint32_t		trigger					: 1;
		uint32_t		__reserved1				: 2;
		uint32_t		shorthand				: 2;
		uint32_t		__reserved2				: 12;
		uint32_t 	__reserved3				: 24;
		union {
			uint8_t	physical_destination	: 8;
			uint8_t	logical_destination	: 8;
		};
	};
	struct {
		uint32_t		low;
		uint32_t 	high;
	};
	uint64_t			reg_value;
} __arch_x86_lapic_APIC_ICR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_ICR_reg_t, low, 0);
_Static_assert_struct_layout(__arch_x86_lapic_APIC_ICR_reg_t, reg_value, 0);
_Static_assert_struct_layout(__arch_x86_lapic_APIC_ICR_reg_t, high, sizeof(uint32_t));
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_ICR_reg_t, 2 * sizeof(uint32_t));

typedef union { /* LVT - Timer - 0x320 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	__reserved0			: 4;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved1			: 3;
		uint32_t	mask					: 1;
		uint32_t	timer_mode			: 1;
		uint32_t	__reserved2			: 14;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LVT_Timer_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_LVT_Timer_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LVT_Timer_reg_t, sizeof(uint32_t));

typedef union { /* LVT - Thermal Sensor - 0x330 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved1			: 3;
		uint32_t	mask					: 1;
		uint32_t	__reserved2			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LVT_Thermal_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_LVT_Thermal_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LVT_Thermal_reg_t, sizeof(uint32_t));

typedef union { /* LVT - Performance Counter - 0x340 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved1			: 3;
		uint32_t	mask					: 1;
		uint32_t	__reserved2			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LVT_PMC_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_LVT_PMC_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LVT_PMC_reg_t, sizeof(uint32_t));

typedef union { /* LVT - LINT0 - 0x350 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	polarity				: 1;
		uint32_t	remote_irr			: 1;
		uint32_t	trigger				: 1;
		uint32_t	mask					: 1;
		uint32_t	__reserved1			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LVT_LINT0_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_LVT_LINT0_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LVT_LINT0_reg_t, sizeof(uint32_t));

typedef union { /* LVT - LINT1 - 0x360 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	polarity				: 1;
		uint32_t	remote_irr			: 1;
		uint32_t	trigger				: 1;
		uint32_t	mask					: 1;
		uint32_t	__reserved1			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LVT_LINT1_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_LVT_LINT1_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LVT_LINT1_reg_t, sizeof(uint32_t));

typedef union { /* LVT - Error - 0x370 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	__reserved_1		: 4;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved_2		: 3;
		uint32_t	mask					: 1;
		uint32_t	__reserved_3		: 15;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_LVT_Error_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_LVT_Error_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_LVT_Error_reg_t, sizeof(uint32_t));

typedef union { /* Timer Initial Count Register - 0x380 */
	uint32_t	initial_count;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_Timer_ICR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_Timer_ICR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_Timer_ICR_reg_t, sizeof(uint32_t));

typedef union { /* Timer Current Count Register - 0x390 */
	uint32_t	current_count;
	uint32_t	reg_value;
} __arch_x86_lapic_APIC_Timer_CCR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_Timer_CCR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_Timer_CCR_reg_t, sizeof(uint32_t));

typedef union { /* Timer Divide Configuration Register - 0x3E0 */
	struct {
		uint32_t	divisor		:  4;
		uint32_t	__reserved0	: 28;
	};
	uint32_t		reg_value;
} __arch_x86_lapic_APIC_Timer_DCR_reg_t;

_Static_assert_struct_layout(__arch_x86_lapic_APIC_Timer_DCR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_lapic_APIC_Timer_DCR_reg_t, sizeof(uint32_t));

/* Divide Configuration Register (DCR) - see __arch_x86_lapic_init_DCR() below */
typedef enum __arch_x86_lapic_dcr {
	__x86_lapic_DCR_divide_by_1	= 0xB,
	__x86_lapic_DCR_divide_by_2	= 0,
	__x86_lapic_DCR_divide_by_4	= 0x1,
	__x86_lapic_DCR_divide_by_8	= 0x2,
	__x86_lapic_DCR_divide_by_16	= 0x3,
	__x86_lapic_DCR_divide_by_32	= 0x8,
	__x86_lapic_DCR_divide_by_64	= 0x9,
	__x86_lapic_DCR_divide_by_128	= 0xA,
} __arch_x86_lapic_dcr_t;

/* __________________________________________________________________________
 * The Local APIC MMIO register space layout.
 */

typedef volatile struct __arch_x86_lapic_MMIO_registers {

	/*
	 * Local APIC registers are memory-mapped and are 32 bits, 64 bits, or 256 bits in width;
	 * all are aligned on 128-bit boundaries. All 32-bit registers should be accessed using
	 * 128-bit aligned 32-bit loads or stores.
	 */

	const uint32_t alignas(16) _reserved0[8];

			__arch_x86_lapic_APIC_id_reg_t alignas(16)		reg_APIC_ID;			/* 0x020	- Local APIC ID Register (R/W) */
	const	__arch_x86_lapic_APIC_version_reg_t alignas(16)	reg_APIC_Version;		/* 0x030	- Local APIC Version Register (RO) */

	const uint32_t _reserved1[16];

			__arch_x86_lapic_APIC_TPR_reg_t alignas(16)	reg_Task_Priority;			/* 0x080 - Task Priority Register (TPR) (R/W) */
	const	__arch_x86_lapic_APIC_APR_reg_t alignas(16)	reg_Arbitration_Priority;	/*	0x090	- Arbitration Priority Register (APR) (RO) */
	const	__arch_x86_lapic_APIC_PPR_reg_t alignas(16)	reg_Processor_Priority;		/*	0x0A0	- Processor Priority Register (PPR) (RO) */
			__arch_x86_lapic_APIC_EOI_reg_t alignas(16)	reg_EOI;							/* 0x0B0	- EOI Register (WO) */
	const	uint32_t alignas(16)	reg_Remote_Read;												/*	0x0C0	- Remote Read Register (RRD) (RO) */
			__arch_x86_lapic_APIC_LDR_reg_t alignas(16)	reg_Logical_Destination;	/*	0x0D0	- Logical Destination Register (RW) */
			uint32_t alignas(16)	reg_Destination_Format;		/*	0x0E0	- Destination Format Register (RW) */
			__arch_x86_lapic_APIC_SIVR_reg_t alignas(16)	reg_Spurious_INTR_Vector;	/*	0x0F0	- Spurious Interrupt Vector Register (RW) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService0;	/* 0x100	- In-Service Register (ISR); bits 31:0 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService1;	/* 0x110	- In-Service Register (ISR); bits 63:32 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService2;	/* 0x120	- In-Service Register (ISR); bits 95:64 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService3;	/* 0x130	- In-Service Register (ISR); bits 127:96 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService4;	/* 0x140	- In-Service Register (ISR); bits 159:128 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService5;	/* 0x150	- In-Service Register (ISR); bits 191:160 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService6;	/* 0x160	- In-Service Register (ISR); bits 223:192 (RO) */
	const	__arch_x86_lapic_APIC_ISR_reg_t alignas(16)	reg_InService7;	/* 0x170	- In-Service Register (ISR); bits 255:224 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode0;	/* 0x180	- Trigger Mode Register (TMR); bits 31:0 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode1;	/* 0x190	- Trigger Mode Register (TMR); bits 63:32 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode2;	/* 0x1A0	- Trigger Mode Register (TMR); bits 95:64 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode3;	/* 0x1B0	- Trigger Mode Register (TMR); bits 127:96 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode4;	/* 0x1C0	- Trigger Mode Register (TMR); bits 159:128 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode5;	/* 0x1D0	- Trigger Mode Register (TMR); bits 191:160 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode6;	/* 0x1E0	- Trigger Mode Register (TMR); bits 223:192 (RO) */
	const	__arch_x86_lapic_APIC_TMR_reg_t alignas(16)	reg_Trigger_Mode7;	/* 0x1F0	- Trigger Mode Register (TMR); bits 255:224 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request0;	/* 0x200	- Interrupt Request Register (IRR); bits 31:0 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request1;	/* 0x210	- Interrupt Request Register (IRR); bits 63:32 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request2;	/* 0x220	- Interrupt Request Register (IRR); bits 95:64 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request3;	/* 0x230	- Interrupt Request Register (IRR); bits 127:96 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request4;	/* 0x240	- Interrupt Request Register (IRR); bits 159:128 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request5;	/* 0x250	- Interrupt Request Register (IRR); bits 191:160 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request6;	/* 0x260	- Interrupt Request Register (IRR); bits 223:192 (RO) */
	const	__arch_x86_lapic_APIC_IRR_reg_t alignas(16)	reg_Interrupt_Request7;	/* 0x270	- Interrupt Request Register (IRR); bits 255:224 (RO) */
	const	__arch_x86_lapic_APIC_ESR_reg_t alignas(16)	reg_Error_Status;			/* 0x280	- Error Status Register (RO) */

	const uint32_t _reserved2[24];

			uint32_t alignas(16)	reg_LVT_CMCI;					/* 0x2F0	- LVT CMCI Register (RW) */
	union {
		struct {
			uint32_t alignas(16)	reg_INT_CommandLow;			/* 0x300	- Interrupt Command Register (ICR); bits 0-31 (RW) */
			uint32_t alignas(16)	reg_INT_CommandHi;			/* 0x310	- Interrupt Command Register (ICR); bits 32-63 (RW) */
		};
		__arch_x86_lapic_APIC_ICR_reg_t alignas(16)	reg_INT_Command;	/* 0x300	- Interrupt Command Register (ICR); bits 0-63 (RW) */
	};
			__arch_x86_lapic_APIC_LVT_Timer_reg_t alignas(16)			reg_LVT_Timer;				/* 0x320	- LVT Timer Register (RW) */
			__arch_x86_lapic_APIC_LVT_Thermal_reg_t alignas(16)		reg_LVT_ThermalSensor;	/* 0x330 - LVT Thermal Sensor Register (RW) */
			__arch_x86_lapic_APIC_LVT_PMC_reg_t alignas(16)	reg_LVT_PerfCounters;				/* 0x340	- LVT Performance Monitoring Counters Register (RW) */
			__arch_x86_lapic_APIC_LVT_LINT0_reg_t alignas(16)			reg_LVT_LINT0;				/*	0x350	- LVT LINT0 Register (RW) */
			__arch_x86_lapic_APIC_LVT_LINT1_reg_t alignas(16)			reg_LVT_LINT1;				/*	0x360	- LVT LINT1 Register (RW) */
			__arch_x86_lapic_APIC_LVT_Error_reg_t alignas(16)			reg_LVT_Error;				/* 0x370 - LVT Error Register (RW) */
			__arch_x86_lapic_APIC_Timer_ICR_reg_t alignas(16)			reg_Timer_Init_Counter;	/* 0x380 - Initial Count Register (for Timer) (RW) */
	const	__arch_x86_lapic_APIC_Timer_CCR_reg_t alignas(16)			reg_Timer_Counter;		/* 0x390 - Current Count Register (for Timer) (RO) */

	const uint32_t _reserved3[16];

			__arch_x86_lapic_APIC_Timer_DCR_reg_t alignas(16)	reg_Timer_DivideConfig;		/* 0x3E0 - Divide Configuration Register (for Timer) (RW) */

} __arch_x86_lapic_MMIO_registers_t;

_Static_assert_struct_alignment(__arch_x86_lapic_MMIO_registers_t, 16);
_Static_assert_struct_layout(__arch_x86_lapic_MMIO_registers_t, reg_APIC_ID, 8 * sizeof(uint32_t));

typedef enum __x86_lapic_status_code {
	__x86_Status_X_lapic_INIT_Assert_Failed			= 1,
	__x86_Status_X_lapic_INIT_Deassert_Failed,
	__x86_Status_X_lapic_STARTUP_Assert_Failed,
	__x86_Status_X_lapic_STARTUP_Deassert_Failed,
	__x86_Status_X_lapic_IPI_Assert_Failed,
	__x86_Status_X_lapic_IPI_Deassert_Failed,
	__x86_Status_X_lapic_ICR_Timeout,
} __x86_lapic_status_code_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new Local APIC object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new Local APIC object.
 * Return        : The newly created Local APIC object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_lapic_t*
__arch_x86_lapic_allocate (const char* name, const memory_allocator_t* A, phys_addr_t baseaddr,
									size_t mmio_space_size, bool start, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_initialize
 * Description   : Initialize a local APIC @lapic named @name.
 *******************************************************************************************************/

static inline __arch_x86_lapic_t*
__arch_x86_lapic_initialize (__arch_x86_lapic_t* lapic, const char* name, const memory_allocator_t* A OPTIONAL,
									  const phys_addr_t base_physaddr, size_t mmio_space_size, bool start, void* parent OPTIONAL, void* cookie OPTIONAL);

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a Local_APIC object and release associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @lapic - The Local_APIC object to delete.
 *******************************************************************************************************/

static inline void __arch_x86_lapic_delete (__arch_x86_lapic_t *const lapic);

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_enable
 * -----------------------------------------------------------------------------------------------------
 * Description   : Enable a Local_APIC device and resume reception of IRQs from that APIC.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @lapic - The Local_APIC object to enable.
 *******************************************************************************************************/

static inline void __arch_x86_lapic_enable (__arch_x86_lapic_t *const lapic);

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_disable
 * -----------------------------------------------------------------------------------------------------
 * Description   : Stop a Local_APIC device and suspended reception of IRQs from that APIC.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @lapic - The Local_APIC object to stop.
 *******************************************************************************************************/

static inline void __arch_x86_lapic_disable (__arch_x86_lapic_t *const lapic);

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_to_apic
 * Description   : Upcast a Local_APIC object to a superclass APIC.
 *******************************************************************************************************/

static inline __arch_x86_apic_t* __arch_x86_lapic_to_apic (const __arch_x86_lapic_t* lapic);

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_mmio_physaddr
 * Description   : Return the physical MMIO address space of @lapic.
 *******************************************************************************************************/

static inline phys_addr_t __arch_x86_lapic_mmio_physaddr (const __arch_x86_lapic_t* lapic);

/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_mmio_virtaddr
 * Description   : Return the virtual MMIO address space of @lapic that is mapped into the current CPU.
 *******************************************************************************************************/

static inline void* __arch_x86_lapic_mmio_virtaddr (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_read
 * Description   : Read from a specific register @lapic_reg of te local APIC register address space.
 ********************************************************************************************************/

static inline uint32_t __arch_x86_lapic_read (const __arch_x86_lapic_t* lapici, unsigned int lapic_reg);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_write
 * Description   : Write to a specific register @lapic_reg of the local APIC register address space.
 ********************************************************************************************************/

static inline void __arch_x86_lapic_write (const __arch_x86_lapic_t* lapic, unsigned int lapic_reg, uint32_t value);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_write_quick
 * Description   : Write to a specific register @lapic_reg of the local APIC register address space.
 * Notes         : Same as `__arch_x86_lapic_write' but without reading the register after writing it.
 ********************************************************************************************************/

static inline void __arch_x86_lapic_write_quick (const __arch_x86_lapic_t* lapic, unsigned int lapic_reg, uint32_t value);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_EOI
 * Description   : Acknowledge an interrupt request to the local APIC @lapic.
 ********************************************************************************************************/

static inline void __arch_x86_lapic_EOI (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_get_id
 * Description   : Return the APIC ID associated with a Local APIC object @lapic.
 ********************************************************************************************************/

static inline unsigned int __arch_x86_lapic_get_id (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_set_id
 * Description   : Set the APIC ID associated with a Local APIC object @lapic to @id.
 ********************************************************************************************************/

static inline void __arch_x86_lapic_set_id (__arch_x86_lapic_t* lapic, unsigned int id);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_lapic_init_LDR / __arch_x86_lapic_read_LDR
 * Description    : Initialize / read a local APIC's Logical Destination ID Register (LDR).
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_LDR (const __arch_x86_lapic_t* lapic, uint32_t ldr);
static inline __arch_x86_lapic_APIC_LDR_reg_t __arch_x86_lapic_read_LDR (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_lapic_init_DCR / __arch_x86_lapic_read_DCR
 * Description    : Initialize / read a local APIC's Divide Configuration Register (DCR).
 ********************************************************************************************************/

enum { __x86_Status_X_lapic_Invalid_DCR_value, };
static inline status_t __arch_x86_lapic_init_DCR (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_dcr_t dcr);
static inline __arch_x86_lapic_dcr_t __arch_x86_lapic_read_DCR (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_lapic_init_SIVR / __arch_x86_lapic_read_SIVR / __arch_x86_lapic_write_SIVR
 * Description    : Initialize / read / write a local APIC's Spurious Interrupt Vector Register (SIVR)
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_SIVR (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_SIVR_reg_t sivr);
static inline __arch_x86_lapic_APIC_SIVR_reg_t __arch_x86_lapic_read_SIVR (const __arch_x86_lapic_t* lapic);
static inline void __arch_x86_lapic_write_SIVR (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_SIVR_reg_t sivr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_lapic_read_ISR
 * Description    : Read a specific local APIC's In-Service Register (ISR)
 ********************************************************************************************************/

static inline __arch_x86_lapic_APIC_ISR_reg_t __arch_x86_lapic_read_ISR (const __arch_x86_lapic_t* lapic, unsigned int index);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_lapic_read_TMR
 * Description    : Read a specific local APIC's Trigger Mode Register (TMR)
 ********************************************************************************************************/

static inline __arch_x86_lapic_APIC_TMR_reg_t __arch_x86_lapic_read_TMR (const __arch_x86_lapic_t* lapic, unsigned int index);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_lapic_read_IRR
 * Description    : Read a specific local APIC's Interrupt Request Register (IRR)
 ********************************************************************************************************/

static inline __arch_x86_lapic_APIC_IRR_reg_t __arch_x86_lapic_read_IRR (const __arch_x86_lapic_t* lapic, unsigned int index);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_lapic_read_ESR
 * Description    : Read a specific local APIC's Error Status Register (ESR)
 ********************************************************************************************************/

static inline __arch_x86_lapic_APIC_ESR_reg_t __arch_x86_lapic_read_ESR (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_init_task_priority / __arch_x86_lapic_read_task_priority
 * Description   : Initialize / read a local APIC's Task-Priority Register (TPR).
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_task_priority (const __arch_x86_lapic_t* lapic, unsigned char _class, unsigned char _subclass);
static inline __arch_x86_lapic_APIC_TPR_reg_t __arch_x86_lapic_read_task_priority (const __arch_x86_lapic_t *const lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_lapic_init_processor_priority / __arch_x86_lapic_read_processor_priority
 * Description   : Initialize / read a local APIC's Processor Priority Register (PPR)
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_processor_priority (const __arch_x86_lapic_t* lapic, unsigned char _class, unsigned char _subclass);
static inline __arch_x86_lapic_APIC_PPR_reg_t __arch_x86_lapic_read_processor_priority (const __arch_x86_lapic_t* lapic);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function names : __arch_x86_lapic_init_arbitration_priority / __arch_x86_lapic_read_arbitration_priority
 * Description   : Initialize / read a local APIC's Arbitration Priority Register (APR)
 ***********************************************************************************************************/

static inline void __arch_x86_lapic_init_arbitration_priority (const __arch_x86_lapic_t* lapic, unsigned char _class, unsigned char _subclass);
static inline __arch_x86_lapic_APIC_APR_reg_t __arch_x86_lapic_read_arbitration_priority (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_init_DFR
 * Description   : Initialize a local APIC's Destination Format Register (DFR) with the given model.
 ********************************************************************************************************/

enum { __x86_Status_X_lapic_Invalid_DFR_model, };
static inline status_t __arch_x86_lapic_init_DFR (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_dfr_t model);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_lapic_init_lvt_timer / __arch_x86_lapic_read_lvt_timer
 * Description   : Initialize a local APIC's Local Vector Table (LVT) timer
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_lvt_timer (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_LVT_Timer_reg_t timer);
static inline __arch_x86_lapic_APIC_LVT_Timer_reg_t __arch_x86_lapic_read_lvt_timer (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_lapic_init_lvt_lint0 / __arch_x86_lapic_read_lvt_lint0
 * Description   : Initialize a local APIC's Local Vector Table (LVT) Local Interrupt 0 (LINT0)
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_lvt_lint0 (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_LVT_LINT0_reg_t lint0);
static inline __arch_x86_lapic_APIC_LVT_LINT0_reg_t __arch_x86_lapic_read_lvt_lint0 (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_lapic_init_lvt_lint1 / __arch_x86_lapic_read_lvt_lint1
 * Description   : Initialize a local APIC's Local Vector Table (LVT) Local Interrupt 1 (LINT1)
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_lvt_lint1 (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_LVT_LINT1_reg_t lint1);
static inline __arch_x86_lapic_APIC_LVT_LINT1_reg_t __arch_x86_lapic_read_lvt_lint1 (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_init_pmc / __arch_x86_lapic_read_PMC
 * Description   : Initialize / read a local APIC's LVT Performance Monitoring Counters (PMC)
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_LVT_PMC (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_LVT_PMC_reg_t pmc);
static inline __arch_x86_lapic_APIC_LVT_PMC_reg_t __arch_x86_lapic_read_LVT_PMC (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_init_lvt_thermal_sensor / __arch_x86_lapic_read_lvt_thermal_sensor
 * Description   : Initialize / read a local APIC's LVT Thermal Sensor register
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_lvt_thermal_sensor (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_LVT_Thermal_reg_t tm);
static inline __arch_x86_lapic_APIC_LVT_Thermal_reg_t __arch_x86_lapic_read_lvt_thermal_sensor (const __arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_init_lvt_error / __arch_x86_lapic_read_lvt_error
 * Description   : Initialize / read a local APIC's LVT Error register
 ********************************************************************************************************/

static inline void __arch_x86_lapic_init_lvt_error (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_LVT_Error_reg_t error);
static inline __arch_x86_lapic_APIC_LVT_Error_reg_t __arch_x86_lapic_read_lvt_error (const __arch_x86_lapic_t* lapic);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_lapic_init_timer_inital_counter / __arch_x86_lapic_timer_read_initial_counter
 * Description   : Initialize / read a local APIC's LVT Timer Initial Counter register (ICR)
 ***********************************************************************************************************/

static inline void __arch_x86_lapic_init_timer_inital_counter (const __arch_x86_lapic_t* lapic, uint32_t value);
static inline __arch_x86_lapic_APIC_Timer_ICR_reg_t __arch_x86_lapic_timer_read_initial_counter (const __arch_x86_lapic_t* lapic);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_lapic_timer_read_current_counter
 * Description   : Read a local APIC's LVT Timer Current Counter register (CCR)
 ************************************************************************************************************/

static inline __arch_x86_lapic_APIC_Timer_CCR_reg_t __arch_x86_lapic_timer_read_current_counter (const __arch_x86_lapic_t* lapic);
static inline uint32_t __arch_x86_lapic_timer_current_counter (const __arch_x86_lapic_t *const lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_start
 * Description   : Start the given local APIC @lapic after it was properly initialized.
 ********************************************************************************************************/

enum { __x86_Status_X_lapic_APIC_disabled, };
extern status_t __arch_x86_lapic_start (__arch_x86_lapic_t* lapic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_Send_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to a neighbor processor.
 ********************************************************************************************************/

extern status_t __arch_x86_lapic_send_ipi (const __arch_x86_lapic_t* lapic, const __arch_x86_lapic_t* target, unsigned int vector, unsigned int mode);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_broadcast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to -all- neighbor LAPICs (processors.)
 ********************************************************************************************************/

extern status_t __arch_x86_lapic_broadcast_ipi (const __arch_x86_lapic_t* lapic, unsigned int vector, unsigned int mode, bool include_self);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_ipi_multicast
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to a group @mask of neighbor LAPICs.
 ********************************************************************************************************/

extern status_t __arch_x86_lapic_multicast_ipi (const __arch_x86_lapic_t* lapic, const __x86_apic_mask_t* mask, unsigned int vector, unsigned int mode);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_ipi_INIT / STARTUP
 * Description   : Trigger an INIT / STARTUP IPI to a specific Local APIC (processor) @target.
 ********************************************************************************************************/

extern status_t __arch_x86_lapic_send_ipi_INIT (const __arch_x86_lapic_t* lapic, const __arch_x86_lapic_t* target);
extern status_t __arch_x86_lapic_send_ipi_STARTUP (const __arch_x86_lapic_t* lapic, const __arch_x86_lapic_t* target, unsigned int vector);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_poll_ICR_idle
 * Description   : Wait for the delivery status of @lapic to become up to @timeout_usec microseconds.
 ********************************************************************************************************/

extern status_t __arch_x86_lapic_poll_ICR_idle (const __arch_x86_lapic_t* lapic, unsigned long timeout_usec);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_EOI_cpu
 * Description   : Acknowledge an interrupt request to the local APIC of cpu @cpu.
 * Notes         : This function is mainly exist for calling from assembly ISR entry points.
 ********************************************************************************************************/

extern void __arch_x86_lapic_EOI_cpu (const __arch_x86_cpu_t* cpu);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new (CPU-) local APIC object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new local APIC object.
 * Return        : The newly created local APIC object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_lapic_t *
__arch_x86_lapic_allocate (const char* name, const memory_allocator_t *const A, phys_addr_t base_physaddr,
									const size_t mmio_space_size, bool start, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,base_physaddr=%pa,mmio_space_size=%zu,start=%d,parent=%p,cookie=%p",
		name, A, base_physaddr, mmio_space_size, start, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	mm_device_memory_segment_t *const mmio_regspace =
		mm_device_memory_segment_allocate (__sys_kmem, "x86_lapic_regspace", NULL, base_physaddr, mmio_space_size,
													  __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable),
													  __mm_to_memory_segment_attributes(mm_segment_attribute_MMIO | mm_segment_attribute_Uncached));

	if ( unlikely ( _isError(mmio_regspace) ) )
		return _MkError(mmio_regspace);

	assert ( typeid(mmio_regspace) == __class_DeviceMemorySegment );

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_local_apic_construction_arguments_t laca = {
		.x86aca = {
			.icca = {
				.dca = {
					.oca = {
						.name = name,
						.parent = parent,
						.cookie = cookie,
					},
					.dev_mmio_segtab = mmio_regspace,
					.dev_nr_mmio_segs = 1,
				},
				.base_hwirq = 0,
				.nr_hwirqs = 0,
			},
		},
	};

	__arch_x86_lapic_t* lapic = new (__arch_x86_class_Local_APIC, A, &status, &laca);

	if ( likely ( _isValid(lapic) ) )
		object_reparenting(mmio_regspace, lapic);
	else
		lapic = _MkError(status);

	return lapic;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_lapic_initialize
 * Description   : Initialize a (CPU-) local APIC @lapic named @name.
 *******************************************************************************************************/

static inline __arch_x86_lapic_t *
__arch_x86_lapic_initialize (__arch_x86_lapic_t* lapic, const char* name, const memory_allocator_t* A OPTIONAL,
									  const phys_addr_t base_physaddr, const size_t mmio_space_size,
									  bool start, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("lapic=%p,name=%p,A=%p,base_physaddr=%pa,mmio_space_size=%zu,start=%d,parent=%p,cookie=%p",
		lapic, name, A, base_physaddr, mmio_space_size, start, parent, cookie);

	function_precondition ( lapic != NULL );
	function_precondition ( name != NULL );

	if ( A == NULL )
		A = __sys_kmem;

	mm_device_memory_segment_t *const mmio_regspace =
		mm_device_memory_segment_allocate (A, "x86_lapic_regspace", lapic, base_physaddr, mmio_space_size,
													  __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Writable),
													  __mm_to_memory_segment_attributes(mm_segment_attribute_MMIO | mm_segment_attribute_Uncached));

	if ( unlikely ( _isErrorOrNull(mmio_regspace) ) )
		return _isStatusTagged(mmio_regspace) ? mmio_regspace : _MkError(__sys_Status_ERROR_Out_Of_Memory);

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_local_apic_construction_arguments_t laca = {
		.x86aca = {
			.icca = {
				.dca = {
					.oca = {
						.name = name,
						.parent = parent,
						.cookie = cookie,
					},
					.dev_mmio_segtab = mmio_regspace,
					.dev_nr_mmio_segs = 1,
				},
				.base_hwirq = 0,
				.nr_hwirqs = 0,
			},
		},
	};

	lapic = init (lapic, __arch_x86_class_Local_APIC, &status, &laca);

	if ( unlikely ( lapic == NULL ) )
		lapic = _MkError(status);

	return lapic;
}

static inline void
__arch_x86_lapic_delete (__arch_x86_lapic_t *const lapic)
{
	delete(lapic);
}

static inline __arch_x86_apic_t *
__arch_x86_lapic_to_apic(const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return __x86_hal_to_apic(lapic);
}

static inline phys_addr_t
__arch_x86_lapic_mmio_physaddr (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( __hal_to_device(lapic)->dev_addrspace.das_nr_mmio_segs > __ctrl_regspace );

	return __mm_to_memory_segment(__hal_to_device(lapic)->dev_addrspace.das_mmio_segtab[__ctrl_regspace])->seg_address.physical.base.address;
}

static inline void *
__arch_x86_lapic_mmio_virtaddr (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( __hal_to_device(lapic)->dev_addrspace.das_nr_mmio_segs > __ctrl_regspace );

	return __mm_to_memory_segment(__hal_to_device(lapic)->dev_addrspace.das_mmio_segtab[__ctrl_regspace])->seg_address.virtual.base.pointer;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  Accessor and control functions implementation   |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__arch_x86_lapic_enable (__arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( lapic->reg_space != NULL );

	__arch_x86_lapic_APIC_SIVR_reg_t regval_sivr = __arch_x86_lapic_read_SIVR(lapic);
	regval_sivr.apic_enabled = 1;
	__arch_x86_lapic_write_SIVR(lapic, regval_sivr);
}

static inline void
__arch_x86_lapic_disable (__arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( lapic->reg_space != NULL );

	__arch_x86_lapic_APIC_SIVR_reg_t regval_sivr = __arch_x86_lapic_read_SIVR(lapic);
	regval_sivr.apic_enabled = 0;
	__arch_x86_lapic_write_SIVR(lapic, regval_sivr);
}

static inline uint32_t
__arch_x86_lapic_read (const __arch_x86_lapic_t *const lapic, unsigned int lapic_reg)
{
	debug_printf_function_trace("lapic=%p,lapic_reg=0x%lx", lapic, lapic_reg);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( lapic->reg_space != NULL );

	volatile void *const reg_vaddr = (uchar *) lapic->reg_space + lapic_reg;

	return mmio_read_uint32bit(reg_vaddr);
}

static inline void
__arch_x86_lapic_write (const __arch_x86_lapic_t *const lapic, unsigned int lapic_reg, uint32_t value)
{
	debug_printf_function_trace("lapic=%p,lapic_reg=0x%lx,value=0x%lx", lapic, lapic_reg, value);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( lapic->reg_space != NULL );

	volatile void *const reg_vaddr = (uchar *) lapic->reg_space + lapic_reg;

	mmio_write_uint32bit(reg_vaddr, value);
	/* Wait for the write to complete by reading after writing */
	mmio_read_uint32bit(reg_vaddr);
}

static inline void
__arch_x86_lapic_write_quick (const __arch_x86_lapic_t* lapic, unsigned int lapic_reg, uint32_t value)
{
	debug_printf_function_trace("lapic=%p,lapic_reg=0x%lx,value=0x%lx", lapic, lapic_reg, value);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( lapic->reg_space != NULL );

	volatile void *const reg_vaddr = (uchar *) lapic->reg_space + lapic_reg;

	mmio_write_uint32bit(reg_vaddr, value);
}

static inline void
__arch_x86_lapic_EOI (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write_quick(lapic, __arch_x86_LAPIC_REG_EOI, 0);
}

static inline unsigned int
__arch_x86_lapic_get_id (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return __arch_x86_LAPIC_ICR_GET_DEST(__arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_ID));
}

static inline void
__arch_x86_lapic_set_id (__arch_x86_lapic_t *const lapic, unsigned int id)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ID, id);
	lapic->apic_ID = id;
}

static inline status_t
__arch_x86_lapic_init_DFR (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_dfr_t model)
{
	debug_printf_function_trace("lapic=%p,model=%u", lapic, model);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );

	uint32_t dfr = (1U << 28) - 1;

	switch (model) {

	case __x86_lapic_DFR_cluster:
		dfr |= __x86_lapic_DFR_cluster << 28;
		break;

	case __x86_lapic_DFR_flat:
		dfr |= __x86_lapic_DFR_flat << 28;
		break;

	default: {
		define_function_error(__x86_Status_X_lapic_Invalid_DFR_model, "Invalid APIC DFR model (neither cluster nor flat)");
		return function_error_reference(__x86_Status_X_lapic_Invalid_DFR_model);
		}

	} /* switch */

	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_DFR, dfr);

	return SUCCESS;
}

static inline status_t
__arch_x86_lapic_init_DCR (const __arch_x86_lapic_t* const lapic, __arch_x86_lapic_dcr_t dcr)
{
	debug_printf_function_trace("lapic=%p,dcr=%u", lapic, dcr);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );

	switch (dcr) {

	case __x86_lapic_DCR_divide_by_1:
	case __x86_lapic_DCR_divide_by_2:
	case __x86_lapic_DCR_divide_by_4:
	case __x86_lapic_DCR_divide_by_8:
	case __x86_lapic_DCR_divide_by_16:
	case __x86_lapic_DCR_divide_by_32:
	case __x86_lapic_DCR_divide_by_64:
	case __x86_lapic_DCR_divide_by_128:
		break;

	default: {
		define_function_error(__x86_Status_X_lapic_Invalid_DCR_value, "Invalid APIC DCR value");
		return function_error_reference(__x86_Status_X_lapic_Invalid_DCR_value);
		}

	} /* switch */

	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_DIVCFG, dcr);

	return SUCCESS;
}

static inline __arch_x86_lapic_dcr_t
__arch_x86_lapic_read_DCR (const __arch_x86_lapic_t* const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_DIVCFG);
}

static inline void
__arch_x86_lapic_init_SIVR (const __arch_x86_lapic_t* const lapic, __arch_x86_lapic_APIC_SIVR_reg_t sivr)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, sivr.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_SIVR, sivr.reg_value);
}

static inline __arch_x86_lapic_APIC_SIVR_reg_t
__arch_x86_lapic_read_SIVR (const __arch_x86_lapic_t* const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_SIVR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_SIVR),
	};
}

static inline void
__arch_x86_lapic_write_SIVR (const __arch_x86_lapic_t* lapic, __arch_x86_lapic_APIC_SIVR_reg_t sivr)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_SIVR, sivr.reg_value);
}

static inline __arch_x86_lapic_APIC_ISR_reg_t
__arch_x86_lapic_read_ISR (const __arch_x86_lapic_t* const lapic, unsigned int index)
{
	debug_printf_function_trace("lapic=%p,index=%u", lapic, index);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( index <= 7 );
	return (__arch_x86_lapic_APIC_ISR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_ISR0 + index * 0x10),
	};
}

static inline __arch_x86_lapic_APIC_TMR_reg_t
__arch_x86_lapic_read_TMR (const __arch_x86_lapic_t* const lapic, unsigned int index)
{
	debug_printf_function_trace("lapic=%p,index=%u", lapic, index);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( index <= 7 );
	return (__arch_x86_lapic_APIC_TMR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_TMR0 + index * 0x10),
	};
}

static inline __arch_x86_lapic_APIC_IRR_reg_t
__arch_x86_lapic_read_IRR (const __arch_x86_lapic_t* const lapic, unsigned int index)
{
	debug_printf_function_trace("lapic=%p,index=%u", lapic, index);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	function_precondition ( index <= 7 );
	return (__arch_x86_lapic_APIC_IRR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_IRR0 + index * 0x10),
	};
}

static inline __arch_x86_lapic_APIC_ESR_reg_t
__arch_x86_lapic_read_ESR (const __arch_x86_lapic_t* const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_ESR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_ESR),
	};
}

static inline void
__arch_x86_lapic_init_task_priority (const __arch_x86_lapic_t *const lapic, uint8_t _class, uint8_t _subclass)
{
	debug_printf_function_trace("lapic=%p,class=%u,subclass=%u", lapic, _class, _subclass);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_TPR, (_class << 4) | _subclass);
}

static inline __arch_x86_lapic_APIC_TPR_reg_t
__arch_x86_lapic_read_task_priority (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_TPR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_TPR),
	};
}

static inline void
__arch_x86_lapic_init_processor_priority (const __arch_x86_lapic_t *const lapic, uint8_t _class, uint8_t _subclass)
{
	debug_printf_function_trace("lapic=%p,class=%u,subclass=%u", lapic, _class, _subclass);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_PPR, (_class << 4) | _subclass);
}

static inline __arch_x86_lapic_APIC_PPR_reg_t
__arch_x86_lapic_read_processor_priority (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_PPR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_PPR),
	};
}

static inline void
__arch_x86_lapic_init_arbitration_priority (const __arch_x86_lapic_t *const lapic, uint8_t _class, uint8_t _subclass)
{
	debug_printf_function_trace("lapic=%p,class=%u,subclass=%u", lapic, _class, _subclass);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_APR, (_class << 4) | _subclass);
}

static inline __arch_x86_lapic_APIC_APR_reg_t
__arch_x86_lapic_read_arbitration_priority (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_APR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_APR),
	};
}

static inline void
__arch_x86_lapic_init_lvt_timer (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_APIC_LVT_Timer_reg_t timer)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, timer.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_TIMER, timer.reg_value);
}

static inline __arch_x86_lapic_APIC_LVT_Timer_reg_t
__arch_x86_lapic_read_lvt_timer (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LVT_Timer_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LVT_TIMER),
	};
}

static inline void
__arch_x86_lapic_init_lvt_lint0 (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_APIC_LVT_LINT0_reg_t lint0)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, lint0.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_TIMER, lint0.reg_value);
}

static inline
__arch_x86_lapic_APIC_LVT_LINT0_reg_t __arch_x86_lapic_read_lvt_lint0 (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LVT_LINT0_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LVT_LINT0),
	};
}

static inline void
__arch_x86_lapic_init_lvt_lint1 (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_APIC_LVT_LINT1_reg_t lint1)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, lint1.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_TIMER, lint1.reg_value);
}

static inline
__arch_x86_lapic_APIC_LVT_LINT1_reg_t __arch_x86_lapic_read_lvt_lint1 (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LVT_LINT1_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LVT_LINT1),
	};
}

static inline void
__arch_x86_lapic_init_LVT_PMC (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_APIC_LVT_PMC_reg_t pmc)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, pmc.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_PMC, pmc.reg_value);
}

static inline
__arch_x86_lapic_APIC_LVT_PMC_reg_t __arch_x86_lapic_read_LVT_PMC (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LVT_PMC_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LVT_PMC),
	};
}

static inline void
__arch_x86_lapic_init_lvt_thermal_sensor (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_APIC_LVT_Thermal_reg_t tms)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, tms.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_THERMS, tms.reg_value);
}

static inline
__arch_x86_lapic_APIC_LVT_Thermal_reg_t __arch_x86_lapic_read_lvt_thermal_sensor (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LVT_Thermal_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LVT_THERMS),
	};
}

static inline void
__arch_x86_lapic_init_lvt_error (const __arch_x86_lapic_t *const lapic, __arch_x86_lapic_APIC_LVT_Error_reg_t error)
{
	debug_printf_function_trace("lapic=%p,value=%u", lapic, error.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_ERROR, error.reg_value);
}

static inline
__arch_x86_lapic_APIC_LVT_Error_reg_t __arch_x86_lapic_read_lvt_error (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LVT_Error_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LVT_ERROR),
	};
}

static inline void
__arch_x86_lapic_init_LDR (const __arch_x86_lapic_t *const lapic, uint32_t ldr)
{
	debug_printf_function_trace("lapic=%p,ldr=%lu", lapic, ldr);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LDR, ldr);
}

static inline __arch_x86_lapic_APIC_LDR_reg_t
__arch_x86_lapic_read_LDR (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_LDR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LDR),
	};
}

static inline void
__arch_x86_lapic_init_timer_inital_counter (const __arch_x86_lapic_t *const lapic, uint32_t value)
{
	debug_printf_function_trace("lapic=%p,value=%lu", lapic, value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_INITIAL_COUNT, value);
}

static inline __arch_x86_lapic_APIC_Timer_ICR_reg_t
__arch_x86_lapic_timer_read_initial_counter (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_Timer_ICR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_INITIAL_COUNT),
	};
}

static inline uint32_t
__arch_x86_lapic_timer_current_counter (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	const __arch_x86_lapic_APIC_Timer_CCR_reg_t reg = __arch_x86_lapic_timer_read_current_counter(lapic);
	return reg.current_count;
}

static inline __arch_x86_lapic_APIC_Timer_CCR_reg_t
__arch_x86_lapic_timer_read_current_counter (const __arch_x86_lapic_t *const lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_Local_APIC, lapic) );
	return (__arch_x86_lapic_APIC_Timer_CCR_reg_t) {
		.reg_value = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_CURRENT_COUNT),
	};
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_LAPIC_H__ */
